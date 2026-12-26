/* mov.c: a film in play: the thread that decodes, its clock, and the picture shown.
 *
 * The thread keeps up to AHEAD pictures ready and pushes the sound. The game's thread calls
 * mov_advance once a step, which looks at the clock and moves on to the picture that is due.
 *
 * Time is counted in frames of sound, 44,100 a second, from the film's first sector: SECTOR_FRAMES to
 * a sector. The drive's sound is laid out in heard[] at the time it came off the disc, with silence
 * where there was none, so what has been heard says at once how far the disc would have turned.
 * Without sound, and after the sound's end, the clock is the host's. */
#include <stdlib.h>
#include <string.h>

#include "film.h"
#include "host.h"
#include "mov.h"
#include "os.h"
#include "snd.h"

enum {
    AHEAD = 8,
    SLOTS = AHEAD + 2,
    HEARD = 1 << 16,                     /* frames of sound; a power of two */
    LEAD = SOUND_RATE / 2,               /* how far the sound is pushed before it is heard */
    PIECE = 1024
};
typedef struct slot {
    uint8_t *rgba;
    uint8_t camera[CAMERA];
    int number;
    int64_t due;                         /* when it is to show */
} slot;

struct mov {
    char name[64];                       /* for the log */
    mov_setup how;
    int w, h;

    /* one of the two */
    str disc;
    uint8_t *file;                       /* a film in memory: a table of places, then the pictures */
    size_t size;

    host_mutex *lock;
    host_cond *turn;                     /* anything both sides wait for has changed */
    int quit, dead, threaded;

    /* pictures count up from 0 through every round; slot n % SLOTS holds picture n. Those from shown
     * to made - 1 are ready, and the thread leaves them alone. */
    slot pic[SLOTS];
    int64_t made, shown, given;
    int64_t skip;                        /* pictures before this one are not drawn */
    int64_t last, over;                  /* the last picture, or -1 while it is not known, and the end */
    int done, told;
    int waiting;                         /* picture made is in its slot, but its time is not known yet */

    /* sound: the thread's own, but for sound, pushed and sound_over */
    int sound;                           /* 1: the clock is what has been heard */
    int has_sound;
    xa drive;
    int16_t (*heard)[2];
    int64_t filled, known;               /* sound is laid out to here; and is certain to here */
    int64_t pushed;
    int sound_over;

    /* clock */
    int started, paused;
    uint64_t last_ns, still_ns, told_frames;
    double host_t;
};

/* ---- pictures -------------------------------------------------------------------- */
static void lay_sound(void *user, const uint8_t *sector, int64_t at);

/* the codes of a picture into slot n; a damaged one repeats the one before, as the count must hold */
static void draw(mov *m, int64_t n, const uint8_t *data, size_t size, int number)
{
    slot *s = &m->pic[n % SLOTS];
    s->number = number;
    if (n < m->skip)
        return;
    if (mdec_picture(data, size, m->w, m->h, s->rgba))
        return;
    if (!m->told)
        ff7_log("film %s: picture %d is damaged\n", m->name, number);
    m->told = 1;
    if (n)
        memcpy(s->rgba, m->pic[(n - 1) % SLOTS].rgba, (size_t)m->w * m->h * 4);
}

static uint32_t place(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

/* a film in memory: its picture k. The first place in the table is also the table's length */
static void from_memory(mov *m, int64_t n, int k)
{
    size_t count = m->size >= 4 ? place(m->file) / 4 : 0, at = 0, end = 0;
    if ((size_t)k < count && count * 4 <= m->size) {
        at = place(m->file + 4 * k);
        end = (size_t)k + 1 < count ? place(m->file + 4 * k + 4) : m->size;
    }
    if (end <= at || end > m->size)
        at = end = 0;                    /* not there: draw says so */
    draw(m, n, m->file + at, end - at, (int)n + 1);
}

/* Makes one more picture, or finds the film's end. Only the thread calls it, but for the first; the
 * lock is not held. */
static void go_on(mov *m)
{
    int64_t n = m->made;
    slot *s = &m->pic[n % SLOTS];
    int64_t last = -1, over = 0;
    int ready = 1;

    if (m->how.kind != MOV_FROM_DISC) {
        /* the endless ones have one picture more than the table says, and show it */
        int round = m->how.frames + (m->how.kind == MOV_ENDLESS);
        from_memory(m, n, (int)(n % round));
        s->due = n * SOUND_RATE / m->how.rate;
        if (m->how.kind == MOV_ONCE && n + 1 == round) {
            last = n;
            over = (n + 1) * SOUND_RATE / m->how.rate;
        }
    } else {
        str_picture p;
        slot *into = &m->pic[(n + m->waiting) % SLOTS];
        int more = str_next(&m->disc, &p, lay_sound, m);
        int64_t now = m->disc.at * SECTOR_FRAMES;
        if (!more)                       /* the film is shorter than the table says */
            now += SOUND_RATE / 15;
        m->known = now;
        /* a picture shows when the next has come in, and the first at once */
        if (m->waiting && n)
            s->due = now;
        ready = m->waiting;
        if (more && p.number < m->how.frames) {
            if (p.w == m->w && p.h == m->h && p.size > CAMERA) {
                memcpy(into->camera, p.data, CAMERA);
                draw(m, n + m->waiting, p.data + CAMERA, p.size - CAMERA, p.number);
            } else {
                draw(m, n + m->waiting, p.data, 0, p.number);
            }
            m->waiting = 1;
        } else {
            m->waiting = 0;
            last = ready && n ? n : 0;
            over = now;
        }
    }
    host_mutex_lock(m->lock);
    m->made = n + ready;
    if (last >= 0) {
        m->last = last;
        m->over = over;
    }
    host_cond_broadcast(m->turn);
    host_mutex_unlock(m->lock);
}

/* ---- sound ------------------------------------------------------------------------- */
static void silence(mov *m, int64_t to)
{
    for (; m->filled < to; m->filled++)
        m->heard[m->filled & (HEARD - 1)][0] = m->heard[m->filled & (HEARD - 1)][1] = 0;
}

/* a sector of sound, heard from the moment it has been read */
static void lay_sound(void *user, const uint8_t *sector, int64_t at)
{
    mov *m = (mov *)user;
    int16_t pcm[XA_FRAMES * 2];
    int64_t from = (at + 1) * SECTOR_FRAMES;
    int i, n;
    n = xa_sector(&m->drive, sector, pcm);
    if (!n) {
        ff7_log("film %s: sound of kind %02X is left out\n", m->name, sector[19]);
        return;
    }
    if (!m->has_sound)
        m->has_sound = 1;                /* its first sector comes before the first picture is whole */
    if (from < m->filled)
        from = m->filled;                /* the drive plays one after the other */
    if (from + n - m->pushed > HEARD)
        return;
    silence(m, from);
    for (i = 0; i < n; i++, m->filled++) {
        m->heard[m->filled & (HEARD - 1)][0] = pcm[i * 2];
        m->heard[m->filled & (HEARD - 1)][1] = pcm[i * 2 + 1];
    }
}

/* pushes a little more; 1 when some went. The lock is not held. */
static int push_sound(mov *m)
{
    int16_t out[PIECE][2];
    int64_t n = m->known - m->pushed;
    int i, took;
    if (n <= 0)
        return 0;
    if (n > PIECE)
        n = PIECE;
    silence(m, m->pushed + n);
    for (i = 0; i < n; i++)
        memcpy(out[i], m->heard[(m->pushed + i) & (HEARD - 1)], sizeof out[i]);
    took = snd_stream_push(out[0], (int)n);
    if (took <= 0)
        return 0;
    host_mutex_lock(m->lock);
    m->pushed += took;
    m->sound_over = m->last >= 0 && m->pushed >= m->known;
    host_mutex_unlock(m->lock);
    return 1;
}

/* ---- the thread --------------------------------------------------------------------- */
static void *decode(void *arg)
{
    mov *m = (mov *)arg;
    host_mutex_lock(m->lock);
    while (!m->quit) {
        int worked = 0;
        if (m->made - m->shown < AHEAD && m->last < 0) {
            host_mutex_unlock(m->lock);
            go_on(m);
            host_mutex_lock(m->lock);
            worked = 1;
        }
        while (m->started && m->sound == 1 && !m->sound_over && !m->paused && !m->quit
               && m->pushed < (int64_t)snd_stream_tell() + LEAD) {
            int went;
            host_mutex_unlock(m->lock);
            went = push_sound(m);
            host_mutex_lock(m->lock);
            if (!went)
                break;
            worked = 1;
        }
        if (!worked && !m->quit)
            host_cond_wait(m->turn, m->lock, m->started && m->sound == 1 && !m->sound_over ? 5 : 100);
    }
    m->dead = 1;
    host_cond_broadcast(m->turn);
    host_mutex_unlock(m->lock);
    return 0;
}

/* ---- opening ------------------------------------------------------------------------- */
static void drop(mov *m)
{
    int i;
    str_close(&m->disc);
    free(m->file);
    free(m->heard);
    for (i = 0; i < SLOTS; i++)
        free(m->pic[i].rgba);
    if (m->turn)
        host_cond_free(m->turn);
    if (m->lock)
        host_mutex_free(m->lock);
    free(m);
}

/* the size of a disc's pictures stands with each of them: the first says it for the film */
static int first_size(const char *path, int *w, int *h)
{
    str *s = (str *)malloc(sizeof *s);
    str_picture p;
    int ok = 0;
    if (s && str_open(s, path)) {
        ok = str_next(s, &p, 0, 0);
        *w = p.w;
        *h = p.h;
        str_close(s);
    }
    free(s);
    return ok;
}

mov *mov_open(const char *path, const mov_setup *how) { return mov_open_at(path, how, 0); }

mov *mov_open_at(const char *path, const mov_setup *how, int64_t at)
{
    const char *c, *name = path;
    int i, ok;
    mov *m = (mov *)calloc(1, sizeof *m);
    if (!m)
        return 0;
    for (c = path; *c; c++)
        if (*c == '/' || *c == '\\')
            name = c + 1;
    for (i = 0; name[i] && i + 1 < (int)sizeof m->name; i++)
        m->name[i] = name[i];
    m->how = *how;
    m->given = -1;
    m->skip = at;
    m->last = -1;
    mdec_init();
    if (how->kind == MOV_FROM_DISC) {
        ok = first_size(path, &m->w, &m->h) && str_open(&m->disc, path);
        m->heard = (int16_t (*)[2])malloc(HEARD * sizeof *m->heard);
        ok = ok && m->heard;
        xa_init(&m->drive, how->left, how->right);
    } else {
        m->w = how->w;
        m->h = how->h;
        m->file = str_file(path, &m->size);
        ok = m->file && how->rate > 0;
    }
    ok = ok && how->frames > 0 && m->w > 0 && m->h > 0 && m->w <= 1024 && m->h <= 512;
    for (i = 0; ok && i < SLOTS; i++)
        ok = (m->pic[i].rgba = (uint8_t *)calloc((size_t)m->w * m->h, 4)) != 0;
    m->lock = host_mutex_new();
    m->turn = host_cond_new();
    if (ok && m->lock && m->turn) {
        while (m->made <= at && m->last < 0) {
            go_on(m);
            if (m->known - HEARD / 2 > m->pushed)       /* sound that is passed over makes room */
                m->pushed = m->known - HEARD / 2;
        }
        ok = m->made > 0;
        if (ok && at) {
            m->shown = at < m->made ? at : m->made - 1;
            m->pushed = m->pic[m->shown % SLOTS].due;
            m->host_t = (double)m->pushed;
        }
        if (ok && m->has_sound) {
            if (snd_stream_open(SOUND_RATE, 2)) {
                m->sound = 1;
                snd_stream_from((uint64_t)m->pushed);
            }
            else
                ff7_log("film %s: no sound to be had\n", m->name);
        }
    }
    if (!ok || !m->lock || !m->turn || !host_thread_start(decode, m)) {
        ff7_log("film %s: %s\n", m->name, ok ? "no thread for it" : "its file is not a film");
        if (m->sound)
            snd_stream_close();
        drop(m);
        return 0;
    }
    ff7_log("film %s: %d x %d, %d pictures, %s\n", m->name, m->w, m->h, how->frames,
            m->has_sound ? "sound" : "no sound");
    return m;
}

void mov_close(mov *m)
{
    if (!m)
        return;
    host_mutex_lock(m->lock);
    m->quit = 1;
    host_cond_broadcast(m->turn);
    while (!m->dead)
        host_cond_wait(m->turn, m->lock, 0xFFFFFFFFu);
    host_mutex_unlock(m->lock);
    if (m->sound)
        snd_stream_close();
    drop(m);
}

/* ---- the clock ------------------------------------------------------------------------- */
/* frames of sound since the film's beginning. The lock is held. */
static double film_time(mov *m)
{
    uint64_t now = host_ticks_ns(), dt = now - m->last_ns;
    m->last_ns = now;
    if (!m->started || m->paused)
        dt = 0;
    if (dt > 250000000u)                 /* the game was stopped (its window hidden), and so was the film */
        dt = 250000000u;
    if (m->sound == 1) {
        uint64_t heard = snd_stream_tell();
        m->host_t = (double)heard;
        if (heard != m->told_frames) {
            m->told_frames = heard;
            m->still_ns = 0;
        } else {                         /* only time the game was running in counts */
            m->still_ns += dt < 50000000u ? dt : 50000000u;
        }
        if (m->sound_over && (int64_t)heard + SOUND_RATE / 50 >= m->pushed) {
            m->sound = 2;                /* heard to its end: the host's clock takes over from here */
        } else if (m->still_ns > 2000000000u) {
            ff7_log("film %s: its sound has stopped moving; it goes on without\n", m->name);
            m->sound = 2;
        }
    } else {
        m->host_t += (double)dt * 1e-9 * SOUND_RATE;
    }
    return m->host_t;
}

int64_t mov_at(const mov *m) { return m->shown; }
void mov_finish(mov *m) { m->done = 1; }

void mov_go_on(mov *m)
{
    host_mutex_lock(m->lock);
    m->last_ns = host_ticks_ns();
    host_mutex_unlock(m->lock);
}

void mov_start(mov *m)
{
    host_mutex_lock(m->lock);
    if (!m->started) {
        m->last_ns = host_ticks_ns();
        m->started = 1;
        host_cond_broadcast(m->turn);
    }
    host_mutex_unlock(m->lock);
}

void mov_pause(mov *m, int paused)
{
    host_mutex_lock(m->lock);
    film_time(m);
    m->paused = paused != 0;
    if (m->sound == 1)
        snd_stream_pause(m->paused);
    host_cond_broadcast(m->turn);
    host_mutex_unlock(m->lock);
}

int mov_advance(mov *m)
{
    host_mutex_lock(m->lock);
    if (m->started && !m->done) {
        double at = film_time(m) + 1e-3;
        if (m->shown == m->last && at >= (double)m->over)
            m->done = 1;
        while (m->shown + 1 < m->made && at >= (double)m->pic[(m->shown + 1) % SLOTS].due) {
            m->shown++;
            /* nobody waits for a certain picture of a film in memory */
            if (m->how.kind == MOV_FROM_DISC && at - (double)m->pic[m->shown % SLOTS].due < SOUND_RATE)
                break;
        }
        host_cond_broadcast(m->turn);
    }
    host_mutex_unlock(m->lock);
    return mov_frame(m);
}

/* ---- what there is to know ---------------------------------------------------------------- */
void mov_size(const mov *m, int *w, int *h)
{
    *w = m->w;
    *h = m->h;
}
int mov_from_disc(const mov *m) { return m->how.kind == MOV_FROM_DISC; }
int mov_done(const mov *m)      { return m->done; }
/* only the game's thread changes shown and done, and it is the one that asks */
int mov_frame(const mov *m)     { return m->pic[m->shown % SLOTS].number + m->done; }

const uint8_t *mov_picture(mov *m)
{
    if (m->shown == m->given)
        return 0;
    m->given = m->shown;
    return m->pic[m->shown % SLOTS].rgba;
}

const uint8_t *mov_camera(const mov *m)
{
    return m->how.kind == MOV_FROM_DISC ? m->pic[m->shown % SLOTS].camera : 0;
}

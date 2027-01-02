/* mov.c: a film in play: the thread that decodes, its clock, and the picture shown.
 *
 * The thread keeps some seconds of pictures ready (pictures_ahead) and pushes the sound. The game's thread calls
 * mov_advance once a step, which looks at the clock and moves on to the picture that is due.
 *
 * Time is counted in frames of sound, 44,100 a second, from the film's first sector: SECTOR_FRAMES to
 * a sector. The drive's sound is laid out in heard[] at the time it came off the disc, with silence
 * where there was none, so what has been heard says at once how far the disc would have turned.
 * Without sound, and after the sound's end, the clock is the host's.
 *
 * A film that sharp.c has numbers for is drawn anew at four times its size, on the same thread. While the
 * machine is too slow to stay ahead with that, the film is shown as it is on the disc. Once a second one
 * picture is then drawn larger to see how long it takes, and is not shown; after some quick ones the film goes
 * on larger.
 *
 * Another program can take the graphics card for seconds. The pictures that are ready last for that time; if they do not,
 * a picture that is already late is passed over, the one before it shows longer, and the sound goes on.
 *
 * When a picture is to show is known only when the next has been read: read_on unpacks a picture and finds that out,
 * go_on draws the next whose time is known. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "film.h"
#include "host.h"
#include "mov.h"
#include "os.h"
#include "dots.h"
#include "sharp.h"
#include "snd.h"

enum {
    LEAST_AHEAD = 8,                     /* pictures ready; and of a disc's film on a computer more, in */
    MEMORY_SHARE = 64,                   /* this part of its memory, up to ten seconds */
    MOST_AHEAD = HOST_PHONE ? 8 : 150,
    SLOTS = MOST_AHEAD + 2,
    FEW = 4, ENOUGH = 6,                 /* pictures ready: with fewer it may be too slow, with so many there is time for a trial */
    READ = 12,                           /* pictures read before they are drawn, so that the sound does not wait for that */
    KEPT = READ + 2,                     /* pictures as on the disc: the one that is drawn, and those read */
    HEARD = 1 << 19,                     /* frames of sound, more than all pictures ahead last; a power of two */
    LEAD = SOUND_RATE / 2,               /* how far the sound is pushed before it is heard */
    PIECE = 1024,
    EVENED = 16,                         /* pictures over which the first one's early showing is made up for */
    TRY_EVERY = 15,                      /* pictures from one trial to the next */
    QUICK = 3, SLOW = 12                 /* so many quick trials bring it back, so many slow ones end it */
};
typedef struct slot {
    uint8_t *rgba;
    uint8_t camera[CAMERA];
    int number;
    int times;                           /* its size, in the disc's */
    int64_t due;                         /* when it is to show */
} slot;

struct mov {
    char name[64];                       /* for the log */
    mov_setup how;
    int w, h;
    sharp *net;                          /* 0: the pictures stay as they are */
    uint8_t *small;                      /* for it, the disc's own pictures, KEPT of them */
    sharp_seen seen[KEPT];               /* picture n is in place n % KEPT; one that is damaged has no rgba */
    int in_film[KEPT];                   /* its place in one round of the film */
    int fixed_quality;                   /* selected once before playback */
    int late;                            /* pictures that came after they were to show */
    double cost;                         /* how long it takes of late, in frames of sound */
    double period;                       /* how long a picture shows */
    int plain, wait, quick, slow;        /* it is too slow now; pictures to the next trial; trials so far */

    /* one of the two */
    str disc;
    uint8_t *file;                       /* a film in memory: a table of places, then the pictures */
    size_t size;

    host_mutex *lock;
    host_cond *turn;                     /* anything both sides wait for has changed */
    int quit, dead, threaded;
    int idle;                            /* the thread has nothing left to do now */

    /* pictures count up from 0 through every round; slot n % slots holds picture n. Those from shown
     * to made - 1 are ready, and the thread leaves them alone. */
    slot pic[SLOTS];
    int ahead, slots;                    /* so many are kept ready, in so many of the slots */
    int64_t made, shown, given;
    int64_t skip;                        /* pictures before this one are not drawn */
    int64_t last, over;                  /* the last picture, or -1 while it is not drawn, and the end */
    int64_t timed;                       /* so many pictures are read, and it is known when they show */
    int64_t final, final_over;           /* as last and over, as soon as it is read */
    int done, told;
    int64_t early;                       /* so much before its time the first picture shows */
    int waiting;                         /* picture timed is read, but its time is not known yet */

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

/* whether to try again now to draw a picture larger */
static int time_to_try(mov *m)
{
    int ready;
    if (m->slow >= SLOW || --m->wait > 0)
        return 0;
    host_mutex_lock(m->lock);
    ready = (int)(m->made - m->shown);
    host_mutex_unlock(m->lock);
    return ready >= ENOUGH;              /* it must not make the film late */
}

/* A picture was drawn larger in so long. 0: it was a trial, and is not to be shown. */
static int went_larger(mov *m, double took)
{
    if (!m->plain) {
        m->cost += (took - m->cost) / 8;
        return 1;
    }
    m->wait = TRY_EVERY;
    if (took > 0.5 * m->period) {
        m->quick = 0;
        m->slow++;
        return 0;
    }
    if (++m->quick < QUICK)
        return 0;
    m->plain = m->quick = m->slow = 0;
    m->cost = took;
    ff7_log("film %s: drawn larger again\n", m->name);
    return 1;
}

/* The codes of a picture unpacked, for slot n. number is what the game is told, and in_film its place in one round of the
 * film. */
static void unpack(mov *m, int64_t n, const uint8_t *data, size_t size, int number, int in_film)
{
    slot *s = &m->pic[n % m->slots];
    uint8_t *to = m->net ? m->small + (size_t)m->w * m->h * 4 * (size_t)(n % KEPT) : s->rgba;
    s->number = number;
    m->seen[n % KEPT] = (sharp_seen){ 0, 0 };
    m->in_film[n % KEPT] = in_film;
    if (n < m->skip)
        return;
    if (mdec_picture(data, size, m->w, m->h, to)) {
        m->seen[n % KEPT] = (sharp_seen){ to, data[4] | data[5] << 8 };
        return;
    }
    if (!m->told)
        ff7_log("film %s: picture %d is damaged\n", m->name, number);
    m->told = 1;
}

/* whether the time to show picture n has gone by, so that drawing it would hold up those behind it, and the sound */
static int is_past(mov *m, int64_t n)
{
    int past;
    if (!n || !m->net || check_on() || m->how.kind != MOV_FROM_DISC)
        return 0;
    host_mutex_lock(m->lock);
    past = m->started && !m->paused && m->host_t > (double)m->pic[n % m->slots].due + 0.5 * m->period;
    host_mutex_unlock(m->lock);
    return past;
}

/* Slot n as it is to show. A damaged picture repeats the one before, as the count must hold, and so does a late one. */
static void draw(mov *m, int64_t n)
{
    slot *s = &m->pic[n % m->slots];
    const sharp_seen *own = &m->seen[n % KEPT];
    if (n < m->skip)
        return;
    s->times = 1;
    if (own->rgba && !is_past(m, n)) {
        if (!m->net)
            return;
        if (!m->plain || time_to_try(m)) {
            uint64_t t = host_ticks_ns();
            sharp_picture(m->net, own, n, m->in_film[n % KEPT], s->rgba);
            dots_back(own->rgba, m->w, m->h, s->rgba);
            s->times = went_larger(m, (double)(host_ticks_ns() - t) * (SOUND_RATE * 1e-9)) ? SHARP_TIMES : 1;
        }
        if (s->times == 1)
            memcpy(s->rgba, own->rgba, (size_t)m->w * m->h * 4);
        return;
    }
    if (n) {
        const slot *before = &m->pic[(n - 1) % m->slots];
        s->times = before->times;
        memcpy(s->rgba, before->rgba, (size_t)m->w * m->h * 4 * (size_t)(s->times * s->times));
    }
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
        at = end = 0;                    /* not there: unpack says so */
    unpack(m, n, m->file + at, end - at, (int)n + 1, k + 1);
}

/* Reads one more picture, or finds the film's end. */
static void read_on(mov *m)
{
    int64_t n = m->timed;                /* its time will be known now */
    slot *s = &m->pic[n % m->slots];

    if (m->how.kind != MOV_FROM_DISC) {
        /* the endless ones have one picture more than the table says, and show it */
        int round = m->how.frames + (m->how.kind == MOV_ENDLESS);
        from_memory(m, n, (int)(n % round));
        s->due = n * SOUND_RATE / m->how.rate;
        if (m->how.kind == MOV_ONCE && n + 1 == round) {
            m->final = n;
            m->final_over = (n + 1) * SOUND_RATE / m->how.rate;
        }
        m->timed++;
    } else {
        str_picture p;
        int ready = m->waiting;
        int more = str_next(&m->disc, &p, lay_sound, m);
        int64_t now = m->disc.at * SECTOR_FRAMES;
        if (!more)                       /* the film is shorter than the table says */
            now += SOUND_RATE / 15;
        m->known = now;
        /* a picture shows when the next has come in, and the first at once */
        if (m->waiting && !n)
            m->early = now;
        else if (m->waiting)
            s->due = now - (n < EVENED ? m->early * (EVENED - n) / EVENED : 0);
        if (more && p.number < m->how.frames) {
            if (p.w == m->w && p.h == m->h && p.size > CAMERA) {
                memcpy(m->pic[(n + ready) % m->slots].camera, p.data, CAMERA);
                unpack(m, n + ready, p.data + CAMERA, p.size - CAMERA, p.number, p.number);
            } else {
                unpack(m, n + ready, p.data, 0, p.number, p.number);
            }
            m->waiting = 1;
        } else {
            m->waiting = 0;
            m->final = ready && n ? n : 0;
            m->final_over = now;
        }
        m->timed += ready;
    }
}

/* Makes one more picture, or finds the film's end. Only the thread calls it, but for the first; the
 * lock is not held. */
static void go_on(mov *m)
{
    int64_t n = m->made, last = -1, over = 0, room;
    int ready;

    while (m->final < 0 && m->timed <= n)
        read_on(m);
    ready = n < m->timed;
    if (ready)
        draw(m, n);
    if (m->final >= 0 && n + 1 >= m->timed) {
        last = m->final;
        over = m->final_over;
    }
    host_mutex_lock(m->lock);
    m->made = n + ready;
    if (n)
        m->period = (double)(m->pic[n % m->slots].due - m->pic[(n - 1) % m->slots].due);
    if (m->started && !m->paused && m->made > 1 && m->host_t > (double)m->pic[n % m->slots].due + 0.5 * m->period)
        m->late += ready;                /* (host_t is the time the game last asked for, so its own pauses do not count) */
#ifdef FF7_FILM_COMPUTE
    if (m->fixed_quality && m->net && sharp_failed(m->net)) {
        ff7_log("film %s: the graphics device gave up at picture %d, the rest is as on the disc\n", m->name, (int)m->made);
        m->fixed_quality = 0;            /* the processor alone may be too slow: not tried, for the sound must not wait */
        m->plain = 1;
        m->slow = SLOW;
    }
#endif
    /* Few are ready, and it takes nearly as long as a picture is shown. (That few are ready is not enough:
     * so it is at the start, and after the machine was busy with something else.) */
    if (!m->fixed_quality && m->net && !m->plain && n && m->made - m->shown < FEW && !check_on() && m->cost > 0.85 * m->period) {
        ff7_log("film %s: from picture %d on not drawn larger, the machine is too slow now\n", m->name, (int)m->made);
        m->plain = 1;
        m->wait = TRY_EVERY;
    }
    if (last >= 0) {
        m->last = last;
        m->over = over;
    }
    room = m->shown + m->ahead;          /* a picture that is read takes the place of picture timed + 1 */
    host_cond_broadcast(m->turn);
    host_mutex_unlock(m->lock);
    if (m->how.kind == MOV_FROM_DISC)
        while (m->final < 0 && m->timed <= n + READ && m->timed <= room)
            read_on(m);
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
    m->sound_over = m->final >= 0 && m->pushed >= m->known;
    host_mutex_unlock(m->lock);
    return 1;
}

/* ---- the thread --------------------------------------------------------------------- */
static void *decode(void *arg)
{
    mov *m = (mov *)arg;
    host_thread_interactive();           /* what else the machine is at can wait */
    host_mutex_lock(m->lock);
    while (!m->quit) {
        int worked = 0;
        if (m->made - m->shown < m->ahead && m->last < 0) {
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
        if (!worked && !m->idle) {
            m->idle = 1;
            host_cond_broadcast(m->turn);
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
    for (i = 0; i < m->slots; i++)
        free(m->pic[i].rgba);
    sharp_free(m->net);
    free(m->small);
    if (m->turn)
        host_cond_free(m->turn);
    if (m->lock)
        host_mutex_free(m->lock);
    free(m);
}

static void find_sound(void *user, const uint8_t *sector, int64_t at)
{
    mov *m = (mov *)user;
    int16_t pcm[XA_FRAMES * 2];
    (void)at;
    if (xa_sector(&m->drive, sector, pcm))
        m->has_sound = 1;
}

static int pictures_ahead(const mov *m)
{
    const int64_t bytes = (int64_t)m->w * m->h * 4 * (m->net ? SHARP_TIMES * SHARP_TIMES : 1);
    const int64_t fit = m->how.kind == MOV_FROM_DISC ? (int64_t)(host_memory() / MEMORY_SHARE) / bytes : 0;
    return fit < LEAST_AHEAD ? LEAST_AHEAD : fit > MOST_AHEAD ? MOST_AHEAD : (int)fit;
}

/* the size of a disc's pictures stands with each of them: the first says it for the film. Its first sector of sound, if
 * it has any, comes before that picture is whole */
static int first_look(mov *m, const char *path)
{
    str *s = (str *)malloc(sizeof *s);
    str_picture p;
    int ok = 0;
    if (s && str_open(s, path)) {
        ok = str_next(s, &p, find_sound, m);
        m->w = p.w;
        m->h = p.h;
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
    m->last = m->final = -1;
    mdec_init();
    if (how->kind == MOV_FROM_DISC) {
        xa_init(&m->drive, how->left, how->right);
        ok = first_look(m, path) && str_open(&m->disc, path);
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
    int enhance = !getenv("FF7_PLAIN_FILMS");
#ifdef FF7_FILM_COMPUTE
    int net = sharp_quality();
    m->fixed_quality = net >= 0;
    if (!net)
        enhance = 0;
#endif
    if (ok && enhance && (m->net = sharp_new(m->name, m->w, m->h, how->kind == MOV_FROM_DISC ? 15 : how->rate)) != 0)
        ok = (m->small = (uint8_t *)malloc((size_t)m->w * m->h * 4 * KEPT)) != 0;
    m->ahead = ok ? pictures_ahead(m) : 0;
    m->slots = m->ahead + 2;
    for (i = 0; ok && i < m->slots; i++) {
        m->pic[i].times = 1;
        ok = (m->pic[i].rgba = (uint8_t *)calloc((size_t)m->w * m->h * (m->net ? SHARP_TIMES * SHARP_TIMES : 1), 4)) != 0;
    }
    m->lock = host_mutex_new();
    m->turn = host_cond_new();
    if (ok && m->lock && m->turn) {
        while (at && m->made <= at && m->last < 0) {
            go_on(m);
            if (m->known - HEARD / 2 > m->pushed)       /* sound that is passed over makes room */
                m->pushed = m->known - HEARD / 2;
        }
        ok = !at || m->made > 0;
        if (ok && at) {
            m->shown = at < m->made ? at : m->made - 1;
            m->pushed = m->pic[m->shown % m->slots].due;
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
    ff7_log("film %s: %d x %d, %d pictures, %s%s\n", m->name, m->w, m->h, how->frames,
            m->has_sound ? "sound" : "no sound", m->small ? ", drawn larger" : "");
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

int mov_late(mov *m, int *of)
{
    int late;
    host_mutex_lock(m->lock);
    late = m->late;
    *of = (int)(m->made > m->skip ? m->made - m->skip : 0);
    host_mutex_unlock(m->lock);
    return late;
}

int64_t mov_at(const mov *m) { return m->shown; }
void mov_finish(mov *m) { m->done = 1; }

void mov_go_on(mov *m)
{
    host_mutex_lock(m->lock);
    m->last_ns = host_ticks_ns();
    host_mutex_unlock(m->lock);
}

/* the lock is held */
static int has_first(const mov *m) { return m->made > 0 || m->last >= 0 || m->dead; }

int mov_ready(mov *m)
{
    int ready;
    host_mutex_lock(m->lock);
    while (check_on() && !has_first(m))      /* a check's clock does not wait for the thread, so the check does */
        host_cond_wait(m->turn, m->lock, 100);
    ready = has_first(m);
    host_mutex_unlock(m->lock);
    return ready;
}

void mov_start(mov *m)
{
    host_mutex_lock(m->lock);
    while (!has_first(m))
        host_cond_wait(m->turn, m->lock, 100);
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
    if (check_on()) {                    /* a check's clock does not wait for the thread, so the check does */
        m->idle = 0;
        host_cond_broadcast(m->turn);
        while (!m->idle)
            host_cond_wait(m->turn, m->lock, 100);
    }
    if (m->started && !m->done) {
        double at = film_time(m) + 1e-3;
        if (m->shown == m->last && at >= (double)m->over)
            m->done = 1;
        while (m->shown + 1 < m->made && at >= (double)m->pic[(m->shown + 1) % m->slots].due) {
            m->shown++;
            /* nobody waits for a certain picture of a film in memory */
            if (m->how.kind == MOV_FROM_DISC && at - (double)m->pic[m->shown % m->slots].due < SOUND_RATE)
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
void mov_picture_size(const mov *m, int *w, int *h)
{
    int times = m->pic[m->shown % m->slots].times;
    *w = m->w * times;
    *h = m->h * times;
}
double mov_seconds(mov *m)
{
    double at;
    host_mutex_lock(m->lock);
    at = film_time(m) / SOUND_RATE;
    host_mutex_unlock(m->lock);
    return at;
}
int mov_from_disc(const mov *m) { return m->how.kind == MOV_FROM_DISC; }
int mov_done(const mov *m)      { return m->done; }
/* only the game's thread changes shown and done, and it is the one that asks */
int mov_frame(const mov *m)     { return m->pic[m->shown % m->slots].number + m->done; }

const uint8_t *mov_picture(mov *m)
{
    if (m->shown == m->given)
        return 0;
    m->given = m->shown;
    return m->pic[m->shown % m->slots].rgba;
}

const uint8_t *mov_camera(const mov *m)
{
    return m->how.kind == MOV_FROM_DISC ? m->pic[m->shown % m->slots].camera : 0;
}

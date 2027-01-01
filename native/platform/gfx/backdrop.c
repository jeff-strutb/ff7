/* backdrop.c: when a backdrop is drawn anew, and what is kept of it (backdrop.h). */
#ifdef FF7_FILM_COMPUTE
#include <stdlib.h>
#include <string.h>

#include "../movie/film_gpu.h"
#include "backdrop.h"
#include "check.h"
#include "gfx.h"
#include "host.h"
#include "os.h"

/* ff7.cfg keeps Backdrops: 1 Restored, 0 Original, once the player has chosen; Restored where there is no choice. It has
 * nothing to do with Cinematics. Each run of the net holds up the game's own pictures, so where one takes TOO_LONG and the
 * player has not asked for it, the backdrops stay as they were until the next start. */
enum { NET_W = 320, NET_H = 224, FIELDS = 64, NAME = BACKDROP_NAME };
/* Pages are kept of the fields seen last, 1.25 MB each. When a field is entered room is made for those one can go to next. */
enum { MOST_PAGES = HOST_PHONE ? 24 : 96, ROOM = HOST_PHONE ? 10 : 36, WAYS = HOST_PHONE ? 2 : 6 };
enum { PATIENCE = 100, FIRST_PATIENCE = 1000 };  /* ms: the picture stands still so long at most; before the first field nothing moves */
enum { REST = 2, FRESH = 100 };                  /* what is drawn ahead rests so many times as long as it works, and waits while
                                                  * the field has not been shown for so many ms: a battle, a menu, a film */
enum { COMES_IN = 40 };                          /* ticks for one that was not ready in time */
enum { TOO_LONG = 400 };                         /* ms for one run, over a whole backdrop */

typedef struct field {
    char name[NAME];
    backdrop_drawn drawn;
    uint32_t used;
    int late;                                    /* the field was shown before this was ready */
    uint32_t since;                              /* the tick it came in from; 0: not yet */
} field;

static host_mutex *s_lock;
static host_cond *s_news;
static host_thread *s_thread;
static field s_field[FIELDS];
static int s_fields;
static char s_name[NAME], s_archive[4096];       /* the field that is shown */
static uint64_t s_asked;                         /* when it was first wanted */
static uint32_t s_age;
static int s_done, s_shown;                      /* of that one: nothing is left to draw; its first picture has been */
static char s_way[WAYS][NAME];                   /* where one can go from there */
static int s_ways, s_way_at, s_looked;           /* how many; the next to draw; they are known */
static int s_on, s_chosen, s_cannot, s_quit, s_over;
static int s_waits;
static volatile int s_film;
static volatile uint64_t s_seen;                 /* when the field was drawn last */

static field *kept(const char *name)
{
    for (int i = 0; i < s_fields; i++)
        if (!strcmp(s_field[i].name, name))
            return &s_field[i];
    return NULL;
}

/* ---- the thread --------------------------------------------------------------------------------------------- */
typedef struct job {
    char name[NAME], from[NAME];                 /* the field, and the one that is shown: another where it is drawn ahead */
    uint64_t last, rested;
} job;

static void rest(job *j, uint64_t ns)
{
    const uint64_t now = host_ticks_ns();
    host_sleep_ms((uint32_t)(ns / 1000000));
    j->rested += host_ticks_ns() - now;
}

/* Before each run of the net: another field is wanted now, or none. While a film plays it gets every other moment. What is
 * drawn ahead must not be felt, until one goes there. */
static int is_over(void *with)
{
    enum { LONGEST = 200000000 };
    job *j = with;
    const uint64_t took = host_ticks_ns() - j->last;
    int rested = 0;
    for (;;) {
        int over, waits, ahead;
        host_mutex_lock(s_lock);
        ahead = strcmp(j->name, s_name) != 0;
        over = s_quit || !s_on || (ahead && strcmp(j->from, s_name));
        waits = s_waits;
        host_mutex_unlock(s_lock);
        if (over)
            return 1;
        if (ahead && (s_film || host_ticks_ns() - s_seen > FRESH * 1000000ull))
            rest(j, 20000000);
        else if (!rested && !waits && (ahead || s_film)) {
            const uint64_t ns = took * (ahead ? REST : 1);
            rest(j, ns > LONGEST ? LONGEST : ns);
            rested = 1;
        } else
            break;
    }
    j->last = host_ticks_ns();
    return 0;
}

static void publish(const job *j, backdrop_drawn *d, int ms)
{
    host_mutex_lock(s_lock);
    if (!s_chosen && !check_on() && d->frames > 3 && ms / d->frames > TOO_LONG) {
        ff7_log("backdrops: too slow here, they stay as they were\n");
        s_on = 0;
    }
    if (!kept(j->name) && s_fields < FIELDS) {
        field *f = &s_field[s_fields++];
        memset(f, 0, sizeof *f);
        memcpy(f->name, j->name, sizeof f->name);
        f->drawn = *d;
        f->used = s_age;
        f->late = s_shown && !strcmp(j->name, s_name);
        memset(d, 0, sizeof *d);
    }
    host_mutex_unlock(s_lock);
    while (d->pages)
        backdrop_page_free(&d->page[--d->pages]);
}

/* the films' large net, the program's own, for one picture of the backdrops' size */
static void *new_net(float **input)
{
    float *unused;
    void *model = film_gpu_new(NULL, NET_W, NET_H, FILM_FULL, &unused), *net = model ? film_gpu_instance(model, input) : NULL;
    film_gpu_free(model);
    if (!net)
        ff7_log("backdrops: this machine cannot draw them anew\n");
    return net;
}

/* The lock is held. What is to be drawn now: the field that is shown, then where one can go from it. */
static int next_job(job *j)
{
    int pages = 0;
    memset(j, 0, sizeof *j);
    if (!s_on || s_cannot || !s_name[0])
        return 0;
    memcpy(j->from, s_name, NAME);
    memcpy(j->name, s_name, NAME);
    if (!s_done)
        return 1;
    if (check_on())                              /* its runs are to be short */
        return 0;
    if (!s_looked)
        return 1;
    for (int i = 0; i < s_fields; i++)
        pages += s_field[i].drawn.pages;
    while (s_way_at < s_ways && kept(s_way[s_way_at]))
        s_way_at++;
    if (s_way_at >= s_ways || pages >= MOST_PAGES || s_fields >= FIELDS)
        return 0;
    memcpy(j->name, s_way[s_way_at++], NAME);
    return 1;
}

static void look_ahead(const job *j, const uint8_t *file, size_t size)
{
    char way[WAYS][NAME] = { { 0 } };
    const int n = file ? backdrop_ways(s_archive, file, size, way, WAYS) : 0;
    host_mutex_lock(s_lock);
    if (!strcmp(j->name, s_name)) {
        memcpy(s_way, way, sizeof s_way);
        s_ways = n;
        s_way_at = 0;
        s_looked = 1;
    }
    host_mutex_unlock(s_lock);
}

static void *work(void *arg)
{
    backdrop_net net = { NET_W, NET_H, NULL, film_gpu_run, NULL };
    int failed = 0;
    (void)arg;
    host_mutex_lock(s_lock);
    while (!s_quit) {
        job j;
        backdrop_drawn d;
        uint8_t *file;
        size_t size = 0;
        uint64_t start;
        int ms, draws, there = next_job(&j);
        if (!there && (HOST_PHONE || net.model || !s_on || s_cannot)) {
            if (HOST_PHONE && net.model) {       /* memory is short there */
                film_gpu_free(net.model);
                net.model = NULL;
            }
            host_cond_wait(s_news, s_lock, 0xFFFFFFFFu);
            continue;
        }
        draws = there && !kept(j.name);
        host_mutex_unlock(s_lock);
        if ((draws || !there) && !net.model && !(net.model = new_net(&net.input)))
            failed = 2;
        if (there) {
            file = backdrop_read(s_archive, j.name, &size);
            start = j.last = host_ticks_ns();
            if (draws && net.model && file && backdrop_draw(file, size, &net, is_over, &j, &d)) {
                ms = (int)((host_ticks_ns() - start - j.rested) / 1000000);
                ff7_log("backdrop %s: %d x %d, %d pages, %d views, %d runs, %d ms%s\n", j.name, d.w, d.h, d.pages, d.views, d.frames, ms,
                        strcmp(j.name, j.from) ? ", ahead" : "");
                publish(&j, &d, ms);
                failed = 0;
            } else if (draws && net.model && !is_over(&j)) {     /* a field without a picture, or the graphics device gave up */
                ff7_log("backdrop %s: not drawn\n", j.name);
                failed += file && !strcmp(j.name, j.from);
            }
            if (!strcmp(j.name, j.from))
                look_ahead(&j, file, size);
            free(file);
        }
        host_mutex_lock(s_lock);
        if (failed > 3 || (failed && !net.model))
            s_cannot = 1;
        if (!strcmp(j.name, s_name))
            s_done = 1;
        host_cond_broadcast(s_news);
    }
    host_mutex_unlock(s_lock);
    film_gpu_free(net.model);
    host_mutex_lock(s_lock);
    s_over = 1;
    host_cond_broadcast(s_news);
    host_mutex_unlock(s_lock);
    return NULL;
}

/* ---- the game's side ---------------------------------------------------------------------------------------------- */
void backdrop_open(void)
{
    if (s_thread || !ff7_path("C:\\FF7\\DATA\\field\\flevel.lgp", 0, s_archive, sizeof s_archive))
        return;
    s_chosen = ff7_setting("Backdrops", -1) >= 0;
    s_on = ff7_setting("Backdrops", 1) != 0 && !getenv("FF7_PLAIN_BACKDROPS");
    s_lock = host_mutex_new();
    s_news = host_cond_new();
    s_thread = s_lock && s_news ? host_thread_start(work, NULL) : NULL;
}

void backdrop_close(void)
{
    if (!s_thread)
        return;
    host_mutex_lock(s_lock);
    s_quit = 1;
    host_cond_broadcast(s_news);
    while (!s_over)
        host_cond_wait(s_news, s_lock, 0xFFFFFFFFu);
    host_mutex_unlock(s_lock);
    s_thread = NULL;
}

int backdrops(void) { return !s_thread || s_cannot ? -1 : s_on; }

void backdrop_choose(int on)
{
    if (backdrops() < 0)
        return;
    host_mutex_lock(s_lock);
    s_on = on;
    s_chosen = 1;
    s_done = kept(s_name) != NULL;
    host_cond_broadcast(s_news);
    host_mutex_unlock(s_lock);
    ff7_setting_put("Backdrops", on);
}

/* the fields seen last stay, so that a room one has just left is there at once */
static void make_room(void)
{
    for (;;) {
        int pages = 0, old = -1;
        for (int i = 0; i < s_fields; i++) {
            pages += s_field[i].drawn.pages;
            if (strcmp(s_field[i].name, s_name) && (old < 0 || s_field[i].used < s_field[old].used))
                old = i;
        }
        if (old < 0 || (pages <= MOST_PAGES - ROOM && s_fields < FIELDS - WAYS))
            return;
        while (s_field[old].drawn.pages)
            backdrop_page_free(&s_field[old].drawn.page[--s_field[old].drawn.pages]);
        s_field[old] = s_field[--s_fields];
    }
}

void backdrop_field(const char *name)
{
    field *f;
    if (!s_thread || !strncmp(name, s_name, NAME - 1))
        return;
    host_mutex_lock(s_lock);
    memset(s_name, 0, sizeof s_name);
    for (int i = 0; i < NAME - 1 && name[i]; i++)
        s_name[i] = name[i];
    s_asked = host_ticks_ns();
    s_age++;
    s_shown = 0;
    s_ways = s_way_at = s_looked = 0;
    f = kept(s_name);
    s_done = f != NULL;
    if (f) {
        f->used = s_age;
        f->late = 0;
    }
    make_room();
    host_cond_broadcast(s_news);
    host_mutex_unlock(s_lock);
}

void backdrop_wait(void)
{
    s_seen = host_ticks_ns();
    if (!s_thread || s_shown)
        return;
    host_mutex_lock(s_lock);
    s_waits = 1;
    while (s_on && !s_cannot && !s_done && s_name[0]) {
        const uint32_t gone = (uint32_t)((host_ticks_ns() - s_asked) / 1000000), most = s_age > 1 ? PATIENCE : FIRST_PATIENCE;
        if (check_on())                          /* its clock stands meanwhile, and its pictures are always the same */
            host_cond_wait(s_news, s_lock, 0xFFFFFFFFu);
        else if (gone >= most || host_cond_wait(s_news, s_lock, most - gone))
            break;
    }
    s_waits = 0;
    s_shown = 1;
    host_mutex_unlock(s_lock);
}

void backdrop_film(int plays) { s_film = plays; }

const backdrop_page *backdrop_look(uint64_t name, int *share)
{
    const backdrop_page *p = NULL;
    *share = 0;
    if (!s_thread || !s_on)
        return NULL;
    host_mutex_lock(s_lock);
    field *f = kept(s_name);                     /* not another's: many share a page, and each uses other tiles of it */
    for (int k = 0; f && k < f->drawn.pages && !p; k++)
        if (f->drawn.page[k].name == name)
            p = &f->drawn.page[k];
    if (p) {
        if (f->late && !f->since)
            f->since = gfx_ticks() | 1;
        *share = f->late ? (int)((gfx_ticks() - f->since) * (uint32_t)BACKDROP_ALL / COMES_IN) : BACKDROP_ALL;
        if (*share >= BACKDROP_ALL || *share < 0) {
            *share = BACKDROP_ALL;
            f->late = 0;
        }
    }
    host_mutex_unlock(s_lock);
    return *share ? p : NULL;
}
#endif

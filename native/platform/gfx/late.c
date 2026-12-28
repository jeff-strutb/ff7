/* late.c: finds out how late the player's buttons can be read.
 *
 * What is read as soon as the display takes a picture is old by a whole frame when the next one is seen, and older
 * still where a compositor stands between or pictures wait in a queue. So the game waits first and works last. How
 * late is safe depends on the machine, the window and the scene, and no system says it. It is found by trying: a
 * little later as long as every picture comes in time, earlier once one is missed.
 *
 * Where the display tells when each picture was seen, its beat is known. A picture is given away for a certain beat,
 * and what is looked for is `need`: how long before the beat the display wants to have it. The look is that and the
 * time of the work before the beat, so the game goes at the display's own pace and no queue can fill up. A picture
 * that was missed though others came in time that were given away later was not late: the system did something else for
 * a moment, and nothing follows from it unless it goes on.
 *
 * Elsewhere the look is set by the moment the display has taken a picture, which is a beat too, but not as good a one.
 *
 * FF7_LATE=0 looks at once, FF7_LATE_STATS=1 tells every second what was found. */
#include <stdio.h>
#include <stdlib.h>

#include "late.h"

enum { US = 1000, MS = 1000 * US,
       EVEN = 6,                                 /* frames without a miss before the next step */
       FIRST_REST = 600, LAST_REST = 38400,      /* frames that the place of a miss is kept away from */
       SETTLE = 12,                              /* frames until what was changed can be seen */
       ODD = 3, ODD_TIME = 120,                  /* so many misses without a reason in so many frames are one */
       SPARE = 1 * MS,
       WORKS = 64, SLOW = 3,                     /* the work is taken for as long as the third longest of so many frames */
       FRAMES = 16 };

static struct { uint64_t looked, due, given; } s_frame[FRAMES];
static unsigned s_frames;
static uint64_t s_interval, s_work;              /* s_work: what the work can be expected to take */
static uint64_t s_took[WORKS];
static unsigned s_tooks;
static uint64_t s_last, s_beat;                  /* the last look as planned; a moment at which a picture was seen */
static uint64_t s_told_to;                       /* the answer that late_look gave: later, when the display took nothing */
static int64_t s_need, s_least;                  /* the display's own time; it is not tried shorter than s_least */
static int64_t s_good;                           /* the least that was enough */
static int64_t s_where;                          /* s_need or s_delay at the last miss */
static int s_even, s_rest, s_resting, s_settle, s_known;
static int s_odd, s_odd_for, s_overs;            /* misses without a reason; pictures in a row that came a frame late */
static uint64_t s_turn, s_delay, s_most;         /* where the display does not tell; when it last took a picture */
static struct { int frames, odd, own, missed, moved; } s_told;

static void anew(uint64_t interval)
{
    s_interval = interval;
    s_work = s_beat = s_last = s_turn = s_delay = 0;
    s_most = interval;
    s_need = s_least = s_where = 0;
    s_good = INT64_MAX / 2;
    s_even = s_resting = s_settle = s_known = s_odd = s_overs = 0;
    s_rest = FIRST_REST;
}

void late_given(uint64_t looked, uint64_t now)
{
    uint64_t took = now - (s_told_to && s_told_to < looked ? s_told_to : looked);       /* with what it overslept */
    uint64_t most[SLOW] = { 0 };
    int i, j, k;
    s_frame[s_frames % FRAMES].looked = looked;
    s_frame[s_frames++ % FRAMES].given = now;
    s_frame[s_frames % FRAMES].due = 0;
    s_took[s_tooks++ % WORKS] = took;            /* (a slow frame now and then is a door that opens, a menu) */
    for (i = 0; i < WORKS; i++)
        for (k = 0; k < SLOW; k++)
            if (s_took[i] > most[k]) {
                for (j = SLOW - 1; j > k; j--)
                    most[j] = most[j - 1];
                most[k] = s_took[i];
                break;
            }
    s_work = most[SLOW - 1] < s_interval ? most[SLOW - 1] : s_interval;
}

/* 1: the next step can be tried */
static int even(void)
{
    if (s_resting)
        s_resting--;
    if (++s_even < EVEN)
        return 0;
    s_even = 0;
    return 1;
}

static void missed(int64_t where)
{
    const int64_t apart = where - s_where;
    s_rest = apart > MS || apart < -MS ? FIRST_REST : s_rest * 4 < LAST_REST ? s_rest * 4 : LAST_REST;
    s_where = where;
    s_even = 0;
    s_resting = s_rest;
    s_told.missed++;
}

/* the display does not tell: a picture was missed when it took this one too late */
static uint64_t by_turns(uint64_t now)
{
    uint64_t gap = s_turn ? now - s_turn : 0, room;
    s_turn = now;
    if (gap > s_interval * 5)                    /* it loaded, or was away */
        s_even = 0;
    else if (gap > s_interval * 3 / 2) {
        if (s_delay && s_odd_for) {   /* (one alone means nothing) */
            missed((int64_t)s_delay);
            s_most = s_delay = s_delay > 1500 * US ? s_delay - 1500 * US : 0;
        }
        s_odd_for = ODD_TIME;
    } else if (even()) {
        s_delay += 500 * US;
        if (!s_resting)
            s_most += 500 * US;
    }
    if (s_odd_for)
        s_odd_for--;
    if (s_delay > s_most)
        s_delay = s_most;
    room = s_interval > s_work + 2 * MS ? s_interval - s_work - 2 * MS : 0;
    return s_told_to = s_last = now + (s_delay < room ? s_delay : room);
}

/* A picture was seen: what follows from it. Returns 1 when a frame is to be left out. */
static int learn(uint64_t shown, uint64_t age)
{
    const uint64_t looked = shown - age;
    const int64_t step = (int64_t)s_interval;
    int64_t over, had;
    int i, at = -1;
    for (i = 0; i < FRAMES; i++) {
        const int64_t d = (int64_t)(s_frame[i].looked - looked);
        if (s_frame[i].due && d < MS && d > -MS)
            at = i;
    }
    if (at < 0)
        return 0;
    over = (int64_t)(shown - s_frame[at].due);
    had = (int64_t)(s_frame[at].due - s_frame[at].given);
    if (over < -step / 2) {                      /* sooner than it was to */
        s_need -= step;
        s_least = s_need;
        s_good -= step;
        s_settle = SETTLE;
    } else if (over <= step / 2) {
        s_overs = 0;
        if (had < s_good)
            s_good = had;
        if (even()) {
            const int64_t by = s_need > step ? MS : 500 * US;       /* (with pictures in the queue there is no danger) */
            if (!s_resting)
                s_least = s_need - by;
            s_need = s_need - by > s_least ? s_need - by : s_least;
        }
    } else if (++s_overs == 1) {                 /* a frame later than it was to */
        if (had < s_need - MS)
            s_told.own++;                        /* it was given away too late: the work took longer than ever */
        else if (had > s_good + MS) {
            s_told.odd++;
            if (!s_odd++)
                s_odd_for = ODD_TIME;
            if (s_odd >= ODD) {                  /* the display is another, or in another mode */
                s_need += 3 * MS;
                s_least = s_good = s_need;
                s_resting = s_rest = FIRST_REST;
                s_odd = 0;
                s_told.moved++;
            }
        } else {
            missed(s_need);
            s_need = (had > s_need ? had : s_need) + MS;
            s_least = s_good = s_need;
        }
    } else if (s_overs > 3) {                    /* and so do all since: one too many is in the queue */
        s_overs = 0;
        s_settle = SETTLE;
        if (s_odd) {
            s_need += MS;
            s_least = s_good = s_need;
        }
        return 1;
    }
    return 0;
}

static void tell(void)
{
    static int s_tells = -1;
    if (s_tells < 0)
        s_tells = getenv("FF7_LATE_STATS") != 0;
    if (!s_tells || (uint64_t)++s_told.frames * s_interval < 1000000000u)
        return;
    fprintf(stderr, "late: look %.1f ms before; the display needs %.1f (%.1f was enough), the work %.1f; missed: %d too late, "
            "%d by the work, %d for no reason; %d times moved; resting %d\n", (double)(s_need + SPARE + (int64_t)s_work) / 1e6,
            (double)s_need / 1e6, (double)s_good / 1e6, (double)s_work / 1e6, s_told.missed, s_told.own, s_told.odd, s_told.moved, s_resting);
    s_told.frames = s_told.missed = s_told.own = s_told.odd = s_told.moved = 0;
}

uint64_t late_look(uint64_t now, uint64_t interval, uint64_t shown, uint64_t age)
{
    static int s_on = -1;
    int64_t lead;
    uint64_t look, phase, at, skip = 0;
    if (s_on < 0) {
        const char *e = getenv("FF7_LATE");
        s_on = !e || atoi(e);
    }
    if (!s_on)
        return now;
    if (interval != s_interval)                  /* another display */
        anew(interval);
    tell();
    if (shown) {
        s_beat = shown;
        if (s_known < SETTLE && ++s_known == SETTLE) {
            s_need = (int64_t)age - (int64_t)s_work - SPARE;     /* as it is without any wait */
            s_settle = SETTLE;
        }
    }
    if (s_known < SETTLE)
        return s_beat ? (s_told_to = s_last = now) : by_turns(now);
    if (now > s_last + interval * 5)             /* it loaded, or was away: what is seen next is no measure */
        s_settle = SETTLE;
    if (s_odd_for && !--s_odd_for)
        s_odd = 0;
    if (s_settle)
        s_settle--;
    else if (shown && learn(shown, age))
        skip = interval;
    lead = s_need + SPARE + (int64_t)s_work;
    if (lead < 0)
        lead = 0;
    /* the first look of the display's beat that is half a frame or more after the last */
    look = s_last + interval / 2 + skip;
    if (look < now - (now > interval / 2 ? interval / 2 : now))
        look = now - interval / 2;
    phase = (s_beat + interval * 64 - (uint64_t)lead % interval) % interval;
    at = look % interval;
    look += phase >= at ? phase - at : interval - at + phase;
    s_last = look;
    s_frame[s_frames % FRAMES].due = look + (uint64_t)lead;
    return s_told_to = look > now ? look : now;
}

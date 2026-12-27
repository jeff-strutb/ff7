/* scene_tick.cpp: the four ticks of a step of the battle's scene (include/scene_tick.h). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "battle_lens.h"
#include "game.h"
#include "scene_tick.h"

extern "C" uint32_t os_rand_state(void);         /* os/crt.cpp */
extern "C" void os_rand_set(uint32_t seed);

KEPT int sceneTick;
int sceneQuarter, sceneBetween, creatureNextFrame;

enum { ACTORS = 10, STAGE_NODES = 10, TASK_SIZE = 32 };

static int way(int from, int to) { return WayNow(from, to); }
static int turn_way(int from, int to) { return ((to - from) << 20) >> 20; }

/* ---- the tasks ------------------------------------------------------------------------------------
 * Every task that has run on the beat, in that order, as it was when it drew and as it was at its end. One that ended
 * on the beat is seen until the next one, though its slot may have another task by then. */
struct Task { int routine; uint32_t seed; s16 slot; u8 list, drew; char drawn[TASK_SIZE], after[TASK_SIZE]; };
enum { TASKS = 320 };
static KEPT Task s_task[TASKS];
static KEPT int s_tasks;
static Task *s_now;                              /* the one that runs */

static char *task_at(int list, int slot)
{
    return list == SCENE_EFFECTS ? (char *)&effectTasks[slot] : (char *)&drawTasks[slot];
}

/* These have no part of the picture that moves, or move an actor, which goes its way by itself. The original did
 * not write them to be run while nothing moves on, so between two beats they are left out. */
typedef void (*Routine)(void);
#define BEAT_ONLY(name) (Routine)name,
static const Routine s_beat_only[] = {
#include "scene_beat_only.h"
};
#undef BEAT_ONLY

static int is_beat_only(int routine)
{
    static int s_ref[sizeof s_beat_only / sizeof *s_beat_only];
    const int count = sizeof s_beat_only / sizeof *s_beat_only;
    int low = 0, high = count, i, k;
    if (!s_ref[0])                               /* sorted by address */
        for (i = 0; i < count; i++) {
            int at = REF(s_beat_only[i]);
            for (k = i; k > 0 && s_ref[k - 1] > at; k--)
                s_ref[k] = s_ref[k - 1];
            s_ref[k] = at;
        }
    while (low < high) {
        i = (low + high) / 2;
        if (s_ref[i] < routine)
            low = i + 1;
        else
            high = i;
    }
    return low < count && s_ref[low] == routine;
}

static const char *report_file(void);
static void begin_look(void);
static void begin_even(int list, int slot, int routine);
static void end_look(void);
static void put_back(void);

void ForgetSceneTasks(int list)
{
    int i, n = 0;
    for (i = 0; i < s_tasks; i++)
        if (s_task[i].list != list)
            s_task[n++] = s_task[i];
    s_tasks = n;
}

void BeginSceneTask(int list, int slot)
{
    int routine = list == SCENE_EFFECTS ? effectTaskRoutines[slot] : drawTaskRoutines[slot];
    s_now = 0;
    if (s_tasks == TASKS || is_beat_only(routine))
        return;
    s_now = &s_task[s_tasks++];
    s_now->routine = routine;
    s_now->list = (u8)list;
    s_now->slot = (s16)slot;
    s_now->drew = 0;
    s_now->seed = os_rand_state();
    begin_even(list, slot, routine);
    if (report_file())
        begin_look();
}

/* For checks: FF7_SCENE=file tells of each task how it is seen between the beats, with a camera that stands still
 * there: in how many steps it drew, how many drawings a tick has on the beat and between, and in how much of the
 * ticks between they were just those of the beat. leaps: the first tick showed something else than the beat, and the
 * two after it the same again: a variable that has gone a whole step on already. */
struct Report { int routine, steps, beat, between, same, looks, leaps; };
static Report s_report[2000];
static int s_reports;

static void write_report(void);
static const char *report_file(void)
{
    static const char *s_name;
    static int s_known;
    if (!s_known) {
        s_known = 1;
        s_name = getenv("FF7_SCENE");
        if (s_name)
            atexit(write_report);
    }
    return s_name;
}

static Report *report_of(int routine)
{
    int i;
    for (i = 0; i < s_reports && s_report[i].routine != routine; i++)
        ;
    if (i == s_reports && s_reports < 2000)
        s_report[s_reports++].routine = routine;
    return &s_report[i < 2000 ? i : 0];
}

static void write_report(void)
{
    FILE *f = s_reports ? fopen(report_file(), "w") : 0;
    int i;
    if (!f)
        return;
    for (i = 0; i < s_reports; i++) {
        const Report *p = &s_report[i];
        fprintf(f, "%s steps %d beat %.1f between %.1f same %d of %d leaps %d\n", TraceName(p->routine), p->steps, p->steps ? (double)p->beat / p->steps : 0.0,
                p->looks ? (double)p->between / p->looks : 0.0, p->same, p->looks, p->leaps);
    }
    fclose(f);
}

static struct Seen { uint32_t sum; int count; } s_seen[TASKS];

/* FF7_EVEN=file: with the camera moving, how evenly what a task draws goes from one step to the next. Each number of
 * each drawing is held against the straight way from the beat to the next beat. off: steps in which the numbers that
 * changed lay far from it on the whole (they stood still, went at once, or came late); over: steps in which they
 * went past their end or the wrong way. FF7_EVEN_SHOW=Routine writes the numbers of such steps to the log. */
enum { NUMBERS = 160, SLOTS = 256 };
struct Path { int routine, count[SCENE_TICKS]; float v[SCENE_TICKS][NUMBERS]; };
static Path s_path[SCENE_LISTS][SLOTS], s_before[SCENE_LISTS][SLOTS];
struct Even { int routine, steps, off, over; };
static Even s_even[2000];
static int s_evens;

static void write_even(void)
{
    FILE *f = fopen(getenv("FF7_EVEN"), "w");
    int i;
    for (i = 0; f && i < s_evens; i++)
        fprintf(f, "%s steps %d off %d over %d\n", TraceName(s_even[i].routine), s_even[i].steps, s_even[i].off, s_even[i].over);
    if (f)
        fclose(f);
}

static int is_even_on(void)
{
    static int s_known, s_on;
    if (!s_known) {
        s_known = 1;
        s_on = getenv("FF7_EVEN") != 0;
        if (s_on)
            atexit(write_even);
    }
    return s_on;
}

static void begin_even(int list, int slot, int routine)
{
    if (!is_even_on())
        return;
    s_before[list][slot] = s_path[list][slot];   /* the last step, until the beat has been held against it */
    s_path[list][slot].routine = routine;
    memset(s_path[list][slot].count, 0, sizeof s_path[list][slot].count);
}

static void note_numbers(const void *what, int size)
{
    Path *p = &s_path[s_now->list][s_now->slot];
    float *v = p->v[sceneTick];
    int n = p->count[sceneTick], i;
    if (size == 30)                              /* a matrix: its place is told, its turn is in 4096ths */
        for (i = 0; i < 12 && n < NUMBERS; i++)
            v[n++] = i < 9 ? (float)((const s16 *)what)[i] / 40.96f : (float)*(const int *)((const char *)what + 18 + (i - 9) * 4) / 10.f;
    else if (size == 16) {                       /* a corner of the picture */
        const float *c = (const float *)what;
        for (i = 0; i < 2 && n < NUMBERS; i++)
            v[n++] = c[3] > 1.f && c[i] > -2000.f * c[3] && c[i] < 2000.f * c[3] ? c[i] / c[3] : 0.f;
    } else
        for (i = 0; i < size && i < 4 && n < NUMBERS; i++)      /* a colour */
            v[n++] = (float)((const u8 *)what)[i];
    p->count[sceneTick] = n;
}

/* the beat has drawn it again: how was the way here */
static void look_even(int list, int slot)
{
    const Path *p = &s_before[list][slot];
    const float *now = s_path[list][slot].v[0];
    const int count = s_path[list][slot].count[0], routine = s_path[list][slot].routine;
    const char *show = getenv("FF7_EVEN_SHOW");
    int i, k, changed = 0, off = 0, over = 0, shown = 0;
    Even *e;
    if (p->routine != routine || !count)
        return;
    for (i = 0; i < SCENE_TICKS; i++)
        if (p->count[i] != count)
            return;
    if (show && !strstr(TraceName(routine), show))
        show = 0;
    for (i = 0; i < count; i++) {
        const float from = p->v[0][i], way = now[i] - from, size = way < 0 ? -way : way;
        float worst = 0, past = 0;
        for (k = 1; k < SCENE_TICKS; k++) {
            const float at = p->v[k][i] - from, miss = at - way * (float)k * .25f, m = miss < 0 ? -miss : miss;
            const float o = way < 0 ? (at > 0 ? at : way - at) : (at < 0 ? -at : at - way);
            if (m > worst)
                worst = m;
            if (o > past)
                past = o;
        }
        if (size < 4.f && worst < 4.f)
            continue;
        changed++;
        off += worst > .6f * size;
        over += past > .3f * size + 2.f;
        if (show && worst > .6f * size && shown++ < 8)
            fprintf(stderr, "even: %s slot %d number %d: %.1f %.1f %.1f %.1f then %.1f%s\n", show, slot, i, from, p->v[1][i], p->v[2][i], p->v[3][i], now[i],
                    past > .3f * size + 2.f ? " over" : "");
    }
    for (i = 0; i < s_evens && s_even[i].routine != routine; i++)
        ;
    if (i == s_evens) {
        if (s_evens == 2000)
            return;
        s_even[s_evens++].routine = routine;
    }
    e = &s_even[i];
    e->steps++;
    e->off += off * 3 > changed && changed;
    e->over += over * 3 > changed && changed;
}

static void begin_look(void) { s_seen[s_now - s_task] = { 2166136261u, 0 }; }

static void end_look(void)
{
    static Seen s_beat[TASKS], s_last[TASKS][2];
    const int i = (int)(s_now - s_task);
    Report *p;
    if (is_even_on())
        return;
    p = report_of(s_now->routine);
    if (!sceneBetween) {
        s_beat[i] = s_seen[i];
        p->steps += s_seen[i].count > 0;
        p->beat += s_seen[i].count;
        return;
    }
    p->looks++;
    p->between += s_seen[i].count;
    p->same += s_seen[i].count == s_beat[i].count && s_seen[i].sum == s_beat[i].sum;
    if (sceneQuarter == 3)
        p->leaps += s_seen[i].count && s_seen[i].sum != s_beat[i].sum && s_seen[i].sum == s_last[i][0].sum && s_seen[i].sum == s_last[i][1].sum;
    else if (sceneQuarter)
        s_last[i][sceneQuarter - 1] = s_seen[i];
}

void SceneDraws(const void *what, int size)
{
    if (s_now && what && is_even_on())
        note_numbers(what, size);
    else if (s_now && report_file()) {
        const unsigned char *b = (const unsigned char *)what;
        Seen *k = &s_seen[s_now - s_task];
        k->count += what != 0;
        while (b && size-- > 0)
            k->sum = (k->sum ^ *b++) * 16777619u;
    }
    if (s_now && !sceneBetween && !s_now->drew) {
        s_now->drew = 1;
        memcpy(s_now->drawn, task_at(s_now->list, s_now->slot), TASK_SIZE);
    }
}

void EndSceneTask(int list, int slot)
{
    if (!s_now)
        return;
    if (report_file())
        end_look();
    if (is_even_on())
        look_even(list, slot);
    memcpy(s_now->after, task_at(list, slot), TASK_SIZE);
    if (!s_now->drew)
        s_tasks--;                               /* it had nothing to show */
    s_now = 0;
}

void RunTasksBetween(int list)
{
    int i;
    s16 *current = list == SCENE_EFFECTS ? &currentEffectTask : &currentDrawTask;
    for (i = 0; i < s_tasks; i++) {
        char kept[TASK_SIZE], *task;
        if (s_task[i].list != list)
            continue;
        s_now = &s_task[i];
        task = task_at(list, s_now->slot);
        memcpy(kept, task, TASK_SIZE);
        memcpy(task, s_now->drawn, TASK_SIZE);
        *current = s_now->slot;
        os_rand_set(s_now->seed);                /* it rolls what it rolled on the beat */
        if (report_file())
            begin_look();
        AT(Routine, s_now->routine)();
        if (report_file())
            end_look();
        put_back();
        memcpy(task, kept, TASK_SIZE);
    }
    *current = 0;
    s_now = 0;
}

/* where in the running task a number lies; -1: not in it */
static long field_at(const void *field)
{
    long at = s_now ? (long)((const char *)field - task_at(s_now->list, s_now->slot)) : -1;
    return at >= 0 && at < TASK_SIZE ? at : -1;
}

/* What the ticks between have moved, to be put back. The variables of the effects are noted on the beat as they are
 * when they are drawn. */
enum { MOVES = 4096 };
struct Move { int at, value, size; };
static KEPT Move s_drawn[MOVES];                 /* found by the address */
static Move s_back[MOVES];
static int s_backs;

static Move *drawn_of(int at)
{
    int i = (int)((uint32_t)at * 2654435761u >> 20), n;
    for (n = 0; n < MOVES; n++, i = (i + 1) % MOVES)
        if (!s_drawn[i].at || s_drawn[i].at == at)
            return &s_drawn[i];
    return 0;
}

template <class T> static void move(T *value, int turns)
{
    const long at = field_at(value);
    int from, to;
    if (at < 0) {
        Move *m = drawn_of(REF(value));
        if (!m)
            return;
        if (!sceneBetween) {
            m->at = REF(value);
            m->value = *value;
            return;
        }
        if (!sceneQuarter || !m->at || s_backs == MOVES)
            return;
        from = m->value;
        to = *value;
        s_back[s_backs++] = { REF(value), to, (int)sizeof(T) };
        *value = (T)(turns ? TurnNow(from, to) : WayNow(from, to));
        return;
    }
    if (!sceneQuarter)
        return;
    from = *value;                               /* the task is as it was drawn */
    to = *(const T *)(s_now->after + at);
    *value = (T)(turns ? TurnNow(from, to) : WayNow(from, to));
}
void SceneMove(s16 *value, int turns) { move(value, turns); }
void SceneMove(int *value, int turns) { move(value, turns); }
void SceneMove(u8 *value, int turns) { move(value, turns); }

/* whole blocks: the parts of an effect that end and begin anew in the same step */
enum { BLOCKS = 32, BLOCK_BYTES = 0x40000 };
struct Block { int at, size, place; };
static KEPT Block s_block[BLOCKS];
static KEPT int s_blocks, s_block_bytes;
static KEPT u8 s_block_drawn[BLOCK_BYTES];
static u8 s_block_after[BLOCK_BYTES];
static u32 s_block_in;                           /* which are in their places as they were drawn */

void SceneKeeps(void *block, int size)
{
    int i;
    for (i = 0; i < s_blocks && s_block[i].at != REF(block); i++)
        ;
    if (!sceneBetween) {
        if (i == s_blocks) {
            if (i == BLOCKS || s_block_bytes + size > BLOCK_BYTES)
                return;
            s_block[s_blocks++] = { REF(block), size, s_block_bytes };
            s_block_bytes += size;
            memcpy(s_block_drawn + s_block[i].place, block, (size_t)size);
        }
        return;
    }
    if (i == s_blocks || s_block_in >> i & 1)
        return;
    s_block_in |= 1u << i;
    memcpy(s_block_after + s_block[i].place, block, (size_t)s_block[i].size);
    memcpy(block, s_block_drawn + s_block[i].place, (size_t)s_block[i].size);
}

static void put_back(void)
{
    int i;
    for (i = 0; s_block_in; i++, s_block_in >>= 1)
        if (s_block_in & 1)
            memcpy(AT(void *, s_block[i].at), s_block_after + s_block[i].place, (size_t)s_block[i].size);
    while (s_backs) {
        const Move *m = &s_back[--s_backs];
        void *p = AT(void *, m->at);
        if (m->size == 1)
            *(u8 *)p = (u8)m->value;
        else if (m->size == 2)
            *(s16 *)p = (s16)m->value;
        else
            *(int *)p = m->value;
    }
}

/* ---- the actors ------------------------------------------------------------------------------------ */
struct Look {
    s16 x, y, z, turnX, turnY, turnZ, transparency, scale, red, green, blue, ownX, ownY, ownZ, shadowX, shadowZ;
    float effectTurnX, effectTurnY, effectTurnZ, effectShiftY;
};
struct Pose { int limitSet, number, frame, eighths, isBlended; };
static KEPT struct { Look drawn, next; Pose pose, nextPose; int here, hidden; ref<ref<u8>> scripts; } s_actor[ACTORS];
static int s_posed = -1;

static void read_look(int actor, Look *l)
{
    const ActorState *a = &battleActorStates[actor];
    const ActorLookEntry *k = &actorLooks[actor];
    *l = { a->x, a->y, a->z, a->turnX, a->turnY, a->turnZ, a->transparency, a->scale, a->red, a->green, a->blue,
           k->scaleX, k->scaleY, k->scaleZ, (s16)a->shadowScaleX, (s16)a->shadowScaleZ,
           a->vertexTurnX, a->vertexTurnY, a->vertexTurnZ, a->vertexShiftY };
}

static int shade(int from, int to)
{
    int v = way(from, to);
    return v < 0 ? 0 : v > 255 ? 255 : v;
}

static void show_look(int actor)
{
    ActorState *a = &battleActorStates[actor];
    ActorLookEntry *k = &actorLooks[actor];
    const Look *f = &s_actor[actor].drawn, *t = &s_actor[actor].next;
    a->displayFlags = (a->displayFlags & ~(2 | 4)) | s_actor[actor].hidden;      /* seen or not as on the beat */
    a->x = (s16)way(f->x, t->x);
    a->y = (s16)way(f->y, t->y);
    a->z = (s16)way(f->z, t->z);
    a->turnX = (s16)TurnNow(f->turnX, t->turnX);
    a->turnY = (s16)TurnNow(f->turnY, t->turnY);
    a->turnZ = (s16)TurnNow(f->turnZ, t->turnZ);
    a->transparency = (s16)way(f->transparency, t->transparency);
    a->scale = (s16)way(f->scale, t->scale);
    a->red = (u8)shade(f->red, t->red);
    a->green = (u8)shade(f->green, t->green);
    a->blue = (u8)shade(f->blue, t->blue);
    k->scaleX = (s16)way(f->ownX, t->ownX);
    k->scaleY = (s16)way(f->ownY, t->ownY);
    k->scaleZ = (s16)way(f->ownZ, t->ownZ);
    a->shadowScaleX = (u16)way((u16)f->shadowX, (u16)t->shadowX);
    a->shadowScaleZ = (u16)way((u16)f->shadowZ, (u16)t->shadowZ);
    a->vertexTurnX = WayNowF(f->effectTurnX, t->effectTurnX);
    a->vertexTurnY = WayNowF(f->effectTurnY, t->effectTurnY);
    a->vertexTurnZ = WayNowF(f->effectTurnZ, t->effectTurnZ);
    a->vertexShiftY = WayNowF(f->effectShiftY, t->effectShiftY);
}

void KeepActorDrawn(int actor)
{
    if (sceneBetween || actor < 0 || actor >= ACTORS)
        return;
    s_actor[actor].here = 1;
    s_actor[actor].hidden = battleActorStates[actor].displayFlags & (2 | 4);
    read_look(actor, &s_actor[actor].drawn);
    s_actor[actor].pose = { battleActorStates[actor].weaponAnimationSet, battleActorStates[actor].animationIndex, battleActorStates[actor].animationFrame };
}

void KeepActorScripts(int actor, ref<u8> *scripts) { s_actor[actor].scripts = scripts; }

/* ---- the pose a script goes on with ---- */
static SkeletonAnimation *animation_of(int model, int limitSet, int number)
{
    const char *m = AT(const char *, model);
    int count, list;
    if (!model || number < 0)
        return 0;
    count = *(const int *)(m + (limitSet ? 16 : 8));
    list = *(const int *)(m + (limitSet ? 20 : 12));
    return number < count && list ? AT(SkeletonAnimation *, AT(const int *, list)[number]) : 0;
}

/* How many bytes follow a command of an actor's script (RunActorScript), from 0x8E on; X: the way of the script is not
 * known before it runs, or it does not go on. */
enum { X = -1 };
static const s8 s_bytes[0x100 - 0x8E] = {
    /* 8E */ 0, 0,
    /* 90 */ 3, 1, 0, 0, 5, 0, 2, 2, 1, 6, 4, 0, 0, 1, X, 0,
    /* A0 */ 1, 2, X, 0, 0, 0, 0, X, 2, X, 0, 4, 1, 5, 0, 1,
    /* B0 */ 0, 0, 0, X, 0, 11, X, 0, 0, 1, 2, X, 1, 4, 1, 2,
    /* C0 */ X, X, 1, 0, 3, 0, 1, 3, 5, 0, X, 8, 1, X, X, 8,
    /* D0 */ 3, 5, X, X, 3, 8, 1, 2, 3, X, 1, 4, 3, 2, 2, 0,
    /* E0 */ 0, 0, 0, 0, 0, 0, 0, 1, 0, 3, 0, X, X, 0, X, X,
    /* F0 */ 0, X, 0, X, 1, 1, 0, 1, 1, 0, 0, 4, 0, 6, X, X };

/* the place in a script after the first command of this kind; the game too looks for the byte only */
static int after(const u8 *script, int place, int op)
{
    int i;
    for (i = 0; i < 256; i++)
        if (script[place++ & 0xff] == op)
            break;
    return place;
}

/* the animation the script of an actor whose animation has ended goes on with; -1: it stays in its pose */
static int next_animation(int actor, int *runs)
{
    const ActorState *a = &battleActorStates[actor];
    const ref<u8> *scripts = s_actor[actor].scripts;
    int action = a->actionScript, place = a->requestFlags & 1 ? 0 : a->scriptPosition, wait = a->requestFlags & 1 ? 0 : a->scriptWait, i;
    const u8 *script;

    if (!scripts)
        return -1;
    switch (action) {
    case 0x2e: script = (const u8 *)takeHitScript; break;
    case 0x2f: script = (const u8 *)dieAtOnceScript; break;
    case 0x30: script = (const u8 *)turnHomeScript; break;
    case 0x31: script = (const u8 *)stepToBackRowScript; break;
    case 0x32: script = (const u8 *)stepToFrontRowScript; break;
    case 0x34: script = (const u8 *)effectOnlyScript; break;
    case 0x35: script = (const u8 *)standWithAuraScript; break;
    case 0x36: script = (const u8 *)approachWithAuraScriptC; break;
    case 0x37: script = (const u8 *)approachWithAuraScriptB; break;
    case 0x38: script = (const u8 *)approachWithAuraScriptA; break;
    case 0x39: script = (const u8 *)fadeInScript; break;
    case 0x3a: script = (const u8 *)emptyScriptA; break;
    case 0x3b: script = (const u8 *)emptyScriptB; break;
    default: script = scripts[action];
    }
    for (i = 0; i < 64 && script; i++) {
        int op = script[place++ & 0xff], bytes;
        if (op < 0x8E)
            return op;
        bytes = s_bytes[op - 0x8E];
        switch (op) {
        case 0xF4:
            wait = script[place & 0xff];
            break;
        case 0xC5:
            wait = actorFadeFrames;
            break;
        case 0xF3:                               /* waits, without a new pose */
            if (wait)
                return -1;
            bytes = 0;
            break;
        case 0xA7: case 0xB6:                    /* goes on with another animation where this one was */
            *runs += actorLooks[actor].framesRun;
            return script[place & 0xff];
        case 0xA9:                               /* the idle one, begun at another place for each actor */
            *runs += idleStartSkip + 3 & 0xf;
            return script[place + 1 & 0xff];
        case 0xC1:                               /* again from the mark on */
            place = after(script, 0, 0xC9);
            bytes = 0;
            break;
        case 0xCA:
            if (effectLoadRunning)
                place = after(script, 0, 0xC9);
            bytes = 0;
            break;
        case 0xB3:
            if (actorLooks[actor].statuses & 0x1000)
                place = after(script, place, 0xB2);
            bytes = 0;
            break;
        case 0xCE:
            if (actor >= 4)
                place = after(script, place, 0xCD);
            bytes = 0;
            break;
        case 0xEB: case 0xEC:                    /* waits for the effect's pictures */
            if (effectLoadRunning)
                return -1;
            bytes = 0;
            break;
        case 0xFE:                               /* from the start */
            if (wait || script[place & 0xff] != 0xC0)
                return -1;
            /* fall through */
        case 0xEE: case 0xFF:                    /* back to the idle one */
            if (op != 0xFE && shownActors[actor].idleAnimation == action)
                return -1;
            script = scripts[op == 0xFE ? actorIdleAnimations[actor] : (int)shownActors[actor].idleAnimation];
            place = wait = bytes = 0;
        }
        if (bytes < 0)
            return -1;
        place += bytes;
    }
    return -1;
}

static void find_next_pose(int actor)
{
    const ActorState *a = &battleActorStates[actor];
    const ActorLookEntry *k = &actorLooks[actor];
    Pose *now = &s_actor[actor].pose, *next = &s_actor[actor].nextPose;
    SkeletonAnimation *animation;
    int runs = 1, number, frame, isSlow = 0;

    *next = *now;
    now->eighths = 0;
    if (k->flags & 2 || a->displayFlags & (actor > 3 ? 0x42 : 2))
        return;
    if (a->actionScript == actorIdleAnimations[actor])
        switch ((s8)k->speedState) {
        case 1: runs = 2; break;
        case 2: isSlow = 1; break;               /* a frame lasts two steps: half of the way in each */
        case 3: runs = 0; break;
        }
    if (a->animationEnded || a->requestFlags & 1) {
        if (!runs || (number = next_animation(actor, &runs)) < 0)
            return;
        frame = runs - 1;
    } else {
        number = a->requestedAnimation;
        frame = a->nextFrame + runs - 1;
        if (!runs)
            return;
    }
    next->limitSet = IsWeaponSetAnimation(actor, number) ? 1 : 0;
    next->number = next->limitSet ? number - 44 : number;
    animation = animation_of(a->model, next->limitSet, next->number);
    if (!animation) {
        *next = *now;
        return;
    }
    next->frame = frame < animation->frameCount ? frame : animation->frameCount - 1;
    if (isSlow)                                  /* the frame changes when the count is odd */
        now->eighths = battleFrameCounter & 1 ? 1 : 2;
}

/* one of several creatures of the same model; the effect says with which frame each goes on */
enum { CREATURE = ACTORS };
static Pose s_creature, s_creature_next;

void PoseOfActor(int actor) { s_posed = actor; }

void PoseOfCreature(int frame, int next)
{
    s_posed = CREATURE;
    s_creature = { 0, 0, frame, 0, 0 };
    s_creature_next = { 0, 0, next, 0, 0 };
}

int KeepsSilent(void)
{
    if (sceneBetween)
        LogText("[BATTLE] a sound between two steps\n");
    return sceneBetween;
}

static float angle_way(float from, float to)
{
    float w = fmodf(to - from, 360.0f);
    return w > 180.0f ? w - 360.0f : w < -180.0f ? w + 360.0f : w;
}

/* Three angles on the way between two others. The same turn can be written with other angles: the two outer ones half
 * a turn on and the middle one mirrored. The nearer way is taken. */
static void between_angles(const float *a, const float *b, const s8 *order, float part, float *out)
{
    float straight[3], other[3], sum = 0, other_sum = 0;
    int i;
    for (i = 0; i < 3; i++) {
        straight[i] = angle_way(a[i], b[i]);
        other[i] = angle_way(a[i], i == order[1] ? 180.0f - b[i] : b[i] + 180.0f);
        sum += fabsf(straight[i]);
        other_sum += fabsf(other[i]);
    }
    for (i = 0; i < 3; i++)
        out[i] = a[i] + (sum <= other_sum ? straight[i] : other[i]) * part;
}

/* the pose between the one an actor or its weapon was drawn in and the next one; *frame is its place in the result */
SkeletonAnimation *PoseBetween(int limitSet, int number, int *frame, int model, SkeletonAnimation *animation)
{
    enum { BONES = 128, FAR = 450 };             /* a root that is put elsewhere, not moved: the actor's place makes up for it */
    static SkeletonAnimation made;
    static AnimationFrame place;
    static float numbers[(BONES + 2) * 3];
    const Pose *now, *next;
    SkeletonAnimation *other;
    float part;
    int i, shift, to;

    if (s_posed < 0 || !animation || animation->hasMatrices || animation->boneCount > BONES)
        return animation;
    now = s_posed == CREATURE ? &s_creature : &s_actor[s_posed].pose;
    next = s_posed == CREATURE ? &s_creature_next : &s_actor[s_posed].nextPose;
    part = (float)sceneQuarter * 0.25f;
    if (now->eighths && sceneBetween)
        part = part * 0.5f + (now->eighths == 2 ? 0.5f : 0.0f);
    if (part == 0 || !sceneBetween || now->limitSet != limitSet || *frame != now->frame)
        return animation;
    /* the weapon's animations lie so much further on than the body's */
    shift = number - now->number;
    if (shift && now->limitSet != next->limitSet && shift != 16)
        shift = next->limitSet ? 8 : 52;
    other = animation_of(model, next->limitSet, next->number + shift);
    to = next->frame;
    if (!other || other->hasMatrices || other->boneCount != animation->boneCount || other->axisOrder != animation->axisOrder
        || *frame < 0 || *frame >= animation->frameCount || to < 0 || to >= other->frameCount || (other == animation && to == *frame))
        return animation;
    const AnimationFrame *a = animation->frames + *frame, *b = other->frames + to;
    const s8 *order = (const s8 *)&animation->axisOrder;
    const float *ra = AT(const float *, a->root), *rb = AT(const float *, b->root);
    if (other != animation && fabsf(ra[3] - rb[3]) + fabsf(ra[4] - rb[4]) + fabsf(ra[5] - rb[5]) > FAR)
        return animation;
    made = *animation;
    made.frameCount = 1;
    made.frames = &place;
    between_angles(ra, rb, order, part, numbers);
    for (i = 3; i < 6; i++)
        numbers[i] = ra[i] + (rb[i] - ra[i]) * part;
    for (i = 0; i < animation->boneCount; i++)
        between_angles(AT(const float *, a->boneAngles) + i * 3, AT(const float *, b->boneAngles) + i * 3, order, part, numbers + 6 + i * 3);
    place.root = REF(numbers);
    place.boneAngles = REF(numbers + 6);
    *frame = 0;
    return &made;
}

/* ---- the stage -------------------------------------------------------------------------------------- */
struct Node { s16 turnX, turnY, turnZ, x, y, z; };
static KEPT struct { Node from, to; } s_stage[STAGE_NODES];
static KEPT struct { u8 red, green, blue; s16 fade; int hidden; } s_stage_look;

static void read_node(int i, Node *n)
{
    const StageNodeTurnEntry *e = &stageNodeTurns[i];
    *n = { e->turnX, e->turnY, e->turnZ, e->x, e->y, e->z };
}

/* done: 0 before the stage is drawn on the beat, 1 after it */
void KeepStageDrawn(int done)
{
    enum { WRAPS = 5000, LANDSCAPE = 1000, RISE = 100 };      /* what DrawBattleStage moves the nodes by */
    int i, kind = GetStageHeader((int *)battleResources)->stageKind;
    if (sceneBetween)
        return;
    if (!done)
        s_stage_look = { (u8)stageColourRed, (u8)stageColourGreen, (u8)stageColourBlue, (s16)stageFadeLevel, (int)stageHideFlags };
    for (i = 0; i < STAGE_NODES; i++) {
        Node *f = &s_stage[i].from, *t = &s_stage[i].to;
        if (!done) {
            read_node(i, f);
            continue;
        }
        read_node(i, t);
        if (kind == 3 || kind == 4) {            /* moved before they are drawn: they go on as they came */
            Node was = *f;
            *f = *t;
            t->turnY += (s16)(t->turnY - was.turnY);
            t->turnZ += (s16)(t->turnZ - was.turnZ);
        } else {                                 /* started again at the other end */
            if (abs(t->z - f->z) > WRAPS)
                f->z = t->z - LANDSCAPE;
            if (abs(t->y - f->y) > WRAPS)
                f->y = t->y + RISE;
            if (kind == 0 && i == 0)
                f->y = t->y;                     /* the train rattles: a jerk before it is drawn */
        }
    }
}

static void show_stage(void)
{
    int i;
    for (i = 0; i < STAGE_NODES; i++) {
        StageNodeTurnEntry *e = &stageNodeTurns[i];
        const Node *f = &s_stage[i].from, *t = &s_stage[i].to;
        e->turnX = (s16)TurnNow(f->turnX, t->turnX);
        e->turnY = (s16)TurnNow(f->turnY, t->turnY);
        e->turnZ = (s16)TurnNow(f->turnZ, t->turnZ);
        e->x = (s16)way(f->x, t->x);
        e->y = (s16)way(f->y, t->y);
        e->z = (s16)way(f->z, t->z);
    }
    stageColourRed = (s8)way(s_stage_look.red, (u8)stageColourRed);
    stageColourGreen = (s8)way(s_stage_look.green, (u8)stageColourGreen);
    stageColourBlue = (s8)way(s_stage_look.blue, (u8)stageColourBlue);
    stageFadeLevel = way(s_stage_look.fade, stageFadeLevel);
    stageHideFlags = s_stage_look.hidden;
}

/* ---- the camera -------------------------------------------------------------------------------------
 * A step sets the camera after it has drawn, so the picture of the beat is seen from where the last step left it. From
 * there it goes to its new place in the four ticks. */
enum { CAMERA = 9 };
struct Camera { s16 v[CAMERA]; };                /* the eye, the point it looks at, the distance of the picture, the shaking */
static KEPT Camera s_from, s_to;
static KEPT Camera s_view;                       /* where this tick is seen from */
static KEPT int s_cut, s_way;                    /* it stays until the next beat; how far the last step went */
static KEPT int s_flight[6];                     /* the last step of the eye and of the point it looks at */
static KEPT int s_source;                        /* the view the camera was taken from, or one of these */
enum { FIXED = 10, GLIDING, NOWHERE };
static int s_placed, s_glides;                   /* the views (bits) that were put somewhere in this step */

static Camera camera_now(void)
{
    return { { cameraEyeX, cameraEyeY, cameraEyeZ, cameraTargetX, cameraTargetY, cameraTargetZ, battleViewDistance, cameraShakeY, cameraShakeZ } };
}

static void set_camera(const Camera *c)
{
    cameraEyeX = c->v[0];
    cameraEyeY = c->v[1];
    cameraEyeZ = c->v[2];
    cameraTargetX = c->v[3];
    cameraTargetY = c->v[4];
    cameraTargetZ = c->v[5];
    battleViewDistance = c->v[6];
    cameraShakeY = c->v[7];
    cameraShakeZ = c->v[8];
}

static int apart(const s16 *a, const s16 *b)
{
    float x = (float)(a[0] - b[0]), y = (float)(a[1] - b[1]), z = (float)(a[2] - b[2]);
    return (int)sqrtf(x * x + y * y + z * z);
}

void PlaceCamera(int view) { s_placed |= 1 << view; }

void TakeCamera(int view)
{
    s_glides = view == CAMERA_GLIDES;
    if (view == CAMERA_GLIDES)
        view = GLIDING;
    else if (view == CAMERA_FIXED)
        view = FIXED;
    if (s_source != view)
        s_placed = ~0;
    s_source = view;
}

static void find_camera_way(void)
{
    enum { STEP = 300, LEAP = 1500 };
    int eye, target, far, i;
    float last = 0, change = 0;
    s_to = camera_now();
    for (i = 0; i < 6; i++) {
        int step = s_to.v[i] - s_from.v[i];
        last += (float)s_flight[i] * s_flight[i];
        change += (float)(step - s_flight[i]) * (step - s_flight[i]);
        s_flight[i] = step;
    }
    eye = apart(s_from.v, s_to.v);
    target = apart(s_from.v + 3, s_to.v + 3);
    far = eye > target ? eye : target;
    s_cut = !s_glides && far > (s_placed & 1 << s_source ? STEP : LEAP) + 2 * s_way
        && sqrtf(change) > STEP + sqrtf(last) / 2;                /* a fast flight goes on as it came: no cut */
    s_way = s_cut ? 0 : far;
}

void MoveSceneCamera(int tick)
{
    Camera kept = camera_now(), c = s_to;
    int i;
    if (tick < SCENE_TICKS - 1 && report_file())
        c = s_from;
    else if (tick < SCENE_TICKS - 1) {
        for (i = 0; i < CAMERA; i++)
            c.v[i] = s_cut ? s_from.v[i] : (s16)(s_from.v[i] + (s_to.v[i] - s_from.v[i]) * (tick + 1) / SCENE_TICKS);
    }
    s_view = c;
    set_camera(&c);
    UpdateBattleCamera();
    PsxSetGeomScreen(BattleLens(battleViewDistance));
    set_camera(&kept);
}

/* ---- the step --------------------------------------------------------------------------------------- */
static KEPT int s_shown;                         /* the last beat showed the scene, and all of the above is of it */
static KEPT int s_still;                         /* it was paused: nothing moves until the next one */
static KEPT struct { s16 x, y; } s_place[ACTORS];                /* where the beat has seen the actors */
static int s_advance;

void ForgetScene(void)
{
    int i;
    s_tasks = s_shown = sceneTick = s_way = 0;
    memset(s_flight, 0, sizeof s_flight);
    s_source = NOWHERE;
    for (i = 0; i < ACTORS; i++) {
        s_actor[i].here = 0;
        s_actor[i].scripts = 0;
    }
}

void SceneIsShown(void)
{
    s_shown = 1;
}

void BeginSceneBeat(void)
{
    int i;
    sceneQuarter = sceneBetween = 0;
    if (s_shown)
        for (i = 0; i < ACTORS; i++) {
            actorScreenPlaces[i].screenX = s_place[i].x;
            actorScreenPlaces[i].screenY = s_place[i].y;
        }
    s_tasks = s_shown = 0;
    s_still = battlePaused;
    s_placed = s_glides = 0;
    s_from = camera_now();
    for (i = 0; i < ACTORS; i++)
        s_actor[i].here = 0;
    memset(s_drawn, 0, sizeof s_drawn);
    s_blocks = s_block_bytes = 0;
}

/* The actors move before they are drawn, in the next beat. So that step is taken here, and taken back. */
void EndSceneBeat(void)
{
    static char states[ACTORS * sizeof(ActorState)], looks[ACTORS * sizeof(ActorLookEntry)], moves[10 * sizeof(ActorTaskEntry)];
    static int work[16];
    ref<int> *const words[] = { &battleWorkA, &battleWorkB, &battleWorkC, &battleWorkD, &battleWorkE, &battleWorkF, &battleWorkG, &battleWorkH };
    int routines[10], i, delay = actorMoveDelay, root[ACTORS];
    s16 count = actorTaskCount;
    enum { LEAP = 1200, TURN = 1000 };

    if (!s_shown)
        return;
    TraceTick(0, s_view.v);
    for (i = 0; i < ACTORS; i++)
        s_place[i] = { (s16)actorScreenPlaces[i].screenX, (s16)actorScreenPlaces[i].screenY };
    find_camera_way();
    if (s_still)
        return;
    for (i = 0; i < ACTORS; i++) {
        Look *n = &s_actor[i].next, *d = &s_actor[i].drawn;
        if (!s_actor[i].here)
            continue;
        read_look(i, n);
        if (abs(n->x - d->x) > LEAP || abs(n->y - d->y) > LEAP || abs(n->z - d->z) > LEAP) {
            n->x = d->x;                         /* an effect has put it elsewhere: it is there at the next beat */
            n->y = d->y;
            n->z = d->z;
        }
        if (abs(turn_way(d->turnY, n->turnY)) > TURN)
            n->turnY = d->turnY;
        if (battleActorStates[i].requestFlags & 6)
            n->transparency = d->transparency;
        find_next_pose(i);
    }
    memcpy(states, battleActorStates, sizeof states);
    memcpy(looks, actorLooks, sizeof looks);
    memcpy(moves, actorTasks, sizeof moves);
    memcpy(routines, actorTaskRoutines, sizeof routines);
    for (i = 0; i < ACTORS; i++)
        root[i] = weaponRootMotions[i].drawFlags;
    for (i = 0; i < 8; i++)
        work[i] = **words[i];
    for (i = 0; i < 10; i++) {
        /* only what moves, turns or fades; the scattering of one that vanishes is not a movement of the actor */
        const int r = actorTaskRoutines[i];
        if (!(r == REF(SlideActorTask) || r == REF(MoveActorTask) || r == REF(ReturnActorTask) || r == REF(HopActorTask)
              || r == REF(RiseThenMoveActorTask) || r == REF(MoveThenDropActorTask) || r == REF(MoveActorHeightTask)
              || r == REF(TurnActorTask) || r == REF(FadeActorOutTask) || r == REF(FadeActorInTask)))
            continue;
        currentActorTask = (s16)i;
        AT(Routine, r)();
    }
    currentActorTask = 0;
    for (i = 0; i < ACTORS; i++) {
        const ActorState *was = (const ActorState *)states + i;
        ActorState *a = &battleActorStates[i];
        Look *n = &s_actor[i].next;
        if (!s_actor[i].here)
            continue;
        if (i != 3 && !(battleActorStates[i].requestFlags & 0x20))
            UpdateActorStatusLook((s8)i);        /* the confused turn round, the colours of the statuses pulse */
        n->x += (s16)(a->x - was->x);
        n->y += (s16)(a->y - was->y);
        n->z += (s16)(a->z - was->z);
        if (abs(turn_way(was->turnY, a->turnY)) < TURN)
            n->turnY += (s16)(a->turnY - was->turnY);
        if (!(a->displayFlags & 4) || was->displayFlags & 4)
            n->transparency += (s16)(a->transparency - was->transparency);
        else
            n->transparency = 0x1000;            /* faded away */
        n->red += (s16)(a->red - was->red);
        n->green += (s16)(a->green - was->green);
        n->blue += (s16)(a->blue - was->blue);
    }
    for (i = 0; i < 8; i++)
        **words[i] = work[i];
    for (i = 0; i < ACTORS; i++)
        weaponRootMotions[i].drawFlags = root[i];
    memcpy(battleActorStates, states, sizeof states);
    memcpy(actorLooks, looks, sizeof looks);
    memcpy(actorTasks, moves, sizeof moves);
    memcpy(actorTaskRoutines, routines, sizeof routines);
    actorTaskCount = count;
    actorMoveDelay = (u8)delay;
}

/* All variables that only the battle has lie in these two parts of the game's data. They are put back after each tick
 * between two beats, whatever the drawing has written there. A thread may be loading an effect's pictures just then;
 * it notes there what it has loaded, and then only what is known to change is put back. */
enum { SET_AT = 0x7AD000, SET_END = 0x8F8000, CLEARED_AT = 0x98E4B8, CLEARED_END = 0xC3E000 };
static char s_set[SET_END - SET_AT], s_cleared[CLEARED_END - CLEARED_AT];
static char s_states[ACTORS * sizeof(ActorState)], s_looks[ACTORS * sizeof(ActorLookEntry)];
static char s_tasks_kept[(100 + 60 + 10) * (TASK_SIZE + 4) + 400 + STAGE_NODES * sizeof(StageNodeTurnEntry) + 256 * 54 + 16];
static int s_loading, s_paused, s_counts[3];

static void few(int back)
{
    const struct { void *at; int size; } part[] = {
        { effectTasks, 100 * TASK_SIZE }, { drawTasks, 60 * TASK_SIZE }, { actorTasks, 10 * TASK_SIZE },
        { effectMessageKinds, 64 }, { effectMessageRing, 320 }, { &effectMessageWritePlace, 4 },
        { effectTaskRoutines, 400 }, { drawTaskRoutines, 240 }, { actorTaskRoutines, 40 },
        { stageNodeTurns, STAGE_NODES * sizeof(StageNodeTurnEntry) }, { stageRainDrops, 256 * 52 }, { stageRainStates, 256 * 2 },
        { &stageColourRed, 1 }, { &stageColourGreen, 1 }, { &stageColourBlue, 1 }, { &stageFadeLevel, 2 } };
    char *k = s_tasks_kept;
    for (const auto &p : part) {
        memcpy(back ? p.at : k, back ? k : p.at, (size_t)p.size);
        k += p.size;
    }
    memcpy(back ? (char *)battleActorStates : s_states, back ? s_states : (char *)battleActorStates, sizeof s_states);
    memcpy(back ? (char *)actorLooks : s_looks, back ? s_looks : (char *)actorLooks, sizeof s_looks);
    s16 *const count[] = { &effectTaskCount, &drawTaskCount, &actorTaskCount };
    for (int i = 0; i < 3; i++)
        if (back)
            *count[i] = (s16)s_counts[i];
        else
            s_counts[i] = *count[i];
}
static uint32_t s_seed;

int SceneStandsStill(void) { return s_still; }

static Camera s_eye;

int BeginBetween(int tick)
{
    Camera c;
    int i;
    if (!s_shown)
        return 0;
    s_loading = effectLoadRunning;
    s_seed = os_rand_state();
    if (!s_loading) {
        memcpy(s_set, ff7_data_at(SET_AT), sizeof s_set);
        memcpy(s_cleared, ff7_data_at(CLEARED_AT), sizeof s_cleared);
    } else {
        few(0);
    }
    s_paused = battlePaused;
    s_advance = effectsAdvance;
    sceneQuarter = s_still ? 0 : tick;
    sceneBetween = 1;
    battlePaused = 1;
    effectsAdvance = 0;
    for (i = 0; i < ACTORS; i++)
        if (s_actor[i].here)
            show_look(i);
        else
            battleActorStates[i].displayFlags |= 2;
    show_stage();
    c = s_eye = camera_now();                    /* what turns to the camera goes with it */
    for (i = 0; i < 6; i++)
        c.v[i] += s_view.v[i] - s_from.v[i];
    set_camera(&c);
    return 1;
}

void EndBetween(void)
{
    struct { s16 x, y; } places[ACTORS];         /* the hand of the menu follows them */
    int i;
    set_camera(&s_eye);
    TraceTick(sceneQuarter, s_view.v);
    for (i = 0; i < ACTORS; i++)
        places[i] = { (s16)actorScreenPlaces[i].screenX, (s16)actorScreenPlaces[i].screenY };
    if (!s_loading) {
        memcpy(ff7_data_at(SET_AT), s_set, sizeof s_set);
        memcpy(ff7_data_at(CLEARED_AT), s_cleared, sizeof s_cleared);
    } else {
        few(1);
    }
    battlePaused = (u8)s_paused;
    effectsAdvance = s_advance;
    for (i = 0; i < ACTORS; i++) {
        actorScreenPlaces[i].screenX = places[i].x;
        actorScreenPlaces[i].screenY = places[i].y;
    }
    os_rand_set(s_seed);
    sceneBetween = sceneQuarter = 0;
}

/* scene_trace.cpp: for checks. FF7_TRACE=file writes what each step of a battle has done: its rolls, tasks, actors,
 * camera, HP and sounds. Two builds that play the same script must write the same. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if !defined(_WIN32)
#include <dlfcn.h>
#endif

#include "game.h"

extern "C" uint32_t os_rand_state(void);

static FILE *file_of(const char *variable)
{
    const char *path = getenv(variable);
    return path && *path ? fopen(path, "w") : 0;
}

static FILE *out(void)
{
    static FILE *s_file = file_of("FF7_TRACE");
    return s_file;
}

#if !defined(_WIN32)
static const char *name_of(int where)
{
    Dl_info info;
    return where && dladdr(AT(void *, where), &info) && info.dli_sname ? info.dli_sname : "?";
}
#else
static const char *name_of(int where) { return where ? "?" : ""; }
#endif

const char *TraceName(int routine) { return name_of(routine); }

static uint32_t sum(const void *p, size_t size)
{
    const unsigned char *b = (const unsigned char *)p;
    uint32_t h = 2166136261u;
    while (size--)
        h = (h ^ *b++) * 16777619u;
    return h;
}

/* an address is another one in each build: with its name, so that either may be the same */
static void words(FILE *f, const void *at, int size)
{
    const int *w = (const int *)at;
    int i;
    for (i = 0; i < size / 4; i++) {
        fprintf(f, " %d,%d", (s16)w[i], w[i] >> 16);
#if !defined(_WIN32)
        Dl_info info;
        if (w[i] >= 0x10000 && dladdr(AT(void *, w[i]), &info) && info.dli_sname)
            fprintf(f, "|%s+%d", info.dli_sname, (int)((char *)AT(void *, w[i]) - (char *)info.dli_saddr));
#endif
    }
}

template <class T> static void tasks(FILE *f, const char *kind, const T *task, const int *routine, int count)
{
    int i;
    for (i = 0; i < count; i++)
        if (routine[i]) {
            fprintf(f, " %s %d %s", kind, i, name_of(routine[i]));
            words(f, &task[i], sizeof *task);
            fputc('\n', f);
        }
}

void TraceSound(int kind, int a, int b, int c)
{
    FILE *f = out();
    if (f && currentGameMode == 2)
        fprintf(f, " sound %d %d %d %d\n", kind, a, b, c);
}

void TraceBeat(void)
{
    static int s_beat;
    FILE *f = out();
    int i;
    if (!f)
        return;
    fprintf(f, "beat %d seed %u step %d show %d messages %d %d %d\n", s_beat++, os_rand_state(), battleStep, battleShowState,
            battleMessages[0].text, battleMessages[0].wait, battleMessages[0].stayFrames);
    fprintf(f, " camera %d %d %d  %d %d %d  %d\n", cameraEyeX, cameraEyeY, cameraEyeZ, cameraTargetX, cameraTargetY, cameraTargetZ, battleViewDistance);
    for (i = 0; i < 10; i++) {
        const ActorState *a = &battleActorStates[i];
        const ActorLookEntry *k = &actorLooks[i];
        if (i != 3 && battleActors[i].kind == -1)
            continue;
        fprintf(f, " actor %d at %d %d %d turn %d %d %d script %d %d %d animation %d %d %d%s flags %x %x %x fade %d colour %d %d %d scale %d look %d %d %d %d bones %08x"
                " hp %d mp %d statuses %x %x place %d %d\n",
                i, a->x, a->y, a->z, a->turnX, a->turnY, a->turnZ, a->actionScript, a->scriptPosition, a->scriptWait, a->requestedAnimation,
                a->animationFrame, a->nextFrame, a->animationEnded ? " ended" : "", a->displayFlags, a->requestFlags, a->renderFlags, a->transparency,
                a->red, a->green, a->blue, a->scale, k->framesRun, k->speedState, k->flags, k->statuses, sum(&a->partPositions, 60 * 12),
                battleActors[i].hp, battleActors[i].mp, battleActors[i].statuses, shownActors[i].statuses, actorScreenPlaces[i].screenX, actorScreenPlaces[i].screenY);
    }
    tasks(f, "effect", effectTasks, effectTaskRoutines, 100);
    tasks(f, "draw", drawTasks, drawTaskRoutines, 60);
    tasks(f, "move", actorTasks, actorTaskRoutines, 10);
    tasks(f, "camera", cameraTasks, cameraTaskRoutines, 16);
}

/* FF7_TICKS=file: where a tick has shown the actors, and from where */
void TraceTick(int tick, const s16 *camera)
{
    static FILE *s_file = file_of("FF7_TICKS");
    int i, k;
    if (!s_file)
        return;
    fprintf(s_file, "tick %d camera %d %d %d %d %d %d\n", tick, camera[0], camera[1], camera[2], camera[3], camera[4], camera[5]);
    for (i = 0; i < 10; i++) {
        const ActorState *a = &battleActorStates[i];
        const float *part = (const float *)&a->partPositions;
        if ((i != 3 && battleActors[i].kind == -1) || !a->model)
            continue;
        fprintf(s_file, "actor %d script %d animation %d %d%s at %d %d %d turn %d fade %d", i, a->actionScript, a->requestedAnimation, a->animationFrame,
                a->animationEnded ? "e" : "", a->x, a->y, a->z, a->turnY, a->transparency);
        for (k = 0; k < 8; k++)
            fprintf(s_file, " %.1f,%.1f,%.1f", (double)part[k * 3], (double)part[k * 3 + 1], (double)part[k * 3 + 2]);
        fputc('\n', s_file);
    }
}

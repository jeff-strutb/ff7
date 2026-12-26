/* The same code as magic/m_wep3/timetable.c, with the addresses of m_wep4 (tools/clone.py). */
/* @build old late */
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
extern s16 current_effect_task;
extern MovingEffectTask effect_tasks[];
extern s32 StartEffectTask(void (*task)(void));
extern s32 aire_tam_targets;
extern SVECTOR aire_tam_centre;
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
void RunAireTam(void);

/*
 * @routine m_wep4 801B3934 PrepareAireTam
 * WHAT IT DOES: Starts the timetable of the attack.
 * HOW: Runs for one frame. It also finds the middle of the targets.
 * Entry: nothing; the targets are in the attack's globals. Exit: the timetable's task runs.
 */
void PrepareAireTam(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    task = &effect_tasks[StartEffectTask(RunAireTam)];
    task->target = 0;
    GetTargetsCentre(aire_tam_targets, &aire_tam_centre);
}

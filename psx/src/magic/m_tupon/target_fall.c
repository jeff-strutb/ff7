/* The summon Typhon: the targets fall into the sky. */
#include "typhon.h"

extern s32 DrawTyphonTargetSmoke(TyphonPiece *piece);

/*
 * @routine m_tupon 801B550C DropTyphonTarget
 * WHAT IT DOES: Lets a target fall into the sky.
 * HOW: It falls faster and faster until its edge strikes. There is a ring of smoke each time. The first time it bounces, the second time it is
 *      hit and the task ends.
 * Entry: nothing; the running task has the actor in its state and the speed in its step. Exit: the actor's height.
 */
void DropTyphonTarget(void)
{
    TyphonPiece *smoke;
    s32 i;
    ActorFigure *actor;
    MovingEffectTask *task;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        actor = &battleModels[task->state];
        task->step.vy -= 50;
        actor->place.vy += task->step.vy;
        if (actor->place.vy - actor->bodyRadius <= SKY_HEIGHT) {
            actor->place.vy = actor->bodyRadius + SKY_HEIGHT;
            for (i = 0; i < 5; i++) {
                smoke = TakeTyphonPiece(DrawTyphonTargetSmoke);
                angle = i * 819 + rand() % 819;
                smoke->place.vx = actor->place.vx + PART_OF(actor->bodyRadius, rsin(angle));
                smoke->place.vy = SKY_HEIGHT;
                smoke->place.vz = actor->place.vz + PART_OF(actor->bodyRadius, rcos(angle));
                smoke->size = rand() % 0x5000 + 0x3000;
            }
            if (!task->frame) {
                task->step.vy = rand() % 200 + 200;
                task->frame++;
            } else {
                ShowTargetHit(task->state);
                task->state = -1;
            }
        }
    }
}

/*
 * @routine m_tupon 801B575C StartTyphonTargetFall
 * WHAT IT DOES: Starts the fall of one target.
 * HOW: Starts a task that has the actor in its state, with a falling speed of 0.
 * Entry: the actor. Exit: nothing; the fall runs as a task.
 */
void StartTyphonTargetFall(s32 actor)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(DropTyphonTarget)];
    task->state = actor;
    task->step.vy = 0;
}

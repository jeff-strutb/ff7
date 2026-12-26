/* The shaking of the screen when the crater opens. */
#include "knights.h"

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 height;                 /* 04 */
    s16 framesIn;               /* 06 */
    s16 framesFull;             /* 08 */
    s16 framesOut;              /* 0A */
    u8 unk0C[0x14];
} ShakeTask;

/* How far the battle's camera is moved at this moment. */
typedef struct {
    s16 y;                      /* 00: up or down */
} CameraShake;

extern CameraShake cameraShakeY;

/*
 * @routine m_knights 801B31A0 RunKnightsShake
 * WHAT IT DOES: Shakes the screen up and down.
 * HOW: The height grows, stays and dies away over the task's three spans of frames. Odd frames go one way, even ones the other.
 * Entry: nothing; the running task holds the height and the spans. Exit: the battle's shake.
 */
void RunKnightsShake(void)
{
    ShakeTask *task;
    s32 frame;
    s32 part;
    s32 height;

    task = (ShakeTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < task->framesIn) {
            part = (frame << 12) / task->framesIn;
            height = task->height * part >> 12;
        } else {
            frame -= task->framesIn;
            if (frame < task->framesFull) {
                height = task->height;
            } else {
                frame -= task->framesFull;
                if (frame >= task->framesOut) {
                    task->state = -1;
                    cameraShakeY.y = 0;
                    return;
                }
                part = (frame << 12) / task->framesOut;
                height = task->height * (0x1000 - part) >> 12;
            }
        }
        cameraShakeY.y = !(task->frame & 1) ? -height : height;
        task->frame++;
    }
}

/*
 * @routine m_knights 801B32DC StartKnightsShake
 * WHAT IT DOES: Starts a shake of the screen.
 * HOW: Takes a free task and gives it the height and the three spans.
 * Entry: the height, the frames in which it grows, stays and dies away. Exit: nothing.
 */
void StartKnightsShake(s32 height, s32 framesIn, s32 framesFull, s32 framesOut)
{
    ShakeTask *task;

    task = (ShakeTask *)&effect_tasks[StartEffectTask(RunKnightsShake)];
    task->height = height;
    task->framesIn = framesIn;
    task->framesFull = framesFull;
    task->framesOut = framesOut;
}

/* Comet: a rock falls on one target. */
#include "comet.h"

#define FLIGHT_FRAMES 15
#define STONES 10

/* The textures; when they are in the video memory, their place is the second of the two packet buffers. */
extern u8 comet_textures[];
extern u8 comet_packet_buffer[];
extern s32 comet_attacker;
extern void *comet_packet_pointer;

extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void DrawCometRock(void);
extern void DrawCometBlast(void);
extern void DrawCometStone(void);
extern void DrawCometSmoke(void);

/*
 * @routine m_comet 801B0C58 RunComet
 * WHAT IT DOES: Runs Comet at one target frame by frame.
 * HOW: Frame 0 darkens the stage. Frame 4 starts the rock 5000 above a point 2000 from the attacker; it needs 15 frames to the target and begins 300
 *      further back on its way. When it is there, the blast and ten stones start, the screen goes white for a moment and the battle is told of the
 *      hit. Then a puff of smoke comes in each of 20 frames.
 * Entry: nothing; the running task has the target's number in state and its place. Exit: the tasks it starts.
 */
void RunComet(void)
{
    VECTOR way;
    MovingEffectTask *task;
    CometTask *made;
    s32 age;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        age = task->frame;
        if (age == 0) {
            FadeStageBrightness(0x800, 4);
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
        }
        age -= 4;
        if (age == 0) {
            made = (CometTask *)&effect_tasks[StartEffectTask(DrawCometRock)];
            made->place.vx = battleModels[comet_attacker].place.vx + (rsin(battleModels[comet_attacker].turnY) * 2000 >> 12);
            made->place.vy = -5000;
            made->place.vz = battleModels[comet_attacker].place.vz + (rcos(battleModels[comet_attacker].turnY) * 2000 >> 12);
            way.vx = made->step.vx = (task->place.vx - made->place.vx) / FLIGHT_FRAMES;
            way.vy = made->step.vy = -made->place.vy / FLIGHT_FRAMES;
            way.vz = made->step.vz = (task->place.vz - made->place.vz) / FLIGHT_FRAMES;
            VectorNormal(&way, &way);
            made->place.vx -= way.vx * 300 >> 12;
            made->place.vy -= way.vy * 300 >> 12;
            made->place.vz -= way.vz * 300 >> 12;
            PlayEffectSound(33, 64, 76, 77);
        }
        if (age == FLIGHT_FRAMES) {
            made = (CometTask *)&effect_tasks[StartEffectTask(DrawCometBlast)];
            made->place.vx = task->place.vx;
            made->place.vy = 0;
            made->place.vz = task->place.vz;
            for (i = 0; i < STONES; i++) {
                made = (CometTask *)&effect_tasks[StartEffectTask(DrawCometStone)];
                made->place = task->place;
                made->place.vy = 0;
                made->step.vx = rand() % 500 - 250;
                made->step.vy = -(rand() % 200 + 300);
                made->step.vz = rand() % 500 - 250;
                made->turnStepX = (rand() & 0x3F) - 32;
                made->turnStepY = (rand() & 0x3F) - 32;
                made->turnStepZ = (rand() & 0x3F) - 32;
                made->size = rand() % 0xC00 + 0x200;
                made->state = 0;
                made->kind = rand() & 1;
            }
            FadeScreenToWhite(1);
        }
        if (age == FLIGHT_FRAMES + 1) {
            FadeScreenFromWhite(8);
        }
        if (age == FLIGHT_FRAMES) {
            ShowTargetHit(task->state);
        }
        if (age >= FLIGHT_FRAMES && age < 35) {
            for (i = 0; i < 1; i++) {
                made = (CometTask *)&effect_tasks[StartEffectTask(DrawCometSmoke)];
                made->place.vx = task->place.vx + (rand() % 2000 - 1000);
                made->place.vy = -(rand() % 1000);
                made->place.vz = task->place.vz + (rand() % 2000 - 1000);
            }
        }
        if (age == 35) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_comet 801B1258 StartCometAtTarget
 * WHAT IT DOES: Starts Comet at one target.
 * HOW: The task gets the target's number and the place of its middle.
 * Entry: the target's number. Exit: nothing.
 */
void StartCometAtTarget(s32 target)
{
    MovingEffectTask *made;

    made = &effect_tasks[StartEffectTask(RunComet)];
    made->state = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &made->place);
}

/*
 * @routine m_comet 801B12D8 EndCometTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame, and ends the effect.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. When no other effect task is left, it lets the stage get its
 *      light back and ends.
 * Entry: nothing; the running task has the buffer's number in frame. Exit: the packet pointer.
 */
void EndCometTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    comet_packet_pointer = task->frame == 0 ? comet_packet_buffer : comet_textures;
    task->frame ^= 1;
    if (effect_task_count < 2) {
        FadeStageBrightness(0, 4);
        task->state = -1;
    }
}

/*
 * @routine m_comet 801B1364 StartCometOnTargets
 * WHAT IT DOES: Starts Comet.
 * HOW: Loads the textures if they are not there from the last time, and has the battle start the effect at each target in turn.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartCometOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(EndCometTask);
    comet_attacker = attacker;
    if (!actionEffectWaiting) {
        EffectTexturesLoad(comet_textures, 0, 0, 0);
    }
    ForEachTarget(targets, attacker, 0, StartCometAtTarget);
}

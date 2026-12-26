/* The item Tranquilizer: shining flakes fall on the target. */
#include "../m_raise/spell_calls.h"

#define PACKETS_HALF_CLEAR 0x2E808080   /* the full colour and the kind of the packet */
#define FLAKES_A_FRAME 3
#define SNOWING_FRAMES 30

extern SpriteRectRequest tranquilizer_flake_request;
extern void *tranquilizer_packet_pointer;

extern void StartTranquilizerAtTarget(s32 target);
extern void TranquilizerPacketBufferTask(void);

/*
 * @routine m_tears 801B0020 MoveTranquilizerFlake
 * WHAT IT DOES: Draws one flake and lets it fall.
 * HOW: It gets bright in the first five frames. Eight pictures that lie side by side in the texture follow one another; state says with which it
 *      began. Zero is added to the speed, so it stays the same. The flake ends on the ground.
 * Entry: nothing; the running task holds the place, the speed in step and the size in valueC. Exit: the packet pointer moves on.
 */
void MoveTranquilizerFlake(void)
{
    MovingEffectTask *flake;

    flake = &effect_tasks[current_effect_task];
    if (flake->frame < 5) {
        tranquilizer_flake_request.colour.r = tranquilizer_flake_request.colour.g = tranquilizer_flake_request.colour.b = flake->frame * 128 / 5;
    } else {
        *(u32 *)&tranquilizer_flake_request.colour = PACKETS_HALF_CLEAR;
    }
    PlaceScaledBillboard(&flake->place, flake->valueC, 0);
    tranquilizer_flake_request.u = (flake->frame + flake->state & 7) * 32;
    DRAW_SPRITE_RECT(&tranquilizer_flake_request, tranquilizer_packet_pointer);
    if (!battle_paused) {
        flake->place.vy += flake->step.vy;
        flake->frame++;
        flake->step.vy += 0;
        if (flake->place.vy > 0) {
            flake->state = -1;
        }
    }
}

/*
 * @routine m_tears 801B0158 DropTranquilizerFlakes
 * WHAT IT DOES: Lets the flakes start over one target.
 * HOW: Three in each of 30 frames, 2000 to 2100 over the ground and up to 1000 from the target's middle in a random direction. Then it tells the
 *      battle of the hit and ends.
 * Entry: nothing; the running task holds the target's number in state and its place. Exit: the tasks it starts.
 */
void DropTranquilizerFlakes(void)
{
    MovingEffectTask *task;
    MovingEffectTask *flake;
    s32 angle;
    s32 distance;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < SNOWING_FRAMES) {
            for (i = 0; i < FLAKES_A_FRAME; i++) {
                flake = &effect_tasks[StartEffectTask(MoveTranquilizerFlake)];
                angle = rand() & 0xFFF;
                distance = rand() % 1000;
                flake->place.vx = task->place.vx + (rsin(angle) * distance >> 12);
                flake->place.vy = rand() % 100 - 2100;
                flake->place.vz = task->place.vz + (rcos(angle) * distance >> 12);
                flake->step.vy = 100;
                flake->valueC = 0x1000;
                flake->state = rand() & 7;
            }
        } else {
            ShowTargetHit(task->state);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_tears 801B03E4 StartTranquilizerTargets
 * WHAT IT DOES: Starts the effect of the Tranquilizer.
 * HOW: Starts the task that changes the packet buffers, has the battle start the flakes over all targets in the same frame, and plays the sound from
 *      their direction. The pictures are always in the texture memory.
 * Entry: the targets as bits, the number of the one that acts. Exit: nothing.
 */
void StartTranquilizerTargets(s32 targets, s32 attacker)
{
    StartEffectTask(TranquilizerPacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartTranquilizerAtTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 286);
}

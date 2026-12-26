/* The puffs of the summon Alexander: one animated sprite that is sent out in several ways. */
#include "alexander.h"

extern SpriteFrameRequest puff_request;
extern void RunAlexanderSmoke(EffectParticle *puff);
extern void RunAlexanderBodySmoke(EffectParticle *puff);

/*
 * @routine m_alex 801B3430 DrawAlexanderSmoke
 * WHAT IT DOES: Draws one puff.
 * HOW: Turns it to the camera at its place and size and draws the given frame of the animation.
 * Entry: the place, the frame, the size. Exit: the packet pointer moves on.
 */
void DrawAlexanderSmoke(SVECTOR *place, s32 frame, s32 size)
{
    SetAlexanderSpriteMatrix(place, size, 0);
    puff_request.frame = frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&puff_request, battle_frame->depths, 12, battle_packet_pointer);
}

/*
 * @routine m_alex 801B3498 RunAlexanderSmoke
 * WHAT IT DOES: Runs a puff that rises and circles round the middle of the ground.
 * HOW: Adds its rise and turns its place by its angle. The new z is worked out from the new x, so the circle is not quite
 *      round. It ends one frame after the animation.
 * Entry: the particle; step.vx is the angle. Exit: the packet pointer moves on.
 */
void RunAlexanderSmoke(EffectParticle *puff)
{
    s32 sine;
    s32 cosine;

    DrawAlexanderSmoke(&puff->place, puff->frame, puff->size);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame > puff_animation.frames) {
            puff->state = -1;
        } else {
            puff->place.vy += puff->step.vy;
            sine = rsin(puff->step.vx);
            cosine = rcos(puff->step.vx);
            puff->place.vx = cosine * puff->place.vx + sine * puff->place.vz >> 12;
            puff->place.vz = -sine * puff->place.vx + cosine * puff->place.vz >> 12;
        }
    }
}

/*
 * @routine m_alex 801B359C StartAlexanderSmoke
 * WHAT IT DOES: Sends out circling puffs for 140 frames.
 * HOW: One in each frame at first, later two, four and six. Each starts on the ground on one of three sides, so that the
 *      middle stays free. Rise, angle and size are random.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartAlexanderSmoke(void)
{
    MovingEffectTask *task;
    EffectParticle *puff;
    s32 frame;
    s32 count;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 10) {
            count = 1;
        } else {
            frame -= 10;
            if (frame < 30) {
                count = 2;
            } else {
                frame -= 30;
                if (frame < 30) {
                    count = 4;
                } else {
                    count = 6;
                }
            }
        }
        for (i = 0; i < count; i++) {
            puff = StartAlexanderParticle(RunAlexanderSmoke);
            puff->place.vy = 0;
            switch (rand() % 3) {
            case 0:
                puff->place.vx = rand() % 4000 + 2000;
                puff->place.vz = rand() % 12000 - 6000;
                break;
            case 1:
                puff->place.vx = -(rand() % 4000 + 2000);
                puff->place.vz = rand() % 12000 - 6000;
                break;
            case 2:
                puff->place.vx = rand() % 12000 - 6000;
                puff->place.vz = rand() % 4000 + 2000;
                break;
            }
            puff->step.vy = -(rand() % 80 + 20);
            puff->step.vx = -(rand() % 64);
            puff->size = rand() % 0x3800 + 0x1800;
        }
        task->frame++;
        if (task->frame >= 140) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_alex 801B3E14 RunAlexanderBodySmoke
 * WHAT IT DOES: Runs a puff that sinks.
 * HOW: Goes down by 130 in each frame and ends with its animation.
 * Entry: the particle. Exit: the packet pointer moves on.
 */
void RunAlexanderBodySmoke(EffectParticle *puff)
{
    DrawAlexanderSmoke(&puff->place, puff->frame, puff->size);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= puff_animation.frames) {
            puff->state = -1;
        } else {
            puff->place.vy += 130;
        }
    }
}

/*
 * @routine m_alex 801B3EA0 StartAlexanderBodySmoke
 * WHAT IT DOES: Sends out sinking puffs for 45 frames.
 * HOW: Four in each frame, on half an oval round the summon, 1000 to 6000 above the ground, of random size.
 * Entry: nothing; the running task counts the frames. Exit: nothing, though it is
 *        declared with a result.
 */
s32 StartAlexanderBodySmoke(void)
{
    MovingEffectTask *task;
    EffectParticle *puff;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 4; i++) {
            puff = StartAlexanderParticle(RunAlexanderBodySmoke);
            angle = rand() & 0x7FF;
            puff->place.vx = rcos(angle) * 3000 >> 12;
            puff->place.vy = rand() % 5000 - 6000;
            puff->place.vz = (rsin(angle) * 1500 >> 12) - 500;
            puff->size = rand() % 0x3000 + 0x1000;
        }
        task->frame++;
        if (task->frame >= 45) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_alex 801B4118 RunAlexanderBlownSmoke
 * WHAT IT DOES: Runs a puff that flies apart from the others. It is one of the battle's tasks, not a particle.
 * HOW: Moves by its step; the steps along x and z lose a sixteenth in each frame. It ends with its animation.
 * Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
 */
void RunAlexanderBlownSmoke(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    DrawAlexanderSmoke(&puff->place, puff->frame, puff->valueD);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= puff_animation.frames) {
            puff->state = -1;
        } else {
            puff->place.vx += puff->step.vx;
            puff->place.vy += puff->step.vy;
            puff->place.vz += puff->step.vz;
            puff->step.vx = puff->step.vx * 15 >> 4;
            puff->step.vz = puff->step.vz * 15 >> 4;
        }
    }
}

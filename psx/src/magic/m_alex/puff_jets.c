/* Three jets of puffs that shoot out from one point in front of the summon, just before the light. */
#include "alexander.h"

#define JETS 3
#define JET_FRAMES 10

typedef struct {
    SVECTOR way;                /* 00 */
    MATRIX matrix;              /* 08 */
} JetWork;

extern SpriteFrameRequest puff_jet_request;
extern SVECTOR puff_jet_origin;
extern JetWork *puff_jet_work;
extern s16 puff_jet_angles[JETS];
extern s16 puff_jet_frames[JETS];
extern s16 puff_jet_speeds[JETS];
extern void RunAlexanderSpark(EffectParticle *puff);

/*
 * @routine m_alex 801B4200 RunAlexanderSpark
 * WHAT IT DOES: Runs one puff of a jet.
 * HOW: The whole animation is run through in ten frames. All three steps lose an eighth in each frame.
 * Entry: the particle. Exit: the packet pointer moves on.
 */
void RunAlexanderSpark(EffectParticle *puff)
{
    SetAlexanderSpriteMatrix(&puff->place, puff->size, 0);
    puff_jet_request.frame = puff->frame * puff_animation.frames / JET_FRAMES | 0x8000;
    battle_packet_pointer = DrawEffectSpriteFrame(&puff_jet_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= JET_FRAMES) {
            puff->state = -1;
        } else {
            puff->place.vx += puff->step.vx;
            puff->place.vy += puff->step.vy;
            puff->place.vz += puff->step.vz;
            puff->step.vx = puff->step.vx * 7 >> 3;
            puff->step.vy = puff->step.vy * 7 >> 3;
            puff->step.vz = puff->step.vz * 7 >> 3;
        }
    }
}

/*
 * @routine m_alex 801B4348 StartAlexanderSparks
 * WHAT IT DOES: Sends out the three jets for five frames.
 * HOW: Each jet keeps its angle and speed for two to four frames and then takes new random ones. In each frame it sends a puff
 *      from 300 away from the common point, in the jet's own way.
 * Entry: nothing; the running task counts the frames. Exit: nothing, though it is
 *        declared with a result.
 */
s32 StartAlexanderSparks(void)
{
    MovingEffectTask *task;
    EffectParticle *puff;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            for (i = 0; i < JETS; i++) {
                puff_jet_frames[i] = 0;
            }
        }
        for (i = 0; i < JETS; i++) {
            if (!puff_jet_frames[i]--) {
                puff_jet_angles[i] = rand() % 0x600 + 0x100;
                puff_jet_frames[i] = rand() % 3 + 2;
                puff_jet_speeds[i] = rand() % 300 + 100;
            }
            puff_jet_work->way.vx = 0;
            puff_jet_work->way.vy = puff_jet_angles[i];
            puff_jet_work->way.vz = -288;
            RotMatrixYXZ(&puff_jet_work->way, &puff_jet_work->matrix);
            puff = StartAlexanderParticle(RunAlexanderSpark);
            puff_jet_work->way.vx = -300;
            puff_jet_work->way.vy = 0;
            puff_jet_work->way.vz = 0;
            ApplyMatrixSV(&puff_jet_work->matrix, &puff_jet_work->way, &puff_jet_work->way);
            puff->place.vx = puff_jet_work->way.vx + puff_jet_origin.vx;
            puff->place.vy = puff_jet_work->way.vy + puff_jet_origin.vy;
            puff->place.vz = puff_jet_work->way.vz + puff_jet_origin.vz;
            puff_jet_work->way.vx = -puff_jet_speeds[i];
            puff_jet_work->way.vy = 0;
            puff_jet_work->way.vz = 0;
            ApplyMatrixSV(&puff_jet_work->matrix, &puff_jet_work->way, &puff->step);
            puff->size = rand() % 0x800 + 0x1000;
        }
        task->frame++;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}

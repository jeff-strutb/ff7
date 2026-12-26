/* The dust of Finishing Touch: round the foot of the wind, where a target lands, and one kind that is never used. */
#include "finishing_touch.h"

extern TintedSpriteRequest finishing_touch_dust_sprite;
extern TintedSpriteRequest finishing_touch_landing_sprite;
extern TintedSpriteRequest finishing_touch_puff_sprite;

/*
 * @routine m_garyu 801B1400 UpdateFinishingTouchDust
 * WHAT IT DOES: Runs the dust round the foot of the wind.
 * HOW: Draws and moves up to 140 puffs; every second picture of the sprite is shown. For 65 frames nine new ones start each frame, just outside the
 *      wind, and slide away from it, faster and larger the later it is. The task ends in frame 75. While the battle is paused the puffs stand still.
 * Entry: nothing; the running drawing task counts the frames, the wind's place and radius are in a global. Exit: the packet pointer moves on.
 */
void UpdateFinishingTouchDust(void)
{
    MovingEffectTask *task;
    s32 distance;
    s32 angle;
    s32 spread;
    s32 n;
    s32 i;

    task = &drawTasks[currentDrawTask];
    for (i = 0; i < DUST_PUFFS; i++) {
        if (finishing_touch_dust_puffs[i].inUse) {
            finishing_touch_dust_sprite.frame = finishing_touch_dust_puffs[i].frame << 1;
            PlaceScaledBillboard(&finishing_touch_dust_puffs[i].place, finishing_touch_dust_puffs[i].size, -(finishing_touch_dust_puffs[i].size >> 3));
            DRAW_SPRITE(&finishing_touch_dust_sprite, finishing_touch_packets);
            if (!battle_paused) {
                finishing_touch_dust_puffs[i].place.vx += finishing_touch_dust_puffs[i].step.vx;
                finishing_touch_dust_puffs[i].place.vz += finishing_touch_dust_puffs[i].step.vz;
                finishing_touch_dust_puffs[i].step.vx -= finishing_touch_dust_puffs[i].step.vx >> 3;
                finishing_touch_dust_puffs[i].step.vz -= finishing_touch_dust_puffs[i].step.vz >> 3;
                if (finishing_touch_dust_puffs[i].frame >= 7) {
                    finishing_touch_dust_puffs[i].inUse = 0;
                }
                finishing_touch_dust_puffs[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= 75) {
            task->state = -1;
        }
        if (task->frame < 65) {
            spread = finishing_touch_wind_place.pad / 3 * 16;
            for (i = 0; i < 9; i++) {
                for (n = 0; n < DUST_PUFFS && finishing_touch_dust_puffs[n].inUse; n++) {
                }
                if (n >= DUST_PUFFS) {
                    break;
                }
                finishing_touch_dust_puffs[n].inUse = 1;
                finishing_touch_dust_puffs[n].frame = 0;
                angle = rand() % 0x1000;
                distance = finishing_touch_wind_place.pad + rand() % (finishing_touch_wind_place.pad >> 2);
                finishing_touch_dust_puffs[n].place.vx = finishing_touch_wind_place.vx + (rcos(angle) * distance >> 12);
                finishing_touch_dust_puffs[n].place.vy = 0;
                finishing_touch_dust_puffs[n].place.vz = finishing_touch_wind_place.vz - (rsin(angle) * distance >> 12);
                distance = rand() % 50 + 60 + task->frame * 8;
                finishing_touch_dust_puffs[n].step.vx = rcos(angle) * distance >> 12;
                finishing_touch_dust_puffs[n].step.vz = -(rsin(angle) * distance >> 12);
                angle = rand() % 0xA00 + 0x800 + task->frame * 8;
                finishing_touch_dust_puffs[n].size = spread * angle >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_garyu 801B18DC UpdateFinishingTouchLanding
 * WHAT IT DOES: Runs the dust where a target lands.
 * HOW: Each target has a list of 48 puffs. New ones start round the body in the first frames and slide away from it. The task ends in frame 20. While
 *      the battle is paused the puffs stand still.
 * Entry: nothing; the running task holds the place, the target and the measures. Exit: the packet pointer moves on.
 */
void UpdateFinishingTouchLanding(void)
{
    LandingTask *task;
    s32 distance;
    s32 angle;
    s32 spread;
    s32 n;
    DustPuff *puffs;
    s32 i;

    task = (LandingTask *)&effect_tasks[current_effect_task];
    puffs = finishing_touch_landing_puffs[task->actor];
    for (i = 0; i < LANDING_PUFFS; i++) {
        if (puffs[i].inUse) {
            finishing_touch_landing_sprite.frame = puffs[i].frame;
            PlaceScaledBillboard(&puffs[i].place, puffs[i].size, -(puffs[i].size >> 3));
            DRAW_SPRITE(&finishing_touch_landing_sprite, finishing_touch_packets);
            if (!battle_paused) {
                puffs[i].place.vx += puffs[i].step.vx;
                puffs[i].place.vz += puffs[i].step.vz;
                puffs[i].step.vx -= puffs[i].step.vx >> 3;
                puffs[i].step.vz -= puffs[i].step.vz >> 3;
                if (puffs[i].frame >= 15) {
                    puffs[i].inUse = 0;
                }
                puffs[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= 20) {
            task->state = -1;
        }
        if (task->frame < task->sendingFrames) {
            spread = task->size * 16;
            for (i = 0; i < task->puffsPerFrame; i++) {
                for (n = 0; n < LANDING_PUFFS && puffs[n].inUse; n++) {
                }
                if (n >= LANDING_PUFFS) {
                    break;
                }
                puffs[n].inUse = 1;
                puffs[n].frame = 0;
                angle = rand() % 0x1000;
                distance = task->nearest + rand() % task->distanceRange;
                puffs[n].place.vx = task->place.vx + (rcos(angle) * distance >> 12);
                puffs[n].place.vy = task->place.vy;
                puffs[n].place.vz = task->place.vz - (rsin(angle) * distance >> 12);
                distance = task->slowest + rand() % task->speedRange + (task->nearest >> 4);
                puffs[n].step.vx = rcos(angle) * distance >> 12;
                puffs[n].step.vz = -(rsin(angle) * distance >> 12);
                angle = rand() % 0xB00 + 0x600;
                puffs[n].size = spread * angle >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_garyu 801B2654 FinishingTouchPuffUnused
 * WHAT IT DOES: Draws one puff of the dust that is never used, and moves it on.
 * HOW: An animated sprite that slides over the ground and gets slower. It gets darker from frame 7 on and ends in frame 15.
 * Entry: nothing; the running task holds the place, the step and, in target, the size. Exit: the packet pointer moves on.
 */
void FinishingTouchPuffUnused(void)
{
    MovingEffectTask *puff;
    s32 light;

    puff = &effect_tasks[current_effect_task];
    finishing_touch_puff_sprite.frame = puff->frame;
    if (puff->frame >= 7) {
        light = 96 - (puff->frame - 7) * 12;
    } else {
        light = 96;
    }
    finishing_touch_puff_sprite.red = finishing_touch_puff_sprite.green = finishing_touch_puff_sprite.blue = light;
    PlaceScaledBillboard(&puff->place, puff->target, -(puff->target >> 3));
    DRAW_SPRITE(&finishing_touch_puff_sprite, finishing_touch_packets);
    if (puff->frame >= 15) {
        puff->state = -1;
    }
    if (!battle_paused) {
        puff->place.vx += puff->step.vx;
        puff->place.vz += puff->step.vz;
        puff->step.vx -= puff->step.vx >> 3;
        puff->step.vz -= puff->step.vz >> 3;
        puff->frame++;
    }
}

/*
 * @routine m_garyu 801B2AF4 FinishingTouchPuffsUnused
 * WHAT IT DOES: Sends out puffs of dust from round a place, one task for each. Nothing is known to start it.
 * HOW: The number of puffs in a frame, their nearest place, their speed and the number of frames come from the task, as in the dust of a landing, but
 *      the size does not.
 * Entry: nothing; the running task holds the place and the measures. Exit: nothing.
 */
void FinishingTouchPuffsUnused(void)
{
    LandingTask *task;
    MovingEffectTask *puff;
    s32 angle;
    s32 distance;
    s32 spread;
    s32 i;

    if (battle_paused) {
        return;
    }
    task = (LandingTask *)&effect_tasks[current_effect_task];
    spread = 220 * 16;
    for (i = 0; i < task->puffsPerFrame; i++) {
        puff = &effect_tasks[StartEffectTask(FinishingTouchPuffUnused)];
        angle = rand() % 0x1000;
        distance = task->nearest + rand() % task->distanceRange;
        puff->place.vx = task->place.vx + (rcos(angle) * distance >> 12);
        puff->place.vy = task->place.vy;
        puff->place.vz = task->place.vz + (rsin(angle) * distance >> 12);
        distance = task->slowest + rand() % task->speedRange;
        puff->step.vx = rcos(angle) * distance >> 12;
        puff->step.vy = 0;
        puff->step.vz = rsin(angle) * distance >> 12;
        angle = rand() % 0xA00 + 0x800;
        puff->target = spread * angle >> 12;
    }
    if (task->frame >= task->sendingFrames) {
        task->state = -1;
    }
    task->frame++;
}

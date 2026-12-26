/* The targets of Finishing Touch: the wind lifts them, turns them round and lets them fall. */
#include "finishing_touch.h"

#define LIFTED_FLAGS (ACTOR_NO_SHADOW | ACTOR_NO_CURSOR)
#define HIGHEST (-10000)
#define UPSIDE_DOWN 0x800
#define FALL_FRAME 35
#define LANDING_FRAME 45
#define WIDEST 1266

/* Puts an actor back on the ground as it stood before. */
#define PUT_ACTOR_BACK(n) \
    battleModels[n].place.vy = finishing_touch_home_places[n].vy; \
    battleModels[n].turn = finishing_touch_home_turns[n]; \
    if (!(finishing_touch_home_flags[n] & ACTOR_NO_SHADOW)) { \
        battleModels[n].displayFlags &= ~ACTOR_NO_SHADOW; \
    } \
    if (!(finishing_touch_home_flags[n] & ACTOR_NO_CURSOR)) { \
        battleModels[n].displayFlags &= ~ACTOR_NO_CURSOR; \
    }

/*
 * @routine m_garyu 801B1C9C LiftFinishingTouchTarget
 * WHAT IT DOES: Lifts one target in the wind and lets it fall.
 * HOW: It waits its number of frames, then the shadow and the cursor go away. The target rises and turns faster and faster until frame 35. If it will
 *      not die, it falls head down in ten frames, stands as before, and dust flies up with a sound. The actors that stand at its place do as it does.
 *      It stands still while the battle is paused or the limit break waits for its second part.
 * Entry: nothing; the running drawing task holds the target and how it moves. Exit: nothing.
 */
void LiftFinishingTouchTarget(void)
{
    LiftTask *task;
    LandingTask *landing;
    s32 other;
    s32 i;
    s32 actor;

    if (battle_paused) {
        return;
    }
    task = (LiftTask *)&drawTasks[currentDrawTask];
    actor = task->actor;
    if (task->waited < task->wait) {
        task->waited++;
        if (task->waited == task->wait && finishing_touch_lifted[actor].wait > 0) {
            battleModels[actor].displayFlags |= LIFTED_FLAGS;
            for (i = 0; i < finishing_touch_lifted[actor].followerCount; i++) {
                other = finishing_touch_lifted[actor].followers[i];
                battleModels[other].displayFlags |= LIFTED_FLAGS;
            }
        }
    } else if (finishing_touch_state & KILLS_ITSELF) {
        task->state = -1;
    } else {
        if (finishing_touch_state & WAITS_FOR_SECOND_PART) {
            return;
        }
        if (finishing_touch_lifted[actor].wait > 0) {
            if (task->frame < FALL_FRAME) {
                if (battleModels[actor].place.vy > HIGHEST) {
                    battleModels[actor].place.vy += task->speed;
                    task->speed += task->speed / 6;
                    battleModels[actor].turn.vy += task->turnSpeed;
                    task->turnSpeed += task->turnStep;
                    task->turnStep += task->turnStep >> 4;
                }
            } else if (!task->dies) {
                if (task->frame == FALL_FRAME) {
                    task->speed = battleModels[actor].place.vy;
                    task->fallStep = task->speed / 10;
                }
                task->speed -= task->fallStep;
                battleModels[actor].place.vy = task->speed + task->headHeight;
                battleModels[actor].turn.vz = UPSIDE_DOWN;
                battleModels[actor].turn.vy += task->turnSpeed;
                task->turnSpeed += task->turnStep;
                task->turnStep -= task->turnStep >> 3;
            }
            for (i = 0; i < finishing_touch_lifted[actor].followerCount; i++) {
                other = finishing_touch_lifted[actor].followers[i];
                battleModels[other].place = battleModels[actor].place;
                battleModels[other].turn = battleModels[actor].turn;
            }
        }
        if (task->frame >= LANDING_FRAME) {
            if (finishing_touch_lifted[actor].wait > 0) {
                if (!task->dies) {
                    landing = (LandingTask *)&effect_tasks[StartEffectTask(UpdateFinishingTouchLanding)];
                    landing->place = finishing_touch_home_places[actor];
                    landing->place.vy = 0;
                    landing->slowest = 90;
                    landing->speedRange = 70;
                    landing->nearest = battleModels[actor].bodyRadius / 3 * 2;
                    landing->distanceRange = landing->nearest >> 3;
                    landing->sendingFrames = 2;
                    landing->puffsPerFrame = 10;
                    landing->size = landing->nearest + 224;
                    if (landing->size > WIDEST) {
                        landing->size = WIDEST;
                    }
                    landing->actor = actor;
                    for (i = 0; i < LANDING_PUFFS; i++) {
                        finishing_touch_landing_puffs[actor][i].inUse = 0;
                    }
                    PlayEffectSound(32, GetSoundPan(&landing->place), 166);
                }
                PUT_ACTOR_BACK(actor)
                for (i = 0; i < finishing_touch_lifted[actor].followerCount; i++) {
                    other = finishing_touch_lifted[actor].followers[i];
                    PUT_ACTOR_BACK(other)
                }
            }
            task->state = -1;
        }
        task->frame++;
    }
}

/* The reaper of the magic Death: where it stands, when it strikes, and how the magic begins. */
#include "death.h"

#define REAPER_COMES 1
#define SCYTHE_SOUNDS 24
#define TRAIL_GROWN 31
#define TARGETS_HIT 40
#define REAPER_GOES 55
#define REAPER_FRAMES 65

/*
 * @routine m_death 801B1AF4 RunDeathReaperOnOne
 * WHAT IT DOES: Leads the reaper against one target.
 * HOW: The battle is told in frame 1 to show it, turned to face the target, and in frame 55 to take it away. The trail of the blade shows from
 *      frame 24 to 39 and stops growing in frame 31. In frame 40 the damage shows, with a sound if anything was hit.
 * Entry: nothing; the running task holds the place and the angle. Exit: nothing.
 */
void RunDeathReaperOnOne(void)
{
    MATRIX spareMatrix;         /* never used; the original keeps room for it */
    VECTOR spare;               /* never used either */
    ShownEffectTask *task;
    EffectMessage *message;
    s32 i;
    s32 hits;

    task = RUNNING_TASK;
    if (task->frame == REAPER_COMES) {
        message = NewEffectMessage(1);
        *(SVECTOR *)&message->x = task->place;
        message->angle = task->stepX + 0x800 & 0xFFF;
        PlayEffectSound(41, GetSoundPan(&task->place), 420);
    } else if (task->frame == REAPER_GOES) {
        NewEffectMessage(2);
    }
    if (task->frame > 23 && task->frame < 40) {
        if (task->frame < TRAIL_GROWN) {
            DrawDeathScytheTrail(1);
        } else {
            DrawDeathScytheTrail(0);
        }
    } else if (task->frame == 1) {
        death_trail_newest = 0;
        death_trail_oldest = 0;
        death_trail_count = 0;
        for (i = 0; i < 16; i++) {
            death_trail[i].outer.pad = 0;
        }
    }
    if (task->frame == SCYTHE_SOUNDS) {
        PlayEffectSound(41, GetSoundPan(&task->place), 419);
    }
    if (task->frame == TARGETS_HIT) {
        hits = 0;
        for (i = 0; i < ACTORS; i++) {
            if (1 << i & death_targets) {
                ShowTargetHit(i);
                if (hitTargetMask >> i & 1) {
                    hits++;
                }
            }
        }
        if (hits) {
            PlayEffectSound(41, GetSoundPan(&task->place), 424);
        }
    }
    if (task->frame >= REAPER_FRAMES) {
        task->state = -1;
    }
    task->frame++;
}

/*
 * @routine m_death 801B1D20 RunDeathReaperOnAll
 * WHAT IT DOES: Leads the reaper against several targets.
 * HOW: As RunDeathReaperOnOne, but the reaper looks the other way, the wide sweep shows in place of the blade's trail, from frame 25 to 43, and the
 *      sound of the hit always plays.
 * Entry: nothing; the running task holds the place and the angle. Exit: nothing.
 */
void RunDeathReaperOnAll(void)
{
    MATRIX spareMatrix;         /* never used; the original keeps room for it */
    VECTOR spare;               /* never used either */
    ShownEffectTask *task;
    EffectMessage *message;
    s32 i;

    task = RUNNING_TASK;
    if (task->frame == REAPER_COMES) {
        message = NewEffectMessage(1);
        *(SVECTOR *)&message->x = task->place;
        message->angle = task->stepX;
        PlayEffectSound(41, GetSoundPan(&task->place), 420);
    } else if (task->frame == REAPER_GOES) {
        NewEffectMessage(2);
    }
    if (task->frame > 24 && task->frame < 44) {
        if (task->frame < TRAIL_GROWN) {
            DrawDeathSweep(1);
        } else {
            DrawDeathSweep(0);
        }
    } else if (task->frame == 1) {
        death_trail_newest = 0;
        death_trail_oldest = 0;
        death_trail_count = 0;
        for (i = 0; i < 16; i++) {
            death_trail[i].outer.pad = 0;
        }
    }
    if (task->frame == SCYTHE_SOUNDS) {
        PlayEffectSound(41, GetSoundPan(&task->place), 419);
    }
    if (task->frame == TARGETS_HIT) {
        for (i = 0; i < ACTORS; i++) {
            if (1 << i & death_targets) {
                ShowTargetHit(i);
            }
        }
        PlayEffectSound(41, GetSoundPan(&task->place), 424);
    }
    if (task->frame >= REAPER_FRAMES) {
        task->state = -1;
    }
    task->frame++;
}

/*
 * @routine m_death 801B2E14 PlaceDeathReaper
 * WHAT IT DOES: Finds the place of the reaper and starts all that shows it.
 * HOW: Against one target it stands before the target, 224 beyond its body. Against several, or when the actor's action is of kind 20, it stands
 *      before the actor, 448 beyond its body, and turns towards the targets' middle. Never more than 1900 away. The place is 300 lower than
 *      the body part it is taken from, but never below the ground.
 * Entry: nothing. Exit: a task runs with the place, the angle and which of the two kinds it is.
 */
void PlaceDeathReaper(void)
{
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    VECTOR axis;
    ShownEffectTask *task;
    s32 distance;
    s32 only;
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < ACTORS; i++) {
        if (1 << i & death_targets) {
            count++;
            if (count == 1) {
                only = i;
            }
        }
    }
    task = RUNNING_TASK;
    task->state = -1;
    if (count == 1 && ACTION_KIND(death_actor) != 20) {
        task = START_TASK(RunDeathSmoke);
        GetActorBonePosition(only, battleModels[only].attachPart10, &task->place);
        distance = battleModels[only].bodyRadius + 224;
        if (distance > 1900) {
            distance = 1900;
        }
        task->stepX = battleModels[only].turnY;
        task->stepZ = distance;
        task->valueB = 0;
        task->valueD = 0;
    } else {
        task = START_TASK(RunDeathSmoke);
        GetActorBonePosition(death_actor, battleModels[death_actor].attachPart10, &task->place);
        distance = battleModels[death_actor].bodyRadius + 448;
        if (distance > 1900) {
            distance = 1900;
        }
        task->stepZ = distance;
        task->valueB = 0;
        task->valueD = 1;
        GetTargetsCentre(death_targets, &death_targets_middle);
        death_way.vx = death_targets_middle.vx - task->place.vx;
        death_way.vy = 0;
        death_way.vz = death_targets_middle.vz - task->place.vz;
        VectorNormal(&death_way, &death_way);
        task->stepX = AngleBetweenVectors(&death_straight_way, &death_way, &axis);
        if (axis.vy < 0) {
            task->stepX = -task->stepX;
        }
    }
    turn.vx = 0;
    turn.vy = task->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = -distance;
    ApplyMatrixSV(&matrix, &way, &way);
    task->place.vx += way.vx;
    task->place.vy += way.vy + 300;
    task->place.vz += way.vz;
    if (task->place.vy > 0) {
        task->place.vy = 0;
    }
    death_reaper_place = task->place;
    PlayEffectSound(40, GetSoundPan(&task->place), 421);
}

/*
 * @routine m_death 801B31B4 StartDeathOnTargets
 * WHAT IT DOES: Starts the magic Death.
 * HOW: Starts the task that changes the packet buffers, loads the textures and lets a task find the reaper's place in the next frame.
 * Entry: the targets as bits, the actor that casts it. Exit: nothing.
 */
void StartDeathOnTargets(s32 targets, s32 actor)
{
    death_buffer_task = &effect_tasks[StartEffectTask(DeathPacketBufferTask)];
    EffectTexturesLoad(death_textures, 0, 0, 0);
    StartEffectTask(PlaceDeathReaper);
    death_targets = targets;
    death_actor = actor;
    death_next_puff = 0;
}

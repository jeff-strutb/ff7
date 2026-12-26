/* Red XIII's limit breaks Sled Fang and Blood Fang: he runs into the target with trails of light behind him. */
#include "fang_limits.h"

#define START_FRAME 12                  /* he begins to run */
#define SECOND_TRAILS_FRAME 21
#define HIT_FRAME 27

extern u8 fang_textures[];
extern MovingEffectTask *fang_packet_task;
extern s32 fang_targets;
extern s32 fang_target;

extern void FangPacketBufferTask(void);

/*
 * @routine m_sldfang 801B27B8 DirectSledFangTask
 * WHAT IT DOES: Runs Sled Fang: starts the trails and the shards, each in its frame.
 * HOW: In frame 12 three trails and the sound of the run. In frame 27 the shards, above the target's place at the height of the attacker's middle,
 *      with the sound of the blow; then the task ends.
 * Entry: nothing; the running task has the target's middle and the next free trail. Exit: new tasks.
 */
void DirectSledFangTask(void)
{
    SVECTOR attackerPlace;
    FangTask *task;
    FangTask *made;
    s32 number;
    s32 i;

    if (!battle_paused) {
        task = FANG_TASK(current_effect_task);
        if (task->frame == START_FRAME) {
            number = task->number;
            for (i = 0; i < 3; i++) {
                made = FANG_TASK(StartEffectTask(DrawFangTrailTask));
                made->step.vx = i * TRAIL_ANGLE;
                made->step.vz = 120;
                TRAIL_AHEAD(made) = -600;
                made->number = number;
                GetActorBonePosition(fang_attacker, battleModels[fang_attacker].attachPart10, fang_trail_points[number]);
                fang_trail_points[number][0].vy = TRAIL_HEIGHT;
                AddFangTrailPoint(&fang_trails[number], fang_trail_points[number]);
                number++;
            }
            task->number = number;
            PlayEffectSound(32, 64, 390);
        }
        if (task->frame == HIT_FRAME) {
            GetActorBonePosition(fang_attacker, battleModels[fang_attacker].centerPart, &attackerPlace);
            made = FANG_TASK(StartEffectTask(StartSledFangShardsTask));
            made->place.vx = task->place.vx;
            made->place.vy = attackerPlace.vy;
            made->place.vz = task->place.vz;
            task->state = -1;
            PlayEffectSound(32, GetSoundPan(&made->place), 419);
        }
        task->frame++;
    }
}

/*
 * @routine m_sldfang 801B29F8 DirectBloodFangTask
 * WHAT IT DOES: Runs Blood Fang: starts the trails, the smoke and the shards, each in its frame.
 * HOW: As Sled Fang. In frame 21 three wider trails join the first three. The burst gets a radius from the attacker's body, 1900 at most, which it
 *      does not use.
 * Entry: nothing; the running task has the target's middle and the next free trail. Exit: new tasks.
 */
void DirectBloodFangTask(void)
{
    SVECTOR attackerPlace;
    FangTask *task;
    FangTask *made;
    s32 number;
    s32 i;                      /* at the end the radius */

    if (!battle_paused) {
        task = FANG_TASK(current_effect_task);
        if (task->frame == START_FRAME) {
            number = task->number;
            for (i = 0; i < 3; i++) {
                made = FANG_TASK(StartEffectTask(DrawFangTrailTask));
                made->step.vx = i * TRAIL_ANGLE;
                made->step.vz = 120;
                TRAIL_AHEAD(made) = -600;
                made->number = number;
                GetActorBonePosition(fang_attacker, battleModels[fang_attacker].attachPart10, fang_trail_points[number]);
                fang_trail_points[number][0].vy = TRAIL_HEIGHT;
                AddFangTrailPoint(&fang_trails[number], fang_trail_points[number]);
                number++;
            }
            task->number = number;
            PlayEffectSound(32, 64, 390);
        }
        if (task->frame == SECOND_TRAILS_FRAME) {
            number = task->number;
            for (i = 0; i < 3; i++) {
                made = FANG_TASK(StartEffectTask(DrawBloodFangTrailTask));
                made->step.vx = i * TRAIL_ANGLE + 1000;
                made->step.vz = 300;
                TRAIL_AHEAD(made) = -800;
                made->number = number;
                GetActorBonePosition(fang_attacker, battleModels[fang_attacker].attachPart10, fang_trail_points[number]);
                fang_trail_points[number][0].vy = TRAIL_HEIGHT;
                AddFangTrailPoint(&fang_trails[number], fang_trail_points[number]);
                number++;
            }
            task->number = number;
        }
        if (task->frame == HIT_FRAME) {
            GetActorBonePosition(fang_attacker, battleModels[fang_attacker].centerPart, &attackerPlace);
            made = FANG_TASK(StartEffectTask(StartBloodFangBurstTask));
            made->place.vx = task->place.vx;
            made->place.vy = attackerPlace.vy;
            made->place.vz = task->place.vz;
            i = battleModels[fang_attacker].bodyRadius + 256;
            if (i > 1900) {
                i = 1900;
            }
            made->step.vx = i;
            task->state = -1;
            PlayEffectSound(32, GetSoundPan(&made->place), 419);
        }
        task->frame++;
    }
}

/*
 * @routine m_sldfang 801B2D80 SetUpSledFangTask
 * WHAT IT DOES: Gets Sled Fang ready and starts it.
 * HOW: Runs as a task for one frame. Notes the target's middle, sets blue colours and the turning speeds of both kinds of trails, and empties the
 *      trails.
 * Entry: nothing; the target is in a global. Exit: this task ends, the timetable of Sled Fang runs.
 */
void SetUpSledFangTask(void)
{
    FangTask *task;

    task = FANG_TASK(current_effect_task);
    task->state = -1;
    task = FANG_TASK(StartEffectTask(DirectSledFangTask));
    GetActorBonePosition(fang_target, battleModels[fang_target].centerPart, &task->place);
    task->number = 0;
    fang_trail_look.farColour.r = 32;
    fang_trail_look.farColour.g = 32;
    fang_trail_look.farColour.b = 136;
    fang_trail_look.endColour.r = 0;
    fang_trail_look.endColour.g = 0;
    fang_trail_look.endColour.b = 8;
    fang_trail_look.spin = -48;
    fang_trail_look.winding = 64;
    blood_fang_trail_look.farColour.r = 40;
    blood_fang_trail_look.farColour.g = 40;
    blood_fang_trail_look.farColour.b = 160;
    blood_fang_trail_look.endColour.r = 0;
    blood_fang_trail_look.endColour.g = 0;
    blood_fang_trail_look.endColour.b = 8;
    blood_fang_trail_look.spin = -144;
    blood_fang_trail_look.winding = 82;
    ClearFangTrails();
}

/*
 * @routine m_sldfang 801B2ED4 SetUpBloodFangTask
 * WHAT IT DOES: Gets Blood Fang ready and starts it.
 * HOW: As for Sled Fang, with red colours.
 * Entry: nothing; the target is in a global. Exit: this task ends, the timetable of Blood Fang runs.
 */
void SetUpBloodFangTask(void)
{
    FangTask *task;

    task = FANG_TASK(current_effect_task);
    task->state = -1;
    task = FANG_TASK(StartEffectTask(DirectBloodFangTask));
    GetActorBonePosition(fang_target, battleModels[fang_target].centerPart, &task->place);
    task->number = 0;
    fang_trail_look.farColour.r = 136;
    fang_trail_look.farColour.g = 32;
    fang_trail_look.farColour.b = 32;
    fang_trail_look.endColour.r = 8;
    fang_trail_look.endColour.g = 0;
    fang_trail_look.endColour.b = 0;
    fang_trail_look.spin = -48;
    fang_trail_look.winding = 64;
    blood_fang_trail_look.farColour.r = 160;
    blood_fang_trail_look.farColour.g = 40;
    blood_fang_trail_look.farColour.b = 40;
    blood_fang_trail_look.endColour.r = 8;
    blood_fang_trail_look.endColour.g = 0;
    blood_fang_trail_look.endColour.b = 0;
    blood_fang_trail_look.spin = -144;
    blood_fang_trail_look.winding = 82;
    ClearFangTrails();
}

/*
 * @routine m_sldfang 801B3028 StartFangLimit
 * WHAT IT DOES: Starts Sled Fang or Blood Fang.
 * HOW: Starts the task of the packet buffers, loads the textures and takes the first of the targets. The rest begins with the next frame.
 * Entry: the targets as bits, the attacker, whether it is Blood Fang. Exit: the globals of the attack are set.
 */
void StartFangLimit(s32 targets, s32 attacker, s32 isBloodFang)
{
    s32 i;
    s32 count;

    fang_packet_task = &effect_tasks[StartEffectTask(FangPacketBufferTask)];
    EffectTexturesLoad(fang_textures, 0, 0, 0);
    fang_targets = targets;
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                fang_target = i;
            }
        }
    }
    fang_attacker = attacker;
    if (isBloodFang) {
        StartEffectTask(SetUpBloodFangTask);
    } else {
        StartEffectTask(SetUpSledFangTask);
    }
    fang_next_shard = 0;
}

/* The limit break Earth Rave: the attacker runs to the targets of five blows one after the other, strikes each, and goes back home. */
#include "earth_rave.h"

#define ATTACKER battleModels[earth_rave_attacker]

extern u8 effectTargetList[];
extern BlowResult pendingHits[];
extern u8 earth_rave_textures[];
extern s32 earth_rave_step_frames[];
extern s32 earth_rave_blow_frames[];
extern s32 earth_rave_dust_frames[];
extern s32 earth_rave_sound_frames[];
extern s32 earth_rave_sounds[];
extern ShownEffectTask *earth_rave_buffer_task;
extern s32 earth_rave_targets;
extern s32 earth_rave_attacker;
extern SVECTOR earth_rave_place;
extern SVECTOR earth_rave_goal;
extern SVECTOR earth_rave_step;
extern SVECTOR earth_rave_home;
extern SVECTOR earth_rave_home_turn;

extern void EarthRavePacketBufferTask(void);

/*
 * @routine m_erave 801B1784 PlaceEarthRaveAttacker
 * WHAT IT DOES: Finds where the attacker stands for one of the later blows.
 * HOW: In front of the target, in the direction the target looks, so far that both bodies have room. The attacker looks at the target.
 * Entry: which blow. Exit: the target; the place and the turn in the goal's global.
 */
s32 PlaceEarthRaveAttacker(s32 blow)
{
    s32 target;
    s32 distance;
    s32 angle;

    target = effectTargetList[blow];
    GetActorBonePosition(target, battleModels[target].centerPart, &earth_rave_goal);
    distance = (battleModels[earth_rave_attacker].bodyRadius * battleModels[earth_rave_attacker].scale >> 12) +
        (battleModels[target].bodyRadius * battleModels[target].scale >> 12);
    angle = battleModels[target].homeTurn;
    earth_rave_goal.vx += rsin(angle) * distance >> 12;
    earth_rave_goal.vz -= rcos(angle) * distance >> 12;
    earth_rave_goal.pad = angle + 0x800;
    return target;
}

/*
 * @routine m_erave 801B1904 PlaceEarthRaveFirstBlow
 * WHAT IT DOES: Finds where the attacker stands for the first blow.
 * HOW: On the straight line from its home to the target, so far away that both bodies have room. The attacker looks at the target.
 * Entry: which blow. Exit: the target; the place and the turn in the goal's global.
 */
s32 PlaceEarthRaveFirstBlow(s32 blow)
{
    s32 target;
    s32 distance;
    s32 angle;
    s32 turn;

    target = effectTargetList[blow];
    GetActorBonePosition(target, battleModels[target].centerPart, &earth_rave_goal);
    distance = (battleModels[earth_rave_attacker].bodyRadius * battleModels[earth_rave_attacker].scale >> 12) +
        (battleModels[target].bodyRadius * battleModels[target].scale >> 12);
    angle = ratan2(battleModels[target].place.vx - battleModels[earth_rave_attacker].place.vx,
        battleModels[target].place.vz - battleModels[earth_rave_attacker].place.vz);
    turn = 0x1000 - (angle + 0x800);
    earth_rave_goal.vx -= rsin(turn) * distance >> 12;
    earth_rave_goal.vz += rcos(turn) * distance >> 12;
    earth_rave_goal.pad = angle + 0x800;
    return target;
}

/*
 * @routine m_erave 801B1AD0 DirectEarthRaveTask
 * WHAT IT DOES: Runs Earth Rave frame by frame.
 * HOW: The background gets red, and dark again from frame 119 on. The attacker walks to the first target in frames 15 to 23 and back home in
 *      114 to 125. Tables say in which frames it goes to the next target, when a blow lands, when dust rises at its feet and when a sound
 *      comes. For each blow the battle is told of the hit. Frame 135 ends the task.
 * Entry: nothing; the running task counts dust in valueC, sounds in stepC and blows in stepD. Exit: the attacker's place and turn.
 */
void DirectEarthRaveTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *burst;
    EffectMessage *message;
    VECTOR way;
    u8 red;

    task = RUNNING_TASK;
    if (task->frame < 1) {
        red = 0;
    } else if (task->frame < 17) {
        red = task->frame * 3;
    } else if (task->frame >= 119) {
        red = 48 - (task->frame - 119) * 3;
    } else {
        red = 48;
    }
    battle_packet_pointer = AddScreenColour(red, 0, 0);
    if (!battle_paused) {
        if (task->frame == 0) {
            earth_rave_home = ATTACKER.place;
            earth_rave_place = earth_rave_home;
            earth_rave_home_turn = ATTACKER.turn;
            task->valueD = PlaceEarthRaveFirstBlow(task->stepD);
            ATTACKER.turn.vy = earth_rave_goal.pad;
        } else if (task->frame >= 15 && task->frame <= 20) {
            if (task->frame == 15) {
                way.vx = earth_rave_goal.vx - earth_rave_place.vx;
                way.vy = 0;
                way.vz = earth_rave_goal.vz - earth_rave_place.vz;
                VectorNormal(&way, &way);
                earth_rave_step.vx = way.vx * 50 >> 12;
                earth_rave_step.vz = way.vz * 50 >> 12;
            }
            earth_rave_place.vx += earth_rave_step.vx;
            earth_rave_place.vz += earth_rave_step.vz;
        } else if (task->frame >= 21 && task->frame <= 23) {
            if (task->frame == 21) {
                earth_rave_step.vx = (earth_rave_goal.vx - earth_rave_place.vx) / 3;
                earth_rave_step.vz = (earth_rave_goal.vz - earth_rave_place.vz) / 3;
            }
            earth_rave_place.vx += earth_rave_step.vx;
            earth_rave_place.vz += earth_rave_step.vz;
        } else if (task->frame >= 114 && task->frame <= 121) {
            if (task->frame == 114) {
                earth_rave_step.vx = (earth_rave_home.vx - earth_rave_place.vx) / 8;
                earth_rave_step.vz = (earth_rave_home.vz - earth_rave_place.vz) / 8;
            }
            earth_rave_place.vx += earth_rave_step.vx;
            earth_rave_place.vz += earth_rave_step.vz;
        } else if (task->frame >= 122 && task->frame <= 125) {
            earth_rave_place = earth_rave_home;
        }
        if (task->frame == earth_rave_step_frames[task->stepD] && task->stepD < BLOWS) {
            task->valueD = PlaceEarthRaveAttacker(task->stepD);
            earth_rave_place.vx = earth_rave_goal.vx;
            earth_rave_place.vz = earth_rave_goal.vz;
            ATTACKER.turn.vy = earth_rave_goal.pad;
        }
        if (task->frame == earth_rave_blow_frames[task->stepD] && task->stepD < BLOWS) {
            message = NewEffectMessage(10);
            message->target = task->valueD;
            message->angle = task->stepD;
            burst = START_TASK(EarthRaveBurstTask);
            GetActorBonePosition(earth_rave_attacker, battleModels[earth_rave_attacker].attachPart10, &burst->place);
            burst->valueD = task->stepD;
            burst->stepD = pendingHits[task->stepD].amount;
            task->stepD++;
        }
        if (task->frame == earth_rave_dust_frames[task->valueC]) {
            StartFootDust(earth_rave_attacker);
            task->valueC++;
        }
        if (task->frame == earth_rave_sound_frames[task->stepC]) {
            GetActorBonePosition(earth_rave_attacker, battleModels[earth_rave_attacker].attachPart10, &task->place);
            PlayEffectSound(32, GetSoundPan(&task->place), earth_rave_sounds[task->stepC]);
            task->stepC++;
        }
        ATTACKER.place = earth_rave_place;
        if (task->frame >= 135) {
            ATTACKER.place = earth_rave_home;
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_erave 801B2200 StartEarthRaveTimetableTask
 * WHAT IT DOES: Starts the timetable of Earth Rave one frame after the way in.
 * HOW: Ends itself at once and sets the counts of blows, dust and sounds to 0.
 * Entry: nothing. Exit: the director's task runs.
 */
void StartEarthRaveTimetableTask(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(DirectEarthRaveTask);
    task->valueC = 0;
    task->stepC = 0;
    task->stepD = 0;
}

/*
 * @routine m_erave 801B226C StartEarthRave
 * WHAT IT DOES: Starts the limit break Earth Rave.
 * HOW: Starts the task that changes the packet buffers, loads the textures and starts the attack.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void StartEarthRave(s32 targets, s32 attacker)
{
    earth_rave_buffer_task = &((ShownEffectTask *)effect_tasks)[StartEffectTask(EarthRavePacketBufferTask)];
    EffectTexturesLoad(earth_rave_textures, 0, 0, 0);
    StartEffectTask(StartEarthRaveTimetableTask);
    earth_rave_targets = targets;
    earth_rave_attacker = attacker;
}

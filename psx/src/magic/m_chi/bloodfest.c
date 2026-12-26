/* Yuffie's limit break Bloodfest: ten blows, each from a random side of its target. */

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define BLOWS 10
#define JUMP_DISTANCE 1500              /* from the edge of the target's body */
#define TRAIL_LENGTH 200
#define TRAIL_COLOUR 0x208020

/* One part of an actor's body, as it is drawn. */
typedef struct {
    u8 unk00[0x34];
} BloodfestPart;

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: the part a trail hangs on */
    u8 unk032[0x12E];
    s16 turnX, turnY, turnZ;    /* 160 */
    s16 unk166;                 /* 166 */
    s16 x, y, z;                /* 168 */
    s16 unk16E[3];              /* 16E */
    BloodfestPart parts[1];     /* 174: more follow */
    u8 unk1A8[0x9F4];
} BloodfestActor;

/* An actor's place and turn as vectors. */
#define ACTOR_PLACE(actor) ((SVECTOR *)&battleModels[actor].x)
#define ACTOR_TURN(actor) ((SVECTOR *)&battleModels[actor].turnX)

extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s32 sound_third_value;
extern u8 effectTargetList[];
extern BloodfestActor battleModels[];

extern u8 bloodfest_textures[];
extern s16 bloodfest_blow_frames[];
extern s16 bloodfest_hit_frames[];
extern s16 bloodfest_blow;
extern s16 bloodfest_hit_countdown;
extern SVECTOR bloodfest_work_place;
extern SVECTOR bloodfest_strike_place;
extern s16 bloodfest_target;
extern s16 bloodfest_attacker;
extern s16 bloodfest_targets;
extern SVECTOR bloodfest_centre;

extern void RunSoundCommand(void);
extern void StartWeaponTrail(BloodfestPart *part, s32 length, s32 colour, s32 fadeFrames, s32 frames);

extern void BloodfestPacketBufferTask(void);
extern void UpdateBloodfestBurst(void);

/*
 * @routine m_chi 801B0140 RunBloodfest
 * WHAT IT DOES: Runs the ten blows.
 * HOW: When a blow begins, by a table of frames, the attacker is put on a circle round the next target of the list, at a random angle and
 *      turned to it, and its weapon part starts a trail that lasts until the next blow. A second table gives the frame of
 *      the hit: then the battle is told, the picture of the hit starts at the target's middle and the sound is played.
 *      Frame 130 gives the stage its light back.
 * Entry: nothing; the running task holds the attacker. Exit: nothing.
 */
void RunBloodfest(void)
{
    MovingEffectTask *task;
    EffectMessage *message;
    s32 started;
    s16 angle;
    s16 reach;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (bloodfest_blow < BLOWS && task->frame == bloodfest_blow_frames[bloodfest_blow]) {
            bloodfest_attacker = task->otherActor;
            bloodfest_target = effectTargetList[bloodfest_blow];
            bloodfest_work_place.vx = ACTOR_PLACE(bloodfest_target)->vx;
            bloodfest_work_place.vy = ACTOR_PLACE(bloodfest_target)->vy;
            bloodfest_work_place.vz = ACTOR_PLACE(bloodfest_target)->vz;
            angle = rand() % 0x1000;
            reach = battleModels[bloodfest_target].bodyRadius + JUMP_DISTANCE;
            bloodfest_work_place.vx += rsin(angle) * reach >> 12;
            bloodfest_strike_place.vx = bloodfest_work_place.vx;
            bloodfest_strike_place.vy = 0;
            bloodfest_work_place.vz += rcos(angle) * reach >> 12;
            bloodfest_strike_place.vz = bloodfest_work_place.vz;
            ACTOR_PLACE(task->otherActor)->vx = bloodfest_strike_place.vx;
            ACTOR_PLACE(task->otherActor)->vy = bloodfest_strike_place.vy;
            ACTOR_PLACE(task->otherActor)->vz = bloodfest_strike_place.vz;
            ACTOR_TURN(task->otherActor)->vx = 0;
            ACTOR_TURN(task->otherActor)->vy = angle;
            ACTOR_TURN(task->otherActor)->vz = 0;
            bloodfest_hit_countdown = bloodfest_hit_frames[bloodfest_blow] - bloodfest_blow_frames[bloodfest_blow];
            StartWeaponTrail(&battleModels[bloodfest_attacker].parts[battleModels[bloodfest_attacker].attachPart6], TRAIL_LENGTH, TRAIL_COLOUR, 4,
                          bloodfest_blow_frames[bloodfest_blow + 1] - bloodfest_blow_frames[bloodfest_blow]);
        }
        if (bloodfest_hit_countdown > 0) {
            bloodfest_hit_countdown--;
            if (bloodfest_hit_countdown == 0) {
                message = NewEffectMessage(10);
                message->target = bloodfest_target;
                message->angle = bloodfest_blow;
                started = StartEffectTask(UpdateBloodfestBurst);
                GetActorBonePosition(bloodfest_target, battleModels[bloodfest_target].centerPart, &effect_tasks[started].place);
                sound_command = 33;
                sound_first_value = GetSoundPan(&bloodfest_strike_place);
                sound_second_value = 345;
                sound_third_value = 322;
                RunSoundCommand();
                bloodfest_blow++;
            }
        }
        task->frame++;
        if (task->frame == 130) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_chi 801B061C StartBloodfestTask
 * WHAT IT DOES: Starts Bloodfest.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, finds the middle of the targets, starts the blows
 *      and turns the stage dark red.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartBloodfestTask(s32 targets, s32 attacker)
{
    StartEffectTask(BloodfestPacketBufferTask);
    EffectTexturesLoad(bloodfest_textures, 0, 0, 0);
    bloodfest_targets = targets;
    GetTargetsCentre(targets, &bloodfest_centre);
    effect_tasks[StartEffectTask(RunBloodfest)].otherActor = attacker;
    stage_colour_blue = stage_colour_green = 0;
    stage_colour_red = 64;
    FadeStageBrightness(0x1000, 10);
}

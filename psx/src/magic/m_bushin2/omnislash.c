/* The course of Cloud's limit break Omnislash: the start, the timetable of its fifteen blows, and the buffers for its packets. */
#include "omnislash.h"

#define BLOW_DELAY 42                   /* frames between the time in the tables and the real one */
#define JUMP_DISTANCE 1500              /* from the edge of the target's body */
#define TRAIL_LENGTH 800
#define TRAIL_COLOUR 0x208020
#define LAST_CUTS 4
#define LIES_FLAT (-1)                  /* in the table of the cuts' turns */

/* ActorLook.flags */
#define LOOK_HOLDS 2
#define LOOK_HOLD_BITS 3

/* stage_hide_flags */
#define HIDE_STAGE 7

/* What the show keeps of each actor beside its model. */
typedef struct {
    u8 unk00[0xC];              /* 00 */
    s16 flags;                  /* 0C */
    u8 unk0E[0x66];             /* 0E */
} ActorLook;

/* An actor's weapon. */
typedef struct {
    u8 unk00[8];                /* 00 */
    BodyPart root;              /* 08 */
    u8 unk3C[4];                /* 3C */
} ActorWeapon;

typedef struct {
    s16 red, green, blue;       /* 00 */
} StageColour;

/* The command for the sound driver and its values. */
extern s16 sound_command[];
extern s32 sound_first_value;
extern s32 sound_second_value;

extern s16 stage_fade_level;
extern ActorWeapon actor_weapons[];
extern u8 cinematicEffectActive;
extern ActorLook actorLooks[];
extern u8 effectTargetList[];
extern s16 effect_task_count;

extern u8 omnislash_textures[];
extern s16 omnislash_over;
extern void *omnislash_packet_buffers[2];
extern s16 omnislash_blow_starts[BLOWS + 1];
extern s16 omnislash_blow_lands[BLOWS];
extern s16 omnislash_cut_sizes[BLOWS];
extern s16 omnislash_cut_turns[BLOWS];
extern s16 omnislash_spark_sizes[BLOWS];
extern s16 omnislash_spark_times[BLOWS];
extern s16 omnislash_streak_counts[BLOWS];
extern s16 omnislash_ring_sizes[BLOWS];
extern StageColour omnislash_stage_colours[BLOWS];
extern s16 omnislash_blow_number;
extern s16 omnislash_frames_to_hit;
extern SVECTOR omnislash_target_place;
extern SVECTOR omnislash_stand_place;
extern s16 omnislash_actor_turn;
extern s16 omnislash_target;
extern s16 omnislash_target_mask;
extern SVECTOR omnislash_targets_center;

extern void RunSoundCommand(void);
extern void StartWeaponTrail(BodyPart *part, s32 length, s32 colour, s32 fadeFrames, s32 frames);

/* Plays a sound from the side where Cloud stands. */
#define PLAY_FROM_ACTOR(command, sound) \
    sound_command[0] = (command); \
    sound_first_value = GetSoundPan(&ACTOR_ROOT(omnislash_actor)->place); \
    sound_second_value = (sound); \
    RunSoundCommand()

/* Gives a streak the way the point lies after the turn. */
#define SET_STREAK_WAY(streak) \
    RotMatrix(&turn, &matrix); \
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0; \
    SetRotMatrix(&matrix); \
    SetTransMatrix(&matrix); \
    RotTransSV(&point, &(streak)->step, &flag)

/*
 * @routine m_bushin2 801B0030 OmnislashPacketBufferTask
 * WHAT IT DOES: Gives Omnislash the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. The second buffer lies where the textures were, which are in
 *      video memory by then. The task ends itself when fewer than two effects' tasks are left.
 * Entry: nothing; the running task's frame says which buffer is next. Exit: the packet pointer.
 */
void OmnislashPacketBufferTask(void)
{
    MovingEffectTask *task;

    task = RUNNING_PART;
    omnislash_packet_pointer = omnislash_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_bushin2 801B20A4 RunOmnislash
 * WHAT IT DOES: Runs Omnislash frame by frame: the glow round Cloud, the run, the fifteen blows, the leap before the last one and the flash at the
 *      end.
 * HOW: Frame 0 starts the aura, frame 20 the first glow. From frame 69 to 71 the actor runs towards the first target. Frames 169, 171, 185 and 250
 *      start the backdrop, the ring at the feet, the second glow and the white flash. The animation of the actor is held in three stretches (18 to
 *      59, 185 to 234, 245 to 269). Each blow begins 42 frames after the time in a table: the actor is put in front of the next target, a trail
 *      follows the sword, and after some frames, given by a second table, the blow lands. Then the battle is told of the hit, sparks fly from the
 *      target, and for the first 14 blows a cut, streaks, a ring and a new colour of the stage come from tables; at the fourteenth the stage is
 *      hidden. The last blow shows four crossed cuts and streaks in all directions. From the sixth blow on a wave is shown as well. Frame 280 ends
 *      the effect.
 * Entry: nothing; the running task has the actor's first place and the step of the run. Exit: the actor stands where the last blow left it.
 */
void RunOmnislash(void)
{
    MATRIX matrix;
    SVECTOR turn;
    SVECTOR point;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *part;
    EffectMessage *message;
    s16 amount;                         /* a distance, an angle or a size */
    s16 streakCount;
    s16 speed;
    s16 i;

    task = RUNNING_PART;
    if (!battle_paused) {
        if (task->frame >= 69 && task->frame < 72) {
            battleModels[omnislash_actor].x += task->step.vx;
            battleModels[omnislash_actor].z += task->step.vz;
            StartOmnislashDust(ACTOR_PLACE(omnislash_actor), 200, -100, 2);
        }
        if (task->frame == 69) {
            PLAY_FROM_ACTOR(40, 26);
        }
        if (task->frame == 18 || task->frame == 185 || task->frame == 245) {
            actorLooks[omnislash_actor].flags |= LOOK_HOLDS;
        }
        if (task->frame == 60 || task->frame == 235 || task->frame == 270) {
            actorLooks[omnislash_actor].flags &= 0xFFFF - LOOK_HOLD_BITS;
        }
        if (task->frame == 0) {
            part = START_PART(DrawOmnislashAura);
            PUT_ON_ACTOR(part, omnislash_actor);
            part->place.vy = 0;
            PLAY_FROM_ACTOR(40, 654);
        }
        if (task->frame == 20) {
            START_PART(DrawOmnislashGlow)->valueD = 0x6000;
            PLAY_FROM_ACTOR(41, 392);
        }
        if (task->frame == 30) {
            PLAY_FROM_ACTOR(40, 0);
        }
        if (task->frame == 185) {
            START_PART(DrawOmnislashLeapGlow)->valueD = 128;
        }
        if (task->frame == 185) {
            PLAY_FROM_ACTOR(40, 577);
        }
        if (task->frame == 219) {
            PLAY_FROM_ACTOR(40, 393);
        }
        if (task->frame == 171) {
            part = START_PART(DrawOmnislashLeapRing);
            PUT_ON_ACTOR(part, omnislash_actor);
            part->place.vy = 0;
            PLAY_FROM_ACTOR(40, 48);
        }
        if (task->frame >= 171 && task->frame < 181) {
            GetActorBonePosition(omnislash_actor, battleModels[omnislash_actor].attachPart11, &point);
            StartOmnislashDust(&point, 100, 100, 1);
        }
        if (task->frame == 169) {
            part = START_PART(DrawOmnislashBackdrop);
            part->place.vx = 0;
            part->place.vy = -1000;
            part->place.vz = 16000;
        }
        if (task->frame == 250) {
            StartEffectTask(FlashOmnislashScreen);
        }
        if (omnislash_blow_number < BLOWS && task->frame == omnislash_blow_starts[omnislash_blow_number] + BLOW_DELAY) {
            omnislash_target = effectTargetList[omnislash_blow_number];
            omnislash_target_place.vx = ACTOR_PLACE(omnislash_target)->vx;
            omnislash_target_place.vy = ACTOR_PLACE(omnislash_target)->vy;
            omnislash_target_place.vz = ACTOR_PLACE(omnislash_target)->vz;
            if (omnislash_target_place.vz < task->place.vz) {
                omnislash_actor_turn = 0;
            } else {
                omnislash_actor_turn = 0x800;
            }
            amount = battleModels[omnislash_target].bodyRadius + JUMP_DISTANCE;
            omnislash_stand_place.vx = omnislash_target_place.vx + (rsin(omnislash_actor_turn) * amount >> 12);
            omnislash_stand_place.vy = 0;
            omnislash_stand_place.vz = omnislash_target_place.vz + (rcos(omnislash_actor_turn) * amount >> 12);
            ACTOR_PLACE(omnislash_actor)->vx = omnislash_stand_place.vx;
            ACTOR_PLACE(omnislash_actor)->vy = omnislash_stand_place.vy;
            ACTOR_PLACE(omnislash_actor)->vz = omnislash_stand_place.vz;
            ACTOR_TURN(omnislash_actor)->vx = 0;
            ACTOR_TURN(omnislash_actor)->vy = omnislash_actor_turn;
            ACTOR_TURN(omnislash_actor)->vz = 0;
            omnislash_frames_to_hit = omnislash_blow_lands[omnislash_blow_number] - omnislash_blow_starts[omnislash_blow_number];
            StartWeaponTrail(&actor_weapons[omnislash_actor].root, TRAIL_LENGTH, TRAIL_COLOUR, 4, omnislash_blow_starts[omnislash_blow_number + 1] - omnislash_blow_starts[omnislash_blow_number]);
            GetActorBonePosition(omnislash_actor, battleModels[omnislash_actor].attachPart11, &point);
            StartOmnislashDust(&point, 200, -100, 4);
        }
        if (omnislash_frames_to_hit > 0) {
            omnislash_frames_to_hit--;
            if (omnislash_frames_to_hit == 0) {
                message = NewEffectMessage(10);
                message->target = omnislash_target;
                message->angle = omnislash_blow_number;
                part = START_PART(StartOmnislashSparks);
                part->target = omnislash_target;
                part->valueD = omnislash_spark_sizes[omnislash_blow_number];
                part->valueC = omnislash_spark_times[omnislash_blow_number];
                if (omnislash_blow_number != LAST_BLOW) {
                    part = START_PART(DrawOmnislashCut);
                    PUT_ON_ACTOR(part, omnislash_target);
                    amount = omnislash_cut_turns[omnislash_blow_number];
                    if (amount == LIES_FLAT) {
                        turn.vx = 0x400;
                        turn.vy = 0;
                        turn.vz = 0;
                    } else {
                        turn.vx = 0;
                        turn.vy = omnislash_actor_turn;
                        turn.vz = amount;
                    }
                    part->step.vx = turn.vx;
                    part->step.vy = turn.vy;
                    part->step.vz = turn.vz;
                    part->valueD = omnislash_cut_sizes[omnislash_blow_number];
                    part->stepD = 0;
                    part->valueC = 4;
                    streakCount = omnislash_streak_counts[omnislash_blow_number];
                    if (streakCount > 0) {
                        streakCount <<= 1;
                        amount = 0x1000 / streakCount;
                        for (i = 0; i < streakCount; i++) {
                            speed = rand() % 200 + 200;
                            part = START_PART(DrawOmnislashStreak);
                            PUT_ON_ACTOR(part, omnislash_target);
                            point.vx = rsin(i * amount) * speed >> 12;
                            point.vy = 0;
                            point.vz = rcos(i * amount) * speed >> 12;
                            SET_STREAK_WAY(part);
                            part->valueD = rand() % 0x6000 + 0x2000;
                        }
                    }
                    amount = omnislash_ring_sizes[omnislash_blow_number];
                    if (amount > 0) {
                        part = START_PART(DrawOmnislashTargetRing);
                        PUT_ON_ACTOR(part, omnislash_target);
                        part->place.vy = 0;
                        part->valueD = amount;
                    }
                    if (omnislash_blow_number <= 13) {
                        if (omnislash_blow_number == 13) {
                            stage_hide_flags |= HIDE_STAGE;
                        } else {
                            stage_colour_red = omnislash_stage_colours[omnislash_blow_number].red;
                            stage_colour_green = omnislash_stage_colours[omnislash_blow_number].green;
                            stage_colour_blue = omnislash_stage_colours[omnislash_blow_number].blue;
                        }
                    }
                    PLAY_FROM_ACTOR(40, 316);
                    PLAY_FROM_ACTOR(41, 27);
                } else {
                    for (i = 0; i < LAST_CUTS; i++) {
                        part = START_PART(DrawOmnislashLastCut);
                        PUT_ON_ACTOR(part, omnislash_target);
                        part->step.vx = 0;
                        part->step.vy = 0;
                        part->step.vz = i * 0x200;
                        part->valueD = omnislash_cut_sizes[LAST_BLOW];
                        part->stepD = 0;
                        part->valueC = 6;
                    }
                    for (i = 0; i < omnislash_streak_counts[LAST_BLOW]; i++) {
                        part = START_PART(DrawOmnislashStreak);
                        PUT_ON_ACTOR(part, omnislash_target);
                        point.vx = 0;
                        point.vy = 0;
                        point.vz = rand() % 200 + 400;
                        turn.vx = rand() % 0x1000;
                        turn.vy = rand() % 0x1000;
                        turn.vz = 0;
                        SET_STREAK_WAY(part);
                        part->valueD = rand() % 0x2000 + 0x6000;
                    }
                    PLAY_FROM_ACTOR(40, 645);
                    PLAY_FROM_ACTOR(41, 554);
                }
                if (omnislash_blow_number >= 5) {
                    part = START_PART(DrawOmnislashWave);
                    PUT_ON_ACTOR(part, omnislash_target);
                    part->valueD = 0x3000;
                    part->stepD = 0;
                }
                omnislash_blow_number++;
            }
        }
        if (task->frame == 265) {
            stage_hide_flags &= 0xFF - HIDE_STAGE;
            stage_fade_level = 0;
        }
        task->frame++;
        if (task->frame == 280) {
            cinematicEffectActive = 0;
            omnislash_over = 1;
            task->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B352C StartOmnislash
 * WHAT IT DOES: Starts Omnislash and gives the stage a dark red light.
 * HOW: Sends the textures to video memory. Works out a place 1500 units and the body's radius in front of the first target, and a quarter of the way
 *      there as the step of the run. The stage fades to red 96 in 10 frames, the effect takes the camera, and the list of the streaks is emptied.
 * Entry: the mask of the targets, the actor. Exit: nothing.
 */
void StartOmnislash(s32 targets, s32 actor)
{
    MovingEffectTask *task;
    SVECTOR unused;
    s16 reach;

    StartEffectTask(OmnislashPacketBufferTask);
    EffectTexturesLoad(omnislash_textures, 0, 0, 0);
    omnislash_target_mask = targets;
    omnislash_actor = actor;
    GetTargetsCentre(targets, &omnislash_targets_center);
    task = START_PART(RunOmnislash);
    task->place.vx = ACTOR_PLACE(actor)->vx;
    task->place.vy = ACTOR_PLACE(actor)->vy;
    task->place.vz = ACTOR_PLACE(actor)->vz;
    task->step.vx = ACTOR_PLACE(effectTargetList[0])->vx;
    task->step.vy = ACTOR_PLACE(effectTargetList[0])->vy;
    task->step.vz = ACTOR_PLACE(effectTargetList[0])->vz;
    reach = battleModels[effectTargetList[0]].bodyRadius + JUMP_DISTANCE;
    task->step.vz += task->place.vz > task->step.vz ? reach : -reach;
    task->step.vx = (task->step.vx - task->place.vx) / 4;
    task->step.vz = (task->step.vz - task->place.vz) / 4;
    stage_colour_blue = stage_colour_green = 0;
    stage_colour_red = 96;
    FadeStageBrightness(0x1000, 10);
    cinematicEffectActive = 1;
    StartOmnislashStreaks();
}

/* Yuffie's limit break Doom of the Living: fifteen blows, each from a random side of its target. */

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define BLOWS 15
#define JUMP_DISTANCE 1500              /* from the edge of the target's body */
#define TRAIL_LENGTH 200
#define TRAIL_COLOUR 0x208020
#define DROPS 30                        /* that fly from the target at each hit */
#define BURST_FRAMES 10
#define DROP_FRAMES 8
#define RING_FRAMES 10
#define FRAME_END 170
#define MESSAGE_LIMIT_HIT 10

/* One part of an actor's body, as it is drawn. */
typedef struct {
    u8 unk00[0x34];
} DoomPart;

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
    DoomPart parts[1];          /* 174: more follow */
    u8 unk1A8[0x9F4];
} DoomActor;

/* An actor's place and turn as vectors. */
#define ACTOR_PLACE(actor) ((SVECTOR *)&battleModels[actor].x)
#define ACTOR_TURN(actor) ((SVECTOR *)&battleModels[actor].turnX)

/* The head of an animated sprite's data, with the number of its pictures as a whole word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;

extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s32 sound_third_value;
extern u8 effectTargetList[];
extern DoomActor battleModels[];

extern s32 doom_of_the_living_ring_model_second[];
extern s32 doom_of_the_living_ring_model_first[];
extern TintedSpriteRequest doom_of_the_living_rising_light_request;
extern SpriteAnimation *doom_of_the_living_rising_light_animations[];
extern SpriteFrameRequest doom_of_the_living_burst_request;
extern LongAnimation *doom_of_the_living_burst_animations[];
extern TintedSpriteRequest doom_of_the_living_drop_request;
extern ModelDrawRequest doom_of_the_living_ring_request;
extern SVECTOR doom_of_the_living_ring_turn;
extern s16 doom_of_the_living_blow_frames[];
extern s16 doom_of_the_living_hit_frames[];
extern s16 doom_of_the_living_blow;
extern s16 doom_of_the_living_hit_countdown;
extern SVECTOR doom_of_the_living_work_place;
extern SVECTOR doom_of_the_living_strike_place;
extern s16 doom_of_the_living_target;
extern s16 doom_of_the_living_attacker;
extern void *doom_of_the_living_packet_pointer;

extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);
extern void RunSoundCommand(void);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void StartHitMarkScaled(s32 actor, s32 mark, s32 size);
extern void StartWeaponTrail(DoomPart *part, s32 length, s32 colour, s32 fadeFrames, s32 frames);

/*
 * @routine m_seija 801B0088 DrawDoomOfTheLivingRisingLight
 * WHAT IT DOES: Draws a picture that rises and goes out. Nothing known reaches it.
 * HOW: One of several pictures. It rises by 400 and gets darker in each frame, and ends after 10.
 * Entry: nothing; the running task holds the place and, in stepD, which picture. Exit: the packet pointer moves on.
 */
void DrawDoomOfTheLivingRisingLight(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1000, 0);
    doom_of_the_living_rising_light_request.animation = doom_of_the_living_rising_light_animations[task->stepD];
    doom_of_the_living_rising_light_request.colour.r = doom_of_the_living_rising_light_request.colour.g = doom_of_the_living_rising_light_request.colour.b = 128 - task->frame * 12;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&doom_of_the_living_rising_light_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vy -= 400;
        task->frame++;
        if (task->frame == BURST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_seija 801B018C UpdateDoomOfTheLivingBurst
 * WHAT IT DOES: Draws the burst of a hit.
 * HOW: One of three animations, at three times its size; it ends after its last picture.
 * Entry: nothing; the running task holds the place and, in stepD, which animation. Exit: the packet pointer moves on.
 */
void UpdateDoomOfTheLivingBurst(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x3000, 0);
    doom_of_the_living_burst_request.animation = (SpriteAnimation *)doom_of_the_living_burst_animations[task->stepD];
    doom_of_the_living_burst_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&doom_of_the_living_burst_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == doom_of_the_living_burst_animations[task->stepD]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_seija 801B0280 UpdateDoomOfTheLivingDrop
 * WHAT IT DOES: Draws one of the drops that fly from the target.
 * HOW: Always the same picture, darker in each frame. It goes straight on and ends after 8 frames.
 * Entry: nothing; the running task holds the place, the step and, in stepD, which picture. Exit: the packet pointer moves on.
 */
void UpdateDoomOfTheLivingDrop(void)
{
    MovingEffectTask *drop;

    drop = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&drop->place, 0x2000, 0);
    doom_of_the_living_drop_request.frame = drop->stepD;
    doom_of_the_living_drop_request.colour.r = doom_of_the_living_drop_request.colour.g = doom_of_the_living_drop_request.colour.b = 128 - drop->frame * 16;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&doom_of_the_living_drop_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        drop->place.vx += drop->step.vx;
        drop->place.vy += drop->step.vy;
        drop->place.vz += drop->step.vz;
        drop->frame++;
        if (drop->frame == DROP_FRAMES) {
            drop->state = -1;
        }
    }
}

/*
 * @routine m_seija 801B038C UpdateDoomOfTheLivingRing
 * WHAT IT DOES: Draws the ring of light on the ground under a hit.
 * HOW: Two models with the same matrix. While they turn, they spread as the sine rises and sink from one and a half times their height; their light
 *      goes out. It ends after 10 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void UpdateDoomOfTheLivingRing(void)
{
    MATRIX matrix;
    MATRIX seen;
    VECTOR scale;
    MovingEffectTask *ring;

    ring = &effect_tasks[current_effect_task];
    doom_of_the_living_ring_turn.vy = ring->frame * 512;
    RotMatrix(&doom_of_the_living_ring_turn, &matrix);
    scale.vx = scale.vz = rsin(ring->frame * 102) * 0x7F00 >> 12;
    scale.vy = 0x1800 - (rsin(ring->frame * 102) * 0x1000 >> 12);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    SetFarColor(0, 0, 0);
    doom_of_the_living_ring_request.fade = ring->frame * 409;
    doom_of_the_living_ring_request.model = doom_of_the_living_ring_model_first;
    doom_of_the_living_packet_pointer = DrawEffectModel(&doom_of_the_living_ring_request, battle_frame->depths, 12, doom_of_the_living_packet_pointer);
    doom_of_the_living_ring_request.model = doom_of_the_living_ring_model_second;
    doom_of_the_living_packet_pointer = DrawEffectModel(&doom_of_the_living_ring_request, battle_frame->depths, 12, doom_of_the_living_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == RING_FRAMES) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_seija 801B0580 RunDoomOfTheLivingRing
 * WHAT IT DOES: Starts the ring of light under a hit.
 * HOW: In its first frame, at its own place. It ends after 12 frames.
 * Entry: nothing; the running task holds the place. Exit: nothing.
 */
void RunDoomOfTheLivingRing(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ring;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            ring = &effect_tasks[StartEffectTask(UpdateDoomOfTheLivingRing)];
            ring->place.vx = task->place.vx;
            ring->place.vy = task->place.vy;
            ring->place.vz = task->place.vz;
        }
        task->frame++;
        if (task->frame == 12) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_seija 801B0638 RunDoomOfTheLiving
 * WHAT IT DOES: Runs the fifteen blows.
 * HOW: When a blow begins, by a table of frames, the attacker is put on a circle round the next target of the list, at a random angle and
 *      turned to it, and its weapon part starts a trail that lasts until the next blow. A second table gives the frame of
 *      the hit: then the battle is told and the hit's mark, burst, drops, ring, sound and white flash start. The drops go random ways: the same place
 *      record now holds the way before it is turned. Frame 170 gives the stage its light back.
 * Entry: nothing; the running task holds the attacker. Exit: nothing.
 */
void RunDoomOfTheLiving(void)
{
    MATRIX matrix;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *made;
    EffectMessage *message;
    s16 i;
    s16 reach;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (doom_of_the_living_blow < BLOWS && task->frame == doom_of_the_living_blow_frames[doom_of_the_living_blow]) {
            doom_of_the_living_attacker = task->otherActor;
            doom_of_the_living_target = effectTargetList[doom_of_the_living_blow];
            doom_of_the_living_work_place.vx = ACTOR_PLACE(doom_of_the_living_target)->vx;
            doom_of_the_living_work_place.vy = ACTOR_PLACE(doom_of_the_living_target)->vy;
            doom_of_the_living_work_place.vz = ACTOR_PLACE(doom_of_the_living_target)->vz;
            angle = rand() % 0x1000;
            reach = battleModels[doom_of_the_living_target].bodyRadius + JUMP_DISTANCE;
            doom_of_the_living_strike_place.vx = doom_of_the_living_work_place.vx + (rsin(angle) * reach >> 12);
            doom_of_the_living_strike_place.vy = 0;
            doom_of_the_living_strike_place.vz = doom_of_the_living_work_place.vz + (rcos(angle) * reach >> 12);
            ACTOR_PLACE(task->otherActor)->vx = doom_of_the_living_strike_place.vx;
            ACTOR_PLACE(task->otherActor)->vy = doom_of_the_living_strike_place.vy;
            ACTOR_PLACE(task->otherActor)->vz = doom_of_the_living_strike_place.vz;
            ACTOR_TURN(task->otherActor)->vx = 0;
            ACTOR_TURN(task->otherActor)->vy = angle;
            ACTOR_TURN(task->otherActor)->vz = 0;
            doom_of_the_living_hit_countdown = doom_of_the_living_hit_frames[doom_of_the_living_blow] - doom_of_the_living_blow_frames[doom_of_the_living_blow];
            StartWeaponTrail(&battleModels[doom_of_the_living_attacker].parts[battleModels[doom_of_the_living_attacker].attachPart6], TRAIL_LENGTH, TRAIL_COLOUR, 4,
                          doom_of_the_living_blow_frames[doom_of_the_living_blow + 1] - doom_of_the_living_blow_frames[doom_of_the_living_blow]);
        }
        if (doom_of_the_living_hit_countdown > 0) {
            doom_of_the_living_hit_countdown--;
            if (doom_of_the_living_hit_countdown == 0) {
                message = NewEffectMessage(MESSAGE_LIMIT_HIT);
                message->target = doom_of_the_living_target;
                message->angle = doom_of_the_living_blow;
                StartHitMarkScaled(doom_of_the_living_target, 35, 0xC00);
                made = &effect_tasks[StartEffectTask(UpdateDoomOfTheLivingBurst)];
                GetActorBonePosition(doom_of_the_living_target, battleModels[doom_of_the_living_target].centerPart, &made->place);
                made->stepD = rand() % 3;
                for (i = 0; i < DROPS; i++) {
                    made = &effect_tasks[StartEffectTask(UpdateDoomOfTheLivingDrop)];
                    GetActorBonePosition(doom_of_the_living_target, battleModels[doom_of_the_living_target].centerPart, &made->place);
                    doom_of_the_living_work_place.vx = 0;
                    doom_of_the_living_work_place.vy = 0;
                    doom_of_the_living_work_place.vz = rand() % 200 + 200;
                    turn.vx = rand() % 0x1000;
                    turn.vy = rand() % 0x1000;
                    turn.vz = 0;
                    RotMatrixZYX(&turn, &matrix);
                    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                    SetRotMatrix(&matrix);
                    SetTransMatrix(&matrix);
                    RotTransSV(&doom_of_the_living_work_place, &made->step, &flag);
                    made->stepD = rand() % 3;
                }
                made = &effect_tasks[StartEffectTask(RunDoomOfTheLivingRing)];
                GetActorBonePosition(doom_of_the_living_target, battleModels[doom_of_the_living_target].centerPart, &made->place);
                made->place.vy = 0;
                sound_command = 33;
                sound_first_value = GetSoundPan(&doom_of_the_living_work_place);
                sound_second_value = 341;
                sound_third_value = 322;
                RunSoundCommand();
                battle_packet_pointer = AddScreenColour(128, 128, 128);
                doom_of_the_living_blow++;
            }
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

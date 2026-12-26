/* Flame Thrower: bits of fire that fly from the attacker to the targets, from one body part or from two. There are flames in the texture's own
 * colours, in a second set of colours, and in both by turns. */
#include "../m_faiga/fire_and_ice.h"

#define FLAME_BITS 200
#define OWN_PALETTE 0x8000              /* SpriteFrameRequest.frame: the request gives the palette */
#define SECOND_PALETTE 0x40
#define EMIT_FRAMES 18
#define HIT_FRAME 30
#define STREAM_HEIGHT -500              /* where a stream on several targets goes to */

/* What a stream of fire looks like. */
#define FLAMES_PLAIN 0
#define FLAMES_SECOND 1
#define FLAMES_MIXED 2

/* One bit of fire. */
typedef struct {
    s16 state;                  /* 00: -1 when it is free */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: where it began */
    SVECTOR way;                /* 0C: how far it flies */
    s16 height;                 /* 14: added to its height */
    s16 heightStep;             /* 16 */
    s16 heightGrowth;           /* 18 */
    s16 angle;                  /* 1A: how much of a wave it passes in twenty frames */
    s16 palette;                /* 1C */
    s16 life;                   /* 1E: its number of frames */
} FlameBit;

/* A stream of fire. */
typedef struct {
    s16 actor;                  /* 00: the target of a single stream, the attacker of a double one; -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR way;                /* 0C */
    s16 angle;                  /* 14: how far two streams are turned apart */
    s16 angleStep;              /* 16 */
    s16 unk18[4];               /* 18 */
} StreamTask;

/* What two streams from body parts work with, in the fast RAM. */
typedef struct {
    SVECTOR way;                /* 00: a turn before that */
    SVECTOR place;              /* 08 */
    MATRIX matrix;              /* 10 */
} TwinWork;

/* The same for streams from two points of one part. */
typedef struct {
    SVECTOR way;                /* 00: a turn before that */
    SVECTOR place;              /* 08 */
    VECTOR first;               /* 10 */
    VECTOR second;              /* 20 */
    MATRIX matrix;              /* 30 */
    u8 unk50[0x20];             /* 50 */
    s32 flag;                   /* 70 */
} MouthWork;

extern u8 flame_thrower_textures[];
extern SpriteFrameRequest flame_bit_request;
extern SVECTOR *flame_bit_place;
extern s32 mixed_flame_palette;
extern TwinWork *twin_flames_work;
extern SVECTOR bone_flames_first_point;
extern SVECTOR bone_flames_second_point;
extern MouthWork *bone_flames_work;
extern void *flame_thrower_packet_pointer;
extern s32 flame_thrower_targets;
extern s32 flame_thrower_kind;
extern FlameBit flame_thrower_bits[];

extern void FlameThrowerPacketBufferTask(void);
extern void StartFlameStreams(s32 targets, s32 attacker);
extern void StartFlameStreamsOtherPart(s32 targets, s32 attacker);

void StartTwinFlames(s32 targets, s32 attacker);
void StartBoneFlames(s32 targets, s32 attacker);

/*
 * @routine m_flame 801B0000 StartPlainFlameThrower
 * WHAT IT DOES: Starts a plain stream of fire from the attacker, with its sound.
 * HOW: Sets the kind of the flames and starts the common part.
 * Entry: the targets as bits, the attacker. Exit: the kind of the flames.
 */
void StartPlainFlameThrower(s32 targets, s32 attacker)
{
    flame_thrower_kind = FLAMES_PLAIN;
    StartFlameStreams(targets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 478);
}

/*
 * @routine m_flame 801B0048 StartSecondFlameThrower
 * WHAT IT DOES: Starts a stream of fire in the second colours, with its sound.
 * HOW: As the plain one, but the targets are those of the battle's running action and not the ones given.
 * Entry: the targets as bits, which are not used; the attacker. Exit: the kind of the flames.
 */
void StartSecondFlameThrower(s32 targets, s32 attacker)
{
    flame_thrower_kind = FLAMES_SECOND;
    StartFlameStreams(actionTargets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 506);
}

/*
 * @routine m_flame 801B009C StartSecondFlameThrowerOtherPart
 * WHAT IT DOES: Starts a stream of fire in the second colours from another body part, with its sound.
 * HOW: The targets are those of the battle's running action and not the ones given.
 * Entry: the targets as bits, which are not used; the attacker. Exit: the kind of the flames.
 */
void StartSecondFlameThrowerOtherPart(s32 targets, s32 attacker)
{
    flame_thrower_kind = FLAMES_SECOND;
    StartFlameStreamsOtherPart(actionTargets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 506);
}

/*
 * @routine m_flame 801B00F0 StartPlainTwinFlames
 * WHAT IT DOES: Starts two plain streams of fire from two body parts, with their sound.
 * HOW: Sets the kind of the flames and starts the common part.
 * Entry: the targets as bits, the attacker. Exit: the kind of the flames.
 */
void StartPlainTwinFlames(s32 targets, s32 attacker)
{
    flame_thrower_kind = FLAMES_PLAIN;
    StartTwinFlames(targets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 478);
}

/*
 * @routine m_flame 801B0164 StartMixedTwinFlames
 * WHAT IT DOES: Starts two streams of fire in both colours from two body parts, with the sounds of both.
 * HOW: Sets the kind of the flames and starts the common part.
 * Entry: the targets as bits, the attacker. Exit: the kind of the flames.
 */
void StartMixedTwinFlames(s32 targets, s32 attacker)
{
    flame_thrower_kind = FLAMES_MIXED;
    StartTwinFlames(targets, attacker);
    PlayEffectSound(33, GetTargetsSoundPan(targets), 478, 506);
}

/*
 * @routine m_flame 801B01B4 StartPlainBoneFlames
 * WHAT IT DOES: Starts two plain streams of fire from two points of one body part, with their sound.
 * HOW: Sets the kind of the flames and starts the common part.
 * Entry: the targets as bits, the attacker. Exit: the kind of the flames.
 */
void StartPlainBoneFlames(s32 targets, s32 attacker)
{
    flame_thrower_kind = FLAMES_PLAIN;
    StartBoneFlames(targets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 478);
}

/*
 * @routine m_flame 801B01FC DrawFlameThrowerBit
 * WHAT IT DOES: Draws one bit of fire and moves it on.
 * HOW: It goes along its way by a sine, so it slows down and turns back a little. Its height gets a part of its own that grows and shrinks. The ten
 *      pictures of the sprite are spread over its life.
 * Entry: the bit. Exit: the bit is free when its life is over; the packet pointer moves on.
 */
void DrawFlameThrowerBit(FlameBit *bit)
{
    s32 part;

    part = rsin(bit->angle * bit->frame / 20);
    flame_bit_place->vx = bit->place.vx + (bit->way.vx * part >> 12);
    flame_bit_place->vy = bit->place.vy + (bit->way.vy * part >> 12) + bit->height;
    flame_bit_place->vz = bit->place.vz + (bit->way.vz * part >> 12);
    flame_bit_request.frame = bit->frame * 10 / bit->life | OWN_PALETTE;
    flame_bit_request.palette = bit->palette;
    PlaceScaledBillboard(flame_bit_place, 0x1800, -0x180);
    DRAW_SPRITE(&flame_bit_request, flame_thrower_packet_pointer);
    if (!battle_paused) {
        bit->frame++;
        if (bit->frame >= bit->life) {
            bit->state = -1;
        } else {
            bit->height += bit->heightStep;
            bit->heightStep += bit->heightGrowth;
        }
    }
}

/*
 * @routine m_flame 801B03C0 UpdateFlameThrower
 * WHAT IT DOES: Draws all the bits of fire in each frame.
 * HOW: Goes through the list. The task ends when no bit is left and fewer than three effects' tasks are.
 * Entry: nothing. Exit: nothing.
 */
void UpdateFlameThrower(void)
{
    StreamTask *task;
    s32 count;
    s32 i;

    count = 0;
    task = THIS_TASK(StreamTask);
    for (i = 0; i < FLAME_BITS; i++) {
        if (flame_thrower_bits[i].state != -1) {
            DrawFlameThrowerBit(&flame_thrower_bits[i]);
            count++;
        }
    }
    if (!count && effect_task_count < 3) {
        task->actor = -1;
    }
}

/*
 * @routine m_flame 801B0484 ClearFlameThrower
 * WHAT IT DOES: Makes all bits of fire free.
 * HOW: Sets the state of each to -1.
 * Entry: nothing. Exit: the list is empty.
 */
void ClearFlameThrower(void)
{
    s32 i;

    for (i = 0; i < FLAME_BITS; i++) {
        flame_thrower_bits[i].state = -1;
    }
}

/*
 * @routine m_flame 801B04B0 TakeFlameThrowerBit
 * WHAT IT DOES: Takes a free bit of fire.
 * HOW: The first one in the list whose state is -1.
 * Entry: nothing. Exit: the bit, or 0 when all are in use.
 */
FlameBit *TakeFlameThrowerBit(void)
{
    s32 i;

    for (i = 0; i < FLAME_BITS; i++) {
        if (flame_thrower_bits[i].state == -1) {
            flame_thrower_bits[i].state = 0;
            flame_thrower_bits[i].frame = 0;
            return &flame_thrower_bits[i];
        }
    }
    return 0;
}

/*
 * @routine m_flame 801B0514 EmitFlameThrower
 * WHAT IT DOES: Adds bits of fire to a stream.
 * HOW: Each begins up to 100 to a side of the place. How far it flies along the way is random and swings with the frame. Its life is 10 to 24 frames,
 *      and it goes down first and then up. Mixed flames change their colours with every call. It does not ask whether a free bit was found.
 * Entry: the place, the way, the frame of the stream, how many bits. Exit: the bits are in the list.
 */
void EmitFlameThrower(SVECTOR *place, SVECTOR *way, s32 frame, s32 count)
{
    FlameBit *bit;
    s32 i;
    s32 wave;
    s32 chance;
    s32 swing;
    s32 distance;
    s32 reach;

    for (i = 0; i < count; i++) {
        bit = TakeFlameThrowerBit();
        bit->life = rand() % 15 + 10;
        bit->place.vx = place->vx + (rand() % 200 - 100);
        bit->place.vy = place->vy + (rand() % 200 - 100);
        bit->place.vz = place->vz + (rand() % 200 - 100);
        wave = rsin((frame << 12) / 6);
        chance = rand();
        swing = wave * 0x400 >> 12;
        distance = chance % 0x400 + 0xE00;
        reach = swing + distance;
        bit->way.vx = way->vx * reach >> 12;
        bit->way.vy = way->vy * reach >> 12;
        bit->way.vz = way->vz * reach >> 12;
        bit->height = 0;
        bit->heightStep = 75;
        bit->heightGrowth = -(rand() % 15 + 5);
        bit->angle = rand() % 0x180 + 0x440;
        switch (flame_thrower_kind) {
        case FLAMES_PLAIN:
            bit->palette = 0;
            break;
        case FLAMES_SECOND:
            bit->palette = SECOND_PALETTE;
            break;
        case FLAMES_MIXED:
            bit->palette = mixed_flame_palette;
            break;
        }
    }
    mixed_flame_palette ^= SECOND_PALETTE;
}

/*
 * @routine m_flame 801B082C RunFlameThrower
 * WHAT IT DOES: Runs one stream of fire on one target.
 * HOW: Empties the list in the first frame, adds four bits in each of 18 frames, and tells the battle of the hit in frame 30.
 * Entry: nothing; the running task has the target, the place and the way. Exit: nothing.
 */
void RunFlameThrower(void)
{
    StreamTask *task;

    task = THIS_TASK(StreamTask);
    if (!battle_paused) {
        if (!task->frame) {
            ClearFlameThrower();
            StartEffectTask(UpdateFlameThrower);
        }
        if (task->frame >= 0 && task->frame < EMIT_FRAMES) {
            EmitFlameThrower(&task->place, &task->way, task->frame, 4);
        }
        if (task->frame == HIT_FRAME) {
            ShowTargetHit(task->actor);
        }
        if (task->frame == HIT_FRAME) {
            task->actor = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_flame 801B0908 RunTwinFlames
 * WHAT IT DOES: Runs two streams of fire from two body parts of the attacker.
 * HOW: The way is turned to one side for the first stream and as far to the other for the second. The angle changes in each frame, so that they
 *      cross. Each adds four bits in each of 18 frames; all targets are told of the hit in frame 30.
 * Entry: nothing; the running task has the attacker, the way, the angle and its step. Exit: nothing.
 */
void RunTwinFlames(void)
{
    StreamTask *task;
    s32 i;

    task = THIS_TASK(StreamTask);
    if (!battle_paused) {
        if (!task->frame) {
            ClearFlameThrower();
            StartEffectTask(UpdateFlameThrower);
        }
        if (task->frame >= 0 && task->frame < EMIT_FRAMES) {
            twin_flames_work->way.vx = 0;
            twin_flames_work->way.vy = task->angle;
            twin_flames_work->way.vz = 0;
            RotMatrixYXZ(&twin_flames_work->way, &twin_flames_work->matrix);
            ApplyMatrixSV(&twin_flames_work->matrix, &task->way, &twin_flames_work->way);
            GetActorBonePosition(task->actor, battleModels[task->actor].attachPart8, &twin_flames_work->place);
            EmitFlameThrower(&twin_flames_work->place, &twin_flames_work->way, task->frame, 4);
            twin_flames_work->way.vx = 0;
            twin_flames_work->way.vy = -task->angle;
            twin_flames_work->way.vz = 0;
            RotMatrixYXZ(&twin_flames_work->way, &twin_flames_work->matrix);
            ApplyMatrixSV(&twin_flames_work->matrix, &task->way, &twin_flames_work->way);
            GetActorBonePosition(task->actor, battleModels[task->actor].attachPart9, &twin_flames_work->place);
            EmitFlameThrower(&twin_flames_work->place, &twin_flames_work->way, task->frame, 4);
            task->angle += task->angleStep;
        }
        if (task->frame == HIT_FRAME) {
            for (i = 0; i < ACTORS; i++) {
                if (flame_thrower_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame == HIT_FRAME) {
            task->actor = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_flame 801B0B38 RunBoneFlames
 * WHAT IT DOES: Runs two streams of fire from two points of one body part of the attacker.
 * HOW: As the streams from two parts; the places are two fixed points put through the matrix of the attacker's part 2.
 * Entry: nothing; the running task has the attacker, the way, the angle and its step. Exit: nothing.
 */
void RunBoneFlames(void)
{
    StreamTask *task;
    s32 i;

    task = THIS_TASK(StreamTask);
    if (!battle_paused) {
        if (!task->frame) {
            ClearFlameThrower();
            StartEffectTask(UpdateFlameThrower);
        }
        if (task->frame >= 0 && task->frame < EMIT_FRAMES) {
            MakeMatrixRelative(&battle_camera_matrix, &battleModels[task->actor].parts[2].matrix, &bone_flames_work->matrix);
            SetRotMatrix(&bone_flames_work->matrix);
            SetTransMatrix(&bone_flames_work->matrix);
            RotTrans(&bone_flames_first_point, &bone_flames_work->first, &bone_flames_work->flag);
            RotTrans(&bone_flames_second_point, &bone_flames_work->second, &bone_flames_work->flag);
            bone_flames_work->way.vx = 0;
            bone_flames_work->way.vy = task->angle;
            bone_flames_work->way.vz = 0;
            RotMatrixYXZ(&bone_flames_work->way, &bone_flames_work->matrix);
            ApplyMatrixSV(&bone_flames_work->matrix, &task->way, &bone_flames_work->way);
            bone_flames_work->place.vx = bone_flames_work->first.vx;
            bone_flames_work->place.vy = bone_flames_work->first.vy;
            bone_flames_work->place.vz = bone_flames_work->first.vz;
            EmitFlameThrower(&bone_flames_work->place, &bone_flames_work->way, task->frame, 4);
            bone_flames_work->way.vx = 0;
            bone_flames_work->way.vy = -task->angle;
            bone_flames_work->way.vz = 0;
            RotMatrixYXZ(&bone_flames_work->way, &bone_flames_work->matrix);
            ApplyMatrixSV(&bone_flames_work->matrix, &task->way, &bone_flames_work->way);
            bone_flames_work->place.vx = bone_flames_work->second.vx;
            bone_flames_work->place.vy = bone_flames_work->second.vy;
            bone_flames_work->place.vz = bone_flames_work->second.vz;
            EmitFlameThrower(&bone_flames_work->place, &bone_flames_work->way, task->frame, 4);
            task->angle += task->angleStep;
        }
        if (task->frame == HIT_FRAME) {
            for (i = 0; i < ACTORS; i++) {
                if (flame_thrower_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame == HIT_FRAME) {
            task->actor = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_flame 801B0DBC StartFlameStream
 * WHAT IT DOES: Starts a stream of fire from the attacker to one target.
 * HOW: It goes from one body part of the attacker, whose number is in its record, to the target's middle part.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartFlameStream(s32 target, s32 attacker)
{
    StreamTask *task;
    SVECTOR goal;
    SVECTOR unused;

    task = NEW_TASK(StreamTask, RunFlameThrower);
    task->actor = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &goal);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    task->way.vx = goal.vx - task->place.vx;
    task->way.vy = goal.vy - task->place.vy;
    task->way.vz = goal.vz - task->place.vz;
}

/*
 * @routine m_flame 801B0EB8 StartFlameStreamOtherPart
 * WHAT IT DOES: Starts a stream of fire from another body part of the attacker to one target.
 * HOW: The same, with the number that follows in the attacker's record.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartFlameStreamOtherPart(s32 target, s32 attacker)
{
    StreamTask *task;
    SVECTOR goal;
    SVECTOR unused;

    task = NEW_TASK(StreamTask, RunFlameThrower);
    task->actor = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &goal);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    task->way.vx = goal.vx - task->place.vx;
    task->way.vy = goal.vy - task->place.vy;
    task->way.vz = goal.vz - task->place.vz;
}

/*
 * @routine m_flame 801B10F4 StartTwinFlames
 * WHAT IT DOES: Starts two streams of fire from two body parts of the attacker to the middle of all targets.
 * HOW: Loads the textures and starts the task that changes the packet buffers. The way goes from the attacker's middle part to 500 above the ground
 *      between the targets. The streams begin 45 degrees to each side.
 * Entry: the targets as bits, the attacker. Exit: the targets are kept for the hit.
 */
void StartTwinFlames(s32 targets, s32 attacker)
{
    StreamTask *task;
    SVECTOR way;
    SVECTOR from;

    EffectTexturesLoad(flame_thrower_textures, 0, 0, 0);
    StartEffectTask(FlameThrowerPacketBufferTask);
    GetTargetsCentre(flame_thrower_targets = targets, &way);
    way.vy = STREAM_HEIGHT;
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &from);
    way.vx -= from.vx;
    way.vy -= from.vy;
    way.vz -= from.vz;
    task = NEW_TASK(StreamTask, RunTwinFlames);
    task->actor = attacker;
    task->way = way;
    task->angle = 0x200;
    task->angleStep = -56;
}

/*
 * @routine m_flame 801B1220 StartBoneFlames
 * WHAT IT DOES: Starts two streams of fire from two points of one body part of the attacker to the middle of all targets.
 * HOW: The same steps with the other task.
 * Entry: the targets as bits, the attacker. Exit: the targets are kept for the hit.
 */
void StartBoneFlames(s32 targets, s32 attacker)
{
    StreamTask *task;
    SVECTOR way;
    SVECTOR from;

    EffectTexturesLoad(flame_thrower_textures, 0, 0, 0);
    StartEffectTask(FlameThrowerPacketBufferTask);
    GetTargetsCentre(flame_thrower_targets = targets, &way);
    way.vy = STREAM_HEIGHT;
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &from);
    way.vx -= from.vx;
    way.vy -= from.vy;
    way.vz -= from.vz;
    task = NEW_TASK(StreamTask, RunBoneFlames);
    task->actor = attacker;
    task->way = way;
    task->angle = 0x200;
    task->angleStep = -56;
}

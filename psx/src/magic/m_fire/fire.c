/* The spell Fire: a few flames on parts of the target's body. */
#include "../m_faiga/fire_and_ice.h"

/* A flame, or what starts the flames on a target. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 part;                   /* 06: the body part of the last flame */
    SVECTOR place;              /* 08 */
    s16 unk10;                  /* 10 */
    s16 nearer;                 /* 12: how much nearer to the camera a flame is drawn, below zero */
    s16 unk14[6];               /* 14 */
} FireTask;

typedef struct { u8 bytes[0x4000]; } PacketBuffer;

extern u8 fire_textures[];
extern SpriteFrameRequest fire_flame_request;
extern PacketBuffer fire_packet_buffers[2];
extern void *fire_packet_pointer;

/*
 * @routine m_fire 801B0000 DrawFireFlame
 * WHAT IT DOES: Draws one flame of Fire.
 * HOW: An animated sprite, one picture in each frame, for 14 frames.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawFireFlame(void)
{
    FireTask *task;

    task = THIS_TASK(FireTask);
    PlaceScaledBillboard(&task->place, 0x1000, task->nearer);
    fire_flame_request.frame = task->frame;
    DRAW_SPRITE(&fire_flame_request, fire_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 14) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fire 801B00B8 RunFire
 * WHAT IT DOES: Starts the flames of Fire on one target, and tells the battle of the hit in its first frame.
 * HOW: One flame in every second of five frames, each on a body part 1 to 16 further than the last one.
 * Entry: nothing; the running task has the target. Exit: nothing.
 */
void RunFire(void)
{
    FireTask *task;
    FireTask *flame;
    VECTOR unused;

    task = THIS_TASK(FireTask);
    if (!battle_paused) {
        if (!task->frame) {
            ShowTargetHit(task->target);
        }
        if (!(task->frame & 1)) {
            flame = NEW_TASK(FireTask, DrawFireFlame);
            task->part = (task->part + (rand() & 0xF) + 1) % battleModels[task->target].partCount;
            GetActorBonePosition(task->target, task->part, &flame->place);
            flame->nearer = task->nearer;
        }
        task->frame++;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fire 801B0210 StartFireOnTarget
 * WHAT IT DOES: Starts Fire on one target.
 * HOW: The flames are drawn nearer to the camera by the radius of the target.
 * Entry: the target. Exit: nothing.
 */
void StartFireOnTarget(s32 target)
{
    FireTask *task;

    task = NEW_TASK(FireTask, RunFire);
    task->target = target;
    task->part = 0;
    task->nearer = -battleModels[target].bodyRadius;
}

/*
 * @routine m_fire 801B0294 ChooseFirePacketBuffer
 * WHAT IT DOES: Gives the spell the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change between two pictures. It ends its task when fewer than two effects' tasks are left.
 * Entry: nothing. Exit: the packet pointer is at the start of the buffer.
 */
void ChooseFirePacketBuffer(void)
{
    FireTask *task;
    PacketBuffer *buffer;

    buffer = &fire_packet_buffers[1];
    task = THIS_TASK(FireTask);
    if (battle_frame_side) {
        buffer--;
    }
    fire_packet_pointer = buffer;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_fire 801B02EC StartFireOnTargets
 * WHAT IT DOES: Starts the spell Fire on all its targets at once.
 * HOW: Loads the textures, starts the flames and the task that changes the packet buffers, and plays the sound from the targets' side.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartFireOnTargets(s32 targets, s32 attacker)
{
    EffectTexturesLoad(fire_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 0, StartFireOnTarget);
    StartEffectTask(ChooseFirePacketBuffer);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 9);
}

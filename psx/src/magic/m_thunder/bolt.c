/* The spell Bolt: one stroke of lightning with a ring on the ground and sparks round the target. */
#include "../m_raise/spell_calls.h"

/* The tasks of this spell. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 unk0C[4];               /* 0C */
    s16 target;                 /* 14 */
    s16 size;                   /* 16: 0x1000 is 1 */
    s16 growth;                 /* 18: of the size, in a frame */
    s16 mirror;                 /* 1A: 1 turns the picture round sideways, 2 upside down */
    s16 farther;                /* 1C: how far the picture is moved away from the camera; below 0 it comes nearer */
    s16 unk1E;                  /* 1E */
} BoltTask;

#define BOLT_TASK(number) ((BoltTask *)&effect_tasks[number])

#define RING_STAYS 8
#define RING_FADES 8

extern u8 bolt_textures[];
extern MATRIX bolt_ring_matrix;
extern ModelDrawRequest bolt_ring_request;
extern SpriteFrameRequest bolt_stroke_request;
extern SpriteFrameRequest bolt_spark_request;
extern void *bolt_packet_pointer;

extern void Bolt1PacketBufferTask(void);

/*
 * @routine m_thunder 801B0020 DrawBolt1Ring
 * WHAT IT DOES: Draws the ring on the ground where the lightning strikes.
 * HOW: A model that lies flat and grows by the same amount in each frame. It stays bright for eight frames and fades in eight more.
 * Entry: nothing; the running task holds the place, the size and its growth. Exit: the packet pointer moves on.
 */
void DrawBolt1Ring(void)
{
    MATRIX view;
    BoltTask *ring;

    ring = BOLT_TASK(current_effect_task);
    if (ring->frame < RING_STAYS) {
        bolt_ring_request.fade = 128;
    } else if (ring->frame < RING_STAYS + RING_FADES) {
        bolt_ring_request.fade = 128 - (ring->frame - RING_STAYS) * 16;
    } else {
        ring->state = -1;
        return;
    }
    bolt_ring_matrix.m[0][0] = bolt_ring_matrix.m[2][1] = ring->size;
    bolt_ring_matrix.m[1][2] = -ring->size;
    bolt_ring_matrix.t[0] = ring->place.vx;
    bolt_ring_matrix.t[1] = ring->place.vy;
    bolt_ring_matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &bolt_ring_matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    DRAW_MODEL(&bolt_ring_request, bolt_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
        ring->size += ring->growth;
    }
}

/*
 * @routine m_thunder 801B0180 DrawBolt1Flash
 * WHAT IT DOES: Draws the stroke of lightning.
 * HOW: An animated sprite that faces the camera. Each picture stays for two frames. It ends after nine frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt1Flash(void)
{
    BoltTask *stroke;

    stroke = BOLT_TASK(current_effect_task);
    PlaceScaledBillboard(&stroke->place, 0x2000, stroke->farther);
    bolt_stroke_request.frame = stroke->frame >> 1;
    DRAW_SPRITE(&bolt_stroke_request, bolt_packet_pointer);
    if (!battle_paused) {
        stroke->frame++;
        if (stroke->frame == 9) {
            stroke->state = -1;
        }
    }
}

/*
 * @routine m_thunder 801B023C DrawBolt1Spark
 * WHAT IT DOES: Draws one spark.
 * HOW: An animated sprite that faces the camera, for eight frames. Two bits say whether it is turned round, so that the sparks do not look the same.
 * Entry: nothing; the running task holds the place and those bits. Exit: the packet pointer moves on.
 */
void DrawBolt1Spark(void)
{
    BoltTask *spark;
    MATRIX *view;

    spark = BOLT_TASK(current_effect_task);
    view = PlaceScaledBillboard(&spark->place, 0x2000, spark->farther);
    if (spark->mirror & 1) {
        view->m[0][0] = -view->m[0][0];
    }
    if (spark->mirror & 2) {
        view->m[1][1] = -view->m[1][1];
    }
    SetRotMatrix(view);
    SetTransMatrix(view);
    bolt_spark_request.frame = spark->frame;
    DRAW_SPRITE(&bolt_spark_request, bolt_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame == 8) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_thunder 801B0350 RunBolt1
 * WHAT IT DOES: Runs Bolt on one target frame by frame.
 * HOW: Frame 0 starts the stroke and the ring on the ground under the target and tells the battle of the hit. From frame 2 on a spark starts in each
 *      frame, up to 500 from the target's middle. The task ends after 16 frames.
 * Entry: nothing; the running task holds the target, its middle and how far in front of it to draw. Exit: the tasks it starts.
 */
void RunBolt1(void)
{
    BoltTask *task;
    BoltTask *part;

    task = BOLT_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            part = BOLT_TASK(StartEffectTask(DrawBolt1Flash));
            part->place = task->place;
            part->place.vy = 0;
            part->farther = task->farther;
            ShowTargetHit(task->target);
        }
        if (task->frame == 0) {
            part = BOLT_TASK(StartEffectTask(DrawBolt1Ring));
            part->place = task->place;
            part->place.vy = 0;
            part->size = 0x1000;
            part->growth = 0x200;
            part->farther = task->farther;
        }
        if (task->frame >= 2) {
            part = BOLT_TASK(StartEffectTask(DrawBolt1Spark));
            part->place.vx = task->place.vx + rand() % 1000 - 500;
            part->place.vy = task->place.vy + rand() % 1000 - 500;
            part->place.vz = task->place.vz + rand() % 1000 - 500;
            part->mirror = rand() & 3;
            part->farther = task->farther;
        }
        task->frame++;
        if (task->frame == 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_thunder 801B05A4 StartBolt1OnTarget
 * WHAT IT DOES: Starts Bolt on one target.
 * HOW: The task takes the target's middle and is drawn in front of its body. The sound comes from the target's direction.
 * Entry: the target's number. Exit: nothing.
 */
void StartBolt1OnTarget(s32 target)
{
    BoltTask *task;

    task = BOLT_TASK(StartEffectTask(RunBolt1));
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->target = target;
    task->farther = -battleModels[target].bodyRadius;
    PlayEffectSound(32, GetSoundPan(&task->place), 11);
}

/*
 * @routine m_thunder 801B06CC StartBolt1Targets
 * WHAT IT DOES: Starts the spell Bolt.
 * HOW: Loads the textures, starts the task that changes the packet buffers, and has the battle start the lightning at each target 2 frames apart.
 * Entry: the targets as bits, the number of the one that acts. Exit: nothing.
 */
void StartBolt1Targets(s32 targets, s32 attacker)
{
    EffectTexturesLoad(bolt_textures, 0, 0, 0);
    StartEffectTask(Bolt1PacketBufferTask);
    ForEachTarget(targets, attacker, 2, StartBolt1OnTarget);
}

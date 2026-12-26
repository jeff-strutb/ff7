/* The spell Bolt 2: strokes of lightning on the target, rings on the ground around it and sparks all over it. */
#include "../m_raise/spell_calls.h"

/* The tasks of this spell. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 target;                 /* 0C */
    s16 size;                   /* 0E: 0x1000 is 1 */
    s16 growth;                 /* 10: of the size, in a frame */
    s16 look;                   /* 12: 1 turns the picture round sideways, 2 upside down, 4 takes the other animation */
    s16 farther;                /* 14: how far the picture is moved away from the camera; below 0 it comes nearer */
    s16 unk16[5];               /* 16 */
} Bolt2Task;

#define BOLT2_TASK(number) ((Bolt2Task *)&effect_tasks[number])

#define FAST_RAM 0x1F800000
#define LAST_RING_FRAME 20

extern SpriteAnimation bolt_2_flash_animation;
extern SpriteAnimation bolt_2_spark_animation_1;
extern SpriteAnimation bolt_2_spark_animation_2;
extern s32 bolt_2_ring_model[];
extern u8 bolt_2_textures[];
extern SpriteFrameRequest bolt_2_body_sparks_request;
extern MATRIX bolt_2_spark_matrix;
extern void *bolt_2_packet_pointer;

extern void Bolt2PacketBufferTask(void);

/*
 * @routine m_thundera 801B0020 DrawBolt2Ring
 * WHAT IT DOES: Draws one ring on the ground.
 * HOW: A model that lies flat. It grows less in each frame and gets darker, for eight frames.
 * Entry: nothing; the running task holds the place, the size and its growth. Exit: the packet pointer moves on.
 */
void DrawBolt2Ring(void)
{
    MATRIX matrix;
    Bolt2Task *ring;
    ModelDrawRequest *request;
    s16 light;

    ring = BOLT2_TASK(current_effect_task);
    request = (ModelDrawRequest *)FAST_RAM;
    light = 128 - (ring->frame << 4);
    matrix.m[0][0] = matrix.m[2][1] = ring->size;
    matrix.m[1][2] = -ring->size;
    matrix.m[0][1] = matrix.m[0][2] = matrix.m[1][0] = matrix.m[1][1] = matrix.m[2][0] = matrix.m[2][2] = 0;
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request->model = bolt_2_ring_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = light;
    request->texturePage = 32;
    request->palette = 0;
    DRAW_MODEL(request, bolt_2_packet_pointer);
    if (!battle_paused) {
        ring->size += ring->growth;
        ring->growth -= ring->growth >> 2;
        ring->frame++;
        if (ring->frame == 8) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_thundera 801B01A0 DrawBolt2Flash
 * WHAT IT DOES: Draws the first stroke of lightning, a flash that goes out in four frames.
 * HOW: The first picture of an animated sprite, darker in each frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt2Flash(void)
{
    Bolt2Task *flash;
    TintedSpriteRequest *request;

    flash = BOLT2_TASK(current_effect_task);
    request = (TintedSpriteRequest *)FAST_RAM;
    request->animation = &bolt_2_flash_animation;
    request->frame = 0;
    request->colour.r = request->colour.g = request->colour.b = 255 - (flash->frame << 6);
    request->colour.cd = 0x2C;
    PlaceScaledBillboard(&flash->place, 0x2000, flash->farther);
    DRAW_SPRITE(request, bolt_2_packet_pointer);
    if (!battle_paused) {
        flash->frame++;
        if (flash->frame == 4) {
            flash->state = -1;
        }
    }
}

/*
 * @routine m_thundera 801B028C DrawBolt2BodySparks
 * WHAT IT DOES: Draws the lightning that runs over the target's body.
 * HOW: An animated sprite at three times its size. Each picture stays for two frames. It ends after 16 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt2BodySparks(void)
{
    Bolt2Task *lightning;

    lightning = BOLT2_TASK(current_effect_task);
    PlaceScaledBillboard(&lightning->place, 0x3000, lightning->farther);
    bolt_2_body_sparks_request.frame = lightning->frame >> 1;
    DRAW_SPRITE(&bolt_2_body_sparks_request, bolt_2_packet_pointer);
    if (!battle_paused) {
        lightning->frame++;
        if (lightning->frame == 16) {
            lightning->state = -1;
        }
    }
}

/*
 * @routine m_thundera 801B0348 DrawBolt2Spark
 * WHAT IT DOES: Draws one spark.
 * HOW: One of two animated sprites, for eight frames. Only its place goes through the camera's matrix, so it faces the camera. Two bits say whether
 *      it is turned round.
 * Entry: nothing; the running task holds the place and those bits. Exit: the packet pointer moves on.
 */
void DrawBolt2Spark(void)
{
    s32 flag;
    Bolt2Task *spark;
    SpriteFrameRequest *request;

    spark = BOLT2_TASK(current_effect_task);
    request = (SpriteFrameRequest *)FAST_RAM;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&spark->place, (VECTOR *)bolt_2_spark_matrix.t, &flag);
    bolt_2_spark_matrix.t[2] += spark->farther;
    if (spark->look & 1) {
        bolt_2_spark_matrix.m[0][0] = -0x2000;
    } else {
        bolt_2_spark_matrix.m[0][0] = 0x2000;
    }
    if (spark->look & 2) {
        bolt_2_spark_matrix.m[1][1] = -0x2000;
    } else {
        bolt_2_spark_matrix.m[1][1] = 0x2000;
    }
    SetRotMatrix(&bolt_2_spark_matrix);
    SetTransMatrix(&bolt_2_spark_matrix);
    if (spark->look & 4) {
        request->animation = &bolt_2_spark_animation_1;
    } else {
        request->animation = &bolt_2_spark_animation_2;
    }
    request->colour = 0x2C808080;
    request->frame = spark->frame;
    DRAW_SPRITE(request, bolt_2_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame == 8) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_thundera 801B04D8 RunBolt2
 * WHAT IT DOES: Runs Bolt 2 on one target frame by frame.
 * HOW: Frame 1 starts the flash under the target and tells the battle of the hit. Every second frame up to frame 20 starts a ring on the ground, up
 *      to 1000 away. Frame 8 starts the lightning on the body, and each of the first 16 frames a spark up to 500 from the middle. The task ends at
 *      21.
 * Entry: nothing; the running task holds the target, its middle and how far in front of it to draw. Exit: the tasks it starts.
 */
void RunBolt2(void)
{
    Bolt2Task *task;
    Bolt2Task *part;

    task = BOLT2_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 1) {
            part = BOLT2_TASK(StartEffectTask(DrawBolt2Flash));
            part->place = task->place;
            part->place.vy = 0;
            part->farther = task->farther;
            ShowTargetHit(task->target);
        }
        if (task->frame >= 0 && task->frame <= LAST_RING_FRAME && !(task->frame & 1)) {
            part = BOLT2_TASK(StartEffectTask(DrawBolt2Ring));
            part->place.vx = task->place.vx + rand() % 2000 - 1000;
            part->place.vy = 0;
            part->place.vz = task->place.vz + rand() % 2000 - 1000;
            part->size = 0x1000;
            part->growth = 0x800;
        }
        if (task->frame == 8) {
            part = BOLT2_TASK(StartEffectTask(DrawBolt2BodySparks));
            part->place = task->place;
            part->farther = task->farther;
        }
        if (task->frame >= 0 && task->frame < 16) {
            part = BOLT2_TASK(StartEffectTask(DrawBolt2Spark));
            part->place.vx = task->place.vx + rand() % 1000 - 500;
            part->place.vy = task->place.vy + rand() % 1000 - 500;
            part->place.vz = task->place.vz + rand() % 1000 - 500;
            part->look = rand() & 7;
            part->farther = task->farther;
        }
        task->frame++;
        if (task->frame == LAST_RING_FRAME + 1) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_thundera 801B07F0 StartBolt2OnTarget
 * WHAT IT DOES: Starts Bolt 2 on one target.
 * HOW: The task takes the target's middle and is drawn in front of its body.
 * Entry: the target's number. Exit: nothing.
 */
void StartBolt2OnTarget(s32 target)
{
    Bolt2Task *task;

    task = BOLT2_TASK(StartEffectTask(RunBolt2));
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->farther = -battleModels[target].bodyRadius;
    task->target = target;
}

/*
 * @routine m_thundera 801B08F4 StartBolt2Tasks
 * WHAT IT DOES: Starts the spell Bolt 2.
 * HOW: Loads the textures, starts the task that changes the packet buffers, has the battle start the lightning at each target 2 frames apart, and
 *      plays the sound from the targets' direction.
 * Entry: the targets as bits, the number of the one that acts. Exit: nothing.
 */
void StartBolt2Tasks(s32 targets, s32 attacker)
{
    EffectTexturesLoad(bolt_2_textures, 0, 0, 0);
    StartEffectTask(Bolt2PacketBufferTask);
    ForEachTarget(targets, attacker, 2, StartBolt2OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 12);
}

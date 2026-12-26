/* The spell Bolt 3 on one target: a large stroke of lightning, a dome and a ring of light, stones that jump off the ground, and sparks. */
#include "bolt_3.h"

#define STROKE_FADES 8
#define STONE_FADES 8
#define DOME_STAYS 15
#define DOME_FADES 8
#define STONES 10

typedef struct { u8 bytes[0xE000]; } PacketBuffer;

extern u8 bolt_3_textures[];
extern SpriteAnimation bolt_3_stroke_animation;
extern LongAnimation bolt_3_spark_animation;
extern void *bolt_3_packet_pointer;
extern MATRIX bolt_3_stroke_matrix;
extern ModelDrawRequest bolt_3_stone_request;
extern ModelDrawRequest bolt_3_stone_shadow_request;
extern MATRIX bolt_3_stone_shadow_matrix;
extern SpriteFrameRequest bolt_3_spark_request;
extern ModelDrawRequest bolt_3_dome_request;
extern ModelDrawRequest bolt_3_ring_request;
extern MATRIX bolt_3_ring_matrix;
extern PacketBuffer bolt_3_packet_buffers[2];

extern void StartBolt3OneOnTarget(s32 target, s32 action);

/*
 * @routine m_thundg1 801B002C DrawBolt3OneBolt
 * WHAT IT DOES: Draws the stroke of lightning.
 * HOW: A sprite that faces the camera. It has its full width at once and fades in eight frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt3OneBolt(void)
{
    TintedSpriteRequest request = {&bolt_3_stroke_animation, {128, 128, 128, 0x2E}, 0, 0};
    Bolt3Task *stroke;
    s32 age;

    stroke = BOLT3_TASK(current_effect_task);
    age = stroke->frame;
    if (age < 0) {
        bolt_3_stroke_matrix.m[0][0] = 0x100;
    } else if (age < 0) {       /* never true; the frames in which the stroke gets wider would come here */
        bolt_3_stroke_matrix.m[0][0] = 0x100;
    } else if (age < 1) {
        bolt_3_stroke_matrix.m[0][0] = 0x2500;
    } else {
        age--;
        if (age < STROKE_FADES) {
            bolt_3_stroke_matrix.m[0][0] = 0x2500;
            request.colour.r = request.colour.g = request.colour.b = 128 - age * 128 / STROKE_FADES;
        } else {
            stroke->state = -1;
            return;
        }
    }
    PlaceBillboard(&stroke->place, stroke->farther, &bolt_3_stroke_matrix);
    SetRotMatrix(&bolt_3_stroke_matrix);
    SetTransMatrix(&bolt_3_stroke_matrix);
    DRAW_SPRITE(&request, bolt_3_packet_pointer);
    if (!battle_paused) {
        stroke->frame++;
    }
}

/*
 * @routine m_thundg1 801B0174 DrawBolt3OneStone
 * WHAT IT DOES: Draws one stone with its shadow and moves it on.
 * HOW: It falls, turning. When it touches the ground it jumps up again with a quarter of its speed, and the rest of its movement is halved. From then
 *      on it fades and ends after eight frames.
 * Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
 */
void DrawBolt3OneStone(void)
{
    MATRIX matrix;
    VECTOR scale;
    SVECTOR turn;
    StoneTask *stone;

    stone = STONE_TASK(current_effect_task);
    if (stone->state < 1) {
        bolt_3_stone_request.flags = DRAW_OWN_SHADE;
        bolt_3_stone_request.fade = 0;
    } else {
        bolt_3_stone_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        bolt_3_stone_request.fade = stone->frame * 0x1000 / STONE_FADES;
    }
    turn.vx = stone->turnX * 16;
    turn.vy = stone->turnY * 16;
    turn.vz = stone->turnZ * 16;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = stone->place.vx;
    matrix.t[1] = stone->place.vy;
    matrix.t[2] = stone->place.vz;
    scale.vx = scale.vy = scale.vz = stone->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&bolt_3_stone_request, bolt_3_packet_pointer);
    bolt_3_stone_shadow_matrix.t[0] = stone->place.vx;
    bolt_3_stone_shadow_matrix.t[1] = 0;
    bolt_3_stone_shadow_matrix.t[2] = stone->place.vz;
    CompMatrix(&battle_camera_matrix, &bolt_3_stone_shadow_matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    bolt_3_stone_shadow_request.fade = bolt_3_stone_request.fade;
    bolt_3_packet_pointer = DrawEffectModel(&bolt_3_stone_shadow_request, UNDER_GROUND, 1, bolt_3_packet_pointer);
    if (!battle_paused) {
        if (stone->state >= 1 && ++stone->frame >= STONE_FADES) {
            stone->state = -1;
        } else {
            stone->place.vx += stone->step.vx;
            stone->place.vy += stone->step.vy;
            stone->place.vz += stone->step.vz;
            stone->step.vy += 30;
            if (stone->place.vy > 0) {
                stone->place.vy = -stone->place.vy;
                stone->step.vy = -stone->step.vy / 4;
                stone->step.vx >>= 1;
                stone->step.vz >>= 1;
                stone->turnStepX >>= 1;
                stone->turnStepY >>= 1;
                stone->turnStepZ >>= 1;
                stone->state++;
            }
            stone->turnX += stone->turnStepX;
            stone->turnY += stone->turnStepY;
            stone->turnZ += stone->turnStepZ;
        }
    }
}

/*
 * @routine m_thundg1 801B0490 DrawBolt3OneSpark
 * WHAT IT DOES: Draws one spark until its animation ends.
 * HOW: Its frame counts in steps of 1/256; a whole picture is added in each frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt3OneSpark(void)
{
    Bolt3Task *spark;
    s32 frames;

    spark = BOLT3_TASK(current_effect_task);
    bolt_3_spark_request.frame = spark->frame >> 8;
    PlaceScaledBillboard(&spark->place, 0x2000, 0);
    DRAW_SPRITE(&bolt_3_spark_request, bolt_3_packet_pointer);
    if (!battle_paused) {
        frames = bolt_3_spark_animation.frames;
        spark->frame += 0x100;
        if (spark->frame >> 8 >= frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_thundg1 801B055C DrawBolt3OneDome
 * WHAT IT DOES: Draws the dome of light over the target.
 * HOW: A model that grows all the time to almost 2.5 times its size. Its texture changes in 16 steps: one bit moves it sideways, two bits down, and
 *      the last takes the next texture page. It stays for 15 frames and fades in eight more.
 * Entry: nothing; the running task holds the place and the turn. Exit: the packet pointer moves on.
 */
void DrawBolt3OneDome(void)
{
    MATRIX matrix;
    VECTOR scale;
    Bolt3Task *dome;
    s32 step;
    s32 age;

    dome = BOLT3_TASK(current_effect_task);
    step = dome->frame & 15;
    bolt_3_dome_request.textureScroll = (step & 1) * 128 | (step >> 1 & 3) * 64 * 256;
    bolt_3_dome_request.texturePage = step >> 3 | 0x20;
    scale.vx = scale.vy = scale.vz = dome->frame * 0x2800 / (DOME_STAYS + DOME_FADES);
    age = dome->frame;
    if (age < DOME_STAYS) {
        bolt_3_dome_request.fade = 128;
    } else {
        age -= DOME_STAYS;
        if (age < DOME_FADES) {
            bolt_3_dome_request.fade = age * -128 / DOME_FADES + 128;
        } else {
            dome->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&dome->turn, &matrix);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DRAW_MODEL(&bolt_3_dome_request, bolt_3_packet_pointer);
    if (!battle_paused) {
        dome->turn.vx += 0;     /* it does not turn */
        dome->turn.vy += 0;
        dome->turn.vz += 0;
        dome->frame++;
    }
}

/*
 * @routine m_thundg1 801B0724 DrawBolt3OneRing
 * WHAT IT DOES: Draws the ring of light on the ground.
 * HOW: A model that lies flat and grows from nothing to almost six times its size. It stays for eight frames and fades in eight more.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt3OneRing(void)
{
    MATRIX view;
    Bolt3Task *ring;
    s32 age;
    s32 size;

    ring = BOLT3_TASK(current_effect_task);
    age = ring->frame;
    if (age < RING_STAYS) {
        bolt_3_ring_request.fade = 128;
    } else {
        age -= RING_STAYS;
        if (age < RING_FADES) {
            bolt_3_ring_request.fade = age * -128 / RING_FADES + 128;
        } else {
            ring->state = -1;
            return;
        }
    }
    size = ring->frame * 0x6000 / (RING_STAYS + RING_FADES);
    bolt_3_ring_matrix.m[0][0] = bolt_3_ring_matrix.m[2][1] = size;
    bolt_3_ring_matrix.m[1][2] = -size;
    bolt_3_ring_matrix.t[0] = ring->place.vx;
    bolt_3_ring_matrix.t[1] = ring->place.vy;
    bolt_3_ring_matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &bolt_3_ring_matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    DRAW_MODEL(&bolt_3_ring_request, bolt_3_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
    }
}

/*
 * @routine m_thundg1 801B0890 RunBolt3One
 * WHAT IT DOES: Runs Bolt 3 on one target frame by frame.
 * HOW: Frame 0 makes the stage dark. The stroke starts in frame 4 on the ground under the target; ages count from there. At age 2 ten stones, the
 *      dome and the ring start, at age 4 the battle is told of the hit. For 16 frames three puffs of dust come up to 800 away, and for 15 frames one
 *      spark up to 1000 from the middle. At age 30 the stage gets its light back and the task ends.
 * Entry: nothing; the running task holds the target and its middle. Exit: the tasks it starts.
 */
void RunBolt3One(void)
{
    SVECTOR point;
    Bolt3Task *task;
    Bolt3Task *part;
    StoneTask *stone;
    s32 age;
    s32 i;

    task = BOLT3_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            FadeStageBrightness(0x800, 4);
            stage_colour_red = 0;
            stage_colour_green = 0;
            stage_colour_blue = 0;
        }
        age = task->frame - 4;
        if (age == 0) {
            part = BOLT3_TASK(StartEffectTask(DrawBolt3OneBolt));
            part->place.vx = task->place.vx;
            part->place.vy = 0;
            part->place.vz = task->place.vz;
            part->farther = -battleModels[task->target].bodyRadius;
        }
        if (age == 4) {
            ShowTargetHit(task->target);
        }
        if (age >= 2 && age < 3) {
            for (i = 0; i < STONES; i++) {
                stone = STONE_TASK(StartEffectTask(DrawBolt3OneStone));
                stone->place.vx = task->place.vx;
                stone->place.vy = 0;
                stone->place.vz = task->place.vz;
                stone->step.vx = rand() % 200 - 100;
                stone->step.vy = -(rand() % 200 + 200);
                stone->step.vz = rand() % 200 - 100;
                stone->turnStepX = rand() % 40 - 20;
                stone->turnStepY = rand() % 20 - 10;
                stone->turnStepZ = rand() % 10 - 5;
                stone->size = rand() % 0x1E00 + 0x200;
                stone->state = 0;
            }
        }
        if (age >= 0 && age < 16) {
            for (i = 0; i < 3; i++) {
                point.vx = task->place.vx + rand() % 1600 - 800;
                point.vy = 0;
                point.vz = task->place.vz + rand() % 1600 - 800;
                StartDustPuff(&point, 0x3000, 0x3000);
            }
        }
        if (age >= 1 && age < 16) {
            for (i = 0; i < 1; i++) {
                part = BOLT3_TASK(StartEffectTask(DrawBolt3OneSpark));
                part->place.vx = task->place.vx + rand() % 2000 - 1000;
                part->place.vy = task->place.vy + rand() % 2000 - 1000;
                part->place.vz = task->place.vz + rand() % 2000 - 1000;
            }
        }
        if (age == 2) {
            part = BOLT3_TASK(StartEffectTask(DrawBolt3OneDome));
            part->place = task->place;
            part->turn.vx = part->turn.vy = part->turn.vz = 0;
        }
        if (age == 2) {
            part = BOLT3_TASK(StartEffectTask(DrawBolt3OneRing));
            part->place.vx = task->place.vx;
            part->place.vy = 0;
            part->place.vz = task->place.vz;
        }
        if (age == 30) {
            FadeStageBrightness(0, 4);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_thundg1 801B0E98 Bolt3OnePacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
 * Entry: nothing; the running task has the buffer's number in frame. Exit: the packet pointer.
 */
void Bolt3OnePacketBufferTask(void)
{
    Bolt3Task *task;

    task = BOLT3_TASK(current_effect_task);
    bolt_3_packet_pointer = &bolt_3_packet_buffers[task->frame];
    if (effect_task_count < 2) {
        task->state = -1;
    }
    task->frame ^= 1;
}

/*
 * @routine m_thundg1 801B0F00 StartBolt3OneTasks
 * WHAT IT DOES: Starts the spell Bolt 3 on one target.
 * HOW: Loads the textures, starts the task that changes the packet buffers, has the battle start the spell at its targets in the same frame, and
 *      plays the sound in the middle.
 * Entry: the targets as bits, the number of the action. Exit: nothing.
 */
void StartBolt3OneTasks(s32 targets, s32 action)
{
    EffectTexturesLoad(bolt_3_textures, 0, 0, 0);
    StartEffectTask(Bolt3OnePacketBufferTask);
    ForEachTarget(targets, action, 0, StartBolt3OneOnTarget);
    PlayEffectSound(32, 64, 70);
}

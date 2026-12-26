/* The judgment bolts of the summon Ramuh: the bolts from the staff, the shock on each target and the sparks over the whole screen. */
#include "ramuh.h"

#define BOLTS 8
#define BOLT_SIZE 0x7000
#define SCREEN_SPARKS 2                 /* in each frame */

/*
 * @routine m_lamu 801B2870 DrawRamuhJudgmentBolt
 * WHAT IT DOES: A task that draws one judgment bolt from the tip of the staff, with a spark at its end.
 * HOW: Grows for two frames, stays for 38 and fades out in five. It goes slowly round the staff and is turned to the camera. The eight pictures
 *      are in two animations of four.
 * Entry: nothing; the running task has the turn. Exit: nothing.
 */
void DrawRamuhJudgmentBolt(void)
{
    ShownEffectTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    SVECTOR *place;
    s32 frame;
    s32 flag;

    task = RUNNING_TASK;
    matrix = (MATRIX *)0x1F800000;
    scale = (VECTOR *)(matrix + 1);
    place = (SVECTOR *)(scale + 1);
    frame = task->frame;
    if (frame < 2) {
        scale->vx = scale->vy = scale->vz = frame * BOLT_SIZE / 2;
        ramuh_judgment_bolt_request.colour.r = ramuh_judgment_bolt_request.colour.g = ramuh_judgment_bolt_request.colour.b = 128;
    } else {
        frame -= 2;
        if (frame < 38) {
            scale->vx = scale->vy = scale->vz = BOLT_SIZE;
            ramuh_judgment_bolt_request.colour.r = ramuh_judgment_bolt_request.colour.g = ramuh_judgment_bolt_request.colour.b = 128;
        } else {
            frame -= 38;
            if (frame < 5) {
                scale->vx = scale->vy = scale->vz = BOLT_SIZE;
                ramuh_judgment_bolt_request.colour.r = ramuh_judgment_bolt_request.colour.g = ramuh_judgment_bolt_request.colour.b = frame * -128 / 5 + 128;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    RotMatrixYXZ((SVECTOR *)&task->stepX, matrix);
    matrix->t[0] = ramuh_strike_place->vx;
    matrix->t[1] = ramuh_strike_place->vy;
    matrix->t[2] = ramuh_strike_place->vz;
    CompMatrix(&ramuh_scene_matrix, matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    OrthonormalizeFromSecondColumn(matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    if ((ramuh_judgment_bolt_request.frame = task->frame & 7) < 4) {
        ramuh_judgment_bolt_request.animation = &ramuh_judgment_bolt_animation_one;
    } else {
        ramuh_judgment_bolt_request.animation = &ramuh_judgment_bolt_animation_other;
        ramuh_judgment_bolt_request.frame -= 4;
    }
    battle_packet_pointer = DrawRamuhBoltFrame(&ramuh_judgment_bolt_request, battle_frame->depths, 12, battle_packet_pointer);
    place->vx = 0;
    place->vy = -1984;
    place->vz = 0;
    RotTrans(place, (VECTOR *)ramuh_judgment_spark_matrix.t, &flag);
    SetRotMatrix(&ramuh_judgment_spark_matrix);
    SetTransMatrix(&ramuh_judgment_spark_matrix);
    battle_packet_pointer = DrawEffectSprite(&ramuh_judgment_spark_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->stepY += 80;
        task->frame++;
    }
}

/*
 * @routine m_lamu 801B2B38 StartRamuhJudgmentBolts
 * WHAT IT DOES: A task that starts the eight judgment bolts.
 * HOW: Even angles around the staff with a little chance in them, and a slope that is left to chance too.
 * Entry: nothing. Exit: the tasks it starts; its own has ended.
 */
void StartRamuhJudgmentBolts(void)
{
    ShownEffectTask *task;
    ShownEffectTask *made;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        for (i = 0; i < BOLTS; i++) {
            made = START_TASK(DrawRamuhJudgmentBolt);
            made->place.vx = made->place.vy = made->place.vz = 0;
            made->stepX = rand() % 432 - 0x600;
            made->stepY = i * 0x1000 / BOLTS + rand() % 256;
            made->stepZ = 0;
        }
        task->state = -1;
    }
}

/*
 * @routine m_lamu 801B2C3C DrawRamuhTargetShock
 * WHAT IT DOES: A task that draws the shock on one target.
 * HOW: Its animation runs round and round while the light goes down for 20 frames. A frame below 0 would show it in full light.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawRamuhTargetShock(void)
{
    ShownEffectTask *task;
    s32 frame;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 0) {
        ramuh_shock_request.colour.r = ramuh_shock_request.colour.g = ramuh_shock_request.colour.b = 128;
    } else {
        if (frame < 20) {
            ramuh_shock_request.colour.r = ramuh_shock_request.colour.g = ramuh_shock_request.colour.b = frame * -128 / 20 + 128;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&task->place, 0x4000, -500);
    ramuh_shock_request.frame = task->frame % ramuh_shock_animation.frames;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ramuh_shock_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_lamu 801B2D80 DrawRamuhScreenSpark
 * WHAT IT DOES: A task that draws one spark over the picture, not in the battle's space.
 * HOW: Through a matrix that only has its size and its place before the camera. It runs through its animation once, behind all else.
 * Entry: nothing; the running task has the place and the size. Exit: nothing.
 */
void DrawRamuhScreenSpark(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    ramuh_screen_spark_matrix.m[0][0] = ramuh_screen_spark_matrix.m[1][1] = task->valueE;
    ramuh_screen_spark_matrix.t[0] = task->place.vx;
    ramuh_screen_spark_matrix.t[1] = task->place.vy;
    ramuh_screen_spark_matrix.t[2] = task->place.vz;
    SetRotMatrix(&ramuh_screen_spark_matrix);
    SetTransMatrix(&ramuh_screen_spark_matrix);
    ramuh_screen_spark_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&ramuh_screen_spark_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= ramuh_screen_spark_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lamu 801B2E90 StartRamuhScreenSparks
 * WHAT IT DOES: A task that puts sparks all over the picture for 45 frames.
 * HOW: Two in each frame. Place and size are left to chance.
 * Entry: nothing. Exit: the tasks it starts.
 */
void StartRamuhScreenSparks(void)
{
    ShownEffectTask *task;
    ShownEffectTask *made;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        for (i = 0; i < SCREEN_SPARKS; i++) {
            made = START_TASK(DrawRamuhScreenSpark);
            made->place.vx = rand() % 2560 - 1280;
            made->place.vy = rand() % 1920 - 960;
            made->place.vz = 0x1000;
            made->valueE = rand() % 0xC00 + 0x400;
        }
        task->frame++;
        if (task->frame >= 45) {
            task->state = -1;
        }
    }
}

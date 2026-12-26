/* The sky over the battle as the breath of the summon Bahamut ZERO breaks through it. */
#include "bahamut_zero.h"

#define SKY_HEIGHT -296                 /* where the sky's middle lies before the camera */

extern TILE black_view_packets[2];
extern s32 black_view_side;
extern ModelDrawRequest sky_layer_a_request;
extern ModelDrawRequest sky_layer_b_request;
extern SVECTOR sky_layer_a_turn;
extern SVECTOR sky_layer_b_turn;
extern MATRIX sky_layer_a_matrix;
extern MATRIX sky_layer_b_matrix;
extern VECTOR *sky_layer_scale;
extern ModelDrawRequest sky_glint_request;
extern ModelWork *sky_glint_work;
extern ModelDrawRequest sky_glow_request;
extern MATRIX sky_glow_matrix;
extern s32 *sky_layer_ways[2];

/*
 * @routine m_vahamut0 801B4C74 BlackenBahamutZeroViewTask
 * WHAT IT DOES: Keeps the screen black behind the sky for 70 frames.
 * HOW: A black rectangle, one for each of the two pictures.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void BlackenBahamutZeroViewTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    AddPrim(&battle_frame->depths[FARTHEST_DEPTH], &black_view_packets[black_view_side]);
    black_view_side ^= 1;
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B4D20 DrawBahamutZeroSkyTask
 * WHAT IT DOES: Draws the sky's two layers and lets them burst open.
 * HOW: For 40 frames they slide slowly. In the next 15 they grow by three eighths, turn, each at its own speed, and their points go over to
 *      another shape.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroSkyTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;
    s32 open;

    task = &effect_tasks[current_effect_task];
    if (!task->frame) {
        s32 skyAt = bahamut_zero_sky_archive[2];
        s32 otherSkyAt = bahamut_zero_sky_archive[3];
        s32 shapeAt = bahamut_zero_sky_archive[5];
        s32 otherShapeAt = bahamut_zero_sky_archive[6];

        sky_layer_a_request.model = bahamut_zero_sky_archive + skyAt;
        sky_layer_b_request.model = bahamut_zero_sky_archive + otherSkyAt;
        sky_layer_ways[0] = bahamut_zero_sky_archive + shapeAt;
        sky_layer_ways[1] = bahamut_zero_sky_archive + otherShapeAt;
    }
    frame = task->frame;
    if (frame < 40) {
        done = (frame << 12) / 40;
        sky_layer_a_matrix.t[0] = (done * 40 >> 12) - 40;
        sky_layer_a_matrix.t[1] = (done * -40 >> 12) + SKY_HEIGHT + 40;
        sky_layer_a_matrix.t[2] = 0x1000;
        sky_layer_b_matrix.t[0] = (done * 40 >> 12) - 40;
        sky_layer_b_matrix.t[1] = (done * -40 >> 12) + SKY_HEIGHT + 40;
        sky_layer_b_matrix.t[2] = 0x1000;
        open = 0;
        size = 0x1000;
    } else {
        frame -= 40;
        if (frame < 15) {
            if (!frame) {
                sky_layer_a_matrix.t[0] = sky_layer_b_matrix.t[0] = 0;
                sky_layer_a_matrix.t[1] = sky_layer_b_matrix.t[1] = SKY_HEIGHT;
                sky_layer_a_matrix.t[2] = sky_layer_b_matrix.t[2] = 0x1000;
            }
            done = (frame << 12) / 15;
            size = (done * 0x600 >> 12) + 0x1000;
            open = EaseBahamutZeroProgress(done, -752);
            sky_layer_a_turn.vx = (open * 0x800 >> 12) + 0x400;
            open = EaseBahamutZeroProgress(done, -752);
            sky_layer_b_turn.vx = (open * 0x600 >> 12) + 0x400;
            open = EaseBahamutZeroProgress(done, 1023);
        } else {
            task->state = -1;
            return;
        }
    }
    sky_layer_scale->vx = sky_layer_scale->vy = sky_layer_scale->vz = size;
    RotMatrixYXZ(&sky_layer_a_turn, &sky_layer_a_matrix);
    ScaleMatrix(&sky_layer_a_matrix, sky_layer_scale);
    SetRotMatrix(&sky_layer_a_matrix);
    SetTransMatrix(&sky_layer_a_matrix);
    battle_packet_pointer = DrawBahamutZeroMovingMesh(&sky_layer_a_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer, (u8 *)sky_layer_ways[0], open);
    sky_layer_scale->vx = sky_layer_scale->vy = sky_layer_scale->vz = size;
    RotMatrixYXZ(&sky_layer_b_turn, &sky_layer_b_matrix);
    ScaleMatrix(&sky_layer_b_matrix, sky_layer_scale);
    SetRotMatrix(&sky_layer_b_matrix);
    SetTransMatrix(&sky_layer_b_matrix);
    battle_packet_pointer = DrawBahamutZeroMovingMesh(&sky_layer_b_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer, (u8 *)sky_layer_ways[1], open);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B5094 DrawBahamutZeroSkyGlintTask
 * WHAT IT DOES: Lets a glint flash in the sky.
 * HOW: Waits for ten frames. Then a flat model that turns grows for five frames and gets smaller for five.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroSkyGlintTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!task->frame) {
        sky_glint_request.model = ARCHIVE_PART(bahamut_zero_sky_archive, 4);
    }
    frame = task->frame;
    if (frame < 10) {
        if (!battle_paused) {
            task->frame++;
        }
    } else {
        frame -= 10;
        if (frame < 5) {
            done = (frame << 12) / 5;
            sky_glint_work->scale.vx = sky_glint_work->scale.vy = sky_glint_work->scale.vz = done * 0x400 >> 12;
        } else {
            frame -= 5;
            if (frame < 5) {
                done = (frame << 12) / 5;
                sky_glint_work->scale.vx = sky_glint_work->scale.vy = sky_glint_work->scale.vz = (0x1000 - done) * 0x400 >> 12;
            } else {
                task->state = -1;
                return;
            }
        }
        done = (task->frame << 12) / 10;
        sky_glint_work->turn.vx = 0;
        sky_glint_work->turn.vz = done * 0x600 >> 12;
        sky_glint_work->turn.vy = 0;
        RotMatrixYXZ(&sky_glint_work->turn, &sky_glint_work->matrix);
        sky_glint_work->matrix.t[0] = 0;
        sky_glint_work->matrix.t[1] = SKY_HEIGHT;
        sky_glint_work->matrix.t[2] = 0x1000;
        ScaleMatrix(&sky_glint_work->matrix, &sky_glint_work->scale);
        SetRotMatrix(&sky_glint_work->matrix);
        SetTransMatrix(&sky_glint_work->matrix);
        battle_packet_pointer = DrawEffectModel(&sky_glint_request, &battle_frame->depths[FARTHEST_DEPTH - 1], 0, battle_packet_pointer);
        if (!battle_paused) {
            task->frame++;
        }
    }
}

/*
 * @routine m_vahamut0 801B52A0 DrawBahamutZeroSkyGlowTask
 * WHAT IT DOES: Draws the light in the middle of the sky that comes nearer.
 * HOW: A flat model that grows for 45 frames, slowly at first.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroSkyGlowTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 45) {
        done = (frame << 12) / 45;
        done = EaseBahamutZeroProgress(done, -752);
        sky_glow_matrix.m[0][0] = sky_glow_matrix.m[1][1] = sky_glow_matrix.m[2][2] = (done * 992 >> 12) + 16;
    } else {
        task->state = -1;
        return;
    }
    SetRotMatrix(&sky_glow_matrix);
    SetTransMatrix(&sky_glow_matrix);
    battle_packet_pointer = DrawEffectModel(&sky_glow_request, &battle_frame->depths[FARTHEST_DEPTH - 1], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

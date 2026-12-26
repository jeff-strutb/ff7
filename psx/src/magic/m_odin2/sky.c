/* The night the summon comes out of: clouds, the moon, the rock he stands on and the mist round it. */
#include "sword.h"

#define SKY_WIDTH 0x1000                /* the clouds' picture, on the screen */
#define MIST_WIDTH 0x800

/* The place of clouds and moon in the last part. */
#define LATE_SKY_Y -4900
#define LATE_SKY_Z -7692

extern TintedSpriteRequest odin_sword_cloud_request;
extern s32 odin_sword_cloud_scroll;
extern SpriteFrameRequest odin_sword_moon_request;
extern ModelDrawRequest odin_sword_rock_request;
extern MATRIX odin_sword_rock_matrix;
extern MATRIX *odin_sword_rock_work;
extern TintedSpriteRequest odin_sword_mist_request;
extern MATRIX odin_sword_mist_matrix;
extern s32 odin_sword_mist_scroll;

/*
 * @routine m_odin2 801B2400 DrawOdinSwordSky
 * WHAT IT DOES: Draws the clouds of the night sky for 160 frames.
 * HOW: They get bright in ten frames. One picture is drawn three times side by side and goes to the left by 16 in every frame. For the last 25
 *      frames it lies at another place.
 * Entry: nothing; the running task counts the frames and has the place. Exit: the packet pointer moves on.
 */
void DrawOdinSwordSky(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        part = (frame << 12) / 10;
        odin_sword_cloud_request.colour.r = odin_sword_cloud_request.colour.g = odin_sword_cloud_request.colour.b = part * 128 >> 12;
    } else {
        frame -= 10;
        if (frame < 125) {
            setSpriteColour(odin_sword_cloud_request, 0x2E808080);
        } else {
            frame -= 125;
            if (frame < 25) {
                if (!frame) {
                    task->place.vx = 0;
                    task->place.vy = LATE_SKY_Y;
                    task->place.vz = LATE_SKY_Z;
                }
            } else {
                task->state = -1;
                return;
            }
        }
    }
    matrix = PlaceOdinSwordBillboard(&task->place, 0x2000, 0);
    matrix->t[0] += odin_sword_cloud_scroll;
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odin_sword_cloud_request, &battle_frame->depths[FARTHEST_DEPTH - 1], 0, battle_packet_pointer);
    matrix->t[0] -= SKY_WIDTH;
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odin_sword_cloud_request, &battle_frame->depths[FARTHEST_DEPTH - 1], 0, battle_packet_pointer);
    matrix->t[0] += 2 * SKY_WIDTH;
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odin_sword_cloud_request, &battle_frame->depths[FARTHEST_DEPTH - 1], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        odin_sword_cloud_scroll -= 16;
    }
}

/*
 * @routine m_odin2 801B25F8 DrawOdinSwordMoon
 * WHAT IT DOES: Draws the moon behind the clouds for 160 frames.
 * HOW: For the last 25 frames it lies at another place, as the clouds do.
 * Entry: nothing; the running task counts the frames and has the place. Exit: the packet pointer moves on.
 */
void DrawOdinSwordMoon(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 135) {
    } else {
        frame -= 135;
        if (frame < 25) {
            if (!frame) {
                task->place.vx = 0;
                task->place.vy = LATE_SKY_Y;
                task->place.vz = LATE_SKY_Z;
            }
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceOdinSwordBillboard(&task->place, 0x2000, 0);
    battle_packet_pointer = DrawEffectSpriteFrame(&odin_sword_moon_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_odin2 801B26D0 DrawOdinSwordRock
 * WHAT IT DOES: Draws the rock the summon stands on for 60 frames.
 * HOW: It does not move in the summon's space.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawOdinSwordRock(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&odin_sword_view_matrix, &odin_sword_rock_matrix, odin_sword_rock_work);
    SetRotMatrix(odin_sword_rock_work);
    SetTransMatrix(odin_sword_rock_work);
    battle_packet_pointer = DrawEffectModel(&odin_sword_rock_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_odin2 801B27A8 DrawOdinSwordMist
 * WHAT IT DOES: Draws the mist at the rock for 60 frames.
 * HOW: It is black for 35 frames, gets half bright in ten and stays so. One picture is drawn three times side by side behind all else and goes to
 *      the right by 8 in every frame; after the width of one picture it begins again.
 * Entry: nothing; the running task counts the frames and has the place. Exit: the packet pointer moves on.
 */
void DrawOdinSwordMist(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 35) {
        setSpriteColour(odin_sword_mist_request, 0x2E000000);
    } else {
        frame -= 35;
        if (frame < 10) {
            part = (frame << 12) / 10;
            odin_sword_mist_request.colour.r = part * 64 >> 12;
            odin_sword_mist_request.colour.g = part * 64 >> 12;
            odin_sword_mist_request.colour.b = part * 64 >> 12;
        } else {
            frame -= 10;
            if (frame < 15) {
                odin_sword_mist_request.colour.r = 64;
                odin_sword_mist_request.colour.g = 64;
                odin_sword_mist_request.colour.b = 64;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    PlaceOdinSwordMist(&task->place, 0, &odin_sword_mist_matrix);
    SetRotMatrix(&odin_sword_mist_matrix);
    odin_sword_mist_matrix.t[0] += odin_sword_mist_scroll;
    SetTransMatrix(&odin_sword_mist_matrix);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odin_sword_mist_request, &battle_frame->behind, 0, battle_packet_pointer);
    odin_sword_mist_matrix.t[0] += MIST_WIDTH;
    SetTransMatrix(&odin_sword_mist_matrix);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odin_sword_mist_request, &battle_frame->behind, 0, battle_packet_pointer);
    odin_sword_mist_matrix.t[0] += MIST_WIDTH;
    SetTransMatrix(&odin_sword_mist_matrix);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odin_sword_mist_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        odin_sword_mist_scroll += 8;
        if (odin_sword_mist_scroll >= -MIST_WIDTH / 2) {
            odin_sword_mist_scroll -= MIST_WIDTH;
        }
    }
}

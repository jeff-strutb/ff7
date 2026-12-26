/* The light that rises from a unit when its limit is ready or used, with its sparks. */
#include "actor_effects.h"

#define AURA_FRAMES 16
#define SPARK_FRAMES 8

/* The three kinds of light, each with its own matrix and the place in fast RAM where it meets the camera's. */
extern MATRIX limit_ground_matrix;
extern MATRIX *limit_ground_view;
extern MATRIX limit_pillar_matrix;
extern MATRIX *limit_pillar_view;
extern MATRIX limit_closing_matrix;
extern MATRIX *limit_closing_view;

extern s32 limit_aura_pillar_model[];
extern s32 limit_aura_ground_model[];
extern ModelDrawRequest limit_aura_request;
extern SpriteFrameRequest limit_spark_sprite;
extern s16 limit_spark_palettes[];

/*
 * @routine battle 800D6840 DrawLimitAuraModel
 * WHAT IT DOES: Draws the light of a limit from the model of one quarter of it.
 * HOW: Four times, turned over along x, then along x and z, then along z. Each time the matrix is set again, since the
 *      drawing turns it over in place. The scroll and the palette that the caller may have set go back to 0.
 * Entry: the matrix. Exit: nothing.
 */
void DrawLimitAuraModel(MATRIX *m)
{
    SetFarColor(0, 0, 0);
    SetRotMatrix(m);
    SetTransMatrix(m);
    limit_aura_request.flags &= ~(DRAW_MIRROR_X | DRAW_MIRROR_Z);
    battle_packet_pointer = DrawEffectModel(&limit_aura_request, battle_frame->depths, 12, battle_packet_pointer);
    SetRotMatrix(m);
    limit_aura_request.flags |= DRAW_MIRROR_X;
    battle_packet_pointer = DrawEffectModel(&limit_aura_request, battle_frame->depths, 12, battle_packet_pointer);
    SetRotMatrix(m);
    limit_aura_request.flags |= DRAW_MIRROR_Z;
    battle_packet_pointer = DrawEffectModel(&limit_aura_request, battle_frame->depths, 12, battle_packet_pointer);
    SetRotMatrix(m);
    limit_aura_request.flags &= ~DRAW_MIRROR_X;
    battle_packet_pointer = DrawEffectModel(&limit_aura_request, battle_frame->depths, 12, battle_packet_pointer);
    limit_aura_request.textureScroll = 0;
    limit_aura_request.palette = 0;
}

/*
 * @routine battle 800D6998 DrawSpreadingLimitAura
 * WHAT IT DOES: The task of a ring of light that spreads over the ground from a unit.
 * HOW: Its width grows by a quarter in each frame, its height rises and falls with a sine. In the second half it
 *      goes out.
 * Entry: nothing. Exit: nothing; the task ends after 16 frames.
 */
void DrawSpreadingLimitAura(void)
{
    AuraTask *task;

    task = &drawTasks[currentDrawTask];
    limit_ground_matrix.m[1][1] = rsin(task->frame * 0x80) + 0x1000;
    limit_ground_matrix.m[0][0] = limit_ground_matrix.m[2][2] = task->frame * 0x400;
    if (task->frame < 8) {
        limit_aura_request.fade = 0;
    } else {
        limit_aura_request.fade = (task->frame - 8) * 0x200;
    }
    limit_ground_matrix.t[0] = task->place.vx;
    limit_ground_matrix.t[1] = 0;
    limit_ground_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix.m, &limit_ground_matrix, limit_ground_view);
    limit_aura_request.model = limit_aura_ground_model;
    DrawLimitAuraModel(limit_ground_view);
    if (battle_paused == 0 && ++task->frame == AURA_FRAMES) {
        task->state = -1;
    }
}

/*
 * @routine battle 800D6ACC DrawRisingLimitAura
 * WHAT IT DOES: The task of a pillar of light that rises from a unit.
 * HOW: It widens all the time and grows in height for the first half. In the second half it goes out.
 * Entry: nothing. Exit: nothing; the task ends after 16 frames.
 */
void DrawRisingLimitAura(void)
{
    AuraTask *task;

    task = &drawTasks[currentDrawTask];
    limit_pillar_matrix.m[0][0] = limit_pillar_matrix.m[2][2] = task->frame * 0x600;
    if (task->frame < 8) {
        limit_pillar_matrix.m[1][1] = task->frame * 0xC00;
        limit_aura_request.fade = 0;
    } else if (task->frame < 16) {
        limit_pillar_matrix.m[1][1] = 0x6000;
        limit_aura_request.fade = (task->frame - 8) << 9;
    }
    limit_pillar_matrix.t[0] = task->place.vx;
    limit_pillar_matrix.t[1] = 0;
    limit_pillar_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix.m, &limit_pillar_matrix, limit_pillar_view);
    limit_aura_request.model = limit_aura_pillar_model;
    DrawLimitAuraModel(limit_pillar_view);
    if (battle_paused == 0 && ++task->frame == AURA_FRAMES) {
        task->state = -1;
    }
}

/*
 * @routine battle 800D6C20 DrawClosingLimitAura
 * WHAT IT DOES: The task of a ring of light that draws together around a unit.
 * HOW: The spreading ring run backwards, from frame 14. It lights up in the first half and goes out in the second, with
 *      another part of the texture and another palette.
 * Entry: nothing. Exit: nothing; the task ends after 16 frames.
 */
void DrawClosingLimitAura(void)
{
    AuraTask *task;

    task = &drawTasks[currentDrawTask];
    limit_closing_matrix.m[1][1] = rsin((14 - task->frame) * 0x80) + 0x1000;
    limit_closing_matrix.m[0][0] = limit_closing_matrix.m[2][2] = (14 - task->frame) * 0x400;
    if (task->frame < 8) {
        limit_aura_request.fade = -(task->frame << 12) / 8 + 0x1000;
    } else {
        limit_aura_request.fade = (task->frame - 8) * 0x200;
    }
    limit_closing_matrix.t[0] = task->place.vx;
    limit_closing_matrix.t[1] = 0;
    limit_closing_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix.m, &limit_closing_matrix, limit_closing_view);
    limit_aura_request.model = limit_aura_ground_model;
    limit_aura_request.textureScroll = 128;
    limit_aura_request.palette = 128;
    DrawLimitAuraModel(limit_closing_view);
    if (battle_paused == 0 && ++task->frame == AURA_FRAMES) {
        task->state = -1;
    }
}

/*
 * @routine battle 800D6D8C LimitSparkTask
 * WHAT IT DOES: The task of a spark that flies in to the middle of a unit.
 * HOW: The way that is left goes from 1 to 0. The spark swings to one side on its way and becomes smaller, and it comes
 *      nearer to the camera at first.
 * Entry: nothing. Exit: nothing; the task ends after 8 frames.
 */
void LimitSparkTask(void)
{
    AuraTask *task;
    s32 wayLeft;
    s32 swing;
    MATRIX *view;
    VECTOR middle;
    s32 flag;

    task = &drawTasks[currentDrawTask];
    wayLeft = 0x1000 - (task->frame << 12) / SPARK_FRAMES;
    swing = rsin(wayLeft / 2);
    SetRotMatrix(&battle_camera_matrix.m);
    SetTransMatrix(&battle_camera_matrix.m);
    RotTrans(&task->place, &middle, &flag);
    view = PlaceScaledBillboard(&task->place, (-(wayLeft * 0x500) >> 12) + 0xA00, (0x200 - middle.vz) * wayLeft >> 12);
    view->t[0] += (task->outX * wayLeft >> 12) + (task->besideX * swing >> 11);
    view->t[1] += (task->outY * wayLeft >> 12) + (task->besideY * swing >> 11);
    SetTransMatrix(view);
    limit_spark_sprite.palette = limit_spark_palettes[task->state];
    battle_packet_pointer = DrawEffectSpriteFrame(&limit_spark_sprite, battle_frame->depths, 12, battle_packet_pointer);
    if (battle_paused == 0 && ++task->frame >= SPARK_FRAMES) {
        task->state = -1;
    }
}

/*
 * @routine battle 800D6F78 StartLimitSparksTask
 * WHAT IT DOES: The task that sends out the sparks, one in each frame.
 * HOW: Each comes from a direction by chance, 200 away on the screen, and swings at a right angle to it.
 *      Bug: the number that picks its palette has a part that was never set, so it holds what the register held.
 * Entry: nothing. Exit: nothing; the task ends after 23 frames.
 */
void StartLimitSparksTask(void)
{
    AuraTask *task;
    AuraTask *spark;
    s32 first;
    s32 angle;
    s32 unused[20];

    task = &drawTasks[currentDrawTask];
    if (battle_paused == 0) {
        spark = &drawTasks[StartDrawTask(LimitSparkTask)];
        spark->state = (task->frame + first) % 5;
        spark->place = task->place;
        angle = rand() & 0xFFF;
        spark->outX = rsin(angle) * 200 >> 12;
        spark->outY = rcos(angle) * 200 >> 12;
        spark->besideX = spark->outY;
        spark->besideY = -spark->outX;
        if (++task->frame >= 23) {
            task->state = -1;
        }
    }
}

/*
 * @routine battle 800D70C0 RepeatLimitAuraTask
 * WHAT IT DOES: The task that starts one light after the other at a unit.
 * HOW: One in every fourth frame, by the routine the task holds, at the task's own place.
 * Entry: nothing. Exit: nothing; the task ends after 13 frames, with four lights started.
 */
void RepeatLimitAuraTask(void)
{
    AuraTask *task;
    AuraTask *light;

    task = &drawTasks[currentDrawTask];
    if (battle_paused == 0) {
        if ((task->frame & 3) == 0) {
            light = &drawTasks[StartDrawTask(task->draw)];
            light->place = task->place;
        }
        if (++task->frame == 13) {
            task->state = -1;
        }
    }
}

/*
 * @routine battle 800D7178 StartLimitAura
 * WHAT IT DOES: Starts one of the lights of a limit at the middle of a unit.
 * HOW: 0 spreads over the ground, 1 rises, 2 draws together, 3 spreads and has sparks fly in as well.
 * Entry: the unit, the kind. Exit: nothing.
 */
void StartLimitAura(s32 actor, s32 kind)
{
    AuraTask *task;
    AuraTask *sparks;

    task = &drawTasks[StartDrawTask(RepeatLimitAuraTask)];
    GetActorBonePosition(actor, battleModels[actor].bones[0], &task->place);
    switch (kind) {
    case 0:
        task->draw = DrawSpreadingLimitAura;
        break;
    case 1:
        task->draw = DrawRisingLimitAura;
        break;
    case 2:
        task->draw = DrawClosingLimitAura;
        break;
    case 3:
        task->draw = DrawSpreadingLimitAura;
        sparks = &drawTasks[StartDrawTask(StartLimitSparksTask)];
        sparks->place = task->place;
        break;
    }
}

/*
 * @routine battle 800D72B4 ShortScreenFadeTask
 * WHAT IT DOES: The task that makes the screen white for two frames.
 * HOW: Goes to full white at once in the first frame and back at once in the third.
 * Entry: nothing. Exit: nothing; the task ends after 3 frames.
 */
void ShortScreenFadeTask(void)
{
    AuraTask *task;

    task = &drawTasks[currentDrawTask];
    if (battle_paused == 0) {
        if (task->frame == 0) {
            FadeScreenToWhite(1);
        }
        if (task->frame == 2) {
            FadeScreenFromWhite(1);
            task->state = -1;
        }
        task->frame++;
    }
}

/* The stage behind a battle: its ground, its walls and the parts of it that move. */
#include "battle_pictures.h"

#define HIDE_NEAR 1
#define HIDE_WALLS 2
#define HIDE_GROUND 4
#define HIDE_RAIN 8

#define DEPTHS (battle_frame->depths)
#define FAR_LAYER (&battle_frame->layers[0])
#define WALL_LAYER (&battle_frame->layers[13])

#define TOP_BIT 0x80000000
#define TOP_BIT_OFF 0x7FFFFFFF
#define STAGE_SECOND_PART ((s32 *)((stageFile.parts[1] & TOP_BIT_OFF) + (s32)&stageFile))

extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern s16 stage_fade_level;
extern s16 stageShakeCounter[];
extern s32 *stage_ground_model;

extern void DrawStageRain(void);
void DrawPassingLandscape(u8 node, s16 step, s16 start, s16 end);
void RattleStage(void);
void SwayStageNode(s32 node);
void DrawFadedStagePart(s32 part, u32 *order, s32 shift, s32 flags);

/*
 * @routine battle 800B9568 DrawBattleStage
 * WHAT IT DOES: Draws the stage of the battle for one picture and moves its moving parts.
 * HOW: The kind of the stage chooses which parts are drawn and which of them move: 0 is a landscape that passes by, 3
 *      has three parts that turn, 2 two rows that pass in opposite directions, 4 three parts that roll, and 1 and 5
 *      stand still. Four flags leave the near parts, the walls, the ground or the rain of stage 58 out.
 * Entry: nothing. Exit: nothing; stage_ground_model holds the second part of the stage's file.
 */
void DrawBattleStage(void)
{
    StageHeader *stage;
    s32 i;

    if (!(stage_hide_flags & HIDE_RAIN) && battleSetup.stage == 58) {
        DrawStageRain();
    }
    SetFarColor(stage_colour_red, stage_colour_green, stage_colour_blue);
    RotMatrixYXZ(&stagePartMatrices[0].turn, &stagePartMatrices[0].m);
    ApplyChildMatrix(&stagePartMatrices[0]);
    stage = STAGE_HEADER;
    switch (stage->kind) {
    case 0:
        if (!(stage_hide_flags & HIDE_WALLS)) {
            RattleStage();
            DrawFadedStagePart(1, DEPTHS, 12, 0);
            DrawFadedStagePart(5, DEPTHS, 12, 0);
            DrawFadedStagePart(6, DEPTHS, 12, 0);
            DrawFadedStagePart(7, DEPTHS, 12, 0);
            DrawFadedStagePart(11, DEPTHS, 12, 0);
        }
        stage_ground_model = STAGE_SECOND_PART;
        if (!(stage_hide_flags & HIDE_NEAR)) {
            if (!(stage_hide_flags & HIDE_GROUND)) {
                RotMatrixYXZ(&stagePartMatrices[1].turn, &stagePartMatrices[1].m);
                ApplyChildMatrix(&stagePartMatrices[1]);
                DrawFadedStagePart(4, WALL_LAYER, 4, 0);
                DrawFadedStagePart(3, WALL_LAYER, 4, 0);
                DrawFadedStagePart(2, WALL_LAYER, 4, 0);
            }
            DrawPassingLandscape(2, 1000, 30000, 40000);
            DrawPassingLandscape(3, 1000, 20000, 30000);
            DrawPassingLandscape(4, 1000, 10000, 20000);
            DrawPassingLandscape(5, 1000, 0, 10000);
            DrawPassingLandscape(6, 1000, -10000, 0);
            DrawPassingLandscape(7, 1000, -20000, -10000);
            DrawPassingLandscape(8, 1000, -30000, -20000);
            DrawPassingLandscape(9, 1000, -40000, -30000);
        }
        break;
    case 3:
        if (!(stage_hide_flags & HIDE_WALLS)) {
            DrawFadedStagePart(1, FAR_LAYER, 0, 0);
        }
        if (!(stage_hide_flags & HIDE_NEAR)) {
            if (!(stage_hide_flags & HIDE_GROUND)) {
                DrawFadedStagePart(2, WALL_LAYER, 4, 0);
                DrawFadedStagePart(3, WALL_LAYER, 4, 0);
                DrawFadedStagePart(4, WALL_LAYER, 4, 0);
            }
            stagePartMatrices[1].turn.vy++;
            RotMatrixYXZ(&stagePartMatrices[1].turn, &stagePartMatrices[1].m);
            ApplyChildMatrix(&stagePartMatrices[1]);
            DrawFadedStagePart(5, DEPTHS, 12, 0);
            stagePartMatrices[2].turn.vy += 2;
            RotMatrixYXZ(&stagePartMatrices[2].turn, &stagePartMatrices[2].m);
            ApplyChildMatrix(&stagePartMatrices[2]);
            DrawFadedStagePart(6, DEPTHS, 12, 0);
            stagePartMatrices[3].turn.vy += 4;
            RotMatrixYXZ(&stagePartMatrices[3].turn, &stagePartMatrices[3].m);
            ApplyChildMatrix(&stagePartMatrices[3]);
            DrawFadedStagePart(7, DEPTHS, 12, 0);
        }
        stage_ground_model = STAGE_SECOND_PART;
        break;
    case 1:
        if (!(stage_hide_flags & HIDE_WALLS)) {
            DrawFadedStagePart(1, FAR_LAYER, 0, 0);
            for (i = 5; i < stage->firstNear; i++) {
                DrawFadedStagePart(i, FAR_LAYER, 0, 0);
            }
        }
        stage_ground_model = STAGE_SECOND_PART;
        if (!(stage_hide_flags & HIDE_NEAR)) {
            if (!(stage_hide_flags & HIDE_GROUND)) {
                DrawFadedStagePart(2, WALL_LAYER, 4, 0);
                DrawFadedStagePart(3, WALL_LAYER, 4, 0);
                DrawFadedStagePart(4, WALL_LAYER, 4, 0);
            }
            for (i = stage->firstNear; i < stageFile.count - 1; i++) {
                DrawFadedStagePart(i, DEPTHS, 12, 0);
            }
        }
        break;
    case 2:
        stage_ground_model = STAGE_SECOND_PART;
        if (!(stage_hide_flags & HIDE_NEAR)) {
            DrawFadedStagePart(1, DEPTHS, 12, 0);
            DrawFadedStagePart(7, DEPTHS, 12, 0);
            RotMatrixYXZ(&stagePartMatrices[1].turn, &stagePartMatrices[1].m);
            ApplyChildMatrix(&stagePartMatrices[1]);
            DrawFadedStagePart(2, DEPTHS, 12, 0);
            DrawFadedStagePart(8, DEPTHS, 12, 0);
            RotMatrixYXZ(&stagePartMatrices[2].turn, &stagePartMatrices[2].m);
            ApplyChildMatrix(&stagePartMatrices[2]);
            if (stagePartMatrices[2].place.vy == -12500) {
                stagePartMatrices[2].place.vy = 0;
            }
            stagePartMatrices[2].place.vy -= 100;
            for (i = 3; i < 6; i++) {
                DrawFadedStagePart(i, DEPTHS, 12, 0);
            }
            for (i = 9; i < 11; i++) {
                DrawFadedStagePart(i, DEPTHS, 12, 0);
            }
            RotMatrixYXZ(&stagePartMatrices[4].turn, &stagePartMatrices[4].m);
            ApplyChildMatrix(&stagePartMatrices[4]);
            if (stagePartMatrices[4].place.vy == 0) {
                stagePartMatrices[4].place.vy = 12500;
            }
            stagePartMatrices[4].place.vy -= 100;
            for (i = 3; i < 6; i++) {
                DrawFadedStagePart(i, DEPTHS, 12, 0);
            }
            for (i = 9; i < 11; i++) {
                DrawFadedStagePart(i, DEPTHS, 12, 0);
            }
            RotMatrixYXZ(&stagePartMatrices[3].turn, &stagePartMatrices[3].m);
            ApplyChildMatrix(&stagePartMatrices[3]);
            DrawFadedStagePart(6, DEPTHS, 12, 0);
            SwayStageNode(0);
            SwayStageNode(1);
        }
        break;
    case 4:
        if (!(stage_hide_flags & HIDE_WALLS)) {
            DrawFadedStagePart(1, WALL_LAYER, 3, 0);
            DrawFadedStagePart(5, WALL_LAYER, 3, 0);
        }
        stage_ground_model = STAGE_SECOND_PART;
        if (!(stage_hide_flags & HIDE_NEAR)) {
            if (!(stage_hide_flags & HIDE_GROUND)) {
                DrawFadedStagePart(2, WALL_LAYER, 4, 0);
                RotMatrixYXZ(&stagePartMatrices[4].turn, &stagePartMatrices[4].m);
                ApplyChildMatrix(&stagePartMatrices[4]);
                DrawFadedStagePart(3, WALL_LAYER, 4, 0);
                DrawFadedStagePart(4, WALL_LAYER, 4, 0);
            }
            stagePartMatrices[1].turn.vz += 8;
            stagePartMatrices[1].place.vy = -2500;
            RotMatrixYXZ(&stagePartMatrices[1].turn, &stagePartMatrices[1].m);
            ApplyChildMatrix(&stagePartMatrices[1]);
            DrawFadedStagePart(6, FAR_LAYER, 0, 0);
            stagePartMatrices[2].turn.vz += 6;
            stagePartMatrices[2].place.vy = -2500;
            RotMatrixYXZ(&stagePartMatrices[2].turn, &stagePartMatrices[2].m);
            ApplyChildMatrix(&stagePartMatrices[2]);
            DrawFadedStagePart(7, FAR_LAYER, 0, 0);
            stagePartMatrices[3].turn.vz += 4;
            stagePartMatrices[3].place.vy = -2500;
            RotMatrixYXZ(&stagePartMatrices[3].turn, &stagePartMatrices[3].m);
            ApplyChildMatrix(&stagePartMatrices[3]);
            DrawFadedStagePart(8, FAR_LAYER, 0, 0);
        }
        break;
    case 5:
        if (!(stage_hide_flags & HIDE_WALLS)) {
            DrawFadedStagePart(1, DEPTHS, 12, 0);
            for (i = 5; i < stage->firstNear; i++) {
                DrawFadedStagePart(i, DEPTHS, 12, 0);
            }
        }
        stage_ground_model = STAGE_SECOND_PART;
        if (!(stage_hide_flags & HIDE_NEAR)) {
            if (!(stage_hide_flags & HIDE_GROUND)) {
                DrawFadedStagePart(2, WALL_LAYER, 4, 0);
                DrawFadedStagePart(3, WALL_LAYER, 4, 0);
                DrawFadedStagePart(4, WALL_LAYER, 4, 0);
            }
            for (i = stage->firstNear; i < stageFile.count - 1; i++) {
                DrawFadedStagePart(i, DEPTHS, 12, 0);
            }
        }
        break;
    }
}

/*
 * @routine battle 800BA11C DrawPassingLandscape
 * WHAT IT DOES: Draws one stretch of a landscape that passes by, and moves it on.
 * HOW: The stretch goes back to its start when it has come exactly to its end. Every stretch is the same three parts.
 * Entry: the node of the stretch, the step, where it starts and where it ends. Exit: nothing.
 */
void DrawPassingLandscape(u8 node, s16 step, s16 start, s16 end)
{
    RotMatrixYXZ(&stagePartMatrices[node].turn, &stagePartMatrices[node].m);
    ApplyChildMatrix(&stagePartMatrices[node]);
    if (stagePartMatrices[node].place.vz == end) {
        stagePartMatrices[node].place.vz = start;
    }
    stagePartMatrices[node].place.vz += step;
    DrawFadedStagePart(8, DEPTHS, 12, 0);
    DrawFadedStagePart(9, DEPTHS, 12, 0);
    DrawFadedStagePart(10, DEPTHS, 12, 0);
}

/*
 * @routine battle 800BA24C RattleStage
 * WHAT IT DOES: Makes the stage rattle as on a train.
 * HOW: Two counters, one of 4 pictures and one of 32. The stage is 40 higher when the first is 0 and 80 when the
 *      second is.
 * Entry: nothing. Exit: nothing.
 */
void RattleStage(void)
{
    stagePartMatrices[0].place.vy = 0;
    if (stageShakeCounter[0] == 0) {
        stagePartMatrices[0].place.vy -= 40;
    }
    if (stageShakeCounter[1] == 0) {
        stagePartMatrices[0].place.vy -= 80;
    }
    stageShakeCounter[0]--;
    stageShakeCounter[0] &= 3;
    stageShakeCounter[1]--;
    stageShakeCounter[1] &= 0x1F;
}

/*
 * @routine battle 800BA2BC SwayStageNode
 * WHAT IT DOES: Lets one node of the stage sway up and down.
 * HOW: Its counter runs from 31 to 0; the node goes up by 25 in the one half and down in the other.
 * Entry: the node, 0 or 1. Exit: nothing.
 */
void SwayStageNode(s32 node)
{
    if (stageShakeCounter[node] < 16) {
        stagePartMatrices[node].place.vy -= 25;
    } else {
        stagePartMatrices[node].place.vy += 25;
    }
    stageShakeCounter[node]--;
    stageShakeCounter[node] &= 0x1F;
}

/*
 * @routine battle 800BA360 DrawFadedStagePart
 * WHAT IT DOES: Draws one part of the stage with the stage's fade.
 * HOW: Fills a request in fast RAM. The top bit of the part's place in the file makes it half clear.
 * Entry: the part, the drawing list, how far depths are shifted, more flags. Exit: the packet pointer moves on.
 */
void DrawFadedStagePart(s32 part, u32 *order, s32 shift, s32 flags)
{
    ModelDrawRequest *request;
    s32 offset;
    s32 halfClear;

    request = (ModelDrawRequest *)0x1F800320;
    offset = stageFile.parts[part];
    halfClear = offset & TOP_BIT ? DRAW_HALF_CLEAR : 0;
    flags |= 0x180;
    request->texturePage = 32;
    request->palette = 0;
    request->textureScroll = 0;
    request->model = (s32 *)((offset & TOP_BIT_OFF) + (s32)&stageFile);
    request->flags = halfClear | flags;
    request->fade = stage_fade_level;
    battle_packet_pointer = DrawEffectModel(request, order, shift, battle_packet_pointer);
}

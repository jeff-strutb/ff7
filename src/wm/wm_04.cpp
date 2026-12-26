#include "game.h"

/* WHAT IT DOES: Starts the small map in the corner of the world map.
 * HOW: Mode 0, the small one, with 8 points of the picture for each block.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075DEF0 ff7 InitWorldRadar */
void InitWorldRadar(void)
{
    keptWorldRadarMode = 0;
    worldRadarMode = keptWorldRadarMode;
    worldRadarBlockSize = worldScreenScale * 8;
}

/* WHAT IT DOES: Draws the small map or the large one with its markers.
 * HOW: Nothing is drawn in mode 2. The large map has three times the size and is only there on
 *      the overworld. It lies in the lower right corner and has 11 by 8 blocks of room for its
 *      9 by 7. The player and five models each get a blinking marker of their own colour; the
 *      player's blinks at half the pace. In the ways of looking 2 and 3 a triangle shows where
 *      the view points. The map picture itself comes last.
 * Entry: the angle of the view.
 * Exit: nothing. */
/* @implements 0x0075DF18 ff7 DrawWorldRadar */
void DrawWorldRadar(s16 viewAngle)
{
    ScreenVertex *thirdVertex;
    ScreenVertex *secondVertexUsed;
    ScreenVertex *firstVertexNow;
    s16 top[2];
    s16 leftEndHere[2];
    s16 rightEndUsed[2];
    int curUnused;
    int matrix[8];
    int i;
    int theMapTop;
    int bufferIndex;
    int oneMapLeft;
    int place[2];
    int placeZ;
    int spare;
    s16 screenPlace[2];
    s16 pictureRowRoom[2];
    int flag;
    int playerModel;
    int myTurnedX;
    int resultY;
    int turned_z_var;
    int unused;
    s16 corner[2];
    s16 theCornerAngle;

    if (worldRadarMode < 2) {
        worldRadarBlockSize = worldRadarMode == 1 && !GetWorldMapKind() ? worldScreenScale * 24 : worldScreenScale * 8;
        oneMapLeft = worldScreenScale * 316 - worldRadarBlockSize * 11;
        theMapTop = worldScreenScale * 220 - worldRadarBlockSize * 8;
        bufferIndex = GetWorldBufferIndex();
        playerModel = GetPlayerEntityModel();
        for (i = 0; i < 6; i++) {
            if (i ? radarMarkerModels[i] != playerModel && SelectEntityByModel(radarMarkerModels[i]) : (SelectPlayerEntity(), 1)) {
                GetActiveEntityPosition((int)place);
                screenPlace[0] = oneMapLeft + (worldRadarBlockSize * place[0] >> 15) - worldScreenScale * 4 + worldScreenLeft;
                screenPlace[1] = theMapTop + (worldRadarBlockSize * placeZ >> 15) - worldScreenScale * 4 + worldScreenTop;
                pictureRowRoom[1] = (((u32)(GetGameTimerTicks() + i * 4) >> (i != 0) & 0x10) << (worldRadarBlockSize > worldScreenScale * 8)) + 4;
                DrawRadarMarker((float)screenPlace[0], (float)screenPlace[1], (float)pictureRowRoom[1], radarMarkerColours[i], radarMarkers);
            }
        }
        if (GetWorldViewMode() == 2 || GetWorldViewMode() == 3) {
            GetPlayerEntityPosition((int)place);
            top[0] = oneMapLeft + (worldRadarBlockSize * place[0] >> 15) + worldScreenLeft;
            top[1] = theMapTop + (worldRadarBlockSize * placeZ >> 15) + worldScreenTop;
            corner[1] = 0;
            corner[0] = corner[1];
            theCornerAngle = viewAngle;
            PsxRotMatrix((EffectScratchVector *)corner, (PsxTurnMatrix *)matrix);
            turned_z_var = 0;
            resultY = turned_z_var;
            myTurnedX = resultY;
            PsxTransMatrix((PsxMatrixNode *)matrix, (EffectScratchWork *)&myTurnedX);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            i = worldRadarBlockSize == worldScreenScale * 8 ? worldScreenScale * -8 : worldScreenScale * -16;
            corner[0] = i >> 1;
            corner[1] = i;
            PsxRotTrans((EffectScratchVector *)corner, (EffectScratchWork *)&myTurnedX, &flag);
            leftEndHere[0] = top[0] + myTurnedX;
            leftEndHere[1] = top[1] + resultY;
            corner[0] = -corner[0];
            PsxRotTrans((EffectScratchVector *)corner, (EffectScratchWork *)&myTurnedX, &flag);
            rightEndUsed[0] = top[0] + myTurnedX;
            rightEndUsed[1] = top[1] + resultY;
            if (ReserveSpritePrimitives(1, radarViewCone) && IsWorldDrawingOn()) {
                firstVertexNow = radarViewCone->currentVertices;
                firstVertexNow->x = (float)top[0];
                firstVertexNow->y = (float)top[1];
                firstVertexNow->z = 0x3c23d70a;
                firstVertexNow->rhw = 0x3f800000;
                firstVertexNow->colour = -0x7f9fa000;
                firstVertexNow->specular = -0x1000000;
                secondVertexUsed = radarViewCone->currentVertices + 1;
                secondVertexUsed->x = (float)leftEndHere[0];
                secondVertexUsed->y = (float)leftEndHere[1];
                secondVertexUsed->z = 0x3c23d70a;
                secondVertexUsed->rhw = 0x3f800000;
                secondVertexUsed->colour = -0x7feff000;
                secondVertexUsed->specular = -0x1000000;
                thirdVertex = radarViewCone->currentVertices + 2;
                thirdVertex->x = (float)rightEndUsed[0];
                thirdVertex->y = (float)rightEndUsed[1];
                thirdVertex->z = 0x3c23d70a;
                thirdVertex->rhw = 0x3f800000;
                thirdVertex->colour = -0x7feff000;
                thirdVertex->specular = -0x1000000;
            }
        }
        if (worldRadarBlockSize == worldScreenScale * 8) {
            DrawSmallWorldMap((float)(oneMapLeft + worldScreenLeft), (float)(theMapTop + worldScreenTop), (float)(worldScreenScale * 72), (float)(worldScreenScale * 56));
        } else {
            DrawLargeWorldMap((float)(oneMapLeft + worldScreenLeft), (float)(theMapTop + worldScreenTop), (float)(worldRadarBlockSize * 9), (float)(worldRadarBlockSize * 7));
        }
    }
}

/* WHAT IT DOES: Chooses the small map, the large one or none.
 * HOW: Outside the airship the choice is also kept for later.
 * Entry: 0 small, 1 large, 2 none.
 * Exit: nothing. */
/* @implements 0x0075E4CF ff7 SetWorldRadarMode */
void SetWorldRadarMode(s16 mode)
{
    worldRadarMode = mode;
    if (GetPlayerEntityModel() != 3) {
        keptWorldRadarMode = worldRadarMode;
    }
}

/* WHAT IT DOES: Tells which map picture is shown.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 0 small, 1 large, 2 none. */
/* @implements 0x0075E4F3 ff7 GetWorldRadarMode */
s16 GetWorldRadarMode(void)
{
    return worldRadarMode;
}

/* WHAT IT DOES: Goes from the large map back to the choice the player made last.
 * HOW: Does nothing when the large map is not shown.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075E4FE ff7 RestoreWorldRadarMode */
void RestoreWorldRadarMode(void)
{
    if (worldRadarMode == 1) {
        worldRadarMode = keptWorldRadarMode;
    }
}

/* WHAT IT DOES: Draws the picture of the large map.
 * HOW: Takes 214 by 166 points of the picture of 256 by 256, from the point 1, 1 on, half
 *      transparent.
 * Entry: left edge, upper edge, width and height on the screen.
 * Exit: nothing. */
/* @implements 0x0075E516 ff7 DrawLargeWorldMap */
void DrawLargeWorldMap(float left, float top, float width, float height)
{
    ScreenVertex *theFourthVertex;
    ScreenVertex *thirdVertex;
    ScreenVertex *secondVertex;
    ScreenVertex *firstVertex;
    float theHeightV;
    float widthU;
    int depth;
    float topV;
    float leftUCur;

    if (ReserveSpritePrimitives(1, worldMapPicture) && IsWorldDrawingOn()) {
        depth = 0x3a83126f;
        leftUCur = 0.00390625f;
        topV = 0.00390625f;
        widthU = 0.8359375f;
        theHeightV = 0.6484375f;
        firstVertex = worldMapPicture->currentVertices;
        *(int *)&firstVertex->x = *(int *)&left;
        *(int *)&firstVertex->y = *(int *)&top;
        firstVertex->z = depth;
        firstVertex->rhw = 0x3f800000;
        firstVertex->colour = -0x7f000001;
        firstVertex->specular = -0x1000000;
        firstVertex->u = *(int *)&leftUCur;
        firstVertex->v = *(int *)&topV;
        secondVertex = worldMapPicture->currentVertices + 1;
        *(int *)&secondVertex->x = *(int *)&left;
        secondVertex->y = top + height;
        secondVertex->z = depth;
        secondVertex->rhw = 0x3f800000;
        secondVertex->colour = -0x7f000001;
        secondVertex->specular = -0x1000000;
        secondVertex->u = *(int *)&leftUCur;
        *(float *)&secondVertex->v = topV + theHeightV;
        thirdVertex = worldMapPicture->currentVertices + 2;
        thirdVertex->x = left + width;
        *(int *)&thirdVertex->y = *(int *)&top;
        thirdVertex->z = depth;
        thirdVertex->rhw = 0x3f800000;
        thirdVertex->colour = -0x7f000001;
        thirdVertex->specular = -0x1000000;
        *(float *)&thirdVertex->u = leftUCur + widthU;
        thirdVertex->v = *(int *)&topV;
        theFourthVertex = worldMapPicture->currentVertices + 3;
        theFourthVertex->x = left + width;
        theFourthVertex->y = top + height;
        theFourthVertex->z = depth;
        theFourthVertex->rhw = 0x3f800000;
        theFourthVertex->colour = -0x7f000001;
        theFourthVertex->specular = -0x1000000;
        *(float *)&theFourthVertex->u = leftUCur + widthU;
        *(float *)&theFourthVertex->v = topV + theHeightV;
    }
}

/* WHAT IT DOES: Draws the picture of the small map.
 * HOW: Takes 70 of 128 points across and 54 of 64 down, from the point 1, 1 on, half
 *      transparent.
 * Entry: left edge, upper edge, width and height on the screen.
 * Exit: nothing. */
/* @implements 0x0075E6E0 ff7 DrawSmallWorldMap */
void DrawSmallWorldMap(float left, float top, float width, float height)
{
    ScreenVertex *theFourthVertex;
    ScreenVertex *thirdVertex;
    ScreenVertex *secondVertex;
    ScreenVertex *firstVertex;
    float theHeightV;
    float widthU;
    int depth;
    float topV;
    float leftUCur;

    if (ReserveSpritePrimitives(1, radarPicture) && IsWorldDrawingOn()) {
        depth = 0x3a83126f;
        leftUCur = 0.0078125f;
        topV = 0.015625f;
        widthU = 0.546875f;
        theHeightV = 0.84375f;
        firstVertex = radarPicture->currentVertices;
        *(int *)&firstVertex->x = *(int *)&left;
        *(int *)&firstVertex->y = *(int *)&top;
        firstVertex->z = depth;
        firstVertex->rhw = 0x3f800000;
        firstVertex->colour = -0x7f000001;
        firstVertex->specular = -0x1000000;
        firstVertex->u = *(int *)&leftUCur;
        firstVertex->v = *(int *)&topV;
        secondVertex = radarPicture->currentVertices + 1;
        *(int *)&secondVertex->x = *(int *)&left;
        secondVertex->y = top + height;
        secondVertex->z = depth;
        secondVertex->rhw = 0x3f800000;
        secondVertex->colour = -0x7f000001;
        secondVertex->specular = -0x1000000;
        secondVertex->u = *(int *)&leftUCur;
        *(float *)&secondVertex->v = topV + theHeightV;
        thirdVertex = radarPicture->currentVertices + 2;
        thirdVertex->x = left + width;
        *(int *)&thirdVertex->y = *(int *)&top;
        thirdVertex->z = depth;
        thirdVertex->rhw = 0x3f800000;
        thirdVertex->colour = -0x7f000001;
        thirdVertex->specular = -0x1000000;
        *(float *)&thirdVertex->u = leftUCur + widthU;
        thirdVertex->v = *(int *)&topV;
        theFourthVertex = radarPicture->currentVertices + 3;
        theFourthVertex->x = left + width;
        theFourthVertex->y = top + height;
        theFourthVertex->z = depth;
        theFourthVertex->rhw = 0x3f800000;
        theFourthVertex->colour = -0x7f000001;
        theFourthVertex->specular = -0x1000000;
        *(float *)&theFourthVertex->u = leftUCur + widthU;
        *(float *)&theFourthVertex->v = topV + theHeightV;
    }
}

/* WHAT IT DOES: Draws one marker on the small or the large map.
 * HOW: It is 8 units wide and high. The picture has the steps of the blinking one below the
 *      other.
 * Entry: left edge, upper edge, the row in the picture in points, the colour and the drawing
 *        list.
 * Exit: nothing. */
/* @implements 0x0075E8AA ff7 DrawRadarMarker */
void DrawRadarMarker(float left, float top, float pictureRow, int colourArg, DrawingList *list)
{
    ScreenVertex *theFourthVertex;
    ScreenVertex *thirdVertex;
    ScreenVertex *secondVertex;
    ScreenVertex *firstVertex;
    float theHeightV;
    float widthU;
    int depth;
    float heightNow;
    float width;
    float leftUNow;

    if (ReserveSpritePrimitives(1, list) && IsWorldDrawingOn()) {
        depth = 0;
        width = (float)worldScreenScale * 8.0f;
        heightNow = (float)worldScreenScale * 8.0f;
        leftUNow = 0.03125f;
        pictureRow /= 64.0f;
        widthU = 0.0625f;
        theHeightV = 0.125f;
        firstVertex = list->currentVertices;
        *(int *)&firstVertex->x = *(int *)&left;
        *(int *)&firstVertex->y = *(int *)&top;
        firstVertex->z = depth;
        firstVertex->rhw = 0x3f800000;
        firstVertex->colour = colourArg;
        firstVertex->specular = -0x1000000;
        firstVertex->u = *(int *)&leftUNow;
        firstVertex->v = *(int *)&pictureRow;
        secondVertex = list->currentVertices + 1;
        *(int *)&secondVertex->x = *(int *)&left;
        secondVertex->y = top + heightNow;
        secondVertex->z = depth;
        secondVertex->rhw = 0x3f800000;
        secondVertex->colour = colourArg;
        secondVertex->specular = -0x1000000;
        secondVertex->u = *(int *)&leftUNow;
        *(float *)&secondVertex->v = pictureRow + theHeightV;
        thirdVertex = list->currentVertices + 2;
        thirdVertex->x = left + width;
        *(int *)&thirdVertex->y = *(int *)&top;
        thirdVertex->z = depth;
        thirdVertex->rhw = 0x3f800000;
        thirdVertex->colour = colourArg;
        thirdVertex->specular = -0x1000000;
        *(float *)&thirdVertex->u = leftUNow + widthU;
        thirdVertex->v = *(int *)&pictureRow;
        theFourthVertex = list->currentVertices + 3;
        theFourthVertex->x = left + width;
        theFourthVertex->y = top + heightNow;
        theFourthVertex->z = depth;
        theFourthVertex->rhw = 0x3f800000;
        theFourthVertex->colour = colourArg;
        theFourthVertex->specular = -0x1000000;
        *(float *)&theFourthVertex->u = leftUNow + widthU;
        *(float *)&theFourthVertex->v = pictureRow + theHeightV;
    }
}

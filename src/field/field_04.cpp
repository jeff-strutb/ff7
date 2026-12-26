#include "game.h"

/* WHAT IT DOES: Prepares the marks that show the exits of a field.
 * HOW: Only calls the routine that fills their rectangles.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064D140 ff7 InitExitMarkers */
void InitExitMarkers(void)
{
    SetExitMarkerQuads();
}

/* WHAT IT DOES: Fills the five rectangles that the marks over exits and ladders are drawn with.
 * HOW: All take the picture of the pointing hand's drawing list and palette 9. Each uses a
 *      strip of that picture an eighth of its width further on, from one eighth to five; the
 *      places on the screen are left 0 until a mark is drawn. The depth of the first is twice
 *      that of the others.
 * Entry: nothing.
 * Exit: nothing; the rectangles are set. */
/* @implements 0x0064D14A ff7 SetExitMarkerQuads */
void SetExitMarkerQuads(void)
{
    exitMarkerQuads[0].drawingList = (DrawingList *)pointerQuad;
    exitMarkerQuads[0].upperLeftX = 0.0f;
    exitMarkerQuads[0].upperLeftY = 0.0f;
    exitMarkerQuads[0].lowerLeftX = 0;
    exitMarkerQuads[0].lowerLeftY = 0.0f;
    exitMarkerQuads[0].upperRightX = 0.0f;
    exitMarkerQuads[0].upperRightY = 0;
    exitMarkerQuads[0].lowerRightX = 0;
    exitMarkerQuads[0].lowerRightY = 0;
    exitMarkerQuads[0].upperLeftU = 0x3e000000;
    exitMarkerQuads[0].upperLeftV = 0;
    exitMarkerQuads[0].lowerLeftU = 0x3e000000;
    exitMarkerQuads[0].lowerLeftV = 0x3f781062;
    exitMarkerQuads[0].upperRightU = 0x3e7be76d;
    exitMarkerQuads[0].upperRightV = 0;
    exitMarkerQuads[0].lowerRightU = 0x3e7be76d;
    exitMarkerQuads[0].lowerRightV = 0x3f781062;
    exitMarkerQuads[0].depth = 0x37a7c5ac;
    exitMarkerQuads[0].palette = 9;
    exitMarkerSecondList = pointerQuad;
    exitMarkerSecondUpperLeftX = 0;
    exitMarkerSecondUpperLeftY = 0;
    exitMarkerSecondLowerLeftX = 0;
    exitMarkerSecondLowerLeftY = 0;
    exitMarkerSecondUpperRightX = 0;
    exitMarkerSecondUpperRightY = 0;
    exitMarkerSecondLowerRightX = 0;
    exitMarkerSecondLowerRightY = 0;
    exitMarkerSecondUpperLeftU = 0x3e800000;
    exitMarkerSecondUpperLeftV = 0;
    exitMarkerSecondLowerLeftU = 0x3e800000;
    exitMarkerSecondLowerLeftV = 0x3f781062;
    exitMarkerSecondUpperRightU = 0x3ebdf3b6;
    exitMarkerSecondUpperRightV = 0;
    exitMarkerSecondLowerRightU = 0x3ebdf3b6;
    exitMarkerSecondLowerRightV = 0x3f781062;
    exitMarkerSecondDepth = 0x3727c5ac;
    exitMarkerSecondPalette = 9;
    exitMarkerThirdList = pointerQuad;
    exitMarkerThirdUpperLeftX = 0;
    exitMarkerThirdUpperLeftY = 0;
    exitMarkerThirdLowerLeftX = 0;
    exitMarkerThirdLowerLeftY = 0;
    exitMarkerThirdUpperRightX = 0;
    exitMarkerThirdUpperRightY = 0;
    exitMarkerThirdLowerRightX = 0;
    exitMarkerThirdLowerRightY = 0;
    exitMarkerThirdUpperLeftU = 0x3ec00000;
    exitMarkerThirdUpperLeftV = 0;
    exitMarkerThirdLowerLeftU = 0x3ec00000;
    exitMarkerThirdLowerLeftV = 0x3f781062;
    exitMarkerThirdUpperRightU = 0x3efdf3b6;
    exitMarkerThirdUpperRightV = 0;
    exitMarkerThirdLowerRightU = 0x3efdf3b6;
    exitMarkerThirdLowerRightV = 0x3f781062;
    exitMarkerThirdDepth = 0x3727c5ac;
    exitMarkerThirdPalette = 9;
    exitMarkerFourthList = pointerQuad;
    exitMarkerFourthUpperLeftX = 0;
    exitMarkerFourthUpperLeftY = 0;
    exitMarkerFourthLowerLeftX = 0;
    exitMarkerFourthLowerLeftY = 0;
    exitMarkerFourthUpperRightX = 0;
    exitMarkerFourthUpperRightY = 0;
    exitMarkerFourthLowerRightX = 0;
    exitMarkerFourthLowerRightY = 0;
    exitMarkerFourthUpperLeftU = 0x3f000000;
    exitMarkerFourthUpperLeftV = 0;
    exitMarkerFourthLowerLeftU = 0x3f000000;
    exitMarkerFourthLowerLeftV = 0x3f781062;
    exitMarkerFourthUpperRightU = 0x3f1ef9db;
    exitMarkerFourthUpperRightV = 0;
    exitMarkerFourthLowerRightU = 0x3f1ef9db;
    exitMarkerFourthLowerRightV = 0x3f781062;
    exitMarkerFourthDepth = 0x3727c5ac;
    exitMarkerFourthPalette = 9;
    exitMarkerFifthList = pointerQuad;
    exitMarkerFifthUpperLeftX = 0;
    exitMarkerFifthUpperLeftY = 0;
    exitMarkerFifthLowerLeftX = 0;
    exitMarkerFifthLowerLeftY = 0;
    exitMarkerFifthUpperRightX = 0;
    exitMarkerFifthUpperRightY = 0;
    exitMarkerFifthLowerRightX = 0;
    exitMarkerFifthLowerRightY = 0;
    exitMarkerFifthUpperLeftU = 0x3f200000;
    exitMarkerFifthUpperLeftV = 0;
    exitMarkerFifthLowerLeftU = 0x3f200000;
    exitMarkerFifthLowerLeftV = 0x3f781062;
    exitMarkerFifthUpperRightU = 0x3f3ef9db;
    exitMarkerFifthUpperRightV = 0;
    exitMarkerFifthLowerRightU = 0x3f3ef9db;
    exitMarkerFifthLowerRightV = 0x3f781062;
    exitMarkerFifthDepth = 0x3727c5ac;
    exitMarkerFifthPalette = 9;
}

/* WHAT IT DOES: Makes the small arrows over the exits and other places of the field while the
 *      pointing hand is shown.
 * HOW: Goes through the twelve exits, whose mark stands over the middle of their line, and
 *      through twelve more marks with a place of their own. Each place is brought to the screen
 *      and one of four pictures is chosen by a count of frames, so that the arrow moves; the
 *      first rectangle gets the same corners. Marks of kind 2 take palette 4 in place of 9.
 * Entry: matrix of the field's camera, first exit of the field.
 * Exit: nothing; the rectangles are added to the drawing list of the pointing hand. */
/* @implements 0x0064D50B ff7 BuildExitMarkers */
void BuildExitMarkers(PsxTurnMatrix *camera, FieldExitLine *exits)
{
    int theDepthCue;
    int step;
    s16 index;
    s16 place[2];
    s16 placeZ;
    int screenDepth;

    step = 0;
    if ((pointerSetting == 1 && !playerLocked) || pointerSetting == 2) {
        PsxPushMatrix();
        PsxSetRotMatrix(camera);
        PsxSetTransMatrix((PsxMatrixNode *)camera);
        PsxSetGeomOffset(fieldOriginX, fieldOriginY);
        for (index = 0; index < 12; index++) {
            if (*(u8 *)((char *)fieldTriggers + index + 536) == 1) {
                place[0] = (exits[index].firstX + exits[index].secondX) / 2;
                place[1] = (exits[index].firstY + exits[index].secondY) / 2;
                placeZ = (exits[index].firstZ + exits[index].secondZ) / 2;
                if (place[0] || place[1]) {
                    PsxRotTransPers((EffectScratchVector *)place, (EffectScratchVector *)place, &screenDepth, &theDepthCue);
                    step = exitMarkerFrame >> 2 & 3;
                    exitMarkerQuads[step].drawingList = (DrawingList *)pointerQuad;
                    exitMarkerQuads[0].drawingList = (DrawingList *)pointerQuad;
                    exitMarkerQuads[step].upperLeftX = (float)(place[0] * fieldPixelScale - fieldPixelScale * 7 + screenShiftX * fieldPixelScale + fieldHalfWidth);
                    exitMarkerQuads[0].upperLeftX = exitMarkerQuads[step].upperLeftX;
                    exitMarkerQuads[step].upperLeftY = (float)(place[1] * fieldPixelScale - fieldPixelScale * 8 + screenShiftY * fieldPixelScale + fieldHalfHeight) - (float)(fieldPixelScale * 4);
                    exitMarkerQuads[0].upperLeftY = exitMarkerQuads[step].upperLeftY;
                    exitMarkerQuads[step].lowerLeftX = *(int *)((char *)exitMarkerQuads + step * 76 + 4);
                    exitMarkerQuads[0].lowerLeftX = exitMarkerQuads[step].lowerLeftX;
                    exitMarkerQuads[step].lowerLeftY = exitMarkerQuads[step].upperLeftY + pointerSize;
                    exitMarkerQuads[0].lowerLeftY = exitMarkerQuads[step].lowerLeftY;
                    exitMarkerQuads[step].upperRightX = exitMarkerQuads[step].upperLeftX + pointerSize;
                    exitMarkerQuads[0].upperRightX = exitMarkerQuads[step].upperRightX;
                    exitMarkerQuads[step].upperRightY = *(int *)((char *)exitMarkerQuads + step * 76 + 8);
                    exitMarkerQuads[0].upperRightY = exitMarkerQuads[step].upperRightY;
                    exitMarkerQuads[step].lowerRightX = *(int *)((char *)exitMarkerQuads + step * 76 + 20);
                    exitMarkerQuads[0].lowerRightX = exitMarkerQuads[step].lowerRightX;
                    exitMarkerQuads[step].lowerRightY = *(int *)((char *)exitMarkerQuads + step * 76 + 16);
                    exitMarkerQuads[0].lowerRightY = exitMarkerQuads[step].lowerRightY;
                    exitMarkerQuads[0].palette = 9;
                    exitMarkerQuads[step].palette = 9;
                    AddFieldQuadFromRecord(&exitMarkerQuads[step]);
                    pointerQuadUsed = 1;
                }
            }
        }
        for (index = 0; index < 12; index++) {
            if (*(int *)((char *)fieldTriggers + index * 16 + 560)) {
                place[0] = *(s16 *)((char *)fieldTriggers + index * 16 + 548);
                place[1] = *(s16 *)((char *)fieldTriggers + index * 16 + 552);
                placeZ = *(s16 *)((char *)fieldTriggers + index * 16 + 556);
                PsxRotTransPers((EffectScratchVector *)place, (EffectScratchVector *)place, &screenDepth, &theDepthCue);
                step = exitMarkerFrame >> 2 & 3;
                exitMarkerQuads[step].drawingList = (DrawingList *)pointerQuad;
                exitMarkerQuads[0].drawingList = (DrawingList *)pointerQuad;
                exitMarkerQuads[step].upperLeftX = (float)(place[0] * fieldPixelScale - fieldPixelScale * 7 + screenShiftX * fieldPixelScale + fieldHalfWidth);
                exitMarkerQuads[0].upperLeftX = exitMarkerQuads[step].upperLeftX;
                exitMarkerQuads[step].upperLeftY = (float)(place[1] * fieldPixelScale - fieldPixelScale * 8 + screenShiftY * fieldPixelScale + fieldHalfHeight - fieldPixelScale * 4);
                exitMarkerQuads[0].upperLeftY = exitMarkerQuads[step].upperLeftY;
                exitMarkerQuads[step].lowerLeftX = *(int *)((char *)exitMarkerQuads + step * 76 + 4);
                exitMarkerQuads[0].lowerLeftX = exitMarkerQuads[step].lowerLeftX;
                exitMarkerQuads[step].lowerLeftY = exitMarkerQuads[step].upperLeftY + pointerSize;
                exitMarkerQuads[0].lowerLeftY = exitMarkerQuads[step].lowerLeftY;
                exitMarkerQuads[step].upperRightX = exitMarkerQuads[step].upperLeftX + pointerSize;
                exitMarkerQuads[0].upperRightX = exitMarkerQuads[step].upperRightX;
                exitMarkerQuads[step].upperRightY = *(int *)((char *)exitMarkerQuads + step * 76 + 8);
                exitMarkerQuads[0].upperRightY = exitMarkerQuads[step].upperRightY;
                exitMarkerQuads[step].lowerRightX = *(int *)((char *)exitMarkerQuads + step * 76 + 20);
                exitMarkerQuads[0].lowerRightX = exitMarkerQuads[step].lowerRightX;
                exitMarkerQuads[step].lowerRightY = *(int *)((char *)exitMarkerQuads + step * 76 + 16);
                exitMarkerQuads[0].lowerRightY = exitMarkerQuads[step].lowerRightY;
                exitMarkerQuads[step].palette = 9;
                if (*(int *)((char *)fieldTriggers + index * 16 + 560) == 2) {
                    exitMarkerQuads[0].palette = 4;
                    exitMarkerQuads[step].palette = 4;
                }
                AddFieldQuadFromRecord(&exitMarkerQuads[step]);
                pointerQuadUsed = 1;
            }
        }
        PsxPopMatrix();
        PsxSetGeomOffset(projectionCentreX, projectionCentreY);
        exitMarkerFrame++;
    }
}

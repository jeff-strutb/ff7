#include "game.h"

/* WHAT IT DOES: Draws the things that stand on the slope, from the list that was filled in this
 *      frame.
 * HOW: Goes over the list and copies model, way of colouring and value onto the scratch memory.
 *      A thing of kind 0 has a whole matrix, one of kind 1 only gives a new place, and one of
 *      kind 2 uses the matrix of the thing before it. At the end the triangles gathered are
 *      sent to the screen and the list is emptied.
 * Entry: the second value is not used.
 * Exit: returns the third value unchanged. */
/* @implements 0x0072B3E0 ff7 DrawSlopeThings */
int DrawSlopeThings(int drawList, int notUsed, int result)
{
    SlopeThingEntry *entry;
    int theLeft;
    SlopeThingWork *work;

    work = (SlopeThingWork *)GetScratchpad(0);
    PsxSetFarColour(255, 255, 255);
    work->drawList = drawList;
    theLeft = slopeThingCount;
    for (entry = (SlopeThingEntry *)slopeThings; theLeft--; entry++) {
        work->model = entry->model;
        work->drawMode = entry->drawMode;
        work->drawValue = entry->drawValue;
        if (!entry->matrixKind) {
            *(Block64 *)((char *)work + 0x550) = *(Block64 *)entry;
        } else if (entry->matrixKind == 1) {
            work->placeX = entry->placeX;
            work->placeY = entry->placeY;
            work->placeZ = entry->placeZ;
        }
        DrawSlopeThing(work);
    }
    ((Object *)snowboard->models)->FlushTmdLists();
    slopeThingCount = 0;
    return result;
}

/* WHAT IT DOES: Draws one thing of the slope.
 * HOW: Hands the matrix, the model, the way of colouring and its value from the scratch memory
 *      to DrawTmdPart.
 * Entry: the work area.
 * Exit: nothing. */
/* @implements 0x0072B4F2 ff7 DrawSlopeThing */
void DrawSlopeThing(SlopeThingWork *work)
{
    ((Object *)snowboard->models)->DrawTmdPart((int)work + 0x550, work->model, work->drawMode, work->drawValue);
}

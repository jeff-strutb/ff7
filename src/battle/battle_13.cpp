#include "game.h"

/* WHAT IT DOES: Divides each of the three parts of a colour by a number.
 * HOW: Handles red, green and blue one by one, so that nothing runs over into the next part.
 * Entry: the colour, the number.
 * Exit: the divided colour. */
/* @implements 0x005BF2B0 ff7 DivideColourChannels */
int DivideColourChannels(int colour, int divisor)
{
    int divided;

    divided = (colour & 0xff0000) / divisor & 0xff0000 | (colour & 0xff00) / divisor & 0xff00 | (u8)((colour & 0xff) / divisor);
    return divided;
}

/* WHAT IT DOES: Starts the trail of light that a weapon draws through the air.
 * HOW: Makes a task that hangs on a bone and adds a piece in every frame. The colour is divided
 *      by the number of frames a piece takes to fade.
 * Entry: the actor, the bone, the length of the weapon, the colour (its top byte is the first
 *        state of the task), the frames a piece takes to fade, the frames the trail runs.
 * Exit: nothing. */
/* @implements 0x005BF2F8 ff7 StartWeaponTrail */
void StartWeaponTrail(int actor, int bone, int length, u32 colour, int fadeFrames, int framesToRun)
{
    WeaponTrailTask *trail;

    trail = (WeaponTrailTask *)&drawTasks[StartDrawTask((int)LeaveWeaponTrailTask)];
    trail->state = colour >> 24;
    trail->actor = actor;
    trail->bone = bone;
    trail->tipDistance = -length;
    trail->lastPiece = 0;
    trail->colour = colour & 0xffffff | 0x3a000000;
    trail->fadeStep = DivideColourChannels(colour, fadeFrames);
    trail->framesToRun = framesToRun;
    trailPacket = (PsxShadedQuad *)psxPacketBuffer;
}

/* WHAT IT DOES: Task that adds a piece to the trail of a weapon in every frame.
 * HOW: The edge of a piece goes from the bone to a point one weapon's length away. From the
 *      third frame on a second piece is put in between, a quarter of the way from the last edge
 *      to the new one, to make the trail smoother. Each piece knows the next one. Does nothing
 *      while the battle is paused.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x005BF38F ff7 LeaveWeaponTrailTask */
void LeaveWeaponTrailTask(void)
{
    int thisBoneMatrix[8];
    SmokeEffectTask *curPiece;
    ScratchCorners *viewMatrix;
    TrailEdgeWork *thisEdge;
    int clipFlags;
    WeaponTrailTask *trail;
    ScratchCorners *tipPointHere;

    trail = (WeaponTrailTask *)&drawTasks[currentDrawTask];
    viewMatrix = GetScratchpad(0);
    tipPointHere = (ScratchCorners *)((int)viewMatrix + 30);
    thisEdge = (TrailEdgeWork *)((int)tipPointHere + 16);
    if (battlePaused) {
    } else {
        GetActorBoneMatrix(trail->actor, trail->bone, (PsxTurnMatrix *)thisBoneMatrix);
        MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)thisBoneMatrix, (PsxTurnMatrix *)viewMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
        thisEdge->rootX = viewMatrix->corner2Y;
        thisEdge->rootY = viewMatrix->corner2Pad;
        thisEdge->rootZ = viewMatrix->corner3Y;
        thisEdge->tipX = 0;
        thisEdge->tipY = 0;
        thisEdge->tipZ = trail->tipDistance;
        PsxRotTrans((EffectScratchVector *)((int)thisEdge + 8), (EffectScratchWork *)tipPointHere, &clipFlags);
        thisEdge->tipX = tipPointHere->corner0X;
        thisEdge->tipY = tipPointHere->corner0Z;
        thisEdge->tipZ = tipPointHere->corner1X;
        if (!trail->state && trail->frame >= 2) {
            curPiece = (SmokeEffectTask *)&drawTasks[StartDrawTask((int)DrawTrailPieceTask)];
            curPiece->x = (thisEdge->rootX - lastTrailEdges[trailNumber].rootX) / 4 + lastTrailEdges[trailNumber].rootX;
            curPiece->y = (thisEdge->rootY - lastTrailEdges[trailNumber].rootY) / 4 + lastTrailEdges[trailNumber].rootY;
            curPiece->z = (thisEdge->rootZ - lastTrailEdges[trailNumber].rootZ) / 4 + lastTrailEdges[trailNumber].rootZ;
            curPiece->stepX = (thisEdge->tipX - lastTrailEdges[trailNumber].tipX) / 4 + lastTrailEdges[trailNumber].tipX;
            curPiece->stepY = (thisEdge->tipY - lastTrailEdges[trailNumber].tipY) / 4 + lastTrailEdges[trailNumber].tipY;
            curPiece->stepZ = (thisEdge->tipZ - lastTrailEdges[trailNumber].tipZ) / 4 + lastTrailEdges[trailNumber].tipZ;
            curPiece->colour = trail->colour;
            curPiece->matrix = trail->fadeStep;
            curPiece->nextPiece = 0;
            if (trail->lastPiece) {
                trail->lastPiece->nextPiece = (int)curPiece;
            }
            trail->lastPiece = curPiece;
        }
        curPiece = (SmokeEffectTask *)&drawTasks[StartDrawTask((int)DrawTrailPieceTask)];
        *(Block8 *)((char *)curPiece + 4) = *(Block8 *)thisEdge;
        *(Block8 *)((char *)curPiece + 12) = *(Block8 *)((char *)thisEdge + 8);
        *(Block8 *)((char *)lastTrailEdges + trailNumber * 16) = *(Block8 *)thisEdge;
        *(Block8 *)((char *)lastTrailEdges + trailNumber * 16 + 8) = *(Block8 *)((char *)thisEdge + 8);
        curPiece->colour = trail->colour;
        curPiece->matrix = trail->fadeStep;
        curPiece->nextPiece = 0;
        if (trail->lastPiece) {
            trail->lastPiece->nextPiece = (int)curPiece;
        }
        trail->lastPiece = curPiece;
        trail->frame++;
        if (trail->frame >= trail->framesToRun) {
            trail->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws one piece of a weapon's trail and lets it fade.
 * HOW: Draws a face from its own edge to the edge of the next piece, with the colours of both.
 *      In each frame the colour gets darker and the edge gets shorter: its first point moves an
 *      eighth of the way to the second. The task ends when the colour is black.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x005BF766 ff7 DrawTrailPieceTask */
void DrawTrailPieceTask(void)
{
    SmokeEffectTask *next;
    int depth;
    int faded;
    EffectScratchWork *scratch;
    PsxShadedQuad *thisPacket;
    int flags;
    SmokeEffectTask *pieceHeld;
    int interpolation;

    pieceHeld = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    scratch = (EffectScratchWork *)GetScratchpad(0);
    next = (SmokeEffectTask *)pieceHeld->nextPiece;
    if (next) {
        thisPacket = trailPacket;
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        depth = PsxRotAverage4ToScreen((QuadCorners *)((int)pieceHeld + 4), (SmokeEffectTask *)((int)pieceHeld + 12), (TrailEdge *)((int)next + 4), (SmokeEffectTask *)((int)next + 12), (int *)((int)thisPacket + 8), (int *)((int)thisPacket + 16), (int *)((int)thisPacket + 24), (int *)((int)thisPacket + 32), (int)&interpolation, &flags);
        if (!(flags & 0x60000)) {
            thisPacket->tag = 0x8000000;
            thisPacket->colour1 = pieceHeld->colour;
            thisPacket->colour0 = thisPacket->colour1;
            thisPacket->colour3 = next->colour;
            thisPacket->colour2 = thisPacket->colour3;
            DrawPsxPrimitive((PsxPacket *)thisPacket);
        }
    }
    if (!battlePaused) {
        if (!(pieceHeld->colour & 0xffffff)) {
            pieceHeld->state = 0xffff;
        }
        faded = pieceHeld->colour & 0xffffff;
        faded -= pieceHeld->matrix;
        if (faded < 0) {
            faded = 0;
        }
        pieceHeld->colour = faded | 0x3a000000;
        pieceHeld->x += pieceHeld->stepX - pieceHeld->x >> 3;
        pieceHeld->y += pieceHeld->stepY - pieceHeld->y >> 3;
        pieceHeld->z += pieceHeld->stepZ - pieceHeld->z >> 3;
    }
}

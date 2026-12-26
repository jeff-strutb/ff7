#include "game.h"

/* WHAT IT DOES: Starts an effect of an enemy's attack in which glowing bands wind around each
 *      target. Which attack has it is not known.
 * HOW: Sets the packet buffer, the full brightness and the mark that ends the bands, and starts
 *      the parts of the effect.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the effect is started. */
/* @implements 0x005D4F00 ff7 StartSpiralBandEffect */
void StartSpiralBandEffect(int targets, int actor)
{
    spiralBandPacket = (PsxShadedQuad *)psxPacketBuffer;
    spiralBandBrightness = 16;
    spiralBandsDone = 0;
    StartSpiralBandTargets(targets, actor);
}

/* WHAT IT DOES: Starts the winding bands on every target, one after the other.
 * HOW: Waits 4 frames between two targets. Then it empties the list of 200 band pieces.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4F31 ff7 StartSpiralBandTargets */
void StartSpiralBandTargets(int targets, int actor)
{
    int piece;

    ForEachTarget(targets, actor, 4, (int)StartSpiralBandsOnTarget);
    for (piece = 0; piece < 200; piece++) {
        spiralBandPieces[piece].used = 0;
    }
}

/* WHAT IT DOES: Starts the winding bands on one target and plays their sound.
 * HOW: Keeps the place of the target's middle in the task.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4F7C ff7 StartSpiralBandsOnTarget */
void StartSpiralBandsOnTarget(int targetArg)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunSpiralBands)];
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
    PlayBattleSoundAtActor(163, targetArg, 64);
}

/* WHAT IT DOES: Runs the winding bands of one target.
 * HOW: Draws all pieces first. In every other one of the first 16 frames it starts a new band
 *      at the next height of a table; the bands in the middle are wider and grow faster. From
 *      frame 45 on the brightness goes down, at 50 the target is told that it was hit, and at
 *      60 all bands end.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and new band tasks are changed. */
/* @implements 0x005D4FE2 ff7 RunSpiralBands */
void RunSpiralBands(void)
{
    ShownEffectTask *newTask;
    s16 height;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    DrawSpiralBandPieces();
    if (battlePaused) {
    } else {
        if (task->frame >= 0 && (task->frame < 16 && !(task->frame % 2))) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)WindSpiralBand)];
            height = spiralBandLevels[task->frame >> 1] * 128;
            newTask->x = task->stepX;
            newTask->y = task->stepY + height + rand() % 100 + (-562);
            newTask->z = task->stepZ;
            newTask->stepC = (PsxSin(height * 2) * 600 >> 12) + 200;
            newTask->valueD = (PsxSin(height * 2) * 5 >> 12) + 5;
            newTask->valueC = rand() % 0x1000;
        }
        if (task->frame == 50) {
            ShowTargetHit(task->target);
        }
        if (task->frame > 44) {
            spiralBandBrightness--;
        }
        task->frame++;
        if (task->frame == 60) {
            spiralBandsDone = 1;
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws all band pieces that are in use.
 * HOW: Goes through the list of 200.
 * Entry: none.
 * Exit: nothing; the pieces are drawn and grow older. */
/* @implements 0x005D518C ff7 DrawSpiralBandPieces */
void DrawSpiralBandPieces(void)
{
    int piece;

    for (piece = 0; piece < 200; piece++) {
        if (spiralBandPieces[piece].used) {
            DrawSpiralBandPiece(&spiralBandPieces[piece]);
        }
    }
}

/* WHAT IT DOES: Draws one piece of a winding band and makes it older.
 * HOW: The piece is a quad between two points of the circle, 50 up and 50 down. Its two sides
 *      have colours that follow each other in a table of seven, times the brightness, so the
 *      colours run along the band. After eight frames or fewer the piece is free again.
 * Entry: the piece.
 * Exit: nothing; the piece is drawn and changed. */
/* @implements 0x005D51D6 ff7 DrawSpiralBandPiece */
void DrawSpiralBandPiece(SpiralBandPiece *piece)
{
    u8 colours[8];
    DrawingList *averageDepth;
    int spare;
    s16 lowerEnd[2];
    s16 lowerEndZ;
    s16 lowerStartNow[2];
    s16 oneLowerStartZ;
    s16 cornerB[2];
    s16 upperEndZWord;
    s16 upperStart[2];
    s16 ownUpperStartZ;
    PsxShadedQuad *quad;
    int flags;
    int packet_code_value;
    s16 halfHeightHeld;
    s16 otherHalf;
    int depthValue;

    packet_code_value = 0x3a000000;
    halfHeightHeld = 50;
    otherHalf = 50;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    upperStart[0] = piece->startX;
    upperStart[1] = piece->startY - halfHeightHeld;
    ownUpperStartZ = piece->startZ;
    cornerB[0] = piece->endX;
    cornerB[1] = piece->endY - otherHalf;
    upperEndZWord = piece->endZ;
    lowerStartNow[0] = piece->startX;
    lowerStartNow[1] = piece->startY + halfHeightHeld;
    oneLowerStartZ = piece->startZ;
    lowerEnd[0] = piece->endX;
    lowerEnd[1] = piece->endY + otherHalf;
    lowerEndZ = piece->endZ;
    quad = spiralBandPacket;
    averageDepth = PsxRotAverage4((QuadCorners *)upperStart, (SmokeEffectTask *)cornerB, (TrailEdge *)lowerStartNow, (SmokeEffectTask *)lowerEnd, (int)&depthValue, &flags);
    if ((int)averageDepth > 0) {
        colours[4] = spiralBandColours[piece->age % 7].red * spiralBandBrightness >> 1;
        colours[5] = spiralBandColours[piece->age % 7].green * spiralBandBrightness >> 1;
        colours[6] = spiralBandColours[piece->age % 7].blue * spiralBandBrightness >> 1;
        colours[0] = spiralBandColours[(piece->age + 1) % 7].red * spiralBandBrightness >> 1;
        colours[1] = spiralBandColours[(piece->age + 1) % 7].green * spiralBandBrightness >> 1;
        colours[2] = spiralBandColours[(piece->age + 1) % 7].blue * spiralBandBrightness >> 1;
        quad->tag = 0x8000000;
        quad->colour2 = packet_code_value | colours[4] | colours[5] * 256 | colours[6] << 16;
        quad->colour0 = quad->colour2;
        quad->colour3 = packet_code_value | colours[0] | colours[1] * 256 | colours[2] << 16;
        quad->colour1 = quad->colour3;
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    if (battlePaused) {
    } else {
        piece->age += 2;
        if (piece->age >= 16) {
            piece->used = 0;
        }
    }
}

/* WHAT IT DOES: Lets one band grow around its target.
 * HOW: Adds two pieces in each frame. Each one turns by a sixteenth of the circle and makes the
 *      circle a little wider. When no piece is free the band has a gap. The task ends when the
 *      effect says so.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and the pieces are changed. */
/* @implements 0x005D549D ff7 WindSpiralBand */
void WindSpiralBand(void)
{
    s16 myOldX;
    s16 thisStartZ;
    s16 newX;
    s16 ownNewZ;
    s16 index;
    ShownEffectTask *task;
    SpiralBandPiece *piece;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 2; index++) {
            myOldX = PsxCos(task->valueC) * task->stepC >> 12;
            thisStartZ = PsxSin(task->valueC) * task->stepC >> 12;
            task->valueC += 256;
            task->stepC += task->valueD;
            newX = PsxCos(task->valueC) * task->stepC >> 12;
            ownNewZ = PsxSin(task->valueC) * task->stepC >> 12;
            piece = NewSpiralBandPiece();
            if (piece) {
                piece->startX = newX + task->x;
                piece->startY = task->y;
                piece->startZ = ownNewZ + task->z;
                piece->endX = myOldX + task->x;
                piece->endY = task->y;
                piece->endZ = thisStartZ + task->z;
                piece->age = 1 - index;
            }
        }
        if (spiralBandsDone) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Gives a free piece for a winding band.
 * HOW: Takes the first of the 200 that is not in use and marks it.
 * Entry: none.
 * Exit: the piece, or 0 when all are in use. */
/* @implements 0x005D563A ff7 NewSpiralBandPiece */
SpiralBandPiece *NewSpiralBandPiece(void)
{
    int piece;

    for (piece = 0; piece < 200; piece++) {
        if (!spiralBandPieces[piece].used) {
            spiralBandPieces[piece].used = 1;
            return &spiralBandPieces[piece];
        }
    }
    return 0;
}

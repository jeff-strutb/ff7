#include "game.h"

/* WHAT IT DOES: Starts the effect of the spell that takes the party out of a battle.
 * HOW: Sets the growth of the wave to 0 and goes on with the setup.
 * Entry: the mask of the targets and the actor that casts it, neither of which is used.
 * Exit: nothing; the effect is started. */
/* @implements 0x005D5690 ff7 StartEscapeEffect */
void StartEscapeEffect(int targetMask, int attacker)
{
    escapeWaveGrowth = 0;
    SetupEscapeEffect(targetMask, attacker);
}

/* WHAT IT DOES: Prepares the tiles and the pictures of the escape effect and starts its tasks
 *      and its sound.
 * HOW: Fills the grid and the tiles, takes copies of the screen, starts the task that breaks
 *      the picture and the one that hides the battle behind it, and plays sound 93 from the
 *      middle.
 * Entry: the mask of the targets and the actor, neither of which is read.
 * Exit: nothing; two effect tasks are started. */
/* @implements 0x005D56AF ff7 SetupEscapeEffect */
void SetupEscapeEffect(int targetMask, int attacker)
{
    int unused[2];

    SetupEscapeTiles();
    TakeEscapeScreenCopies();
    StartEffectTask((int)EscapeTilesTask);
    StartEffectTask((int)HideBattleForEscapeTask);
    PlayEffectSound(32, 64, 93);
}

/* WHAT IT DOES: Orders two copies of the battle picture, its left and its right half, as
 *      textures for the tiles.
 * HOW: Each half is 160 by 168 battle pixels. In high resolution two screen pixels make one
 *      texture pixel. Where the halves begin depends on the screen mode. The keep kind is set
 *      to 1 and at once to 4.
 * Entry: nothing.
 * Exit: nothing; the numbers of the two textures are noted. */
/* @implements 0x005D56EB ff7 TakeEscapeScreenCopies */
void TakeEscapeScreenCopies(void)
{
    PictureCopyRequest *theCopy;
    s16 leftCorner[2];
    s16 leftSize[2];
    s16 rightPlace[2];
    s16 rightSize[2];
    int curPixelStep;

    leftCorner[0] = 0;
    leftCorner[1] = 0;
    leftSize[0] = 160;
    leftSize[1] = 168;
    rightPlace[0] = 320;
    rightPlace[1] = 0;
    rightSize[0] = 160;
    rightSize[1] = 168;
    curPixelStep = 2;
    switch (battleResolutionMode) {
    case 0:
        rightPlace[0] = 160;
        curPixelStep = 1;
        break;
    case 1:
        leftCorner[0] = battleViewX;
        leftCorner[1] = battleViewY;
        rightPlace[0] = *(int *)&battleViewX + 160;
        rightPlace[1] = battleViewY;
        curPixelStep = 1;
        break;
    default:
        leftCorner[0] = 0;
        leftCorner[1] = 0;
        leftSize[0] = 160;
        leftSize[1] = 168;
        rightPlace[0] = 320;
        rightPlace[1] = 0;
        rightSize[0] = 160;
        rightSize[1] = 168;
        curPixelStep = 2;
    }
    if (battleResources) {
        theCopy = TakeEffectTexture();
        if (theCopy) {
            theCopy->source = 0;
            theCopy->colourKeyOn = 1;
            theCopy->textureKind = 12;
            theCopy->blendKind = 1;
            theCopy->blendKind = 4;
            theCopy->left = leftCorner[0];
            theCopy->top = leftCorner[1];
            theCopy->width = leftSize[0];
            theCopy->height = leftSize[1];
            theCopy->stepX = curPixelStep;
            theCopy->stepY = curPixelStep;
            escapeLeftTexture = theCopy->slot;
        }
        theCopy = TakeEffectTexture();
        if (theCopy) {
            theCopy->source = 0;
            theCopy->colourKeyOn = 1;
            theCopy->textureKind = 12;
            theCopy->blendKind = 1;
            theCopy->blendKind = 4;
            theCopy->left = rightPlace[0];
            theCopy->top = rightPlace[1];
            theCopy->width = rightSize[0];
            theCopy->height = rightSize[1];
            theCopy->stepX = curPixelStep;
            theCopy->stepY = curPixelStep;
            escapeRightTexture = theCopy->slot;
        }
    }
}

/* WHAT IT DOES: Prepares the grid and the 840 tiles of the escape effect.
 * HOW: The grid has 41 by 22 points, 8 battle pixels apart, and each point keeps its distance
 *      from the middle. Each tile gets two drawing packets with its piece of one of the two
 *      screen copies, pointers to its four corners in the grid, a random speed away from the
 *      middle and random turning speeds. The two columns at the seam between the copies read
 *      one texture pixel less.
 * Entry: nothing.
 * Exit: nothing; the grids and the tiles are filled. */
/* @implements 0x005D5920 ff7 SetupEscapeTiles */
void SetupEscapeTiles(void)
{
    int ownUnused;
    int tile;
    int column;
    int row;
    int fromMiddleYHeld;
    int oneFromMiddleX;

    for (row = 0; row < 22; row++) {
        for (column = 0; column < 41; column++) {
            oneFromMiddleX = column * 8 + (-160);
            fromMiddleYHeld = row * 8 + (-120);
            *(int *)((char *)escapeGrid + row * 492 + column * 12 + 4) = PsxSquareRoot0(oneFromMiddleX * oneFromMiddleX + fromMiddleYHeld * fromMiddleYHeld);
            *(int *)((char *)escapeScreenGrid + row * 492 + column * 12 + 4) = *(int *)((char *)escapeGrid + row * 492 + column * 12 + 4);
        }
    }
    tile = 0;
    for (row = 0; row < 21; row++) {
        for (column = 0; column < 40; column++) {
            escapeTiles[tile].turnZ = 0;
            escapeTiles[tile].turnY = 0;
            escapeTiles[tile].turnX = 0;
            escapeTiles[tile].spinX = (rand() & 0x3ff) - 512;
            escapeTiles[tile].spinY = (rand() & 0x3ff) - 512;
            escapeTiles[tile].spinZ = (rand() & 0x3ff) - 512;
            escapeTiles[tile].flownZ = 0;
            escapeTiles[tile].flownY = 0;
            escapeTiles[tile].flownX = 0;
            escapeTiles[tile].speedX = (rand() & 3) + column * 2 + (-42);
            escapeTiles[tile].speedY = (rand() & 3) + row * 2 + (-32);
            escapeTiles[tile].speedZ = (rand() & 0x7f) - 128;
            escapeTiles[tile].tag = escapeTiles[tile].tag & 0xffffff | 0x9000000;
            escapeTiles[tile].code = 44;
            escapeTiles[tile].red = 128;
            escapeTiles[tile].green = 128;
            escapeTiles[tile].blue = 128;
            escapeTiles[tile].secondTag = escapeTiles[tile].secondTag & 0xffffff | 0x9000000;
            escapeTiles[tile].secondCode = 44;
            escapeTiles[tile].secondRed = 128;
            escapeTiles[tile].secondGreen = 128;
            escapeTiles[tile].secondBlue = 128;
            if (column < 20) {
                escapeTiles[tile].secondU2 = column * 8 & 0xff;
                escapeTiles[tile].u2 = escapeTiles[tile].secondU2;
                escapeTiles[tile].secondU0 = escapeTiles[tile].u2;
                escapeTiles[tile].u0 = escapeTiles[tile].secondU0;
                escapeTiles[tile].secondU3 = column * 8 + 8 & 0xff;
                escapeTiles[tile].u3 = escapeTiles[tile].secondU3;
                escapeTiles[tile].secondU1 = escapeTiles[tile].u3;
                escapeTiles[tile].u1 = escapeTiles[tile].secondU1;
                if (column == 19) {
                    escapeTiles[tile].secondU3 = column * 8 + 7 & 0xff;
                    escapeTiles[tile].u3 = escapeTiles[tile].secondU3;
                    escapeTiles[tile].secondU1 = escapeTiles[tile].u3;
                    escapeTiles[tile].u1 = escapeTiles[tile].secondU1;
                }
            } else {
                escapeTiles[tile].secondU2 = column * 8 + (-160) & 0xff;
                escapeTiles[tile].u2 = escapeTiles[tile].secondU2;
                escapeTiles[tile].secondU0 = escapeTiles[tile].u2;
                escapeTiles[tile].u0 = escapeTiles[tile].secondU0;
                escapeTiles[tile].secondU3 = column * 8 + (-152) & 0xff;
                escapeTiles[tile].u3 = escapeTiles[tile].secondU3;
                escapeTiles[tile].secondU1 = escapeTiles[tile].u3;
                escapeTiles[tile].u1 = escapeTiles[tile].secondU1;
                if (column == 20) {
                    escapeTiles[tile].secondU2 = column * 8 + (-159) & 0xff;
                    escapeTiles[tile].u2 = escapeTiles[tile].secondU2;
                    escapeTiles[tile].secondU0 = escapeTiles[tile].u2;
                    escapeTiles[tile].u0 = escapeTiles[tile].secondU0;
                }
            }
            escapeTiles[tile].secondV1 = row * 8;
            escapeTiles[tile].v1 = escapeTiles[tile].secondV1;
            escapeTiles[tile].secondV0 = escapeTiles[tile].v1;
            escapeTiles[tile].v0 = escapeTiles[tile].secondV0;
            escapeTiles[tile].secondV3 = row * 8 + 8;
            escapeTiles[tile].v3 = escapeTiles[tile].secondV3;
            escapeTiles[tile].secondV2 = escapeTiles[tile].v3;
            escapeTiles[tile].v2 = escapeTiles[tile].secondV2;
            escapeTiles[tile].gridPoint0 = (int)&escapeScreenGrid[0].pointX + row * 492 + column * 12;
            escapeTiles[tile].gridPoint1 = (int)&escapeScreenGrid[0].pointX + row * 492 + (column + 1) * 12;
            escapeTiles[tile].gridPoint2 = (int)&escapeScreenGrid[0].pointX + (row + 1) * 492 + column * 12;
            escapeTiles[tile].gridPoint3 = (int)&escapeScreenGrid[0].pointX + (row + 1) * 492 + (column + 1) * 12;
            tile++;
        }
    }
}

/* A point on the screen, copied whole. */
struct EscapeScreenPoint {
    s16 x;
    s16 y;
};

/* WHAT IT DOES: Breaks the picture of the battle into tiles that fly apart.
 * HOW: The screen is a grid of 40 by 21 tiles. For 30 frames the corners of the grid move in a
 *      wave that spreads from the middle and grows. Then, for 30 more frames, each tile becomes
 *      an object of its own that turns, falls and slows down. Its corners are taken from the
 *      last state of the grid, seen from the middle of the tile. After 65 frames in all the
 *      task ends and the two textures are released.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the grid, the tiles and the task are changed. */
/* @implements 0x005D5F9A ff7 EscapeTilesTask */
void EscapeTilesTask(void)
{
    int tile;
    int stretch;
    int curUnused;
    PsxTurnMatrix *matrix;
    int curColumn;
    int thisRow;
    int offsetY;
    ScratchCorners *oneCorners;
    int fromMiddleX;
    int viewDistance;
    int flagWordKept;
    int across;
    EffectTask *task;
    int time;
    int depthCue;

    task = &effectTasks[currentEffectTask];
    oneCorners = GetScratchpad(0);
    matrix = (PsxTurnMatrix *)((int)oneCorners + 40);
    time = task->frame;
    if (time < 30) {
        escapeWaveGrowth += 24;
        for (thisRow = 0; thisRow < 22; thisRow++) {
            for (curColumn = 0; curColumn < 41; curColumn++) {
                fromMiddleX = curColumn * 8 + (-160);
                offsetY = thisRow * 8 + (-120);
                stretch = escapeWaveGrowth + (PsxSin(*(int *)((char *)escapeGrid + thisRow * 492 + curColumn * 12 + 4) * 100 - time * 500) * escapeWaveGrowth >> 12) + 0x1000;
                *(s16 *)((char *)escapeGrid + thisRow * 492 + curColumn * 12) = (fromMiddleX * stretch >> 12) + 160;
                *(s16 *)((char *)escapeGrid + thisRow * 492 + curColumn * 12 + 2) = (offsetY * stretch >> 12) + 120;
                *(s16 *)((char *)escapeScreenGrid + thisRow * 492 + curColumn * 12) = *(s16 *)((char *)escapeGrid + thisRow * 492 + curColumn * 12) * battlePixelScale + *(int *)&battleViewX;
                *(s16 *)((char *)escapeScreenGrid + thisRow * 492 + curColumn * 12 + 2) = *(s16 *)((char *)escapeGrid + thisRow * 492 + curColumn * 12 + 2) * battlePixelScale + *(int *)&battleViewY;
            }
        }
        across = 0;
        for (thisRow = 0; thisRow < 840; thisRow++) {
            *(EscapeScreenPoint *)((char *)escapeTiles + thisRow * 128 + escapePacketSet * 40 + 8) = *(EscapeScreenPoint *)escapeTiles[thisRow].gridPoint0;
            *(EscapeScreenPoint *)((char *)escapeTiles + thisRow * 128 + escapePacketSet * 40 + 16) = *(EscapeScreenPoint *)escapeTiles[thisRow].gridPoint1;
            *(EscapeScreenPoint *)((char *)escapeTiles + thisRow * 128 + escapePacketSet * 40 + 24) = *(EscapeScreenPoint *)escapeTiles[thisRow].gridPoint2;
            *(EscapeScreenPoint *)((char *)escapeTiles + thisRow * 128 + escapePacketSet * 40 + 32) = *(EscapeScreenPoint *)escapeTiles[thisRow].gridPoint3;
            SetPrimitiveDepth(0.0f, 1.0f);
            if (across < 20) {
                SetPrimitiveSprite(11, 4, (int)GetEffectTexture(escapeLeftTexture));
            } else {
                SetPrimitiveSprite(11, 4, (int)GetEffectTexture(escapeRightTexture));
            }
            DrawPsxPrimitive((PsxPacket *)((int)&escapeTiles[0].tag + thisRow * 128 + escapePacketSet * 40));
            across++;
            if (across >= 40) {
                across = 0;
            }
        }
    } else {
        time -= 30;
        if (time < 30) {
            if (!time) {
                tile = 0;
                for (thisRow = 0; thisRow < 21; thisRow++) {
                    for (curColumn = 0; curColumn < 40; curColumn++) {
                        escapeTiles[tile].gridPoint0 = (int)&escapeGrid[0].pointX + thisRow * 492 + curColumn * 12;
                        escapeTiles[tile].gridPoint1 = (int)&escapeGrid[0].pointX + thisRow * 492 + (curColumn + 1) * 12;
                        escapeTiles[tile].gridPoint2 = (int)&escapeGrid[0].pointX + (thisRow + 1) * 492 + curColumn * 12;
                        escapeTiles[tile].gridPoint3 = (int)&escapeGrid[0].pointX + (thisRow + 1) * 492 + (curColumn + 1) * 12;
                        tile++;
                    }
                }
            }
            across = 0;
            viewDistance = PsxReadGeomScreen() * 4;
            for (thisRow = 0; thisRow < 840; thisRow++) {
                oneCorners->corner0X = *(s16 *)escapeTiles[thisRow].gridPoint0 - 160;
                oneCorners->corner0Y = *(s16 *)((char *)escapeTiles[thisRow].gridPoint0 + 2) - 120;
                oneCorners->corner0Z = 0;
                oneCorners->corner1X = *(s16 *)escapeTiles[thisRow].gridPoint1 - 160;
                oneCorners->corner1Y = *(s16 *)((char *)escapeTiles[thisRow].gridPoint1 + 2) - 120;
                oneCorners->corner1Z = 0;
                oneCorners->corner2X = *(s16 *)escapeTiles[thisRow].gridPoint2 - 160;
                oneCorners->corner2Y = *(s16 *)((char *)escapeTiles[thisRow].gridPoint2 + 2) - 120;
                oneCorners->corner2Z = 0;
                oneCorners->corner3X = *(s16 *)escapeTiles[thisRow].gridPoint3 - 160;
                oneCorners->corner3Y = *(s16 *)((char *)escapeTiles[thisRow].gridPoint3 + 2) - 120;
                oneCorners->corner3Z = 0;
                oneCorners->centerX = oneCorners->corner0X + oneCorners->corner1X + oneCorners->corner2X + oneCorners->corner3X >> 2;
                oneCorners->centerY = oneCorners->corner0Y + oneCorners->corner1Y + oneCorners->corner2Y + oneCorners->corner3Y >> 2;
                oneCorners->corner0X -= oneCorners->centerX;
                oneCorners->corner0Y -= oneCorners->centerY;
                oneCorners->corner1X -= oneCorners->centerX;
                oneCorners->corner1Y -= oneCorners->centerY;
                oneCorners->corner2X -= oneCorners->centerX;
                oneCorners->corner2Y -= oneCorners->centerY;
                oneCorners->corner3X -= oneCorners->centerX;
                oneCorners->corner3Y -= oneCorners->centerY;
                escapeTiles[thisRow].flownX += escapeTiles[thisRow].speedX;
                escapeTiles[thisRow].flownY += escapeTiles[thisRow].speedY;
                escapeTiles[thisRow].flownZ += escapeTiles[thisRow].speedZ;
                escapeTiles[thisRow].speedZ -= escapeTiles[thisRow].speedZ >> 4;
                escapeTiles[thisRow].speedY += 4;
                PsxRotMatrixYXZ((EffectScratchVector *)(thisRow * 128 + (int)&escapeTiles[0].turnX), (PsxMatrix *)matrix);
                PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)escapeTileScale);
                matrix->transX = oneCorners->centerX * 4 + escapeTiles[thisRow].flownX;
                matrix->transY = oneCorners->centerY * 4 + escapeTiles[thisRow].flownY;
                matrix->transZ = viewDistance + escapeTiles[thisRow].flownZ;
                PsxSetRotMatrix(matrix);
                PsxSetTransMatrix((PsxMatrixNode *)matrix);
                UpdateGteMatrices();
                PsxRotAverage4ToScreenAgain((QuadCorners *)oneCorners, (SmokeEffectTask *)((int)oneCorners + 8), (TrailEdge *)((int)oneCorners + 16), (SmokeEffectTask *)((int)oneCorners + 24), (int *)((int)&escapeTiles[0].corner0 + thisRow * 128 + escapePacketSet * 40), (int *)((int)&escapeTiles[0].corner1 + thisRow * 128 + escapePacketSet * 40), (int *)((int)&escapeTiles[0].corner2 + thisRow * 128 + escapePacketSet * 40), (int *)((int)&escapeTiles[0].corner3 + thisRow * 128 + escapePacketSet * 40), (int)&depthCue, &flagWordKept);
                escapeTiles[thisRow].turnX += escapeTiles[thisRow].spinX;
                escapeTiles[thisRow].turnY += escapeTiles[thisRow].spinY;
                escapeTiles[thisRow].turnZ += escapeTiles[thisRow].spinZ;
                if (across < 20) {
                    SetPrimitiveSprite(11, 4, (int)GetEffectTexture(escapeLeftTexture));
                } else {
                    SetPrimitiveSprite(11, 4, (int)GetEffectTexture(escapeRightTexture));
                }
                DrawPsxPrimitive((PsxPacket *)((int)&escapeTiles[0].tag + thisRow * 128 + escapePacketSet * 40));
                across++;
                if (across >= 40) {
                    across = 0;
                }
            }
        } else {
            time -= 30;
            if (time < 5) {
                task->frame++;
                return;
            }
            task->state = 0xffff;
            if (escapeLeftTexture >= 0) {
                ReleaseEffectTexture(escapeLeftTexture);
                escapeLeftTexture = -1;
            }
            if (escapeRightTexture >= 0) {
                ReleaseEffectTexture(escapeRightTexture);
                escapeRightTexture = -1;
            }
            return;
        }
    }
    task->frame++;
}

/* WHAT IT DOES: Task that hides the stage and all actors once the copies of the screen are
 *      taken.
 * HOW: Waits one frame, then sets the flags against all three parts of the stage. It halts and
 *      hides all ten actors and takes away their display flag 0x80. Then it ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the stage and the actors are hidden. */
/* @implements 0x005D690C ff7 HideBattleForEscapeTask */
void HideBattleForEscapeTask(void)
{
    int i;
    EffectTask *hideTask;

    hideTask = &effectTasks[currentEffectTask];
    if (hideTask->frame == 1) {
        stageHideFlags |= 7;
        for (i = 0; i < 10; i++) {
            battleActorStates[i].displayFlags |= 2;
            battleActorStates[i].displayFlags &= 0x7f;
            battleActorStates[i].displayFlags |= 4;
        }
        hideTask->state = 0xffff;
    }
    hideTask->frame++;
}

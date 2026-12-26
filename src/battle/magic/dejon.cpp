#include "game.h"

/* WHAT IT DOES: Loads the sprites and the model for the spell Remove.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two sprites for the hole, one model and the picture of the sparks from the folder
 *      MAGIC/DEJON with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005AC310 ff7 LoadRemoveEffect */
void LoadRemoveEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !removeSet) {
        myDrawingCount = 4;
        drawings = removeFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/DEJON", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&removeSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Remove.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005AC3A0 ff7 StartRemoveEffect */
void StartRemoveEffect(int targets, int user)
{
    LoadRemoveEffect();
    StartRemoveOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the hole of Remove at the middle of the targets and gets its moving
 *      colours ready.
 * HOW: Reads the palette of the hole's second sprite: colour 1 stays, the 14 colours after it
 *      move. Makes 14 rows of 16 colours in which they stand one place further each time, so
 *      that the hole seems to turn when one row after the other is used.
 * Entry: the mask of the targets and the actor that casts the spell, which is not used.
 * Exit: nothing; targets, middle and palette rows are kept and the main task is started. */
/* @implements 0x005AC3BA ff7 StartRemoveOnTargets */
void StartRemoveOnTargets(int targets, int user)
{
    PaletteColourPair *colours;
    DrawingList *sprite;
    int row;
    int theI;
    int movingColour;
    int oneFixedColour;

    removeTargets = targets;
    GetTargetsCentre(targets, (PointWork *)&removeCentreX);
    sprite = GetSpriteOfSet(1, removeSet);
    colours = sprite->renderSet->texture->textureData->palette;
    oneFixedColour = colours->nextColour;
    colours++;
    for (theI = 0; theI < 14; theI++) {
        movingColour = colours->colour;
        *(int *)&colours += 4;
        removePaletteRows[theI].clearColour = 0;
        removePaletteRows[theI].fixedColour = oneFixedColour;
        for (row = 0; row < 14; row++) {
            *(int *)((char *)removePaletteRows + row * 64 + ((row + theI) % 14) * 4 + 8) = movingColour;
        }
    }
    StartEffectTask((int)RunRemove);
    PlayEffectSound(32, 64, 79);
}

/* WHAT IT DOES: Opens a hole in the ground that swallows the targets of Remove.
 * HOW: On frame 0 it starts the hole. For 30 frames it starts three sparks a frame at random
 *      places within 5000, at any height up to 5000, that reach the hole in 27 frames. On frame
 *      2 the model over the hole starts. On frame 20 each target that is really hit starts to
 *      be pulled in, in 30 frames. On frame 30 the task ends. It halts while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AC4B7 ff7 RunRemove */
void RunRemove(void)
{
    MovingEffectTask *spark;
    int i;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRemoveHole)];
            *(Block8 *)((char *)spark + 4) = *(Block8 *)&removeCentreX;
        }
        if (effect->frame >= 0 && effect->frame < 30) {
            for (i = 0; i < 3; i++) {
                spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRemoveSpark)];
                spark->x = removeCentreX + rand() % 0x2710 + (-0x1388);
                spark->y = -rand() % 0x1388;
                spark->z = removeCentreZ + rand() % 0x2710 + (-0x1388);
                spark->stepX = (removeCentreX - spark->x) / 27;
                spark->stepY = -spark->y / 27;
                spark->stepZ = (removeCentreZ - spark->z) / 27;
                spark->valueC = rand() % 0xd00 + 0x500;
            }
        }
        if (effect->frame == 2) {
            spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRemoveVortex)];
            *(Block8 *)((char *)spark + 4) = *(Block8 *)&removeCentreX;
            spark->y = 0;
        }
        if (effect->frame == 20) {
            for (i = 0; i < 10; i++) {
                if (removeTargets & 1 << i && hitTargetMask & 1 << i) {
                    spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)PullActorIntoHole)];
                    *(Block8 *)((char *)spark + 4) = *(Block8 *)((char *)battleActorStates + i * 6892 + 358);
                    spark->valueC = battleActorStates[i].scale;
                    spark->stepC = i;
                    spark->stepX = (removeCentreX - spark->x) / 30;
                    spark->stepY = (removeCentreY - spark->y) / 30;
                    spark->stepZ = (removeCentreZ - spark->z) / 30;
                }
            }
        }
        if (effect->frame == 30) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the hole of Remove, which lies flat on the ground.
 * HOW: Two sprites on one matrix that lays them down. The hole grows to more than twice its
 *      size in 20 frames, stays for 40 and closes in 10. The palette row for the next frame is
 *      written into the second sprite's texture; after 14 rows it starts again.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AC7CE ff7 DrawRemoveHole */
void DrawRemoveHole(void)
{
    int viewMatrix[8];
    EffectTask *effect;
    int age;
    int size;

    effect = &effectTasks[currentEffectTask];
    removeHoleAnimation = GetSecondOfSet(0, removeSet);
    removeHoleTexture = GetSpriteOfSet(0, removeSet);
    removeWhirlAnimation = GetSecondOfSet(1, removeSet);
    removeWhirlTexture = GetSpriteOfSet(1, removeSet);
    age = effect->frame;
    if (age < 20) {
        size = age * 0x2500 / 20;
    } else {
        age -= 20;
        if (age < 40) {
            size = 0x2500;
        } else {
            age -= 40;
            if (age < 10) {
                size = age * -0x2500 / 10 + 0x2500;
            } else {
                effect->state = 0xffff;
                return;
            }
        }
    }
    removeHoleScaleZ = size;
    removeHoleScaleX = removeHoleScaleZ;
    removeHoleScaleY = -size;
    removeHoleX = effect->x;
    removeHoleY = 0;
    removeHoleZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&removeHoleScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    removePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&removeWhirlAnimation, battleOrderingTable + 112, 12, removePacketPointer);
    removePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&removeHoleAnimation, battleOrderingTable + 112, 12, removePacketPointer);
    WriteSpritePalette(0, 16, &removePaletteRows[effect->frame % 14], 0, (int)removeWhirlTexture);
    if (!battlePaused) {
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one spark that is sucked into the hole of Remove.
 * HOW: It lights up in 2 frames and lives for 25 more. The straight way to the hole is bent
 *      upwards by half a wave of 1000 in height.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AC9C0 ff7 DrawRemoveSpark */
void DrawRemoveSpark(void)
{
    MovingEffectTask *spark;
    s16 place[2];
    s16 placeZ;
    int theAge;

    spark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    removeSparkTexture = GetSpriteOfSet(3, removeSet);
    theAge = spark->frame;
    if (theAge < 2) {
        removeSparkBlue = theAge * 128 / 2;
        removeSparkGreen = removeSparkBlue;
        removeSparkRed = removeSparkGreen;
    } else {
        theAge -= 2;
        if (theAge < 25) {
            removeSparkBlue = 128;
            removeSparkGreen = removeSparkBlue;
            removeSparkRed = removeSparkGreen;
        } else {
            spark->state = 0xffff;
            return;
        }
    }
    place[0] = spark->x;
    place[1] = spark->y - (PsxSin(spark->frame * 0x800 / 27) * 1000 >> 12);
    placeZ = spark->z;
    PlaceScaledBillboard((EffectScratchVector *)place, spark->valueC, 0);
    DrawEffectSprite((SpriteRectRequest *)removeSparkRequest, battleOrderingTable + 112, 12, 0);
    if (!battlePaused) {
        spark->frame++;
        spark->x += spark->stepX;
        spark->y += spark->stepY;
        spark->z += spark->stepZ;
    }
}

/* WHAT IT DOES: Draws the model that turns over the hole of Remove.
 * HOW: It spreads to three times its size in 20 frames, stays for 30 and fades in 10, while it
 *      turns about y by 32 a frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005ACB40 ff7 DrawRemoveVortex */
void DrawRemoveVortex(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    EffectTask *vortexNow;
    int viewMatrix[8];
    int age;

    vortexNow = &effectTasks[currentEffectTask];
    removeVortexModel = GetDrawingOfSet(2, removeSet);
    age = vortexNow->frame;
    if (age < 20) {
        removeVortexScaleZ = age * 0x3000 / 20;
        removeVortexScale = removeVortexScaleZ;
        removeVortexFade = 128;
    } else {
        age -= 20;
        if (age < 30) {
            removeVortexScaleZ = 0x3000;
            removeVortexScale = removeVortexScaleZ;
            removeVortexFade = 128;
        } else {
            age -= 30;
            if (age < 10) {
                removeVortexScaleZ = 0x3000;
                removeVortexScale = removeVortexScaleZ;
                removeVortexFade = age * -128 / 10 + 128;
            } else {
                vortexNow->state = 0xffff;
                return;
            }
        }
    }
    removeVortexTurnY = vortexNow->frame * 32;
    PsxRotMatrixYXZ((EffectScratchVector *)removeVortexTurn, (PsxMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&removeVortexScale);
    *(int *)((char *)shiftXY + 2) = vortexNow->x;
    *(int *)((char *)shiftXY + 6) = 0;
    *(int *)((char *)shiftZBuffer + 2) = vortexNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    removePacketPointer = DrawEffectModel((ModelDrawRequest *)&removeVortexModel, battleOrderingTable + 112, 12, removePacketPointer);
    if (!battlePaused) {
        vortexNow->frame++;
    }
}

/* WHAT IT DOES: Pulls one actor into the hole of Remove and makes it vanish.
 * HOW: For 30 frames the actor moves to the hole and shrinks to nothing. Then its place and
 *      size are put back as they were, and its special look ends, so that it is no longer
 *      drawn. It halts while the battle is paused.
 * Entry: none; reads the running effect task, which holds the actor, its size and its first
 *        place.
 * Exit: nothing; the actor is hidden. */
/* @implements 0x005ACCE7 ff7 PullActorIntoHole */
void PullActorIntoHole(void)
{
    MovingEffectTask *pull;
    int age;

    pull = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    age = pull->frame;
    if (age < 30) {
        battleActorStates[pull->stepC].scale = pull->valueC + (0 - pull->valueC) * age / 30;
    } else {
        *(Block8 *)((char *)battleActorStates + pull->stepC * 6892 + 358) = *(Block8 *)((char *)pull + 4);
        battleActorStates[pull->stepC].scale = pull->valueC;
        EndActorSpecialLook(pull->stepC);
        pull->state = 0xffff;
        return;
    }
    battleActorStates[pull->stepC].x += pull->stepX;
    battleActorStates[pull->stepC].y += pull->stepY;
    battleActorStates[pull->stepC].z += pull->stepZ;
    pull->frame++;
}

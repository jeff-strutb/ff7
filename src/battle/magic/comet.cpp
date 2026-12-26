#include "game.h"

/* WHAT IT DOES: Loads the models, the sprite and the sounds for the spell Comet.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for eight models and one sprite of the folder MAGIC/COMET with keep kind 0: the rock,
 *      its second model, the blast, the shock wave, two stones, the same two stones for fading,
 *      and the smoke.
 * Entry: nothing.
 * Exit: the set of the effect is loaded and its sounds are asked for. */
/* @implements 0x005A6B60 ff7 LoadCometEffect */
void LoadCometEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !cometSet) {
        myDrawingCount = 9;
        drawings = cometFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/COMET", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&cometSet, (void *)resourcePart);
        LoadSoundSets(cometSoundSets);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Comet on the targets.
 * HOW: Sets the packet pointer to the packet memory of the effects, loads the set if needed and
 *      starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005A6C01 ff7 StartCometEffect */
void StartCometEffect(int targets, int user)
{
    cometPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    LoadCometEffect();
    StartCometOnTargets(targets, user);
}

/* WHAT IT DOES: Starts Comet for each target.
 * HOW: Starts the task that gives the stage its light back at the end, keeps the caster, and
 *      lets a comet fall on every target on the same frame. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are
 *      used.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing; the caster is kept. */
/* @implements 0x005A6C25 ff7 StartCometOnTargets */
void StartCometOnTargets(int targets, int user)
{
    StartEffectTask((int)EndCometTask);
    cometUser = user;
    if (0) {
        /* left out by the compiler */
    }
    ForEachTarget(targets, user, 0, (int)StartCometOnTarget);
}

/* WHAT IT DOES: Starts the fall of a comet on one actor.
 * HOW: Keeps the actor in the state of the task, and the place of the body part that effects
 *      are aimed at.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x005A6C56 ff7 StartCometOnTarget */
void StartCometOnTarget(int target)
{
    s16 *effect;

    effect = (s16 *)(StartEffectTask((int)RunComet) * 32 + (int)&effectTasks[0].state);
    *effect = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)effect + 4));
}

/* WHAT IT DOES: Lets a comet fall on an actor, with the blast, the stones and the smoke, and
 *      shows the hit.
 * HOW: Darkens the stage to half in 4 frames. Then a comet starts 5000 above and 2000 behind
 *      the caster, a further 300 back on its path, and needs 15 frames to reach the ground
 *      under the target. There it starts a blast and ten stones with random movement, turn and
 *      size, lays a grey over the screen for a moment and shows the hit. For the next 20 frames
 *      one puff of smoke a frame rises at a random place within 1000. Then it ends and frees
 *      two sounds. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A6CA7 ff7 RunComet */
void RunComet(void)
{
    int theDirectionX;
    int thisDirectionY;
    int directionZ;
    int notUsed;
    DebrisEffectTask *thisPiece;
    int i;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        age = effect->frame;
        if (!age) {
            FadeStageBrightness(0x800, 4);
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
        }
        age -= 4;
        if (!age) {
            thisPiece = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawCometRock)];
            thisPiece->x = battleActorStates[cometUser].x + (PsxSin(battleActorStates[cometUser].turnY) * 0x7d0 >> 12);
            thisPiece->y = 0xec78;
            thisPiece->z = battleActorStates[cometUser].z + (PsxCos(battleActorStates[cometUser].turnY) * 0x7d0 >> 12);
            thisPiece->stepX = (effect->x - thisPiece->x) / 15;
            theDirectionX = thisPiece->stepX;
            thisPiece->stepY = (0 - thisPiece->y) / 15;
            thisDirectionY = thisPiece->stepY;
            thisPiece->stepZ = (effect->z - thisPiece->z) / 15;
            directionZ = thisPiece->stepZ;
            PsxVectorNormal((EffectScratchWork *)&theDirectionX, (EffectScratchWork *)&theDirectionX);
            thisPiece->x -= theDirectionX * 300 >> 12;
            thisPiece->y -= thisDirectionY * 300 >> 12;
            thisPiece->z -= directionZ * 300 >> 12;
            PlayEffectSound(33, 64, 0);
        }
        if (age == 15) {
            thisPiece = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawCometBlast)];
            thisPiece->x = effect->x;
            thisPiece->y = 0;
            thisPiece->z = effect->z;
            for (i = 0; i < 10; i++) {
                thisPiece = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawCometStone)];
                *(Block8 *)((char *)thisPiece + 4) = *(Block8 *)((char *)effect + 4);
                thisPiece->y = 0;
                thisPiece->stepX = rand() % 500 - 250;
                thisPiece->stepY = -(rand() % 200 + 300);
                thisPiece->stepZ = rand() % 500 - 250;
                thisPiece->turnStepX = (rand() & 0x3f) - 32;
                thisPiece->turnStepY = (rand() & 0x3f) - 32;
                thisPiece->turnStepZ = (rand() & 0x3f) - 32;
                thisPiece->size = rand() % 0xc00 + 512;
                thisPiece->state = 0;
                thisPiece->shapeIndex = rand() & 1;
            }
            FadeScreenToWhite(1);
        }
        if (age == 16) {
            FadeScreenFromWhite(8);
        }
        if (age == 15) {
            ShowTargetHit(effect->state);
        }
        if (age >= 15 && age < 35) {
            for (i = 0; i < 1; i++) {
                thisPiece = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawCometSmoke)];
                thisPiece->x = effect->x + rand() % 0x7d0 + (-1000);
                thisPiece->y = 0 - rand() % 1000;
                thisPiece->z = effect->z + rand() % 0x7d0 + (-1000);
            }
        }
        if (age == 35) {
            effect->state = 0xffff;
            UnloadSoundEffect(76, 15);
            UnloadSoundEffect(77, 15);
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the comet with its shadow while it falls, and lets sparks fly from it.
 * HOW: The second model points along the path; its texture jumps by half a sheet each frame.
 *      The rock turns about three axes on top of that. The shadow is the common one of the
 *      battle and lies on the ground under the comet, drawn far back in the depth table. Each
 *      frame three sparks start on a circle of 1000 about the path and close in on it in 6
 *      frames. After 15 frames the task ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A7120 ff7 DrawCometRock */
void DrawCometRock(void)
{
    PsxTurnMatrix *turnMatrix;
    PsxTurnMatrix *ownScreenMatrix;
    MovingEffectTask *thisSpark;
    PsxTurnMatrix *flightMatrix;
    int index;
    EffectScratchVector *ringPoint;
    s16 backward[2];
    s16 backwardZ;
    int gteFlags;
    MovingEffectTask *theComet;
    EffectScratchWork *sparkPlace;
    int turn;

    theComet = (MovingEffectTask *)&effectTasks[currentEffectTask];
    cometRockModel = GetDrawingOfSet(0, cometSet);
    cometTailModel = GetDrawingOfSet(1, cometSet);
    if (battleResources) {
        cometShadowModel = *(int *)((char *)battleResources + 8);
    } else {
        cometShadowModel = 0;
    }
    flightMatrix = (PsxTurnMatrix *)GetScratchpad(0);
    ownScreenMatrix = (PsxTurnMatrix *)((int)flightMatrix + 30);
    turnMatrix = (PsxTurnMatrix *)((int)ownScreenMatrix + 30);
    ringPoint = (EffectScratchVector *)((int)turnMatrix + 30);
    sparkPlace = (EffectScratchWork *)((int)ringPoint + 8);
    backward[0] = -theComet->stepX;
    backward[1] = -theComet->stepY;
    backwardZ = -theComet->stepZ;
    BuildDirectionMatrix((PsxMatrix *)backward, (PsxMatrix *)flightMatrix);
    flightMatrix->transX = theComet->x;
    flightMatrix->transY = theComet->y;
    flightMatrix->transZ = theComet->z;
    PsxScaleMatrix((PsxMatrix *)flightMatrix, (ScaleWork *)cometTailScale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)flightMatrix, (PsxMatrixNode *)ownScreenMatrix);
    PsxSetRotMatrix(ownScreenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownScreenMatrix);
    cometPacketPointer = DrawEffectModel((ModelDrawRequest *)&cometTailModel, battleOrderingTable + 112, 12, cometPacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)&cometTurnX, (PsxMatrix *)turnMatrix);
    PsxCompMatrix((PsxMatrix *)ownScreenMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix(turnMatrix);
    cometPacketPointer = DrawEffectModel((ModelDrawRequest *)&cometRockModel, battleOrderingTable + 112, 12, cometPacketPointer);
    cometShadowX = theComet->x;
    cometShadowZ = theComet->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, cometShadowMatrix, (PsxMatrixNode *)ownScreenMatrix);
    PsxSetRotMatrix(ownScreenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownScreenMatrix);
    cometPacketPointer = DrawEffectModel((ModelDrawRequest *)&cometShadowModel, battleOrderingTable + 0x4078, 1, cometPacketPointer);
    if (!battlePaused) {
        PsxSetRotMatrix(flightMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)flightMatrix);
        for (index = 0; index < 3; index++) {
            turn = (index << 12) / 3 + rand() % 0x555;
            ringPoint->x = PsxSin(turn) * 1000 >> 12;
            ringPoint->y = PsxCos(turn) * 1000 >> 12;
            ringPoint->z = rand() % 1000;
            PsxRotTrans(ringPoint, sparkPlace, &gteFlags);
            thisSpark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCometSpark)];
            thisSpark->x = sparkPlace->x;
            thisSpark->y = sparkPlace->y;
            thisSpark->z = sparkPlace->z;
            ringPoint->z = 0;
            PsxApplyRotMatrix(ringPoint, sparkPlace);
            thisSpark->stepX = -sparkPlace->x / 6;
            thisSpark->stepY = -sparkPlace->y / 6;
            thisSpark->stepZ = -sparkPlace->z / 6;
        }
        cometTailScroll ^= 0x80;
        cometTurnX += 128;
        cometTurnY += 256;
        cometTurnZ += 384;
        theComet->frame++;
        if (theComet->frame >= 15) {
            theComet->state = 0xffff;
        }
        theComet->x += theComet->stepX;
        theComet->y += theComet->stepY;
        theComet->z += theComet->stepZ;
    }
}

/* WHAT IT DOES: Draws one spark of the comet as a single dot.
 * HOW: The colour is red with a random part of green, so that it flickers between red and
 *      yellow. The spark moves for 6 frames and lives for 8. It is not drawn when its place
 *      does not lie on the screen.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A7559 ff7 DrawCometSpark */
void DrawCometSpark(void)
{
    PsxPacket *packet;
    int theDepth;
    int theFlags;
    MovingEffectTask *spark;
    int perspective;

    spark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    packet = (PsxPacket *)cometPacketPointer;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    theDepth = PsxTransformCorner0((ScratchCorners *)((int)spark + 4), (int)&perspective, &theFlags);
    if (!(theFlags & 0x60000)) {
        packet->tag = packet->tag & 0xffffff | 0x2000000;
        packet->code = 104;
        packet->code |= 2;
        packet->red = 255;
        packet->green = rand() & 0xff;
        packet->blue = 0;
        DrawPsxPrimitive(packet);
    }
    if (!battlePaused) {
        if (spark->frame < 6) {
            spark->x += spark->stepX;
            spark->y += spark->stepY;
            spark->z += spark->stepZ;
        }
        spark->frame++;
        if (spark->frame >= 8) {
            spark->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the blast of the comet and its shock wave.
 * HOW: The blast comes out of white in 10 frames and goes to black in 15 more. Both models grow
 *      from five eighths to two; the shock wave is drawn with the same settings.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A7697 ff7 DrawCometBlast */
void DrawCometBlast(void)
{
    EffectScratchWork *viewMatrix;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    age = effect->frame;
    if (age < 10) {
        cometBlastFlags = 136;
        cometBlastFade = age * -0x1000 / 10 + 0x1000;
        PsxSetFarColour(255, 255, 255);
    } else {
        age -= 10;
        if (age < 0) {
            cometBlastFlags = 136;
            cometBlastFade = 0;
        } else {
            age = age;
            if (age < 15) {
                cometBlastFlags = 136;
                cometBlastFade = (age << 12) / 15;
                PsxSetFarColour(0, 0, 0);
            } else {
                effect->state = 0xffff;
                return;
            }
        }
    }
    cometBlastScaleZ = effect->frame * 0x1600 / 25 + 0xa00;
    cometBlastScaleY = cometBlastScaleZ;
    cometBlastScaleX = cometBlastScaleY;
    cometBlastX = effect->x;
    cometBlastZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&cometBlastScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    cometBlastModel = GetDrawingOfSet(2, cometSet);
    cometPacketPointer = DrawEffectModel((ModelDrawRequest *)&cometBlastModel, battleOrderingTable + 112, 12, cometPacketPointer);
    cometBlastModel = GetDrawingOfSet(3, cometSet);
    cometBlastFlags = 136;
    cometPacketPointer = DrawEffectModel((ModelDrawRequest *)&cometBlastModel, battleOrderingTable + 112, 12, cometPacketPointer);
    if (!battlePaused) {
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one stone that flies from the blast of the comet, bounces and fades.
 * HOW: The stone falls by 50 more each frame. When it goes below the ground it is thrown up
 *      again with a quarter of its fall, and its other movements are halved. The state counts
 *      the bounces: from the second on the stone fades out in 8 frames, with the models made
 *      for that. A shadow is asked for as well, but its model is never set, so none is seen.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A7898 ff7 DrawCometStone */
void DrawCometStone(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int placeZ[2];
    DebrisEffectTask *curStone;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curStone = (DebrisEffectTask *)&effectTasks[currentEffectTask];
    if (!curStone->shapeIndex) {
        cometStoneModel = GetDrawingOfSet(4, cometSet);
    } else {
        cometStoneModel = GetDrawingOfSet(5, cometSet);
    }
    if (curStone->state < 2) {
        cometStoneFlags = 128;
        cometStoneFade = 0;
    } else {
        cometStoneFlags = 136;
        cometStoneFade = (curStone->frame << 12) / 8;
        if (!curStone->shapeIndex) {
            cometStoneModel = GetDrawingOfSet(6, cometSet);
        } else {
            cometStoneModel = GetDrawingOfSet(7, cometSet);
        }
    }
    theTurn[0] = curStone->turnX * 16;
    theTurn[1] = curStone->turnY * 16;
    angleZ = curStone->turnZ * 16;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    *(int *)((char *)theShiftXY + 2) = curStone->x;
    *(int *)((char *)theShiftXY + 6) = curStone->y;
    *(int *)((char *)placeZ + 2) = curStone->z;
    scaleZ = curStone->size;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    cometPacketPointer = DrawEffectModel((ModelDrawRequest *)&cometStoneModel, battleOrderingTable + 112, 12, cometPacketPointer);
    cometStoneShadowX = curStone->x;
    cometStoneShadowY = 0;
    cometStoneShadowZ = curStone->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, cometStoneShadowMatrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    cometPacketPointer = DrawEffectModel((ModelDrawRequest *)cometStoneShadowRequest, battleOrderingTable + 0x4078, 1, cometPacketPointer);
    if (!battlePaused) {
        if (curStone->state >= 2 && (++curStone->frame) >= 8) {
            curStone->state = 0xffff;
        } else {
            curStone->x += curStone->stepX;
            curStone->y += curStone->stepY;
            curStone->z += curStone->stepZ;
            curStone->stepY += 50;
            if (curStone->y > 0) {
                curStone->y = -curStone->y;
                curStone->stepY = -curStone->stepY / 4;
                curStone->stepX >>= 1;
                curStone->stepZ >>= 1;
                curStone->turnStepX >>= 1;
                curStone->turnStepY >>= 1;
                curStone->turnStepZ >>= 1;
                curStone->state++;
            }
            curStone->turnX += curStone->turnStepX;
            curStone->turnY += curStone->turnStepY;
            curStone->turnZ += curStone->turnStepZ;
        }
    }
}

/* WHAT IT DOES: Draws one puff of smoke of the comet.
 * HOW: A picture that faces the camera at two and a half times its size. The task ends after
 *      the last frame of the sprite; the frame stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A7C21 ff7 DrawCometSmoke */
void DrawCometSmoke(void)
{
    EffectTask *puff;

    puff = &effectTasks[currentEffectTask];
    cometSmokeAnimation = GetSecondOfSet(8, cometSet);
    cometSmokeTexture = GetSpriteOfSet(8, cometSet);
    cometSmokeFrame = puff->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), 0x2800, 0);
    cometPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&cometSmokeAnimation, battleOrderingTable + 112, 12, cometPacketPointer);
    if (!battlePaused && cometSmokeAnimation) {
        puff->frame++;
        if (puff->frame >= cometSmokeAnimation->kind->frameCount) {
            puff->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Gives the stage its light back when Comet is over.
 * HOW: Waits until it is the last effect task that runs, then lightens the stage in 4 frames
 *      and ends. Its frame only goes to and fro between 0 and 1.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A7CF2 ff7 EndCometTask */
void EndCometTask(void)
{
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    effect->frame ^= 1;
    if (effectTaskCount <= 1) {
        FadeStageBrightness(0, 4);
        effect->state = 0xffff;
    }
}

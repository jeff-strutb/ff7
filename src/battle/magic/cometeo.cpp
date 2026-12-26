#include "game.h"

/* WHAT IT DOES: Loads the models, the sprite and the sounds for the spell Comet2.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for eight models and one sprite of the folder MAGIC/COMETEO with keep kind 0: the rock,
 *      its second model, the blast, the shock wave, two stones, the same two stones for fading,
 *      and the smoke.
 * Entry: nothing.
 * Exit: the set of the effect is loaded and its sounds are asked for. */
/* @implements 0x005A4190 ff7 LoadComet2Effect */
void LoadComet2Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !comet2Set) {
        myDrawingCount = 9;
        drawings = comet2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/COMETEO", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&comet2Set, (void *)resourcePart);
        LoadSoundSets(comet2SoundSets);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Comet2.
 * HOW: Sets the packet pointer to the packet memory of the effects, loads the set if needed and
 *      starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005A4231 ff7 StartComet2Effect */
void StartComet2Effect(int targets, int user)
{
    comet2PacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    LoadComet2Effect();
    StartComet2OnTargets(targets, user);
}

/* WHAT IT DOES: Starts the rain of comets of Comet2 over the middle of the targets.
 * HOW: Starts the task that gives the stage its light back at the end, keeps targets and
 *      caster, works out the middle of the targets, starts the main task and plays the sound
 *      there. Each empty if (0) is a test the compiler left out: no code of it is left, only a
 *      gap in the order the registers are used.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing; the targets, the caster and the middle of the targets are kept. */
/* @implements 0x005A4255 ff7 StartComet2OnTargets */
void StartComet2OnTargets(int targets, int user)
{
    s16 *effect;

    StartEffectTask((int)EndComet2Task);
    comet2Targets = targets;
    comet2User = user;
    GetTargetsCentre(targets, (PointWork *)&comet2CentreX);
    if (0) {
        /* left out by the compiler */
    }
    effect = (s16 *)(StartEffectTask((int)RunComet2) * 32 + (int)&effectTasks[0].state);
    *effect = 0;
    PlayEffectSound(33, GetTargetsSoundPan(targets), 0);
}

/* WHAT IT DOES: Lets six comets fall round the targets and shows the hits of Comet2.
 * HOW: Darkens the stage to half in 8 frames. For the next 60 frames a comet starts every 10
 *      frames at a random place within 3000 of the middle of the targets. From frame 20 of that
 *      on, every 8 frames the next entry of the target list shows its hit as one of several;
 *      the state of the task is the place in that list, and 255 ends it. At the end it frees
 *      two sounds. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A42C9 ff7 RunComet2 */
void RunComet2(void)
{
    int theHitTarget;
    EffectTask *comet;
    ImpactRecord *message;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        age = effect->frame;
        if (!age) {
            FadeStageBrightness(0x800, 8);
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
        } else {
            age -= 8;
            if (age >= 0) {
                if (age - 20 >= 0 && !((age - 20) % 8)) {
                    theHitTarget = effectTargetList[effect->state];
                    if (theHitTarget != 255) {
                        message = NewEffectMessage(10);
                        message->target = theHitTarget;
                        message->angle = effect->state;
                        effect->state++;
                    }
                }
                if (age < 60) {
                    if (!(age % 10)) {
                        comet = &effectTasks[StartEffectTask((int)RunComet2Fall)];
                        comet->x = comet2CentreX + rand() % 0x1770 + (-0xbb8);
                        comet->y = 0;
                        comet->z = comet2CentreZ + rand() % 0x1770 + (-0xbb8);
                    }
                } else {
                    effect->state = 0xffff;
                    UnloadSoundEffect(148, 15);
                    UnloadSoundEffect(412, 15);
                }
            }
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Lets one comet of Comet2 fall at a place, with the blast, the stones and the
 *      smoke.
 * HOW: The comet starts 6000 above and 3000 behind the caster, a further 500 back on its path,
 *      and needs 10 frames. On frame 9 the blast and five stones with random movement, turn and
 *      size start. From frame 10 to 24 one puff of smoke a frame rises at a random place within
 *      1280. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A4474 ff7 RunComet2Fall */
void RunComet2Fall(void)
{
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;
    DebrisEffectTask *piece;
    int theI;
    EffectTask *effectNow;

    effectNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effectNow->frame) {
            piece = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawComet2Rock)];
            piece->x = battleActorStates[comet2User].x + (PsxSin(battleActorStates[comet2User].turnY) * 0xbb8 >> 12);
            piece->y = 0xe890;
            piece->z = battleActorStates[comet2User].z + (PsxCos(battleActorStates[comet2User].turnY) * 0xbb8 >> 12);
            piece->stepX = (effectNow->x - piece->x) / 10;
            directionX = piece->stepX;
            piece->stepY = (effectNow->y - piece->y) / 10;
            directionY = piece->stepY;
            piece->stepZ = (effectNow->z - piece->z) / 10;
            myDirectionZ = piece->stepZ;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            piece->x -= directionX * 500 >> 12;
            piece->y -= directionY * 500 >> 12;
            piece->z -= myDirectionZ * 500 >> 12;
        }
        if (effectNow->frame == 9) {
            piece = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawComet2Blast)];
            *(Block8 *)((char *)piece + 4) = *(Block8 *)((char *)effectNow + 4);
            for (theI = 0; theI < 5; theI++) {
                piece = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawComet2Stone)];
                *(Block8 *)((char *)piece + 4) = *(Block8 *)((char *)effectNow + 4);
                piece->y = 0;
                piece->stepX = rand() % 500 - 250;
                piece->stepY = -(rand() % 200 + 300);
                piece->stepZ = rand() % 500 - 250;
                piece->turnStepX = (rand() & 0x3f) - 32;
                piece->turnStepY = (rand() & 0x3f) - 32;
                piece->turnStepZ = (rand() & 0x3f) - 32;
                piece->size = rand() % 0xe00 + 512;
                piece->state = 0;
                piece->shapeIndex = rand() & 1;
            }
        }
        if (effectNow->frame >= 10 && effectNow->frame < 25) {
            for (theI = 0; theI < 1; theI++) {
                piece = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawComet2Smoke)];
                piece->x = effectNow->x + rand() % 0xa00 + (-0x500);
                piece->y = effectNow->y - rand() % 0x500;
                piece->z = effectNow->z + rand() % 0xa00 + (-0x500);
            }
        }
        if (effectNow->frame == 25) {
            effectNow->state = 0xffff;
        }
        effectNow->frame++;
    }
}

/* WHAT IT DOES: Draws one comet of Comet2 with its shadow while it falls, and lets sparks fly
 *      from it.
 * HOW: The second model points along the path; its texture jumps by half a sheet each frame, or
 *      more often when several comets fall. The rock turns about three axes on top of that. The
 *      shadow is the common one of the battle and lies on the ground under the comet, drawn far
 *      back in the depth table. Each frame three sparks start on a circle of 1000 about the
 *      path and close in on it in 6 frames. After 10 frames the task ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A4866 ff7 DrawComet2Rock */
void DrawComet2Rock(void)
{
    PsxTurnMatrix *turnMatrix;
    PsxTurnMatrix *ownScreenMatrix;
    MovingEffectTask *thisSpark;
    PsxTurnMatrix *flightMatrix;
    EffectScratchVector *sparkPoint;
    int index;
    s16 backward[2];
    s16 backwardZ;
    int gteFlags;
    MovingEffectTask *theComet;
    EffectScratchWork *sparkPlace;
    int turn;

    theComet = (MovingEffectTask *)&effectTasks[currentEffectTask];
    comet2RockModel = GetDrawingOfSet(0, comet2Set);
    comet2TailModel = GetDrawingOfSet(1, comet2Set);
    if (battleResources) {
        comet2ShadowModel = *(int *)((char *)battleResources + 8);
    } else {
        comet2ShadowModel = 0;
    }
    flightMatrix = (PsxTurnMatrix *)GetScratchpad(0);
    ownScreenMatrix = (PsxTurnMatrix *)((int)flightMatrix + 30);
    turnMatrix = (PsxTurnMatrix *)((int)ownScreenMatrix + 30);
    sparkPoint = (EffectScratchVector *)((int)turnMatrix + 30);
    sparkPlace = (EffectScratchWork *)((int)sparkPoint + 8);
    backward[0] = -theComet->stepX;
    backward[1] = -theComet->stepY;
    backwardZ = -theComet->stepZ;
    BuildDirectionMatrix((PsxMatrix *)backward, (PsxMatrix *)flightMatrix);
    flightMatrix->transX = theComet->x;
    flightMatrix->transY = theComet->y;
    flightMatrix->transZ = theComet->z;
    PsxScaleMatrix((PsxMatrix *)flightMatrix, (ScaleWork *)comet2TailScale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)flightMatrix, (PsxMatrixNode *)ownScreenMatrix);
    PsxSetRotMatrix(ownScreenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownScreenMatrix);
    comet2PacketPointer = DrawEffectModel((ModelDrawRequest *)&comet2TailModel, battleOrderingTable + 112, 12, comet2PacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)&comet2TurnX, (PsxMatrix *)turnMatrix);
    PsxCompMatrix((PsxMatrix *)ownScreenMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix(turnMatrix);
    comet2PacketPointer = DrawEffectModel((ModelDrawRequest *)&comet2RockModel, battleOrderingTable + 112, 12, comet2PacketPointer);
    comet2ShadowX = theComet->x;
    comet2ShadowZ = theComet->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, comet2ShadowMatrix, (PsxMatrixNode *)ownScreenMatrix);
    PsxSetRotMatrix(ownScreenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownScreenMatrix);
    comet2PacketPointer = DrawEffectModel((ModelDrawRequest *)&comet2ShadowModel, battleOrderingTable + 0x4078, 1, comet2PacketPointer);
    if (!battlePaused) {
        PsxSetRotMatrix(flightMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)flightMatrix);
        for (index = 0; index < 3; index++) {
            turn = (index << 12) / 3 + rand() % 0x555;
            sparkPoint->x = PsxSin(turn) * 1000 >> 12;
            sparkPoint->y = PsxCos(turn) * 1000 >> 12;
            sparkPoint->z = rand() % 1000;
            PsxRotTrans(sparkPoint, sparkPlace, &gteFlags);
            thisSpark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawComet2Spark)];
            thisSpark->x = sparkPlace->x;
            thisSpark->y = sparkPlace->y;
            thisSpark->z = sparkPlace->z;
            sparkPoint->z = 0;
            PsxApplyRotMatrix(sparkPoint, sparkPlace);
            thisSpark->stepX = -sparkPlace->x / 6;
            thisSpark->stepY = -sparkPlace->y / 6;
            thisSpark->stepZ = -sparkPlace->z / 6;
        }
        comet2TailScroll ^= 0x80;
        comet2TurnX += 128;
        comet2TurnY += 256;
        comet2TurnZ += 384;
        theComet->frame++;
        if (theComet->frame >= 10) {
            theComet->state = 0xffff;
        }
        theComet->x += theComet->stepX;
        theComet->y += theComet->stepY;
        theComet->z += theComet->stepZ;
    }
}

/* WHAT IT DOES: Draws one spark of a comet of Comet2 as a single dot.
 * HOW: The colour is red with a random part of green, so that it flickers between red and
 *      yellow. The spark moves for 6 frames and lives for 8. It is not drawn when its place
 *      does not lie on the screen.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A4C9F ff7 DrawComet2Spark */
void DrawComet2Spark(void)
{
    PsxPacket *packet;
    int theDepth;
    int theFlags;
    MovingEffectTask *spark;
    int perspective;

    spark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    packet = (PsxPacket *)comet2PacketPointer;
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

/* WHAT IT DOES: Draws the blast of one comet of Comet2 and its shock wave.
 * HOW: The blast comes out of white in 10 frames and goes to black in 10 more. Both models grow
 *      from half their size by nine eighths every 10 frames; the shock wave is drawn with the
 *      same settings.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A4DDD ff7 DrawComet2Blast */
void DrawComet2Blast(void)
{
    EffectScratchWork *viewMatrix;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    age = effect->frame;
    if (age < 10) {
        comet2BlastFlags = 136;
        comet2BlastFade = age * -0x1000 / 10 + 0x1000;
        PsxSetFarColour(255, 255, 255);
    } else {
        age -= 10;
        if (age < 0) {
            comet2BlastFlags = 136;
            comet2BlastFade = 0;
        } else {
            age = age;
            if (age < 10) {
                comet2BlastFlags = 136;
                comet2BlastFade = (age << 12) / 10;
                PsxSetFarColour(0, 0, 0);
            } else {
                effect->state = 0xffff;
                return;
            }
        }
    }
    comet2BlastScaleZ = effect->frame * 0x1200 / 10 + 0x800;
    comet2BlastScaleY = comet2BlastScaleZ;
    comet2BlastScaleX = comet2BlastScaleY;
    comet2BlastX = effect->x;
    comet2BlastZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&comet2BlastScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    comet2BlastModel = GetDrawingOfSet(2, comet2Set);
    comet2PacketPointer = DrawEffectModel((ModelDrawRequest *)&comet2BlastModel, battleOrderingTable + 112, 12, comet2PacketPointer);
    comet2BlastModel = GetDrawingOfSet(3, comet2Set);
    comet2BlastFlags = 136;
    comet2PacketPointer = DrawEffectModel((ModelDrawRequest *)&comet2BlastModel, battleOrderingTable + 112, 12, comet2PacketPointer);
    if (!battlePaused) {
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one stone that flies from a blast of Comet2, bounces and fades.
 * HOW: The stone falls by 50 more each frame. When it goes below the ground it is thrown up
 *      again with a quarter of its fall, and its other movements are halved. The state counts
 *      the bounces: from the second on the stone fades out in 8 frames, with the models made
 *      for that. A shadow is asked for as well, but its model is never set, so none is seen.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A4FDE ff7 DrawComet2Stone */
void DrawComet2Stone(void)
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
        comet2StoneModel = GetDrawingOfSet(4, comet2Set);
    } else {
        comet2StoneModel = GetDrawingOfSet(5, comet2Set);
    }
    if (curStone->state < 2) {
        comet2StoneFlags = 128;
        comet2StoneFade = 0;
    } else {
        comet2StoneFlags = 136;
        comet2StoneFade = (curStone->frame << 12) / 8;
        if (!curStone->shapeIndex) {
            comet2StoneModel = GetDrawingOfSet(6, comet2Set);
        } else {
            comet2StoneModel = GetDrawingOfSet(7, comet2Set);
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
    comet2PacketPointer = DrawEffectModel((ModelDrawRequest *)&comet2StoneModel, battleOrderingTable + 112, 12, comet2PacketPointer);
    comet2StoneShadowX = curStone->x;
    comet2StoneShadowY = 0;
    comet2StoneShadowZ = curStone->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, comet2StoneShadowMatrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    comet2PacketPointer = DrawEffectModel((ModelDrawRequest *)comet2StoneShadowRequest, battleOrderingTable + 0x4078, 1, comet2PacketPointer);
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

/* WHAT IT DOES: Draws one puff of smoke of Comet2.
 * HOW: A picture that faces the camera at more than twice its size. The task ends after the
 *      last frame of the sprite; the frame stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A5367 ff7 DrawComet2Smoke */
void DrawComet2Smoke(void)
{
    EffectTask *puff;

    puff = &effectTasks[currentEffectTask];
    comet2SmokeAnimation = GetSecondOfSet(8, comet2Set);
    comet2SmokeTexture = GetSpriteOfSet(8, comet2Set);
    comet2SmokeFrame = puff->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), 0x2500, 0);
    comet2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&comet2SmokeAnimation, battleOrderingTable + 112, 12, comet2PacketPointer);
    if (!battlePaused && comet2SmokeAnimation) {
        puff->frame++;
        if (puff->frame >= comet2SmokeAnimation->kind->frameCount) {
            puff->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Gives the stage its light back when Comet2 is over.
 * HOW: Waits until it is the last effect task that runs, then lightens the stage in 4 frames
 *      and ends. Its frame only goes to and fro between 0 and 1.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A5438 ff7 EndComet2Task */
void EndComet2Task(void)
{
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    effect->frame ^= 1;
    if (effectTaskCount <= 1) {
        FadeStageBrightness(0, 4);
        effect->state = 0xffff;
    }
}

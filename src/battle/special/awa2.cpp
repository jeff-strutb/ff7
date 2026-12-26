#include "game.h"

/* WHAT IT DOES: Loads the drawings of the jet of foam: 4 models and sprites from the folder
 *      SPECIAL/AWA2.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0053EE30 ff7 LoadFoamJetDrawings */
void LoadFoamJetDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !foamJetDrawings) {
        fileCount = 4;
        files = foamJetFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/AWA2", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&foamJetDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the jet of foam, an attack of an enemy: a stream of bubbles runs to the
 *      target and a bubble of water closes around it.
 * HOW: Loads the drawings when needed, sets brightness, size and fade to their first values and
 *      starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053EEC0 ff7 PlayFoamJet */
void PlayFoamJet(int targetMask, int attacker)
{
    LoadFoamJetDrawings();
    foamWaterBubbleBrightness = 0;
    foamWaterBubbleSize = 0xa00;
    foamSwirlBrightness = 0;
    StartFoamJet(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target and the sound of the jet of foam.
 * HOW: The targets follow each other with a pause of 4. All 200 bubbles are marked as free.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053EEF5 ff7 StartFoamJet */
void StartFoamJet(int targetMask, int attacker)
{
    s16 index;

    ForEachTarget(targetMask, attacker, 4, (int)StartFoamJetOnTarget);
    PlayBattleSoundAtActor(287, attacker, 64);
    for (index = 0; index < 200; index++) {
        foamBubbles[index].active = 0;
    }
}

/* WHAT IT DOES: Starts the task of the jet of foam for one target.
 * HOW: The task keeps the place where the jet leaves the attacker and, where other tasks hold
 *      their movement, the middle of the target.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053EF58 ff7 StartFoamJetOnTarget */
void StartFoamJetOnTarget(int targetArg, int attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunFoamJet)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the jet of foam on one target frame by frame.
 * HOW: Frame 0 starts the stream of bubbles, which needs 20 frames to the target, and the swirl
 *      around it, stretched to the distance. Splashes come up around the target in frames 21 to
 *      39. Frame 30 closes the bubble of water and turns the stage dark blue. Frame 60 tells
 *      the battle of the hit; the task ends at 70 and the stage gets light again.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053EFCE ff7 RunFoamJet */
void RunFoamJet(void)
{
    MovingEffectTask *newTask;
    int ownUnused[3];
    s16 theDistance;
    MovingEffectTask *mainTask;
    s16 distanceX;
    s16 offsetZ;
    s16 direction;

    mainTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!mainTask->frame) {
            direction = PsxArcTan(mainTask->stepX - mainTask->x, mainTask->stepZ - mainTask->z);
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFoamBubbles)];
            newTask->x = mainTask->x;
            newTask->y = mainTask->y;
            newTask->z = mainTask->z;
            newTask->stepX = (mainTask->stepX - mainTask->x) / 20;
            newTask->stepY = 0;
            newTask->stepZ = (mainTask->stepZ - mainTask->z) / 20;
            newTask->valueC = direction;
            newTask->stepD = 0;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFoamSwirl)];
            newTask->x = mainTask->x;
            newTask->y = mainTask->y;
            newTask->z = mainTask->z;
            newTask->stepZ = 0x400;
            newTask->stepY = direction - 0x400;
            distanceX = mainTask->stepX - mainTask->x;
            offsetZ = mainTask->stepZ - mainTask->z;
            theDistance = PsxSquareRoot0(distanceX * distanceX + offsetZ * offsetZ);
            newTask->valueD = theDistance * 0x1500 / 0xaf0;
            newTask->stepD = 0;
        }
        if (mainTask->frame == 60) {
            ShowTargetHit(mainTask->target);
        }
        if (mainTask->frame == 30) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFoamWaterBubble)];
            newTask->x = mainTask->stepX;
            newTask->y = mainTask->stepY;
            newTask->z = mainTask->stepZ;
            newTask->valueD = 0;
            newTask->stepC = 0;
            stageColourGreen = 0;
            stageColourRed = stageColourGreen;
            stageColourBlue = 32;
            FadeStageBrightness(0x1000, 10);
        }
        if (mainTask->frame > 20 && mainTask->frame < 40) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFoamSplash)];
            newTask->x = mainTask->stepX + rand() % 0x578 + (-700);
            newTask->y = mainTask->stepY + rand() % 0x578 + (-700);
            newTask->z = mainTask->stepZ + rand() % 0x578 + (-700);
        }
        mainTask->frame++;
        if (mainTask->frame == 70) {
            FadeStageBrightness(0, 10);
            mainTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a splash of foam at the target.
 * HOW: Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053F328 ff7 DrawFoamSplash */
void DrawFoamSplash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    foamSplashAnimation = GetSecondOfSet(2, foamJetDrawings);
    foamSplashTexture = GetSpriteOfSet(2, foamJetDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    foamSplashFrame = task->frame;
    foamJetPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&foamSplashAnimation, battleOrderingTable + 112, 12, foamJetPacketPointer);
    if (!battlePaused && foamSplashAnimation) {
        task->frame++;
        if (task->frame >= foamSplashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the bubble of water around the target and makes it come and go.
 * HOW: Its waves move on by 256 a frame. It gets brighter for 15 frames; from frame 33 on it
 *      shrinks and gets darker, and ends at 40.
 * Entry: none; reads the running effect task; stepC is where the waves are.
 * Exit: nothing. */
/* @implements 0x0053F3F9 ff7 RunFoamWaterBubble */
void RunFoamWaterBubble(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), foamWaterBubbleSize, -1000);
    UpdateGteMatrices();
    DrawFoamWaterBubble(8, task->stepC, 256, foamWaterBubbleBrightness);
    task->stepC += 256;
    if (battlePaused) {
    } else {
        if (task->frame < 15) {
            foamWaterBubbleBrightness += 16;
        }
        if (task->frame > 32) {
            foamWaterBubbleSize -= 300;
            foamWaterBubbleBrightness -= 30;
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a picture of the water as 32 strips that sway to the sides like waves.
 * HOW: The picture is 240 wide and high, drawn at 8 times that size. Each strip is moved
 *      sideways by a sine, its lower edge by the sine of the next strip, so that the strips
 *      stay joined. The matrix must be set already.
 * Entry: how far the strips sway, where the wave begins, the angle from strip to strip and the
 *        brightness.
 * Exit: nothing; the packet pointer of the effect moves on. */
/* @implements 0x0053F4E2 ff7 DrawFoamWaterBubble */
void DrawFoamWaterBubble(s16 swing, s16 phase, s16 phaseStep, s16 brightness)
{
    DrawingList *texture;
    int projectionFlagsKept;
    int depthHere;
    s16 palettePlace;
    PsxTexturedQuad *packet;
    s16 lowerRight[2];
    s16 cornerDZ;
    s16 cornerC[2];
    s16 lowerLeftZUsed;
    s16 row;
    s16 upperRight[2];
    s16 oneCornerBZ;
    s16 cornerA[2];
    s16 theUpperLeftZ;
    int colourVar;
    s16 theTexturePage;
    s16 lowerShiftKept;
    int interpolation;
    s16 myUpperShift;

    colourVar = brightness << 16 | 0x2e000000 | brightness * 256 | brightness;
    theTexturePage = 0;
    palettePlace = 0x7908;
    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    *(u8 *)((char *)packet + 7) |= 2;
    for (row = 0; row < 32; row++) {
        myUpperShift = PsxSin(phase + row * phaseStep) * swing >> 12;
        lowerShiftKept = PsxSin(phase + (row + 1) * phaseStep) * swing >> 12;
        cornerA[0] = myUpperShift - 120;
        upperRight[0] = myUpperShift + 120;
        cornerC[0] = lowerShiftKept - 120;
        lowerRight[0] = lowerShiftKept + 120;
        upperRight[1] = row * 240 / 32 - 120;
        cornerA[1] = upperRight[1];
        lowerRight[1] = (row + 1) * 240 / 32 - 120;
        cornerC[1] = lowerRight[1];
        cornerA[0] <<= 3;
        upperRight[0] <<= 3;
        cornerC[0] <<= 3;
        lowerRight[0] <<= 3;
        cornerA[1] <<= 3;
        upperRight[1] <<= 3;
        cornerC[1] <<= 3;
        lowerRight[1] <<= 3;
        cornerDZ = 0;
        lowerLeftZUsed = cornerDZ;
        oneCornerBZ = lowerLeftZUsed;
        theUpperLeftZ = oneCornerBZ;
        depthHere = PsxRotAverage4ToScreenAgain((QuadCorners *)cornerA, (SmokeEffectTask *)upperRight, (TrailEdge *)cornerC, (SmokeEffectTask *)lowerRight, (int *)((int)packet + 8), (int *)((int)packet + 16), (int *)((int)packet + 24), (int *)((int)packet + 32), (int)&interpolation, &projectionFlagsKept);
        if (depthHere > 0) {
            packet->tag = 0x9000000;
            packet->colour = colourVar;
            packet->u2 = 0;
            packet->u0 = 0;
            packet->u3 = 240;
            packet->u1 = 240;
            packet->v1 = row * 240 / 32;
            packet->v0 = packet->v1;
            packet->v3 = (row + 1) * 240 / 32;
            packet->v2 = packet->v3;
            packet->texturePage = theTexturePage;
            packet->palette = palettePlace;
            texture = GetSpriteOfSet(3, foamJetDrawings);
            if (texture) {
                SetPrimitiveSprite(11, 1, (int)texture);
            }
            DrawPsxPrimitive((PsxPacket *)packet);
        }
    }
    foamJetPacketPointer = (PsxTexturedPacket *)packet;
}

/* WHAT IT DOES: Runs the stream of bubbles from the attacker to the target.
 * HOW: Draws them, then lets four more start in each of the frames 1 to 24, each at a random
 *      angle and distance around the stream. A bubble lives 25 frames and turns by 128 a frame.
 *      The task ends when no bubble is left. The whole stream gets wider by 8 a frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053F7B0 ff7 RunFoamBubbles */
void RunFoamBubbles(void)
{
    FoamBubble *bubble;
    s16 bubbleCount;
    s16 slot;
    MovingEffectTask *stream;

    stream = (MovingEffectTask *)&effectTasks[currentEffectTask];
    DrawFoamBubbles(stream);
    if (battlePaused) {
    } else {
        stream->stepD += 8;
        if (stream->frame > 0 && stream->frame < 25) {
            for (slot = 0; slot < 4; slot++) {
                bubble = NewFoamBubble();
                if (bubble) {
                    bubble->radius = rand() % 800;
                    bubble->angle = rand() % 0x1000;
                }
            }
        }
        slot = 0;
        for (bubbleCount = 0; slot < 200; slot++) {
            if (foamBubbles[slot].active) {
                bubbleCount++;
                foamBubbles[slot].angle -= 128;
                foamBubbles[slot].age++;
                if (foamBubbles[slot].age == 25) {
                    foamBubbles[slot].active = 0;
                }
            }
        }
        stream->frame++;
        if (stream->frame > 25 && !bubbleCount) {
            stream->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free place in the list of bubbles.
 * HOW: Looks through the 200 places, marks the first free one as used and sets its age to 0.
 * Entry: nothing.
 * Exit: the bubble, or 0 when all places are taken. */
/* @implements 0x0053F939 ff7 NewFoamBubble */
FoamBubble *NewFoamBubble(void)
{
    s16 index;

    for (index = 0; index < 200; index++) {
        if (!foamBubbles[index].active) {
            foamBubbles[index].active = 1;
            foamBubbles[index].age = 0;
            return &foamBubbles[index];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws all bubbles of the stream.
 * HOW: A bubble is put on a circle that gets wider with its age, the circle is turned to face
 *      the target, and the bubble moves along the stream with its age. It grows with its age
 *      and fades from an age of 17 on.
 * Entry: the task of the stream, with its start, its movement per frame and its direction.
 * Exit: nothing. */
/* @implements 0x0053F99E ff7 DrawFoamBubbles */
void DrawFoamBubbles(MovingEffectTask *stream)
{
    s16 theTurn[2];
    s16 angleZ;
    int ownProjectionFlags;
    s16 place[2];
    s16 placeZ;
    s16 bubbleCount;
    int thisUnused;
    s16 brightnessUsed;
    int streamMatrix[4];
    int matrixPlace[2];
    int curShiftZ[2];
    s16 slot;
    int unused;

    foamBubbleAnimation = GetSecondOfSet(1, foamJetDrawings);
    foamBubbleTexture = GetSpriteOfSet(1, foamJetDrawings);
    angleZ = 0;
    theTurn[0] = angleZ;
    theTurn[1] = stream->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)streamMatrix);
    *(int *)((char *)curShiftZ + 2) = 0;
    *(int *)((char *)matrixPlace + 6) = *(int *)((char *)curShiftZ + 2);
    *(int *)((char *)matrixPlace + 2) = *(int *)((char *)matrixPlace + 6);
    slot = 0;
    for (bubbleCount = 0; slot < 200; slot++) {
        if (foamBubbles[slot].active) {
            bubbleCount++;
            place[0] = PsxCos(foamBubbles[slot].angle) * foamBubbles[slot].radius * foamBubbles[slot].age / 20 * (stream->stepD + 256) >> 20;
            place[1] = PsxSin(foamBubbles[slot].angle) * foamBubbles[slot].radius * foamBubbles[slot].age / 20 * (stream->stepD + 256) >> 20;
            placeZ = 0;
            PsxSetRotMatrix((PsxTurnMatrix *)streamMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)streamMatrix);
            PsxRotTransSV((EffectScratchVector *)place, (EffectScratchVector *)place, &ownProjectionFlags);
            place[0] += stream->x + stream->stepX * foamBubbles[slot].age;
            place[1] += stream->y + stream->stepY * foamBubbles[slot].age;
            placeZ += stream->z + stream->stepZ * foamBubbles[slot].age;
            brightnessUsed = foamBubbles[slot].age < 17 ? 8 : 25 - foamBubbles[slot].age;
            PlaceScaledBillboard((EffectScratchVector *)place, foamBubbles[slot].age * 64 + 0x800, 0);
            foamBubbleBlue = brightnessUsed * 16;
            foamBubbleGreen = foamBubbleBlue;
            foamBubbleRed = foamBubbleGreen;
            foamJetPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&foamBubbleAnimation, battleOrderingTable + 112, 12, foamJetPacketPointer);
        }
    }
}

/* WHAT IT DOES: Draws the swirl of water that lies around the stream of bubbles.
 * HOW: Turns by 128 a frame and gets wider as the stream does. It fades in for 8 frames, fades
 *      out from frame 38 on and ends at 45. Its size along the stream is the distance to the
 *      target.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053FC56 ff7 DrawFoamSwirl */
void DrawFoamSwirl(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    int curUnused[4];
    MovingEffectTask *task;
    int viewMatrix[8];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    foamSwirlModel = GetDrawingOfSet(0, foamJetDrawings);
    task->stepX = -task->frame * 128;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)thisMatrix);
    foamSwirlScaleY = task->valueD;
    foamSwirlScaleZ = (task->stepD + 256) * 0x1a00 >> 8;
    foamSwirlScaleX = foamSwirlScaleZ;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&foamSwirlScaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    foamSwirlFade = foamSwirlBrightness * 16;
    foamJetPacketPointer = DrawEffectModel((ModelDrawRequest *)&foamSwirlModel, battleOrderingTable + 112, 12, foamJetPacketPointer);
    if (battlePaused) {
    } else {
        task->stepD += 8;
        if (task->frame < 8) {
            foamSwirlBrightness++;
        }
        if (task->frame > 37) {
            foamSwirlBrightness--;
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = 0xffff;
        }
    }
}

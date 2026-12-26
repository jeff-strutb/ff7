#include "game.h"

/* WHAT IT DOES: Loads the model and the pictures of the enemy attack that spits out polluted
 *      slime.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the seven files of the folder SPECIAL/OSEN with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the pollution is loaded. */
/* @implements 0x00550C20 ff7 LoadPollutionEffect */
void LoadPollutionEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !pollutionSet) {
        myDrawingCount = 7;
        drawings = pollutionFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/OSEN", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&pollutionSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that spits out polluted slime.
 * HOW: Loads the files, sets the light of the picture before the camera and of the backdrop to
 *      0 and starts the attack.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00550CB0 ff7 StartPollutionEffect */
void StartPollutionEffect(int targets, int attacker)
{
    LoadPollutionEffect();
    pollutionScreenLight = 0;
    pollutionBackdropLight = 0;
    StartPollutionTask(targets, attacker);
}

/* WHAT IT DOES: Starts the task that directs the pollution, with its sound.
 * HOW: Notes the targets, a point on the attacker and the middle of the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00550CDC ff7 StartPollutionTask */
void StartPollutionTask(int targets, int attacker)
{
    int newTask;

    pollutionTargets = targets;
    PlayBattleSoundAtActor(186, attacker, 0);
    newTask = StartEffectTask((int)RunPollutionEffect) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)(newTask + 4));
    GetTargetsCentre(targets, (PointWork *)(newTask + 12));
}

/* WHAT IT DOES: Directs the slime from the attacker to the targets and what follows.
 * HOW: On each of the first 12 frames one lump of slime flies off, with a random turn of its
 *      way across the direction to the targets. Frame 30 starts the picture before the camera
 *      and the backdrop. Frames 31 to 39 show an explosion and a spark on each target; the hits
 *      come on frame 80. Ends on frame 100; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00550D53 ff7 RunPollutionEffect */
void RunPollutionEffect(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int flag;
    s16 thisSideStep[2];
    s16 driftZKept;
    int modelMatrix[4];
    int shift[2];
    int shiftZRoom[2];
    MovingEffectTask *mySlime;
    int spare;
    s16 theActor;
    s16 angle;
    MovingEffectTask *taskUsed;
    int unused;

    taskUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (taskUsed->frame < 12) {
            mySlime = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPollutionSlime)];
            mySlime->x = taskUsed->x;
            mySlime->y = taskUsed->y;
            mySlime->z = taskUsed->z;
            angle = rand() & 0xfff;
            thisSideStep[0] = PsxCos(angle) * 80 >> 12;
            thisSideStep[1] = PsxSin(angle) * 80 >> 12;
            driftZKept = 0;
            angleZ = 0;
            turnAngles[0] = angleZ;
            turnAngles[1] = PsxArcTan(taskUsed->stepX - taskUsed->x, taskUsed->stepZ - taskUsed->z);
            PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
            *(int *)((char *)shiftZRoom + 2) = 0;
            *(int *)((char *)shift + 6) = *(int *)((char *)shiftZRoom + 2);
            *(int *)((char *)shift + 2) = *(int *)((char *)shift + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
            PsxRotTransSV((EffectScratchVector *)thisSideStep, (EffectScratchVector *)thisSideStep, &flag);
            mySlime->stepX = (taskUsed->stepX - taskUsed->x) / 30 + thisSideStep[0];
            mySlime->stepY = (taskUsed->stepY - taskUsed->y) / 30 + thisSideStep[1];
            mySlime->stepZ = (taskUsed->stepZ - taskUsed->z) / 30 + driftZKept;
            mySlime->stepD = 50;
        }
        if (taskUsed->frame > 30 && taskUsed->frame < 40) {
            for (theActor = 0; theActor < 10; theActor++) {
                if (pollutionTargets & 1 << theActor) {
                    mySlime = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPollutionExplosion)];
                    GetActorBonePosition(theActor, battleActorStates[theActor].centerPart, (PointWork *)((int)mySlime + 4));
                    mySlime->x += rand() % 800 - 400;
                    mySlime->y += rand() % 800 - 400;
                    mySlime->z += rand() % 800 - 400;
                    mySlime = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawPollutionSpark)];
                    GetActorBonePosition(theActor, battleActorStates[theActor].centerPart, (PointWork *)((int)mySlime + 4));
                    mySlime->x += rand() % 0x4b0 - 600;
                    mySlime->y += rand() % 0x4b0 - 600;
                    mySlime->z += rand() % 0x4b0 - 600;
                }
            }
        }
        if (taskUsed->frame == 30) {
            mySlime = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPollutionScreenPicture)];
            mySlime->x = 0;
            mySlime->y = 0;
            mySlime->z = 0x7d0;
            mySlime->stepZ = 0;
            mySlime->stepY = 0;
            mySlime->stepX = 0;
        }
        if (taskUsed->frame == 30) {
            mySlime = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPollutionBackdrop)];
        }
        if (taskUsed->frame == 80) {
            for (theActor = 0; theActor < 10; theActor++) {
                if (pollutionTargets & 1 << theActor) {
                    ShowTargetHit(theActor);
                }
            }
        }
        taskUsed->frame++;
        if (taskUsed->frame == 100) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one explosion of slime on a target.
 * HOW: Shows the sprite once, and only in front of the camera; the task ends after its last
 *      frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005511D1 ff7 DrawPollutionExplosion */
void DrawPollutionExplosion(void)
{
    PsxTurnMatrix *placed;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    pollutionExplosionAnimation = GetSecondOfSet(2, pollutionSet);
    pollutionExplosionTexture = GetSpriteOfSet(2, pollutionSet);
    placed = PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    if (placed->transZ > 0) {
        pollutionExplosionFrame = task->frame;
        pollutionPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pollutionExplosionAnimation, battleOrderingTable + 112, 12, pollutionPacketPointer);
    }
    if (!battlePaused && pollutionExplosionAnimation) {
        task->frame++;
        if (task->frame == pollutionExplosionAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark on a target of the pollution.
 * HOW: Shows the sprite once with a shared texture of the battle; the task ends after its last
 *      frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x005512AE ff7 DrawPollutionSpark */
void DrawPollutionSpark(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    pollutionSparkAnimation = GetSecondOfSet(3, pollutionSet);
    pollutionSparkTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    pollutionSparkFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pollutionSparkAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && pollutionSparkAnimation) {
        task->frame++;
        if (task->frame == pollutionSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the polluted picture that turns in front of the camera.
 * HOW: Stands 2000 before the camera and does not depend on the battle. It turns by 16 a frame,
 *      gets lighter for 16 frames and darker after frame 44. Ends on frame 60.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055137F ff7 DrawPollutionScreenPicture */
void DrawPollutionScreenPicture(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    pollutionScreenAnimation = GetSecondOfSet(5, pollutionSet);
    pollutionScreenTexture = GetSpriteOfSet(5, pollutionSet);
    PlacePollutionScreenPicture((PsxShortVector *)((int)task + 4), (EffectScratchVector *)((int)task + 12), 0x1000);
    pollutionScreenBlue = pollutionScreenLight * 6;
    pollutionScreenGreen = pollutionScreenBlue;
    pollutionScreenRed = pollutionScreenGreen;
    pollutionPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pollutionScreenAnimation, battleOrderingTable + 112, 12, pollutionPacketPointer);
    if (battlePaused) {
    } else {
        task->stepZ += 16;
        if (task->frame < 16) {
            pollutionScreenLight++;
        }
        if (task->frame > 44) {
            pollutionScreenLight--;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a picture that stands in the space of the camera.
 * HOW: Builds the turn from the angles, scales it the same in all directions and sets the
 *      place, without the matrix of the camera.
 * Entry: the place, the angles, and the size with 0x1000 for 1.
 * Exit: the matrix, which is also loaded for the next points. */
/* @implements 0x005514AC ff7 PlacePollutionScreenPicture */
int PlacePollutionScreenPicture(PsxShortVector *place, EffectScratchVector *angles, s16 size)
{
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept[2];

    PsxRotMatrixYXZ(angles, (PsxMatrix *)pollutionScreenMatrix);
    scaleZ = size;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)pollutionScreenMatrix, (ScaleWork *)&scaleX);
    pollutionScreenMatrixX = place->x;
    pollutionScreenMatrixY = place->y;
    pollutionScreenMatrixZ = place->z;
    PsxSetRotMatrix((PsxTurnMatrix *)pollutionScreenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)pollutionScreenMatrix);
    return (int)pollutionScreenMatrix;
}

/* WHAT IT DOES: Draws one flying lump of slime with its swaying ribbon.
 * HOW: The ribbon is drawn first with a wave whose place moves on by 256 a frame, also while
 *      the battle is paused; then the sprite on top. Both fade in the last eight of 35 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055152F ff7 DrawPollutionSlime */
void DrawPollutionSlime(void)
{
    s16 theLight;
    PsxTurnMatrix *placed;
    int notUsed;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    pollutionSlimeAnimation = GetSecondOfSet(4, pollutionSet);
    pollutionSlimeTexture = GetSpriteOfSet(4, pollutionSet);
    theLight = ownTask->frame < 27 ? 8 : 35 - ownTask->frame;
    placed = PlaceScaledBillboard((EffectScratchVector *)((int)ownTask + 4), 0x1800, 0);
    UpdateGteMatrices();
    if (placed->transZ > 0) {
        DrawPollutionRibbon(8, ownTask->stepD, 800, theLight * 4);
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)ownTask + 4), 0x1800, 0);
    pollutionSlimeFrame = ownTask->frame % pollutionSlimeAnimation->kind->frameCount;
    pollutionSlimeBlue = theLight * 12;
    pollutionSlimeGreen = pollutionSlimeBlue;
    pollutionSlimeRed = pollutionSlimeGreen;
    pollutionPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pollutionSlimeAnimation, battleOrderingTable + 112, 12, pollutionPacketPointer);
    ownTask->stepD += 256;
    if (battlePaused) {
    } else {
        ownTask->x += ownTask->stepX;
        ownTask->y += ownTask->stepY;
        ownTask->z += ownTask->stepZ;
        ownTask->frame++;
        if (ownTask->frame == 35) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a square picture as eight strips that sway like a wave.
 * HOW: Each strip has its left and right edges moved by the sine of its place in the wave, so
 *      that the strips join. The corners go from -63 to 63 and are then taken eight times as
 *      large. A strip behind the camera is left out. The flag for blending is set in the first
 *      packet before its colour word is written, which already holds it.
 * Entry: how far the wave goes, where it starts, how much it moves on per strip, and the
 *        brightness.
 * Exit: the packet pointer of the pollution is set. */
/* @implements 0x005516E8 ff7 DrawPollutionRibbon */
void DrawPollutionRibbon(s16 swing, s16 phase, s16 phaseStep, s16 brightness)
{
    DrawingList *drawing;
    int flag;
    int depthKept;
    s16 onePaletteWord;
    PsxTexturedQuad *myPacket;
    s16 cornerD[2];
    s16 cornerDZNow;
    s16 lowLeft[2];
    s16 theCornerCZ;
    s16 theStrip;
    s16 cornerB[2];
    s16 curCornerBZ;
    s16 theCornerA[2];
    s16 topLeftZ;
    int colourWord;
    s16 pageNow;
    s16 thisLowShift;
    int interpolation;
    s16 topShift;

    colourWord = brightness << 16 | 0x2e000000 | brightness * 256 | brightness;
    pageNow = 0;
    onePaletteWord = 0x78c8;
    myPacket = (PsxTexturedQuad *)GetPrimitiveBuffer();
    *(u8 *)((char *)myPacket + 7) |= 2;
    for (theStrip = 0; theStrip < 8; theStrip++) {
        topShift = PsxSin(phase + theStrip * phaseStep) * swing >> 12;
        thisLowShift = PsxSin(phase + (theStrip + 1) * phaseStep) * swing >> 12;
        theCornerA[0] = topShift - 63;
        cornerB[0] = topShift + 63;
        lowLeft[0] = thisLowShift - 63;
        cornerD[0] = thisLowShift + 63;
        cornerB[1] = theStrip * 127 / 8 - 63;
        theCornerA[1] = cornerB[1];
        cornerD[1] = (theStrip + 1) * 127 / 8 - 63;
        lowLeft[1] = cornerD[1];
        theCornerA[0] <<= 3;
        cornerB[0] <<= 3;
        lowLeft[0] <<= 3;
        cornerD[0] <<= 3;
        theCornerA[1] <<= 3;
        cornerB[1] <<= 3;
        lowLeft[1] <<= 3;
        cornerD[1] <<= 3;
        cornerDZNow = 0;
        theCornerCZ = cornerDZNow;
        curCornerBZ = theCornerCZ;
        topLeftZ = curCornerBZ;
        depthKept = PsxRotAverage4Again((QuadCorners *)theCornerA, (SmokeEffectTask *)cornerB, (TrailEdge *)lowLeft, (SmokeEffectTask *)cornerD, (int)&interpolation, &flag);
        if (depthKept > 0) {
            myPacket->tag = 0x9000000;
            myPacket->colour = colourWord;
            myPacket->u2 = 128;
            myPacket->u0 = 128;
            myPacket->u3 = 255;
            myPacket->u1 = 255;
            myPacket->v1 = theStrip * 127 / 8;
            myPacket->v0 = myPacket->v1;
            myPacket->v3 = (theStrip + 1) * 127 / 8;
            myPacket->v2 = myPacket->v3;
            myPacket->texturePage = pageNow;
            myPacket->palette = onePaletteWord;
            drawing = GetSpriteOfSet(6, pollutionSet);
            if (drawing) {
                SetPrimitiveSprite(11, 1, (int)drawing);
            }
            DrawPsxPrimitive((PsxPacket *)myPacket);
        }
    }
    pollutionPacketPointer = (PsxTexturedPacket *)myPacket;
}

/* WHAT IT DOES: Draws the polluted light behind the battle.
 * HOW: The model stands 8000 before the camera and is not moved with the battle. It turns
 *      slowly and gets taller. Its brightness goes up for eight frames and down after frame 42.
 *      Ends on frame 50.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055198C ff7 DrawPollutionBackdrop */
void DrawPollutionBackdrop(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    int thisUnused[2];
    EffectTask *ownTaskHeld;
    int unused[10];

    ownTaskHeld = &effectTasks[currentEffectTask];
    pollutionBackdropModel = GetDrawingOfSet(0, pollutionSet);
    pollutionBackdropHeight = ownTaskHeld->frame * 300 + 0x2000;
    turnAngles[0] = 0x420;
    turnAngles[1] = ownTaskHeld->frame * 16;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)pollutionBackdropScale);
    *(int *)((char *)shift + 2) = 0;
    *(int *)((char *)shift + 6) = -400;
    *(int *)((char *)curShiftZ + 2) = 0x1f40;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    pollutionBackdropFade = pollutionBackdropLight * 16;
    pollutionPacketPointer = DrawEffectModel((ModelDrawRequest *)&pollutionBackdropModel, battleOrderingTable + 112, 12, pollutionPacketPointer);
    if (battlePaused) {
    } else {
        if (ownTaskHeld->frame < 8) {
            pollutionBackdropLight++;
        }
        if (ownTaskHeld->frame > 42) {
            pollutionBackdropLight--;
        }
        ownTaskHeld->frame++;
        if (ownTaskHeld->frame == 50) {
            ownTaskHeld->state = 0xffff;
        }
    }
}

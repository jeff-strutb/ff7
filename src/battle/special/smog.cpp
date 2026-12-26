#include "game.h"

/* WHAT IT DOES: Loads the pictures of the enemy attack that blows smog at the target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the ten files of the folder SPECIAL/SMOG with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the smog is loaded. */
/* @implements 0x00540A80 ff7 LoadSmogEffect */
void LoadSmogEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !smogSet) {
        myDrawingCount = 10;
        drawings = smogFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SMOG", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&smogSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that blows smog at the target.
 * HOW: Loads the pictures and starts the attack.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00540B10 ff7 StartSmogEffect */
void StartSmogEffect(int targets, int attacker)
{
    LoadSmogEffect();
    StartSmogOnTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the smog for every target, with its sound.
 * HOW: Starts one attack for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00540B2A ff7 StartSmogOnTargets */
void StartSmogOnTargets(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartSmogOnTarget);
    PlayBattleSoundAtActor(138, attacker, 64);
}

/* WHAT IT DOES: Starts the smog for one target.
 * HOW: Notes a point on the attacker and the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00540B5A ff7 StartSmogOnTarget */
void StartSmogOnTarget(int target, int attacker)
{
    ShownEffectTask *newTask;

    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunSmogEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)newTask + 12));
    newTask->valueD = target;
}

/* WHAT IT DOES: Directs the smog from the attacker to the hit.
 * HOW: Frame 0 starts six puffs in a row before the attacker, 300 apart, that fly towards the
 *      target. Frame 8 shows one burst and four explosions at the target and blows twelve
 *      swaying clouds out in random directions. Frames 9 to 27 show two electric sparks a
 *      frame. Frame 25 shows the hit. Ends on frame 30; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00540BD0 ff7 RunSmogEffect */
void RunSmogEffect(void)
{
    int ownUnused;
    s16 step[2];
    s16 stepLength;
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 ownWay[2];
    s16 wayZ;
    MovingEffectTask *ownTask;
    int unused;
    int theTurnMatrix[9];

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            ownWay[0] = ownTask->stepX - ownTask->x;
            ownWay[1] = ownTask->stepY - ownTask->y;
            wayZ = ownTask->stepZ - ownTask->z;
            BuildDirectionMatrix((PsxMatrix *)ownWay, (PsxMatrix *)theTurnMatrix);
            step[0] = 0;
            step[1] = 0;
            stepLength = 300;
            PsxApplyMatrixSV((PsxMatrix *)theTurnMatrix, (EffectScratchVector *)step, (PointWork *)step);
            for (i = 0; i < 6; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSmogPuff)];
                child->stepX = ownWay[0] / 14;
                child->stepY = ownWay[1] / 14;
                child->stepZ = wayZ / 14;
                child->x = ownTask->x + step[0] * (6 - i);
                child->y = ownTask->y + step[1] * (6 - i);
                child->z = ownTask->z + stepLength * (6 - i);
                child->valueC = i;
            }
        }
        if (ownTask->frame == 8) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSmogBurst)];
            child->x = ownTask->stepX + rand() % 600 + (-300);
            child->y = ownTask->stepY + rand() % 600 + (-300);
            child->z = ownTask->stepZ + rand() % 600 + (-300);
            child->stepC = 1;
            for (i = 0; i < 4; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSmogBurst)];
                child->x = ownTask->stepX + rand() % 0x4b0 + (-600);
                child->y = ownTask->stepY + rand() % 0x4b0 + (-600);
                child->z = ownTask->stepZ + rand() % 0x4b0 + (-600);
                child->stepC = 0;
            }
            for (i = 0; i < 12; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSmogCloud)];
                child->x = ownTask->stepX;
                child->y = ownTask->stepY;
                child->z = ownTask->stepZ;
                step[0] = 0;
                step[1] = 0;
                stepLength = 200;
                ownWay[0] = rand() % 0x1000;
                ownWay[1] = rand() % 0x1000;
                wayZ = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)ownWay, (PsxMatrix *)theTurnMatrix);
                PsxApplyMatrixSV((PsxMatrix *)theTurnMatrix, (EffectScratchVector *)step, (PointWork *)((int)child + 12));
                child->stepC = 0;
            }
        }
        if (ownTask->frame > 8 && ownTask->frame < 28) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSmogBurst)];
            child->x = ownTask->stepX + rand() % 1000 + (-500);
            child->y = ownTask->stepY + rand() % 1000 + (-500);
            child->z = ownTask->stepZ + rand() % 1000 + (-500);
            child->stepC = 6;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSmogBurst)];
            child->x = ownTask->stepX + rand() % 1000 + (-500);
            child->y = ownTask->stepY + rand() % 1000 + (-500);
            child->z = ownTask->stepZ + rand() % 1000 + (-500);
            child->stepC = rand() % 4 + 2;
        }
        if (ownTask->frame == 25) {
            ShowTargetHit(ownTask->valueD);
        }
        ownTask->frame++;
        if (ownTask->frame == 30) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one burst, explosion or spark at the target of the smog.
 * HOW: The kind picks one of seven sprites and its size; the last kind uses a shared texture of
 *      the battle. The task ends after the last frame of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00541123 ff7 DrawSmogBurst */
void DrawSmogBurst(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), smogBurstSizes[task->stepC], 0);
    smogBurstFrame = task->frame;
    smogBurstAnimation = GetSecondOfSet(smogBurstSprites[task->stepC], smogSet);
    if (task->stepC != 6) {
        smogBurstTexture = GetSpriteOfSet(smogBurstSprites[task->stepC], smogSet);
    } else {
        smogBurstTexture = GetBattleTexture(3, battleResources);
    }
    smogPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&smogBurstAnimation, battleOrderingTable + 112, 12, smogPacketPointer);
    if (!battlePaused && smogBurstAnimation) {
        task->frame++;
        if (task->frame == smogBurstAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one swaying cloud of smog that is blown out of the target.
 * HOW: The cloud loses an eighth of its speed and gets darker by six on every frame. The wave
 *      in it runs on even while the battle is paused. Ends after 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054123C ff7 DrawSmogCloud */
void DrawSmogCloud(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    UpdateGteMatrices();
    DrawSmogRibbon(8, task->stepC, 800, 120 - task->frame * 6);
    task->stepC += 256;
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepX -= task->stepX / 8;
        task->stepY -= task->stepY / 8;
        task->stepZ -= task->stepZ / 8;
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a square picture as eight strips that sway like a wave.
 * HOW: Each strip has its left and right edges moved by the sine of its place in the wave, so
 *      that the strips join. The corners go from -64 to 64 and are then taken eight times as
 *      large. A strip behind the camera is left out. The flag for blending is set in the first
 *      packet before its colour word is written, which already holds it.
 * Entry: how far the wave goes, where it starts, how much it moves on per strip, and the
 *        brightness.
 * Exit: the packet pointer of the smog is set. */
/* @implements 0x00541386 ff7 DrawSmogRibbon */
void DrawSmogRibbon(s16 swing, s16 phase, s16 phaseStep, s16 brightness)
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
    myPacket->tag = myPacket->tag & 0xffffff | 0x9000000;
    *(u8 *)((char *)myPacket + 7) = 44;
    drawing = GetSpriteOfSet(9, smogSet);
    if (drawing) {
        SetPrimitiveSprite(11, 1, (int)drawing);
    }
    for (theStrip = 0; theStrip < 8; theStrip++) {
        topShift = PsxSin(phase + theStrip * phaseStep) * swing >> 12;
        thisLowShift = PsxSin(phase + (theStrip + 1) * phaseStep) * swing >> 12;
        theCornerA[0] = topShift - 64;
        cornerB[0] = topShift + 64;
        lowLeft[0] = thisLowShift - 64;
        cornerD[0] = thisLowShift + 64;
        cornerB[1] = theStrip * 128 / 8 - 64;
        theCornerA[1] = cornerB[1];
        cornerD[1] = (theStrip + 1) * 128 / 8 - 64;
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
            myPacket->u2 = 0;
            myPacket->u0 = 0;
            myPacket->u3 = 128;
            myPacket->u1 = 128;
            myPacket->v1 = theStrip * 128 / 8;
            myPacket->v0 = myPacket->v1;
            myPacket->v3 = (theStrip + 1) * 128 / 8;
            myPacket->v2 = myPacket->v3;
            myPacket->texturePage = pageNow;
            myPacket->palette = onePaletteWord;
            DrawPsxPrimitive((PsxPacket *)myPacket);
        }
    }
    smogPacketPointer = (PsxTexturedPacket *)myPacket;
}

/* WHAT IT DOES: Draws one puff of smog on its way to the target.
 * HOW: Its place in the row gives its size. The puff gets darker by four a frame and ends after
 *      eight frames, before it reaches the target.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00541649 ff7 DrawSmogPuff */
void DrawSmogPuff(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    smogPuffAnimation = GetSecondOfSet(0, smogSet);
    smogPuffTexture = GetSpriteOfSet(0, smogSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), smogPuffSizes[task->valueC] * 6 >> 2, 0);
    smogPuffBlue = 128 - task->frame * 4;
    smogPuffGreen = smogPuffBlue;
    smogPuffRed = smogPuffGreen;
    smogPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&smogPuffAnimation, battleOrderingTable + 112, 12, smogPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 8) {
            task->state = 0xffff;
        }
    }
}

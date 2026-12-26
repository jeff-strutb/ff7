#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      MISAIRU, missile, unless they are there already.
 * HOW: Asks for the 4 files of the folder SPECIAL/MISAIRU with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x005556D0 ff7 LoadMisairuDrawings */
void LoadMisairuDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !misairuSet) {
        fileCount = 4;
        drawings = misairuFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/MISAIRU", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&misairuSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that fires a missile at its target. The
 *      game's name for its files is MISAIRU, missile.
 * HOW: Loads the drawings, sets the place for the drawing packets and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00555760 ff7 StartMisairuEffect */
void StartMisairuEffect(int targets, int attacker)
{
    LoadMisairuDrawings();
    misairuPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    StartMisairuTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Misairu attack on all its targets.
 * HOW: Starts the effect on each target with 4 frames between them and plays sound 130 where
 *      the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00555784 ff7 StartMisairuTargets */
void StartMisairuTargets(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartMisairuOnTarget);
    PlayBattleSoundAtActor(130, attacker, 64);
}

/* WHAT IT DOES: Starts the missile of the Misairu attack for one target.
 * HOW: The task gets the place of the attacker's tenth attach part, the middle of the target
 *      and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005557B4 ff7 StartMisairuOnTarget */
void StartMisairuOnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunMisairu)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
}

/* WHAT IT DOES: Runs the Misairu attack on one target frame by frame.
 * HOW: Frame 0 fires the missile with a fifteenth of the way as its step. The target is hit on
 *      frame 20, and from frame 21 to 23 two blasts a frame appear round it. Ends after 40
 *      frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055582A ff7 RunMisairu */
void RunMisairu(void)
{
    int curUnused[11];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    int spare[2];
    MovingEffectTask *current;
    int unused[4];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMisairuMissile)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->valueC = PsxArcTan(current->stepX - current->x, current->stepZ - current->z);
            child->stepX = (current->stepX - current->x) / 15;
            child->stepY = (current->stepY - current->y) / 15;
            child->stepZ = (current->stepZ - current->z) / 15;
            child->stepD = 50;
        }
        if (current->frame == 20) {
            ShowTargetHit(current->target);
        }
        if (current->frame > 20 && current->frame < 24) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMisairuBlast)];
                GetActorBonePosition(current->target, battleActorStates[current->target].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 1000 - 500;
                child->y += rand() % 1000 - 500;
                child->z += rand() % 1000 - 500;
            }
        }
        current->frame++;
        if (current->frame == 40) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one blast at the target of the Misairu attack.
 * HOW: The picture faces the camera at twice its size and ends after the last frame. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00555A7F ff7 DrawMisairuBlast */
void DrawMisairuBlast(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    misairuBlastSprite = GetSecondOfSet(3, misairuSet);
    misairuBlastTexture = GetSpriteOfSet(3, misairuSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    misairuBlastFrame = task->frame;
    misairuPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&misairuBlastSprite, battleOrderingTable + 112, 12, misairuPacketPointer);
    if (!battlePaused && misairuBlastSprite) {
        task->frame++;
        if (task->frame >= misairuBlastSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the missile of the Misairu attack with its flame and moves it on.
 * HOW: The flame sits 100 behind the missile. For 6 frames the missile flies at a quarter of
 *      its speed and drops, then it flies at full speed and draws a trail of 12 pictures behind
 *      it that flickers in length. Ten orange dots are drawn round the tail each frame. Ends
 *      after 20 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00555B50 ff7 DrawMisairuMissile */
void DrawMisairuMissile(void)
{
    int projectionFlagsKept;
    s16 ownTurn[2];
    s16 myTurnZ;
    s16 flamePlace[2];
    s16 tailZHere;
    PsxPacket *packet;
    int oneDepth;
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int notUsed;
    s16 i;
    int thisDepthCue;
    s16 trailStepX;
    s16 trailStepZ;
    MovingEffectTask *curMissile;
    int unused;
    int curViewMatrix[9];
    s16 placeSpace[2];
    s16 pointZ;

    curMissile = (MovingEffectTask *)&effectTasks[currentEffectTask];
    misairuMissileModel = GetDrawingOfSet(0, misairuSet);
    misairuFlameSprite = GetSecondOfSet(1, misairuSet);
    misairuFlameTexture = GetSpriteOfSet(1, misairuSet);
    misairuTrailSprite = GetSecondOfSet(2, misairuSet);
    misairuTrailTexture = GetSpriteOfSet(2, misairuSet);
    ownTurn[0] = 0xfc00;
    ownTurn[1] = 0xfc00;
    myTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)ownTurn, (PsxTurnMatrix *)turnMatrix);
    PsxRotMatrixY(curMissile->valueC, (PsxMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)misairuMissileScale);
    *(int *)((char *)shiftXY + 2) = curMissile->x;
    *(int *)((char *)shiftXY + 6) = curMissile->y;
    *(int *)((char *)shiftDepth + 2) = curMissile->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    PsxSetFarColour(0, 0, 0);
    misairuPacketPointer = DrawEffectModel((ModelDrawRequest *)&misairuMissileModel, battleOrderingTable + 112, 12, misairuPacketPointer);
    ownTurn[1] = curMissile->valueC;
    myTurnZ = 0;
    ownTurn[0] = myTurnZ;
    flamePlace[1] = 0;
    flamePlace[0] = flamePlace[1];
    tailZHere = 0xff9c;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = curMissile->x;
    *(int *)((char *)shiftXY + 6) = curMissile->y;
    *(int *)((char *)shiftDepth + 2) = curMissile->z;
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    PsxRotTransSV((EffectScratchVector *)flamePlace, (EffectScratchVector *)flamePlace, &projectionFlagsKept);
    PlaceScaledBillboard((EffectScratchVector *)flamePlace, 0x2000, 0);
    misairuFlameFrame = curMissile->frame % misairuFlameSprite->kind->frameCount;
    misairuPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&misairuFlameSprite, battleOrderingTable + 112, 12, misairuPacketPointer);
    if (curMissile->frame >= 6) {
        placeSpace[0] = flamePlace[0];
        placeSpace[1] = flamePlace[1];
        pointZ = tailZHere;
        trailStepX = -PsxSin(curMissile->valueC) * (curMissile->frame % 2 * 80 + 80) >> 12;
        trailStepZ = -PsxCos(curMissile->valueC) * (curMissile->frame % 2 * 80 + 80) >> 12;
        for (i = 0; i < 12; i++) {
            PlaceScaledBillboard((EffectScratchVector *)placeSpace, 0x2000, 0);
            misairuTrailFrame = i >> 1;
            misairuPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&misairuTrailSprite, battleOrderingTable + 112, 12, misairuPacketPointer);
            placeSpace[0] += trailStepX;
            pointZ += trailStepZ;
        }
    }
    if (battlePaused) {
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        for (i = 0; i < 10; i++) {
            placeSpace[0] = flamePlace[0] + rand() % 400 + (-200);
            placeSpace[1] = flamePlace[1] + rand() % 400 + (-200);
            pointZ = tailZHere + rand() % 400 + (-200);
            packet = (PsxPacket *)misairuPacketPointer;
            packet->tag = packet->tag & 0xffffff | 0x2000000;
            packet->code = 104;
            packet->code = 106;
            oneDepth = PsxTransformCorner0((ScratchCorners *)placeSpace, (int)&thisDepthCue, &projectionFlagsKept);
            if (oneDepth > 0) {
                packet->red = 128;
                packet->green = 64;
                packet->blue = 32;
                DrawPsxPrimitive(packet);
            }
        }
        if (curMissile->frame < 6) {
            curMissile->x += curMissile->stepX >> 2;
            curMissile->y += (curMissile->stepY >> 2) + curMissile->stepD;
            curMissile->z += curMissile->stepZ >> 2;
            curMissile->stepD -= 5;
        }
        if (curMissile->frame >= 6) {
            curMissile->x += curMissile->stepX;
            curMissile->y += curMissile->stepY - 10;
            curMissile->z += curMissile->stepZ;
        }
        curMissile->frame++;
        if (curMissile->frame == 20) {
            curMissile->state = 0xffff;
        }
    }
}

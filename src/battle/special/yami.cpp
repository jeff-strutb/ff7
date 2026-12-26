#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attack Confu Missile.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for ten models and four sprites of the folder special/yami with keep kind 0: the missile
 *      in ten forms, its jet, its smoke, an explosion and the mark of a hit.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x0052F0E0 ff7 LoadConfuMissileEffect */
void LoadConfuMissileEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !confuMissileSet) {
        myDrawingCount = 14;
        drawings = confuMissileFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/yami", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&confuMissileSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Confu Missile of the Rocket Launcher.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052F170 ff7 StartConfuMissileEffect */
void StartConfuMissileEffect(int targets, int user)
{
    LoadConfuMissileEffect();
    StartConfuMissileOnTargets(targets, user);
}

/* WHAT IT DOES: Starts a missile for each target and plays the sound.
 * HOW: The targets follow each other after four frames. The sound comes from the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052F18A ff7 StartConfuMissileOnTargets */
void StartConfuMissileOnTargets(int targets, int user)
{
    ForEachTarget(targets, user, 4, (int)FireConfuMissileAtTarget);
    PlayBattleSoundAtActor(130, user, 64);
}

/* WHAT IT DOES: Starts the missile at one target.
 * HOW: Notes the tenth attach part of the attacker and the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052F1BA ff7 FireConfuMissileAtTarget */
void FireConfuMissileAtTarget(int targetArg, int user)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunConfuMissile)];
    GetActorBonePosition(user, battleActorStates[user].attachPart9, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the attack on one target: the missile, the explosions and the hit.
 * HOW: On the first frame the missile starts; it points at the target and is given a fifteenth
 *      of the way for a frame. On frame 33 three hit marks appear within 500 units of the
 *      target. On frame 35 sixteen explosions fly off it all around, 60 units a frame, and the
 *      target shows its hit with its sound. Ends on frame 45. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052F230 ff7 RunConfuMissile */
void RunConfuMissile(void)
{
    int ownUnused[2];
    int projectionFlagsKept;
    s16 outwardRoom[2];
    s16 outwardZ;
    int turnMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    MovingEffectTask *child;
    int curUnused;
    s16 curI;
    s16 rotation[2];
    s16 angleZ;
    MovingEffectTask *task;
    int spare;
    s16 angle;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFlyingConfuMissile)];
            child->x = task->x;
            child->y = task->y;
            child->z = task->z;
            child->valueC = PsxArcTan(task->stepX - task->x, task->stepZ - task->z);
            child->stepX = (task->stepX - task->x) / 15;
            child->stepY = (task->stepY - task->y) / 15;
            child->stepZ = (task->stepZ - task->z) / 15;
            child->stepD = 20;
        }
        if (task->frame == 35) {
            for (curI = 0; curI < 16; curI++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawConfuMissileExplosion)];
                child->x = task->stepX;
                child->y = task->stepY;
                child->z = task->stepZ;
                angle = rand() % 0x1000;
                outwardRoom[0] = PsxCos(angle) * 60 >> 12;
                outwardRoom[1] = PsxSin(angle) * 60 >> 12;
                outwardZ = 0;
                angleZ = 0;
                rotation[0] = angleZ;
                rotation[1] = curI * 256;
                PsxRotMatrixYXZ((EffectScratchVector *)rotation, (PsxMatrix *)turnMatrix);
                *(int *)((char *)shiftZBuffer + 2) = 0;
                *(int *)((char *)shiftXY + 6) = *(int *)((char *)shiftZBuffer + 2);
                *(int *)((char *)shiftXY + 2) = *(int *)((char *)shiftXY + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
                PsxRotTransSV((EffectScratchVector *)outwardRoom, (EffectScratchVector *)((int)child + 12), &projectionFlagsKept);
                child->valueD = rand() % 0x1000;
            }
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(250, task->target, 64);
        }
        if (task->frame == 33) {
            for (curI = 0; curI < 3; curI++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawConfuMissileHitMark)];
                GetActorBonePosition(task->target, battleActorStates[task->target].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 1000 - 500;
                child->y += rand() % 1000 - 500;
                child->z += rand() % 1000 - 500;
            }
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one hit mark on the target.
 * HOW: A sprite that faces the camera at twice its size. It ends after its last picture.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052F5CC ff7 DrawConfuMissileHitMark */
void DrawConfuMissileHitMark(void)
{
    int notUsed;
    EffectTask *mark;

    mark = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)mark + 4), 0x2000, 0);
    confuMissileHitMarkFrame = mark->frame;
    confuMissileHitMarkTexture = GetSpriteOfSet(13, confuMissileSet);
    confuMissileHitMarkAnimation = GetSecondOfSet(13, confuMissileSet);
    confuMissilePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&confuMissileHitMarkAnimation, battleOrderingTable + 112, 12, confuMissilePacketPointer);
    if (!battlePaused) {
        mark->frame++;
        if (mark->frame == confuMissileHitMarkAnimation->kind->frameCount) {
            mark->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one explosion that flies off the target.
 * HOW: A sprite that faces the camera at four times its size, drawn only while it is in front
 *      of the camera. It moves by its speed and ends after its last picture. Nothing moves
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052F695 ff7 DrawConfuMissileExplosion */
void DrawConfuMissileExplosion(void)
{
    PsxTurnMatrix *matrix;
    int curUnused;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    confuMissileExplosionFrame = task->frame;
    if (matrix->transZ > 0) {
        confuMissileExplosionTexture = GetSpriteOfSet(12, confuMissileSet);
        confuMissileExplosionAnimation = GetSecondOfSet(12, confuMissileSet);
        confuMissilePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&confuMissileExplosionAnimation, battleOrderingTable + 112, 12, confuMissilePacketPointer);
    }
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == confuMissileExplosionAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the missile with its jet and its sparks.
 * HOW: For 20 frames it drifts at an eighth of its speed while it sinks by 210 units, ever more
 *      slowly; from frame 10 on it takes a new form each frame until the last of ten. Then it
 *      flies at full speed, 10 units a frame higher, and ends on frame 33. The jet is drawn 100
 *      units behind it. In the fast flight twelve puffs of smoke are to stand in a row behind
 *      it, but their animation and texture are written into the request of the jet by mistake,
 *      so the request that is drawn has none. Ten dots a frame are strewn around the jet.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052F7A7 ff7 RunFlyingConfuMissile */
void RunFlyingConfuMissile(void)
{
    int projectionFlagsKept;
    s16 turns[2];
    s16 turnZHeld;
    s16 behind[2];
    s16 behindZ;
    PsxPacket *dotPacket;
    int theDepth;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    s16 modelForm;
    int unused;
    s16 puff;
    int corner;
    s16 puffStepX;
    s16 theStepZ;
    MovingEffectTask *oneTask;
    int spareVar;
    int cameraViewUsed[8];
    int packetSpaceStore[4];
    s16 strewnPlace[2];
    s16 puffZLocal;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0xfc00;
    turns[1] = 0xfc00;
    turnZHeld = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrix);
    PsxRotMatrixY(oneTask->valueC, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)confuMissileScale);
    *(int *)((char *)placeXY + 2) = oneTask->x;
    *(int *)((char *)placeXY + 6) = oneTask->y;
    *(int *)((char *)placeZ + 2) = oneTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)cameraViewUsed);
    PsxSetRotMatrix((PsxTurnMatrix *)cameraViewUsed);
    PsxSetTransMatrix((PsxMatrixNode *)cameraViewUsed);
    if (oneTask->frame < 10) {
        modelForm = 0;
    } else if (oneTask->frame >= 19) {
        modelForm = 9;
    } else {
        modelForm = oneTask->frame - 10;
    }
    confuMissileModelRequest = GetDrawingOfSet(confuMissileModels[modelForm], confuMissileSet);
    PsxSetFarColour(0, 0, 0);
    confuMissilePacketPointer = DrawEffectModel((ModelDrawRequest *)&confuMissileModelRequest, battleOrderingTable + 112, 12, confuMissilePacketPointer);
    turns[1] = oneTask->valueC;
    turnZHeld = 0;
    turns[0] = turnZHeld;
    behind[1] = 0;
    behind[0] = behind[1];
    behindZ = 0xff9c;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = oneTask->x;
    *(int *)((char *)placeXY + 6) = oneTask->y;
    *(int *)((char *)placeZ + 2) = oneTask->z;
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxRotTransSV((EffectScratchVector *)behind, (EffectScratchVector *)behind, &projectionFlagsKept);
    PlaceScaledBillboard((EffectScratchVector *)behind, 0x2000, 0);
    confuMissileJetTexture = GetSpriteOfSet(10, confuMissileSet);
    confuMissileJetAnimation = GetSecondOfSet(10, confuMissileSet);
    confuMissileJetFrame = oneTask->frame % confuMissileJetAnimation->kind->frameCount;
    confuMissilePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&confuMissileJetAnimation, battleOrderingTable + 112, 12, confuMissilePacketPointer);
    if (oneTask->frame >= 20) {
        strewnPlace[0] = behind[0];
        strewnPlace[1] = behind[1];
        puffZLocal = behindZ;
        puffStepX = -PsxSin(oneTask->valueC) * (oneTask->frame % 2 * 100 + 100) >> 12;
        theStepZ = -PsxCos(oneTask->valueC) * (oneTask->frame % 2 * 100 + 100) >> 12;
        for (puff = 0; puff < 12; puff++) {
            PlaceScaledBillboard((EffectScratchVector *)strewnPlace, 0x2000, 0);
            confuMissileSmokeFrame = puff >> 1;
            confuMissileJetTexture = GetSpriteOfSet(11, confuMissileSet);
            confuMissileJetAnimation = GetSecondOfSet(11, confuMissileSet);
            confuMissilePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)confuMissileSmokeRequest, battleOrderingTable + 112, 12, confuMissilePacketPointer);
            strewnPlace[0] += puffStepX;
            puffZLocal += theStepZ;
        }
    }
    if (battlePaused) {
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        for (puff = 0; puff < 10; puff++) {
            strewnPlace[0] = behind[0] + rand() % 400 + (-200);
            strewnPlace[1] = behind[1] + rand() % 400 + (-200);
            puffZLocal = behindZ + rand() % 400 + (-200);
            dotPacket = (PsxPacket *)packetSpaceStore;
            dotPacket->tag = dotPacket->tag & 0xffffff | 0x2000000;
            dotPacket->code = 104;
            dotPacket->code = 106;
            theDepth = PsxTransformCorner0((ScratchCorners *)strewnPlace, (int)&corner, &projectionFlagsKept);
            if (theDepth > 0) {
                dotPacket->red = 128;
                dotPacket->green = 64;
                dotPacket->blue = 32;
                DrawPsxPrimitive(dotPacket);
            }
        }
        if (oneTask->frame < 20) {
            oneTask->x += oneTask->stepX >> 3;
            oneTask->y += (oneTask->stepY >> 3) + oneTask->stepD;
            oneTask->z += oneTask->stepZ >> 3;
            oneTask->stepD--;
        }
        if (oneTask->frame >= 20) {
            oneTask->x += oneTask->stepX;
            oneTask->y += oneTask->stepY - 10;
            oneTask->z += oneTask->stepZ;
        }
        oneTask->frame++;
        if (oneTask->frame == 33) {
            oneTask->state = 0xffff;
        }
    }
}

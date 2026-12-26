#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attacks Fascination, Bewildered and L2
 *      Confu.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for eight models and five sprites of the folder special/yuwaku with keep kind 0: the
 *      halo of the heart, the heart in seven forms, four kinds of glitter and the mark of a
 *      hit.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x00557950 ff7 LoadFascinationEffect */
void LoadFascinationEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !fascinationSet) {
        myDrawingCount = 13;
        drawings = fascinationFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/yuwaku", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&fascinationSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attacks Fascination of Snow, the Jemnezmy and the
 *      Pollensalta, Bewildered of Elena and L2 Confu of the Hippogriff.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005579E0 ff7 StartFascinationEffect */
void StartFascinationEffect(int targets, int user)
{
    LoadFascinationEffect();
    StartFascinationOnTargets(targets, user);
}

/* WHAT IT DOES: Starts a heart for each target, with the sound, and makes the stage violet.
 * HOW: A task that ends the effect starts first. The targets follow each other after four
 *      frames. The stage goes to violet over 10 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005579FA ff7 StartFascinationOnTargets */
void StartFascinationOnTargets(int targets, int user)
{
    StartEffectTask((int)EndFascinationEffect);
    ForEachTarget(targets, user, 4, (int)StartFascinationAtTarget);
    PlayBattleSoundAtActor(125, user, 64);
    stageColourRed = 64;
    stageColourGreen = 32;
    stageColourBlue = 96;
    FadeStageBrightness(0x1000, 10);
}

/* WHAT IT DOES: Waits for the end of the effect and gives the stage its light back.
 * HOW: The frame number only flips between 0 and 1. When no other effect task is left, it gives
 *      the stage its light back over 10 frames and ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00557A58 ff7 EndFascinationEffect */
void EndFascinationEffect(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->frame ^= 1;
    if (effectTaskCount <= 1) {
        FadeStageBrightness(0, 10);
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Starts the heart for one target.
 * HOW: Notes the middle of the attacker, the middle of the target and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00557AA4 ff7 StartFascinationAtTarget */
void StartFascinationAtTarget(int targetArg, int user)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunFascination)];
    GetActorBonePosition(user, battleActorStates[user].centerPart, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the attack on one target: the heart, the hit and its marks.
 * HOW: On the first frame the heart starts over the attacker, 1600 units above the ground, and
 *      is given a twentieth of the way to the target for a frame. On frame 40 sixteen marks fly
 *      off the target in all directions, and the target shows its hit. A level goes up for 8
 *      frames and down again after frame 52, but nothing reads it. Ends on frame 60. Halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00557B1A ff7 RunFascination */
void RunFascination(void)
{
    s16 turns[2];
    s16 angleZ;
    int curUnused;
    int matrix[8];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 push[2];
    s16 myPushZ;
    MovingEffectTask *spell;
    int unused[4];

    spell = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!spell->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFascinationHeart)];
            child->x = spell->x;
            child->y = spell->y;
            child->z = spell->z;
            child->stepD = 0;
            child->stepC = 0;
            child->valueD = 0x1000;
            child->valueC = PsxArcTan(spell->stepX - spell->x, spell->stepZ - spell->z);
            child->y = 0xf9c0;
            child->stepX = (spell->stepX - spell->x) / 20;
            child->stepY = 0;
            child->stepZ = (spell->stepZ - spell->z) / 20;
        }
        if (spell->frame == 40) {
            for (i = 0; i < 16; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFascinationHitMark)];
                GetActorBonePosition(spell->target, battleActorStates[spell->target].centerPart, (PointWork *)((int)child + 4));
                push[0] = 0;
                push[1] = 0;
                myPushZ = 80;
                turns[0] = i * 256;
                turns[1] = rand();
                angleZ = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
                PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)push, (PointWork *)((int)child + 12));
                child->x += child->stepX * 4;
                child->y += child->stepY * 4;
                child->z += child->stepZ * 4;
            }
            ShowTargetHit(spell->target);
        }
        if (spell->frame < 8) {
            fascinationUnusedLevel += 6;
        }
        if (spell->frame > 52) {
            fascinationUnusedLevel -= 6;
        }
        spell->frame++;
        if (spell->frame == 60) {
            spell->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one mark that flies off the target.
 * HOW: A sprite in its normal size that faces the camera. It loses an eighth of its speed each
 *      frame and ends after its last picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00557DC8 ff7 DrawFascinationHitMark */
void DrawFascinationHitMark(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    fascinationHitMarkFrame = task->frame;
    fascinationHitMarkTexture = GetSpriteOfSet(12, fascinationSet);
    fascinationHitMarkAnimation = GetSecondOfSet(12, fascinationSet);
    fascinationPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fascinationHitMarkAnimation, battleOrderingTable + 112, 12, fascinationPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepX -= task->stepX / 8;
        task->stepY -= task->stepY / 8;
        task->stepZ -= task->stepZ / 8;
        task->frame++;
        if (task->frame == fascinationHitMarkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the heart with its halo and strews the glitter.
 * HOW: The halo is 2.25 times the size of the heart. The heart takes the next of its seven
 *      forms each frame. For 20 frames it flies to the place above the target, swaying once
 *      from side to side by 1024 units and turning by 128 a frame, and strews two pieces of
 *      glitter a frame around itself. Then for 20 frames it spins by 512 a frame, sinks by 40,
 *      shrinks by 200 of 4096 and lets two pieces of glitter a frame fall from its edge. It
 *      ends after 40 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00557F35 ff7 RunFascinationHeart */
void RunFascinationHeart(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ShownEffectTask *ownGlitter;
    s16 number;
    int spare[3];
    MovingEffectTask *taskUsed;
    int unused;
    int viewMatrixRoom[9];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    taskUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    scaleZ = taskUsed->valueD * 18 >> 3;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    turns[0] = 0xfc00;
    turns[1] = taskUsed->stepC;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)placeXY + 2) = taskUsed->x + (PsxSin((taskUsed->stepD << 12) / 20) >> 2);
    *(int *)((char *)placeXY + 6) = taskUsed->y;
    *(int *)((char *)placeZ + 2) = taskUsed->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    PsxSetFarColour(0, 0, 0);
    fascinationHeartFlags = 136;
    fascinationHeartRequest = GetDrawingOfSet(0, fascinationSet);
    fascinationPacketPointer = DrawEffectModel((ModelDrawRequest *)&fascinationHeartRequest, battleOrderingTable + 112, 12, fascinationPacketPointer);
    scaleZ = taskUsed->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)placeXY + 2) = taskUsed->x + (PsxSin((taskUsed->stepD << 12) / 20) >> 2);
    *(int *)((char *)placeXY + 6) = taskUsed->y;
    *(int *)((char *)placeZ + 2) = taskUsed->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    fascinationHeartFlags = 128;
    fascinationHeartRequest = GetDrawingOfSet(fascinationHeartModels[taskUsed->frame % 7], fascinationSet);
    fascinationPacketPointer = DrawEffectModel((ModelDrawRequest *)&fascinationHeartRequest, battleOrderingTable + 112, 12, fascinationPacketPointer);
    if (battlePaused) {
    } else {
        if (taskUsed->frame < 20) {
            taskUsed->stepC += 128;
            taskUsed->stepD++;
            taskUsed->x += taskUsed->stepX;
            taskUsed->z += taskUsed->stepZ;
            for (number = 0; number < 2; number++) {
                ownGlitter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFascinationGlitter)];
                ownGlitter->x = taskUsed->x + rand() % 400 + (-200);
                ownGlitter->y = taskUsed->y + rand() % 400 + (-200);
                ownGlitter->z = taskUsed->z + rand() % 400 + (-200);
                ownGlitter->stepC = rand() % 4;
                ownGlitter->stepD = rand();
            }
        }
        if (taskUsed->frame >= 20) {
            taskUsed->stepC += 512;
            taskUsed->y += 40;
            taskUsed->valueD -= 200;
            for (number = 0; number < 2; number++) {
                ownGlitter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFascinationFallingGlitter)];
                fascinationGlitterAngle = rand() % 0x1000;
                ownGlitter->x = taskUsed->x + (PsxSin(fascinationGlitterAngle) * taskUsed->valueD / 12 >> 12);
                ownGlitter->z = taskUsed->z + (PsxCos(fascinationGlitterAngle) * taskUsed->valueD / 12 >> 12);
                ownGlitter->y = taskUsed->y + rand() % 200 + (-100);
                ownGlitter->stepC = rand() % 4;
            }
        }
        taskUsed->frame++;
        if (taskUsed->frame == 40) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one piece of glitter that floats behind the heart.
 * HOW: A sprite of one of four kinds that faces the camera at twice its size. It bobs up and
 *      down by up to 50 units a frame and ends when its pictures have run twice. Nothing moves
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005583FF ff7 DrawFascinationGlitter */
void DrawFascinationGlitter(void)
{
    int notUsed;
    ShownEffectTask *glitter;

    glitter = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)glitter + 4), 0x2000, 0);
    fascinationGlitterTexture = GetSpriteOfSet(fascinationGlitterSprites[glitter->stepC], fascinationSet);
    fascinationGlitterAnimation = GetSecondOfSet(fascinationGlitterSprites[glitter->stepC], fascinationSet);
    fascinationGlitterFrame = glitter->frame % fascinationGlitterAnimation->kind->frameCount;
    fascinationPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fascinationGlitterAnimation, battleOrderingTable + 112, 12, fascinationPacketPointer);
    if (!battlePaused) {
        glitter->stepD++;
        glitter->y += PsxSin(glitter->stepD * 512) * 50 >> 12;
        glitter->frame++;
        if (glitter->frame == fascinationGlitterAnimation->kind->frameCount * 2) {
            glitter->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one piece of glitter that falls from the heart.
 * HOW: A sprite of one of four kinds that faces the camera at twice its size. It falls by 180 a
 *      frame and ends after its last picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055852D ff7 DrawFascinationFallingGlitter */
void DrawFascinationFallingGlitter(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    fascinationFallingGlitterFrame = task->frame;
    fascinationFallingGlitterTexture = GetSpriteOfSet(fascinationFallingGlitterSprites[task->stepC], fascinationSet);
    fascinationFallingGlitterAnimation = GetSecondOfSet(fascinationFallingGlitterSprites[task->stepC], fascinationSet);
    fascinationPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fascinationFallingGlitterAnimation, battleOrderingTable + 112, 12, fascinationPacketPointer);
    if (!battlePaused) {
        task->y += 180;
        task->frame++;
        if (task->frame == fascinationFallingGlitterAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

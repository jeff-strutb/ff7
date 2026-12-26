#include "game.h"

/* WHAT IT DOES: Loads the models and the sprite of the attack War Cry.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two models and a sprite of the folder SPECIAL/TOBOE2 with keep kind 0: the wave of
 *      the cry, a light and a ripple.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x00543450 ff7 LoadWarCryEffect */
void LoadWarCryEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !warCrySet) {
        myDrawingCount = 3;
        drawings = warCryFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/toboe2", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&warCrySet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack War Cry of the Screamer and Staniv.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005434E0 ff7 StartWarCryEffect */
void StartWarCryEffect(int targets, int user)
{
    LoadWarCryEffect();
    StartWarCryOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the cry for each target and plays its sound.
 * HOW: The targets follow each other after four frames. The sound comes from the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005434FA ff7 StartWarCryOnTargets */
void StartWarCryOnTargets(int targets, int user)
{
    ForEachTarget(targets, user, 4, (int)StartWarCryAtTarget);
    PlayBattleSoundAtActor(96, user, 64);
}

/* WHAT IT DOES: Starts the cry at one target.
 * HOW: Notes the ninth attach part of the attacker and the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00543527 ff7 StartWarCryAtTarget */
void StartWarCryAtTarget(int target, int user)
{
    ShownEffectTask *task;
    int unused[2];

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunWarCry)];
    GetActorBonePosition(user, battleActorStates[user].attachPart8, (PointWork *)((int)task + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 12));
    task->valueD = target;
}

/* WHAT IT DOES: Runs the cry at one target: the waves, the light and what flies off the target.
 * HOW: In each of the first ten frames one wave leaves and covers the way in 20 frames; the
 *      test that would skip frames divides by 1 and always holds. On frame 20 the light flashes
 *      at the target, and for eight frames two ripples a frame fly off it in random directions,
 *      160 units a frame, in four sizes. On frame 40 the message that shows the hit goes to the
 *      battle directly, without a look at the barriers, and the task ends. Halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054359F ff7 RunWarCry */
void RunWarCry(void)
{
    int ownUnused[2];
    int projectionFlagsKept;
    s16 thisPush[2];
    s16 pushZ;
    MovingEffectTask *child;
    ImpactRecord *impact;
    s16 i;
    s16 anglesUsed[2];
    s16 theAngleZ;
    MovingEffectTask *cry;
    int curMatrix[4];
    int matrixEnd[2];
    int shiftZ[2];

    cry = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (cry->frame < 10 && !(cry->frame % 1)) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWarCryWave)];
            child->x = cry->x;
            child->y = cry->y;
            child->z = cry->z;
            child->stepX = (cry->stepX - cry->x) / 20;
            child->stepY = (cry->stepY - cry->y) / 20;
            child->stepZ = (cry->stepZ - cry->z) / 20;
            child->valueC = 0x800;
        }
        if (cry->frame == 20) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWarCryLight)];
            child->x = cry->stepX;
            child->y = cry->stepY;
            child->z = cry->stepZ;
        }
        if (cry->frame >= 20 && cry->frame < 28) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWarCryRipple)];
                child->x = cry->stepX;
                child->y = cry->stepY;
                child->z = cry->stepZ;
                thisPush[0] = 0;
                thisPush[1] = 0;
                pushZ = 160;
                anglesUsed[0] = rand() % 0x1000;
                anglesUsed[1] = rand() % 0x1000;
                theAngleZ = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)anglesUsed, (PsxMatrix *)curMatrix);
                *(int *)((char *)shiftZ + 2) = 0;
                *(int *)((char *)matrixEnd + 6) = *(int *)((char *)shiftZ + 2);
                *(int *)((char *)matrixEnd + 2) = *(int *)((char *)matrixEnd + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
                PsxRotTransSV((EffectScratchVector *)thisPush, (EffectScratchVector *)((int)child + 12), &projectionFlagsKept);
                child->valueC = rand() % 4 * 0x400 + 0x1000;
            }
        }
        cry->frame++;
        if (cry->frame == 40) {
            impact = NewEffectMessage(4);
            impact->target = cry->valueD;
            cry->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ripple that flies off the target.
 * HOW: A sprite that faces the camera in the size its task gives, 1 to 1.75. It gets darker by
 *      10 a frame and ends after 12 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00543878 ff7 DrawWarCryRipple */
void DrawWarCryRipple(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, 0);
    warCryRippleBlue = 128 - task->frame * 10;
    warCryRippleGreen = warCryRippleBlue;
    warCryRippleRed = warCryRippleGreen;
    warCryRippleTexture = GetSpriteOfSet(2, warCrySet);
    warCryRippleAnimation = GetSecondOfSet(2, warCrySet);
    warCryPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&warCryRippleAnimation, battleOrderingTable + 112, 12, warCryPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 12) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one wave of the cry on its way to the target.
 * HOW: The model stands across its way, starts at half its size and grows by 400 of 4096 a
 *      frame. It ends after 20 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054399B ff7 DrawWarCryWave */
void DrawWarCryWave(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int thisPlaceZ[2];
    MovingEffectTask *task;
    int viewMatrix[8];
    int wayMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    BuildDirectionMatrix((PsxMatrix *)((int)task + 12), (PsxMatrix *)wayMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)warCryWaveAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)thisPlaceZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    warCryWaveRequest = GetDrawingOfSet(0, warCrySet);
    warCryPacketPointer = DrawEffectModel((ModelDrawRequest *)&warCryWaveRequest, battleOrderingTable + 112, 12, warCryPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->valueC += 400;
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light that spreads over the target.
 * HOW: The model faces the viewer, starts at half its size, grows by 600 of 4096 a frame and is
 *      faded by 256. It ends after 15 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00543B2E ff7 DrawWarCryLight */
void DrawWarCryLight(void)
{
    int projectionFlagsKept;
    int turnMatrix[8];
    s16 thisMatrix;
    s16 myMatrixRow1[2];
    s16 scaleYY;
    s16 scaleRow2;
    s16 scaleZZ[8];
    s16 column;
    EffectTask *light;

    light = &effectTasks[currentEffectTask];
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&scaleRow2 + column * 2) = 0;
        myMatrixRow1[column + 1] = 0;
        *(s16 *)((char *)&thisMatrix + column * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)light + 4), (EffectScratchWork *)((char *)scaleZZ + 2), &projectionFlagsKept);
    scaleZZ[0] = light->frame * 600 + 0x800;
    scaleYY = scaleZZ[0];
    thisMatrix = scaleYY;
    PsxRotMatrixYXZ((EffectScratchVector *)warCryLightAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    PsxSetFarColour(0, 0, 0);
    warCryLightFade = light->frame * 256;
    warCryLightRequest = GetDrawingOfSet(1, warCrySet);
    warCryPacketPointer = DrawEffectModel((ModelDrawRequest *)&warCryLightRequest, battleOrderingTable + 112, 12, warCryPacketPointer);
    if (battlePaused) {
    } else {
        light->frame++;
        if (light->frame == 15) {
            light->state = 0xffff;
        }
    }
}

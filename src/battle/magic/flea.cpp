#include "game.h"

/* WHAT IT DOES: Loads the sprites and models for the spell Flare.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for three sprites, the light, the ball and the ring, and for two models from the folder
 *      magic/flea with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x0057F180 ff7 LoadFlareEffect */
void LoadFlareEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !flareSet) {
        myDrawingCount = 5;
        drawings = flareFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/flea", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&flareSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Flare.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0057F210 ff7 StartFlareEffect */
void StartFlareEffect(int targets, int user)
{
    LoadFlareEffect();
    StartFlareOnTarget(targets, user);
}

/* WHAT IT DOES: Starts Flare on the first actor of the mask, with its sound.
 * HOW: Starts the task that gives the effects their packet buffer and the task that sets the
 *      stage, and keeps the target.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing; the target is kept. */
/* @implements 0x0057F22A ff7 StartFlareOnTarget */
void StartFlareOnTarget(int targets, int user)
{
    int targetCount;
    int theI;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    theI = 0;
    for (targetCount = 0; theI < 10; theI++) {
        if (targets & 1 << theI) {
            targetCount++;
            if (targetCount == 1) {
                flareTarget = theI;
            }
        }
    }
    StartEffectTask((int)PlaceFlare);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 372);
}

/* WHAT IT DOES: Works out the place and size of Flare and starts its two main tasks.
 * HOW: The size is the body radius plus 512, at most 1900. The place is the body part that
 *      effects are aimed at, but as high above the ground as the size. The blast gets twice the
 *      size. The task that does this lives for one frame only.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057F2C6 ff7 PlaceFlare */
void PlaceFlare(void)
{
    MovingEffectTask *lights;
    ShownEffectTask *blast;

    lights = (MovingEffectTask *)&effectTasks[currentEffectTask];
    lights->state = 0xffff;
    lights = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFlareLights)];
    GetActorBonePosition(flareTarget, battleActorStates[flareTarget].centerPart, (PointWork *)((int)lights + 4));
    lights->stepX = 0;
    lights->valueC = battleActorStates[flareTarget].bodyRadius + 512;
    if (lights->valueC > 0x76c) {
        lights->valueC = 0x76c;
    }
    lights->y = -lights->valueC;
    blast = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunFlareBlast)];
    *(Block8 *)((char *)blast + 4) = *(Block8 *)((char *)lights + 4);
    blast->valueC = lights->valueC * 2;
}

/* WHAT IT DOES: Lets Flare burst: starts the six parts of the blast on frame 44.
 * HOW: They are the ring on the ground, two flat models on the ground, two shells and the ball
 *      of fire in the middle. All grow from nothing to a size that goes with the actor, in 16
 *      or 24 frames, and turn at different speeds. Then the task ends. It halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057F3BC ff7 RunFlareBlast */
void RunFlareBlast(void)
{
    MovingEffectTask *curPart;
    ShownEffectTask *effect;
    ShownEffectTask *ring;

    if (battlePaused) {
    } else {
        effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (effect->frame == 44) {
            ring = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFlareRing)];
            *(Block8 *)((char *)ring + 4) = *(Block8 *)((char *)effect + 4);
            ring->y = 0;
            ring->valueC = 0;
            ring->stepC = (effect->valueC << 12) / 288 / 24;
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFlareGroundFire)];
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)ring + 4);
            curPart->stepY = 0;
            curPart->stepZ = 0;
            curPart->valueB = 0xff80;
            curPart->valueC = 0;
            curPart->stepC = (effect->valueC << 12) / 0x433 / 16;
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFlareGroundFireSlow)];
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)ring + 4);
            curPart->stepY = 0;
            curPart->stepZ = 0;
            curPart->valueB = 0xffc0;
            curPart->valueC = 0;
            curPart->stepC = (effect->valueC << 12) / 0x5c3 / 16;
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFlareShell)];
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)ring + 4);
            curPart->y = -(effect->valueC >> 1);
            curPart->stepY = 0;
            curPart->stepZ = 0;
            curPart->valueB = 0xff80;
            curPart->valueC = 0;
            curPart->stepC = (effect->valueC << 12) / 750 / 24;
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFlareShell)];
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)ring + 4);
            curPart->y = -(effect->valueC >> 1);
            curPart->stepY = 0;
            curPart->stepZ = 512;
            curPart->valueB = 0xffc0;
            curPart->valueC = 0;
            curPart->stepC = (effect->valueC << 12) / 800 / 24;
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFlareBall)];
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)ring + 4);
            curPart->y = -(effect->valueC >> 1);
            curPart->stepX = 0;
            curPart->valueB = effect->valueC >> 3;
            curPart->valueC = 0;
            curPart->stepC = (effect->valueC << 12) / 384 / 24;
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws a shell of the blast of Flare, which turns and grows.
 * HOW: The turn has a fixed part, by which the two shells differ. It fades from frame 16 to 24.
 *      A size that runs over the short number is set to 0x7000.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057F6E5 ff7 DrawFlareShell */
void DrawFlareShell(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *curModel;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curModel = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = curModel->stepY + curModel->stepZ;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = curModel->x;
    *(int *)((char *)placeXY + 6) = curModel->y;
    *(int *)((char *)placeZ + 2) = curModel->z;
    scaleZ = curModel->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, flareSet);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (curModel->frame >= 16) {
        request->fade -= (curModel->frame - 16) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (curModel->frame >= 24) {
        curModel->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        curModel->valueC += curModel->stepC;
        if (curModel->valueC < 0) {
            curModel->valueC = 0x7000;
        }
        curModel->stepY += curModel->valueB;
        curModel->frame++;
    }
}

/* WHAT IT DOES: Draws the first flat model of the blast of Flare on the ground, which turns and
 *      grows.
 * HOW: It fades from frame 16 to 24. A size that runs over the short number is set to 0x7000.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057F8B2 ff7 DrawFlareGroundFire */
void DrawFlareGroundFire(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *curModel;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curModel = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = curModel->stepY;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = curModel->x;
    *(int *)((char *)placeXY + 6) = curModel->y;
    *(int *)((char *)placeZ + 2) = curModel->z;
    scaleZ = curModel->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, flareSet);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (curModel->frame >= 16) {
        request->fade -= (curModel->frame - 16) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (curModel->frame >= 24) {
        curModel->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        curModel->valueC += curModel->stepC;
        if (curModel->valueC < 0) {
            curModel->valueC = 0x7000;
        }
        curModel->stepY += curModel->valueB;
        curModel->frame++;
    }
}

/* WHAT IT DOES: Draws the second flat model of the blast of Flare on the ground, which turns
 *      slower.
 * HOW: The same model as the first; it fades two frames later, from frame 18 to 26.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057FA75 ff7 DrawFlareGroundFireSlow */
void DrawFlareGroundFireSlow(void)
{
    s16 theTurn[2];
    s16 angleZ;
    ShownEffectTask *curModel;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curModel = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = curModel->stepY;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = curModel->x;
    *(int *)((char *)placeXY + 6) = curModel->y;
    *(int *)((char *)placeZ + 2) = curModel->z;
    scaleZ = curModel->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, flareSet);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (curModel->frame >= 18) {
        request->fade -= (curModel->frame - 18) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (curModel->frame >= 26) {
        curModel->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        curModel->valueC += curModel->stepC;
        if (curModel->valueC < 0) {
            curModel->valueC = 0x7000;
        }
        curModel->stepY += curModel->valueB;
        curModel->frame++;
    }
}

/* WHAT IT DOES: Draws the ball of fire in the middle of the blast of Flare.
 * HOW: A sprite that faces the camera and grows. Its frames begin to run after frame 4 and stop
 *      at 15. It fades from frame 16 to 24.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057FC38 ff7 DrawFlareBall */
void DrawFlareBall(void)
{
    int notUsed[8];
    MovingEffectTask *ball;
    int unused[7];
    u8 theBrightness;

    ball = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)ball + 4), ball->valueC, -ball->valueB);
    theBrightness = 128;
    if (ball->frame >= 16) {
        theBrightness -= (ball->frame - 16) * 16;
    }
    flareBallBlue = theBrightness;
    flareBallGreen = flareBallBlue;
    flareBallRed = flareBallGreen;
    flareBallFrame = ball->stepX;
    flareBallAnimation = GetSecondOfSet(1, flareSet);
    flareBallTexture = GetSpriteOfSet(1, flareSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&flareBallAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (ball->frame >= 24) {
        ball->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        ball->valueC += ball->stepC;
        if (ball->valueC < 0) {
            ball->valueC = 0x7000;
        }
        if (ball->frame > 4) {
            ball->stepX++;
        }
        if (ball->stepX > 15) {
            ball->stepX = 15;
        }
        ball->frame++;
    }
}

/* WHAT IT DOES: Draws the ring of Flare that spreads over the ground.
 * HOW: A sprite laid down by a quarter turn about x. It grows and fades from frame 16 to 24.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057FDA6 ff7 DrawFlareRing */
void DrawFlareRing(void)
{
    int ringMatrix[4];
    int shiftXY[2];
    int myShiftZ[2];
    ShownEffectTask *effect;
    s16 thisTurn[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    u8 brightnessNow;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0x400;
    thisTurn[1] = 0;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)ringMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)myShiftZ + 2) = effect->z;
    scaleZ = effect->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)ringMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)ringMatrix, (PsxMatrixNode *)ringMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ringMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ringMatrix);
    brightnessNow = 128;
    if (effect->frame >= 16) {
        brightnessNow -= (effect->frame - 16) * 16;
    }
    flareRingBlue = brightnessNow;
    flareRingGreen = flareRingBlue;
    flareRingRed = flareRingGreen;
    flareRingFrame = 0;
    flareRingAnimation = GetSecondOfSet(2, flareSet);
    flareRingTexture = GetSpriteOfSet(2, flareSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&flareRingAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 24) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->valueC += effect->stepC;
        if (effect->valueC < 0) {
            effect->valueC = 0x7000;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Lets lights fly to the target of Flare, flicker and burst out of the blast,
 *      colours the stage and shows the hit.
 * HOW: In the first 18 frames one light a frame starts on a ball of 5200 about the place, by a
 *      table of angles, and flies in within 8 frames. From frame 25 to 36 two lights a frame
 *      flicker within 1300. From frame 46 four lights a frame fly out along the same table
 *      until 44 have gone; the step along x of the task counts them all. Two more sounds play
 *      on frames 24 and 45. The stage goes to a dark red in 10 frames and comes back from frame
 *      64 on. The hit shows on frame 58; the task ends on frame 70. It halts while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057FF4F ff7 RunFlareLights */
void RunFlareLights(void)
{
    int matrix[8];
    MovingEffectTask *effect;
    EffectTask *flicker;
    s16 place[2];
    s16 placeZ;
    int reachNow;
    int rangeVar;
    int count;
    MovingEffectTask *light;
    s16 turn[2];
    s16 oneTurnZ;
    s16 darkness;

    if (battlePaused) {
    } else {
        effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (effect->stepX < 18) {
            light = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFlareLight)];
            turn[0] = flareLightTurnsX[effect->stepX];
            turn[1] = flareLightTurnsY[effect->stepX];
            oneTurnZ = 0;
            PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)matrix);
            place[0] = 0x1450;
            place[1] = 0;
            placeZ = 0;
            PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)place, (PointWork *)place);
            place[0] += effect->x;
            place[1] += effect->y;
            placeZ += effect->z;
            *(Block8 *)((char *)light + 4) = *(Block8 *)place;
            light->stepX = (effect->x - place[0]) / 8;
            light->stepY = (effect->y - place[1]) / 8;
            light->stepZ = (effect->z - placeZ) / 8;
            light->valueC = -(effect->valueC >> 2);
            light->valueD = 0;
            effect->stepX++;
        }
        if (effect->frame > 24 && effect->frame < 37) {
            rangeVar = 0xa28;
            reachNow = rangeVar >> 1;
            for (count = 0; count < 2; count++) {
                flicker = &effectTasks[StartEffectTask((int)DrawFlareFlicker)];
                flicker->x = effect->x + rand() % rangeVar - reachNow;
                flicker->y = effect->y + rand() % rangeVar - reachNow;
                flicker->z = effect->z + rand() % rangeVar - reachNow;
            }
        }
        if (effect->stepX < 62 && effect->frame > 45) {
            for (count = 0; count < 4; count++) {
                reachNow = effect->stepX - 18;
                light = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFlareLight)];
                turn[0] = flareLightTurnsX[reachNow];
                turn[1] = flareLightTurnsY[reachNow];
                oneTurnZ = 0;
                PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)matrix);
                place[0] = 0x1450;
                place[1] = 0;
                placeZ = 0;
                PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)place, (PointWork *)place);
                place[0] += effect->x;
                place[1] += effect->y;
                placeZ += effect->z;
                *(Block8 *)((char *)light + 4) = *(Block8 *)((char *)effect + 4);
                light->stepX = (place[0] - effect->x) / 21;
                light->stepY = (place[1] - effect->y) / 21;
                light->stepZ = (placeZ - effect->z) / 21;
                light->valueC = 0;
                light->stepC = rand() % 0x1c00 + 0x400;
                light->valueD = 1;
                effect->stepX++;
            }
        }
        if (effect->frame == 24) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)effect + 4)), 373);
        } else if (effect->frame == 45) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)effect + 4)), 374);
        }
        if (effect->frame < 10) {
            stageColourRed = 32;
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            darkness = effect->frame * 358;
        } else if (effect->frame >= 64) {
            darkness = 0xe00 - (effect->frame - 64) * 597;
            if (darkness < 0) {
                darkness = 0;
            }
        } else {
            darkness = 0xe00;
        }
        if (effect->frame == 58) {
            ShowTargetHit(flareTarget);
        }
        if (effect->frame >= 70) {
            darkness = 0;
            stageColourRed = darkness;
            effect->state = 0xffff;
        }
        stageFadeLevel = darkness;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one light that flickers over the target of Flare.
 * HOW: It lives for 12 frames; a list says which frame of the sprite is shown on each, so that
 *      it comes and goes.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00580444 ff7 DrawFlareFlicker */
void DrawFlareFlicker(void)
{
    EffectTask *flicker;

    flicker = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)flicker + 4), 0x1800, 0);
    flareFlickerFrame = flareFlickerFrames[flicker->frame];
    flareFlickerAnimation = GetSecondOfSet(0, flareSet);
    flareFlickerTexture = GetSpriteOfSet(0, flareSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&flareFlickerAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (flicker->frame >= 11) {
        flicker->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        flicker->frame++;
    }
}

/* WHAT IT DOES: Draws one light of Flare that flies to the target or away from it.
 * HOW: On its way in it shrinks from twice its size to nothing, its frames run forwards and it
 *      lives for 8 frames. On its way out it has a random size, its frames run backwards at
 *      half the speed, it lives for 15 frames and fades from frame 8 on.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058050D ff7 DrawFlareLight */
void DrawFlareLight(void)
{
    MovingEffectTask *light;
    s16 lastFrame;
    s16 scale;
    s16 brightnessNow;

    light = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (light->valueD) {
        scale = light->stepC;
        flareLightFrame = 7 - (light->frame >> 1);
        lastFrame = 14;
        brightnessNow = 128;
        if (light->frame >= 8) {
            brightnessNow -= (light->frame - 8) * 21;
        }
        flareLightBlue = brightnessNow;
        flareLightGreen = flareLightBlue;
        flareLightRed = flareLightGreen;
    } else {
        scale = 0x2000 - light->frame * 512;
        flareLightFrame = light->frame;
        lastFrame = 7;
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), scale, light->valueC);
    flareLightAnimation = GetSecondOfSet(0, flareSet);
    flareLightTexture = GetSpriteOfSet(0, flareSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&flareLightAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (light->frame >= lastFrame) {
        light->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        light->x += light->stepX;
        light->y += light->stepY;
        light->z += light->stepZ;
        light->frame++;
    }
}

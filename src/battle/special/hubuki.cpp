#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named HUBUKI,
 *      snowstorm, unless they are there already.
 * HOW: Asks for the 4 files of the folder SPECIAL/HUBUKI with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x005473D0 ff7 LoadHubukiDrawings */
void LoadHubukiDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hubukiSet) {
        fileCount = 4;
        drawings = hubukiFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/HUBUKI", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&hubukiSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack with a snowstorm. The game's name for
 *      its files is HUBUKI, snowstorm.
 * HOW: Loads the drawings, sets the brightness of the snow and of the backdrop to 0 and works
 *      out the part of the screen the snow falls on from the screen mode.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00547460 ff7 StartHubukiEffect */
void StartHubukiEffect(int targets, int attacker)
{
    LoadHubukiDrawings();
    hubukiPacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    hubukiBackdropBrightness = 0;
    hubukiSnowBrightness = 0;
    switch (battleResolutionMode) {
    case 0:
        hubukiSnowWidth = 320;
        hubukiSnowHeight = 160;
        break;
    case 1:
        hubukiSnowWidth = *(int *)&battleViewX + 320;
        hubukiSnowHeight = *(int *)&battleViewY + 160;
        break;
    case 2:
        hubukiSnowWidth = 640;
        hubukiSnowHeight = 320;
    }
    StartHubukiTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Hubuki attack on all its targets and darkens the stage.
 * HOW: There are 4 frames between two targets; the stage goes black in 5.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00547505 ff7 StartHubukiTargets */
void StartHubukiTargets(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartHubukiOnTarget);
    hubukiPacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 5);
}

/* WHAT IT DOES: Starts the snowstorm of the Hubuki attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, the middle of the target
 *      and its number. All 400 snowflakes get new random places on the screen, which every
 *      target shares.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00547557 ff7 StartHubukiOnTarget */
void StartHubukiOnTarget(int victim, int attacker)
{
    EffectTask *child;
    s16 i;

    child = &effectTasks[StartEffectTask((int)RunHubuki)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)child + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)child + 12));
    child->target = victim;
    for (i = 0; i < 400; i++) {
        hubukiSnowflakes[i].x = rand() % hubukiSnowWidth;
        hubukiSnowflakes[i].y = rand() % hubukiSnowHeight;
    }
}

/* WHAT IT DOES: Runs the Hubuki attack on one target frame by frame.
 * HOW: Frame 0 starts the snow and the blast of wind and works out the way to the target. Frame
 *      8 starts the backdrop with sound 176 and hides the whole stage. Frames 15, 20 and 25
 *      start a wave of cold that goes through the target from behind to front. The target is
 *      hit on frame 45 with sound 149; from frame 42 to 48 two bursts a frame appear round it.
 *      After 65 frames the stage is shown again and the task ends. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00547620 ff7 RunHubuki */
void RunHubuki(void)
{
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 length;
    MovingEffectTask *current;
    s16 difference[2];
    s16 gapZ;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHubukiSnow)];
            hubukiHeading = PsxArcTan(current->stepX - current->x, current->stepZ - current->z);
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHubukiBlast)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            difference[0] = current->stepX - current->x;
            difference[1] = current->stepY - current->y;
            gapZ = current->stepZ - current->z;
            BuildDirectionMatrix((PsxMatrix *)difference, (PsxMatrix *)hubukiMatrix);
            length = PsxSquareRoot0(difference[0] * difference[0] + difference[1] * difference[1] + gapZ * gapZ);
            child->valueD = length * 0x1500 / 0xaf0;
        }
        if (current->frame == 8) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHubukiBackdrop)];
            child->x = 0xff9c;
            child->y = 0xff9c;
            child->z = 0x7d0;
            PlayBattleSoundAtActor(176, -1, 64);
            stageHideFlags |= 7;
        }
        if (current->frame >= 15 && (current->frame < 30 && !(current->frame % 5))) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHubukiWave)];
            child->stepX = PsxSin(hubukiHeading + 0x800) * 60 >> 12;
            child->stepZ = PsxCos(hubukiHeading + 0x800) * 60 >> 12;
            child->x = current->stepX - child->stepX * 10;
            child->y = current->stepY + 400;
            child->z = current->stepZ - child->stepZ * 10;
        }
        if (current->frame == 45) {
            ShowTargetHit(current->target);
            PlayBattleSoundAtActor(149, current->target, 64);
        }
        if (current->frame > 41 && current->frame < 49) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawHubukiBurst)];
                GetActorBonePosition(current->target, battleActorStates[current->target].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 1000 - 500;
                child->y += rand() % 1000 - 500;
                child->z += rand() % 1000 - 500;
            }
        }
        current->frame++;
        if (current->frame == 65) {
            stageHideFlags &= 0xf8;
            FadeStageBrightness(0, 10);
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one burst round the target of the Hubuki attack.
 * HOW: The picture faces the camera in its own size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00547A33 ff7 DrawHubukiBurst */
void DrawHubukiBurst(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    hubukiBurstSprite = GetSecondOfSet(3, hubukiSet);
    hubukiBurstTexture = GetSpriteOfSet(3, hubukiSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    hubukiBurstFrame = task->frame;
    hubukiPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&hubukiBurstSprite, battleOrderingTable + 112, 12, (PsxTexturedPacket *)hubukiPacketPointer);
    if (!battlePaused && hubukiBurstSprite) {
        task->frame++;
        if (task->frame >= hubukiBurstSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the picture behind everything in the Hubuki attack.
 * HOW: The picture keeps its place in front of the camera, at three quarters of its size, and
 *      lies behind all else. It drifts slowly, gets brighter for 8 frames, darker from frame 38
 *      and ends after 45. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00547B04 ff7 DrawHubukiBackdrop */
void DrawHubukiBackdrop(void)
{
    EffectTask *task;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    hubukiBackdropSprite = GetSecondOfSet(2, hubukiSet);
    hubukiBackdropTexture = GetSpriteOfSet(2, hubukiSet);
    Matrix matrix = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    scaleZ = 0xc00;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)&matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)&matrix + 18) = task->x;
    *(int *)((char *)&matrix + 22) = task->y;
    *(int *)((char *)&matrix + 26) = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    hubukiBackdropBlue = hubukiBackdropBrightness * 16;
    hubukiBackdropGreen = hubukiBackdropBlue;
    hubukiBackdropRed = hubukiBackdropGreen;
    hubukiPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&hubukiBackdropSprite, battleOrderingTable + 0x4070, 1, (PsxTexturedPacket *)hubukiPacketPointer);
    if (battlePaused) {
        return;
    }
    task->x += 4;
    task->y += 4;
    if (task->frame < 8) {
        hubukiBackdropBrightness++;
    }
    if (task->frame > 37) {
        hubukiBackdropBrightness--;
    }
    task->frame++;
    if (task->frame == 45) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves the falling snow of the Hubuki attack over the screen.
 * HOW: Draws the flakes and then moves half of them by 2 and half by 4 to the right and down;
 *      at the edge they come in again on the other side. The snow gets brighter for 8 frames,
 *      darker from frame 43 and ends after 50. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00547CC6 ff7 RunHubukiSnow */
void RunHubukiSnow(void)
{
    int ownUnused;
    s16 step;
    s16 i;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    DrawHubukiSnow(hubukiSnowBrightness);
    if (battlePaused) {
        return;
    }
    for (i = 0; i < 400; i++) {
        step = i % 2 * 2 + 2;
        hubukiSnowflakes[i].x = (hubukiSnowflakes[i].x + step) % hubukiSnowWidth;
        hubukiSnowflakes[i].y = (hubukiSnowflakes[i].y + step) % hubukiSnowHeight;
    }
    if (effect->frame < 8) {
        hubukiSnowBrightness++;
    }
    if (effect->frame > 42) {
        hubukiSnowBrightness--;
    }
    effect->frame++;
    if (effect->frame == 50) {
        effect->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the 400 snowflakes of the Hubuki attack as small grey squares.
 * HOW: Each square is as large as one battle pixel and is put on the screen without a place in
 *      space.
 * Entry: the brightness, 8 being full.
 * Exit: nothing. */
/* @implements 0x00547DE5 ff7 DrawHubukiSnow */
void DrawHubukiSnow(s16 brightness)
{
    int unused;
    int fullGrey;
    s16 flake;

    fullGrey = 64;
    for (flake = 0; flake < 400; flake++) {
        hubukiFlakeLeft = hubukiSnowflakes[flake].x;
        hubukiFlakeTop = hubukiSnowflakes[flake].y;
        hubukiFlakeHeight = battlePixelScale;
        hubukiFlakeWidth = hubukiFlakeHeight;
        hubukiFlakeRed = brightness * 128 >> 3;
        hubukiFlakeGreen = brightness * 128 >> 3;
        hubukiFlakeBlue = brightness * 128 >> 3;
        SetPrimitiveDepth(0.2f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)hubukiFlakePacket);
    }
}

/* WHAT IT DOES: Draws the blast of wind from the attacker to the target in the Hubuki attack.
 * HOW: One model lies along the way and is as long as the distance. It spins, gets narrower by
 *      800 of 4096 a frame and brighter, and ends after 30. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00547EAC ff7 DrawHubukiBlast */
void DrawHubukiBlast(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int spare[4];
    ShownEffectTask *current;
    int screenMatrix[8];

    current = (ShownEffectTask *)&effectTasks[currentEffectTask];
    hubukiBlastModel = GetDrawingOfSet(0, hubukiSet);
    hubukiBlastSpin = current->frame * 128;
    PsxRotMatrix((EffectScratchVector *)hubukiBlastTurn, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)hubukiMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    hubukiBlastLength = current->valueD;
    hubukiBlastScaleZ = 0x5dc0 - current->frame * 800;
    hubukiBlastScaleX = hubukiBlastScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&hubukiBlastScaleX);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)shiftDepth + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    hubukiBlastFade = current->frame * 6;
    hubukiPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&hubukiBlastModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)hubukiPacketPointer);
    if (battlePaused) {
    } else {
        current->frame++;
        if (current->frame == 30) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one wave of cold that goes through the target of the Hubuki attack.
 * HOW: The matrix is set to no turn twice. The model grows from nothing, sinks 40 a frame and
 *      moves towards the attacker. It fades to black from frame 12 and ends after 20. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054800A ff7 DrawHubukiWave */
void DrawHubukiWave(void)
{
    s16 brightnessWord;
    int curUnused[3];
    MovingEffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    Matrix turnMatrix = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    *(s16 *)&turnMatrix = 0x1000;
    *(s16 *)((char *)&turnMatrix + 2) = 0;
    *(s16 *)((char *)&turnMatrix + 4) = 0;
    *(s16 *)((char *)&turnMatrix + 6) = 0;
    *(s16 *)((char *)&turnMatrix + 8) = 0x1000;
    *(s16 *)((char *)&turnMatrix + 10) = 0;
    *(s16 *)((char *)&turnMatrix + 12) = 0;
    *(s16 *)((char *)&turnMatrix + 14) = 0;
    *(s16 *)((char *)&turnMatrix + 16) = 0x1000;
    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    hubukiWaveModel = GetDrawingOfSet(1, hubukiSet);
    brightnessWord = task->frame < 12 ? 8 : 20 - task->frame;
    scaleZ = task->frame * 480;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)&turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)&turnMatrix + 18) = task->x;
    *(int *)((char *)&turnMatrix + 22) = task->y;
    *(int *)((char *)&turnMatrix + 26) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    hubukiWaveFade = 0x1000 - brightnessWord * 512;
    hubukiPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&hubukiWaveModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)hubukiPacketPointer);
    if (battlePaused) {
        return;
    }
    task->y += 40;
    task->x += task->stepX;
    task->z += task->stepZ;
    task->frame++;
    if (task->frame == 20) {
        task->state = 0xffff;
    }
}

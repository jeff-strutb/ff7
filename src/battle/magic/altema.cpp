#include "game.h"

/* WHAT IT DOES: Loads the drawings and the sounds of the spell Ultima.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for four drawings of the folder magic/altema with keep kind 0, then for the sound sets.
 * Entry: nothing.
 * Exit: the set of Ultima is loaded. */
/* @implements 0x00579620 ff7 LoadUltimaEffect */
void LoadUltimaEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !ultimaSet) {
        myDrawingCount = 4;
        drawings = ultimaFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/altema", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&ultimaSet, (void *)resourcePart);
        LoadSoundSets(ultimaSounds);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Ultima.
 * HOW: Loads the drawings if needed, then starts the tasks.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005796C1 ff7 StartUltimaEffect */
void StartUltimaEffect(int targets, int caster)
{
    LoadUltimaEffect();
    StartUltimaTasks(targets, caster);
}

/* WHAT IT DOES: Starts the tasks of Ultima and plays its sound.
 * HOW: One task changes the packet buffer of the effects each frame, another sets the effect
 *      up. The sound comes from the middle. The caster is not used.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing; the targets are noted for the tasks. */
/* @implements 0x005796DB ff7 StartUltimaTasks */
void StartUltimaTasks(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpUltima);
    ultimaTargets = targets;
    PlayEffectSound(33, 64, 0);
}

/* WHAT IT DOES: Task that starts the burst of Ultima and ends itself in the same frame.
 * HOW: The slot of the new task is looked up but not used.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00579721 ff7 SetUpUltima */
void SetUpUltima(void)
{
    s16 *stateWord;

    stateWord = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *stateWord = 0xffff;
    stateWord = (s16 *)(StartEffectTask((int)RunUltimaBurst) * 32 + (int)&effectTasks[0].state);
}

/* WHAT IT DOES: Task that throws the sparks of Ultima at the camera and starts the light and
 *      the waves over the screen.
 * HOW: On each of frames 0, 1 and 2 it starts 24 sparks far in front of the camera. The first
 *      24 take their movement from tables, the others by chance. About half of the sparks play
 *      their pictures backwards. On frame 2 it also starts the light and the waves of
 *      brightness and ends. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0057975F ff7 RunUltimaBurst */
void RunUltimaBurst(void)
{
    ShownEffectTask *burst;
    MovingEffectTask *spark;
    int entry;
    int i;
    FadeEffectTask *waves;

    if (battlePaused) {
        return;
    }
    burst = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (burst->frame < 1) {
        entry = burst->stepC;
        for (i = 0; i < 24; i++, entry++) {
            spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunUltimaSpark)];
            spark->x = 0;
            spark->y = 0xffe2;
            spark->z = 0x1000;
            spark->stepX = ultimaSparkStepsX[entry] * 2;
            spark->stepY = ultimaSparkStepsY[entry] * 2;
            spark->stepZ = ultimaSparkStepsZ[entry] * 4;
            spark->valueB = rand() % 0x1000 + 0x800;
            spark->stepC = spark->valueB >> 3 & 1;
        }
        burst->stepC = entry;
    } else if (burst->frame < 3) {
        for (i = 0; i < 24; i++, entry++) {
            spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunUltimaSpark)];
            spark->x = 0;
            spark->y = 0xffe2;
            spark->z = 0x1000;
            spark->stepX = rand() % 128 * 2 + (-128);
            spark->stepY = rand() % 128 * 2 + (-128);
            spark->stepZ = (spark->stepX & 0xf) * 4 + 40;
            spark->valueB = rand() % 0x1000 + 0x800;
            spark->stepC = spark->valueB >> 3 & 1;
        }
    }
    if (burst->frame >= 2) {
        spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunUltimaLight)];
        spark->stepX = 0;
        spark->stepY = 18;
        spark->stepC = 0;
        waves = (FadeEffectTask *)&effectTasks[StartEffectTask((int)RunUltimaScreen)];
        waves->level = 0;
        waves->levelStep = 0x242424;
        burst->state = 0xffff;
    }
    burst->frame++;
}

/* WHAT IT DOES: Task of one spark of Ultima.
 * HOW: The place counts from the camera, not from the battle. Draws a sprite of the shared
 *      effect sheet with a new picture every fourth frame, forwards or backwards, and moves it
 *      by its steps. Ends after 15 frames.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00579A07 ff7 RunUltimaSpark */
void RunUltimaSpark(void)
{
    MovingEffectTask *task;
    int unused;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    ultimaSparkTexture = GetBattleTexture(1, battleResources);
    if (task->stepC) {
        ultimaSparkColumn = (15 - task->frame >> 2) * 32;
    } else {
        ultimaSparkColumn = (task->frame >> 2) * 32;
    }
    ultimaSparkScaleY = task->valueB;
    ultimaSparkMatrix = ultimaSparkScaleY;
    ultimaSparkX = task->x;
    ultimaSparkY = task->y;
    ultimaSparkZ = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)&ultimaSparkMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&ultimaSparkMatrix);
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)ultimaSparkRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 15) {
            task->state = 0xffff;
        }
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
    }
}

/* WHAT IT DOES: Task of the light of Ultima: a model right in front of the camera that grows
 *      for 20 frames.
 * HOW: The place counts from the camera: 30 up and 512 ahead. The size grows by a fixed step
 *      from 0. The task ends on frame 32.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00579B63 ff7 RunUltimaLight */
void RunUltimaLight(void)
{
    s16 thisAngles[2];
    s16 angleZ;
    EffectTask *task;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int requestBlock[4];
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    thisAngles[0] = 0;
    thisAngles[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisAngles, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = 0;
    *(int *)((char *)placeXY + 6) = -30;
    *(int *)((char *)placeZ + 2) = 512;
    scaleZ = task->stepX;
    myScaleY = scaleZ;
    curScaleX = myScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&curScaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    UpdateGteMatrices();
    request = (ModelDrawRequest *)requestBlock;
    request->model = GetDrawingOfSet(2, ultimaSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 32) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < 20) {
            task->stepX += task->stepY;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that runs the picture of Ultima as a whole: the screen gets white, opens
 *      from the middle on turning tunnels, and the stage comes back.
 * HOW: For 32 frames bands over the whole screen get brighter, up to white. On frame 32 the
 *      stage is hidden behind black and two tunnels start; from then on white bands draw back
 *      from the middle line, with a step of brightness that gets smaller. The parts of the
 *      stage show again on frame 75 and fade in from frame 74. The targets are hit on frame 78.
 *      On frame 84 the two sounds are freed and the task ends. The work area is the one of the
 *      models; its first words hold the depth table and the packet here.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00579CBB ff7 RunUltimaScreen */
void RunUltimaScreen(void)
{
    MovingEffectTask *tunnel;
    ModelDrawWork *bandWork;
    int ownSlot;
    FadeEffectTask *oneTask;

    oneTask = (FadeEffectTask *)&effectTasks[currentEffectTask];
    if (oneTask->frame < 32) {
        bandWork = (ModelDrawWork *)GetScratchpad(0);
        bandWork->model = (int *)(battleOrderingTable + 112);
        bandWork->depthShift = (int)GetPrimitiveBuffer();
        bandWork->bandHeight = 6;
        bandWork->bandCount = 30;
        bandWork->bandColour = oneTask->level;
        effectPacketPointer = (PsxTexturedPacket *)DrawUltimaWhiteBands(bandWork, oneTask->frame);
    } else {
        bandWork = (ModelDrawWork *)GetScratchpad(0);
        bandWork->model = (int *)(battleOrderingTable + 112);
        bandWork->depthShift = (int)GetPrimitiveBuffer();
        bandWork->bandHeight = 3;
        bandWork->bandCount = 30;
        bandWork->bandColour = oneTask->levelStep;
        effectPacketPointer = (PsxTexturedPacket *)DrawUltimaOpeningBands(bandWork, oneTask->frame - 32);
    }
    if (oneTask->frame == 32) {
        tunnel = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunUltimaTunnel)];
        tunnel->stepX = 0x1000;
        tunnel->stepY = 512;
        tunnel->stepZ = 0;
        tunnel->valueB = 10;
        tunnel->valueC = 10;
        tunnel->stepC = 1;
        tunnel = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunUltimaTunnel)];
        tunnel->stepX = 100;
        tunnel->stepY = 552;
        tunnel->stepZ = 0;
        tunnel->valueB = 4;
        tunnel->valueC = 4;
        tunnel->stepC = 1;
        stageHideFlags |= 7;
        stageColourBlue = 0;
        stageColourGreen = stageColourBlue;
        stageColourRed = stageColourGreen;
        ultimaStageFade = 0x1000;
    }
    if (oneTask->frame >= 74) {
        if (oneTask->frame == 75) {
            stageHideFlags &= 0xf8;
        }
        ultimaStageFade = 0x1000 - (oneTask->frame - 74) * 409;
        if (ultimaStageFade < 0) {
            ultimaStageFade = 0;
        }
    }
    if (oneTask->frame >= 84) {
        ultimaStageFade = 0;
        oneTask->state = 0xffff;
        UnloadSoundEffect(310, 15);
        UnloadSoundEffect(311, 15);
    }
    stageFadeLevel = ultimaStageFade;
    if (battlePaused) {
    } else {
        if (oneTask->frame == 78) {
            for (ownSlot = 0; ownSlot < 10; ownSlot++) {
                if (ultimaTargets & 1 << ownSlot) {
                    ShowTargetHit(ownSlot);
                }
            }
        }
        if (oneTask->frame < 32) {
            oneTask->level += 0x80808;
            if (oneTask->level > 0xffffff) {
                oneTask->level = 0xffffff;
            }
        } else {
            oneTask->levelStep -= 0x20202;
            if (oneTask->levelStep < 0x10101) {
                oneTask->levelStep = 0x10101;
            }
        }
        oneTask->frame++;
    }
}

/* WHAT IT DOES: Task of one tunnel around the camera that turns while Ultima breaks out.
 * HOW: The turn about y is the frame times a speed, from -500 on. The matrix is scaled before
 *      the turn is made, and the turn writes over the scale, so the size has no effect. The
 *      place counts from the camera. It fades from frame 28 by 10 a frame and ends on frame 40.
 *      One value of the task grows each frame but is not read.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00579FF2 ff7 RunUltimaTunnel */
void RunUltimaTunnel(void)
{
    int thisUnused[2];
    MovingEffectTask *tunnel;
    int unused[5];
    ModelDrawRequest *request;
    int requestBlock[4];
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int unusedKept;

    tunnel = (MovingEffectTask *)&effectTasks[currentEffectTask];
    scaleZ = tunnel->stepX;
    myScaleY = scaleZ;
    curScaleX = myScaleY;
    PsxScaleMatrix((PsxMatrix *)ultimaTunnelMatrix, (ScaleWork *)&curScaleX);
    ultimaTunnelTurnZ = 0;
    ultimaTunnelTurn = ultimaTunnelTurnZ;
    ultimaTunnelTurnY = tunnel->frame * -tunnel->valueC - 500;
    PsxRotMatrix((EffectScratchVector *)&ultimaTunnelTurn, (PsxTurnMatrix *)ultimaTunnelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ultimaTunnelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ultimaTunnelMatrix);
    UpdateGteMatrices();
    request = (ModelDrawRequest *)requestBlock;
    request->model = GetDrawingOfSet(3, ultimaSet);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (tunnel->frame == 40) {
        tunnel->state = 0xffff;
    }
    if (tunnel->frame >= 28) {
        request->fade -= (tunnel->frame - 28) * 10;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (battlePaused) {
    } else {
        tunnel->stepZ += tunnel->valueB;
        tunnel->frame++;
    }
}

/* WHAT IT DOES: Draws bands of one colour from the top of the screen down, added to the
 *      picture.
 * HOW: Each band is 320 wide and as high as the work area says; all have the same colour. The
 *      places are doubled for the screen of the PC. All bands are built in the same packet.
 * Entry: the work area with the packet, the height, the number and the colour of the bands; the
 *        frame, which is not used.
 * Exit: the packet. */
/* @implements 0x0057A17A ff7 DrawUltimaWhiteBands */
PsxShadedQuadShorts *DrawUltimaWhiteBands(ModelDrawWork *work, s16 frame)
{
    int unusedWord;
    int rowStep;
    int notUsed;
    int bandCountValue;
    int band;
    int right;
    PsxShadedQuadShorts *packetNow;
    int leftEdge;
    int thisUnused[3];
    int oneColour;
    int unused;

    packetNow = (PsxShadedQuadShorts *)work->depthShift;
    bandCountValue = work->bandCount;
    leftEdge = 0;
    right = 319;
    rowStep = work->bandHeight << 16;
    oneColour = work->bandColour;
    for (band = 0; band < bandCountValue; band++) {
        *(int *)((char *)packetNow + 24) = leftEdge;
        *(int *)((char *)packetNow + 32) = right;
        leftEdge += rowStep;
        right += rowStep;
        *(int *)((char *)packetNow + 8) = leftEdge;
        *(int *)((char *)packetNow + 16) = right;
        packetNow->colour3 = oneColour;
        packetNow->colour2 = oneColour;
        packetNow->colour1 = oneColour;
        packetNow->colour0 = oneColour;
        packetNow->tag = packetNow->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)packetNow + 7) = 58;
        packetNow->x2 <<= 1;
        packetNow->y2 <<= 1;
        packetNow->x1 <<= 1;
        packetNow->y1 <<= 1;
        packetNow->x0 <<= 1;
        packetNow->y0 <<= 1;
        packetNow->x3 <<= 1;
        packetNow->y3 <<= 1;
        SetPrimitiveDepth(0.2f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)packetNow);
    }
    return packetNow;
}

/* WHAT IT DOES: Draws bands from the middle line of the screen up and then down, dark in the
 *      middle and brighter to the edges.
 * HOW: The middle line is row 90. Bands whose number is below the frame are left out, so that
 *      the middle opens by one band a frame on each side. The colour starts at black at the
 *      first band drawn and grows by a step with each band, up to white. The places are doubled
 *      for the screen of the PC. All bands are built in the same packet.
 * Entry: the work area with the packet, the height and number of the bands and the step of the
 *        colour; the frame.
 * Exit: the packet. */
/* @implements 0x0057A2FC ff7 DrawUltimaOpeningBands */
PsxShadedQuadShorts *DrawUltimaOpeningBands(ModelDrawWork *work, s16 frame)
{
    int unusedWord;
    int rowStep;
    int notUsed;
    int bandCountValue;
    int band;
    int right;
    PsxShadedQuadShorts *packetNow;
    int leftEdge;
    int spare;
    int shadeStep;
    int thisUnused[2];
    int oneColour;
    int unused;

    packetNow = (PsxShadedQuadShorts *)work->depthShift;
    bandCountValue = work->bandCount;
    leftEdge = 0x5a0000;
    right = 0x5a013f;
    rowStep = work->bandHeight << 16;
    oneColour = 0;
    shadeStep = work->bandColour;
    for (band = 0; band < bandCountValue; band++) {
        if (band < frame) {
            leftEdge -= rowStep;
            right -= rowStep;
            continue;
        }
        *(int *)((char *)packetNow + 24) = leftEdge;
        *(int *)((char *)packetNow + 32) = right;
        leftEdge -= rowStep;
        right -= rowStep;
        *(int *)((char *)packetNow + 8) = leftEdge;
        *(int *)((char *)packetNow + 16) = right;
        packetNow->colour3 = oneColour;
        packetNow->colour2 = oneColour;
        oneColour += shadeStep;
        if (oneColour > 0xffffff) {
            oneColour = 0xffffff;
        }
        packetNow->colour1 = oneColour;
        packetNow->colour0 = oneColour;
        packetNow->tag = packetNow->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)packetNow + 7) = 58;
        packetNow->x2 <<= 1;
        packetNow->y2 <<= 1;
        packetNow->x1 <<= 1;
        packetNow->y1 <<= 1;
        packetNow->x0 <<= 1;
        packetNow->y0 <<= 1;
        packetNow->x3 <<= 1;
        packetNow->y3 <<= 1;
        SetPrimitiveDepth(0.2f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)packetNow);
    }
    leftEdge = 0x5a0000;
    right = 0x5a013f;
    oneColour = 0;
    shadeStep = work->bandColour;
    for (band = 0; band < bandCountValue; band++) {
        if (band < frame) {
            leftEdge += rowStep;
            right += rowStep;
            continue;
        }
        *(int *)((char *)packetNow + 8) = leftEdge;
        *(int *)((char *)packetNow + 16) = right;
        leftEdge += rowStep;
        right += rowStep;
        *(int *)((char *)packetNow + 24) = leftEdge;
        *(int *)((char *)packetNow + 32) = right;
        packetNow->colour1 = oneColour;
        packetNow->colour0 = oneColour;
        oneColour += shadeStep;
        if (oneColour > 0xffffff) {
            oneColour = 0xffffff;
        }
        packetNow->colour3 = oneColour;
        packetNow->colour2 = oneColour;
        packetNow->tag = packetNow->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)packetNow + 7) = 58;
        packetNow->x2 <<= 1;
        packetNow->y2 <<= 1;
        packetNow->x1 <<= 1;
        packetNow->y1 <<= 1;
        packetNow->x0 <<= 1;
        packetNow->y0 <<= 1;
        packetNow->x3 <<= 1;
        packetNow->y3 <<= 1;
        SetPrimitiveDepth(0.2f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)packetNow);
    }
    return packetNow;
}

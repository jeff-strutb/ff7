#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Shadow Flare, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/sflea and asks for 3 drawings; shadowFlareDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; shadowFlareDrawings holds the set. */
/* @implements 0x00576EB0 ff7 LoadShadowFlareDrawings */
void LoadShadowFlareDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !shadowFlareDrawings) {
        fileCount = 6;
        theFileList = shadowFlareFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/sflea", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&shadowFlareDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Shadow Flare.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00576F40 ff7 StartShadowFlareEffect */
void StartShadowFlareEffect(int targets, int attacker)
{
    LoadShadowFlareDrawings();
    BeginShadowFlare(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of Shadow Flare and takes its target.
 * HOW: The first task changes the packet buffer each frame. The first actor of the mask is the
 *      target. The stage is to fade to black, and the one-coloured background is off.
 * Entry: the mask of the targets and the actor that uses the skill, which is not used.
 * Exit: nothing; shadowFlareTarget is set. */
/* @implements 0x00576F5A ff7 BeginShadowFlare */
void BeginShadowFlare(int targets, int attacker)
{
    int count;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
            if (count == 1) {
                shadowFlareTarget = slot;
            }
        }
    }
    StartEffectTask((int)RunShadowFlareScene);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    shadowFlareBackOn = 0;
}

/* WHAT IT DOES: Lets the stage and all actors vanish while Shadow Flare is shown, and brings
 *      them back.
 * HOW: While the background is on, it hides the stage and fills the screen with a colour
 *      between black and the one that is set. Frame 0 stores the look of the ten actors, takes
 *      away their colour and their cursor. The actors and the stage fade out over 8 frames and
 *      come back from frame 85. Frame 8 starts the orbs. Frame 93 gives the actors their stored
 *      look and ends the task.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00576FFE ff7 RunShadowFlareScene */
void RunShadowFlareScene(void)
{
    EffectTask *task;
    int notUsed;
    int vanish;
    int slot;
    u8 backColour[4];
    s16 fadeLevel;

    if (shadowFlareBackOn) {
        PsxSetFarColour(shadowFlareBackRed, shadowFlareBackGreen, shadowFlareBackBlue);
        backColour[2] = 0;
        backColour[1] = backColour[2];
        backColour[0] = backColour[1];
        PsxDpqColour((ColourBytes *)backColour, shadowFlareBackFade, (ColourBytes *)backColour);
        shadowFlareBackOn = 1;
        FillShadowFlareBackground(backColour[0], backColour[1], backColour[2]);
        stageHideFlags |= 7;
    } else {
        stageHideFlags &= 0xf8;
    }
    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (!task->frame) {
            for (slot = 0; slot < 10; slot++) {
                shadowFlareStoredLooks[slot].transparency = battleActorStates[slot].transparency;
                shadowFlareStoredLooks[slot].pulseTimer = battleActorStates[slot].pulseTimer;
                shadowFlareStoredLooks[slot].red = battleActorStates[slot].red;
                shadowFlareStoredLooks[slot].green = battleActorStates[slot].green;
                shadowFlareStoredLooks[slot].blue = battleActorStates[slot].blue;
                battleActorStates[slot].displayFlags |= 1;
                battleActorStates[slot].transparency = 0;
                battleActorStates[slot].blue = 0;
                battleActorStates[slot].green = 0;
                battleActorStates[slot].red = 0;
            }
        }
        if (task->frame < 8) {
            vanish = task->frame * 512;
            for (slot = 0; slot < 10; slot++) {
                battleActorStates[slot].transparency = vanish;
            }
        } else if (task->frame >= 85) {
            vanish = 0x1000 - (task->frame - 85) * 512;
            if (vanish < 0) {
                vanish = 0;
            }
            for (slot = 0; slot < 10; slot++) {
                battleActorStates[slot].transparency = vanish;
            }
        }
        if (task->frame < 8) {
            fadeLevel = task->frame * 512;
            if (fadeLevel > 0x1000) {
                fadeLevel = 0x1000;
            }
        } else if (task->frame >= 85) {
            fadeLevel = 0x1000 - (task->frame - 85) * 512;
            if (fadeLevel < 0) {
                fadeLevel = 0;
            }
        } else {
            fadeLevel = 0x1000;
        }
        if (task->frame == 8) {
            StartEffectTask((int)SetUpShadowFlare);
        }
        if (task->frame >= 93) {
            for (slot = 0; slot < 10; slot++) {
                battleActorStates[slot].displayFlags &= 0xfe;
                battleActorStates[slot].transparency = shadowFlareStoredLooks[slot].transparency;
                battleActorStates[slot].pulseTimer = shadowFlareStoredLooks[slot].pulseTimer;
                battleActorStates[slot].red = shadowFlareStoredLooks[slot].red;
                battleActorStates[slot].green = shadowFlareStoredLooks[slot].green;
                battleActorStates[slot].blue = shadowFlareStoredLooks[slot].blue;
            }
            fadeLevel = 0;
            task->state = 0xffff;
        }
        stageFadeLevel = fadeLevel;
        task->frame++;
    }
}

/* WHAT IT DOES: Fills the picture with one colour behind everything else.
 * HOW: Draws 30 flat strips of 320 by 6 pixels, one below the other, at the greatest depth,
 *      with all places doubled.
 * Entry: the red, green and blue part of the colour.
 * Exit: nothing; the strips are drawn. */
/* @implements 0x005773EE ff7 FillShadowFlareBackground */
void FillShadowFlareBackground(u8 red, u8 green, u8 blue)
{
    int theRowStep;
    int stripCount;
    int i;
    int rightPoint;
    PsxQuadShorts *curPacket;
    int curLeftPoint;
    int packetColour;

    curPacket = (PsxQuadShorts *)GetPrimitiveBuffer();
    stripCount = 30;
    curLeftPoint = 0;
    rightPoint = 319;
    theRowStep = 0x60000;
    packetColour = red | green * 256 | blue << 16;
    for (i = 0; i < stripCount; i++) {
        *(int *)((char *)curPacket + 16) = curLeftPoint;
        *(int *)((char *)curPacket + 20) = rightPoint;
        curLeftPoint += theRowStep;
        rightPoint += theRowStep;
        *(int *)((char *)curPacket + 8) = curLeftPoint;
        *(int *)((char *)curPacket + 12) = rightPoint;
        curPacket->colour = packetColour;
        curPacket->tag = curPacket->tag & 0xffffff | 0x5000000;
        *(u8 *)((char *)curPacket + 7) = 40;
        SetPrimitiveDepth(0.99999f, 1.0f);
        curPacket->x1 <<= 1;
        curPacket->y1 <<= 1;
        curPacket->uv0 <<= 1;
        curPacket->palette <<= 1;
        curPacket->x0 <<= 1;
        curPacket->y0 <<= 1;
        curPacket->uv1 <<= 1;
        curPacket->texturePage <<= 1;
        DrawPsxPrimitive((PsxPacket *)curPacket);
    }
    effectPacketPointer = (PsxTexturedPacket *)curPacket;
}

/* WHAT IT DOES: Sets up the two tasks of Shadow Flare at the target, the orbs and the
 *      explosion, and plays the sound.
 * HOW: Ends itself at once. The size is the radius of the target and 512, at most 1900; the
 *      middle of the effect lies so high above the ground.
 * Entry: shadowFlareTarget.
 * Exit: nothing; the tasks are started. */
/* @implements 0x0057756F ff7 SetUpShadowFlare */
void SetUpShadowFlare(void)
{
    MovingEffectTask *task;
    ShownEffectTask *blastTask;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunShadowFlareOrbs)];
    GetActorBonePosition(shadowFlareTarget, battleActorStates[shadowFlareTarget].centerPart, (PointWork *)((int)task + 4));
    task->stepX = 0;
    task->valueC = battleActorStates[shadowFlareTarget].bodyRadius + 512;
    if (task->valueC > 0x76c) {
        task->valueC = 0x76c;
    }
    task->y = -task->valueC;
    blastTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)StartShadowFlareBlast)];
    *(Block8 *)((char *)blastTask + 4) = *(Block8 *)((char *)task + 4);
    blastTask->valueC = task->valueC * 2;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 372);
}

/* WHAT IT DOES: Waits until the orbs have met and then starts the explosion of Shadow Flare and
 *      its ring on the ground.
 * HOW: Starts both at frame 44 and ends itself. Their growth is worked out from the size of the
 *      effect.
 * Entry: the running task, with the size.
 * Exit: nothing. */
/* @implements 0x00577684 ff7 StartShadowFlareBlast */
void StartShadowFlareBlast(void)
{
    MovingEffectTask *blastTask;
    ShownEffectTask *effect;
    ShownEffectTask *ringTask;

    if (battlePaused) {
    } else {
        effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (effect->frame == 44) {
            ringTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawShadowFlareRing)];
            *(Block8 *)((char *)ringTask + 4) = *(Block8 *)((char *)effect + 4);
            ringTask->y = 0;
            ringTask->valueC = 0;
            ringTask->stepC = (effect->valueC << 12) / 288 / 24;
            blastTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawShadowFlareBlast)];
            *(Block8 *)((char *)blastTask + 4) = *(Block8 *)((char *)ringTask + 4);
            blastTask->y = -(effect->valueC >> 1);
            blastTask->stepX = 0;
            blastTask->valueB = effect->valueC >> 3;
            blastTask->valueC = 0;
            blastTask->stepC = (effect->valueC << 12) / 384 / 24;
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the growing explosion of Shadow Flare.
 * HOW: The picture grows by the same step each frame, up to 0x7000. The animation waits 5
 *      frames, runs and stays at its frame 15. The picture gets dark from frame 22 and ends at
 *      30.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005777BF ff7 DrawShadowFlareBlast */
void DrawShadowFlareBlast(void)
{
    int notUsed[8];
    MovingEffectTask *effect;
    int unused[7];
    u8 light;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)effect + 4), effect->valueC, -effect->valueB);
    light = 128;
    if (effect->frame >= 22) {
        light -= (effect->frame - 22) * 16;
    }
    shadowFlareBlastBlue = light;
    shadowFlareBlastGreen = shadowFlareBlastBlue;
    shadowFlareBlastRed = shadowFlareBlastGreen;
    shadowFlareBlastFrame = effect->stepX;
    shadowFlareBlastAnimation = GetSecondOfSet(2, shadowFlareDrawings);
    shadowFlareBlastTexture = GetSpriteOfSet(2, shadowFlareDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&shadowFlareBlastAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 30) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->valueC += effect->stepC;
        if (effect->valueC < 0) {
            effect->valueC = 0x7000;
        }
        if (effect->frame > 4) {
            effect->stepX++;
        }
        if (effect->stepX > 15) {
            effect->stepX = 15;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the picture that spreads over the ground under the explosion of Shadow
 *      Flare.
 * HOW: A half transparent textured quad lies flat on the ground and grows by the same step each
 *      frame. It gets dark from frame 22 and ends at 30.
 * Entry: the running task.
 * Exit: nothing; the quad is drawn. */
/* @implements 0x0057792D ff7 DrawShadowFlareRing */
void DrawShadowFlareRing(void)
{
    s16 turns[2];
    s16 angleZ;
    int theFlags;
    ShownEffectTask *task;
    s16 curCorner3[2];
    s16 corner3Z;
    s16 cornerThree[2];
    s16 cornerThreeZ;
    s16 cornerTwo[2];
    s16 corner1ZUsed;
    PsxQuadShorts *theQuad;
    s16 cornerOne[2];
    s16 corner0Z;
    int theMatrix[4];
    int placeXYStore[2];
    int shiftZ[2];
    DrawingList *quadDepth;
    int interpolation;
    int sizeXHere;
    int scaleY;
    int curScaleZ;
    int spareVar;
    int brightnessNow;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0x400;
    turns[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)theMatrix);
    *(int *)((char *)placeXYStore + 2) = task->x;
    *(int *)((char *)placeXYStore + 6) = task->y;
    *(int *)((char *)shiftZ + 2) = task->z;
    curScaleZ = task->valueC;
    scaleY = curScaleZ;
    sizeXHere = scaleY;
    PsxScaleMatrix((PsxMatrix *)theMatrix, (ScaleWork *)&sizeXHere);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)theMatrix, (PsxMatrixNode *)theMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)theMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)theMatrix);
    theQuad = (PsxQuadShorts *)GetPrimitiveBuffer();
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(0, shadowFlareDrawings));
    cornerOne[0] = 0xfee0;
    cornerOne[1] = 0xfee0;
    corner0Z = 0;
    cornerTwo[0] = 288;
    cornerTwo[1] = 0xfee0;
    corner1ZUsed = 0;
    cornerThree[0] = 0xfee0;
    cornerThree[1] = 288;
    cornerThreeZ = 0;
    curCorner3[0] = 288;
    curCorner3[1] = 288;
    corner3Z = 0;
    brightnessNow = 128;
    if (task->frame >= 22) {
        brightnessNow -= (task->frame - 22) * 16;
    }
    brightnessNow = brightnessNow | brightnessNow * 256 | brightnessNow << 16;
    quadDepth = PsxRotAverage4((QuadCorners *)cornerOne, (SmokeEffectTask *)cornerTwo, (TrailEdge *)cornerThree, (SmokeEffectTask *)curCorner3, (int)&interpolation, &theFlags);
    theQuad->tag = theQuad->tag & 0xffffff | 0x9000000;
    *(u8 *)((char *)theQuad + 7) = 44;
    theQuad->colour = brightnessNow | 0x2e000000;
    theQuad->texturePage = 79;
    theQuad->palette = 0x7908;
    theQuad->uv0 = 0x8000;
    theQuad->uv1 = 0x8080;
    theQuad->uv2 = 0xff00;
    theQuad->uv3 = 0xff80;
    DrawPsxPrimitive((PsxPacket *)theQuad);
    effectPacketPointer = (PsxTexturedPacket *)theQuad;
    if (task->frame >= 30) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC += task->stepC;
        if (task->valueC < 0) {
            task->valueC = 0x7000;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Runs the orbs of Shadow Flare: they fly into the target from all sides and
 *      burst out again, with the light background and the hit.
 * HOW: For 18 frames one orb a frame starts 5200 away, in a direction from a list, and reaches
 *      the middle in 8 frames. Frames 25 to 36 start two flickers a frame. From frame 46 eight
 *      orbs a frame fly outwards, four in directions of the list and four in random ones. The
 *      background goes to white over 10 frames and back from frame 71. Frame 65 shows the hit
 *      without the reaction of the target, or the barrier of the target. The task ends at 77.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00577B7E ff7 RunShadowFlareOrbs */
void RunShadowFlareOrbs(void)
{
    int turnMatrix[8];
    MovingEffectTask *running;
    EffectTask *theFlickerTask;
    s16 orbPlace[2];
    s16 offsetZ;
    int oneSpread;
    int range;
    int i;
    MovingEffectTask *orbTask;
    s16 anglesUsed[2];
    s16 theAngleZ;
    ImpactRecord *message;
    s16 fade;

    if (battlePaused) {
    } else {
        running = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (running->stepX < 18) {
            orbTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawShadowFlareOrb)];
            anglesUsed[0] = shadowFlareOrbTurnsX[running->stepX];
            anglesUsed[1] = shadowFlareOrbTurnsY[running->stepX];
            theAngleZ = 0;
            PsxRotMatrix((EffectScratchVector *)anglesUsed, (PsxTurnMatrix *)turnMatrix);
            orbPlace[0] = 0x1450;
            orbPlace[1] = 0;
            offsetZ = 0;
            PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)orbPlace, (PointWork *)orbPlace);
            orbPlace[0] += running->x;
            orbPlace[1] += running->y;
            offsetZ += running->z;
            *(Block8 *)((char *)orbTask + 4) = *(Block8 *)orbPlace;
            orbTask->stepX = (running->x - orbPlace[0]) / 8;
            orbTask->stepY = (running->y - orbPlace[1]) / 8;
            orbTask->stepZ = (running->z - offsetZ) / 8;
            orbTask->valueC = -(running->valueC >> 2);
            orbTask->valueD = 0;
            running->stepX++;
        }
        if (running->frame > 24 && running->frame < 37) {
            range = 0xa28;
            oneSpread = range >> 1;
            for (i = 0; i < 2; i++) {
                theFlickerTask = &effectTasks[StartEffectTask((int)DrawShadowFlareFlicker)];
                theFlickerTask->x = running->x + rand() % range - oneSpread;
                theFlickerTask->y = running->y + rand() % range - oneSpread;
                theFlickerTask->z = running->z + rand() % range - oneSpread;
            }
        }
        if (running->stepX < 62 && running->frame > 45) {
            for (i = 0; i < 4; i++) {
                oneSpread = running->stepX - 18;
                orbTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawShadowFlareOrb)];
                anglesUsed[0] = shadowFlareOrbTurnsX[oneSpread];
                anglesUsed[1] = shadowFlareOrbTurnsY[oneSpread];
                theAngleZ = 0;
                PsxRotMatrix((EffectScratchVector *)anglesUsed, (PsxTurnMatrix *)turnMatrix);
                orbPlace[0] = 0x1450;
                orbPlace[1] = 0;
                offsetZ = 0;
                PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)orbPlace, (PointWork *)orbPlace);
                orbPlace[0] += running->x;
                orbPlace[1] += running->y;
                offsetZ += running->z;
                *(Block8 *)((char *)orbTask + 4) = *(Block8 *)((char *)running + 4);
                orbTask->stepX = (orbPlace[0] - running->x) / 21;
                orbTask->stepY = (orbPlace[1] - running->y) / 21;
                orbTask->stepZ = (offsetZ - running->z) / 21;
                orbTask->valueC = 0;
                orbTask->stepC = rand() % 0x1c00 + 0x400;
                orbTask->valueD = 1;
                running->stepX++;
            }
            for (i = 0; i < 4; i++) {
                orbTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawShadowFlareOrb)];
                range = rand() % 0x1000;
                oneSpread = rand() % 0x1000;
                anglesUsed[0] = range;
                anglesUsed[1] = oneSpread;
                theAngleZ = 0;
                PsxRotMatrix((EffectScratchVector *)anglesUsed, (PsxTurnMatrix *)turnMatrix);
                orbPlace[0] = 0x1450;
                orbPlace[1] = 0;
                offsetZ = 0;
                PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)orbPlace, (PointWork *)orbPlace);
                orbPlace[0] += running->x;
                orbPlace[1] += running->y;
                offsetZ += running->z;
                *(Block8 *)((char *)orbTask + 4) = *(Block8 *)((char *)running + 4);
                orbTask->stepX = (orbPlace[0] - running->x) / 21;
                orbTask->stepY = (orbPlace[1] - running->y) / 21;
                orbTask->stepZ = (offsetZ - running->z) / 21;
                orbTask->valueC = 0;
                orbTask->stepC = rand() % 0x1c00 + 0x400;
                orbTask->valueD = 1;
            }
        }
        if (running->frame == 24) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)running + 4)), 373);
        } else if (running->frame == 45) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)running + 4)), 374);
        }
        if (running->frame < 10) {
            shadowFlareBackBlue = 255;
            shadowFlareBackGreen = shadowFlareBackBlue;
            shadowFlareBackRed = shadowFlareBackGreen;
            shadowFlareBackOn = 1;
            fade = running->frame * 409;
        } else if (running->frame >= 71) {
            fade = 0x1000 - (running->frame - 71) * 682;
            if (fade < 0) {
                fade = 0;
            }
        } else {
            fade = 0x1000;
        }
        if (running->frame == 65) {
            if (barrierTargets & 1 << shadowFlareTarget) {
                message = NewEffectMessage(6);
            } else {
                message = NewEffectMessage(9);
            }
            message->target = shadowFlareTarget;
        }
        if (running->frame >= 77) {
            shadowFlareBackOn = 0;
            running->state = 0xffff;
        }
        shadowFlareBackFade = fade;
        running->frame++;
    }
}

/* WHAT IT DOES: Draws one flicker at the target of Shadow Flare.
 * HOW: Plays the frames of the orb in the order of a list, first backwards to frame 0 and then
 *      forwards again. The task ends at frame 11.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0057821F ff7 DrawShadowFlareFlicker */
void DrawShadowFlareFlicker(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    shadowFlareFlickerFrame = shadowFlareFlickerFrames[task->frame];
    shadowFlareFlickerAnimation = GetSecondOfSet(1, shadowFlareDrawings);
    shadowFlareFlickerTexture = GetSpriteOfSet(1, shadowFlareDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&shadowFlareFlickerAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one orb of Shadow Flare that flies in or out.
 * HOW: An orb that flies in gets smaller, plays its animation forwards and ends at frame 7. One
 *      that flies out keeps a random size, plays it backwards at half the speed, gets dark from
 *      frame 8 and ends at 14. An orb that flies in takes the colour that was set last.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005782E8 ff7 DrawShadowFlareOrb */
void DrawShadowFlareOrb(void)
{
    MovingEffectTask *task;
    s16 lastFrame;
    s16 scale;
    s16 level;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->valueD) {
        scale = task->stepC;
        shadowFlareOrbFrame = 7 - (task->frame >> 1);
        lastFrame = 14;
        level = 128;
        if (task->frame >= 8) {
            level -= (task->frame - 8) * 21;
        }
        shadowFlareOrbBlue = level;
        shadowFlareOrbGreen = shadowFlareOrbBlue;
        shadowFlareOrbRed = shadowFlareOrbGreen;
    } else {
        scale = 0x2000 - task->frame * 512;
        shadowFlareOrbFrame = task->frame;
        lastFrame = 7;
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), scale, task->valueC);
    shadowFlareOrbAnimation = GetSecondOfSet(1, shadowFlareDrawings);
    shadowFlareOrbTexture = GetSpriteOfSet(1, shadowFlareDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&shadowFlareOrbAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= lastFrame) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
    }
}

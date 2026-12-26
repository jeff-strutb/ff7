#include "game.h"

/* WHAT IT DOES: Loads the models, sprites and sounds of the attack Emerald Laser.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two sprites and four models of the folder weapon/beam1 with keep kind 0: bubbles, an
 *      explosion, and the beam and the light at its start in two colours.
 * Entry: nothing.
 * Exit: the set of the attack is loaded, with its two sound sets. */
/* @implements 0x00447A20 ff7 LoadEmeraldLaserEffect */
void LoadEmeraldLaserEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !emeraldLaserSet) {
        myDrawingCount = 6;
        drawings = emeraldLaserFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("weapon/beam1", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&emeraldLaserSet, (void *)resourcePart);
        LoadSoundSets(emeraldLaserSounds);
    }
}

/* WHAT IT DOES: Starts the attack Emerald Laser of the Eyes of Emerald Weapon with the first of
 *      its two colours.
 * HOW: Notes the colour, loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00447AC1 ff7 StartEmeraldLaserFirstColour */
void StartEmeraldLaserFirstColour(int targets, int user)
{
    emeraldLaserSecondColour = 0;
    LoadEmeraldLaserEffect();
    StartEmeraldLaserTasks(targets, user);
}

/* WHAT IT DOES: Starts the attack Emerald Laser of the Eyes of Emerald Weapon with the second
 *      of its two colours.
 * HOW: Notes the colour, loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00447AE5 ff7 StartEmeraldLaserSecondColour */
void StartEmeraldLaserSecondColour(int targets, int user)
{
    emeraldLaserSecondColour = 1;
    LoadEmeraldLaserEffect();
    StartEmeraldLaserTasks(targets, user);
}

/* WHAT IT DOES: Starts the tasks of Emerald Laser.
 * HOW: Starts the task that changes the packet buffers of the effects and the one that prepares
 *      the beam. Only the first actor of the mask is shot at.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: attacker, target and mask are noted. */
/* @implements 0x00447B09 ff7 StartEmeraldLaserTasks */
void StartEmeraldLaserTasks(int targets, int user)
{
    int targetCount;
    int theI;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PrepareEmeraldLaser);
    emeraldLaserTargetMask = targets;
    theI = 0;
    for (targetCount = 0; theI < 10; theI++) {
        if (targets & 1 << theI) {
            targetCount++;
            if (targetCount == 1) {
                emeraldLaserTarget = theI;
            }
        }
    }
    emeraldLaserUser = user;
}

/* WHAT IT DOES: Works out the place of the target and starts the task that runs the attack.
 * HOW: The place is the middle of the target; beside it stands its radius and 256. Ends at
 *      once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00447B9A ff7 PrepareEmeraldLaser */
void PrepareEmeraldLaser(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunEmeraldLaser)];
    task->valueC = 0;
    GetActorBonePosition(emeraldLaserTarget, battleActorStates[emeraldLaserTarget].centerPart, (PointWork *)&emeraldLaserTargetX);
    emeraldLaserTargetRadius = battleActorStates[emeraldLaserTarget].bodyRadius + 256;
}

/* WHAT IT DOES: Runs Emerald Laser: the light, the beam, the explosions, the bubbles, the
 *      sounds and the hit.
 * HOW: Each frame takes the place of the attacker anew. The light at the attacker starts on
 *      frame 1 and the beam on frame 6. On frame 16 three explosions start within 400 units of
 *      the target, each up to five frames later. From frame 18 to 21 ten bubbles a frame fly
 *      off the target on all sides. On frame 26 the target shows its hit. Ends on frame 40 and
 *      frees the two sounds. The direction from the attacker to the target is worked out as
 *      well, but nothing reads it. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00447C28 ff7 RunEmeraldLaser */
void RunEmeraldLaser(void)
{
    int myPan;
    MovingEffectTask *bubble;
    EffectTask *task;
    MovingEffectTask *part;
    int unused;
    int distance;
    int factor;
    int size;
    int theI;

    GetActorBonePosition(emeraldLaserUser, battleActorStates[emeraldLaserUser].centerPart, (PointWork *)&emeraldLaserAttackerX);
    emeraldLaserAttackerRadius = battleActorStates[emeraldLaserUser].bodyRadius + 256;
    emeraldLaserDirectionX = emeraldLaserTargetX - emeraldLaserAttackerX;
    emeraldLaserDirectionY = emeraldLaserTargetY - emeraldLaserAttackerY;
    emeraldLaserDirectionZ = emeraldLaserTargetZ - emeraldLaserAttackerZ;
    PsxVectorNormal((EffectScratchWork *)&emeraldLaserDirectionX, (EffectScratchWork *)&emeraldLaserDirectionX);
    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (task->frame == 1) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldLaserLight)];
            part->stepX = 0x6000;
            part->stepY = part->stepX / 5;
        }
        if (task->frame == 6) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldLaserBeam)];
            part->stepX = 0x666;
        }
        if (task->frame == 16) {
            size = 0x2440;
            for (theI = 0; theI < 3; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldLaserExplosion)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)&emeraldLaserTargetX;
                part->x += 400 - rand() % 800;
                part->y += 400 - rand() % 800;
                part->z += 400 - rand() % 800;
                factor = rand() % 0xa00 + 0xc00;
                part->stepX = size * factor >> 12;
                part->valueC = rand() % 6;
            }
        }
        if (task->frame >= 18 && task->frame <= 21) {
            size = 0x666;
            for (theI = 0; theI < 10; theI++) {
                bubble = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldLaserBubble)];
                factor = rand() % 0x1000;
                distance = (emeraldLaserTargetRadius >> 1) + rand() % 100;
                bubble->x = emeraldLaserTargetX + (PsxCos(factor) * distance >> 12);
                bubble->y = emeraldLaserTargetY + rand() % 180 + 30;
                bubble->z = emeraldLaserTargetZ + (PsxSin(factor) * distance >> 12);
                distance = rand() % 180 + 50;
                bubble->stepX = PsxCos(factor) * distance >> 12;
                bubble->stepY = -(rand() % 60 + 20);
                bubble->stepZ = PsxSin(factor) * distance >> 12;
                factor = rand() % 0xa00 + 0x800;
                bubble->valueC = size * factor >> 12;
            }
        }
        if (task->frame == 7) {
            PlayEffectSound(40, GetSoundPan((EffectScratchVector *)&emeraldLaserAttackerX), 577);
        }
        if (task->frame == 16) {
            myPan = GetSoundPan((EffectScratchVector *)&emeraldLaserTargetX);
            PlayEffectSound(41, myPan, 466);
            PlayEffectSound(42, myPan, 466);
        }
        if (task->frame == 26) {
            ShowTargetHit(emeraldLaserTarget);
        }
        if (task->frame >= 40) {
            task->state = 0xffff;
            UnloadSoundEffect(577, 15);
            UnloadSoundEffect(466, 15);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one bubble that flies off the target.
 * HOW: A sprite that faces the camera. It moves by its speed, sideways slower by an eighth each
 *      frame and upward faster by an eighth. It gets dark from frame 10 on and ends after frame
 *      16. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004480C2 ff7 DrawEmeraldLaserBubble */
void DrawEmeraldLaserBubble(void)
{
    MovingEffectTask *task;
    u8 light;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame >= 10) {
        light = 128 - (task->frame - 10) * 21;
    } else {
        light = 128;
    }
    emeraldLaserBubbleBlue = light;
    emeraldLaserBubbleGreen = emeraldLaserBubbleBlue;
    emeraldLaserBubbleRed = emeraldLaserBubbleGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 3));
    emeraldLaserBubbleAnimation = GetSecondOfSet(0, emeraldLaserSet);
    emeraldLaserBubbleTexture = GetSpriteOfSet(0, emeraldLaserSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&emeraldLaserBubbleAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 16) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepX -= task->stepX >> 3;
        task->stepY += task->stepY >> 3;
        task->stepZ -= task->stepZ >> 3;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one explosion at the target.
 * HOW: Waits its own number of frames first. The sprite faces the camera; it has its own
 *      colours in the first colour of the attack and is yellow in the second. It ends after 16
 *      frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00448261 ff7 DrawEmeraldLaserExplosion */
void DrawEmeraldLaserExplosion(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->valueC > 0) {
        if (!battlePaused) {
            task->valueC--;
        }
    } else {
        if (emeraldLaserSecondColour) {
            emeraldLaserExplosionRed = 128;
            emeraldLaserExplosionGreen = 112;
            emeraldLaserExplosionBlue = 32;
        } else {
            emeraldLaserExplosionRed = 128;
            emeraldLaserExplosionGreen = 128;
            emeraldLaserExplosionBlue = 128;
        }
        emeraldLaserExplosionFrame = task->frame;
        PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 3));
        emeraldLaserExplosionAnimation = GetSecondOfSet(1, emeraldLaserSet);
        emeraldLaserExplosionTexture = GetSpriteOfSet(1, emeraldLaserSet);
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&emeraldLaserExplosionAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        if (task->frame >= 15) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws the beam from the attacker to the target.
 * HOW: The model is laid along the way and turned about it so that its flat side faces the
 *      camera. It is stretched to the distance, for which 1525 is the length of the model, and
 *      reaches that length in 3 frames. It is 0.4 times as wide as the model. It fades from
 *      frame 4 on and ends after frame 10. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00448392 ff7 DrawEmeraldLaserBeam */
void DrawEmeraldLaserBeam(void)
{
    int matrix[4];
    int onePlaceXY[2];
    int placeZSpace[2];
    EffectTask *task;
    s16 footPoint[2];
    s16 nearestZ;
    int flatX;
    int flatYHeld;
    int flatWayZ;
    int notUsed[2];
    int thisSquaredLength;
    int number;
    int flatSquare;
    s16 ownTurns[2];
    s16 ownAngleZ;
    int wayMatrix[8];
    int wayX;
    int sideY;
    int myAxisZ;
    int spare;
    int thisToCameraX;
    int thisToCameraY;
    int toCameraZ;
    int thisUnused;
    int thisBeamX;
    int beam_y_here;
    int beamZDirectionKept;
    int unused;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    flatX = emeraldLaserTargetX - emeraldLaserAttackerX;
    flatYHeld = 0;
    flatWayZ = emeraldLaserTargetZ - emeraldLaserAttackerZ;
    flatSquare = PsxVectorNormal((EffectScratchWork *)&flatX, (EffectScratchWork *)&flatX);
    number = AngleBetweenVectors((ScaleWork *)emeraldLaserBeamAxis, (ScaleWork *)&flatX, (EffectScratchWork *)&thisBeamX);
    BuildAxisAngleMatrix(number, (PsxMatrix *)wayMatrix, (EffectScratchWork *)&thisBeamX);
    thisBeamX = emeraldLaserTargetX - emeraldLaserAttackerX;
    beam_y_here = emeraldLaserTargetY - emeraldLaserAttackerY;
    beamZDirectionKept = emeraldLaserTargetZ - emeraldLaserAttackerZ;
    thisSquaredLength = PsxVectorNormal((EffectScratchWork *)&thisBeamX, (EffectScratchWork *)&thisBeamX);
    number = AngleBetweenVectors((ScaleWork *)&flatX, (ScaleWork *)&thisBeamX, (EffectScratchWork *)&thisToCameraX);
    BuildAxisAngleMatrix(number, (PsxMatrix *)matrix, (EffectScratchWork *)&thisToCameraX);
    PsxMulMatrix2((PsxMatrix *)matrix, (PsxMatrixNode *)wayMatrix);
    wayX = emeraldLaserTargetX - emeraldLaserAttackerX;
    sideY = emeraldLaserTargetY - emeraldLaserAttackerY;
    myAxisZ = emeraldLaserTargetZ - emeraldLaserAttackerZ;
    thisToCameraX = cameraEyeX - emeraldLaserAttackerX;
    thisToCameraY = cameraEyeY - emeraldLaserAttackerY;
    toCameraZ = cameraEyeZ - emeraldLaserAttackerZ;
    number = wayX * thisToCameraX + sideY * thisToCameraY + myAxisZ * toCameraZ >> 12;
    *(int *)footPoint = *(int *)&emeraldLaserAttackerX;
    *(int *)&nearestZ = *(int *)&emeraldLaserAttackerZ;
    footPoint[0] += number * thisBeamX >> 12;
    footPoint[1] += number * beam_y_here >> 12;
    nearestZ += number * beamZDirectionKept >> 12;
    thisToCameraX = cameraEyeX - footPoint[0];
    thisToCameraY = cameraEyeY - footPoint[1];
    toCameraZ = cameraEyeZ - nearestZ;
    PsxVectorNormal((EffectScratchWork *)&thisToCameraX, (EffectScratchWork *)&thisToCameraX);
    number = AngleBetweenVectors((ScaleWork *)emeraldLaserFaceAxis, (ScaleWork *)&thisToCameraX, (EffectScratchWork *)&wayX);
    PsxOuterProduct12((ScaleWork *)&thisBeamX, (ScaleWork *)&thisToCameraX, (EffectScratchWork *)&wayX);
    if (sideY > 0) {
        number = -number;
    }
    ownTurns[0] = number;
    ownTurns[1] = 0;
    ownAngleZ = 0;
    PsxRotMatrix((EffectScratchVector *)ownTurns, (PsxTurnMatrix *)matrix);
    *(int *)((char *)onePlaceXY + 2) = emeraldLaserAttackerX;
    *(int *)((char *)onePlaceXY + 6) = emeraldLaserAttackerY;
    *(int *)((char *)placeZSpace + 2) = emeraldLaserAttackerZ;
    PsxMulMatrix2((PsxMatrix *)wayMatrix, (PsxMatrixNode *)matrix);
    number = (PsxSquareRoot0(thisSquaredLength) << 12) / 0x5f5;
    if (task->frame < 3) {
        number = number / 3 * task->frame;
    }
    scaleX = number;
    scaleZ = task->stepX;
    curScaleY = scaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet((emeraldLaserSecondColour != 0) + 2, emeraldLaserSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 4) {
        request->fade = (task->frame - 4) * 682;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 10) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the light at the attacker from which the beam comes.
 * HOW: A model that faces the camera. For 6 frames it shrinks from six times its size to about
 *      half of it, first fast and then slower, and gets brighter. It fades from frame 10 on and
 *      ends after frame 16. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00448842 ff7 DrawEmeraldLaserLight */
void DrawEmeraldLaserLight(void)
{
    int curSpare[8];
    EffectTask *light;
    int thisUnused[7];
    ModelDrawRequest *request;
    int unused[4];

    light = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)&emeraldLaserAttackerX, light->stepX, -(light->stepX >> 3));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet((emeraldLaserSecondColour != 0) + 4, emeraldLaserSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (light->frame < 6) {
        request->fade = 0x1000 - light->frame * 682;
    } else if (light->frame >= 10) {
        request->fade = (light->frame - 10) * 682;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (light->frame >= 16) {
        light->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (light->frame < 6) {
            light->stepX -= light->stepY;
            light->stepY -= light->stepY / 9;
        }
        light->frame++;
    }
}

#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 7 models and sprites from the folder
 *      LIMIT/GLENADE.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00471F40 ff7 LoadGrenadeBombDrawings */
void LoadGrenadeBombDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !grenadeBombDrawings) {
        fileCount = 7;
        files = grenadeBombFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/GLENADE", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&grenadeBombDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and the sound of Barret's limit break Grenade Bomb.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00471FD0 ff7 PlayGrenadeBomb */
int PlayGrenadeBomb(int targetMask, int actor)
{
    LoadGrenadeBombDrawings();
    StartGrenadeBomb(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the task that runs Grenade Bomb at the middle of all targets.
 * HOW: The place is moved 10 upwards. The acting actor is not used.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00471FEC ff7 StartGrenadeBomb */
void StartGrenadeBomb(int targetMask, int actor)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunGrenadeBomb)];
    GetTargetsCentre(grenadeBombTargetMask = targetMask, (PointWork *)((int)task + 4));
    task->y -= 10;
}

/* WHAT IT DOES: Runs Grenade Bomb frame by frame: one great explosion that hits all targets.
 * HOW: Frame 40 makes the screen dark, plays the sound and starts the wave; the screen gets
 *      light again from the next frame on. Frame 43 starts the fireball, the glow round it, the
 *      splinters and the ring of smoke. In frame 65 the battle is told of the hit of every
 *      target, whose animations are stopped, and the task ends.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0047203F ff7 RunGrenadeBomb */
void RunGrenadeBomb(void)
{
    MovingEffectTask *newTask;
    int ownUnused;
    int target;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 40) {
            FadeScreenToWhite(1);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 250);
        }
        if (task->frame == 41) {
            FadeScreenFromWhite(3);
        }
        if (task->frame == 40) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGrenadeBombWave)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 43) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGrenadeBombFireball)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
            newTask->stepX = 0;
            newTask->stepY = 0;
            newTask->stepZ = 0;
        }
        if (task->frame == 43) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGrenadeBombGlow)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 43) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartGrenadeBombSplinters)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 43) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartGrenadeBombSmoke)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 65) {
            for (target = 0; target < 10; target++) {
                if (grenadeBombTargetMask & 1 << target) {
                    ShowTargetHit(target);
                    actorLooks[target].speedState = 3;
                }
            }
        }
        if (task->frame == 65) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the fireball of the explosion.
 * HOW: Three models are drawn on the same place, the third one with a size of its own on top.
 *      They grow evenly to an eighth of their size in 20 frames and turn; in the last 10 they
 *      fade to black. The size is kept for the ring of smoke.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0047226D ff7 DrawGrenadeBombFireball */
void DrawGrenadeBombFireball(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *task;
    ScaleWork *thisScale;
    int frames;

    task = &effectTasks[currentEffectTask];
    grenadeBombFireballAModel = GetDrawingOfSet(0, grenadeBombDrawings);
    grenadeBombFireballBModel = GetDrawingOfSet(1, grenadeBombDrawings);
    grenadeBombFireballCModel = GetDrawingOfSet(6, grenadeBombDrawings);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    thisScale = (ScaleWork *)((int)matrix + 30);
    frames = task->frame;
    if (frames < 10) {
        grenadeBombFireballCFade = 0;
        grenadeBombFireballBFade = grenadeBombFireballCFade;
        grenadeBombFireballAFade = grenadeBombFireballBFade;
    } else {
        frames -= 10;
        if (frames < 10) {
            grenadeBombFireballCFade = (frames << 12) / 10;
            grenadeBombFireballBFade = grenadeBombFireballCFade;
            grenadeBombFireballAFade = grenadeBombFireballBFade;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxRotMatrix((EffectScratchVector *)((int)task + 12), matrix);
    matrix->transX = task->x;
    matrix->transY = task->y;
    matrix->transZ = task->z;
    thisScale->scaleZ = task->frame * 512 / 20;
    thisScale->scaleY = thisScale->scaleZ;
    thisScale->scaleX = thisScale->scaleY;
    grenadeBombFireballSize = thisScale->scaleX;
    PsxScaleMatrix((PsxMatrix *)matrix, thisScale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    grenadeBombPacketPointer = DrawEffectModel((ModelDrawRequest *)&grenadeBombFireballAModel, battleOrderingTable + 112, 12, grenadeBombPacketPointer);
    grenadeBombPacketPointer = DrawEffectModel((ModelDrawRequest *)&grenadeBombFireballBModel, battleOrderingTable + 112, 12, grenadeBombPacketPointer);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)grenadeBombFireballScaleC);
    PsxSetRotMatrix(matrix);
    grenadeBombPacketPointer = DrawEffectModel((ModelDrawRequest *)&grenadeBombFireballCModel, battleOrderingTable + 112, 12, grenadeBombPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->stepY += 0xffc0;
    }
}

/* WHAT IT DOES: Draws the glow round the fireball.
 * HOW: The model grows evenly to a quarter of its size in 20 frames. It is half faded for the
 *      first 10 and fades away in the last 10.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004724DC ff7 DrawGrenadeBombGlow */
void DrawGrenadeBombGlow(void)
{
    EffectScratchWork *viewMatrix;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    grenadeBombGlowModel = GetDrawingOfSet(2, grenadeBombDrawings);
    frames = task->frame;
    if (frames < 10) {
        grenadeBombGlowFade = 0x800;
    } else {
        frames -= 10;
        if (frames < 10) {
            grenadeBombGlowFade = frames * 0x800 / 10 + 0x800;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    grenadeBombGlowScaleZ = task->frame * 0x400 / 20;
    grenadeBombGlowScaleY = grenadeBombGlowScaleZ;
    grenadeBombGlowScaleX = grenadeBombGlowScaleY;
    grenadeBombGlowX = task->x;
    grenadeBombGlowY = task->y;
    grenadeBombGlowZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&grenadeBombGlowScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    grenadeBombPacketPointer = DrawEffectModel((ModelDrawRequest *)&grenadeBombGlowModel, battleOrderingTable + 112, 12, grenadeBombPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Throws seven splinters out of the explosion in each of six frames.
 * HOW: Each splinter flies upwards at 500 to 999 units per frame, leaning over by up to 768 in
 *      a random direction, with a random turn and size. Its state is used as the number of its
 *      picture, one of three.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00472635 ff7 StartGrenadeBombSplinters */
void StartGrenadeBombSplinters(void)
{
    DebrisEffectTask *newTask;
    PsxMatrix *turnMatrix;
    int index;
    EffectScratchVector *vector;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        vector = (EffectScratchVector *)GetScratchpad(0);
        turnMatrix = (PsxMatrix *)((int)vector + 8);
        for (index = 0; index < 7; index++) {
            newTask = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawGrenadeBombSplinter)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
            vector->x = 0;
            vector->y = rand() & 0xfff;
            vector->z = rand() % 0x600 - 768;
            PsxRotMatrixYXZ(vector, turnMatrix);
            vector->x = 0;
            vector->y = -(rand() % 500 + 500);
            vector->z = 0;
            PsxApplyMatrixSV(turnMatrix, vector, (PointWork *)((int)newTask + 12));
            newTask->turnZ = 0;
            newTask->turnY = 0;
            newTask->turnX = 0;
            newTask->turnStepX = (u8)rand() - 128;
            newTask->turnStepY = (u8)rand() - 128;
            newTask->turnStepZ = (u8)rand() - 128;
            newTask->size = rand() % 0x1000 + 0x1000;
            newTask->state = rand() % 3;
        }
        task->frame++;
        if (task->frame > 5) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splinter and moves it on.
 * HOW: It turns about all three axes. Each frame it keeps fifteen sixteenths of its speed and
 *      gets 50 more downwards. After 10 frames it is drawn half through and gets darker for 5
 *      more.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the picture.
 * Exit: nothing. */
/* @implements 0x004727FA ff7 DrawGrenadeBombSplinter */
void DrawGrenadeBombSplinter(void)
{
    PsxTurnMatrix *turnMatrix;
    EffectScratchVector *theTurn;
    DebrisEffectTask *task;
    ScaleWork *thisScale;
    int frames;

    task = (DebrisEffectTask *)&effectTasks[currentEffectTask];
    grenadeBombSplinterAnimation = GetSecondOfSet(3, grenadeBombDrawings);
    grenadeBombSplinterTexture = GetSpriteOfSet(3, grenadeBombDrawings);
    theTurn = (EffectScratchVector *)GetScratchpad(0);
    turnMatrix = (PsxTurnMatrix *)((int)theTurn + 8);
    thisScale = (ScaleWork *)((int)turnMatrix + 30);
    frames = task->frame;
    if (frames < 10) {
        grenadeBombSplinterColour = 0x2c808080;
    } else {
        frames -= 10;
        if (frames < 5) {
            grenadeBombSplinterBlue = frames * -128 / 5 + 128;
            grenadeBombSplinterGreen = grenadeBombSplinterBlue;
            *(u8 *)&grenadeBombSplinterColour = grenadeBombSplinterGreen;
            grenadeBombSplinterCode = 46;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    theTurn->x = task->turnX * 16;
    theTurn->y = task->turnY * 16;
    theTurn->z = task->turnZ * 16;
    PsxRotMatrixYXZ(theTurn, (PsxMatrix *)turnMatrix);
    turnMatrix->transX = task->x;
    turnMatrix->transY = task->y;
    turnMatrix->transZ = task->z;
    thisScale->scaleZ = task->size;
    thisScale->scaleY = thisScale->scaleZ;
    thisScale->scaleX = thisScale->scaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, thisScale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix(turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    grenadeBombSplinterFrame = task->state;
    grenadeBombPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&grenadeBombSplinterAnimation, battleOrderingTable + 112, 12, grenadeBombPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepX = task->stepX * 0xf00 >> 12;
        task->stepY = (task->stepY * 0xf00 >> 12) + 50;
        task->stepZ = task->stepZ * 0xf00 >> 12;
        task->turnX += task->turnStepX;
        task->turnY += task->turnStepY;
        task->turnZ += task->turnStepZ;
    }
}

/* WHAT IT DOES: Starts four puffs of smoke per frame on a ring round the explosion, for 15
 *      frames.
 * HOW: Each puff gets a random direction along the ground and a random size of 0x1000 to
 *      0x17FF. Its distance is 18,000 units times the size of the fireball.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00472AAD ff7 StartGrenadeBombSmoke */
void StartGrenadeBombSmoke(void)
{
    MovingEffectTask *newTask;
    int index;
    EffectTask *task;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 4; index++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGrenadeBombSmoke)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
            angle = rand() & 0xfff;
            newTask->stepX = PsxSin(angle) * 0x4650 >> 12;
            newTask->stepY = 0;
            newTask->stepZ = PsxCos(angle) * 0x4650 >> 12;
            newTask->target = rand() % 0x800 + 0x1000;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of smoke that is pushed outwards by the fireball.
 * HOW: The puff stands at its direction times the present size of the fireball and plays its
 *      sprite frame by frame, facing the camera.
 * Entry: the task slot of the running effect (currentEffectTask); target is the size here.
 * Exit: nothing; the task ends after the last frame of the sprite. */
/* @implements 0x00472BBB ff7 DrawGrenadeBombSmoke */
void DrawGrenadeBombSmoke(void)
{
    EffectScratchVector *place;
    MovingEffectTask *puff;

    puff = (MovingEffectTask *)&effectTasks[currentEffectTask];
    grenadeBombSmokeAnimation = GetSecondOfSet(4, grenadeBombDrawings);
    grenadeBombSmokeTexture = GetSpriteOfSet(4, grenadeBombDrawings);
    place = (EffectScratchVector *)GetScratchpad(0);
    place->x = puff->x + (puff->stepX * grenadeBombFireballSize >> 12);
    place->y = puff->y;
    place->z = puff->z + (puff->stepZ * grenadeBombFireballSize >> 12);
    PlaceScaledBillboard(place, puff->target, 0);
    grenadeBombSmokeFrame = puff->frame;
    grenadeBombPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&grenadeBombSmokeAnimation, battleOrderingTable + 112, 12, grenadeBombPacketPointer);
    if (!battlePaused && grenadeBombSmokeAnimation) {
        puff->frame++;
        if (puff->frame >= grenadeBombSmokeAnimation->kind->frameCount) {
            puff->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the wave that runs outwards when the bomb goes off.
 * HOW: The model grows evenly to twice its size and fades to black in 10 frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00472CEA ff7 DrawGrenadeBombWave */
void DrawGrenadeBombWave(void)
{
    EffectScratchWork *viewMatrix;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    grenadeBombWaveModel = GetDrawingOfSet(5, grenadeBombDrawings);
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    grenadeBombWaveFade = (task->frame << 12) / 10;
    grenadeBombWaveScaleZ = (task->frame << 13) / 10;
    grenadeBombWaveScaleY = grenadeBombWaveScaleZ;
    grenadeBombWaveScaleX = grenadeBombWaveScaleY;
    grenadeBombWaveX = task->x;
    grenadeBombWaveY = task->y;
    grenadeBombWaveZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&grenadeBombWaveScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    grenadeBombPacketPointer = DrawEffectModel((ModelDrawRequest *)&grenadeBombWaveModel, battleOrderingTable + 112, 12, grenadeBombPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = 0xffff;
        }
    }
}

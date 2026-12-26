#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 5 models and sprites from the folder
 *      LIMIT/RAKUIN.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the effect are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00496AC0 ff7 LoadFuryBrandDrawings */
void LoadFuryBrandDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !furyBrandDrawings) {
        fileCount = 5;
        files = furyBrandFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/RAKUIN", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&furyBrandDrawings, (void *)drawResources);
        LoadSoundSets(furyBrandSounds);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Aerith's limit break Fury Brand.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00496B61 ff7 PlayFuryBrand */
int PlayFuryBrand(int targetMask, int actor)
{
    LoadFuryBrandDrawings();
    StartFuryBrand(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Fury Brand for every target and the task of its sounds.
 * HOW: The sounds come from the middle of all targets.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00496B7D ff7 StartFuryBrand */
void StartFuryBrand(int targetMask, int actor)
{
    int soundTask;

    ForEachTarget(targetMask, actor, 0, (int)StartFuryBrandOnTarget);
    soundTask = StartEffectTask((int)PlayFuryBrandSounds) * 32 + (int)&effectTasks[0].state;
    GetTargetsCentre(targetMask, (PointWork *)(soundTask + 4));
}

/* WHAT IT DOES: Starts the task that runs Fury Brand on one target.
 * HOW: The task keeps the target as its state, the middle of its body as its place, and its
 *      radius as the way towards the camera.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x00496BCB ff7 StartFuryBrandOnTarget */
void StartFuryBrandOnTarget(int target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunFuryBrand)];
    task->state = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
    task->valueC = -battleActorStates[target].bodyRadius;
}

/* WHAT IT DOES: Runs Fury Brand on one target: three marks, sparks, and light that rises from
 *      the ground.
 * HOW: The marks start in frames 55, 57 and 59, the first two leaning to opposite sides, the
 *      third upright with another picture; the screen turns white for a frame with each. From
 *      frame 65 to 69 three sparks per frame start on a circle of 400 units round the target.
 *      Frame 75 starts the rings and the wave on the ground; in frame 85 the battle is told of
 *      the effect and the task ends.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the target.
 * Exit: nothing. */
/* @implements 0x00496C35 ff7 RunFuryBrand */
void RunFuryBrand(void)
{
    MovingEffectTask *newTask;
    int index;
    ShownEffectTask *task;
    int angle;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 55) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFuryBrandMark)];
            newTask->state = 0;
            newTask->x = task->x;
            newTask->y = 0;
            newTask->z = task->z;
            newTask->stepX = 0;
            newTask->stepY = 0;
            newTask->stepZ = 0xff00;
            newTask->valueC = task->valueC;
            FadeScreenToWhite(1);
        }
        if (task->frame == 56) {
            FadeScreenFromWhite(1);
        }
        if (task->frame == 57) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFuryBrandMark)];
            newTask->state = 0;
            newTask->x = task->x;
            newTask->y = 0;
            newTask->z = task->z;
            newTask->stepX = 0;
            newTask->stepY = 0;
            newTask->stepZ = 256;
            newTask->valueC = task->valueC;
            FadeScreenToWhite(1);
        }
        if (task->frame == 58) {
            FadeScreenFromWhite(1);
        }
        if (task->frame == 59) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFuryBrandMark)];
            newTask->state = 1;
            newTask->x = task->x;
            newTask->y = 0;
            newTask->z = task->z;
            newTask->stepX = 0;
            newTask->stepY = 0;
            newTask->stepZ = 0;
            newTask->valueC = task->valueC;
            FadeScreenToWhite(1);
        }
        if (task->frame == 60) {
            FadeScreenFromWhite(1);
        }
        if (task->frame >= 65 && task->frame < 70) {
            for (index = 0; index < 3; index++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFuryBrandSpark)];
                newTask->state = rand() & 1;
                angle = rand() & 0xfff;
                newTask->x = task->x + (PsxSin(angle) * 400 >> 12);
                newTask->y = -(rand() % 1000);
                newTask->z = task->z + (PsxCos(angle) * 400 >> 12);
                newTask->stepY = -(rand() % 50 + 50);
                newTask->valueC = 0;
            }
        }
        if (task->frame == 75) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartFuryBrandRings)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 75) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFuryBrandWave)];
            newTask->x = task->x;
            newTask->z = task->z;
        }
        if (task->frame == 85) {
            ShowTargetHit(task->state);
        }
        if (task->frame == 85) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one of the three marks at the feet of the target.
 * HOW: It faces the camera, turned by its own angle. It keeps its light for 5 frames and gets
 *      dark in 5 more.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the picture.
 * Exit: nothing. */
/* @implements 0x00496FF6 ff7 DrawFuryBrandMark */
void DrawFuryBrandMark(void)
{
    EffectScratchWork *matrix;
    ShownEffectTask *task;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    furyBrandMarkAnimation = GetSecondOfSet(2, furyBrandDrawings);
    furyBrandMarkTexture = GetSpriteOfSet(2, furyBrandDrawings);
    matrix = (EffectScratchWork *)GetScratchpad(0);
    frames = task->frame;
    if (frames < 5) {
        furyBrandMarkColour = 0x2e808080;
    } else {
        frames -= 5;
        if (frames < 5) {
            furyBrandMarkBlue = frames * -128 / 5 + 128;
            furyBrandMarkGreen = furyBrandMarkBlue;
            *(u8 *)&furyBrandMarkColour = furyBrandMarkGreen;
            furyBrandMarkCode = 46;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)furyBrandMarkScale);
    PlaceBillboard((EffectScratchVector *)((int)task + 4), task->valueC, (PsxMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    furyBrandMarkFrame = task->state;
    furyBrandPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&furyBrandMarkAnimation, battleOrderingTable + 112, 12, furyBrandPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one rising spark.
 * HOW: It shows one of two sprites, frame by frame, facing the camera at one and a half times
 *      its size, and ends the task after the last frame.
 * Entry: the task slot of the running effect (currentEffectTask); its state chooses the sprite.
 * Exit: nothing. */
/* @implements 0x0049715F ff7 DrawFuryBrandSpark */
void DrawFuryBrandSpark(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!task->state) {
        furyBrandSparkAnimation = GetSecondOfSet(3, furyBrandDrawings);
        furyBrandSparkTexture = GetSpriteOfSet(3, furyBrandDrawings);
    } else {
        furyBrandSparkAnimation = GetSecondOfSet(4, furyBrandDrawings);
        furyBrandSparkTexture = GetSpriteOfSet(4, furyBrandDrawings);
    }
    furyBrandSparkFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, task->valueC);
    furyBrandPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&furyBrandSparkAnimation, battleOrderingTable + 112, 12, furyBrandPacketPointer);
    if (!battlePaused) {
        task->y += task->stepY;
        if (furyBrandSparkAnimation) {
            task->frame++;
            if (task->frame >= furyBrandSparkAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Starts the rings that rise round the target, two per frame for 15 frames.
 * HOW: Together they follow the shape of a ball 1000 units high: each next one is higher, and
 *      the size grows up to the middle and shrinks again.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00497280 ff7 StartFuryBrandRings */
void StartFuryBrandRings(void)
{
    ShownEffectTask *newTask;
    int index;
    EffectTask *task;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 2; index++) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFuryBrandRing)];
            angle = (index + task->frame * 2) * 0x800 / 30;
            newTask->x = task->x;
            newTask->y = -((0x1000 - PsxCos(angle)) * 500 >> 12);
            newTask->z = task->z;
            newTask->stepC = PsxSin(angle) * 768 >> 12;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ring and lets it fade to black in 8 frames.
 * HOW: The ring lies level and has the size its task was given.
 * Entry: the task slot of the running effect (currentEffectTask); stepC is the size.
 * Exit: nothing. */
/* @implements 0x00497387 ff7 DrawFuryBrandRing */
void DrawFuryBrandRing(void)
{
    EffectScratchWork *viewMatrix;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    Matrix ringMatrix = {0, 0, 0,  0, 0, 0,  0, 0, 0};
    furyBrandRingModel = GetDrawingOfSet(1, furyBrandDrawings);
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    furyBrandRingFade = (task->frame << 12) / 8;
    *(s16 *)((char *)&ringMatrix + 16) = task->stepC;
    *(s16 *)((char *)&ringMatrix + 8) = *(s16 *)((char *)&ringMatrix + 16);
    *(s16 *)&ringMatrix = *(s16 *)((char *)&ringMatrix + 8);
    *(int *)((char *)&ringMatrix + 18) = task->x;
    *(int *)((char *)&ringMatrix + 22) = task->y;
    *(int *)((char *)&ringMatrix + 26) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&ringMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    furyBrandPacketPointer = DrawEffectModel((ModelDrawRequest *)&furyBrandRingModel, battleOrderingTable + 112, 12, furyBrandPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the wave that spreads on the ground from the target.
 * HOW: It grows evenly to its full size in 15 frames and fades to black in the last 10 of them.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004974EA ff7 DrawFuryBrandWave */
void DrawFuryBrandWave(void)
{
    EffectScratchWork *viewMatrix;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    furyBrandWaveModel = GetDrawingOfSet(0, furyBrandDrawings);
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    frames = task->frame;
    if (frames < 5) {
        furyBrandWaveFade = 0;
    } else {
        frames -= 5;
        if (frames < 10) {
            furyBrandWaveFade = (frames << 12) / 10;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    furyBrandWaveScaleZ = (task->frame << 12) / 15;
    furyBrandWaveScaleY = furyBrandWaveScaleZ;
    furyBrandWaveScaleX = furyBrandWaveScaleY;
    furyBrandWaveX = task->x;
    furyBrandWaveZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&furyBrandWaveScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    furyBrandPacketPointer = DrawEffectModel((ModelDrawRequest *)&furyBrandWaveModel, battleOrderingTable + 112, 12, furyBrandPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Plays the two sounds of Fury Brand and frees them.
 * HOW: One in frame 55 and one in frame 75, where the task ends.
 * Entry: the task slot of the running effect (currentEffectTask); its place is where the sounds
 *        come from.
 * Exit: nothing. */
/* @implements 0x00497640 ff7 PlayFuryBrandSounds */
void PlayFuryBrandSounds(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 55) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 314);
        } else if (task->frame == 75) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 372);
            task->state = 0xffff;
            UnloadSoundEffect(314, 15);
            UnloadSoundEffect(372, 15);
        }
        task->frame++;
    }
}

#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 2 models and sprites from the folder
 *      LIMIT/JAKI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00472E30 ff7 LoadSealEvilDrawings */
void LoadSealEvilDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !sealEvilDrawings) {
        fileCount = 2;
        files = sealEvilFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/JAKI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&sealEvilDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Aerith's limit break Seal Evil.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00472EC0 ff7 PlaySealEvil */
int PlaySealEvil(int targetMask, int actor)
{
    LoadSealEvilDrawings();
    StartSealEvil(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of Seal Evil: one for every target, one for all particles and
 *      one for the lights.
 * HOW: The number of particles that start per frame is 14 shared out among the targets.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00472EDC ff7 StartSealEvil */
void StartSealEvil(int targetMask, int actor)
{
    int targets;
    int unused;

    sealEvilTargetMask = targetMask;
    targets = CountTargets(sealEvilTargetMask);
    sealEvilStreaksPerFrame = 14 / targets;
    sealEvilSparksPerFrame = sealEvilStreaksPerFrame;
    ClearSealEvilParticles();
    ForEachTarget(targetMask, actor, 0, (int)StartSealEvilOnTarget);
    StartEffectTask((int)RunSealEvilParticles);
    StartEffectTask((int)RunSealEvilLights);
}

/* WHAT IT DOES: Empties the list of the particles.
 * HOW: An entry is free when it has no routine.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x00472F50 ff7 ClearSealEvilParticles */
void ClearSealEvilParticles(void)
{
    int index;

    for (index = 0; index < 170; index++) {
        sealEvilRoutines[index] = 0;
    }
}

/* WHAT IT DOES: Runs all particles of Seal Evil.
 * HOW: Calls the routine of every entry in use and frees the entry when its state is -1. The
 *      task ends when no entry is in use and no other effect task is left.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00472F83 ff7 RunSealEvilParticles */
void RunSealEvilParticles(void)
{
    int index;
    s16 *taskState;
    int used;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    used = 0;
    for (index = 0; index < 170; index++) {
        if (sealEvilRoutines[index]) {
            ((int (*)(int))sealEvilRoutines[index])(index * 28 + (int)&sealEvilParticles[0].state);
            if (sealEvilParticles[index].state == -1) {
                sealEvilRoutines[index] = 0;
            } else {
                used++;
            }
        }
    }
    if (!used && effectTaskCount <= 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Starts the task that runs Seal Evil on one target.
 * HOW: The task keeps the target as its state and the middle of the target's body as its place.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x0047302E ff7 StartSealEvilOnTarget */
void StartSealEvilOnTarget(int target)
{
    s16 *taskState;

    taskState = (s16 *)(StartEffectTask((int)RunSealEvilOnTarget) * 32 + (int)&effectTasks[0].state);
    *taskState = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)taskState + 4));
}

/* WHAT IT DOES: Runs Seal Evil on one target and tells the battle of the hit.
 * HOW: Frame 0 starts the source of the particles, frame 15 is the hit, and the task ends after
 *      frame 35. It does not stop while the battle is paused. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are
 *      used.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the target.
 * Exit: nothing. */
/* @implements 0x0047307F ff7 RunSealEvilOnTarget */
void RunSealEvilOnTarget(void)
{
    int newTask;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (0) {
    } else {
        if (!task->frame) {
            newTask = StartEffectTask((int)StartSealEvilParticles) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 15) {
            ShowTargetHit(task->state);
        }
        if (task->frame == 35) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the particles that fly from all sides and from above into one target.
 * HOW: For 15 frames it starts the same number of sparks and streaks. Each gets a random
 *      direction and a speed of 500 to 999, and starts five steps away, so it reaches the
 *      target after 5 frames. A streak also gets a matrix that lays it along its flight, from a
 *      ring of 150. Each empty if (0) is a test the compiler left out: no code of it is left,
 *      only a gap in the order the registers are used.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0047311D ff7 StartSealEvilParticles */
void StartSealEvilParticles(void)
{
    SealEvilParticle *newParticle;
    PsxMatrix *turnMatrix;
    PointWork *vector;
    int index;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (0) {
    } else {
        vector = (PointWork *)GetScratchpad(0);
        turnMatrix = (PsxMatrix *)((int)vector + 8);
        for (index = 0; index < sealEvilSparksPerFrame; index++) {
            newParticle = TakeSealEvilParticle((int)DrawSealEvilSpark);
            vector->x = 0;
            vector->y = rand() & 0xfff;
            vector->z = -(rand() & 0x7ff);
            PsxRotMatrixYXZ((EffectScratchVector *)vector, turnMatrix);
            vector->x = rand() % 500 + 500;
            vector->y = 0;
            vector->z = 0;
            PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)vector, vector);
            newParticle->x = task->x + vector->x * 5;
            newParticle->y = task->y + vector->y * 5;
            newParticle->z = task->z + vector->z * 5;
            newParticle->stepX = -vector->x;
            newParticle->stepY = -vector->y;
            newParticle->stepZ = -vector->z;
            newParticle->size = rand() % 0x1000 + 0x1000;
            newParticle->state = rand() % 3;
        }
        for (index = 0; index < sealEvilStreaksPerFrame; index++) {
            newParticle = TakeSealEvilParticle((int)DrawSealEvilStreak);
            vector->x = 0;
            vector->y = rand() & 0xfff;
            vector->z = -(rand() & 0x7ff);
            PsxRotMatrixYXZ((EffectScratchVector *)vector, turnMatrix);
            vector->x = rand() % 500 + 500;
            vector->y = 0;
            vector->z = 0;
            PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)vector, vector);
            newParticle->x = task->x + vector->x * 5;
            newParticle->y = task->y + vector->y * 5;
            newParticle->z = task->z + vector->z * 5;
            newParticle->stepX = -vector->x;
            newParticle->stepY = -vector->y;
            newParticle->stepZ = -vector->z;
            newParticle->size = rand() % 0x1000 + 0x1000;
            newParticle->state = rand() % 3;
            BuildDirectionMatrix((PsxMatrix *)vector, turnMatrix);
            PsxMulMatrix0(turnMatrix, (PsxMatrix *)sealEvilStreakTurn, (PsxTurnMatrix *)(sealEvilNextMatrix * 30 + (int)sealEvilStreakMatrices));
            newParticle->matrix = sealEvilNextMatrix * 30 + (int)sealEvilStreakMatrices;
            sealEvilNextMatrix = (sealEvilNextMatrix + 1) % 150;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free entry of the list of particles.
 * HOW: Looks for the first entry without a routine, gives it the routine and sets its state and
 *      frame to 0.
 * Entry: the routine that draws the particle.
 * Exit: the particle, 0 when all 170 are in use. */
/* @implements 0x00473498 ff7 TakeSealEvilParticle */
SealEvilParticle *TakeSealEvilParticle(int routine)
{
    int index;

    for (index = 0; index < 170; index++) {
        if (!sealEvilRoutines[index]) {
            sealEvilRoutines[index] = routine;
            sealEvilParticles[index].state = 0;
            sealEvilParticles[index].frame = 0;
            return &sealEvilParticles[index];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws one spark and moves it on.
 * HOW: It faces the camera, gets brighter for 2 frames and darker for 3; its light is divided
 *      by 2 there, so it is black in the last one. It moves even while the battle is paused.
 * Entry: the spark.
 * Exit: nothing; the state is -1 when it is done. */
/* @implements 0x00473504 ff7 DrawSealEvilSpark */
void DrawSealEvilSpark(SealEvilSpark *spark)
{
    int frames;

    sealEvilSparkAnimation = GetSecondOfSet(1, sealEvilDrawings);
    sealEvilSparkTexture = GetSpriteOfSet(1, sealEvilDrawings);
    frames = spark->frame;
    if (frames < 2) {
        sealEvilSparkBlue = frames * 128 / 2;
        sealEvilSparkGreen = sealEvilSparkBlue;
        sealEvilSparkRed = sealEvilSparkGreen;
    } else {
        frames -= 2;
        if (frames < 3) {
            sealEvilSparkBlue = frames * -128 / 2 + 128;
            sealEvilSparkGreen = sealEvilSparkBlue;
            sealEvilSparkRed = sealEvilSparkGreen;
        } else {
            spark->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)spark + 4), spark->size, 0);
    sealEvilSparkFrame = spark->state;
    sealEvilPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sealEvilSparkAnimation, battleOrderingTable + 112, 12, sealEvilPacketPointer);
    if (1) {
        spark->frame++;
        spark->x += spark->stepX;
        spark->y += spark->stepY;
        spark->z += spark->stepZ;
    }
}

/* WHAT IT DOES: Draws one streak along its flight and moves it on.
 * HOW: It gets brighter for 2 frames and darker for 3. It moves even while the battle is
 *      paused.
 * Entry: the streak.
 * Exit: nothing; the state is -1 when it is done. */
/* @implements 0x00473660 ff7 DrawSealEvilStreak */
void DrawSealEvilStreak(SealEvilStreak *streak)
{
    EffectScratchWork *viewMatrix;
    ScaleWork *streakScale;
    int frames;

    sealEvilStreakAnimation = GetSecondOfSet(0, sealEvilDrawings);
    sealEvilStreakTexture = GetSpriteOfSet(0, sealEvilDrawings);
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    streakScale = (ScaleWork *)((int)viewMatrix + 30);
    frames = streak->frame;
    if (frames < 2) {
        sealEvilStreakBlue = frames * 128 / 2;
        sealEvilStreakGreen = sealEvilStreakBlue;
        sealEvilStreakRed = sealEvilStreakGreen;
    } else {
        frames -= 2;
        if (frames < 3) {
            sealEvilStreakBlue = frames * -128 / 3 + 128;
            sealEvilStreakGreen = sealEvilStreakBlue;
            sealEvilStreakRed = sealEvilStreakGreen;
        } else {
            streak->state = 0xffff;
            return;
        }
    }
    streak->matrix->transX = streak->x;
    streak->matrix->transY = streak->y;
    streak->matrix->transZ = streak->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)streak->matrix, (PsxMatrixNode *)viewMatrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)viewMatrix);
    streakScale->scaleZ = streak->size;
    streakScale->scaleY = streakScale->scaleZ;
    streakScale->scaleX = streakScale->scaleY;
    PsxScaleMatrix((PsxMatrix *)viewMatrix, streakScale);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    sealEvilPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sealEvilStreakAnimation, battleOrderingTable + 112, 12, sealEvilPacketPointer);
    if (1) {
        streak->frame++;
        streak->x += streak->stepX;
        streak->y += streak->stepY;
        streak->z += streak->stepZ;
    }
}

/* WHAT IT DOES: Plays the sounds of Seal Evil and turns the screen white twice.
 * HOW: Frame 0 plays the first sound. In frames 25 and 30 the screen turns white with a second
 *      sound; one frame later the white goes again, in 5 and in 10 frames. The task ends after
 *      frame 35.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0047384E ff7 RunSealEvilLights */
void RunSealEvilLights(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            PlayEffectSound(32, GetTargetsSoundPan(sealEvilTargetMask), 577);
        }
        if (task->frame == 25) {
            FadeScreenToWhite(1);
            PlayEffectSound(32, 64, 393);
        } else if (task->frame == 26) {
            FadeScreenFromWhite(5);
        } else if (task->frame == 30) {
            FadeScreenToWhite(1);
            PlayEffectSound(32, 64, 393);
        } else if (task->frame == 31) {
            FadeScreenFromWhite(10);
        }
        if (task->frame == 35) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

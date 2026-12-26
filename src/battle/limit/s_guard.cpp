#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 1 models and sprites from the folder
 *      LIMIT/S_GUARD.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0045A230 ff7 LoadPlanetProtectorDrawings */
void LoadPlanetProtectorDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !planetProtectorDrawings) {
        fileCount = 1;
        files = planetProtectorFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/S_GUARD", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&planetProtectorDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and the sound of Aerith's limit break Planet Protector.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x0045A2C0 ff7 PlayPlanetProtector */
int PlayPlanetProtector(int targetMask, int actor)
{
    LoadPlanetProtectorDrawings();
    StartPlanetProtector(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of Planet Protector: one for all trail stars, one for every
 *      target and one for the sound.
 * HOW: The list of the trail stars is emptied first.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0045A2DC ff7 StartPlanetProtector */
void StartPlanetProtector(int targetMask, int actor)
{
    ClearPlanetProtectorTrails();
    StartEffectTask((int)DrawPlanetProtectorTrails);
    ForEachTarget(planetProtectorTargetMask = targetMask, actor, 0, (int)StartPlanetProtectorOnTarget);
    StartEffectTask((int)PlayPlanetProtectorSound);
}

/* WHAT IT DOES: Draws all stars of the trails and lets them get smaller and darker.
 * HOW: Goes through the 150 entries of the list. Size and light follow the frames an entry has
 *      left, 8 being full; each entry loses 2 per frame, even while the battle is paused. The
 *      task ends when no entry is in use and at most 2 effect tasks are left.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0045A323 ff7 DrawPlanetProtectorTrails */
void DrawPlanetProtectorTrails(void)
{
    PlanetProtectorTrailStar *thisStar;
    EffectScratchWork *matrix;
    int i;
    EffectScratchVector *turn;
    int *flags;
    s16 *taskStateUsed;
    ScaleWork *scale;
    int usedCount;

    taskStateUsed = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    planetProtectorTrailAnimation = GetSecondOfSet(0, planetProtectorDrawings);
    planetProtectorTrailTexture = GetSpriteOfSet(0, planetProtectorDrawings);
    matrix = (EffectScratchWork *)GetScratchpad(0);
    flags = (int *)((int)matrix + 30);
    turn = (EffectScratchVector *)((int)flags + 4);
    scale = (ScaleWork *)((int)turn + 8);
    thisStar = (PlanetProtectorTrailStar *)&planetProtectorTrailStars[0].framesLeft;
    usedCount = 0;
    turn->y = 0;
    turn->x = 0;
    for (i = 0; i < 150; i++) {
        if (thisStar->framesLeft > 0) {
            PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
            PsxRotTrans((EffectScratchVector *)((int)thisStar + 4), (EffectScratchWork *)((int)matrix + 18), flags);
            turn->z = thisStar->roll;
            PsxRotMatrixYXZ(turn, (PsxMatrix *)matrix);
            scale->scaleZ = thisStar->size * ((thisStar->framesLeft << 12) / 8) >> 12;
            scale->scaleY = scale->scaleZ;
            scale->scaleX = scale->scaleY;
            PsxScaleMatrix((PsxMatrix *)matrix, scale);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            planetProtectorTrailBlue = thisStar->framesLeft * 128 / 8;
            planetProtectorTrailGreen = planetProtectorTrailBlue;
            planetProtectorTrailRed = planetProtectorTrailGreen;
            planetProtectorPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&planetProtectorTrailAnimation, battleOrderingTable + 112, 12, planetProtectorPacketPointer);
            thisStar->framesLeft -= 2;
            usedCount++;
        }
        thisStar++;
    }
    if (!usedCount && effectTaskCount <= 2) {
        *taskStateUsed = 0xffff;
    }
}

/* WHAT IT DOES: Empties the list of the trail stars.
 * HOW: An entry is free when it has no frames left.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x0045A527 ff7 ClearPlanetProtectorTrails */
void ClearPlanetProtectorTrails(void)
{
    int index;

    for (index = 0; index < 150; index++) {
        planetProtectorTrailStars[index].framesLeft = 0;
    }
}

/* WHAT IT DOES: Plays the sound of Planet Protector in frame 32.
 * HOW: It comes from the middle of the targets; the task then ends.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0045A55B ff7 PlayPlanetProtectorSound */
void PlayPlanetProtectorSound(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 32) {
            PlayEffectSound(32, GetTargetsSoundPan(planetProtectorTargetMask), 125);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the task that runs Planet Protector on one target.
 * HOW: The task keeps the target as its state and the middle of its body as its place.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x0045A5C5 ff7 StartPlanetProtectorOnTarget */
void StartPlanetProtectorOnTarget(int target)
{
    s16 *taskState;

    taskState = (s16 *)(StartEffectTask((int)RunPlanetProtector) * 32 + (int)&effectTasks[0].state);
    *taskState = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)taskState + 4));
}

/* WHAT IT DOES: Runs Planet Protector on one target: stars that circle down to it, and a burst
 *      of sparks.
 * HOW: Frame 0 lets the battle ground go halfway to an orange light in 10 frames. From frame 25
 *      to 45 a star starts every 5 frames, each a fifth of a circle further. Frame 70 starts 20
 *      sparks upwards, tells the battle of the effect, gives the ground its own light back in
 *      10 frames and ends the task.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the target.
 * Exit: nothing. */
/* @implements 0x0045A616 ff7 RunPlanetProtector */
void RunPlanetProtector(void)
{
    ShownEffectTask *newTask;
    PsxMatrix *turnMatrix;
    EffectScratchVector *vector;
    int index;
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        vector = (EffectScratchVector *)GetScratchpad(0);
        turnMatrix = (PsxMatrix *)((int)vector + 8);
        if (!task->frame) {
            stageColourRed = 128;
            stageColourGreen = 96;
            stageColourBlue = 0;
            FadeStageBrightness(0x800, 10);
        }
        if (task->frame >= 25 && (task->frame < 50 && !((task->frame - 25) % 5))) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)MovePlanetProtectorStar)];
            newTask->x = task->x;
            newTask->y = -(rand() % 1000 + 0x1194);
            newTask->z = task->z;
            newTask->valueC = 0x1388;
            newTask->stepC = ((task->frame - 25) / 5 << 12) / 5;
            newTask->valueD = 550;
            newTask->stepD = rand() % 0x1000 + 0x800;
            newTask->state = rand() & 1;
            newTask->valueE = rand() & 0xfff;
        }
        if (task->frame == 70) {
            for (index = 0; index < 20; index++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPlanetProtectorSpark)];
                newTask->state = rand() % 5 + 5;
                newTask->stepD = rand() % 0x1000 + 0x800;
                vector->x = rand() % 0x800 - 0x400;
                vector->y = rand() & 0xfff;
                vector->z = 0;
                PsxRotMatrixYXZ(vector, turnMatrix);
                vector->x = 0;
                vector->y = -(rand() % 200 + 300);
                vector->z = 0;
                PsxApplyMatrixSV(turnMatrix, vector, (PointWork *)((int)newTask + 12));
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
                newTask->valueE = rand() & 0xfff;
            }
        }
        if (task->frame == 70) {
            ShowTargetHit(task->state);
        }
        if (task->frame == 70) {
            FadeStageBrightness(0, 10);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves one star down round the target and leaves its trail.
 * HOW: It makes two steps per frame for 20 frames. The circle shrinks from 5000 units to about
 *      500, and the star turns faster as it gets narrower; it comes down ever more slowly.
 *      Which way round it goes is random. Every step puts an entry into the list of the trails,
 *      which is all that is drawn of the star. A full list is not looked for.
 * Entry: the task slot of the running effect (currentEffectTask); its state chooses the way
 *        round.
 * Exit: nothing. */
/* @implements 0x0045A908 ff7 MovePlanetProtectorStar */
void MovePlanetProtectorStar(void)
{
    PlanetProtectorTrailStar *theTrailStar;
    EffectScratchWork *spareWork;
    int theIndex;
    int angle;
    ShownEffectTask *star;

    star = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        spareWork = (EffectScratchWork *)GetScratchpad(0);
        for (theIndex = 0; theIndex < 2; theIndex++) {
            angle = star->state ? star->stepC : -star->stepC;
            theTrailStar = TakePlanetProtectorTrailStar();
            theTrailStar->framesLeft = theIndex + 7;
            theTrailStar->x = star->x + (star->valueC * PsxSin(angle) >> 12);
            theTrailStar->y = star->y;
            theTrailStar->z = star->z + (star->valueC * PsxCos(angle) >> 12);
            theTrailStar->size = star->stepD;
            theTrailStar->roll = star->valueE;
            if (star->valueC > 500) {
                star->valueC = star->valueC * 0xd00 >> 12;
            }
            star->stepC += 0x21555 / star->valueC;
            star->y += star->valueD;
            if (star->valueD > 30) {
                star->valueD = star->valueD * 0xe00 >> 12;
            }
            star->valueE += 256;
        }
        star->frame++;
        if (star->frame >= 20) {
            star->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Finds a free entry in the list of the trail stars.
 * HOW: Looks for the first entry that has no frames left.
 * Entry: none.
 * Exit: the entry, 0 when all 150 are in use. */
/* @implements 0x0045AAD5 ff7 TakePlanetProtectorTrailStar */
PlanetProtectorTrailStar *TakePlanetProtectorTrailStar(void)
{
    int index;

    for (index = 0; index < 150; index++) {
        if (planetProtectorTrailStars[index].framesLeft <= 0) {
            return &planetProtectorTrailStars[index];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws one spark of the burst and moves it on.
 * HOW: It faces the camera and loses an eighth of its speed each frame. It keeps its light for
 *      5 to 9 frames and gets dark in 5 more. It turns by 256 per frame, even while the battle
 *      is paused.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the number of
 *        frames with full light.
 * Exit: nothing. */
/* @implements 0x0045AB1A ff7 DrawPlanetProtectorSpark */
void DrawPlanetProtectorSpark(void)
{
    int curUnused;
    PsxTurnMatrix *matrix;
    EffectScratchVector *anglesHere;
    MovingEffectTask *task;
    ScaleWork *sparkScale;
    int frames;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    planetProtectorSparkAnimation = GetSecondOfSet(0, planetProtectorDrawings);
    planetProtectorSparkTexture = GetSpriteOfSet(0, planetProtectorDrawings);
    anglesHere = (EffectScratchVector *)GetScratchpad(0);
    matrix = (PsxTurnMatrix *)((int)anglesHere + 8);
    sparkScale = (ScaleWork *)((int)matrix + 30);
    frames = task->frame;
    if (frames < task->state) {
        planetProtectorSparkColour = 0x2e808080;
    } else {
        frames -= task->state;
        if (frames < 5) {
            planetProtectorSparkBlue = frames * -128 / 5 + 128;
            planetProtectorSparkGreen = planetProtectorSparkBlue;
            *(u8 *)&planetProtectorSparkColour = planetProtectorSparkGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceBillboard((EffectScratchVector *)((int)task + 4), 0, (PsxMatrix *)matrix);
    anglesHere->y = 0;
    anglesHere->x = 0;
    anglesHere->z = task->target;
    PsxRotMatrixYXZ(anglesHere, (PsxMatrix *)matrix);
    sparkScale->scaleZ = task->stepD;
    sparkScale->scaleY = sparkScale->scaleZ;
    sparkScale->scaleX = sparkScale->scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, sparkScale);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    planetProtectorPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&planetProtectorSparkAnimation, battleOrderingTable + 112, 12, planetProtectorPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepX = task->stepX * 0xe00 >> 12;
        task->stepY = task->stepY * 0xe00 >> 12;
        task->stepZ = task->stepZ * 0xe00 >> 12;
    }
    task->target += 256;
}

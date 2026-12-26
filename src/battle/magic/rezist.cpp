#include "game.h"

/* WHAT IT DOES: Loads the one sprite of the spell Resist.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/REZIST with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Resist is loaded. */
/* @implements 0x005A1290 ff7 LoadResistEffect */
void LoadResistEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !resistDrawings) {
        fileCount = 1;
        files = resistFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/REZIST", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&resistDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Resist.
 * HOW: Loads the sprite if needed. One target gets six sparks a frame, more targets three each.
 *      Up to three targets start together with one sound from the middle of them; more follow
 *      each other with a pause of ten frames, each with a sound of its own.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005A1320 ff7 StartResistEffect */
void StartResistEffect(int targets, int caster)
{
    LoadResistEffect();
    resistTargetCount = CountTargets(targets);
    resistSparksPerFrame = resistTargetCount - 1 ? 3 : 6;
    ForEachTarget(targets, caster, resistTargetCount <= 3 ? 0 : 10, (int)StartResistOnTarget);
    if (resistTargetCount <= 3) {
        PlayEffectSound(32, GetTargetsSoundPan(targets), 128);
    }
}

/* WHAT IT DOES: Starts the sparks of Resist round one target.
 * HOW: Notes the target and the place of the body part effects are aimed at. Plays the sound
 *      here only when there are more than three targets.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005A13A2 ff7 StartResistOnTarget */
void StartResistOnTarget(int target)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunResist)];
    task->x = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
    task->valueA = 0;
    if (resistTargetCount > 3) {
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 8)), 128);
    }
}

/* WHAT IT DOES: Sends out the sparks of Resist from one target.
 * HOW: For 10 frames it starts a circle of sparks, evenly spread from a chance angle, each with
 *      a chance size, speed and change of direction. Then it shows the hit and ends. Halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A1425 ff7 RunResist */
void RunResist(void)
{
    ShownEffectTask *spark;
    EffectScratchWork *theWork;
    int i;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    theWork = (EffectScratchWork *)GetScratchpad(0);
    if (battlePaused) {
    } else {
        if (effect->frame < 10) {
            resistSparkTurnY = rand() & 0xfff;
            for (i = 0; i < resistSparksPerFrame; i++) {
                spark = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawResistSpark)];
                *(Block8 *)((char *)spark + 8) = *(Block8 *)((char *)effect + 8);
                spark->stepD = rand() % 768 + 256;
                *(Block8 *)((char *)spark + 16) = *(Block8 *)resistSparkTurn;
                spark->valueD = (rand() % 400 + 100) * 16;
                spark->valueE = rand() % 100 - 50;
                resistSparkTurnY += 0x1000 / resistSparksPerFrame;
            }
        } else {
            ShowTargetHit(effect->x);
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one spark of Resist, which flies outwards and bends upwards.
 * HOW: Shown fully for 13 frames, faded in 4, then the task ends. The way it flies is a length
 *      turned by three angles; the speed loses three sixteenths of itself each frame, and the
 *      angle about z goes the same way towards straight up. The angle about x changes by a
 *      fixed step.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A157A ff7 DrawResistSpark */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawResistSpark(void)
{
    PsxMatrix *turnMatrix;
    PointWork *step;
    MovingEffectTask *spark;
    s16 cornerOffset[2];
    u8 textureRect[4];
    u8 colour_store[4];
    s16 pageWords[2];
    DrawingList *picture;
    int time;

    spark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    cornerOffset[0] = 0xff80;
    cornerOffset[1] = 0xff80;
    textureRect[0] = 0;
    textureRect[1] = 0;
    textureRect[2] = 255;
    textureRect[3] = 255;
    colour_store[0] = 128;
    colour_store[1] = 128;
    colour_store[2] = 128;
    colour_store[3] = 46;
    pageWords[0] = 172;
    pageWords[1] = 0x3ff0;
    memset((void *)&picture, 0, 4);
    picture = GetSpriteOfSet(0, resistDrawings);
    step = (PointWork *)GetScratchpad(0);
    turnMatrix = (PsxMatrix *)((int)step + 8);
    time = spark->frame;
    if (time < 13) {
        colour_store[2] = 128;
        colour_store[1] = colour_store[2];
        colour_store[0] = colour_store[1];
    } else {
        time -= 13;
        if (time < 4) {
            colour_store[2] = time * -128 / 4 + 128;
            colour_store[1] = colour_store[2];
            colour_store[0] = colour_store[1];
        } else {
            spark->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)spark + 8), spark->stepD, 0);
    battlePacketPointer = DrawEffectSprite((SpriteRectRequest *)cornerOffset, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        spark->frame++;
        step->x = spark->valueD;
        step->y = 0;
        step->z = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)spark + 16), turnMatrix);
        PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)step, step);
        spark->z += step->x >> 4;
        spark->valueA += step->y >> 4;
        spark->stepX += step->z >> 4;
        spark->valueD -= spark->valueD * 768 >> 12;
        spark->valueC += (-0x400 - spark->valueC) * 768 >> 12;
        spark->stepZ += spark->target;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

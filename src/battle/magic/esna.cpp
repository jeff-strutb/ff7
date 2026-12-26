#include "game.h"

/* WHAT IT DOES: Loads the picture for the spell Esuna.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the one sprite of the folder MAGIC/ESNA with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005A17C0 ff7 LoadEsunaEffect */
void LoadEsunaEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !esunaSet) {
        myDrawingCount = 1;
        drawings = esunaFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/ESNA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&esunaSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Esuna on the targets.
 * HOW: Loads the picture if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005A1850 ff7 StartEsunaEffect */
void StartEsunaEffect(int targets, int user)
{
    LoadEsunaEffect();
    StartEsunaOnTargets(targets, user);
}

/* WHAT IT DOES: Starts Esuna for each target.
 * HOW: A single target gets 6 sparks a frame, each of several gets 3. Up to three targets begin
 *      on the same frame with one sound at the middle of them; with more they begin 10 frames
 *      apart and each plays its own sound.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing; the number of targets and of sparks is kept. */
/* @implements 0x005A186A ff7 StartEsunaOnTargets */
void StartEsunaOnTargets(int targets, int user)
{
    esunaTargetCount = CountTargets(targets);
    esunaSparksPerFrame = esunaTargetCount - 1 ? 3 : 6;
    ForEachTarget(targets, user, esunaTargetCount <= 3 ? 0 : 10, (int)StartEsunaOnTarget);
    if (esunaTargetCount <= 3) {
        PlayEffectSound(32, GetTargetsSoundPan(targets), 139);
    }
}

/* WHAT IT DOES: Starts Esuna on one actor.
 * HOW: Keeps the actor and the place of the body part that effects are aimed at, with its
 *      height set to 0, the ground. Plays the sound when there are more than three targets.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x005A18E7 ff7 StartEsunaOnTarget */
void StartEsunaOnTarget(int target)
{
    EffectTask *effect;

    effect = &effectTasks[StartEffectTask((int)RunEsuna)];
    effect->x = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)effect + 8));
    effect->valueA = 0;
    if (esunaTargetCount > 3) {
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)effect + 8)), 139);
    }
}

/* WHAT IT DOES: Lets rings of sparks rise from the ground under an actor for 10 frames, then
 *      shows the hit of Esuna.
 * HOW: Each frame a ring starts from a random angle, its sparks spread evenly round it. Each
 *      spark has a random size from half to one, a random speed and a random turn. It halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A196A ff7 RunEsuna */
void RunEsuna(void)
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
            esunaSparkTurnY = rand() & 0xfff;
            for (i = 0; i < esunaSparksPerFrame; i++) {
                spark = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEsunaSpark)];
                *(Block8 *)((char *)spark + 8) = *(Block8 *)((char *)effect + 8);
                spark->stepD = rand() % 0x800 + 0x800;
                *(Block8 *)((char *)spark + 16) = *(Block8 *)esunaSparkTurn;
                spark->valueD = (rand() % 400 + 100) * 16;
                spark->valueE = rand() % 100 - 50;
                esunaSparkTurnY += 0x1000 / esunaSparksPerFrame;
            }
        } else {
            ShowTargetHit(effect->x);
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one spark of Esuna.
 * HOW: It is bright for 13 frames and fades in 4. It flies along its own direction, which is
 *      brought upwards by a quarter of what is missing each frame, while the speed loses an
 *      eighth; so it runs out along the ground and then climbs. The place stands in the words
 *      after the frame and the actor.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A1AC5 ff7 DrawEsunaSpark */
void DrawEsunaSpark(void)
{
    PsxMatrix *matrix;
    PointWork *movement;
    MovingEffectTask *effect;
    int age;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    esunaSparkTexture = GetSpriteOfSet(0, esunaSet);
    movement = (PointWork *)GetScratchpad(0);
    matrix = (PsxMatrix *)((int)movement + 8);
    age = effect->frame;
    if (age < 13) {
        esunaSparkBlue = 128;
        esunaSparkGreen = esunaSparkBlue;
        esunaSparkRed = esunaSparkGreen;
    } else {
        age -= 13;
        if (age < 4) {
            esunaSparkBlue = age * -128 / 4 + 128;
            esunaSparkGreen = esunaSparkBlue;
            esunaSparkRed = esunaSparkGreen;
        } else {
            effect->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)effect + 8), effect->stepD, 0);
    esunaPacketPointer = DrawEffectSprite((SpriteRectRequest *)esunaSparkRequest, battleOrderingTable + 112, 12, esunaPacketPointer);
    if (!battlePaused) {
        effect->frame++;
        movement->x = effect->valueD;
        movement->y = 0;
        movement->z = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 16), matrix);
        PsxApplyMatrixSV(matrix, (EffectScratchVector *)movement, movement);
        effect->z += movement->x >> 4;
        effect->valueA += movement->y >> 4;
        effect->stepX += movement->z >> 4;
        effect->valueD -= effect->valueD >> 3;
        effect->valueC += -0x400 - effect->valueC >> 2;
        effect->stepZ += effect->target;
    }
}

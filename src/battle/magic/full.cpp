#include "game.h"

/* WHAT IT DOES: Loads the models and the light for the spell FullCure.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the wave, the pillar model and the picture of the lights from the folder MAGIC/FULL
 *      with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x004D4700 ff7 LoadFullCureEffect */
void LoadFullCureEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !fullCureSet) {
        myDrawingCount = 3;
        drawings = fullCureFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/FULL", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&fullCureSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell FullCure.
 * HOW: Clears a counter, loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x004D4790 ff7 StartFullCureEffect */
void StartFullCureEffect(int targets, int user)
{
    fullCurePauseCount = 0;
    LoadFullCureEffect();
    StartFullCureOnTargets(targets, user);
}

/* WHAT IT DOES: Starts FullCure on all targets.
 * HOW: Frees the 200 lights, starts the task that runs them, starts all targets on the same
 *      frame and plays the sound at the middle of the targets.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x004D47B4 ff7 StartFullCureOnTargets */
void StartFullCureOnTargets(int targets, int user)
{
    FullCureStartHook();
    ClearFullCureLights();
    StartEffectTask((int)RunFullCureLights);
    ForEachTarget(targets, user, 0, (int)StartFullCureOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 510);
}

/* WHAT IT DOES: Frees all 200 lights of FullCure.
 * HOW: A light without a routine is free.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004D4803 ff7 ClearFullCureLights */
void ClearFullCureLights(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        fullCureLightRoutines[i] = 0;
    }
}

/* WHAT IT DOES: Moves and draws all lights of FullCure.
 * HOW: Calls the routine of each light that is in use and frees the light when its state is -1.
 *      The task ends when no light is left and no other effect task runs.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D4836 ff7 RunFullCureLights */
void RunFullCureLights(void)
{
    int index;
    s16 *taskState;
    int usedCount;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    usedCount = 0;
    for (index = 0; index < 200; index++) {
        if (fullCureLightRoutines[index]) {
            ((int (*)(int))fullCureLightRoutines[index])(index * 28 + (int)&fullCureLights[0].state);
            if (fullCureLights[index].state == -1) {
                fullCureLightRoutines[index] = 0;
            } else {
                usedCount++;
            }
        }
    }
    if (!usedCount && effectTaskCount <= 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Starts FullCure on one actor.
 * HOW: Keeps the actor and the place of its middle in the task.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x004D48E1 ff7 StartFullCureOnTarget */
void StartFullCureOnTarget(int target)
{
    s16 *effect;

    effect = (s16 *)(StartEffectTask((int)RunFullCure) * 32 + (int)&effectTasks[0].state);
    *effect = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)effect + 4));
}

/* WHAT IT DOES: Leads the spell FullCure on one actor.
 * HOW: On frame 0 the stage goes dark by half in 5 frames. Waves start on frame 5, rising
 *      lights on frame 10, falling lights on frame 15 and the pillar on frame 25. The hit shows
 *      on frame 35. On frame 75 the stage gets its light back and the task ends. It halts while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D4932 ff7 RunFullCure */
void RunFullCure(void)
{
    int curPart;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 0;
            FadeStageBrightness(0x800, 5);
        }
        if (effect->frame == 5) {
            curPart = StartEffectTask((int)StartFullCureWaves) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)effect + 4);
        }
        if (effect->frame == 10) {
            curPart = StartEffectTask((int)StartFullCureRisingLights) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)effect + 4);
        }
        if (effect->frame == 15) {
            curPart = StartEffectTask((int)StartFullCureFallingLights) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)effect + 4);
        }
        if (effect->frame == 25) {
            curPart = StartEffectTask((int)DrawFullCurePillar) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)effect + 4);
        }
        if (effect->frame == 35) {
            ShowTargetHit(effect->state);
        }
        if (effect->frame == 75) {
            FadeStageBrightness(0, 5);
        }
        if (effect->frame == 75) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Starts six waves of FullCure on the ground.
 * HOW: One every 5 frames for 30 frames, all at the same place. It halts while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D4ACD ff7 StartFullCureWaves */
void StartFullCureWaves(void)
{
    int theWave;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(effect->frame % 5)) {
            theWave = StartEffectTask((int)DrawFullCureWave) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)theWave + 4) = *(Block8 *)((char *)effect + 4);
        }
        effect->frame++;
        if (effect->frame >= 30) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one wave of FullCure that spreads over the ground.
 * HOW: It grows to half the size of the model in 15 frames and fades to black at the same rate.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D4B5E ff7 DrawFullCureWave */
void DrawFullCureWave(void)
{
    int theProgress;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    if (!(fullCureWaveReady & 1)) {
        fullCureWaveReady |= 1;
        fullCureWaveMatrix = (EffectScratchWork *)GetScratchpad(0);
    }
    fullCureWaveModel = GetDrawingOfSet(0, fullCureSet);
    age = effect->frame;
    if (age < 15) {
        theProgress = (age << 12) / 15;
        fullCureWaveScaleZ = (theProgress * 0x780 >> 12) + 128;
        fullCureWaveScaleY = fullCureWaveScaleZ;
        fullCureWaveScaleX = fullCureWaveScaleY;
        fullCureWaveFade = theProgress;
    } else {
        effect->state = 0xffff;
        return;
    }
    fullCureWaveX = effect->x;
    fullCureWaveY = 0;
    fullCureWaveZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&fullCureWaveScaleX, (PsxMatrixNode *)fullCureWaveMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)fullCureWaveMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)fullCureWaveMatrix);
    PsxSetFarColour(0, 0, 0);
    fullCurePacketPointer = DrawEffectModel((ModelDrawRequest *)&fullCureWaveModel, battleOrderingTable + 112, 12, fullCurePacketPointer);
    if (!battlePaused) {
        effect->frame++;
    }
}

/* WHAT IT DOES: Starts the lights that rise from the ground round the target of FullCure.
 * HOW: Three a frame for 20 frames, up to 1000 from the middle, with random speed and size.
 *      Each value has a second choice that is never taken: the greatest one instead of a random
 *      one. It takes no care of the case that all 200 lights are in use. It halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D4CD4 ff7 StartFullCureRisingLights */
void StartFullCureRisingLights(void)
{
    int theSize;
    int curSpeed;
    int randomDistanceHere;
    FullCureLight *spark;
    int i;
    EffectTask *effect;
    int distance;
    int oneAngle;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (i = 0; i < 3; i++) {
        spark = TakeFullCureLight((int)DrawFullCureRisingLight);
        if (0) {
            randomDistanceHere = 1000;
        } else {
            randomDistanceHere = rand() % 1000;
        }
        distance = randomDistanceHere;
        oneAngle = rand() & 0xfff;
        spark->x = effect->x + (distance * PsxSin(oneAngle) >> 12);
        spark->y = 0;
        spark->z = effect->z + (distance * PsxCos(oneAngle) >> 12);
        if (0) {
            curSpeed = 400;
        } else {
            curSpeed = rand() % 200 + 200;
        }
        spark->turnYOrRise = -curSpeed;
        if (0) {
            theSize = 0x800;
        } else {
            theSize = rand() % 0x400 + 0x400;
        }
        spark->size = theSize;
    }
    effect->frame++;
    if (effect->frame >= 20) {
        effect->state = 0xffff;
    }
}

/* WHAT IT DOES: Takes a free light of FullCure and gives it its routine.
 * HOW: Looks through the 200 lights for the first one without a routine and clears its state
 *      and frame.
 * Entry: the routine that draws the light.
 * Exit: the light, or 0 when none is free. */
/* @implements 0x004D4E45 ff7 TakeFullCureLight */
FullCureLight *TakeFullCureLight(int routine)
{
    int i;

    for (i = 0; i < 200; i++) {
        if (!fullCureLightRoutines[i]) {
            fullCureLightRoutines[i] = routine;
            fullCureLights[i].state = 0;
            fullCureLights[i].frame = 0;
            return &fullCureLights[i];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws one light of FullCure that rises.
 * HOW: It is bright for 10 frames and fades in 5. It rises a little slower each frame.
 * Entry: the light.
 * Exit: nothing. */
/* @implements 0x004D4EB1 ff7 DrawFullCureRisingLight */
void DrawFullCureRisingLight(FullCureRisingLight *light)
{
    int progress;
    int theAge;

    fullCureRisingTexture = GetSpriteOfSet(2, fullCureSet);
    theAge = light->frame;
    if (theAge < 10) {
        fullCureRisingBlue = 128;
        fullCureRisingGreen = fullCureRisingBlue;
        fullCureRisingRed = fullCureRisingGreen;
    } else {
        theAge -= 10;
        if (theAge < 5) {
            progress = (theAge << 12) / 5;
            fullCureRisingBlue = (progress * -128 >> 12) + 128;
            fullCureRisingGreen = fullCureRisingBlue;
            fullCureRisingRed = fullCureRisingGreen;
        } else {
            light->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), light->size, 0);
    fullCurePacketPointer = DrawEffectSprite((SpriteRectRequest *)fullCureRisingRequest, battleOrderingTable + 112, 12, fullCurePacketPointer);
    if (!battlePaused) {
        light->frame++;
        light->y += light->riseSpeed;
        light->riseSpeed = light->riseSpeed * 0xf80 >> 12;
    }
}

/* WHAT IT DOES: Starts the lights that come down on the target of FullCure.
 * HOW: Three a frame for 20 frames, 3000 over the ground and 500 to 3000 from the middle. Turn,
 *      size, width of the circle and speed are random. Each value has a second choice that is
 *      never taken: the greatest one instead of a random one. It takes no care of the case that
 *      all 200 lights are in use. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D4FE0 ff7 StartFullCureFallingLights */
void StartFullCureFallingLights(void)
{
    int fallSpeed;
    int circleRadius;
    int curScale;
    int randomRadius;
    FullCureLight *light;
    int ownI;
    EffectTask *oneEffect;
    int distance;
    int oneAngle;

    oneEffect = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (ownI = 0; ownI < 3; ownI++) {
        light = TakeFullCureLight((int)DrawFullCureFallingLight);
        if (0) {
            randomRadius = 0xbb8;
        } else {
            randomRadius = rand() % 0x9c4 + 500;
        }
        distance = randomRadius;
        oneAngle = rand() & 0xfff;
        light->x = oneEffect->x + (distance * PsxSin(oneAngle) >> 12);
        light->y = 0xf448;
        light->z = oneEffect->z + (distance * PsxCos(oneAngle) >> 12);
        light->turnX = rand() & 0xfff;
        light->turnYOrRise = rand() & 0xfff;
        light->turnZ = rand() & 0xfff;
        if (0) {
            curScale = 0x800;
        } else {
            curScale = rand() % 0x400 + 0x400;
        }
        light->size = curScale;
        if (0) {
            circleRadius = 200;
        } else {
            circleRadius = rand() % 190 + 10;
        }
        light->circleRadius = circleRadius;
        if (0) {
            fallSpeed = 85;
        } else {
            fallSpeed = rand() % 50 + 35;
        }
        light->fallSpeed = fallSpeed;
    }
    oneEffect->frame++;
    if (oneEffect->frame >= 20) {
        oneEffect->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one light of FullCure that circles while it falls.
 * HOW: It lights up in 5 frames, shines for 25 and fades in 5. The place falls straight down;
 *      the light stands off it by the radius of its circle, turned about three axes that move
 *      at different speeds.
 * Entry: the light.
 * Exit: nothing. */
/* @implements 0x004D51B3 ff7 DrawFullCureFallingLight */
void DrawFullCureFallingLight(FullCureFallingLight *light)
{
    int progress;
    int theAge;

    if (!(fullCureFallingReady & 1)) {
        fullCureFallingReady |= 1;
        fullCureFallingWork = (PointWork *)GetScratchpad(0);
    }
    fullCureFallingTexture = GetSpriteOfSet(2, fullCureSet);
    theAge = light->frame;
    if (theAge < 5) {
        progress = (theAge << 12) / 5;
        fullCureFallingBlue = progress * 128 >> 12;
        fullCureFallingGreen = fullCureFallingBlue;
        fullCureFallingRed = fullCureFallingGreen;
    } else {
        theAge -= 5;
        if (theAge < 25) {
            fullCureFallingBlue = 128;
            fullCureFallingGreen = fullCureFallingBlue;
            fullCureFallingRed = fullCureFallingGreen;
        } else {
            theAge -= 25;
            if (theAge < 5) {
                progress = (theAge << 12) / 5;
                fullCureFallingBlue = (progress * -128 >> 12) + 128;
                fullCureFallingGreen = fullCureFallingBlue;
                fullCureFallingRed = fullCureFallingGreen;
            } else {
                light->state = 0xffff;
                return;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)light + 12), (PsxMatrix *)((int)fullCureFallingWork + 8));
    fullCureFallingWork->x = light->circleRadius;
    fullCureFallingWork->z = 0;
    fullCureFallingWork->y = 0;
    PsxApplyMatrixSV((PsxMatrix *)((int)fullCureFallingWork + 8), (EffectScratchVector *)fullCureFallingWork, fullCureFallingWork);
    fullCureFallingWork->x += light->x;
    fullCureFallingWork->y += light->y;
    fullCureFallingWork->z += light->z;
    PlaceScaledBillboard((EffectScratchVector *)fullCureFallingWork, light->size, 0);
    fullCurePacketPointer = DrawEffectSprite((SpriteRectRequest *)fullCureFallingRequest, battleOrderingTable + 112, 12, fullCurePacketPointer);
    if (!battlePaused) {
        light->frame++;
        light->y += light->fallSpeed;
        light->turnX += 18;
        light->turnY += 69;
        light->turnZ += 120;
    }
}

/* WHAT IT DOES: Draws the light model that stands over the target of FullCure.
 * HOW: It comes out of black in 10 frames. Then it gets narrower for 40 frames until nothing is
 *      left, and fades to black in the last 20; its height stays. While the battle is paused it
 *      only counts the frames, and nothing reads that count.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D5422 ff7 DrawFullCurePillar */
void DrawFullCurePillar(void)
{
    int theProgress;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    if (!(fullCurePillarReady & 1)) {
        fullCurePillarReady |= 1;
        fullCurePillarMatrix = (EffectScratchWork *)GetScratchpad(0);
    }
    fullCurePillarModel = GetDrawingOfSet(1, fullCureSet);
    age = effect->frame;
    if (age < 10) {
        theProgress = (age << 12) / 10;
        fullCurePillarScaleZ = 0x1000;
        fullCurePillarScaleX = fullCurePillarScaleZ;
        fullCurePillarFade = 0x1000 - theProgress;
    } else {
        age -= 10;
        if (age < 40) {
            theProgress = (age << 12) / 40;
            fullCurePillarScaleZ = (theProgress * -0x1000 >> 12) + 0x1000;
            fullCurePillarScaleX = fullCurePillarScaleZ;
            if (age < 20) {
                fullCurePillarFade = 0;
            } else {
                theProgress = (age - 20 << 12) / 20;
                fullCurePillarFade = theProgress;
            }
        } else {
            effect->state = 0xffff;
            return;
        }
    }
    fullCurePillarX = effect->x;
    fullCurePillarY = 0;
    fullCurePillarZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&fullCurePillarScaleX, (PsxMatrixNode *)fullCurePillarMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)fullCurePillarMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)fullCurePillarMatrix);
    PsxSetFarColour(0, 0, 0);
    fullCurePacketPointer = DrawEffectModel((ModelDrawRequest *)&fullCurePillarModel, battleOrderingTable + 112, 12, fullCurePacketPointer);
    if (!battlePaused) {
        effect->frame++;
    } else {
        fullCurePauseCount++;
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: Called when FullCure starts; it has room for three words that it never uses.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004D560A ff7 FullCureStartHook */
void FullCureStartHook(void)
{
    int unused[3];
}

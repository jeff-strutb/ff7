#include "game.h"

/* WHAT IT DOES: Loads the model of an effect creature, such as a summon.
 * HOW: Fills in the options for the fifth kind of model and reads the data file, or builds the
 *      model from its converted files when those are used.
 * Entry: the blend mode for its pictures and the name of its file, 0 for none.
 * Exit: the model, or 0 without a file. */
/* @implements 0x005C0C10 ff7 LoadEffectCreatureModel */
int LoadEffectCreatureModel(int blendMode, int fileName)
{
    RenderState *summary;
    int part;
    GraphicsLoadOptions *loadOptions;
    int modelKind;
    int modelOptionData[17];
    int model;
    ModelLoadOptions *options;
    int ownLoadOptionData[29];

    modelKind = 0;
    model = 0;
    if (fileName) {
        options = (ModelLoadOptions *)modelOptionData;
        loadOptions = (GraphicsLoadOptions *)ownLoadOptionData;
        InitModelOptions(options);
        InitLoadOptions(loadOptions);
        SetLoadBlendMode(blendMode, loadOptions);
        SetModelLoadKind(modelKind, 5, options, loadOptions);
        loadOptions->flags |= 0x100000;
        loadOptions->flags |= 0x2000;
        loadOptions->flags |= 0x4000;
        loadOptions->flags |= 0x800;
        loadOptions->flags |= 0x2000000;
        if (options->writeConverted || !options->useConverted) {
            model = LoadEnemyDatFile(options, loadOptions, (MemoryBlock *)fileName);
        }
        if (options->useConverted) {
            part = 0;
            summary = LoadModelSummary(1, (GraphicsLoadOptions *)((int)loadOptions + 64), (MemoryBlock *)fileName);
            if (summary) {
                FreeBattleModel((int *)model);
                model = BuildModelFromSummary(1, part, summary, options, loadOptions, (MemoryBlock *)fileName);
                FreeModelSummary(0, summary);
            }
        }
    }
    return model;
}

/* WHAT IT DOES: Starts the task that leads in a summon.
 * HOW: Puts it in the list of effect tasks.
 * Entry: nothing.
 * Exit: nothing; the task runs from the next frame on. */
/* @implements 0x005C0DA9 ff7 StartSummonIntro */
void StartSummonIntro(void)
{
    StartEffectTask((int)RunSummonIntroTask);
}

/* WHAT IT DOES: Task that hides the party and then starts a summon.
 * HOW: On the first frame it plays sound 41 and asks the three party members to fade out in 14
 *      frames. When the enemies stand on both sides, the ones not aimed at fade out as well.
 *      After the wait it marks that an effect has the camera, stops the party's scripts, loads
 *      the creature of the summon and starts its effect. The knights of the round table come
 *      with their own creatures, so for them the creature is not set up.
 * Entry: nothing.
 * Exit: nothing; the task ends itself. */
/* @implements 0x005C0DBB ff7 RunSummonIntroTask */
void RunSummonIntroTask(void)
{
    int summon;
    int blendMode;
    int model;
    int fileName;
    int member_val;

    specialActionRunning = 0;
    switch (effectTasks[currentEffectTask].frame) {
    case 0:
        effectTasks[currentEffectTask].frame++;
        effectTasks[currentEffectTask].x = 14;
        actorFadeFrames = 14;
        RestartSoundEffect(41);
        for (member_val = 0; member_val < 3; member_val++) {
            battleActorStates[member_val].requestFlags = battleActorStates[member_val].requestFlags | 2;
        }
        if (shownFormation == 4) {
            FadeOutOtherEnemies();
        }
        break;
    case 1:
        if (!effectTasks[currentEffectTask].x) {
            cinematicEffectActive = 1;
            battleActorStates[0].displayFlags = battleActorStates[0].displayFlags | 2;
            secondMemberDisplayFlags = secondMemberDisplayFlags | 2;
            thirdMemberDisplayFlags = thirdMemberDisplayFlags | 2;
            effectTasks[currentEffectTask].frame++;
            effectTasks[currentEffectTask].x = 45;
            if (keepRenderListAtEffects) {
            } else {
                DropFirstLayerTextures();
            }
            summon = battleActorStates[actingActor].actionIndex;
            fileName = summonModelFiles[summon].fileName;
            blendMode = summonModelFiles[summon].blendMode;
            model = LoadEffectCreatureModel(blendMode, fileName);
            SetEffectCreatureModel((int *)model, battleResources);
            switch ((u32)battleActorStates[actingActor].actionIndex) {
            case 7:
                effectStartResult = StartBahamutSummon(actionTargets, actingActor);
                break;
            case 0:
                effectStartResult = StartChocoboMogSummon(actionTargets, actingActor);
                break;
            case 16:
                effectStartResult = StartFatChocoboSummon(actionTargets, actingActor);
                break;
            case 1:
                effectStartResult = StartShivaSummon(actionTargets, actingActor);
                break;
            case 12:
                effectStartResult = StartHadesSummon(actionTargets, actingActor);
                break;
            case 10:
                effectStartResult = StartPhoenixSummon(actionTargets, actingActor);
                break;
            case 9:
                effectStartResult = StartAlexanderSummon(actionTargets, actingActor);
                break;
            case 8:
                effectStartResult = StartKjataSummon(actionTargets, actingActor);
                break;
            case 3:
                effectStartResult = StartRamuhSummon(actionTargets, actingActor);
                break;
            case 6:
                effectStartResult = StartLeviathanSummon(actionTargets, actingActor);
                break;
            case 4:
                effectStartResult = StartTitanSummon(actionTargets, actingActor);
                break;
            case 11:
                effectStartResult = StartNeoBahamutSummon(actionTargets, actingActor);
                break;
            case 14:
                effectStartResult = StartBahamutZeroSummon(actionTargets, actingActor);
                break;
            case 5:
                effectStartResult = StartOdinSwordSummon(actionTargets, actingActor);
                break;
            case 17:
                effectStartResult = StartOdinLanceSummon(actionTargets, actingActor);
                break;
            case 2:
                effectStartResult = StartIfritSummon(actionTargets, actingActor);
                break;
            case 13:
                effectStartResult = StartTyphonSummon(actionTargets, actingActor);
                break;
            case 15:
                StartKnightsOfTheRoundSummon(actionTargets, actingActor);
                effectTasks[currentEffectTask].state = 0xffff;
                return;
            }
            InitEffectCreature();
            creatureDisplayFlags = creatureDisplayFlags | 0x10;
            effectTasks[currentEffectTask].state = 0xffff;
        } else {
            effectTasks[currentEffectTask].x--;
        }
    }
}

/* WHAT IT DOES: Lets the enemies fade out that a summon is not aimed at.
 * HOW: Keeps the display flags of the six enemies and asks all of them to fade out. The request
 *      is taken back for hidden enemies and for all that start at the same place as a target.
 * Entry: nothing.
 * Exit: nothing; the fade requests and the kept flags are set. */
/* @implements 0x005C12AF ff7 FadeOutOtherEnemies */
void FadeOutOtherEnemies(void)
{
    int neighbour;
    int enemy;

    for (enemy = 4; enemy < 10; enemy++) {
        savedActorDrawFlags[enemy] = battleActorStates[enemy].displayFlags;
        battleActorStates[enemy].requestFlags = battleActorStates[enemy].requestFlags | 2;
    }
    for (enemy = 4; enemy < 10; enemy++) {
        if (savedActorDrawFlags[enemy] & 4) {
            battleActorStates[enemy].requestFlags = battleActorStates[enemy].requestFlags & ~0x2;
        }
        if (actionTargets & 1 << enemy) {
            for (neighbour = 4; neighbour < 10; neighbour++) {
                if (actorStartPlaces[enemy].x == actorStartPlaces[neighbour].x && actorStartPlaces[enemy].z == actorStartPlaces[neighbour].z) {
                    battleActorStates[neighbour].requestFlags = battleActorStates[neighbour].requestFlags & ~0x2;
                }
            }
        }
    }
}

/* WHAT IT DOES: Starts the effect of a limit break, enemy skill, enemy attack, spell or item
 *      that shows a creature.
 * HOW: The kind and the number of the action choose the effect and one of six creature files.
 *      The creature is loaded, gets no shadow and counts as busy, so the battle waits for it.
 * Entry: mask of the targets, and a value that is not read.
 * Exit: nothing; the effect runs and the creature is ready. */
/* @implements 0x005C13F4 ff7 StartSpecialActionEffect */
void StartSpecialActionEffect(int targets, int unusedActor)
{
    int blendMode;
    int model;
    int fileName;
    int creatureNumber;

    creatureNumber = -1;
    if (keepRenderListAtEffects) {
    } else {
        DropFirstLayerTextures();
    }
    specialActionRunning = 1;
    switch (battleActorStates[actingActor].actionKind) {
    case 20:
        switch (battleActorStates[actingActor].actionIndex) {
        case 61:
            effectStartResult = StartDeathEffect(targets, actingActor);
            creatureNumber = 0;
            break;
        case 58:
            effectStartResult = StartLimitEffect58(targets, actingActor);
            creatureNumber = 1;
            break;
        case 57:
            effectStartResult = StartLimitEffect57(targets, actingActor);
            creatureNumber = 2;
        }
        break;
    case 13:
        switch (battleActorStates[actingActor].actionIndex) {
        case 18:
            effectStartResult = StartChocobuckleEffect(targets, actingActor);
            creatureNumber = 5;
            break;
        case 20:
            effectStartResult = StartDeathSentenceEffect(targets, actingActor);
            creatureNumber = 3;
            break;
        case 21:
            effectStartResult = StartRouletteEffect(targets, actingActor);
            creatureNumber = 3;
            break;
        case 5:
            effectStartResult = StartAngelWhisperEffect(targets, actingActor);
            creatureNumber = 4;
        }
        break;
    case 32:
        switch (battleActorStates[actingActor].actionIndex) {
        case 50:
            effectStartResult = StartJokerEffect(targets, actingActor);
            creatureNumber = 3;
            break;
        case 144:
            effectStartResult = StartEnemyReviveEffect(targets, actingActor);
            creatureNumber = 4;
        }
        break;
    case 2:
        switch (battleActorStates[actingActor].actionIndex) {
        case 7:
            effectStartResult = StartLifeEffect(targets, actingActor);
            creatureNumber = 4;
            break;
        case 8:
            effectStartResult = StartLife2Effect(targets, actingActor);
            creatureNumber = 4;
            break;
        case 24:
            effectStartResult = StartDeathEffect(targets, actingActor);
            creatureNumber = 0;
            break;
        case 12:
            effectStartResult = StartConfusionEffect(targets, actingActor);
            creatureNumber = 5;
        }
        break;
    case 4:
        switch (battleActorStates[actingActor].actionIndex) {
        case 24:
            effectStartResult = StartDeathEffect(targets, actingActor);
            creatureNumber = 0;
            break;
        case 29:
            effectStartResult = StartConfusionEffect(targets, actingActor);
            creatureNumber = 5;
        }
    }
    if (creatureNumber >= 0 && creatureNumber < 6) {
        fileName = specialModelFiles[creatureNumber];
        blendMode = 6;
        model = LoadEffectCreatureModel(blendMode, fileName);
        SetEffectCreatureModel((int *)model, battleResources);
    }
    creatureScriptIdle = 0;
    InitEffectCreature();
    creatureDisplayFlags = creatureDisplayFlags | 0x10;
}

/* WHAT IT DOES: Task that brings the party back after a summon and lets the camera go.
 * HOW: Waits until no effect task runs. Then it asks the party to fade in within 14 frames and
 *      lets the scripts of the members in use go on. Enemies that were faded out come back as
 *      well. After 14 frames the camera is free and the creature counts as finished.
 * Entry: nothing.
 * Exit: nothing; the task ends itself. */
/* @implements 0x005C182C ff7 EndSpecialActionTask */
void EndSpecialActionTask(void)
{
    int member;

    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        if (!effectTaskCount) {
            for (member = 0; member < 3; member++) {
                battleActorStates[member].requestFlags = battleActorStates[member].requestFlags | 4;
                if (partyMembers[member] != 255) {
                    battleActorStates[member].displayFlags = battleActorStates[member].displayFlags & ~0x2;
                }
            }
            if (shownFormation == 4) {
                FadeInOtherEnemies();
            }
            drawTasks[currentDrawTask].frame = 1;
            drawTasks[currentDrawTask].framesLeft = 14;
            actorFadeFrames = 14;
        }
        break;
    default:
        if (!drawTasks[currentDrawTask].framesLeft) {
            drawTasks[currentDrawTask].state = 0xffff;
            cinematicEffectActive = 0;
            creatureScriptIdle = 1;
        } else {
            drawTasks[currentDrawTask].framesLeft--;
        }
    }
}

/* WHAT IT DOES: Brings back the enemies that were faded out for a summon.
 * HOW: Asks all enemies that were not aimed at and not hidden before to fade in. Those that
 *      start at the same place as a target were never faded out, so their request is taken
 *      back.
 * Entry: nothing.
 * Exit: nothing; the fade requests and display flags are set. */
/* @implements 0x005C1975 ff7 FadeInOtherEnemies */
void FadeInOtherEnemies(void)
{
    int neighbour;
    int enemy;

    for (enemy = 4; enemy < 10; enemy++) {
        if (!(actionTargets & 1 << enemy) && !(savedActorDrawFlags[enemy] & 4)) {
            battleActorStates[enemy].requestFlags = battleActorStates[enemy].requestFlags | 4;
            battleActorStates[enemy].displayFlags = battleActorStates[enemy].displayFlags & ~0x4;
        }
    }
    for (enemy = 4; enemy < 10; enemy++) {
        if (actionTargets & 1 << enemy) {
            for (neighbour = 4; neighbour < 10; neighbour++) {
                if (enemy != neighbour && (actorStartPlaces[enemy].x == actorStartPlaces[neighbour].x && actorStartPlaces[enemy].z == actorStartPlaces[neighbour].z)) {
                    battleActorStates[neighbour].requestFlags = battleActorStates[neighbour].requestFlags & ~0x4;
                    battleActorStates[neighbour].displayFlags = battleActorStates[neighbour].displayFlags & ~0x4;
                }
            }
        }
    }
}

/* WHAT IT DOES: Task that runs and shows the creature of an effect.
 * HOW: At the end marker the task stops itself and starts the one that follows: the end of a
 *      summon, or the fading of the creature. On the first frame it puts the creature at the
 *      place the effect gave and lets the camera glide back later. Then it handles fades, runs
 *      the creature's script and asks for the model to be drawn, except in the first frame of a
 *      special action. Each empty if (0) is a test the compiler left out: no code of it is
 *      left, only a gap in the order the registers are used.
 * Entry: nothing.
 * Exit: nothing; the creature and the draw list are changed. */
/* @implements 0x005C1AF1 ff7 RunEffectCreatureTask */
void RunEffectCreatureTask(void)
{
    if (creatureStep == 255) {
        effectTasks[currentEffectTask].state = 0xffff;
        if (!specialActionRunning) {
            StartDrawTask((int)EndSpecialActionTask);
        } else {
            StartDrawTask((int)FadeOutEffectCreatureTask);
        }
    }
    if (!*(s8 *)&creatureStep) {
        summonActorX = creatureStartX;
        summonActorY = creatureStartY;
        summonActorZ = creatureStartZ;
        effectCreatureTurnY = creatureStartTurn;
        creatureStep = 1;
        cameraGlideOn = 1;
    }
    StartRequestedFades(3);
    RunEffectCreatureScript();
    if (specialActionRunning && !effectTasks[currentEffectTask].frame) {
        effectTasks[currentEffectTask].frame = 1;
        if (0) {
            /* left out by the compiler */
        }
    } else if (creatureStep == 255) {
        QueueActorModel(0, 0, 3);
    } else {
        QueueActorModel(1, 0, 3);
    }
}

/* WHAT IT DOES: Task that lets the creature of a special action fade away.
 * HOW: Asks for a fade of 14 frames and goes on running and drawing the creature. When the time
 *      is over its script stops, it gets its shadow flag back and is no longer drawn.
 * Entry: nothing.
 * Exit: nothing; the task ends itself. */
/* @implements 0x005C1BFF ff7 FadeOutEffectCreatureTask */
void FadeOutEffectCreatureTask(void)
{
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        creatureRequestFlags = creatureRequestFlags | 2;
        drawTasks[currentDrawTask].frame = 1;
        drawTasks[currentDrawTask].framesLeft = 14;
        actorFadeFrames = 14;
        break;
    default:
        if (!drawTasks[currentDrawTask].framesLeft) {
            creatureDisplayFlags = creatureDisplayFlags | 2;
            creatureDisplayFlags = creatureDisplayFlags & ~0x10;
            drawTasks[currentDrawTask].state = 0xffff;
            creatureScriptIdle = 1;
            QueueActorModel(0, 0, 3);
            return;
        }
        drawTasks[currentDrawTask].framesLeft--;
    }
    StartRequestedFades(3);
    RunEffectCreatureScript();
    QueueActorModel(1, 0, 3);
}

/* WHAT IT DOES: Runs the animation script of the effect creature.
 * HOW: Does so only when the creature's script is not halted and a model is loaded.
 * Entry: nothing.
 * Exit: nothing; the creature moves on. */
/* @implements 0x005C1D0A ff7 RunEffectCreatureScript */
void RunEffectCreatureScript(void)
{
    int *creature;
    int *scripts;

    if (!(creatureDisplayFlags & 2) && battleResources) {
        creature = battleResources->creatureModel;
        if (creature) {
            scripts = (int *)*creature;
            summonActorModel = creature;
            RunActorScript(3, (u8 **)scripts, 0, 0);
        }
    }
}

/* WHAT IT DOES: Makes a newly loaded effect creature ready to be shown.
 * HOW: Turns the first eight offsets of its file into addresses. Then it sets normal size, no
 *      turn, place 0, no fading, no shadow, no body parts and the start values for the camera
 *      around it, and asks for its script to start.
 * Entry: nothing.
 * Exit: nothing; the actor record in slot 3 is set. */
/* @implements 0x005C1D60 ff7 InitEffectCreature */
void InitEffectCreature(void)
{
    int *creature;
    int i;
    int *scriptOffsets;
    int result;

    result = effectStartResult;
    if (battleResources) {
        creature = battleResources->creatureModel;
        if (creature) {
            scriptOffsets = (int *)*creature;
            for (i = 0; i < 8; i++) {
                scriptOffsets[i] += *creature;
            }
        }
        ResetActorMatrices(3, 0, 0);
    }
    creatureShadowScaleX = 0;
    creatureShadowScaleZ = 0;
    creatureModelFlags = 0;
    summonActorScale = 0x1000;
    creatureSpeedState = 0;
    creatureCameraLift = 0;
    creatureCameraScaleX = 448;
    creatureCameraScaleY = 512;
    creatureCameraScaleZ = 448;
    creatureScaleSpare = 0;
    for (i = 0; i < 6; i++) {
        creatureCameraPlaceA[i] = creatureCameraNear[i];
        creatureCameraPlaceB[i] = creatureCameraFar[i];
    }
    creatureSlotOffset = 0;
    summonActorTransparency = creatureSlotOffset;
    creatureTextureScroll = summonActorTransparency;
    summonActorZ = 0;
    summonActorY = summonActorZ;
    summonActorX = summonActorY;
    effectCreatureTurnZ = 0;
    summonActorTurnX = effectCreatureTurnZ;
    effectCreatureTurnY = 0;
    for (i = 0; i < 16; i++) {
        creatureParts[i] = 0;
    }
    creatureDisplayFlags = 128;
    creatureRequestFlags = 0;
    creatureRequestFlags = creatureRequestFlags | 1;
    creatureStartScript = 0;
    creatureActionScript = creatureStartScript;
}

/* WHAT IT DOES: Loads the models of all eighteen summons one after the other and frees each at
 *      once.
 * HOW: Uses the table of summon files. It serves no battle; nothing in the source calls it by
 *      name.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005C1F2C ff7 LoadAndFreeSummonModels */
void LoadAndFreeSummonModels(void)
{
    int summon;
    int blendMode;
    int model;
    int fileName;

    for (summon = 0; summon < 18; summon++) {
        fileName = summonModelFiles[summon].fileName;
        blendMode = summonModelFiles[summon].blendMode;
        model = LoadEffectCreatureModel(blendMode, fileName);
        FreeBattleModel((int *)model);
    }
}

/* WHAT IT DOES: Loads the six creature models of special actions one after the other and frees
 *      each at once.
 * HOW: Uses the table of their files. It serves no battle; nothing in the source calls it by
 *      name.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005C1F89 ff7 LoadAndFreeSpecialModels */
void LoadAndFreeSpecialModels(void)
{
    int i;
    int blendMode;
    int model;
    int fileName;

    for (i = 0; i < 6; i++) {
        fileName = specialModelFiles[i];
        blendMode = 6;
        model = LoadEffectCreatureModel(blendMode, fileName);
        FreeBattleModel((int *)model);
    }
}

/* WHAT IT DOES: Moves the three camera views on by one frame.
 * HOW: For each view it runs the script of the point looked at and then the script of the eye.
 *      The camera tasks they started follow. Nothing happens while the camera is held.
 * Entry: number of the camera movement and number of the action.
 * Exit: nothing; the views are changed. */
/* @implements 0x005C1FE0 ff7 RunCameraScripts */
void RunCameraScripts(s16 movement, s16 actionNumber)
{
    int view;

    if (!cameraScriptsHeld) {
        for (view = 0; view < 3; view++) {
            RunCameraTargetScript(view, actionNumber, movement);
            RunCameraEyeScript(view, actionNumber, movement);
        }
        RunCameraTasks();
    }
}

/* WHAT IT DOES: Chooses which camera the battle picture is seen with.
 * HOW: The setting for camera movement, stage 78 and the number of the camera movement decide
 *      between the fixed camera of the formation, the view in use, and the fourth view, which
 *      glides back to the fixed camera. After the win the view in use is taken, or the fixed
 *      camera when movement is turned off. Seven camera numbers do not take the fixed camera
 *      even when the movement is turned off. Stage 78 always sets the first camera setting.
 * Entry: the number of the movement, or -1 or -2 for a fixed choice.
 * Exit: nothing; the eye and the point looked at are set. */
/* @implements 0x005C203E ff7 ChooseBattleCamera */
void ChooseBattleCamera(s16 movement)
{
    if (battleSetup == 78) {
        optionFlags = optionFlags & ~0x100;
        optionFlags = optionFlags & ~0x200;
    }
    if (victoryShown == 100) {
        if ((optionFlags & 0x300) == 256) {
            UseFixedCamera();
            return;
        }
        cameraGlideOn = 1;
        UseCameraView(cameraViewNumber);
    } else if (!battleInputWindow && !cinematicEffectActive) {
        UseGlidingCamera();
    } else {
        switch (movement) {
        case -1:
            if ((optionFlags & 0x300) == 256) {
                UseFixedCamera();
            } else {
                UseGlidingCamera();
            }
            break;
        case -2:
            cameraGlideOn = 1;
            UseCameraView(cameraViewNumber);
            break;
        default:
            if ((optionFlags & 0x300) == 256) {
                if (movement == 59 || (movement == 60 || (movement == 69 || (movement == 89 || (movement == 109 || (movement == 119 || movement == 203)))))) {
                    if (battleShowIdle == 1) {
                        UseGlidingCamera();
                    } else {
                        cameraGlideOn = 1;
                        UseCameraView(cameraViewNumber);
                    }
                } else {
                    UseFixedCamera();
                }
            } else if (battleShowIdle == 1) {
                if (battleSetup == 78) {
                    cameraGlideOn = 1;
                    UseCameraView(cameraViewNumber);
                } else {
                    UseGlidingCamera();
                }
            } else {
                cameraGlideOn = 1;
                UseCameraView(cameraViewNumber);
            }
        }
    }
}

/* WHAT IT DOES: Shows the battle through the view that glides back to the fixed camera.
 * HOW: Moves the fourth view on and takes it over.
 * Entry: nothing.
 * Exit: nothing; the eye and the point looked at are set. */
/* @implements 0x005C2219 ff7 UseGlidingCamera */
void UseGlidingCamera(void)
{
    GlideCameraTowardsFixed();
    UseCameraView(3);
}

/* WHAT IT DOES: Shows the battle through the fixed camera in use.
 * HOW: Copies its eye and the point it looks at from the formation.
 * Entry: nothing.
 * Exit: nothing; the eye and the point looked at are set. */
/* @implements 0x005C222D ff7 UseFixedCamera */
void UseFixedCamera(void)
{
    cameraEyeX = formationCameras[fixedCameraNumber].eyeX;
    cameraEyeY = formationCameras[fixedCameraNumber].eyeY;
    cameraEyeZ = formationCameras[fixedCameraNumber].eyeZ;
    cameraTargetX = formationCameras[fixedCameraNumber].targetX;
    cameraTargetY = formationCameras[fixedCameraNumber].targetY;
    cameraTargetZ = formationCameras[fixedCameraNumber].targetZ;
}

/* WHAT IT DOES: Shows the battle through one of the four camera views.
 * HOW: Copies the eye and the point looked at from their tracks.
 * Entry: number of the view, 3 being the gliding one.
 * Exit: nothing; the eye and the point looked at are set. */
/* @implements 0x005C22C0 ff7 UseCameraView */
void UseCameraView(s16 view)
{
    cameraEyeX = cameraEyeTracks[view].x;
    cameraEyeY = cameraEyeTracks[view].y;
    cameraEyeZ = cameraEyeTracks[view].z;
    cameraTargetX = cameraTargetTracks[view].x;
    cameraTargetY = cameraTargetTracks[view].y;
    cameraTargetZ = cameraTargetTracks[view].z;
}

/* WHAT IT DOES: Runs the script that moves the eye of one camera view, up to its next pause.
 * HOW: The movement number and the view choose the script in the camera file; -1 takes an empty
 *      script, -2 one of the opening scripts and -3 the scripts of the third list in the file.
 *      Offsets in the file lose the address the file was made for. Each byte above 212 is a
 *      command: set the eye, move it in some frames, circle, follow an actor or a body part,
 *      place it before the target or the acting one, take a fixed camera, choose even or eased
 *      speed, wait, play a sound, flash the screen. Command 254 with 192 behind it starts the
 *      script again once the wait is over. Command 255 ends it and stays there.
 * Entry: the view, the number of the action, which is not read, and the number of the movement.
 * Exit: nothing; the eye of the view and the camera tasks are changed. */
/* @implements 0x005C2341 ff7 RunCameraEyeScript */
void RunCameraEyeScript(s8 view, s16 actionNumber, s16 movement)
{
    ScriptWork *theWork;
    int fileOffset;
    CameraFileHeader *theCameraFile;
    int taskSlot;
    int *scripts;
    CameraMoveTask *theMove;

    theWork = (ScriptWork *)battleWorkArea;
    theWork->isRunning = 1;
    theCameraFile = battleCameraFile;
    fileOffset = theCameraFile->eyeScripts - cameraFileBase;
    scripts = (int *)((int)battleCameraFile + fileOffset);
    fileOffset = scripts[(movement * 3 + view)] - cameraFileBase;
    theWork->script = (s8 *)((int)battleCameraFile + fileOffset);
    if (movement == -3) {
        theCameraFile = battleCameraFile;
        fileOffset = theCameraFile->victoryEyeScripts - cameraFileBase;
        scripts = (int *)((int)battleCameraFile + fileOffset);
        fileOffset = scripts[view] - cameraFileBase;
        theWork->script = (s8 *)((int)battleCameraFile + fileOffset);
    }
    if (movement == -1) {
        theWork->script = (s8 *)stillEyeScript;
    }
    if (movement == -2) {
        theWork->script = (s8 *)openingEyeScripts[openingMovement];
    }
    if (cameraEyeTracks[view].scriptPlace == 255) {
        cameraEyeTracks[view].turnOffsets = 0;
        cameraEyeTracks[view].scriptPlace = 0;
        cameraEyeTracks[view].waitFrames = 0;
        cameraEyeTracks[view].evenSpeed = 0;
    }
    while (theWork->isRunning) {
        theWork->opcode = theWork->script[cameraEyeTracks[view].scriptPlace];
        cameraEyeTracks[view].scriptPlace++;
        switch (*(u8 *)((char *)theWork + 1)) {
        case 254:
            if (!cameraEyeTracks[view].waitFrames) {
                theWork->opcode = theWork->script[cameraEyeTracks[view].scriptPlace];
                if (theWork->opcode == 192) {
                    cameraEyeTracks[view].scriptPlace = 0;
                    cameraEyeTracks[view].waitFrames = 0;
                }
            }
            break;
        case 215:
            *battleWorkA = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkB = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            scriptSwitches[*battleWorkA] = *battleWorkB;
            UpdateScriptGaugeHold();
            break;
        case 213:
            *battleWorkA = ReadCameraEyeWord(theWork->script, view);
            PlayBattleSoundAtActor(*battleWorkA, -1, 64);
            break;
        case 214:
            PlayBattleSoundAtActor(268, -1, 64);
            battlePacketPointer = AddScreenColour(250, 250, 250);
            break;
        case 217:
            cameraEyeTracks[view].x = cameraEyeX;
            cameraEyeTracks[view].y = cameraEyeY;
            cameraEyeTracks[view].z = cameraEyeZ;
            break;
        case 225:
            cameraEyeTracks[view].x = formationCameras[fixedCameraNumber].eyeX;
            cameraEyeTracks[view].y = formationCameras[fixedCameraNumber].eyeY;
            cameraEyeTracks[view].z = formationCameras[fixedCameraNumber].eyeZ;
            break;
        case 221:
            fixedCameraNumber = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            break;
        case 226:
            taskSlot = StartCameraTask((int)MoveEyeTask);
            theMove = (CameraMoveTask *)&cameraTasks[taskSlot];
            theMove->goalX = formationCameras[fixedCameraNumber].eyeX;
            theMove->goalY = formationCameras[fixedCameraNumber].eyeY;
            theMove->goalZ = formationCameras[fixedCameraNumber].eyeZ;
            theMove->framesLeft = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            theMove->startX = cameraEyeTracks[view].x;
            theMove->startY = cameraEyeTracks[view].y;
            theMove->startZ = cameraEyeTracks[view].z;
            theMove->view = view;
            break;
        case 218:
            cameraEyeTracks[view].evenSpeed = 0;
            break;
        case 219:
            cameraEyeTracks[view].evenSpeed = 1;
            break;
        case 222:
            if (theWork->script[cameraEyeTracks[view].scriptPlace++]) {
                cameraSubject = 3;
            }
            break;
        case 249:
            cameraEyeTracks[view].x = ReadCameraEyeWord(theWork->script, view);
            cameraEyeTracks[view].y = ReadCameraEyeWord(theWork->script, view);
            cameraEyeTracks[view].z = ReadCameraEyeWord(theWork->script, view);
            break;
        case 248:
            taskSlot = StartCameraTask((int)CircleCameraEyeTask);
            cameraTasks[taskSlot].valueB = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[taskSlot].valueC = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[taskSlot].valueD = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[taskSlot].valueE = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[taskSlot].valueA = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[taskSlot].framesLeft = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[taskSlot].valueF = view;
            break;
        case 245:
            cameraEyeTracks[view].waitFrames = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            break;
        case 244:
            if (cameraEyeTracks[view].waitFrames) {
                cameraEyeTracks[view].waitFrames--;
                cameraEyeTracks[view].scriptPlace--;
                theWork->isRunning = 0;
            }
            break;
        case 220:
            cameraEyeTracks[view].turnOffsets = 1;
            break;
        case 241:
            cameraEyeTracks[view].turnOffsets = 0;
            break;
        case 223:
            cameraSubject = 15;
            break;
        case 243:
            *battleWorkD = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkC = ReadCameraEyeWord(theWork->script, view);
            theWork->valueB = 0x1000 - (battleActorStates[cameraSubject].turnY + 0x800) + *battleWorkC;
            theWork->valueA = (battleActorStates[actingActor].bodyRadius * battleActorStates[actingActor].scale >> 12) + (battleActorStates[cameraSubject].bodyRadius * battleActorStates[cameraSubject].scale >> 12);
            cameraEyeTracks[view].x = battleActorStates[cameraSubject].x - (PsxSin(theWork->valueB) * theWork->valueA / 0x1000 << *battleWorkD);
            cameraEyeTracks[view].z = battleActorStates[cameraSubject].z + (PsxCos(theWork->valueB) * theWork->valueA / 0x1000 << *battleWorkD);
            cameraEyeTracks[view].y = cameraTargetTracks[view].y - ReadCameraEyeWord(theWork->script, view);
            break;
        case 242:
            *battleWorkD = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkC = ReadCameraEyeWord(theWork->script, view);
            theWork->valueB = 0x1000 - (battleActorStates[actingActor].turnY + 0x800) + *battleWorkC;
            theWork->valueA = (battleActorStates[actingActor].bodyRadius * battleActorStates[actingActor].scale >> 12) + (battleActorStates[cameraSubject].bodyRadius * battleActorStates[cameraSubject].scale >> 12);
            cameraEyeTracks[view].x = battleActorStates[actingActor].x - (PsxSin(theWork->valueB) * theWork->valueA / 0x1000 << *battleWorkD);
            cameraEyeTracks[view].z = battleActorStates[actingActor].z + (PsxCos(theWork->valueB) * theWork->valueA / 0x1000 << *battleWorkD);
            cameraEyeTracks[view].y = cameraTargetTracks[view].y - ReadCameraEyeWord(theWork->script, view);
            break;
        case 239:
            *battleWorkD = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkF = *(s8 *)((char *)battleActorStates + *battleWorkD * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkA = ReadCameraEyeWord(theWork->script, view);
            *battleWorkB = ReadCameraEyeWord(theWork->script, view);
            *battleWorkC = ReadCameraEyeWord(theWork->script, view);
            PutEyeAtActor(*battleWorkD, *battleWorkF, view, 0);
            theWork->isRunning = 0;
            break;
        case 247:
            *battleWorkF = *(s8 *)((char *)battleActorStates + cameraSubject * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkA = ReadCameraEyeWord(theWork->script, view);
            *battleWorkB = ReadCameraEyeWord(theWork->script, view);
            *battleWorkC = ReadCameraEyeWord(theWork->script, view);
            PutEyeAtActor(cameraSubject, *battleWorkF, view, 1);
            theWork->isRunning = 0;
            break;
        case 240:
            *battleWorkF = *(s8 *)((char *)battleActorStates + actingActor * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkA = ReadCameraEyeWord(theWork->script, view);
            *battleWorkB = ReadCameraEyeWord(theWork->script, view);
            *battleWorkC = ReadCameraEyeWord(theWork->script, view);
            PutEyeAtActor(actingActor, *battleWorkF, view, 0);
            theWork->isRunning = 0;
            break;
        case 235:
            theWork->valueA = StartCameraTask((int)FollowActorWithEyeTask);
            cameraTasks[theWork->valueA].valueB = theWork->script[cameraEyeTracks[view].scriptPlace];
            *battleWorkD = cameraTasks[theWork->valueA].valueB;
            cameraEyeTracks[view].scriptPlace++;
            cameraTasks[theWork->valueA].valueC = *(s8 *)((char *)battleActorStates + *battleWorkD * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            cameraTasks[theWork->valueA].valueE = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].offsetY = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].valueA = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].framesLeft = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            cameraTasks[theWork->valueA].valueD = view;
            cameraTasks[theWork->valueA].valueF = 0;
            break;
        case 233:
            theWork->valueA = StartCameraTask((int)FollowActorWithEyeTask);
            cameraTasks[theWork->valueA].valueB = cameraSubject;
            cameraTasks[theWork->valueA].valueC = *(s8 *)((char *)battleActorStates + cameraSubject * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            cameraTasks[theWork->valueA].valueE = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].offsetY = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].valueA = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].framesLeft = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            cameraTasks[theWork->valueA].valueD = view;
            cameraTasks[theWork->valueA].valueF = 1;
            break;
        case 231:
            theWork->valueA = StartCameraTask((int)FollowActorWithEyeTask);
            cameraTasks[theWork->valueA].valueB = actingActor;
            cameraTasks[theWork->valueA].valueC = *(s8 *)((char *)battleActorStates + actingActor * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            cameraTasks[theWork->valueA].valueE = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].offsetY = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].valueA = ReadCameraEyeWord(theWork->script, view);
            cameraTasks[theWork->valueA].framesLeft = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            cameraTasks[theWork->valueA].valueD = view;
            cameraTasks[theWork->valueA].valueF = 0;
            break;
        case 230:
            taskSlot = StartCameraTask((int)MoveEyeTask);
            theMove = (CameraMoveTask *)&cameraTasks[taskSlot];
            theMove->goalX = ReadCameraEyeWord(theWork->script, view);
            theMove->goalY = ReadCameraEyeWord(theWork->script, view);
            theMove->goalZ = ReadCameraEyeWord(theWork->script, view);
            theMove->framesLeft = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            theMove->startX = cameraEyeTracks[view].x;
            theMove->startY = cameraEyeTracks[view].y;
            theMove->startZ = cameraEyeTracks[view].z;
            theMove->view = view;
            break;
        case 224:
            *battleWorkF = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkD = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkA = *(s16 *)((char *)actorLooks + cameraSubject * 116 + *battleWorkF * 12 + 14) + battleActorStates[cameraSubject].x;
            *battleWorkC = *(s16 *)((char *)actorLooks + cameraSubject * 116 + *battleWorkF * 12 + 18) + battleActorStates[cameraSubject].z;
            if (!*battleWorkF) {
                *battleWorkB = *(s16 *)((char *)actorLooks + cameraSubject * 116 + *battleWorkF * 12 + 16);
            } else {
                *battleWorkB = *(s16 *)((char *)actorLooks + cameraSubject * 116 + *battleWorkF * 12 + 16) + battleActorStates[cameraSubject].y;
            }
            taskSlot = StartCameraTask((int)MoveEyeTask);
            theMove = (CameraMoveTask *)&cameraTasks[taskSlot];
            theMove->goalX = *battleWorkA;
            theMove->goalY = *battleWorkB;
            theMove->goalZ = *battleWorkC;
            theMove->framesLeft = *battleWorkD;
            theMove->startX = cameraEyeTracks[view].x;
            theMove->startY = cameraEyeTracks[view].y;
            theMove->startZ = cameraEyeTracks[view].z;
            theMove->view = view;
            break;
        case 216:
            *battleWorkH = effectTargetList[theWork->script[cameraEyeTracks[view].scriptPlace]];
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkF = *(s8 *)((char *)battleActorStates + *battleWorkH * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            StartEyeMoveToActor(*battleWorkH, view, theWork->script, 1);
            break;
        case 229:
            *battleWorkF = *(s8 *)((char *)battleActorStates + cameraSubject * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            StartEyeMoveToActor(cameraSubject, view, theWork->script, 1);
            break;
        case 228:
            *battleWorkF = *(s8 *)((char *)battleActorStates + actingActor * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            StartEyeMoveToActor(actingActor, view, theWork->script, 0);
            break;
        case 227:
            *battleWorkE = theWork->script[cameraEyeTracks[view].scriptPlace];
            cameraEyeTracks[view].scriptPlace++;
            *battleWorkF = *(s8 *)((char *)battleActorStates + *battleWorkE * 6892 + theWork->script[cameraEyeTracks[view].scriptPlace] + 43);
            cameraEyeTracks[view].scriptPlace++;
            StartEyeMoveToActor(*battleWorkE, view, theWork->script, 0);
            break;
        case 255:
            cameraEyeTracks[view].scriptPlace--;
            theWork->isRunning = 0;
            break;
        default:
            theWork->isRunning = 0;
        }
    }
}

/* WHAT IT DOES: Task that moves the eye of a view in a circle around the point it looks at.
 * HOW: Each frame the angle, the distance and the height change by their steps. The distance is
 *      kept in eighths.
 * Entry: nothing.
 * Exit: nothing; the eye of the view is moved, and the task ends with its last frame. */
/* @implements 0x005C3C7D ff7 CircleCameraEyeTask */
void CircleCameraEyeTask(void)
{
    int current;
    int view;

    current = currentCameraTask;
    view = cameraTasks[current].valueF;
    if (cameraTasks[current].framesLeft == 1) {
        cameraTasks[current].state = 0xffff;
    }
    cameraTasks[current].valueD += cameraTasks[current].valueB;
    cameraEyeTracks[view].x = (PsxSin(cameraTasks[current].valueD) * cameraTasks[current].valueC >> 9) + cameraTargetTracks[view].x;
    cameraEyeTracks[view].z = (PsxCos(cameraTasks[current].valueD) * cameraTasks[current].valueC >> 9) + cameraTargetTracks[view].z;
    cameraEyeTracks[view].y += cameraTasks[current].valueA;
    cameraTasks[current].valueC += cameraTasks[current].valueE;
    cameraTasks[current].framesLeft--;
}

/* WHAT IT DOES: Starts to move the eye of a view to a place beside an actor.
 * HOW: Reads an offset of three words and the number of frames from the script, adds the place
 *      of the actor's body part and starts the move.
 * Entry: the actor or 15 for all targets, the view, the script, and whether the offset follows
 *        the actor's way at rest. The body part is in the sixth shared number.
 * Exit: nothing; a camera task is started. */
/* @implements 0x005C3DDF ff7 StartEyeMoveToActor */
void StartEyeMoveToActor(s16 actor, s8 view, s8 *script, u8 useRestTurn)
{
    int newTask;
    CameraMoveTask *move;

    *battleWorkA = ReadCameraEyeWord(script, view);
    *battleWorkB = ReadCameraEyeWord(script, view);
    *battleWorkC = ReadCameraEyeWord(script, view);
    *battleWorkD = *(u8 *)((char *)script + cameraEyeTracks[view].scriptPlace);
    cameraEyeTracks[view].scriptPlace++;
    FindEyePlaceAtActor(actor, *battleWorkF, view, useRestTurn);
    newTask = StartCameraTask((int)MoveEyeTask);
    move = (CameraMoveTask *)&cameraTasks[newTask];
    move->goalX = *battleWorkA;
    move->goalY = *battleWorkB;
    move->goalZ = *battleWorkC;
    move->framesLeft = *battleWorkD;
    move->startX = cameraEyeTracks[view].x;
    move->startY = cameraEyeTracks[view].y;
    move->startZ = cameraEyeTracks[view].z;
    move->view = view;
}

/* WHAT IT DOES: Runs the script that moves the point one camera view looks at, up to its next
 *      pause.
 * HOW: Works as the script of the eye does, with its own lists in the camera file. The commands
 *      set the point, move it in some frames, follow an actor or a body part, take the point of
 *      a fixed camera, choose even or eased speed and wait. Command 216 also makes the moves of
 *      this script end at height 0.
 * Entry: the view, the number of the action, which is not read, and the number of the movement.
 * Exit: nothing; the point of the view and the camera tasks are changed. */
/* @implements 0x005C3F45 ff7 RunCameraTargetScript */
void RunCameraTargetScript(s8 view, s16 actionNumber, s16 movement)
{
    int *scriptList;
    ScriptWork *work;
    int theFileOffset;
    CameraFileHeader *cameraFile;
    int myTaskSlot;
    CameraMoveTask *theMove;

    work = (ScriptWork *)battleWorkArea;
    work->isRunning = 1;
    cameraFile = battleCameraFile;
    theFileOffset = cameraFile->targetScripts - cameraFileBase;
    scriptList = (int *)((int)battleCameraFile + theFileOffset);
    theFileOffset = scriptList[(movement * 3 + view)] - cameraFileBase;
    work->script = (s8 *)((int)battleCameraFile + theFileOffset);
    if (movement == -3) {
        cameraFile = battleCameraFile;
        theFileOffset = cameraFile->victoryTargetScripts - cameraFileBase;
        scriptList = (int *)((int)battleCameraFile + theFileOffset);
        theFileOffset = scriptList[view] - cameraFileBase;
        work->script = (s8 *)((int)battleCameraFile + theFileOffset);
    }
    if (movement == -1) {
        work->script = (s8 *)stillTargetScript;
    }
    if (movement == -2) {
        work->script = (s8 *)openingTargetScripts[openingMovement];
    }
    if (cameraTargetTracks[view].scriptPlace == 255) {
        cameraTargetTracks[view].scriptPlace = 0;
        cameraTargetTracks[view].waitFrames = 0;
        cameraTargetTracks[view].evenSpeed = 0;
        targetMovesToFloor = 0;
    }
    while (work->isRunning) {
        work->opcode = work->script[cameraTargetTracks[view].scriptPlace];
        cameraTargetTracks[view].scriptPlace++;
        switch (*(u8 *)((char *)work + 1)) {
        case 254:
            if (!cameraTargetTracks[view].waitFrames) {
                work->opcode = work->script[cameraTargetTracks[view].scriptPlace];
                if (work->opcode == 192) {
                    cameraTargetTracks[view].scriptPlace = 0;
                    cameraTargetTracks[view].waitFrames = 0;
                }
            }
            break;
        case 250:
            cameraTargetTracks[view].x = ReadCameraTargetWord(work->script, view);
            cameraTargetTracks[view].y = ReadCameraTargetWord(work->script, view);
            cameraTargetTracks[view].z = ReadCameraTargetWord(work->script, view);
            break;
        case 245:
            cameraTargetTracks[view].waitFrames = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            break;
        case 244:
            if (cameraTargetTracks[view].waitFrames) {
                cameraTargetTracks[view].waitFrames--;
                cameraTargetTracks[view].scriptPlace--;
                work->isRunning = 0;
            }
            break;
        case 219:
            cameraTargetTracks[view].evenSpeed = 0;
            break;
        case 220:
            cameraTargetTracks[view].evenSpeed = 1;
            break;
        case 240:
            *battleWorkD = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            *battleWorkF = *(s8 *)((char *)battleActorStates + *battleWorkD * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            *battleWorkA = ReadCameraTargetWord(work->script, view);
            *battleWorkB = ReadCameraTargetWord(work->script, view);
            *battleWorkC = ReadCameraTargetWord(work->script, view);
            PutTargetAtActor(*battleWorkD, *battleWorkF, view);
            work->isRunning = 0;
            break;
        case 248:
            *battleWorkF = *(s8 *)((char *)battleActorStates + cameraSubject * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            *battleWorkA = ReadCameraTargetWord(work->script, view);
            *battleWorkB = ReadCameraTargetWord(work->script, view);
            *battleWorkC = ReadCameraTargetWord(work->script, view);
            PutTargetAtActor(cameraSubject, *battleWorkF, view);
            work->isRunning = 0;
            break;
        case 222:
            if (work->script[cameraTargetTracks[view].scriptPlace++]) {
                cameraSubject = 3;
            }
            break;
        case 223:
            cameraSubject = 15;
            break;
        case 249:
            *battleWorkF = *(s8 *)((char *)battleActorStates + actingActor * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            *battleWorkA = ReadCameraTargetWord(work->script, view);
            *battleWorkB = ReadCameraTargetWord(work->script, view);
            *battleWorkC = ReadCameraTargetWord(work->script, view);
            PutTargetAtActor(actingActor, *battleWorkF, view);
            work->isRunning = 0;
            break;
        case 236:
            work->valueA = StartCameraTask((int)FollowActorWithTargetTask);
            cameraTasks[work->valueA].valueB = work->script[cameraTargetTracks[view].scriptPlace];
            *battleWorkD = cameraTasks[work->valueA].valueB;
            cameraTargetTracks[view].scriptPlace++;
            cameraTasks[work->valueA].valueC = *(s8 *)((char *)battleActorStates + *battleWorkD * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            cameraTasks[work->valueA].valueE = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].offsetY = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].valueA = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].framesLeft = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            cameraTasks[work->valueA].valueD = view;
            break;
        case 234:
            work->valueA = StartCameraTask((int)FollowActorWithTargetTask);
            cameraTasks[work->valueA].valueB = cameraSubject;
            cameraTasks[work->valueA].valueC = *(s8 *)((char *)battleActorStates + cameraSubject * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            cameraTasks[work->valueA].valueE = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].offsetY = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].valueA = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].framesLeft = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            cameraTasks[work->valueA].valueD = view;
            break;
        case 232:
            work->valueA = StartCameraTask((int)FollowActorWithTargetTask);
            cameraTasks[work->valueA].valueB = actingActor;
            cameraTasks[work->valueA].valueC = *(s8 *)((char *)battleActorStates + actingActor * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            cameraTasks[work->valueA].valueE = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].offsetY = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].valueA = ReadCameraTargetWord(work->script, view);
            cameraTasks[work->valueA].framesLeft = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            cameraTasks[work->valueA].valueD = view;
            break;
        case 217:
            cameraTargetTracks[view].x = cameraTargetX;
            cameraTargetTracks[view].y = cameraTargetY;
            cameraTargetTracks[view].z = cameraTargetZ;
            break;
        case 221:
            fixedCameraNumber = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            break;
        case 225:
            cameraTargetTracks[view].x = formationCameras[fixedCameraNumber].targetX;
            cameraTargetTracks[view].y = formationCameras[fixedCameraNumber].targetY;
            cameraTargetTracks[view].z = formationCameras[fixedCameraNumber].targetZ;
            break;
        case 226:
            myTaskSlot = StartCameraTask((int)MoveTargetTask);
            theMove = (CameraMoveTask *)&cameraTasks[myTaskSlot];
            theMove->goalX = formationCameras[fixedCameraNumber].targetX;
            theMove->goalY = formationCameras[fixedCameraNumber].targetY;
            theMove->goalZ = formationCameras[fixedCameraNumber].targetZ;
            theMove->framesLeft = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            theMove->startX = cameraTargetTracks[view].x;
            theMove->startY = cameraTargetTracks[view].y;
            theMove->startZ = cameraTargetTracks[view].z;
            theMove->view = view;
            break;
        case 230:
            myTaskSlot = StartCameraTask((int)MoveTargetTask);
            theMove = (CameraMoveTask *)&cameraTasks[myTaskSlot];
            theMove->goalX = ReadCameraTargetWord(work->script, view);
            theMove->goalY = ReadCameraTargetWord(work->script, view);
            theMove->goalZ = ReadCameraTargetWord(work->script, view);
            theMove->framesLeft = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            theMove->startX = cameraTargetTracks[view].x;
            theMove->startY = cameraTargetTracks[view].y;
            theMove->startZ = cameraTargetTracks[view].z;
            theMove->view = view;
            break;
        case 224:
            *battleWorkF = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            *battleWorkD = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            *battleWorkA = *(s16 *)((char *)actorLooks + cameraSubject * 116 + *battleWorkF * 12 + 20) + battleActorStates[cameraSubject].x;
            *battleWorkC = *(s16 *)((char *)actorLooks + cameraSubject * 116 + *battleWorkF * 12 + 24) + battleActorStates[cameraSubject].z;
            if (!*battleWorkF) {
                *battleWorkB = *(s16 *)((char *)actorLooks + cameraSubject * 116 + *battleWorkF * 12 + 22);
            } else {
                *battleWorkB = *(s16 *)((char *)actorLooks + cameraSubject * 116 + *battleWorkF * 12 + 22) + battleActorStates[cameraSubject].y;
            }
            myTaskSlot = StartCameraTask((int)MoveTargetTask);
            theMove = (CameraMoveTask *)&cameraTasks[myTaskSlot];
            theMove->goalX = *battleWorkA;
            theMove->goalY = *battleWorkB;
            theMove->goalZ = *battleWorkC;
            theMove->framesLeft = *battleWorkD;
            theMove->startX = cameraTargetTracks[view].x;
            theMove->startY = cameraTargetTracks[view].y;
            theMove->startZ = cameraTargetTracks[view].z;
            theMove->view = view;
            break;
        case 216:
            targetMovesToFloor = 1;
            *battleWorkH = effectTargetList[work->script[cameraTargetTracks[view].scriptPlace]];
            cameraTargetTracks[view].scriptPlace++;
            *battleWorkF = *(s8 *)((char *)battleActorStates + *battleWorkH * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            StartTargetMoveToActor(*battleWorkH, view, work->script);
            break;
        case 229:
            *battleWorkF = *(s8 *)((char *)battleActorStates + cameraSubject * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            StartTargetMoveToActor(cameraSubject, view, work->script);
            break;
        case 228:
            *battleWorkF = *(s8 *)((char *)battleActorStates + actingActor * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            StartTargetMoveToActor(actingActor, view, work->script);
            break;
        case 227:
            *battleWorkE = work->script[cameraTargetTracks[view].scriptPlace];
            cameraTargetTracks[view].scriptPlace++;
            *battleWorkF = *(s8 *)((char *)battleActorStates + *battleWorkE * 6892 + work->script[cameraTargetTracks[view].scriptPlace] + 43);
            cameraTargetTracks[view].scriptPlace++;
            StartTargetMoveToActor(*battleWorkE, view, work->script);
            break;
        case 255:
            cameraTargetTracks[view].scriptPlace--;
            work->isRunning = 0;
            break;
        default:
            work->isRunning = 0;
        }
    }
}

/* WHAT IT DOES: Starts to move the point a view looks at to a place beside an actor.
 * HOW: Reads an offset of three words and the number of frames from the script, adds the place
 *      of the actor's body part and starts the move. The height is 0 when the script asked for
 *      the floor.
 * Entry: the actor or 15 for all targets, the view and the script. The body part is in the
 *        sixth shared number.
 * Exit: nothing; a camera task is started. */
/* @implements 0x005C5268 ff7 StartTargetMoveToActor */
void StartTargetMoveToActor(s16 actor, s8 view, s8 *script)
{
    int newTask;
    CameraMoveTask *move;

    *battleWorkA = ReadCameraTargetWord(script, view);
    *battleWorkB = ReadCameraTargetWord(script, view);
    *battleWorkC = ReadCameraTargetWord(script, view);
    *battleWorkD = *(u8 *)((char *)script + cameraTargetTracks[view].scriptPlace);
    cameraTargetTracks[view].scriptPlace++;
    FindTargetPlaceAtActor(actor, *battleWorkF);
    newTask = StartCameraTask((int)MoveTargetTask);
    move = (CameraMoveTask *)&cameraTasks[newTask];
    move->goalX = *battleWorkA;
    if (targetMovesToFloor) {
        move->goalY = 0;
    } else {
        move->goalY = *battleWorkB;
    }
    move->goalZ = *battleWorkC;
    move->framesLeft = *battleWorkD;
    move->startX = cameraTargetTracks[view].x;
    move->startY = cameraTargetTracks[view].y;
    move->startZ = cameraTargetTracks[view].z;
    move->view = view;
}

/* WHAT IT DOES: Reads the next word of an eye script.
 * HOW: Puts two bytes together, the low one first, and moves the place in the script on by two.
 * Entry: the script and the view.
 * Exit: the word. */
/* @implements 0x005C53DB ff7 ReadCameraEyeWord */
s16 ReadCameraEyeWord(s8 *script, s8 view)
{
    int highByte;
    int lowByte;

    lowByte = *(u8 *)((char *)script + cameraEyeTracks[view].scriptPlace);
    cameraEyeTracks[view].scriptPlace++;
    highByte = *(u8 *)((char *)script + cameraEyeTracks[view].scriptPlace);
    cameraEyeTracks[view].scriptPlace++;
    return highByte * 256 + lowByte;
}

/* WHAT IT DOES: Reads the next word of a script for the point looked at.
 * HOW: Puts two bytes together, the low one first, and moves the place in the script on by two.
 * Entry: the script and the view.
 * Exit: the word. */
/* @implements 0x005C5464 ff7 ReadCameraTargetWord */
s16 ReadCameraTargetWord(s8 *script, s8 view)
{
    int highByte;
    int lowByte;

    lowByte = *(u8 *)((char *)script + cameraTargetTracks[view].scriptPlace);
    cameraTargetTracks[view].scriptPlace++;
    highByte = *(u8 *)((char *)script + cameraTargetTracks[view].scriptPlace);
    cameraTargetTracks[view].scriptPlace++;
    return highByte * 256 + lowByte;
}

/* WHAT IT DOES: Task that keeps the eye of a view beside a body part of an actor.
 * HOW: Each frame it finds the body part and adds the offset, which is fitted to the size and
 *      the way of the actor.
 * Entry: nothing.
 * Exit: nothing; the eye of the view is set, and the task ends with its last frame. */
/* @implements 0x005C54ED ff7 FollowActorWithEyeTask */
void FollowActorWithEyeTask(void)
{
    s16 partPlace[2];
    s16 partZ;

    if (cameraTasks[currentCameraTask].framesLeft == 1) {
        cameraTasks[currentCameraTask].state = 0xffff;
    }
    *battleWorkD = cameraTasks[currentCameraTask].valueB;
    *battleWorkF = cameraTasks[currentCameraTask].valueC;
    *battleWorkG = cameraTasks[currentCameraTask].valueD;
    GetActorBonePosition(*battleWorkD, *battleWorkF, (PointWork *)partPlace);
    *battleWorkA = cameraTasks[currentCameraTask].valueE;
    *battleWorkB = *(s16 *)((char *)cameraTasks + currentCameraTask * 40 + 16);
    *battleWorkC = cameraTasks[currentCameraTask].valueA;
    FitCameraOffsetToActor(*battleWorkD, cameraTasks[currentCameraTask].valueD, cameraTasks[currentCameraTask].valueF);
    cameraEyeTracks[*battleWorkG].x = partPlace[0] + *battleWorkA;
    cameraEyeTracks[*battleWorkG].y = partPlace[1] + *battleWorkB;
    cameraEyeTracks[*battleWorkG].z = partZ + *battleWorkC;
    cameraTasks[currentCameraTask].framesLeft--;
}

/* WHAT IT DOES: Task that keeps the point a view looks at beside a body part of an actor.
 * HOW: Each frame it finds the body part and adds the offset. The actor's own shift of the
 *      height is worked out too, but it is overwritten before it is used.
 * Entry: nothing.
 * Exit: nothing; the point of the view is set, and the task ends with its last frame. */
/* @implements 0x005C5684 ff7 FollowActorWithTargetTask */
void FollowActorWithTargetTask(void)
{
    s16 partPlace[2];
    s16 partZ;

    if (cameraTasks[currentCameraTask].framesLeft == 1) {
        cameraTasks[currentCameraTask].state = 0xffff;
    }
    *battleWorkD = cameraTasks[currentCameraTask].valueB;
    *battleWorkF = cameraTasks[currentCameraTask].valueC;
    *battleWorkG = cameraTasks[currentCameraTask].valueD;
    GetActorBonePosition(*battleWorkD, *battleWorkF, (PointWork *)partPlace);
    *battleWorkB = AddActorCameraLift(*battleWorkB, *battleWorkD);
    *battleWorkA = cameraTasks[currentCameraTask].valueE;
    *battleWorkB = *(s16 *)((char *)cameraTasks + currentCameraTask * 40 + 16);
    *battleWorkC = cameraTasks[currentCameraTask].valueA;
    cameraTargetTracks[*battleWorkG].x = partPlace[0] + *battleWorkA;
    cameraTargetTracks[*battleWorkG].y = partPlace[1] + *battleWorkB;
    cameraTargetTracks[*battleWorkG].z = partZ + *battleWorkC;
    cameraTasks[currentCameraTask].framesLeft--;
}

/* WHAT IT DOES: Puts the eye of a view beside an actor at once.
 * HOW: Adds the offset in the first three shared numbers to the actor's body part, after
 *      fitting it to the size and the way of the actor. Actor 15 stands for the middle of all
 *      targets, and then the offset is taken as it is.
 * Entry: the actor, the body part, the view, and whether the offset follows the actor's way at
 *        rest.
 * Exit: nothing; the eye of the view is set. */
/* @implements 0x005C580A ff7 PutEyeAtActor */
void PutEyeAtActor(s16 actor, s16 part, s16 view, u8 useRestTurn)
{
    s16 partPlace[2];
    s16 partZ;

    if (actor == 15) {
        GetTargetsCentre(actionTargets, (PointWork *)partPlace);
    } else {
        GetActorBonePosition(actor, part, (PointWork *)partPlace);
        FitCameraOffsetToActor(actor, view, useRestTurn);
    }
    cameraEyeTracks[view].x = partPlace[0] + *battleWorkA;
    cameraEyeTracks[view].y = partPlace[1] + *battleWorkB;
    cameraEyeTracks[view].z = partZ + *battleWorkC;
}

/* WHAT IT DOES: Puts the point a view looks at beside an actor at once.
 * HOW: Adds the offset in the first three shared numbers to the actor's body part, with the
 *      actor's own shift of the height. Actor 15 stands for the middle of all targets.
 * Entry: the actor, the body part and the view.
 * Exit: nothing; the point of the view is set. */
/* @implements 0x005C58AC ff7 PutTargetAtActor */
void PutTargetAtActor(s16 actor, s16 part, s16 view)
{
    s16 partPlace[2];
    s16 partZ;

    if (actor == 15) {
        GetTargetsCentre(actionTargets, (PointWork *)partPlace);
    } else {
        GetActorBonePosition(actor, part, (PointWork *)partPlace);
        *battleWorkB = AddActorCameraLift(*battleWorkB, actor);
    }
    cameraTargetTracks[view].x = partPlace[0] + *battleWorkA;
    cameraTargetTracks[view].y = partPlace[1] + *battleWorkB;
    cameraTargetTracks[view].z = partZ + *battleWorkC;
}

/* WHAT IT DOES: Works out the place beside an actor that an eye is to move to.
 * HOW: Turns the offset in the first three shared numbers into a place, fitted to the size and
 *      the way of the actor. Actor 15 stands for the middle of all targets.
 * Entry: the actor, the body part, the view, and whether the offset follows the actor's way at
 *        rest.
 * Exit: nothing; the place is in the first three shared numbers. */
/* @implements 0x005C5953 ff7 FindEyePlaceAtActor */
void FindEyePlaceAtActor(s16 actor, s16 part, u8 view, u8 useRestTurn)
{
    s16 partPlace[2];
    s16 partZ;

    if (actor == 15) {
        GetTargetsCentre(actionTargets, (PointWork *)partPlace);
    } else {
        GetActorBonePosition(actor, part, (PointWork *)partPlace);
        FitCameraOffsetToActor(actor, view, useRestTurn);
    }
    *battleWorkA = partPlace[0] + *battleWorkA;
    *battleWorkB = partPlace[1] + *battleWorkB;
    *battleWorkC = partZ + *battleWorkC;
}

/* WHAT IT DOES: Works out the place beside an actor that a camera is to look at.
 * HOW: Turns the offset in the first three shared numbers into a place, with the actor's own
 *      shift of the height. Actor 15 stands for the middle of all targets.
 * Entry: the actor and the body part.
 * Exit: nothing; the place is in the first three shared numbers. */
/* @implements 0x005C59E3 ff7 FindTargetPlaceAtActor */
void FindTargetPlaceAtActor(s16 actor, s16 part)
{
    s16 partPlace[2];
    s16 partZ;

    if (actor == 15) {
        GetTargetsCentre(actionTargets, (PointWork *)partPlace);
    } else {
        GetActorBonePosition(actor, part, (PointWork *)partPlace);
        *battleWorkB = AddActorCameraLift(*battleWorkB, actor);
    }
    *battleWorkA = partPlace[0] + *battleWorkA;
    *battleWorkB = partPlace[1] + *battleWorkB;
    *battleWorkC = partZ + *battleWorkC;
}

/* WHAT IT DOES: Adds an actor's own shift to the height a camera looks at.
 * HOW: An actor that plays script 1 gets no shift when the shift is above 0.
 * Entry: the height and the actor.
 * Exit: the changed height. */
/* @implements 0x005C5A78 ff7 AddActorCameraLift */
int AddActorCameraLift(int height, s8 actor)
{
    if (battleActorStates[actor].actionScript == 1 && actorLooks[actor].cameraLift > 0) {
        return height;
    }
    return height + actorLooks[actor].cameraLift;
}

/* WHAT IT DOES: Gives how far two places are apart along one axis.
 * HOW: Squares the difference and takes the square root.
 * Entry: the two places.
 * Exit: the distance, never below 0. */
/* @implements 0x005C5ABD ff7 GetCameraAxisDistance */
s16 GetCameraAxisDistance(s16 placeA, s16 placeB)
{
    int squared;

    squared = (placeA - placeB) * (placeA - placeB);
    return PsxSquareRoot0(squared);
}

/* WHAT IT DOES: Gives a distance the sign of a difference.
 * HOW: Turns the distance round when the difference is below 0.
 * Entry: the difference and the distance.
 * Exit: the distance with its sign. */
/* @implements 0x005C5AEB ff7 GiveCameraStepSign */
int GiveCameraStepSign(int difference, int distance)
{
    return difference < 0 ? -distance : distance;
}

/* WHAT IT DOES: Task that moves the eye of a view from one place to another.
 * HOW: Prepares the move in its first frame and takes a step in every frame.
 * Entry: nothing.
 * Exit: nothing; the eye of the view is moved. */
/* @implements 0x005C5B0C ff7 MoveEyeTask */
void MoveEyeTask(void)
{
    switch (cameraTasks[currentCameraTask].phase) {
    case 0:
        BeginEyeMove(currentCameraTask);
        StepEyeMove(currentCameraTask);
        break;
    case 1:
        StepEyeMove(currentCameraTask);
    }
}

/* WHAT IT DOES: Prepares a move of the eye.
 * HOW: For an eased move it notes the number of frames. For an even one it works out the step
 *      along each axis in sixteenths.
 * Entry: slot of the camera task.
 * Exit: nothing; the task is ready. */
/* @implements 0x005C5B67 ff7 BeginEyeMove */
void BeginEyeMove(s16 taskSlot)
{
    CameraMoveTask *move;

    move = (CameraMoveTask *)&cameraTasks[taskSlot];
    move->phase++;
    if (!cameraEyeTracks[move->view].evenSpeed) {
        move->frame = 0;
        move->frameCount = move->framesLeft;
    } else {
        move->stepX = (GiveCameraStepSign(move->goalX - move->startX, GetCameraAxisDistance(move->goalX, move->startX)) + 1) * 16 / move->framesLeft;
        move->stepY = (GiveCameraStepSign(move->goalY - move->startY, GetCameraAxisDistance(move->goalY, move->startY)) + 1) * 16 / move->framesLeft;
        move->stepZ = (GiveCameraStepSign(move->goalZ - move->startZ, GetCameraAxisDistance(move->goalZ, move->startZ)) + 1) * 16 / move->framesLeft;
    }
}

/* WHAT IT DOES: Takes one step of a move of the eye.
 * HOW: The last frame puts the eye exactly at the goal and ends the task. Before that an eased
 *      move follows a cosine curve, and an even one adds its step in sixteenths.
 * Entry: slot of the camera task.
 * Exit: nothing; the eye of the view is moved. */
/* @implements 0x005C5CA6 ff7 StepEyeMove */
void StepEyeMove(s16 taskSlot)
{
    CameraMoveTask *move;

    move = (CameraMoveTask *)&cameraTasks[taskSlot];
    if (move->framesLeft == 1) {
        move->state = 0xffff;
        cameraEyeTracks[move->view].x = move->goalX;
        cameraEyeTracks[move->view].y = move->goalY;
        cameraEyeTracks[move->view].z = move->goalZ;
    } else {
        if (!cameraEyeTracks[move->view].evenSpeed) {
            cameraEyeTracks[move->view].x = EaseCameraValue(move->startX, move->goalX, move->frameCount, move->frame);
            cameraEyeTracks[move->view].y = EaseCameraValue(move->startY, move->goalY, move->frameCount, move->frame);
            cameraEyeTracks[move->view].z = EaseCameraValue(move->startZ, move->goalZ, move->frameCount, move->frame);
            move->frame++;
        } else {
            *battleWorkA = cameraEyeTracks[move->view].x * 16;
            *battleWorkB = cameraEyeTracks[move->view].y * 16;
            *battleWorkC = cameraEyeTracks[move->view].z * 16;
            cameraEyeTracks[move->view].x = *battleWorkA + move->stepX >> 4;
            cameraEyeTracks[move->view].y = *battleWorkB + move->stepY >> 4;
            cameraEyeTracks[move->view].z = *battleWorkC + move->stepZ >> 4;
        }
        move->framesLeft--;
    }
}

/* WHAT IT DOES: Task that moves the point a view looks at from one place to another.
 * HOW: Prepares the move in its first frame and takes a step in every frame.
 * Entry: nothing.
 * Exit: nothing; the point of the view is moved. */
/* @implements 0x005C5ECE ff7 MoveTargetTask */
void MoveTargetTask(void)
{
    switch (cameraTasks[currentCameraTask].phase) {
    case 0:
        BeginTargetMove(currentCameraTask);
        StepTargetMove(currentCameraTask);
        break;
    case 1:
        StepTargetMove(currentCameraTask);
    }
}

/* WHAT IT DOES: Prepares a move of the point a view looks at.
 * HOW: For an eased move it notes the number of frames. For an even one it works out the step
 *      along each axis in sixteenths.
 * Entry: slot of the camera task.
 * Exit: nothing; the task is ready. */
/* @implements 0x005C5F29 ff7 BeginTargetMove */
void BeginTargetMove(s16 taskSlot)
{
    CameraMoveTask *move;

    move = (CameraMoveTask *)&cameraTasks[taskSlot];
    move->phase++;
    if (!cameraTargetTracks[move->view].evenSpeed) {
        move->frame = 0;
        move->frameCount = move->framesLeft;
    } else {
        move->stepX = (GiveCameraStepSign(move->goalX - move->startX, GetCameraAxisDistance(move->goalX, move->startX)) + 1) * 16 / move->framesLeft;
        move->stepY = (GiveCameraStepSign(move->goalY - move->startY, GetCameraAxisDistance(move->goalY, move->startY)) + 1) * 16 / move->framesLeft;
        move->stepZ = (GiveCameraStepSign(move->goalZ - move->startZ, GetCameraAxisDistance(move->goalZ, move->startZ)) + 1) * 16 / move->framesLeft;
    }
}

/* WHAT IT DOES: Takes one step of a move of the point a view looks at.
 * HOW: The last frame puts the point exactly at the goal and ends the task. Before that an
 *      eased move follows a cosine curve, and an even one adds its step in sixteenths.
 * Entry: slot of the camera task.
 * Exit: nothing; the point of the view is moved. */
/* @implements 0x005C6068 ff7 StepTargetMove */
void StepTargetMove(s16 taskSlot)
{
    CameraMoveTask *move;

    move = (CameraMoveTask *)&cameraTasks[taskSlot];
    if (move->framesLeft == 1) {
        move->state = 0xffff;
        cameraTargetTracks[move->view].x = move->goalX;
        cameraTargetTracks[move->view].y = move->goalY;
        cameraTargetTracks[move->view].z = move->goalZ;
    } else {
        if (!cameraTargetTracks[move->view].evenSpeed) {
            cameraTargetTracks[move->view].x = EaseCameraValue(move->startX, move->goalX, move->frameCount, move->frame);
            cameraTargetTracks[move->view].y = EaseCameraValue(move->startY, move->goalY, move->frameCount, move->frame);
            cameraTargetTracks[move->view].z = EaseCameraValue(move->startZ, move->goalZ, move->frameCount, move->frame);
        } else {
            *battleWorkA = cameraTargetTracks[move->view].x * 16;
            *battleWorkB = cameraTargetTracks[move->view].y * 16;
            *battleWorkC = cameraTargetTracks[move->view].z * 16;
            cameraTargetTracks[move->view].x = *battleWorkA + move->stepX >> 4;
            cameraTargetTracks[move->view].y = *battleWorkB + move->stepY >> 4;
            cameraTargetTracks[move->view].z = *battleWorkC + move->stepZ >> 4;
        }
        move->frame++;
        move->framesLeft--;
    }
}

/* WHAT IT DOES: Fits a camera offset to the size of an actor and to the way it faces.
 * HOW: Multiplies the three shared numbers by the actor's own factors, 256 being 1. An actor
 *      smaller than normal uses half the factor, but not less than 1. When the view asks for it
 *      the offset is then turned by the actor's present way or its way at rest.
 * Entry: the actor, the view, and whether the way at rest counts. The offset is in the first
 *        three shared numbers.
 * Exit: nothing; the offset is changed. */
/* @implements 0x005C6290 ff7 FitCameraOffsetToActor */
void FitCameraOffsetToActor(s16 actor, s8 view, s8 useRestTurn)
{
    int product;
    int sizeFactor;
    int angle;
    int distance;

    sizeFactor = actorLooks[actor].cameraScaleX;
    if (battleActorStates[actor].scale < 0x1000) {
        sizeFactor = actorLooks[actor].cameraScaleX / 2;
        if (sizeFactor < 256) {
            sizeFactor = 256;
        }
    }
    product = *battleWorkA * sizeFactor;
    *battleWorkA = product >> 8;
    sizeFactor = actorLooks[actor].cameraScaleY;
    if (battleActorStates[actor].scale < 0x1000) {
        sizeFactor = actorLooks[actor].cameraScaleY / 2;
        if (sizeFactor < 256) {
            sizeFactor = 256;
        }
    }
    product = *battleWorkB * sizeFactor;
    *battleWorkB = product >> 8;
    sizeFactor = actorLooks[actor].cameraScaleZ;
    if (battleActorStates[actor].scale < 0x1000) {
        sizeFactor = actorLooks[actor].cameraScaleZ / 2;
        if (sizeFactor < 256) {
            sizeFactor = 256;
        }
    }
    product = *battleWorkC * sizeFactor;
    *battleWorkC = product >> 8;
    if (!cameraEyeTracks[view].turnOffsets) {
    } else {
        distance = PsxSquareRoot0(*battleWorkA * *battleWorkA + *battleWorkC * *battleWorkC);
        if (useRestTurn) {
            angle = PsxArcTan(*battleWorkA, *battleWorkC) + actorLooks[actor].restTurn;
        } else {
            angle = PsxArcTan(*battleWorkA, *battleWorkC) + battleActorStates[actor].turnY;
        }
        *battleWorkA = PsxSin(angle) * distance >> 12;
        *battleWorkC = PsxCos(angle) * distance >> 12;
    }
}

/* WHAT IT DOES: Brings the fourth camera view nearer to the fixed camera.
 * HOW: Starts at the present camera. While the glide is on it covers half of what is left along
 *      each axis. When nothing is left to cover the glide is over.
 * Entry: nothing.
 * Exit: nothing; the fourth view is changed. */
/* @implements 0x005C64CC ff7 GlideCameraTowardsFixed */
void GlideCameraTowardsFixed(void)
{
    int targetGapX;
    int eyeGapZ;
    int myTargetGapZ;
    int eyeGapY;
    int gapX;
    int targetStepYUsed;

    glideEyeX = cameraEyeX;
    glideEyeY = cameraEyeY;
    glideEyeZ = cameraEyeZ;
    glideTargetX = cameraTargetX;
    glideTargetY = cameraTargetY;
    glideTargetZ = cameraTargetZ;
    if (cameraGlideOn) {
        gapX = formationCameras[fixedCameraNumber].eyeX - glideEyeX;
        gapX /= 2;
        glideEyeX += gapX;
        eyeGapY = formationCameras[fixedCameraNumber].eyeY - glideEyeY;
        eyeGapY /= 2;
        glideEyeY += eyeGapY;
        eyeGapZ = formationCameras[fixedCameraNumber].eyeZ - glideEyeZ;
        eyeGapZ /= 2;
        glideEyeZ += eyeGapZ;
        targetGapX = formationCameras[fixedCameraNumber].targetX - glideTargetX;
        targetGapX /= 2;
        glideTargetX += targetGapX;
        targetStepYUsed = formationCameras[fixedCameraNumber].targetY - glideTargetY;
        targetStepYUsed /= 2;
        glideTargetY += targetStepYUsed;
        myTargetGapZ = formationCameras[fixedCameraNumber].targetZ - glideTargetZ;
        myTargetGapZ /= 2;
        glideTargetZ += myTargetGapZ;
        if (!gapX && (!eyeGapY && (!eyeGapZ && (!targetGapX && (!targetStepYUsed && !myTargetGapZ))))) {
            cameraGlideOn = 0;
        }
    }
}

/* WHAT IT DOES: Gives a value on its way between two others, slow at both ends.
 * HOW: Runs through half a turn of the cosine.
 * Entry: the first value, the last value, the number of frames and the frame.
 * Exit: the value for that frame. */
/* @implements 0x005C66B8 ff7 EaseCameraValue */
int EaseCameraValue(int from, int to, int frameCount, int frame)
{
    s16 angle;
    int difference;

    angle = frame * 0x800 / frameCount + 0x800;
    difference = to - from;
    from += (PsxCos(angle) + 0x1000) * difference / 0x2000;
    return from;
}

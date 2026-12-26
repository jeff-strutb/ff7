/* How the effects with a creature of their own begin and end: summons, limit breaks and special attacks.
 * The effect itself is a file of code that is loaded to 801B0000. */
#include "battle_effects.h"

#define PARTY 3
#define UNITS 10
#define SUMMONS 4                       /* shownFormation */
#define CREATURE battleModels[SUMMON_PLACE]
#define CREATURE_LOOK actorLooks[SUMMON_PLACE]
#define CREATURE_WAITS 0                /* effectCreatureState */
#define CREATURE_ENDS 255
#define NOBODY 255

extern u8 party_members[];
extern s16 creatureCameraViews[2][6];
extern ModelFile *effectCreatureModel;
extern u8 effectCreatureState;
extern u8 actorFadeFrames;
extern u8 shownFormation;
extern u8 cinematicEffectActive;
extern s16 creatureFacing;
extern u8 cameraGlideOn;
extern u8 actionEffectWaiting;
extern s16 creaturePlaceX;
extern s16 creaturePlaceY;
extern s16 creaturePlaceZ;
extern u8 savedActorDrawFlags[];
extern s16 effect_task_count;
extern u8 specialActionEffect;
extern u8 actorIdleAnimations[];

extern void StartRequestedFades(s16 unit);
extern void DrawBattleActor(s16 unit);
extern void ResetActorMatrices(s16 unit, s32 skeleton, s32 enemy);
extern void PlayBattleSoundCentred(u16 sound);
extern void EffectTexturesLoad(u8 *picture, s16 page, s16 x, s16 y);
extern void RunActorScript(s16 unit, u8 **scripts, s32 **parts, ModelFile *model);

/* The first routine of each summon. They share addresses, so the summon's name stands behind the address. */
extern ModelFile *func_801B0040_bahamut(s16 targets, u8 unit);
extern ModelFile *func_801B0040_titan(s16 targets, u8 unit);
extern ModelFile *func_801B0040_odin_lance(s16 targets, u8 unit);
extern ModelFile *func_801B0040_hades(s16 targets, u8 unit);
extern ModelFile *func_801B0038_chocobo_mog(s16 targets, u8 unit);
extern ModelFile *func_801B0040_odin_sword(s16 targets, u8 unit);
extern ModelFile *func_801B0040_leviathan(s16 targets, u8 unit);
extern ModelFile *func_801B0054_shiva(s16 targets, u8 unit);
extern ModelFile *func_801B0040_ifrit(s16 targets, u8 unit);
extern ModelFile *func_801B0038_ramuh(s16 targets, u8 unit);
extern ModelFile *func_801B0040_phoenix(s16 targets, u8 unit);
extern ModelFile *func_801B0040_kujata(s16 targets, u8 unit);
extern ModelFile *func_801B0040_typhon(s16 targets, u8 unit);
extern ModelFile *func_801B0040_alexander(s16 targets, u8 unit);
extern ModelFile *func_801B0040_neo_bahamut(s16 targets, u8 unit);
extern ModelFile *func_801B0060_bahamut_zero(s16 targets, u8 unit);
extern ModelFile *func_801B0040_fat_chocobo(s16 targets, u8 unit);
extern void func_801B0050_knights(s16 targets, u8 unit);

/* The first routines of the other effects. */
extern ModelFile *StartLoadedEffect(s16 targets, u8 unit);
extern ModelFile *StartSecondLoadedEffect(s16 targets, u8 unit);
extern ModelFile *StartAngelWhisperEffect(s16 targets, u8 unit);
extern ModelFile *StartEnemyReviveEffect(s16 targets, u8 unit);
extern ModelFile *ConfusionStart(s16 targets, u8 unit);
extern ModelFile *ChocobuckleStart(s16 targets, u8 unit);

void RunSummonIntroTask(void);
void EndSpecialActionTask(void);
void FadeOutEffectCreatureTask(void);
void RunEffectCreatureScript(void);
void InitEffectCreature(void);

/*
 * @routine battle 800C64AC StartSummonIntro
 * WHAT IT DOES: Starts the summon that has been loaded.
 * HOW: As an effect task, RunSummonIntroTask.
 * Entry: nothing. Exit: nothing.
 */
void StartSummonIntro(void)
{
    StartEffectTask(RunSummonIntroTask);
}

/*
 * @routine battle 800C64D4 FadeOutOtherEnemies
 * WHAT IT DOES: Fades out the enemies that the attack is not aimed at.
 * HOW: Asks all six to go, and takes that back for those that were hidden already and for all that stand on the place of
 *      one aimed at. What was shown is kept for the end.
 * Entry: nothing. Exit: savedActorDrawFlags.
 */
void FadeOutOtherEnemies(void)
{
    s32 i;
    s32 j;

    for (i = FIRST_ENEMY; i < UNITS; i++) {
        savedActorDrawFlags[i] = battleModels[i].displayFlags;
        battleModels[i].requestFlags |= ASK_FADE_OUT;
    }
    for (i = FIRST_ENEMY; i < UNITS; i++) {
        if (savedActorDrawFlags[i] & SHOW_HIDDEN) {
            battleModels[i].requestFlags &= ~ASK_FADE_OUT;
        }
        if (actionTargets >> i & 1) {
            for (j = FIRST_ENEMY; j < UNITS; j++) {
                if (actorStartPlaces[i].x == actorStartPlaces[j].x && actorStartPlaces[i].z == actorStartPlaces[j].z) {
                    battleModels[j].requestFlags &= ~ASK_FADE_OUT;
                }
            }
        }
    }
}

/*
 * @routine battle 800C6628 FadeInOtherEnemies
 * WHAT IT DOES: Fades in the enemies that the attack was not aimed at.
 * HOW: Those that were hidden before stay so. Another enemy on the place of one aimed at is shown without a fade.
 * Entry: savedActorDrawFlags. Exit: nothing.
 */
void FadeInOtherEnemies(void)
{
    s32 i;
    s32 j;

    for (i = FIRST_ENEMY; i < UNITS; i++) {
        if (!(actionTargets >> i & 1) && !(savedActorDrawFlags[i] & SHOW_HIDDEN)) {
            battleModels[i].requestFlags |= ASK_FADE_IN;
            battleModels[i].displayFlags &= ~SHOW_HIDDEN;
        }
    }
    for (i = FIRST_ENEMY; i < UNITS; i++) {
        if (actionTargets >> i & 1) {
            for (j = FIRST_ENEMY; j < UNITS; j++) {
                if (i != j && actorStartPlaces[i].x == actorStartPlaces[j].x && actorStartPlaces[i].z == actorStartPlaces[j].z) {
                    battleModels[j].requestFlags &= ~ASK_FADE_IN;
                    battleModels[j].displayFlags &= ~SHOW_HIDDEN;
                }
            }
        }
    }
}

/*
 * @routine battle 800C679C RunSummonIntroTask
 * WHAT IT DOES: Effect task: sends the party away and starts the effect of a summon.
 * HOW: 14 pictures for the fade, then the first routine of the loaded file. Where that routine lies differs a little from
 *      file to file. The largest summon brings its own creatures, so nothing is set up for it.
 * Entry: nothing. Exit: effectCreatureModel, the creature's model.
 */
void RunSummonIntroTask(void)
{
    s32 i;

    specialActionEffect = 0;
    switch (effect_tasks[current_effect_task].frame) {
    case 0:
        effect_tasks[current_effect_task].frame++;
        effect_tasks[current_effect_task].x = 14;
        actorFadeFrames = 14;
        PlayBattleSoundCentred(41);
        for (i = 0; i < PARTY; i++) {
            battleModels[i].requestFlags |= ASK_FADE_OUT;
        }
        if (shownFormation == SUMMONS) {
            FadeOutOtherEnemies();
        }
        break;
    case 1:
        if (effect_tasks[current_effect_task].x == 0) {
            cinematicEffectActive = 1;
            battleModels[0].displayFlags |= SHOW_HALTED;
            battleModels[1].displayFlags |= SHOW_HALTED;
            battleModels[2].displayFlags |= SHOW_HALTED;
            effect_tasks[current_effect_task].frame++;
            effect_tasks[current_effect_task].x = 45;
            switch (battleModels[actingActor].actionIndex) {
            case 7:
                effectCreatureModel = func_801B0040_bahamut(actionTargets, actingActor);
                break;
            case 5:
                effectCreatureModel = func_801B0040_odin_sword(actionTargets, actingActor);
                break;
            case 17:
                effectCreatureModel = func_801B0040_odin_lance(actionTargets, actingActor);
                break;
            case 12:
                effectCreatureModel = func_801B0040_hades(actionTargets, actingActor);
                break;
            case 0:
                effectCreatureModel = func_801B0038_chocobo_mog(actionTargets, actingActor);
                break;
            case 4:
                effectCreatureModel = func_801B0040_titan(actionTargets, actingActor);
                break;
            case 6:
                effectCreatureModel = func_801B0040_leviathan(actionTargets, actingActor);
                break;
            case 1:
                effectCreatureModel = func_801B0054_shiva(actionTargets, actingActor);
                break;
            case 2:
                effectCreatureModel = func_801B0040_ifrit(actionTargets, actingActor);
                break;
            case 3:
                effectCreatureModel = func_801B0038_ramuh(actionTargets, actingActor);
                break;
            case 10:
                effectCreatureModel = func_801B0040_phoenix(actionTargets, actingActor);
                break;
            case 8:
                effectCreatureModel = func_801B0040_kujata(actionTargets, actingActor);
                break;
            case 13:
                effectCreatureModel = func_801B0040_typhon(actionTargets, actingActor);
                break;
            case 9:
                effectCreatureModel = func_801B0040_alexander(actionTargets, actingActor);
                break;
            case 11:
                effectCreatureModel = func_801B0040_neo_bahamut(actionTargets, actingActor);
                break;
            case 14:
                effectCreatureModel = func_801B0060_bahamut_zero(actionTargets, actingActor);
                break;
            case 16:
                effectCreatureModel = func_801B0040_fat_chocobo(actionTargets, actingActor);
                break;
            case 15:
                func_801B0050_knights(actionTargets, actingActor);
                effect_tasks[current_effect_task].state = -1;
                return;
            }
            InitEffectCreature();
            CREATURE.displayFlags |= SHOW_NO_SHADOW;
            effect_tasks[current_effect_task].state = -1;
        } else {
            effect_tasks[current_effect_task].x--;
        }
        break;
    }
}

/*
 * @routine battle 800C6CB8 StartSpecialActionEffect
 * WHAT IT DOES: Starts the effect of a limit break, an enemy skill or a special attack.
 * HOW: The first routine of the loaded file is chosen by the kind of action and its number.
 * Entry: nothing. Exit: effectCreatureModel, the creature's model.
 */
void StartSpecialActionEffect(void)
{
    specialActionEffect = 1;
    switch (battleModels[actingActor].actionKind) {
    case 20:
        switch (battleModels[actingActor].actionIndex) {
        case 61:
            effectCreatureModel = StartLoadedEffect(actionTargets, actingActor);
            break;
        case 58:
            effectCreatureModel = StartLoadedEffect(actionTargets, actingActor);
            break;
        case 57:
            effectCreatureModel = StartLoadedEffect(actionTargets, actingActor);
            break;
        }
        break;
    case 13:
        switch (battleModels[actingActor].actionIndex) {
        case 20:
            effectCreatureModel = StartLoadedEffect(actionTargets, actingActor);
            break;
        case 21:
            effectCreatureModel = StartSecondLoadedEffect(actionTargets, actingActor);
            break;
        case 18:
            effectCreatureModel = ChocobuckleStart(actionTargets, actingActor);
            break;
        case 5:
            effectCreatureModel = StartAngelWhisperEffect(actionTargets, actingActor);
            break;
        }
        break;
    case 32:
        switch (battleModels[actingActor].actionIndex) {
        case 50:
            effectCreatureModel = StartLoadedEffect(actionTargets, actingActor);
            break;
        case 144:
            effectCreatureModel = StartEnemyReviveEffect(actionTargets, actingActor);
            break;
        }
        break;
    case 2:
        switch (battleModels[actingActor].actionIndex) {
        case 7:
            effectCreatureModel = StartLoadedEffect(actionTargets, actingActor);
            break;
        case 8:
            effectCreatureModel = StartSecondLoadedEffect(actionTargets, actingActor);
            break;
        case 24:
            effectCreatureModel = StartLoadedEffect(actionTargets, actingActor);
            break;
        case 12:
            effectCreatureModel = ConfusionStart(actionTargets, actingActor);
            break;
        }
        break;
    case 4:
        switch (battleModels[actingActor].actionIndex) {
        case 24:
            effectCreatureModel = StartLoadedEffect(actionTargets, actingActor);
            break;
        case 29:
            effectCreatureModel = ConfusionStart(actionTargets, actingActor);
            break;
        }
        break;
    }
    CREATURE.scriptIdle = 0;
    InitEffectCreature();
    CREATURE.displayFlags |= SHOW_NO_SHADOW;
}

/*
 * @routine battle 800C70AC EndSpecialActionTask
 * WHAT IT DOES: Drawing task: brings the party back after an effect and lets the battle go on.
 * HOW: Waits until no effect task is left, then 14 pictures for the fade.
 * Entry: nothing. Exit: nothing.
 */
void EndSpecialActionTask(void)
{
    s32 i;

    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        if (effect_task_count == 0) {
            for (i = 0; i < PARTY; i++) {
                battleModels[i].requestFlags |= ASK_FADE_IN;
                if (party_members[i] != NOBODY) {
                    battleModels[i].displayFlags &= ~SHOW_HALTED;
                }
            }
            if (shownFormation == SUMMONS) {
                FadeInOtherEnemies();
            }
            drawTasks[currentDrawTask].frame = 1;
            drawTasks[currentDrawTask].framesLeft = 14;
            actorFadeFrames = 14;
        }
        break;
    default:
        if (drawTasks[currentDrawTask].framesLeft == 0) {
            drawTasks[currentDrawTask].state = -1;
            cinematicEffectActive = 0;
            CREATURE.scriptIdle = 1;
        } else {
            drawTasks[currentDrawTask].framesLeft--;
        }
        break;
    }
}

/*
 * @routine battle 800C7220 FadeOutEffectCreatureTask
 * WHAT IT DOES: Drawing task: fades the creature of an effect out.
 * HOW: 14 pictures, in which it still moves and is drawn.
 * Entry: nothing. Exit: nothing.
 */
void FadeOutEffectCreatureTask(void)
{
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        CREATURE.requestFlags |= ASK_FADE_OUT;
        drawTasks[currentDrawTask].frame = 1;
        drawTasks[currentDrawTask].framesLeft = 14;
        actorFadeFrames = 14;
        break;
    default:
        if (drawTasks[currentDrawTask].framesLeft == 0) {
            CREATURE.displayFlags |= SHOW_HALTED;
            CREATURE.displayFlags &= ~SHOW_NO_SHADOW;
            drawTasks[currentDrawTask].state = -1;
            CREATURE.scriptIdle = 1;
            return;
        }
        drawTasks[currentDrawTask].framesLeft--;
        break;
    }
    StartRequestedFades(SUMMON_PLACE);
    RunEffectCreatureScript();
    if (!(CREATURE.displayFlags & SHOW_HALTED)) {
        DrawBattleActor(SUMMON_PLACE);
    }
}

/*
 * @routine battle 800C7340 RunEffectCreatureTask
 * WHAT IT DOES: Effect task: moves and draws the creature of an effect.
 * HOW: The first time it is put on its place. When its script has ended, the task that closes the effect takes over. An
 *      effect that is no summon is not drawn in its first picture.
 * Entry: nothing. Exit: nothing.
 */
void RunEffectCreatureTask(void)
{
    if (effectCreatureState == CREATURE_ENDS) {
        effect_tasks[current_effect_task].state = -1;
        if (specialActionEffect == 0) {
            StartDrawTask(EndSpecialActionTask);
        } else {
            StartDrawTask(FadeOutEffectCreatureTask);
        }
    }
    if (effectCreatureState == CREATURE_WAITS) {
        effectCreatureState = 1;
        cameraGlideOn = 1;
        CREATURE.root.place.vx = creaturePlaceX;
        CREATURE.root.place.vy = creaturePlaceY;
        CREATURE.root.place.vz = creaturePlaceZ;
        CREATURE.root.turn.vy = creatureFacing;
    }
    StartRequestedFades(SUMMON_PLACE);
    RunEffectCreatureScript();
    if (specialActionEffect != 0 && effect_tasks[current_effect_task].frame == 0) {
        effect_tasks[current_effect_task].frame = 1;
    } else if (!(CREATURE.displayFlags & SHOW_HALTED)) {
        DrawBattleActor(SUMMON_PLACE);
    }
}

/*
 * @routine battle 800C74A4 RunEffectCreatureScript
 * WHAT IT DOES: Runs the script of an effect's creature for one picture.
 * HOW: Its scripts stand at the start of the second half of its file.
 * Entry: nothing. Exit: nothing.
 */
void RunEffectCreatureScript(void)
{
    if (!(CREATURE.displayFlags & SHOW_HALTED)) {
        RunActorScript(SUMMON_PLACE, (u8 **)effectCreatureModel->header, effectCreatureModel->parts, effectCreatureModel);
    }
}

/*
 * @routine battle 800C74E4 InitEffectCreature
 * WHAT IT DOES: Sets up the creature of an effect as a unit of its own.
 * HOW: Turns the offsets of its file into addresses, sets up its bones, its size, its place and how the camera looks at it,
 *      and loads its picture. An effect without a creature only gets the flags.
 * Entry: effectCreatureModel. Exit: nothing.
 */
void InitEffectCreature(void)
{
    ModelFile *model = effectCreatureModel;
    s32 address;
    s32 *scripts;
    s32 *picture;
    s32 i;

    if (actionEffectWaiting == 0) {
        address = (s32)model->header;
        address += (s32)model;
        scripts = (s32 *)address;
        model->header = (ModelHeader *)scripts;
        for (i = 0; i < 8; i++) {
            scripts[i] += (s32)model->header;
        }
        ResetActorMatrices(SUMMON_PLACE, (s32)effectCreatureModel + model->skeleton, 0);
        CREATURE.shadowScaleX = 0;
        CREATURE.shadowScaleZ = 0;
        CREATURE.modelFlags = 0;
        CREATURE.scale = 0x1000;
        CREATURE_LOOK.speedState = SPEED_NORMAL;
        CREATURE_LOOK.cameraLift = 0;
        CREATURE_LOOK.cameraScaleX = 448;
        CREATURE_LOOK.cameraScaleY = 512;
        CREATURE_LOOK.cameraScaleZ = 448;
        CREATURE_LOOK.cameraScaleSpare = 0;
        for (i = 0; i < 6; i++) {
            (&CREATURE_LOOK.views[0].eyeX)[i] = creatureCameraViews[0][i];
            (&CREATURE_LOOK.views[1].eyeX)[i] = creatureCameraViews[1][i];
        }
        CREATURE_LOOK.textureScroll = CREATURE.transparency = CREATURE.slotOffset = 0;
        CREATURE.root.place.vx = CREATURE.root.place.vy = CREATURE.root.place.vz = 0;
        CREATURE.root.turn.vx = CREATURE.root.turn.vz = 0;
        CREATURE.root.turn.vy = 0;
        for (i = 0; i < 16; i++) {
            CREATURE.bones[i] = 0;
        }
        picture = (s32 *)model + model->count;
        EffectTexturesLoad((u8 *)effectCreatureModel + *picture, 0, 0, 0);
    }
    CREATURE.displayFlags = SHOW_IN_USE;
    CREATURE.requestFlags = ASK_RESTART;
    actorIdleAnimations[SUMMON_PLACE] = 0;
    CREATURE.actionScript = 0;
}

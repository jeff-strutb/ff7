/* Starting what an action shows: tasks that wait and then start a mark, a sound, the effect or the action's name, and
 * the choice of the effect program and its entry. */
#include "battle_actions.h"

/* Where the program of an effect is loaded. */
#define EFFECT_PROGRAM ((void *)0x801B0000)

/* The commands an action can belong to, battleModels[].actionKind. */
#define KIND_MAGIC 2
#define KIND_SUMMON 3
#define KIND_ITEM 4
#define KIND_COIN 7
#define KIND_THROW 8
#define KIND_ENEMY_SKILL 13
#define KIND_LIMIT 20
#define KIND_ENEMY_ATTACK 32

/* Places in a model's table of movements that a limit attack brings its own movements for. */
#define LIMIT_MOVE_COUNT 8

/* Where a movement lies, counted from the start of the model's table. */
typedef struct {
    s32 offset;                         /* 0x0 */
} Movement;

/* The head of a loaded model. */
typedef struct {
    Movement moves[47];                 /* 0x000 */
    Movement limitMoves[LIMIT_MOVE_COUNT]; /* 0x0BC  a limit attack puts its own here */
    Movement unk0DC[44];                /* 0x0DC */
    Movement limitWeaponMoves[LIMIT_MOVE_COUNT]; /* 0x18C */
} MovementTable;

extern u8 effectLoadRunning;
extern u8 hitTaskSilent;
extern u8 hakou_actor_not_third_target;
extern s8 third_result_target;
extern MovementTable *loadedModels[];
extern s32 kept_body_movements[][LIMIT_MOVE_COUNT];
extern s32 kept_weapon_movements[][LIMIT_MOVE_COUNT];
extern EffectFile effect_program_files[];
extern s16 item_effect_programs[];
extern s16 magic_effect_programs[];
extern s16 enemy_skill_effect_programs[];
extern s16 summon_effect_programs[];
extern s16 enemy_attack_effect_programs[];
extern s16 limit_effect_programs[];
extern s16 thrown_weapon_effect_programs[];
extern void (*item_effect_starts[])(s32 targets, s32 unit);
extern void (*magic_effect_starts[])(s32 targets, s32 unit);
extern void (*enemy_skill_effect_starts[])(s32 targets, s32 unit);
extern void (*enemy_attack_effect_starts[])(s32 targets, s32 unit);
extern s32 (*limit_effect_starts[])(s32 targets, s32 unit);
extern void (*thrown_weapon_effect_starts[])(s32 targets, s32 unit);

extern void DiscRead(s32 sector, s32 size, void *dest, void (*done)(void));
extern void FadeOutBattleMusic(void);
extern void StartSummonIntro(void);
extern void ClearCodeCache(void);
extern void ShowBattleActionName(s32 kind, s32 argument);
extern void StartLoadedProgram(s32 targets, s32 unit);
extern void StartBolt3AllEffect(s32 targets, s32 unit);
extern void DeadSephirothEntry(s32 targets, s32 unit);
extern void StartLoadedEffect(s32 targets, s32 unit);
extern void StartSecondLoadedEffect(s32 targets, s32 unit);
extern void StartCoinThrowEffect(s32 targets, s32 unit);

void FadeMusicAfterDelayTask(void);

/*
 * @routine battle 800D0578 StartHitMarkAfterDelayTask
 * WHAT IT DOES: A task that starts the mark of a blow after a wait.
 * HOW: Counts down, starts it and ends.
 * Entry: nothing; the task holds the unit and the mark. Exit: nothing. The list of draw tasks calls it.
 */
void StartHitMarkAfterDelayTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        StartHitMark(drawTasks[currentDrawTask].target, drawTasks[currentDrawTask].value);
        drawTasks[currentDrawTask].state = -1;
    } else {
        drawTasks[currentDrawTask].framesLeft--;
    }
}

/*
 * @routine battle 800D061C PlaySoundAfterDelayTask
 * WHAT IT DOES: A task that plays a sound at the acting unit after a wait.
 * HOW: Counts down, plays it and ends.
 * Entry: nothing; the task holds the sound. Exit: nothing. The list of draw tasks calls it.
 */
void PlaySoundAfterDelayTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        PlayBattleSoundAtActor(drawTasks[currentDrawTask].value, actingActor, 0);
        drawTasks[currentDrawTask].state = -1;
    } else {
        drawTasks[currentDrawTask].framesLeft--;
    }
}

/*
 * @routine battle 800D06B8 StartActionEffectTask
 * WHAT IT DOES: A task that starts the effect of a unit's action after a wait.
 * HOW: Counts down, then waits until the disc has given the effect's program, starts it and ends.
 * Entry: nothing; the task holds the unit. Exit: nothing. The list of draw tasks calls it.
 */
void StartActionEffectTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        if (!effectLoadRunning) {
            StartActionEffect(drawTasks[currentDrawTask].value);
            drawTasks[currentDrawTask].state = -1;
        }
    } else {
        drawTasks[currentDrawTask].framesLeft--;
    }
}

/*
 * @routine battle 800D0760 ShowActionNameTask
 * WHAT IT DOES: A task that shows the name of the action that is carried out.
 * HOW: Waits, then asks for the name in every picture until its time is over.
 * Entry: nothing. Exit: nothing. The list of effect tasks calls it.
 */
void ShowActionNameTask(void)
{
    if (effect_tasks[current_effect_task].value == 0) {
        if (effect_tasks[current_effect_task].framesLeft == 0) {
            effect_tasks[current_effect_task].state = -1;
        } else {
            ShowBattleActionName(battleModels[actingActor].actionKind, actorLooks[actingActor].actionArgument);
            effect_tasks[current_effect_task].framesLeft--;
        }
    } else {
        effect_tasks[current_effect_task].value--;
    }
}

/*
 * @routine battle 800D088C LoadEffectProgram
 * WHAT IT DOES: Begins to read an effect's program from the disc.
 * HOW: It always goes to 801B0000.
 * Entry: the first sector, the size. Exit: nothing.
 */
void LoadEffectProgram(s32 sector, s32 size)
{
    DiscRead(sector, size, EFFECT_PROGRAM, NULL);
    CheckEffectThread();
}

/*
 * @routine battle 800D08B8 LimitMovementsHang
 * WHAT IT DOES: Hangs the movements that a limit attack brings with it into the model of the one who uses it.
 * HOW: Eight for the body and eight for the weapon. The model's table counts from the model's start, so the distance
 *      from there is stored.
 * Entry: the unit, the table of the attack's movements or nothing. Exit: nothing.
 */
void LimitMovementsHang(u8 unit, s32 *movements)
{
    s32 i;

    if (movements != NULL) {
        for (i = 0; i < LIMIT_MOVE_COUNT; i++) {
            loadedModels[unit]->limitMoves[i].offset = (s32)movements + movements[i + 1] - (s32)loadedModels[unit];
        }
        for (i = 0; i < LIMIT_MOVE_COUNT; i++) {
            loadedModels[unit]->limitWeaponMoves[i].offset = (s32)movements + movements[i + 9] - (s32)loadedModels[unit];
        }
    }
}

/*
 * @routine battle 800D0958 LimitMovementsKeep
 * WHAT IT DOES: Keeps the movements of a model that a limit attack writes over.
 * HOW: Copies the eight of the body and the eight of the weapon.
 * Entry: the unit. Exit: nothing.
 */
void LimitMovementsKeep(u8 unit)
{
    s32 i;

    for (i = 0; i < LIMIT_MOVE_COUNT; i++) {
        kept_body_movements[unit][i] = loadedModels[unit]->limitMoves[i].offset;
        kept_weapon_movements[unit][i] = loadedModels[unit]->limitWeaponMoves[i].offset;
    }
}

/*
 * @routine battle 800D09D0 LimitMovementsRestore
 * WHAT IT DOES: Gives a model back the movements that a limit attack wrote over.
 * HOW: The way back of LimitMovementsKeep.
 * Entry: the unit. Exit: nothing.
 */
void LimitMovementsRestore(u8 unit)
{
    s32 i;

    for (i = 0; i < LIMIT_MOVE_COUNT; i++) {
        loadedModels[unit]->limitMoves[i].offset = kept_body_movements[unit][i];
        loadedModels[unit]->limitWeaponMoves[i].offset = kept_weapon_movements[unit][i];
    }
}

/*
 * @routine battle 800D0A44 EffectNothing
 * WHAT IT DOES: Nothing.
 * HOW: It is empty.
 * Entry: nothing. Exit: nothing. Nothing calls it.
 */
void EffectNothing(void)
{
}

/*
 * @routine battle 800D0A4C StartLastBossScene
 * WHAT IT DOES: Starts the scene of the last fight, with its own program.
 * HOW: Takes the turn marks of the party away and lets a task change the music two pictures later.
 * Entry: nothing. Exit: nothing. Nothing in this segment calls it.
 */
void StartLastBossScene(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        battleModels[i].displayFlags |= SHOW_NO_TURN_MARK;
    }
    DeadSephirothEntry(actionTargets, actingActor);
    WORK_A = StartDrawTask(FadeMusicAfterDelayTask);
    drawTasks[WORK_A].framesLeft = 2;
}

/*
 * @routine battle 800D0AD4 FadeMusicAfterDelayTask
 * WHAT IT DOES: A task that lets the music fade after a wait.
 * HOW: Counts down, asks for it and ends.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void FadeMusicAfterDelayTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        drawTasks[currentDrawTask].state = -1;
        FadeOutBattleMusic();
    } else {
        drawTasks[currentDrawTask].framesLeft--;
    }
}

/*
 * @routine battle 800D0B4C StartItemEffect
 * WHAT IT DOES: Starts the effect of an item, of a thrown weapon or of thrown money.
 * HOW: Items and weapons have a table of entries by their number; money has one entry.
 * Entry: the unit whose action it is. Exit: nothing.
 */
void StartItemEffect(u8 unit)
{
    hitTaskSilent = 0;
    ClearCodeCache();
    switch (battleModels[unit].actionKind) {
    case KIND_ITEM:
        item_effect_starts[battleModels[unit].actionIndex](actionTargets, actingActor);
        break;
    case KIND_COIN:
        StartCoinThrowEffect(actionTargets, actingActor);
        break;
    case KIND_THROW:
        thrown_weapon_effect_starts[battleModels[unit].actionIndex](actionTargets, actingActor);
        break;
    }
}

/*
 * @routine battle 800D0C80 StartActionEffect
 * WHAT IT DOES: Starts the effect of an action.
 * HOW: Each command has a table of entries by the number of the attack. Five spells have another entry when they go
 *      to several targets. Spell 25 stops the scripts of the party. A limit attack gives back a table of movements,
 *      which is hung into the model; those of the numbers 45 to 48, 56 to 77 and 79 bring none.
 * Entry: the unit whose action it is. Exit: nothing; hakou_actor_not_third_target says whether the user of limit 2 is another unit than
 *      the one in third_result_target.
 */
void StartActionEffect(u8 unit)
{
    hitTaskSilent = 0;
    ClearCodeCache();
    switch (battleModels[unit].actionKind) {
    case KIND_MAGIC:
        if (!severalTargets) {
            if (battleModels[unit].actionIndex == 25) {
                battleModels[0].scriptIdle = 1;
                battleModels[1].scriptIdle = 1;
                battleModels[2].scriptIdle = 1;
            }
            magic_effect_starts[battleModels[unit].actionIndex](actionTargets, actingActor);
        } else {
            switch (battleModels[unit].actionIndex) {
            case 41:
                StartLoadedProgram(actionTargets, actingActor);
                break;
            case 44:
                /* Another program than that of 41; both begin at this address. */
                ((s32 (*)(s32, s32))StartLoadedProgram)(actionTargets, actingActor);
                break;
            case 35:
                StartBolt3AllEffect(actionTargets, actingActor);
                break;
            case 32:
                StartLoadedEffect(actionTargets, actingActor);
                break;
            case 29:
                StartSecondLoadedEffect(actionTargets, actingActor);
                break;
            default:
                magic_effect_starts[battleModels[unit].actionIndex](actionTargets, actingActor);
                break;
            }
        }
        break;
    case KIND_ENEMY_SKILL:
        enemy_skill_effect_starts[battleModels[unit].actionIndex](actionTargets, actingActor);
        break;
    case KIND_LIMIT:
        if (battleModels[unit].actionIndex == 2) {
            if (actingActor == third_result_target) {
                hakou_actor_not_third_target = 0;
            } else {
                hakou_actor_not_third_target = 1;
            }
        }
        WORK_A = limit_effect_starts[battleModels[unit].actionIndex](actionTargets, actingActor);
        switch (battleModels[unit].actionIndex) {
        case 45:
        case 46:
        case 47:
        case 48:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
        case 67:
        case 68:
        case 69:
        case 70:
        case 71:
        case 72:
        case 73:
        case 74:
        case 75:
        case 76:
        case 77:
        case 79:
            WORK_A = 0;
            break;
        }
        LimitMovementsHang(unit, (s32 *)WORK_A);
        break;
    case KIND_ENEMY_ATTACK:
        enemy_attack_effect_starts[battleModels[unit].actionIndex](actionTargets, actingActor);
        break;
    case KIND_SUMMON:
        StartSummonIntro();
        break;
    }
}

/*
 * @routine battle 800D1110 PreloadActionEffect
 * WHAT IT DOES: Has the program of an action's effect read from the disc before it is needed.
 * HOW: Each command has a table that turns the number of the attack into the number of the program. Five spells have
 *      another program when they go to several targets.
 * Entry: the unit whose action it is. Exit: nothing.
 */
void PreloadActionEffect(u8 unit)
{
    switch (battleModels[unit].actionKind) {
    case KIND_MAGIC:
        if (!severalTargets) {
            LoadEffectProgram(effect_program_files[magic_effect_programs[battleModels[unit].actionIndex]].sector,
                          effect_program_files[magic_effect_programs[battleModels[unit].actionIndex]].size);
        } else {
            switch (battleModels[unit].actionIndex) {
            case 29:
                LoadEffectProgram(effect_program_files[77].sector, effect_program_files[77].size);
                break;
            case 41:
                LoadEffectProgram(effect_program_files[32].sector, effect_program_files[32].size);
                break;
            case 44:
                LoadEffectProgram(effect_program_files[26].sector, effect_program_files[26].size);
                break;
            case 32:
                LoadEffectProgram(effect_program_files[255].sector, effect_program_files[255].size);
                break;
            case 35:
                LoadEffectProgram(effect_program_files[6].sector, effect_program_files[6].size);
                break;
            default:
                LoadEffectProgram(effect_program_files[magic_effect_programs[battleModels[unit].actionIndex]].sector,
                              effect_program_files[magic_effect_programs[battleModels[unit].actionIndex]].size);
                break;
            }
        }
        break;
    case KIND_COIN:
        LoadEffectProgram(effect_program_files[221].sector, effect_program_files[221].size);
        break;
    case KIND_THROW:
        LoadEffectProgram(effect_program_files[thrown_weapon_effect_programs[battleModels[unit].actionIndex]].sector,
                      effect_program_files[thrown_weapon_effect_programs[battleModels[unit].actionIndex]].size);
        break;
    case KIND_ENEMY_SKILL:
        LoadEffectProgram(effect_program_files[enemy_skill_effect_programs[battleModels[unit].actionIndex]].sector,
                      effect_program_files[enemy_skill_effect_programs[battleModels[unit].actionIndex]].size);
        break;
    case KIND_LIMIT:
        LoadEffectProgram(effect_program_files[limit_effect_programs[battleModels[unit].actionIndex]].sector,
                      effect_program_files[limit_effect_programs[battleModels[unit].actionIndex]].size);
        break;
    case KIND_ITEM:
        LoadEffectProgram(effect_program_files[item_effect_programs[battleModels[unit].actionIndex]].sector,
                      effect_program_files[item_effect_programs[battleModels[unit].actionIndex]].size);
        break;
    case KIND_ENEMY_ATTACK:
        LoadEffectProgram(effect_program_files[enemy_attack_effect_programs[battleModels[unit].actionIndex]].sector,
                      effect_program_files[enemy_attack_effect_programs[battleModels[unit].actionIndex]].size);
        break;
    case KIND_SUMMON:
        LoadEffectProgram(effect_program_files[summon_effect_programs[battleModels[unit].actionIndex]].sector,
                      effect_program_files[summon_effect_programs[battleModels[unit].actionIndex]].size);
        break;
    }
}

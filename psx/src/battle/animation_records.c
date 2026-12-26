/* Playing the list of steps that the battle's rules have written for an action: movements, texts, flashes. */
#include "ff7.h"

/* The show reads the kind and the animation of a step with their sign, so it has the list as a record of its own. */
#define AnimRecord RuleRecord
#define animRecords ruleRecords
#include "battle_rules.h"
#undef AnimRecord
#undef animRecords

typedef struct {
    s8 actor;                           /* 0x0  -1: the list ends */
    s8 kind;                            /* 0x1 */
    u8 action;                          /* 0x2 */
    u8 command;                         /* 0x3 */
    u8 clearedPart;                     /* 0x4 */
    s8 animation;                       /* 0x5  in a change of size the new size */
    s16 argument;                       /* 0x6  in a change of size the frames it takes */
    s16 camera;                         /* 0x8 */
    s16 firstTarget;                    /* 0xA */
} AnimRecord;
extern AnimRecord animRecords[];

#include "battle_picture.h"

/* The kinds of a step. */
#define FLASH 0
#define SCRIPT 1
#define TEXT 2
#define SCRIPT_ALREADY_RUNNING 3
#define SCALE 4
#define STATUSES 5

#define COVERED 9
#define SEVERAL 15
#define TARGETS 78
#define PETRIFYING 0x10
#define SMALL 0x20

/* The bits of TargetLook.flags. */
#define HIT 0x01
#define BARRIER_STOPS 0x02
#define FALLS 0x04
#define STATUS_CHANGES 0x08
#define BARRIER_HALVES 0x10
#define MAGIC_BARRIER_HALVES 0x20

typedef struct {
    u8 actor;                           /* 0x0 */
    u16 flags;                          /* 0x2 */
    s32 statuses;                       /* 0x4 */
} TargetLook;

typedef struct {
    s16 amount;                         /* 0x0 */
    s16 flags;                          /* 0x2 */
    s16 sound;                          /* 0x4 */
    s16 hitEffect;                      /* 0x6 */
    s16 damageRecord;                   /* 0x8 */
    s16 targetResult;                   /* 0xA */
} PendingHit;

extern TargetLook targetLooks[];
extern PendingHit pendingHits[];
extern DamageRecord damageRecords[];
extern u8 effectTargetList[];
extern u8 actionTargetCount;
extern u8 actionEffectWaiting;
extern u8 hitSourceActor;
extern u8 singleTargetActor;
extern u8 attackedActor;
extern u8 cameraSubject;
extern u8 severalTargets;
extern u8 hitsShown;
extern u8 keepAttackerTurned;
extern u16 actionTargets;
extern u16 hitTargetMask;
extern u16 barrier_targets;
extern u16 deathTargets;
extern u16 statusChangeTargets;
extern u16 barrierHalvedTargets;
extern u16 magicBarrierTargets;

extern void FadeToBlackTask(void);
extern void ScaleActorTask(void);
extern void QueueBattleMessage(s16 text, u8 time, u8 color, u8 actor);

extern void BeginActorAction(void);
extern void ClearActionTargets(void);
extern void AddActionTarget(void);
extern void BuildTargetMasks(void);

/*
 * @routine battle 800B6D6C RunAnimRecords
 * WHAT IT DOES: Plays the list of steps of an action one after the other and draws the pictures meanwhile.
 * HOW: The kind of a step says what happens: a flash, a movement with its targets, a text, a change of size, the look
 *      of statuses. A step with a movement ends when the show is idle again. The list ends at the actor -1.
 * Entry: nothing. Exit: nothing; the list can be written anew.
 */
void RunAnimRecords(void)
{
    s32 task;

    while (animRecords[animRecordPlace].actor != -1) {
        switch (animRecords[animRecordPlace].kind) {
        case STATUSES:
            battleModels[animRecords[animRecordPlace].actor].requestFlags |= SHOW_STATUSES;
            actorLooks[animRecords[animRecordPlace].actor].statuses =
                battleSetup.shownActors[animRecords[animRecordPlace].actor].statuses;
            if (actorLooks[animRecords[animRecordPlace].actor].statuses != PETRIFYING &&
                actorLooks[animRecords[animRecordPlace].actor].statuses != SMALL) {
                battleModels[animRecords[animRecordPlace].actor].root.turn.vy =
                    battleModels[animRecords[animRecordPlace].actor].homeFacing;
            }
            DrawBattleShowFrame();
            animRecordPlace++;
            break;
        case FLASH:
            StartDrawTask(FadeToBlackTask);
            DrawBattleShowFrame();
            animRecordPlace++;
            break;
        case TEXT:
            QueueBattleMessage(animRecords[animRecordPlace].argument, animRecords[animRecordPlace].animation,
                          animRecords[animRecordPlace].command, animRecords[animRecordPlace].action);
            DrawBattleShowFrame();
            animRecordPlace++;
            break;
        case SCALE:
            if (battleShowIdle) {
                battleShowIdle = 0;
                battleWorkB = animRecords[animRecordPlace].animation * 256;
                battleWorkC = battleModels[animRecords[animRecordPlace].actor].scale;
                task = StartEffectTask(ScaleActorTask);
                if (battleWorkB < battleWorkC) {
                    effect_tasks[task].frame = (battleWorkC - battleWorkB) / animRecords[animRecordPlace].argument;
                } else {
                    effect_tasks[task].frame = (battleWorkB - battleWorkC) / animRecords[animRecordPlace].argument;
                }
                battleModels[animRecords[animRecordPlace].actor].scriptIdle = 0;
                effect_tasks[task].y = animRecords[animRecordPlace].actor;
                effect_tasks[task].x = animRecords[animRecordPlace].argument;
                animRecords[animRecordPlace].camera = -1;
            }
            DrawBattleShowFrame();
            if (battleShowIdle) {
                animRecordPlace++;
            }
            break;
        case SCRIPT_ALREADY_RUNNING:
            if (battleShowIdle) {
                battleShowIdle = 0;
                StartRecordCamera();
                actingActor = targetResults[animRecords[animRecordPlace].firstTarget].attacker;
                battleModels[actingActor].scriptIdle = 1;
                BeginActorAction();
                actionTargetCount = 0;
                while (targetResults[animRecords[animRecordPlace].firstTarget].target != -1) {
                    AddActionTarget();
                    animRecords[animRecordPlace].firstTarget++;
                }
                actionEffectWaiting = 1;
                BuildTargetMasks();
            }
            DrawBattleShowFrame();
            if (battleShowIdle) {
                animRecordPlace++;
            }
            break;
        case SCRIPT:
            if (battleShowIdle) {
                battleShowIdle = 0;
                StartRecordCamera();
                actingActor = animRecords[animRecordPlace].actor;
                battleModels[actingActor].requestFlags |= RESTART_SCRIPT;
                battleModels[actingActor].scriptIdle = 0;
                BeginActorAction();
                actionTargetCount = 0;
                while (targetResults[animRecords[animRecordPlace].firstTarget].target != -1) {
                    hitSourceActor = targetResults[animRecords[animRecordPlace].firstTarget].attacker;
                    AddActionTarget();
                    if (actionTargetCount == 1) {
                        cameraSubject = attackedActor = singleTargetActor =
                            targetResults[animRecords[animRecordPlace].firstTarget].target;
                        if (targetResults[animRecords[animRecordPlace].firstTarget].reaction == COVERED) {
                            attackedActor = targetResults[animRecords[animRecordPlace].firstTarget].attacker;
                        }
                        severalTargets = 0;
                    } else {
                        attackedActor = cameraSubject = singleTargetActor = SEVERAL;
                        severalTargets = 1;
                    }
                    animRecords[animRecordPlace].firstTarget++;
                }
                BuildTargetMasks();
            }
            actionEffectWaiting = 0;
            DrawBattleShowFrame();
            if (battleShowIdle) {
                animRecordPlace++;
            }
        }
    }
    animRecordPlace = 0;
    DrawBattleShowFrame();
}

/*
 * @routine battle 800B7764 BeginActorAction
 * WHAT IT DOES: Gives the actor at work the animation, the command and the action of the current step.
 * HOW: In a back attack the party, in a preemptive one the enemies turn round as soon as they act.
 * Entry: nothing. Exit: nothing; the list of targets is empty.
 */
void BeginActorAction(void)
{
    if (shownFormation == 2 && actingActor < 4) {
        battleModels[actingActor].root.turn.vy = battleModels[actingActor].homeFacing = HALF_TURN;
    }
    if (shownFormation == 1 && actingActor >= 4) {
        battleModels[actingActor].root.turn.vy = battleModels[actingActor].homeFacing = HALF_TURN;
    }
    battleModels[actingActor].actionScript = animRecords[animRecordPlace].animation;
    battleModels[actingActor].actionIndex = animRecords[animRecordPlace].action;
    battleModels[actingActor].actionKind = animRecords[animRecordPlace].command;
    actorLooks[actingActor].actionArgument = animRecords[animRecordPlace].argument;
    hitsShown = 0;
    keepAttackerTurned = 0;
    ClearActionTargets();
}

/*
 * @routine battle 800B798C ClearActionTargets
 * WHAT IT DOES: Empties the list of targets of the action that is shown.
 * HOW: Clears all 78 places.
 * Entry: nothing. Exit: nothing.
 */
void ClearActionTargets(void)
{
    s32 i;

    for (i = 0; i < TARGETS; i++) {
        effectTargetList[i] = NOBODY;
        targetLooks[i].actor = 0;
        targetLooks[i].flags = 0;
        targetLooks[i].statuses = 0;
    }
}

/*
 * @routine battle 800B79F0 AddActionTarget
 * WHAT IT DOES: Adds a target to the action that is shown, with what happens to it.
 * HOW: Copies the result of the target and the numbers of its hit; they are shown when the hit is seen.
 * Entry: nothing; the current step points at the result. Exit: nothing; there is one target more.
 */
void AddActionTarget(void)
{
    effectTargetList[actionTargetCount] = targetLooks[actionTargetCount].actor = targetResults[animRecords[animRecordPlace].firstTarget].target;
    targetLooks[actionTargetCount].flags = targetResults[animRecords[animRecordPlace].firstTarget].flags;
    targetLooks[actionTargetCount].statuses = targetResults[animRecords[animRecordPlace].firstTarget].statuses;
    battleModels[targetLooks[actionTargetCount].actor].hurtScript = targetResults[animRecords[animRecordPlace].firstTarget].reaction;
    pendingHits[actionTargetCount].amount = damageRecords[targetResults[animRecords[animRecordPlace].firstTarget].damageRecord].amount;
    pendingHits[actionTargetCount].flags = damageRecords[targetResults[animRecords[animRecordPlace].firstTarget].damageRecord].flags;
    pendingHits[actionTargetCount].damageRecord = targetResults[animRecords[animRecordPlace].firstTarget].damageRecord;
    pendingHits[actionTargetCount].targetResult = animRecords[animRecordPlace].firstTarget;
    if (targetResults[animRecords[animRecordPlace].firstTarget].damageRecord == -1) {
        pendingHits[actionTargetCount].sound = -1;
        pendingHits[actionTargetCount].hitEffect = -1;
    } else {
        pendingHits[actionTargetCount].sound = damageRecords[targetResults[animRecords[animRecordPlace].firstTarget].damageRecord].sound;
        pendingHits[actionTargetCount].hitEffect =
            damageRecords[targetResults[animRecords[animRecordPlace].firstTarget].damageRecord].hitEffect;
    }
    actionTargetCount++;
}

/*
 * @routine battle 800B7DB4 BuildTargetMasks
 * WHAT IT DOES: Makes a mask of all targets, and one for each thing that can happen to them.
 * HOW: Goes through the list of targets and their flags.
 * Entry: nothing. Exit: nothing; the seven masks are set.
 */
void BuildTargetMasks(void)
{
    s32 i;

    actionTargets = hitTargetMask = barrier_targets = deathTargets = statusChangeTargets = barrierHalvedTargets = magicBarrierTargets = 0;
    for (i = 0; i < actionTargetCount; i++) {
        actionTargets = 1 << targetLooks[i].actor | actionTargets;
        if (targetLooks[i].flags & HIT) {
            hitTargetMask = 1 << targetLooks[i].actor | hitTargetMask;
        }
        if (targetLooks[i].flags & BARRIER_STOPS) {
            barrier_targets = 1 << targetLooks[i].actor | barrier_targets;
        }
        if (targetLooks[i].flags & FALLS) {
            deathTargets = 1 << targetLooks[i].actor | deathTargets;
        }
        if (targetLooks[i].flags & STATUS_CHANGES) {
            statusChangeTargets = 1 << targetLooks[i].actor | statusChangeTargets;
        }
        if (targetLooks[i].flags & BARRIER_HALVES) {
            barrierHalvedTargets = 1 << targetLooks[i].actor | barrierHalvedTargets;
        }
        if (targetLooks[i].flags & MAGIC_BARRIER_HALVES) {
            magicBarrierTargets = 1 << targetLooks[i].actor | magicBarrierTargets;
        }
    }
}

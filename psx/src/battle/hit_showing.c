/* Showing that a unit is hit: the flash, the number, the mark, the sound, and how the unit takes it or vanishes. */
#include "battle_actions.h"

/* The hurt script of a unit that has nothing to show and only vanishes. */
#define SCRIPT_ONLY_VANISH 51
/* How far an enemy that vanishes in the first way goes into the ground. */
#define SINK_STEP 248

/* Bytes of the script that moves a unit's picture. */
#define PICTURE_MOVE 253
#define PICTURE_REPEAT 254
#define PICTURE_END 255

extern u8 oneHitOfSeveral;
extern s16 deathTargets;
extern u8 keepAttackerTurned;
extern u8 hitsShown;
extern u8 animRecordPlace;
extern u8 fallen_actor;
extern s16 magicBarrierTargets;
extern s16 barrierHalvedTargets;

extern void ShowDamageOnGauges(s16 unused, s16 record);
extern void HitNumberTask(void);
extern void VanishTurningTask(void);
extern void VanishFadeTask(void);
extern void VanishScatterTask(void);
extern void VanishFlattenTask(void);
extern void VanishBossTask(void);
extern void VanishThinTask(void);
extern void VanishRiseTask(void);
extern void StartBarrierFlash(s32 unit);
extern void StartMagicBarrierFlash(s32 unit);

/*
 * @routine battle 800CDE78 StartHitMarkTask
 * WHAT IT DOES: A task that puts the mark of a blow on the unit that is hit.
 * HOW: When the attacker stands to the left of it on the screen, the mark is mirrored.
 * Entry: nothing; the task holds the unit and the mark. Exit: nothing. The list of draw tasks calls it.
 */
void StartHitMarkTask(void)
{
    if (actorScreenPlaces[actingActor].screenX < actorScreenPlaces[drawTasks[currentDrawTask].target].screenX) {
        drawTasks[currentDrawTask].hitMark |= 0x100;
    }
    StartHitMark(drawTasks[currentDrawTask].target, drawTasks[currentDrawTask].hitMark);
    drawTasks[currentDrawTask].state = -1;
}

/*
 * @routine battle 800CDF6C StartPlainHit
 * WHAT IT DOES: Shows a plain hit on the one target of an action.
 * HOW: Plays its sound, sends the message of the hit and starts the mark.
 * Entry: the mask of the targets for the message, the unit the sound comes from. Exit: nothing. Nothing calls it.
 */
void StartPlainHit(s32 targets, s16 unit)
{
    PlayBattleSoundAtActor(20, unit, 0);
    StartHitMessages(targets, 1, 1);
    StartHitMark(singleTargetActor, 44);
}

/*
 * @routine battle 800CDFC4 FlashScreenTask
 * WHAT IT DOES: A task that lets the screen flash white after a wait.
 * HOW: Counts down, lays a bright cover over one picture and ends.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void FlashScreenTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        battle_packet_pointer = AddScreenColour(250, 250, 250);
        drawTasks[currentDrawTask].state = -1;
    } else {
        drawTasks[currentDrawTask].framesLeft--;
    }
}

/*
 * @routine battle 800CE058 ResetActorOwnScale
 * WHAT IT DOES: Gives a unit a scale of its own in each direction, beginning at 1.
 * HOW: Sets the three values and the flag that lets them count.
 * Entry: the unit. Exit: nothing.
 */
void ResetActorOwnScale(s16 unit)
{
    actorLooks[unit].scaleX = actorLooks[unit].scaleY = actorLooks[unit].scaleZ = 0x1000;
    actorLooks[unit].flags |= LOOK_OWN_SCALE;
}

/*
 * @routine battle 800CE0C8 StartActorVanish
 * WHAT IT DOES: Lets a unit vanish in a given way.
 * HOW: Each way is a task of its own. They change the unit's scale, colour or height.
 * Entry: the unit, the way, a value for the task. Exit: nothing.
 */
void StartActorVanish(s16 unit, u8 way, u8 value)
{
    s32 task;

    ResetActorOwnScale(unit);
    switch (way) {
    case 0:
        task = StartEffectTask(VanishFadeTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 8:
        task = StartEffectTask(VanishRiseTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 1:
    case 10:
        task = StartActorTask(VanishScatterTask);
        actorTasks[task].stepY = value;
        actorTasks[task].actor = unit;
        actorTasks[task].otherActor = SINK_STEP;
        break;
    case 2:
        task = StartEffectTask(VanishFlattenTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 3:
        task = StartEffectTask(VanishTurningTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 17:
    case 18:
        task = StartEffectTask(VanishBossTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 7:
        task = StartEffectTask(VanishThinTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    }
}

/*
 * @routine battle 800CE21C StartActorDeathVanish
 * WHAT IT DOES: Lets a unit that has died vanish in its own way.
 * HOW: As StartActorVanish, but the way is the one kept for the unit.
 * Entry: the unit, a value for the task. Exit: nothing.
 */
void StartActorDeathVanish(s16 unit, u8 value)
{
    s32 task;

    ResetActorOwnScale(unit);
    switch (shown_actors[unit].deathEffect) {
    case 0:
        task = StartEffectTask(VanishFadeTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 8:
        task = StartEffectTask(VanishRiseTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 1:
    case 10:
        task = StartActorTask(VanishScatterTask);
        actorTasks[task].stepY = value;
        actorTasks[task].actor = unit;
        actorTasks[task].otherActor = SINK_STEP;
        break;
    case 2:
        task = StartEffectTask(VanishFlattenTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 3:
        task = StartEffectTask(VanishTurningTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 17:
    case 18:
        task = StartEffectTask(VanishBossTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    case 7:
        task = StartEffectTask(VanishThinTask);
        effect_tasks[task].target = unit;
        effect_tasks[task].value = value;
        break;
    }
}

/*
 * @routine battle 800CE384 ScrollActorTextureTask
 * WHAT IT DOES: A task that moves the picture on a unit's model, for faces that change and lights that blink.
 * HOW: Follows a small script: 253 takes how far, in two bytes, and how long; 254 starts again; 255 or anything else
 *      ends the reading. The task ends when the unit has been given another script.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void ScrollActorTextureTask(void)
{
    u8 reading;
    u8 *script;
    u8 low;
    u8 high;

    if (actorLooks[drawTasks[currentDrawTask].value].textureScrollRun != drawTasks[currentDrawTask].frame) {
        drawTasks[currentDrawTask].state = -1;
    } else if (drawTasks[currentDrawTask].framesLeft != 0) {
        drawTasks[currentDrawTask].framesLeft--;
    } else {
        reading = 1;
        while (reading) {
            script = (u8 *)drawTasks[currentDrawTask].subject;
            switch (script[drawTasks[currentDrawTask].scriptPlace++]) {
            case PICTURE_MOVE:
                low = script[drawTasks[currentDrawTask].scriptPlace++];
                high = script[drawTasks[currentDrawTask].scriptPlace++];
                drawTasks[currentDrawTask].framesLeft = script[drawTasks[currentDrawTask].scriptPlace++];
                actorLooks[drawTasks[currentDrawTask].value].textureScroll = low | high << 8;
                reading = 0;
                break;
            case PICTURE_REPEAT:
                drawTasks[currentDrawTask].scriptPlace = 0;
                break;
            case PICTURE_END:
                drawTasks[currentDrawTask].state = -1;
                reading = 0;
                break;
            default:
                reading = 0;
                break;
            }
        }
    }
}

/*
 * @routine battle 800CE638 UpdateGaugesTask
 * WHAT IT DOES: A task that lets the menu show the HP and MP a hit leaves, a little after the hit.
 * HOW: Waits three pictures, hands on the damage record and ends.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void UpdateGaugesTask(void)
{
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        drawTasks[currentDrawTask].framesLeft = 3;
        drawTasks[currentDrawTask].frame++;
    case 1:
        if (drawTasks[currentDrawTask].framesLeft == 0) {
            drawTasks[currentDrawTask].state = -1;
            ShowDamageOnGauges(drawTasks[currentDrawTask].eventNumber, drawTasks[currentDrawTask].target);
        }
        drawTasks[currentDrawTask].framesLeft--;
        break;
    }
}

/*
 * @routine battle 800CE75C StartTargetGuardEffect
 * WHAT IT DOES: Shows that a barrier or a guard takes a part of a hit.
 * HOW: Two masks say which targets have one; each has its own effect.
 * Entry: nothing; the current effect task holds the target. Exit: nothing.
 */
void StartTargetGuardEffect(void)
{
    if (magicBarrierTargets & 1 << effect_tasks[current_effect_task].target) {
        StartMagicBarrierFlash(effect_tasks[current_effect_task].target);
    } else if (barrierHalvedTargets & 1 << effect_tasks[current_effect_task].target) {
        StartBarrierFlash(effect_tasks[current_effect_task].target);
    }
}

/*
 * @routine battle 800CE7E0 ShowHitNumberTask
 * WHAT IT DOES: A task that shows the number of a hit after a wait, and nothing else of it.
 * HOW: Starts the task that draws the number and the one that brings the menu up to date. A damage record of -1
 *      means there is nothing to show.
 * Entry: nothing. Exit: nothing. The list of effect tasks calls it.
 */
void ShowHitNumberTask(void)
{
    s32 task;

    if (effect_tasks[current_effect_task].framesLeft == 0) {
        if (effect_tasks[current_effect_task].value != -1) {
            StartTargetGuardEffect();
            task = StartDrawTask(HitNumberTask);
            drawTasks[task].hitMark = effect_tasks[current_effect_task].hitFlags;
            drawTasks[task].amount = effect_tasks[current_effect_task].amount;
            drawTasks[task].subject = effect_tasks[current_effect_task].target;
            task = StartDrawTask(UpdateGaugesTask);
            drawTasks[task].eventNumber = effect_tasks[current_effect_task].eventNumber;
            drawTasks[task].target = effect_tasks[current_effect_task].value;
        }
        effect_tasks[current_effect_task].state = -1;
    } else {
        effect_tasks[current_effect_task].framesLeft--;
    }
}

/*
 * @routine battle 800CE970 ShowHitTask
 * WHAT IT DOES: A task that shows a hit after a wait: a flash if it was critical, the number, and how the target
 *               takes it.
 * HOW: As ShowHitNumberTask; the task that is asked to be silent shows no number.
 * Entry: nothing. Exit: nothing. The list of effect tasks calls it.
 */
void ShowHitTask(void)
{
    s32 task;

    if (effect_tasks[current_effect_task].framesLeft == 0) {
        if (effect_tasks[current_effect_task].hitFlags & 2) {
            battle_packet_pointer = AddScreenColour(250, 250, 250);
        }
        if (effect_tasks[current_effect_task].value != -1 && effect_tasks[current_effect_task].silent != 1) {
            StartTargetGuardEffect();
            task = StartDrawTask(HitNumberTask);
            drawTasks[task].hitMark = effect_tasks[current_effect_task].hitFlags;
            drawTasks[task].amount = effect_tasks[current_effect_task].amount;
            drawTasks[task].subject = effect_tasks[current_effect_task].target;
            task = StartDrawTask(UpdateGaugesTask);
            drawTasks[task].eventNumber = effect_tasks[current_effect_task].eventNumber;
            drawTasks[task].target = effect_tasks[current_effect_task].value;
        }
        StartHitReaction();
    } else {
        effect_tasks[current_effect_task].framesLeft--;
    }
}

/*
 * @routine battle 800CEB48 StartHitReaction
 * WHAT IT DOES: Lets a unit take a hit: the sound, the mark of the blow, and its hurt movement or its death.
 * HOW: A miss by an enemy has a sound of its own. A unit whose hurt script is 51 does not move: an enemy vanishes if
 *      this hit kills it. Others start their hurt script, but in stage 78 the unit in the first enemy's place may play
 *      another. A single attacker who had turned is turned back. A unit that hits itself shows the hit only when it
 *      dies of it.
 * Entry: nothing; the current effect task holds the hit. Exit: nothing; the task ends.
 */
void StartHitReaction(void)
{
    if (effect_tasks[current_effect_task].sound != -1) {
        if (effect_tasks[current_effect_task].amount == -1 && effect_tasks[current_effect_task].attacker >= FIRST_ENEMY) {
            PlayBattleSoundAtActor(5, effect_tasks[current_effect_task].target, 0);
        } else {
            PlayBattleSoundAtActor(effect_tasks[current_effect_task].sound, effect_tasks[current_effect_task].target, 0);
        }
    }
    if ((effect_tasks[current_effect_task].hitMark & 0xFF) != 255) {
        WORK_A = StartDrawTask(StartHitMarkTask);
        drawTasks[WORK_A].target = effect_tasks[current_effect_task].target;
        drawTasks[WORK_A].hitMark = effect_tasks[current_effect_task].hitMark;
    }
    if (effect_tasks[current_effect_task].attacker != effect_tasks[current_effect_task].target) {
        if (battleModels[effect_tasks[current_effect_task].target].hurtScript == SCRIPT_ONLY_VANISH) {
            if (effect_tasks[current_effect_task].target >= FIRST_ENEMY) {
                if (!oneHitOfSeveral) {
                    if (deathTargets & 1 << effect_tasks[current_effect_task].target) {
                        StartActorDeathVanish(effect_tasks[current_effect_task].target, 1);
                    }
                } else {
                    if (actorLooks[effect_tasks[current_effect_task].target].flags & LOOK_LAST_HIT) {
                        StartActorDeathVanish(effect_tasks[current_effect_task].target, 1);
                    }
                }
            } else {
                battleModels[effect_tasks[current_effect_task].target].scriptIdle = 1;
            }
        } else {
            battleModels[effect_tasks[current_effect_task].target].scriptIdle = 0;
            if (battleSetup.stage == 78) {
                if (hitsShown == 15 && battleModels[actingActor].actionIndex == 6
                    && battleModels[actingActor].actionKind == 20) {
                    battleModels[effect_tasks[current_effect_task].target].actionScript = 1;
                    shown_actors[FIRST_ENEMY].idleAnimation = 5;
                } else if (singleTargetActor == FIRST_ENEMY) {
                    battleModels[effect_tasks[current_effect_task].target].actionScript = 1;
                    shown_actors[FIRST_ENEMY].idleAnimation = 5;
                } else {
                    battleModels[effect_tasks[current_effect_task].target].actionScript =
                        battleModels[effect_tasks[current_effect_task].target].hurtScript;
                }
            } else {
                battleModels[effect_tasks[current_effect_task].target].actionScript =
                    battleModels[effect_tasks[current_effect_task].target].hurtScript;
            }
            actorLooks[effect_tasks[current_effect_task].target].flags |= LOOK_VANISHES;
            battleModels[effect_tasks[current_effect_task].target].requestFlags |= ASK_RESTART;
            fallen_actor = effect_tasks[current_effect_task].target;
            if (battleModels[actingActor].actionIndex != 21 || battleModels[actingActor].actionKind != 13) {
                if (!(battleModels[singleTargetActor].modelFlags & MODEL_KEEPS_FACING) && !severalTargets) {
                    if (!(actorLooks[singleTargetActor].statuses & STATUS_STONE)) {
                        if (!(actorLooks[singleTargetActor].statuses & STATUS_STOP) && !keepAttackerTurned) {
                            battleModels[singleTargetActor].root.turn.vy = actorLooks[singleTargetActor].restTurn;
                        }
                    }
                }
            }
        }
    } else {
        if (deathTargets & 1 << effect_tasks[current_effect_task].attacker) {
            if (effect_tasks[current_effect_task].attacker >= FIRST_ENEMY) {
                battleModels[effect_tasks[current_effect_task].target].actionScript =
                    battleModels[effect_tasks[current_effect_task].target].hurtScript;
                battleModels[effect_tasks[current_effect_task].target].requestFlags |= ASK_RESTART;
                actorLooks[effect_tasks[current_effect_task].target].flags |= LOOK_VANISHES;
                fallen_actor = effect_tasks[current_effect_task].target;
            }
        } else if ((s8)animRecords[animRecordPlace].kind == 3) {
            battleModels[effect_tasks[current_effect_task].target].scriptIdle = 1;
        }
    }
    effect_tasks[current_effect_task].state = -1;
}

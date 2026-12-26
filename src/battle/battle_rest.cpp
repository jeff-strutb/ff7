#include "game.h"

/* WHAT IT DOES: Clears the movement that the last animation gave an actor.
 * HOW: Sets the place of the first body part and the drawing flags of the actor to 0. The first
 *      two parameters are not read.
 * Entry: two unused values, the actor.
 * Exit: nothing; the actor is changed. */
/* @implements 0x0041FA01 ff7 ResetActorRootMotion */
void ResetActorRootMotion(int unusedA, int unusedB, s16 actor)
{
    battleActorStates[actor].firstPartZ = 0;
    battleActorStates[actor].firstPartY = 0;
    battleActorStates[actor].firstPartX = 0;
    battleActorStates[actor].renderFlags = 0;
}

/* WHAT IT DOES: Looks for the textures of one part of a model, so that a colour of their
 *      palettes can be changed.
 * HOW: It is called for each part of the skeleton. It goes through the drawing groups of the
 *      part, 100 bytes each, and notes the texture and the group until two are found.
 * Entry: a value that is not read, the polygon set of the part.
 * Exit: nothing; the found textures, their groups and their number are set. */
/* @implements 0x0041FA8C ff7 CollectPaletteTextures */
void CollectPaletteTextures(int context, TexturedPolygonSet *polygonSet)
{
    int i;
    TexturedPolygonGroup *group;

    if (paletteTextureCount < 2) {
        group = polygonSet->groups;
        for (i = 0; i < polygonSet->groupCount; i++) {
            if (group->texture && (foundTextures[paletteTextureCount] = group->texture, foundTextureOwners[paletteTextureCount] = (int)group, (++paletteTextureCount) >= 2)) {
                return;
            }
            *(int *)&group += 100;
        }
    }
}

/* WHAT IT DOES: Moves the running animation of an actor on by one frame.
 * HOW: Animations 44 to 51 of a party member come from the second list of the model, which
 *      belongs to the weapon or limit break; all others come from the first list. The frame to
 *      show is taken over before the counter is raised. At the end the counter stays on the
 *      last frame and the animation is marked as done. The counter stands still for a halted
 *      actor. A summoner whose effect is still being loaded is held on its last frame. An
 *      animation that is missing counts as done, and an error is written to the log for the
 *      first list. The last two parameters are not read.
 * Entry: the actor, two unused values.
 * Exit: nothing; the animation of the actor is changed. */
/* @implements 0x00424ABB ff7 AdvanceActorAnimation */
void AdvanceActorAnimation(s16 actor, int unusedA, int unusedB)
{
    int mayAdvance;
    int secondIndex;
    int motion;
    int animationNumberKept;
    int modelData;
    int theText[50];

    modelData = battleActorStates[actor].model;
    if (modelData) {
        battleActorStates[actor].partCount = *(s16 *)((char *)*(int *)((char *)modelData + 4) + 16);
        battleActorStates[actor].animationIndex = -1;
        animationNumberKept = battleActorStates[actor].requestedAnimation;
        if (animationNumberKept >= 0) {
            if (IsWeaponSetAnimation(actor, animationNumberKept)) {
                if (*(int *)((char *)modelData + 20)) {
                    battleActorStates[actor].weaponAnimationSet = 1;
                    secondIndex = animationNumberKept - 44;
                    motion = *(int *)((char *)*(int *)((char *)modelData + 20) + secondIndex * 4);
                    if (motion) {
                        battleActorStates[actor].animationIndex = secondIndex;
                        battleActorStates[actor].animationFrame = battleActorStates[actor].nextFrame;
                        battleActorStates[actor].nextFrame++;
                        if (battleActorStates[actor].nextFrame >= *(int *)((char *)motion + 4)) {
                            battleActorStates[actor].nextFrame = *(int *)((char *)motion + 4) - 1;
                            battleActorStates[actor].animationEnded = 1;
                        } else {
                            battleActorStates[actor].animationEnded = 0;
                        }
                    } else {
                        battleActorStates[actor].animationEnded = 1;
                    }
                } else {
                    battleActorStates[actor].animationEnded = 1;
                }
            } else {
                battleActorStates[actor].weaponAnimationSet = 0;
                if (animationNumberKept < *(int *)((char *)modelData + 8)) {
                    battleActorStates[actor].animationIndex = animationNumberKept;
                    motion = *(int *)((char *)*(int *)((char *)modelData + 12) + animationNumberKept * 4);
                    if (motion) {
                        battleActorStates[actor].animationFrame = battleActorStates[actor].nextFrame;
                        if (!animationStandsStill) {
                            mayAdvance = 1;
                            if (summonLoadHold && (effectStartWaits && actor == effectLoadActor)) {
                                if (effectLoadRunning) {
                                    battleActorStates[actor].nextFrame = *(int *)((char *)motion + 4) - 1;
                                    battleActorStates[actor].animationFrame = battleActorStates[actor].nextFrame;
                                    mayAdvance = 0;
                                } else {
                                    effectStartWaits = 0;
                                    summonLoadHold = 0;
                                }
                            }
                            if (mayAdvance) {
                                battleActorStates[actor].nextFrame++;
                            }
                        }
                        if (battleActorStates[actor].nextFrame >= *(int *)((char *)motion + 4)) {
                            battleActorStates[actor].nextFrame = *(int *)((char *)motion + 4) - 1;
                            battleActorStates[actor].animationEnded = 1;
                        } else {
                            battleActorStates[actor].animationEnded = 0;
                        }
                    } else {
                        battleActorStates[actor].animationEnded = 1;
                        sprintf((int)theText, (int)"ANM ERROR: ANIMATION == 0: TOTAL ANIMATIONS %d CURRENT ANIMATION %d \n", *(int *)((char *)modelData + 8), animationNumberKept);
                        LogText((char *)theText);
                    }
                } else {
                    battleActorStates[actor].animationEnded = 1;
                    sprintf((int)theText, (int)"ANM ERROR: TOTAL ANIMATIONS %d CURRENT ANIMATION %d \n", *(int *)((char *)modelData + 8), animationNumberKept);
                    LogText((char *)theText);
                }
            }
        }
    }
}

/* WHAT IT DOES: Puts an actor at once in front of its target, facing it.
 * HOW: Takes the direction opposite to the one the target faces. The distance is the given one
 *      scaled by the size of the actor, plus the scaled radius of the target.
 * Entry: the actor, the target, the distance, the height.
 * Exit: nothing; place and direction of the actor are set. */
/* @implements 0x00424F61 ff7 PlaceActorBeforeTarget */
void PlaceActorBeforeTarget(s8 actor, s8 target, s16 distance, s16 height)
{
    *battleWorkA = 0x1000 - (battleActorStates[target].homeFacing + 0x800);
    *battleWorkB = (distance * battleActorStates[actor].scale >> 12) + (battleActorStates[target].bodyRadius * battleActorStates[target].scale >> 12);
    battleActorStates[actor].x = battleActorStates[target].x - (PsxSin(*battleWorkA) * *battleWorkB >> 12);
    battleActorStates[actor].z = battleActorStates[target].z + (PsxCos(*battleWorkA) * *battleWorkB >> 12);
    battleActorStates[actor].y = height;
    battleActorStates[actor].turnY = *battleWorkA;
}

/* WHAT IT DOES: Starts the task that moves an actor to its target.
 * HOW: With one target the goal lies in front of it, at the given distance plus its radius.
 *      With several targets the averages of their direction, radius and size are used around
 *      the given point. The way is divided by the number of frames, which gives the steps. An
 *      actor that aims at itself stays where it is. The four shared work numbers are handed on
 *      for the height of the movement, whose meaning depends on the task.
 * Entry: the actor, an unused value, the distance, the task routine, the number of frames, the
 *        point to move to.
 * Exit: nothing; an actor task is started. */
/* @implements 0x0042510A ff7 StartActorMoveToTarget */
void StartActorMoveToTarget(s16 actorArg, int script, s16 distance, int routine, s16 frames, MoveTargetPoint *goal)
{
    s8 theSlot;
    int turnSum;
    int index;
    s16 goalZ;
    s16 goalX;
    s16 range;
    s16 direction;

    if (!severalTargets) {
        direction = 0x1000 - (actorLooks[attackedActor].restTurn + 0x800);
        range = (distance * battleActorStates[actorArg].scale >> 12) + (battleActorStates[attackedActor].bodyRadius * battleActorStates[attackedActor].scale >> 12);
    } else {
        turnSum = 0;
        theSlot = turnSum;
        goalZ = theSlot;
        goalX = goalZ;
        for (index = 0; index < 10; index++) {
            if (actionTargets & 1 << index) {
                turnSum += battleActorStates[index].homeFacing;
                goalX += battleActorStates[index].bodyRadius;
                goalZ += battleActorStates[index].scale;
                theSlot++;
            }
        }
        turnSum /= theSlot;
        goalX = goalX / theSlot;
        goalZ = goalZ / theSlot;
        direction = 0x1000 - (turnSum + 0x800);
        range = (distance * battleActorStates[actorArg].scale >> 12) + (goalX * goalZ >> 12);
    }
    goalX = goal->goalX - (PsxSin(direction) * range >> 12);
    goalZ = goal->goalZ + (PsxCos(direction) * range >> 12);
    theSlot = StartActorTask(routine);
    actorTasks[theSlot].actor = actorArg;
    actorTasks[theSlot].otherActor = attackedActor;
    if (attackedActor == actorArg) {
        actorTasks[theSlot].stepX = 0;
        actorTasks[theSlot].stepZ = 0;
    } else {
        actorTasks[theSlot].stepX = (goalX - battleActorStates[actorArg].x) / frames;
        actorTasks[theSlot].stepZ = (goalZ - battleActorStates[actorArg].z) / frames;
    }
    actorTasks[theSlot].framesLeft = frames;
    actorTasks[theSlot].landingHeight = *battleWorkA;
    actorTasks[theSlot].riseHeight = *battleWorkB;
    actorTasks[theSlot].verticalFrames = *battleWorkC;
    actorTasks[theSlot].travelFrames = *battleWorkD;
    actorTasks[theSlot].delay = actorMoveDelay;
}

/* WHAT IT DOES: Lets an actor vanish in a chosen way.
 * HOW: Gives the actor scales of its own and starts the task of the chosen way: 0 a red fade, 1
 *      or 10 a red fade while its points turn in all directions and rise, 2 being pressed flat,
 *      3 a red fade while its points turn about the upright axis, 7 a turning silhouette
 *      without width, 8 a silhouette without depth that rises, 17 or 18 the slow end with a
 *      shaking body. The parts of the actor's shape and colour are changed by the task. Any
 *      other number starts nothing.
 * Entry: the actor, the way of vanishing, not 0 for a sound.
 * Exit: nothing; a task is started. */
/* @implements 0x004255EE ff7 StartActorVanish */
void StartActorVanish(s16 actorArg, s8 vanishKind, s8 withSound)
{
    int slot;

    ResetActorOwnScale(actorArg);
    switch (vanishKind) {
    case 0:
        slot = StartEffectTask((int)VanishRedTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 8:
        slot = StartEffectTask((int)VanishRiseTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 1:
    case 10:
        slot = StartActorTask((int)VanishScatterTask);
        actorTasks[slot].actor = actorArg;
        actorTasks[slot].value0 = withSound;
        actorTasks[slot].otherActor = 248;
        break;
    case 2:
        slot = StartEffectTask((int)VanishFlattenTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 3:
        slot = StartEffectTask((int)VanishTurningTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 17:
    case 18:
        slot = StartEffectTask((int)VanishBossTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 7:
        slot = StartEffectTask((int)VanishThinSpinTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
    }
}

/* WHAT IT DOES: Lets a dying actor vanish in the way that is set for it.
 * HOW: Does the same as the routine for a chosen way, but takes the number from what the
 *      drawing side knows of the actor.
 * Entry: the actor, not 0 for a sound.
 * Exit: nothing; a task is started. */
/* @implements 0x00425800 ff7 StartActorDeathVanish */
void StartActorDeathVanish(s16 actorArg, s8 withSound)
{
    int slot;

    ResetActorOwnScale(actorArg);
    switch (shownActors[actorArg].deathEffect) {
    case 0:
        slot = StartEffectTask((int)VanishRedTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 8:
        slot = StartEffectTask((int)VanishRiseTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 1:
    case 10:
        slot = StartActorTask((int)VanishScatterTask);
        actorTasks[slot].actor = actorArg;
        actorTasks[slot].value0 = withSound;
        actorTasks[slot].otherActor = 248;
        break;
    case 2:
        slot = StartEffectTask((int)VanishFlattenTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 3:
        slot = StartEffectTask((int)VanishTurningTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 17:
    case 18:
        slot = StartEffectTask((int)VanishBossTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
        break;
    case 7:
        slot = StartEffectTask((int)VanishThinSpinTask);
        effectTasks[slot].z = actorArg;
        effectTasks[slot].y = withSound;
    }
}

/* WHAT IT DOES: Task that moves the texture of an actor by a small script.
 * HOW: 253 is followed by the shift sideways, the shift up or down and the frames to wait. 254
 *      starts the script again. 255 ends the task, and any other byte is left out for one
 *      frame. The task also ends when a newer texture movement of the same actor has started.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the texture shift of the actor is set. */
/* @implements 0x00425A1D ff7 ScrollActorTextureTask */
void ScrollActorTextureTask(void)
{
    u8 running;
    u8 code;
    u8 *script;
    u16 theShiftU;
    u8 byteU;
    u8 upDown;
    u16 curShiftV;

    if (actorLooks[drawTasks[currentDrawTask].actor].textureScrollRun != drawTasks[currentDrawTask].frame) {
        drawTasks[currentDrawTask].state = 0xffff;
    } else if (drawTasks[currentDrawTask].framesLeft) {
        drawTasks[currentDrawTask].framesLeft--;
    } else {
        running = 1;
        while (running) {
            script = (u8 *)drawTasks[currentDrawTask].valueB;
            code = script[drawTasks[currentDrawTask].scriptPlace];
            drawTasks[currentDrawTask].scriptPlace++;
            switch (code) {
            case 253:
                byteU = script[drawTasks[currentDrawTask].scriptPlace];
                drawTasks[currentDrawTask].scriptPlace++;
                upDown = script[drawTasks[currentDrawTask].scriptPlace];
                drawTasks[currentDrawTask].scriptPlace++;
                drawTasks[currentDrawTask].framesLeft = script[drawTasks[currentDrawTask].scriptPlace];
                drawTasks[currentDrawTask].scriptPlace++;
                theShiftU = byteU;
                curShiftV = upDown;
                actorLooks[drawTasks[currentDrawTask].actor].textureScroll = theShiftU | curShiftV * 256;
                actorLooks[drawTasks[currentDrawTask].actor].textureScrollOn = 1;
                running = 0;
                break;
            case 254:
                drawTasks[currentDrawTask].scriptPlace = 0;
                break;
            case 255:
                drawTasks[currentDrawTask].state = 0xffff;
                running = 0;
                break;
            default:
                running = 0;
            }
        }
    }
}

/* WHAT IT DOES: Task that waits and then shows the number of a hit, without letting the target
 *      react.
 * HOW: Counts the frames down. Then it starts the task that draws the number and the one that
 *      changes the gauges, unless the hit has no display event.
 * Entry: none; reads the running effect task.
 * Exit: nothing; two draw tasks are started and the task ends. */
/* @implements 0x00425C99 ff7 ShowHitNumberTask */
void ShowHitNumberTask(void)
{
    int slot;

    if (!effectTasks[currentEffectTask].x) {
        if (effectTasks[currentEffectTask].y != -1) {
            StartTargetGuardEffect();
            slot = StartDrawTask((int)HitNumberTask);
            drawTasks[slot].hitFlags = effectTasks[currentEffectTask].stepY;
            drawTasks[slot].hitAmount = effectTasks[currentEffectTask].valueA;
            drawTasks[slot].valueB = effectTasks[currentEffectTask].z;
            slot = StartDrawTask((int)UpdateGaugesTask);
            drawTasks[slot].eventNumber = effectTasks[currentEffectTask].eventNumber;
            drawTasks[slot].valueA = effectTasks[currentEffectTask].y;
        }
        effectTasks[currentEffectTask].state = 0xffff;
    } else {
        effectTasks[currentEffectTask].x--;
    }
}

/* WHAT IT DOES: Task that shows the new HP and MP of a target on the gauges shortly after a
 *      hit.
 * HOW: Waits three frames, takes over the values of the display event and ends.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the gauges are changed. */
/* @implements 0x00425DCF ff7 UpdateGaugesTask */
void UpdateGaugesTask(void)
{
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        drawTasks[currentDrawTask].framesLeft = 3;
        drawTasks[currentDrawTask].frame++;
    case 1:
        if (!drawTasks[currentDrawTask].framesLeft) {
            drawTasks[currentDrawTask].state = 0xffff;
            ShowDamageOnGauges(drawTasks[currentDrawTask].eventNumber, drawTasks[currentDrawTask].valueA);
        }
        drawTasks[currentDrawTask].framesLeft--;
    }
}

/* WHAT IT DOES: Task that waits, flashes the screen for a critical hit, starts the damage
 *      number and lets the target react.
 * HOW: Counts the frames down. Bit 2 of the hit flags is the critical hit. The number is left
 *      out when the hit has no display event or the task was made silent. The reaction of the
 *      target follows in any case.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started and the task ends. */
/* @implements 0x00425F34 ff7 ShowHitTask */
void ShowHitTask(void)
{
    int slot;

    if (!effectTasks[currentEffectTask].x) {
        if (effectTasks[currentEffectTask].stepY & 2) {
            battlePacketPointer = AddScreenColour(250, 250, 250);
        }
        if (effectTasks[currentEffectTask].y != -1 && effectTasks[currentEffectTask].valueD != 1) {
            StartTargetGuardEffect();
            slot = StartDrawTask((int)HitNumberTask);
            drawTasks[slot].hitFlags = effectTasks[currentEffectTask].stepY;
            drawTasks[slot].hitAmount = effectTasks[currentEffectTask].valueA;
            drawTasks[slot].valueB = effectTasks[currentEffectTask].z;
            slot = StartDrawTask((int)UpdateGaugesTask);
            drawTasks[slot].eventNumber = effectTasks[currentEffectTask].eventNumber;
            drawTasks[slot].valueA = effectTasks[currentEffectTask].y;
        }
        StartHitReaction();
    } else {
        effectTasks[currentEffectTask].x--;
    }
}

/* WHAT IT DOES: Lets the target of a hit react: with a sound, a hit mark and its hurt
 *      animation.
 * HOW: A miss by an enemy has sound 5, everything else the sound of the hit. When the target is
 *      not the attacker, the number of its hurt animation decides. 51 has none: an enemy that
 *      dies vanishes, and a party member is marked as idle. All others start their animation.
 *      In battle 78, the last duel with Sephiroth, the target gets animation 1 instead after
 *      the fifteenth hit of limit break 6 or when actor 4 is the only target, and actor 4 gets
 *      the idle animation 5. A single target is then turned back to its normal direction,
 *      unless it is stone or stopped, a flag of its model forbids it, or the attack is the
 *      enemy skill 21. An enemy that kills itself plays its hurt animation too.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the target is changed and the task ends. */
/* @implements 0x004260AA ff7 StartHitReaction */
void StartHitReaction(void)
{
    if (effectTasks[currentEffectTask].stepZ != -1) {
        if (effectTasks[currentEffectTask].valueA == -1 && effectTasks[currentEffectTask].stepX >= 4) {
            PlayBattleSoundAtActor(5, effectTasks[currentEffectTask].z, 0);
        } else {
            PlayBattleSoundAtActor(effectTasks[currentEffectTask].stepZ, effectTasks[currentEffectTask].z, 0);
        }
    }
    if ((effectTasks[currentEffectTask].valueC & 0xff) != 255) {
        *battleWorkA = StartDrawTask((int)StartHitMarkTask);
        drawTasks[*battleWorkA].valueA = effectTasks[currentEffectTask].z;
        drawTasks[*battleWorkA].hitFlags = effectTasks[currentEffectTask].valueC;
    }
    if (effectTasks[currentEffectTask].stepX != effectTasks[currentEffectTask].z) {
        switch (battleActorStates[effectTasks[currentEffectTask].z].hurtScript) {
        case 51:
            if (effectTasks[currentEffectTask].z >= 4) {
                if (!oneHitOfSeveral) {
                    if (deathTargets & 1 << effectTasks[currentEffectTask].z) {
                        StartActorDeathVanish(effectTasks[currentEffectTask].z, 1);
                    }
                } else if (actorLooks[effectTasks[currentEffectTask].z].flags & 0x10) {
                    StartActorDeathVanish(effectTasks[currentEffectTask].z, 1);
                }
            } else {
                battleActorStates[effectTasks[currentEffectTask].z].scriptIdle = 1;
            }
            break;
        default:
            battleActorStates[effectTasks[currentEffectTask].z].scriptIdle = 0;
            if (battleSetup == 78) {
                if (hitsShown == 15 && (battleActorStates[actingActor].actionIndex == 6 && battleActorStates[actingActor].actionKind == 20)) {
                    battleActorStates[effectTasks[currentEffectTask].z].actionScript = 1;
                    firstEnemyIdleAnimation = 5;
                } else if (singleTargetActor == 4) {
                    battleActorStates[effectTasks[currentEffectTask].z].actionScript = 1;
                    firstEnemyIdleAnimation = 5;
                } else {
                    battleActorStates[effectTasks[currentEffectTask].z].actionScript = battleActorStates[effectTasks[currentEffectTask].z].hurtScript;
                }
            } else {
                battleActorStates[effectTasks[currentEffectTask].z].actionScript = battleActorStates[effectTasks[currentEffectTask].z].hurtScript;
            }
            actorLooks[effectTasks[currentEffectTask].z].flags = actorLooks[effectTasks[currentEffectTask].z].flags | 8;
            battleActorStates[effectTasks[currentEffectTask].z].requestFlags = battleActorStates[effectTasks[currentEffectTask].z].requestFlags | 1;
            lastHurtActor = effectTasks[currentEffectTask].z;
            if ((battleActorStates[actingActor].actionIndex != 21 || battleActorStates[actingActor].actionKind != 13) && (!(battleActorStates[singleTargetActor].modelFlags & 0x40) && (!severalTargets && (!(actorLooks[singleTargetActor].statuses & 0x4000) && (!(actorLooks[singleTargetActor].statuses & 0x400) && !keepAttackerTurned))))) {
                battleActorStates[singleTargetActor].turnY = actorLooks[singleTargetActor].restTurn;
            }
        }
    } else if (deathTargets & 1 << effectTasks[currentEffectTask].stepX) {
        if (effectTasks[currentEffectTask].stepX >= 4) {
            battleActorStates[effectTasks[currentEffectTask].z].actionScript = battleActorStates[effectTasks[currentEffectTask].z].hurtScript;
            battleActorStates[effectTasks[currentEffectTask].z].requestFlags = battleActorStates[effectTasks[currentEffectTask].z].requestFlags | 1;
            actorLooks[effectTasks[currentEffectTask].z].flags = actorLooks[effectTasks[currentEffectTask].z].flags | 8;
            lastHurtActor = effectTasks[currentEffectTask].z;
        }
    } else if (*(s8 *)&animRecords[animRecordPlace].kind == 3) {
        battleActorStates[effectTasks[currentEffectTask].z].scriptIdle = 1;
    }
    effectTasks[currentEffectTask].state = 0xffff;
}

/* WHAT IT DOES: Task that starts the hit mark on a target and ends.
 * HOW: Adds 0x100 to the number of the mark when the attacker stands further left on the screen
 *      than the target, so that the mark is turned the other way.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the hit mark is started. */
/* @implements 0x004266CF ff7 StartHitMarkTask */
void StartHitMarkTask(void)
{
    if (actorScreenPlaces[actingActor].screenX < actorScreenPlaces[drawTasks[currentDrawTask].valueA].screenX) {
        drawTasks[currentDrawTask].hitFlags |= 0x100;
    }
    StartHitMark(drawTasks[currentDrawTask].valueA, drawTasks[currentDrawTask].hitFlags);
    drawTasks[currentDrawTask].state = 0xffff;
}

/* WHAT IT DOES: Task that moves an actor over the ground by a fixed step in each frame.
 * HOW: The step sideways lies in the place of the other actor and the step front to back in the
 *      place of the step sideways. The task ends when its frames are used up.
 * Entry: none; reads the running actor task.
 * Exit: nothing; the actor is moved. */
/* @implements 0x004268B1 ff7 SlideActorTask */
void SlideActorTask(void)
{
    if (!actorTasks[currentActorTask].framesLeft) {
        actorTasks[currentActorTask].state = 0xffff;
    } else {
        *battleWorkD = actorTasks[currentActorTask].actor;
        battleActorStates[*battleWorkD].x += actorTasks[currentActorTask].otherActor;
        battleActorStates[*battleWorkD].z += actorTasks[currentActorTask].stepX;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/* WHAT IT DOES: Task that moves an actor to its target in a straight line.
 * HOW: In the first frame an enemy with a single target works out the step that brings it to
 *      the height of the target; everyone else keeps the height. After the delay the actor is
 *      moved by its steps until the frames are used up.
 * Entry: none; reads the running actor task.
 * Exit: nothing; the actor is moved and the delay for the next move is cleared. */
/* @implements 0x00426996 ff7 MoveActorTask */
void MoveActorTask(void)
{
    *battleWorkD = actorTasks[currentActorTask].actor;
    *battleWorkC = actorTasks[currentActorTask].otherActor;
    if (!actorTasks[currentActorTask].phase) {
        actorTasks[currentActorTask].phase = 1;
        if (*battleWorkD < 4) {
            actorTasks[currentActorTask].value0 = 0;
        } else if (!severalTargets) {
            actorTasks[currentActorTask].value0 = ((battleActorStates[*battleWorkC].y * battleActorStates[*battleWorkC].scale >> 12) - (battleActorStates[*battleWorkD].y * battleActorStates[*battleWorkD].scale >> 12)) / actorTasks[currentActorTask].framesLeft;
        } else {
            actorTasks[currentActorTask].value0 = 0;
        }
    }
    if (!actorTasks[currentActorTask].delay) {
        actorMoveDelay = 0;
        if (!actorTasks[currentActorTask].framesLeft) {
            actorTasks[currentActorTask].state = 0xffff;
        } else {
            battleActorStates[*battleWorkD].x += actorTasks[currentActorTask].stepX;
            battleActorStates[*battleWorkD].z += actorTasks[currentActorTask].stepZ;
            battleActorStates[*battleWorkD].y += actorTasks[currentActorTask].value0;
            actorTasks[currentActorTask].framesLeft--;
        }
    } else {
        actorTasks[currentActorTask].delay--;
    }
}

/* WHAT IT DOES: Starts the task that brings an actor back to its start place.
 * HOW: Divides the way to the start place by the number of frames, in all three directions. An
 *      actor that aims at itself does not move.
 * Entry: the actor, the number of frames, the frames to wait first.
 * Exit: nothing; an actor task is started. */
/* @implements 0x00426C0B ff7 StartActorReturn */
void StartActorReturn(s16 actorArg, s16 frames, s16 delay)
{
    s8 slot;

    slot = StartActorTask((int)ReturnActorTask);
    actorTasks[slot].actor = actorArg;
    actorTasks[slot].otherActor = attackedActor;
    actorTasks[slot].framesLeft = frames;
    actorTasks[slot].delay = delay;
    if (attackedActor == actorArg) {
        actorTasks[slot].stepX = 0;
        actorTasks[slot].stepZ = 0;
        actorTasks[slot].value0 = 0;
    } else {
        actorTasks[slot].stepX = (actorStartPlaces[actorArg].x - battleActorStates[actorArg].x) / frames;
        actorTasks[slot].stepZ = (actorStartPlaces[actorArg].z - battleActorStates[actorArg].z) / frames;
        actorTasks[slot].value0 = (actorStartPlaces[actorArg].y - battleActorStates[actorArg].y) / frames;
    }
}

/* WHAT IT DOES: Task that moves an actor back to its start place.
 * HOW: Waits, then moves the actor by its three steps until the frames are used up.
 * Entry: none; reads the running actor task.
 * Exit: nothing; the actor is moved. */
/* @implements 0x00426D53 ff7 ReturnActorTask */
void ReturnActorTask(void)
{
    *battleWorkD = actorTasks[currentActorTask].actor;
    *battleWorkC = actorTasks[currentActorTask].otherActor;
    if (!actorTasks[currentActorTask].delay) {
        if (!actorTasks[currentActorTask].framesLeft) {
            actorTasks[currentActorTask].state = 0xffff;
        } else {
            battleActorStates[*battleWorkD].x += actorTasks[currentActorTask].stepX;
            battleActorStates[*battleWorkD].z += actorTasks[currentActorTask].stepZ;
            battleActorStates[*battleWorkD].y += actorTasks[currentActorTask].value0;
            actorTasks[currentActorTask].framesLeft--;
        }
    } else {
        actorTasks[currentActorTask].delay--;
    }
}

/* WHAT IT DOES: Task that lets an actor hop to its target.
 * HOW: Moves the actor over the ground and adds a height step from one of eight rows of a
 *      table. The rows 0 to 3 are hops of five frames, 4 to 7 hops of eight frames.
 * Entry: none; reads the running actor task.
 * Exit: nothing; the actor is moved. */
/* @implements 0x00426EC8 ff7 HopActorTask */
void HopActorTask(void)
{
    if (!actorTasks[currentActorTask].framesLeft) {
        actorTasks[currentActorTask].state = 0xffff;
    } else {
        *battleWorkD = actorTasks[currentActorTask].actor;
        *battleWorkC = actorTasks[currentActorTask].otherActor;
        *battleWorkE = actorTasks[currentActorTask].landingHeight;
        battleActorStates[*battleWorkD].x += actorTasks[currentActorTask].stepX;
        battleActorStates[*battleWorkD].z += actorTasks[currentActorTask].stepZ;
        battleActorStates[*battleWorkD].y += *(s16 *)((char *)hopHeightSteps + *battleWorkE * 16 + actorTasks[currentActorTask].delay * 2);
        actorTasks[currentActorTask].delay++;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/* WHAT IT DOES: Task that lets an actor rise on the spot and then come down on its target.
 * HOW: First raises the actor by the same step for the given frames. Then the height above the
 *      landing height, scaled by the size of the target, is divided by the frames of the way,
 *      and the actor moves and sinks at the same time.
 * Entry: none; reads the running actor task.
 * Exit: nothing; the actor is moved. */
/* @implements 0x0042704E ff7 RiseThenMoveActorTask */
void RiseThenMoveActorTask(void)
{
    *battleWorkD = actorTasks[currentActorTask].actor;
    *battleWorkC = actorTasks[currentActorTask].otherActor;
    switch (actorTasks[currentActorTask].phase) {
    case 0:
        actorTasks[currentActorTask].framesLeft = actorTasks[currentActorTask].verticalFrames;
        actorTasks[currentActorTask].phase = 1;
        break;
    case 1:
        if (!actorTasks[currentActorTask].framesLeft) {
            actorTasks[currentActorTask].framesLeft = actorTasks[currentActorTask].travelFrames;
            actorTasks[currentActorTask].phase = 2;
            actorTasks[currentActorTask].value0 = ((battleActorStates[*battleWorkD].y - actorTasks[currentActorTask].landingHeight) * battleActorStates[*battleWorkC].scale >> 12) / actorTasks[currentActorTask].travelFrames;
        } else {
            battleActorStates[*battleWorkD].y += actorTasks[currentActorTask].riseHeight;
            actorTasks[currentActorTask].framesLeft--;
        }
        break;
    case 2:
        if (!actorTasks[currentActorTask].framesLeft) {
            actorTasks[currentActorTask].state = 0xffff;
        } else {
            battleActorStates[*battleWorkD].x += actorTasks[currentActorTask].stepX;
            battleActorStates[*battleWorkD].z += actorTasks[currentActorTask].stepZ;
            battleActorStates[*battleWorkD].y -= actorTasks[currentActorTask].value0;
            actorTasks[currentActorTask].framesLeft--;
        }
    }
}

/* WHAT IT DOES: Task that lets an actor move up to a point above its target and then drop down.
 * HOW: First moves the actor and brings it to the top height at the same time. Then the way
 *      from the top to the landing height, scaled by the size of the target, is divided by the
 *      frames of the fall, and the actor sinks on the spot.
 * Entry: none; reads the running actor task.
 * Exit: nothing; the actor is moved. */
/* @implements 0x0042730D ff7 MoveThenDropActorTask */
void MoveThenDropActorTask(void)
{
    *battleWorkD = actorTasks[currentActorTask].actor;
    *battleWorkC = actorTasks[currentActorTask].otherActor;
    switch (actorTasks[currentActorTask].phase) {
    case 0:
        actorTasks[currentActorTask].framesLeft = actorTasks[currentActorTask].travelFrames;
        actorTasks[currentActorTask].value0 = (actorTasks[currentActorTask].riseHeight - battleActorStates[*battleWorkD].y) / actorTasks[currentActorTask].travelFrames;
        actorTasks[currentActorTask].phase = 1;
        break;
    case 1:
        if (!actorTasks[currentActorTask].framesLeft) {
            actorTasks[currentActorTask].framesLeft = actorTasks[currentActorTask].verticalFrames;
            actorTasks[currentActorTask].value0 = ((actorTasks[currentActorTask].riseHeight - actorTasks[currentActorTask].landingHeight) * battleActorStates[actorTasks[currentActorTask].otherActor].scale >> 12) / actorTasks[currentActorTask].verticalFrames;
            actorTasks[currentActorTask].phase = 2;
        } else {
            battleActorStates[*battleWorkD].x += actorTasks[currentActorTask].stepX;
            battleActorStates[*battleWorkD].z += actorTasks[currentActorTask].stepZ;
            battleActorStates[*battleWorkD].y += actorTasks[currentActorTask].value0;
            actorTasks[currentActorTask].framesLeft--;
        }
        break;
    case 2:
        if (!actorTasks[currentActorTask].framesLeft) {
            actorTasks[currentActorTask].state = 0xffff;
        } else {
            battleActorStates[*battleWorkD].y -= actorTasks[currentActorTask].value0;
            actorTasks[currentActorTask].framesLeft--;
        }
    }
}

/* WHAT IT DOES: Task that keeps the name of the running action in the top window for a while.
 * HOW: Waits the frames of the first counter, then asks for the name in each frame until the
 *      second counter is used up. Neither counter runs while the game is paused, but the task
 *      is still called then, so that the name stays.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the name is asked for. */
/* @implements 0x0042779A ff7 ShowActionNameTask */
void ShowActionNameTask(void)
{
    if (!effectTasks[currentEffectTask].y) {
        if (!effectTasks[currentEffectTask].x) {
            effectTasks[currentEffectTask].state = 0xffff;
        } else {
            if (IsPrimitiveDrawingOn()) {
                ShowBattleActionName(battleActorStates[actingActor].actionKind, actorLooks[actingActor].actionArgument);
                if (effectsAdvance) {
                    effectTasks[currentEffectTask].x--;
                }
            }
        }
    } else if (effectsAdvance) {
        effectTasks[currentEffectTask].y--;
    }
}

/* WHAT IT DOES: Starts a second thread that loads the pictures of an effect.
 * HOW: Does nothing but report an error when such a thread is still there. Otherwise it empties
 *      the first layer of the render list, makes the thread and starts it. Each empty if (0) is
 *      a test the compiler left out: no code of it is left, only a gap in the order the
 *      registers are used.
 * Entry: the routine that loads the pictures.
 * Exit: nothing; the thread and the mark that a load runs are set. */
/* @implements 0x00427898 ff7 StartEffectLoadThread */
void StartEffectLoadThread(int loadRoutine)
{
    int settings[4];

    if (!effectLoadThread) {
        InitThreadSettings(loadRoutine, (ThreadSettings *)settings);
        DropFirstLayerTextures();
        effectLoadThread = (ThreadRecord *)MakeThreadRecord((int)settings);
        if (effectLoadThread) {
            StartGameThread(effectLoadThread);
            if (0) {
                OutputDebugStringA((int)"MAGIC THREAD START \n");
            }
            effectLoadRunning = 1;
        } else if (1) {
            OutputDebugStringA((int)"ERROR: COULD NOT START MAGIC THREAD \n");
        }
    } else if (1) {
        OutputDebugStringA((int)"ERROR: MAGIC THREAD ALREADY IN USE \n");
    }
}

/* WHAT IT DOES: Looks whether the thread that loads the pictures of an effect has ended.
 * HOW: When it has, its record is given back and the mark that a load runs is cleared. Each
 *      empty if (0) is a test the compiler left out: no code of it is left, only a gap in the
 *      order the registers are used.
 * Entry: nothing.
 * Exit: nothing; the thread may be cleared away. */
/* @implements 0x0042792C ff7 CheckEffectLoadThread */
void CheckEffectLoadThread(void)
{
    void *threadState;

    if (effectLoadThread) {
        threadState = GetThreadState(effectLoadThread);
        if ((int)threadState == 3) {
            if (0) {
                OutputDebugStringA((int)"MAGIC THREAD END \n");
            }
            FreeEffectThread();
            effectLoadRunning = 0;
        }
    }
}

/* WHAT IT DOES: Hides the cursor on the party and starts the scene of the last boss with a task
 *      that follows it. Nothing in the program calls it.
 * HOW: Sets the flag against the cursor for the three party members, starts the scene for the
 *      acting actor and gives the task two frames.
 * Entry: a value handed on to the scene.
 * Exit: nothing; the scene and a draw task are started. */
/* @implements 0x004279DC ff7 StartLastBossScene */
void StartLastBossScene(int sceneTargets)
{
    int member;

    for (member = 0; member < 3; member++) {
        battleActorStates[member].displayFlags = battleActorStates[member].displayFlags | 1;
    }
    StartDeadSephirothScene(sceneTargets, actingActor);
    *battleWorkA = StartDrawTask((int)FadeMusicAfterDelayTask);
    drawTasks[*battleWorkA].framesLeft = 2;
}

/* WHAT IT DOES: Starts the effect of an item or of something that is thrown.
 * HOW: Empties the first layer of the render list unless it is to be kept. Kind 4 takes the
 *      routine of the item from a table. Kind 7 has one effect for all. Kind 8 takes the
 *      routine from the table by the number of the thrown item. An entry of 0 has no effect.
 * Entry: the actor whose action is shown.
 * Exit: nothing; the effect is started. */
/* @implements 0x00427ABB ff7 StartItemEffect */
void StartItemEffect(s8 actor)
{
    int routine;

    if (keepRenderListAtEffects) {
    } else {
        DropFirstLayerTextures();
    }
    hitTaskSilent = 0;
    switch (battleActorStates[actor].actionKind) {
    case 4:
        routine = itemEffectRoutines[battleActorStates[actor].actionIndex];
        if (routine) {
            ((int (*)(int, int))routine)(actionTargets, actingActor);
        }
        break;
    case 7:
        StartCoinThrowEffect(actionTargets, actingActor);
        break;
    case 8:
        routine = thrownEffectRoutines[battleActorStates[actor].actionIndex];
        if (routine) {
            ((int (*)(int, int))routine)(actionTargets, actingActor);
        }
    }
}

/* WHAT IT DOES: Starts the effect of an action by its kind and number.
 * HOW: Magic has a table of routines, but the third spells of fire, ice, lightning, poison and
 *      gravity have others for several targets. Magic 25 with one target, the spell for
 *      escaping, first marks the three party members as idle. Limit break 2 notes whether the
 *      acting actor is the target of the third result. A limit break first loads its animations
 *      into the model of the actor, from converted files or from the original one. Then its
 *      routine is called; the value it gives back is cleared for a list of limit breaks from
 *      number 45 on and handed to a routine that does nothing. Enemy skills and enemy attacks
 *      have their own tables, and a summon starts with its common beginning. Each empty if (0)
 *      is a test the compiler left out: no code of it is left, only a gap in the order the
 *      registers are used.
 * Entry: the actor whose action is shown.
 * Exit: nothing; the effect is started. */
/* @implements 0x00427B92 ff7 StartActionEffect */
void StartActionEffect(s8 actor)
{
    GraphicsLoadOptions *graphicsOptions;
    int curModelOptionData[17];
    ModelLoadOptions *modelOptionsNow;
    int graphicsOptionData[29];
    int ownAnimationFile;
    int text[50];
    int routine;
    int thisLimitRoutine;

    if (keepRenderListAtEffects) {
    } else {
        DropFirstLayerTextures();
    }
    hitTaskSilent = 0;
    switch (battleActorStates[actor].actionKind) {
    case 2:
        if (!severalTargets) {
            switch (battleActorStates[actor].actionIndex) {
            case 25:
                battleActorStates[0].scriptIdle = 1;
                secondMemberScriptIdle = 1;
                thirdMemberScriptIdle = 1;
            }
            routine = magicEffectRoutines[battleActorStates[actor].actionIndex];
            if (routine) {
                ((int (*)(int, int))routine)(actionTargets, actingActor);
            }
        } else {
            switch (battleActorStates[actor].actionIndex) {
            case 41:
                StartBio3AllEffect(actionTargets, actingActor);
                break;
            case 44:
                StartDemi3AllEffect(actionTargets, actingActor);
                break;
            case 35:
                StartBolt3AllEffect(actionTargets, actingActor);
                break;
            case 32:
                StartIce3AllEffect(actionTargets, actingActor);
                break;
            case 29:
                StartFire3AllEffect(actionTargets, actingActor);
                break;
            default:
                routine = magicEffectRoutines[battleActorStates[actor].actionIndex];
                if (routine) {
                    ((int (*)(int, int))routine)(actionTargets, actingActor);
                }
            }
        }
        break;
    case 13:
        routine = enemySkillEffectRoutines[battleActorStates[actor].actionIndex];
        if (routine) {
            ((int (*)(int, int))routine)(actionTargets, actingActor);
        }
        break;
    case 20:
        switch (battleActorStates[actor].actionIndex) {
        case 2:
            if (actingActor == thirdResultTarget) {
                hakouActorNotThirdTarget = 0;
            } else {
                hakouActorNotThirdTarget = 1;
            }
        }
        if (0) {
            sprintf((int)text, (int)"LIMIT BREAK ID %d \n", battleActorStates[actor].actionIndex);
            LogText((char *)text);
        }
        ownAnimationFile = limitAnimationFiles[battleActorStates[actor].actionIndex];
        if (ownAnimationFile) {
            modelOptionsNow = (ModelLoadOptions *)curModelOptionData;
            InitModelOptions(modelOptionsNow);
            graphicsOptions = (GraphicsLoadOptions *)graphicsOptionData;
            InitLoadOptions(graphicsOptions);
            SetModelLoadKind(0, 3, modelOptionsNow, graphicsOptions);
            FreeLimitAnimations((LimitAnimatedModel *)battleActorStates[actor].model);
            if (modelOptionsNow->useConverted) {
                if (modelOptionsNow->writeConverted) {
                    LoadLimitAnimationFile(0, modelOptionsNow, (LimitAnimatedModel *)battleActorStates[actor].model, ownAnimationFile);
                    FreeLimitAnimations((LimitAnimatedModel *)battleActorStates[actor].model);
                }
                LoadConvertedLimitAnims((LimitAnimatedModel *)battleActorStates[actor].model, modelOptionsNow, graphicsOptions, ownAnimationFile);
            } else {
                LoadLimitAnimationFile(0, modelOptionsNow, (LimitAnimatedModel *)battleActorStates[actor].model, ownAnimationFile);
            }
        }
        thisLimitRoutine = limitEffectRoutines[battleActorStates[actor].actionIndex];
        if (thisLimitRoutine) {
            *battleWorkA = ((int (*)(int, int))thisLimitRoutine)(actionTargets, actingActor);
            switch (battleActorStates[actor].actionIndex) {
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
                *battleWorkA = 0;
            }
            IgnoreLimitEffectResult(actor, *battleWorkA);
        }
        break;
    case 32:
        routine = enemyAttackEffectRoutines[battleActorStates[actor].actionIndex];
        if (routine) {
            ((int (*)(int, int))routine)(actionTargets, actingActor);
        }
        break;
    case 3:
        StartSummonIntro();
    }
}

/* WHAT IT DOES: Does nothing with the value that the routine of a limit break gave back.
 * HOW: Copies the value to a local that is never read. The actor is not read either.
 * Entry: the actor, the value.
 * Exit: nothing. */
/* @implements 0x0042810B ff7 IgnoreLimitEffectResult */
void IgnoreLimitEffectResult(u8 actor, int effectResult)
{
    int kept;
    int unused;

    if (effectResult) {
        kept = effectResult;
    }
}

/* WHAT IT DOES: Loads the pictures of the coming action in a second thread, before its effect
 *      starts.
 * HOW: Only works when the render list is kept. The kind of the action chooses a table that
 *      gives, for the number of the action, the number of a loading routine. The third spells
 *      of fire, ice, lightning, poison and gravity have others for several targets, and kind 7
 *      has a single one. For a summon the actor is also marked, so that it holds its animation
 *      while the load runs.
 * Entry: the actor whose action comes.
 * Exit: nothing; the thread is started. */
/* @implements 0x00428121 ff7 PreloadActionEffect */
void PreloadActionEffect(s8 actor)
{
    if (keepRenderListAtEffects) {
        effectLoadActor = actor;
        summonLoadHold = 0;
        switch (battleActorStates[actor].actionKind) {
        case 2:
            if (!severalTargets) {
                StartEffectLoad(effectLoadRoutines[magicLoadNumbers[battleActorStates[actor].actionIndex]]);
            } else {
                switch (battleActorStates[actor].actionIndex) {
                case 29:
                    StartEffectLoad(fire3AllLoadRoutine);
                    break;
                case 41:
                    StartEffectLoad(bio3AllLoadRoutine);
                    break;
                case 44:
                    StartEffectLoad(demi3AllLoadRoutine);
                    break;
                case 32:
                    StartEffectLoad(ice3AllLoadRoutine);
                    break;
                case 35:
                    StartEffectLoad(bolt3AllLoadRoutine);
                    break;
                default:
                    StartEffectLoad(effectLoadRoutines[magicLoadNumbers[battleActorStates[actor].actionIndex]]);
                }
                break;
            }
            break;
        case 7:
            StartEffectLoad(coinLoadRoutine);
            break;
        case 8:
            StartEffectLoad(effectLoadRoutines[thrownLoadNumbers[battleActorStates[actor].actionIndex]]);
            break;
        case 13:
            StartEffectLoad(effectLoadRoutines[enemySkillLoadNumbers[battleActorStates[actor].actionIndex]]);
            break;
        case 20:
            StartEffectLoad(effectLoadRoutines[limitLoadNumbers[battleActorStates[actor].actionIndex]]);
            break;
        case 4:
            StartEffectLoad(effectLoadRoutines[itemLoadNumbers[battleActorStates[actor].actionIndex]]);
            break;
        case 32:
            StartEffectLoad(effectLoadRoutines[enemyAttackLoadNumbers[battleActorStates[actor].actionIndex]]);
            break;
        case 3:
            StartEffectLoad(effectLoadRoutines[summonLoadNumbers[battleActorStates[actor].actionIndex]]);
            summonLoadHold = 1;
        }
    } else {
        summonLoadHold = 0;
    }
}

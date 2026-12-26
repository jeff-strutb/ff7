/* src/battle/battle.cpp -- battle actor animation-script interpreter. */
#include "game.h"

#define A      battleActorStates[idx]
#define A_RD   ((u8 *)actx->script)[battleActorStates[idx].scriptPosition]

/* WHAT IT DOES: Runs the animation script of one battle actor for this frame, then moves its
 *      animation on.
 * HOW: The script of the actor's current action is taken from its table; the scripts 0x2E to
 *      0x3B are fixed ones of the program. When the last animation has ended, the opcodes 0x8E
 *      to 0xFF are carried out from the actor's script position until one of them ends the
 *      frame: a new animation, a wait, or a return. A byte below 0x8E is the number of the next
 *      animation. The opcodes move and turn the actor, start effects, sounds, hits and deaths,
 *      change the camera, load and start the action's effect, and can go back to the idle
 *      animation. Their arguments go through the shared work numbers battleWorkA to
 *      battleWorkH. After that the animation moves on one frame. An idle actor with haste moves
 *      on twice, one that is slowed every second frame, and one that is stopped stays in its
 *      frame. Nothing runs while the battle is paused.
 * Entry: the actor, the table with a script for each action, and two values handed on to the
 *        routine that moves the animation on.
 * Exit: nothing; the state of the actor is changed. */
/* @implements 0x0041FB14 ff7 RunActorScript */
void RunActorScript(s16 idx, u8 **scripts, int p3, int p4)
{
    int *pdat;                /* -4    */
    int *unit;                /* -8    */
    int t;                    /* -0x1c */
    u32 tmp;                  /* -0x18 */
    ScriptWork *actx;     /* -0x14 */
    int cnt;                  /* -0x10 */
    PartyMemberStats *pm;           /* -0xc  */
    int prio;                 /* -0x20 */
    u8 *pc;                   /* -0x24 */
    s16 pix;                  /* -0x28 */
    DriverTable *dv;        /* -0x2c */
    u8 cl[4];                 /* -0x30 */
    WritablePaletteTexture *tx;       /* -0x38 */
    int who;                  /* -0x34 */

    if (battlePaused) return;
    actx = (ScriptWork *)battleWorkArea;
    animationStandsStill = 0;
    actx->isRunning = 1;
    actx->script = (s8 *)scripts[A.actionScript];
    switch (A.actionScript) {
    case 0x2e: actx->script = (s8 *)takeHitScript; break;
    case 0x2f: actx->script = (s8 *)dieAtOnceScript; break;
    case 0x30: actx->script = (s8 *)turnHomeScript; break;
    case 0x31: actx->script = (s8 *)stepToBackRowScript; break;
    case 0x32: actx->script = (s8 *)stepToFrontRowScript; break;
    case 0x34: actx->script = (s8 *)effectOnlyScript; break;
    case 0x35: actx->script = (s8 *)standWithAuraScript; break;
    case 0x36: actx->script = (s8 *)approachWithAuraScriptC; break;
    case 0x37: actx->script = (s8 *)approachWithAuraScriptB; break;
    case 0x38: actx->script = (s8 *)approachWithAuraScriptA; break;
    case 0x39: A.displayFlags = A.displayFlags | 0x80; actx->script = (s8 *)fadeInScript; break;
    case 0x3a: actx->script = (s8 *)emptyScriptA; break;
    case 0x3b: actx->script = (s8 *)emptyScriptB;
    }
    if (A.requestFlags & 1) {
        RestartActorScript(idx);
        A.requestFlags = A.requestFlags & ~0x1;
    }
    if (A.animationEnded) {
        A.nextFrame = 0;
        while (actx->isRunning) {
            actx->opcode = A_RD;
            A.scriptPosition++;
            switch ((u8)actx->opcode) {
            case 0xfe:
                if (A.scriptWait == 0) {
                    actx->opcode = A_RD;
                    if ((u8)actx->opcode == 0xc0) {
                        A.scriptPosition = 0;
                        *(int *)&actorWeaponRecords[idx * 64] = 0;
                        actorLooks[idx].framesRun = 0;
                        A.animationStartValue = 0;
                        A.scriptWait = 0;
                        A.requestedAnimation = *(u8 *)actx->script;
                        A.actionScript = actorIdleAnimations[idx];
                        actx->script = (s8 *)scripts[A.actionScript];
                        RestartActorScript(idx);
                    }
                }
                break;
            case 0x91:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                actx->taskSlot = (s8)StartDrawTask((int)FlashScreenTask);
                drawTasks[actx->taskSlot].framesLeft = (s16)*battleWorkA;
                break;
            case 0x9c:
                ResetBattleSoundVolume();
                break;
            case 0xf8:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                actx->valueB = StartDrawTask((int)ScrollActorTextureTask);
                if (idx < 4) {
                    *battleWorkC = idx;
                    pdat = (int *)*(int *)loadedModels[*battleWorkC];
                } else {
                    *battleWorkC = enemyPlaces[idx - 4].modelIndex;
                    pdat = (int *)*(int *)loadedModels[*battleWorkC];
                }
                drawTasks[actx->valueB].valueB = pdat[*battleWorkA + 9];
                drawTasks[actx->valueB].actor = idx;
                drawTasks[actx->valueB].scriptPlace = 0;
                drawTasks[actx->valueB].framesLeft = 0;
                actorLooks[idx].textureScrollRun++;
                drawTasks[actx->valueB].frame = actorLooks[idx].textureScrollRun;
                break;
            case 0xa9:
                A.scriptPosition++;
                A.requestedAnimation = A_RD;
                A.scriptPosition++;
                A.animationStartValue = 0;
                actorLooks[idx].framesRun = 0;
                *(int *)&actorWeaponRecords[idx * 64] = 0;
                idleStartSkip += 3;
                *battleWorkA = idleStartSkip & 0xf;
                for (cnt = 0; cnt < *battleWorkA; cnt++) {
                    actorLooks[idx].framesRun++;
                    AdvanceActorAnimation(idx, p3, p4);
                }
                actx->isRunning = 0;
                break;
            case 0x8f:
                turnMarkerHidden = 0;
                break;
            case 0x8e:
                if ((s8)turnMarkerHideUsed == 0) {
                    turnMarkerHidden = 1;
                    turnMarkerHideUsed = 1;
                }
                break;
            case 0x92:
                cinematicEffectActive = 1;
                break;
            case 0x93:
                StartDrawTask((int)FadeToBlackTask);
                break;
            case 0xb9:
                openingMovement = A_RD;
                A.scriptPosition++;
                animRecords[animRecordPlace].camera = -2;
                StartRecordCamera();
                break;
            case 0xbc:
                fixedCameraNumber = A_RD;
                A.scriptPosition++;
                break;
            case 0xfd:
                A.x = ReadScriptWord(idx, (u8 *)actx->script);
                A.y = ReadScriptWord(idx, (u8 *)actx->script);
                A.z = ReadScriptWord(idx, (u8 *)actx->script);
                break;
            case 0x94:
                *battleWorkA = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkB = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkC = A_RD;
                A.scriptPosition++;
                actx->taskSlot = (s8)StartActorTask((int)TurnActorTask);
                actorTasks[actx->taskSlot].actor = idx;
                actorTasks[actx->taskSlot].otherActor = (s16)*battleWorkA;
                actorTasks[actx->taskSlot].stepX = (s16)*battleWorkB;
                actorTasks[actx->taskSlot].stepZ = (s16)((*battleWorkB - *battleWorkA) / *battleWorkC);
                actorTasks[actx->taskSlot].framesLeft = (s16)*battleWorkC;
                break;
            case 0xba:
                A.turnY = A.homeFacing;
                A.turnY += ReadScriptWord(idx, (u8 *)actx->script);
            case 0xb4:
                switch (shownFormation) {
                case 2: A.homeFacing = 0x800; break;
                case 4: A.homeFacing = 0; break;
                }
                A.turnY = A.homeFacing;
                break;
            case 0x95:
                switch (shownFormation) {
                case 1: break;
                case 2:
                    if (idx < 4) A.homeFacing = 0x800;
                    break;
                }
                A.turnY = A.homeFacing;
                break;
            case 0xe5:
                switch (shownFormation) {
                case 4:
                    if (idx < 4 && (idx != singleTargetActor || idx != actingActor) && severalTargets == 0) {
                        if (idx == actingActor) {
                            if (battleActorStates[singleTargetActor].homeFacing == 0) A.homeFacing = 0x800;
                            else A.homeFacing = 0;
                        } else {
                            if (battleActorStates[actingActor].homeFacing == 0) A.homeFacing = 0x800;
                            else A.homeFacing = 0;
                        }
                    }
                    break;
                case 3: case 5: case 6:
                    if (idx >= 4) {
                        if (idx == actingActor) {
                            if (battleActorStates[singleTargetActor].homeFacing == 0) A.homeFacing = 0x800;
                            else A.homeFacing = 0;
                        } else {
                            if (battleActorStates[actingActor].homeFacing == 0) A.homeFacing = 0x800;
                            else A.homeFacing = 0;
                        }
                    }
                    break;
                case 1:
                    if (idx >= 4) A.homeFacing = 0x800;
                    break;
                case 2:
                    if (idx < 4) A.homeFacing = 0x800;
                    break;
                }
                A.turnY = A.homeFacing;
                break;
            case 0xc7:
                actx->valueD = idx + ReadScriptWord(idx, (u8 *)actx->script);
                actx->frameCount = A_RD;
                A.scriptPosition++;
                if (actx->valueD < 10 && actx->valueD >= 4) {
                    if ((actorLooks[idx].flags & 4) == 0) {
                        if (battleActorStates[actx->valueD].displayFlags & 0x80) {
                            battleActorStates[actx->valueD].homeFacing = A.homeFacing;
                            battleActorStates[actx->valueD].turnY = battleActorStates[actx->valueD].homeFacing;
                            battleActorStates[actx->valueD].actionScript = actx->frameCount;
                            battleActorStates[actx->valueD].requestFlags = battleActorStates[actx->valueD].requestFlags | 1;
                            battleActorStates[actx->valueD].scriptIdle = 0;
                            actorLooks[actx->valueD].flags = actorLooks[actx->valueD].flags | 4;
                        }
                    } else {
                        if (actorLooks[idx].flags & 8) {
                            if (severalTargets) {
                                if ((s8)lastHurtActor == idx) {
                                    if (battleActorStates[actx->valueD].displayFlags & 0x80) {
                                        battleActorStates[actx->valueD].actionScript = actx->frameCount;
                                        battleActorStates[actx->valueD].requestFlags = battleActorStates[actx->valueD].requestFlags | 1;
                                        battleActorStates[actx->valueD].scriptIdle = 0;
                                        actorLooks[actx->valueD].flags = actorLooks[actx->valueD].flags | 4;
                                    }
                                }
                            } else {
                                if (battleActorStates[actx->valueD].displayFlags & 0x80) {
                                    battleActorStates[actx->valueD].actionScript = actx->frameCount;
                                    battleActorStates[actx->valueD].requestFlags = battleActorStates[actx->valueD].requestFlags | 1;
                                    battleActorStates[actx->valueD].scriptIdle = 0;
                                    actorLooks[actx->valueD].flags = actorLooks[actx->valueD].flags | 4;
                                }
                            }
                        }
                    }
                }
                break;
            case 0xf9:
                A.turnY = A.homeFacing;
                break;
            case 0xe3:
                actorStartPlaces[actingActor].x = battleActorStates[actingActor].x;
                actorStartPlaces[actingActor].z = battleActorStates[actingActor].z;
                break;
            case 0xd4:
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                actx->frameCount = A_RD;
                A.scriptPosition++;
                *battleWorkA = actx->moveDistance / actx->frameCount;
                actx->taskSlot = (s8)StartActorTask((int)MoveActorHeightTask);
                actorTasks[actx->taskSlot].actor = idx;
                actorTasks[actx->taskSlot].otherActor = (s16)*battleWorkA;
                actorTasks[actx->taskSlot].framesLeft = actx->frameCount;
                break;
            case 0xdf:
                GetTargetsCentre(actionTargets, (PointWork *)&actx->pointX);
                A.turnY = PsxArcTan(actx->pointX - A.x, actx->pointZ - A.z) + 0x800;
                break;
            case 0xfc:
                if (severalTargets) {
                    switch (shownFormation) {
                    case 3: case 5: case 6: case 7:
                        for (cnt = 4; cnt < 10; cnt++) {
                            if (A.homeFacing == 0) battleActorStates[cnt].homeFacing = 0x800;
                            else battleActorStates[cnt].homeFacing = 0;
                        }
                        break;
                    case 4:
                        if (targetGroups[0] & actionTargets) A.turnY = 0;
                        if (targetGroupLast & actionTargets) A.turnY = 0x800;
                        break;
                    }
                } else {
                    if ((A.actionIndex != 0x15 || A.actionKind != 0xd) && actingActor != attackedActor) {
                        A.turnY = PsxArcTan(battleActorStates[attackedActor].x - A.x, battleActorStates[attackedActor].z - A.z) + 0x800;
                        actorLooks[attackedActor].restTurn = PsxArcTan(battleActorStates[attackedActor].x - A.x, battleActorStates[attackedActor].z - A.z);
                    }
                }
                break;
            case 0x9a: case 0xfb:
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                actx->valueC = ReadScriptWord(idx, (u8 *)actx->script);
                actx->valueA = 0x1000 - (actorLooks[attackedActor].restTurn + 0x800);
                actx->valueB = ((actx->moveDistance * A.scale) >> 12) + ((battleActorStates[attackedActor].bodyRadius * battleActorStates[attackedActor].scale) >> 12);
                A.x = battleActorStates[attackedActor].x - ((PsxSin(actx->valueA) * actx->valueB) >> 12);
                A.z = battleActorStates[attackedActor].z + ((PsxCos(actx->valueA) * actx->valueB) >> 12);
                A.y = actx->valueC;
                break;
            case 0xa8:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                *battleWorkB = A_RD;
                A.scriptPosition++;
                StartActorReturn(idx, (s16)*battleWorkB, (s16)*battleWorkA);
                break;
            case 0xe9:
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                actx->frameCount = A_RD;
                A.scriptPosition++;
                *battleWorkA = actorLooks[idx].moveSetting;
                StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)MoveActorTask, actx->frameCount, (MoveTargetPoint *)&battleActorStates[attackedActor].x);
                break;
            case 0x99:
                actorMoveDelay = A_RD;
                A.scriptPosition++;
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkA = ReadScriptWord(idx, (u8 *)actx->script);
                actx->frameCount = A_RD;
                A.scriptPosition++;
                if (severalTargets == 0) {
                    StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)MoveActorTask, actx->frameCount, (MoveTargetPoint *)&battleActorStates[attackedActor].x);
                } else {
                    GetTargetsCentre(actionTargets, (PointWork *)&actx->pointX);
                    StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)MoveActorTask, actx->frameCount, (MoveTargetPoint *)&actx->pointX);
                }
                break;
            case 0xd1:
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkA = ReadScriptWord(idx, (u8 *)actx->script);
                actx->frameCount = A_RD;
                A.scriptPosition++;
                if (severalTargets == 0) {
                    StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)MoveActorTask, actx->frameCount, (MoveTargetPoint *)&battleActorStates[attackedActor].x);
                } else {
                    GetTargetsCentre(actionTargets, (PointWork *)&actx->pointX);
                    StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)MoveActorTask, actx->frameCount, (MoveTargetPoint *)&actx->pointX);
                }
                break;
            case 0xc8:
                *battleWorkA = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkB = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkC = A_RD;
                A.scriptPosition++;
                *battleWorkD = StartActorTask((int)SlideActorTask);
                actorTasks[*battleWorkD].actor = idx;
                actorTasks[*battleWorkD].otherActor = (s16)*battleWorkA;
                actorTasks[*battleWorkD].stepX = (s16)*battleWorkB;
                actorTasks[*battleWorkD].framesLeft = (s16)*battleWorkC;
                break;
            case 0xc3:
                A.scriptIdle = 1;
                ResetActorOwnScale(idx);
                actx->taskSlot = (s8)StartActorTask((int)VanishScatterTask);
                actorTasks[actx->taskSlot].actor = idx;
                actorTasks[actx->taskSlot].otherActor = 0;
                actorTasks[actx->taskSlot].value0 = 1;
                break;
            case 0xb8:
                A.displayFlags = A.displayFlags & ~0x80;
                A.displayFlags = A.displayFlags | 4;
                break;
            case 0xb7:
                StartActorDeathVanish(idx, 1);
                break;
            case 0xc4:
                if (escapeSoundPlayed == 0) {
                    PlayBattleSoundAtActor(0x185, -1, 0x40);
                    escapeSoundPlayed = 1;
                }
                *battleWorkB = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkC = A_RD;
                A.scriptPosition++;
                *battleWorkD = StartActorTask((int)SlideActorTask);
                actorTasks[*battleWorkD].actor = idx;
                actorTasks[*battleWorkD].otherActor = 0;
                actorTasks[*battleWorkD].framesLeft = (s16)*battleWorkC;
                switch (shownFormation) {
                case 0: case 1: case 8:
                    *battleWorkE = *battleWorkB;
                    break;
                case 2:
                    *battleWorkE = -*battleWorkB;
                    break;
                case 3: case 5: case 6: case 7:
                    if (A.homeFacing == 0) *battleWorkE = *battleWorkB;
                    else *battleWorkE = -*battleWorkB;
                    break;
                case 4:
                    if (emptiedSide) {
                        A.turnY = 0;
                        *battleWorkE = *battleWorkB;
                    } else {
                        A.turnY = 0x800;
                        *battleWorkE = -*battleWorkB;
                    }
                    break;
                }
                actorTasks[*battleWorkD].stepX = (s16)*battleWorkE;
                break;
            case 0xbd:
                keepAttackerTurned = 1;
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                actx->valueC = ReadScriptWord(idx, (u8 *)actx->script);
                PlaceActorBeforeTarget((s8)idx, attackedActor, actx->moveDistance, actx->valueC);
                break;
            case 0xa6:
                battleActorStates[(s8)hitSourceActor].x = actorStartPlaces[(s8)hitSourceActor].x;
                battleActorStates[(s8)hitSourceActor].y = actorStartPlaces[(s8)hitSourceActor].y;
                battleActorStates[(s8)hitSourceActor].z = actorStartPlaces[(s8)hitSourceActor].z;
                break;
            case 0xab:
                *battleWorkA = ReadScriptWord(idx, (u8 *)actx->script);
                actx->moveDistance = 0;
                actx->valueC = ReadScriptWord(idx, (u8 *)actx->script);
                A.x = actorStartPlaces[(s8)hitSourceActor].x;
                A.y = actorStartPlaces[(s8)hitSourceActor].y;
                A.z = actorStartPlaces[(s8)hitSourceActor].z;
                A.turnY = battleActorStates[(s8)hitSourceActor].homeFacing;
                actx->moveDistance = (s16)*battleWorkA;
                actx->valueC = 0;
                actx->valueA = 0x1000 - (battleActorStates[actingActor].turnY + 0x800);
                actx->valueB = ((actx->moveDistance * battleActorStates[(s8)hitSourceActor].scale) >> 12) + ((A.bodyRadius * A.scale) >> 12);
                battleActorStates[(s8)hitSourceActor].x = A.x - ((PsxSin(actx->valueA) * actx->valueB) >> 12);
                battleActorStates[(s8)hitSourceActor].z = A.z + ((PsxCos(actx->valueA) * actx->valueB) >> 12);
                battleActorStates[(s8)hitSourceActor].y = actx->valueC;
                break;
            case 0xcc:
                actx->moveDistance = 0;
                *battleWorkA = 0;
                actx->frameCount = A_RD;
                A.scriptPosition++;
                GetTargetsCentre(actionTargets, (PointWork *)&actx->pointX);
                actx->pointX = actx->pointX << 1;
                actx->pointZ = actx->pointZ << 1;
                StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)MoveActorTask, actx->frameCount, (MoveTargetPoint *)&actx->pointX);
                break;
            case 0xa3:
                RunSoundCommand(0xa4, ((u8 *)actx->script)[battleActorStates[idx].scriptPosition++], 0, 0, 0, 0, 0, 0, 0);
                break;
            case 0xcb:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                *battleWorkB = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkC = A_RD;
                A.scriptPosition++;
                *battleWorkG = A_RD;
                A.scriptPosition++;
                *battleWorkH = A_RD;
                A.scriptPosition++;
                *battleWorkD = A_RD;
                A.scriptPosition++;
                *battleWorkE = A_RD;
                A.scriptPosition++;
                *battleWorkF = ((*battleWorkC & 0xff) << 10) | ((*battleWorkG & 0xff) << 5) | (*battleWorkH & 0xff);
                if (*battleWorkA == 0xff) {
                    StartWeaponTrail(idx, 0, *battleWorkB, *battleWorkF, *battleWorkD, *battleWorkE);
                } else {
                    StartWeaponTrail(idx, *battleWorkA, *battleWorkB, *battleWorkF, *battleWorkD, *battleWorkE);
                }
                break;
            case 0xd5:
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkB = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkA = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkC = A_RD;
                A.scriptPosition++;
                *battleWorkD = A_RD;
                A.scriptPosition++;
                actx->frameCount = (s16)*battleWorkD;
                StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)RiseThenMoveActorTask, actx->frameCount, (MoveTargetPoint *)&battleActorStates[attackedActor].x);
                break;
            case 0xcf:
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkB = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkA = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkC = A_RD;
                A.scriptPosition++;
                *battleWorkD = A_RD;
                A.scriptPosition++;
                actx->frameCount = (s16)*battleWorkD;
                StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)MoveThenDropActorTask, actx->frameCount, (MoveTargetPoint *)&battleActorStates[attackedActor].x);
                break;
            case 0xe7:
                *battleWorkC = A_RD;
                A.scriptPosition++;
                if (*battleWorkC == 0) A.displayFlags = A.displayFlags | 4;
                else A.displayFlags = A.displayFlags & ~0x4;
                break;
            case 0xf5:
                *battleWorkD = A_RD;
                A.scriptPosition++;
                enemyPlaces[idx - 4].modelIndex = *battleWorkD + 3;
                LoadEnemyActorData((s8)idx);
                A.requestFlags = A.requestFlags | 1;
                break;
            case 0xd0:
                actx->moveDistance = ReadScriptWord(idx, (u8 *)actx->script);
                *battleWorkA = A_RD;
                A.scriptPosition++;
                switch (*battleWorkA) {
                case 0: case 1: case 2: case 3:
                    actx->frameCount = 5;
                    break;
                case 4: case 5: case 6: case 7:
                    actx->frameCount = 8;
                    break;
                }
                if (severalTargets == 0) {
                    StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)HopActorTask, actx->frameCount, (MoveTargetPoint *)&battleActorStates[attackedActor].x);
                } else {
                    GetTargetsCentre(actionTargets, (PointWork *)&actx->pointX);
                    StartActorMoveToTarget(idx, (int)actx->script, actx->moveDistance, (int)HopActorTask, actx->frameCount, (MoveTargetPoint *)&actx->pointX);
                }
                break;
            case 0xf3:
                if (A.scriptWait != 0) {
                    A.scriptWait--;
                    A.scriptPosition--;
                    actx->isRunning = 0;
                    return;
                }
                break;
            case 0xf4:
                A.scriptWait = A_RD;
                A.scriptPosition++;
                break;
            case 0xc5:
                A.scriptWait = actorFadeFrames;
                break;
            case 0xfa:
                ReturnActorToStartPlace((s8)idx);
                break;
            case 0xc2:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                *battleWorkB = StartEffectTask((int)ShowHitNumberTask);
                effectTasks[*battleWorkB].z = singleTargetActor;
                cnt = FindActionTarget(singleTargetActor);
                effectTasks[*battleWorkB].valueA = pendingHits[cnt].amount;
                effectTasks[*battleWorkB].stepY = pendingHits[cnt].damageFlags;
                effectTasks[*battleWorkB].y = pendingHits[cnt].damageRecord;
                effectTasks[*battleWorkB].eventNumber = (s8)pendingHits[cnt].resultPlace;
                effectTasks[*battleWorkB].x = (s16)*battleWorkA;
                break;
            case 0xf7:
                hitTaskSilent = 0;
                *battleWorkA = A_RD;
                A.scriptPosition++;
                StartHitMessages(actionTargets, *battleWorkA, 1);
                break;
            case 0xa1:
                hitTaskSilent = 0;
                *battleWorkA = A_RD;
                A.scriptPosition++;
                *battleWorkB = A_RD;
                A.scriptPosition++;
                StartHitListMessages(*battleWorkA, *battleWorkB);
                break;
            case 0xbe:
                hitTaskSilent = 1;
                *battleWorkA = A_RD;
                A.scriptPosition++;
                if (shownActors[actingActor].character != 2 || *battleWorkA != 8 || !(shownActors[singleTargetActor].statuses & 0x800)) {
                    StartHitMessages(actionTargets, *battleWorkA, 1);
                }
                break;
            case 0xf6:
                if (oneHitOfSeveral == 0) {
                    if (deathTargets & (1 << idx)) {
                        StartActorDeathVanish(idx, 1);
                    }
                } else {
                    if (actorLooks[idx].flags & 0x10) {
                        StartActorDeathVanish(idx, 1);
                    }
                }
                break;
            case 0xce:
                if (idx >= 4) {
                    while (((u8 *)actx->script)[battleActorStates[idx].scriptPosition++] != 0xcd);
                }
                break;
            case 0xb3:
                if (actorLooks[idx].statuses & 0x1000) {
                    while (((u8 *)actx->script)[battleActorStates[idx].scriptPosition++] != 0xb2);
                }
                break;
            case 0xbf:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                *battleWorkB = A_RD;
                A.scriptPosition++;
                scriptSwitches[*battleWorkA] = (s8)*battleWorkB;
                UpdateScriptGaugeHold();
                break;
            case 0xc1:
                A.scriptPosition = 0;
                while (((u8 *)actx->script)[battleActorStates[idx].scriptPosition++] != 0xc9);
                break;
            case 0xca:
                if (effectLoadRunning) {
                    A.scriptPosition = 0;
                    while (((u8 *)actx->script)[battleActorStates[idx].scriptPosition++] != 0xc9);
                }
                break;
            case 0xed:
                *battleWorkA = A.turnY;
                A.x -= (PsxSin(*battleWorkA) * 0x204) >> 12;
                A.z -= (PsxCos(*battleWorkA) * 0x204) >> 12;
                break;
            case 0xe4:
                *battleWorkA = A.turnY + 0x800;
                A.x -= (PsxSin(*battleWorkA) * 0x204) >> 12;
                A.z -= (PsxCos(*battleWorkA) * 0x204) >> 12;
                break;
            case 0xb1:
                *battleWorkA = A.turnY;
                A.x -= (PsxSin(*battleWorkA) * 0x102) >> 12;
                A.z -= (PsxCos(*battleWorkA) * 0x102) >> 12;
                break;
            case 0xb0:
                *battleWorkA = A.turnY + 0x800;
                A.x -= (PsxSin(*battleWorkA) * 0x102) >> 12;
                A.z -= (PsxCos(*battleWorkA) * 0x102) >> 12;
                break;
            case 0xd7:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                *battleWorkB = A_RD;
                A.scriptPosition++;
                actx->valueB = StartDrawTask((int)StartHitMarkAfterDelayTask);
                drawTasks[actx->valueB].framesLeft = (s16)*battleWorkA;
                drawTasks[actx->valueB].actor = (s16)*battleWorkB;
                drawTasks[actx->valueB].valueA = idx;
                break;
            case 0xd8:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                *battleWorkB = ReadScriptWord(idx, (u8 *)actx->script);
                actx->valueB = StartDrawTask((int)PlaySoundAfterDelayTask);
                drawTasks[actx->valueB].framesLeft = (s16)*battleWorkA;
                drawTasks[actx->valueB].actor = (s16)*battleWorkB;
                break;
            case 0xf2:
                break;
            case 0x9e:
                if (idx == singleTargetActor) {
                    if (effectTaskCount == 0) {
                        A.scriptIdle = 1;
                        return;
                    }
                    A.scriptPosition--;
                    return;
                }
                if (battleActorStates[singleTargetActor].scriptIdle == 1 && effectTaskCount == 0) {
                    A.scriptIdle = 1;
                    return;
                }
                A.scriptPosition--;
                return;
            case 0xee: case 0xff:
                actorLooks[idx].flags = actorLooks[idx].flags & ~0x4;
                A.scriptIdle = 1;
                actorLooks[idx].flags = actorLooks[idx].flags & ~0x8;
                actorIdleAnimations[idx] = shownActors[idx].idleAnimation;
                A.actionScript = actorIdleAnimations[idx];
                actx->script = (s8 *)scripts[A.actionScript];
                RestartActorScript(idx);
                break;
            case 0xf1:
                actorLooks[idx].flags = actorLooks[idx].flags & ~0x4;
                A.scriptIdle = 1;
                actorLooks[idx].flags = actorLooks[idx].flags & ~0x8;
                A.scriptPosition--;
                return;
            case 0xa0:
                actorLooks[attackedActor].flags = actorLooks[attackedActor].flags | 1;
                *battleWorkA = A_RD;
                A.scriptPosition++;
                SetMatrixParent(idx * 0x1aec + *battleWorkA * 52 + (int)actorBoneRotations, (PsxMatrixNode *)(attackedActor * 0x1aec + (int)actorRootMatrices));
                battleActorStates[attackedActor].turnY = 0;
                battleActorStates[attackedActor].turnX = 0;
                battleActorStates[attackedActor].z = 0;
                battleActorStates[attackedActor].y = 0;
                battleActorStates[attackedActor].x = 0;
                battleActorStates[attackedActor].turnZ = 0x800;
                battleActorStates[attackedActor].displayFlags = battleActorStates[attackedActor].displayFlags | 0x10;
                battleActorStates[attackedActor].carrier = idx;
                battleActorStates[attackedActor].carrierBone = *battleWorkA;
                break;
            case 0xaf:
                actorLooks[attackedActor].flags = actorLooks[attackedActor].flags | 1;
                *battleWorkA = A_RD;
                A.scriptPosition++;
                SetMatrixParent(idx * 0x1aec + *battleWorkA * 52 + (int)actorBoneRotations, (PsxMatrixNode *)(attackedActor * 0x1aec + (int)actorRootMatrices));
                battleActorStates[attackedActor].turnZ = 0;
                battleActorStates[attackedActor].turnY = 0;
                battleActorStates[attackedActor].turnX = 0;
                battleActorStates[attackedActor].z = 0;
                battleActorStates[attackedActor].y = 0;
                battleActorStates[attackedActor].x = 0;
                battleActorStates[attackedActor].displayFlags = battleActorStates[attackedActor].displayFlags | 0x10;
                battleActorStates[attackedActor].carrier = idx;
                battleActorStates[attackedActor].carrierBone = *battleWorkA;
                break;
            case 0xae:
                actorLooks[attackedActor].flags = actorLooks[attackedActor].flags & ~0x1;
                SetMatrixParent((int)stagePartMatrices, (PsxMatrixNode *)(attackedActor * 0x1aec + (int)actorRootMatrices));
                battleActorStates[attackedActor].x = actorStartPlaces[attackedActor].x;
                battleActorStates[attackedActor].y = actorStartPlaces[attackedActor].y;
                battleActorStates[attackedActor].z = actorStartPlaces[attackedActor].z;
                battleActorStates[attackedActor].turnZ = 0;
                battleActorStates[attackedActor].turnY = 0;
                battleActorStates[attackedActor].turnX = 0;
                battleActorStates[attackedActor].displayFlags = battleActorStates[attackedActor].displayFlags & ~0x10;
                break;
            case 0x9d:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                switch (*battleWorkA) {
                case 0: StartBeatRush(actionTargets, actingActor); break;
                case 1: StartSomersault(actionTargets, actingActor); break;
                case 2: StartWaterkick(actionTargets, actingActor); break;
                case 3: StartMeteodrive(actionTargets, actingActor); break;
                case 4: StartDolphinBlow(actionTargets, actingActor); break;
                case 5: StartMeteorStrike(actionTargets, actingActor); break;
                case 6: StartFinalHeaven(actionTargets, actingActor); break;
                }
                break;
            case 0xda:
                A.actionIndex = A_RD;
                A.scriptPosition++;
                A.actionKind = 2;
                break;
            case 0x96:
                actx->valueB = A_RD;
                A.scriptPosition++;
                actx->valueC = A_RD;
                A.scriptPosition++;
                pm = GetMemberBattleRecord(idx);
                if (pm != 0) {
                    actx->valueD = gunFlashDistances[pm->weaponModel & 0xf];
                    StartMachineGun(singleTargetActor, idx, -1, actx->valueD, actx->valueB, actx->valueC);
                }
                break;
            case 0xdc:
                actx->valueB = A_RD;
                A.scriptPosition++;
                (&A.attachDistance)[actx->valueB] = (s16)((ReadScriptWord(idx, (u8 *)actx->script) * A.scale) >> 12);
                break;
            case 0xde:
                actx->valueB = A_RD;
                A.scriptPosition++;
                actx->valueC = A_RD;
                A.scriptPosition++;
                StartFirstMachineGun(singleTargetActor, idx, actx->valueB, actx->valueC);
                break;
            case 0xdd:
                actx->valueB = A_RD;
                A.scriptPosition++;
                actx->valueC = A_RD;
                A.scriptPosition++;
                StartSecondMachineGun(singleTargetActor, idx, actx->valueB, actx->valueC);
                break;
            case 0xad:
                actx->frameCount = A_RD;
                A.scriptPosition++;
                actx->valueD = ReadScriptWord(idx, (u8 *)actx->script);
                actx->valueB = A_RD;
                A.scriptPosition++;
                actx->valueC = A_RD;
                A.scriptPosition++;
                StartMachineGun(singleTargetActor, idx, (&A.centerPart)[actx->frameCount], actx->valueD, actx->valueB, actx->valueC);
                break;
            case 0xdb:
                actx->valueD = ReadScriptWord(idx, (u8 *)actx->script);
                actx->valueB = A_RD;
                A.scriptPosition++;
                actx->valueC = A_RD;
                A.scriptPosition++;
                StartMachineGun(singleTargetActor, idx, -1, actx->valueD, actx->valueB, actx->valueC);
                break;
            case 0xf0:
                StartFootDust(idx);
                break;
            case 0xb5:
                actx->pointX = ReadScriptWord(idx, (u8 *)actx->script);
                actx->pointY = ReadScriptWord(idx, (u8 *)actx->script);
                actx->pointZ = ReadScriptWord(idx, (u8 *)actx->script);
                actx->valueB = A_RD;
                A.scriptPosition++;
                actx->valueC = ReadScriptWord(idx, (u8 *)actx->script);
                actx->valueD = ReadScriptWord(idx, (u8 *)actx->script);
                StartActorDustPuff(idx, (int)&actx->pointX, actx->valueB, actx->valueC, actx->valueD);
                break;
            case 0xa4:
                cnt = StartDrawTask((int)StartCommandAuraTask);
                drawTasks[cnt].frame = 2;
                drawTasks[cnt].framesLeft = 0x1f0;
                break;
            case 0xa5:
                cnt = StartDrawTask((int)StartCommandAuraTask);
                drawTasks[cnt].frame = 3;
                drawTasks[cnt].framesLeft = 0x1e9;
                break;
            case 0xe6:
                cnt = StartDrawTask((int)StartCommandAuraTask);
                drawTasks[cnt].frame = 0;
                drawTasks[cnt].framesLeft = 0xd;
                break;
            case 0xe0:
                cnt = StartDrawTask((int)StartCommandAuraTask);
                drawTasks[cnt].frame = 1;
                drawTasks[cnt].framesLeft = 0x24;
                break;
            case 0x90:
                actx->paletteNumber = A_RD;
                A.scriptPosition++;
                switch (idx) {
                case 6: *battleWorkA = 0; *battleWorkB = actx->paletteNumber; break;
                case 7: *battleWorkA = 0; *battleWorkB = actx->paletteNumber + 8; break;
                case 8: *battleWorkA = 1; *battleWorkB = actx->paletteNumber; break;
                case 9: *battleWorkA = 1; *battleWorkB = actx->paletteNumber + 8; break;
                }
                dv = GetDriverTable(GetGraphicsState());
                who = 4;
                pix = ReadScriptWord(idx, (u8 *)actx->script);
                pc = cl;
                pc[2] = (u8)((pix & 0x1f) << 3);
                pc[1] = (u8)((pix & 0x3e0) >> 2);
                pc[0] = (u8)((pix & 0x7c00) >> 7);
                pc[3] = 0xff;
                tmp = *battleWorkB;
                prio = 0;
                paletteTextureCount = 0;
                foundTextures[0] = 0;
                foundTextures[1] = 0;
                foundTextureOwners[0] = 0;
                foundTextureOwners[1] = 0;
                ForEachSkeletonPart(prio, (int)CollectPaletteTextures, (Skeleton *)*(int *)((char *)battleActorStates[who].model + 4));
                if (idx < 8) tx = (WritablePaletteTexture *)foundTextures[0];
                else tx = (WritablePaletteTexture *)foundTextures[1];
                if (tx != 0) {
                    WriteTexturePalette(0, 1, (int)pc, tmp, tx);
                    ((int (*)(u32, int, u32, int, WritablePaletteTexture *))dv->paletteChanged)(tmp, 1, tmp, tx->palette, tx);
                }
                break;
            case 0x9b:
                keepAttackerTurned = 1;
                break;
            case 0x9f:
                keepAttackerTurned = 0;
                break;
            case 0xc6:
                actorFadeFrames = A_RD;
                A.scriptPosition++;
                break;
            case 0xe2:
                A.requestFlags = A.requestFlags | 2;
                break;
            case 0xe1:
                A.requestFlags = A.requestFlags | 4;
                break;
            case 0xe8:
                PreloadActionEffect((s8)idx);
                break;
            case 0xac:
                A.requestFlags = A.requestFlags | 0x20;
                actorLooks[idx].statuses = shownActors[idx].statuses;
                A.turnY = A.homeFacing;
                actx->valueB = A_RD;
                A.scriptPosition++;
                if (actx->valueB == 10) {
                    pm = GetMemberBattleRecord(idx);
                    if (pm) {
                        actx->valueC = pm->weaponModel & 0xf0;
                        switch (actx->valueC) {
                        case 0: actx->valueD = 4; break;
                        case 0x10: actx->valueD = 5; break;
                        case 0x20: actx->valueD = 6; break;
                        default: actx->valueD = 4; break;
                        }
                    } else {
                        actx->valueD = 4;
                    }
                    t = actx->valueD;
                } else {
                    t = actx->valueB;
                }
                transformModel = t;
                break;
            case 0xa2:
                actx->valueD = A_RD;
                A.scriptPosition++;
                if (transformModel >= 4) {
                    ReloadPartyModel(0, 0, idx, vincentModelFiles[transformModel]);
                } else {
                    ReloadPartyModel(0, 1, idx, vincentModelFiles[transformModel]);
                }
                if (loadedModels[idx] != 0) {
                    A.model = loadedModels[idx];
                }
                A.requestedAnimation = 0;
                A.nextFrame = 0;
                A.animationFrame = 0;
                A.animationIndex = 0;
                A.weaponAnimationSet = 0;
                FinishPartyModel(idx);
                ReadMemberWeaponModel(idx);
                unit = (int *)*(int *)loadedModels[idx];
                for (cnt = 0; cnt < 0x4a; cnt++) {
                    unit[cnt + 26] = unit[cnt + 26] + *(int *)loadedModels[idx];
                }
                LoadPlayerActorData((s8)idx);
                A.actionScript = actx->valueD;
                shownActors[idx].idleAnimation = (s8)A.actionScript;
                actorIdleAnimations[idx] = shownActors[idx].idleAnimation;
                A.requestFlags = A.requestFlags | 1;
                A.requestFlags = A.requestFlags | 4;
                A.displayFlags = A.displayFlags & ~0x2;
                PlayBattleSoundAtActor(0x2d9, idx, 0);
                return;
            case 0xd6:
                actx->valueB = A_RD;
                A.scriptPosition++;
                actx->valueC = StartDrawTask((int)StartActionEffectTask);
                drawTasks[actx->valueC].actor = idx;
                drawTasks[actx->valueC].framesLeft = actx->valueB;
                break;
            case 0xec:
                if (effectLoadRunning == 0) {
                    StartActionEffect((s8)idx);
                    effectStartWaits = 0;
                } else {
                    A.scriptPosition--;
                    actx->isRunning = 0;
                    effectStartWaits = 1;
                }
                break;
            case 0x97:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                *battleWorkB = A_RD;
                A.scriptPosition++;
                StartActorVanish(idx, (s8)*battleWorkA, (s8)*battleWorkB);
                break;
            case 0x98:
                *battleWorkA = A_RD;
                A.scriptPosition++;
                actx->taskSlot = (s8)StartEffectTask((int)ShowActionNameTask);
                effectTasks[actx->taskSlot].x = GetMessageFrames();
                effectTasks[actx->taskSlot].y = (s16)*battleWorkA;
                break;
            case 0xea:
                actx->taskSlot = (s8)StartEffectTask((int)ShowActionNameTask);
                effectTasks[actx->taskSlot].x = GetMessageFrames();
                effectTasks[actx->taskSlot].y = 0;
                break;
            case 0xeb:
                if (effectLoadRunning == 0) {
                    StartItemEffect((s8)idx);
                } else {
                    A.scriptPosition--;
                    actx->isRunning = 0;
                }
                break;
            case 0xb2: case 0xc9:
                break;
            case 0xaa:
                cameraScriptsHeld = 0;
                break;
            case 0xa7:
                A.requestedAnimation = A_RD;
                A.scriptPosition++;
                A.animationStartValue = 0;
                *(int *)&actorWeaponRecords[idx * 64] = 0;
                if (actorLooks[idx].framesRun != 0) {
                    for (cnt = 0; cnt < actorLooks[idx].framesRun; cnt++) {
                        AdvanceActorAnimation(idx, p3, p4);
                    }
                }
                actx->isRunning = 0;
                break;
            case 0xb6:
                StartDrawTask((int)HoldCameraScriptsTask);
                A.requestedAnimation = A_RD;
                A.scriptPosition++;
                A.animationStartValue = 0;
                *(int *)&actorWeaponRecords[idx * 64] = 0;
                if (actorLooks[idx].framesRun != 0) {
                    for (cnt = 0; cnt < actorLooks[idx].framesRun; cnt++) {
                        AdvanceActorAnimation(idx, p3, p4);
                    }
                }
                actx->isRunning = 0;
                break;
            default:
                A.requestedAnimation = (u8)actx->opcode;
                A.animationStartValue = 0;
                actorLooks[idx].framesRun = 0;
                *(int *)&actorWeaponRecords[idx * 64] = 0;
                actx->isRunning = 0;
                break;
            }
        }
    }
    if (actorLooks[idx].flags & 2) return;
    actorLooks[idx].framesRun++;
    if (A.actionScript != actorIdleAnimations[idx]) {
        AdvanceActorAnimation(idx, p3, p4);
    } else {
        switch ((s8)actorLooks[idx].speedState) {
        default:
            AdvanceActorAnimation(idx, p3, p4);
            break;
        case 1:
            AdvanceActorAnimation(idx, p3, p4);
            AdvanceActorAnimation(idx, p3, p4);
            break;
        case 2:
            if (battleFrameCounter & 1) AdvanceActorAnimation(idx, p3, p4);
            break;
        case 3:
            A.animationStartValue = 0;
            *(int *)&actorWeaponRecords[idx * 64] = 0;
            animationStandsStill = 1;
            AdvanceActorAnimation(idx, p3, p4);
        }
    }
}

/* WHAT IT DOES: Sets the script of an actor back to its beginning.
 * HOW: Marks the animation as ended, so that the script runs at once, and sets script position
 *      and wait counter to zero.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00425420 ff7 RestartActorScript */
void RestartActorScript(s16 idx)
{
    battleActorStates[idx].animationEnded = 1;
    battleActorStates[idx].scriptPosition = 0;
    battleActorStates[idx].scriptWait = 0;
}

/* WHAT IT DOES: Lets an animation or camera script stop the turn gauges, or lets them run
 *      again.
 * HOW: Sets or clears bit 0 of battleMessageFlags according to the first of the script
 *      switches.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00425458 ff7 UpdateScriptGaugeHold */
void UpdateScriptGaugeHold(void)
{
    if (scriptSwitches[0])
        battleMessageFlags = battleMessageFlags | 1;
    else
        battleMessageFlags = battleMessageFlags & ~1;
}

/* WHAT IT DOES: Gives an actor a scale of its own, set to the normal size in all three
 *      directions.
 * HOW: The three parts are set to 0x1000, which is 1, and flag 0x20 of its look says that they
 *      are used. An effect such as a death changes them afterwards.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00425598 ff7 ResetActorOwnScale */
void ResetActorOwnScale(s16 idx)
{
    actorLooks[idx].scaleZ = 0x1000;
    actorLooks[idx].scaleY = 0x1000;
    actorLooks[idx].scaleX = 0x1000;
    actorLooks[idx].flags = actorLooks[idx].flags | 0x20;
}

/* WHAT IT DOES: Puts an actor back on the place where it stands when it does nothing.
 * HOW: Copies x, y and z of its start place.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00425089 ff7 ReturnActorToStartPlace */
void ReturnActorToStartPlace(s8 idx)
{
    battleActorStates[idx].x = actorStartPlaces[idx].x;
    battleActorStates[idx].y = actorStartPlaces[idx].y;
    battleActorStates[idx].z = actorStartPlaces[idx].z;
}

/* WHAT IT DOES: Always gives 1.
 * HOW: A test with nothing left in it. Nothing calls it.
 * Entry: nothing.
 * Exit: 1. */
/* @implements 0x0041FA85 ff7 AlwaysTrueForBattle */
u8 AlwaysTrueForBattle(void)
{
    return 1;
}

/* WHAT IT DOES: Looks whether the thread that loads the pictures of an effect has ended.
 * HOW: Hands on to the routine that frees the thread and clears effectLoadRunning when it is
 *      done. It is called at many places of a frame.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0042798E ff7 CheckEffectThread */
void CheckEffectThread(void)
{
    CheckEffectLoadThread();
}

/* WHAT IT DOES: Frees the record of the thread that has loaded the pictures of an effect.
 * HOW: Clears the pointer to it, so that the next effect can start its own.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0042787B ff7 FreeEffectThread */
void FreeEffectThread(void)
{
    FreeThreadRecord(effectLoadThread);
    effectLoadThread = 0;
}

/* WHAT IT DOES: Waits until the thread that loads the pictures of an effect has ended.
 * HOW: Asks again and again without a pause. It is used when the battle is left.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00427971 ff7 WaitForEffectThread */
void WaitForEffectThread(void)
{
    int t;
    while ((t = (int)effectLoadThread) != 0)
        CheckEffectLoadThread();
}

/* WHAT IT DOES: Clears the four marks that hold the animation of an actor.
 * HOW: One is for an actor that is stopped; the other three hold the summoner in the last frame
 *      while the summon is still being loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041F9E0 ff7 ClearAnimationHolds */
void ClearAnimationHolds(void)
{
    animationStandsStill = 0;
    summonLoadHold = 0;
    effectLoadActor = 0;
    effectStartWaits = 0;
}

/* WHAT IT DOES: Counts to eight and does nothing else.
 * HOW: The loop is all that is left of the routine. It is called for each party member when the
 *      models are set up.
 * Entry: the actor, which is not used.
 * Exit: nothing. */
/* @implements 0x00427998 ff7 CountToEightOnSetup */
void CountToEightOnSetup(u8 a)
{
    int i;
    for (i = 0; i < 8; i++) {}
}

/* WHAT IT DOES: Counts to eight and does nothing else.
 * HOW: The loop is all that is left of the routine. It is called when an actor turns into a
 *      frog or back.
 * Entry: the actor, which is not used.
 * Exit: nothing. */
/* @implements 0x004279BA ff7 CountToEightOnFrog */
void CountToEightOnFrog(u8 a)
{
    int i;
    for (i = 0; i < 8; i++) {}
}

/* WHAT IT DOES: Tells whether an animation of a party member is in the second list, which
 *      depends on the weapon.
 * HOW: True for the actors 0 to 2 and the animations 44 to 51.
 * Entry: the actor, the number of the animation.
 * Exit: 1 or 0. */
/* @implements 0x00424A8A ff7 IsWeaponSetAnimation */
int IsWeaponSetAnimation(int a, int b)
{
    int t;
    t = 0;
    if (a >= 0 && a < 3 && b >= 0x2c && b < 0x34)
        t = 1;
    return t;
}

/* WHAT IT DOES: Clears the movement of an actor's weapon.
 * HOW: Sets three numbers of its weapon record to zero. The first two parameters are not used.
 * Entry: two values that are not used, the actor.
 * Exit: nothing. */
/* @implements 0x0041FA50 ff7 ResetWeaponRootMotion */
void ResetWeaponRootMotion(int a, int b, s16 c)
{
    weaponRootMotions[c].weaponShiftZ = 0;
    weaponRootMotions[c].weaponShiftY = 0;
    weaponRootMotions[c].weaponShiftX = 0;
}

/* WHAT IT DOES: Shows a plain hit: a sound, the damage of the targets and a hit mark.
 * HOW: Plays sound 0x14 at the actor, starts the hits of all targets after one frame and puts
 *      hit mark 0x2C on the single target.
 * Entry: the mask of the targets, the actor at which the sound is heard.
 * Exit: nothing. */
/* @implements 0x004254EF ff7 StartPlainHit */
void StartPlainHit(int a1, s16 a2)
{
    PlayBattleSoundAtActor(0x14, a2, 0);
    StartHitMessages(a1, 1, 1);
    StartHitMark(singleTargetActor, 0x2c);
}

/* WHAT IT DOES: Starts loading the pictures of an effect in a second thread.
 * HOW: Before the last boss's Supernova the effect sheets and the parts 6 and 7 of the stage
 *      are freed to make room. After the start the thread is looked at once.
 * Entry: the routine that loads the pictures, or 0 for an effect without them.
 * Exit: nothing. */
/* @implements 0x00428417 ff7 StartEffectLoad */
void StartEffectLoad(int a)
{
    if (a != 0) {
        if (a == (int)LoadSuperNovaEffect) {
            FreeEffectSheets(battleResources);
            FreeStagePart(6, (int)battleResources->stageOrState);
            FreeStagePart(7, (int)battleResources->stageOrState);
        }
        StartEffectLoadThread(a);
        CheckEffectThread();
    }
}

/* WHAT IT DOES: Shows on a target that its defence has weakened a hit.
 * HOW: The target results mark two groups of targets, by the bits 0x20 and 0x10 of their flags.
 *      Each group has an effect of its own; the first comes before the second. Which defence
 *      each bit stands for is not known.
 * Entry: none; z of the running effect task is the target.
 * Exit: nothing. */
/* @implements 0x00425EAF ff7 StartTargetGuardEffect */
void StartTargetGuardEffect(void)
{
    if (magicBarrierTargets & (1 << effectTasks[currentEffectTask].z))
        StartMagicBarrierFlash(effectTasks[currentEffectTask].z);
    else if (barrierHalvedTargets & (1 << effectTasks[currentEffectTask].z))
        StartBarrierFlash(effectTasks[currentEffectTask].z);
}

/* WHAT IT DOES: Task that stops the camera scripts and ends at once.
 * HOW: The camera stays where it is until a script or a new action lets it go.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x004250EB ff7 HoldCameraScriptsTask */
void HoldCameraScriptsTask(void)
{
    cameraScriptsHeld = 1;
    drawTasks[currentDrawTask].state = -1;
}

/* WHAT IT DOES: Task that shows the light around the acting actor before a command such as
 *      steal, with its sound.
 * HOW: The task holds the number of the sound and the kind of light, 0 to 3. It ends at once.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x00425490 ff7 StartCommandAuraTask */
void StartCommandAuraTask(void)
{
    PlayBattleSoundAtActor(drawTasks[currentDrawTask].framesLeft, actingActor, 0);
    StartLimitAura(actingActor, drawTasks[currentDrawTask].frame);
    drawTasks[currentDrawTask].state = -1;
}

/* WHAT IT DOES: Task that brightens the whole screen after some frames.
 * HOW: Counts down; at zero it adds a near white (0xFA in each colour) for one frame and ends.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x00425527 ff7 FlashScreenTask */
void FlashScreenTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        battlePacketPointer = AddScreenColour(0xfa, 0xfa, 0xfa);
        drawTasks[currentDrawTask].state = -1;
    } else {
        drawTasks[currentDrawTask].framesLeft -= 1;
    }
}

/* WHAT IT DOES: Task that moves an actor up or down.
 * HOW: Adds the same step to its height in every frame until the frames are used up.
 * Entry: none; works on the running actor task.
 * Exit: nothing. */
/* @implements 0x00426761 ff7 MoveActorHeightTask */
void MoveActorHeightTask(void)
{
    if (actorTasks[currentActorTask].framesLeft == 0) {
        actorTasks[currentActorTask].state = -1;
    } else {
        *battleWorkD = actorTasks[currentActorTask].actor;
        battleActorStates[*battleWorkD].y += actorTasks[currentActorTask].otherActor;
        actorTasks[currentActorTask].framesLeft -= 1;
    }
}

/* WHAT IT DOES: Task that fades out the music after some frames.
 * HOW: Counts down; at zero it ends and gives sound command 193 with the value 300. Its goal
 *      for the volume is 0, so the music fades out.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x00427A61 ff7 FadeMusicAfterDelayTask */
void FadeMusicAfterDelayTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        drawTasks[currentDrawTask].state = -1;
        FadeOutBattleMusic();
    } else {
        drawTasks[currentDrawTask].framesLeft -= 1;
    }
}

/* WHAT IT DOES: Task that starts the effect of an actor's action after some frames.
 * HOW: Counts down. At zero it waits, when it must, until the pictures of the effect are
 *      loaded; then it starts the effect and ends.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x00427721 ff7 StartActionEffectTask */
void StartActionEffectTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        if (effectLoadRunning == 0) {
            StartActionEffect((s8)drawTasks[currentDrawTask].actor);
            drawTasks[currentDrawTask].state = -1;
        }
    } else {
        drawTasks[currentDrawTask].framesLeft -= 1;
    }
}

/* WHAT IT DOES: Task that plays a sound at the acting actor after some frames.
 * HOW: Counts down; at zero it plays the sound and ends.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x004276A7 ff7 PlaySoundAfterDelayTask */
void PlaySoundAfterDelayTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        PlayBattleSoundAtActor(drawTasks[currentDrawTask].actor, actingActor, 0);
        drawTasks[currentDrawTask].state = -1;
    } else {
        drawTasks[currentDrawTask].framesLeft -= 1;
    }
}

/* WHAT IT DOES: Task that puts a hit mark on an actor after some frames.
 * HOW: Counts down; at zero it starts the mark and ends.
 * Entry: none; works on the running draw task.
 * Exit: nothing. */
/* @implements 0x00427626 ff7 StartHitMarkAfterDelayTask */
void StartHitMarkAfterDelayTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        StartHitMark(drawTasks[currentDrawTask].valueA, drawTasks[currentDrawTask].actor);
        drawTasks[currentDrawTask].state = -1;
    } else {
        drawTasks[currentDrawTask].framesLeft -= 1;
    }
}

/* WHAT IT DOES: Task that turns an actor about its upright axis.
 * HOW: Adds the same step in every frame until the frames are used up. The actor is put in
 *      battleWorkD, also in the last call.
 * Entry: none; works on the running actor task.
 * Exit: nothing. */
/* @implements 0x00426809 ff7 TurnActorTask */
void TurnActorTask(void)
{
    *battleWorkD = actorTasks[currentActorTask].actor;
    if (actorTasks[currentActorTask].framesLeft == 0) {
        actorTasks[currentActorTask].state = -1;
    } else {
        battleActorStates[*battleWorkD].turnY += actorTasks[currentActorTask].stepZ;
        actorTasks[currentActorTask].framesLeft -= 1;
    }
}

/* WHAT IT DOES: Reads a number of two bytes from the animation script of an actor.
 * HOW: The low byte comes first. The script position moves on by two.
 * Entry: the actor, its script.
 * Exit: the number with its sign. */
/* @implements 0x00424ECF ff7 ReadScriptWord */
s16 ReadScriptWord(s16 idx, u8 *script)
{
    int lo;
    int hi;
    lo = script[battleActorStates[idx].scriptPosition];
    battleActorStates[idx].scriptPosition++;
    hi = script[battleActorStates[idx].scriptPosition];
    battleActorStates[idx].scriptPosition++;
    return (s16)((hi << 8) + lo);
}

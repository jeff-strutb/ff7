/* The scripts that move the units of a battle: one byte says what to do, and more bytes or words may follow it. */
#include "battle_effects.h"

#define PARTY_SCRIPTS 74
#define UNITS 10
#define SCRIPT_CHANGE 0xC0
#define LABEL_A 0xC9                    /* where jumps in a script end */
#define LABEL_PARTY 0xCD
#define LABEL_SMALL 0xB2
#define HALF_TURN 0x800
#define weaponModel unk408[9]           /* Member 0x411  low half: the weapon; high half: the model that goes with it */

/* What the script that runs keeps in fast RAM. */
typedef struct {
    u8 running;                         /* 0x00  0: this picture's part of the script is done */
    u8 op;                              /* 0x01 */
    u8 *script;                         /* 0x04 */
    s16 direction;                      /* 0x08 */
    s16 number;                         /* 0x0A */
    s16 height;                         /* 0x0C */
    s16 other;                          /* 0x0E */
    s16 frames;                         /* 0x10 */
    s16 distance;                       /* 0x12 */
    u8 task;                            /* 0x14 */
    u8 colour;                          /* 0x15 */
    SVECTOR place;                      /* 0x16 */
} ScriptWork;

/* The model of a unit, once it is loaded. */
typedef struct {
    ModelFile *file;                    /* 0x0 */
} LoadedModel;

/* A number that waits to be shown over a unit. */
typedef struct {
    s16 amount;                         /* 0x0 */
    s16 flags;                          /* 0x2 */
    s16 hpLeft;                         /* 0x4 */
    s16 mpLeft;                         /* 0x6 */
    s16 sound;                          /* 0x8 */
    s16 eventNumber;                    /* 0xA */
} PendingHit;

/* An enemy as the pictures use it. */
typedef struct {
    s16 modelSlot;                      /* 0x0 */
    s16 x, y, z;                        /* 0x2 */
    s32 startFlags;                     /* 0x8 */
} EnemyModel;

/* The unit whose script runs. */
#define ACT battleModels[unit]
#define LOOK actorLooks[unit]
#define WEAPON actor_weapons[unit]
#define NEXT_BYTE work->script[battleModels[unit].scriptPlace++]
#define NEXT_WORD ReadScriptWord(unit, work->script)

extern u16 sound_command;
extern s32 sound_first_value[];
extern s32 sound_second_value;
extern u8 takeHitScript[];
extern u8 dieAtOnceScript[];
extern u8 turnHomeScript[];
extern u8 emptyScriptA[];
extern u8 emptyScriptB[];
extern u8 fadeInScript[];
extern u8 effectOnlyScript[];
extern u8 stepToBackRowScript[];
extern u8 stepToFrontRowScript[];
extern u8 approachWithAuraScriptA[];
extern u8 approachWithAuraScriptB[];
extern u8 approachWithAuraScriptC[];
extern u8 standWithAuraScript[];
extern u8 runSoundPlayed;
extern s32 formFiles[];                /* for each file its place on the disc and its size */
extern s16 gunFlashDistances[];
extern EnemyModel picture_enemies[];
extern u8 actorFadeFrames;
extern LoadedModel loadedModels[];
extern u8 oneHitOfSeveral;
extern u8 hitTaskSilent;
extern u16 first_enemy_kept_palettes[][16];
extern u8 attackedActor;
extern PendingHit pendingHits[];
extern u8 shownFormation;
extern u8 singleTargetActor;
extern u8 fallen_actor;
extern u8 idleStartSkip;
extern u8 cinematicEffectActive;
extern u8 hitSourceActor;
extern u8 severalTargets;
extern u8 partyModelMemory[][0xF000];
extern u8 battleFrameCounter;
extern u8 turnMarkerHideUsed;
extern u8 effectLoadRunning;
extern u8 camera_scripts_halted;
extern u8 animRecordPlace;
extern s16 deathTargets;
extern s16 effect_task_count;
extern u8 keepAttackerTurned;
extern u8 turnMarkerHidden;
extern u8 actorIdleAnimations[];
extern u8 fixedCameraNumber;
extern u8 openingMovement;
extern u8 actorMoveDelay;
extern u8 script_switches[];

extern Member *GetMemberBattleRecord(s32 member);
extern void DiscReadPacked(s32 sector, s32 size, void *to, Task done);
extern void ReadMemberWeaponModel(s32 member);
extern void FinishPartyModel(s32 member);
extern s16 FindActionTarget(s32 unit);
extern void StartRecordCamera(void);
extern void ResetBattleSoundVolume(void);
extern void PlayBattleSoundAtActor(s32 sound, s32 unit, s32 side);
extern void FadeToBlackTask(void);
extern void VanishScatterTask(void);
extern void ActorMovementStep(s16 unit, s32 **parts, ModelFile *model);
extern s16 ReadScriptWord(s16 unit, u8 *script);
extern void PlaceActorBeforeTarget(u8 unit, u8 target, s16 distance, s16 height);
extern void ReturnActorToStartPlace(u8 unit);
extern void HoldCameraScriptsTask(void);
extern void StartActorMoveToTarget(s16 unit, u8 *script, s16 distance, Task task, s16 frames, SVECTOR *place);
extern void RestartActorScript(s16 unit);
extern void UpdateScriptGaugeHold(void);
extern void StartCommandAuraTask(void);
extern void FlashScreenTask(void);
extern void ResetActorOwnScale(s16 unit);
extern void StartActorVanish(s16 unit, u8 first, u8 second);
extern void StartActorDeathVanish(s16 unit, s32 kind);
extern void ScrollActorTextureTask(void);
extern void ShowHitNumberTask(void);
extern void RaiseActorTask(void);
extern void TurnActorTask(void);
extern void SlideActorTask(void);
extern void MoveActorTask(void);
extern void StartActorReturn(s16 unit, s16 first, s16 second);
extern void HopActorTask(void);
extern void RiseThenMoveActorTask(void);
extern void MoveThenDropActorTask(void);
extern void StartHitMarkAfterDelayTask(void);
extern void PlaySoundAfterDelayTask(void);
extern void StartActionEffectTask(void);
extern void ShowActionNameTask(void);
extern void StartItemEffect(u8 unit);
extern void StartActionEffect(u8 unit);
extern void PreloadActionEffect(u8 unit);
extern void StartFootDust(s16 unit);
extern void StartActorDustPuff(s16 unit, SVECTOR *place, s16 first, s16 second, s16 third);
extern void StartHitMessages(s16 targets, s32 kind, s32 count);
extern void StartHitListMessages(s32 first, s32 second);
extern void StartWeaponTrail(Node *node, s32 length, s32 colour, s32 frames, s32 kind);
extern void StartMachineGun(u8 target, s16 unit, Node *node, s16 distance, s16 first, s16 second);
extern void StartFirstMachineGun(u8 target, s16 unit, s16 first, s16 second);
extern void StartSecondMachineGun(u8 target, s16 unit, s16 first, s16 second);

/* The routines of an effect that a script can call by number. */
extern void StartBeatRush(s16 targets, u8 unit);
extern void StartSomersault(s16 targets, u8 unit);
extern void StartWaterkick(s16 targets, u8 unit);
extern void StartMeteodrive(s16 targets, u8 unit);
extern void StartDolphinBlow(s16 targets, u8 unit);
extern void StartMeteorStrike(s16 targets, u8 unit);
extern void StartFinalHeaven(s16 targets, u8 unit);

/*
 * @routine battle 800C7C4C RunActorScript
 * WHAT IT DOES: Runs a unit's animation script for one picture, and then moves its parts.
 * HOW: Bytes from 0x8E on are orders and are carried out one after the other. Any other byte is an animation: it starts,
 *      and the script rests until that animation is over. An order that has to wait steps back, so that it is read again
 *      in the next picture. How fast the parts move goes by the unit's states, but only while it stands idle.
 * Entry: the unit, the scripts of its model, the model's parts, the model. Exit: nothing.
 */
void RunActorScript(s16 unit, u8 **scripts, s32 **parts, ModelFile *model)
{
    ScriptWork *work = (ScriptWork *)0x1F800020;
    ModelHeader *header;
    s32 value;
    s32 i;

    work->running = 1;
    work->script = scripts[ACT.actionScript];
    /* From 0x2E on the scripts stand in this program and not in the model. */
    switch (ACT.actionScript) {
    case 0x2E:
        work->script = takeHitScript;
        break;
    case 0x2F:
        work->script = dieAtOnceScript;
        break;
    case 0x30:
        work->script = turnHomeScript;
        break;
    case 0x31:
        work->script = stepToBackRowScript;
        break;
    case 0x32:
        work->script = stepToFrontRowScript;
        break;
    case 0x34:
        work->script = effectOnlyScript;
        break;
    case 0x35:
        work->script = standWithAuraScript;
        break;
    case 0x36:
        work->script = approachWithAuraScriptC;
        break;
    case 0x37:
        work->script = approachWithAuraScriptB;
        break;
    case 0x38:
        work->script = approachWithAuraScriptA;
        break;
    case 0x39:
        ACT.displayFlags |= SHOW_IN_USE;
        work->script = fadeInScript;
        break;
    case 0x3A:
        work->script = emptyScriptA;
        break;
    case 0x3B:
        work->script = emptyScriptB;
        break;
    }
    if (ACT.requestFlags & ASK_RESTART) {
        RestartActorScript(unit);
        ACT.requestFlags &= ~ASK_RESTART;
    }
    if (ACT.scriptActive != 0) {
        while (work->running != 0) {
            work->op = NEXT_BYTE;
            switch (work->op) {
            case 0xFE: /* when it does not wait and the next byte says so: back to the idle script */
                if (ACT.scriptWait == 0) {
                    work->op = work->script[ACT.scriptPlace];
                    if (work->op == SCRIPT_CHANGE) {
                        ACT.scriptPlace = 0;
                        WEAPON.animationPlace = 0;
                        LOOK.framesPlayed = 0;
                        (battleModels + unit)->animationPlace = 0;
                        ACT.scriptWait = 0;
                        ACT.animation = work->script[0];
                        ACT.actionScript = actorIdleAnimations[unit];
                        work->script = scripts[ACT.actionScript];
                        RestartActorScript(unit);
                    }
                }
                break;
            case 0x91: /* starts FlashScreenTask for a number of pictures */
                WORK_A = NEXT_BYTE;
                work->task = StartDrawTask(FlashScreenTask);
                drawTasks[work->task].framesLeft = WORK_A;
                break;
            case 0x9C: /* the sounds get their full volume back */
                ResetBattleSoundVolume();
                break;
            case 0xF8: /* lets one of the model's textures run */
                WORK_A = NEXT_BYTE;
                work->number = StartDrawTask(ScrollActorTextureTask);
                if (unit < FIRST_ENEMY) {
                    WORK_C = unit;
                    header = loadedModels[unit].file->header;
                } else {
                    value = picture_enemies[unit - FIRST_ENEMY].modelSlot;
                    WORK_C = value;
                    header = loadedModels[value].file->header;
                }
                drawTasks[work->number].unit = header->textures[WORK_A];
                drawTasks[work->number].actor = unit;
                drawTasks[work->number].valueD = 0;
                drawTasks[work->number].framesLeft = 0;
                LOOK.textureScrollRun++;
                drawTasks[work->number].frame = LOOK.textureScrollRun;
                break;
            case 0xA9: /* an animation that starts somewhere in its first 16 pictures */
                ACT.scriptPlace++;
                ACT.animation = NEXT_BYTE;
                ACT.animationPlace = 0;
                LOOK.framesPlayed = 0;
                WEAPON.animationPlace = 0;
                idleStartSkip += 3;
                WORK_A = idleStartSkip & 0xF;
                for (i = 0; i < WORK_A; i++) {
                    LOOK.framesPlayed++;
                    ActorMovementStep(unit, parts, model);
                }
                work->running = 0;
                break;
            case 0x8F: /* shows the mark over the unit whose turn it is */
                turnMarkerHidden = 0;
                break;
            case 0x8E: /* hides that mark, once */
                if (turnMarkerHideUsed == 0) {
                    turnMarkerHidden = 1;
                    turnMarkerHideUsed = 1;
                }
                break;
            case 0x92: /* the effect has the picture for itself */
                cinematicEffectActive = 1;
                break;
            case 0x93: /* the fade to white */
                StartDrawTask(FadeToBlackTask);
                break;
            case 0xB9: /* the camera changes over to another script */
                openingMovement = NEXT_BYTE;
                animRecords[animRecordPlace].camera = -2;
                StartRecordCamera();
                break;
            case 0xBC: /* chooses one of the fixed cameras */
                fixedCameraNumber = NEXT_BYTE;
                break;
            case 0xFD: /* puts the unit on a place */
                ACT.root.place.vx = NEXT_WORD;
                ACT.root.place.vy = NEXT_WORD;
                ACT.root.place.vz = NEXT_WORD;
                break;
            case 0x94: /* a task from one value to another in a number of pictures */
                WORK_A = NEXT_WORD;
                WORK_B = NEXT_WORD;
                WORK_C = NEXT_BYTE;
                work->task = StartActorTask(TurnActorTask);
                actorTasks[work->task].actor = unit;
                actorTasks[work->task].from = WORK_A;
                actorTasks[work->task].to = WORK_B;
                actorTasks[work->task].step = (WORK_B - WORK_A) / WORK_C;
                actorTasks[work->task].framesLeft = WORK_C;
                break;
            case 0xBA: /* turns by an angle; the next lines take that back */
                ACT.root.turn.vy = ACT.homeFacing;
                ACT.root.turn.vy += NEXT_WORD;
            case 0xB4: /* faces the way that goes with the kind of attack */
                switch (shownFormation) {
                case 2:
                    ACT.homeFacing = HALF_TURN;
                    break;
                case 4:
                    ACT.homeFacing = 0;
                    break;
                }
                ACT.root.turn.vy = ACT.homeFacing;
                break;
            case 0x95: /* the same for the party alone */
                if (shownFormation == 2 && unit < FIRST_ENEMY) {
                    ACT.homeFacing = HALF_TURN;
                }
                ACT.root.turn.vy = ACT.homeFacing;
                break;
            case 0xE5: /* faces the other side of the attack */
                switch (shownFormation) {
                case 4:
                    if (unit < FIRST_ENEMY && (unit != singleTargetActor || unit != actingActor) && severalTargets == 0) {
                        if (unit == actingActor) {
                            if (battleModels[singleTargetActor].homeFacing == 0) {
                                ACT.homeFacing = HALF_TURN;
                            } else {
                                ACT.homeFacing = 0;
                            }
                        } else {
                            if (battleModels[actingActor].homeFacing == 0) {
                                ACT.homeFacing = HALF_TURN;
                            } else {
                                ACT.homeFacing = 0;
                            }
                        }
                    }
                    break;
                case 3:
                case 5:
                case 6:
                    if (unit >= FIRST_ENEMY) {
                        if (unit == actingActor) {
                            if (battleModels[singleTargetActor].homeFacing == 0) {
                                ACT.homeFacing = HALF_TURN;
                            } else {
                                ACT.homeFacing = 0;
                            }
                        } else {
                            if (battleModels[actingActor].homeFacing == 0) {
                                ACT.homeFacing = HALF_TURN;
                            } else {
                                ACT.homeFacing = 0;
                            }
                        }
                    }
                    break;
                case 1:
                    if (unit >= FIRST_ENEMY) {
                        ACT.homeFacing = HALF_TURN;
                    }
                    break;
                case 2:
                    if (unit < FIRST_ENEMY) {
                        ACT.homeFacing = HALF_TURN;
                    }
                    break;
                }
                ACT.root.turn.vy = ACT.homeFacing;
                break;
            case 0xC7: /* starts a script of an enemy that belongs to this one */
                work->other = unit + NEXT_WORD;
                work->frames = NEXT_BYTE;
                if (work->other < UNITS && work->other >= FIRST_ENEMY) {
                    if (!(LOOK.flags & LOOK_GIVEN_SCRIPT)) {
                        if (battleModels[work->other].displayFlags & SHOW_IN_USE) {
                            battleModels[work->other].root.turn.vy = battleModels[work->other].homeFacing = ACT.homeFacing;
                            battleModels[work->other].actionScript = work->frames;
                            battleModels[work->other].requestFlags |= ASK_RESTART;
                            battleModels[work->other].scriptIdle = 0;
                            actorLooks[work->other].flags |= LOOK_GIVEN_SCRIPT;
                        }
                    } else if (LOOK.flags & LOOK_REACTS) {
                        if (severalTargets == 0 || fallen_actor == unit) {
                            if (battleModels[work->other].displayFlags & SHOW_IN_USE) {
                                battleModels[work->other].actionScript = work->frames;
                                battleModels[work->other].requestFlags |= ASK_RESTART;
                                battleModels[work->other].scriptIdle = 0;
                                actorLooks[work->other].flags |= LOOK_GIVEN_SCRIPT;
                            }
                        }
                    }
                }
                break;
            case 0xF9: /* faces the way it stands when nothing happens */
                ACT.root.turn.vy = ACT.homeFacing;
                break;
            case 0xE3: /* the acting unit stays where it stands */
                actorStartPlaces[actingActor].x = battleModels[actingActor].root.place.vx;
                actorStartPlaces[actingActor].z = battleModels[actingActor].root.place.vz;
                break;
            case 0xD4: /* moves a distance in a number of pictures */
                work->distance = NEXT_WORD;
                work->frames = NEXT_BYTE;
                WORK_A = work->distance / work->frames;
                work->task = StartActorTask(RaiseActorTask);
                actorTasks[work->task].actor = unit;
                actorTasks[work->task].from = WORK_A;
                actorTasks[work->task].framesLeft = work->frames;
                break;
            case 0xDF: /* turns to the middle of everybody aimed at */
                GetTargetsCentre(actionTargets, &work->place);
                ACT.root.turn.vy = ratan2(work->place.vx - ACT.root.place.vx,
                                          work->place.vz - ACT.root.place.vz) + HALF_TURN;
                break;
            case 0xFC: /* turns to the target, and keeps which way it has to turn itself */
                if (severalTargets != 0) {
                    switch (shownFormation) {
                    case 3:
                    case 5:
                    case 6:
                    case 7:
                        for (i = FIRST_ENEMY; i < UNITS; i++) {
                            if (ACT.homeFacing == 0) {
                                battleModels[i].homeFacing = HALF_TURN;
                            } else {
                                battleModels[i].homeFacing = 0;
                            }
                        }
                        break;
                    case 4:
                        if (battleSetup.targetGroups[0] & actionTargets) {
                            ACT.root.turn.vy = 0;
                        }
                        if (battleSetup.targetGroups[2] & actionTargets) {
                            ACT.root.turn.vy = HALF_TURN;
                        }
                        break;
                    }
                } else if ((ACT.actionIndex != 21 || ACT.actionKind != 13) && actingActor != attackedActor) {
                    ACT.root.turn.vy = ratan2(battleModels[attackedActor].root.place.vx - ACT.root.place.vx,
                                              battleModels[attackedActor].root.place.vz - ACT.root.place.vz) + HALF_TURN;
                    actorLooks[attackedActor].restTurn = ratan2(battleModels[attackedActor].root.place.vx - ACT.root.place.vx,
                                                             battleModels[attackedActor].root.place.vz - ACT.root.place.vz);
                }
                break;
            case 0x9A:
            case 0xFB: /* goes in front of the target at once, at a distance and a height */
                work->distance = NEXT_WORD;
                work->height = NEXT_WORD;
                work->direction = 0x1000 - (actorLooks[attackedActor].restTurn + HALF_TURN);
                work->number = (work->distance * ACT.scale >> 12) +
                               (battleModels[attackedActor].bodyRadius * battleModels[attackedActor].scale >> 12);
                ACT.root.place.vx = battleModels[attackedActor].root.place.vx - (rsin(work->direction) * work->number >> 12);
                ACT.root.place.vz = battleModels[attackedActor].root.place.vz + (rcos(work->direction) * work->number >> 12);
                ACT.root.place.vy = work->height;
                break;
            case 0xA8:
                WORK_A = NEXT_BYTE;
                WORK_B = NEXT_BYTE;
                StartActorReturn(unit, WORK_B, WORK_A);
                break;
            case 0xE9: /* jumps to the target */
                work->distance = NEXT_WORD;
                work->frames = NEXT_BYTE;
                WORK_A = LOOK.jumpHeight;
                StartActorMoveToTarget(unit, work->script, work->distance, MoveActorTask, work->frames,
                              &battleModels[attackedActor].root.place);
                break;
            case 0x99: /* the same with a height and a wait, or to the middle of all targets */
                actorMoveDelay = NEXT_BYTE;
                work->distance = NEXT_WORD;
                WORK_A = NEXT_WORD;
                work->frames = NEXT_BYTE;
                if (severalTargets == 0) {
                    StartActorMoveToTarget(unit, work->script, work->distance, MoveActorTask, work->frames,
                                  &battleModels[attackedActor].root.place);
                } else {
                    GetTargetsCentre(actionTargets, &work->place);
                    StartActorMoveToTarget(unit, work->script, work->distance, MoveActorTask, work->frames, &work->place);
                }
                break;
            case 0xD1: /* the same without the wait */
                work->distance = NEXT_WORD;
                WORK_A = NEXT_WORD;
                work->frames = NEXT_BYTE;
                if (severalTargets == 0) {
                    StartActorMoveToTarget(unit, work->script, work->distance, MoveActorTask, work->frames,
                                  &battleModels[attackedActor].root.place);
                } else {
                    GetTargetsCentre(actionTargets, &work->place);
                    StartActorMoveToTarget(unit, work->script, work->distance, MoveActorTask, work->frames, &work->place);
                }
                break;
            case 0xC8: /* moves by steps for a number of pictures */
                WORK_A = NEXT_WORD;
                WORK_B = NEXT_WORD;
                WORK_C = NEXT_BYTE;
                WORK_D = StartActorTask(SlideActorTask);
                actorTasks[WORK_D].actor = unit;
                actorTasks[WORK_D].from = WORK_A;
                actorTasks[WORK_D].to = WORK_B;
                actorTasks[WORK_D].framesLeft = WORK_C;
                break;
            case 0xC3: /* the unit scatters */
                ACT.scriptIdle = 1;
                ResetActorOwnScale(unit);
                work->task = StartActorTask(VanishScatterTask);
                actorTasks[work->task].actor = unit;
                actorTasks[work->task].from = 0;
                actorTasks[work->task].value0 = 1;
                break;
            case 0xB8: /* the unit is gone */
                ACT.displayFlags &= ~SHOW_IN_USE;
                ACT.displayFlags |= SHOW_HIDDEN;
                break;
            case 0xB7:
                StartActorDeathVanish(unit, 1);
                break;
            case 0xC4: /* runs forward, as its side stands, with a sound the first time */
                if (runSoundPlayed == 0) {
                    PlayBattleSoundAtActor(389, -1, 64);
                    runSoundPlayed = 1;
                }
                WORK_B = NEXT_WORD;
                WORK_C = NEXT_BYTE;
                WORK_D = StartActorTask(SlideActorTask);
                actorTasks[WORK_D].actor = unit;
                actorTasks[WORK_D].from = 0;
                actorTasks[WORK_D].framesLeft = WORK_C;
                switch (shownFormation) {
                case 0:
                case 1:
                case 8:
                    WORK_E = WORK_B;
                    break;
                case 2:
                    WORK_E = -WORK_B;
                    break;
                case 3:
                case 5:
                case 6:
                case 7:
                    if (ACT.homeFacing == 0) {
                        WORK_E = WORK_B;
                    } else {
                        WORK_E = -WORK_B;
                    }
                    break;
                case 4:
                    if (battleSetup.targetGroup != 0) {
                        ACT.root.turn.vy = 0;
                        WORK_E = WORK_B;
                    } else {
                        ACT.root.turn.vy = HALF_TURN;
                        WORK_E = -WORK_B;
                    }
                    break;
                }
                actorTasks[WORK_D].to = WORK_E;
                break;
            case 0xBD: /* the acting unit goes to its target and stays turned */
                keepAttackerTurned = 1;
                work->distance = NEXT_WORD;
                work->height = NEXT_WORD;
                PlaceActorBeforeTarget(unit, attackedActor, work->distance, work->height);
                break;
            case 0xA6: /* puts the covered unit back on its place */
                battleModels[hitSourceActor].root.place.vx = actorStartPlaces[hitSourceActor].x;
                battleModels[hitSourceActor].root.place.vy = actorStartPlaces[hitSourceActor].y;
                battleModels[hitSourceActor].root.place.vz = actorStartPlaces[hitSourceActor].z;
                break;
            case 0xAB: /* takes the place of a unit to cover it, and moves that one behind itself */
                WORK_A = NEXT_WORD;
                work->distance = 0;
                work->height = NEXT_WORD;
                ACT.root.place.vx = actorStartPlaces[hitSourceActor].x;
                ACT.root.place.vy = actorStartPlaces[hitSourceActor].y;
                ACT.root.place.vz = actorStartPlaces[hitSourceActor].z;
                ACT.root.turn.vy = battleModels[hitSourceActor].homeFacing;
                work->distance = WORK_A;
                work->height = 0;
                work->direction = 0x1000 - (battleModels[actingActor].root.turn.vy + HALF_TURN);
                work->number = (work->distance * battleModels[hitSourceActor].scale >> 12) + (ACT.bodyRadius * ACT.scale >> 12);
                battleModels[hitSourceActor].root.place.vx = ACT.root.place.vx - (rsin(work->direction) * work->number >> 12);
                battleModels[hitSourceActor].root.place.vz = ACT.root.place.vz + (rcos(work->direction) * work->number >> 12);
                battleModels[hitSourceActor].root.place.vy = work->height;
                break;
            case 0xCC: /* jumps beyond the middle of all targets */
                work->distance = 0;
                WORK_A = 0;
                work->frames = NEXT_BYTE;
                GetTargetsCentre(actionTargets, &work->place);
                work->place.vx *= 2;
                work->place.vz *= 2;
                StartActorMoveToTarget(unit, work->script, work->distance, MoveActorTask, work->frames, &work->place);
                break;
            case 0xA3: /* a command to the sound driver */
                value = NEXT_BYTE;
                sound_command = 164;
                sound_second_value = 0;
                sound_first_value[0] = value;
                RunSoundCommand();
                break;
            case 0xCB: /* a trail behind a part, or behind the whole unit, in a colour */
                WORK_A = NEXT_BYTE;
                WORK_B = NEXT_WORD;
                WORK_C = NEXT_BYTE;
                WORK_G = NEXT_BYTE;
                WORK_H = NEXT_BYTE;
                WORK_D = NEXT_BYTE;
                WORK_E = NEXT_BYTE;
                WORK_F = (WORK_C & 0xFF) << 10 | (WORK_G & 0xFF) << 5 | (WORK_H & 0xFF);
                if (WORK_A == 255) {
                    StartWeaponTrail(&ACT.root, WORK_B, WORK_F, WORK_D, WORK_E);
                } else {
                    StartWeaponTrail(&ACT.parts[WORK_A], WORK_B, WORK_F, WORK_D, WORK_E);
                }
                break;
            case 0xD5: /* a jump with two heights */
                work->distance = NEXT_WORD;
                WORK_B = NEXT_WORD;
                WORK_A = NEXT_WORD;
                WORK_C = NEXT_BYTE;
                WORK_D = NEXT_BYTE;
                work->frames = WORK_D;
                StartActorMoveToTarget(unit, work->script, work->distance, RiseThenMoveActorTask, work->frames,
                              &battleModels[attackedActor].root.place);
                break;
            case 0xCF: /* the same by another task */
                work->distance = NEXT_WORD;
                WORK_B = NEXT_WORD;
                WORK_A = NEXT_WORD;
                WORK_C = NEXT_BYTE;
                WORK_D = NEXT_BYTE;
                work->frames = WORK_D;
                StartActorMoveToTarget(unit, work->script, work->distance, MoveThenDropActorTask, work->frames,
                              &battleModels[attackedActor].root.place);
                break;
            case 0xE7: /* hides the unit or shows it */
                WORK_C = NEXT_BYTE;
                if (WORK_C == 0) {
                    ACT.displayFlags |= SHOW_HIDDEN;
                } else {
                    ACT.displayFlags &= ~SHOW_HIDDEN;
                }
                break;
            case 0xF5: /* an enemy takes another model */
                WORK_D = NEXT_BYTE;
                picture_enemies[unit - FIRST_ENEMY].modelSlot = WORK_D + 3;
                LoadEnemyActorData(unit);
                ACT.requestFlags |= ASK_RESTART;
                break;
            case 0xD0: /* a run to the target in 5 or 8 pictures */
                work->distance = NEXT_WORD;
                WORK_A = NEXT_BYTE;
                switch (WORK_A) {
                case 0:
                case 1:
                case 2:
                case 3:
                    work->frames = 5;
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                    work->frames = 8;
                    break;
                }
                if (severalTargets == 0) {
                    StartActorMoveToTarget(unit, work->script, work->distance, HopActorTask, work->frames,
                                  &battleModels[attackedActor].root.place);
                } else {
                    GetTargetsCentre(actionTargets, &work->place);
                    StartActorMoveToTarget(unit, work->script, work->distance, HopActorTask, work->frames, &work->place);
                }
                break;
            case 0xF3: /* waits until the pictures of F4 or C5 are over */
                if (ACT.scriptWait != 0) {
                    ACT.scriptWait--;
                    ACT.scriptPlace--;
                    work->running = 0;
                    return;
                }
                break;
            case 0xF4: /* sets how many pictures F3 waits */
                ACT.scriptWait = NEXT_BYTE;
                break;
            case 0xC5: /* F3 waits as long as a fade takes */
                ACT.scriptWait = actorFadeFrames;
                break;
            case 0xFA:
                ReturnActorToStartPlace(unit);
                break;
            case 0xC2: /* the target's hit is shown after a number of pictures */
                WORK_A = NEXT_BYTE;
                WORK_B = StartEffectTask(ShowHitNumberTask);
                effect_tasks[WORK_B].z = singleTargetActor;
                i = FindActionTarget(singleTargetActor);
                effect_tasks[WORK_B].valueA = pendingHits[i].amount;
                effect_tasks[WORK_B].stepY = pendingHits[i].flags;
                effect_tasks[WORK_B].y = pendingHits[i].sound;
                effect_tasks[WORK_B].eventNumber = pendingHits[i].eventNumber;
                effect_tasks[WORK_B].x = WORK_A;
                break;
            case 0xF7: /* the hits of all targets after a number of pictures */
                hitTaskSilent = 0;
                WORK_A = NEXT_BYTE;
                StartHitMessages(actionTargets, WORK_A, 1);
                break;
            case 0xA1:
                hitTaskSilent = 0;
                WORK_A = NEXT_BYTE;
                WORK_B = NEXT_BYTE;
                StartHitListMessages(WORK_A, WORK_B);
                break;
            case 0xBE: /* as F7, without the sound; character 2 leaves it out against a frog */
                hitTaskSilent = 1;
                WORK_A = NEXT_BYTE;
                if (shown_actors[actingActor].character != 2 || WORK_A != 8 ||
                    !(shown_actors[singleTargetActor].statuses & STATUS_FROG)) {
                    StartHitMessages(actionTargets, WORK_A, 1);
                }
                break;
            case 0xF6: /* StartActorDeathVanish if this hit has killed the unit */
                if (oneHitOfSeveral == 0) {
                    if (deathTargets & 1 << unit) {
                        StartActorDeathVanish(unit, 1);
                    }
                } else {
                    if (LOOK.flags & LOOK_LAST_HIT) {
                        StartActorDeathVanish(unit, 1);
                    }
                }
                break;
            case 0xCE: /* an enemy leaves out what stands before the byte 0xCD */
                if (unit >= FIRST_ENEMY) {
                    while (NEXT_BYTE != LABEL_PARTY) {
                    }
                }
                break;
            case 0xB3: /* a small unit leaves out what stands before the byte 0xB2 */
                if (LOOK.statuses & STATUS_SMALL) {
                    while (NEXT_BYTE != LABEL_SMALL) {
                    }
                }
                break;
            case 0xBF: /* sets one of the camera's values */
                WORK_A = NEXT_BYTE;
                WORK_B = NEXT_BYTE;
                script_switches[WORK_A] = WORK_B;
                UpdateScriptGaugeHold();
                break;
            case 0xC1: /* goes back to behind the byte 0xC9 */
                ACT.scriptPlace = 0;
                while (NEXT_BYTE != LABEL_A) {
                }
                break;
            case 0xCA: /* the same as long as the effect's file is being loaded */
                if (effectLoadRunning != 0) {
                    ACT.scriptPlace = 0;
                    while (NEXT_BYTE != LABEL_A) {
                    }
                }
                break;
            case 0xED: /* a long step forward */
                WORK_A = ACT.root.turn.vy;
                ACT.root.place.vx -= rsin(WORK_A) * 516 >> 12;
                ACT.root.place.vz -= rcos(WORK_A) * 516 >> 12;
                break;
            case 0xE4: /* a long step back */
                WORK_A = ACT.root.turn.vy + HALF_TURN;
                ACT.root.place.vx -= rsin(WORK_A) * 516 >> 12;
                ACT.root.place.vz -= rcos(WORK_A) * 516 >> 12;
                break;
            case 0xB1: /* a short step forward */
                WORK_A = ACT.root.turn.vy;
                ACT.root.place.vx -= rsin(WORK_A) * 258 >> 12;
                ACT.root.place.vz -= rcos(WORK_A) * 258 >> 12;
                break;
            case 0xB0: /* a short step back */
                WORK_A = ACT.root.turn.vy + HALF_TURN;
                ACT.root.place.vx -= rsin(WORK_A) * 258 >> 12;
                ACT.root.place.vz -= rcos(WORK_A) * 258 >> 12;
                break;
            case 0xD7: /* starts StartHitMarkAfterDelayTask */
                WORK_A = NEXT_BYTE;
                WORK_B = NEXT_BYTE;
                work->number = StartDrawTask(StartHitMarkAfterDelayTask);
                drawTasks[work->number].framesLeft = WORK_A;
                drawTasks[work->number].actor = WORK_B;
                drawTasks[work->number].valueA = unit;
                break;
            case 0xD8: /* starts PlaySoundAfterDelayTask */
                WORK_A = NEXT_BYTE;
                WORK_B = NEXT_WORD;
                work->number = StartDrawTask(PlaySoundAfterDelayTask);
                drawTasks[work->number].framesLeft = WORK_A;
                drawTasks[work->number].actor = WORK_B;
                break;
            case 0x9E: /* the script ends when all effect tasks have, for the attacker after the target */
                if (unit == singleTargetActor) {
                    if (effect_task_count == 0) {
                        ACT.scriptIdle = 1;
                        return;
                    }
                    ACT.scriptPlace--;
                    return;
                }
                if (battleModels[singleTargetActor].scriptIdle == 1 && effect_task_count == 0) {
                    ACT.scriptIdle = 1;
                    return;
                }
                ACT.scriptPlace--;
                return;
            case 0xEE:
            case 0xFF: /* the script ends, and the idle one begins */
                LOOK.flags &= ~LOOK_GIVEN_SCRIPT;
                ACT.scriptIdle = 1;
                LOOK.flags &= ~LOOK_REACTS;
                actorIdleAnimations[unit] = shown_actors[unit].idleAnimation;
                ACT.actionScript = actorIdleAnimations[unit];
                work->script = scripts[ACT.actionScript];
                RestartActorScript(unit);
                break;
            case 0xF1: /* the script ends and stays where it is */
                LOOK.flags &= ~LOOK_GIVEN_SCRIPT;
                ACT.scriptIdle = 1;
                LOOK.flags &= ~LOOK_REACTS;
                ACT.scriptPlace--;
                return;
            case 0xA0: /* hangs the target on one of this unit's parts, upside down */
                actorLooks[attackedActor].flags |= LOOK_HANGS_ON_UNIT;
                WORK_A = NEXT_BYTE;
                SetMatrixParent(&ACT.parts[WORK_A], &battleModels[attackedActor].root);
                battleModels[attackedActor].root.place.vx = battleModels[attackedActor].root.place.vy =
                    battleModels[attackedActor].root.place.vz = battleModels[attackedActor].root.turn.vx =
                    battleModels[attackedActor].root.turn.vy = 0;
                battleModels[attackedActor].root.turn.vz = HALF_TURN;
                battleModels[attackedActor].displayFlags |= SHOW_NO_SHADOW;
                break;
            case 0xAF: /* the same, upright */
                actorLooks[attackedActor].flags |= LOOK_HANGS_ON_UNIT;
                WORK_A = NEXT_BYTE;
                SetMatrixParent(&ACT.parts[WORK_A], &battleModels[attackedActor].root);
                battleModels[attackedActor].root.place.vx = battleModels[attackedActor].root.place.vy =
                    battleModels[attackedActor].root.place.vz = battleModels[attackedActor].root.turn.vx =
                    battleModels[attackedActor].root.turn.vy = battleModels[attackedActor].root.turn.vz = 0;
                battleModels[attackedActor].displayFlags |= SHOW_NO_SHADOW;
                break;
            case 0xAE: /* puts the target back on the stage */
                actorLooks[attackedActor].flags &= ~LOOK_HANGS_ON_UNIT;
                SetMatrixParent(&stagePartMatrices[0], &battleModels[attackedActor].root);
                battleModels[attackedActor].root.place.vx = actorStartPlaces[attackedActor].x;
                battleModels[attackedActor].root.place.vy = actorStartPlaces[attackedActor].y;
                battleModels[attackedActor].root.place.vz = actorStartPlaces[attackedActor].z;
                battleModels[attackedActor].root.turn.vx = battleModels[attackedActor].root.turn.vy =
                    battleModels[attackedActor].root.turn.vz = 0;
                battleModels[attackedActor].displayFlags &= ~SHOW_NO_SHADOW;
                break;
            case 0x9D: /* calls one of the first routines of the effect's file */
                WORK_A = NEXT_BYTE;
                switch (WORK_A) {
                case 0:
                    StartBeatRush(actionTargets, actingActor);
                    break;
                case 1:
                    StartSomersault(actionTargets, actingActor);
                    break;
                case 2:
                    StartWaterkick(actionTargets, actingActor);
                    break;
                case 3:
                    StartMeteodrive(actionTargets, actingActor);
                    break;
                case 4:
                    StartDolphinBlow(actionTargets, actingActor);
                    break;
                case 5:
                    StartMeteorStrike(actionTargets, actingActor);
                    break;
                case 6:
                    StartFinalHeaven(actionTargets, actingActor);
                    break;
                }
                break;
            case 0xDA: /* the action counts as a spell from here on */
                ACT.actionIndex = NEXT_BYTE;
                ACT.actionKind = 2;
                break;
            case 0x96: /* StartMachineGun at the end of the weapon */
                work->number = NEXT_BYTE;
                work->height = NEXT_BYTE;
                work->other = gunFlashDistances[GetMemberBattleRecord(unit)->weaponModel & 0xF];
                StartMachineGun(singleTargetActor, unit, WEAPON.parts, work->other, work->number, work->height);
                break;
            case 0xDC: /* sets one of the script's distances, by the unit's size */
                work->number = NEXT_BYTE;
                ACT.scriptSteps[work->number] = NEXT_WORD * ACT.scale >> 12;
                break;
            case 0xDE:
                work->number = NEXT_BYTE;
                work->height = NEXT_BYTE;
                StartFirstMachineGun(singleTargetActor, unit, work->number, work->height);
                break;
            case 0xDD:
                work->number = NEXT_BYTE;
                work->height = NEXT_BYTE;
                StartSecondMachineGun(singleTargetActor, unit, work->number, work->height);
                break;
            case 0xAD: /* StartMachineGun at one of the parts */
                work->frames = NEXT_BYTE;
                work->other = NEXT_WORD;
                work->number = NEXT_BYTE;
                work->height = NEXT_BYTE;
                StartMachineGun(singleTargetActor, unit, &ACT.parts[ACT.bones[work->frames]], work->other,
                              work->number, work->height);
                break;
            case 0xDB: /* StartMachineGun at a distance along the weapon */
                work->other = NEXT_WORD;
                work->number = NEXT_BYTE;
                work->height = NEXT_BYTE;
                StartMachineGun(singleTargetActor, unit, WEAPON.parts, work->other, work->number, work->height);
                break;
            case 0xF0: /* dust under the feet */
                StartFootDust(unit);
                break;
            case 0xB5: /* dust from a place */
                work->place.vx = NEXT_WORD;
                work->place.vy = NEXT_WORD;
                work->place.vz = NEXT_WORD;
                work->number = NEXT_BYTE;
                work->height = NEXT_WORD;
                work->other = NEXT_WORD;
                StartActorDustPuff(unit, &work->place, work->number, work->height, work->other);
                break;
            case 0xA4: /* starts StartCommandAuraTask, which loads a file; four of them follow */
                i = StartDrawTask(StartCommandAuraTask);
                drawTasks[i].frame = 2;
                drawTasks[i].framesLeft = 496;
                break;
            case 0xA5:
                i = StartDrawTask(StartCommandAuraTask);
                drawTasks[i].frame = 3;
                drawTasks[i].framesLeft = 489;
                break;
            case 0xE6:
                i = StartDrawTask(StartCommandAuraTask);
                drawTasks[i].frame = 0;
                drawTasks[i].framesLeft = 13;
                break;
            case 0xE0:
                i = StartDrawTask(StartCommandAuraTask);
                drawTasks[i].frame = 1;
                drawTasks[i].framesLeft = 36;
                break;
            case 0x90: /* changes one colour of the first enemy's palettes */
                work->colour = NEXT_BYTE;
                switch (unit) {
                case 6:
                    WORK_A = 0;
                    WORK_B = work->colour;
                    break;
                case 7:
                    WORK_A = 0;
                    WORK_B = work->colour + 8;
                    break;
                case 8:
                    WORK_A = 1;
                    WORK_B = work->colour;
                    break;
                case 9:
                    WORK_A = 1;
                    WORK_B = work->colour + 8;
                    break;
                }
                first_enemy_kept_palettes[WORK_A][WORK_B] = NEXT_WORD;
                break;
            case 0x9B: /* the attacker stays turned */
                keepAttackerTurned = 1;
                break;
            case 0x9F: /* the attacker may turn back */
                keepAttackerTurned = 0;
                break;
            case 0xC6: /* sets how many pictures a fade takes */
                actorFadeFrames = NEXT_BYTE;
                break;
            case 0xE2: /* the unit fades out */
                ACT.requestFlags |= ASK_FADE_OUT;
                break;
            case 0xE1: /* the unit fades in */
                ACT.requestFlags |= ASK_FADE_IN;
                break;
            case 0xE8:
                PreloadActionEffect(unit);
                break;
            case 0xAC: /* loads the file of a limit break that changes the unit's form */
                ACT.requestFlags |= ASK_STATUSES;
                LOOK.statuses = shown_actors[unit].statuses;
                ACT.root.turn.vy = ACT.homeFacing;
                work->number = NEXT_BYTE;
                if (work->number == 10) {
                    work->height = GetMemberBattleRecord(unit)->weaponModel & 0xF0;
                    switch (work->height) {
                    case 0x10:
                        work->other = 5;
                        break;
                    case 0x20:
                        work->other = 6;
                        break;
                    case 0:
                    default:
                        work->other = 4;
                        break;
                    }
                    DiscReadPacked(formFiles[work->other * 2], formFiles[work->other * 2 + 1], (void *)0x801B0000, NULL);
                } else {
                    DiscReadPacked(formFiles[work->number * 2], formFiles[work->number * 2 + 1], (void *)0x801B0000, NULL);
                }
                break;
            case 0xA2: /* takes the form that AC has loaded */
                work->other = NEXT_BYTE;
                (loadedModels + unit)->file = (ModelFile *)partyModelMemory[unit];
                FinishPartyModel(unit);
                ReadMemberWeaponModel(unit);
                (loadedModels + unit)->file->header = (ModelHeader *)
                    ((s32)(loadedModels + unit)->file->header + (s32)(loadedModels + unit)->file);
                header = (loadedModels + unit)->file->header;
                for (i = 0; i < PARTY_SCRIPTS; i++) {
                    header->scripts[i] += (s32)(loadedModels + unit)->file->header;
                }
                LoadPlayerActorData(unit);
                actorIdleAnimations[unit] = shown_actors[unit].idleAnimation = ACT.actionScript = work->other;
                ACT.requestFlags |= ASK_RESTART;
                ACT.requestFlags |= ASK_FADE_IN;
                ACT.displayFlags &= ~SHOW_HALTED;
                PlayBattleSoundAtActor(729, unit, 0);
                return;
            case 0xD6: /* starts StartActionEffectTask */
                work->number = NEXT_BYTE;
                work->height = StartDrawTask(StartActionEffectTask);
                drawTasks[work->height].actor = unit;
                drawTasks[work->height].framesLeft = work->number;
                break;
            case 0xEC: /* starts the action's effect when its file is there */
                if (effectLoadRunning == 0) {
                    StartActionEffect(unit);
                } else {
                    ACT.scriptPlace--;
                    work->running = 0;
                }
                break;
            case 0x97:
                WORK_A = NEXT_BYTE;
                WORK_B = NEXT_BYTE;
                StartActorVanish(unit, WORK_A, WORK_B);
                break;
            case 0x98: /* the action's name after a number of pictures */
                WORK_A = NEXT_BYTE;
                work->task = StartEffectTask(ShowActionNameTask);
                effect_tasks[work->task].x = GetMessageFrames();
                effect_tasks[work->task].y = WORK_A;
                break;
            case 0xEA: /* the action's name at once */
                work->task = StartEffectTask(ShowActionNameTask);
                effect_tasks[work->task].x = GetMessageFrames();
                effect_tasks[work->task].y = 0;
                break;
            case 0xEB: /* as EC, for the effect of an enemy */
                if (effectLoadRunning == 0) {
                    StartItemEffect(unit);
                } else {
                    ACT.scriptPlace--;
                    work->running = 0;
                }
                break;
            case 0xB2:
            case 0xC9:
            case 0xF2: /* labels */
                break;
            case 0xAA:
                camera_scripts_halted = 0;
                break;
            case 0xA7: /* an animation that goes on where the one before it was */
                ACT.animation = NEXT_BYTE;
                ACT.animationPlace = 0;
                WEAPON.animationPlace = 0;
                if (LOOK.framesPlayed != 0) {
                    for (i = 0; i < LOOK.framesPlayed; i++) {
                        ActorMovementStep(unit, parts, model);
                    }
                }
                work->running = 0;
                break;
            case 0xB6: /* the same with the task HoldCameraScriptsTask */
                StartDrawTask(HoldCameraScriptsTask);
                ACT.animation = NEXT_BYTE;
                ACT.animationPlace = 0;
                WEAPON.animationPlace = 0;
                if (LOOK.framesPlayed != 0) {
                    for (i = 0; i < LOOK.framesPlayed; i++) {
                        ActorMovementStep(unit, parts, model);
                    }
                }
                work->running = 0;
                break;
            default: /* an animation */
                ACT.animation = work->op;
                ACT.animationPlace = 0;
                LOOK.framesPlayed = 0;
                WEAPON.animationPlace = 0;
                work->running = 0;
                break;
            }
        }
    }
    if (LOOK.flags & LOOK_PARTS_STILL) {
        return;
    }
    LOOK.framesPlayed++;
    if (ACT.actionScript != actorIdleAnimations[unit]) {
        ActorMovementStep(unit, parts, model);
    } else {
        switch (LOOK.speedState) {
        case SPEED_NORMAL:
        default:
            ActorMovementStep(unit, parts, model);
            break;
        case SPEED_FAST:
            ActorMovementStep(unit, parts, model);
            ActorMovementStep(unit, parts, model);
            break;
        case SPEED_SLOW:
            if (battleFrameCounter & 1) {
                ActorMovementStep(unit, parts, model);
            }
            break;
        case SPEED_STOPPED:
            ACT.animationPlace = 0;
            WEAPON.animationPlace = 0;
            ActorMovementStep(unit, parts, model);
            break;
        }
    }
}

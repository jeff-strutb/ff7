#include "game.h"

/* WHAT IT DOES: Loads the drawings and the sounds of the summon of the fat chocobo.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      Asks for the 17 drawings of the folder SUMMON/CHOCO2 with keep kind 0: the ring and 16
 *      pictures of smoke.
 * Entry: none; reads battleResources.
 * Exit: nothing; fatChocoboDrawings remembers the set. */
/* @implements 0x00507A60 ff7 LoadFatChocoboDrawings */
void LoadFatChocoboDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *options;
    void *drawingFilesRef;

    if (battleResources && !fatChocoboDrawings) {
        fileCount = 17;
        drawingFilesRef = fatChocoboDrawingFiles;
        drawResources = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/CHOCO2", folderPath);
        LoadDrawingSet((void *)fileCount, drawingFilesRef, options, (int *)&fatChocoboDrawings, (void *)drawResources);
        LoadSoundSets(fatChocoboSounds);
    }
}

/* WHAT IT DOES: Starts the summon of the fat chocobo, which may come instead of Choco/Mog.
 * HOW: Loads the drawings when needed and starts the scene.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00507B01 ff7 StartFatChocoboSummon */
int StartFatChocoboSummon(int targetMask, int actor)
{
    LoadFatChocoboDrawings();
    StartFatChocoboScene(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Puts the scene of the fat chocobo in place and starts its tasks.
 * HOW: The scene stands at the middle of the targets and is turned round when they have the
 *      smaller z than the acting actor. The turn is not set back to 0 otherwise, so it stays as
 *      an earlier cast left it. One of two camera scripts is taken at random. Bit 8 of the
 *      stage's hide flags is set until the end.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00507B1D ff7 StartFatChocoboScene */
void StartFatChocoboScene(int targetMask, int actor)
{
    int targetsCentre;
    s16 centreZ;

    GetTargetsCentre(fatChocoboTargetMask = targetMask, (PointWork *)&targetsCentre);
    if (centreZ < battleActorStates[actor].z) {
        fatChocoboSceneTurnY = 0x800;
    }
    fatChocoboSceneZ = centreZ;
    PsxRotMatrix((EffectScratchVector *)fatChocoboSceneTurn, (PsxTurnMatrix *)fatChocoboSceneMatrix);
    StartEffectTask((int)RunFatChocoboScene);
    if (rand() & 0x100) {
        StartFatChocoboCamera((int)fatChocoboCameraScriptA, (int)fatChocoboSceneMatrix, actor);
    } else {
        StartFatChocoboCamera((int)fatChocoboCameraScriptB, (int)fatChocoboSceneMatrix, actor);
    }
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera of the fat chocobo by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names actor 0.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x00507BD4 ff7 StartFatChocoboCamera */
void StartFatChocoboCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunFatChocoboCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of the fat
 *      chocobo.
 * HOW: Eye and target each have a record with a command that runs for some frames. While one of
 *      them has no frames left, words are read from the script; bit 0x40 of a command is for
 *      the eye. 0 waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance
 *      to the other point changes evenly, 4 goes there with a steady pull, 5 goes there slower
 *      and slower by putting a quarter of a sine wave on the way twice, 6 hangs the point on an
 *      actor and a part of its body, 7 lets go of it, 8 leaves the camera alone for some
 *      frames; any other word ends the task. Then both points move on by a frame. The places
 *      are carried through the matrix of the scene; a point that hangs on an actor is only
 *      turned by it and then added to the actor's place. Without a matrix the places are used
 *      as they are.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the eye and the target of the camera are set. */
/* @implements 0x00507C14 ff7 RunFatChocoboCamera */
void RunFatChocoboCamera(void)
{
    s16 word;
    int curUnusedWords[64];
    PsxShortVector *otherEnd;
    EffectScratchVector *place;
    int side;
    int projectionFlags;
    ScriptedEffectTask *cameraTask;
    EffectScratchWork *thisWide;
    int progress;

    cameraTask = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    place = (EffectScratchVector *)GetScratchpad(0);
    otherEnd = (PsxShortVector *)((int)place + 8);
    thisWide = (EffectScratchWork *)((int)otherEnd + 8);
    if (!battlePaused) {
        if (!cameraTask->frame) {
            fatChocoboCameraEyeFramesLeft = 0;
            fatChocoboCameraTargetFramesLeft = 0;
            fatChocoboCameraEyeActor = 0xffff;
            fatChocoboCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!fatChocoboCameraEyeFramesLeft || !fatChocoboCameraTargetFramesLeft) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                fatChocoboMovingPoint = (FatChocoboCameraPoint *)&fatChocoboCameraEyeCommand;
                fatChocoboOtherPoint = (FatChocoboCameraPoint *)&fatChocoboCameraTargetCommand;
            } else {
                fatChocoboMovingPoint = (FatChocoboCameraPoint *)&fatChocoboCameraTargetCommand;
                fatChocoboOtherPoint = (FatChocoboCameraPoint *)&fatChocoboCameraEyeCommand;
            }
            fatChocoboMovingPoint->command = word & ~0xc0;
            switch ((u32)fatChocoboMovingPoint->command) {
            case 0:
                fatChocoboMovingPoint->framesLeft = ReadFatChocoboCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                fatChocoboMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                fatChocoboMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                fatChocoboMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                fatChocoboMovingPoint->framesLeft = ReadFatChocoboCameraFrames((int *)((int)cameraTask + 12));
                fatChocoboMovingPoint->stepX = (*cameraTask->script - fatChocoboMovingPoint->x) / fatChocoboMovingPoint->framesLeft;
                cameraTask->script++;
                fatChocoboMovingPoint->stepY = (*cameraTask->script - fatChocoboMovingPoint->y) / fatChocoboMovingPoint->framesLeft;
                cameraTask->script++;
                fatChocoboMovingPoint->stepZ = (*cameraTask->script - fatChocoboMovingPoint->z) / fatChocoboMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = fatChocoboOtherPoint->x - fatChocoboMovingPoint->x;
                place->y = fatChocoboOtherPoint->y - fatChocoboMovingPoint->y;
                place->z = fatChocoboOtherPoint->z - fatChocoboMovingPoint->z;
                fatChocoboMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)fatChocoboMovingPoint + 24) = *(Block8 *)((char *)fatChocoboMovingPoint + 16);
                fatChocoboMovingPoint->framesLeft = ReadFatChocoboCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                fatChocoboMovingPoint->stepX = (place->x - fatChocoboMovingPoint->x) / fatChocoboMovingPoint->framesLeft;
                fatChocoboMovingPoint->stepY = (place->y - fatChocoboMovingPoint->y) / fatChocoboMovingPoint->framesLeft;
                fatChocoboMovingPoint->stepZ = (place->z - fatChocoboMovingPoint->z) / fatChocoboMovingPoint->framesLeft;
                switch (fatChocoboOtherPoint->command) {
                case 2:
                    otherEnd->x = fatChocoboOtherPoint->x + fatChocoboOtherPoint->stepX * fatChocoboOtherPoint->framesLeft;
                    otherEnd->y = fatChocoboOtherPoint->y + fatChocoboOtherPoint->stepY * fatChocoboOtherPoint->framesLeft;
                    otherEnd->z = fatChocoboOtherPoint->z + fatChocoboOtherPoint->stepZ * fatChocoboOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = fatChocoboOtherPoint->x;
                    otherEnd->y = fatChocoboOtherPoint->y;
                    otherEnd->z = fatChocoboOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                fatChocoboMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - fatChocoboMovingPoint->progress) / fatChocoboMovingPoint->framesLeft;
                break;
            case 4:
                fatChocoboMovingPoint->framesLeft = ReadFatChocoboCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - fatChocoboMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - fatChocoboMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - fatChocoboMovingPoint->z;
                cameraTask->script++;
                fatChocoboMovingPoint->baseX = (place->x - fatChocoboMovingPoint->stepX * fatChocoboMovingPoint->framesLeft) * 2 / (fatChocoboMovingPoint->framesLeft * fatChocoboMovingPoint->framesLeft);
                fatChocoboMovingPoint->baseY = (place->y - fatChocoboMovingPoint->stepY * fatChocoboMovingPoint->framesLeft) * 2 / (fatChocoboMovingPoint->framesLeft * fatChocoboMovingPoint->framesLeft);
                fatChocoboMovingPoint->baseZ = (place->z - fatChocoboMovingPoint->stepZ * fatChocoboMovingPoint->framesLeft) * 2 / (fatChocoboMovingPoint->framesLeft * fatChocoboMovingPoint->framesLeft);
                break;
            case 5:
                fatChocoboMovingPoint->framesLeft = ReadFatChocoboCameraFrames((int *)((int)cameraTask + 12));
                fatChocoboMovingPoint->progress = 0;
                fatChocoboMovingPoint->progressStep = 0x1000 / fatChocoboMovingPoint->framesLeft;
                fatChocoboMovingPoint->baseX = fatChocoboMovingPoint->x;
                fatChocoboMovingPoint->baseY = fatChocoboMovingPoint->y;
                fatChocoboMovingPoint->baseZ = fatChocoboMovingPoint->z;
                fatChocoboMovingPoint->stepX = *cameraTask->script - fatChocoboMovingPoint->x;
                cameraTask->script++;
                fatChocoboMovingPoint->stepY = *cameraTask->script - fatChocoboMovingPoint->y;
                cameraTask->script++;
                fatChocoboMovingPoint->stepZ = *cameraTask->script - fatChocoboMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(fatChocoboMovingPoint->actor = *cameraTask->script++)) {
                    fatChocoboMovingPoint->actor = cameraTask->actorOrPage;
                }
                fatChocoboMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                fatChocoboMovingPoint->actor = 0xffff;
                break;
            case 8:
                fatChocoboMovingPoint->framesLeft = ReadFatChocoboCameraFrames((int *)((int)cameraTask + 12));
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        fatChocoboMovingPoint = (FatChocoboCameraPoint *)&fatChocoboCameraEyeCommand;
        fatChocoboOtherPoint = (FatChocoboCameraPoint *)&fatChocoboCameraTargetCommand;
        for (side = 0; side < 2; side++) {
            switch ((u32)fatChocoboMovingPoint->command) {
            case 0:
                break;
            case 4:
                fatChocoboMovingPoint->stepX += fatChocoboMovingPoint->baseX;
                fatChocoboMovingPoint->stepY += fatChocoboMovingPoint->baseY;
                fatChocoboMovingPoint->stepZ += fatChocoboMovingPoint->baseZ;
            case 2:
                fatChocoboMovingPoint->x += fatChocoboMovingPoint->stepX;
                fatChocoboMovingPoint->y += fatChocoboMovingPoint->stepY;
                fatChocoboMovingPoint->z += fatChocoboMovingPoint->stepZ;
                break;
            case 3:
                fatChocoboMovingPoint->baseX += fatChocoboMovingPoint->stepX;
                fatChocoboMovingPoint->baseY += fatChocoboMovingPoint->stepY;
                fatChocoboMovingPoint->baseZ += fatChocoboMovingPoint->stepZ;
                fatChocoboMovingPoint->progress += fatChocoboMovingPoint->progressStep;
                thisWide->x = fatChocoboOtherPoint->x - fatChocoboMovingPoint->baseX;
                thisWide->y = fatChocoboOtherPoint->y - fatChocoboMovingPoint->baseY;
                thisWide->z = fatChocoboOtherPoint->z - fatChocoboMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                fatChocoboMovingPoint->x = fatChocoboOtherPoint->x - (place->x * fatChocoboMovingPoint->progress >> 12);
                fatChocoboMovingPoint->y = fatChocoboOtherPoint->y - (place->y * fatChocoboMovingPoint->progress >> 12);
                fatChocoboMovingPoint->z = fatChocoboOtherPoint->z - (place->z * fatChocoboMovingPoint->progress >> 12);
                break;
            case 5:
                fatChocoboMovingPoint->progress += fatChocoboMovingPoint->progressStep;
                progress = fatChocoboMovingPoint->progress;
                progress = PsxSin(PsxSin(progress / 4) / 4);
                fatChocoboMovingPoint->x = fatChocoboMovingPoint->baseX + (fatChocoboMovingPoint->stepX * progress >> 12);
                fatChocoboMovingPoint->y = fatChocoboMovingPoint->baseY + (fatChocoboMovingPoint->stepY * progress >> 12);
                fatChocoboMovingPoint->z = fatChocoboMovingPoint->baseZ + (fatChocoboMovingPoint->stepZ * progress >> 12);
            }
            fatChocoboMovingPoint->framesLeft--;
            fatChocoboMovingPoint = (FatChocoboCameraPoint *)&fatChocoboCameraTargetCommand;
            fatChocoboOtherPoint = (FatChocoboCameraPoint *)&fatChocoboCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (fatChocoboCameraEyeCommand != 8) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (fatChocoboCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&fatChocoboCameraEyePlaceXY, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&fatChocoboCameraEyePlaceXY, thisWide);
                if (fatChocoboCameraEyeBone != -1) {
                    GetActorBonePosition(fatChocoboCameraEyeActor, fatChocoboCameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[fatChocoboCameraEyeActor].x;
                    place->y = battleActorStates[fatChocoboCameraEyeActor].y;
                    place->z = battleActorStates[fatChocoboCameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (fatChocoboCameraTargetCommand != 8) {
            if (fatChocoboCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&fatChocoboCameraTargetPlaceXY, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&fatChocoboCameraTargetPlaceXY, thisWide);
                if (fatChocoboCameraTargetBone != -1) {
                    GetActorBonePosition(fatChocoboCameraTargetActor, fatChocoboCameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[fatChocoboCameraTargetActor].x;
                    place->y = battleActorStates[fatChocoboCameraTargetActor].y;
                    place->z = battleActorStates[fatChocoboCameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (fatChocoboCameraEyeCommand != 8) {
            *(int *)&cameraEyeX = fatChocoboCameraEyePlaceXY;
            *(int *)&cameraEyeZ = fatChocoboCameraEyePlaceZ;
        }
        if (fatChocoboCameraTargetCommand != 8) {
            *(int *)&cameraTargetX = fatChocoboCameraTargetPlaceXY;
            *(int *)&cameraTargetZ = fatChocoboCameraTargetPlaceZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table, counted from 1, that an effect can
 *      fill; nothing fills it in this one.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x00508B23 ff7 ReadFatChocoboCameraFrames */
s16 ReadFatChocoboCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = fatChocoboCameraFrameTable[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Leads the summon of the fat chocobo from its shadow to the damage.
 * HOW: Works out the matrix of the scene as the camera sees it, then starts the parts by the
 *      frame. 1 is the growing shadow and the sound, 30 asks for the creature 10000 above the
 *      targets, 31 lets it fall while the picture goes black for a moment, 46 is the landing
 *      with the ring, smoke and a shaking camera. From 76 the creature becomes transparent in
 *      15 frames, at 90 it is sent away. 91 hits the targets, gives back the sounds and ends
 *      it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00508B5D ff7 RunFatChocoboScene */
void RunFatChocoboScene(void)
{
    int newTask;
    int i;
    ImpactRecord *message;
    EffectTask *sceneTask;
    int phaseFrame;

    sceneTask = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, fatChocoboSceneMatrix, (PsxMatrixNode *)fatChocoboViewMatrix);
    if (battlePaused) {
    } else {
        phaseFrame = sceneTask->frame;
        if (phaseFrame < 1) {
        } else {
            phaseFrame--;
            if (phaseFrame < 15) {
                if (!phaseFrame) {
                    newTask = StartEffectTask((int)RunFatChocoboShadow) * 32 + (int)&effectTasks[0].state;
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                phaseFrame -= 15;
                if (phaseFrame < 15) {
                    if (phaseFrame == 14) {
                        message = NewEffectMessage(1);
                        message->x = 0;
                        message->y = 0xd8f0;
                        message->z = fatChocoboSceneZ;
                        message->angle = fatChocoboSceneTurnY;
                    }
                } else {
                    phaseFrame -= 15;
                    if (phaseFrame < 12) {
                        if (!phaseFrame) {
                            StartEffectTask((int)DropFatChocobo);
                            StartEffectTask((int)DrawFatChocoboBlackout);
                        }
                    } else {
                        phaseFrame -= 12;
                        if (phaseFrame < 48) {
                            if (phaseFrame < 3) {
                            } else {
                                phaseFrame -= 3;
                                if (phaseFrame < 30) {
                                    if (!phaseFrame) {
                                        newTask = StartEffectTask((int)RunFatChocoboRing) * 32 + (int)&effectTasks[0].state;
                                        newTask = StartEffectTask((int)StartFatChocoboSmoke) * 32 + (int)&effectTasks[0].state;
                                        newTask = StartEffectTask((int)ShakeFatChocoboCamera) * 32 + (int)&effectTasks[0].state;
                                    }
                                } else {
                                    phaseFrame -= 30;
                                    if (phaseFrame < 15) {
                                        if (!phaseFrame) {
                                            summonActorBlue = 0;
                                            summonActorGreen = summonActorBlue;
                                            summonActorRed = summonActorGreen;
                                            for (i = 0; i < summonActorPartCount; i++) {
                                                summonActorRenderFlags[i] |= 8;
                                            }
                                        }
                                        summonActorTransparency = (phaseFrame << 12) / 15;
                                        if (phaseFrame == 14) {
                                            NewEffectMessage(2);
                                        }
                                    }
                                }
                            }
                        } else {
                            for (i = 0; i < 10; i++) {
                                if (fatChocoboTargetMask & 1 << i) {
                                    ShowTargetHit(i);
                                }
                            }
                            stageHideFlags = 0;
                            sceneTask->state = 0xffff;
                            UnloadSoundEffect(507, 15);
                            UnloadSoundEffect(508, 15);
                            UnloadSoundEffect(509, 15);
                        }
                    }
                }
            }
        }
        sceneTask->frame++;
    }
}

/* WHAT IT DOES: Draws the shadow on the ground that grows under the falling fat chocobo.
 * HOW: Uses the round shadow of the battle's own resources. It grows from 1 to 7 times its size
 *      and gets darker for 45 frames, is 6 times for 30 and fades in 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00508E24 ff7 RunFatChocoboShadow */
void RunFatChocoboShadow(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (!(fatChocoboShadowWorkReady & 1)) {
        fatChocoboShadowWorkReady |= 1;
        fatChocoboShadowWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (battleResources) {
        fatChocoboShadowModel = *(int *)((char *)battleResources + 8);
    } else {
        fatChocoboShadowModel = 0;
    }
    phaseFrame = task->frame;
    if (phaseFrame < 45) {
        theShare = (phaseFrame << 12) / 45;
        fatChocoboShadowM22 = (theShare * 0x6000 >> 12) + 0x1000;
        fatChocoboShadowM00 = fatChocoboShadowM22;
        fatChocoboShadowFade = 0x1000 - theShare;
    } else {
        phaseFrame -= 45;
        if (phaseFrame < 30) {
            fatChocoboShadowM22 = 0x6000;
            fatChocoboShadowM00 = fatChocoboShadowM22;
            fatChocoboShadowFade = 0;
        } else {
            phaseFrame -= 30;
            if (phaseFrame < 15) {
                theShare = (phaseFrame << 12) / 15;
                fatChocoboShadowM22 = 0x6000;
                fatChocoboShadowM00 = fatChocoboShadowM22;
                fatChocoboShadowFade = theShare;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    PsxCompMatrix((PsxMatrix *)fatChocoboViewMatrix, (char *)&fatChocoboShadowM00, (PsxMatrixNode *)fatChocoboShadowWork);
    PsxSetRotMatrix((PsxTurnMatrix *)fatChocoboShadowWork);
    PsxSetTransMatrix((PsxMatrixNode *)fatChocoboShadowWork);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&fatChocoboShadowModel, battleOrderingTable + 0x4078, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the ring that spreads over the ground when the fat chocobo lands.
 * HOW: Grows from 1 to 6 times its size in 15 frames and fades in the last five. A loop that
 *      would bend the growth runs 0 times.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00508FEE ff7 RunFatChocoboRing */
void RunFatChocoboRing(void)
{
    int theShare;
    int pass;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (!(fatChocoboRingWorkReady & 1)) {
        fatChocoboRingWorkReady |= 1;
        fatChocoboRingWork = (EffectScratchWork *)GetScratchpad(0);
    }
    fatChocoboRingModel = GetDrawingOfSet(0, fatChocoboDrawings);
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        fatChocoboRingFade = 0;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 5) {
            fatChocoboRingFade = (phaseFrame << 12) / 5;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    theShare = (task->frame << 12) / 15;
    for (pass = 0; pass < 0; pass++) {
        theShare = PsxSin(theShare / 4);
    }
    fatChocoboRingM22 = (theShare * 0x5000 >> 12) + 0x1000;
    fatChocoboRingM11 = fatChocoboRingM22;
    fatChocoboRingM00 = fatChocoboRingM11;
    PsxCompMatrix((PsxMatrix *)fatChocoboViewMatrix, (char *)&fatChocoboRingM00, (PsxMatrixNode *)fatChocoboRingWork);
    PsxSetRotMatrix((PsxTurnMatrix *)fatChocoboRingWork);
    PsxSetTransMatrix((PsxMatrixNode *)fatChocoboRingWork);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&fatChocoboRingModel, battleOrderingTable + 0x406c, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Lets smoke burst out where the fat chocobo lands.
 * HOW: Starts 15 puffs a frame for six frames on a circle of 3500, flying outwards and up with
 *      a random speed and size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0050918E ff7 StartFatChocoboSmoke */
void StartFatChocoboSmoke(void)
{
    int thisSizeRandom;
    int riseRandom;
    int speedRandomHere;
    MovingEffectTask *puffHeld;
    int index;
    int outSpeed;
    EffectTask *task;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (index = 0; index < 15; index++) {
        puffHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFatChocoboSmoke)];
        angle = rand() & 0xfff;
        if (0) {
            speedRandomHere = 300;
        } else {
            speedRandomHere = rand() % 200 + 100;
        }
        outSpeed = speedRandomHere;
        puffHeld->x = PsxSin(angle) * 0xdac >> 12;
        puffHeld->y = 0;
        puffHeld->z = PsxCos(angle) * 0xdac >> 12;
        puffHeld->stepX = outSpeed * PsxSin(angle) >> 12;
        if (0) {
            riseRandom = 150;
        } else {
            riseRandom = rand() % 100 + 50;
        }
        puffHeld->stepY = -riseRandom;
        puffHeld->stepZ = outSpeed * PsxCos(angle) >> 12;
        if (0) {
            thisSizeRandom = 0x8000;
        } else {
            thisSizeRandom = rand() % 0x4000 + 0x4000;
        }
        puffHeld->valueC = thisSizeRandom;
    }
    task->frame++;
    if (task->frame >= 6) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves one puff of smoke of the landing.
 * HOW: Shows one of 16 pictures a frame. Along the ground it loses a sixteenth of its speed
 *      each frame, while its rise gets a sixteenth faster.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050932E ff7 RunFatChocoboSmoke */
void RunFatChocoboSmoke(void)
{
    MovingEffectTask *puff;

    puff = (MovingEffectTask *)&effectTasks[currentEffectTask];
    SetFatChocoboSpriteMatrix((EffectScratchVector *)((int)puff + 4), puff->valueC, 0);
    fatChocoboSmokeCuts = GetSecondOfSet(fatChocoboSmokePictures[puff->frame], fatChocoboDrawings);
    fatChocoboSmokePicture = GetSpriteOfSet(fatChocoboSmokePictures[puff->frame], fatChocoboDrawings);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fatChocoboSmokeCuts, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        puff->frame++;
        if (puff->frame >= 16) {
            puff->state = 0xffff;
        } else {
            puff->x += puff->stepX;
            puff->y += puff->stepY;
            puff->z += puff->stepZ;
            puff->stepX = puff->stepX * 0xf00 >> 12;
            puff->stepY = puff->stepY * 0x1100 >> 12;
            puff->stepZ = puff->stepZ * 0xf00 >> 12;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a scaled picture of the fat chocobo that faces the camera
 *      at a point.
 * HOW: The turn has only the scale on its diagonal. The point goes through the matrix of the
 *      scene and can be moved along the line of sight. The matrix is then made the present one.
 * Entry: the point, the scale with 0x1000 for 1, and how far to move the point from the camera,
 *        below 0 for nearer.
 * Exit: the matrix, which the next call uses again. */
/* @implements 0x0050948A ff7 SetFatChocoboSpriteMatrix */
int SetFatChocoboSpriteMatrix(EffectScratchVector *place, s16 scale, int pushBack)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int flags;

    fatChocoboSpriteM22 = scale;
    fatChocoboSpriteM11 = fatChocoboSpriteM22;
    fatChocoboSpriteM00 = fatChocoboSpriteM11;
    PsxSetRotMatrix((PsxTurnMatrix *)fatChocoboViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)fatChocoboViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&fatChocoboSpriteX, &flags);
    if (pushBack) {
        PsxVectorNormal((EffectScratchWork *)&fatChocoboSpriteX, (EffectScratchWork *)&directionX);
        fatChocoboSpriteX += directionX * pushBack >> 12;
        fatChocoboSpriteY += directionY * pushBack >> 12;
        fatChocoboSpriteZ += oneSightZ * pushBack >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&fatChocoboSpriteM00);
    PsxSetTransMatrix((PsxMatrixNode *)&fatChocoboSpriteM00);
    return (int)&fatChocoboSpriteM00;
}

/* WHAT IT DOES: Shakes the camera when the fat chocobo lands.
 * HOW: Every other frame eye and target are moved up, by 500 at first and dying away in 30
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the eye and the target of the camera are moved. */
/* @implements 0x00509565 ff7 ShakeFatChocoboCamera */
void ShakeFatChocoboCamera(void)
{
    s16 shake;
    EffectTask *shakeTask;

    shakeTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(shakeTask->frame & 1)) {
            *(int *)&shake = shakeTask->frame * -500 / 30 + 500;
            cameraTargetY -= shake;
            cameraEyeY -= shake;
        }
        shakeTask->frame++;
        if (shakeTask->frame >= 30) {
            shakeTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets the fat chocobo fall on the targets.
 * HOW: Moves it down by 666 a frame for 15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the place of the summon is changed. */
/* @implements 0x00509602 ff7 DropFatChocobo */
void DropFatChocobo(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        summonActorY -= 0xfd66;
        task->frame++;
        if (task->frame >= 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Covers what is far away with black while the fat chocobo falls.
 * HOW: Draws one black rectangle over the battle picture at a depth of 0.974, so that near
 *      things stay to be seen. Lasts 12 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00509663 ff7 DrawFatChocoboBlackout */
void DrawFatChocoboBlackout(void)
{
    int tag;
    u8 colour[4];
    s16 corner[2];
    s16 size[2];
    EffectTask *blackTask;

    blackTask = &effectTasks[currentEffectTask];
    tag = 0x3000000;
    colour[0] = 0;
    colour[1] = 0;
    colour[2] = 0;
    colour[3] = 96;
    corner[0] = 0;
    corner[1] = 0;
    size[0] = 640;
    size[1] = 332;
    corner[0] = battleViewX;
    corner[1] = battleViewY;
    size[0] = battleViewWidth;
    size[1] = battleViewHeight;
    SetPrimitiveDepth(0.974f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)&tag);
    if (!battlePaused) {
        blackTask->frame++;
        if (blackTask->frame >= 12) {
            blackTask->state = 0xffff;
        }
    }
}

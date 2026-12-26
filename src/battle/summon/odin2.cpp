#include "game.h"

/* WHAT IT DOES: Loads the drawings of this summon: 5 drawings (a rock, the sky, the moon, mist
 *      and smoke) from the folder SUMMON/odin2.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the summon are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004A5A30 ff7 LoadOdinSwordDrawings */
void LoadOdinSwordDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !odinSwordDrawings) {
        fileCount = 5;
        files = odinSwordFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SUMMON/odin2", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&odinSwordDrawings, (void *)drawResources);
        LoadSoundSets(odinSwordSounds);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of the summon Odin in the form in which he cuts
 *      the enemies with his sword.
 * HOW: Sets the matrices of the pictures, the drift of the mist, the glow of the sword and the
 *      first place of Odin to their beginnings and starts the scene.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x004A5AD1 ff7 StartOdinSwordSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartOdinSwordSummon(int targetMask, int actor)
{
    memset(&odinSwordBillboardMatrix, 0, 30);
    memset(&odinSwordMistMatrix, 0, 30);
    odinSwordMistMatrix = 0x1000;
    odinSwordMistSizeY = 0x800;
    odinSwordMistSlide = -0xc00;
    odinSwordGlowOn = 0;
    odinSwordGlowFrame = 0;
    odinSwordRiderX = 0;
    odinSwordRiderY = 0xfc7c;
    odinSwordRiderZ = 0xf830;
    StartOdinSwordScene(targetMask, actor);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the scene, Odin himself and the camera of the summon.
 * HOW: The cuts take 15 frames for each target; the number is also put in the table of the
 *      camera script, so that the script lets go of the camera for that time. The scene has its
 *      middle 5000 units from the middle of the targets on the actor's side, and is turned
 *      round when the actor has the larger z. One of two camera scripts is taken at random.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing; the tasks run. */
/* @implements 0x004A5B55 ff7 StartOdinSwordScene */
void StartOdinSwordScene(int targetMask, int actor)
{
    s16 *sceneState;
    int centre;
    s16 curCentreZ;

    battlePacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadOdinSwordDrawings();
    odinSwordCutFrames = CountTargets(targetMask) * 15;
    odinSwordScriptCutFrames = odinSwordCutFrames;
    GetTargetsCentre(odinSwordTargetMask = targetMask, (PointWork *)&centre);
    if (curCentreZ > battleActorStates[actor].z) {
        odinSwordSceneZ = curCentreZ - 0x1388;
    } else {
        odinSwordSceneTurnY = 0x800;
        odinSwordSceneZ = curCentreZ + 0x1388;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)odinSwordSceneTurn, (PsxMatrix *)odinSwordSceneMatrix);
    sceneState = (s16 *)(StartEffectTask((int)RunOdinSwordScene) * 32 + (int)&effectTasks[0].state);
    *sceneState = 0;
    StartEffectTask((int)MoveOdinSwordRider);
    if (rand() & 0x100) {
        StartOdinSwordCamera((int)odinSwordCameraScriptA, (int)odinSwordSceneMatrix, actor);
    } else {
        StartOdinSwordCamera((int)odinSwordCameraScriptB, (int)odinSwordSceneMatrix, actor);
    }
}

/* WHAT IT DOES: Starts the task that moves the camera of Odin's sword by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names no actor.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x004A5C6C ff7 StartOdinSwordCamera */
void StartOdinSwordCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunOdinSwordCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of Odin's
 *      sword.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there along a sine curve
 *      that slows down at the end, bent once more for each pass the script asks for, 6 hangs
 *      the point on an actor and a part of its body, 7 lets go of it, 8 leaves the camera alone
 *      for some frames; any other word ends the task. Then both points move on by a frame. The
 *      places are carried through the matrix of the scene; a point that hangs on an actor is
 *      only turned by it and then added to the actor's place. Without a matrix the places are
 *      used as they are.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x004A5CAC ff7 RunOdinSwordCamera */
void RunOdinSwordCamera(void)
{
    s16 word;
    int curUnused[64];
    PsxShortVector *otherEnd;
    int pass;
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
            odinSwordCameraEyeCommandFrames = 0;
            odinSwordCameraTargetCommandFrames = 0;
            odinSwordCameraEyeActor = 0xffff;
            odinSwordCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!odinSwordCameraEyeCommandFrames || !odinSwordCameraTargetCommandFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                odinSwordMovingPoint = (OdinSwordCameraPoint *)&odinSwordCameraEye;
                odinSwordOtherPoint = (OdinSwordCameraPoint *)&odinSwordCameraTarget;
            } else {
                odinSwordMovingPoint = (OdinSwordCameraPoint *)&odinSwordCameraTarget;
                odinSwordOtherPoint = (OdinSwordCameraPoint *)&odinSwordCameraEye;
            }
            odinSwordMovingPoint->command = word & ~0xc0;
            switch ((u32)odinSwordMovingPoint->command) {
            case 0:
                odinSwordMovingPoint->framesLeft = ReadOdinSwordCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                odinSwordMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                odinSwordMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                odinSwordMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                odinSwordMovingPoint->framesLeft = ReadOdinSwordCameraFrames((int *)((int)cameraTask + 12));
                odinSwordMovingPoint->stepX = (*cameraTask->script - odinSwordMovingPoint->x) / odinSwordMovingPoint->framesLeft;
                cameraTask->script++;
                odinSwordMovingPoint->stepY = (*cameraTask->script - odinSwordMovingPoint->y) / odinSwordMovingPoint->framesLeft;
                cameraTask->script++;
                odinSwordMovingPoint->stepZ = (*cameraTask->script - odinSwordMovingPoint->z) / odinSwordMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = odinSwordOtherPoint->x - odinSwordMovingPoint->x;
                place->y = odinSwordOtherPoint->y - odinSwordMovingPoint->y;
                place->z = odinSwordOtherPoint->z - odinSwordMovingPoint->z;
                odinSwordMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)odinSwordMovingPoint + 24) = *(Block8 *)((char *)odinSwordMovingPoint + 16);
                odinSwordMovingPoint->framesLeft = ReadOdinSwordCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                odinSwordMovingPoint->stepX = (place->x - odinSwordMovingPoint->x) / odinSwordMovingPoint->framesLeft;
                odinSwordMovingPoint->stepY = (place->y - odinSwordMovingPoint->y) / odinSwordMovingPoint->framesLeft;
                odinSwordMovingPoint->stepZ = (place->z - odinSwordMovingPoint->z) / odinSwordMovingPoint->framesLeft;
                switch (odinSwordOtherPoint->command) {
                case 2:
                    otherEnd->x = odinSwordOtherPoint->x + odinSwordOtherPoint->stepX * odinSwordOtherPoint->framesLeft;
                    otherEnd->y = odinSwordOtherPoint->y + odinSwordOtherPoint->stepY * odinSwordOtherPoint->framesLeft;
                    otherEnd->z = odinSwordOtherPoint->z + odinSwordOtherPoint->stepZ * odinSwordOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = odinSwordOtherPoint->x;
                    otherEnd->y = odinSwordOtherPoint->y;
                    otherEnd->z = odinSwordOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                odinSwordMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - odinSwordMovingPoint->progress) / odinSwordMovingPoint->framesLeft;
                break;
            case 4:
                odinSwordMovingPoint->framesLeft = ReadOdinSwordCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - odinSwordMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - odinSwordMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - odinSwordMovingPoint->z;
                cameraTask->script++;
                odinSwordMovingPoint->baseX = (place->x - odinSwordMovingPoint->stepX * odinSwordMovingPoint->framesLeft) * 2 / (odinSwordMovingPoint->framesLeft * odinSwordMovingPoint->framesLeft);
                odinSwordMovingPoint->baseY = (place->y - odinSwordMovingPoint->stepY * odinSwordMovingPoint->framesLeft) * 2 / (odinSwordMovingPoint->framesLeft * odinSwordMovingPoint->framesLeft);
                odinSwordMovingPoint->baseZ = (place->z - odinSwordMovingPoint->stepZ * odinSwordMovingPoint->framesLeft) * 2 / (odinSwordMovingPoint->framesLeft * odinSwordMovingPoint->framesLeft);
                break;
            case 5:
                odinSwordMovingPoint->framesLeft = ReadOdinSwordCameraFrames((int *)((int)cameraTask + 12));
                odinSwordMovingPoint->easePasses = *cameraTask->script;
                cameraTask->script++;
                odinSwordMovingPoint->progress = 0;
                odinSwordMovingPoint->progressStep = 0x1000 / odinSwordMovingPoint->framesLeft;
                odinSwordMovingPoint->baseX = odinSwordMovingPoint->x;
                odinSwordMovingPoint->baseY = odinSwordMovingPoint->y;
                odinSwordMovingPoint->baseZ = odinSwordMovingPoint->z;
                odinSwordMovingPoint->stepX = *cameraTask->script - odinSwordMovingPoint->x;
                cameraTask->script++;
                odinSwordMovingPoint->stepY = *cameraTask->script - odinSwordMovingPoint->y;
                cameraTask->script++;
                odinSwordMovingPoint->stepZ = *cameraTask->script - odinSwordMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(odinSwordMovingPoint->actor = *cameraTask->script++)) {
                    odinSwordMovingPoint->actor = cameraTask->actorOrPage;
                }
                odinSwordMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                odinSwordMovingPoint->actor = 0xffff;
                break;
            case 8:
                odinSwordMovingPoint->framesLeft = ReadOdinSwordCameraFrames((int *)((int)cameraTask + 12));
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        odinSwordMovingPoint = (OdinSwordCameraPoint *)&odinSwordCameraEye;
        odinSwordOtherPoint = (OdinSwordCameraPoint *)&odinSwordCameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)odinSwordMovingPoint->command) {
            case 0:
                break;
            case 4:
                odinSwordMovingPoint->stepX += odinSwordMovingPoint->baseX;
                odinSwordMovingPoint->stepY += odinSwordMovingPoint->baseY;
                odinSwordMovingPoint->stepZ += odinSwordMovingPoint->baseZ;
            case 2:
                odinSwordMovingPoint->x += odinSwordMovingPoint->stepX;
                odinSwordMovingPoint->y += odinSwordMovingPoint->stepY;
                odinSwordMovingPoint->z += odinSwordMovingPoint->stepZ;
                break;
            case 3:
                odinSwordMovingPoint->baseX += odinSwordMovingPoint->stepX;
                odinSwordMovingPoint->baseY += odinSwordMovingPoint->stepY;
                odinSwordMovingPoint->baseZ += odinSwordMovingPoint->stepZ;
                odinSwordMovingPoint->progress += odinSwordMovingPoint->progressStep;
                thisWide->x = odinSwordOtherPoint->x - odinSwordMovingPoint->baseX;
                thisWide->y = odinSwordOtherPoint->y - odinSwordMovingPoint->baseY;
                thisWide->z = odinSwordOtherPoint->z - odinSwordMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                odinSwordMovingPoint->x = odinSwordOtherPoint->x - (place->x * odinSwordMovingPoint->progress >> 12);
                odinSwordMovingPoint->y = odinSwordOtherPoint->y - (place->y * odinSwordMovingPoint->progress >> 12);
                odinSwordMovingPoint->z = odinSwordOtherPoint->z - (place->z * odinSwordMovingPoint->progress >> 12);
                break;
            case 5:
                odinSwordMovingPoint->progress += odinSwordMovingPoint->progressStep;
                progress = odinSwordMovingPoint->progress;
                for (pass = 0; pass < odinSwordMovingPoint->easePasses; pass++) {
                    progress = PsxSin(progress / 4);
                }
                odinSwordMovingPoint->x = odinSwordMovingPoint->baseX + (odinSwordMovingPoint->stepX * progress >> 12);
                odinSwordMovingPoint->y = odinSwordMovingPoint->baseY + (odinSwordMovingPoint->stepY * progress >> 12);
                odinSwordMovingPoint->z = odinSwordMovingPoint->baseZ + (odinSwordMovingPoint->stepZ * progress >> 12);
            }
            odinSwordMovingPoint->framesLeft--;
            odinSwordMovingPoint = (OdinSwordCameraPoint *)&odinSwordCameraTarget;
            odinSwordOtherPoint = (OdinSwordCameraPoint *)&odinSwordCameraEye;
        }
    }
    if (cameraTask->parentMatrix) {
        if (odinSwordCameraEye != 8) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (odinSwordCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&odinSwordCameraEyeX, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&odinSwordCameraEyeX, thisWide);
                if (odinSwordCameraEyeBone != -1) {
                    GetActorBonePosition(odinSwordCameraEyeActor, odinSwordCameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[odinSwordCameraEyeActor].x;
                    place->y = battleActorStates[odinSwordCameraEyeActor].y;
                    place->z = battleActorStates[odinSwordCameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (odinSwordCameraTarget != 8) {
            if (odinSwordCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&odinSwordCameraTargetX, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&odinSwordCameraTargetX, thisWide);
                if (odinSwordCameraTargetBone != -1) {
                    GetActorBonePosition(odinSwordCameraTargetActor, odinSwordCameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[odinSwordCameraTargetActor].x;
                    place->y = battleActorStates[odinSwordCameraTargetActor].y;
                    place->z = battleActorStates[odinSwordCameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (odinSwordCameraEye != 8) {
            *(int *)&cameraEyeX = odinSwordCameraEyeX;
            *(int *)&cameraEyeZ = odinSwordCameraEyeZ;
        }
        if (odinSwordCameraTarget != 8) {
            *(int *)&cameraTargetX = odinSwordCameraTargetX;
            *(int *)&cameraTargetZ = odinSwordCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; here its first
 *      entry is the time of the cuts.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x004A6BEE ff7 ReadOdinSwordCameraFrames */
s16 ReadOdinSwordCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = odinSwordScriptFrames[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Moves Odin on his horse through the scene, lights up his sword and starts the
 *      traces of his three strokes.
 * HOW: At frame 84 the battle is asked for the summon, which is still invisible and an eighth
 *      of its size. At 144 he stands on the rock at his full size, at 169 he leaps down with
 *      smoke round him, and at 204, 229 and 244 he rides at the enemies, 300 units per frame,
 *      each time with a stroke of the sword. Then his animation is held and he stays where he
 *      is while the targets are cut. After that he rides on, leaps up and fades away, with a
 *      flag of 8 set for every body part, while a shadow is drawn below him; at the last frame
 *      he is taken away. The sword glows in a rhythm of 5 frames, and its place is that of body
 *      part 18 of the summon.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A6C28 ff7 MoveOdinSwordRider */
void MoveOdinSwordRider(void)
{
    s16 *ownTrailState;
    int theProgress;
    int index;
    ImpactRecord *message;
    EffectTask *theTask;
    int frames;

    theTask = &effectTasks[currentEffectTask];
    if (!(odinSwordRiderWorkReady & 1)) {
        odinSwordRiderWorkReady |= 1;
        odinSwordRiderWork = (PointWork *)GetScratchpad(0);
    }
    if (battleResources) {
        odinSwordShadowModel = *(int *)((char *)battleResources + 8);
    } else {
        odinSwordShadowModel = 0;
    }
    if (odinSwordGlowOn) {
        frames = odinSwordGlowFrame % 5;
        theProgress = (frames << 12) / 5;
        odinSwordGlowFade = (PsxSin(theProgress) * 0x400 >> 12) + 0x400;
        GetActorBoneMatrix(3, 18, (PsxTurnMatrix *)odinSwordHandMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)odinSwordHandMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)odinSwordHandMatrix);
        PsxSetFarColour(0, 0, 0);
        UpdateGteMatrices();
        battlePacketPointer = (PsxTexturedPacket *)DrawOdinSwordGlow((OdinSwordGlowRequest *)odinSwordGlowRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    }
    if (battlePaused) {
    } else {
        frames = theTask->frame;
        if (frames < 84) {
        } else {
            frames -= 84;
            if (frames < 60) {
                if (!frames) {
                    message = NewEffectMessage(1);
                    message->x = 0;
                    message->y = 0x8ad0;
                    message->z = 0;
                    message->angle = odinSwordSceneTurnY + 0x800;
                    odinSwordRider->red = 0;
                    odinSwordRider->green = 0;
                    odinSwordRider->blue = 0;
                    odinSwordRider->transparency = 0x1000;
                    odinSwordRider->scale = 512;
                    odinSwordGlowOn = 1;
                }
            } else {
                frames -= 60;
                if (frames < 25) {
                    if (!frames) {
                        odinSwordRider->transparency = 0;
                        odinSwordRider->scale = 0x1000;
                        odinSwordRiderY = 0xec78;
                        odinSwordRiderZ = 0xee6c;
                    }
                    odinSwordGlowFrame++;
                } else {
                    frames -= 25;
                    if (frames < 35) {
                        if (!frames) {
                            theTask->stepY = 0xff6a;
                        }
                        if (frames < 15) {
                            StartOdinSwordSmoke(3);
                        }
                        odinSwordRiderY += theTask->stepY;
                        odinSwordRiderZ += 100;
                        theTask->stepY += 5;
                        odinSwordGlowFrame++;
                    } else {
                        frames -= 35;
                        if (frames < 25) {
                            if (!frames) {
                                odinSwordRiderY = 0xfed4;
                                odinSwordRiderZ = 0xf448;
                            }
                            if (frames < 19) {
                                if (odinSwordRiderY < 0) {
                                    odinSwordRiderY += 15;
                                    odinSwordRiderZ += 300;
                                }
                                odinSwordGlowFrame++;
                            }
                            if (frames == 10) {
                                StartEffectTask((int)StartOdinSwordAfterimages);
                                ownTrailState = (s16 *)(StartEffectTask((int)BuildOdinSwordTrail) * 32 + (int)&effectTasks[0].state);
                                *ownTrailState = 0;
                            }
                        } else {
                            frames -= 25;
                            if (frames < 15) {
                                if (!frames) {
                                    odinSwordRiderY = 0xff6a;
                                    odinSwordRiderZ = 0;
                                }
                                if (frames < 9) {
                                    if (odinSwordRiderY < 0) {
                                        odinSwordRiderY += 15;
                                        odinSwordRiderZ += 300;
                                    }
                                    odinSwordGlowFrame++;
                                }
                                if (!frames) {
                                    StartEffectTask((int)StartOdinSwordAfterimages);
                                    ownTrailState = (s16 *)(StartEffectTask((int)BuildOdinSwordTrail) * 32 + (int)&effectTasks[0].state);
                                    *ownTrailState = 0;
                                }
                            } else {
                                frames -= 15;
                                if (frames < 15) {
                                    if (!frames) {
                                        odinSwordRiderY = 0xff6a;
                                        odinSwordRiderZ = 0;
                                    }
                                    if (frames < 9) {
                                        if (odinSwordRiderY < 0) {
                                            odinSwordRiderY += 15;
                                            odinSwordRiderZ += 300;
                                        }
                                        odinSwordGlowFrame++;
                                    }
                                    if (!frames) {
                                        StartEffectTask((int)StartOdinSwordAfterimages);
                                        ownTrailState = (s16 *)(StartEffectTask((int)BuildOdinSwordTrail) * 32 + (int)&effectTasks[0].state);
                                        *ownTrailState = 0;
                                    }
                                } else {
                                    frames -= 15;
                                    if (frames < odinSwordCutFrames) {
                                        if (!frames) {
                                            odinSwordRider->displayFlags |= 2;
                                            odinSwordGlowOn = 0;
                                        }
                                        theTask->frame++;
                                        return;
                                    }
                                    frames -= odinSwordCutFrames;
                                    if (frames < 15) {
                                        if (!frames) {
                                            odinSwordRider->displayFlags &= 0xfc;
                                            odinSwordGlowOn = 1;
                                            odinSwordRiderY = 0xf9c0;
                                            odinSwordRiderZ = 0;
                                        }
                                        if (frames < 8) {
                                            odinSwordRiderY += 200;
                                        } else if (frames == 8) {
                                            theTask->stepY = 0xfe0c;
                                            odinSwordRider->blue = 0;
                                            odinSwordRider->green = 0;
                                            odinSwordRider->red = 0;
                                            odinSwordRider->transparency = 0;
                                            for (index = 0; index < odinSwordRider->partCount; index++) {
                                                *(u8 *)((char *)odinSwordRider + index + 63) = 8;
                                            }
                                        } else {
                                            odinSwordRider->transparency = (frames - 8 << 12) / 7;
                                            odinSwordRiderY += theTask->stepY;
                                            theTask->stepY += 50;
                                        }
                                        odinSwordRiderZ += 500;
                                        if (frames) {
                                            odinSwordShadowX = odinSwordRiderX;
                                            odinSwordShadowY = 0;
                                            odinSwordShadowZ = odinSwordRiderZ - 1000;
                                            PsxCompMatrix((PsxMatrix *)odinSwordViewMatrix, odinSwordShadowMatrix, (PsxMatrixNode *)((int)odinSwordRiderWork + 24));
                                            PsxSetRotMatrix((PsxTurnMatrix *)((int)odinSwordRiderWork + 24));
                                            PsxSetTransMatrix((PsxMatrixNode *)((int)odinSwordRiderWork + 24));
                                            battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinSwordShadowModel, battleOrderingTable + 0x4078, 0, battlePacketPointer);
                                        }
                                        if (frames == 14) {
                                            NewEffectMessage(2);
                                        }
                                        odinSwordGlowFrame++;
                                    } else {
                                        theTask->state = 0xffff;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        PsxApplyMatrixSV((PsxMatrix *)odinSwordSceneMatrix, (EffectScratchVector *)&odinSwordRiderX, odinSwordRiderWork);
        odinSwordRider->x = odinSwordSceneX + odinSwordRiderWork->x;
        odinSwordRider->y = odinSwordSceneY + odinSwordRiderWork->y;
        odinSwordRider->z = odinSwordSceneZ + odinSwordRiderWork->z;
        theTask->frame++;
    }
}

/* WHAT IT DOES: Draws the glow on Odin's sword.
 * HOW: The model holds the points and four lists of faces, of which the two lists of textured
 *      faces are taken to be empty and are passed over. Shaded triangles of 20 bytes and shaded
 *      quads of 24 bytes are drawn. The corners of the next face are read before the present
 *      one is drawn. With flag 0x20 no test is made which side of a face is seen, with flag 8
 *      the faces are blended, and a fade level takes the colours to the far colour. The depth
 *      is brought 96 nearer and held at 64 or more, but it is not used. The last three values
 *      that come in are not used.
 * Entry: the request, a depth table, a shift and a packet.
 * Exit: the packet. */
/* @implements 0x004A7381 ff7 DrawOdinSwordGlow */
PsxShadedQuad *DrawOdinSwordGlow(OdinSwordGlowRequest *request, int depthTable, int depthShift, int packetIn)
{
    int theDepth[4];
    int i;
    OdinSwordGlowFace *faceWords;
    PsxShadedQuad *myShadedQuad;
    int pointFlags;
    int ownFacing;
    PsxShadedQuad *shadedTriangle;
    int spare[2];
    int count;
    TracedPoint *cornerCHeld;
    int pointsVar;
    int unused;
    TracedPoint *cornerB;
    int unusedNow;
    ScratchCorners *cornerA;

    pointsVar = (int)request->model + 4;
    faceWords = (OdinSwordGlowFace *)(pointsVar + *request->model);
    *(int *)&faceWords += 4;
    *(int *)&faceWords += 4;
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    shadedTriangle = GetPrimitiveBuffer();
    cornerA = (ScratchCorners *)(pointsVar + faceWords->cornerA);
    cornerB = (TracedPoint *)(pointsVar + faceWords->cornerB);
    cornerCHeld = (TracedPoint *)(pointsVar + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, cornerCHeld);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(pointsVar + *(s16 *)((char *)faceWords + 20));
        cornerB = (TracedPoint *)(pointsVar + *(s16 *)((char *)faceWords + 22));
        cornerCHeld = (TracedPoint *)(pointsVar + faceWords->nextCornerC);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(theDepth);
                theDepth[0] -= 96;
                if (theDepth[0] < 64) {
                    theDepth[0] = 64;
                }
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                    *(u8 *)((char *)shadedTriangle + 7) = 48;
                } else {
                    shadedTriangle->colour0 = faceWords->colourA;
                    shadedTriangle->colour1 = faceWords->colourB;
                    shadedTriangle->colour2 = faceWords->colourC;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&faceWords += 20;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    myShadedQuad = shadedTriangle;
    cornerA = (ScratchCorners *)(pointsVar + faceWords->cornerA);
    cornerB = (TracedPoint *)(pointsVar + faceWords->cornerB);
    cornerCHeld = (TracedPoint *)(pointsVar + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, cornerCHeld);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(pointsVar + faceWords->nextCornerC);
        cornerB = (TracedPoint *)(pointsVar + faceWords->nextCornerD);
        cornerCHeld = (TracedPoint *)(pointsVar + faceWords->nextCornerE);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(pointsVar + faceWords->cornerD));
                GteTransformVertex3();
                GteStoreAverageDepth(theDepth);
                theDepth[0] -= 96;
                if (theDepth[0] < 64) {
                    theDepth[0] = 64;
                }
                myShadedQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)myShadedQuad + 4), (ColourBytes *)((int)myShadedQuad + 12), (ColourBytes *)((int)myShadedQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)faceWords + 20), request->fade, (ColourBytes *)((int)myShadedQuad + 28));
                    *(u8 *)((char *)myShadedQuad + 7) = 56;
                } else {
                    myShadedQuad->colour0 = faceWords->colourA;
                    myShadedQuad->colour1 = faceWords->colourB;
                    myShadedQuad->colour2 = faceWords->colourC;
                    myShadedQuad->colour3 = faceWords->colourD;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)myShadedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)myShadedQuad);
            }
        }
        *(int *)&faceWords += 24;
    }
    return myShadedQuad;
}

/* WHAT IT DOES: Starts puffs of smoke at the horse's legs while Odin leaps from the rock.
 * HOW: Each puff starts at one of six body parts taken at random, moved by up to 200 units
 *      along each axis, with a random size of 0x1000 to 0x1FFF. A test of a constant 0 keeps a
 *      second, unused size in the code.
 * Entry: the number of puffs.
 * Exit: nothing. */
/* @implements 0x004A7785 ff7 StartOdinSwordSmoke */
void StartOdinSwordSmoke(int puffCount)
{
    int randomSize;
    int bodyPart;
    EffectTask *puff;
    int indexKept;

    for (indexKept = 0; indexKept < puffCount; indexKept++) {
        puff = &effectTasks[StartEffectTask((int)DrawOdinSwordSmoke)];
        bodyPart = odinSwordSmokeParts[rand() % 6];
        GetActorBonePosition(3, bodyPart, (PointWork *)((int)puff + 4));
        puff->x += rand() % 400 - 200;
        puff->y += rand() % 400 - 200;
        puff->z += rand() % 400 - 200;
        if (0) {
            randomSize = 0x2000;
        } else {
            randomSize = rand() % 0x1000 + 0x1000;
        }
        puff->target = randomSize;
    }
}

/* WHAT IT DOES: Draws one puff of smoke at the horse.
 * HOW: Plays the sprite frame by frame, facing the camera, with one of the shared textures of
 *      the battle and the palette of the request. The task ends after the last frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A789C ff7 DrawOdinSwordSmoke */
void DrawOdinSwordSmoke(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    odinSwordSmokeAnimation = GetSecondOfSet(4, odinSwordDrawings);
    odinSwordSmokeTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->target, 0);
    odinSwordSmokeFrame = task->frame | 0x8000;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinSwordSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && odinSwordSmokeAnimation) {
        task->frame++;
        if (task->frame >= odinSwordSmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Leaves an after-image of the sword in the air in each of the 9 frames of a
 *      stroke.
 * HOW: The place of the sword is taken from the camera back into the scene and kept in a list
 *      of nine matrices; the task of the after-image gets the address of its matrix and the
 *      frame of the stroke.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A7973 ff7 StartOdinSwordAfterimages */
void StartOdinSwordAfterimages(void)
{
    EffectTask *newTask;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        newTask = &effectTasks[StartEffectTask((int)DrawOdinSwordAfterimage)];
        newTask->state = task->frame;
        GetActorBoneMatrix(3, 18, (PsxTurnMatrix *)odinSwordHandMatrix);
        MakeMatrixRelative((PsxTurnMatrix *)odinSwordViewMatrix, (PsxTurnMatrix *)odinSwordHandMatrix, (PsxTurnMatrix *)(task->frame * 30 + (int)odinSwordImageMatrices));
        newTask->valueC = task->frame * 30 + (int)odinSwordImageMatrices;
        task->frame++;
        if (task->frame >= 9) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one after-image of the sword, which fades away.
 * HOW: It fades in 9 frames, but all after-images of a stroke are gone 15 frames after its
 *      start.
 * Entry: the task slot of the running effect (currentEffectTask); state is the frame of the
 *        stroke, valueC the address of the matrix.
 * Exit: nothing. */
/* @implements 0x004A7A38 ff7 DrawOdinSwordAfterimage */
void DrawOdinSwordAfterimage(void)
{
    int curUnused;
    EffectTask *image;
    int strokeFrame;

    image = &effectTasks[currentEffectTask];
    if (!(odinSwordImageWorkReady & 1)) {
        odinSwordImageWorkReady |= 1;
        odinSwordImageMatrix = (EffectScratchWork *)GetScratchpad(0);
    }
    strokeFrame = image->frame + image->state;
    if (strokeFrame < 15) {
        if (image->frame < 9) {
            odinSwordImageFade = (image->frame << 12) / 9;
        } else {
            image->state = 0xffff;
            return;
        }
    } else {
        image->state = 0xffff;
        return;
    }
    PsxCompMatrix((PsxMatrix *)odinSwordViewMatrix, (char *)image->valueC, (PsxMatrixNode *)odinSwordImageMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)odinSwordImageMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinSwordImageMatrix);
    PsxSetFarColour(0, 0, 0);
    UpdateGteMatrices();
    battlePacketPointer = (PsxTexturedPacket *)DrawOdinSwordAfterimageModel((OdinSwordImageRequest *)odinSwordImageRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        image->frame++;
    }
}

/* WHAT IT DOES: Draws the faces of an after-image of the sword.
 * HOW: The model holds the points, then four lists of faces: textured triangles, textured
 *      quads, shaded triangles and shaded quads, of 16, 20, 20 and 24 bytes each. The corners
 *      of the next face are read before the present one is drawn. A texture page stands before
 *      the first list and the one of the request is added to it. With flag 0x20 no test is made
 *      which side of a face is seen, with flag 8 the faces are blended, with flag 0x80 textured
 *      faces take their grey from the model, and a fade level takes the colours to the far
 *      colour. Without flag 0x80 the quads take the fade level as their grey, and the triangles
 *      use a grey that is not set yet. The depth is read but not used, and all faces are built
 *      in the same packet. The request can also shift the texture places and the palette. The
 *      last three values that come in are not used.
 * Entry: the request, a depth table, a shift and a packet.
 * Exit: the packet. */
/* @implements 0x004A7B69 ff7 DrawOdinSwordAfterimageModel */
PsxShadedQuad *DrawOdinSwordAfterimageModel(OdinSwordImageRequest *request, int depthTable, int depthShift, int packetIn)
{
    int theTextureShift;
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int i;
    OdinSwordImageFace *faceWords;
    PsxShadedQuad *myShadedQuad;
    int pointFlags;
    int ownFacing;
    PsxShadedQuad *shadedTriangle;
    int theGrey[2];
    int count;
    TracedPoint *thisCornerC;
    int modelBaseWord;
    s16 thePageBits;
    TracedPoint *cornerB;
    int unusedNow;
    ScratchCorners *cornerA;

    modelBaseWord = (int)request->model + 4;
    faceWords = (OdinSwordImageFace *)(modelBaseWord + *request->model);
    theTextureShift = request->paletteShift << 16 | request->textureShift;
    texturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = faceWords->cornerA;
    *(int *)&faceWords += 2;
    thePageBits = (faceWords->cornerA & 0x19f) + request->texturePage;
    *(int *)&faceWords += 2;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + *(s16 *)((char *)faceWords + 16));
        cornerB = (TracedPoint *)(modelBaseWord + *(s16 *)((char *)faceWords + 18));
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerA);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                texturedTriangle->uv0 = faceWords->colourA + theTextureShift;
                texturedTriangle->uv1 = *(s16 *)((char *)faceWords + 12) + theTextureShift;
                texturedTriangle->uv2 = *(s16 *)((char *)faceWords + 14) + theTextureShift;
                texturedTriangle->texturePage = thePageBits;
                if (request->flags & 0x80) {
                    theGrey[0] = faceWords->cornerD & 0xff;
                    theGrey[0] = theGrey[0] << 16 | 0x24000000 | theGrey[0] * 256 | theGrey[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)theGrey, request->fade, (ColourBytes *)((int)texturedTriangle + 4));
                        *(u8 *)((char *)texturedTriangle + 7) = 36;
                    } else {
                        texturedTriangle->colour = theGrey[0];
                    }
                } else {
                    texturedTriangle->colour = theGrey[0] << 16 | 0x24000000 | theGrey[0] * 256 | theGrey[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&faceWords += 16;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    texturedQuad = texturedTriangle;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerA);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerB);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerC);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(modelBaseWord + faceWords->cornerD));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                texturedQuad->uv0 = faceWords->colourA + theTextureShift;
                texturedQuad->uv1 = *(s16 *)((char *)faceWords + 12) + theTextureShift;
                texturedQuad->uv2 = *(s16 *)((char *)faceWords + 14) + theTextureShift;
                texturedQuad->uv3 = *(s16 *)((char *)faceWords + 16) + theTextureShift;
                texturedQuad->texturePage = thePageBits;
                if (request->flags & 0x80) {
                    theGrey[0] = *(s16 *)((char *)faceWords + 18) & 0xff;
                    theGrey[0] = theGrey[0] << 16 | 0x2c000000 | theGrey[0] * 256 | theGrey[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)theGrey, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = theGrey[0];
                    }
                } else {
                    theGrey[0] = request->fade & 0xff;
                    texturedQuad->colour = theGrey[0] << 16 | 0x2c000000 | theGrey[0] * 256 | theGrey[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&faceWords += 20;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    shadedTriangle = (PsxShadedQuad *)texturedQuad;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerA);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerB);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerC);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = faceWords->colourA;
                    shadedTriangle->colour1 = faceWords->colourB;
                    shadedTriangle->colour2 = faceWords->colourC;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&faceWords += 20;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    myShadedQuad = shadedTriangle;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerC);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerD);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerE);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(modelBaseWord + faceWords->cornerD));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                myShadedQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)myShadedQuad + 4), (ColourBytes *)((int)myShadedQuad + 12), (ColourBytes *)((int)myShadedQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)faceWords + 20), request->fade, (ColourBytes *)((int)myShadedQuad + 28));
                } else {
                    myShadedQuad->colour0 = faceWords->colourA;
                    myShadedQuad->colour1 = faceWords->colourB;
                    myShadedQuad->colour2 = faceWords->colourC;
                    myShadedQuad->colour3 = *(int *)((char *)faceWords + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)myShadedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)myShadedQuad);
            }
        }
        *(int *)&faceWords += 24;
    }
    return myShadedQuad;
}

/* WHAT IT DOES: Builds the shining trail that the sword draws in a stroke.
 * HOW: The two ends of the edge of the blade are taken in the scene in each of 9 frames. From
 *      the second frame on, four edges are added between the last edge and the new one. An edge
 *      that is mixed from two others is too short, so both ends are pushed outwards, the inner
 *      one by what is missing of the full 1400 units and the outer one by twice as much; this
 *      makes the trail round. A task is started for each piece between two edges.
 * Entry: the task slot of the running effect (currentEffectTask); state counts the edges.
 * Exit: nothing. */
/* @implements 0x004A83A1 ff7 BuildOdinSwordTrail */
void BuildOdinSwordTrail(void)
{
    TargetSequenceTask *newTask;
    int myShare;
    int step;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(odinSwordTrailWorkReady & 1)) {
        odinSwordTrailWorkReady |= 1;
        odinSwordTrailWork = GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        GetActorBoneMatrix(3, 18, (PsxTurnMatrix *)odinSwordHandMatrix);
        MakeMatrixRelative((PsxTurnMatrix *)odinSwordViewMatrix, (PsxTurnMatrix *)odinSwordHandMatrix, (PsxTurnMatrix *)((int)odinSwordTrailWork + 72));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)odinSwordTrailWork + 72));
        PsxSetTransMatrix((PsxMatrixNode *)((int)odinSwordTrailWork + 72));
        PsxRotTrans((EffectScratchVector *)odinSwordTrailInner, (EffectScratchWork *)((int)odinSwordTrailWork + 40), (int *)((int)odinSwordTrailWork + 104));
        PsxRotTrans((EffectScratchVector *)odinSwordTrailOuter, (EffectScratchWork *)((int)odinSwordTrailWork + 56), (int *)((int)odinSwordTrailWork + 104));
        if (task->state) {
            *(Block8 *)odinSwordTrailWork = *(Block8 *)((char *)odinSwordTrailEdges + (task->state - 1) * 16);
            *(Block8 *)((char *)odinSwordTrailWork + 8) = *(Block8 *)((char *)odinSwordTrailEdges + (task->state - 1) * 16 + 8);
            for (step = 1; step <= 4; step++) {
                myShare = (step << 12) / 4;
                odinSwordTrailWork->corner2X = odinSwordTrailWork->wideAX * myShare + odinSwordTrailWork->corner0X * (0x1000 - myShare) >> 12;
                odinSwordTrailWork->corner2Y = odinSwordTrailWork->wideAY * myShare + odinSwordTrailWork->corner0Y * (0x1000 - myShare) >> 12;
                odinSwordTrailWork->corner2Z = odinSwordTrailWork->wideAZ * myShare + odinSwordTrailWork->corner0Z * (0x1000 - myShare) >> 12;
                odinSwordTrailWork->corner3X = odinSwordTrailWork->wideBX * myShare + odinSwordTrailWork->corner1X * (0x1000 - myShare) >> 12;
                odinSwordTrailWork->corner3Y = odinSwordTrailWork->wideBY * myShare + odinSwordTrailWork->corner1Y * (0x1000 - myShare) >> 12;
                odinSwordTrailWork->corner3Z = odinSwordTrailWork->wideBZ * myShare + odinSwordTrailWork->corner1Z * (0x1000 - myShare) >> 12;
                PushOdinSwordTrailEdge((PsxShortVector *)((int)odinSwordTrailWork + 16), (ScratchCorners *)((int)odinSwordTrailWork + 24), 0x578, (ScratchCorners *)((int)odinSwordTrailWork + 32));
                odinSwordTrailEdges[task->state].innerX = odinSwordTrailWork->corner2X + odinSwordTrailWork->centerX;
                odinSwordTrailEdges[task->state].innerY = odinSwordTrailWork->corner2Y + odinSwordTrailWork->centerY;
                odinSwordTrailEdges[task->state].innerZ = odinSwordTrailWork->corner2Z + odinSwordTrailWork->centerZ;
                odinSwordTrailEdges[task->state].outerX = odinSwordTrailWork->corner3X + odinSwordTrailWork->centerX * 2;
                odinSwordTrailEdges[task->state].outerY = odinSwordTrailWork->corner3Y + odinSwordTrailWork->centerY * 2;
                odinSwordTrailEdges[task->state].outerZ = odinSwordTrailWork->corner3Z + odinSwordTrailWork->centerZ * 2;
                newTask = (TargetSequenceTask *)&effectTasks[StartEffectTask((int)DrawOdinSwordTrailPiece)];
                newTask->target = step + task->frame * 4 + (-1);
                newTask->frame = 4 - step;
                newTask->texture = (DrawingList *)(task->state * 16 + (int)&odinSwordTrailEdges[0].innerX);
                task->state++;
            }
        } else {
            odinSwordTrailEdges[task->state].innerX = odinSwordTrailWork->wideAX;
            odinSwordTrailEdges[task->state].innerY = odinSwordTrailWork->wideAY;
            odinSwordTrailEdges[task->state].innerZ = odinSwordTrailWork->wideAZ;
            odinSwordTrailEdges[task->state].outerX = odinSwordTrailWork->wideBX;
            odinSwordTrailEdges[task->state].outerY = odinSwordTrailWork->wideBY;
            odinSwordTrailEdges[task->state].outerZ = odinSwordTrailWork->wideBZ;
            task->state++;
        }
        task->frame++;
        if (task->frame >= 9) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Works out how much an edge of the trail is too short to be the full blade.
 * HOW: Goes from the inner point through the outer one for the length that is given, and takes
 *      the way from the outer point to the point reached. An edge between two others is too
 *      short because it is mixed along straight lines.
 * Entry: the inner point, the outer point, the full length and the place for the answer.
 * Exit: nothing; the way is set. */
/* @implements 0x004A8874 ff7 PushOdinSwordTrailEdge */
void PushOdinSwordTrailEdge(PsxShortVector *innerPoint, ScratchCorners *outerPoint, int length, ScratchCorners *pushOut)
{
    int directionX;
    int directionY;
    int wayZ;
    int unused;

    directionX = outerPoint->corner0X - innerPoint->x;
    directionY = outerPoint->corner0Y - innerPoint->y;
    wayZ = outerPoint->corner0Z - innerPoint->z;
    PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    pushOut->corner0X = innerPoint->x + (directionX * length >> 12) - outerPoint->corner0X;
    pushOut->corner0Y = innerPoint->y + (directionY * length >> 12) - outerPoint->corner0Y;
    pushOut->corner0Z = innerPoint->z + (wayZ * length >> 12) - outerPoint->corner0Z;
}

/* WHAT IT DOES: Draws one piece of the trail of the sword.
 * HOW: The piece is a quad between two edges. Its age goes up by 4 per frame, because a frame
 *      of the sword has four pieces; the colours of its two sides go to the far colour by the
 *      age, over 36 steps. When 36 steps of the stroke have passed the trail stays as it is for
 *      24 more and then ends.
 * Entry: the task slot of the running effect (currentEffectTask); target is the number of the
 *        piece, texture the address of its edge.
 * Exit: nothing. */
/* @implements 0x004A892B ff7 DrawOdinSwordTrailPiece */
void DrawOdinSwordTrailPiece(void)
{
    DrawingList *depth;
    int fadedColour;
    int fadeB;
    int fadeAHeld;
    PsxShadedQuad *quad;
    int flags;
    TargetSequenceTask *oneTask;
    int oneSteps;
    int interpolation;

    oneTask = (TargetSequenceTask *)&effectTasks[currentEffectTask];
    oneSteps = oneTask->frame + oneTask->target;
    if (oneSteps < 36) {
        if (oneTask->frame >= 36) {
            oneTask->target = 0xffff;
            return;
        }
        fadeAHeld = (oneTask->frame + 1 << 12) / 36;
        fadeB = (oneTask->frame << 12) / 36;
    } else {
        oneSteps -= 36;
        if (oneSteps < 24) {
            fadeAHeld = (oneTask->frame - oneSteps + 1 << 12) / 36;
            fadeB = (oneTask->frame - oneSteps << 12) / 36;
        } else {
            oneTask->target = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)odinSwordViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinSwordViewMatrix);
    UpdateGteMatrices();
    quad = GetPrimitiveBuffer();
    depth = PsxRotAverage4((QuadCorners *)((int)oneTask->texture - 16), (SmokeEffectTask *)((int)oneTask->texture - 8), (TrailEdge *)oneTask->texture, (SmokeEffectTask *)((int)oneTask->texture + 8), (int)&interpolation, &flags);
    if (!(flags & 0x60000)) {
        quad->tag = 0x8000000;
        PsxDpqColour((ColourBytes *)odinSwordTrailColour, fadeAHeld, (ColourBytes *)&fadedColour);
        quad->colour1 = fadedColour | 0x3a000000;
        quad->colour0 = quad->colour1;
        PsxDpqColour((ColourBytes *)odinSwordTrailColour, fadeB, (ColourBytes *)&fadedColour);
        quad->colour3 = fadedColour;
        quad->colour2 = fadedColour;
        DrawPsxPrimitive((PsxPacket *)quad);
        battlePacketPointer = (PsxTexturedPacket *)quad;
    }
    if (!battlePaused) {
        oneTask->frame += 4;
    }
}

/* WHAT IT DOES: Runs the summon Odin with the sword frame by frame: night with a moon, Odin on
 *      a rock, three strokes, and then each target is cut.
 * HOW: In frames 0 to 9 the stage goes black and is then hidden. Frame 10 starts the sky and
 *      the moon, 85 the rock and the mist, and at 170 the battle stage comes back and gets
 *      light in 35 frames. Each of the three strokes, at 223, 238 and 253, whitens the stage
 *      for a moment and holds the animation of the targets for 6 frames. At 259 the stage goes
 *      half dark and the cuts begin; they take 15 frames for each target. 15 frames after the
 *      last one the picture of the target is freed, and the sounds with it. A test of a
 *      constant 0 keeps code that would show that picture in a corner of the screen.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A8AF6 ff7 RunOdinSwordScene */
void RunOdinSwordScene(void)
{
    int rectHeight;
    int textureVUsed;
    int pictureYValue;
    int pictureXNow;
    int thisTextureU;
    int rectDepth;
    int myPictureColour;
    int rectWidth;
    EffectTask *part;
    int unused[2];
    EffectTask *mainTaskHere;
    int frames;

    mainTaskHere = &effectTasks[currentEffectTask];
    if (!(odinSwordSceneWorkReady & 1)) {
        odinSwordSceneWorkReady |= 1;
        odinSwordSceneWork = (EffectScratchWork *)GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, odinSwordSceneMatrix, (PsxMatrixNode *)odinSwordViewMatrix);
    if (battlePaused) {
    } else {
        if (0) {
            pictureXNow = odinSwordTestCount % 512;
            odinSwordTestCount++;
            pictureYValue = 0;
            rectWidth = 256;
            rectHeight = 256;
            rectDepth = 0;
            thisTextureU = 0;
            textureVUsed = 0;
            myPictureColour = -1;
            if (GetEffectTexture(odinSwordPictureSlot)) {
                AddFlatTexturedRect(pictureXNow, pictureYValue, rectWidth, rectHeight, rectDepth, thisTextureU, textureVUsed, 0x3f800000, myPictureColour, 0, GetEffectTexture(odinSwordPictureSlot));
            }
        }
        frames = mainTaskHere->frame;
        if (frames < 10) {
            if (!frames) {
                stageColourRed = 0;
                stageColourGreen = 0;
                stageColourBlue = 0;
                FadeStageBrightness(0x1000, 10);
            }
            if (frames == 9) {
                stageHideFlags |= 0xf;
            }
        } else {
            frames -= 10;
            if (frames < 50) {
                if (!frames) {
                    part = &effectTasks[StartEffectTask((int)DrawOdinSwordSky)];
                    part->x = 0;
                    part->y = 0;
                    part->z = 0xec78;
                    part = &effectTasks[StartEffectTask((int)DrawOdinSwordMoon)];
                    part->x = 0;
                    part->y = 0;
                    part->z = 0xec78;
                }
                if (!frames) {
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                frames -= 50;
                if (frames < 25) {
                } else {
                    frames -= 25;
                    if (frames < 40) {
                        if (!frames) {
                            part = &effectTasks[StartEffectTask((int)DrawOdinSwordRock)];
                            part = &effectTasks[StartEffectTask((int)DrawOdinSwordMist)];
                            part->x = 0;
                            part->y = 0xffba;
                            part->z = 0xfc78;
                        }
                    } else {
                        frames -= 40;
                        if (frames < 20) {
                        } else {
                            frames -= 20;
                            if (frames < 25) {
                                if (!frames) {
                                    PlayEffectSound(34, 64, 1);
                                }
                            } else {
                                frames -= 25;
                                if (frames < 35) {
                                    if (!frames) {
                                        stageHideFlags &= 0xf0;
                                        FadeStageBrightness(0, 35);
                                    }
                                } else {
                                    frames -= 35;
                                    if (frames < 25) {
                                        if (frames == 18) {
                                            StartEffectTask((int)FlashOdinSwordStage);
                                            ToggleOdinSwordTargetsHeld();
                                        }
                                        if (frames == 24) {
                                            ToggleOdinSwordTargetsHeld();
                                        }
                                        if (frames == 10) {
                                            PlayEffectSound(34, 64, 2);
                                            UnloadSoundEffect(569, 0);
                                            UnloadSoundEffect(570, 0);
                                            UnloadSoundEffect(571, 0);
                                        }
                                    } else {
                                        frames -= 25;
                                        if (frames < 15) {
                                            if (frames == 8) {
                                                StartEffectTask((int)FlashOdinSwordStage);
                                                ToggleOdinSwordTargetsHeld();
                                            }
                                            if (frames == 14) {
                                                ToggleOdinSwordTargetsHeld();
                                            }
                                            if (!frames) {
                                                PlayEffectSound(34, 64, 2);
                                                UnloadSoundEffect(572, 1);
                                                UnloadSoundEffect(573, 1);
                                                UnloadSoundEffect(574, 1);
                                            }
                                        } else {
                                            frames -= 15;
                                            if (frames < 15) {
                                                if (frames == 8) {
                                                    StartEffectTask((int)FlashOdinSwordStage);
                                                    ToggleOdinSwordTargetsHeld();
                                                }
                                                if (frames == 14) {
                                                    stageColourRed = 0;
                                                    stageColourGreen = 0;
                                                    stageColourBlue = 0;
                                                    stageFadeLevel = 0x800;
                                                    part = &effectTasks[StartEffectTask((int)CutOdinSwordTargets)];
                                                    part->state = 0;
                                                    ToggleOdinSwordTargetsHeld();
                                                }
                                                if (!frames) {
                                                    PlayEffectSound(34, 64, 2);
                                                    UnloadSoundEffect(583, 2);
                                                    UnloadSoundEffect(584, 2);
                                                    UnloadSoundEffect(585, 2);
                                                }
                                            } else {
                                                frames -= 15;
                                                if (frames < 0) {
                                                } else {
                                                    frames = frames;
                                                    if (frames < odinSwordCutFrames) {
                                                        if (frames == odinSwordCutFrames - 1) {
                                                            stageFadeLevel = 0;
                                                        }
                                                    } else {
                                                        frames -= odinSwordCutFrames;
                                                        if (frames < 15) {
                                                            if (!frames) {
                                                                PlayEffectSound(34, 64, 4);
                                                            }
                                                        } else {
                                                            mainTaskHere->state = 0xffff;
                                                            if (odinSwordPictureSlot >= 0) {
                                                                ReleaseEffectTexture(odinSwordPictureSlot);
                                                                odinSwordPictureSlot = -1;
                                                            }
                                                            UnloadSoundEffect(419, 15);
                                                            UnloadSoundEffect(586, 4);
                                                            UnloadSoundEffect(587, 4);
                                                            UnloadSoundEffect(588, 4);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        mainTaskHere->frame++;
    }
}

/* WHAT IT DOES: Draws the night sky behind Odin.
 * HOW: The sprite is drawn three times side by side, 0x1000 apart, and slides 16 units per
 *      frame. It gets light in 10 frames and stays for 125; then it is put at another place for
 *      the 25 frames in which Odin is seen on the rock from near. It has a depth far behind
 *      everything.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A908A ff7 DrawOdinSwordSky */
void DrawOdinSwordSky(void)
{
    int spriteFlags;
    PsxMatrixNode *matrix;
    int share;
    EffectTask *sky;
    int frames;

    sky = &effectTasks[currentEffectTask];
    odinSwordSkyAnimation = GetSecondOfSet(1, odinSwordDrawings);
    odinSwordSkyTexture = GetSpriteOfSet(1, odinSwordDrawings);
    spriteFlags = 0x10000;
    SetSpriteDrawFlags(spriteFlags, (int)odinSwordSkyTexture);
    if (!sky->frame) {
        odinSwordSkySlide = 0x400;
    }
    frames = sky->frame;
    if (frames < 10) {
        share = (frames << 12) / 10;
        odinSwordSkyBlue = share * 128 >> 12;
        odinSwordSkyGreen = odinSwordSkyBlue;
        *(u8 *)&odinSwordSkyRed = odinSwordSkyGreen;
    } else {
        frames -= 10;
        if (frames < 125) {
            share = (frames << 12) / 125;
            odinSwordSkyRed = 0x2e808080;
        } else {
            frames -= 125;
            if (frames < 25) {
                if (!frames) {
                    sky->x = 0;
                    sky->y = 0xecdc;
                    sky->z = 0xe1f4;
                }
            } else {
                sky->state = 0xffff;
                return;
            }
        }
    }
    matrix = (PsxMatrixNode *)PlaceOdinSwordBillboard((EffectScratchVector *)((int)sky + 4), 0x2000, 0);
    matrix->transX += odinSwordSkySlide;
    PsxSetTransMatrix(matrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinSwordSkyAnimation, battleOrderingTable + 0x4068, 0, battlePacketPointer);
    matrix->transX -= 0x1000;
    PsxSetTransMatrix(matrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinSwordSkyAnimation, battleOrderingTable + 0x4068, 0, battlePacketPointer);
    matrix->transX += 0x2000;
    PsxSetTransMatrix(matrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinSwordSkyAnimation, battleOrderingTable + 0x4068, 0, battlePacketPointer);
    if (!battlePaused) {
        sky->frame++;
        odinSwordSkySlide -= 16;
    }
}

/* WHAT IT DOES: Sets the matrix for a picture that faces the camera at a point of the scene.
 * HOW: The size goes into the diagonal, the point is carried to the camera, and it is moved
 *      along the line from the camera when a shift is given.
 * Entry: the point, the size and the shift along the line of sight.
 * Exit: the matrix; it is also set for the next points. */
/* @implements 0x004A92C4 ff7 PlaceOdinSwordBillboard */
PsxTurnMatrix *PlaceOdinSwordBillboard(EffectScratchVector *place, s16 size, int depthShift)
{
    int directionX;
    int directionY;
    int myDirectionZ;
    int spare;
    int projectionFlags;

    odinSwordBillboardSizeZ = size;
    odinSwordBillboardSizeY = odinSwordBillboardSizeZ;
    odinSwordBillboardMatrix = odinSwordBillboardSizeY;
    PsxSetRotMatrix((PsxTurnMatrix *)odinSwordViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinSwordViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&odinSwordBillboardX, &projectionFlags);
    if (depthShift) {
        PsxVectorNormal((EffectScratchWork *)&odinSwordBillboardX, (EffectScratchWork *)&directionX);
        odinSwordBillboardX += directionX * depthShift >> 12;
        odinSwordBillboardY += directionY * depthShift >> 12;
        odinSwordBillboardZ += myDirectionZ * depthShift >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&odinSwordBillboardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&odinSwordBillboardMatrix);
    return (PsxTurnMatrix *)&odinSwordBillboardMatrix;
}

/* WHAT IT DOES: Draws the moon in the night sky.
 * HOW: It stands still for 135 frames, then at another place for 25 more, like the sky. It lies
 *      just before the sky.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A939F ff7 DrawOdinSwordMoon */
void DrawOdinSwordMoon(void)
{
    int drawFlags;
    EffectTask *moon;
    int frames;

    moon = &effectTasks[currentEffectTask];
    odinSwordMoonAnimation = GetSecondOfSet(2, odinSwordDrawings);
    odinSwordMoonTexture = GetSpriteOfSet(2, odinSwordDrawings);
    drawFlags = 0x10000;
    SetSpriteDrawFlags(drawFlags, (int)odinSwordMoonTexture);
    frames = moon->frame;
    if (frames < 135) {
    } else {
        frames -= 135;
        if (frames < 25) {
            if (!frames) {
                moon->x = 0;
                moon->y = 0xecdc;
                moon->z = 0xe1f4;
            }
        } else {
            moon->state = 0xffff;
            return;
        }
    }
    PlaceOdinSwordBillboard((EffectScratchVector *)((int)moon + 4), 0x2000, 0);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinSwordMoonAnimation, battleOrderingTable + 0x406c, 0, battlePacketPointer);
    if (!battlePaused) {
        moon->frame++;
    }
}

/* WHAT IT DOES: Draws the rock on which Odin stands.
 * HOW: It stands for 60 frames at a fixed place of the scene.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A94AF ff7 DrawOdinSwordRock */
void DrawOdinSwordRock(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(odinSwordRockWorkReady & 1)) {
        odinSwordRockWorkReady |= 1;
        odinSwordRockWork = (EffectScratchWork *)GetScratchpad(0);
    }
    odinSwordRockModel = GetDrawingOfSet(0, odinSwordDrawings);
    PsxCompMatrix((PsxMatrix *)odinSwordViewMatrix, odinSwordRockMatrix, (PsxMatrixNode *)odinSwordRockWork);
    PsxSetRotMatrix((PsxTurnMatrix *)odinSwordRockWork);
    PsxSetTransMatrix((PsxMatrixNode *)odinSwordRockWork);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinSwordRockModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the mist that drifts before the camera.
 * HOW: It is black for 35 frames, gets light in 10 and stays for 15. The sprite is drawn three
 *      times side by side, 0x800 apart, and slides 8 units per frame; after 0x800 it starts
 *      again.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A9597 ff7 DrawOdinSwordMist */
void DrawOdinSwordMist(void)
{
    int spriteFlags;
    int theProgress;
    int middleX;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    odinSwordMistAnimation = GetSecondOfSet(3, odinSwordDrawings);
    odinSwordMistTexture = GetSpriteOfSet(3, odinSwordDrawings);
    spriteFlags = 0x8000;
    SetSpriteDrawFlags(spriteFlags, (int)odinSwordMistTexture);
    frames = task->frame;
    if (frames < 35) {
        *(int *)&odinSwordMistRed = 0x2e000000;
    } else {
        frames -= 35;
        if (frames < 10) {
            theProgress = (frames << 12) / 10;
            odinSwordMistRed = theProgress * 64 >> 12;
            odinSwordMistGreen = theProgress * 64 >> 12;
            odinSwordMistBlue = theProgress * 64 >> 12;
        } else {
            frames -= 10;
            if (frames < 15) {
                odinSwordMistRed = 64;
                odinSwordMistGreen = 64;
                odinSwordMistBlue = 64;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    PlaceOdinSwordMist((EffectScratchVector *)((int)task + 4), 0, (PsxTurnMatrix *)&odinSwordMistMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&odinSwordMistMatrix);
    middleX = odinSwordMistX;
    odinSwordMistX = middleX + odinSwordMistSlide;
    PsxSetTransMatrix((PsxMatrixNode *)&odinSwordMistMatrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinSwordMistAnimation, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    odinSwordMistX += 0x800;
    PsxSetTransMatrix((PsxMatrixNode *)&odinSwordMistMatrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinSwordMistAnimation, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    odinSwordMistX += 0x800;
    PsxSetTransMatrix((PsxMatrixNode *)&odinSwordMistMatrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinSwordMistAnimation, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        odinSwordMistSlide += 8;
        if (odinSwordMistSlide >= -0x400) {
            odinSwordMistSlide -= 0x800;
        }
    }
}

/* WHAT IT DOES: Puts the place of a picture into a matrix whose size is set already.
 * HOW: The point is carried to the camera, and it is moved along the line from the camera when
 *      a shift is given.
 * Entry: the point, the shift along the line of sight and the matrix.
 * Exit: the matrix. */
/* @implements 0x004A97D9 ff7 PlaceOdinSwordMist */
PsxTurnMatrix *PlaceOdinSwordMist(EffectScratchVector *place, int depthShift, PsxTurnMatrix *matrix)
{
    int directionX;
    int directionY;
    int myDirectionZ;
    int spare;
    int projectionFlags;

    PsxSetRotMatrix((PsxTurnMatrix *)odinSwordViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinSwordViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)((int)matrix + 18), &projectionFlags);
    if (depthShift) {
        PsxVectorNormal((EffectScratchWork *)((int)matrix + 18), (EffectScratchWork *)&directionX);
        matrix->transX += directionX * depthShift >> 12;
        matrix->transY += directionY * depthShift >> 12;
        matrix->transZ += myDirectionZ * depthShift >> 12;
    }
    return matrix;
}

/* WHAT IT DOES: Shows the targets one after the other, 15 frames each, and cuts those in two
 *      that the attack hits.
 * HOW: At the first of the 15 frames the next target of the mask is found. When it is hit, the
 *      word of its display flags is saved, its shadow is taken away and the sound of the cut is
 *      played; otherwise the battle is told of it at once. The camera looks at its middle from
 *      a random direction before it, 20 times the size of its body away. In the third frame
 *      after that the picture of the cut is started for a target that is hit. A test of a
 *      constant 0 keeps a second, unused direction in the code.
 * Entry: the task slot of the running effect (currentEffectTask); state is the number of the
 *        target.
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x004A9878 ff7 CutOdinSwordTargets */
void CutOdinSwordTargets(void)
{
    int tilt;
    s16 *cutState;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(odinSwordEyeWorkReady & 1)) {
        odinSwordEyeWorkReady |= 1;
        odinSwordEyeWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    if (!(task->frame % 15)) {
        while (!(odinSwordTargetMask & 1 << task->state)) {
            task->state++;
        }
        if (hitTargetMask & 1 << task->state) {
            odinSwordSavedFlags[task->state] = battleActorStates[task->state].displayFlags;
            battleActorStates[task->state].displayFlags |= 0x10;
            PlayEffectSound(32, 64, 419);
        } else {
            ShowTargetHit(task->state);
        }
        GetActorBonePosition(task->state, battleActorStates[task->state].centerPart, (PointWork *)&odinSwordTargetX);
        if (0) {
            tilt = 512;
        } else {
            tilt = rand() % 0x400 - 512;
        }
        odinSwordEyeWork->x = tilt;
        odinSwordEyeWork->y = 0x400;
        odinSwordEyeWork->z = -(rand() & 0x7ff);
        PsxRotMatrixYXZ((EffectScratchVector *)odinSwordEyeWork, (PsxMatrix *)((int)odinSwordEyeWork + 8));
        odinSwordEyeWork->x = battleActorStates[task->state].bodyRadius * 20;
        odinSwordEyeWork->y = 0;
        odinSwordEyeWork->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)odinSwordEyeWork + 8), (EffectScratchVector *)odinSwordEyeWork, odinSwordEyeWork);
        *(s16 *)&odinSwordEyeX = odinSwordEyeWork->x + *(s16 *)&odinSwordTargetX;
        odinSwordEyeY = odinSwordEyeWork->y + odinSwordTargetY;
        *(s16 *)&odinSwordEyeZ = odinSwordEyeWork->z + *(s16 *)&odinSwordTargetZ;
    } else if (task->frame % 15 == 3) {
        if (hitTargetMask & 1 << task->state) {
            cutState = (s16 *)(StartEffectTask((int)DrawOdinSwordCutTarget) * 32 + (int)&effectTasks[0].state);
            *cutState = task->state;
            task->state++;
        } else {
            task->state++;
        }
    }
    *(int *)&cameraEyeX = odinSwordEyeX;
    *(int *)&cameraEyeZ = odinSwordEyeZ;
    *(int *)&cameraTargetX = odinSwordTargetX;
    *(int *)&cameraTargetZ = odinSwordTargetZ;
    task->frame++;
    if (task->frame >= odinSwordCutFrames) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws a target that is cut in two halves which slide apart.
 * HOW: In the first frame a picture of the target is asked for, the target gets its old display
 *      flags back, its special look is ended and the screen goes dark. Then the screen gets
 *      light in 3 frames and the two halves of the picture are drawn, the upper one going to
 *      the right and the lower one to the left, 8 pixels per frame and a little less each time.
 *      The line of the cut has a slope of 0. After 8 frames the task ends. A colour is made
 *      darker in the last two frames, but the packets do not use it.
 * Entry: the task slot of the running effect (currentEffectTask); state is the target.
 * Exit: nothing. */
/* @implements 0x004A9BA2 ff7 DrawOdinSwordCutTarget */
void DrawOdinSwordCutTarget(void)
{
    int curUnused[4];
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    if (!(odinSwordCutWorkReady & 1)) {
        odinSwordCutWorkReady |= 1;
        odinSwordCutWork = (EffectScratchWork *)GetScratchpad(0);
    }
    frames = task->frame;
    if (!frames) {
        if (battleResolutionMode != 2) {
            odinSwordPictureX = battleViewX;
            odinSwordPictureY = battleViewY;
            odinSwordPictureHeight = 128;
            odinSwordPictureWidth = odinSwordPictureHeight;
        } else {
            odinSwordPictureX = battleViewX;
            odinSwordPictureY = battleViewY;
            odinSwordPictureHeight = 256;
            odinSwordPictureWidth = odinSwordPictureHeight;
        }
        if (!battlePaused) {
            CopyOdinSwordTarget(task->state, (PsxShortVector *)&odinSwordPictureX, (ScratchCorners *)((int)task + 4));
            battleActorStates[task->state].displayFlags = odinSwordSavedFlags[task->state];
            EndActorSpecialLook(task->state);
            odinSwordCutSlope = 0;
            InitOdinSwordCutHalves((OdinSwordCutPlace *)((int)task + 4), odinSwordCutSlope);
            odinSwordUpperOffset = 0;
            odinSwordLowerOffset = 0;
            odinSwordCutSpeed = 8;
            odinSwordCutColour = 0x2c808080;
            odinSwordCutColourStep = 64;
            odinSwordCutColourStep |= odinSwordCutColourStep << 16 | odinSwordCutColourStep * 256;
            FadeScreenToWhite(1);
        }
    } else if (frames < 1) {
    } else {
        frames--;
        if (frames < 6) {
            if (!frames) {
                FadeScreenFromWhite(3);
            }
            odinSwordUpperOffset += odinSwordCutSpeed;
            odinSwordLowerOffset -= odinSwordCutSpeed;
            odinSwordCutSpeed = odinSwordCutSpeed * 0xff0 >> 12;
            MoveOdinSwordCutHalf(odinSwordUpperOffset, odinSwordCutSlope, odinSwordCutSet, 0);
            MoveOdinSwordCutHalf(odinSwordLowerOffset, odinSwordCutSlope, odinSwordCutSet, 1);
        } else {
            frames -= 6;
            if (frames < 2) {
                odinSwordUpperOffset += odinSwordCutSpeed;
                odinSwordLowerOffset -= odinSwordCutSpeed;
                odinSwordCutSpeed = odinSwordCutSpeed * 0xff0 >> 12;
                odinSwordCutColour -= odinSwordCutColourStep;
                MoveOdinSwordCutHalf(odinSwordUpperOffset, odinSwordCutSlope, odinSwordCutSet, 0);
                MoveOdinSwordCutHalf(odinSwordLowerOffset, odinSwordCutSlope, odinSwordCutSet, 1);
            } else {
                task->state = 0xffff;
                return;
            }
        }
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(odinSwordPictureSlot));
        SetPrimitiveSprite(11, 1, (int)GetEffectTexture(odinSwordPictureSlot));
        ((int (*)(int, int))SetPrimitiveDepth)(*(int *)&odinSwordCutDepth, *(int *)&odinSwordCutInverseW);
        DrawPsxPrimitive((PsxPacket *)&odinSwordCutQuads[odinSwordCutSet]);
        ((int (*)(int, int))SetPrimitiveDepth)(*(int *)&odinSwordCutDepth, *(int *)&odinSwordCutInverseW);
        DrawPsxPrimitive((PsxPacket *)(odinSwordCutSet * 80 + (int)odinSwordLowerQuad));
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Asks for a picture of one target as it stands now, to be cut in two.
 * HOW: Frees the picture of the target before. The middle of the target is carried to the
 *      screen, and its depth is kept for the drawing. The request asks for the model of the
 *      actor in its present pose, 128 pixels square round that point, or 256 pixels square in
 *      the high mode. The viewport depends on the screen mode; mode 1 has edges of 160 and 120.
 *      The matrix of the actor is written first and then replaced by the saved view matrix. The
 *      numbers for the line 37 or 74 and for the height 166 or 332 are set and not used.
 * Entry: the actor, the rectangle with the size, and the place for the point on the screen.
 * Exit: nothing; the number of the picture is kept, -1 when there is none. */
/* @implements 0x004A9F41 ff7 CopyOdinSwordTarget */
void CopyOdinSwordTarget(int actor, PsxShortVector *area, ScratchCorners *screenPlace)
{
    int spare[8];
    int topLine;
    int fullHeightKept;
    int screenCentre;
    int screenWidth;
    int edgeYUsed;
    int pictureHeightHere;
    int marginX;
    int theDrawResources;
    PictureCopyRequest *picture;
    PsxTurnMatrix *partMatrix;
    int flags;
    int interpolation;

    if (odinSwordPictureSlot >= 0) {
        ReleaseEffectTexture(odinSwordPictureSlot);
        odinSwordPictureSlot = -1;
    }
    GetActorBoneMatrix(actor, 0, (PsxTurnMatrix *)((int)actorBoneRotations + actor * 0x1aec + battleActorStates[actor].centerPart * 52));
    partMatrix = (PsxTurnMatrix *)((int)actorBoneRotations + actor * 0x1aec + battleActorStates[actor].centerPart * 52);
    PsxSetRotMatrix(partMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)partMatrix);
    UpdateGteMatrices();
    screenPlace->corner0Z = PsxRotTransPersKeepDepth((EffectScratchVector *)odinSwordMiddleOffset, screenPlace, (EffectScratchWork *)&interpolation, &flags);
    odinSwordCutDepth = PsxGetLastDepth();
    odinSwordCutInverseW = PsxGetLastInverseW();
    if (battleResources && *(int *)battleResources) {
        theDrawResources = *(int *)battleResources;
        picture = TakeEffectTexture();
        if (picture) {
            picture->source = 2;
            picture->animationFrame = battleActorStates[actor].animationFrame;
            picture->animation = *(int *)((char *)*(int *)((char *)battleActorStates[actor].model + 12) + battleActorStates[actor].animationIndex * 4);
            picture->skeleton = *(int *)((char *)battleActorStates[actor].model + 4);
            PsxMatrixToTransposedFloat(partMatrix, (Matrix4 *)((int)picture + 136));
            picture->colourKeyOn = 1;
            picture->textureKind = 12;
            picture->blendKind = 1;
            picture->blendKind = 4;
            switch (battleResolutionMode) {
            case 0:
                screenCentre = 0;
                topLine = 37;
                marginX = 0;
                edgeYUsed = 0;
                screenWidth = 320;
                fullHeightKept = 240;
                pictureHeightHere = 166;
                break;
            case 1:
                screenCentre = 0;
                topLine = 37;
                marginX = 160;
                edgeYUsed = 120;
                screenWidth = 320;
                fullHeightKept = 240;
                pictureHeightHere = 166;
                break;
            case 2:
                screenCentre = 0;
                topLine = 74;
                marginX = 0;
                edgeYUsed = 0;
                screenWidth = 640;
                fullHeightKept = 480;
                pictureHeightHere = 332;
            }
            picture->left = area->x;
            picture->top = area->y;
            picture->width = area->z;
            picture->height = area->height;
            picture->viewportX = marginX;
            picture->viewportY = edgeYUsed;
            picture->centreX = screenCentre;
            if (battleResolutionMode == 2) {
                picture->viewportWidth = screenWidth;
                picture->viewportHeight = fullHeightKept;
                picture->projectionHeight = 0;
                picture->centreX = screenCentre;
                picture->centreY = 0;
                picture->left = screenPlace->corner0X - 128;
                picture->top = screenPlace->corner0Y - 128;
                *(Block64 *)((char *)picture + 136) = *(Block64 *)((char *)actorViewMatrices + actor * 6892);
                *(Block116 *)((char *)picture + 20) = *(Block116 *)((char *)savedActorModelStates + actor * 116);
                picture->bonePlacesOut = 0;
                picture->boneMatricesOut = 0;
            } else if (battleResolutionMode == 1) {
                picture->viewportWidth = screenWidth;
                picture->viewportHeight = fullHeightKept;
                picture->projectionHeight = 0;
                picture->centreX = screenCentre;
                picture->centreY = 0;
                picture->left = screenPlace->corner0X - 64;
                picture->top = screenPlace->corner0Y - 64;
                *(Block64 *)((char *)picture + 136) = *(Block64 *)((char *)actorViewMatrices + actor * 6892);
                *(Block116 *)((char *)picture + 20) = *(Block116 *)((char *)savedActorModelStates + actor * 116);
                picture->bonePlacesOut = 0;
                picture->boneMatricesOut = 0;
            } else {
                picture->viewportWidth = screenWidth;
                picture->viewportHeight = fullHeightKept;
                picture->projectionHeight = 0;
                picture->centreX = screenCentre;
                picture->centreY = 0;
                picture->left = screenPlace->corner0X - 64;
                picture->top = screenPlace->corner0Y - 64;
                *(Block64 *)((char *)picture + 136) = *(Block64 *)((char *)actorViewMatrices + actor * 6892);
                *(Block116 *)((char *)picture + 20) = *(Block116 *)((char *)savedActorModelStates + actor * 116);
                picture->bonePlacesOut = 0;
                picture->boneMatricesOut = 0;
            }
            picture->stepX = 1;
            picture->stepY = 1;
            odinSwordPictureSlot = picture->slot;
        }
    }
}

/* WHAT IT DOES: Prepares the two quads that show the halves of a cut target.
 * HOW: Both use the picture of the target; the upper one ends and the lower one begins at the
 *      line of the cut, which goes through the middle with the slope that is given. The texture
 *      places are halved unless the battle is in its high mode, because the picture is half as
 *      large. The corners on the screen are kept in a list of their own.
 * Entry: the place of the target on the screen and the slope.
 * Exit: nothing; the packets and the corners are set. */
/* @implements 0x004AA486 ff7 InitOdinSwordCutHalves */
void InitOdinSwordCutHalves(OdinSwordCutPlace *screenPlace, int slope)
{
    int j;
    int set;
    int farHalf;
    int nearHalf;

    for (set = 0; set < 1; set++) {
        for (j = 0; j < 2; j++) {
            *(int *)((char *)odinSwordCutQuads + set * 80 + j * 40) = 0x9000000;
            *(int *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 4) = 0x2c808080;
            *(s16 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 22) = 300;
            *(u8 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 28) = 0;
            *(u8 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 12) = 0;
            *(u8 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 36) = 255;
            *(u8 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 20) = 255;
            if (battleResolutionMode != 2) {
                *(u8 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 12) >>= 1;
                *(u8 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 20) >>= 1;
                *(u8 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 28) >>= 1;
                *(u8 *)((char *)odinSwordCutQuads + set * 80 + j * 40 + 36) >>= 1;
            }
        }
        odinSwordCutQuads[set].upperV1 = 0;
        odinSwordCutQuads[set].upperV0 = 0;
        odinSwordCutQuads[set].lowerV0 = (slope * -128 >> 12) + 128;
        odinSwordCutQuads[set].upperV2 = odinSwordCutQuads[set].lowerV0;
        odinSwordCutQuads[set].lowerV1 = (slope * 127 >> 12) + 128;
        odinSwordCutQuads[set].upperV3 = odinSwordCutQuads[set].lowerV1;
        odinSwordCutQuads[set].lowerV3 = 255;
        odinSwordCutQuads[set].lowerV2 = 255;
        if (battleResolutionMode != 2) {
            odinSwordCutQuads[set].upperV2 >>= 1;
            odinSwordCutQuads[set].lowerV0 >>= 1;
            odinSwordCutQuads[set].upperV3 >>= 1;
            odinSwordCutQuads[set].lowerV1 >>= 1;
            odinSwordCutQuads[set].lowerV2 >>= 1;
            odinSwordCutQuads[set].lowerV3 >>= 1;
        }
    }
    if (battleResolutionMode == 2) {
        nearHalf = 128;
        farHalf = 127;
    } else {
        nearHalf = 64;
        farHalf = 63;
    }
    odinSwordLowerX2 = screenPlace->x - nearHalf;
    odinSwordLowerX0 = odinSwordLowerX2;
    odinSwordCutCorners[0].x2 = odinSwordLowerX0;
    odinSwordCutCorners[0].x0 = odinSwordCutCorners[0].x2;
    odinSwordLowerX3 = screenPlace->x + farHalf;
    odinSwordLowerX1 = odinSwordLowerX3;
    odinSwordCutCorners[0].x3 = odinSwordLowerX1;
    odinSwordCutCorners[0].x1 = odinSwordCutCorners[0].x3;
    odinSwordCutCorners[0].y1 = screenPlace->y - nearHalf;
    odinSwordCutCorners[0].y0 = odinSwordCutCorners[0].y1;
    odinSwordLowerY0 = screenPlace->y + (slope * -nearHalf >> 12);
    odinSwordCutCorners[0].y2 = odinSwordLowerY0;
    odinSwordLowerY1 = screenPlace->y + (slope * farHalf >> 12);
    odinSwordCutCorners[0].y3 = odinSwordLowerY1;
    odinSwordLowerY3 = screenPlace->y + farHalf;
    odinSwordLowerY2 = odinSwordLowerY3;
}

/* WHAT IT DOES: Places the four corners of one half of the cut target, moved along the line of
 *      the cut.
 * HOW: The horizontal offset is added to the base corners. The vertical one is the offset times
 *      the slope. With a slope below 0 the offset changes its sign. Two corners share each
 *      horizontal position, so the value is stored in one and copied to the other.
 * Entry: the offset, the slope, the set of packets and the half.
 * Exit: nothing; the quad is changed. */
/* @implements 0x004AA87D ff7 MoveOdinSwordCutHalf */
void MoveOdinSwordCutHalf(int offset, int slope, int set, int half)
{
    int lift;

    if (slope < 0) {
        offset = -offset;
    }
    lift = slope * offset >> 12;
    *(s16 *)((char *)odinSwordCutQuads + set * 80 + half * 40 + 8) = *(s16 *)((char *)odinSwordCutQuads + set * 80 + half * 40 + 24) = odinSwordCutCorners[half].x0 + offset;
    *(s16 *)((char *)odinSwordCutQuads + set * 80 + half * 40 + 16) = *(s16 *)((char *)odinSwordCutQuads + set * 80 + half * 40 + 32) = odinSwordCutCorners[half].x1 + offset;
    *(s16 *)((char *)odinSwordCutQuads + set * 80 + half * 40 + 10) = odinSwordCutCorners[half].y0 + lift;
    *(s16 *)((char *)odinSwordCutQuads + set * 80 + half * 40 + 18) = odinSwordCutCorners[half].y1 + lift;
    *(s16 *)((char *)odinSwordCutQuads + set * 80 + half * 40 + 26) = odinSwordCutCorners[half].y2 + lift;
    *(s16 *)((char *)odinSwordCutQuads + set * 80 + half * 40 + 34) = odinSwordCutCorners[half].y3 + lift;
}

/* WHAT IT DOES: Holds the animation of all targets, or lets it go on.
 * HOW: Turns bit 2 of their flags round, so every second call undoes the one before.
 * Entry: none; reads the mask of the targets.
 * Exit: nothing. */
/* @implements 0x004AA9CA ff7 ToggleOdinSwordTargetsHeld */
void ToggleOdinSwordTargetsHeld(void)
{
    int target;

    for (target = 0; target < 10; target++) {
        if (odinSwordTargetMask & 1 << target) {
            actorLooks[target].flags ^= 2;
        }
    }
}

/* WHAT IT DOES: Whitens the stage for 6 frames when the sword strikes.
 * HOW: The stage fades fully to a middle grey in the first frame; six frames later it is half
 *      faded to black and the task ends.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004AAA1F ff7 FlashOdinSwordStage */
void FlashOdinSwordStage(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            stageColourRed = 128;
            stageColourGreen = 128;
            stageColourBlue = 128;
            stageFadeLevel = 0x1000;
        } else if (task->frame == 6) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            stageFadeLevel = 0x800;
            task->state = 0xffff;
        }
        task->frame++;
    }
}

#include "game.h"

/* WHAT IT DOES: Loads the drawings of this summon: 28 drawings (flashes, sky, wind, breath,
 *      rings of light and explosions) from the folder SUMMON/VAHAMUT.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the summon are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00497700 ff7 LoadBahamutDrawings */
void LoadBahamutDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !bahamutDrawings) {
        fileCount = 28;
        files = bahamutDrawingFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SUMMON/VAHAMUT", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&bahamutDrawings, (void *)drawResources);
        LoadSoundSets(bahamutSounds);
    }
}

/* WHAT IT DOES: Moves one corner of the model of the sky towards its place in a second shape.
 * HOW: The share of the way is a counter in 40ths, which goes up to 30. It starts from the
 *      corner's own place each time. ForEachVertexWithNormal calls it for every corner.
 * Entry: the number of the corner, its own place, and where the new place goes.
 * Exit: nothing; the new place is set. */
/* @implements 0x004977A1 ff7 BendBahamutSky */
void BendBahamutSky(int corner, FloatVector *ownPlace, FloatVector *newPlace)
{
    float share;
    PsxShortVector *goal;

    share = (float)bahamutSkyBend / 40.0f;
    goal = (PsxShortVector *)((int)bahamutSkyShape + corner * 8);
    newPlace->x = ((float)goal->x - ownPlace->x) * share + ownPlace->x;
    newPlace->y = ((float)goal->y - ownPlace->y) * share + ownPlace->y;
    newPlace->z = ((float)goal->z - ownPlace->z) * share + ownPlace->z;
}

/* WHAT IT DOES: Starts the pictures and sounds of the summon Bahamut.
 * HOW: Keeps the place for the next packet, loads the drawings when needed, puts the corners of
 *      the sky back to their own places and starts the scene.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00497829 ff7 StartBahamutSummon */
int StartBahamutSummon(int targetMask, int actor)
{
    DrawingList *skyModel;

    bahamutPacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    LoadBahamutDrawings();
    skyModel = GetDrawingOfSet(2, bahamutDrawings);
    if (skyModel) {
        bahamutSkyBend = 0;
        ForEachVertexWithNormal((int)BendBahamutSky, (DrawnPolygonSet *)skyModel->contents);
    }
    StartBahamutScene(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Bahamut himself, the scene and the camera.
 * HOW: The scene has its middle on the line x = 0, 10000 units from the middle of the targets
 *      on the actor's side, and is turned round when the actor has the larger z. The turn is
 *      not put back to 0 in the other case. One of two camera scripts is taken at random. Bit 8
 *      of the stage's hide flags is set.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing; the tasks run. */
/* @implements 0x00497889 ff7 StartBahamutScene */
void StartBahamutScene(int targetMask, int actor)
{
    int middle;
    s16 centreZ;

    GetTargetsCentre(bahamutTargetMask = targetMask, (PointWork *)&middle);
    if (centreZ < battleActorStates[actor].z) {
        bahamutSceneZ = centreZ + 0x2710;
        bahamutSceneTurnY = 0x800;
    } else {
        bahamutSceneZ = centreZ - 0x2710;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)bahamutSceneTurn, (PsxMatrix *)bahamutSceneMatrix);
    StartEffectTask((int)MoveBahamut);
    StartEffectTask((int)RunBahamutScene);
    if (rand() & 0x100) {
        StartBahamutCamera((int)bahamutCameraScriptA, (int)bahamutSceneMatrix, actor);
    } else {
        StartBahamutCamera((int)bahamutCameraScriptB, (int)bahamutSceneMatrix, actor);
    }
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera of Bahamut by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names no actor.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x00497967 ff7 StartBahamutCamera */
void StartBahamutCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunBahamutCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of Bahamut.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there along an ease curve,
 *      6 hangs the point on an actor and a part of its body, 7 lets go of it, 8 sets the view
 *      distance, 9 leaves the camera alone for some frames; any other word ends the task. Then
 *      both points move on by a frame. The places are carried through the matrix of the scene;
 *      a point that hangs on an actor is only turned by it and then added to the actor's place.
 *      Without a matrix the places are used as they are.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x004979A7 ff7 RunBahamutCamera */
void RunBahamutCamera(void)
{
    s16 word;
    int curUnused[66];
    PsxShortVector *otherEnd;
    int notUsed;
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
            bahamutCameraEyeCommandFrames = 0;
            bahamutCameraTargetCommandFrames = 0;
            bahamutCameraEyeActor = 0xffff;
            bahamutCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!bahamutCameraEyeCommandFrames || !bahamutCameraTargetCommandFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                bahamutMovingPoint = (BahamutCameraPoint *)&bahamutCameraEye;
                bahamutOtherPoint = (BahamutCameraPoint *)&bahamutCameraTarget;
            } else {
                bahamutMovingPoint = (BahamutCameraPoint *)&bahamutCameraTarget;
                bahamutOtherPoint = (BahamutCameraPoint *)&bahamutCameraEye;
            }
            bahamutMovingPoint->command = word & ~0xc0;
            switch ((u32)bahamutMovingPoint->command) {
            case 0:
                bahamutMovingPoint->framesLeft = ReadBahamutCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                bahamutMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                bahamutMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                bahamutMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                bahamutMovingPoint->framesLeft = ReadBahamutCameraFrames((int *)((int)cameraTask + 12));
                bahamutMovingPoint->stepX = (*cameraTask->script - bahamutMovingPoint->x) / bahamutMovingPoint->framesLeft;
                cameraTask->script++;
                bahamutMovingPoint->stepY = (*cameraTask->script - bahamutMovingPoint->y) / bahamutMovingPoint->framesLeft;
                cameraTask->script++;
                bahamutMovingPoint->stepZ = (*cameraTask->script - bahamutMovingPoint->z) / bahamutMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = bahamutOtherPoint->x - bahamutMovingPoint->x;
                place->y = bahamutOtherPoint->y - bahamutMovingPoint->y;
                place->z = bahamutOtherPoint->z - bahamutMovingPoint->z;
                bahamutMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)bahamutMovingPoint + 24) = *(Block8 *)((char *)bahamutMovingPoint + 16);
                bahamutMovingPoint->framesLeft = ReadBahamutCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                bahamutMovingPoint->stepX = (place->x - bahamutMovingPoint->x) / bahamutMovingPoint->framesLeft;
                bahamutMovingPoint->stepY = (place->y - bahamutMovingPoint->y) / bahamutMovingPoint->framesLeft;
                bahamutMovingPoint->stepZ = (place->z - bahamutMovingPoint->z) / bahamutMovingPoint->framesLeft;
                switch (bahamutOtherPoint->command) {
                case 2:
                    otherEnd->x = bahamutOtherPoint->x + bahamutOtherPoint->stepX * bahamutOtherPoint->framesLeft;
                    otherEnd->y = bahamutOtherPoint->y + bahamutOtherPoint->stepY * bahamutOtherPoint->framesLeft;
                    otherEnd->z = bahamutOtherPoint->z + bahamutOtherPoint->stepZ * bahamutOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = bahamutOtherPoint->x;
                    otherEnd->y = bahamutOtherPoint->y;
                    otherEnd->z = bahamutOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                bahamutMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - bahamutMovingPoint->progress) / bahamutMovingPoint->framesLeft;
                break;
            case 4:
                bahamutMovingPoint->framesLeft = ReadBahamutCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - bahamutMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - bahamutMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - bahamutMovingPoint->z;
                cameraTask->script++;
                bahamutMovingPoint->baseX = (place->x - bahamutMovingPoint->stepX * bahamutMovingPoint->framesLeft) * 2 / (bahamutMovingPoint->framesLeft * bahamutMovingPoint->framesLeft);
                bahamutMovingPoint->baseY = (place->y - bahamutMovingPoint->stepY * bahamutMovingPoint->framesLeft) * 2 / (bahamutMovingPoint->framesLeft * bahamutMovingPoint->framesLeft);
                bahamutMovingPoint->baseZ = (place->z - bahamutMovingPoint->stepZ * bahamutMovingPoint->framesLeft) * 2 / (bahamutMovingPoint->framesLeft * bahamutMovingPoint->framesLeft);
                break;
            case 5:
                bahamutMovingPoint->framesLeft = ReadBahamutCameraFrames((int *)((int)cameraTask + 12));
                bahamutMovingPoint->easeCurve = *cameraTask->script;
                cameraTask->script++;
                bahamutMovingPoint->progress = 0;
                bahamutMovingPoint->progressStep = 0x1000 / bahamutMovingPoint->framesLeft;
                bahamutMovingPoint->baseX = bahamutMovingPoint->x;
                bahamutMovingPoint->baseY = bahamutMovingPoint->y;
                bahamutMovingPoint->baseZ = bahamutMovingPoint->z;
                bahamutMovingPoint->stepX = *cameraTask->script - bahamutMovingPoint->x;
                cameraTask->script++;
                bahamutMovingPoint->stepY = *cameraTask->script - bahamutMovingPoint->y;
                cameraTask->script++;
                bahamutMovingPoint->stepZ = *cameraTask->script - bahamutMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(bahamutMovingPoint->actor = *cameraTask->script++)) {
                    bahamutMovingPoint->actor = cameraTask->actorOrPage;
                }
                bahamutMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                bahamutMovingPoint->actor = 0xffff;
                break;
            case 9:
                bahamutMovingPoint->framesLeft = ReadBahamutCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 8:
                battleViewDistance = *cameraTask->script;
                cameraTask->script++;
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        bahamutMovingPoint = (BahamutCameraPoint *)&bahamutCameraEye;
        bahamutOtherPoint = (BahamutCameraPoint *)&bahamutCameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)bahamutMovingPoint->command) {
            case 0:
                break;
            case 4:
                bahamutMovingPoint->stepX += bahamutMovingPoint->baseX;
                bahamutMovingPoint->stepY += bahamutMovingPoint->baseY;
                bahamutMovingPoint->stepZ += bahamutMovingPoint->baseZ;
            case 2:
                bahamutMovingPoint->x += bahamutMovingPoint->stepX;
                bahamutMovingPoint->y += bahamutMovingPoint->stepY;
                bahamutMovingPoint->z += bahamutMovingPoint->stepZ;
                break;
            case 3:
                bahamutMovingPoint->baseX += bahamutMovingPoint->stepX;
                bahamutMovingPoint->baseY += bahamutMovingPoint->stepY;
                bahamutMovingPoint->baseZ += bahamutMovingPoint->stepZ;
                bahamutMovingPoint->progress += bahamutMovingPoint->progressStep;
                thisWide->x = bahamutOtherPoint->x - bahamutMovingPoint->baseX;
                thisWide->y = bahamutOtherPoint->y - bahamutMovingPoint->baseY;
                thisWide->z = bahamutOtherPoint->z - bahamutMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                bahamutMovingPoint->x = bahamutOtherPoint->x - (place->x * bahamutMovingPoint->progress >> 12);
                bahamutMovingPoint->y = bahamutOtherPoint->y - (place->y * bahamutMovingPoint->progress >> 12);
                bahamutMovingPoint->z = bahamutOtherPoint->z - (place->z * bahamutMovingPoint->progress >> 12);
                break;
            case 5:
                bahamutMovingPoint->progress += bahamutMovingPoint->progressStep;
                progress = bahamutMovingPoint->progress;
                progress = EaseBahamutMove(progress, bahamutMovingPoint->easeCurve);
                bahamutMovingPoint->x = bahamutMovingPoint->baseX + (bahamutMovingPoint->stepX * progress >> 12);
                bahamutMovingPoint->y = bahamutMovingPoint->baseY + (bahamutMovingPoint->stepY * progress >> 12);
                bahamutMovingPoint->z = bahamutMovingPoint->baseZ + (bahamutMovingPoint->stepZ * progress >> 12);
            }
            bahamutMovingPoint->framesLeft--;
            bahamutMovingPoint = (BahamutCameraPoint *)&bahamutCameraTarget;
            bahamutOtherPoint = (BahamutCameraPoint *)&bahamutCameraEye;
        }
    }
    if (cameraTask->parentMatrix) {
        if (bahamutCameraEye != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (bahamutCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&bahamutCameraEyeX, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&bahamutCameraEyeX, thisWide);
                if (bahamutCameraEyeBone != -1) {
                    GetActorBonePosition(bahamutCameraEyeActor, bahamutCameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[bahamutCameraEyeActor].x;
                    place->y = battleActorStates[bahamutCameraEyeActor].y;
                    place->z = battleActorStates[bahamutCameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (bahamutCameraTarget != 9) {
            if (bahamutCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&bahamutCameraTargetX, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&bahamutCameraTargetX, thisWide);
                if (bahamutCameraTargetBone != -1) {
                    GetActorBonePosition(bahamutCameraTargetActor, bahamutCameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[bahamutCameraTargetActor].x;
                    place->y = battleActorStates[bahamutCameraTargetActor].y;
                    place->z = battleActorStates[bahamutCameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (bahamutCameraEye != 9) {
            *(int *)&cameraEyeX = bahamutCameraEyeX;
            *(int *)&cameraEyeZ = bahamutCameraEyeZ;
        }
        if (bahamutCameraTarget != 9) {
            *(int *)&cameraTargetX = bahamutCameraTargetX;
            *(int *)&cameraTargetZ = bahamutCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; the table is
 *      not filled here.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x004988ED ff7 ReadBahamutCameraFrames */
s16 ReadBahamutCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = bahamutCameraFrames[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress of 0 to 0x1000 into one that speeds up or slows down.
 * HOW: The high byte of the curve says how often a quarter of a sine wave is put on it:
 *      positive slows down at the end, negative is done from the other end and slows down at
 *      the start. The low byte mixes the bent progress with the even one, in 256ths.
 * Entry: the progress and the curve.
 * Exit: the bent progress. */
/* @implements 0x00498927 ff7 EaseBahamutMove */
int EaseBahamutMove(int progress, int curve)
{
    int evenProgress;
    int thePasses;
    int pass;

    evenProgress = progress;
    if (curve > 0) {
        thePasses = curve >> 8;
        for (pass = 0; pass < thePasses; pass++) {
            progress = PsxSin(progress / 4);
        }
    } else {
        curve = -curve;
        thePasses = curve >> 8;
        progress = 0x1000 - progress;
        for (pass = 0; pass < thePasses; pass++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    }
    thePasses = (curve & 0xff) + 1;
    progress = progress * thePasses + evenProgress * (256 - thePasses) >> 8;
    return progress;
}

/* WHAT IT DOES: Runs the summon Bahamut frame by frame: he comes down from a dark sky, gathers
 *      light and breathes a beam that ends in explosions.
 * HOW: The stage goes black in frames 0 to 4 and is hidden from frame 9 on. Frame 10 starts the
 *      flashes and the sky with the first sound, 85 the wind round Bahamut, 145 the second
 *      sound. At 155 the stage is shown again and gets half light in 55 frames. At 250 streaks
 *      of light run together before his mouth and at 255 a circle of light grows there, with
 *      the third sound. At 285 he breathes. At 315 the explosions begin and the camera shakes;
 *      in every other of ten frames a ball of fire, a ring and a light start at one random
 *      place. At 330 the targets get their hits, and at 360 the stage is whole again and the
 *      last sounds are freed.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00498A06 ff7 RunBahamutScene */
void RunBahamutScene(void)
{
    MovingEffectTask *newTask;
    EffectScratchWork *theScratchPoint;
    int index;
    int curUnused;
    EffectTask *task;
    int spare;
    int frames;
    ShownEffectTask *ring;

    task = &effectTasks[currentEffectTask];
    if (!(bahamutSpareWorkReady & 1)) {
        bahamutSpareWorkReady |= 1;
        bahamutSpareWork = (EffectScratchWork *)GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, bahamutSceneMatrix, (PsxMatrixNode *)bahamutViewMatrix);
    if (battlePaused) {
    } else {
        theScratchPoint = (EffectScratchWork *)GetScratchpad(0);
        spare = (int)theScratchPoint + 8;
        frames = task->frame;
        if (frames < 10) {
            if (!frames) {
                stageColourBlue = 0;
                stageColourGreen = stageColourBlue;
                stageColourRed = stageColourGreen;
                FadeStageBrightness(0x1000, 5);
            }
            if (frames == 9) {
                stageHideFlags |= 7;
            }
        } else {
            frames -= 10;
            if (frames < 45) {
                if (!frames) {
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutFlashes)];
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutSky)];
                }
                if (!frames) {
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                frames -= 45;
                if (frames < 30) {
                } else {
                    frames -= 30;
                    if (frames < 10) {
                        if (!frames) {
                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutWind)];
                        }
                    } else {
                        frames -= 10;
                        if (frames < 60) {
                            if (frames == 50) {
                                PlayEffectSound(34, 64, 1);
                            }
                        } else {
                            frames -= 60;
                            if (frames < 55) {
                                if (!frames) {
                                    stageHideFlags &= 0xf8;
                                    FadeStageBrightness(0x800, 55);
                                    stageColourRed = 0;
                                    stageColourGreen = 0;
                                    stageColourBlue = 0;
                                }
                            } else {
                                frames -= 55;
                                if (frames < 35) {
                                } else {
                                    frames -= 35;
                                    if (frames < 40) {
                                        if (frames == 10) {
                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutCharge)];
                                        }
                                        if (frames == 5) {
                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutStreaks)];
                                        }
                                        if (frames == 10) {
                                            PlayEffectSound(34, 64, 2);
                                            UnloadSoundEffect(636, 0);
                                            UnloadSoundEffect(637, 0);
                                            UnloadSoundEffect(638, 0);
                                        }
                                    } else {
                                        frames -= 40;
                                        if (frames < 5) {
                                            if (!frames) {
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutBreath)];
                                                newTask->stepZ = 0;
                                                newTask->stepY = 0;
                                                newTask->stepX = 0;
                                            }
                                        } else {
                                            frames -= 5;
                                            if (frames < 15) {
                                            } else {
                                                frames -= 15;
                                                if (frames < 10) {
                                                } else {
                                                    frames -= 10;
                                                    if (frames < 15) {
                                                        if (!frames) {
                                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutBombs)];
                                                            StartBahamutCameraShake(100, 0, 15, 30);
                                                        }
                                                        if (frames < 10 && !(frames % 2)) {
                                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutBlast)];
                                                            newTask->x = rand() % 0x1770 - 0xbb8;
                                                            newTask->y = rand() % 0x1388 - 0x1388;
                                                            newTask->z = rand() % 0x1770 + 0x1b58;
                                                            newTask->stepX = rand() & 0xfff;
                                                            newTask->stepY = rand() & 0xfff;
                                                            newTask->stepZ = rand() & 0xfff;
                                                            newTask->stepC = rand() % 128 + 256;
                                                            newTask->valueC = newTask->stepC;
                                                            ring = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutBlastRing)];
                                                            *(Block8 *)((char *)ring + 4) = *(Block8 *)((char *)newTask + 4);
                                                            *(Block8 *)((char *)ring + 12) = *(Block8 *)((char *)newTask + 12);
                                                            ring->stepC = rand() % 512 + 0x400;
                                                            ring->valueC = ring->stepC;
                                                            ring = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutLight)];
                                                            *(Block8 *)((char *)ring + 4) = *(Block8 *)((char *)newTask + 4);
                                                            ring->valueC = 0x1000;
                                                        }
                                                        if (!frames) {
                                                            PlayEffectSound(34, 64, 3);
                                                            UnloadSoundEffect(639, 1);
                                                            UnloadSoundEffect(640, 1);
                                                            UnloadSoundEffect(641, 1);
                                                        }
                                                    } else {
                                                        frames -= 15;
                                                        if (frames < 30) {
                                                            if (!frames) {
                                                                for (index = 0; index < 10; index++) {
                                                                    if (bahamutTargetMask & 1 << index) {
                                                                        ShowTargetHit(index);
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            FadeStageBrightness(0, 5);
                                                            stageHideFlags = 0;
                                                            task->state = 0xffff;
                                                            UnloadSoundEffect(642, 2);
                                                            UnloadSoundEffect(643, 2);
                                                            UnloadSoundEffect(644, 2);
                                                            UnloadSoundEffect(645, 3);
                                                            UnloadSoundEffect(646, 3);
                                                            UnloadSoundEffect(647, 3);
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
        task->frame++;
    }
}

/* WHAT IT DOES: Starts a shake of the camera.
 * HOW: The four values are put in the task that shakes it.
 * Entry: the strength, and the frames in which it grows, stays and dies away.
 * Exit: nothing. */
/* @implements 0x0049901F ff7 StartBahamutCameraShake */
void StartBahamutCameraShake(s16 strength, s16 growFrames, s16 stayFrames, s16 fadeFrames)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)ShakeBahamutCamera)];
    task->x = strength;
    task->y = growFrames;
    task->z = stayFrames;
    task->valueA = fadeFrames;
}

/* WHAT IT DOES: Shakes the camera up and down.
 * HOW: x of the task is the strength, y, z and valueA are the frames in which it grows, stays
 *      and dies away. The camera goes down in one frame and up in the next.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049906E ff7 ShakeBahamutCamera */
void ShakeBahamutCamera(void)
{
    int theProgress;
    EffectTask *task;
    int frames;
    int strengthNow;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        frames = task->frame;
        if (frames < task->y) {
            theProgress = (frames << 12) / task->y;
            strengthNow = task->x * theProgress >> 12;
        } else {
            frames -= task->y;
            if (frames < task->z) {
                strengthNow = task->x;
            } else {
                frames -= task->z;
                if (frames < task->valueA) {
                    theProgress = (frames << 12) / task->valueA;
                    strengthNow = task->x * (0x1000 - theProgress) >> 12;
                } else {
                    task->state = 0xffff;
                    cameraShakeY = 0;
                    return;
                }
            }
        }
        cameraShakeY = task->frame & 1 ? strengthNow : -strengthNow;
        task->frame++;
    }
}

/* WHAT IT DOES: Makes flashes high up over the scene, where Bahamut comes from.
 * HOW: Two per frame for 41 frames, 20000 units up and within 1000 units of the middle, each
 *      with a random size.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00499197 ff7 StartBahamutFlashes */
void StartBahamutFlashes(void)
{
    ShownEffectTask *newTask;
    EffectScratchVector *scenePoint;
    int flashIndex;
    int *flags;
    EffectTask *oneTask;
    ScratchCorners *result;

    oneTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        scenePoint = (EffectScratchVector *)GetScratchpad(0);
        result = (ScratchCorners *)((int)scenePoint + 8);
        flags = (int *)((int)result + 16);
        PsxSetRotMatrix((PsxTurnMatrix *)bahamutSceneMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)bahamutSceneMatrix);
        for (flashIndex = 0; flashIndex < 2; flashIndex++) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutFlash)];
            scenePoint->x = rand() % 0x7d0 - 1000;
            scenePoint->y = 0xb1e0;
            scenePoint->z = rand() % 0x7d0 - 1000;
            PsxRotTrans(scenePoint, (EffectScratchWork *)result, flags);
            newTask->x = result->corner0X;
            newTask->y = result->corner0Z;
            newTask->z = result->corner1X;
            newTask->valueC = rand() % 0x1000 + 0x1000;
        }
        oneTask->frame++;
        if (oneTask->frame >= 41) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flash.
 * HOW: It gets bright in 4 frames and dark in 4. The first picture is taken when the state is
 *      0, that is when the task in slot 0 made it; otherwise the second.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004992F8 ff7 DrawBahamutFlash */
void DrawBahamutFlash(void)
{
    ShownEffectTask *task;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bahamutFlashRequest = (SpriteFrameRequest *)GetScratchpad(0);
    frames = task->frame;
    if (frames < 4) {
        bahamutFlashRequest->blue = frames * 128 / 4;
        bahamutFlashRequest->green = bahamutFlashRequest->blue;
        bahamutFlashRequest->red = bahamutFlashRequest->green;
    } else {
        frames -= 4;
        if (frames < 4) {
            bahamutFlashRequest->blue = frames * -128 / 4 + 128;
            bahamutFlashRequest->green = bahamutFlashRequest->blue;
            bahamutFlashRequest->red = bahamutFlashRequest->green;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    if (!task->state) {
        bahamutFlashRequest->animation = GetSecondOfSet(0, bahamutDrawings);
        bahamutFlashRequest->texture = GetSpriteOfSet(0, bahamutDrawings);
    } else {
        bahamutFlashRequest->animation = GetSecondOfSet(1, bahamutDrawings);
        bahamutFlashRequest->texture = GetSpriteOfSet(1, bahamutDrawings);
    }
    bahamutFlashRequest->code = 46;
    bahamutFlashRequest->frame = 0;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, 0);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame(bahamutFlashRequest, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws two layers of the sky that turn against each other while they fade in and
 *      out.
 * HOW: The frame number gives the strength over four phases: black for 10 frames, getting clear
 *      in 25, clear for 50 and fading away in 60. Each layer gets its height, 20100 and 20000
 *      units up, its angle and a scale of two; only the second is blended. During 30 frames a
 *      counter goes up and bends the corners of the model towards a second shape. Each empty if
 *      (0) is a test the compiler left out: no code of it is left, only a gap in the order the
 *      registers are used.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; the task is ended or its frame count goes up. */
/* @implements 0x004994B0 ff7 DrawBahamutSky */
void DrawBahamutSky(void)
{
    PsxTurnMatrix *thisViewMatrix;
    PsxMatrix *layerMatrix;
    int curUnused;
    EffectTask *task;
    ScaleWork *layerScale;
    int ownFrames;
    int unused;

    task = &effectTasks[currentEffectTask];
    layerMatrix = (PsxMatrix *)GetScratchpad(0);
    thisViewMatrix = (PsxTurnMatrix *)((int)layerMatrix + 30);
    layerScale = (ScaleWork *)((int)thisViewMatrix + 30);
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    ownFrames = task->frame;
    if (ownFrames < 10) {
        bahamutSkyFade = 0x1000;
    } else {
        ownFrames -= 10;
        if (ownFrames < 25) {
            bahamutSkyFade = ownFrames * -0x1000 / 25 + 0x1000;
        } else {
            ownFrames -= 25;
            if (ownFrames < 50) {
                bahamutSkyFade = 0;
            } else {
                ownFrames -= 50;
                if (ownFrames < 60) {
                    bahamutSkyFade = (ownFrames << 12) / 60;
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
    }
    layerMatrix->transX = 0;
    layerMatrix->transY = -0x4e84;
    layerMatrix->transZ = 0;
    bahamutSkyTurnY = task->frame * 16;
    PsxRotMatrixYXZ((EffectScratchVector *)bahamutSkyTurn, layerMatrix);
    layerScale->scaleZ = 0x2000;
    layerScale->scaleY = 0x2000;
    layerScale->scaleX = 0x2000;
    PsxScaleMatrix(layerMatrix, layerScale);
    PsxCompMatrix((PsxMatrix *)bahamutSceneMatrix, (char *)layerMatrix, (PsxMatrixNode *)thisViewMatrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisViewMatrix, (PsxMatrixNode *)thisViewMatrix);
    PsxSetRotMatrix(thisViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisViewMatrix);
    bahamutSkyFlags = 160;
    bahamutSkyModel = GetDrawingOfSet(2, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutSkyModel, battleOrderingTable + 0x406c, 0, (PsxTexturedPacket *)bahamutPacketPointer);
    layerMatrix->transY = -0x4e20;
    bahamutSkyTurnY = task->frame * -16;
    PsxRotMatrixYXZ((EffectScratchVector *)bahamutSkyTurn, layerMatrix);
    layerScale->scaleZ = 0x2000;
    layerScale->scaleY = 0x2000;
    layerScale->scaleX = 0x2000;
    PsxScaleMatrix(layerMatrix, layerScale);
    PsxCompMatrix((PsxMatrix *)bahamutViewMatrix, (char *)layerMatrix, (PsxMatrixNode *)thisViewMatrix);
    PsxSetRotMatrix(thisViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisViewMatrix);
    bahamutSkyFlags = 168;
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutSkyModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        ownFrames = task->frame;
        if (ownFrames < 35) {
        } else {
            ownFrames -= 35;
            if (ownFrames < 30) {
                bahamutSkyBend = ownFrames + 1;
                if (bahamutSkyModel) {
                    ForEachVertexWithNormal((int)BendBahamutSky, (DrawnPolygonSet *)bahamutSkyModel->contents);
                }
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a light that bursts out and fades, for an explosion and for the end of
 *      the beam.
 * HOW: It grows in 4 frames and fades away in 4 more. The size is scaled by a value of the
 *      task.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00499793 ff7 DrawBahamutLight */
void DrawBahamutLight(void)
{
    ShownEffectTask *task;
    int frames;
    int size;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    frames = task->frame;
    if (frames < 4) {
        size = frames * 0x1600 / 4 + 512;
        bahamutLightFade = 0;
    } else {
        frames -= 4;
        if (frames < 4) {
            size = 0x1800;
            bahamutLightFade = (frames << 12) / 4;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    size = size * task->valueC >> 12;
    PlaceBahamutBillboard((EffectScratchVector *)((int)task + 4), size, 0);
    PsxSetFarColour(0, 0, 0);
    bahamutLightModel = GetDrawingOfSet(27, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutLightModel, battleOrderingTable + 0x4084, 0, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Sets the matrix for a picture that faces the camera at a point of the scene.
 * HOW: The size goes into the diagonal, the point is carried to the camera, and it is moved
 *      along the line from the camera when a shift is given.
 * Entry: the point, the size and the shift along the line of sight.
 * Exit: the matrix; it is also set for the next points. */
/* @implements 0x004998AF ff7 PlaceBahamutBillboard */
int PlaceBahamutBillboard(EffectScratchVector *place, s16 size, int depthShift)
{
    int directionX;
    int directionY;
    int myDirectionZ;
    int spare;
    int projectionFlags;

    bahamutBillboardSizeZ = size;
    bahamutBillboardSizeY = bahamutBillboardSizeZ;
    bahamutBillboardMatrix = bahamutBillboardSizeY;
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&bahamutBillboardX, &projectionFlags);
    if (depthShift) {
        PsxVectorNormal((EffectScratchWork *)&bahamutBillboardX, (EffectScratchWork *)&directionX);
        bahamutBillboardX += directionX * depthShift >> 12;
        bahamutBillboardY += directionY * depthShift >> 12;
        bahamutBillboardZ += myDirectionZ * depthShift >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&bahamutBillboardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&bahamutBillboardMatrix);
    return (int)&bahamutBillboardMatrix;
}

/* WHAT IT DOES: Draws the ring that spreads from an explosion.
 * HOW: It is there for 15 frames and fades away in the last 5. Its growth gets less by a 16th
 *      each frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049998A ff7 DrawBahamutBlastRing */
void DrawBahamutBlastRing(void)
{
    PsxTurnMatrix *ringMatrix;
    ShownEffectTask *task;
    ScaleWork *thisScale;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    ringMatrix = (PsxTurnMatrix *)GetScratchpad(0);
    thisScale = (ScaleWork *)((int)ringMatrix + 30);
    frames = task->frame;
    if (frames < 10) {
        bahamutBlastRingFade = 0;
    } else {
        frames -= 10;
        if (frames < 5) {
            bahamutBlastRingFade = (frames << 12) / 5;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    thisScale->scaleZ = task->valueC;
    thisScale->scaleY = thisScale->scaleZ;
    thisScale->scaleX = thisScale->scaleY;
    TurnBahamutBlast((ShownEffectTask *)((int)task + 12), (PsxMatrix *)ringMatrix);
    ringMatrix->transX = task->x;
    ringMatrix->transY = task->y;
    ringMatrix->transZ = task->z;
    PsxScaleMatrix((PsxMatrix *)ringMatrix, thisScale);
    PsxCompMatrix((PsxMatrix *)bahamutSceneMatrix, (char *)ringMatrix, (PsxMatrixNode *)ringMatrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)ringMatrix, (PsxMatrixNode *)ringMatrix);
    PsxSetRotMatrix(ringMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ringMatrix);
    PsxSetFarColour(0, 0, 0);
    bahamutBlastRingModel = GetDrawingOfSet(26, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutBlastRingModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->valueC += task->stepC;
        task->stepC = task->stepC * 0xf00 >> 12;
        task->frame++;
    }
}

/* WHAT IT DOES: Sets a matrix from the three turns of an explosion.
 * HOW: Turns about y first, then about x, then about z. The place that comes in is that of the
 *      three turns inside a task, seen as the start of a task: state is x, frame is y and x is
 *      z.
 * Entry: the three turns and the matrix.
 * Exit: nothing; the matrix is set. */
/* @implements 0x00499B4B ff7 TurnBahamutBlast */
void TurnBahamutBlast(ShownEffectTask *turns, PsxMatrix *matrix)
{
    s16 firstTurn[2];
    s16 turnZ;

    firstTurn[0] = 0;
    firstTurn[1] = turns->frame;
    turnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)firstTurn, matrix);
    PsxRotMatrixX(turns->state, matrix);
    PsxRotMatrixZ(turns->x, matrix);
}

/* WHAT IT DOES: Draws the ball of fire of an explosion.
 * HOW: In 15 frames its colour goes from orange to that of the model, then it goes black in 10.
 *      It turns about y, and its growth gets less by a 16th each frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00499BA3 ff7 DrawBahamutBlast */
void DrawBahamutBlast(void)
{
    int curUnused;
    ShownEffectTask *task;
    int unused;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(bahamutBlastWorkReady & 1)) {
        bahamutBlastWorkReady |= 1;
        bahamutBlastWork = (BahamutBlastWork *)GetScratchpad(0);
    }
    frames = task->frame;
    if (frames < 15) {
        PsxSetFarColour(255, 128, 0);
        bahamutBlastFade = frames * -0x1000 / 15 + 0x1000;
    } else {
        frames -= 15;
        if (frames < 10) {
            PsxSetFarColour(0, 0, 0);
            bahamutBlastFade = (frames << 12) / 10;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    TurnBahamutBlast((ShownEffectTask *)((int)task + 12), (PsxMatrix *)((int)bahamutBlastWork + 24));
    bahamutBlastWork->transX = task->x;
    bahamutBlastWork->transY = task->y;
    bahamutBlastWork->transZ = task->z;
    bahamutBlastWork->scaleZ = task->valueC;
    bahamutBlastWork->scaleY = bahamutBlastWork->scaleZ;
    bahamutBlastWork->scaleX = bahamutBlastWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutBlastWork + 24), (ScaleWork *)((int)bahamutBlastWork + 8));
    PsxCompMatrix((PsxMatrix *)bahamutViewMatrix, (char *)((int)bahamutBlastWork + 24), (PsxMatrixNode *)((int)bahamutBlastWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutBlastWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutBlastWork + 24));
    bahamutBlastModel = GetDrawingOfSet(9, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutBlastModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->valueC += task->stepC;
        task->stepC = task->stepC * 0xf00 >> 12;
        task->stepY += 64;
        task->frame++;
    }
}

/* WHAT IT DOES: Makes the small explosions round the balls of fire.
 * HOW: Two per frame for 15 frames, at random places from 5000 to 14999 units before the middle
 *      of the scene, each with a random size.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00499DDD ff7 StartBahamutBombs */
void StartBahamutBombs(void)
{
    ShownEffectTask *newTask;
    EffectScratchVector *scenePoint;
    int *projectionFlags;
    EffectTask *taskNow;
    ScratchCorners *worldPoint;
    int curBombCount;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        scenePoint = (EffectScratchVector *)GetScratchpad(0);
        worldPoint = (ScratchCorners *)((int)scenePoint + 8);
        projectionFlags = (int *)((int)worldPoint + 16);
        PsxSetRotMatrix((PsxTurnMatrix *)bahamutSceneMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)bahamutSceneMatrix);
        curBombCount = (u8)(taskNow->frame * 512) + 512;
        while (curBombCount >= 256) {
            curBombCount -= 256;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutBomb)];
            scenePoint->x = rand() % 0x1f40 - 0xfa0;
            scenePoint->y = rand() % 0xfa0 - 0xfa0;
            scenePoint->z = rand() % 0x2710 + 0x1388;
            PsxRotTrans(scenePoint, (EffectScratchWork *)worldPoint, projectionFlags);
            newTask->x = worldPoint->corner0X;
            newTask->y = worldPoint->corner0Z;
            newTask->z = worldPoint->corner1X;
            newTask->valueC = rand() % 0x3800 + 0x3000;
        }
        taskNow->frame++;
        if (taskNow->frame >= 15) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one small explosion.
 * HOW: Shows 16 pictures, one per frame, each from a sprite of its own, moved 256 units towards
 *      the camera.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00499F5F ff7 DrawBahamutBomb */
void DrawBahamutBomb(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -256);
    bahamutBombAnimation = GetSecondOfSet(task->frame + 10, bahamutDrawings);
    bahamutBombTexture = GetSpriteOfSet(task->frame + 10, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&bahamutBombAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 16) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the circle of light that grows before Bahamut's mouth.
 * HOW: It grows in 25 frames, stays for 5, and then gets more than ten times larger and fades
 *      away in 5.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049A029 ff7 DrawBahamutCharge */
void DrawBahamutCharge(void)
{
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    frames = task->frame;
    if (frames < 25) {
        size = frames * 384 / 25;
        bahamutChargeFade = 0;
    } else {
        frames -= 25;
        if (frames < 5) {
            size = 384;
            bahamutChargeFade = 0;
        } else {
            frames -= 5;
            if (frames < 5) {
                size = frames * 0xe80 / 5 + 384;
                bahamutChargeFade = (frames << 12) / 5;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    PlaceBahamutBillboard((EffectScratchVector *)&bahamutMouthX, size, 0);
    PsxSetFarColour(0, 0, 0);
    bahamutChargeModel = GetDrawingOfSet(5, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutChargeModel, battleOrderingTable + 0x4084, 0, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Makes the streaks of light that run together before Bahamut's mouth.
 * HOW: Four per frame for 30 frames, each with a random turn, starting 1000 to 1499 units away.
 *      The speed is a tenth of the distance. Two tests of a constant 0 keep second, unused
 *      values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049A159 ff7 StartBahamutStreaks */
void StartBahamutStreaks(void)
{
    int randomDistance;
    int turnZ;
    MovingEffectTask *newTaskHeld;
    int streakCount;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    streakCount = (oneTask->frame * 0x400 & 0xff) + 0x400;
    while (streakCount >= 256) {
        newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutStreak)];
        newTaskHeld->stepX = rand() & 0xfff;
        newTaskHeld->stepY = 0xfc00;
        if (0) {
            turnZ = 0x400;
        } else {
            turnZ = rand() % 0x800 - 0x400;
        }
        newTaskHeld->stepZ = turnZ;
        if (0) {
            randomDistance = 500;
        } else {
            randomDistance = rand() % -500 + 1000;
        }
        newTaskHeld->x = randomDistance;
        newTaskHeld->y = -newTaskHeld->x / 10;
        streakCount -= 256;
    }
    oneTask->frame++;
    if (oneTask->frame >= 30) {
        oneTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one streak of light that runs to the mouth.
 * HOW: It is a yellow line along x in a turned matrix, 10 frames long. Its near end moves
 *      evenly; the length goes from 500 to 0 along an ease curve.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049A293 ff7 DrawBahamutStreak */
void DrawBahamutStreak(void)
{
    PsxShadedQuad *packet;
    int theProgress;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(bahamutStreakWorkReady & 1)) {
        bahamutStreakWorkReady |= 1;
        bahamutStreakWork = (BahamutStreakWork *)GetScratchpad(0);
    }
    if (!battlePaused) {
        task->x += task->y;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)bahamutStreakWork + 16));
    bahamutStreakWork->transX = bahamutMouthX;
    bahamutStreakWork->transY = bahamutMouthY;
    bahamutStreakWork->transZ = bahamutMouthZ;
    PsxCompMatrix((PsxMatrix *)bahamutViewMatrix, (char *)((int)bahamutStreakWork + 16), (PsxMatrixNode *)((int)bahamutStreakWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutStreakWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutStreakWork + 16));
    UpdateGteMatrices();
    packet = (PsxShadedQuad *)bahamutPacketPointer;
    theProgress = (task->frame << 12) / 10;
    theProgress = EaseBahamutMove(theProgress, 511);
    bahamutStreakWork->nearX = task->x;
    bahamutStreakWork->nearY = 0;
    bahamutStreakWork->nearZ = 0;
    bahamutStreakWork->farX = task->x + ((0x1000 - theProgress) * 500 >> 12);
    bahamutStreakWork->farZ = 0;
    bahamutStreakWork->farY = 0;
    bahamutStreakWork->depth = (int)PsxRotAverage3Again((ScratchCorners *)bahamutStreakWork, (TracedPoint *)((int)bahamutStreakWork + 8), (TracedPoint *)((int)bahamutStreakWork + 8), (int)bahamutStreakWork + 52, (int *)((int)bahamutStreakWork + 56));
    if (!(bahamutStreakWork->projectionFlags & 0x60000)) {
        packet->tag = 0x4000000;
        packet->colour0 = 0x5200ffff;
        packet->colour1 = 0x2008080;
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the wind round Bahamut while he comes down.
 * HOW: Two models of wind turn at different speeds for 55 frames and fade away all the time.
 *      The first is as high as the way he has come from 27500 units up; the second stands in
 *      the scene and flickers, for its fade changes in every other frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049A4CB ff7 DrawBahamutWind */
void DrawBahamutWind(void)
{
    PsxTurnMatrix *windMatrix;
    int theProgress;
    int stretch;
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    windMatrix = (PsxTurnMatrix *)GetScratchpad(0);
    theProgress = (task->frame << 12) / 55;
    stretch = (summonActorY + 0x6b6c << 12) / 0x7d0;
    bahamutWindHeight = stretch <= 0x7fff ? stretch : 0x7fff;
    bahamutWindTurnY = task->frame * 128;
    PsxRotMatrixYXZ((EffectScratchVector *)bahamutWindTurn, (PsxMatrix *)windMatrix);
    PsxScaleMatrix((PsxMatrix *)windMatrix, (ScaleWork *)bahamutWindScale);
    windMatrix->transX = summonActorX;
    windMatrix->transY = summonActorY + 0x7d0;
    windMatrix->transZ = summonActorZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)windMatrix, (PsxMatrixNode *)windMatrix);
    PsxSetRotMatrix(windMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)windMatrix);
    PsxSetFarColour(0, 0, 0);
    bahamutWindFade = theProgress;
    bahamutWindModel = GetDrawingOfSet(3, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutWindModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    PsxMulMatrix0((PsxMatrix *)bahamutViewMatrix, (PsxMatrix *)bahamutSceneWindMatrix, windMatrix);
    PsxSetRotMatrix(windMatrix);
    if (bahamutWindFlicker) {
        bahamutSceneWindFade = theProgress + (0 * stretch >> 12);
    } else {
        bahamutSceneWindFade = theProgress + ((0x1000 - theProgress) * 256 >> 12);
    }
    bahamutWindFlicker ^= 1;
    bahamutSceneWindModel = GetDrawingOfSet(4, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutSceneWindModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 55) {
            task->state = 0xffff;
        }
        task->y += task->stepY;
        PsxRotMatrixY(-160, (PsxMatrix *)bahamutSceneWindMatrix);
    }
}

/* WHAT IT DOES: Draws the beam of Bahamut's breath.
 * HOW: The direction is set in the first frame. The beam gets 15000 units long in 30 frames,
 *      with a ring at its front every 5 frames. Then its tail runs to the front in 5 frames
 *      while it fades away, and a light bursts at the front. The front has a model of its own
 *      that keeps facing the camera; the size that is worked out for it is not used, because
 *      another matrix is set. The body is stretched to its length and turns about its axis.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049A71B ff7 DrawBahamutBreath */
void DrawBahamutBreath(void)
{
    int myBeamLength;
    ScriptedEffectTask *newTask;
    int thisFrontDistance;
    int theProgress;
    int stretch;
    ShownEffectTask *task;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(bahamutBreathWorkReady & 1)) {
        bahamutBreathWorkReady |= 1;
        bahamutBreathWork = (EffectScratchVector *)GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)bahamutViewMatrix, bahamutBreathMatrix, (PsxMatrixNode *)((int)bahamutBreathWork + 8));
    if (!task->frame) {
        bahamutBreathWork->x = 0x630;
        bahamutBreathWork->y = 0;
        bahamutBreathWork->z = 0;
        PsxRotMatrixYXZ(bahamutBreathWork, (PsxMatrix *)bahamutBreathMatrix);
    }
    frames = task->frame;
    if (frames < 30) {
        theProgress = (frames << 12) / 30;
        myBeamLength = theProgress * 0x3a98 >> 12;
        thisFrontDistance = myBeamLength;
        bahamutBreathBeamFade = 0;
        bahamutBreathFrontFade = bahamutBreathBeamFade;
        if (!battlePaused && !(frames % 5)) {
            newTask = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutBreathRing)];
            newTask->beamMatrix = (PsxTurnMatrix *)bahamutBreathMatrix;
            newTask->z = thisFrontDistance;
        }
    } else {
        frames -= 30;
        if (frames < 5) {
            theProgress = (frames << 12) / 5;
            thisFrontDistance = 0x3a98;
            myBeamLength = (theProgress * -0x3a98 >> 12) + 0x3a98;
            bahamutBreathBeamFade = theProgress;
            bahamutBreathFrontFade = bahamutBreathBeamFade;
            if (!battlePaused && !frames) {
                newTask = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutLight)];
                bahamutBreathWork->x = 0;
                bahamutBreathWork->y = 0;
                bahamutBreathWork->z = 0xc568;
                PsxApplyMatrixSV((PsxMatrix *)((int)bahamutBreathWork + 8), bahamutBreathWork, (PointWork *)bahamutBreathWork);
                newTask->x = bahamutBreathWork->x + bahamutBreathWork->nearMatrixX;
                newTask->y = bahamutBreathWork->y + bahamutBreathWork->nearMatrixY;
                newTask->z = bahamutBreathWork->z + bahamutBreathWork->nearMatrixZ;
                newTask->actorOrPage = 0x2000;
            }
        } else {
            task->state = 0xffff;
            return;
        }
    }
    bahamutBreathFrontZ = -thisFrontDistance + 1000;
    PsxCompMatrix((PsxMatrix *)((int)bahamutBreathWork + 8), bahamutBreathFrontMatrix, (PsxMatrixNode *)((int)bahamutBreathWork + 38));
    PsxScaleMatrix((PsxMatrix *)((int)bahamutBreathWork + 38), (ScaleWork *)bahamutBreathFrontScale);
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutBreathFrontMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutBreathWork + 38));
    PsxSetFarColour(0, 0, 0);
    bahamutBreathFrontModel = GetDrawingOfSet(6, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutBreathFrontModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)bahamutBreathWork + 38));
    bahamutBreathWork->lastValueA = 0;
    bahamutBreathWork->lastValueB = 0;
    bahamutBreathWork->lastValueC = -thisFrontDistance;
    PsxCompMatrix((PsxMatrix *)((int)bahamutBreathWork + 8), (char *)((int)bahamutBreathWork + 38), (PsxMatrixNode *)((int)bahamutBreathWork + 38));
    stretch = (myBeamLength << 12) / 0x708;
    bahamutBreathBeamLength = stretch < 0x7fff ? stretch : 0x7fff;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutBreathWork + 38), (ScaleWork *)bahamutBreathBeamScale);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutBreathWork + 38));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutBreathWork + 38));
    bahamutBreathBeamModel = GetDrawingOfSet(7, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutBreathBeamModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->stepZ += 128;
    }
}

/* WHAT IT DOES: Draws one ring round the beam.
 * HOW: It gets larger along an ease curve in 10 frames and fades away in the last 5. It stays
 *      at the distance the front of the beam had when it was made.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049AB7A ff7 DrawBahamutBreathRing */
void DrawBahamutBreathRing(void)
{
    int theProgress;
    TargetSequenceTask *task;
    int frames;

    task = (TargetSequenceTask *)&effectTasks[currentEffectTask];
    if (!(bahamutBreathRingWorkReady & 1)) {
        bahamutBreathRingWorkReady |= 1;
        bahamutBreathRingWork = (EffectScratchWork *)GetScratchpad(0);
    }
    frames = task->frame;
    if (frames < 5) {
        bahamutBreathRingFade = 0;
    } else {
        frames -= 5;
        if (frames < 5) {
            bahamutBreathRingFade = (frames << 12) / 5;
        } else {
            task->target = 0xffff;
            return;
        }
    }
    PsxCompMatrix((PsxMatrix *)bahamutViewMatrix, (char *)task->texture, (PsxMatrixNode *)((int)bahamutBreathRingWork + 24));
    bahamutBreathRingZ = -task->interval;
    PsxCompMatrix((PsxMatrix *)((int)bahamutBreathRingWork + 24), bahamutBreathRingMatrix, (PsxMatrixNode *)((int)bahamutBreathRingWork + 24));
    theProgress = (task->frame << 12) / 10;
    theProgress = EaseBahamutMove(theProgress, 0x3ff);
    bahamutBreathRingWork->z = theProgress * 0x1200 >> 12;
    bahamutBreathRingWork->y = bahamutBreathRingWork->z;
    bahamutBreathRingWork->x = bahamutBreathRingWork->y;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutBreathRingWork + 24), (ScaleWork *)bahamutBreathRingWork);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutBreathRingWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutBreathRingWork + 24));
    PsxSetFarColour(0, 0, 0);
    bahamutBreathRingModel = GetDrawingOfSet(8, bahamutDrawings);
    bahamutPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bahamutBreathRingModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bahamutPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Moves Bahamut himself.
 * HOW: At frame 84 the battle is asked for him, at three quarters of his size. He comes down
 *      from 27500 units to 4000 in 60 frames, rises to 7000 in the next 65, and stays there for
 *      105. Then he is taken away.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049AD5C ff7 MoveBahamut */
void MoveBahamut(void)
{
    int theProgress;
    ImpactRecord *ownMessage;
    ShownActor *bahamut;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    bahamut = (ShownActor *)summonActor;
    if (!(bahamutPlaceWorkReady & 1)) {
        bahamutPlaceWorkReady |= 1;
        bahamutPlaceWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        frames = task->frame;
        if (frames < 84) {
        } else {
            frames -= 84;
            if (frames < 60) {
                if (!frames) {
                    ownMessage = NewEffectMessage(1);
                    PsxApplyMatrixSV((PsxMatrix *)bahamutSceneMatrix, (EffectScratchVector *)bahamutPlace, bahamutPlaceWork);
                    ownMessage->x = bahamutPlaceWork->x + bahamutSceneX;
                    ownMessage->y = bahamutPlaceWork->y + bahamutSceneY;
                    ownMessage->z = bahamutPlaceWork->z + bahamutSceneZ;
                    ownMessage->angle = bahamutSceneTurnY + 0x800;
                    bahamut->scale = 0xc00;
                }
                theProgress = (frames << 12) / 60;
                theProgress = EaseBahamutMove(theProgress, 640);
                bahamutPlaceY = (theProgress * 0x5bcc >> 12) - 0x6b6c;
            } else {
                frames -= 60;
                if (frames < 65) {
                    theProgress = (frames << 12) / 65;
                    theProgress = EaseBahamutMove(theProgress, -511);
                    bahamutPlaceY = (theProgress * -0xbb8 >> 12) - 0xfa0;
                } else {
                    frames -= 65;
                    if (frames < 105) {
                        if (!frames) {
                            bahamutPlaceY = 0xe4a8;
                        }
                        if (frames == 104) {
                            NewEffectMessage(2);
                            task->state = 0xffff;
                        }
                    }
                }
            }
        }
        PsxApplyMatrixSV((PsxMatrix *)bahamutSceneMatrix, (EffectScratchVector *)bahamutPlace, bahamutPlaceWork);
        bahamut->x = bahamutPlaceWork->x + bahamutSceneX;
        bahamut->y = bahamutPlaceWork->y + bahamutSceneY;
        bahamut->z = bahamutPlaceWork->z + bahamutSceneZ;
        task->frame++;
    }
}

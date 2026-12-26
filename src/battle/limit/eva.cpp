#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 7 models and sprites from the folder
 *      LIMIT/EVA.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00473950 ff7 LoadGreatGospelDrawings */
void LoadGreatGospelDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !gospelDrawings) {
        fileCount = 7;
        files = gospelFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/EVA", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&gospelDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and the sound of Aerith's limit break Great Gospel.
 * HOW: Loads the drawings when needed and sets the turn and the place of the scene to 0. The
 *      flying figures get the corners of their first pose, then the effect is started.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x004739E0 ff7 PlayGreatGospel */
int PlayGreatGospel(int targetMask, int actor)
{
    DrawingList *figureModel;

    LoadGreatGospelDrawings();
    gospelSceneZ = 0;
    gospelSceneY = gospelSceneZ;
    gospelSceneX = gospelSceneY;
    gospelSceneTurnZ = 0;
    gospelSceneTurnY = gospelSceneTurnZ;
    gospelSceneTurn = gospelSceneTurnY;
    gospelUnusedCount = 0;
    gospelThickBeamAngle = 0;
    gospelPacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    gospelFigurePose = 0;
    figureModel = GetDrawingOfSet(0, gospelDrawings);
    if (figureModel) {
        ForEachVertexWithNormal((int)SetGreatGospelFigureVertex, (DrawnPolygonSet *)figureModel->contents);
    }
    StartGreatGospel(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Gives one corner of the flying figures the place it has in the present pose.
 * HOW: Each pose has a list of corners, 8 bytes each; the three shorts are made floats. It is
 *      called for every corner of the model.
 * Entry: the number of the corner, the address of its normal, which is not used, and the corner
 *        to fill.
 * Exit: nothing. */
/* @implements 0x00473A98 ff7 SetGreatGospelFigureVertex */
void SetGreatGospelFigureVertex(int vertexIndex, int normal, FloatVector *vertex)
{
    PsxShortVector *poseVertex;
    int poseVertices;

    poseVertices = gospelFigurePoses[gospelFigurePose];
    poseVertex = (PsxShortVector *)(poseVertices + vertexIndex * 8);
    vertex->x = (float)poseVertex->x;
    vertex->y = (float)poseVertex->y;
    vertex->z = (float)poseVertex->z;
}

/* WHAT IT DOES: Starts the tasks of Great Gospel: the watcher, the rain drops, the camera and
 *      the task that runs the rest.
 * HOW: The scene stands at the actor and is turned to look the other way. One of two camera
 *      scripts is taken at random. The effect takes the camera and bit 8 of the stage's hide
 *      flags is set.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00473AF4 ff7 StartGreatGospel */
void StartGreatGospel(int targetMask, int actor)
{
    int centre[2];

    StartEffectTask((int)WaitForGreatGospelEnd);
    GetTargetsCentre(gospelTargetMask = targetMask, (PointWork *)centre);
    gospelSceneTurnY = battleActorStates[actor].turnY + 0x800;
    PsxRotMatrixYXZ((EffectScratchVector *)&gospelSceneTurn, (PsxMatrix *)gospelSceneMatrix);
    gospelSceneX = battleActorStates[actor].x;
    gospelSceneZ = battleActorStates[actor].z;
    ClearGreatGospelRain();
    StartEffectTask((int)RunGreatGospelRain);
    if (rand() & 0x100) {
        StartGreatGospelCamera((int)gospelCameraScriptA, (int)gospelSceneMatrix, actor);
    } else {
        StartGreatGospelCamera((int)gospelCameraScriptB, (int)gospelSceneMatrix, actor);
    }
    StartEffectTask((int)RunGreatGospel);
    cinematicEffectActive = 1;
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names no actor.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x00473BF2 ff7 StartGreatGospelCamera */
void StartGreatGospelCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunGreatGospelCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of Great
 *      Gospel.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there slower and slower by
 *      putting a quarter of a sine wave on the way as often as the script says, 6 hangs the
 *      point on an actor and a part of its body, 7 lets go of it, 8 leaves the camera alone;
 *      any other word ends the task. Then both points move on by a frame. The places are
 *      carried through the matrix of the scene; a point that hangs on an actor is only turned
 *      by it and then added to the actor's place. Without a matrix the places are used as they
 *      are.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x00473C32 ff7 RunGreatGospelCamera */
void RunGreatGospelCamera(void)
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
            gospelEyeCommandFrames = 0;
            gospelTargetCommandFrames = 0;
            gospelCameraEyeActor = 0xffff;
            gospelCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!gospelEyeCommandFrames || !gospelTargetCommandFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                gospelMovingPoint = (GospelCameraPoint *)&gospelCameraEye;
                gospelOtherPoint = (GospelCameraPoint *)&gospelCameraTarget;
            } else {
                gospelMovingPoint = (GospelCameraPoint *)&gospelCameraTarget;
                gospelOtherPoint = (GospelCameraPoint *)&gospelCameraEye;
            }
            gospelMovingPoint->command = word & ~0xc0;
            switch ((u32)gospelMovingPoint->command) {
            case 0:
                gospelMovingPoint->framesLeft = ReadGreatGospelFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                gospelMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                gospelMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                gospelMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                gospelMovingPoint->framesLeft = ReadGreatGospelFrames((int *)((int)cameraTask + 12));
                gospelMovingPoint->stepX = (*cameraTask->script - gospelMovingPoint->x) / gospelMovingPoint->framesLeft;
                cameraTask->script++;
                gospelMovingPoint->stepY = (*cameraTask->script - gospelMovingPoint->y) / gospelMovingPoint->framesLeft;
                cameraTask->script++;
                gospelMovingPoint->stepZ = (*cameraTask->script - gospelMovingPoint->z) / gospelMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = gospelOtherPoint->x - gospelMovingPoint->x;
                place->y = gospelOtherPoint->y - gospelMovingPoint->y;
                place->z = gospelOtherPoint->z - gospelMovingPoint->z;
                gospelMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)gospelMovingPoint + 24) = *(Block8 *)((char *)gospelMovingPoint + 16);
                gospelMovingPoint->framesLeft = ReadGreatGospelFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                gospelMovingPoint->stepX = (place->x - gospelMovingPoint->x) / gospelMovingPoint->framesLeft;
                gospelMovingPoint->stepY = (place->y - gospelMovingPoint->y) / gospelMovingPoint->framesLeft;
                gospelMovingPoint->stepZ = (place->z - gospelMovingPoint->z) / gospelMovingPoint->framesLeft;
                switch (gospelOtherPoint->command) {
                case 2:
                    otherEnd->x = gospelOtherPoint->x + gospelOtherPoint->stepX * gospelOtherPoint->framesLeft;
                    otherEnd->y = gospelOtherPoint->y + gospelOtherPoint->stepY * gospelOtherPoint->framesLeft;
                    otherEnd->z = gospelOtherPoint->z + gospelOtherPoint->stepZ * gospelOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = gospelOtherPoint->x;
                    otherEnd->y = gospelOtherPoint->y;
                    otherEnd->z = gospelOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                gospelMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - gospelMovingPoint->progress) / gospelMovingPoint->framesLeft;
                break;
            case 4:
                gospelMovingPoint->framesLeft = ReadGreatGospelFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - gospelMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - gospelMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - gospelMovingPoint->z;
                cameraTask->script++;
                gospelMovingPoint->baseX = (place->x - gospelMovingPoint->stepX * gospelMovingPoint->framesLeft) * 2 / (gospelMovingPoint->framesLeft * gospelMovingPoint->framesLeft);
                gospelMovingPoint->baseY = (place->y - gospelMovingPoint->stepY * gospelMovingPoint->framesLeft) * 2 / (gospelMovingPoint->framesLeft * gospelMovingPoint->framesLeft);
                gospelMovingPoint->baseZ = (place->z - gospelMovingPoint->stepZ * gospelMovingPoint->framesLeft) * 2 / (gospelMovingPoint->framesLeft * gospelMovingPoint->framesLeft);
                break;
            case 5:
                gospelMovingPoint->framesLeft = ReadGreatGospelFrames((int *)((int)cameraTask + 12));
                gospelMovingPoint->easePasses = *cameraTask->script;
                cameraTask->script++;
                gospelMovingPoint->progress = 0;
                gospelMovingPoint->progressStep = 0x1000 / gospelMovingPoint->framesLeft;
                gospelMovingPoint->baseX = gospelMovingPoint->x;
                gospelMovingPoint->baseY = gospelMovingPoint->y;
                gospelMovingPoint->baseZ = gospelMovingPoint->z;
                gospelMovingPoint->stepX = *cameraTask->script - gospelMovingPoint->x;
                cameraTask->script++;
                gospelMovingPoint->stepY = *cameraTask->script - gospelMovingPoint->y;
                cameraTask->script++;
                gospelMovingPoint->stepZ = *cameraTask->script - gospelMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(gospelMovingPoint->actor = *cameraTask->script++)) {
                    gospelMovingPoint->actor = cameraTask->actorOrPage;
                }
                gospelMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                gospelMovingPoint->actor = 0xffff;
                break;
            case 8:
                gospelMovingPoint->framesLeft = ReadGreatGospelFrames((int *)((int)cameraTask + 12));
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        gospelMovingPoint = (GospelCameraPoint *)&gospelCameraEye;
        gospelOtherPoint = (GospelCameraPoint *)&gospelCameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)gospelMovingPoint->command) {
            case 0:
                break;
            case 4:
                gospelMovingPoint->stepX += gospelMovingPoint->baseX;
                gospelMovingPoint->stepY += gospelMovingPoint->baseY;
                gospelMovingPoint->stepZ += gospelMovingPoint->baseZ;
            case 2:
                gospelMovingPoint->x += gospelMovingPoint->stepX;
                gospelMovingPoint->y += gospelMovingPoint->stepY;
                gospelMovingPoint->z += gospelMovingPoint->stepZ;
                break;
            case 3:
                gospelMovingPoint->baseX += gospelMovingPoint->stepX;
                gospelMovingPoint->baseY += gospelMovingPoint->stepY;
                gospelMovingPoint->baseZ += gospelMovingPoint->stepZ;
                gospelMovingPoint->progress += gospelMovingPoint->progressStep;
                thisWide->x = gospelOtherPoint->x - gospelMovingPoint->baseX;
                thisWide->y = gospelOtherPoint->y - gospelMovingPoint->baseY;
                thisWide->z = gospelOtherPoint->z - gospelMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                gospelMovingPoint->x = gospelOtherPoint->x - (place->x * gospelMovingPoint->progress >> 12);
                gospelMovingPoint->y = gospelOtherPoint->y - (place->y * gospelMovingPoint->progress >> 12);
                gospelMovingPoint->z = gospelOtherPoint->z - (place->z * gospelMovingPoint->progress >> 12);
                break;
            case 5:
                gospelMovingPoint->progress += gospelMovingPoint->progressStep;
                progress = gospelMovingPoint->progress;
                for (pass = 0; pass < gospelMovingPoint->easePasses; pass++) {
                    progress = PsxSin(progress / 4);
                }
                gospelMovingPoint->x = gospelMovingPoint->baseX + (gospelMovingPoint->stepX * progress >> 12);
                gospelMovingPoint->y = gospelMovingPoint->baseY + (gospelMovingPoint->stepY * progress >> 12);
                gospelMovingPoint->z = gospelMovingPoint->baseZ + (gospelMovingPoint->stepZ * progress >> 12);
            }
            gospelMovingPoint->framesLeft--;
            gospelMovingPoint = (GospelCameraPoint *)&gospelCameraTarget;
            gospelOtherPoint = (GospelCameraPoint *)&gospelCameraEye;
        }
    }
    if (cameraTask->parentMatrix) {
        if (gospelCameraEye != 8) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (gospelCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&gospelCameraEyeX, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&gospelCameraEyeX, thisWide);
                if (gospelCameraEyeBone != -1) {
                    GetActorBonePosition(gospelCameraEyeActor, gospelCameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[gospelCameraEyeActor].x;
                    place->y = battleActorStates[gospelCameraEyeActor].y;
                    place->z = battleActorStates[gospelCameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (gospelCameraTarget != 8) {
            if (gospelCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&gospelCameraTargetX, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&gospelCameraTargetX, thisWide);
                if (gospelCameraTargetBone != -1) {
                    GetActorBonePosition(gospelCameraTargetActor, gospelCameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[gospelCameraTargetActor].x;
                    place->y = battleActorStates[gospelCameraTargetActor].y;
                    place->z = battleActorStates[gospelCameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (gospelCameraEye != 8) {
            *(int *)&cameraEyeX = gospelCameraEyeX;
            *(int *)&cameraEyeZ = gospelCameraEyeZ;
        }
        if (gospelCameraTarget != 8) {
            *(int *)&cameraTargetX = gospelCameraTargetX;
            *(int *)&cameraTargetZ = gospelCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; the table is
 *      not filled here.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x00474B74 ff7 ReadGreatGospelFrames */
s16 ReadGreatGospelFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = gospelScriptFrames[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Empties the list of the 300 rain drops.
 * HOW: An entry without a routine is free.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x00474BAE ff7 ClearGreatGospelRain */
void ClearGreatGospelRain(void)
{
    int index;

    for (index = 0; index < 300; index++) {
        gospelDropRoutines[index] = 0;
    }
}

/* WHAT IT DOES: Runs all rain drops and splashes that are in use.
 * HOW: Calls the routine of each of the 300 entries with its record and frees the entry when
 *      its state is -1. The task ends when no entry is in use and no other effect task is left.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00474BE1 ff7 RunGreatGospelRain */
void RunGreatGospelRain(void)
{
    int index;
    s16 *taskState;
    int used;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    used = 0;
    for (index = 0; index < 300; index++) {
        if (gospelDropRoutines[index]) {
            ((int (*)(int))gospelDropRoutines[index])(index * 20 + (int)&gospelDrops[0].state);
            if (gospelDrops[index].state == -1) {
                gospelDropRoutines[index] = 0;
            } else {
                used++;
            }
        }
    }
    if (!used && effectTaskCount <= 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Runs Great Gospel frame by frame: rain, a light that opens in the sky, figures
 *      that fly down in it, and light on the party.
 * HOW: Works out the matrix of the scene each frame. Frame 0 makes the stage half dark, plays
 *      the sound and starts the rain. From frame 40 on the stage gets its light back in 25
 *      frames. Frame 65 starts the light in the sky. Frame 105 starts the turning light, three
 *      figures at a third of a circle from each other, thin beams and a row of five lens spots;
 *      frame 135 the thick beams and the sparkles on every target. Frame 165 ends the task.
 *      Three tests of a constant 0 keep second, unused values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00474C8C ff7 RunGreatGospel */
void RunGreatGospel(void)
{
    int thisSpotSize;
    int height;
    int theRandomRadius;
    MovingEffectTask *partNow;
    int index;
    EffectTask *task;
    int ownFrames;
    int circleRadius;
    int angle;

    task = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, gospelSceneMatrix, (PsxMatrixNode *)gospelSceneViewMatrix);
    if (battlePaused) {
        return;
    }
    ownFrames = task->frame;
    if (ownFrames < 14) {
        if (!ownFrames) {
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 0;
            FadeStageBrightness(0x800, 10);
        }
        if (!ownFrames) {
            partNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartGreatGospelRain)];
        }
        if (!ownFrames) {
            PlayEffectSound(32, 64, 578);
        }
    } else {
        ownFrames -= 14;
        if (ownFrames < 8) {
        } else {
            ownFrames -= 8;
            if (ownFrames < 8) {
            } else {
                ownFrames -= 8;
                if (ownFrames < 10) {
                } else {
                    ownFrames -= 10;
                    if (ownFrames < 25) {
                        if (!ownFrames) {
                            partNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunGreatGospelUnusedLight)];
                            FadeStageBrightness(0, 25);
                        }
                    } else {
                        ownFrames -= 25;
                        if (ownFrames < 10) {
                            if (!ownFrames) {
                                partNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGospelSkyLight)];
                            }
                        } else {
                            ownFrames -= 10;
                            if (ownFrames < 5) {
                            } else {
                                ownFrames -= 5;
                                if (ownFrames < 5) {
                                } else {
                                    ownFrames -= 5;
                                    if (ownFrames < 20) {
                                    } else {
                                        ownFrames -= 20;
                                        if (ownFrames < 10) {
                                            if (!ownFrames) {
                                                partNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGospelTurningLight)];
                                                for (index = 0; index < 3; index++) {
                                                    partNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGospelFigure)];
                                                    partNow->state = rand() % 10;
                                                    angle = (index << 12) / 3 + rand() % 341;
                                                    if (0) {
                                                        theRandomRadius = 500;
                                                    } else {
                                                        theRandomRadius = rand() % 100 + 400;
                                                    }
                                                    circleRadius = theRandomRadius;
                                                    partNow->x = circleRadius;
                                                    if (0) {
                                                        height = -0x2134;
                                                    } else {
                                                        height = rand() % 0x5dc - 0x2710;
                                                    }
                                                    partNow->y = height;
                                                    partNow->z = rand() % 40 - 20;
                                                    partNow->stepX = 512;
                                                    partNow->stepY = angle;
                                                    partNow->stepZ = 0;
                                                    partNow->valueD = rand() % 64 - 32;
                                                }
                                                partNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartGreatGospelThinBeams)];
                                                for (index = 0; index < 5; index++) {
                                                    partNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGospelLensSpot)];
                                                    partNow->x = 0;
                                                    partNow->y = 0xfda8;
                                                    partNow->z = 0x1000;
                                                    partNow->stepX = index * 1000 / 5;
                                                    partNow->stepY = index * 0x4b0 / 5;
                                                    partNow->stepZ = 0 * angle / 5;
                                                    if (0) {
                                                        thisSpotSize = 0x400;
                                                    } else {
                                                        thisSpotSize = rand() % 768 + 256;
                                                    }
                                                    partNow->valueC = *(u16 *)&thisSpotSize;
                                                }
                                            }
                                        } else {
                                            ownFrames -= 10;
                                            if (ownFrames < 20) {
                                            } else {
                                                ownFrames -= 20;
                                                if (ownFrames < 30) {
                                                    if (!ownFrames) {
                                                        partNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartGreatGospelThickBeams)];
                                                        ForEachTarget(gospelTargetMask, 0, 0, (int)StartGreatGospelSparkles);
                                                    }
                                                } else {
                                                    stageHideFlags = 0;
                                                    task->state = 0xffff;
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

/* WHAT IT DOES: Lets rain fall: more and more for 22 frames, evenly for 18, then less and less
 *      for 20.
 * HOW: The number of new drops per frame goes up to 16 or a little more; the rest of the
 *      division is not carried over but made from the frame number. A drop starts about 5000
 *      units up, within 2000 units of the middle, or 1000 at the end, and falls 500 units per
 *      frame, with 50 along z. The two tests of a constant 0 keep second, unused places in the
 *      code. A full list is not looked for.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004750FA ff7 StartGreatGospelRain */
void StartGreatGospelRain(void)
{
    int dropZ;
    int dropX;
    GospelDrop *drop;
    int amount;
    int progress;
    int narrowKept;
    EffectTask *thisRain;
    int frames;
    int unusedNow[2];

    thisRain = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    frames = thisRain->frame;
    if (frames < 22) {
        progress = (frames << 12) / 22;
        amount = progress << 12 >> 12;
        narrowKept = 0;
    } else {
        frames -= 22;
        if (frames < 18) {
            amount = 0x1000;
            narrowKept = 0;
        } else {
            frames -= 18;
            if (frames < 20) {
                progress = (frames << 12) / 20;
                amount = 0x1000 - progress << 12 >> 12;
                narrowKept = 1;
            } else {
                thisRain->state = 0xffff;
                return;
            }
        }
    }
    amount = (amount * thisRain->frame & 0xff) + amount;
    while (amount >= 256) {
        drop = TakeGreatGospelDrop((int)DrawGreatGospelRainDrop);
        if (0) {
            dropX = 0x7d0;
        } else {
            dropX = rand() % 0xfa0 - 0x7d0;
        }
        drop->x = dropX >> narrowKept;
        drop->y = rand() % 500 - 0x1388;
        if (0) {
            dropZ = 0x7d0;
        } else {
            dropZ = rand() % 0xfa0 - 0x7d0;
        }
        drop->z = dropZ >> narrowKept;
        drop->stepX = 0;
        drop->stepY = 500;
        drop->stepZ = 0xffce;
        amount -= 256;
    }
    thisRain->frame++;
}

/* WHAT IT DOES: Takes a free entry of the list of rain drops and gives it a routine.
 * HOW: Looks for the first entry without a routine and sets its state and frame to 0.
 * Entry: the routine that is to run the entry.
 * Exit: the record of the entry, 0 when all 300 are in use. */
/* @implements 0x004752B8 ff7 TakeGreatGospelDrop */
GospelDrop *TakeGreatGospelDrop(int routine)
{
    int index;

    for (index = 0; index < 300; index++) {
        if (!gospelDropRoutines[index]) {
            gospelDropRoutines[index] = routine;
            gospelDrops[index].state = 0;
            gospelDrops[index].frame = 0;
            return &gospelDrops[index];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws one falling rain drop as a line and moves it on.
 * HOW: The line goes from the present place to the next one, darker at its start. When the next
 *      place is below the ground a splash is started there and the drop is done; the splash is
 *      written without looking whether an entry was free.
 * Entry: the record of the drop.
 * Exit: nothing; the state is -1 when the drop is done. */
/* @implements 0x00475324 ff7 DrawGreatGospelRainDrop */
void DrawGreatGospelRainDrop(GospelRainDrop *drop)
{
    PsxShadedQuad *packet;
    GospelDrop *splash;

    if (!(gospelDropEndReady & 1)) {
        gospelDropEndReady |= 1;
        gospelDropEnd = (TracedPoint *)GetScratchpad(0);
    }
    gospelDropEnd->x = drop->x + drop->stepX;
    gospelDropEnd->y = drop->y + drop->stepY;
    gospelDropEnd->z = drop->z + drop->stepZ;
    if (gospelDropEnd->y > 0) {
        splash = TakeGreatGospelDrop((int)DrawGreatGospelSplash);
        splash->x = gospelDropEnd->x;
        splash->y = 0;
        splash->z = gospelDropEnd->z;
        drop->state = 0xffff;
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)gospelSceneViewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)gospelSceneViewMatrix);
        UpdateGteMatrices();
        packet = GetPrimitiveBuffer();
        gospelDropEnd->depth = (int)PsxRotAverage3Again((ScratchCorners *)((int)drop + 4), gospelDropEnd, gospelDropEnd, (int)gospelDropEnd + 12, (int *)((int)gospelDropEnd + 16));
        if (!(gospelDropEnd->traceFlags & 0x60000)) {
            packet->tag = 0x4000000;
            packet->colour0 = 0x52202020;
            packet->colour1 = 0x606060;
            DrawPsxPrimitive((PsxPacket *)packet);
            gospelPacketPointer = (PsxTexturedQuad *)packet;
        }
        if (!battlePaused) {
            drop->x = gospelDropEnd->x;
            drop->y = gospelDropEnd->y;
            drop->z = gospelDropEnd->z;
        }
    }
}

/* WHAT IT DOES: Draws the splash of a rain drop on the ground.
 * HOW: The sprite lies as a fixed matrix says and plays frame by frame.
 * Entry: the record of the splash.
 * Exit: nothing; the state is -1 after the last frame. */
/* @implements 0x004754D8 ff7 DrawGreatGospelSplash */
void DrawGreatGospelSplash(GospelSplash *splash)
{
    if (!(gospelSplashWorkReady & 1)) {
        gospelSplashWorkReady |= 1;
        gospelSplashWork = (EffectScratchWork *)GetScratchpad(0);
    }
    gospelSplashAnimation = GetSecondOfSet(6, gospelDrawings);
    gospelSplashTexture = GetSpriteOfSet(6, gospelDrawings);
    gospelSplashX = splash->x;
    gospelSplashZ = splash->z;
    PsxCompMatrix((PsxMatrix *)gospelSceneViewMatrix, gospelSplashMatrix, (PsxMatrixNode *)gospelSplashWork);
    PsxSetRotMatrix((PsxTurnMatrix *)gospelSplashWork);
    PsxSetTransMatrix((PsxMatrixNode *)gospelSplashWork);
    gospelSplashFrame = splash->frame;
    gospelPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&gospelSplashAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)gospelPacketPointer);
    if (!battlePaused && gospelSplashAnimation) {
        splash->frame++;
        if (splash->frame >= gospelSplashAnimation->kind->frameCount) {
            splash->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Works out the colour and the size of a light that is not drawn.
 * HOW: The colour goes to white in 25 frames, stays for 10, and the size grows for 30 more.
 *      Both are thrown away; only the frames are counted.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004755F7 ff7 RunGreatGospelUnusedLight */
void RunGreatGospelUnusedLight(void)
{
    int share;
    int thisUnused;
    int oneColour;
    EffectTask *light;
    int unused;
    int frames;
    int size;

    light = &effectTasks[currentEffectTask];
    frames = light->frame;
    if (frames < 25) {
        share = (frames << 12) / 25;
        oneColour = share * 255 >> 12;
        oneColour = oneColour | oneColour * 256 | oneColour << 16;
        size = 0xa00;
    } else {
        frames -= 25;
        if (frames < 10) {
            oneColour = 0xffffff;
            size = 0xa00;
        } else {
            frames -= 10;
            if (frames < 30) {
                share = (frames << 12) / 30;
                oneColour = 0xffffff;
                size = (share * 0x3e00 >> 12) + 0xa00;
            } else {
                light->state = 0xffff;
                return;
            }
        }
    }
    if (!battlePaused) {
        light->frame++;
    }
}

/* WHAT IT DOES: Draws the light that opens in the sky.
 * HOW: The model has a fixed place in the scene and its texture moves on by 16 places in 40
 *      frames, then the task ends.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004756E7 ff7 DrawGreatGospelSkyLight */
void DrawGreatGospelSkyLight(void)
{
    int theProgress;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    if (!(gospelSkyLightWorkReady & 1)) {
        gospelSkyLightWorkReady |= 1;
        gospelSkyLightWork = (EffectScratchWork *)GetScratchpad(0);
    }
    gospelSkyLightModel = GetDrawingOfSet(2, gospelDrawings);
    frames = task->frame;
    if (frames < 40) {
        theProgress = (frames << 12) / 40;
        gospelSkyLightTextureScroll = theProgress * 16 >> 12;
    } else {
        task->state = 0xffff;
        return;
    }
    PsxCompMatrix((PsxMatrix *)gospelSceneViewMatrix, gospelSkyLightMatrix, (PsxMatrixNode *)gospelSkyLightWork);
    PsxSetRotMatrix((PsxTurnMatrix *)gospelSkyLightWork);
    PsxSetTransMatrix((PsxMatrixNode *)gospelSkyLightWork);
    gospelPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&gospelSkyLightModel, battleOrderingTable + 0x406c, 0, (PsxTexturedPacket *)gospelPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the light in the sky while the figures fly down in it.
 * HOW: The model has a place in the scene and is turned a little about the y axis each frame.
 *      That turn is kept in its matrix, so the next use begins where this one ended. The task
 *      ends after 30 frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004757FD ff7 DrawGreatGospelTurningLight */
void DrawGreatGospelTurningLight(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(gospelTurningLightWorkReady & 1)) {
        gospelTurningLightWorkReady |= 1;
        gospelTurningLightWork = (EffectScratchWork *)GetScratchpad(0);
    }
    gospelTurningLightModel = GetDrawingOfSet(3, gospelDrawings);
    PsxCompMatrix((PsxMatrix *)gospelSceneViewMatrix, gospelTurningLightMatrix, (PsxMatrixNode *)gospelTurningLightWork);
    PsxSetRotMatrix((PsxTurnMatrix *)gospelTurningLightWork);
    PsxSetTransMatrix((PsxMatrixNode *)gospelTurningLightWork);
    gospelPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&gospelTurningLightModel, battleOrderingTable + 0x406c, 0, (PsxTexturedPacket *)gospelPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 30) {
            task->state = 0xffff;
        } else {
            PsxRotMatrixY(-4, (PsxMatrix *)gospelTurningLightMatrix);
        }
    }
}

/* WHAT IT DOES: Draws one figure that flies in a circle high above the scene.
 * HOW: The state of the task is the pose, one of ten that follow each other; the corners of the
 *      model are set to it before it is drawn. The figure is a sixteenth of its size and goes
 *      round and up or down by steps of its own. The task ends after 30 frames.
 * Entry: the task slot of the running effect (currentEffectTask); x is the radius, stepY the
 *        angle and the turn, z the step along y, valueD the step of the angle.
 * Exit: nothing. */
/* @implements 0x004758F9 ff7 DrawGreatGospelFigure */
void DrawGreatGospelFigure(void)
{
    s16 unusedVector[2];
    int unusedNow[3];
    ShownEffectTask *oneTask;

    oneTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    unusedVector[0] = 0;
    unusedVector[1] = 0;
    s16 unusedVectorZ[2] = {0};
    if (!(gospelFigureWorkReady & 1)) {
        gospelFigureWorkReady |= 1;
        gospelFigureWork = (ScaleWork *)GetScratchpad(0);
    }
    gospelFigureModel = GetDrawingOfSet(0, gospelDrawings);
    gospelFigurePose = oneTask->state;
    if (gospelFigureModel) {
        ForEachVertexWithNormal((int)SetGreatGospelFigureVertex, (DrawnPolygonSet *)gospelFigureModel->contents);
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)oneTask + 12), (PsxMatrix *)((int)gospelFigureWork + 16));
    gospelFigureWork->transX = oneTask->x * PsxSin(oneTask->stepY) >> 12;
    gospelFigureWork->transY = oneTask->y;
    gospelFigureWork->transZ = oneTask->x * PsxCos(oneTask->stepY) >> 12;
    gospelFigureWork->scaleZ = 256;
    gospelFigureWork->scaleY = 256;
    gospelFigureWork->scaleX = 256;
    PsxScaleMatrix((PsxMatrix *)((int)gospelFigureWork + 16), gospelFigureWork);
    PsxCompMatrix((PsxMatrix *)gospelSceneViewMatrix, (char *)((int)gospelFigureWork + 16), (PsxMatrixNode *)((int)gospelFigureWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)gospelFigureWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)gospelFigureWork + 16));
    gospelPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&gospelFigureModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)gospelPacketPointer);
    if (!battlePaused) {
        oneTask->frame++;
        if (oneTask->frame >= 30) {
            oneTask->state = 0xffff;
        } else {
            oneTask->state = (oneTask->state + 1) % 10;
            oneTask->y += oneTask->z;
            oneTask->stepY += oneTask->valueD;
        }
    }
}

/* WHAT IT DOES: Starts one thin beam of light per frame for 20 frames.
 * HOW: The beams stand 500 units round the middle of the scene, 10,000 up, leaning over in
 *      their own direction.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00475B27 ff7 StartGreatGospelThinBeams */
void StartGreatGospelThinBeams(void)
{
    MovingEffectTask *newTask;
    int index;
    EffectTask *task;
    int spare;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 1; index++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGospelThinBeam)];
            angle = rand() & 0xfff;
            newTask->x = PsxSin(angle) * 500 >> 12;
            newTask->y = 0xd8f0;
            newTask->z = PsxCos(angle) * 500 >> 12;
            newTask->stepX = 512;
            newTask->stepY = angle;
            newTask->stepZ = 0;
        }
        task->frame++;
        if (task->frame >= 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one thin beam of light.
 * HOW: It gets wider to its full width in 5 frames, then fades to black in 5 more.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00475C21 ff7 DrawGreatGospelThinBeam */
void DrawGreatGospelThinBeam(void)
{
    int theProgress;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    if (!(gospelThinBeamWorkReady & 1)) {
        gospelThinBeamWorkReady |= 1;
        gospelThinBeamWork = (ScaleWork *)GetScratchpad(0);
    }
    gospelThinBeamModel = GetDrawingOfSet(1, gospelDrawings);
    gospelThinBeamWork->scaleZ = 0x1000;
    gospelThinBeamWork->scaleY = 0x1000;
    frames = task->frame;
    if (frames < 5) {
        theProgress = (frames << 12) / 5;
        gospelThinBeamWork->scaleX = theProgress << 12 >> 12;
        gospelThinBeamFade = 0;
    } else {
        frames -= 5;
        if (frames < 5) {
            theProgress = (frames << 12) / 5;
            gospelThinBeamWork->scaleX = 0x1000;
            gospelThinBeamFade = theProgress;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)gospelThinBeamWork + 16));
    gospelThinBeamWork->transX = task->x;
    gospelThinBeamWork->transY = task->y;
    gospelThinBeamWork->transZ = task->z;
    PsxScaleMatrix((PsxMatrix *)((int)gospelThinBeamWork + 16), gospelThinBeamWork);
    PsxCompMatrix((PsxMatrix *)gospelSceneViewMatrix, (char *)((int)gospelThinBeamWork + 16), (PsxMatrixNode *)((int)gospelThinBeamWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)gospelThinBeamWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)gospelThinBeamWork + 16));
    PsxSetFarColour(0, 0, 0);
    gospelPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&gospelThinBeamModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)gospelPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one spot of the light that shines into the lens of the camera.
 * HOW: Its place is seen from the camera, not from the battle. It goes from its start to its
 *      end in 10 frames, so that the five spots spread to a row, then fades to black in 5. It
 *      is drawn in front of everything.
 * Entry: the task slot of the running effect (currentEffectTask); valueC is the size.
 * Exit: nothing. */
/* @implements 0x00475E0C ff7 DrawGreatGospelLensSpot */
void DrawGreatGospelLensSpot(void)
{
    int theProgress;
    MovingEffectTask *task;
    int frames;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    gospelLensSpotModel = GetDrawingOfSet(4, gospelDrawings);
    frames = task->frame;
    if (frames < 10) {
        theProgress = (frames << 12) / 10;
        gospelLensSpotX = task->x + (task->stepX * theProgress >> 12);
        gospelLensSpotY = task->y + (task->stepY * theProgress >> 12);
        gospelLensSpotZ = task->z + (task->stepZ * theProgress >> 12);
        gospelLensSpotFade = 0;
    } else {
        frames -= 10;
        if (frames < 5) {
            theProgress = (frames << 12) / 5;
            gospelLensSpotX = task->x + task->stepX;
            gospelLensSpotY = task->y + task->stepY;
            gospelLensSpotZ = task->z + task->stepZ;
            gospelLensSpotFade = theProgress;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    gospelLensSpotScaleZ = task->valueC;
    gospelLensSpotScaleY = gospelLensSpotScaleZ;
    gospelLensSpotScaleX = gospelLensSpotScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)&gospelLensSpotScaleX);
    PsxSetTransMatrix((PsxMatrixNode *)&gospelLensSpotScaleX);
    PsxSetFarColour(0, 0, 0);
    gospelPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&gospelLensSpotModel, battleOrderingTable + 0x4084, 0, (PsxTexturedPacket *)gospelPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts one thick beam of light per frame for 15 frames.
 * HOW: The beams stand 500 units round the middle of the scene, 7500 up, each one a quarter to
 *      nearly three quarters of a circle further. The sum that could start more beams in a
 *      frame always comes to one.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00475FCF ff7 StartGreatGospelThickBeams */
void StartGreatGospelThickBeams(void)
{
    MovingEffectTask *newTask;
    int amount;
    int thisUnused;
    EffectTask *source;
    int unused;

    source = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        amount = (u8)(source->frame * 256) + 256;
        while (amount >= 256) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGospelThickBeam)];
            gospelThickBeamAngle = gospelThickBeamAngle + (rand() & 0x7ff) + 0x400;
            newTask->x = PsxSin(gospelThickBeamAngle) * 500 >> 12;
            newTask->y = 0xe2b4;
            newTask->z = PsxCos(gospelThickBeamAngle) * 500 >> 12;
            newTask->stepX = 192;
            newTask->stepY = gospelThickBeamAngle;
            newTask->stepZ = 0;
            amount -= 256;
        }
        source->frame++;
        if (source->frame >= 15) {
            source->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one thick beam of light.
 * HOW: It is twice as large as a thin one, gets three times as wide in 5 frames, then fades to
 *      black in 10.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004760F6 ff7 DrawGreatGospelThickBeam */
void DrawGreatGospelThickBeam(void)
{
    int theProgress;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    if (!(gospelThickBeamWorkReady & 1)) {
        gospelThickBeamWorkReady |= 1;
        gospelThickBeamWork = (ScaleWork *)GetScratchpad(0);
    }
    gospelThickBeamModel = GetDrawingOfSet(1, gospelDrawings);
    gospelThickBeamWork->scaleZ = 0x2000;
    gospelThickBeamWork->scaleY = 0x2000;
    frames = task->frame;
    if (frames < 5) {
        theProgress = (frames << 12) / 5;
        gospelThickBeamWork->scaleX = theProgress * 0x3000 >> 12;
        gospelThickBeamFade = 0;
    } else {
        frames -= 5;
        if (frames < 10) {
            theProgress = (frames << 12) / 10;
            gospelThickBeamWork->scaleX = 0x3000;
            gospelThickBeamFade = theProgress;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)gospelThickBeamWork + 16));
    gospelThickBeamWork->transX = task->x;
    gospelThickBeamWork->transY = task->y;
    gospelThickBeamWork->transZ = task->z;
    PsxScaleMatrix((PsxMatrix *)((int)gospelThickBeamWork + 16), gospelThickBeamWork);
    PsxCompMatrix((PsxMatrix *)gospelSceneViewMatrix, (char *)((int)gospelThickBeamWork + 16), (PsxMatrixNode *)((int)gospelThickBeamWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)gospelThickBeamWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)gospelThickBeamWork + 16));
    PsxSetFarColour(0, 0, 0);
    gospelPacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&gospelThickBeamModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)gospelPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the task that makes sparkles round one target.
 * HOW: The state of the task is the target, its place the part of the body effects are aimed
 *      at.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x004762E4 ff7 StartGreatGospelSparkles */
void StartGreatGospelSparkles(int target)
{
    s16 *taskState;

    taskState = (s16 *)(StartEffectTask((int)RunGreatGospelSparkles) * 32 + (int)&effectTasks[0].state);
    *taskState = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)taskState + 4));
}

/* WHAT IT DOES: Starts one sparkle per frame round a target for 15 frames, then tells the
 *      battle of the effect on it.
 * HOW: The sparkle stands within 800 units along each axis and gets one of three colours and a
 *      random size of 0x1800 to 0x1FFF. The test of a constant 0 keeps a second, unused size in
 *      the code.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the target.
 * Exit: nothing. */
/* @implements 0x00476335 ff7 RunGreatGospelSparkles */
void RunGreatGospelSparkles(void)
{
    int theSparkleSize;
    ShownEffectTask *sparkle;
    int index;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (index = 0; index < 1; index++) {
        sparkle = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGospelSparkle)];
        sparkle->state = rand() % 3;
        sparkle->x = task->x + rand() % 0x640 + (-800);
        sparkle->y = task->y + rand() % 0x640 + (-800);
        sparkle->z = task->z + rand() % 0x640 + (-800);
        if (0) {
            theSparkleSize = 0x2000;
        } else {
            theSparkleSize = rand() % 0x800 + 0x1800;
        }
        sparkle->valueC = theSparkleSize;
    }
    task->frame++;
    if (task->frame >= 15) {
        ShowTargetHit(task->state);
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one sparkle that rises from a target.
 * HOW: Plays the sprite frame by frame, facing the camera and 500 units nearer to it. The
 *      colour goes from a common one to the one of its kind, and it rises 20 units per frame.
 *      The length of the sprite is read before the sprite is known to be there.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the colour,
 *        valueC the size.
 * Exit: nothing; the task ends after the last frame of the sprite. */
/* @implements 0x00476483 ff7 DrawGreatGospelSparkle */
void DrawGreatGospelSparkle(void)
{
    int theProgress;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    gospelSparkleAnimation = GetSecondOfSet(5, gospelDrawings);
    gospelSparkleTexture = GetSpriteOfSet(5, gospelDrawings);
    gospelSparkleFrame = task->frame;
    theProgress = (gospelSparkleFrame << 12) / gospelSparkleAnimation->kind->frameCount;
    PsxSetFarColour(gospelSparkleEndColours[task->state].red, gospelSparkleEndColours[task->state].green, gospelSparkleEndColours[task->state].blue);
    PsxDpqColour((ColourBytes *)gospelSparkleStartColour, theProgress, (ColourBytes *)gospelSparkleColour);
    gospelSparkleCode = 46;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -500);
    gospelPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&gospelSparkleAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)gospelPacketPointer);
    if (!battlePaused) {
        if (gospelSparkleAnimation && (++task->frame) >= gospelSparkleAnimation->kind->frameCount) {
            task->state = 0xffff;
        } else {
            task->y += 0xffec;
        }
    }
}

/* WHAT IT DOES: Gives the camera back when all other tasks of the effect are done.
 * HOW: Looks each frame whether no more than one other effect task is left, the one of the rain
 *      drops, which ends by itself.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004765E2 ff7 WaitForGreatGospelEnd */
void WaitForGreatGospelEnd(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->frame ^= 1;
    if (effectTaskCount <= 2) {
        task->state = 0xffff;
        cinematicEffectActive = 0;
    }
}

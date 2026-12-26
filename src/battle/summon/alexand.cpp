/* @flags /Od /Ob1 */
#include "game.h"

/* WHAT IT DOES: Loads the drawings and the sounds of Alexander's summon.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      Asks for the 15 drawings of the folder SUMMON/ALEXAND with keep kind 0: the flash, the
 *      blast dome, the smoke and the twelve pictures of the explosion.
 * Entry: none; reads battleResources.
 * Exit: nothing; alexanderDrawings remembers the set. */
/* @implements 0x00501360 ff7 LoadAlexanderDrawings */
void LoadAlexanderDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *options;
    void *drawingFilesRef;

    if (battleResources && !alexanderDrawings) {
        fileCount = 15;
        drawingFilesRef = alexanderDrawingFiles;
        drawResources = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/ALEXAND", folderPath);
        LoadDrawingSet((void *)fileCount, drawingFilesRef, options, (int *)&alexanderDrawings, (void *)drawResources);
        LoadSoundSets(alexanderSounds);
    }
}

/* WHAT IT DOES: Starts the summon of Alexander, Judgment.
 * HOW: Copies the flat ground into the ground that will be bent, because the last cast left it
 *      broken. Sets the turn and the place of the scene to 0, loads the drawings when needed
 *      and starts the scene.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00501401 ff7 StartAlexanderSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartAlexanderSummon(int targetMask, int actor)
{
    int unused[2];

    memcpy(alexanderGround, (const void *)alexanderFlatGround, 0x5394);
    alexanderSceneZ = 0;
    alexanderSceneY = alexanderSceneZ;
    alexanderSceneX = alexanderSceneY;
    alexanderSceneTurnZ = 0;
    alexanderSceneTurnY = alexanderSceneTurnZ;
    alexanderSceneTurnX = alexanderSceneTurnY;
    alexanderStartValue = 0;
    LoadAlexanderDrawings();
    StartAlexanderScene(targetMask, actor);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts Alexander's scene in place and starts its tasks.
 * HOW: The scene stands 5000 before the middle of the targets, on the side of the acting actor,
 *      and is turned round when the targets have the smaller z. One of two camera scripts is
 *      taken at random. Bit 8 of the stage's hide flags is set until the end.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00501484 ff7 StartAlexanderScene */
void StartAlexanderScene(int targetMask, int actor)
{
    int targetsCentre;
    s16 centreZ;

    GetTargetsCentre(alexanderTargetMask = targetMask, (PointWork *)&targetsCentre);
    if (centreZ < battleActorStates[actor].z) {
        alexanderSceneTurnY = 0x800;
        alexanderSceneZ = centreZ + 0x1388;
    } else {
        alexanderSceneZ = centreZ - 0x1388;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&alexanderSceneTurnX, (PsxMatrix *)&alexanderSceneMatrix);
    ClearAlexanderParticles();
    StartEffectTask((int)RunAlexanderParticles);
    if (rand() & 0x100) {
        StartAlexanderCamera((int)alexanderCameraScriptA, (int)&alexanderSceneMatrix, actor);
    } else {
        StartAlexanderCamera((int)alexanderCameraScriptB, (int)&alexanderSceneMatrix, actor);
    }
    StartEffectTask((int)RunAlexanderScene);
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera of the summon of Alexander by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names actor 0.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x00501567 ff7 StartAlexanderCamera */
void StartAlexanderCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of the
 *      summon of Alexander.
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
/* @implements 0x005015A7 ff7 RunAlexanderCamera */
void RunAlexanderCamera(void)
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
            alexanderCameraEyeFramesLeft = 0;
            alexanderCameraTargetFramesLeft = 0;
            alexanderCameraEyeActor = 0xffff;
            alexanderCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!alexanderCameraEyeFramesLeft || !alexanderCameraTargetFramesLeft) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                alexanderMovingPoint = (AlexanderCameraPoint *)&alexanderCameraEyeCommand;
                alexanderOtherPoint = (AlexanderCameraPoint *)&alexanderCameraTargetCommand;
            } else {
                alexanderMovingPoint = (AlexanderCameraPoint *)&alexanderCameraTargetCommand;
                alexanderOtherPoint = (AlexanderCameraPoint *)&alexanderCameraEyeCommand;
            }
            alexanderMovingPoint->command = word & ~0xc0;
            switch ((u32)alexanderMovingPoint->command) {
            case 0:
                alexanderMovingPoint->framesLeft = ReadAlexanderCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                alexanderMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                alexanderMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                alexanderMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                alexanderMovingPoint->framesLeft = ReadAlexanderCameraFrames((int *)((int)cameraTask + 12));
                alexanderMovingPoint->stepX = (*cameraTask->script - alexanderMovingPoint->x) / alexanderMovingPoint->framesLeft;
                cameraTask->script++;
                alexanderMovingPoint->stepY = (*cameraTask->script - alexanderMovingPoint->y) / alexanderMovingPoint->framesLeft;
                cameraTask->script++;
                alexanderMovingPoint->stepZ = (*cameraTask->script - alexanderMovingPoint->z) / alexanderMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = alexanderOtherPoint->x - alexanderMovingPoint->x;
                place->y = alexanderOtherPoint->y - alexanderMovingPoint->y;
                place->z = alexanderOtherPoint->z - alexanderMovingPoint->z;
                alexanderMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)alexanderMovingPoint + 24) = *(Block8 *)((char *)alexanderMovingPoint + 16);
                alexanderMovingPoint->framesLeft = ReadAlexanderCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                alexanderMovingPoint->stepX = (place->x - alexanderMovingPoint->x) / alexanderMovingPoint->framesLeft;
                alexanderMovingPoint->stepY = (place->y - alexanderMovingPoint->y) / alexanderMovingPoint->framesLeft;
                alexanderMovingPoint->stepZ = (place->z - alexanderMovingPoint->z) / alexanderMovingPoint->framesLeft;
                switch (alexanderOtherPoint->command) {
                case 2:
                    otherEnd->x = alexanderOtherPoint->x + alexanderOtherPoint->stepX * alexanderOtherPoint->framesLeft;
                    otherEnd->y = alexanderOtherPoint->y + alexanderOtherPoint->stepY * alexanderOtherPoint->framesLeft;
                    otherEnd->z = alexanderOtherPoint->z + alexanderOtherPoint->stepZ * alexanderOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = alexanderOtherPoint->x;
                    otherEnd->y = alexanderOtherPoint->y;
                    otherEnd->z = alexanderOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                alexanderMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - alexanderMovingPoint->progress) / alexanderMovingPoint->framesLeft;
                break;
            case 4:
                alexanderMovingPoint->framesLeft = ReadAlexanderCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - alexanderMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - alexanderMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - alexanderMovingPoint->z;
                cameraTask->script++;
                alexanderMovingPoint->baseX = (place->x - alexanderMovingPoint->stepX * alexanderMovingPoint->framesLeft) * 2 / (alexanderMovingPoint->framesLeft * alexanderMovingPoint->framesLeft);
                alexanderMovingPoint->baseY = (place->y - alexanderMovingPoint->stepY * alexanderMovingPoint->framesLeft) * 2 / (alexanderMovingPoint->framesLeft * alexanderMovingPoint->framesLeft);
                alexanderMovingPoint->baseZ = (place->z - alexanderMovingPoint->stepZ * alexanderMovingPoint->framesLeft) * 2 / (alexanderMovingPoint->framesLeft * alexanderMovingPoint->framesLeft);
                break;
            case 5:
                alexanderMovingPoint->framesLeft = ReadAlexanderCameraFrames((int *)((int)cameraTask + 12));
                alexanderMovingPoint->progress = 0;
                alexanderMovingPoint->progressStep = 0x1000 / alexanderMovingPoint->framesLeft;
                alexanderMovingPoint->baseX = alexanderMovingPoint->x;
                alexanderMovingPoint->baseY = alexanderMovingPoint->y;
                alexanderMovingPoint->baseZ = alexanderMovingPoint->z;
                alexanderMovingPoint->stepX = *cameraTask->script - alexanderMovingPoint->x;
                cameraTask->script++;
                alexanderMovingPoint->stepY = *cameraTask->script - alexanderMovingPoint->y;
                cameraTask->script++;
                alexanderMovingPoint->stepZ = *cameraTask->script - alexanderMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(alexanderMovingPoint->actor = *cameraTask->script++)) {
                    alexanderMovingPoint->actor = cameraTask->actorOrPage;
                }
                alexanderMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                alexanderMovingPoint->actor = 0xffff;
                break;
            case 8:
                alexanderMovingPoint->framesLeft = ReadAlexanderCameraFrames((int *)((int)cameraTask + 12));
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        alexanderMovingPoint = (AlexanderCameraPoint *)&alexanderCameraEyeCommand;
        alexanderOtherPoint = (AlexanderCameraPoint *)&alexanderCameraTargetCommand;
        for (side = 0; side < 2; side++) {
            switch ((u32)alexanderMovingPoint->command) {
            case 0:
                break;
            case 4:
                alexanderMovingPoint->stepX += alexanderMovingPoint->baseX;
                alexanderMovingPoint->stepY += alexanderMovingPoint->baseY;
                alexanderMovingPoint->stepZ += alexanderMovingPoint->baseZ;
            case 2:
                alexanderMovingPoint->x += alexanderMovingPoint->stepX;
                alexanderMovingPoint->y += alexanderMovingPoint->stepY;
                alexanderMovingPoint->z += alexanderMovingPoint->stepZ;
                break;
            case 3:
                alexanderMovingPoint->baseX += alexanderMovingPoint->stepX;
                alexanderMovingPoint->baseY += alexanderMovingPoint->stepY;
                alexanderMovingPoint->baseZ += alexanderMovingPoint->stepZ;
                alexanderMovingPoint->progress += alexanderMovingPoint->progressStep;
                thisWide->x = alexanderOtherPoint->x - alexanderMovingPoint->baseX;
                thisWide->y = alexanderOtherPoint->y - alexanderMovingPoint->baseY;
                thisWide->z = alexanderOtherPoint->z - alexanderMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                alexanderMovingPoint->x = alexanderOtherPoint->x - (place->x * alexanderMovingPoint->progress >> 12);
                alexanderMovingPoint->y = alexanderOtherPoint->y - (place->y * alexanderMovingPoint->progress >> 12);
                alexanderMovingPoint->z = alexanderOtherPoint->z - (place->z * alexanderMovingPoint->progress >> 12);
                break;
            case 5:
                alexanderMovingPoint->progress += alexanderMovingPoint->progressStep;
                progress = alexanderMovingPoint->progress;
                progress = PsxSin(PsxSin(progress / 4) / 4);
                alexanderMovingPoint->x = alexanderMovingPoint->baseX + (alexanderMovingPoint->stepX * progress >> 12);
                alexanderMovingPoint->y = alexanderMovingPoint->baseY + (alexanderMovingPoint->stepY * progress >> 12);
                alexanderMovingPoint->z = alexanderMovingPoint->baseZ + (alexanderMovingPoint->stepZ * progress >> 12);
            }
            alexanderMovingPoint->framesLeft--;
            alexanderMovingPoint = (AlexanderCameraPoint *)&alexanderCameraTargetCommand;
            alexanderOtherPoint = (AlexanderCameraPoint *)&alexanderCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (alexanderCameraEyeCommand != 8) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (alexanderCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&alexanderCameraEyePlaceXY, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&alexanderCameraEyePlaceXY, thisWide);
                if (alexanderCameraEyeBone != -1) {
                    GetActorBonePosition(alexanderCameraEyeActor, alexanderCameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[alexanderCameraEyeActor].x;
                    place->y = battleActorStates[alexanderCameraEyeActor].y;
                    place->z = battleActorStates[alexanderCameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (alexanderCameraTargetCommand != 8) {
            if (alexanderCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&alexanderCameraTargetPlaceXY, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&alexanderCameraTargetPlaceXY, thisWide);
                if (alexanderCameraTargetBone != -1) {
                    GetActorBonePosition(alexanderCameraTargetActor, alexanderCameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[alexanderCameraTargetActor].x;
                    place->y = battleActorStates[alexanderCameraTargetActor].y;
                    place->z = battleActorStates[alexanderCameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (alexanderCameraEyeCommand != 8) {
            *(int *)&cameraEyeX = alexanderCameraEyePlaceXY;
            *(int *)&cameraEyeZ = alexanderCameraEyePlaceZ;
        }
        if (alexanderCameraTargetCommand != 8) {
            *(int *)&cameraTargetX = alexanderCameraTargetPlaceXY;
            *(int *)&cameraTargetZ = alexanderCameraTargetPlaceZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table, counted from 1, that an effect can
 *      fill; nothing fills it in this one.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x005024B6 ff7 ReadAlexanderCameraFrames */
s16 ReadAlexanderCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = alexanderCameraFrameTable[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Empties the list of the 200 particles of Alexander's summon.
 * HOW: Sets the routine of every place to 0.
 * Entry: nothing.
 * Exit: nothing; the list is empty. */
/* @implements 0x005024F0 ff7 ClearAlexanderParticles */
void ClearAlexanderParticles(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        alexanderParticleRoutines[i] = 0;
    }
}

/* WHAT IT DOES: Runs the smoke and spark particles of Alexander's summon.
 * HOW: Calls the routine of every place in use with its record. A place whose state is -1
 *      becomes free. The task ends when no particle is left and it is the last effect task that
 *      runs.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00502523 ff7 RunAlexanderParticles */
void RunAlexanderParticles(void)
{
    int index;
    s16 *taskState;
    int aliveCount;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    aliveCount = 0;
    for (index = 0; index < 200; index++) {
        if (alexanderParticleRoutines[index]) {
            ((int (*)(int))alexanderParticleRoutines[index])(index * 24 + (int)&alexanderParticles[0].state);
            if (alexanderParticles[index].state == -1) {
                alexanderParticleRoutines[index] = 0;
            } else {
                aliveCount++;
            }
        }
    }
    if (!aliveCount && effectTaskCount <= 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Leads the whole summon of Alexander from the breaking ground to the damage.
 * HOW: Works out the matrix of the scene as the camera sees it, then starts the parts by the
 *      frame. 0 takes the pictures of the ground. 5 bends the ground, with smoke, a shaking
 *      camera and sound. 43 asks for the creature, 44 raises it out of the ground, 75 lets pieces
 *      fall off it, 105 fades the stage and lets smoke stream, 155 plays the sound of its step,
 *      179 shakes the camera and blows 40 puffs from two places beside it. 190 sprays sparks
 *      before its head, 215 draws two rays over the ground at random, 245 is the flash with
 *      beams, 250 the blast with 40 flying pieces and 100 dark triangles on the ground, 270 the
 *      pictures of the explosion. 272 turns the screen white and 289 sends the creature away. At
 *      291 the white goes again, the targets are hit, and the pictures of the ground and the
 *      sounds are given back. The random values have a fixed value beside them behind a test for
 *      0 that never holds; the same is true of the first part, which would slide the pictures of
 *      the ground over the screen.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005025CE ff7 RunAlexanderScene */
void RunAlexanderScene(void)
{
    int cornerTurnKept;
    int distanceRandom;
    int thisPieceSize;
    int onePieceAmount;
    int pieceRise;
    int piece_distance_here;
    int thisSecondSwing;
    int tiltRandomWord;
    int secondWave;
    int firstSwing;
    int firstTiltWord;
    int wave_random_kept;
    int myPuffSize;
    int puffRise;
    int myPuffSpeed;
    int height;
    int paletteKept;
    int top;
    int testLeft;
    int testRow;
    int textureColumn;
    int testColour;
    int widthKept;
    ShardEffectTask *part;
    int ownSide;
    int count;
    ImpactRecord *creatureMessage;
    EffectTask *taskNow;
    int time;
    int distance;
    int oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    if (!(alexanderSceneWorkReady & 1)) {
        alexanderSceneWorkReady |= 1;
        alexanderSceneWork = GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&alexanderSceneMatrix, (PsxMatrixNode *)alexanderViewMatrix);
    if (battlePaused) {
        return;
    }
    if (0) {
        testLeft = alexanderTestScroll % 512;
        alexanderTestScroll++;
        top = 100;
        widthKept = 256;
        height = 256;
        textureColumn = 0;
        testRow = 0;
        paletteKept = 0;
        testColour = -1;
        if (GetEffectTexture(alexanderTrianglePicture)) {
            AddFlatTexturedRect(testLeft, top, widthKept, height, textureColumn, testRow, paletteKept, 0x3f800000, testColour, 0, GetEffectTexture(alexanderTrianglePicture));
        }
        testLeft = (alexanderTestScroll + 256) % 512;
        if (GetEffectTexture(alexanderQuadPicture)) {
            AddFlatTexturedRect(testLeft, top, widthKept, height, textureColumn, testRow, paletteKept, 0x3f800000, testColour, 0, GetEffectTexture(alexanderQuadPicture));
        }
    }
    if (taskNow->frame == 105) {
        stageColourRed = 0;
        stageColourGreen = 0;
        stageColourBlue = 0;
        FadeStageBrightness(0x400, 50);
    }
    time = taskNow->frame;
    if (time < 5) {
        if (!time) {
            PhotographAlexanderGround();
        }
    } else {
        time -= 5;
        if (time < 10) {
            if (!time) {
                part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderGround)];
                part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)StartAlexanderSmoke)];
                part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)ShakeAlexanderCamera)];
            }
            if (!time) {
                PlayEffectSound(34, 64, 0);
            }
        } else {
            time -= 10;
            if (time < 30) {
                if (time == 28) {
                    creatureMessage = NewEffectMessage(1);
                    creatureMessage->x = 0;
                    creatureMessage->y = 0x4e20;
                    creatureMessage->z = alexanderSceneZ;
                    creatureMessage->angle = alexanderSceneTurnY + 0x800;
                }
                if (time == 29) {
                    summonActorBlue = 0;
                    summonActorGreen = summonActorBlue;
                    summonActorRed = summonActorGreen;
                    summonActorTransparency = 0x1000;
                    StartEffectTask((int)RaiseAlexander);
                }
            } else {
                time -= 30;
                if (time < 30) {
                } else {
                    time -= 30;
                    if (time < 30) {
                        if (!time) {
                            part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)StartAlexanderFallingPieces)];
                        }
                        if (time == 10) {
                            PlayEffectSound(34, 64, 1);
                        }
                    } else {
                        time -= 30;
                        if (time < 40) {
                            if (!time) {
                                part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)StartAlexanderBodySmoke)];
                            }
                        } else {
                            time -= 40;
                            if (time < 10) {
                            } else {
                                time -= 10;
                                if (time < 35) {
                                    if (time == 24) {
                                        part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)ShakeAlexanderCameraStep)];
                                    }
                                    if (time == 24) {
                                        for (count = 0; count < 20; count++) {
                                            for (ownSide = 0; ownSide < 2; ownSide++) {
                                                part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderBlownSmoke)];
                                                oneAngle = (count << 12) / 20 + rand() % 204;
                                                part->x = alexanderSmokePlaces[ownSide].x + (PsxSin(oneAngle) * 800 >> 12);
                                                part->y = 0;
                                                part->z = alexanderSmokePlaces[ownSide].z + (PsxCos(oneAngle) * 800 >> 12);
                                                if (0) {
                                                    myPuffSpeed = 100;
                                                } else {
                                                    myPuffSpeed = rand() % 50 + 50;
                                                }
                                                distance = myPuffSpeed;
                                                part->stepX = distance * PsxSin(oneAngle) >> 12;
                                                if (0) {
                                                    puffRise = 50;
                                                } else {
                                                    puffRise = rand() % 20 + 30;
                                                }
                                                part->stepY = -puffRise;
                                                part->stepZ = distance * PsxCos(oneAngle) >> 12;
                                                if (0) {
                                                    myPuffSize = 0x4000;
                                                } else {
                                                    myPuffSize = rand() % 0x2000 + 0x2000;
                                                }
                                                part->valueA = myPuffSize;
                                            }
                                        }
                                    }
                                    if (!time) {
                                        PlayEffectSound(34, 64, 2);
                                        UnloadSoundEffect(525, 0);
                                        UnloadSoundEffect(526, 0);
                                        UnloadSoundEffect(527, 0);
                                    }
                                } else {
                                    time -= 35;
                                    if (time < 25) {
                                        if (!time) {
                                            part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)StartAlexanderSparks)];
                                        }
                                    } else {
                                        time -= 25;
                                        if (time < 30) {
                                            if (!time) {
                                                part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderRay)];
                                                part->state = 0;
                                                part->x = rand() & 0xfff;
                                                oneAngle = part->x;
                                                part->stepX = 119;
                                                part->y = rand() % 0x800 - 0x400;
                                                if (0) {
                                                    wave_random_kept = 0x3000;
                                                } else {
                                                    wave_random_kept = rand() % 0x2000 + 0x1000;
                                                }
                                                part->stepY = -wave_random_kept / 30;
                                                if (0) {
                                                    firstTiltWord = 640;
                                                } else {
                                                    firstTiltWord = rand() % 256 + 384;
                                                }
                                                part->z = firstTiltWord;
                                                if (0) {
                                                    firstSwing = 0x7d0;
                                                } else {
                                                    firstSwing = rand() % 1000 + 1000;
                                                }
                                                part->valueA = *(u16 *)&firstSwing;
                                                part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderRay)];
                                                part->state = 1;
                                                part->x = oneAngle + (rand() & 0x7ff) + 0x400;
                                                part->stepX = 119;
                                                part->y = rand() % 0x800 - 0x400;
                                                if (0) {
                                                    secondWave = 0x3000;
                                                } else {
                                                    secondWave = rand() % 0x2000 + 0x1000;
                                                }
                                                part->stepY = secondWave / 30;
                                                if (0) {
                                                    tiltRandomWord = 640;
                                                } else {
                                                    tiltRandomWord = rand() % 256 + 384;
                                                }
                                                part->z = -tiltRandomWord;
                                                if (0) {
                                                    thisSecondSwing = 0x7d0;
                                                } else {
                                                    thisSecondSwing = rand() % 1000 + 1000;
                                                }
                                                part->valueA = *(u16 *)&thisSecondSwing;
                                                PlayEffectSound(34, 64, 3);
                                                UnloadSoundEffect(528, 1);
                                                UnloadSoundEffect(529, 1);
                                                UnloadSoundEffect(530, 1);
                                            }
                                        } else {
                                            time -= 30;
                                            if (time < 5) {
                                                if (!time) {
                                                    part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderFlash)];
                                                    part->x = 0;
                                                    part->y = 0;
                                                    part->z = 0x1388;
                                                    part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)StartAlexanderBeams)];
                                                }
                                            } else {
                                                time -= 5;
                                                if (time < 20) {
                                                    if (!time) {
                                                        part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderBlast)];
                                                        for (count = 0; count < 40; count++) {
                                                            part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderBlastPiece)];
                                                            part->state = rand() % 3;
                                                            oneAngle = rand() & 0xfff;
                                                            if (0) {
                                                                piece_distance_here = 0x1388;
                                                            } else {
                                                                piece_distance_here = rand() % 0x1194 + 500;
                                                            }
                                                            distance = piece_distance_here;
                                                            part->x = distance * PsxSin(oneAngle) >> 12;
                                                            part->y = 0;
                                                            part->z = (distance * PsxCos(oneAngle) >> 12) + 0x1388;
                                                            if (0) {
                                                                pieceRise = 700;
                                                            } else {
                                                                pieceRise = rand() % 600 + 100;
                                                            }
                                                            part->stepY = -pieceRise;
                                                            if (0) {
                                                                onePieceAmount = 800;
                                                            } else {
                                                                onePieceAmount = rand() % 600 + 200;
                                                            }
                                                            part->amount = -onePieceAmount;
                                                            if (0) {
                                                                thisPieceSize = 592;
                                                            } else {
                                                                thisPieceSize = rand() % 512 + 80;
                                                            }
                                                            part->valueA = thisPieceSize;
                                                            part->matrix = (PsxMatrix *)(rand() & 0xffffff);
                                                        }
                                                        for (count = 0; count < 100; count++) {
                                                            oneAngle = rand() & 0xfff;
                                                            if (0) {
                                                                distanceRandom = 0x1388;
                                                            } else {
                                                                distanceRandom = rand() % 0x1194 + 500;
                                                            }
                                                            distance = distanceRandom;
                                                            alexanderSceneWork->corner0X = distance * PsxSin(oneAngle) >> 12;
                                                            alexanderSceneWork->corner0Z = (distance * PsxCos(oneAngle) >> 12) + 0x1388;
                                                            for (ownSide = 0; ownSide < 3; ownSide++) {
                                                                if (0) {
                                                                    cornerTurnKept = 0x700;
                                                                } else {
                                                                    cornerTurnKept = rand() % 0x500 + 512;
                                                                }
                                                                oneAngle += cornerTurnKept;
                                                                *(s16 *)((char *)alexanderDarkTriangles + count * 24 + ownSide * 8) = alexanderSceneWork->corner0X + (PsxSin(oneAngle) * 1000 >> 12);
                                                                *(s16 *)((char *)alexanderDarkTriangles + count * 24 + ownSide * 8 + 2) = 0;
                                                                *(s16 *)((char *)alexanderDarkTriangles + count * 24 + ownSide * 8 + 4) = alexanderSceneWork->corner0Z + (PsxCos(oneAngle) * 1000 >> 12);
                                                            }
                                                        }
                                                        StartEffectTask((int)DrawAlexanderDarkTriangles);
                                                    }
                                                } else {
                                                    time -= 20;
                                                    if (time < 21) {
                                                        if (!time) {
                                                            part = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderExplosionPicture)];
                                                        }
                                                        if (time == 2) {
                                                            FadeScreenToWhite(10);
                                                        }
                                                        if (time == 19) {
                                                            FadeStageBrightness(0, 1);
                                                            NewEffectMessage(2);
                                                        }
                                                    } else {
                                                        stageHideFlags = 0;
                                                        FadeScreenFromWhite(8);
                                                        for (count = 0; count < 10; count++) {
                                                            if (alexanderTargetMask & 1 << count) {
                                                                ShowTargetHit(count);
                                                            }
                                                        }
                                                        taskNow->state = 0xffff;
                                                        if (alexanderTrianglePicture >= 0) {
                                                            ReleaseEffectTexture(alexanderTrianglePicture);
                                                            alexanderTrianglePicture = -1;
                                                        }
                                                        if (alexanderTrianglePictureAdded >= 0) {
                                                            ReleaseEffectTexture(alexanderTrianglePictureAdded);
                                                            alexanderTrianglePictureAdded = -1;
                                                        }
                                                        if (alexanderQuadPicture >= 0) {
                                                            ReleaseEffectTexture(alexanderQuadPicture);
                                                            alexanderQuadPicture = -1;
                                                        }
                                                        if (alexanderQuadPictureAdded >= 0) {
                                                            ReleaseEffectTexture(alexanderQuadPictureAdded);
                                                            alexanderQuadPictureAdded = -1;
                                                        }
                                                        UnloadSoundEffect(531, 2);
                                                        UnloadSoundEffect(532, 2);
                                                        UnloadSoundEffect(533, 2);
                                                        UnloadSoundEffect(534, 3);
                                                        UnloadSoundEffect(535, 3);
                                                        UnloadSoundEffect(536, 3);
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
    taskNow->frame++;
}

/* WHAT IT DOES: Shakes the camera while the ground breaks and Alexander rises.
 * HOW: For 40 frames up and down by 50, for 30 frames along z by 50, then up and down again and
 *      dying away in 10. Eye and target move together, one way on odd frames and back on even
 *      ones.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the eye and the target of the camera are moved. */
/* @implements 0x00503365 ff7 ShakeAlexanderCamera */
void ShakeAlexanderCamera(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        *(int *)&alexanderShakeZ = 0;
        *(int *)&alexanderShakeY = *(int *)&alexanderShakeZ;
        phaseFrame = task->frame;
        if (phaseFrame < 40) {
            *(int *)&alexanderShakeY = 50;
        } else {
            phaseFrame -= 40;
            if (phaseFrame < 30) {
                *(int *)&alexanderShakeZ = 50;
            } else {
                phaseFrame -= 30;
                if (phaseFrame < 10) {
                    theShare = (phaseFrame << 12) / 10;
                    *(int *)&alexanderShakeY = (0x1000 - theShare) * 50 >> 12;
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
        if (task->frame & 1) {
            cameraEyeY += alexanderShakeY;
            cameraTargetY += alexanderShakeY;
            cameraEyeZ += alexanderShakeZ;
            cameraTargetZ += alexanderShakeZ;
        } else {
            cameraEyeY -= alexanderShakeY;
            cameraTargetY -= alexanderShakeY;
            cameraEyeZ -= alexanderShakeZ;
            cameraTargetZ -= alexanderShakeZ;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Takes the pictures of the stage's ground that Alexander's broken ground is
 *      covered with.
 * HOW: Fills in the part of the screen, 192 by 256 or half of that in the low screen modes, and
 *      a matrix that looks at the place of the scene from 12288 away.
 * Entry: nothing.
 * Exit: nothing; four pictures of the ground are asked for. */
/* @implements 0x005034E6 ff7 PhotographAlexanderGround */
void PhotographAlexanderGround(void)
{
    int viewMatrix[8];

    if (battleResolutionMode == 2) {
        alexanderPictureLeft = battleViewX;
        alexanderPictureTop = battleViewY;
        alexanderPictureWidth = 192;
        alexanderPictureHeight = 256;
    } else {
        alexanderPictureLeft = battleViewX;
        alexanderPictureTop = battleViewY;
        alexanderPictureWidth = 96;
        alexanderPictureHeight = 128;
    }
    alexanderGroundTurnM22 = alexanderSceneMatrix;
    alexanderGroundTurnM00 = alexanderGroundTurnM22;
    if (alexanderSceneTurnY) {
        alexanderGroundTurnZ = alexanderSceneZ;
    } else {
        alexanderGroundTurnZ = -alexanderSceneZ;
    }
    PsxCompMatrix((PsxMatrix *)alexanderGroundCamera, (char *)&alexanderGroundTurnM00, (PsxMatrixNode *)viewMatrix);
    TakeAlexanderGroundPictures((PsxTurnMatrix *)viewMatrix, (PsxShortVector *)&alexanderPictureLeft);
}

/* WHAT IT DOES: Has the ground of the stage drawn into four textures.
 * HOW: Asks four times for part 1 of the stage: with texture kind 12 and 4, each with keep kind
 *      4 for solid faces and 1 for faces that are added. A picture that gets no place is left
 *      out. Nothing happens when the stage is not loaded.
 * Entry: the matrix to look with and the part of the screen: left, top, width and height.
 * Exit: nothing; the numbers of the textures are remembered. */
/* @implements 0x005035BD ff7 TakeAlexanderGroundPictures */
void TakeAlexanderGroundPictures(PsxTurnMatrix *viewMatrix, PsxShortVector *screenPart)
{
    int stageModel;
    PictureCopyRequest *copy;

    PsxSetRotMatrix(viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    if (battleResources && *(int *)battleResources) {
        stageModel = *(int *)battleResources;
        copy = TakeEffectTexture();
        if (copy) {
            copy->source = 1;
            copy->model = GetStagePart(1, stageModel);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)copy + 136));
            copy->colourKeyOn = 0;
            copy->textureKind = 12;
            copy->blendKind = 4;
            copy->left = screenPart->x;
            copy->top = screenPart->y;
            copy->width = screenPart->z;
            copy->height = screenPart->height;
            copy->stepX = 1;
            copy->stepY = 1;
            alexanderQuadPicture = copy->slot;
        }
        copy = TakeEffectTexture();
        if (copy) {
            copy->source = 1;
            copy->model = GetStagePart(1, stageModel);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)copy + 136));
            copy->colourKeyOn = 0;
            copy->textureKind = 12;
            copy->blendKind = 1;
            copy->left = screenPart->x;
            copy->top = screenPart->y;
            copy->width = screenPart->z;
            copy->height = screenPart->height;
            copy->stepX = 1;
            copy->stepY = 1;
            alexanderQuadPictureAdded = copy->slot;
        }
        copy = TakeEffectTexture();
        if (copy) {
            copy->source = 1;
            copy->model = GetStagePart(1, stageModel);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)copy + 136));
            copy->colourKeyOn = 0;
            copy->textureKind = 4;
            copy->blendKind = 4;
            copy->left = screenPart->x;
            copy->top = screenPart->y;
            copy->width = screenPart->z;
            copy->height = screenPart->height;
            copy->stepX = 1;
            copy->stepY = 1;
            alexanderTrianglePicture = copy->slot;
        }
        copy = TakeEffectTexture();
        if (copy) {
            copy->source = 1;
            copy->model = GetStagePart(1, stageModel);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)copy + 136));
            copy->colourKeyOn = 0;
            copy->textureKind = 4;
            copy->blendKind = 1;
            copy->left = screenPart->x;
            copy->top = screenPart->y;
            copy->width = screenPart->z;
            copy->height = screenPart->height;
            copy->stepX = 1;
            copy->stepY = 1;
            alexanderTrianglePictureAdded = copy->slot;
        }
    }
}

/* WHAT IT DOES: Bends the ground open where Alexander comes up and draws it.
 * HOW: Goes through ten shapes of the ground, four frames each, moving every point evenly from
 *      one to the next; then the last one stays for 60 frames. The faces carry the pictures
 *      taken of the stage. The corners worked out after the drawing are not used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00503955 ff7 RunAlexanderGround */
void RunAlexanderGround(void)
{
    int tableNumber;
    int rowShare;
    int thisUnused;
    int unusedZero;
    int unused;
    int progress;
    int row;
    EffectTask *taskNow;
    int time;
    int unusedNow;

    taskNow = &effectTasks[currentEffectTask];
    tableNumber = 0;
    if (!(alexanderGroundWorkReady & 1)) {
        alexanderGroundWorkReady |= 1;
        alexanderGroundWork = GetScratchpad(0);
    }
    time = taskNow->frame;
    if (!time) {
    } else {
        time--;
        if (time < 40) {
            if (!(time % 4)) {
                GetAlexanderGroundOffsets((int *)alexanderGround, (AlexanderShapePoint *)alexanderGroundShapes[time / 4], (AlexanderPointOffset *)alexanderGroundOffsets);
            }
            progress = (time % 4 + 1 << 12) / 4;
            MoveAlexanderGround((int *)alexanderGround, (AlexanderShapePoint *)alexanderGroundShapes[time / 4], (AlexanderPointOffset *)alexanderGroundOffsets, progress);
        } else {
            time -= 40;
            if (time < 60) {
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
        PsxCompMatrix((PsxMatrix *)alexanderViewMatrix, alexanderGroundMatrix, (PsxMatrixNode *)((int)alexanderGroundWork + 32));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)alexanderGroundWork + 32));
        PsxSetTransMatrix((PsxMatrixNode *)((int)alexanderGroundWork + 32));
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(alexanderTrianglePicture));
        SetPrimitiveSprite(9, 1, (int)GetEffectTexture(alexanderTrianglePicture));
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(alexanderQuadPicture));
        SetPrimitiveSprite(11, 1, (int)GetEffectTexture(alexanderQuadPicture));
        PsxSetFarColour(0, 0, 0);
        battlePacketPointer = (PsxTexturedPacket *)DrawAlexanderGround((AlexanderGroundRequest *)alexanderGroundRequest, tableNumber * 0x400 + (int)alexanderGroundDepthTable, 8, (int)battlePacketPointer);
        alexanderGroundWork->corner3Y = 0;
        alexanderGroundWork->corner2Y = 0;
        alexanderGroundWork->corner1Y = 0;
        alexanderGroundWork->corner0Y = 0;
        unusedZero = 0;
        for (row = 0; row < 2; row++) {
            rowShare = (row << 12) / 2;
            alexanderGroundWork->corner1Z = (rowShare * 0x2e88 >> 12) - 0x16e4;
            alexanderGroundWork->corner0Z = alexanderGroundWork->corner1Z;
            rowShare = (row + 1 << 12) / 2;
            alexanderGroundWork->corner3Z = (rowShare * 0x2e88 >> 12) - 0x16e4;
            alexanderGroundWork->corner2Z = alexanderGroundWork->corner3Z;
        }
    }
    if (!battlePaused) {
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Works out how far each point of the ground is from its place in the next shape.
 * HOW: The first number of the ground is the length of its points in bytes, 8 for each. The
 *      next shape is taken from the present one.
 * Entry: the ground, the next shape and the list to fill.
 * Exit: nothing; the list holds the distances. */
/* @implements 0x00503C4A ff7 GetAlexanderGroundOffsets */
void GetAlexanderGroundOffsets(int *ground, AlexanderShapePoint *nextShape, AlexanderPointOffset *offsets)
{
    int i;
    int pointCount;
    AlexanderStartPoint *thePoint;

    pointCount = *ground / 8;
    thePoint = (AlexanderStartPoint *)((int)ground + 4);
    for (i = 0; i < pointCount; i++) {
        offsets->x = thePoint->x - nextShape->x;
        offsets->y = thePoint->y - nextShape->y;
        offsets->z = thePoint->z - nextShape->z;
        thePoint++;
        nextShape++;
        offsets++;
    }
}

/* WHAT IT DOES: Puts the points of the ground a part of the way to the next shape.
 * HOW: Each point is the point of the next shape with the rest of the distance added.
 * Entry: the ground, the next shape, the distances, and the share of the way, 0x1000 for all of
 *        it.
 * Exit: nothing; the points of the ground are set. */
/* @implements 0x00503CE7 ff7 MoveAlexanderGround */
void MoveAlexanderGround(int *ground, AlexanderShapePoint *nextShape, AlexanderPointOffset *offsets, int share)
{
    int i;
    int pointCount;
    AlexanderGroundPoint *thePoint;

    pointCount = *ground / 8;
    thePoint = (AlexanderGroundPoint *)((int)ground + 4);
    share = 0x1000 - share;
    for (i = 0; i < pointCount; i++) {
        thePoint->x = nextShape->x + (offsets->x * share >> 12);
        thePoint->y = nextShape->y + (offsets->y * share >> 12);
        thePoint->z = nextShape->z + (offsets->z * share >> 12);
        thePoint++;
        nextShape++;
        offsets++;
    }
}

/* WHAT IT DOES: Draws the broken ground of Alexander's summon.
 * HOW: Behind the points stand four lists of faces: textured triangles, textured quads, and
 *      triangles and quads with a colour for each corner. The textured faces get darker the
 *      deeper their highest corner lies. Flag 0x20 draws both sides, 0x80 takes the brightness
 *      from the face, 8 makes faces see-through; texture places are halved in the low screen
 *      modes. Two mistakes: without flag 0x80 a textured triangle takes its brightness from a
 *      value that was never set, and the fourth colour of a faded quad is read 40 bytes in,
 *      which is in the next face.
 * Entry: what to draw and how. The place in the depth table, the shift of the depth and the
 *        packet pointer are not used.
 * Exit: the place for the next packet. */
/* @implements 0x00503DA7 ff7 DrawAlexanderGround */
PsxShadedQuad *DrawAlexanderGround(AlexanderGroundRequest *request, int orderingTable, int depthShift, int packets)
{
    int theDepth;
    PsxTexturedQuad *texturedQuad;
    int notUsed;
    PsxTexturedQuad *texturedTriangle;
    int i;
    s16 topYLocal;
    AlexanderGroundFace *entry;
    PsxShadedQuad *myColourQuad;
    int curFlags;
    int facing;
    PsxShadedQuad *shadedTriangle;
    int brightness[2];
    int count;
    TracedPoint *corner2;
    int thisPointList;
    s16 thePageBits;
    TracedPoint *secondCorner;
    int unusedNow;
    ScratchCorners *corner0;

    thisPointList = (int)request->model + 4;
    entry = (AlexanderGroundFace *)(thisPointList + *request->model);
    texturedTriangle = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = entry->corner0;
    *(int *)&entry += 2;
    thePageBits = entry->corner0 & 0x19f | request->texturePage;
    *(int *)&entry += 2;
    corner0 = (ScratchCorners *)(thisPointList + entry->corner0);
    secondCorner = (TracedPoint *)(thisPointList + entry->corner1);
    corner2 = (TracedPoint *)(thisPointList + entry->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        if (corner0->corner0Y < secondCorner->y && corner0->corner0Y < corner2->y) {
            topYLocal = corner0->corner0Y;
        } else if (secondCorner->y < corner2->y) {
            topYLocal = secondCorner->y;
        } else {
            topYLocal = corner2->y;
        }
        corner0 = (ScratchCorners *)(thisPointList + *(s16 *)((char *)entry + 16));
        secondCorner = (TracedPoint *)(thisPointList + *(s16 *)((char *)entry + 18));
        corner2 = (TracedPoint *)(thisPointList + entry->nextCornerA);
        GteStoreFlag(&curFlags);
        if (!(curFlags & 0x60000)) {
            if (request->drawFlags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                *(int *)((char *)texturedTriangle + 12) = entry->colour0;
                *(s16 *)((char *)texturedTriangle + 20) = entry->colour1;
                *(s16 *)((char *)texturedTriangle + 28) = *(s16 *)((char *)entry + 14);
                texturedTriangle->texturePage = thePageBits;
                if (battleResolutionMode != 2) {
                    texturedTriangle->u0 >>= 1;
                    texturedTriangle->v0 >>= 1;
                    texturedTriangle->u1 >>= 1;
                    texturedTriangle->v1 >>= 1;
                    texturedTriangle->u2 >>= 1;
                    texturedTriangle->v2 >>= 1;
                }
                if (request->drawFlags & 0x80) {
                    brightness[0] = entry->corner3 & 0xff;
                    brightness[0] = brightness[0] << 16 | 0x24000000 | brightness[0] * 256 | brightness[0];
                    if (topYLocal) {
                        PsxDpqColour((ColourBytes *)brightness, topYLocal >> 2, (ColourBytes *)((int)texturedTriangle + 4));
                        *(u8 *)((char *)texturedTriangle + 7) = 36;
                    } else {
                        texturedTriangle->colour = brightness[0];
                    }
                } else {
                    texturedTriangle->colour = brightness[0] << 16 | 0x24000000 | brightness[0] * 256 | brightness[0];
                }
                if (request->drawFlags & 8) {
                    *(u8 *)((char *)texturedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&entry += 16;
    }
    count = entry->corner0;
    *(int *)&entry += 4;
    texturedQuad = texturedTriangle;
    corner0 = (ScratchCorners *)(thisPointList + entry->corner0);
    secondCorner = (TracedPoint *)(thisPointList + entry->corner1);
    corner2 = (TracedPoint *)(thisPointList + entry->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        if (corner0->corner0Y < secondCorner->y && corner0->corner0Y < corner2->y) {
            topYLocal = corner0->corner0Y;
        } else if (secondCorner->y < corner2->y) {
            topYLocal = secondCorner->y;
        } else {
            topYLocal = corner2->y;
        }
        corner0 = (ScratchCorners *)(thisPointList + entry->nextCornerA);
        secondCorner = (TracedPoint *)(thisPointList + entry->nextCornerB);
        corner2 = (TracedPoint *)(thisPointList + entry->nextCornerC);
        GteStoreFlag(&curFlags);
        if (!(curFlags & 0x60000)) {
            if (request->drawFlags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(thisPointList + entry->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                *(int *)((char *)texturedQuad + 12) = entry->colour0;
                *(s16 *)((char *)texturedQuad + 20) = entry->colour1;
                *(s16 *)((char *)texturedQuad + 28) = *(s16 *)((char *)entry + 14);
                *(s16 *)((char *)texturedQuad + 36) = entry->colour2;
                texturedQuad->texturePage = thePageBits;
                if (battleResolutionMode != 2) {
                    texturedQuad->u0 >>= 1;
                    texturedQuad->v0 >>= 1;
                    texturedQuad->u1 >>= 1;
                    texturedQuad->v1 >>= 1;
                    texturedQuad->u2 >>= 1;
                    texturedQuad->v2 >>= 1;
                    texturedQuad->u3 >>= 1;
                    texturedQuad->v3 >>= 1;
                }
                if (request->drawFlags & 0x80) {
                    brightness[0] = *(s16 *)((char *)entry + 18) & 0xff;
                    brightness[0] = brightness[0] << 16 | 0x2c000000 | brightness[0] * 256 | brightness[0];
                    if (topYLocal) {
                        PsxDpqColour((ColourBytes *)brightness, topYLocal >> 2, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = brightness[0];
                    }
                } else {
                    brightness[0] = request->fade & 0xff;
                    texturedQuad->colour = brightness[0] << 16 | 0x2c000000 | brightness[0] * 256 | brightness[0];
                }
                if (request->drawFlags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&entry += 20;
    }
    count = entry->corner0;
    *(int *)&entry += 4;
    shadedTriangle = (PsxShadedQuad *)texturedQuad;
    corner0 = (ScratchCorners *)(thisPointList + entry->corner0);
    secondCorner = (TracedPoint *)(thisPointList + entry->corner1);
    corner2 = (TracedPoint *)(thisPointList + entry->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(thisPointList + entry->nextCornerA);
        secondCorner = (TracedPoint *)(thisPointList + entry->nextCornerB);
        corner2 = (TracedPoint *)(thisPointList + entry->nextCornerC);
        GteStoreFlag(&curFlags);
        if (!(curFlags & 0x60000)) {
            if (request->drawFlags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)entry + 8), (ColourBytes *)((int)entry + 12), (ColourBytes *)((int)entry + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = entry->colour0;
                    shadedTriangle->colour1 = entry->colour1;
                    shadedTriangle->colour2 = entry->colour2;
                }
                if (request->drawFlags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&entry += 20;
    }
    count = entry->corner0;
    *(int *)&entry += 4;
    myColourQuad = shadedTriangle;
    corner0 = (ScratchCorners *)(thisPointList + entry->corner0);
    secondCorner = (TracedPoint *)(thisPointList + entry->corner1);
    corner2 = (TracedPoint *)(thisPointList + entry->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(thisPointList + entry->nextCornerC);
        secondCorner = (TracedPoint *)(thisPointList + entry->nextCornerD);
        corner2 = (TracedPoint *)(thisPointList + entry->nextCornerE);
        GteStoreFlag(&curFlags);
        if (!(curFlags & 0x60000)) {
            if (request->drawFlags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(thisPointList + entry->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                myColourQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)entry + 8), (ColourBytes *)((int)entry + 12), (ColourBytes *)((int)entry + 16), request->fade, (ColourBytes *)((int)myColourQuad + 4), (ColourBytes *)((int)myColourQuad + 12), (ColourBytes *)((int)myColourQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)entry + 40), request->fade, (ColourBytes *)((int)myColourQuad + 28));
                } else {
                    myColourQuad->colour0 = entry->colour0;
                    myColourQuad->colour1 = entry->colour1;
                    myColourQuad->colour2 = entry->colour2;
                    myColourQuad->colour3 = *(int *)((char *)entry + 20);
                }
                if (request->drawFlags & 8) {
                    *(u8 *)((char *)myColourQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)myColourQuad);
            }
        }
        *(int *)&entry += 24;
    }
    return myColourQuad;
}

/* A random number from low up to low + range, or the fixed value. */
inline int RandomRange(int fixed, int value, int range, int low)
{
    return fixed ? value : rand() % range + low;
}

/* WHAT IT DOES: Lets smoke rise around the place where the ground breaks.
 * HOW: Starts 1 puff a frame at first, then 2, 4 and 6. Each gets a random place near one of
 *      three edges, 2000 to 6000 away, and a random turn round the middle, rise and size. The
 *      random numbers come from an inline helper, which can also give a fixed value. The task
 *      ends after 140 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; particles are started. */
/* @implements 0x0050473A ff7 StartAlexanderSmoke */
void StartAlexanderSmoke(void)
{
    AlexanderParticle *puffRef;
    int count_used;
    int i_kept;
    int unusedNow;
    EffectTask *task_here;
    int curFrame;
    int spareVar;

    task_here = &effectTasks[currentEffectTask];
    if (!(alexanderSmokeWorkReady & 1)) {
        alexanderSmokeWorkReady |= 1;
        alexanderSmokeWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    curFrame = task_here->frame;
    if (curFrame < 10) {
        count_used = 1;
    } else {
        curFrame -= 10;
        if (curFrame < 30) {
            count_used = 2;
        } else {
            curFrame -= 30;
            if (curFrame < 30) {
                count_used = 4;
            } else {
                count_used = 6;
            }
        }
    }
    for (i_kept = 0; i_kept < count_used; i_kept++) {
        puffRef = StartAlexanderParticle((int)RunAlexanderSmoke);
        puffRef->y = 0;
        switch (rand() % 3) {
        case 0:
            puffRef->x = RandomRange(0, 0x1770, 0xfa0, 0x7d0);
            puffRef->z = RandomRange(0, 0x1770, 0x2ee0, -0x1770);
            break;
        case 1:
            puffRef->x = -RandomRange(0, 0x1770, 0xfa0, 0x7d0);
            puffRef->z = RandomRange(0, 0x1770, 0x2ee0, -0x1770);
            break;
        case 2:
            puffRef->x = RandomRange(0, 0x1770, 0x2ee0, -0x1770);
            puffRef->z = RandomRange(0, 0x1770, 0xfa0, 0x7d0);
        }
        puffRef->stepY = -RandomRange(0, 100, 80, 20);
        puffRef->turnStep = -RandomRange(0, 64, 64, 0);
        puffRef->size = RandomRange(0, 0x5000, 0x3800, 0x1800);
    }
    task_here->frame++;
    if (task_here->frame >= 140) {
        task_here->state = 0xffff;
    }
}

/* WHAT IT DOES: Takes a free place in the list of Alexander's particles.
 * HOW: The first place without a routine gets the given one; state and frame are set to 0. The
 *      callers do not check for a full list.
 * Entry: the routine that runs the particle.
 * Exit: the record of the particle, or 0 when all 200 are in use. */
/* @implements 0x00504A28 ff7 StartAlexanderParticle */
AlexanderParticle *StartAlexanderParticle(int routine)
{
    int i;

    for (i = 0; i < 200; i++) {
        if (!alexanderParticleRoutines[i]) {
            alexanderParticleRoutines[i] = routine;
            alexanderParticles[i].state = 0;
            alexanderParticles[i].frame = 0;
            return &alexanderParticles[i];
        }
    }
    return 0;
}

/* WHAT IT DOES: Lets one puff of smoke rise and circle round the middle of the scene.
 * HOW: Draws it, then moves it up and turns its place by its own angle. The new x is used
 *      already when z is worked out, so the circle is not true. Ends after the last frame of
 *      the picture.
 * Entry: the record of the particle.
 * Exit: nothing. */
/* @implements 0x00504A94 ff7 RunAlexanderSmoke */
void RunAlexanderSmoke(AlexanderSmokePuff *puff)
{
    int turnSine;
    int cosine;

    DrawAlexanderSmoke((EffectScratchVector *)((int)puff + 4), puff->frame, puff->size);
    if (!battlePaused) {
        puff->frame++;
        if (puff->frame > alexanderSmokeFrameCount) {
            puff->state = 0xffff;
        } else {
            puff->y += puff->stepY;
            turnSine = PsxSin(puff->turnStep);
            cosine = PsxCos(puff->turnStep);
            puff->x = cosine * puff->x + turnSine * puff->z >> 12;
            puff->z = -turnSine * puff->x + cosine * puff->z >> 12;
        }
    }
}

/* WHAT IT DOES: Draws one frame of the smoke at a place of Alexander's scene.
 * HOW: Fetches the smoke picture and its number of frames, sets a matrix that faces the camera
 *      and draws.
 * Entry: the place, the frame and the size, 0x1000 for 1.
 * Exit: nothing; the number of frames is remembered for the callers. */
/* @implements 0x00504B84 ff7 DrawAlexanderSmoke */
void DrawAlexanderSmoke(EffectScratchVector *place, int frame, int size)
{
    alexanderSmokeCuts = GetSecondOfSet(2, alexanderDrawings);
    alexanderSmokePicture = GetSpriteOfSet(2, alexanderDrawings);
    alexanderSmokeFrameCount = alexanderSmokeCuts->kind->frameCount;
    SetAlexanderSpriteMatrix(place, size, 0);
    alexanderSmokeFrame = frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&alexanderSmokeCuts, battleOrderingTable + 112, 12, battlePacketPointer);
}

/* WHAT IT DOES: Sets the matrix for a scaled picture of Alexander's summon that faces the
 *      camera at a point.
 * HOW: The turn has only the scale on its diagonal. The point goes through the matrix of the
 *      scene and can be moved along the line of sight. The matrix is then made the present one.
 * Entry: the point, the scale with 0x1000 for 1, and how far to move the point from the camera,
 *        below 0 for nearer.
 * Exit: the matrix, which the next call uses again. */
/* @implements 0x00504C07 ff7 SetAlexanderSpriteMatrix */
int SetAlexanderSpriteMatrix(EffectScratchVector *place, s16 scale, int pushBack)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int flags;

    alexanderSpriteM22 = scale;
    alexanderSpriteM11 = alexanderSpriteM22;
    alexanderSpriteM00 = alexanderSpriteM11;
    PsxSetRotMatrix((PsxTurnMatrix *)alexanderViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)alexanderViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&alexanderSpriteX, &flags);
    if (pushBack) {
        PsxVectorNormal((EffectScratchWork *)&alexanderSpriteX, (EffectScratchWork *)&directionX);
        alexanderSpriteX += directionX * pushBack >> 12;
        alexanderSpriteY += directionY * pushBack >> 12;
        alexanderSpriteZ += oneSightZ * pushBack >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&alexanderSpriteM00);
    PsxSetTransMatrix((PsxMatrixNode *)&alexanderSpriteM00);
    return (int)&alexanderSpriteM00;
}

/* WHAT IT DOES: Lets pieces of ground fall off the rising Alexander.
 * HOW: Starts three a frame for 50 frames. Each gets one of three models, a random place on an
 *      oval round the body, a height, a speed away from it and a size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x00504CE2 ff7 StartAlexanderFallingPieces */
void StartAlexanderFallingPieces(void)
{
    int thisPieceSize;
    int pieceSpeed;
    int ownHeightRandom;
    int angleRandom;
    MovingEffectTask *thePiece;
    int index;
    int outSpeed;
    EffectTask *task;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (!(alexanderFallingWorkReady & 1)) {
        alexanderFallingWorkReady |= 1;
        alexanderFallingWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    for (index = 0; index < 3; index++) {
        thePiece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderFallingPiece)];
        thePiece->state = rand() % 3;
        if (0) {
            angleRandom = 0xb00;
        } else {
            angleRandom = rand() % 0xe00 - 768;
        }
        angle = angleRandom;
        thePiece->x = PsxCos(angle) * 0xbb8 >> 12;
        if (0) {
            ownHeightRandom = -0xbb8;
        } else {
            ownHeightRandom = rand() % 0xfa0 - 0x1b58;
        }
        thePiece->y = ownHeightRandom + summonActorY;
        thePiece->z = (PsxSin(angle) * 0x5dc >> 12) - 500;
        if (0) {
            pieceSpeed = 150;
        } else {
            pieceSpeed = rand() % 70 + 80;
        }
        outSpeed = pieceSpeed;
        thePiece->stepX = outSpeed * PsxCos(angle) >> 12;
        thePiece->stepY = 0;
        thePiece->stepZ = outSpeed * PsxSin(angle) >> 12;
        if (0) {
            thisPieceSize = 336;
        } else {
            thisPieceSize = rand() % 256 + 80;
        }
        thePiece->valueD = thisPieceSize;
    }
    task->frame++;
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Lets one piece of ground fall and tumble.
 * HOW: The state of the task is the number of the model. Solid for ten frames, then five frames
 *      of fading to black with the added pictures. Gravity is 50 a frame, all speeds lose a
 *      sixteenth. Ends early when it goes below the ground.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00504EED ff7 RunAlexanderFallingPiece */
void RunAlexanderFallingPiece(void)
{
    TumblingEffectTask *task;
    int phaseFrame;

    task = (TumblingEffectTask *)&effectTasks[currentEffectTask];
    if (!(alexanderFallingPieceWorkReady & 1)) {
        alexanderFallingPieceWorkReady |= 1;
        alexanderFallingPieceWork = (EffectScratchVector *)GetScratchpad(0);
    }
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        alexanderFallingPieceFlags = 128;
        alexanderFallingPieceFade = 0;
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(alexanderTrianglePicture));
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(alexanderQuadPicture));
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 5) {
            alexanderFallingPieceFlags = 136;
            alexanderFallingPieceFade = (phaseFrame << 12) / 5;
            SetPrimitiveSprite(9, 1, (int)GetEffectTexture(alexanderTrianglePictureAdded));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(alexanderQuadPictureAdded));
        } else {
            task->state = 0xffff;
            return;
        }
    }
    alexanderFallingPieceWork->x = task->turnX * 16;
    alexanderFallingPieceWork->y = task->turnY * 16;
    alexanderFallingPieceWork->z = task->turnZ * 16;
    PsxRotMatrix(alexanderFallingPieceWork, (PsxTurnMatrix *)((int)alexanderFallingPieceWork + 24));
    alexanderFallingPieceWork->farMatrixX = task->x;
    alexanderFallingPieceWork->farMatrixY = task->y;
    alexanderFallingPieceWork->farMatrixZ = task->z;
    alexanderFallingPieceWork->scaleZ = task->size;
    alexanderFallingPieceWork->scaleY = alexanderFallingPieceWork->scaleZ;
    alexanderFallingPieceWork->scaleX = alexanderFallingPieceWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)alexanderFallingPieceWork + 24), (ScaleWork *)((int)alexanderFallingPieceWork + 8));
    PsxCompMatrix((PsxMatrix *)alexanderViewMatrix, (char *)((int)alexanderFallingPieceWork + 24), (PsxMatrixNode *)((int)alexanderFallingPieceWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)alexanderFallingPieceWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)alexanderFallingPieceWork + 24));
    alexanderFallingPieceModel = alexanderFallingPieceModels[task->state];
    PsxSetFarColour(0, 0, 0);
    UpdateGteMatrices();
    battlePacketPointer = (PsxTexturedPacket *)DrawAlexanderPiece((AlexanderPieceRequest *)&alexanderFallingPieceModel, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->x += task->stepX;
        task->y += task->stepY;
        if (task->y > 0) {
            task->state = 0xffff;
        } else {
            task->z += task->stepZ;
            task->stepX = task->stepX * 0xf00 >> 12;
            task->stepY = (task->stepY * 0xf00 >> 12) + 50;
            task->stepZ = task->stepZ * 0xf00 >> 12;
            task->turnX += 8;
            task->turnY += 16;
            task->turnZ += 32;
        }
    }
}

/* WHAT IT DOES: Draws a small model with the pictures of the ground, or a beam, in Alexander's
 *      summon.
 * HOW: Behind the points stand four lists of faces: textured triangles, textured quads, and
 *      triangles and quads with a colour for each corner. All fade to the far colour by the
 *      fade of the request. Flag 0x20 draws both sides, 0x80 takes the brightness from the
 *      face, 8 makes faces see-through; texture places are halved in the low screen modes.
 *      Without flag 0x80 a textured triangle takes its brightness from a value that was never
 *      set.
 * Entry: what to draw and how. The place in the depth table, the shift of the depth and the
 *        packet pointer are not used.
 * Exit: the place for the next packet. */
/* @implements 0x00505251 ff7 DrawAlexanderPiece */
PsxShadedQuad *DrawAlexanderPiece(AlexanderPieceRequest *request, int orderingTable, int depthShift, int packets)
{
    int theDepth;
    PsxTexturedQuad *texturedQuad;
    int notUsed;
    PsxTexturedQuad *texturedTriangle;
    int i;
    AlexanderPieceFace *entry;
    PsxShadedQuad *myColourQuad;
    int curFlags;
    int facing;
    PsxShadedQuad *shadedTriangle;
    int brightness[2];
    int count;
    TracedPoint *corner2;
    int thisPointList;
    s16 thePageBits;
    TracedPoint *secondCorner;
    int unusedNow;
    ScratchCorners *corner0;

    thisPointList = (int)request->model + 4;
    entry = (AlexanderPieceFace *)(thisPointList + *request->model);
    texturedTriangle = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = entry->corner0;
    *(int *)&entry += 2;
    thePageBits = entry->corner0 & 0x19f | request->texturePage;
    *(int *)&entry += 2;
    corner0 = (ScratchCorners *)(thisPointList + entry->corner0);
    secondCorner = (TracedPoint *)(thisPointList + entry->corner1);
    corner2 = (TracedPoint *)(thisPointList + entry->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(thisPointList + *(s16 *)((char *)entry + 16));
        secondCorner = (TracedPoint *)(thisPointList + *(s16 *)((char *)entry + 18));
        corner2 = (TracedPoint *)(thisPointList + entry->nextCornerA);
        GteStoreFlag(&curFlags);
        if (!(curFlags & 0x60000)) {
            if (request->drawFlags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                *(int *)((char *)texturedTriangle + 12) = entry->colour0;
                *(s16 *)((char *)texturedTriangle + 20) = entry->colour1;
                *(s16 *)((char *)texturedTriangle + 28) = *(s16 *)((char *)entry + 14);
                texturedTriangle->texturePage = thePageBits;
                if (battleResolutionMode != 2) {
                    texturedTriangle->u0 >>= 1;
                    texturedTriangle->v0 >>= 1;
                    texturedTriangle->u1 >>= 1;
                    texturedTriangle->v1 >>= 1;
                    texturedTriangle->u2 >>= 1;
                    texturedTriangle->v2 >>= 1;
                }
                if (request->drawFlags & 0x80) {
                    brightness[0] = entry->corner3 & 0xff;
                    brightness[0] = brightness[0] << 16 | 0x24000000 | brightness[0] * 256 | brightness[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)brightness, request->fade, (ColourBytes *)((int)texturedTriangle + 4));
                        *(u8 *)((char *)texturedTriangle + 7) = 36;
                    } else {
                        texturedTriangle->colour = brightness[0];
                    }
                } else {
                    texturedTriangle->colour = brightness[0] << 16 | 0x24000000 | brightness[0] * 256 | brightness[0];
                }
                if (request->drawFlags & 8) {
                    *(u8 *)((char *)texturedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&entry += 16;
    }
    count = entry->corner0;
    *(int *)&entry += 4;
    texturedQuad = texturedTriangle;
    corner0 = (ScratchCorners *)(thisPointList + entry->corner0);
    secondCorner = (TracedPoint *)(thisPointList + entry->corner1);
    corner2 = (TracedPoint *)(thisPointList + entry->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(thisPointList + entry->nextCornerA);
        secondCorner = (TracedPoint *)(thisPointList + entry->nextCornerB);
        corner2 = (TracedPoint *)(thisPointList + entry->nextCornerC);
        GteStoreFlag(&curFlags);
        if (!(curFlags & 0x60000)) {
            if (request->drawFlags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(thisPointList + entry->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                *(int *)((char *)texturedQuad + 12) = entry->colour0;
                *(s16 *)((char *)texturedQuad + 20) = entry->colour1;
                *(s16 *)((char *)texturedQuad + 28) = *(s16 *)((char *)entry + 14);
                *(s16 *)((char *)texturedQuad + 36) = entry->colour2;
                texturedQuad->texturePage = thePageBits;
                if (battleResolutionMode != 2) {
                    texturedQuad->u0 >>= 1;
                    texturedQuad->v0 >>= 1;
                    texturedQuad->u1 >>= 1;
                    texturedQuad->v1 >>= 1;
                    texturedQuad->u2 >>= 1;
                    texturedQuad->v2 >>= 1;
                    texturedQuad->u3 >>= 1;
                    texturedQuad->v3 >>= 1;
                }
                if (request->drawFlags & 0x80) {
                    brightness[0] = *(s16 *)((char *)entry + 18) & 0xff;
                    brightness[0] = brightness[0] << 16 | 0x2c000000 | brightness[0] * 256 | brightness[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)brightness, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = brightness[0];
                    }
                } else {
                    brightness[0] = request->fade & 0xff;
                    texturedQuad->colour = brightness[0] << 16 | 0x2c000000 | brightness[0] * 256 | brightness[0];
                }
                if (request->drawFlags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&entry += 20;
    }
    count = entry->corner0;
    *(int *)&entry += 4;
    shadedTriangle = (PsxShadedQuad *)texturedQuad;
    corner0 = (ScratchCorners *)(thisPointList + entry->corner0);
    secondCorner = (TracedPoint *)(thisPointList + entry->corner1);
    corner2 = (TracedPoint *)(thisPointList + entry->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(thisPointList + entry->nextCornerA);
        secondCorner = (TracedPoint *)(thisPointList + entry->nextCornerB);
        corner2 = (TracedPoint *)(thisPointList + entry->nextCornerC);
        GteStoreFlag(&curFlags);
        if (!(curFlags & 0x60000)) {
            if (request->drawFlags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)entry + 8), (ColourBytes *)((int)entry + 12), (ColourBytes *)((int)entry + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = entry->colour0;
                    shadedTriangle->colour1 = entry->colour1;
                    shadedTriangle->colour2 = entry->colour2;
                }
                if (request->drawFlags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&entry += 20;
    }
    count = entry->corner0;
    *(int *)&entry += 4;
    myColourQuad = shadedTriangle;
    corner0 = (ScratchCorners *)(thisPointList + entry->corner0);
    secondCorner = (TracedPoint *)(thisPointList + entry->corner1);
    corner2 = (TracedPoint *)(thisPointList + entry->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(thisPointList + entry->nextCornerC);
        secondCorner = (TracedPoint *)(thisPointList + entry->nextCornerD);
        corner2 = (TracedPoint *)(thisPointList + entry->nextCornerE);
        GteStoreFlag(&curFlags);
        if (!(curFlags & 0x60000)) {
            if (request->drawFlags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(thisPointList + entry->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                myColourQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)entry + 8), (ColourBytes *)((int)entry + 12), (ColourBytes *)((int)entry + 16), request->fade, (ColourBytes *)((int)myColourQuad + 4), (ColourBytes *)((int)myColourQuad + 12), (ColourBytes *)((int)myColourQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)entry + 20), request->fade, (ColourBytes *)((int)myColourQuad + 28));
                } else {
                    myColourQuad->colour0 = entry->colour0;
                    myColourQuad->colour1 = entry->colour1;
                    myColourQuad->colour2 = entry->colour2;
                    myColourQuad->colour3 = *(int *)((char *)entry + 20);
                }
                if (request->drawFlags & 8) {
                    *(u8 *)((char *)myColourQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)myColourQuad);
            }
        }
        *(int *)&entry += 24;
    }
    return myColourQuad;
}

/* WHAT IT DOES: Lets smoke stream down from Alexander.
 * HOW: Starts four puffs a frame for 45 frames at random places on the front of the body,
 *      between 1000 and 6000 high.
 * Entry: none; reads the running effect task.
 * Exit: nothing; particles are started. */
/* @implements 0x00505B33 ff7 StartAlexanderBodySmoke */
void StartAlexanderBodySmoke(void)
{
    int thisSizeRandom;
    int puffHeight;
    AlexanderParticle *particle;
    int i;
    EffectTask *smokeTask;
    int angle;

    smokeTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (i = 0; i < 4; i++) {
        particle = StartAlexanderParticle((int)RunAlexanderBodySmoke);
        angle = rand() & 0x7ff;
        particle->x = PsxCos(angle) * 0xbb8 >> 12;
        if (0) {
            puffHeight = -1000;
        } else {
            puffHeight = rand() % 0x1388 - 0x1770;
        }
        particle->y = puffHeight;
        particle->z = (PsxSin(angle) * 0x5dc >> 12) - 500;
        if (0) {
            thisSizeRandom = 0x4000;
        } else {
            thisSizeRandom = rand() % 0x3000 + 0x1000;
        }
        particle->size = *(u16 *)&thisSizeRandom;
    }
    smokeTask->frame++;
    if (smokeTask->frame >= 45) {
        smokeTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Lets one puff of smoke sink from Alexander's body.
 * HOW: Draws it and moves it down by 130 a frame until its last frame.
 * Entry: the record of the particle.
 * Exit: nothing. */
/* @implements 0x00505C61 ff7 RunAlexanderBodySmoke */
void RunAlexanderBodySmoke(AlexanderBodyPuff *puff)
{
    DrawAlexanderSmoke((EffectScratchVector *)((int)puff + 4), puff->frame, puff->size);
    if (!battlePaused) {
        puff->frame++;
        if (puff->frame >= alexanderSmokeFrameCount) {
            puff->state = 0xffff;
        } else {
            puff->y += 130;
        }
    }
}

/* WHAT IT DOES: Shakes the camera when Alexander comes to a stand.
 * HOW: Moves eye and target up and down together, by 40 at first and dying away in ten frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the eye and the target of the camera are moved. */
/* @implements 0x00505CCF ff7 ShakeAlexanderCameraStep */
void ShakeAlexanderCameraStep(void)
{
    s16 shake;
    EffectTask *shakeTask;

    shakeTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        *(int *)&shake = (shakeTask->frame << 12) / 10;
        *(int *)&shake = (0x1000 - *(int *)&shake) * 40 >> 12;
        if (shakeTask->frame & 1) {
            cameraEyeY += shake;
            cameraTargetY += shake;
        } else {
            cameraEyeY -= shake;
            cameraTargetY -= shake;
        }
        shakeTask->frame++;
        if (shakeTask->frame >= 10) {
            shakeTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves one puff of smoke that is blown away beside Alexander.
 * HOW: Draws it and moves it by its speed; along the ground it loses a sixteenth of the speed
 *      each frame. Ends with the last frame of the picture.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00505D9E ff7 RunAlexanderBlownSmoke */
void RunAlexanderBlownSmoke(void)
{
    MovingEffectTask *puff;

    puff = (MovingEffectTask *)&effectTasks[currentEffectTask];
    DrawAlexanderSmoke((EffectScratchVector *)((int)puff + 4), puff->frame, puff->valueD);
    if (!battlePaused) {
        puff->frame++;
        if (puff->frame >= alexanderSmokeFrameCount) {
            puff->state = 0xffff;
        } else {
            puff->x += puff->stepX;
            puff->y += puff->stepY;
            puff->z += puff->stepZ;
            puff->stepX = puff->stepX * 0xf00 >> 12;
            puff->stepZ = puff->stepZ * 0xf00 >> 12;
        }
    }
}

/* WHAT IT DOES: Sprays puffs from a point before Alexander's head just before the rays.
 * HOW: Works for five frames with three streams. Each stream keeps its angle and speed for two
 *      to four frames, then takes new random ones. A puff starts 300 beside the point and moves
 *      on that way.
 * Entry: none; reads the running effect task.
 * Exit: nothing; particles are started. */
/* @implements 0x00505E7E ff7 StartAlexanderSparks */
void StartAlexanderSparks(void)
{
    int sparkSizeNow;
    int streamSpeedHere;
    int framesRandom;
    int angleRandom;
    AlexanderParticle *spark;
    int streamNow;
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    if (!(alexanderSparkWorkReady & 1)) {
        alexanderSparkWorkReady |= 1;
        alexanderSparkWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    if (!task->frame) {
        for (streamNow = 0; streamNow < 3; streamNow++) {
            alexanderStreamFrames[streamNow] = 0;
        }
    }
    for (streamNow = 0; streamNow < 3; streamNow++) {
        if (!alexanderStreamFrames[streamNow]--) {
            if (0) {
                angleRandom = 0x700;
            } else {
                angleRandom = rand() % 0x600 + 256;
            }
            alexanderStreamAngles[streamNow] = *(u16 *)&angleRandom;
            if (0) {
                framesRandom = 5;
            } else {
                framesRandom = rand() % 3 + 2;
            }
            alexanderStreamFrames[streamNow] = framesRandom;
            if (0) {
                streamSpeedHere = 400;
            } else {
                streamSpeedHere = rand() % 300 + 100;
            }
            alexanderStreamSpeeds[streamNow] = streamSpeedHere;
        }
        alexanderSparkWork->x = 0;
        alexanderSparkWork->y = alexanderStreamAngles[streamNow];
        alexanderSparkWork->z = 0xfee0;
        PsxRotMatrixYXZ((EffectScratchVector *)alexanderSparkWork, (PsxMatrix *)((int)alexanderSparkWork + 8));
        spark = StartAlexanderParticle((int)RunAlexanderSpark);
        alexanderSparkWork->x = 0xfed4;
        alexanderSparkWork->y = 0;
        alexanderSparkWork->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)alexanderSparkWork + 8), (EffectScratchVector *)alexanderSparkWork, alexanderSparkWork);
        spark->x = alexanderSparkWork->x + alexanderSparkPointX;
        spark->y = alexanderSparkWork->y + alexanderSparkPointY;
        spark->z = alexanderSparkWork->z + alexanderSparkPointZ;
        alexanderSparkWork->x = -alexanderStreamSpeeds[streamNow];
        alexanderSparkWork->y = 0;
        alexanderSparkWork->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)alexanderSparkWork + 8), (EffectScratchVector *)alexanderSparkWork, (PointWork *)((int)spark + 12));
        if (0) {
            sparkSizeNow = 0x1800;
        } else {
            sparkSizeNow = rand() % 0x800 + 0x1000;
        }
        spark->size = sparkSizeNow;
    }
    task->frame++;
    if (task->frame >= 5) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves one puff that is sprayed before Alexander's head.
 * HOW: Runs through the whole smoke picture in ten frames, with bit 0x8000 of the frame number
 *      set. It loses an eighth of its speed each frame.
 * Entry: the record of the particle.
 * Exit: nothing. */
/* @implements 0x00506175 ff7 RunAlexanderSpark */
void RunAlexanderSpark(AlexanderSparkPuff *spark)
{
    alexanderSparkCuts = GetSecondOfSet(2, alexanderDrawings);
    alexanderSparkPicture = GetSpriteOfSet(2, alexanderDrawings);
    SetAlexanderSpriteMatrix((EffectScratchVector *)((int)spark + 4), spark->size, 0);
    alexanderSparkFrame = spark->frame * alexanderSmokeFrameCount / 10 | 0x8000;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&alexanderSparkCuts, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        spark->frame++;
        if (spark->frame >= 10) {
            spark->state = 0xffff;
        } else {
            spark->x += spark->stepX;
            spark->y += spark->stepY;
            spark->z += spark->stepZ;
            spark->stepX = spark->stepX * 0xe00 >> 12;
            spark->stepY = spark->stepY * 0xe00 >> 12;
            spark->stepZ = spark->stepZ * 0xe00 >> 12;
        }
    }
}

/* WHAT IT DOES: Leads one of the two rays of Alexander over the ground.
 * HOW: For 15 frames the end of the ray runs along a flat oval, with a sine added across it,
 *      turned by the tilt of the ray. In the record x is the angle on the oval, y the angle of
 *      the sine, z the tilt and valueD the size of the sine. Each frame is done in two steps.
 *      Each step starts a piece of the ray and a piece of the burning line on the ground
 *      between the last place and the new one. The pieces made after frame 10 start out faded.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x005062C0 ff7 RunAlexanderRay */
void RunAlexanderRay(void)
{
    EffectTask *onePiece;
    int step;
    MovingEffectTask *ray;
    int unused;
    int fadeStep;

    ray = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(alexanderSweepWorkReady & 1)) {
        alexanderSweepWorkReady |= 1;
        alexanderSweepWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        alexanderSweepWork->x = 0;
        alexanderSweepWork->y = ray->z;
        alexanderSweepWork->z = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)alexanderSweepWork, (PsxMatrix *)((int)alexanderSweepWork + 16));
        for (step = 0; step < 2; step++) {
            alexanderSweepWork->secondX = PsxCos(ray->x) * 0xbb8 >> 12;
            alexanderSweepWork->secondY = 0;
            alexanderSweepWork->secondZ = (PsxSin(ray->x) * 1000 >> 12) + (ray->valueD * PsxSin(ray->y) >> 12);
            PsxApplyMatrixSV((PsxMatrix *)((int)alexanderSweepWork + 16), (EffectScratchVector *)((int)alexanderSweepWork + 8), (PointWork *)((int)alexanderSweepWork + 8));
            alexanderSweepWork->secondZ += 0x1388;
            ray->x += ray->stepX;
            ray->y += ray->stepY;
            alexanderSweepWork->x = PsxCos(ray->x) * 0xbb8 >> 12;
            alexanderSweepWork->y = 0;
            alexanderSweepWork->z = (PsxSin(ray->x) * 1000 >> 12) + (ray->valueD * PsxSin(ray->y) >> 12);
            PsxApplyMatrixSV((PsxMatrix *)((int)alexanderSweepWork + 16), (EffectScratchVector *)alexanderSweepWork, alexanderSweepWork);
            alexanderSweepWork->z += 0x1388;
            onePiece = &effectTasks[StartEffectTask((int)DrawAlexanderRayPiece)];
            onePiece->state = ray->state;
            onePiece->frame = 1 - step;
            if (ray->frame < 10) {
                onePiece->target = 0;
                onePiece->otherActor = 0;
            } else {
                fadeStep = step + ray->frame * 2 + (-20);
                onePiece->otherActor = (fadeStep << 12) / 10;
                fadeStep++;
                onePiece->target = (fadeStep << 12) / 10;
            }
            *(Block8 *)((char *)onePiece + 4) = *(Block8 *)alexanderSweepWork;
            *(Block8 *)((char *)onePiece + 12) = *(Block8 *)((char *)alexanderSweepWork + 8);
            onePiece = &effectTasks[StartEffectTask((int)DrawAlexanderBurningLine)];
            onePiece->state = ray->frame;
            *(Block8 *)((char *)onePiece + 4) = *(Block8 *)alexanderSweepWork;
            *(Block8 *)((char *)onePiece + 12) = *(Block8 *)((char *)alexanderSweepWork + 8);
        }
        ray->frame++;
        if (ray->frame >= 15) {
            ray->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one piece of a ray: a triangle from Alexander to the ground.
 * HOW: The point is one of two places at the head. The colours of both ends come from the age
 *      of the piece and go from grey through blue and purple to black. Added to the picture,
 *      for three frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00506637 ff7 DrawAlexanderRayPiece */
void DrawAlexanderRayPiece(void)
{
    int theNewerColour;
    int tipColour;
    int olderColour;
    int ageShare;
    EffectTask *task;
    int unused;
    int laterShare;
    int myNewerShare;

    task = &effectTasks[currentEffectTask];
    if (!(alexanderRayPieceWorkReady & 1)) {
        alexanderRayPieceWorkReady |= 1;
        alexanderRayWork = (EffectScratchWork *)GetScratchpad(0);
    }
    alexanderRayPacket = GetPrimitiveBuffer();
    *(u8 *)((char *)alexanderRayPacket + 7) |= 2;
    PsxSetRotMatrix((PsxTurnMatrix *)alexanderViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)alexanderViewMatrix);
    UpdateGteMatrices();
    PsxRotAverage3((ScratchCorners *)((int)alexanderRayPoints + task->state * 8), (TracedPoint *)((int)task + 4), (TracedPoint *)((int)task + 12), (int)alexanderRayWork + 4, (int *)((int)alexanderRayWork + 8));
    if (!(alexanderRayWork->z & 0x60000)) {
        ageShare = (task->frame << 12) / 6;
        myNewerShare = task->target + ((0x1000 - task->target) * ageShare >> 12);
        ageShare = (task->frame + 1 << 12) / 6;
        laterShare = task->otherActor + ((0x1000 - task->otherActor) * ageShare >> 12);
        theNewerColour = GetAlexanderRayColour(myNewerShare);
        tipColour = theNewerColour;
        olderColour = GetAlexanderRayColour(laterShare);
        alexanderRayPacket->colour0 = tipColour | 0x32000000;
        alexanderRayPacket->colour1 = theNewerColour;
        alexanderRayPacket->colour2 = olderColour;
        alexanderRayPacket->tag = 0x6000000;
        DrawPsxPrimitive((PsxPacket *)alexanderRayPacket);
        battlePacketPointer = (PsxTexturedPacket *)alexanderRayPacket;
    }
    if (!battlePaused) {
        task->frame += 2;
        if (task->frame >= 6) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Gives the colour of a ray for its age.
 * HOW: Three equal parts: grey to blue, blue to purple, purple to black. Two of the steps
 *      multiply the task number by 0, which changes nothing.
 * Entry: the age, 0 to 0x1000.
 * Exit: the colour, red in the low byte; 0 at the end. */
/* @implements 0x0050681E ff7 GetAlexanderRayColour */
int GetAlexanderRayColour(int age)
{
    u8 green;
    u8 red;
    u8 theBlue;

    if (age < 0x555) {
        age *= 3;
        red = (age * -128 >> 12) + 128;
        green = (age * -64 >> 12) + 128;
        theBlue = (0 * currentEffectTask >> 12) + 128;
    } else {
        age -= 0x555;
        if (age < 0x555) {
            age *= 3;
            red = age * 32 >> 12;
            green = (age * -64 >> 12) + 64;
            theBlue = (age * -64 >> 12) + 128;
        } else {
            age -= 0x555;
            if (age < 0x555) {
                age *= 3;
                red = (age * -32 >> 12) + 32;
                green = 0 * currentEffectTask >> 12;
                theBlue = (age * -64 >> 12) + 64;
            } else {
                return 0;
            }
        }
    }
    return red | green * 256 | theBlue << 16;
}

/* WHAT IT DOES: Draws one piece of the line that a ray burns into the ground.
 * HOW: Two strips that lie on the ground on both sides of the line, bright at the line and
 *      black at the outer edge. 100 wide for 15 frames, then it grows to 1000 while grey turns
 *      to red. Pieces that were made late begin later in this course.
 * Entry: none; reads the running effect task. Its state holds the frames it is ahead.
 * Exit: nothing. */
/* @implements 0x0050692A ff7 DrawAlexanderBurningLine */
void DrawAlexanderBurningLine(void)
{
    int growShare;
    int stripWidth;
    int colour;
    MovingEffectTask *piece;
    int theAge;

    piece = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(alexanderLineWorkReady & 1)) {
        alexanderLineWorkReady |= 1;
        alexanderLineWork = (QuadCorners *)GetScratchpad(0);
    }
    alexanderLinePacket = GetPrimitiveBuffer();
    *(u8 *)((char *)alexanderLinePacket + 7) |= 2;
    PsxSetRotMatrix((PsxTurnMatrix *)alexanderViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)alexanderViewMatrix);
    UpdateGteMatrices();
    theAge = piece->frame + piece->state;
    if (theAge < 15) {
        stripWidth = 100;
        colour = 0x808080;
    } else {
        theAge -= 15;
        if (theAge < 15) {
            growShare = (theAge << 12) / 15;
            stripWidth = (growShare * 900 >> 12) + 100;
            colour = (0 * theAge >> 12) + 128 | ((growShare * -128 >> 12) + 128) * 256 | (growShare * -128 >> 12) + 128 << 16;
        } else {
            stripWidth = 1000;
            colour = 128;
        }
    }
    alexanderLineWork->corner2X = piece->x;
    alexanderLineWork->corner0X = alexanderLineWork->corner2X;
    alexanderLineWork->corner0Z = piece->z - stripWidth;
    alexanderLineWork->corner2Z = piece->z;
    alexanderLineWork->corner2Y = 0;
    alexanderLineWork->corner0Y = 0;
    alexanderLineWork->corner3X = piece->stepX;
    alexanderLineWork->corner1X = alexanderLineWork->corner3X;
    alexanderLineWork->corner1Z = piece->stepZ - stripWidth;
    alexanderLineWork->corner3Z = piece->stepZ;
    alexanderLineWork->corner3Y = 0;
    alexanderLineWork->corner1Y = 0;
    PsxRotAverage4Again(alexanderLineWork, (SmokeEffectTask *)((int)alexanderLineWork + 8), (TrailEdge *)((int)alexanderLineWork + 16), (SmokeEffectTask *)((int)alexanderLineWork + 24), (int)alexanderLineWork + 32, (int *)((int)alexanderLineWork + 36));
    if (!(alexanderLineWork->projectionFlags & 0x60000)) {
        alexanderLinePacket->tag = 0x8000000;
        alexanderLinePacket->colour1 = 0x3a000000;
        alexanderLinePacket->colour0 = 0x3a000000;
        alexanderLinePacket->colour3 = colour;
        alexanderLinePacket->colour2 = colour;
        DrawPsxPrimitive((PsxPacket *)alexanderLinePacket);
    }
    alexanderLineWork->corner0Z += stripWidth;
    alexanderLineWork->corner2Z += stripWidth;
    alexanderLineWork->corner1Z += stripWidth;
    alexanderLineWork->corner3Z += stripWidth;
    PsxRotAverage4Again(alexanderLineWork, (SmokeEffectTask *)((int)alexanderLineWork + 8), (TrailEdge *)((int)alexanderLineWork + 16), (SmokeEffectTask *)((int)alexanderLineWork + 24), (int)alexanderLineWork + 32, (int *)((int)alexanderLineWork + 36));
    if (!(alexanderLineWork->projectionFlags & 0x60000)) {
        alexanderLinePacket->tag = 0x8000000;
        alexanderLinePacket->colour1 = colour | 0x3a000000;
        alexanderLinePacket->colour0 = alexanderLinePacket->colour1;
        alexanderLinePacket->colour3 = 0x3a000000;
        alexanderLinePacket->colour2 = 0x3a000000;
        DrawPsxPrimitive((PsxPacket *)alexanderLinePacket);
    }
    battlePacketPointer = (PsxTexturedPacket *)alexanderLinePacket;
    if (!battlePaused) {
        piece->frame++;
        if (piece->frame + piece->state >= 35) {
            piece->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash where the rays struck.
 * HOW: The flash model faces the camera and grows for five frames. A second part, meant to fade
 *      it, has a length of 0 and never runs.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00506CF7 ff7 RunAlexanderFlash */
void RunAlexanderFlash(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;
    int size;

    task = &effectTasks[currentEffectTask];
    alexanderFlashModel = GetDrawingOfSet(0, alexanderDrawings);
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        alexanderFlashFade = 0;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 0) {
            theShare = (phaseFrame << 12) / 0;
            alexanderFlashFade = theShare;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    theShare = (task->frame << 12) / 5;
    size = (theShare * 0x5b00 >> 12) + 0x500;
    SetAlexanderSpriteMatrix((EffectScratchVector *)((int)task + 4), size, 0);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&alexanderFlashModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Lets beams of light break out of the place that was struck.
 * HOW: Starts three a frame for three frames, spread over a circle of 1000, leaning outwards by
 *      a random angle.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x00506E0D ff7 StartAlexanderBeams */
void StartAlexanderBeams(void)
{
    int thisLengthRandom;
    int leanRandom;
    MovingEffectTask *theBeam;
    int i;
    EffectTask *beamTask;
    int angle;

    beamTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (i = 0; i < 3; i++) {
        theBeam = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunAlexanderBeam)];
        angle = i * 0xe00 / 3 + rand() % 0x4aa + (-256);
        theBeam->x = PsxSin(angle) * 1000 >> 12;
        theBeam->y = 0;
        theBeam->z = (PsxCos(angle) * 1000 >> 12) + 0x1388;
        if (0) {
            leanRandom = 768;
        } else {
            leanRandom = rand() % 256 + 512;
        }
        theBeam->stepX = -leanRandom;
        theBeam->stepY = angle;
        theBeam->stepZ = 0;
        if (0) {
            thisLengthRandom = 0x2000;
        } else {
            thisLengthRandom = rand() % 0x1000 + 0x1000;
        }
        theBeam->valueD = thisLengthRandom;
    }
    beamTask->frame++;
    if (beamTask->frame >= 3) {
        beamTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one beam of light that breaks out of the ground.
 * HOW: Its size along x grows for five frames, then the beam fades to black in five.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00506F8D ff7 RunAlexanderBeam */
void RunAlexanderBeam(void)
{
    int share;
    ShownEffectTask *beam;
    int ownPhaseFrame;

    beam = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(alexanderBeamWorkReady & 1)) {
        alexanderBeamWorkReady |= 1;
        alexanderBeamWork = (PsxTurnMatrix *)GetScratchpad(0);
    }
    alexanderBeamWork->scaleZ = 0x1000;
    alexanderBeamWork->scaleY = 0x1000;
    ownPhaseFrame = beam->frame;
    if (ownPhaseFrame < 5) {
        share = (ownPhaseFrame << 12) / 5;
        alexanderBeamWork->scaleX = beam->valueD * share >> 12;
        alexanderBeamFade = 0;
    } else {
        ownPhaseFrame -= 5;
        if (ownPhaseFrame < 5) {
            share = (ownPhaseFrame << 12) / 5;
            alexanderBeamWork->scaleX = beam->valueD;
            alexanderBeamFade = share << 12 >> 12;
        } else {
            beam->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)beam + 12), (PsxMatrix *)alexanderBeamWork);
    alexanderBeamWork->transX = beam->x;
    alexanderBeamWork->transY = beam->y;
    alexanderBeamWork->transZ = beam->z;
    PsxScaleMatrix((PsxMatrix *)alexanderBeamWork, (ScaleWork *)((int)alexanderBeamWork + 42));
    PsxCompMatrix((PsxMatrix *)alexanderViewMatrix, (char *)alexanderBeamWork, (PsxMatrixNode *)alexanderBeamWork);
    PsxSetRotMatrix(alexanderBeamWork);
    PsxSetTransMatrix((PsxMatrixNode *)alexanderBeamWork);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = (PsxTexturedPacket *)DrawAlexanderPiece((AlexanderPieceRequest *)alexanderBeamRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        beam->frame++;
    }
}

/* WHAT IT DOES: Draws the dome of the explosion.
 * HOW: The model EXP_1 keeps its width and grows in height for 25 frames, fast at first; the
 *      way is a mix of an even share and one put through a sine four times. It fades in the
 *      last ten frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00507167 ff7 RunAlexanderBlast */
void RunAlexanderBlast(void)
{
    int thisEasedShare;
    int theShare;
    int pass;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (!(alexanderBlastWorkReady & 1)) {
        alexanderBlastWorkReady |= 1;
        alexanderBlastWork = (EffectScratchWork *)GetScratchpad(0);
    }
    alexanderBlastModel = GetDrawingOfSet(1, alexanderDrawings);
    phaseFrame = task->frame;
    if (phaseFrame < 15) {
        alexanderBlastFade = 0;
    } else {
        phaseFrame -= 15;
        if (phaseFrame < 10) {
            alexanderBlastFade = (phaseFrame << 12) / 10;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    theShare = (task->frame << 12) / 25;
    thisEasedShare = theShare;
    for (pass = 0; pass < 4; pass++) {
        thisEasedShare = PsxSin(thisEasedShare / 4);
    }
    theShare = (thisEasedShare * 0x600 >> 12) + (theShare * 0xa00 >> 12);
    alexanderBlastM22 = (0 * phaseFrame >> 12) + 0x2500;
    alexanderBlastM00 = alexanderBlastM22;
    alexanderBlastM11 = theShare * 0x3500 >> 12;
    PsxCompMatrix((PsxMatrix *)alexanderViewMatrix, (char *)&alexanderBlastM00, (PsxMatrixNode *)alexanderBlastWork);
    PsxSetRotMatrix((PsxTurnMatrix *)alexanderBlastWork);
    PsxSetTransMatrix((PsxMatrixNode *)alexanderBlastWork);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&alexanderBlastModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Shows the twelve pictures of the explosion over the whole screen.
 * HOW: One picture a frame, at a fixed place before the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00507333 ff7 RunAlexanderExplosionPicture */
void RunAlexanderExplosionPicture(void)
{
    int pictureNumber;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    pictureNumber = task->frame * 256 >> 8;
    if (pictureNumber >= 12) {
        task->state = 0xffff;
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)alexanderExplosionMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)alexanderExplosionMatrix);
        alexanderExplosionCuts = GetSecondOfSet(alexanderExplosionPictures[pictureNumber], alexanderDrawings);
        alexanderExplosionPicture = GetSpriteOfSet(alexanderExplosionPictures[pictureNumber], alexanderDrawings);
        battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&alexanderExplosionCuts, battleOrderingTable + 0x4084, 0, battlePacketPointer);
        if (!battlePaused) {
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Lets one piece of ground fly up in the explosion.
 * HOW: The state of the task is the number of one of three models. valueA is the fall speed,
 *      negative at first, which loses three sixteenths a frame while 30 a frame lift the piece.
 *      Solid for eight frames, then six of fading with the added pictures.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050740F ff7 RunAlexanderBlastPiece */
void RunAlexanderBlastPiece(void)
{
    TumblingEffectTask *task;
    int phaseFrame;

    task = (TumblingEffectTask *)&effectTasks[currentEffectTask];
    if (!(alexanderBlastPieceWorkReady & 1)) {
        alexanderBlastPieceWorkReady |= 1;
        alexanderBlastPieceWork = (EffectScratchVector *)GetScratchpad(0);
    }
    phaseFrame = task->frame;
    if (phaseFrame < 8) {
        alexanderBlastPieceFlags = 128;
        alexanderBlastPieceFade = 0;
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(alexanderTrianglePicture));
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(alexanderQuadPicture));
    } else {
        phaseFrame -= 8;
        if (phaseFrame < 6) {
            alexanderBlastPieceFlags = 136;
            alexanderBlastPieceFade = (phaseFrame << 12) / 6;
            SetPrimitiveSprite(9, 1, (int)GetEffectTexture(alexanderTrianglePictureAdded));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(alexanderQuadPictureAdded));
        } else {
            task->state = 0xffff;
            return;
        }
    }
    alexanderBlastPieceWork->x = task->turnX * 16;
    alexanderBlastPieceWork->y = task->turnY * 16;
    alexanderBlastPieceWork->z = task->turnZ * 16;
    PsxRotMatrix(alexanderBlastPieceWork, (PsxTurnMatrix *)((int)alexanderBlastPieceWork + 24));
    alexanderBlastPieceWork->farMatrixX = task->x;
    alexanderBlastPieceWork->farMatrixY = task->y;
    alexanderBlastPieceWork->farMatrixZ = task->z;
    alexanderBlastPieceWork->scaleZ = task->size;
    alexanderBlastPieceWork->scaleY = alexanderBlastPieceWork->scaleZ;
    alexanderBlastPieceWork->scaleX = alexanderBlastPieceWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)alexanderBlastPieceWork + 24), (ScaleWork *)((int)alexanderBlastPieceWork + 8));
    PsxCompMatrix((PsxMatrix *)alexanderViewMatrix, (char *)((int)alexanderBlastPieceWork + 24), (PsxMatrixNode *)((int)alexanderBlastPieceWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)alexanderBlastPieceWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)alexanderBlastPieceWork + 24));
    alexanderBlastPieceModel = alexanderBlastPieceModels[task->state];
    PsxSetFarColour(0, 0, 0);
    UpdateGteMatrices();
    battlePacketPointer = (PsxTexturedPacket *)DrawAlexanderPiece((AlexanderPieceRequest *)&alexanderBlastPieceModel, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->y += task->valueA - 30;
        task->valueA = task->valueA * 0xd00 >> 12;
        task->turnX += 4;
        task->turnY += 8;
        task->turnZ += 21;
    }
}

/* WHAT IT DOES: Draws 100 dark triangles on the ground under the explosion.
 * HOW: The corners were chosen at random when the blast began. The triangles are black and
 *      see-through, so they darken the ground. Ends after 41 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00507702 ff7 DrawAlexanderDarkTriangles */
void DrawAlexanderDarkTriangles(void)
{
    PsxShadedQuad *packet;
    int i;
    EffectTask *triangleTask;

    triangleTask = &effectTasks[currentEffectTask];
    if (!(alexanderDarkTriangleWorkReady & 1)) {
        alexanderDarkTriangleWorkReady |= 1;
        alexanderDarkTriangleWork = (EffectScratchWork *)GetScratchpad(0);
    }
    packet = GetPrimitiveBuffer();
    *(u8 *)((char *)packet + 7) |= 2;
    PsxSetRotMatrix((PsxTurnMatrix *)alexanderViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)alexanderViewMatrix);
    UpdateGteMatrices();
    for (i = 0; i < 100; i++) {
        PsxRotAverage3Again((ScratchCorners *)(i * 24 + (int)&alexanderDarkTriangles[0].corner0X), (TracedPoint *)(i * 24 + (int)alexanderDarkTriangleSecond), (TracedPoint *)(i * 24 + (int)alexanderDarkTriangleThird), (int)alexanderDarkTriangleWork, (int *)((int)alexanderDarkTriangleWork + 4));
        if (!(alexanderDarkTriangleWork->y & 0x60000)) {
            packet->tag = 0x4000000;
            packet->colour0 = 0x20000000;
            DrawPsxPrimitive((PsxPacket *)packet);
        }
    }
    battlePacketPointer = (PsxTexturedPacket *)packet;
    if (!battlePaused) {
        triangleTask->frame++;
        if (triangleTask->frame >= 41) {
            triangleTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets Alexander rise out of the ground.
 * HOW: In 30 frames it grows from half to full size and goes from invisible to solid; in 40 it
 *      comes up from 20000 below the ground, slower and slower. From frame 30 to 40 it shakes
 *      along z, stronger and stronger, then it sinks 200 a frame for five frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; place, size and transparency of the summon are set. */
/* @implements 0x00507848 ff7 RaiseAlexander */
void RaiseAlexander(void)
{
    int theShare;
    int pass;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame >= 30 && task->frame < 40) {
            phaseFrame = task->frame - 30;
            theShare = (phaseFrame << 12) / 10;
            if (task->frame & 1) {
                summonActorZ = alexanderSceneZ + (theShare * 1000 >> 12);
            } else {
                summonActorZ = alexanderSceneZ - (theShare * 1000 >> 12);
            }
        } else {
            summonActorZ = alexanderSceneZ;
        }
        if (task->frame < 30) {
            theShare = (task->frame + 1 << 12) / 30;
            theShare = 0x1000 - theShare;
            for (pass = 0; pass < 2; pass++) {
                theShare = PsxSin(theShare / 4);
            }
            theShare = 0x1000 - theShare;
            summonActorScale = (theShare * 0x800 >> 12) + 0x800;
            summonActorTransparency = 0x1000 - theShare;
        }
        phaseFrame = task->frame;
        if (phaseFrame < 40) {
            theShare = (phaseFrame + 1 << 12) / 40;
            theShare = 0x1000 - theShare;
            for (pass = 0; pass < 2; pass++) {
                theShare = PsxSin(theShare / 4);
            }
            theShare = 0x1000 - theShare;
            summonActorY = (theShare * -0x5208 >> 12) + 0x4e20;
        } else {
            phaseFrame -= 40;
            if (phaseFrame < 5) {
                summonActorY += 200;
            } else {
                task->state = 0xffff;
                return;
            }
        }
        task->frame++;
    }
}

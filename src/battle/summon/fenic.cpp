#include "game.h"

/* WHAT IT DOES: Loads the drawings and the sounds of Phoenix's summon.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      Asks for the 9 drawings of the folder SUMMON/FENIC with keep kind 0: two rings of fire,
 *      the shine, the rainbow, two flames and three small lights.
 * Entry: none; reads battleResources.
 * Exit: nothing; phoenixDrawings remembers the set. */
/* @implements 0x00514FD0 ff7 LoadPhoenixDrawings */
void LoadPhoenixDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *options;
    void *drawingFilesRef;

    if (battleResources && !phoenixDrawings) {
        fileCount = 9;
        drawingFilesRef = phoenixDrawingFiles;
        drawResources = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/FENIC", folderPath);
        LoadDrawingSet((void *)fileCount, drawingFilesRef, options, (int *)&phoenixDrawings, (void *)drawResources);
        LoadSoundSets(phoenixSounds);
    }
}

/* WHAT IT DOES: Starts the summon of Phoenix, Phoenix Flame.
 * HOW: Remembers where the drawing packets go, loads the drawings when needed and starts the
 *      scene. Only the pictures and the damage are led here, not the life the summon gives
 *      back.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00515071 ff7 StartPhoenixSummon */
int StartPhoenixSummon(int targetMask, int actor)
{
    phoenixPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadPhoenixDrawings();
    StartPhoenixScene(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Puts Phoenix's scene in place and starts its tasks.
 * HOW: The scene stands 5000 before the middle of the targets, on the side of the acting actor,
 *      and is turned round when the targets do not have the larger z. The turn is not set back
 *      to 0 otherwise, so it stays as an earlier cast left it. One of two camera scripts is
 *      taken at random. Bit 8 of the stage's hide flags is set until the end.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00515097 ff7 StartPhoenixScene */
void StartPhoenixScene(int targetMask, int actor)
{
    int targetsCentre;
    s16 centreZ;

    GetTargetsCentre(phoenixTargetMask = targetMask, (PointWork *)&targetsCentre);
    if (centreZ > battleActorStates[actor].z) {
        phoenixSceneZ = centreZ - 0x1388;
    } else {
        phoenixSceneTurnY = 0x800;
        phoenixSceneZ = centreZ + 0x1388;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)phoenixSceneTurn, (PsxMatrix *)phoenixSceneMatrix);
    if (rand() & 0x100) {
        StartPhoenixCamera((int)phoenixCameraScriptA, (int)phoenixSceneMatrix, actor);
    } else {
        StartPhoenixCamera((int)phoenixCameraScriptB, (int)phoenixSceneMatrix, actor);
    }
    StartEffectTask((int)RunPhoenixScene);
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera of the summon of Phoenix by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names actor 0.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x00515168 ff7 StartPhoenixCamera */
void StartPhoenixCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of the
 *      summon of Phoenix.
 * HOW: Eye and target each have a record with a command that runs for some frames. While one of
 *      them has no frames left, words are read from the script; bit 0x40 of a command is for
 *      the eye. 0 waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance
 *      to the other point changes evenly, 4 goes there with a steady pull, 5 goes there with a
 *      way of easing the script names, 6 hangs the point on an actor and a part of its body, 7
 *      lets go of it, 8 sets the distance of the projection, 9 leaves the camera alone for some
 *      frames; any other word ends the task. Then both points move on by a frame. The places
 *      are carried through the matrix of the scene; a point that hangs on an actor is only
 *      turned by it and then added to the actor's place. Without a matrix the places are used
 *      as they are.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the eye and the target of the camera are set. */
/* @implements 0x005151A8 ff7 RunPhoenixCamera */
void RunPhoenixCamera(void)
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
            phoenixCameraEyeFramesLeft = 0;
            phoenixCameraTargetFramesLeft = 0;
            phoenixCameraEyeActor = 0xffff;
            phoenixCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!phoenixCameraEyeFramesLeft || !phoenixCameraTargetFramesLeft) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                phoenixMovingPoint = (PhoenixCameraPoint *)&phoenixCameraEyeCommand;
                phoenixOtherPoint = (PhoenixCameraPoint *)&phoenixCameraTargetCommand;
            } else {
                phoenixMovingPoint = (PhoenixCameraPoint *)&phoenixCameraTargetCommand;
                phoenixOtherPoint = (PhoenixCameraPoint *)&phoenixCameraEyeCommand;
            }
            phoenixMovingPoint->command = word & ~0xc0;
            switch ((u32)phoenixMovingPoint->command) {
            case 0:
                phoenixMovingPoint->framesLeft = ReadPhoenixCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                phoenixMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                phoenixMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                phoenixMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                phoenixMovingPoint->framesLeft = ReadPhoenixCameraFrames((int *)((int)cameraTask + 12));
                phoenixMovingPoint->stepX = (*cameraTask->script - phoenixMovingPoint->x) / phoenixMovingPoint->framesLeft;
                cameraTask->script++;
                phoenixMovingPoint->stepY = (*cameraTask->script - phoenixMovingPoint->y) / phoenixMovingPoint->framesLeft;
                cameraTask->script++;
                phoenixMovingPoint->stepZ = (*cameraTask->script - phoenixMovingPoint->z) / phoenixMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = phoenixOtherPoint->x - phoenixMovingPoint->x;
                place->y = phoenixOtherPoint->y - phoenixMovingPoint->y;
                place->z = phoenixOtherPoint->z - phoenixMovingPoint->z;
                phoenixMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)phoenixMovingPoint + 24) = *(Block8 *)((char *)phoenixMovingPoint + 16);
                phoenixMovingPoint->framesLeft = ReadPhoenixCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                phoenixMovingPoint->stepX = (place->x - phoenixMovingPoint->x) / phoenixMovingPoint->framesLeft;
                phoenixMovingPoint->stepY = (place->y - phoenixMovingPoint->y) / phoenixMovingPoint->framesLeft;
                phoenixMovingPoint->stepZ = (place->z - phoenixMovingPoint->z) / phoenixMovingPoint->framesLeft;
                switch (phoenixOtherPoint->command) {
                case 2:
                    otherEnd->x = phoenixOtherPoint->x + phoenixOtherPoint->stepX * phoenixOtherPoint->framesLeft;
                    otherEnd->y = phoenixOtherPoint->y + phoenixOtherPoint->stepY * phoenixOtherPoint->framesLeft;
                    otherEnd->z = phoenixOtherPoint->z + phoenixOtherPoint->stepZ * phoenixOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = phoenixOtherPoint->x;
                    otherEnd->y = phoenixOtherPoint->y;
                    otherEnd->z = phoenixOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                phoenixMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - phoenixMovingPoint->progress) / phoenixMovingPoint->framesLeft;
                break;
            case 4:
                phoenixMovingPoint->framesLeft = ReadPhoenixCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - phoenixMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - phoenixMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - phoenixMovingPoint->z;
                cameraTask->script++;
                phoenixMovingPoint->baseX = (place->x - phoenixMovingPoint->stepX * phoenixMovingPoint->framesLeft) * 2 / (phoenixMovingPoint->framesLeft * phoenixMovingPoint->framesLeft);
                phoenixMovingPoint->baseY = (place->y - phoenixMovingPoint->stepY * phoenixMovingPoint->framesLeft) * 2 / (phoenixMovingPoint->framesLeft * phoenixMovingPoint->framesLeft);
                phoenixMovingPoint->baseZ = (place->z - phoenixMovingPoint->stepZ * phoenixMovingPoint->framesLeft) * 2 / (phoenixMovingPoint->framesLeft * phoenixMovingPoint->framesLeft);
                break;
            case 5:
                phoenixMovingPoint->framesLeft = ReadPhoenixCameraFrames((int *)((int)cameraTask + 12));
                phoenixMovingPoint->easeWay = *cameraTask->script;
                cameraTask->script++;
                phoenixMovingPoint->progress = 0;
                phoenixMovingPoint->progressStep = 0x1000 / phoenixMovingPoint->framesLeft;
                phoenixMovingPoint->baseX = phoenixMovingPoint->x;
                phoenixMovingPoint->baseY = phoenixMovingPoint->y;
                phoenixMovingPoint->baseZ = phoenixMovingPoint->z;
                phoenixMovingPoint->stepX = *cameraTask->script - phoenixMovingPoint->x;
                cameraTask->script++;
                phoenixMovingPoint->stepY = *cameraTask->script - phoenixMovingPoint->y;
                cameraTask->script++;
                phoenixMovingPoint->stepZ = *cameraTask->script - phoenixMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(phoenixMovingPoint->actor = *cameraTask->script++)) {
                    phoenixMovingPoint->actor = cameraTask->actorOrPage;
                }
                phoenixMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                phoenixMovingPoint->actor = 0xffff;
                break;
            case 9:
                phoenixMovingPoint->framesLeft = ReadPhoenixCameraFrames((int *)((int)cameraTask + 12));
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
        phoenixMovingPoint = (PhoenixCameraPoint *)&phoenixCameraEyeCommand;
        phoenixOtherPoint = (PhoenixCameraPoint *)&phoenixCameraTargetCommand;
        for (side = 0; side < 2; side++) {
            switch ((u32)phoenixMovingPoint->command) {
            case 0:
                break;
            case 4:
                phoenixMovingPoint->stepX += phoenixMovingPoint->baseX;
                phoenixMovingPoint->stepY += phoenixMovingPoint->baseY;
                phoenixMovingPoint->stepZ += phoenixMovingPoint->baseZ;
            case 2:
                phoenixMovingPoint->x += phoenixMovingPoint->stepX;
                phoenixMovingPoint->y += phoenixMovingPoint->stepY;
                phoenixMovingPoint->z += phoenixMovingPoint->stepZ;
                break;
            case 3:
                phoenixMovingPoint->baseX += phoenixMovingPoint->stepX;
                phoenixMovingPoint->baseY += phoenixMovingPoint->stepY;
                phoenixMovingPoint->baseZ += phoenixMovingPoint->stepZ;
                phoenixMovingPoint->progress += phoenixMovingPoint->progressStep;
                thisWide->x = phoenixOtherPoint->x - phoenixMovingPoint->baseX;
                thisWide->y = phoenixOtherPoint->y - phoenixMovingPoint->baseY;
                thisWide->z = phoenixOtherPoint->z - phoenixMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                phoenixMovingPoint->x = phoenixOtherPoint->x - (place->x * phoenixMovingPoint->progress >> 12);
                phoenixMovingPoint->y = phoenixOtherPoint->y - (place->y * phoenixMovingPoint->progress >> 12);
                phoenixMovingPoint->z = phoenixOtherPoint->z - (place->z * phoenixMovingPoint->progress >> 12);
                break;
            case 5:
                phoenixMovingPoint->progress += phoenixMovingPoint->progressStep;
                progress = phoenixMovingPoint->progress;
                progress = EasePhoenixCameraWay(progress, phoenixMovingPoint->easeWay);
                phoenixMovingPoint->x = phoenixMovingPoint->baseX + (phoenixMovingPoint->stepX * progress >> 12);
                phoenixMovingPoint->y = phoenixMovingPoint->baseY + (phoenixMovingPoint->stepY * progress >> 12);
                phoenixMovingPoint->z = phoenixMovingPoint->baseZ + (phoenixMovingPoint->stepZ * progress >> 12);
            }
            phoenixMovingPoint->framesLeft--;
            phoenixMovingPoint = (PhoenixCameraPoint *)&phoenixCameraTargetCommand;
            phoenixOtherPoint = (PhoenixCameraPoint *)&phoenixCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (phoenixCameraEyeCommand != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (phoenixCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&phoenixCameraEyePlaceXY, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&phoenixCameraEyePlaceXY, thisWide);
                if (phoenixCameraEyeBone != -1) {
                    GetActorBonePosition(phoenixCameraEyeActor, phoenixCameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[phoenixCameraEyeActor].x;
                    place->y = battleActorStates[phoenixCameraEyeActor].y;
                    place->z = battleActorStates[phoenixCameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (phoenixCameraTargetCommand != 9) {
            if (phoenixCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&phoenixCameraTargetPlaceXY, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&phoenixCameraTargetPlaceXY, thisWide);
                if (phoenixCameraTargetBone != -1) {
                    GetActorBonePosition(phoenixCameraTargetActor, phoenixCameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[phoenixCameraTargetActor].x;
                    place->y = battleActorStates[phoenixCameraTargetActor].y;
                    place->z = battleActorStates[phoenixCameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (phoenixCameraEyeCommand != 9) {
            *(int *)&cameraEyeX = phoenixCameraEyePlaceXY;
            *(int *)&cameraEyeZ = phoenixCameraEyePlaceZ;
        }
        if (phoenixCameraTargetCommand != 9) {
            *(int *)&cameraTargetX = phoenixCameraTargetPlaceXY;
            *(int *)&cameraTargetZ = phoenixCameraTargetPlaceZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table, counted from 1, that an effect can
 *      fill; nothing fills it in this one.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x005160EE ff7 ReadPhoenixCameraFrames */
s16 ReadPhoenixCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = phoenixCameraFrameTable[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even share of a way so that the camera starts or ends slowly.
 * HOW: The high byte of the way says how often a quarter of a sine is put on the share; a
 *      negative way turns it round, so that the start is slow. The low byte says how much of
 *      the bent share is mixed with the even one.
 * Entry: the share, 0 to 0x1000, and the way.
 * Exit: the bent share. */
/* @implements 0x00516128 ff7 EasePhoenixCameraWay */
int EasePhoenixCameraWay(int share, int way)
{
    int plainShare;
    int weight;
    int i;

    plainShare = share;
    if (way > 0) {
        weight = way >> 8;
        for (i = 0; i < weight; i++) {
            share = PsxSin(share / 4);
        }
    } else {
        way = -way;
        weight = way >> 8;
        share = 0x1000 - share;
        for (i = 0; i < weight; i++) {
            share = PsxSin(share / 4);
        }
        share = 0x1000 - share;
    }
    weight = (way & 0xff) + 1;
    share = share * weight + plainShare * (256 - weight) >> 8;
    return share;
}

/* WHAT IT DOES: Leads the whole summon of Phoenix from the falling light to the damage.
 * HOW: Works out the matrix of the scene as the camera sees it, then starts the parts by the
 *      frame. 0 takes the picture of the ground and builds the ground that ripples. 10 drops
 *      the ball of light with sound. 55 is the ring of fire with sound, 74 asks for the
 *      creature. 75 lets lights and beams rise, raises Phoenix and sets the shine behind it.
 *      From 95 for 15 frames the camera hangs on a part of Phoenix. 120 lets 100 lights burst
 *      from it, 130 shows the rainbow. 150 is the stream of flames with rays, flying lights and
 *      sound. 213 sends the creature away and 215 hits the targets, gives back the picture and
 *      the sounds and ends it. The random values have a fixed value beside them behind a test
 *      for 0 that never holds; the same is true of the first part, which would slide the
 *      picture of the ground over the screen.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00516207 ff7 RunPhoenixScene */
void RunPhoenixScene(void)
{
    int speedRandomVar;
    int turnRandom;
    int curSparkSize;
    int height;
    int paletteKept;
    int top;
    int testLeft;
    int testRow;
    int textureColumn;
    int testColour;
    int widthKept;
    MovingEffectTask *part;
    int thisI;
    ImpactRecord *messageHere;
    EffectTask *sceneTask;
    int phaseFrame;

    sceneTask = &effectTasks[currentEffectTask];
    if (!(phoenixSceneWorkReady & 1)) {
        phoenixSceneWorkReady |= 1;
        phoenixSceneWork = GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, phoenixSceneMatrix, (PsxMatrixNode *)phoenixViewMatrix);
    if (battlePaused) {
        return;
    }
    if (0) {
        testLeft = phoenixTestScroll % 512;
        phoenixTestScroll++;
        top = 100;
        widthKept = 256;
        height = 256;
        textureColumn = 0;
        testRow = 0;
        paletteKept = 0;
        testColour = -1;
        if (GetEffectTexture(phoenixGroundPicture)) {
            AddFlatTexturedRect(testLeft, top, widthKept, height, textureColumn, testRow, paletteKept, 0x3f800000, testColour, 0, GetEffectTexture(phoenixGroundPicture));
        }
    }
    phaseFrame = sceneTask->frame;
    if (phaseFrame < 10) {
        if (!phaseFrame) {
            phoenixPictureLeft = battleViewX;
            phoenixPictureTop = battleViewY;
            phoenixPictureEyeHeight = PsxReadGeomScreen() * 24;
            TakePhoenixGroundPicture((PsxShortVector *)phoenixPictureEye, (PsxShortVector *)&phoenixPictureLeft);
            BuildPhoenixGround();
        }
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 45) {
            if (!phaseFrame) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixFallingLight)];
                part->x = 0;
                part->y = 0xf3cb;
                part->z = 0;
                part->stepX = 0;
                part->stepY = 156;
                part->stepZ = 0;
                part->valueC = 0x1000;
                StartEffectTask((int)RunPhoenixGround);
            }
            if (!phaseFrame) {
                PlayEffectSound(34, 64, 0);
            }
        } else {
            phaseFrame -= 45;
            if (phaseFrame < 20) {
                if (!phaseFrame) {
                    PlayEffectSound(34, 64, 1);
                }
                if (!phaseFrame) {
                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixFireRing)];
                    part->x = 0;
                    part->y = 0;
                    part->z = 0;
                }
                if (phaseFrame == 19) {
                    messageHere = NewEffectMessage(1);
                    messageHere->x = phoenixSceneX;
                    messageHere->y = 0xfc18;
                    messageHere->z = phoenixSceneZ;
                    messageHere->angle = phoenixSceneTurnY ^ 0x800;
                }
            } else {
                phaseFrame -= 20;
                if (phaseFrame < 20) {
                    if (!phaseFrame) {
                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartPhoenixRisingLights)];
                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartPhoenixBeams)];
                        StartEffectTask((int)RaisePhoenix);
                        StartEffectTask((int)DrawPhoenixShine);
                    }
                } else {
                    phaseFrame -= 20;
                    if (phaseFrame < 25) {
                        if (phaseFrame < 15) {
                            MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)phoenixCameraPartMatrix, (PsxTurnMatrix *)((int)phoenixSceneWork + 24));
                            PsxSetRotMatrix((PsxTurnMatrix *)phoenixSceneMatrix);
                            PsxSetTransMatrix((PsxMatrixNode *)((int)phoenixSceneWork + 24));
                            PsxRotTrans((EffectScratchVector *)phoenixCloseTarget, (EffectScratchWork *)((int)phoenixSceneWork + 8), (int *)((int)phoenixSceneWork + 56));
                            cameraTargetX = phoenixSceneWork->corner1X;
                            cameraTargetY = phoenixSceneWork->corner1Z;
                            cameraTargetZ = phoenixSceneWork->corner2X;
                            PsxRotTrans((EffectScratchVector *)phoenixCloseEye, (EffectScratchWork *)((int)phoenixSceneWork + 8), (int *)((int)phoenixSceneWork + 56));
                            cameraEyeX = phoenixSceneWork->corner1X;
                            cameraEyeY = phoenixSceneWork->corner1Z;
                            cameraEyeZ = phoenixSceneWork->corner2X;
                        }
                    } else {
                        phaseFrame -= 25;
                        if (phaseFrame < 10) {
                            if (!phaseFrame) {
                                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixBurst)];
                                for (thisI = 0; thisI < 100; thisI++) {
                                    phoenixBurstLights[thisI].x = 0;
                                    phoenixBurstLights[thisI].y = 0xf830;
                                    phoenixBurstLights[thisI].z = 0;
                                    if (0) {
                                        curSparkSize = 0x600;
                                    } else {
                                        curSparkSize = rand() % 0x400 + 512;
                                    }
                                    phoenixBurstLights[thisI].size = curSparkSize;
                                    phoenixSceneWork->corner0X = rand() & 0x1ff;
                                    phoenixSceneWork->corner0Y = 0;
                                    if (0) {
                                        turnRandom = 0x1000;
                                    } else {
                                        turnRandom = rand() % 0x1000;
                                    }
                                    phoenixSceneWork->corner0Z = turnRandom;
                                    PsxRotMatrixYXZ((EffectScratchVector *)phoenixSceneWork, (PsxMatrix *)((int)phoenixSceneWork + 24));
                                    phoenixSceneWork->corner0X = 0;
                                    if (0) {
                                        speedRandomVar = 500;
                                    } else {
                                        speedRandomVar = rand() % 200 + 300;
                                    }
                                    phoenixSceneWork->corner0Y = -speedRandomVar;
                                    phoenixSceneWork->corner0Z = 0;
                                    PsxApplyMatrixSV((PsxMatrix *)((int)phoenixSceneWork + 24), (EffectScratchVector *)phoenixSceneWork, (PointWork *)((int)phoenixBurstLights + thisI * 20 + 8));
                                }
                            }
                        } else {
                            phaseFrame -= 10;
                            if (phaseFrame < 20) {
                                if (!phaseFrame) {
                                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixRainbow)];
                                    part->x = 0;
                                    part->y = 0xf448;
                                    part->z = 0;
                                }
                            } else {
                                phaseFrame -= 20;
                                if (phaseFrame < 20) {
                                    if (!phaseFrame) {
                                        PlayEffectSound(34, 64, 2);
                                    }
                                    if (!phaseFrame) {
                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartPhoenixRays)];
                                        part->x = 0;
                                        part->y = 0xf448;
                                        part->z = 0xfc18;
                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixFlameStream)];
                                        part->x = 0;
                                        part->y = 0xf448;
                                        part->z = 0x36b0;
                                        part->stepX = 0;
                                        part->stepY = 0xf448;
                                        part->stepZ = 0xe4a8;
                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartPhoenixFlyingLights)];
                                    }
                                } else {
                                    phaseFrame -= 20;
                                    if (phaseFrame < 45) {
                                        if (phaseFrame == 43) {
                                            messageHere = NewEffectMessage(2);
                                        }
                                    } else {
                                        for (thisI = 0; thisI < 10; thisI++) {
                                            if (phoenixTargetMask & 1 << thisI) {
                                                ShowTargetHit(thisI);
                                            }
                                        }
                                        stageHideFlags = 0;
                                        sceneTask->state = 0xffff;
                                        if (phoenixGroundPicture >= 0) {
                                            ReleaseEffectTexture(phoenixGroundPicture);
                                            phoenixGroundPicture = -1;
                                        }
                                        UnloadSoundEffect(497, 15);
                                        UnloadSoundEffect(498, 15);
                                        UnloadSoundEffect(499, 15);
                                        UnloadSoundEffect(500, 15);
                                        UnloadSoundEffect(501, 15);
                                        UnloadSoundEffect(502, 15);
                                        UnloadSoundEffect(503, 15);
                                        UnloadSoundEffect(504, 15);
                                        UnloadSoundEffect(505, 15);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    sceneTask->frame++;
}

/* WHAT IT DOES: Lets the ball of light fall to the ground.
 * HOW: Draws it and moves it down 156 a frame for 20 frames. On the way it leaves sparks near
 *      its place: the frame number times 192, in one byte, decides whether there is one this
 *      frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00516A3F ff7 RunPhoenixFallingLight */
void RunPhoenixFallingLight(void)
{
    ShownEffectTask *spark;
    int sparkBudget;
    EffectTask *light;

    light = &effectTasks[currentEffectTask];
    phoenixFallingLightCuts = GetSecondOfSet(6, phoenixDrawings);
    phoenixFallingLightPicture = GetSpriteOfSet(6, phoenixDrawings);
    SetPhoenixSpriteMatrix((EffectScratchVector *)((int)light + 4), 0x400, 0);
    phoenixPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&phoenixFallingLightCuts, battleOrderingTable + 112, 12, phoenixPacketPointer);
    if (!battlePaused) {
        sparkBudget = (u8)(light->frame * 192) + 192;
        while (sparkBudget >= 256) {
            spark = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixTrailSpark)];
            spark->x = light->x + rand() % 400 + (-200);
            spark->y = light->y + rand() % 400 + (-200);
            spark->z = light->z + rand() % 400 + (-200);
            spark->valueC = 0x1000;
            sparkBudget -= 256;
        }
        light->frame++;
        if (light->frame >= 20) {
            light->state = 0xffff;
        } else {
            light->y += light->stepY;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a scaled picture of Phoenix's summon that faces the camera
 *      at a point.
 * HOW: The turn has only the scale on its diagonal. The point goes through the matrix of the
 *      scene and can be moved along the line of sight. The matrix is then made the present one.
 * Entry: the point, the scale with 0x1000 for 1, and how far to move the point from the camera,
 *        below 0 for nearer.
 * Exit: the matrix, which the next call uses again. */
/* @implements 0x00516BD4 ff7 SetPhoenixSpriteMatrix */
int SetPhoenixSpriteMatrix(EffectScratchVector *place, s16 scale, int pushBack)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int flags;

    phoenixSpriteM22 = scale;
    phoenixSpriteM11 = phoenixSpriteM22;
    phoenixSpriteM00 = phoenixSpriteM11;
    PsxSetRotMatrix((PsxTurnMatrix *)phoenixViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)phoenixViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&phoenixSpriteX, &flags);
    if (pushBack) {
        PsxVectorNormal((EffectScratchWork *)&phoenixSpriteX, (EffectScratchWork *)&directionX);
        phoenixSpriteX += directionX * pushBack >> 12;
        phoenixSpriteY += directionY * pushBack >> 12;
        phoenixSpriteZ += oneSightZ * pushBack >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&phoenixSpriteM00);
    PsxSetTransMatrix((PsxMatrixNode *)&phoenixSpriteM00);
    return (int)&phoenixSpriteM00;
}

/* WHAT IT DOES: Draws one spark that the falling light leaves behind.
 * HOW: Stands still and runs through its pictures once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00516CAF ff7 RunPhoenixTrailSpark */
void RunPhoenixTrailSpark(void)
{
    ShownEffectTask *spark;

    spark = (ShownEffectTask *)&effectTasks[currentEffectTask];
    phoenixTrailSparkCuts = GetSecondOfSet(7, phoenixDrawings);
    phoenixTrailSparkPicture = GetSpriteOfSet(7, phoenixDrawings);
    SetPhoenixSpriteMatrix((EffectScratchVector *)((int)spark + 4), spark->valueC, 0);
    phoenixTrailSparkFrame = spark->frame;
    phoenixPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&phoenixTrailSparkCuts, battleOrderingTable + 112, 12, phoenixPacketPointer);
    if (!battlePaused && phoenixTrailSparkCuts) {
        spark->frame++;
        if (spark->frame >= phoenixTrailSparkCuts->kind->frameCount) {
            spark->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring of fire that opens where the light fell.
 * HOW: Two models of fire stand in each other and turn against each other. They grow to full
 *      size in 20 frames, then to one and a half in 45 while they fade to black. A part between
 *      with full size has a length of 0.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00516D83 ff7 RunPhoenixFireRing */
void RunPhoenixFireRing(void)
{
    PsxTurnMatrix *viewMatrix;
    int unused;
    PsxMatrix *myRingMatrix;
    EffectScratchVector *turn;
    EffectTask *ring;
    ScaleWork *scale;
    int curFrame;

    ring = &effectTasks[currentEffectTask];
    myRingMatrix = (PsxMatrix *)GetScratchpad(0);
    turn = (EffectScratchVector *)((int)myRingMatrix + 30);
    scale = (ScaleWork *)((int)turn + 8);
    viewMatrix = (PsxTurnMatrix *)((int)scale + 16);
    curFrame = ring->frame;
    if (curFrame < 20) {
        scale->scaleZ = (curFrame << 12) / 20;
        scale->scaleY = scale->scaleZ;
        scale->scaleX = scale->scaleY;
        phoenixFireRingFade = 0;
    } else {
        curFrame -= 20;
        if (curFrame < 0) {
            scale->scaleZ = 0x1000;
            scale->scaleY = 0x1000;
            scale->scaleX = 0x1000;
            phoenixFireRingFade = 0;
        } else {
            curFrame = curFrame;
            if (curFrame < 45) {
                scale->scaleZ = curFrame * 0x800 / 45 + 0x1000;
                scale->scaleY = scale->scaleZ;
                scale->scaleX = scale->scaleY;
                phoenixFireRingFade = (curFrame << 12) / 45;
            } else {
                ring->state = 0xffff;
                return;
            }
        }
    }
    turn->x = 0;
    turn->y = ring->frame * 128;
    turn->z = 0;
    PsxRotMatrixYXZ(turn, myRingMatrix);
    PsxScaleMatrix(myRingMatrix, scale);
    myRingMatrix->transX = ring->x;
    myRingMatrix->transY = ring->y;
    myRingMatrix->transZ = ring->z;
    PsxCompMatrix((PsxMatrix *)phoenixViewMatrix, (char *)myRingMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix(viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    phoenixFireRingModel = GetDrawingOfSet(0, phoenixDrawings);
    phoenixPacketPointer = DrawEffectModel((ModelDrawRequest *)&phoenixFireRingModel, battleOrderingTable + 112, 12, phoenixPacketPointer);
    turn->y = ring->frame * -128;
    PsxRotMatrixYXZ(turn, myRingMatrix);
    PsxScaleMatrix(myRingMatrix, scale);
    PsxMulMatrix0((PsxMatrix *)phoenixViewMatrix, myRingMatrix, viewMatrix);
    PsxSetRotMatrix(viewMatrix);
    phoenixFireRingModel = GetDrawingOfSet(1, phoenixDrawings);
    phoenixPacketPointer = DrawEffectModel((ModelDrawRequest *)&phoenixFireRingModel, battleOrderingTable + 112, 12, phoenixPacketPointer);
    if (!battlePaused) {
        ring->frame++;
    }
}

/* WHAT IT DOES: Lets small lights rise out of the ring of fire.
 * HOW: Starts three a frame for 45 frames, 500 to 1500 away from the middle, with a random size
 *      and speed upwards.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0051702E ff7 StartPhoenixRisingLights */
void StartPhoenixRisingLights(void)
{
    ShownEffectTask *newLight;
    int index;
    EffectTask *task;
    int range;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 3; index++) {
            newLight = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixRisingLight)];
            newLight->valueC = rand() % 0x600 + 512;
            range = rand() % 1000 + 500;
            angle = rand() & 0xfff;
            newLight->x = PsxSin(angle) * range >> 12;
            newLight->y = 0xfe0c;
            newLight->z = PsxCos(angle) * range >> 12;
            newLight->stepY = -(rand() % 500 + 500);
        }
        task->frame++;
        if (task->frame >= 45) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves one small light that rises out of the ring of fire.
 * HOW: Full colour for ten frames, then darker in five. The rise loses three sixteenths a
 *      frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00517153 ff7 RunPhoenixRisingLight */
void RunPhoenixRisingLight(void)
{
    ShownEffectTask *task;
    int phaseFrame;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    phoenixRisingLightCuts = GetSecondOfSet(6, phoenixDrawings);
    phoenixRisingLightPicture = GetSpriteOfSet(6, phoenixDrawings);
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        phoenixRisingLightColour = 0x2e808080;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 5) {
            phoenixRisingLightBlue = phaseFrame * -128 / 5 + 128;
            phoenixRisingLightGreen = phoenixRisingLightBlue;
            *(u8 *)&phoenixRisingLightColour = phoenixRisingLightGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    SetPhoenixSpriteMatrix((EffectScratchVector *)((int)task + 4), task->valueC, 0);
    phoenixPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&phoenixRisingLightCuts, battleOrderingTable + 112, 12, phoenixPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->y += task->stepY;
        task->stepY = task->stepY * 0xd00 >> 12;
    }
}

/* WHAT IT DOES: Sets up 20 beams of light in a circle round Phoenix, one each frame.
 * HOW: The circle of 1500 has 20 places. A random one is taken; when it is in use, the next
 *      free one. A little is added to the angle, and each beam gets a random width and speed of
 *      falling over.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0051728A ff7 StartPhoenixBeams */
void StartPhoenixBeams(void)
{
    MovingEffectTask *theBeam;
    int notUsed;
    int i;
    EffectTask *beamTask;
    int unused;

    beamTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!beamTask->frame) {
            for (i = 0; i < 20; i++) {
                phoenixBeamPlacesUsed[i] = 0;
            }
        }
        if (!(beamTask->frame % 1)) {
            theBeam = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixBeam)];
            phoenixBeamPlace = rand() % 20;
            while (phoenixBeamPlacesUsed[phoenixBeamPlace]) {
                phoenixBeamPlace = (phoenixBeamPlace + 1) % 20;
            }
            phoenixBeamPlacesUsed[phoenixBeamPlace] = 1;
            phoenixBeamPlace = (phoenixBeamPlace << 12) / 20 + rand() % 153;
            theBeam->x = PsxSin(phoenixBeamPlace) * 0x5dc >> 12;
            theBeam->y = 0xfe0c;
            theBeam->z = PsxCos(phoenixBeamPlace) * 0x5dc >> 12;
            theBeam->stepX = 0;
            theBeam->stepY = phoenixBeamPlace;
            theBeam->stepZ = 0;
            theBeam->valueC = rand() % 250 + 50;
            theBeam->stepC = rand() % 16 + 16;
        }
        beamTask->frame++;
        if (beamTask->frame >= 20) {
            beamTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one upright beam of light.
 * HOW: Gets wide in five frames, stands for 30, then falls over outwards and gets thin again in
 *      the last five of ten frames. Drawn as a stack of eight flat faces of 1000 each, added to
 *      the picture in a dull yellow.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051744D ff7 RunPhoenixBeam */
void RunPhoenixBeam(void)
{
    int *oneAverageDepth;
    int theWorkAddress;
    PsxTurnMatrix *matrix;
    int i;
    int curWidth;
    int *projectionFlags;
    MovingEffectTask *myBeam;
    PsxTexturedQuad *face;
    int time;
    int workEndUsed;
    int depthCue;

    myBeam = (MovingEffectTask *)&effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    theWorkAddress = (int)matrix + 30;
    oneAverageDepth = (int *)(theWorkAddress + 30);
    depthCue = (int)oneAverageDepth + 4;
    projectionFlags = (int *)(depthCue + 4);
    workEndUsed = (int)projectionFlags + 4;
    time = myBeam->frame;
    if (time < 5) {
        curWidth = myBeam->valueC * time / 5;
    } else {
        time -= 5;
        if (time < 30) {
            curWidth = myBeam->valueC;
        } else {
            time -= 30;
            if (time < 5) {
                if (!battlePaused) {
                    myBeam->stepX -= myBeam->stepC;
                }
                curWidth = myBeam->valueC;
            } else {
                time -= 5;
                if (time < 5) {
                    if (!battlePaused) {
                        myBeam->stepX -= myBeam->stepC;
                    }
                    curWidth = myBeam->valueC + (0 - myBeam->valueC) * time / 5;
                } else {
                    myBeam->state = 0xffff;
                    return;
                }
            }
        }
    }
    phoenixBeamCorner2X = -curWidth;
    phoenixBeamCorner0X = phoenixBeamCorner2X;
    phoenixBeamCorner3X = curWidth;
    phoenixBeamCorner1X = phoenixBeamCorner3X;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)myBeam + 12), (PsxMatrix *)matrix);
    matrix->transX = myBeam->x;
    matrix->transY = myBeam->y;
    matrix->transZ = myBeam->z;
    PsxCompMatrix((PsxMatrix *)phoenixViewMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    UpdateGteMatrices();
    face = (PsxTexturedQuad *)GetPrimitiveBuffer();
    phoenixBeamCorner1Y = 0xfc18;
    phoenixBeamCorner0Y = phoenixBeamCorner1Y;
    phoenixBeamCorner3Y = 0;
    phoenixBeamCorner2Y = phoenixBeamCorner3Y;
    for (i = 0; i < 8; i++) {
        *oneAverageDepth = (int)PsxRotAverage4((QuadCorners *)&phoenixBeamCorner0X, (SmokeEffectTask *)&phoenixBeamCorner1X, (TrailEdge *)&phoenixBeamCorner2X, (SmokeEffectTask *)&phoenixBeamCorner3X, depthCue, projectionFlags);
        if (!(*projectionFlags & 0x60000)) {
            face->tag = 0x5000000;
            face->colour = 0x2a408080;
            DrawPsxPrimitive((PsxPacket *)face);
            *(int *)&face += 24;
        }
        phoenixBeamCorner0Y += 0xfc18;
        phoenixBeamCorner1Y += 0xfc18;
        phoenixBeamCorner2Y += 0xfc18;
        phoenixBeamCorner3Y += 0xfc18;
    }
    if (!battlePaused) {
        myBeam->frame++;
    }
}

/* WHAT IT DOES: Shows the rainbow behind Phoenix.
 * HOW: Comes in five frames, stays for five and goes in five, growing from a half to about two
 *      thirds. It is drawn 1000 nearer to the camera than its place.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00517745 ff7 RunPhoenixRainbow */
void RunPhoenixRainbow(void)
{
    EffectTask *task;
    int phaseFrame;
    int size;

    task = &effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        phoenixRainbowFade = phaseFrame * -0x1000 / 5 + 0x1000;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 5) {
            phoenixRainbowFade = 0;
        } else {
            phaseFrame -= 5;
            if (phaseFrame < 5) {
                phoenixRainbowFade = (phaseFrame << 12) / 5;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    size = task->frame * 768 / 15 + 0x800;
    SetPhoenixSpriteMatrix((EffectScratchVector *)((int)task + 4), size, -1000);
    phoenixRainbowModel = GetDrawingOfSet(3, phoenixDrawings);
    phoenixPacketPointer = DrawEffectModel((ModelDrawRequest *)&phoenixRainbowModel, battleOrderingTable + 112, 12, phoenixPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the stream of flames that Phoenix sends over the targets.
 * HOW: One model of a flame is drawn four times in a row and another one once at a fixed end
 *      behind Phoenix, all tilted by a fixed turn and rolling round the stream. The row moves
 *      on by 1000 a frame and jumps back by 9216, the length of a piece, so it seems to flow;
 *      this goes on while the battle is paused. After 50 frames it fades in 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00517869 ff7 RunPhoenixFlameStream */
void RunPhoenixFlameStream(void)
{
    PsxMatrix *streamMatrix;
    PsxTurnMatrix *drawnMatrix;
    PsxTurnMatrix *pieceMatrix;
    int piece;
    EffectScratchVector *turn;
    MovingEffectTask *stream;
    EffectScratchWork *pieceStep;
    int ownPhaseFrame;

    stream = (MovingEffectTask *)&effectTasks[currentEffectTask];
    pieceMatrix = (PsxTurnMatrix *)GetScratchpad(0);
    drawnMatrix = (PsxTurnMatrix *)((int)pieceMatrix + 30);
    streamMatrix = (PsxMatrix *)((int)drawnMatrix + 30);
    pieceStep = (EffectScratchWork *)((int)streamMatrix + 30);
    turn = (EffectScratchVector *)((int)pieceStep + 16);
    ownPhaseFrame = stream->frame;
    if (ownPhaseFrame < 50) {
        phoenixStreamEndFade = 0;
        phoenixStreamFade = phoenixStreamEndFade;
    } else {
        ownPhaseFrame -= 50;
        if (ownPhaseFrame < 15) {
            phoenixStreamEndFade = (ownPhaseFrame << 12) / 15;
            phoenixStreamFade = phoenixStreamEndFade;
        } else {
            stream->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)phoenixStreamTilt, streamMatrix);
    streamMatrix->transX = 0;
    streamMatrix->transY = 0;
    streamMatrix->transZ = 0;
    PsxCompMatrix((PsxMatrix *)phoenixViewMatrix, (char *)streamMatrix, (PsxMatrixNode *)streamMatrix);
    turn->x = 0;
    turn->y = 0x800;
    turn->z = stream->frame * 32;
    PsxRotMatrix(turn, pieceMatrix);
    pieceMatrix->transX = stream->x;
    pieceMatrix->transY = stream->y;
    pieceMatrix->transZ = stream->z;
    PsxScaleMatrix((PsxMatrix *)pieceMatrix, (ScaleWork *)phoenixStreamScale);
    PsxCompMatrix(streamMatrix, (char *)pieceMatrix, (PsxMatrixNode *)drawnMatrix);
    PsxSetRotMatrix(drawnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)drawnMatrix);
    PsxApplyRotMatrix((EffectScratchVector *)phoenixStreamPieceStep, pieceStep);
    PsxSetFarColour(0, 0, 0);
    phoenixStreamModel = GetDrawingOfSet(4, phoenixDrawings);
    phoenixPacketPointer = DrawEffectModel((ModelDrawRequest *)&phoenixStreamModel, battleOrderingTable + 0xb18, 0, phoenixPacketPointer);
    for (piece = 1; piece < 4; piece++) {
        drawnMatrix->transX += pieceStep->x;
        drawnMatrix->transY += pieceStep->y;
        drawnMatrix->transZ += pieceStep->z;
        PsxSetTransMatrix((PsxMatrixNode *)drawnMatrix);
        phoenixPacketPointer = DrawEffectModel((ModelDrawRequest *)&phoenixStreamModel, battleOrderingTable + 0xb18, 0, phoenixPacketPointer);
    }
    turn->z = stream->frame * 32;
    PsxRotMatrix(turn, pieceMatrix);
    pieceMatrix->transX = stream->stepX;
    pieceMatrix->transY = stream->stepY;
    pieceMatrix->transZ = stream->stepZ;
    PsxScaleMatrix((PsxMatrix *)pieceMatrix, (ScaleWork *)phoenixStreamScale);
    PsxCompMatrix(streamMatrix, (char *)pieceMatrix, (PsxMatrixNode *)pieceMatrix);
    PsxSetRotMatrix(pieceMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)pieceMatrix);
    phoenixStreamEndModel = GetDrawingOfSet(5, phoenixDrawings);
    phoenixPacketPointer = DrawEffectModel((ModelDrawRequest *)&phoenixStreamEndModel, battleOrderingTable + 0xb18, 0, phoenixPacketPointer);
    if (!battlePaused) {
        stream->frame++;
    }
    stream->z += 1000;
    if (stream->z >= 0x3a98) {
        stream->z -= 0x2400;
    }
}

/* WHAT IT DOES: Lets thin rays flash out of Phoenix while the flames flow.
 * HOW: Starts one ray a frame for 54 frames. Each one points a quarter to three quarters of a
 *      turn away from the last, and turns slowly one way or the other.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x00517BEA ff7 StartPhoenixRays */
void StartPhoenixRays(void)
{
    MovingEffectTask *ray;
    int rayBudget;
    EffectTask *source;

    source = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        rayBudget = (u8)(source->frame * 256) + 256;
        while (rayBudget >= 256) {
            ray = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixRay)];
            *(Block8 *)((char *)ray + 4) = *(Block8 *)((char *)source + 4);
            ray->stepX = 0;
            ray->stepY = 0;
            phoenixRayAngle = phoenixRayAngle + (rand() & 0x7ff) + 0x400 & 0xfff;
            ray->stepZ = phoenixRayAngle;
            ray->valueC = rand() % 200 + 100;
            ray->stepC = rand() % 48 + 16;
            if (rand() & 1) {
                ray->stepC = -ray->stepC;
            }
            rayBudget -= 256;
        }
        source->frame++;
        if (source->frame >= 54) {
            source->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one thin ray out of Phoenix.
 * HOW: A long triangle that lies flat on the screen at the projected place of its source. Two
 *      corners are nearly black and the third is white. It gets wide in five frames, stays one
 *      and gets thin in five, turning all the time.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00517D2B ff7 RunPhoenixRay */
void RunPhoenixRay(void)
{
    int *thisScreenDepth;
    PsxTurnMatrix *matrix;
    int *thisScreenCentreY;
    int *oneScreenCentreX;
    int thisWidth;
    PsxShadedQuad *triangle;
    int *theFlags;
    ShownEffectTask *task;
    int phaseFrame;
    EffectScratchVector *screenPlace;
    int *depthCue;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    thisScreenDepth = (int *)((int)matrix + 30);
    depthCue = (int *)((int)thisScreenDepth + 4);
    theFlags = (int *)((int)depthCue + 4);
    screenPlace = (EffectScratchVector *)((int)theFlags + 4);
    oneScreenCentreX = (int *)((int)screenPlace + 4);
    thisScreenCentreY = (int *)((int)oneScreenCentreX + 4);
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        thisWidth = task->valueC * phaseFrame / 5;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 1) {
            thisWidth = task->valueC;
        } else {
            phaseFrame--;
            if (phaseFrame < 5) {
                thisWidth = task->valueC + (0 - task->valueC) * phaseFrame / 5;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    phoenixRayCorner0 = -thisWidth;
    phoenixRayCorner1 = thisWidth;
    PsxSetRotMatrix((PsxTurnMatrix *)phoenixViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)phoenixViewMatrix);
    *thisScreenDepth = PsxRotTransPers((EffectScratchVector *)((int)task + 4), screenPlace, depthCue, theFlags);
    PsxReadGeomOffset(oneScreenCentreX, thisScreenCentreY);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)matrix);
    matrix->transX = (screenPlace->x - *oneScreenCentreX) * 8;
    matrix->transY = (screenPlace->y - *thisScreenCentreY) * 8;
    matrix->transZ = PsxReadGeomScreen() * 8;
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    UpdateGteMatrices();
    triangle = GetPrimitiveBuffer();
    PsxRotAverage3((ScratchCorners *)&phoenixRayCorner0, (TracedPoint *)&phoenixRayCorner1, (TracedPoint *)phoenixRayCorner2, (int)depthCue, theFlags);
    if (!(*theFlags & 0x60000)) {
        triangle->tag = 0x6000000;
        triangle->colour1 = 0x32001010;
        triangle->colour0 = 0x32001010;
        triangle->colour2 = 0x32ffffff;
        DrawPsxPrimitive((PsxPacket *)triangle);
    }
    if (!battlePaused) {
        task->frame++;
        task->stepZ += task->stepC;
    }
}

/* WHAT IT DOES: Lets lights fly along the stream of flames.
 * HOW: Starts two a frame for 35 frames on a circle of 1800 round the stream, with a random
 *      speed and size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x00517F76 ff7 StartPhoenixFlyingLights */
void StartPhoenixFlyingLights(void)
{
    int thisSizeRandom;
    ShownEffectTask *newLight;
    int lightBudget;
    EffectTask *task;
    int spare;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    lightBudget = (task->frame * 512 & 0xff) + 512;
    while (lightBudget >= 256) {
        newLight = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunPhoenixFlyingLight)];
        angle = rand() & 0xfff;
        newLight->x = PsxSin(angle) * 0x708 >> 12;
        newLight->y = PsxCos(angle) * 0x708 >> 12;
        newLight->z = 0;
        newLight->stepZ = rand() % 200 + 300;
        if (0) {
            thisSizeRandom = 0x3000;
        } else {
            thisSizeRandom = rand() % 0x2000 + 0x1000;
        }
        newLight->valueC = thisSizeRandom;
        lightBudget -= 256;
    }
    task->frame++;
    if (task->frame >= 35) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves one light along the stream of flames.
 * HOW: Its place is kept in the direction of the stream; the tilt and a height of 3000 are put
 *      on it each frame. Lasts 30 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005180B7 ff7 RunPhoenixFlyingLight */
void RunPhoenixFlyingLight(void)
{
    ShownEffectTask *light;

    light = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(phoenixFlyingLightWorkReady & 1)) {
        phoenixFlyingLightWorkReady |= 1;
        phoenixFlyingLightWork = (PsxMatrix *)GetScratchpad(0);
    }
    phoenixFlyingLightCuts = GetSecondOfSet(8, phoenixDrawings);
    phoenixFlyingLightPicture = GetSpriteOfSet(8, phoenixDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)phoenixFlyingLightTilt, (PsxMatrix *)((int)phoenixFlyingLightWork + 24));
    phoenixFlyingLightWork->secondTransX = 0;
    phoenixFlyingLightWork->secondTransY = -0xbb8;
    phoenixFlyingLightWork->secondTransZ = 0;
    PsxSetRotMatrix((PsxTurnMatrix *)((int)phoenixFlyingLightWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)phoenixFlyingLightWork + 24));
    PsxRotTrans((EffectScratchVector *)((int)light + 4), (EffectScratchWork *)((int)phoenixFlyingLightWork + 8), (int *)((int)phoenixFlyingLightWork + 56));
    phoenixFlyingLightWork->m00 = phoenixFlyingLightWork->m11;
    phoenixFlyingLightWork->m01 = phoenixFlyingLightWork->m20;
    phoenixFlyingLightWork->m02 = phoenixFlyingLightWork->m22;
    SetPhoenixSpriteMatrix((EffectScratchVector *)phoenixFlyingLightWork, light->valueC, 0);
    phoenixPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&phoenixFlyingLightCuts, battleOrderingTable + 112, 12, phoenixPacketPointer);
    if (!battlePaused) {
        light->frame++;
        if (light->frame >= 30) {
            light->state = 0xffff;
        }
        light->z += light->stepZ;
    }
}

/* WHAT IT DOES: Has the ground of the stage drawn into a texture for the ripples.
 * HOW: Looks straight down at the place of the scene with one of two matrices, one for each
 *      side the scene is turned to. Asks for part 1 of the stage. A part that would take the
 *      model of actor 4 instead never runs. The first keep kind that is set, 1, is replaced by
 *      4 at once.
 * Entry: the place to look from, with the height in y, and the part of the screen: left, top,
 *        width and height.
 * Exit: nothing; the number of the texture is remembered. */
/* @implements 0x00518267 ff7 TakePhoenixGroundPicture */
void TakePhoenixGroundPicture(PsxShortVector *eye, PsxShortVector *screenPart)
{
    int moveMatrix[16];
    int thisMoveX;
    int thisMoveY;
    int moveZNow;
    int actor;
    int boneMatrixBuffer[8];
    int stageModel;
    PictureCopyRequest *theCopy;
    PsxTurnMatrix *viewMatrix;
    int unused;

    if (!phoenixSceneTurnY) {
        phoenixGroundViewX = -eye->x - phoenixSceneX;
        phoenixGroundViewY = -eye->z - phoenixSceneZ;
        phoenixGroundViewZ = eye->y;
        viewMatrix = (PsxTurnMatrix *)phoenixGroundView;
    } else {
        phoenixTurnedGroundViewX = eye->x - phoenixSceneX;
        phoenixTurnedGroundViewY = eye->z - phoenixSceneZ;
        phoenixTurnedGroundViewZ = eye->y;
        viewMatrix = (PsxTurnMatrix *)phoenixTurnedGroundView;
    }
    PsxSetRotMatrix(viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    if (battleResources && *(int *)battleResources) {
        stageModel = *(int *)battleResources;
        theCopy = TakeEffectTexture();
        if (theCopy) {
            theCopy->source = 1;
            theCopy->model = GetStagePart(1, stageModel);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)theCopy + 136));
            if (0) {
                actor = 4;
                theCopy->source = 2;
                theCopy->animationFrame = battleActorStates[actor].animationFrame;
                theCopy->animation = *(int *)((char *)*(int *)((char *)battleActorStates[actor].model + 12) + battleActorStates[actor].animationIndex * 4);
                theCopy->skeleton = *(int *)((char *)battleActorStates[actor].model + 4);
                GetActorBoneMatrix(actor, battleActorStates[actor].centerPart, (PsxTurnMatrix *)boneMatrixBuffer);
                thisMoveX = 0;
                thisMoveY = 0x441c4000;
                moveZNow = 0x44ea6000;
                MakeMoveMatrix((MoveVector *)&thisMoveX, (Matrix4 *)moveMatrix);
                *(Block64 *)((char *)theCopy + 136) = *(Block64 *)moveMatrix;
            }
            theCopy->colourKeyOn = 0;
            theCopy->textureKind = 12;
            theCopy->blendKind = 1;
            theCopy->blendKind = 4;
            theCopy->left = screenPart->x;
            theCopy->top = screenPart->y;
            theCopy->width = screenPart->z;
            theCopy->height = screenPart->height;
            theCopy->stepX = 1;
            theCopy->stepY = 1;
            phoenixGroundPicture = theCopy->slot;
        }
    }
}

/* WHAT IT DOES: Builds the round piece of ground that ripples when the light lands.
 * HOW: 32 rings of 16 faces. Every face gets the addresses of its corners and a finished packet
 *      with a place in the picture of the ground: the picture is 192 wide with its middle at
 *      96, and each ring is three texels, 72 units, wide. The last ring is one texel short to
 *      stay inside the picture. The points lie flat.
 * Entry: nothing.
 * Exit: nothing; faces and points are filled in. */
/* @implements 0x005184E1 ff7 BuildPhoenixGround */
void BuildPhoenixGround(void)
{
    int nextAngle;
    int theCopy;
    int angle;
    int column;
    PhoenixGroundFace *face;
    int ring;
    int thisOuterRadius;
    int thisRadius;

    for (ring = 0; ring < 32; ring++) {
        thisRadius = ring * 3;
        thisOuterRadius = thisRadius + 3 < 96 ? thisRadius + 3 : 95;
        for (column = 0; column < 16; column++) {
            face = (PhoenixGroundFace *)((int)phoenixGroundFaces + ring * 896 + column * 56);
            face->corner0 = (int)&phoenixGroundPoints[0].firstX + ring * 128 + column * 8;
            face->corner1 = (int)&phoenixGroundPoints[0].firstX + ring * 128 + (column + 1) % 16 * 8;
            face->corner2 = (int)&phoenixGroundPoints[0].firstX + (ring + 1) * 128 + column * 8;
            face->corner3 = (int)&phoenixGroundPoints[0].firstX + (ring + 1) * 128 + (column + 1) % 16 * 8;
            angle = (column << 12) / 16;
            nextAngle = (column + 1 << 12) / 16;
            for (theCopy = 0; theCopy < 1; theCopy++) {
                *(int *)((char *)face + theCopy * 40 + 16) = 0x9000000;
                *(int *)((char *)face + theCopy * 40 + 20) = 0x2c808080;
                *(u8 *)((char *)face + theCopy * 40 + 28) = (thisRadius * PsxSin(angle) >> 12) + 96;
                *(u8 *)((char *)face + theCopy * 40 + 29) = (thisRadius * PsxCos(angle) >> 12) + 96;
                *(u8 *)((char *)face + theCopy * 40 + 36) = (thisRadius * PsxSin(nextAngle) >> 12) + 96;
                *(u8 *)((char *)face + theCopy * 40 + 37) = (thisRadius * PsxCos(nextAngle) >> 12) + 96;
                *(u8 *)((char *)face + theCopy * 40 + 44) = (thisOuterRadius * PsxSin(angle) >> 12) + 96;
                *(u8 *)((char *)face + theCopy * 40 + 45) = (thisOuterRadius * PsxCos(angle) >> 12) + 96;
                *(u8 *)((char *)face + theCopy * 40 + 52) = (thisOuterRadius * PsxSin(nextAngle) >> 12) + 96;
                *(u8 *)((char *)face + theCopy * 40 + 53) = (thisOuterRadius * PsxCos(nextAngle) >> 12) + 96;
                *(s16 *)((char *)face + theCopy * 40 + 38) = 332;
            }
        }
    }
    for (ring = 0; ring < 33; ring++) {
        thisRadius = ring < 32 ? ring * 3 * 24 : 0x8e8;
        for (column = 0; column < 16; column++) {
            angle = (column << 12) / 16;
            *(s16 *)((char *)phoenixGroundPoints + ring * 128 + column * 8) = thisRadius * PsxSin(angle) >> 12;
            *(s16 *)((char *)phoenixGroundPoints + ring * 128 + column * 8 + 2) = 0;
            *(s16 *)((char *)phoenixGroundPoints + ring * 128 + column * 8 + 4) = -thisRadius * PsxCos(angle) >> 12;
        }
    }
}

/* WHAT IT DOES: Draws the piece of ground and lets ripples run over it when the light lands.
 * HOW: Lies flat for 20 frames. For the next 24 the front of the ripples runs outwards two
 *      rings a frame, from 150 high to nothing. One frame more shows nothing, then the task
 *      ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00518863 ff7 RunPhoenixGround */
void RunPhoenixGround(void)
{
    DrawingList *averageDepth;
    int column;
    PhoenixDrawnGroundFace *face;
    int ring;
    int flags;
    EffectTask *oneTask;
    int curFrame;
    int depthCue;

    oneTask = &effectTasks[currentEffectTask];
    curFrame = oneTask->frame;
    if (curFrame < 20) {
    } else {
        curFrame -= 20;
        if (curFrame < 24) {
            SetPhoenixRipples(curFrame * 2, 20, -(curFrame * -150 / 24 + 150));
        } else {
            if (curFrame == 24) {
                oneTask->frame++;
                return;
            }
            oneTask->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)phoenixViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)phoenixViewMatrix);
    phoenixGroundUnused = 0;
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, (int)GetEffectTexture(phoenixGroundPicture));
    for (ring = 0; ring < 32; ring++) {
        for (column = 0; column < 16; column++) {
            face = (PhoenixDrawnGroundFace *)((int)phoenixGroundFaces + ring * 896 + column * 56);
            averageDepth = PsxRotAverage4((QuadCorners *)face->corner0, (SmokeEffectTask *)face->corner1, (TrailEdge *)face->corner2, (SmokeEffectTask *)face->corner3, (int)&depthCue, &flags);
            DrawPsxPrimitive((PsxPacket *)((int)face + 16));
        }
    }
    if (!battlePaused) {
        oneTask->frame++;
    }
}

/* WHAT IT DOES: Sets the height of every ring of the ground for the ripples.
 * HOW: The ring at the front and every eighth one behind it are raised, as far back as the
 *      ripples reach; all others lie flat.
 * Entry: the ring at the front, how many rings the ripples reach back, and the height, negative
 *        for up.
 * Exit: nothing; the points of the ground are set. */
/* @implements 0x005189E4 ff7 SetPhoenixRipples */
void SetPhoenixRipples(int frontRing, int reach, int height)
{
    int column;
    int ring;
    int theRingHeight;

    for (ring = 0; ring < 33; ring++) {
        if (ring <= frontRing && (frontRing - ring < reach && !((frontRing - ring) % 8))) {
            theRingHeight = height;
        } else {
            theRingHeight = 0;
        }
        for (column = 0; column < 16; column++) {
            *(s16 *)((char *)phoenixGroundPoints + ring * 128 + column * 8 + 2) = theRingHeight;
        }
    }
}

/* WHAT IT DOES: Lets Phoenix rise out of the fire.
 * HOW: Moves it from 1000 to 2500 above the ground in 45 frames. Its place in the scene is
 *      turned into a place in the battle every frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the place of the summon is set. */
/* @implements 0x00518A6F ff7 RaisePhoenix */
void RaisePhoenix(void)
{
    EffectTask *task;
    int time;

    task = &effectTasks[currentEffectTask];
    if (!(phoenixRiseWorkReady & 1)) {
        phoenixRiseWorkReady |= 1;
        phoenixRiseWork = GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        time = task->frame;
        if (time < 45) {
            phoenixY = time * -0x5dc / 45 - 1000;
        } else {
            task->state = 0xffff;
        }
        task->frame++;
        PsxSetRotMatrix((PsxTurnMatrix *)phoenixSceneMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)phoenixSceneMatrix);
        PsxRotTrans((EffectScratchVector *)&phoenixX, (EffectScratchWork *)phoenixRiseWork, (int *)((int)phoenixRiseWork + 16));
        summonActorX = phoenixRiseWork->corner0X;
        summonActorY = phoenixRiseWork->corner0Z;
        summonActorZ = phoenixRiseWork->corner1X;
    }
}

/* WHAT IT DOES: Draws the shine behind Phoenix.
 * HOW: Faces the camera 300 above Phoenix's place and 1000 further away. Grows from a half to
 *      one and a half in 60 frames and fades in the last ten.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00518B77 ff7 DrawPhoenixShine */
void DrawPhoenixShine(void)
{
    int notUsed;
    EffectTask *shine;
    int phaseFrame;

    shine = &effectTasks[currentEffectTask];
    if (!(phoenixShineWorkReady & 1)) {
        phoenixShineWorkReady |= 1;
        phoenixShineWork = (PhoenixShineWork *)GetScratchpad(0);
    }
    phaseFrame = shine->frame;
    if (phaseFrame < 50) {
        phoenixShineFade = 0;
    } else {
        phaseFrame -= 50;
        if (phaseFrame < 10) {
            phoenixShineFade = (phaseFrame << 12) / 10;
        } else {
            shine->state = 0xffff;
            return;
        }
    }
    phoenixShineM11 = (shine->frame << 12) / 60 + 0x800;
    phoenixShineM00 = phoenixShineM11;
    PsxSetRotMatrix((PsxTurnMatrix *)phoenixViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)phoenixViewMatrix);
    phoenixShineWork->x = phoenixX;
    phoenixShineWork->y = phoenixY - 300;
    phoenixShineWork->z = phoenixZ;
    PsxRotTrans((EffectScratchVector *)phoenixShineWork, (EffectScratchWork *)((int)phoenixShineWork + 8), (int *)((int)phoenixShineWork + 40));
    PsxVectorNormal((EffectScratchWork *)((int)phoenixShineWork + 8), (EffectScratchWork *)((int)phoenixShineWork + 24));
    phoenixShineX = phoenixShineWork->viewX + (phoenixShineWork->sightX * 1000 >> 12);
    phoenixShineY = phoenixShineWork->viewY + (phoenixShineWork->sightY * 1000 >> 12);
    phoenixShineZ = phoenixShineWork->viewZ + (phoenixShineWork->sightZ * 1000 >> 12);
    PsxSetRotMatrix((PsxTurnMatrix *)&phoenixShineM00);
    PsxSetTransMatrix((PsxMatrixNode *)&phoenixShineM00);
    phoenixShineModel = GetDrawingOfSet(2, phoenixDrawings);
    phoenixPacketPointer = DrawEffectModel((ModelDrawRequest *)&phoenixShineModel, battleOrderingTable + 112, 12, phoenixPacketPointer);
    if (!battlePaused) {
        shine->frame++;
    }
}

/* WHAT IT DOES: Lets 100 small lights burst out of Phoenix.
 * HOW: One task moves them all; each loses a sixteenth of its speed a frame. They grow in five
 *      frames, stay for 20 and get dark in five.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00518D9D ff7 RunPhoenixBurst */
void RunPhoenixBurst(void)
{
    int myShare;
    int index;
    EffectTask *task;
    int phaseFrame;
    int growth;

    task = &effectTasks[currentEffectTask];
    phoenixBurstLightCuts = GetSecondOfSet(6, phoenixDrawings);
    phoenixBurstLightPicture = GetSpriteOfSet(6, phoenixDrawings);
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        myShare = (phaseFrame << 12) / 5;
        growth = myShare;
        phoenixBurstLightColour = 0x2e808080;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 20) {
            growth = 0x1000;
            phoenixBurstLightColour = 0x2e808080;
        } else {
            phaseFrame -= 20;
            if (phaseFrame < 5) {
                myShare = (phaseFrame << 12) / 5;
                growth = 0x1000;
                phoenixBurstLightBlue = (myShare * -128 >> 12) + 128;
                phoenixBurstLightGreen = phoenixBurstLightBlue;
                *(u8 *)&phoenixBurstLightColour = phoenixBurstLightGreen;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    for (index = 0; index < 100; index++) {
        SetPhoenixSpriteMatrix((EffectScratchVector *)((int)phoenixBurstLights + index * 20), phoenixBurstLights[index].size * growth >> 12, 0);
        phoenixPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&phoenixBurstLightCuts, battleOrderingTable + 112, 12, phoenixPacketPointer);
        if (!battlePaused) {
            phoenixBurstLights[index].x += phoenixBurstLights[index].stepX;
            phoenixBurstLights[index].y += phoenixBurstLights[index].stepY;
            phoenixBurstLights[index].z += phoenixBurstLights[index].stepZ;
            phoenixBurstLights[index].stepX = phoenixBurstLights[index].stepX * 0xf00 >> 12;
            phoenixBurstLights[index].stepY = phoenixBurstLights[index].stepY * 0xf00 >> 12;
            phoenixBurstLights[index].stepZ = phoenixBurstLights[index].stepZ * 0xf00 >> 12;
        }
    }
    if (!battlePaused) {
        task->frame++;
    }
}

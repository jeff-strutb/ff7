#include "game.h"

/* WHAT IT DOES: Loads the pictures and sounds of the attack Whirlsand.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two textures of the folder WEAPON/WEAPON2 with keep kind 0: the same picture for two
 *      ways of drawing.
 * Entry: nothing.
 * Exit: the set of the attack is loaded, with its three sound sets. */
/* @implements 0x0044EB80 ff7 LoadWhirlsandEffect */
void LoadWhirlsandEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !whirlsandSet) {
        myDrawingCount = 2;
        drawings = whirlsandFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("WEAPON/WEAPON2", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&whirlsandSet, (void *)resourcePart);
        LoadSoundSets(whirlsandSounds);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Whirlsand of Ruby Weapon.
 * HOW: Sets the turn of the scene and its matrix to 0, loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0044EC21 ff7 StartWhirlsandEffect */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartWhirlsandEffect(int targets, int user)
{
    whirlsandSceneTurnZ = 0;
    whirlsandSceneTurnY = whirlsandSceneTurnZ;
    whirlsandSceneTurnX = whirlsandSceneTurnY;
    memset(&whirlsandSceneMatrix, 0, 30);
    LoadWhirlsandEffect();
    StartWhirlsand(targets, user);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the camera and the main task of Whirlsand.
 * HOW: Puts the middle of the pit on the ground 2000 units toward negative z. A random number
 *      chooses between two ways, but both start the same camera script. The effect takes the
 *      camera.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: the targets are noted. */
/* @implements 0x0044EC70 ff7 StartWhirlsand */
void StartWhirlsand(int targets, int user)
{
    int unused[3];

    whirlsandTargets = targets;
    whirlsandSceneZ = -0x7d0;
    PsxRotMatrixYXZ((EffectScratchVector *)&whirlsandSceneTurnX, (PsxMatrix *)&whirlsandSceneMatrix);
    if (rand() & 0x100) {
        StartWhirlsandCamera((int)whirlsandCameraScript, (int)&whirlsandSceneMatrix, user);
    } else {
        StartWhirlsandCamera((int)whirlsandCameraScript, (int)&whirlsandSceneMatrix, user);
    }
    StartEffectTask((int)RunWhirlsand);
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Starts the task that moves the camera by a script.
 * HOW: The actor is kept in the texturePage of the task; the script uses it where it names no
 *      actor.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x0044ECF0 ff7 StartWhirlsandCamera */
void StartWhirlsandCamera(int scriptArg, int sceneMatrix, int user)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunWhirlsandCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = user;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of
 *      Whirlsand.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there along an ease curve,
 *      6 hangs the point on an actor and a part of its body, 7 lets go of it, 8 sets the
 *      distance of the projection, 9 leaves the camera alone; any other word ends the task.
 *      Then both points move on by a frame. The places are carried through the matrix of the
 *      scene, with the place of the actor added first for a point that hangs on one. Without a
 *      matrix the places are used as they are.
 * Entry: none; reads the running effect task.
 * Exit: cameraEye and cameraTarget are set. */
/* @implements 0x0044ED30 ff7 RunWhirlsandCamera */
void RunWhirlsandCamera(void)
{
    s16 word;
    int curUnused[66];
    int spareWork;
    PsxShortVector *otherEnd;
    int notUsed;
    EffectScratchVector *place;
    int side;
    int projectionFlags;
    ScriptedEffectTask *cameraTask;
    ScratchCorners *thisWide;
    int progress;

    cameraTask = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    place = (EffectScratchVector *)GetScratchpad(0);
    otherEnd = (PsxShortVector *)((int)place + 8);
    thisWide = (ScratchCorners *)((int)otherEnd + 8);
    spareWork = (int)thisWide + 16;
    if (!battlePaused) {
        if (!cameraTask->frame) {
            whirlsandCameraEyeFrames = 0;
            whirlsandCameraTargetFrames = 0;
            whirlsandCameraEyeActor = 0xffff;
            whirlsandCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!whirlsandCameraEyeFrames || !whirlsandCameraTargetFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                whirlsandCameraPoint = (WhirlsandCameraPoint *)&whirlsandCameraEye;
                whirlsandOtherCameraPoint = (WhirlsandCameraPoint *)&whirlsandCameraTarget;
            } else {
                whirlsandCameraPoint = (WhirlsandCameraPoint *)&whirlsandCameraTarget;
                whirlsandOtherCameraPoint = (WhirlsandCameraPoint *)&whirlsandCameraEye;
            }
            whirlsandCameraPoint->command = word & ~0xc0;
            switch ((u32)whirlsandCameraPoint->command) {
            case 0:
                whirlsandCameraPoint->framesLeft = ReadWhirlsandCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                whirlsandCameraPoint->x = *cameraTask->script;
                cameraTask->script++;
                whirlsandCameraPoint->y = *cameraTask->script;
                cameraTask->script++;
                whirlsandCameraPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                whirlsandCameraPoint->framesLeft = ReadWhirlsandCameraFrames((int *)((int)cameraTask + 12));
                whirlsandCameraPoint->stepX = (*cameraTask->script - whirlsandCameraPoint->x) / whirlsandCameraPoint->framesLeft;
                cameraTask->script++;
                whirlsandCameraPoint->stepY = (*cameraTask->script - whirlsandCameraPoint->y) / whirlsandCameraPoint->framesLeft;
                cameraTask->script++;
                whirlsandCameraPoint->stepZ = (*cameraTask->script - whirlsandCameraPoint->z) / whirlsandCameraPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = whirlsandOtherCameraPoint->x - whirlsandCameraPoint->x;
                place->y = whirlsandOtherCameraPoint->y - whirlsandCameraPoint->y;
                place->z = whirlsandOtherCameraPoint->z - whirlsandCameraPoint->z;
                whirlsandCameraPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)whirlsandCameraPoint + 24) = *(Block8 *)((char *)whirlsandCameraPoint + 16);
                whirlsandCameraPoint->framesLeft = ReadWhirlsandCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                whirlsandCameraPoint->stepX = (place->x - whirlsandCameraPoint->x) / whirlsandCameraPoint->framesLeft;
                whirlsandCameraPoint->stepY = (place->y - whirlsandCameraPoint->y) / whirlsandCameraPoint->framesLeft;
                whirlsandCameraPoint->stepZ = (place->z - whirlsandCameraPoint->z) / whirlsandCameraPoint->framesLeft;
                switch (whirlsandOtherCameraPoint->command) {
                case 2:
                    otherEnd->x = whirlsandOtherCameraPoint->x + whirlsandOtherCameraPoint->stepX * whirlsandCameraPoint->framesLeft;
                    otherEnd->y = whirlsandOtherCameraPoint->y + whirlsandOtherCameraPoint->stepY * whirlsandCameraPoint->framesLeft;
                    otherEnd->z = whirlsandOtherCameraPoint->z + whirlsandOtherCameraPoint->stepZ * whirlsandCameraPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = whirlsandOtherCameraPoint->x;
                    otherEnd->y = whirlsandOtherCameraPoint->y;
                    otherEnd->z = whirlsandOtherCameraPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                whirlsandCameraPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - whirlsandCameraPoint->progress) / whirlsandCameraPoint->framesLeft;
                break;
            case 4:
                whirlsandCameraPoint->framesLeft = ReadWhirlsandCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - whirlsandCameraPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - whirlsandCameraPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - whirlsandCameraPoint->z;
                cameraTask->script++;
                whirlsandCameraPoint->baseX = (place->x - whirlsandCameraPoint->stepX * whirlsandCameraPoint->framesLeft) * 2 / (whirlsandCameraPoint->framesLeft * whirlsandCameraPoint->framesLeft);
                whirlsandCameraPoint->baseY = (place->y - whirlsandCameraPoint->stepY * whirlsandCameraPoint->framesLeft) * 2 / (whirlsandCameraPoint->framesLeft * whirlsandCameraPoint->framesLeft);
                whirlsandCameraPoint->baseZ = (place->z - whirlsandCameraPoint->stepZ * whirlsandCameraPoint->framesLeft) * 2 / (whirlsandCameraPoint->framesLeft * whirlsandCameraPoint->framesLeft);
                break;
            case 5:
                whirlsandCameraPoint->framesLeft = ReadWhirlsandCameraFrames((int *)((int)cameraTask + 12));
                whirlsandCameraPoint->easeCurve = *cameraTask->script;
                cameraTask->script++;
                whirlsandCameraPoint->progress = 0;
                whirlsandCameraPoint->progressStep = 0x1000 / whirlsandCameraPoint->framesLeft;
                whirlsandCameraPoint->baseX = whirlsandCameraPoint->x;
                whirlsandCameraPoint->baseY = whirlsandCameraPoint->y;
                whirlsandCameraPoint->baseZ = whirlsandCameraPoint->z;
                whirlsandCameraPoint->stepX = *cameraTask->script - whirlsandCameraPoint->x;
                cameraTask->script++;
                whirlsandCameraPoint->stepY = *cameraTask->script - whirlsandCameraPoint->y;
                cameraTask->script++;
                whirlsandCameraPoint->stepZ = *cameraTask->script - whirlsandCameraPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(whirlsandCameraPoint->actor = *cameraTask->script++)) {
                    whirlsandCameraPoint->actor = cameraTask->actorOrPage;
                }
                whirlsandCameraPoint->bone = *cameraTask->script;
                cameraTask->script++;
                GetWhirlsandActorPlace(whirlsandCameraPoint->actor, whirlsandCameraPoint->bone, (WhirlsandSceneMatrix *)cameraTask->parentMatrix, place);
                whirlsandCameraPoint->x -= place->x;
                whirlsandCameraPoint->y -= place->y;
                whirlsandCameraPoint->z -= place->z;
                break;
            case 7:
                GetWhirlsandActorPlace(whirlsandCameraPoint->actor, whirlsandCameraPoint->bone, (WhirlsandSceneMatrix *)cameraTask->parentMatrix, place);
                whirlsandCameraPoint->x += place->x;
                whirlsandCameraPoint->y += place->y;
                whirlsandCameraPoint->z += place->z;
                whirlsandCameraPoint->actor = 0xffff;
                break;
            case 9:
                whirlsandCameraPoint->framesLeft = ReadWhirlsandCameraFrames((int *)((int)cameraTask + 12));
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
        whirlsandCameraPoint = (WhirlsandCameraPoint *)&whirlsandCameraEye;
        whirlsandOtherCameraPoint = (WhirlsandCameraPoint *)&whirlsandCameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)whirlsandCameraPoint->command) {
            case 0:
                break;
            case 4:
                whirlsandCameraPoint->stepX += whirlsandCameraPoint->baseX;
                whirlsandCameraPoint->stepY += whirlsandCameraPoint->baseY;
                whirlsandCameraPoint->stepZ += whirlsandCameraPoint->baseZ;
            case 2:
                whirlsandCameraPoint->x += whirlsandCameraPoint->stepX;
                whirlsandCameraPoint->y += whirlsandCameraPoint->stepY;
                whirlsandCameraPoint->z += whirlsandCameraPoint->stepZ;
                break;
            case 3:
                whirlsandCameraPoint->baseX += whirlsandCameraPoint->stepX;
                whirlsandCameraPoint->baseY += whirlsandCameraPoint->stepY;
                whirlsandCameraPoint->baseZ += whirlsandCameraPoint->stepZ;
                whirlsandCameraPoint->progress += whirlsandCameraPoint->progressStep;
                *(int *)thisWide = whirlsandOtherCameraPoint->x - whirlsandCameraPoint->baseX;
                *(int *)((char *)thisWide + 4) = whirlsandOtherCameraPoint->y - whirlsandCameraPoint->baseY;
                *(int *)((char *)thisWide + 8) = whirlsandOtherCameraPoint->z - whirlsandCameraPoint->baseZ;
                PsxVectorNormalS((EffectScratchWork *)thisWide, place);
                whirlsandCameraPoint->x = whirlsandOtherCameraPoint->x - (place->x * whirlsandCameraPoint->progress >> 12);
                whirlsandCameraPoint->y = whirlsandOtherCameraPoint->y - (place->y * whirlsandCameraPoint->progress >> 12);
                whirlsandCameraPoint->z = whirlsandOtherCameraPoint->z - (place->z * whirlsandCameraPoint->progress >> 12);
                break;
            case 5:
                whirlsandCameraPoint->progress += whirlsandCameraPoint->progressStep;
                progress = whirlsandCameraPoint->progress;
                progress = EaseWhirlsandShare(progress, whirlsandCameraPoint->easeCurve);
                whirlsandCameraPoint->x = whirlsandCameraPoint->baseX + (whirlsandCameraPoint->stepX * progress >> 12);
                whirlsandCameraPoint->y = whirlsandCameraPoint->baseY + (whirlsandCameraPoint->stepY * progress >> 12);
                whirlsandCameraPoint->z = whirlsandCameraPoint->baseZ + (whirlsandCameraPoint->stepZ * progress >> 12);
            }
            whirlsandCameraPoint->framesLeft--;
            whirlsandCameraPoint = (WhirlsandCameraPoint *)&whirlsandCameraTarget;
            whirlsandOtherCameraPoint = (WhirlsandCameraPoint *)&whirlsandCameraEye;
        }
    }
    if (cameraTask->parentMatrix) {
        if (whirlsandCameraEye != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (whirlsandCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&whirlsandCameraEyeX, (EffectScratchWork *)thisWide, &projectionFlags);
            } else {
                GetWhirlsandActorPlace(whirlsandCameraEyeActor, whirlsandCameraEyePart, (WhirlsandSceneMatrix *)cameraTask->parentMatrix, place);
                place->x += whirlsandCameraEyeX;
                place->y += whirlsandCameraEyeY;
                place->z += whirlsandCameraEyeZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(place, (EffectScratchWork *)thisWide, &projectionFlags);
            }
            cameraEyeX = thisWide->corner0X;
            cameraEyeY = thisWide->corner0Z;
            cameraEyeZ = thisWide->corner1X;
        }
        if (whirlsandCameraTarget != 9) {
            if (whirlsandCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&whirlsandCameraTargetX, (EffectScratchWork *)thisWide, &projectionFlags);
            } else {
                GetWhirlsandActorPlace(whirlsandCameraTargetActor, whirlsandCameraTargetPart, (WhirlsandSceneMatrix *)cameraTask->parentMatrix, place);
                place->x += whirlsandCameraTargetX;
                place->y += whirlsandCameraTargetY;
                place->z += whirlsandCameraTargetZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(place, (EffectScratchWork *)thisWide, &projectionFlags);
            }
            cameraTargetX = thisWide->corner0X;
            cameraTargetY = thisWide->corner0Z;
            cameraTargetZ = thisWide->corner1X;
        }
    } else {
        if (whirlsandCameraEye != 9) {
            *(int *)&cameraEyeX = whirlsandCameraEyeX;
            *(int *)&cameraEyeZ = whirlsandCameraEyeZ;
        }
        if (whirlsandCameraTarget != 9) {
            *(int *)&cameraTargetX = whirlsandCameraTargetX;
            *(int *)&cameraTargetZ = whirlsandCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; the table is
 *      not filled here.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x0044FCE2 ff7 ReadWhirlsandCameraFrames */
s16 ReadWhirlsandCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = whirlsandCameraFrames[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even share of 0 to 0x1000 into one that speeds up or slows down.
 * HOW: The high byte of the curve says how often a quarter of a sine wave is put on it:
 *      positive slows down at the end, negative is done from the other end and slows down at
 *      the start. The low byte mixes the bent share with the even one, in 256ths. A curve of 0
 *      changes nothing.
 * Entry: the share and the curve.
 * Exit: the bent share. */
/* @implements 0x0044FD1C ff7 EaseWhirlsandShare */
int EaseWhirlsandShare(int progress, int curve)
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
    } else if (curve < 0) {
        curve = -curve;
        thePasses = curve >> 8;
        progress = 0x1000 - progress;
        for (pass = 0; pass < thePasses; pass++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    } else {
        return progress;
    }
    thePasses = (curve & 0xff) + 1;
    progress = progress * thePasses + evenProgress * (256 - thePasses) >> 8;
    return progress;
}

/* WHAT IT DOES: Gives the place of an actor or of one of its body parts as the scene sees it.
 * HOW: With the part -1 it is the place of the actor itself. The shift of the scene is taken
 *      away and the turn is undone.
 * Entry: the actor, the part or -1, the matrix of the scene and the vector to fill.
 * Exit: nothing; the vector holds the place in the scene. */
/* @implements 0x0044FE08 ff7 GetWhirlsandActorPlace */
void GetWhirlsandActorPlace(int actor, int part, WhirlsandSceneMatrix *sceneMatrix, EffectScratchVector *result)
{
    int turnBack[8];

    if (part != -1) {
        GetActorBonePosition(actor, part, (PointWork *)result);
    } else {
        result->x = battleActorStates[actor].x;
        result->y = battleActorStates[actor].y;
        result->z = battleActorStates[actor].z;
    }
    result->x -= sceneMatrix->shiftX;
    result->y -= sceneMatrix->shiftY;
    result->z -= sceneMatrix->shiftZ;
    PsxTransposeMatrix((int)sceneMatrix, (PsxTurnMatrix *)turnBack);
    PsxApplyMatrixSV((PsxMatrix *)turnBack, result, (PointWork *)result);
}

/* WHAT IT DOES: Runs Whirlsand and cleans up after it.
 * HOW: Each frame joins the matrix of the scene to that of the camera. After 5 frames it starts
 *      the tasks for the pit, the sand in it, the ground around it, the three party members and
 *      the grains, and plays the sound. After 120 more frames it gives the camera back, frees
 *      the picture of the ground and the three sounds, and ends. Halts while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044FED3 ff7 RunWhirlsand */
void RunWhirlsand(void)
{
    int curUnused;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&whirlsandSceneMatrix, (PsxMatrixNode *)whirlsandViewMatrix);
    if (battlePaused) {
    } else {
        frames = task->frame;
        if (frames < 5) {
        } else {
            frames -= 5;
            if (frames < 30) {
                if (!frames) {
                    StartEffectTask((int)RunWhirlsandPit);
                    StartEffectTask((int)RunWhirlsandSand);
                    StartEffectTask((int)RunWhirlsandGround);
                    ForEachTarget(7, 0, 0, (int)StartWhirlsandActor);
                    StartEffectTask((int)StartWhirlsandGrains);
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                frames -= 30;
                if (frames < 60) {
                } else {
                    frames -= 60;
                    if (frames < 30) {
                    } else {
                        cinematicEffectActive = 0;
                        task->state = 0xffff;
                        if (whirlsandGroundTexture >= 0) {
                            ReleaseEffectTexture(whirlsandGroundTexture);
                            whirlsandGroundTexture = -1;
                        }
                        UnloadSoundEffect(261, 15);
                        UnloadSoundEffect(383, 15);
                        UnloadSoundEffect(638, 15);
                    }
                }
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Opens the pit in the ground, keeps it open and closes it.
 * HOW: On the first frame it takes the picture of the ground and builds the mesh. For 30 frames
 *      the pit gets wider and deeper, down to 1000 units, and its middle gets darker, from 128
 *      to 48; the depth follows an ease curve. It stays for 60 frames and goes back in 30.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0045002D ff7 RunWhirlsandPit */
void RunWhirlsandPit(void)
{
    int outerBrightness;
    int notUsed[2];
    int thisProgress;
    int middleLight;
    EffectTask *pit;
    int frames;

    pit = &effectTasks[currentEffectTask];
    if (!(whirlsandPitWorkReady & 1)) {
        whirlsandPitWorkReady |= 1;
        whirlsandPitWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (!pit->frame) {
        TakeWhirlsandGround();
        BuildWhirlsandPit();
        pit->frame++;
    } else {
        frames = pit->frame;
        if (frames < 30) {
            thisProgress = (frames << 12) / 30;
            whirlsandPitWidth = thisProgress;
            thisProgress = EaseWhirlsandShare(thisProgress, 0x3ff);
            outerBrightness = (0 * frames >> 12) + 128;
            middleLight = (thisProgress * -80 >> 12) + 128;
            SetWhirlsandPit(thisProgress * 1000 >> 12, middleLight, outerBrightness);
        } else {
            frames -= 30;
            if (frames < 60) {
                whirlsandPitWidth = 0x1000;
            } else {
                frames -= 60;
                if (frames < 30) {
                    thisProgress = (30 - frames << 12) / 30;
                    whirlsandPitWidth = thisProgress;
                    thisProgress = EaseWhirlsandShare(thisProgress, 0);
                    outerBrightness = (0 * frames >> 12) + 128;
                    middleLight = (thisProgress * -80 >> 12) + 128;
                    SetWhirlsandPit(thisProgress * 1000 >> 12, middleLight, outerBrightness);
                } else {
                    pit->state = 0xffff;
                    return;
                }
            }
        }
        if (!battlePaused) {
            pit->frame++;
        }
    }
}

/* WHAT IT DOES: Asks for the picture of the ground that is put on the pit.
 * HOW: The ground is seen straight from above, with the middle of the pit in the middle. The
 *      picture is 128 by 255 in resolution mode 2 and 64 by 128 otherwise. When the scene is
 *      turned round, the shift is turned round too; here it never is.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004501E6 ff7 TakeWhirlsandGround */
void TakeWhirlsandGround(void)
{
    int viewMatrix[8];

    if (battleResolutionMode == 2) {
        whirlsandGroundLeft = battleViewX;
        whirlsandGroundTop = battleViewY;
        whirlsandGroundWidth = 128;
        whirlsandGroundHeight = 255;
    } else {
        whirlsandGroundLeft = battleViewX;
        whirlsandGroundTop = battleViewY;
        whirlsandGroundWidth = 64;
        whirlsandGroundHeight = 128;
    }
    whirlsandGroundMatrixLast = whirlsandSceneMatrix;
    whirlsandGroundMatrix = whirlsandGroundMatrixLast;
    if (whirlsandSceneTurnY) {
        whirlsandGroundShiftZ = whirlsandSceneZ;
    } else {
        whirlsandGroundShiftZ = -whirlsandSceneZ;
    }
    PsxCompMatrix((PsxMatrix *)whirlsandTopView, (char *)&whirlsandGroundMatrix, (PsxMatrixNode *)viewMatrix);
    TakeWhirlsandGroundPicture((PsxTurnMatrix *)viewMatrix, (PsxShortVector *)&whirlsandGroundLeft);
}

/* WHAT IT DOES: Has the ground of the stage drawn into a texture.
 * HOW: Asks for part 1 of the stage. The first keep kind that is set, 1, is replaced by 4 at
 *      once. Nothing happens when the stage is not loaded.
 * Entry: the matrix to look with and the part of the screen: left, top, width and height.
 * Exit: nothing; the number of the texture is remembered. */
/* @implements 0x004502BD ff7 TakeWhirlsandGroundPicture */
void TakeWhirlsandGroundPicture(PsxTurnMatrix *viewMatrix, PsxShortVector *screenPart)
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
            copy->blendKind = 1;
            copy->blendKind = 4;
            copy->left = screenPart->x;
            copy->top = screenPart->y;
            copy->width = screenPart->z;
            copy->height = screenPart->height;
            copy->stepX = 1;
            copy->stepY = 1;
            whirlsandGroundTexture = copy->slot;
        }
    }
}

/* WHAT IT DOES: Builds the mesh of the pit: 16 rings of 16 pieces.
 * HOW: Each piece keeps the addresses of its four points and two primitives. The first is for
 *      the picture of the ground, whose texture places are set when it is drawn. The second is
 *      for the picture of the sand; its texture places lie on a circle around 128 that grows by
 *      eight with each ring. The points stand on 17 flat circles, 256 units apart, and each
 *      ring gets its colour.
 * Entry: nothing.
 * Exit: the mesh is filled and the width of the pit is 0. */
/* @implements 0x004503E6 ff7 BuildWhirlsandPit */
void BuildWhirlsandPit(void)
{
    int nextAngle;
    int packetSet;
    int angle;
    int column;
    WhirlsandPiece *piece;
    int ring;
    int thisOuterRadius;
    int thisRadius;

    for (ring = 0; ring < 16; ring++) {
        thisRadius = ring * 4;
        thisOuterRadius = thisRadius + 4 < 64 ? thisRadius + 4 : 63;
        for (column = 0; column < 16; column++) {
            piece = (WhirlsandPiece *)((int)whirlsandMesh + 0x880 + ring * 0x1480 + column * 328);
            piece->innerPoint = (int)whirlsandMesh + ring * 128 + column * 8;
            piece->innerNextPoint = (int)whirlsandMesh + ring * 128 + (column + 1) % 16 * 8;
            piece->outerPoint = (int)whirlsandMesh + (ring + 1) * 128 + column * 8;
            piece->outerNextPoint = (int)whirlsandMesh + (ring + 1) * 128 + (column + 1) % 16 * 8;
            angle = (column << 12) / 16;
            nextAngle = (column + 1 << 12) / 16;
            for (packetSet = 0; packetSet < 1; packetSet++) {
                *(int *)((char *)piece + packetSet * 52 + 16) = 0xc000000;
                *(s16 *)((char *)piece + packetSet * 52 + 42) = 302;
            }
            for (packetSet = 0; packetSet < 1; packetSet++) {
                *(int *)((char *)piece + packetSet * 52 + 120) = 0xc000000;
                *(u8 *)((char *)piece + packetSet * 52 + 132) = (thisRadius * PsxSin(angle) >> 11) + 128;
                *(u8 *)((char *)piece + packetSet * 52 + 133) = (thisRadius * PsxCos(angle) >> 11) + 128;
                *(u8 *)((char *)piece + packetSet * 52 + 144) = (thisRadius * PsxSin(nextAngle) >> 11) + 128;
                *(u8 *)((char *)piece + packetSet * 52 + 145) = (thisRadius * PsxCos(nextAngle) >> 11) + 128;
                *(u8 *)((char *)piece + packetSet * 52 + 156) = (thisOuterRadius * PsxSin(angle) >> 11) + 128;
                *(u8 *)((char *)piece + packetSet * 52 + 157) = (thisOuterRadius * PsxCos(angle) >> 11) + 128;
                *(u8 *)((char *)piece + packetSet * 52 + 168) = (thisOuterRadius * PsxSin(nextAngle) >> 11) + 128;
                *(u8 *)((char *)piece + packetSet * 52 + 169) = (thisOuterRadius * PsxCos(nextAngle) >> 11) + 128;
                *(s16 *)((char *)piece + packetSet * 52 + 146) = 172;
                *(s16 *)((char *)piece + packetSet * 52 + 134) = 0x3ff0;
            }
        }
    }
    for (ring = 0; ring < 17; ring++) {
        thisRadius = ring < 16 ? ring * 4 * 64 : 0xfc0;
        for (column = 0; column < 16; column++) {
            angle = (column << 12) / 16;
            *(s16 *)((char *)whirlsandMesh + ring * 128 + column * 8) = thisRadius * PsxSin(angle) >> 12;
            *(s16 *)((char *)whirlsandMesh + ring * 128 + column * 8 + 2) = 0;
            *(s16 *)((char *)whirlsandMesh + ring * 128 + column * 8 + 4) = -thisRadius * PsxCos(angle) >> 12;
        }
        *(int *)((char *)whirlsandMesh + ring * 4 + 0x15080) = 0x3c808080;
    }
    whirlsandPitWidth = 0;
}

/* WHAT IT DOES: Sets the depth and the colours of the pit.
 * HOW: The middle is deepest; the way up to the edge is bent by a sine put on three times. The
 *      brightness goes from the first value to the second with the ring and with the depth, of
 *      which 1000 counts as full. The last ring of points is not changed.
 * Entry: the depth of the middle, the brightness in the middle and at the edge.
 * Exit: nothing; points and colours are set. */
/* @implements 0x00450821 ff7 SetWhirlsandPit */
void SetWhirlsandPit(int depth, int innerBrightness, int outerBrightness)
{
    int share;
    int column;
    int ring;
    int theDepthShare;
    int brightnessNow;

    theDepthShare = (depth << 12) / 1000;
    for (ring = 0; ring < 16; ring++) {
        share = (ring << 12) / 15;
        share = EaseWhirlsandShare(share, -0x3ff);
        for (column = 0; column < 16; column++) {
            *(s16 *)((char *)whirlsandMesh + ring * 128 + column * 8 + 2) = depth * (0x1000 - share) >> 12;
        }
        brightnessNow = innerBrightness + ((outerBrightness - innerBrightness) * (theDepthShare * share >> 12) >> 12);
        *(int *)((char *)whirlsandMesh + ring * 4 + 0x15080) = brightnessNow | 0x3c000000 | brightnessNow * 256 | brightnessNow << 16;
    }
}

/* WHAT IT DOES: Draws the pit with the picture of the ground for 120 frames.
 * HOW: Hands the matrix of the scene as the camera sees it to the routine that draws. Nothing
 *      moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00450909 ff7 RunWhirlsandGround */
void RunWhirlsandGround(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (task->frame < 120) {
        DrawWhirlsandGround((int)whirlsandViewMatrix);
    } else {
        task->state = 0xffff;
        return;
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the pit with the picture of the ground.
 * HOW: The matrix is copied and stretched by the width of the pit in all directions. Each piece
 *      is projected, takes its texture place from its place on the ground and the width of the
 *      pit, and the colours of its ring. Outside of resolution mode 2 the texture place is
 *      halved.
 * Entry: the matrix of the scene as the camera sees it.
 * Exit: nothing. */
/* @implements 0x00450966 ff7 DrawWhirlsandGround */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawWhirlsandGround(int viewMatrix)
{
    int nextAngle;
    int angle;
    int column;
    WhirlsandGroundPiece *piece;
    int ring;
    int thisOuterRadius;
    int thisRadius;

    if (!(whirlsandGroundWorkReady & 1)) {
        whirlsandGroundWorkReady |= 1;
        whirlsandGroundWork = (EffectScratchWork *)GetScratchpad(0);
    }
    whirlsandGroundWork->stretchZ = whirlsandPitWidth;
    whirlsandGroundWork->stretchY = whirlsandPitWidth;
    whirlsandGroundWork->stretchX = whirlsandPitWidth;
    *(Block30 *)((int)whirlsandGroundWork + 36) = *(Block30 *)viewMatrix;
    PsxScaleMatrix((PsxMatrix *)((int)whirlsandGroundWork + 36), (ScaleWork *)((int)whirlsandGroundWork + 66));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)whirlsandGroundWork + 36));
    PsxSetTransMatrix((PsxMatrixNode *)((int)whirlsandGroundWork + 36));
    UpdateGteMatrices();
    for (ring = 0; ring < 16; ring++) {
        thisRadius = ring * 4;
        thisOuterRadius = thisRadius + 4 < 64 ? thisRadius + 4 : 63;
        for (column = 0; column < 16; column++) {
            piece = (WhirlsandGroundPiece *)((int)whirlsandMesh + 0x880 + ring * 0x1480 + column * 328);
            whirlsandGroundWork->secondZ = (int)PsxRotAverage4((QuadCorners *)piece->innerPoint, (SmokeEffectTask *)piece->innerNextPoint, (TrailEdge *)piece->outerPoint, (SmokeEffectTask *)piece->outerNextPoint, (int)whirlsandGroundWork + 28, (int *)((int)whirlsandGroundWork + 32));
            if (!(whirlsandGroundWork->thirdX & 0x60000)) {
                angle = (column << 12) / 16;
                nextAngle = (column + 1 << 12) / 16;
                *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 28) = ((thisRadius * PsxSin(angle) >> 12) * whirlsandPitWidth >> 12) + 64;
                *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 29) = ((thisRadius * PsxCos(angle) >> 11) * whirlsandPitWidth >> 12) + 128;
                *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 40) = ((thisRadius * PsxSin(nextAngle) >> 12) * whirlsandPitWidth >> 12) + 64;
                *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 41) = ((thisRadius * PsxCos(nextAngle) >> 11) * whirlsandPitWidth >> 12) + 128;
                *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 52) = ((thisOuterRadius * PsxSin(angle) >> 12) * whirlsandPitWidth >> 12) + 64;
                *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 53) = ((thisOuterRadius * PsxCos(angle) >> 11) * whirlsandPitWidth >> 12) + 128;
                *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 64) = ((thisOuterRadius * PsxSin(nextAngle) >> 12) * whirlsandPitWidth >> 12) + 64;
                *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 65) = ((thisOuterRadius * PsxCos(nextAngle) >> 11) * whirlsandPitWidth >> 12) + 128;
                if (battleResolutionMode != 2) {
                    *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 28) >>= 1;
                    *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 29) >>= 1;
                    *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 40) >>= 1;
                    *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 41) >>= 1;
                    *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 52) >>= 1;
                    *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 53) >>= 1;
                    *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 64) >>= 1;
                    *(u8 *)((char *)piece + whirlsandGroundCopy * 52 + 65) >>= 1;
                }
                *(int *)((char *)piece + whirlsandGroundCopy * 52 + 32) = *(int *)((char *)whirlsandMesh + ring * 4 + 0x15080);
                *(int *)((char *)piece + whirlsandGroundCopy * 52 + 20) = *(int *)((char *)piece + whirlsandGroundCopy * 52 + 32);
                *(int *)((char *)piece + whirlsandGroundCopy * 52 + 56) = *(int *)((char *)whirlsandMesh + ring * 4 + 0x15084);
                *(int *)((char *)piece + whirlsandGroundCopy * 52 + 44) = *(int *)((char *)piece + whirlsandGroundCopy * 52 + 56);
                SetPrimitiveSprite(15, 4, (int)GetEffectTexture(whirlsandGroundTexture));
                SetPrimitiveSprite(15, 1, (int)GetEffectTexture(whirlsandGroundTexture));
                DrawPsxPrimitive((PsxPacket *)((int)piece + whirlsandGroundCopy * 52 + 16));
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws two layers of sand that turn in the pit.
 * HOW: They are added over 30 frames up to half their light, stay for 60 and fade in 30. One
 *      turns by 256 a frame and the other by 128, also while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00450EB2 ff7 RunWhirlsandSand */
void RunWhirlsandSand(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int spare[2];
    int share;
    int unused[2];
    int thisDarkness;
    EffectTask *thisRunning;
    int frames;

    thisRunning = &effectTasks[currentEffectTask];
    frames = thisRunning->frame;
    if (frames < 30) {
        share = (frames << 12) / 30;
        thisDarkness = 0x1000 - share;
    } else {
        frames -= 30;
        if (frames < 60) {
            thisDarkness = 0;
        } else {
            frames -= 60;
            if (frames < 30) {
                share = (frames << 12) / 30;
                thisDarkness = share;
            } else {
                thisRunning->state = 0xffff;
                return;
            }
        }
    }
    PsxRotMatrix((EffectScratchVector *)whirlsandFastAngles, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeZ + 2) = 0;
    *(int *)((char *)placeXY + 6) = *(int *)((char *)placeZ + 2);
    *(int *)((char *)placeXY + 2) = *(int *)((char *)placeXY + 6);
    PsxCompMatrix((PsxMatrix *)whirlsandViewMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    DrawWhirlsandSand((int)matrix, ((thisDarkness - 0x1000) * 0x800 >> 12) + 0x1000);
    whirlsandFastAngleY += 256;
    PsxRotMatrix((EffectScratchVector *)whirlsandSlowAngles, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeZ + 2) = 0;
    *(int *)((char *)placeXY + 6) = *(int *)((char *)placeZ + 2);
    *(int *)((char *)placeXY + 2) = *(int *)((char *)placeXY + 6);
    PsxCompMatrix((PsxMatrix *)whirlsandViewMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    DrawWhirlsandSand((int)matrix, ((thisDarkness - 0x1000) * 0x800 >> 12) + 0x1000);
    whirlsandSlowAngleY += 128;
    if (!battlePaused) {
        thisRunning->frame++;
    }
}

/* WHAT IT DOES: Draws one layer of sand in the pit.
 * HOW: The matrix is copied and stretched by the width of the pit. Each piece is projected, and
 *      the colours of its ring are mixed with black by the strength.
 * Entry: the matrix of the layer, the strength (0x1000 is black).
 * Exit: nothing. */
/* @implements 0x00451041 ff7 DrawWhirlsandSand */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawWhirlsandSand(int viewMatrix, int darkness)
{
    int column;
    WhirlsandSandPiece *piece;
    int ring;

    if (!(whirlsandSandWorkReady & 1)) {
        whirlsandSandWorkReady |= 1;
        whirlsandSandWork = (EffectScratchWork *)GetScratchpad(0);
    }
    whirlsandSandWork->stretchZ = whirlsandPitWidth;
    whirlsandSandWork->stretchY = whirlsandPitWidth;
    whirlsandSandWork->stretchX = whirlsandPitWidth;
    *(Block30 *)((int)whirlsandSandWork + 36) = *(Block30 *)viewMatrix;
    PsxScaleMatrix((PsxMatrix *)((int)whirlsandSandWork + 36), (ScaleWork *)((int)whirlsandSandWork + 66));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)whirlsandSandWork + 36));
    PsxSetTransMatrix((PsxMatrixNode *)((int)whirlsandSandWork + 36));
    UpdateGteMatrices();
    for (ring = 0; ring < 16; ring++) {
        for (column = 0; column < 16; column++) {
            piece = (WhirlsandSandPiece *)((int)whirlsandMesh + 0x880 + ring * 0x1480 + column * 328);
            whirlsandSandWork->secondZ = (int)PsxRotAverage4((QuadCorners *)piece->innerPoint, (SmokeEffectTask *)piece->innerNextPoint, (TrailEdge *)piece->outerPoint, (SmokeEffectTask *)piece->outerNextPoint, (int)whirlsandSandWork + 28, (int *)((int)whirlsandSandWork + 32));
            if (!(whirlsandSandWork->thirdX & 0x60000)) {
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)(ring * 4 + (int)whirlsandMesh + 0x15080), darkness, (ColourBytes *)((int)whirlsandSandWork + 82));
                *(u8 *)((char *)whirlsandSandWork + 85) = 62;
                *(int *)((char *)piece + whirlsandSandCopy * 52 + 136) = whirlsandSandWork->mixedColour;
                *(int *)((char *)piece + whirlsandSandCopy * 52 + 124) = *(int *)((char *)piece + whirlsandSandCopy * 52 + 136);
                PsxDpqColour((ColourBytes *)(ring * 4 + (int)whirlsandMesh + 0x15084), darkness, (ColourBytes *)((int)whirlsandSandWork + 82));
                *(int *)((char *)piece + whirlsandSandCopy * 52 + 160) = whirlsandSandWork->mixedColour;
                *(int *)((char *)piece + whirlsandSandCopy * 52 + 148) = *(int *)((char *)piece + whirlsandSandCopy * 52 + 160);
                SetPrimitiveSprite(15, 4, (int)GetSpriteOfSet(0, whirlsandSet));
                SetPrimitiveSprite(15, 1, (int)GetSpriteOfSet(1, whirlsandSet));
                DrawPsxPrimitive((PsxPacket *)((int)piece + whirlsandSandCopy * 52 + 120));
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts grains of sand that jump out of the pit.
 * HOW: The number rises to three a frame in 30 frames, stays for 60 and falls in 30. Each grain
 *      starts at a random place in the pit, on its surface, with 200 to 299 units a frame
 *      upward. A test of a constant 0 keeps a second, fixed speed in the code. Halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004512F1 ff7 StartWhirlsandGrains */
void StartWhirlsandGrains(void)
{
    int thisSpeed;
    EffectTask *grain;
    int rate;
    int progress;
    EffectTask *taskNow;
    int distance;
    int myFrames;
    int oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    myFrames = taskNow->frame;
    if (myFrames < 30) {
        progress = (myFrames << 12) / 30;
        rate = progress * 768 >> 12;
    } else {
        myFrames -= 30;
        if (myFrames < 60) {
            rate = 768;
        } else {
            myFrames -= 60;
            if (myFrames < 30) {
                progress = (myFrames << 12) / 30;
                rate = (0x1000 - progress) * 768 >> 12;
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
    }
    whirlsandGrainTotal += rate;
    while (rate >= 256) {
        grain = &effectTasks[StartEffectTask((int)DrawWhirlsandGrain)];
        oneAngle = rand() & 0xfff;
        distance = (whirlsandPitWidth << 12 >> 12) * (rand() & 0xfff) >> 12;
        grain->x = PsxSin(oneAngle) * distance >> 12;
        grain->z = PsxCos(oneAngle) * distance >> 12;
        grain->y = GetWhirlsandDepth((WhirlsandPlace *)((int)grain + 4));
        if (0) {
            thisSpeed = 300;
        } else {
            thisSpeed = rand() % 100 + 200;
        }
        grain->stepY = -thisSpeed;
        rate -= 256;
    }
    taskNow->frame++;
}

/* WHAT IT DOES: Tells how deep the pit is at a place on the ground.
 * HOW: The distance from the middle is divided by the width of the pit, which gives the ring
 *      and the part of the way to the next one. The depth is mixed from the two rings. The
 *      place is meant on the stage. The grains hand over a place seen from the middle of the
 *      pit, so for them the depth is that of a place 2000 units further on.
 * Entry: a place on the ground.
 * Exit: the depth along y, 0 outside the pit or with no pit. */
/* @implements 0x004514AF ff7 GetWhirlsandDepth */
int GetWhirlsandDepth(WhirlsandPlace *place)
{
    int theNextDepth;
    int theDepth;
    int offsetZ;
    int part;
    int ringPlace;

    if (!whirlsandPitWidth) {
        return 0;
    }
    offsetZ = place->z - whirlsandSceneZ;
    ringPlace = PsxSquareRoot0(place->x * place->x + offsetZ * offsetZ) / 64;
    ringPlace = (ringPlace << 12) / whirlsandPitWidth;
    if (ringPlace / 4 < 16) {
        theDepth = *(s16 *)((char *)whirlsandMesh + (ringPlace / 4) * 128 + 2);
        theNextDepth = *(s16 *)((char *)whirlsandMesh + (ringPlace / 4 + 1) * 128 + 2);
        part = (ringPlace % 4 << 12) / 4;
        return theDepth + ((theNextDepth - theDepth) * part >> 12);
    }
    return 0;
}

/* WHAT IT DOES: Moves and draws one grain of sand.
 * HOW: A square of 2 by 2 pixels: ten frames in one colour, then five frames blended and
 *      fading. It circles around the middle of the pit by 128 a frame and rises, losing an
 *      eighth of its speed each frame. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00451598 ff7 DrawWhirlsandGrain */
void DrawWhirlsandGrain(void)
{
    PsxQuadShorts *packet;
    int notUsed[2];
    float lastDepth;
    float lastInverse;
    int spareRoom[2];
    int depth1Here;
    int inverseB;
    int fadeUsed;
    int unusedStore[2];
    int depth2Used;
    int inverseC;
    int spare[2];
    int depthAUsed;
    int inverse0Now;
    int unused;
    EffectTask *curGrain;
    int frames;
    int size;

    curGrain = &effectTasks[currentEffectTask];
    if (!(whirlsandGrainWorkReady & 1)) {
        whirlsandGrainWorkReady |= 1;
        whirlsandGrainWork = GetScratchpad(0);
    }
    packet = (PsxQuadShorts *)GetPrimitiveBuffer();
    frames = curGrain->frame;
    if (frames < 10) {
        packet->colour = whirlsandGrainColour;
    } else {
        frames -= 10;
        if (frames < 5) {
            fadeUsed = (frames << 12) / 5;
            PsxDpqColour((ColourBytes *)&whirlsandGrainColour, fadeUsed, (ColourBytes *)((int)packet + 4));
            *(u8 *)((char *)packet + 7) = 42;
        } else {
            curGrain->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)whirlsandViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)whirlsandViewMatrix);
    UpdateGteMatrices();
    whirlsandGrainWork->wideAX = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)curGrain + 4), (ScratchCorners *)((int)packet + 8), (EffectScratchWork *)((int)whirlsandGrainWork + 44), (int *)((int)whirlsandGrainWork + 48));
    if (!(whirlsandGrainWork->wideAZ & 0x60000)) {
        size = 2;
        packet->tag = 0x5000000;
        packet->x1 = packet->x0;
        packet->uv1 = packet->x1 + size;
        packet->uv0 = packet->uv1;
        packet->palette = packet->y0;
        packet->texturePage = packet->palette + size;
        packet->y1 = packet->texturePage;
        lastDepth = PsxGetLastDepth();
        depth1Here = *(int *)&lastDepth;
        depth2Used = depth1Here;
        depthAUsed = depth2Used;
        lastInverse = PsxGetLastInverseW();
        inverseB = *(int *)&lastInverse;
        inverseC = inverseB;
        inverse0Now = inverseC;
        SetPrimitiveCornerDepths(depthAUsed, inverse0Now, depth1Here, inverseB, depth2Used, inverseC, *(int *)&lastDepth, *(int *)&lastInverse);
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused) {
        curGrain->frame++;
        whirlsandGrainWork->corner0X = 0;
        whirlsandGrainWork->corner0Y = 128;
        whirlsandGrainWork->corner0Z = 0;
        PsxRotMatrix((EffectScratchVector *)whirlsandGrainWork, (PsxTurnMatrix *)((int)whirlsandGrainWork + 8));
        whirlsandGrainWork->corner0X = curGrain->x;
        whirlsandGrainWork->corner0Y = curGrain->y + curGrain->stepY;
        whirlsandGrainWork->corner0Z = curGrain->z;
        PsxApplyMatrixSV((PsxMatrix *)((int)whirlsandGrainWork + 8), (EffectScratchVector *)whirlsandGrainWork, (PointWork *)((int)curGrain + 4));
        curGrain->stepY = curGrain->stepY * 0xe00 >> 12;
    }
}

/* WHAT IT DOES: Starts the task that moves one party member on the pit.
 * HOW: Does nothing for one whose display flags lack 0x80 or say halted or hidden. A target is
 *      swallowed; the others only sink with the ground and come up again.
 * Entry: the actor.
 * Exit: the new task holds the actor. */
/* @implements 0x0045185A ff7 StartWhirlsandActor */
void StartWhirlsandActor(int actor)
{
    if (battleActorStates[actor].displayFlags & 0x80 && (!(battleActorStates[actor].displayFlags & 4) && !(battleActorStates[actor].displayFlags & 2))) {
        *(s16 *)(whirlsandTargets & 1 << actor ? StartEffectTask((int)RunWhirlsandVictim) * 32 + (int)&effectTasks[0].state : StartEffectTask((int)RunWhirlsandBystander) * 32 + (int)&effectTasks[0].state) = actor;
    }
}

/* WHAT IT DOES: Lets a party member who is not a target sink with the ground and come up again.
 * HOW: On the first frame it keeps the place and the flags of the actor and takes away the
 *      shadow. For 120 frames the actor stands on the surface of the pit. On the last of them
 *      its height and flags are set back. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0045190B ff7 RunWhirlsandBystander */
void RunWhirlsandBystander(void)
{
    ActorState *actor;
    int unused;
    ShownEffectTask *bystander;
    int frames;

    bystander = (ShownEffectTask *)&effectTasks[currentEffectTask];
    actor = &battleActorStates[bystander->state];
    if (battlePaused) {
    } else if (!bystander->frame) {
        *(Block8 *)((char *)bystander + 4) = *(Block8 *)((char *)actor + 358);
        bystander->valueC = actor->displayFlags;
        actor->displayFlags |= 0x10;
        bystander->frame++;
    } else {
        frames = bystander->frame;
        if (frames < 120) {
            PlaceWhirlsandActor(actor, bystander);
            if (frames == 119) {
                actor->y = bystander->y;
                actor->displayFlags = actor->displayFlags & ~0x14 | bystander->valueC & 0x14;
            }
        } else {
            bystander->state = 0xffff;
            return;
        }
        bystander->frame++;
    }
}

/* WHAT IT DOES: Puts an actor on the surface of the pit and draws its shadow there.
 * HOW: The height is that of the actor at the start and the depth of the pit at its place. An
 *      actor that had no shadow before gets none. The shadow is a flat model, as wide as the
 *      actor asks for, under its first body part. When the actor has no shift for the shadow,
 *      the height it is moved by is used as the shift along x too.
 * Entry: the actor and the task that keeps its first place and flags.
 * Exit: nothing. */
/* @implements 0x00451A12 ff7 PlaceWhirlsandActor */
void PlaceWhirlsandActor(ActorState *actor, ShownEffectTask *task)
{
    if (!(whirlsandShadowWorkReady & 1)) {
        whirlsandShadowWorkReady |= 1;
        whirlsandShadowWork = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battleResources) {
        whirlsandShadowRequest = *(int *)((char *)battleResources + 8);
    } else {
        whirlsandShadowRequest = 0;
    }
    actor->y = task->y + GetWhirlsandDepth((WhirlsandPlace *)((int)actor + 358));
    if (!(task->valueC & 0x10)) {
        whirlsandShadowWork->z = 0;
        whirlsandShadowWork->y = 0;
        whirlsandShadowWork->x = 0;
        PsxRotMatrixYXZ(whirlsandShadowWork, (PsxMatrix *)((int)whirlsandShadowWork + 24));
        if (actor->shadowOffsetZ == -1) {
            whirlsandShadowWork->farMatrixY = -task->y;
            whirlsandShadowWork->farMatrixX = whirlsandShadowWork->farMatrixY;
            whirlsandShadowWork->farMatrixZ = 0;
        } else {
            whirlsandShadowWork->farMatrixX = actor->firstPartX;
            whirlsandShadowWork->farMatrixY = -task->y;
            whirlsandShadowWork->farMatrixZ = actor->firstPartZ + actor->shadowOffsetZ;
        }
        whirlsandShadowWork->scaleX = actor->shadowScaleX;
        whirlsandShadowWork->scaleY = 0;
        whirlsandShadowWork->scaleZ = actor->shadowScaleZ;
        PsxScaleMatrix((PsxMatrix *)((int)whirlsandShadowWork + 24), (ScaleWork *)((int)whirlsandShadowWork + 8));
        PsxCompMatrix((PsxMatrix *)((int)actor + 320), (char *)((int)whirlsandShadowWork + 24), (PsxMatrixNode *)((int)whirlsandShadowWork + 24));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)whirlsandShadowWork + 24));
        PsxSetTransMatrix((PsxMatrixNode *)((int)whirlsandShadowWork + 24));
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&whirlsandShadowRequest, battleOrderingTable + 0x406c, 0, battlePacketPointer);
    }
}

/* WHAT IT DOES: Lets the pit swallow a target.
 * HOW: On the first frame it keeps the place, the turn and the flags of the actor and takes
 *      away the shadow. The actor stands on the surface of the pit. After 15 frames it shows
 *      its hit and is drawn to the middle in 60 frames, first slowly and then faster, on a way
 *      that winds around the middle, while it spins by 256 a frame. The angle of that way is
 *      shared by all targets and never set back to 0. In the next 15 frames the body and the
 *      weapon are blended out. After 90 frames place and turn are set back, and the actor stays
 *      hidden and halted. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00451C14 ff7 RunWhirlsandVictim */
void RunWhirlsandVictim(void)
{
    ActorState *actor;
    WhirlsandWeaponRecord *weapon;
    int progress;
    int thePart;
    int pullHeld;
    ShownEffectTask *victim;
    int frames;

    victim = (ShownEffectTask *)&effectTasks[currentEffectTask];
    actor = &battleActorStates[victim->state];
    weapon = (WhirlsandWeaponRecord *)(victim->state * 64 + (int)actorWeaponRecords);
    if (!(whirlsandVictimWorkReady & 1)) {
        whirlsandVictimWorkReady |= 1;
        whirlsandVictimWork = GetScratchpad(0);
    }
    if (battlePaused) {
    } else if (!victim->frame) {
        *(Block8 *)((char *)victim + 4) = *(Block8 *)((char *)actor + 358);
        *(Block8 *)((char *)victim + 12) = *(Block8 *)((char *)actor + 350);
        victim->valueC = actor->displayFlags;
        actor->displayFlags |= 0x10;
        victim->frame++;
    } else {
        frames = victim->frame;
        if (frames < 90) {
            PlaceWhirlsandActor(actor, victim);
            if (frames < 15) {
            } else {
                frames -= 15;
                if (frames < 60) {
                    if (!frames) {
                        ShowTargetHit(victim->state);
                    }
                    progress = (frames << 12) / 60;
                    pullHeld = EaseWhirlsandShare(progress, -767);
                    whirlsandVictimAngleY += progress * 256 >> 12;
                    PsxRotMatrix((EffectScratchVector *)whirlsandVictimAngles, (PsxTurnMatrix *)((int)whirlsandVictimWork + 16));
                    whirlsandVictimWork->corner0X = victim->x * (0x1000 - pullHeld) >> 12;
                    whirlsandVictimWork->corner0Y = 0;
                    whirlsandVictimWork->corner0Z = (victim->z - whirlsandSceneZ) * (0x1000 - pullHeld) >> 12;
                    PsxApplyMatrixSV((PsxMatrix *)((int)whirlsandVictimWork + 16), (EffectScratchVector *)whirlsandVictimWork, (PointWork *)((int)whirlsandVictimWork + 8));
                    actor->x = whirlsandVictimWork->corner1X;
                    actor->z = whirlsandVictimWork->corner1Z + whirlsandSceneZ;
                    actor->turnY += 256;
                } else {
                    frames -= 60;
                    if (frames < 15) {
                        progress = (frames << 12) / 15;
                        actor->blue = 0;
                        actor->green = 0;
                        actor->red = 0;
                        actor->transparency = progress;
                        for (thePart = 0; thePart < actor->partCount; thePart++) {
                            *(u8 *)((char *)actor + thePart + 63) |= 8;
                        }
                        for (thePart = 0; thePart < weapon->partCount; thePart++) {
                            *(u8 *)((char *)weapon + thePart + 62) |= 8;
                        }
                        actor->turnY += 256;
                    }
                }
            }
        } else {
            *(Block8 *)((char *)actor + 358) = *(Block8 *)((char *)victim + 4);
            *(Block8 *)((char *)actor + 350) = *(Block8 *)((char *)victim + 12);
            actor->displayFlags |= 6;
            victim->state = 0xffff;
            return;
        }
        victim->frame++;
    }
}

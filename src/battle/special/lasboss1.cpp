#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      LASBOSS1, last boss, unless they are there already.
 * HOW: Asks for the 10 files of the folder SPECIAL/LASBOSS1 with keep kind 0. Does nothing
 *      while the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00457A00 ff7 LoadLasboss1Drawings */
void LoadLasboss1Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !lasboss1Set) {
        fileCount = 10;
        drawings = lasboss1Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/LASBOSS1", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&lasboss1Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that gathers light in a ball and shoots
 *      a beam at all targets. The game's name for its files is LASBOSS1, last boss.
 * HOW: Sets the width of the rings and the shaking of the camera, loads the drawings and starts
 *      the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00457A90 ff7 StartLasboss1Effect */
void StartLasboss1Effect(int targets, int attacker)
{
    lasboss1RingWidth = 0x3000;
    lasboss1Shake = 0;
    LoadLasboss1Drawings();
    StartLasboss1Tasks(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of the Lasboss1 attack.
 * HOW: The main task gets the place of the attacker's sixteenth attach part and the middle of
 *      the targets. The camera is moved by a script whose places are turned by a matrix without
 *      a shift. The effect takes the camera for itself.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00457ABC ff7 StartLasboss1Tasks */
void StartLasboss1Tasks(int targets, int attacker)
{
    int started;

    lasboss1Targets = targets;
    GetTargetsCentre(targets, (PointWork *)lasboss1TargetsCentre);
    started = StartEffectTask((int)RunLasboss1) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart15, (PointWork *)(started + 4));
    GetTargetsCentre(lasboss1Targets, (PointWork *)(started + 12));
    lasboss1CameraMatrixY = 0;
    lasboss1CameraMatrixX = lasboss1CameraMatrixY;
    lasboss1CameraMatrixZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)lasboss1CameraTurn, (PsxMatrix *)lasboss1CameraMatrix);
    StartLasboss1Camera((int)lasboss1CameraScript, (int)lasboss1CameraMatrix, attacker);
    StartEffectTask((int)ShakeLasboss1Camera);
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Starts the task that moves the camera by a script.
 * HOW: The number of the actor is kept in the texturePage of the task; the script uses it where
 *      it names no actor.
 * Entry: the script, the matrix the places of the script are seen from, and an actor.
 * Exit: nothing. */
/* @implements 0x00457B90 ff7 StartLasboss1Camera */
void StartLasboss1Camera(int scriptArg, int matrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunLasboss1Camera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)matrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of the
 *      Lasboss1 attack.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there along an ease curve,
 *      6 hangs the point on an actor and a part of its body, 7 lets go of it, 8 sets the
 *      distance of the projection, 9 leaves the camera alone; any other word ends the task.
 *      Then both points move on by a frame. The places are carried through the matrix; a point
 *      that hangs on an actor is only turned by it and then added to the actor's place. Without
 *      a matrix the places are used as they are. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x00457BD0 ff7 RunLasboss1Camera */
void RunLasboss1Camera(void)
{
    s16 word;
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
            lasboss1EyeCommandFrames = 0;
            lasboss1TargetCommandFrames = 0;
            lasboss1CameraEyeActor = 0xffff;
            lasboss1CameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!lasboss1EyeCommandFrames || !lasboss1TargetCommandFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                lasboss1MovingPoint = (Lasboss1CameraPoint *)&lasboss1CameraEye;
                lasboss1OtherPoint = (Lasboss1CameraPoint *)&lasboss1CameraTarget;
            } else {
                lasboss1MovingPoint = (Lasboss1CameraPoint *)&lasboss1CameraTarget;
                lasboss1OtherPoint = (Lasboss1CameraPoint *)&lasboss1CameraEye;
            }
            lasboss1MovingPoint->command = word & ~0xc0;
            switch ((u32)lasboss1MovingPoint->command) {
            case 0:
                lasboss1MovingPoint->framesLeft = ReadLasboss1CameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                lasboss1MovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                lasboss1MovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                lasboss1MovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                lasboss1MovingPoint->framesLeft = ReadLasboss1CameraFrames((int *)((int)cameraTask + 12));
                lasboss1MovingPoint->stepX = (*cameraTask->script - lasboss1MovingPoint->x) / lasboss1MovingPoint->framesLeft;
                cameraTask->script++;
                lasboss1MovingPoint->stepY = (*cameraTask->script - lasboss1MovingPoint->y) / lasboss1MovingPoint->framesLeft;
                cameraTask->script++;
                lasboss1MovingPoint->stepZ = (*cameraTask->script - lasboss1MovingPoint->z) / lasboss1MovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = lasboss1OtherPoint->x - lasboss1MovingPoint->x;
                place->y = lasboss1OtherPoint->y - lasboss1MovingPoint->y;
                place->z = lasboss1OtherPoint->z - lasboss1MovingPoint->z;
                lasboss1MovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)lasboss1MovingPoint + 24) = *(Block8 *)((char *)lasboss1MovingPoint + 16);
                lasboss1MovingPoint->framesLeft = ReadLasboss1CameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                lasboss1MovingPoint->stepX = (place->x - lasboss1MovingPoint->x) / lasboss1MovingPoint->framesLeft;
                lasboss1MovingPoint->stepY = (place->y - lasboss1MovingPoint->y) / lasboss1MovingPoint->framesLeft;
                lasboss1MovingPoint->stepZ = (place->z - lasboss1MovingPoint->z) / lasboss1MovingPoint->framesLeft;
                switch (lasboss1OtherPoint->command) {
                case 2:
                    otherEnd->x = lasboss1OtherPoint->x + lasboss1OtherPoint->stepX * lasboss1OtherPoint->framesLeft;
                    otherEnd->y = lasboss1OtherPoint->y + lasboss1OtherPoint->stepY * lasboss1OtherPoint->framesLeft;
                    otherEnd->z = lasboss1OtherPoint->z + lasboss1OtherPoint->stepZ * lasboss1OtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = lasboss1OtherPoint->x;
                    otherEnd->y = lasboss1OtherPoint->y;
                    otherEnd->z = lasboss1OtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                lasboss1MovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - lasboss1MovingPoint->progress) / lasboss1MovingPoint->framesLeft;
                break;
            case 4:
                lasboss1MovingPoint->framesLeft = ReadLasboss1CameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - lasboss1MovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - lasboss1MovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - lasboss1MovingPoint->z;
                cameraTask->script++;
                lasboss1MovingPoint->baseX = (place->x - lasboss1MovingPoint->stepX * lasboss1MovingPoint->framesLeft) * 2 / (lasboss1MovingPoint->framesLeft * lasboss1MovingPoint->framesLeft);
                lasboss1MovingPoint->baseY = (place->y - lasboss1MovingPoint->stepY * lasboss1MovingPoint->framesLeft) * 2 / (lasboss1MovingPoint->framesLeft * lasboss1MovingPoint->framesLeft);
                lasboss1MovingPoint->baseZ = (place->z - lasboss1MovingPoint->stepZ * lasboss1MovingPoint->framesLeft) * 2 / (lasboss1MovingPoint->framesLeft * lasboss1MovingPoint->framesLeft);
                break;
            case 5:
                lasboss1MovingPoint->framesLeft = ReadLasboss1CameraFrames((int *)((int)cameraTask + 12));
                lasboss1MovingPoint->easeCurve = *cameraTask->script;
                cameraTask->script++;
                lasboss1MovingPoint->progress = 0;
                lasboss1MovingPoint->progressStep = 0x1000 / lasboss1MovingPoint->framesLeft;
                lasboss1MovingPoint->baseX = lasboss1MovingPoint->x;
                lasboss1MovingPoint->baseY = lasboss1MovingPoint->y;
                lasboss1MovingPoint->baseZ = lasboss1MovingPoint->z;
                lasboss1MovingPoint->stepX = *cameraTask->script - lasboss1MovingPoint->x;
                cameraTask->script++;
                lasboss1MovingPoint->stepY = *cameraTask->script - lasboss1MovingPoint->y;
                cameraTask->script++;
                lasboss1MovingPoint->stepZ = *cameraTask->script - lasboss1MovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(lasboss1MovingPoint->actor = *cameraTask->script++)) {
                    lasboss1MovingPoint->actor = cameraTask->actorOrPage;
                }
                lasboss1MovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                lasboss1MovingPoint->actor = 0xffff;
                break;
            case 9:
                lasboss1MovingPoint->framesLeft = ReadLasboss1CameraFrames((int *)((int)cameraTask + 12));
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
        lasboss1MovingPoint = (Lasboss1CameraPoint *)&lasboss1CameraEye;
        lasboss1OtherPoint = (Lasboss1CameraPoint *)&lasboss1CameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)lasboss1MovingPoint->command) {
            case 0:
                break;
            case 4:
                lasboss1MovingPoint->stepX += lasboss1MovingPoint->baseX;
                lasboss1MovingPoint->stepY += lasboss1MovingPoint->baseY;
                lasboss1MovingPoint->stepZ += lasboss1MovingPoint->baseZ;
            case 2:
                lasboss1MovingPoint->x += lasboss1MovingPoint->stepX;
                lasboss1MovingPoint->y += lasboss1MovingPoint->stepY;
                lasboss1MovingPoint->z += lasboss1MovingPoint->stepZ;
                break;
            case 3:
                lasboss1MovingPoint->baseX += lasboss1MovingPoint->stepX;
                lasboss1MovingPoint->baseY += lasboss1MovingPoint->stepY;
                lasboss1MovingPoint->baseZ += lasboss1MovingPoint->stepZ;
                lasboss1MovingPoint->progress += lasboss1MovingPoint->progressStep;
                thisWide->x = lasboss1OtherPoint->x - lasboss1MovingPoint->baseX;
                thisWide->y = lasboss1OtherPoint->y - lasboss1MovingPoint->baseY;
                thisWide->z = lasboss1OtherPoint->z - lasboss1MovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                lasboss1MovingPoint->x = lasboss1OtherPoint->x - (place->x * lasboss1MovingPoint->progress >> 12);
                lasboss1MovingPoint->y = lasboss1OtherPoint->y - (place->y * lasboss1MovingPoint->progress >> 12);
                lasboss1MovingPoint->z = lasboss1OtherPoint->z - (place->z * lasboss1MovingPoint->progress >> 12);
                break;
            case 5:
                lasboss1MovingPoint->progress += lasboss1MovingPoint->progressStep;
                progress = lasboss1MovingPoint->progress;
                progress = EaseLasboss1CameraMove(progress, lasboss1MovingPoint->easeCurve);
                lasboss1MovingPoint->x = lasboss1MovingPoint->baseX + (lasboss1MovingPoint->stepX * progress >> 12);
                lasboss1MovingPoint->y = lasboss1MovingPoint->baseY + (lasboss1MovingPoint->stepY * progress >> 12);
                lasboss1MovingPoint->z = lasboss1MovingPoint->baseZ + (lasboss1MovingPoint->stepZ * progress >> 12);
            }
            lasboss1MovingPoint->framesLeft--;
            lasboss1MovingPoint = (Lasboss1CameraPoint *)&lasboss1CameraTarget;
            lasboss1OtherPoint = (Lasboss1CameraPoint *)&lasboss1CameraEye;
        }
    }
    if (cameraTask->parentMatrix) {
        if (lasboss1CameraEye != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (lasboss1CameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&lasboss1CameraEyeX, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&lasboss1CameraEyeX, thisWide);
                if (lasboss1CameraEyeBone != -1) {
                    GetActorBonePosition(lasboss1CameraEyeActor, lasboss1CameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[lasboss1CameraEyeActor].x;
                    place->y = battleActorStates[lasboss1CameraEyeActor].y;
                    place->z = battleActorStates[lasboss1CameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (lasboss1CameraTarget != 9) {
            if (lasboss1CameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&lasboss1CameraTargetX, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&lasboss1CameraTargetX, thisWide);
                if (lasboss1CameraTargetBone != -1) {
                    GetActorBonePosition(lasboss1CameraTargetActor, lasboss1CameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[lasboss1CameraTargetActor].x;
                    place->y = battleActorStates[lasboss1CameraTargetActor].y;
                    place->z = battleActorStates[lasboss1CameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (lasboss1CameraEye != 9) {
            *(int *)&cameraEyeX = lasboss1CameraEyeX;
            *(int *)&cameraEyeZ = lasboss1CameraEyeZ;
        }
        if (lasboss1CameraTarget != 9) {
            *(int *)&cameraTargetX = lasboss1CameraTargetX;
            *(int *)&cameraTargetZ = lasboss1CameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; the table is
 *      not filled in this file.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x00458AF2 ff7 ReadLasboss1CameraFrames */
s16 ReadLasboss1CameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = lasboss1CameraTimes[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress of 0 to 0x1000 into one that speeds up or slows down.
 * HOW: The high byte of the curve says how often a quarter of a sine wave is put on it:
 *      positive slows down at the end, negative is done from the other end and slows down at
 *      the start. The low byte mixes the bent progress with the even one, in 256ths.
 * Entry: the progress and the curve.
 * Exit: the bent progress. */
/* @implements 0x00458B2C ff7 EaseLasboss1CameraMove */
int EaseLasboss1CameraMove(int progress, int curve)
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

/* WHAT IT DOES: Shakes the camera at the start of the Lasboss1 attack.
 * HOW: The eye and the point it looks at jump up and down together, one unit more each frame.
 *      Ends after 70 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00458C0B ff7 ShakeLasboss1Camera */
void ShakeLasboss1Camera(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame < 70) {
            lasboss1Shake++;
        }
        cameraTargetY += -lasboss1Shake / 2 + task->frame % 2 * lasboss1Shake;
        cameraEyeY += -lasboss1Shake / 2 + task->frame % 2 * lasboss1Shake;
        task->frame++;
        if (task->frame == 70) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Runs the Lasboss1 attack frame by frame.
 * HOW: Frame 0 starts the ball with sound 317. Until frame 69 dust rises at the attacker, one
 *      puff a frame and two from frame 40. Frame 70 lights the screen up and starts the shell
 *      with sounds 386 and 577, frame 110 the beam. Sound 318 comes on frame 130. From then to
 *      frame 189 every tenth frame sends two rings, one bolt comes in every second frame by
 *      chance, and three pieces of debris fly off each frame; from frame 170 new rings get
 *      narrower. All targets are hit on frame 180. After 200 frames sound 0 is sent, the camera
 *      is given back and the task ends. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00458CF6 ff7 RunLasboss1 */
void RunLasboss1(void)
{
    MovingEffectTask *child;
    s16 i;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!effect->frame) {
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Orb)];
        child->x = effect->x;
        child->y = effect->y;
        child->z = effect->z;
        child->valueD = 0;
        RunSoundCommand(40, 64, 317, 0, 0, 0, 0, 0, 0);
    }
    if (effect->frame < 70) {
        if (effect->frame < 40) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Dust)];
            child->x = effect->x;
            child->y = 0xfe70;
            child->z = effect->z;
            child->stepY = 0xffce;
            child->valueC = rand() % 0x800 - 0x400;
            child->valueD = rand() % 1000 + 500;
            child->stepD = 0x3000;
        } else {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Dust)];
                child->x = effect->x;
                child->y = 0xfe70;
                child->z = effect->z;
                child->stepY = 0xffce;
                child->valueC = rand() % 0x800 - 0x400;
                child->valueD = rand() % 0xbb8 + 1000;
                child->stepD = 0x4000;
            }
        }
    }
    if (effect->frame == 70) {
        StartEffectTask((int)FlashLasboss1Screen);
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Shell)];
        child->x = effect->x;
        child->y = effect->y;
        child->z = effect->z;
        RunSoundCommand(40, 64, 386, 0, 0, 0, 0, 0, 0);
        RunSoundCommand(41, 64, 577, 0, 0, 0, 0, 0, 0);
    }
    if (effect->frame == 110) {
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Beam)];
        child->x = effect->x;
        child->y = effect->y;
        child->z = effect->z;
    }
    if (effect->frame == 130) {
        RunSoundCommand(42, 64, 318, 0, 0, 0, 0, 0, 0);
    }
    if (effect->frame >= 130 && effect->frame < 190) {
        if (!(effect->frame % 10)) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Ring)];
            child->x = effect->x;
            child->y = effect->y;
            child->z = effect->z;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Ring)];
            child->x = effect->x;
            child->y = effect->y;
            child->z = effect->z;
            child->z -= 0x1b53;
        }
        if (!(rand() % 2)) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Bolt)];
            child->x = 1000;
            child->y = effect->y + rand() % 1000 + (-500);
            child->z = rand() % 0xfa0 - 0x7d0;
            child->stepX = 0;
            child->stepY = 0;
            child->stepZ = rand() % 0x400 - 0x600;
        }
        for (i = 0; i < 3; i++) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Debris)];
            child->x = rand() % 600 + 0x640;
            child->z = rand() % 0xfa0 - 1000;
            child->y = -rand() % 400;
            child->stepX = 0;
            child->stepY = 0xff38;
            child->stepZ = rand() % 100 + 400;
        }
        if (effect->frame >= 170) {
            lasboss1RingWidth -= 600;
        }
    }
    if (effect->frame == 180) {
        for (i = 0; i < 10; i++) {
            if (lasboss1Targets & 1 << i) {
                ShowTargetHit(i);
            }
        }
    }
    effect->frame++;
    if (effect->frame == 200) {
        RunSoundCommand(40, 64, 0, 0, 0, 0, 0, 0, 0);
        cinematicEffectActive = 0;
        effect->state = 0xffff;
    }
}

/* WHAT IT DOES: Lights the screen up in the Lasboss1 attack.
 * HOW: Starts almost white. Red goes by 4 a frame, green and blue three times as fast, so the
 *      light turns red. Ends after 60 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00459312 ff7 FlashLasboss1Screen */
void FlashLasboss1Screen(void)
{
    s16 greenBlue;
    s16 red;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    red = (60 - current->frame) * 4;
    greenBlue = (60 - current->frame * 3) * 4;
    if (greenBlue < 0) {
        greenBlue = 0;
    }
    battlePacketPointer = AddScreenColour(red, greenBlue, greenBlue);
    if (battlePaused) {
    } else {
        current->frame++;
        if (current->frame == 60) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one bolt of light of the Lasboss1 attack.
 * HOW: The picture is three times its size and turned by the angles in the task. Ends after the
 *      last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004593B6 ff7 DrawLasboss1Bolt */
void DrawLasboss1Bolt(void)
{
    int turnMatrix[8];
    s16 pictureMatrix;
    s16 matrixMiddle[2];
    s16 scaleYValue;
    s16 lastRow;
    s16 scaleAndShift[8];
    s16 column;
    int projectionFlags;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    lasboss1BoltSprite = GetSecondOfSet(5, lasboss1Set);
    lasboss1BoltTexture = GetSpriteOfSet(5, lasboss1Set);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&lastRow + column * 2) = 0;
        matrixMiddle[column + 1] = 0;
        *(s16 *)((char *)&pictureMatrix + column * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleAndShift + 2), &projectionFlags);
    scaleAndShift[0] = 0x3000;
    scaleYValue = scaleAndShift[0];
    pictureMatrix = scaleYValue;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)oneTask + 12), (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&pictureMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&pictureMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&pictureMatrix);
    lasboss1BoltFrame = oneTask->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&lasboss1BoltSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else if (lasboss1BoltSprite) {
        oneTask->frame++;
        if (oneTask->frame == lasboss1BoltSprite->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball in which the light gathers in the Lasboss1 attack.
 * HOW: The model is drawn 400 nearer to the camera. It grows by 80 a frame for 70 frames and
 *      then shrinks by 40; it ends after 110. For 60 frames two sparks a frame are sent in from
 *      random directions, and by chance, one frame in four, a bolt with a flash comes out of
 *      its rim. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00459537 ff7 DrawLasboss1Orb */
void DrawLasboss1Orb(void)
{
    s16 spin[2];
    s16 angleZ;
    int depthFlagsNow;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *child;
    s16 i;
    s16 side;
    ShownEffectTask *effect;
    s16 oneReach;
    s16 place[2];
    s16 placeZ;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    lasboss1OrbModel = GetDrawingOfSet(2, lasboss1Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)effect + 4), effect->valueD, -400);
    PsxSetFarColour(0, 0, 0);
    lasboss1PacketPointer = DrawEffectModel((ModelDrawRequest *)&lasboss1OrbModel, battleOrderingTable + 112, 12, lasboss1PacketPointer);
    if (battlePaused) {
    } else {
        if (effect->frame < 60) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Spark)];
                child->x = effect->x;
                child->y = effect->y;
                child->z = effect->z;
                spin[0] = rand() % 0x640 - 800;
                spin[1] = rand() % 0x640 - 800;
                angleZ = 0;
                PsxRotMatrixZYX((ShownEffectTask *)spin, (PsxMatrixNode *)matrix);
                *(int *)((char *)shiftDepth + 2) = 0;
                *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
                *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                PsxSetTransMatrix((PsxMatrixNode *)matrix);
                PsxRotTransSV((EffectScratchVector *)lasboss1SparkWay, (EffectScratchVector *)((int)child + 12), &depthFlagsNow);
                child->x += -child->stepX * 10;
                child->y += -child->stepY * 10;
                child->z += -child->stepZ * 10;
            }
            if (!(rand() % 4)) {
                side = rand() % 0x1000;
                oneReach = effect->valueD / 5 + 200;
                place[0] = effect->x + (PsxCos(side) * oneReach >> 12);
                place[1] = effect->y + (PsxSin(side) * oneReach >> 12);
                placeZ = effect->z;
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Bolt)];
                child->x = place[0];
                child->y = place[1];
                child->z = placeZ;
                child->stepX = 0;
                child->stepY = 0;
                child->stepZ = rand() % 800 + 0x670;
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Flash)];
                child->x = place[0];
                child->y = place[1];
                child->z = placeZ;
            }
        }
        if (effect->frame < 70) {
            effect->valueD += 80;
        } else {
            effect->valueD -= 40;
        }
        effect->frame++;
        if (effect->frame == 110) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark that flies into the ball of the Lasboss1 attack.
 * HOW: Always shows the first frame, moves on by its step and ends after 10 frames. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004598BC ff7 DrawLasboss1Spark */
void DrawLasboss1Spark(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    lasboss1SparkSprite = GetSecondOfSet(4, lasboss1Set);
    lasboss1SparkTexture = GetSpriteOfSet(4, lasboss1Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    lasboss1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&lasboss1SparkSprite, battleOrderingTable + 112, 12, lasboss1PacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flash where a bolt leaves the ball of the Lasboss1 attack.
 * HOW: The picture faces the camera at twice its size and ends after the last frame. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004599AF ff7 DrawLasboss1Flash */
void DrawLasboss1Flash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    lasboss1FlashSprite = GetSecondOfSet(6, lasboss1Set);
    lasboss1FlashTexture = GetSpriteOfSet(6, lasboss1Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    lasboss1FlashFrame = task->frame;
    lasboss1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&lasboss1FlashSprite, battleOrderingTable + 112, 12, lasboss1PacketPointer);
    if (battlePaused) {
    } else if (lasboss1FlashSprite) {
        task->frame++;
        if (task->frame == lasboss1FlashSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of dust round the attacker in the Lasboss1 attack.
 * HOW: Circles in a growing circle, rises faster and faster and ends after the last frame.
 *      Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00459A82 ff7 DrawLasboss1Dust */
void DrawLasboss1Dust(void)
{
    s16 place[2];
    s16 placeZ;
    ShownEffectTask *theTask;

    theTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    lasboss1DustSprite = GetSecondOfSet(7, lasboss1Set);
    lasboss1DustTexture = GetSpriteOfSet(7, lasboss1Set);
    place[0] = theTask->x + (PsxSin(theTask->valueC) * theTask->valueD >> 12);
    placeZ = theTask->z + (PsxCos(theTask->valueC) * theTask->valueD >> 12);
    place[1] = theTask->y;
    PlaceScaledBillboard((EffectScratchVector *)place, theTask->stepD, 0);
    lasboss1DustFrame = theTask->frame;
    lasboss1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&lasboss1DustSprite, battleOrderingTable + 112, 12, lasboss1PacketPointer);
    if (battlePaused) {
    } else {
        theTask->y += theTask->stepY;
        theTask->valueC -= 64;
        theTask->valueD += 40;
        theTask->stepY -= 40;
        if (lasboss1DustSprite) {
            theTask->frame++;
            if (theTask->frame == lasboss1DustSprite->kind->frameCount) {
                theTask->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws one piece of debris of the Lasboss1 attack.
 * HOW: Shows one picture for two frames and another for four, moves on by its step and rises
 *      faster and faster. Ends after 6 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00459C05 ff7 DrawLasboss1Debris */
void DrawLasboss1Debris(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame < 2) {
        lasboss1DebrisFrame = task->frame;
        lasboss1DebrisSprite = GetSecondOfSet(8, lasboss1Set);
        lasboss1DebrisTexture = GetSpriteOfSet(8, lasboss1Set);
    } else {
        lasboss1DebrisFrame = task->frame - 2;
        lasboss1DebrisSprite = GetSecondOfSet(9, lasboss1Set);
        lasboss1DebrisTexture = GetSpriteOfSet(9, lasboss1Set);
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    lasboss1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&lasboss1DebrisSprite, battleOrderingTable + 112, 12, lasboss1PacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepY -= 50;
        if (lasboss1DebrisSprite) {
            task->frame++;
            if (task->frame == 6) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the shell that spins round the ball in the Lasboss1 attack.
 * HOW: The model turns by a sixteenth a frame about two axes and ends after 60 frames. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00459D6D ff7 DrawLasboss1Shell */
void DrawLasboss1Shell(void)
{
    s16 spin[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    lasboss1ShellModel = GetDrawingOfSet(3, lasboss1Set);
    spin[0] = task->frame * 256;
    spin[1] = task->frame * 256;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)lasboss1ShellScale);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    lasboss1PacketPointer = DrawEffectModel((ModelDrawRequest *)&lasboss1ShellModel, battleOrderingTable + 112, 12, lasboss1PacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the beam of the Lasboss1 attack.
 * HOW: The model gets longer by 0x640 a frame. For 15 frames a spray of debris starts beside
 *      it, 800 further along each time. Ends after 20 frames. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00459E93 ff7 DrawLasboss1Beam */
void DrawLasboss1Beam(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    EffectTask *child;
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    lasboss1BeamModel = GetDrawingOfSet(0, lasboss1Set);
    PsxRotMatrixYXZ((EffectScratchVector *)lasboss1BeamTurn, (PsxMatrix *)turnMatrix);
    lasboss1BeamLength = task->frame * 0x640;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)lasboss1BeamScale);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    lasboss1PacketPointer = DrawEffectModel((ModelDrawRequest *)&lasboss1BeamModel, battleOrderingTable + 112, 12, lasboss1PacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame < 15) {
            child = &effectTasks[StartEffectTask((int)RunLasboss1Spray)];
            child->x = 0x7d0;
            child->z = task->z + task->frame * 800;
            child->y = 0;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Throws up debris beside the beam of the Lasboss1 attack.
 * HOW: Every second frame starts one piece that flies up and back. Ends after 10 frames. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0045A001 ff7 RunLasboss1Spray */
void RunLasboss1Spray(void)
{
    MovingEffectTask *started;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(effect->frame % 2)) {
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLasboss1Debris)];
            started->x = effect->x;
            started->z = effect->z + rand() % 800 + (-400);
            started->y = -rand() % 400;
            started->stepX = 100;
            started->stepY = 0xfe70;
            started->stepZ = -400 - rand() % 200;
        }
        effect->frame++;
        if (effect->frame == 10) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ring that runs along the beam of the Lasboss1 attack.
 * HOW: All rings share one width. The ring moves by 698 a frame along z and ends after 10
 *      frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0045A0FF ff7 DrawLasboss1Ring */
void DrawLasboss1Ring(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    lasboss1RingModel = GetDrawingOfSet(1, lasboss1Set);
    PsxRotMatrixYXZ((EffectScratchVector *)lasboss1RingTurn, (PsxMatrix *)turnMatrix);
    curScaleY = 0x5000;
    scaleZ = lasboss1RingWidth;
    scaleX = scaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    lasboss1PacketPointer = DrawEffectModel((ModelDrawRequest *)&lasboss1RingModel, battleOrderingTable + 112, 12, lasboss1PacketPointer);
    if (battlePaused) {
    } else {
        task->z += 698;
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}

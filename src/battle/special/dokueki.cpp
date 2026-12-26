#include "game.h"

/* WHAT IT DOES: Loads the drawings of the poison fluid: 3 sprites from the folder
 *      SPECIAL/DOKUEKI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00548210 ff7 LoadPoisonFluidDrawings */
void LoadPoisonFluidDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !poisonFluidDrawings) {
        fileCount = 3;
        files = poisonFluidFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/DOKUEKI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&poisonFluidDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the poison fluid, an attack of an enemy: a jet of drops is squirted at
 *      the target and splashes there.
 * HOW: Loads the drawings when needed, starts the effect for every target with a pause of 4 and
 *      plays the first sound.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005482A0 ff7 PlayPoisonFluid */
void PlayPoisonFluid(int targetMask, int attacker)
{
    LoadPoisonFluidDrawings();
    ForEachTarget(targetMask, attacker, 4, (int)StartPoisonFluidOnTarget);
    RunSoundCommand(40, 64, 178, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Starts the task of the poison fluid for one target.
 * HOW: The task keeps the place where the jet leaves the attacker and, where other tasks hold
 *      their movement, the middle of the target.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x005482DE ff7 StartPoisonFluidOnTarget */
void StartPoisonFluidOnTarget(int targetArg, int attacker)
{
    EffectTask *task;
    int unused;

    task = &effectTasks[StartEffectTask((int)RunPoisonFluid)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the poison fluid on one target frame by frame.
 * HOW: Frame 0 starts the jet with a step of a 24th of the distance. In frames 41 to 47 two
 *      splashes a frame show at the target, one on a circle of 800 around it and one at a
 *      random place. Frame 50 tells the battle of the hit; the task ends at 60.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00548356 ff7 RunPoisonFluid */
void RunPoisonFluid(void)
{
    int curNotUsed[11];
    ShownEffectTask *newTask;
    int ownUnused[2];
    s16 angleHeld;
    MovingEffectTask *mainTask;
    s16 distanceX;
    s16 offsetZ;

    mainTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!mainTask->frame) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunPoisonFluidJet)];
            newTask->valueC = PsxArcTan(mainTask->stepX - mainTask->x, mainTask->stepZ - mainTask->z);
            newTask->x = mainTask->x;
            newTask->y = mainTask->y;
            newTask->z = mainTask->z;
            distanceX = mainTask->stepX - newTask->x;
            offsetZ = mainTask->stepZ - newTask->z;
            newTask->valueD = PsxSquareRoot0(distanceX * distanceX + offsetZ * offsetZ) / 24;
        }
        if (mainTask->frame == 50) {
            ShowTargetHit(mainTask->target);
            RunSoundCommand(41, 64, 149, 0, 0, 0, 0, 0, 0);
        }
        if (mainTask->frame > 40 && mainTask->frame < 48) {
            angleHeld = (mainTask->frame - 40) * 512 - 0x400;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonFluidSplash)];
            GetActorBonePosition(mainTask->target, battleActorStates[mainTask->target].centerPart, (PointWork *)((int)newTask + 4));
            newTask->x += PsxCos(angleHeld) * 800 >> 12;
            newTask->y += PsxSin(angleHeld) * 800 >> 12;
            newTask->stepD = 1;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonFluidSplash)];
            GetActorBonePosition(mainTask->target, battleActorStates[mainTask->target].centerPart, (PointWork *)((int)newTask + 4));
            newTask->x += rand() % 600 - 300;
            newTask->y += rand() % 600 - 300;
            newTask->z += rand() % 600 - 300;
            newTask->stepD = 0;
        }
        mainTask->frame++;
        if (mainTask->frame == 60) {
            mainTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a splash of the poison fluid at the target.
 * HOW: Picture 1 uses the third of the battle's effect sheets, picture 0 one of its own. A test
 *      asks for picture 4, which never comes, so the brightness is always 96. Ends after the
 *      last frame of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00548652 ff7 DrawPoisonFluidSplash */
void DrawPoisonFluidSplash(void)
{
    int pictures;
    int secondPicture;
    EffectTask *splash;

    splash = &effectTasks[currentEffectTask];
    pictures = 1;
    secondPicture = 2;
    PlaceScaledBillboard((EffectScratchVector *)((int)splash + 4), 0x2000, 0);
    poisonFluidSplashFrame = splash->frame;
    poisonFluidSplashBlue = splash->pictureIndex - 4 ? 96 : 64;
    poisonFluidSplashGreen = poisonFluidSplashBlue;
    poisonFluidSplashRed = poisonFluidSplashGreen;
    poisonFluidSplashAnimation = GetSecondOfSet(*(int *)((char *)&pictures + splash->pictureIndex * 4), poisonFluidDrawings);
    if (splash->pictureIndex) {
        poisonFluidSplashTexture = GetBattleTexture(3, battleResources);
    } else {
        poisonFluidSplashTexture = GetSpriteOfSet(*(int *)((char *)&pictures + splash->pictureIndex * 4), poisonFluidDrawings);
    }
    poisonFluidPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonFluidSplashAnimation, battleOrderingTable + 112, 12, poisonFluidPacketPointer);
    if (battlePaused) {
    } else if (poisonFluidSplashAnimation) {
        splash->frame++;
        if (splash->frame >= poisonFluidSplashAnimation->kind->frameCount) {
            splash->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Squirts a drop of the poison fluid each frame.
 * HOW: The jet swings to one side and then to the other with a sine over its 32 frames. Every
 *      drop gets the length of the step turned by that swing and towards the target. The number
 *      of the picture goes up every other frame.
 * Entry: none; reads the running effect task; valueC is the direction, valueD the step.
 * Exit: nothing. */
/* @implements 0x00548799 ff7 RunPoisonFluidJet */
void RunPoisonFluidJet(void)
{
    s16 theSwing[2];
    s16 theSwingZ;
    int ownFlags;
    s16 step[2];
    s16 stepLength;
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    EffectTask *thisNewTask;
    ShownEffectTask *jet;

    jet = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        thisNewTask = &effectTasks[StartEffectTask((int)DrawPoisonFluidDrop)];
        thisNewTask->x = jet->x;
        thisNewTask->y = jet->y;
        thisNewTask->z = jet->z;
        thisNewTask->pictureIndex = jet->frame >> 1;
        step[0] = 0;
        step[1] = 0;
        stepLength = jet->valueD;
        theSwing[0] = 0;
        theSwing[1] = -PsxSin(jet->frame * 136) / 16;
        theSwingZ = 512;
        PsxRotMatrixZYX((ShownEffectTask *)theSwing, (PsxMatrixNode *)matrix);
        PsxRotMatrixY(jet->valueC, (PsxMatrix *)matrix);
        *(int *)((char *)shiftZ + 2) = 0;
        *(int *)((char *)matrixPlace + 6) = *(int *)((char *)shiftZ + 2);
        *(int *)((char *)matrixPlace + 2) = *(int *)((char *)matrixPlace + 6);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        PsxRotTransSV((EffectScratchVector *)step, (EffectScratchVector *)((int)thisNewTask + 12), &ownFlags);
        jet->frame++;
        if (jet->frame == 32) {
            jet->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one drop of the poison fluid.
 * HOW: A drop keeps one picture of the sprite on its whole way. It ends after as many frames as
 *      the sprite has. Three sizes are put aside at the start and not used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005488F0 ff7 DrawPoisonFluidDrop */
void DrawPoisonFluidDrop(void)
{
    MovingEffectTask *task;
    int size;
    int sizeYWord;
    int sizeZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    poisonFluidDropAnimation = GetSecondOfSet(0, poisonFluidDrawings);
    poisonFluidDropTexture = GetSpriteOfSet(0, poisonFluidDrawings);
    size = task->valueD;
    sizeZ = 0x4000;
    sizeYWord = sizeZ;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    poisonFluidDropFrame = task->stepD;
    if (poisonFluidDropAnimation) {
        poisonFluidPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonFluidDropAnimation, battleOrderingTable + 112, 12, poisonFluidPacketPointer);
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (poisonFluidDropAnimation) {
            task->frame++;
            if (task->frame >= poisonFluidDropAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

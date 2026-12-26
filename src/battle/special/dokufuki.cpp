#include "game.h"

/* WHAT IT DOES: Loads the drawings of the poison breath: 3 sprites from the folder
 *      SPECIAL/DOKUFUKI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00548A30 ff7 LoadPoisonBreathDrawings */
void LoadPoisonBreathDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !poisonBreathDrawings) {
        fileCount = 3;
        files = poisonBreathFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/DOKUFUKI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&poisonBreathDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the poison breath, an attack of an enemy: a cloud of poison is blown at
 *      the target.
 * HOW: Loads the drawings and two sounds. The breath comes from the seventh of the attacker's
 *      body parts for effects. The targets follow each other with a pause of 4. The sounds are
 *      given back at once, but may play on.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00548AC0 ff7 PlayPoisonBreath */
void PlayPoisonBreath(int targetMask, int attacker)
{
    LoadPoisonBreathDrawings();
    LoadSoundEffect(107, 0);
    LoadSoundEffect(178, 0);
    poisonBreathPart = 6;
    ForEachTarget(targetMask, attacker, 4, (int)StartPoisonBreathOnTarget);
    PlayBattleSoundAtActor(107, attacker, 0);
    RunSoundCommand(40, 64, 178, 0, 0, 0, 0, 0, 0);
    UnloadSoundEffect(107, 15);
    UnloadSoundEffect(178, 15);
}

/* WHAT IT DOES: Starts the task of the poison breath for one target.
 * HOW: The task keeps the place of the chosen body part of the attacker and, where other tasks
 *      hold their movement, the middle of the target.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x00548B4E ff7 StartPoisonBreathOnTarget */
void StartPoisonBreathOnTarget(int targetArg, int attacker)
{
    EffectTask *task;
    int unused;

    task = &effectTasks[StartEffectTask((int)RunPoisonBreath)];
    GetActorBonePosition(attacker, *(s8 *)((char *)battleActorStates + attacker * 6892 + poisonBreathPart + 43), (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the poison breath on one target frame by frame.
 * HOW: Frame 0 starts the jet with a step of a 24th of the distance. In frames 41 to 47 two
 *      clouds a frame show at the target, one on a circle of 800 around it and one at a random
 *      place. Frame 50 tells the battle of the hit; the task ends at 60.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00548BCE ff7 RunPoisonBreath */
void RunPoisonBreath(void)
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
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunPoisonBreathJet)];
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
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonBreathCloud)];
            GetActorBonePosition(mainTask->target, battleActorStates[mainTask->target].centerPart, (PointWork *)((int)newTask + 4));
            newTask->x += PsxCos(angleHeld) * 800 >> 12;
            newTask->y += PsxSin(angleHeld) * 800 >> 12;
            newTask->stepD = 1;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonBreathCloud)];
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

/* WHAT IT DOES: Draws a cloud of the poison breath at the target.
 * HOW: One of two sprites, the one on the circle half as large again. A test asks for picture
 *      4, which never comes, so the brightness is always 96. Another test looks whether the
 *      cloud is before the camera, but both of its ways draw it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00548ECA ff7 DrawPoisonBreathCloud */
void DrawPoisonBreathCloud(void)
{
    PsxTurnMatrix *matrix;
    int curDrawings;
    int secondPicture;
    EffectTask *theTask;

    theTask = &effectTasks[currentEffectTask];
    curDrawings = 1;
    secondPicture = 2;
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)theTask + 4), theTask->pictureIndex ? 0x3000 : 0x2000, 0);
    poisonBreathCloudFrame = theTask->frame;
    poisonBreathCloudBlue = theTask->pictureIndex - 4 ? 96 : 64;
    poisonBreathCloudGreen = poisonBreathCloudBlue;
    poisonBreathCloudRed = poisonBreathCloudGreen;
    poisonBreathCloudAnimation = GetSecondOfSet(*(int *)((char *)&curDrawings + theTask->pictureIndex * 4), poisonBreathDrawings);
    poisonBreathCloudTexture = GetSpriteOfSet(*(int *)((char *)&curDrawings + theTask->pictureIndex * 4), poisonBreathDrawings);
    if (!theTask->pictureIndex && matrix->transZ > 0) {
        poisonBreathPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonBreathCloudAnimation, battleOrderingTable + 112, 12, poisonBreathPacketPointer);
    } else {
        poisonBreathPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonBreathCloudAnimation, battleOrderingTable + 112, 12, poisonBreathPacketPointer);
    }
    if (battlePaused) {
    } else if (poisonBreathCloudAnimation) {
        theTask->frame++;
        if (theTask->frame >= poisonBreathCloudAnimation->kind->frameCount) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Blows out a puff of the poison breath each frame.
 * HOW: The jet swings to one side and then to the other with a sine over its 32 frames. Every
 *      puff gets the length of the step turned by that swing and towards the target. The number
 *      of the picture goes up every other frame.
 * Entry: none; reads the running effect task; valueC is the direction, valueD the step.
 * Exit: nothing. */
/* @implements 0x00549041 ff7 RunPoisonBreathJet */
void RunPoisonBreathJet(void)
{
    s16 theSwing[2];
    s16 theSwingZ;
    int ownFlags;
    s16 step[2];
    s16 stepLength;
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    EffectTask *puff;
    ShownEffectTask *jet;

    jet = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        puff = &effectTasks[StartEffectTask((int)DrawPoisonBreathPuff)];
        puff->x = jet->x;
        puff->y = jet->y;
        puff->z = jet->z;
        puff->pictureIndex = jet->frame >> 1;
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
        PsxRotTransSV((EffectScratchVector *)step, (EffectScratchVector *)((int)puff + 12), &ownFlags);
        jet->frame++;
        if (jet->frame == 32) {
            jet->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one puff of the poison breath.
 * HOW: A puff keeps one picture of the sprite on its whole way and is only drawn before the
 *      camera. It ends after as many frames as the sprite has. Three sizes are put aside at the
 *      start and not used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00549198 ff7 DrawPoisonBreathPuff */
void DrawPoisonBreathPuff(void)
{
    PsxTurnMatrix *matrix;
    MovingEffectTask *task;
    int size;
    int sizeYWord;
    int sizeZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    poisonBreathPuffAnimation = GetSecondOfSet(0, poisonBreathDrawings);
    poisonBreathPuffTexture = GetSpriteOfSet(0, poisonBreathDrawings);
    size = task->valueD;
    sizeZ = 0x4000;
    sizeYWord = sizeZ;
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    poisonBreathPuffFrame = task->stepD;
    if (matrix->transZ > 0) {
        poisonBreathPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonBreathPuffAnimation, battleOrderingTable + 112, 12, poisonBreathPacketPointer);
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (poisonBreathPuffAnimation) {
            task->frame++;
            if (task->frame >= poisonBreathPuffAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Starts the poison breath for enemies that blow it from another place.
 * HOW: The same as the other start, but the breath comes from the ninth of the attacker's body
 *      parts for effects.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005492CE ff7 PlayPoisonBreathFromNinthPart */
void PlayPoisonBreathFromNinthPart(int targetMask, int attacker)
{
    poisonBreathPart = 8;
    LoadPoisonBreathDrawings();
    LoadSoundEffect(107, 0);
    LoadSoundEffect(178, 0);
    ForEachTarget(targetMask, attacker, 4, (int)StartPoisonBreathOnTarget);
    PlayBattleSoundAtActor(107, attacker, 0);
    RunSoundCommand(40, 64, 178, 0, 0, 0, 0, 0, 0);
    UnloadSoundEffect(107, 15);
    UnloadSoundEffect(178, 15);
}

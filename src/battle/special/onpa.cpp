#include "game.h"

/* WHAT IT DOES: Loads the model and the sprite of the enemy attack that sends sound waves.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the two files of the folder SPECIAL/ONPA with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the sound wave is loaded. */
/* @implements 0x0055F750 ff7 LoadSoundWaveEffect */
void LoadSoundWaveEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !soundWaveSet) {
        myDrawingCount = 2;
        drawings = soundWaveFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/ONPA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&soundWaveSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sends sound waves.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055F7E0 ff7 StartSoundWaveEffect */
void StartSoundWaveEffect(int targets, int attacker)
{
    StartSoundWaveOnTargets(targets, attacker);
}

/* WHAT IT DOES: Loads the sound wave and sends it to every target, with its sound.
 * HOW: Starts the attack for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055F7F5 ff7 StartSoundWaveOnTargets */
void StartSoundWaveOnTargets(int targets, int attacker)
{
    LoadSoundWaveEffect();
    ForEachTarget(targets, attacker, 4, (int)StartSoundWaveOnTarget);
    PlayBattleSoundAtActor(280, attacker, 64);
}

/* WHAT IT DOES: Starts the sound wave for one target.
 * HOW: Notes a point on the attacker and the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055F82A ff7 StartSoundWaveOnTarget */
void StartSoundWaveOnTarget(int target, int attacker)
{
    ShownEffectTask *newTask;
    int unused[2];

    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunSoundWaveEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)newTask + 12));
    newTask->valueD = target;
}

/* WHAT IT DOES: Directs the rings of sound and the sparks on the target.
 * HOW: One ring starts on each of the first ten frames. Frames 16 to 23 start eight sparks that
 *      go apart in a circle around the target. Frame 24 shows the hit and ends the task; halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055F8A2 ff7 RunSoundWaveEffect */
void RunSoundWaveEffect(void)
{
    MovingEffectTask *newTask;
    int notUsed[2];
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (ownTask->frame < 10 && !(ownTask->frame % 1)) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSoundWaveRing)];
        newTask->x = ownTask->x;
        newTask->y = ownTask->y;
        newTask->z = ownTask->z;
        newTask->stepX = (ownTask->stepX - ownTask->x) / 20;
        newTask->stepY = (ownTask->stepY - ownTask->y) / 20;
        newTask->stepZ = (ownTask->stepZ - ownTask->z) / 20;
        newTask->valueC = 0x800;
    }
    if (ownTask->frame >= 16 && ownTask->frame < 24) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSoundWaveSpark)];
        newTask->stepX = PsxCos((ownTask->frame - 16) * 512 - 0x400) * 60 >> 12;
        newTask->stepY = PsxSin((ownTask->frame - 16) * 512 - 0x400) * 60 >> 12;
        newTask->x = ownTask->stepX + newTask->stepX * 10;
        newTask->y = ownTask->stepY + newTask->stepY * 10;
        newTask->z = ownTask->stepZ;
    }
    ownTask->frame++;
    if (ownTask->frame == 24) {
        ShowTargetHit(ownTask->valueD);
        ownTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one spark on the target of the sound wave.
 * HOW: The spark moves outwards and shows its sprite once with a shared texture of the battle;
 *      the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055FAAC ff7 DrawSoundWaveSpark */
void DrawSoundWaveSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    soundWaveSparkAnimation = GetSecondOfSet(1, soundWaveSet);
    soundWaveSparkTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    soundWaveSparkFrame = task->frame;
    soundWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&soundWaveSparkAnimation, battleOrderingTable + 112, 12, soundWavePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        if (soundWaveSparkAnimation) {
            task->frame++;
            if (task->frame >= soundWaveSparkAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws one ring of sound on its way to the target.
 * HOW: The ring stands across its way and grows by 400 a frame from half its size. It ends
 *      after 20 frames, at the target.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055FBA7 ff7 DrawSoundWaveRing */
void DrawSoundWaveRing(void)
{
    int myModelMatrix[4];
    int shiftUsed[2];
    int matrixShiftZ[2];
    MovingEffectTask *task;
    int viewMatrix[8];
    int wayMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    soundWaveRingModel = GetDrawingOfSet(0, soundWaveSet);
    BuildDirectionMatrix((PsxMatrix *)((int)task + 12), (PsxMatrix *)wayMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)soundWaveRingAngles, (PsxMatrix *)myModelMatrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrix, (PsxMatrix *)myModelMatrix, (PsxTurnMatrix *)myModelMatrix);
    scaleZ = task->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftUsed + 2) = task->x;
    *(int *)((char *)shiftUsed + 6) = task->y;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    soundWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&soundWaveRingModel, battleOrderingTable + 112, 12, soundWavePacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->valueC += 400;
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

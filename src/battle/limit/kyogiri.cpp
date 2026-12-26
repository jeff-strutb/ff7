#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 3 models and sprites from the folder
 *      LIMIT/KYOGIRI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x005AE430 ff7 LoadCrossSlashDrawings */
void LoadCrossSlashDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !crossSlashDrawings) {
        fileCount = 3;
        files = crossSlashFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/KYOGIRI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&crossSlashDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Cloud's limit break Cross-slash.
 * HOW: Loads the drawings when needed and starts the effect for every target without a pause.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x005AE4C0 ff7 PlayCrossSlash */
int PlayCrossSlash(int targetMask, int actor)
{
    LoadCrossSlashDrawings();
    ForEachTarget(targetMask, actor, 0, (int)StartCrossSlashOnTarget);
    return 0;
}

/* WHAT IT DOES: Starts the task that runs Cross-slash on one target.
 * HOW: The task keeps the target, the middle of its body, and its radius as the way towards the
 *      camera.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005AE4E3 ff7 StartCrossSlashOnTarget */
void StartCrossSlashOnTarget(int target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunCrossSlash)];
    task->x = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
    task->valueD = -battleActorStates[target].bodyRadius;
}

/* WHAT IT DOES: Runs the three strokes of Cross-slash and tells the battle of the hit.
 * HOW: Frame 0 loads the sounds. The strokes start in frames 5, 15 and 26, each with a drawing
 *      of its own, and are heard 4 frames later. In frame 37 the last sound is played, the hit
 *      is told, and the sounds are freed.
 * Entry: the task slot of the running effect (currentEffectTask); x is the target.
 * Exit: nothing. */
/* @implements 0x005AE54E ff7 RunCrossSlash */
void RunCrossSlash(void)
{
    SlashEffectTask *stroke;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            LoadSoundEffect(18, 0);
            LoadSoundEffect(18, 0);
            LoadSoundEffect(27, 0);
            LoadSoundEffect(33, 0);
        }
        if (task->frame == 5) {
            stroke = (SlashEffectTask *)&effectTasks[StartEffectTask((int)DrawCrossSlashStroke)];
            stroke->animation = (int)GetSecondOfSet(0, crossSlashDrawings);
            stroke->textureOrMatrix = (int)GetSpriteOfSet(0, crossSlashDrawings);
            stroke->state = task->frame;
            *(Block8 *)((char *)stroke + 8) = *(Block8 *)((char *)task + 8);
            stroke->offsetOrSize = task->valueD;
        }
        if (task->frame == 9) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 8)), 18);
        }
        if (task->frame == 15) {
            stroke = (SlashEffectTask *)&effectTasks[StartEffectTask((int)DrawCrossSlashStroke)];
            stroke->animation = (int)GetSecondOfSet(1, crossSlashDrawings);
            stroke->textureOrMatrix = (int)GetSpriteOfSet(1, crossSlashDrawings);
            stroke->state = task->frame;
            *(Block8 *)((char *)stroke + 8) = *(Block8 *)((char *)task + 8);
            stroke->offsetOrSize = task->valueD;
        }
        if (task->frame == 19) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 8)), 18);
        }
        if (task->frame == 26) {
            stroke = (SlashEffectTask *)&effectTasks[StartEffectTask((int)DrawCrossSlashStroke)];
            stroke->animation = (int)GetSecondOfSet(2, crossSlashDrawings);
            stroke->textureOrMatrix = (int)GetSpriteOfSet(2, crossSlashDrawings);
            stroke->state = task->frame;
            *(Block8 *)((char *)stroke + 8) = *(Block8 *)((char *)task + 8);
            stroke->offsetOrSize = task->valueD;
        }
        if (task->frame == 30) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 8)), 27);
        }
        if (task->frame == 37) {
            ShowTargetHit(task->x);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 8)), 33);
            task->state = 0xffff;
            UnloadSoundEffect(18, 15);
            UnloadSoundEffect(18, 15);
            UnloadSoundEffect(27, 15);
            UnloadSoundEffect(33, 15);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one stroke and leaves its echoes at the end.
 * HOW: In its first 4 frames it shrinks from four times its size and gets brighter. Then it
 *      stays until frame 37 of the whole effect, so all strokes end together. For 8 more frames
 *      it is not drawn itself but starts an echo per frame.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the frame of the
 *        effect in which it started.
 * Exit: nothing. */
/* @implements 0x005AE835 ff7 DrawCrossSlashStroke */
void DrawCrossSlashStroke(void)
{
    int theAnimation;
    int strokeTexture;
    u8 colour[4];
    s16 picture;
    SlashEffectTask *echo;
    SlashEffectTask *taskNow;
    int myFrames;
    int size;

    taskNow = (SlashEffectTask *)&effectTasks[currentEffectTask];
    theAnimation = taskNow->animation;
    strokeTexture = taskNow->textureOrMatrix;
    GetSecondOfSet(0, crossSlashDrawings);
    picture = 0;
    if (taskNow->frame < 4) {
        colour[2] = taskNow->frame * 128 / 4;
        colour[1] = colour[2];
        colour[0] = colour[1];
        colour[3] = 46;
        size = taskNow->frame * -0x3000 / 4 + 0x4000;
        PlaceScaledBillboard((EffectScratchVector *)((int)taskNow + 8), size, taskNow->offsetOrSize);
        crossSlashPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&theAnimation, battleOrderingTable + 112, 12, crossSlashPacketPointer);
    } else {
        myFrames = taskNow->frame + taskNow->state;
        if (myFrames < 37) {
            colour[2] = 128;
            colour[1] = colour[2];
            colour[0] = colour[1];
            colour[3] = 46;
            size = 0x1000;
            PlaceScaledBillboard((EffectScratchVector *)((int)taskNow + 8), size, taskNow->offsetOrSize);
            crossSlashPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&theAnimation, battleOrderingTable + 112, 12, crossSlashPacketPointer);
        } else {
            myFrames -= 37;
            if (myFrames < 8) {
                if (!battlePaused) {
                    echo = (SlashEffectTask *)&effectTasks[StartEffectTask((int)DrawCrossSlashEcho)];
                    echo->frame = myFrames * 3 / 4;
                    *(Block8 *)((char *)echo + 8) = *(Block8 *)((char *)taskNow + 8);
                    echo->animation = taskNow->animation;
                    echo->textureOrMatrix = taskNow->textureOrMatrix;
                    echo->state = myFrames;
                    echo->offsetOrSize = taskNow->offsetOrSize;
                }
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
    }
    if (!battlePaused) {
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Draws one echo of a stroke.
 * HOW: The later it started, the larger it is, up to seven times the stroke, and the further it
 *      is turned. It faces the camera and gets dark in 8 frames, of which a later echo has
 *      skipped some.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the number of
 *        the echo.
 * Exit: nothing. */
/* @implements 0x005AEA46 ff7 DrawCrossSlashEcho */
void DrawCrossSlashEcho(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int echoAnimation;
    int myTexture;
    u8 colour[4];
    s16 picture;
    int matrixKept[8];
    SlashEffectTask *echo;
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int unusedKept;

    echo = (SlashEffectTask *)&effectTasks[currentEffectTask];
    echoAnimation = echo->animation;
    myTexture = echo->textureOrMatrix;
    GetSecondOfSet(0, crossSlashDrawings);
    picture = 0;
    colour[2] = echo->frame * -128 / 8 + 128;
    colour[1] = colour[2];
    colour[0] = colour[1];
    colour[3] = 46;
    scaleZ = echo->state * 0x6fff / 8 + 0x1000;
    myScaleY = scaleZ;
    curScaleX = myScaleY;
    theTurn[1] = 0;
    theTurn[0] = theTurn[1];
    angleZ = echo->state * 256;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrixKept);
    PsxScaleMatrix((PsxMatrix *)matrixKept, (ScaleWork *)&curScaleX);
    PlaceBillboard((EffectScratchVector *)((int)echo + 8), echo->offsetOrSize, (PsxMatrix *)matrixKept);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixKept);
    PsxSetTransMatrix((PsxMatrixNode *)matrixKept);
    crossSlashPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&echoAnimation, battleOrderingTable + 112, 12, crossSlashPacketPointer);
    if (!battlePaused) {
        echo->frame++;
        if (echo->frame >= 8) {
            echo->state = 0xffff;
        }
    }
}

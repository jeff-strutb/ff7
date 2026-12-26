#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named MAGEND,
 *      unless they are there already.
 * HOW: Asks for the one file of the folder SPECIAL/MAGEND with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00456FB0 ff7 LoadMagendDrawings */
void LoadMagendDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !magendSet) {
        fileCount = 1;
        drawings = magendFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/MAGEND", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&magendSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that throws small pieces off the
 *      attacker. The game's name for its files is MAGEND; what it means is not known.
 * HOW: Clears the mark that ends the pieces and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00457040 ff7 StartMagendEffect */
void StartMagendEffect(int targets, int attacker)
{
    magendOver = 0;
    StartMagendTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Magend attack on all its targets.
 * HOW: Loads the drawing and starts the effect on each target with 4 frames between them. No
 *      sound is played.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0045705E ff7 StartMagendTargets */
void StartMagendTargets(int targets, int attacker)
{
    LoadMagendDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartMagendOnTarget);
}

/* WHAT IT DOES: Starts the Magend attack for one target.
 * HOW: The task gets the numbers of the target and the attacker.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0045707F ff7 StartMagendOnTarget */
void StartMagendOnTarget(s16 victim, s16 attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunMagend)];
    started->target = victim;
    started->otherActor = attacker;
}

/* WHAT IT DOES: Runs the Magend attack on one target frame by frame.
 * HOW: For 56 frames one piece a frame flies off the middle of the attacker, on a fixed way
 *      that is turned by random angles. Then the target is hit, the mark is set that ends all
 *      pieces, and the task ends. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004570B8 ff7 RunMagend */
void RunMagend(void)
{
    s16 spin[2];
    s16 angleZ;
    int depthFlagsNow[2];
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    EffectTask *started;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (effect->frame < 56) {
        started = &effectTasks[StartEffectTask((int)DrawMagendPiece)];
        GetActorBonePosition(effect->otherActor, battleActorStates[effect->otherActor].centerPart, (PointWork *)((int)started + 4));
        started->x += rand() % 200 - 100;
        started->y += rand() % 200 - 100;
        started->z += rand() % 200 - 100;
        spin[0] = rand() % 500 + 350;
        spin[1] = rand() % 500 - 250;
        angleZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
        *(int *)((char *)shiftDepth + 2) = 0;
        *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
        *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        PsxRotTransSV((EffectScratchVector *)magendPieceWay, (EffectScratchVector *)((int)started + 12), depthFlagsNow);
    }
    effect->frame++;
    if (effect->frame == 56) {
        ShowTargetHit(effect->target);
        magendOver = 1;
        effect->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one piece of the Magend attack and moves it on.
 * HOW: The picture is an eighth of its size and falls 3 faster each frame. The piece ends at
 *      the ground or once the target was hit. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00457266 ff7 DrawMagendPiece */
void DrawMagendPiece(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    magendPieceSprite = GetSecondOfSet(0, magendSet);
    magendPieceTexture = GetSpriteOfSet(0, magendSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 512, 0);
    magendPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&magendPieceSprite, battleOrderingTable + 112, 12, magendPacketPointer);
    if (battlePaused) {
    } else {
        task->stepY += 3;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (task->y > 0 || magendOver == 1) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

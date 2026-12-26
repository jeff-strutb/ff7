#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KINZAN,
 *      unless they are there already.
 * HOW: Asks for the 2 files of the folder SPECIAL/KINZAN with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00540470 ff7 LoadKinzanDrawings */
void LoadKinzanDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kinzanSet) {
        fileCount = 2;
        drawings = kinzanFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KINZAN", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kinzanSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that throws up a fountain of small
 *      pieces in a yellow light. The game's name for its files is KINZAN.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00540500 ff7 StartKinzanEffect */
void StartKinzanEffect(int targets, int attacker)
{
    StartKinzanTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Kinzan attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 286 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00540515 ff7 StartKinzanTargets */
void StartKinzanTargets(int targets, int attacker)
{
    LoadKinzanDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartKinzanOnTarget);
    PlayBattleSoundAtActor(286, attacker, 64);
}

/* WHAT IT DOES: Starts the fountain of the Kinzan attack for one target.
 * HOW: Notes the place of the attacker's tenth attach part as the start of the fountain; the
 *      task gets the middle of the target and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054054A ff7 StartKinzanOnTarget */
void StartKinzanOnTarget(int target, int attacker)
{
    ShownEffectTask *started;

    started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunKinzan)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)&kinzanStartX);
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)started + 12));
    started->valueD = target;
}

/* WHAT IT DOES: Runs the Kinzan attack on one target frame by frame.
 * HOW: A flickering yellow light over the screen grows by 4 a frame for 16 frames and goes
 *      again from frame 55. Until frame 37 three pieces a frame fly up from the attacker. The
 *      target is hit on frame 60 and the task ends after 70. The light rises once more than it
 *      falls, and nothing sets it back. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005405BE ff7 RunKinzan */
void RunKinzan(void)
{
    s16 shade;
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    ShownEffectTask *effect;
    s16 speed;
    s16 heading;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    shade = kinzanLight * (effect->frame % 2 + 3) >> 2;
    battlePacketPointer = AddScreenColour(shade, shade, shade >> 1);
    if (battlePaused) {
    } else {
        if (effect->frame < 16) {
            kinzanLight += 4;
        }
        if (effect->frame > 54) {
            kinzanLight -= 4;
        }
        if (effect->frame < 38) {
            for (i = 0; i < 3; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKinzanPiece)];
                child->x = kinzanStartX;
                child->y = kinzanStartY;
                child->z = kinzanStartZ;
                heading = rand() % 0x1000;
                speed = rand() % 200;
                child->stepX = PsxSin(heading) * speed >> 12;
                child->stepZ = PsxCos(heading) * speed >> 12;
                child->stepY = -200 - rand() % 200;
                child->stepC = rand() % 4;
                child->valueC = rand() % 0x1000;
            }
        }
        if (effect->frame == 60) {
            ShowTargetHit(effect->valueD);
        }
        effect->frame++;
        if (effect->frame == 70) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one piece of the fountain of the Kinzan attack and moves it on.
 * HOW: Shows one of four pictures. The piece spins, falls and springs off the ground. From
 *      frame 22 it gets darker and is drawn see-through with another drawing; it ends after 30
 *      frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005407D3 ff7 DrawKinzanPiece */
void DrawKinzanPiece(void)
{
    s16 spin[2];
    s16 angleZ;
    int rotation[8];
    s16 curBrightness;
    s16 faceMatrixHere;
    s16 matrix[2];
    s16 upperCells;
    s16 ownMatrixMiddle;
    s16 matrixEnd[8];
    s16 column;
    int projectionFlags;
    MovingEffectTask *current;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&ownMatrixMiddle + column * 2) = 0;
        matrix[column + 1] = 0;
        *(s16 *)((char *)&faceMatrixHere + column * 2) = 0;
    }
    curBrightness = current->frame < 22 ? 8 : 30 - current->frame;
    spin[1] = 0;
    spin[0] = spin[1];
    angleZ = current->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)current + 4), (EffectScratchWork *)((char *)matrixEnd + 2), &projectionFlags);
    matrixEnd[0] = 0x1000;
    upperCells = matrixEnd[0];
    faceMatrixHere = upperCells;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)rotation);
    PsxMulMatrix((PsxTurnMatrix *)&faceMatrixHere, (PsxMatrix *)rotation);
    PsxSetRotMatrix((PsxTurnMatrix *)&faceMatrixHere);
    PsxSetTransMatrix((PsxMatrixNode *)&faceMatrixHere);
    kinzanPieceFrame = current->stepC;
    kinzanPieceBlue = curBrightness * 16;
    kinzanPieceGreen = kinzanPieceBlue;
    kinzanPieceRed = kinzanPieceGreen;
    if (curBrightness == 8) {
        kinzanPieceCode = 44;
        kinzanPieceSprite = GetSecondOfSet(1, kinzanSet);
        kinzanPieceTexture = GetSpriteOfSet(1, kinzanSet);
    } else {
        kinzanPieceCode = 46;
        kinzanPieceSprite = GetSecondOfSet(0, kinzanSet);
        kinzanPieceTexture = GetSpriteOfSet(0, kinzanSet);
    }
    kinzanPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kinzanPieceSprite, battleOrderingTable + 112, 12, kinzanPacketPointer);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        if (current->y > 0) {
            current->y = 0;
            current->stepY *= -1;
        }
        current->stepY += 20;
        current->valueC += 512;
        current->frame++;
        if (current->frame == 30) {
            current->state = 0xffff;
        }
    }
}

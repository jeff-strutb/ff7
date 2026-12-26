#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the scorpion's laser, which sweeps over all
 *      targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the four files of the folder SPECIAL/SCORP with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the scorpion's laser is loaded. */
/* @implements 0x00543CB0 ff7 LoadScorpionLaserEffect */
void LoadScorpionLaserEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !scorpionLaserSet) {
        myDrawingCount = 4;
        drawings = scorpionLaserFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SCORP", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&scorpionLaserSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the scorpion's laser, with its sound and a darker stage.
 * HOW: One set of beams serves all targets. Notes a point on the attacker and the middle of the
 *      aim points of the targets, builds the turn along the way between them, and fades the
 *      stage by a quarter to black within ten frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00543D40 ff7 StartScorpionLaserEffect */
void StartScorpionLaserEffect(s16 targets, int attacker)
{
    s16 way[2];
    s16 wayZ;
    MovingEffectTask *started;

    scorpionLaserTargets = targets;
    LoadScorpionLaserEffect();
    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunScorpionLaser)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetTargetsAimCentre(targets, (MovingEffectTask *)((int)started + 12));
    way[0] = started->stepX - started->x;
    way[1] = started->stepY - started->y;
    wayZ = started->stepZ - started->z;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)scorpionLaserMatrix);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x400, 10);
    PlayBattleSoundAtActor(98, attacker, 64);
}

/* WHAT IT DOES: Starts the beams of the scorpion's laser and shows the hits.
 * HOW: Frame 0 starts four beams, an inner and an outer one for each of two directions, as long
 *      as the way measured against 2800. Frame 32 shows the hit on all targets of the running
 *      action. On frame 40 the stage gets its light back and the task ends. Halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00543E37 ff7 RunScorpionLaser */
void RunScorpionLaser(void)
{
    ShownEffectTask *newTask;
    s16 i;
    MovingEffectTask *ownTask;
    s16 distance;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            scorpionLaserWayX = ownTask->stepX - ownTask->x;
            scorpionLaserWayY = ownTask->stepY - ownTask->y;
            scorpionLaserWayZ = ownTask->stepZ - ownTask->z;
            distance = PsxSquareRoot0(scorpionLaserWayX * scorpionLaserWayX + scorpionLaserWayY * scorpionLaserWayY + scorpionLaserWayZ * scorpionLaserWayZ);
            for (i = 0; i < 4; i++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawScorpionLaserBeam)];
                newTask->x = ownTask->x;
                newTask->y = ownTask->y;
                newTask->z = ownTask->z;
                newTask->stepY = PsxArcTan(ownTask->stepX - ownTask->x, ownTask->stepZ - ownTask->z);
                newTask->valueC = distance * 0x1500 / 0xaf0;
                newTask->stepC = i;
                newTask->valueD = distance;
            }
        }
        if (ownTask->frame == 32) {
            for (i = 0; i < 10; i++) {
                if (actionTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        ownTask->frame++;
        if (ownTask->frame == 40) {
            ownTask->state = 0xffff;
            FadeStageBrightness(0, 10);
        }
    }
}

/* WHAT IT DOES: Draws one beam of the scorpion's laser, which sweeps over the targets, and
 *      leaves explosions at its end.
 * HOW: The number of the beam gives its model and the side to which it sweeps; the sweep
 *      follows sines of the frame and goes wide to the side. The outer beam is wider and
 *      fainter. Each inner beam starts a spark at its far end on every frame. All beams count
 *      one shared brightness up for eight frames and down for seven, and nothing sets it back,
 *      so a little is left over each time. Ends on frame 32.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00544049 ff7 DrawScorpionLaserBeam */
void DrawScorpionLaserBeam(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    s16 beamEnd[2];
    s16 farEndZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZRoom[2];
    MovingEffectTask *sparkHeld;
    int flag;
    s16 sweepAngles[2];
    s16 sweepZWord;
    ShownEffectTask *ownTaskHeld;
    s16 sweepSide;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ownTaskHeld = (ShownEffectTask *)&effectTasks[currentEffectTask];
    sweepSide = (ownTaskHeld->stepC >> 1) * 2 + (-1);
    turnAngles[0] = PsxSin(ownTaskHeld->frame * 256) / 40 * sweepSide;
    sweepAngles[0] = turnAngles[0];
    turnAngles[1] = (PsxSin(ownTaskHeld->frame * 128) >> 4) * sweepSide;
    sweepAngles[1] = turnAngles[1];
    angleZ = 0;
    sweepZWord = angleZ;
    turnAngles[0] -= 0x400;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    PsxMulMatrix0((PsxMatrix *)scorpionLaserMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    curScaleY = ownTaskHeld->valueC;
    scaleZ = ownTaskHeld->stepC % 2 ? 0x4000 : 0x3000;
    scaleX = scaleZ;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shift + 2) = ownTaskHeld->x;
    *(int *)((char *)shift + 6) = ownTaskHeld->y;
    *(int *)((char *)shiftZRoom + 2) = ownTaskHeld->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    PsxSetFarColour(0, 0, 0);
    if (!(ownTaskHeld->stepC % 2)) {
        scorpionLaserBeamModel = GetDrawingOfSet(1, scorpionLaserSet);
    } else {
        scorpionLaserBeamModel = GetDrawingOfSet(0, scorpionLaserSet);
    }
    scorpionLaserBeamFade = !(ownTaskHeld->stepC % 2) ? 0x1000 - scorpionLaserLight * 32 : 0x1000 - scorpionLaserLight * 24;
    scorpionLaserPacketPointer = DrawEffectModel((ModelDrawRequest *)&scorpionLaserBeamModel, battleOrderingTable + 112, 12, scorpionLaserPacketPointer);
    if (battlePaused) {
        return;
    }
    if (!(ownTaskHeld->stepC % 2)) {
        sparkHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawScorpionLaserHit)];
        sparkHeld->x = ownTaskHeld->x;
        sparkHeld->y = ownTaskHeld->y;
        sparkHeld->z = ownTaskHeld->z;
        beamEnd[0] = 0;
        beamEnd[1] = 0;
        farEndZ = ownTaskHeld->valueD;
        PsxRotMatrixYXZ((EffectScratchVector *)sweepAngles, (PsxMatrix *)modelMatrix);
        PsxMulMatrix0((PsxMatrix *)scorpionLaserMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
        *(int *)((char *)shift + 2) = sparkHeld->x;
        *(int *)((char *)shift + 6) = sparkHeld->y;
        *(int *)((char *)shiftZRoom + 2) = sparkHeld->z;
        PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
        PsxRotTransSV((EffectScratchVector *)beamEnd, (EffectScratchVector *)((int)sparkHeld + 4), &flag);
        sparkHeld->stepX = 0;
        sparkHeld->stepY = ownTaskHeld->stepY;
        sparkHeld->stepZ = 0;
        sparkHeld->stepD = 0;
    }
    if (ownTaskHeld->frame < 8) {
        scorpionLaserLight++;
    }
    if (ownTaskHeld->frame > 24) {
        scorpionLaserLight--;
    }
    ownTaskHeld->frame++;
    if (ownTaskHeld->frame == 32) {
        ownTaskHeld->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the spark at the end of a beam and the explosion that follows it.
 * HOW: Shows the sprite of the spark once, then the one of the explosion, and ends after its
 *      last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005443E3 ff7 DrawScorpionLaserHit */
void DrawScorpionLaserHit(void)
{
    EffectTask *task;
    int sparkSprite;
    int blastSprite;

    task = &effectTasks[currentEffectTask];
    sparkSprite = 2;
    blastSprite = 3;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2400, 0);
    scorpionLaserHitAnimation = GetSecondOfSet(*(int *)((char *)&sparkSprite + task->pictureIndex * 4), scorpionLaserSet);
    scorpionLaserHitTexture = GetSpriteOfSet(*(int *)((char *)&sparkSprite + task->pictureIndex * 4), scorpionLaserSet);
    scorpionLaserHitFrame = task->frame;
    scorpionLaserPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&scorpionLaserHitAnimation, battleOrderingTable + 112, 12, scorpionLaserPacketPointer);
    if (!battlePaused && scorpionLaserHitAnimation) {
        task->frame++;
        if (task->frame >= scorpionLaserHitAnimation->kind->frameCount) {
            if (!task->pictureIndex) {
                task->pictureIndex = 1;
                task->frame = 0;
            } else {
                task->state = 0xffff;
            }
        }
    }
}

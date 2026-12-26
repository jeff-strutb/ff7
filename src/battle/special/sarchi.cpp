#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that sweeps the target with
 *      search beams.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the four files of the folder SPECIAL/SARCHI with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the search beams is loaded. */
/* @implements 0x0055E250 ff7 LoadSearchBeamEffect */
void LoadSearchBeamEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !searchBeamSet) {
        myDrawingCount = 4;
        drawings = searchBeamFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SARCHI", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&searchBeamSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sweeps the target with search beams, with its
 *      sound and a darker stage.
 * HOW: Loads the files, starts the attack for each target four frames apart, and fades the
 *      stage by a quarter to black within ten frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055E2E0 ff7 StartSearchBeamEffect */
void StartSearchBeamEffect(int targets, int attacker)
{
    LoadSearchBeamEffect();
    ForEachTarget(targets, attacker, 4, (int)StartSearchBeamOnTarget);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x400, 10);
    PlayBattleSoundAtActor(98, attacker, 64);
}

/* WHAT IT DOES: Starts the search beams for one target.
 * HOW: Notes a point on the attacker and the middle of the target and builds the turn along the
 *      way between them. All targets share this one turn.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055E33E ff7 StartSearchBeamOnTarget */
void StartSearchBeamOnTarget(int target, int attacker)
{
    s16 way[2];
    s16 wayZ;
    MovingEffectTask *started;

    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSearchBeams)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)started + 12));
    way[0] = started->stepX - started->x;
    way[1] = started->stepY - started->y;
    wayZ = started->stepZ - started->z;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)searchBeamMatrix);
    started->valueD = target;
}

/* WHAT IT DOES: Starts the search beams and shows the hit.
 * HOW: Frame 0 starts four beams, an inner and an outer one for each of two directions, as long
 *      as the way measured against 2800. Frame 16 shows the hit. On frame 40 the stage gets its
 *      light back and the task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055E403 ff7 RunSearchBeams */
void RunSearchBeams(void)
{
    int ownUnused[11];
    ShownEffectTask *newTask;
    int notUsed;
    s16 i;
    MovingEffectTask *ownTask;
    s16 length;
    int unused[2];

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            searchBeamWayX = ownTask->stepX - ownTask->x;
            searchBeamWayY = ownTask->stepY - ownTask->y;
            searchBeamWayZ = ownTask->stepZ - ownTask->z;
            length = PsxSquareRoot0(searchBeamWayX * searchBeamWayX + searchBeamWayY * searchBeamWayY + searchBeamWayZ * searchBeamWayZ);
            for (i = 0; i < 4; i++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSearchBeam)];
                newTask->x = ownTask->x;
                newTask->y = ownTask->y;
                newTask->z = ownTask->z;
                newTask->stepY = PsxArcTan(ownTask->stepX - ownTask->x, ownTask->stepZ - ownTask->z);
                newTask->valueC = length * 0x1500 / 0xaf0;
                newTask->stepC = i;
                newTask->valueE = length;
            }
        }
        if (ownTask->frame == 16) {
            ShowTargetHit(ownTask->valueD);
        }
        ownTask->frame++;
        if (ownTask->frame == 40) {
            ownTask->state = 0xffff;
            FadeStageBrightness(0, 10);
        }
    }
}

/* WHAT IT DOES: Draws one search beam, which sweeps over the target, and leaves sparks at its
 *      end.
 * HOW: The number of the beam gives its model and the side to which it sweeps; the sweep
 *      follows sines of the frame, up and down twice as fast as to the side. The outer beam is
 *      wider and fainter. Each inner beam starts a spark at its far end on every frame. All
 *      beams count one shared brightness up for eight frames and down for seven, and nothing
 *      sets it back, so a little is left over each time. Ends on frame 32.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055E5E1 ff7 DrawSearchBeam */
void DrawSearchBeam(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    s16 beamEnd[2];
    s16 farEndZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZRoom[2];
    MovingEffectTask *sparkHeld;
    int spare[2];
    int flag;
    s16 sweepAngles[2];
    s16 sweepZWord;
    ShownEffectTask *ownTaskHeld;
    int unused[8];
    s16 sweepSide;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ownTaskHeld = (ShownEffectTask *)&effectTasks[currentEffectTask];
    sweepSide = (ownTaskHeld->stepC >> 1) * 2 + (-1);
    turnAngles[0] = PsxSin(ownTaskHeld->frame * 256) / 40 * sweepSide;
    sweepAngles[0] = turnAngles[0];
    turnAngles[1] = (PsxSin(ownTaskHeld->frame * 128) >> 5) * sweepSide;
    sweepAngles[1] = turnAngles[1];
    angleZ = 0;
    sweepZWord = angleZ;
    turnAngles[0] -= 0x400;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    PsxMulMatrix0((PsxMatrix *)searchBeamMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    curScaleY = ownTaskHeld->valueC;
    scaleZ = ownTaskHeld->stepC % 2 ? 0x1e00 : 0x1400;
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
        searchBeamModel = GetDrawingOfSet(1, searchBeamSet);
    } else {
        searchBeamModel = GetDrawingOfSet(0, searchBeamSet);
    }
    searchBeamFade = !(ownTaskHeld->stepC % 2) ? 0x1000 - searchBeamLight * 32 : 0x1000 - searchBeamLight * 24;
    searchBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&searchBeamModel, battleOrderingTable + 112, 12, searchBeamPacketPointer);
    if (battlePaused) {
        return;
    }
    if (!(ownTaskHeld->stepC % 2)) {
        sparkHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSearchBeamSpark)];
        sparkHeld->x = ownTaskHeld->x;
        sparkHeld->y = ownTaskHeld->y;
        sparkHeld->z = ownTaskHeld->z;
        beamEnd[0] = 0;
        beamEnd[1] = 0;
        farEndZ = ownTaskHeld->valueE;
        PsxRotMatrixYXZ((EffectScratchVector *)sweepAngles, (PsxMatrix *)modelMatrix);
        PsxMulMatrix0((PsxMatrix *)searchBeamMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
        *(int *)((char *)shift + 2) = sparkHeld->x;
        *(int *)((char *)shift + 6) = sparkHeld->y;
        *(int *)((char *)shiftZRoom + 2) = sparkHeld->z;
        PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
        PsxRotTransSV((EffectScratchVector *)beamEnd, (EffectScratchVector *)((int)sparkHeld + 4), &flag);
        sparkHeld->stepX = 0;
        sparkHeld->stepY = ownTaskHeld->stepY;
        sparkHeld->stepZ = 0;
    }
    if (ownTaskHeld->frame < 8) {
        searchBeamLight++;
    }
    if (ownTaskHeld->frame > 24) {
        searchBeamLight--;
    }
    ownTaskHeld->frame++;
    if (ownTaskHeld->frame == 32) {
        ownTaskHeld->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one spark at the end of a search beam.
 * HOW: Shows the sprite once; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055E97A ff7 DrawSearchBeamSpark */
void DrawSearchBeamSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    searchBeamSparkAnimation = GetSecondOfSet(2, searchBeamSet);
    searchBeamSparkTexture = GetSpriteOfSet(2, searchBeamSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    searchBeamSparkFrame = task->frame;
    searchBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&searchBeamSparkAnimation, battleOrderingTable + 112, 12, searchBeamPacketPointer);
    if (!battlePaused && searchBeamSparkAnimation) {
        task->frame++;
        if (task->frame >= searchBeamSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

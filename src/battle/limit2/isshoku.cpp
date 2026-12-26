#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Gauntlet into the battle's drawings, unless
 *      they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources. Loads the sounds of the attack too.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004AD8C0 ff7 LoadGauntletDrawings */
void LoadGauntletDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !gauntletDrawings) {
        setSize = 2;
        fileTable = gauntletFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("LIMIT2/ISSHOKU", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&gauntletDrawings, (void *)owner);
        LoadSoundSets(gauntletSounds);
    }
}

/* WHAT IT DOES: Starts the effect of Gauntlet, the limit break in which light is drawn together
 *      and spreads over the enemies.
 * HOW: Loads the drawings, sets the size of the dome to a half and both fades to nothing, then
 *      starts the task.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004AD961 ff7 StartGauntlet */
int StartGauntlet(int targetMask, int actor)
{
    LoadGauntletDrawings();
    gauntletPacket = (PsxTexturedPacket *)psxPacketBuffer;
    gauntletDomeLight = 0;
    gauntletDomeSize = 0x800;
    gauntletGlowLight = 0;
    StartGauntletTask(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the task that runs Gauntlet and finds the middle of the targets.
 * HOW: The attacker is noted in the task but not used.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004AD9A2 ff7 StartGauntletTask */
void StartGauntletTask(int targetMask, int actor)
{
    EffectTask *task;

    gauntletTargets = targetMask;
    GetTargetsCentre(targetMask, (PointWork *)&gauntletCentreX);
    task = &effectTasks[StartEffectTask((int)RunGauntlet)];
    task->otherActor = actor;
}

/* WHAT IT DOES: Task that runs Gauntlet from its first sound to the end.
 * HOW: Frame 20: the sound. Frames 20 to 80: streaks of light run to the middle of the targets,
 *      six a frame at first and fewer later. Frame 30: the slower of the two models, and the
 *      stage turns dark blue. Frame 40: the model that spreads. Frame 80: the targets show the
 *      hit. Frame 100: the stage gets its light back, the sounds are freed and the task ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AD9EC ff7 RunGauntlet */
void RunGauntlet(void)
{
    int curUnused[3];
    MovingEffectTask *child;
    int spareUsed[2];
    s16 i;
    int notUsed[3];
    EffectTask *effect;
    int unused[2];

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (effect->frame == 20) {
            PlaySoundSet(GetTargetsSoundPan(gauntletTargets), 0);
        }
        if (effect->frame == 30) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateGauntletGlow)];
            child->x = gauntletCentreX;
            child->y = gauntletCentreY;
            child->z = gauntletCentreZ;
            stageColourGreen = 0;
            stageColourRed = stageColourGreen;
            stageColourBlue = 64;
            FadeStageBrightness(0x1000, 10);
        }
        if (effect->frame >= 20 && effect->frame < 80) {
            for (i = 0; i < (80 - effect->frame) / 10; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateGauntletStreak)];
                child->x = gauntletCentreX;
                child->y = gauntletCentreY;
                child->z = gauntletCentreZ;
                child->stepX = 0;
                child->stepY = rand() % 0x1000;
                child->stepZ = 0;
            }
        }
        if (effect->frame == 40) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateGauntletDome)];
            child->x = gauntletCentreX;
            child->y = gauntletCentreY;
            child->z = gauntletCentreZ;
        }
        if (effect->frame == 80) {
            for (i = 0; i < 10; i++) {
                if (gauntletTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        effect->frame++;
        if (effect->frame == 100) {
            effect->state = 0xffff;
            FadeStageBrightness(0, 10);
            UnloadSoundEffect(304, 15);
            UnloadSoundEffect(325, 15);
        }
    }
}

/* WHAT IT DOES: Task of the model of Gauntlet that spreads over the targets and rises.
 * HOW: It turns by 128 a frame and grows by 600 a frame for 30 frames, then goes up by 300 a
 *      frame. It comes up from black in 8 frames and goes back over the last 7; the task ends
 *      at 50.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004ADC75 ff7 UpdateGauntletDome */
void UpdateGauntletDome(void)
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
    gauntletDomeTurnY = task->frame * 128;
    PsxRotMatrix((EffectScratchVector *)gauntletDomeTurn, (PsxTurnMatrix *)turnMatrix);
    scaleZ = gauntletDomeSize;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    gauntletDomeRequest = GetDrawingOfSet(0, gauntletDrawings);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    gauntletDomeFade = 0x1000 - gauntletDomeLight * 512;
    gauntletPacket = DrawEffectModel((ModelDrawRequest *)&gauntletDomeRequest, battleOrderingTable + 112, 12, gauntletPacket);
    if (battlePaused) {
    } else {
        if (task->frame < 30) {
            gauntletDomeSize += 600;
        } else {
            task->y -= 300;
        }
        if (task->frame < 8) {
            gauntletDomeLight++;
        }
        if (task->frame > 42) {
            gauntletDomeLight--;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of the second model of Gauntlet, which stays where it is.
 * HOW: It turns by 32 a frame and grows by 200 a frame. It comes up from black in 8 frames and
 *      goes back from frame 44; the task ends at 60.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004ADE23 ff7 UpdateGauntletGlow */
void UpdateGauntletGlow(void)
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
    gauntletGlowRequest = GetDrawingOfSet(1, gauntletDrawings);
    gauntletGlowTurnY = task->frame * 32;
    PsxRotMatrix((EffectScratchVector *)gauntletGlowTurn, (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->frame * 200 + 0x800;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    gauntletGlowFade = 0x1000 - gauntletGlowLight * 256;
    gauntletPacket = DrawEffectModel((ModelDrawRequest *)&gauntletGlowRequest, battleOrderingTable + 112, 12, gauntletPacket);
    if (battlePaused) {
    } else {
        if (task->frame < 8) {
            gauntletGlowLight += 2;
        }
        if (task->frame >= 44) {
            gauntletGlowLight--;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of a streak of light that runs to the middle in Gauntlet.
 * HOW: A line from black to grey on a chance direction. For 10 frames both ends come nearer,
 *      the outer one from 8000 and the inner one from 2000. The packet is always blended; the
 *      other way was left in the code but never runs.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004ADFAC ff7 UpdateGauntletStreak */
void UpdateGauntletStreak(void)
{
    u8 colourBytes[4];
    int projectionFlagsNow;
    s16 innerEnd[2];
    s16 curInnerDistance;
    s16 outerEnd[2];
    s16 outerDistance;
    int thisAverageDepth;
    int matrixNow[4];
    int shiftXYBuffer[2];
    int matrixDepth[2];
    int screenPlace;
    EffectTask *taskNow;
    PsxShadedQuadBytes *line;

    taskNow = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)((int)taskNow + 12), (PsxMatrix *)matrixNow);
    *(int *)((char *)shiftXYBuffer + 2) = taskNow->x;
    *(int *)((char *)shiftXYBuffer + 6) = taskNow->y;
    *(int *)((char *)matrixDepth + 2) = taskNow->z;
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    UpdateGteMatrices();
    outerDistance = (10 - taskNow->frame) * 800;
    outerEnd[1] = 0;
    outerEnd[0] = outerEnd[1];
    PsxRotTransSV((EffectScratchVector *)outerEnd, (EffectScratchVector *)outerEnd, &projectionFlagsNow);
    curInnerDistance = (10 - taskNow->frame) * 200;
    innerEnd[1] = 0;
    innerEnd[0] = innerEnd[1];
    PsxRotTransSV((EffectScratchVector *)innerEnd, (EffectScratchVector *)innerEnd, &projectionFlagsNow);
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    line = (PsxShadedQuadBytes *)gauntletPacket;
    line->tag = line->tag & 0xffffff | 0x4000000;
    line->code = 80;
    if (1) {
        line->code = line->code | 2;
        colourBytes[3] = line->code;
    } else {
        line->code = line->code & ~0x2;
        colourBytes[3] = line->code;
    }
    thisAverageDepth = PsxTransformCorner0((ScratchCorners *)outerEnd, (int)&screenPlace, &projectionFlagsNow);
    if (thisAverageDepth > 0) {
        line->blue0 = 0;
        line->green0 = 0;
        line->red0 = 0;
        line->blue1 = 128;
        line->green1 = 128;
        line->red1 = 128;
        PsxTransformCorner1((EffectScratchVector *)innerEnd, (int)&screenPlace, &projectionFlagsNow);
        DrawPsxPrimitive((PsxPacket *)line);
    }
    if (battlePaused) {
    } else {
        taskNow->frame++;
        if (taskNow->frame == 10) {
            taskNow->state = 0xffff;
        }
    }
}

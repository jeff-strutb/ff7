#include "game.h"

/* WHAT IT DOES: Loads the models of All Creation, Yuffie's last limit break.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 2 entries from the folder `limit3/sinra` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004B2EB0 ff7 LoadAllCreationDrawings */
void LoadAllCreationDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !allCreationDrawings) {
        fileCount = 2;
        theFileList = allCreationFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/SINRA", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&allCreationDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Works out one point of the beam's model between its first and its last shape.
 * HOW: Goes a number of quarters from the one list of points to the other.
 * Entry: the number of the point; its normal, which is not used; where the point goes.
 * Exit: nothing; the point is set. */
/* @implements 0x004B2F40 ff7 ShapeAllCreationBeam */
void ShapeAllCreationBeam(int index, int normal, FloatVector *point)
{
    float part;
    PsxShortVector *toPoint;
    PsxShortVector *fromPoint;

    part = (float)allCreationShapeStep / 4.0f;
    fromPoint = (PsxShortVector *)((int)allCreationBallPoints + index * 8);
    toPoint = (PsxShortVector *)((int)allCreationBeamPoints + index * 8);
    point->x = (float)fromPoint->x + (float)(toPoint->x - fromPoint->x) * part;
    point->y = (float)fromPoint->y + (float)(toPoint->y - fromPoint->y) * part;
    point->z = (float)fromPoint->z + (float)(toPoint->z - fromPoint->z) * part;
}

/* WHAT IT DOES: Starts All Creation; it stands in the table of limit break effects.
 * HOW: Loads the drawings, brings the model of the beam to its first shape and starts the
 *      effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004B2FF9 ff7 StartAllCreationAction */
int StartAllCreationAction(int targets, int attacker)
{
    DrawingList *beamModel;

    LoadAllCreationDrawings();
    beamModel = GetDrawingOfSet(1, allCreationDrawings);
    if (beamModel) {
        allCreationShapeStep = 0;
        ForEachVertexWithNormal((int)ShapeAllCreationBeam, (DrawnPolygonSet *)beamModel->contents);
    }
    StartAllCreation(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of All Creation.
 * HOW: Notes the targets and their middle; the task is given the attacker, and the effect takes
 *      over the camera.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004B304F ff7 StartAllCreation */
void StartAllCreation(int targets, int attacker)
{
    EffectTask *newTask;

    allCreationTargets = targets;
    GetTargetsCentre(targets, (PointWork *)&allCreationTargetX);
    newTask = &effectTasks[StartEffectTask((int)DirectAllCreationTask)];
    newTask->otherActor = attacker;
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Directs All Creation: the ball of light that becomes a beam, the rings round
 *      Yuffie, the flash of the screen and the hit.
 * HOW: At frame 40 the ball starts 360 before her middle in the direction of the targets, and
 *      the stage goes dark. Three rings close in at the frames 40, 50 and 60. The screen
 *      flashes at frame 85. The hit is told at frame 155, and at 185 the light and the camera
 *      are given back.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B30A0 ff7 DirectAllCreationTask */
void DirectAllCreationTask(void)
{
    int ownUnused[11];
    MovingEffectTask *newTask;
    int notUsed;
    s16 i;
    int spare[3];
    ShownEffectTask *current;
    int unused[4];

    current = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (current->frame == 40) {
            GetActorBonePosition(current->valueF, battleActorStates[current->valueF].centerPart, (PointWork *)((int)current + 4));
            current->y -= 200;
            current->valueC = PsxArcTan(allCreationTargetX - current->x, allCreationTargetZ - current->z);
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAllCreationBeamTask)];
            newTask->valueC = current->valueC;
            newTask->stepX = PsxSin(current->valueC) * 120 >> 12;
            newTask->stepZ = PsxCos(current->valueC) * 120 >> 12;
            newTask->x = current->x;
            newTask->y = current->y;
            newTask->z = current->z;
            newTask->x += newTask->stepX * 3;
            newTask->z += newTask->stepZ * 3;
            stageColourBlue = 24;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0x1000, 40);
            PlayBattleSoundAtActor(310, current->valueF, 0);
        }
        if (current->frame >= 40 && (current->frame < 70 && !(current->frame % 10))) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAllCreationRingTask)];
            newTask->x = current->x;
            newTask->y = 0;
            newTask->z = current->z;
        }
        if (current->frame == 85) {
            StartEffectTask((int)FlashAllCreationScreenTask);
            PlayBattleSoundAtActor(374, current->valueF, 0);
        }
        if (current->frame == 155) {
            for (i = 0; i < 10; i++) {
                if (allCreationTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        current->frame++;
        if (current->frame == 185) {
            FadeStageBrightness(0, 10);
            cinematicEffectActive = 0;
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a ring that closes in on Yuffie as she gathers her strength.
 * HOW: It shrinks from its largest size to nothing in twenty frames while it comes out of
 *      black.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B3380 ff7 DrawAllCreationRingTask */
void DrawAllCreationRingTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int widthX;
    int heightY;
    int scaleZNow;
    int unused;

    task = &effectTasks[currentEffectTask];
    allCreationRingModel = GetDrawingOfSet(0, allCreationDrawings);
    PsxRotMatrix((EffectScratchVector *)allCreationRingAngles, (PsxTurnMatrix *)turnMatrix);
    scaleZNow = 0x6000 - task->frame * 0x4b0;
    heightY = scaleZNow;
    widthX = heightY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&widthX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)curMoveZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    allCreationRingFade = 0x1000 - task->frame * 200;
    allCreationPacketPointer = DrawEffectModel((ModelDrawRequest *)&allCreationRingModel, battleOrderingTable + 112, 12, allCreationPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of light, which stretches into a beam towards the targets.
 * HOW: The model is turned by 64 for each frame and stretched by allCreationBeamScaleX and the
 *      two values after it. It grows for 40 frames; from frame 45 its shape goes over to the
 *      beam in four frames, and then its long side gets longer by 800 a frame. From frame 70
 *      the other two sides close. Frame 80 sets the flag 8 of the model, and the slot is freed
 *      at 90. Each empty if (0) is a test the compiler left out: no code of it is left, only a
 *      gap in the order the registers are used.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B34C2 ff7 DrawAllCreationBeamTask */
void DrawAllCreationBeamTask(void)
{
    int ownUnused[2];
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    int unused[2];
    s16 shapeStep;
    ShownEffectTask *taskNow;
    int screenMatrix[15];

    taskNow = (ShownEffectTask *)&effectTasks[currentEffectTask];
    allCreationBeamModel = GetDrawingOfSet(1, allCreationDrawings);
    allCreationBeamSpin = taskNow->frame * 64;
    PsxRotMatrix((EffectScratchVector *)allCreationBeamAngles, (PsxTurnMatrix *)turnMatrix);
    PsxRotMatrixY(taskNow->valueC, (PsxMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&allCreationBeamScaleX);
    *(int *)((char *)shiftXY + 2) = taskNow->x;
    *(int *)((char *)shiftXY + 6) = taskNow->y;
    *(int *)((char *)moveZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    allCreationBeamFade = allCreationBeamLight;
    allCreationPacketPointer = DrawEffectModel((ModelDrawRequest *)&allCreationBeamModel, battleOrderingTable + 112, 12, allCreationPacketPointer);
    if (battlePaused) {
        return;
    }
    if (taskNow->frame < 40) {
        allCreationBeamScaleZ = PsxSin(taskNow->frame * 25) * 0xe10 >> 12;
        allCreationBeamScaleY = allCreationBeamScaleZ;
        allCreationBeamScaleX = allCreationBeamScaleY;
    }
    if (taskNow->frame >= 45 && taskNow->frame < 70) {
        shapeStep = taskNow->frame - 45;
        if (shapeStep < 4) {
            allCreationShapeStep = shapeStep + 1;
            if (allCreationBeamModel) {
                ForEachVertexWithNormal((int)ShapeAllCreationBeam, (DrawnPolygonSet *)allCreationBeamModel->contents);
            }
        } else {
            allCreationBeamScaleY += 800;
        }
    }
    if (taskNow->frame >= 70) {
        allCreationBeamScaleZ -= 180;
        allCreationBeamScaleX = allCreationBeamScaleZ;
    }
    if (taskNow->frame == 80) {
        allCreationBeamModelFlags |= 8;
    }
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    taskNow->frame++;
    if (taskNow->frame == 90) {
        taskNow->state = 0xffff;
    }
}

/* WHAT IT DOES: Lets the whole screen flash when the beam reaches the targets.
 * HOW: The light starts at 240, falls by 8 for thirty frames, rises again for ten and falls
 *      from frame 55 on. Red gets a value on top that dies away sooner, 240 being the most.
 *      Both values are set only by the program's own data, so a second use would start from
 *      where the first one ended.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B36ED ff7 FlashAllCreationScreenTask */
void FlashAllCreationScreenTask(void)
{
    s16 redLight;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    redLight = allCreationExtraRed + allCreationScreenLight;
    if (redLight > 240) {
        redLight = 240;
    }
    battlePacketPointer = AddScreenColour(redLight, allCreationScreenLight, allCreationScreenLight);
    if (battlePaused) {
    } else {
        if (task->frame < 30) {
            allCreationScreenLight -= 8;
        }
        if (task->frame >= 30 && task->frame < 40) {
            allCreationScreenLight += 24;
        }
        if (task->frame >= 55) {
            allCreationScreenLight -= 8;
        }
        if (allCreationExtraRed > 0) {
            allCreationExtraRed -= 6;
        }
        task->frame++;
        if (task->frame == 86) {
            task->state = 0xffff;
        }
    }
}

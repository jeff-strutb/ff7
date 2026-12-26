#include "game.h"

/* WHAT IT DOES: Loads the drawings of the atomic blast: 26 models and sprites from the folder
 *      SPECIAL/ATMIC.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0054B0C0 ff7 LoadAtomicDrawings */
void LoadAtomicDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !atomicDrawings) {
        fileCount = 26;
        files = atomicFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/ATMIC", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&atomicDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the atomic blast, an attack of an enemy: a glowing ball rises, sends a
 *      beam at the target and the target is torn by explosions.
 * HOW: Loads the drawings when needed, starts the effect for every target with a pause of 4 and
 *      plays the first sound at the attacker.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0054B150 ff7 PlayAtomic */
void PlayAtomic(int targetMask, int attacker)
{
    LoadAtomicDrawings();
    ForEachTarget(targetMask, attacker, 4, (int)StartAtomicOnTarget);
    PlayBattleSoundAtActor(207, attacker, 0);
}

/* WHAT IT DOES: Starts the task of the atomic blast for one target.
 * HOW: The task keeps the middle of the attacker and, where other tasks hold their movement,
 *      the middle of the target.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0054B185 ff7 StartAtomicOnTarget */
void StartAtomicOnTarget(int targetArg, int attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunAtomic)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the atomic blast on one target frame by frame.
 * HOW: Frame 0 lays the glowing ground and fades the stage to black. Frames 10 to 25 send out
 *      four rings of smoke, frame 20 starts the ball, which rises from a height of 400. In
 *      frames 30 to 37 domes with lightning burst from the ground at random places. Frame 30
 *      aims a matrix from the ball to the target, sends the beam from a point 600 in front of
 *      the ball and shows a light at both of its ends. In frame 50 six sparks start to circle
 *      the target. Hits follow in frames 51 to 79 and explosions in frames 87 to 93. In frame
 *      90 the battle is told of the hit and the stage gets light again; the task ends at 100.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054B1FB ff7 RunAtomic */
void RunAtomic(void)
{
    int projectionFlagsKept;
    s16 offsetUsed[2];
    s16 directionZ;
    MovingEffectTask *newTask;
    s16 sparkIndex;
    s16 myDistance;
    MovingEffectTask *task;
    s16 beamOffset[2];
    s16 toTargetZ;
    MovingEffectTask *secondTask;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicGround)];
            newTask->x = 0;
            newTask->y = 0;
            newTask->z = 0;
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0x1000, 20);
        }
        if (task->frame == 20) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicBall)];
            atomicBallTask = newTask;
            newTask->x = 0;
            newTask->y = 0xfe70;
            newTask->z = 0;
            newTask->stepY = 0xff74;
        }
        if (task->frame >= 10 && (task->frame < 30 && !(task->frame % 5))) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicSmokeRing)];
            newTask->x = 0;
            newTask->y = 0;
            newTask->z = 0;
        }
        if (task->frame >= 30 && task->frame < 38) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicLightning)];
            newTask->x = rand() % 0xfa0 - 0x7d0;
            newTask->y = 0;
            newTask->z = rand() % 0xfa0 - 0x7d0;
            newTask->stepC = rand() % 2;
            secondTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicDome)];
            secondTask->x = newTask->x;
            secondTask->y = 0;
            secondTask->z = newTask->z;
        }
        if (task->frame == 30) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicLight)];
            offsetUsed[0] = task->stepX - atomicBallTask->x;
            offsetUsed[1] = task->stepY - atomicBallTask->y;
            directionZ = task->stepZ - atomicBallTask->z;
            BuildDirectionMatrix((PsxMatrix *)offsetUsed, (PsxMatrix *)atomicAimMatrix);
            atomicAimPlaceX = atomicBallTask->x;
            atomicAimPlaceY = atomicBallTask->y;
            atomicAimPlaceZ = atomicBallTask->z;
            PsxSetRotMatrix((PsxTurnMatrix *)atomicAimMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)atomicAimMatrix);
            offsetUsed[0] = 0;
            offsetUsed[1] = 0;
            directionZ = 600;
            PsxRotTransSV((EffectScratchVector *)offsetUsed, (EffectScratchVector *)((int)newTask + 4), &projectionFlagsKept);
            newTask->stepC = 0;
            secondTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicBeam)];
            beamOffset[0] = task->stepX - newTask->x;
            beamOffset[1] = task->stepY - newTask->y;
            toTargetZ = task->stepZ - newTask->z;
            myDistance = PsxSquareRoot0(beamOffset[0] * beamOffset[0] + beamOffset[1] * beamOffset[1] + toTargetZ * toTargetZ);
            secondTask->valueD = (myDistance << 12) / 900;
            secondTask->x = newTask->x;
            secondTask->y = newTask->y;
            secondTask->z = newTask->z;
            secondTask->stepX = 0;
            secondTask->stepY = 0xfc00;
            secondTask->stepZ = 0x400;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicLight)];
            newTask->x = task->stepX;
            newTask->y = task->stepY;
            newTask->z = task->stepZ;
            newTask->stepC = 1;
        }
        if (task->frame == 50) {
            for (sparkIndex = 0; sparkIndex < 6; sparkIndex++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicSpark)];
                newTask->x = task->stepX;
                newTask->y = task->stepY;
                newTask->z = task->stepZ;
                newTask->stepY = 0;
                newTask->stepX = 0;
                newTask->stepZ = sparkIndex * 170 - 512;
                newTask->valueC = rand() % 0x1000;
                newTask->valueD = rand() % 4 * 512 + 0x1800;
            }
        }
        if (task->frame > 50 && task->frame < 80) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicHit)];
            GetActorBonePosition(task->target, battleActorStates[task->target].centerPart, (PointWork *)((int)newTask + 4));
            newTask->x += rand() % 1000 - 500;
            newTask->y += rand() % 1000 - 500;
            newTask->z += rand() % 1000 - 500;
            newTask->stepC = rand() % 4;
        }
        if (task->frame > 86 && task->frame < 94) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAtomicHit)];
            GetActorBonePosition(task->target, battleActorStates[task->target].centerPart, (PointWork *)((int)newTask + 4));
            newTask->x += rand() % 1000 - 500;
            newTask->y += rand() % 1000 - 500;
            newTask->z += rand() % 1000 - 500;
            newTask->stepC = 4;
        }
        if (task->frame == 90) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(250, task->target, 0);
            FadeStageBrightness(0, 20);
        }
        task->frame++;
        if (task->frame == 100) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a hit or an explosion on the target.
 * HOW: The number in stepC picks one of four hits or, as number 4, the explosion at double
 *      size. Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054B953 ff7 DrawAtomicHit */
void DrawAtomicHit(void)
{
    int pictures;
    int pictureB;
    int thirdHit;
    int fourthHit;
    int thisExplosion;
    ShownEffectTask *hit;

    hit = (ShownEffectTask *)&effectTasks[currentEffectTask];
    pictures = 21;
    pictureB = 22;
    thirdHit = 23;
    fourthHit = 24;
    thisExplosion = 25;
    PlaceScaledBillboard((EffectScratchVector *)((int)hit + 4), hit->stepC - 4 ? 0x2000 : 0x4000, 0);
    atomicHitFrame = hit->frame;
    atomicHitAnimation = GetSecondOfSet(*(int *)((char *)&pictures + hit->stepC * 4), atomicDrawings);
    atomicHitTexture = GetSpriteOfSet(*(int *)((char *)&pictures + hit->stepC * 4), atomicDrawings);
    atomicPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&atomicHitAnimation, battleOrderingTable + 112, 12, atomicPacketPointer);
    if (!battlePaused && atomicHitAnimation) {
        hit->frame++;
        if (hit->frame == atomicHitAnimation->kind->frameCount) {
            hit->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the electric beam from the ball to the target.
 * HOW: The sprite is turned with the aiming matrix and stretched along its length so that it
 *      reaches the target. A table gives the frame of the sprite for each of the 48 frames.
 * Entry: none; reads the running effect task; valueD is the length, 0x1000 for 900 units.
 * Exit: nothing. */
/* @implements 0x0054BA72 ff7 DrawAtomicBeam */
void DrawAtomicBeam(void)
{
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    ShownEffectTask *beam;
    int ownViewMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    beam = (ShownEffectTask *)&effectTasks[currentEffectTask];
    atomicBeamAnimation = GetSecondOfSet(19, atomicDrawings);
    atomicBeamTexture = GetSpriteOfSet(19, atomicDrawings);
    PsxRotMatrix((EffectScratchVector *)((int)beam + 12), (PsxTurnMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)atomicAimMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    scaleY = beam->valueD;
    curScaleZ = 0x2000;
    scale = curScaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixPlace + 2) = beam->x;
    *(int *)((char *)matrixPlace + 6) = beam->y;
    *(int *)((char *)shiftZ + 2) = beam->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    atomicBeamFrame = atomicBeamFrames[beam->frame];
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&atomicBeamAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        beam->frame++;
        if (beam->frame == 48) {
            beam->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark that circles the target.
 * HOW: The spark is 800 away from the target on a circle that is turned by the angles of the
 *      task; valueC is its place on the circle and grows by 256 a frame. Fades out from frame
 *      22 and ends at 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054BBBF ff7 DrawAtomicSpark */
void DrawAtomicSpark(void)
{
    int projectionFlagsKept;
    s16 point[2];
    s16 pointZUsed;
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    s16 level;
    ShownEffectTask *oneTask;

    oneTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    atomicSparkAnimation = GetSecondOfSet(20, atomicDrawings);
    atomicSparkTexture = GetSpriteOfSet(20, atomicDrawings);
    level = oneTask->frame < 22 ? 8 : 30 - oneTask->frame;
    point[0] = PsxCos(oneTask->valueC) * 800 >> 12;
    pointZUsed = PsxSin(oneTask->valueC) * 800 >> 12;
    point[1] = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)oneTask + 12), (PsxMatrix *)matrix);
    *(int *)((char *)matrixPlace + 2) = oneTask->x;
    *(int *)((char *)matrixPlace + 6) = oneTask->y;
    *(int *)((char *)shiftZ + 2) = oneTask->z;
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxRotTransSV((EffectScratchVector *)point, (EffectScratchVector *)point, &projectionFlagsKept);
    PlaceScaledBillboard((EffectScratchVector *)point, oneTask->valueD, 0);
    atomicSparkBlue = level * 16;
    atomicSparkGreen = atomicSparkBlue;
    atomicSparkRed = atomicSparkGreen;
    atomicPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&atomicSparkAnimation, battleOrderingTable + 112, 12, atomicPacketPointer);
    if (battlePaused) {
    } else {
        oneTask->valueC += 256;
        oneTask->frame++;
        if (oneTask->frame == 30) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light at an end of the beam.
 * HOW: stepC is 0 at the ball and 1 at the target, where another picture is shown twice as
 *      large. The size flickers every other frame. Ends after 48 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054BD75 ff7 DrawAtomicLight */
void DrawAtomicLight(void)
{
    int pictures;
    int targetPicture;
    ShownEffectTask *light;

    light = (ShownEffectTask *)&effectTasks[currentEffectTask];
    pictures = 17;
    targetPicture = 18;
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), (light->stepC ? 0x2000 : 0x1000) + light->frame % 2 * 0x400, -800);
    atomicLightAnimation = GetSecondOfSet(*(int *)((char *)&pictures + light->stepC * 4), atomicDrawings);
    atomicLightTexture = GetSpriteOfSet(*(int *)((char *)&pictures + light->stepC * 4), atomicDrawings);
    atomicPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&atomicLightAnimation, battleOrderingTable + 112, 12, atomicPacketPointer);
    if (!battlePaused) {
        light->frame++;
        if (light->frame == 48) {
            light->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a dome of light that swells from the ground, with a light at its middle.
 * HOW: Grows by 400 a frame and turns about the upright axis. Three models make up the dome;
 *      the third one fades the other way round, by a full fade level. Fades out from frame 20
 *      and ends at 28.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054BE79 ff7 DrawAtomicDome */
void DrawAtomicDome(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int thisMatrixPlaceZ[2];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    atomicDomeLightAnimation = GetSecondOfSet(18, atomicDrawings);
    atomicDomeLightTexture = GetSpriteOfSet(18, atomicDrawings);
    atomicDomeBrightness = task->frame < 20 ? 8 : 28 - task->frame;
    angleZ = 0;
    theTurn[0] = angleZ;
    theTurn[1] = task->frame * 64;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    atomicDomeScaleZ = task->frame * 400;
    atomicDomeScaleY = atomicDomeScaleZ;
    atomicDomeScaleX = atomicDomeScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&atomicDomeScaleX);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    atomicDomeModelFlags = 8;
    atomicDomeFade = atomicDomeBrightness * 16;
    atomicDomeModel = GetDrawingOfSet(7, atomicDrawings);
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicDomeModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    atomicDomeModel = GetDrawingOfSet(8, atomicDrawings);
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicDomeModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    atomicDomeModelFlags = 136;
    atomicDomeFade = 0x1000 - atomicDomeBrightness * 512;
    atomicDomeModel = GetDrawingOfSet(9, atomicDrawings);
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicDomeModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->frame % 2 * 0x400 + 0x1000, 0);
    atomicPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&atomicDomeLightAnimation, battleOrderingTable + 112, 12, atomicPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 28) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the lightning that breaks out of the ground with a dome.
 * HOW: stepC picks one of two sprites. A table gives the frame of the sprite for each of the 28
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054C10F ff7 DrawAtomicLightning */
void DrawAtomicLightning(void)
{
    int pictures;
    int secondPicture;
    ShownEffectTask *lightning;

    lightning = (ShownEffectTask *)&effectTasks[currentEffectTask];
    pictures = 14;
    secondPicture = 15;
    PlaceScaledBillboard((EffectScratchVector *)((int)lightning + 4), 0x1800, 0);
    atomicLightningFrame = atomicLightningFrames[lightning->frame];
    atomicLightningAnimation = GetSecondOfSet(*(int *)((char *)&pictures + lightning->stepC * 4), atomicDrawings);
    atomicLightningTexture = GetSpriteOfSet(*(int *)((char *)&pictures + lightning->stepC * 4), atomicDrawings);
    atomicPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&atomicLightningAnimation, battleOrderingTable + 112, 12, atomicPacketPointer);
    if (!battlePaused) {
        lightning->frame++;
        if (lightning->frame == 28) {
            lightning->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a ring of smoke that runs out over the ground.
 * HOW: Gets wider and flatter while it turns about the upright axis and gets darker by 4 a
 *      frame. Ends after 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054C1FA ff7 DrawAtomicSmokeRing */
void DrawAtomicSmokeRing(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int ringMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    atomicSmokeRingModel = GetDrawingOfSet(12, atomicDrawings);
    myTurnZ = 0;
    ownTurn[0] = myTurnZ;
    ownTurn[1] = task->frame * 64;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)ringMatrix);
    atomicSmokeRingScaleZ = task->frame * 250 + 0x800;
    atomicSmokeRingScaleX = atomicSmokeRingScaleZ;
    atomicSmokeRingScaleY = 0x4000 - task->frame * 800;
    PsxScaleMatrix((PsxMatrix *)ringMatrix, (ScaleWork *)&atomicSmokeRingScaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)ringMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    atomicSmokeRingFade = 128 - task->frame * 4;
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicSmokeRingModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the glowing ball of the atomic blast and lets it rise.
 * HOW: An outer shell, one of five models picked by a table, stands around two inner models; a
 *      dark ball that turns is drawn within them. The shell stays the same while the ball
 *      rises. The rise slows by 10 a frame until it stops, then the shell starts to change. The
 *      ball fades from frame 73 on and ends at 80. The counter of the fade is never set back,
 *      so when the attack is used again the ball starts out faded.
 * Entry: none; reads the running effect task; stepY is the speed of the rise.
 * Exit: nothing. */
/* @implements 0x0054C360 ff7 DrawAtomicBall */
void DrawAtomicBall(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    int shells;
    int shellB;
    int thirdShell;
    int fourthShell;
    int shellE;
    ShownEffectTask *ball;
    int curViewMatrix[8];

    ball = (ShownEffectTask *)&effectTasks[currentEffectTask];
    shells = 2;
    shellB = 3;
    thirdShell = 4;
    fourthShell = 5;
    shellE = 6;
    myTurnZ = 0;
    ownTurn[1] = myTurnZ;
    ownTurn[0] = ownTurn[1];
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)atomicShellScale);
    *(int *)((char *)shiftXY + 2) = ball->x;
    *(int *)((char *)shiftXY + 6) = ball->y;
    *(int *)((char *)shiftZBuffer + 2) = ball->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    atomicShellFade = (8 - atomicBallFadeSteps) * 16;
    atomicShellModel = GetDrawingOfSet(*(int *)((char *)&shells + atomicShellOrder[atomicShellStep] * 4), atomicDrawings);
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicShellModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    PsxSetFarColour(0, 0, 0);
    atomicCoreFade = atomicBallFadeSteps * 512;
    atomicCoreModel = GetDrawingOfSet(10, atomicDrawings);
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicCoreModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    atomicCoreModel = GetDrawingOfSet(11, atomicDrawings);
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicCoreModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    ownTurn[0] = 0;
    myTurnZ = ball->frame * 64;
    ownTurn[1] = myTurnZ;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)atomicCoreScale);
    *(int *)((char *)shiftXY + 2) = ball->x;
    *(int *)((char *)shiftXY + 6) = ball->y;
    *(int *)((char *)shiftZBuffer + 2) = ball->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    atomicCoreModel = GetDrawingOfSet(1, atomicDrawings);
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicCoreModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    if (battlePaused) {
    } else {
        if (ball->stepY < 0) {
            ball->y += ball->stepY;
            ball->stepY += 10;
        }
        if (!ball->stepY) {
            atomicShellStep = atomicShellStep == 32 ? 1 : atomicShellStep + 1;
        }
        if (ball->frame > 72) {
            atomicBallFadeSteps++;
        }
        ball->stepC = atomicBallFadeSteps;
        ball->frame++;
        if (ball->frame == 80) {
            ball->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the glowing ground under the battle.
 * HOW: Spreads for 8 frames to three times its size and stays. Fades from frame 93 on and ends
 *      at 100. The counter of the fade is never set back, so when the attack is used again the
 *      ground starts out faded.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054C6A5 ff7 DrawAtomicGround */
void DrawAtomicGround(void)
{
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    Matrix matrix = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    atomicGroundModel = GetDrawingOfSet(0, atomicDrawings);
    atomicGroundScaleZ = task->frame < 8 ? task->frame * 0x600 : 0x3000;
    atomicGroundScaleY = atomicGroundScaleZ;
    atomicGroundScaleX = atomicGroundScaleY;
    PsxScaleMatrix((PsxMatrix *)&matrix, (ScaleWork *)&atomicGroundScaleX);
    *(int *)((char *)&matrix + 18) = task->x;
    *(int *)((char *)&matrix + 22) = task->y;
    *(int *)((char *)&matrix + 26) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    atomicGroundFade = atomicGroundFadeSteps * 512;
    atomicPacketPointer = DrawEffectModel((ModelDrawRequest *)&atomicGroundModel, battleOrderingTable + 112, 12, atomicPacketPointer);
    if (battlePaused) {
        return;
    }
    if (task->frame > 92) {
        atomicGroundFadeSteps++;
    }
    task->frame++;
    if (task->frame == 100) {
        task->state = 0xffff;
    }
}

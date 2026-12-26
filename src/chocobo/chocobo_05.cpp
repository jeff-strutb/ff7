#include "game.h"

/* WHAT IT DOES: Gives the camera settings that marks in the course call for.
 * HOW: Each course has a list of its own.
 * Entry: nonzero for the short course.
 * Exit: the address of the list. */
/* @implements 0x00767830 ff7 GetCourseCameras */
int GetCourseCameras(int shortCourse)
{
    if (!shortCourse) {
        return (int)longCourseCameras;
    }
    return (int)shortCourseCameras;
}

/* WHAT IT DOES: Takes a new camera setting when a racer passes a camera mark.
 * HOW: When the player rides, the camera keeps following and the mark is only noted. Else the
 *      camera looks at the racer that passed, and the setting is copied from the list, unless
 *      the mark is -1.
 * Entry: the number of the setting from 1, or -1, and the number of the racer.
 * Exit: nothing. */
/* @implements 0x00767847 ff7 StartRaceCamera */
void StartRaceCamera(s16 mark, s16 racer)
{
    if (playerInRace == -1) {
        raceCameraMode = 255;
        cameraMarkRacer = racer;
        cameraMarkPassed = mark;
    } else {
        raceCameraRestarts = -1;
        if (mark != -1) {
            watchedRacer = racer;
            scriptedRacer = watchedRacer;
            *(Block20 *)&raceCameraMode = *(Block20 *)((char *)raceCourse->cameraScript + (mark - 1) * 20);
        }
    }
}

/* WHAT IT DOES: Builds the matrix of a camera that stands at one point and looks at another.
 * HOW: Works out how far the line of sight is turned to the side and up, joins the two turns
 *      with a half turn around z, makes a PSX matrix of them, and takes the place of the eye
 *      off.
 * Entry: the matrix to fill, the eye and the point looked at.
 * Exit: nothing. */
/* @implements 0x007678BF ff7 BuildRaceLookMatrix */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BuildRaceLookMatrix(PsxMatrixNode *cameraMatrix, EffectScratchVector *eye, PsxShortVector *target)
{
    int joinedTurns[16];
    int turnXKept[16];
    int rollDegrees;
    int matrixZ[16];
    float yawDegrees;
    int spare[4];
    int oneUpX;
    int upYWord;
    int ownUpZ;
    int myUpRest;
    int thisUnused[21];
    int wholeTurn[16];
    int myAlongX;
    int oneSightY;
    int sightZNow;
    int unused;
    float radians;
    float thePitchDegrees;
    int turnY[16];

    oneUpX = 0;
    upYWord = 0xfff;
    ownUpZ = 0;
    memset(&myUpRest, 0, 4);
    myAlongX = target->x - eye->x;
    oneSightY = target->y - eye->y;
    sightZNow = target->z - eye->z;
    myAlongX = -myAlongX;
    radians = atan2((float)oneSightY, sqrt((float)(myAlongX * myAlongX + sightZNow * sightZNow)));
    thePitchDegrees = ((float (*)(int))RadiansToDegrees)(*(int *)&radians);
    ((int (*)(int, int))MakeRotationMatrixX)(*(int *)&thePitchDegrees, (int)turnXKept);
    radians = atan2((float)myAlongX, (float)sightZNow);
    yawDegrees = ((float (*)(int))RadiansToDegrees)(*(int *)&radians);
    ((int (*)(int, int))MakeRotationMatrixY)(*(int *)&yawDegrees, (int)turnY);
    rollDegrees = 0x43340000;
    ((int (*)(int, int))MakeRotationMatrixZ)(rollDegrees, (int)matrixZ);
    MultiplyRotation((int)turnY, (int)turnXKept, (int)joinedTurns);
    MultiplyRotation((int)joinedTurns, (int)matrixZ, (int)wholeTurn);
    KeepMatrixRotation((Matrix4 *)wholeTurn);
    FloatMatrixToPsx(cameraMatrix, (Matrix4 *)wholeTurn);
    PsxApplyMatrix((PsxMatrix *)cameraMatrix, eye, (PsxVectorResult *)&myAlongX);
    cameraMatrix->transX = -myAlongX;
    cameraMatrix->transY = -oneSightY;
    cameraMatrix->transZ = -sightZNow;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Moves the camera of the race and chooses which part of the course is drawn.
 * HOW: The usual camera follows behind the camera's racer and looks mostly at the watched
 *      racer; the segment says how much of the course is seen. Kind 1 stands still and looks at
 *      the racer or at a fixed point; kind 2 runs ahead of the racer or behind it and looks
 *      between the two; kind 3 circles the racer, with sizes from the setting; kind 10 circles
 *      the winner after the finish.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00767A60 ff7 UpdateRaceCamera */
void UpdateRaceCamera(void)
{
    ChooseRaceCamera();
    switch (raceCameraMode) {
    default:
        courseViewStart = (cameraRacer + courseSegmentCount + (-10)) % courseSegmentCount;
        courseViewEnd = (courseViewStart + courseSegments[cameraRacer].viewLength) % courseSegmentCount;
        raceEyeWantedY = racerGroundHeight + raceCameraDistances[raceCameraDistance].eyeHeight;
        raceEyeWantedX = (raceEyeWantedX + cameraRacerX - (PsxSin(cameraRacerHeading) >> raceCameraDistances[raceCameraDistance].distanceShift)) / 2;
        raceEyeWantedZ = (raceEyeWantedZ + cameraRacerZ - (-PsxCos(cameraRacerHeading) >> raceCameraDistances[raceCameraDistance].distanceShift)) / 2;
        raceLookWantedY = (raceLookWantedY * 3 + chocoboRacers[watchedRacer].y + raceCameraDistances[raceCameraDistance].targetHeight) / 4;
        raceLookWantedX = (chocoboRacers[watchedRacer].x * 7 + cameraRacerX) / 8;
        raceLookWantedZ = (chocoboRacers[watchedRacer].z * 7 + cameraRacerZ) / 8;
        break;
    case 1:
        *(int *)&raceEyeWantedX = raceCameraEyeXY;
        *(int *)&raceEyeWantedZ = raceCameraEyeZ;
        if (raceCameraChoice) {
            courseViewStart = (chocoboRacers[watchedRacer].segment + courseSegmentCount + (-60)) % courseSegmentCount;
            courseViewEnd = (courseViewStart + 120) % courseSegmentCount;
            raceLookWantedX = chocoboRacers[watchedRacer].x;
            raceLookWantedY = chocoboRacers[watchedRacer].y;
            raceLookWantedZ = chocoboRacers[watchedRacer].z;
        } else {
            courseViewStart = raceCameraStartSegment;
            courseViewEnd = raceCameraEndSegment;
            *(int *)&raceLookWantedX = raceCameraTargetXY;
            *(int *)&raceLookWantedZ = raceCameraTargetZ;
        }
        break;
    case 2:
        if (cameraRacer > chocoboRacers[watchedRacer].segment) {
            courseViewStart = (chocoboRacers[watchedRacer].segment + courseSegmentCount + (-100)) % courseSegmentCount;
            courseViewEnd = cameraRacer + 10;
        } else {
            courseViewStart = cameraRacer - 15;
            courseViewEnd = (chocoboRacers[watchedRacer].segment + courseSegmentCount + 100) % courseSegmentCount;
        }
        raceEyeWantedY = cameraRacerY + raceCameraLift;
        raceEyeWantedX = cameraRacerX - (PsxSin(cameraRacerHeading) >> raceCameraDistances[raceCameraDistance].distanceShift);
        raceEyeWantedZ = cameraRacerZ - (-PsxCos(cameraRacerHeading) >> raceCameraDistances[raceCameraDistance].distanceShift);
        raceLookWantedX = (chocoboRacers[watchedRacer].x + cameraRacerX) / 2;
        raceLookWantedY = (chocoboRacers[watchedRacer].y + cameraRacerY) / 2 + 200;
        raceLookWantedZ = (chocoboRacers[watchedRacer].z + cameraRacerZ) / 2;
        break;
    case 3:
        courseViewStart = (chocoboRacers[watchedRacer].segment + courseSegmentCount + (-60)) % courseSegmentCount;
        courseViewEnd = (courseViewStart + 120) % courseSegmentCount;
        raceEyeWantedX = chocoboRacers[watchedRacer].x;
        raceEyeWantedY = chocoboRacers[watchedRacer].y;
        raceEyeWantedZ = chocoboRacers[watchedRacer].z;
        raceEyeWantedY += PsxCos(raceFrameCount * 16) / *(s16 *)&raceCameraEyeXY + raceCameraRise;
        raceEyeWantedX -= PsxCos(raceFrameCount * 16) / *(s16 *)&raceCameraEyeZ;
        raceEyeWantedZ -= PsxSin(raceFrameCount * 16) / raceCameraStartSegment;
        raceLookWantedX = chocoboRacers[watchedRacer].x;
        raceLookWantedY = chocoboRacers[watchedRacer].y;
        raceLookWantedZ = chocoboRacers[watchedRacer].z;
        break;
    case 10:
        courseViewStart = courseSegmentCount - 20;
        courseViewEnd = 70;
        raceEyeWantedX = chocoboRacers[watchedRacer].x;
        raceEyeWantedY = chocoboRacers[watchedRacer].y;
        raceEyeWantedZ = chocoboRacers[watchedRacer].z;
        raceEyeWantedY += 800;
        raceEyeWantedX -= PsxCos(raceFrameCount * 16) / 6;
        raceEyeWantedZ -= PsxSin(raceFrameCount * 16) / 6;
        raceLookWantedX = chocoboRacers[watchedRacer].x;
        raceLookWantedY = chocoboRacers[watchedRacer].y;
        raceLookWantedZ = chocoboRacers[watchedRacer].z;
        raceLookWantedY += 200;
    }
    ApplyRaceCamera();
}

/* WHAT IT DOES: Prepares the camera's racer for the present kind of camera.
 * HOW: Kind 2 places it once on the segment of the setting, with no speed, half, the full or
 *      twice the speed of the watched racer; all others let it follow that racer. When the race
 *      is over for the player, or when racers stand still in a race the player only watches,
 *      the camera turns to the winner and circles it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076814F ff7 ChooseRaceCamera */
void ChooseRaceCamera(void)
{
    int cameraSpeed;

    if (raceCameraMode == 2) {
        switch (raceCameraChoice) {
        case 0:
            cameraSpeed = 0;
            break;
        case 1:
            cameraSpeed = chocoboRacers[watchedRacer].speed / 2;
            break;
        case 2:
            cameraSpeed = chocoboRacers[watchedRacer].speed;
            break;
        case 3:
            cameraSpeed = chocoboRacers[watchedRacer].speed * 2;
        }
        if (raceCameraRestarts) {
            PlaceCameraRacer(watchedRacer, cameraSpeed, raceCameraStartSegment);
            raceCameraRestarts = 0;
        }
    } else {
        FollowRacerWithCamera(watchedRacer);
    }
    if ((raceStillCount && !playerInRace) || (playerInRace && chocoboRacers[0].finished)) {
        watchedRacer = raceWinner;
        raceCameraMode = 10;
        raceCameraJumps = 1;
    }
}

/* WHAT IT DOES: Smooths the way of the camera and hands its matrix to all that draw.
 * HOW: When the camera jumps, it takes the new place at once. Else the places along x and z go
 *      a quarter of the way each frame and the heights an eighth. The matrix is given to the
 *      PSX routines with its turn transposed, and to the graphics record in floating point
 *      numbers; the matrix from the course to the screen is made last, so the record gets the
 *      camera of the frame before.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00768269 ff7 ApplyRaceCamera */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ApplyRaceCamera(void)
{
    s16 noAngles[2];
    int thisClearedX;
    int clearedY;
    int clearedZ;
    int noRest;
    s16 matrixSpace[2];
    s16 matrixSecondNow[2];
    s16 myMatrixThird[2];
    s16 matrixD[2];
    s16 matrixE[4];
    int matrixMoveKept[2];
    int clearedEnd;
    GraphicsState *this_graphics;

    thisClearedX = 0;
    clearedY = 0;
    clearedZ = 0;
    memset(&noRest, 0, 4);
    clearedEnd = 0;
    noAngles[0] = 0;
    noAngles[1] = 0;
    s16 clearedPair[2] = {0};
    if (raceCameraJumps) {
        *(int *)&raceEyeX = *(int *)&raceEyeWantedX;
        *(int *)&raceEyeZ = *(int *)&raceEyeWantedZ;
        *(int *)&raceLookX = *(int *)&raceLookWantedX;
        *(int *)&raceLookZ = *(int *)&raceLookWantedZ;
        raceCameraJumps = 0;
    }
    matrixSpace[0] = 0;
    matrixSpace[1] = 0;
    matrixSecondNow[0] = 0;
    matrixSecondNow[1] = 0;
    myMatrixThird[0] = 0;
    myMatrixThird[1] = 0;
    matrixD[0] = 0;
    matrixD[1] = 0;
    matrixE[0] = 0;
    *(int *)((char *)matrixE + 2) = 0;
    *(int *)((char *)matrixE + 6) = 0;
    *(int *)((char *)matrixMoveKept + 2) = 0;
    raceLookX = (raceLookX * 3 + raceLookWantedX) / 4;
    raceLookY = (raceLookY * 7 + raceLookWantedY) / 8;
    raceLookZ = (raceLookZ * 3 + raceLookWantedZ) / 4;
    raceEyeX = (raceEyeX * 3 + raceEyeWantedX) / 4;
    raceEyeY = (raceEyeY * 7 + raceEyeWantedY) / 8;
    raceEyeZ = (raceEyeZ * 3 + raceEyeWantedZ) / 4;
    BuildRaceLookMatrix((PsxMatrixNode *)matrixSpace, (EffectScratchVector *)&raceEyeX, (PsxShortVector *)&raceLookX);
    *(Block30 *)raceCameraTurnCopy = *(Block30 *)matrixSpace;
    *(Block30 *)raceCameraPsx = *(Block30 *)raceCameraTurnCopy;
    PsxTransposeMatrixKeepMove((int)raceCameraPsx, (PsxTurnMatrix *)raceCameraTurned);
    PsxSetRotMatrix((PsxTurnMatrix *)raceCameraTurned);
    PsxSetTransMatrix((PsxMatrixNode *)raceCameraTurned);
    this_graphics = GetGraphicsState();
    UseRaceCamera(this_graphics);
    PsxMatrixToFloat((PsxMatrix *)raceCameraPsx, (Matrix4 *)raceCameraFloat);
    MakePointToScreenMatrix((int)raceCameraFloat, (int)courseToScreen);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the animation of a model that stands in the course.
 * HOW: Numbers above 128 let it run backward, all others forward.
 * Entry: the number of the model, plus 128 to run backward.
 * Exit: nothing. */
/* @implements 0x007684A6 ff7 StartCourseModel */
void StartCourseModel(s16 modelMark)
{
    if (modelMark > 128) {
        ((CourseModelStep *)raceCourse->models)[modelMark - 128].frameStep = 0xffff;
    } else {
        ((CourseModelStep *)raceCourse->models)[modelMark].frameStep = 1;
    }
}

/* @flags /Od /Ob1 /Oi /GX */
#include "game.h"

/* The single precision forms, as the C library header gives them. The brackets round the whole
 * result are the header's too: they make the compiler keep the result in single precision. */
inline float sinf(float x) { return ((float)sin((double)x)); }
inline float cosf(float x) { return ((float)cos((double)x)); }
inline float atan2f(float y, float x) { return ((float)atan2((double)y, (double)x)); }
inline float sqrtf(float x) { return ((float)sqrt((double)x)); }

/* The parts of the snowboard game that are made at its start and thrown away at its end. */
struct SlopeFaceDrawer {
    char _00[288];

    SlopeFaceDrawer();
    ~SlopeFaceDrawer();
};

struct SlopeModels {
    int partCount;
    int modelFile;
    int spareValue;
    int translucentList;
    int spareNumber;
    char _14[8];

    SlopeModels()
    {
        partCount = 0;
        modelFile = 0;
        spareValue = 0;
        translucentList = 0;
        spareNumber = 0;
    }
    ~SlopeModels();
};

struct RiderFigure {
    int slopeModels;
    char _04[100];

    RiderFigure(int model) { slopeModels = model; }
    ~RiderFigure();
};

struct SnowboardPanel {
    char _00[64];

    SnowboardPanel();
    ~SnowboardPanel();
};

/* A race time as the save file holds it: four bytes, also compared as one number. */
union RaceTime {
    u32 all;
    struct {
        u32 b0 : 8;
        u32 b1 : 8;
        u32 b2 : 8;
        u32 b3 : 8;
    } part;
};

/* The race times inside the game's context: the best one of each course and the five of its list. */
struct RaceTimes {
    char _00[20];
    RaceTime best[3];
    u8 bestScores[4];
    RaceTime list[3][5];
};

/* The saved part: the best time of each course and one byte for each. */
struct SavedTimes {
    u8 best[3][4];
    u8 bestScores[3];
};

/* One corner, and one piece of the course: its corners and the three corners of each face. */
struct Corner {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
};

struct CoursePiece {
    char _00[8];
    Corner corner[42];
    char _158[252];
    u8 face[72][4];
};

struct Vec3 {
    float x;
    float y;
    float z;
};

extern u8 savedSnowboardRider;

/* A colour with red and blue changed over, as the screen wants it. */
inline u32 SwapColour(u32 c)
{
    return (c & 0xff0000) >> 16 | 0xff000000 | c & 0xff00 | (c & 0xff) << 16;
}

/* WHAT IT DOES: Sets the part of the screen the snowboard game is drawn in.
 * HOW: Mode 0 takes the whole of a 320 by 240 screen, mode 1 the same size in the middle of 640
 *      by 480, any other mode the whole of 640 by 480. The highway game uses this routine too.
 * Entry: the graphics.
 * Exit: nothing. */
/* @implements 0x00719020 ff7 SetSnowboardView */
void SetSnowboardView(GraphicsState *graphics)
{
    int sizeMode;

    sizeMode = ReadScreenSizeMode();
    if (!sizeMode) {
        SetViewport(0, 0, 320, 240, graphics);
    } else if (sizeMode == 1) {
        SetViewport(160, 120, 320, 240, graphics);
    } else {
        SetViewport(0, 0, 640, 480, graphics);
    }
}

/* WHAT IT DOES: Gets the view of the snowboard game ready before anything is drawn.
 * HOW: Clears the camera and the view matrix, sets the part of the screen and makes a
 *      projection with an angle of 56.15 degrees, a near side at 64 and a far side at 16,384.
 * Entry: the graphics.
 * Exit: returns 1. */
/* @implements 0x00719091 ff7 SetSnowboardProjection */
int SetSnowboardProjection(GraphicsState *graphics)
{
    int cameraMatrix[16];
    int viewMatrix[16];

    MakeIdentityMatrix((Matrix4 *)cameraMatrix);
    SetCameraMatrix((int)cameraMatrix, graphics);
    MakeIdentityMatrix((Matrix4 *)viewMatrix);
    SetViewMatrix((int)viewMatrix, graphics);
    SetSnowboardView(graphics);
    SetProjection(0x4260999a, 0x42800000, 0x46800000, 0, 0, (float)graphics->viewportWidth, (float)graphics->viewportHeight, graphics);
    return 1;
}

/* WHAT IT DOES: Hands the game the tables of the slope it is played on.
 * HOW: In the story there is one long slope that parts several times; at the Gold Saucer there
 *      are three courses behind one start. Each has its own shapes, places, angles, bits and
 *      parts. The table of last pieces exists only for the story. The things on the pieces of
 *      the Gold Saucer stand in the source as a short text, for their first bytes read as
 *      letters; it is a table all the same.
 * Entry: nothing.
 * Exit: the tables in the state of the game are set, and the fall of the rider is set to one
 *        unit for each frame. */
/* @implements 0x00719120 ff7 ChooseSlopeTables */
void ChooseSlopeTables(void)
{
    snowboard->fallStep = 0x45800000;
    snowboard->slowFallStep = 0x45400000;
    if (!snowboardInStory) {
        snowboard->shapes = (SlopeShape *)saucerSlopeShapes;
        snowboard->shapeNumbers = (u8 *)saucerShapeNumbers;
        snowboard->pieceThings = (int)saucerPieceThings;
        snowboard->piecePlaces = (int)saucerPiecePlaces;
        snowboard->pieceAngles = (int)saucerPieceAngles;
        snowboard->pieceMarks = (int)saucerPieceMarks;
        snowboard->viewCounts = (int)saucerViewCounts;
        snowboard->courseParts = (CourseParts *)saucerCourseParts;
        snowboard->shapeNames = (int)saucerShapeNames;
        snowboard->firstPieces = (s16 *)saucerFirstPieces;
        snowboard->lastPieces = 0;
    } else {
        snowboard->shapes = (SlopeShape *)storySlopeShapes;
        snowboard->shapeNumbers = (u8 *)storyShapeNumbers;
        snowboard->pieceThings = (int)storyPieceThings;
        snowboard->piecePlaces = (int)storyPiecePlaces;
        snowboard->pieceAngles = (int)storyPieceAngles;
        snowboard->pieceMarks = (int)storyPieceMarks;
        snowboard->viewCounts = (int)storyViewCounts;
        snowboard->courseParts = (CourseParts *)storyCourseParts;
        snowboard->shapeNames = (int)storyShapeNames;
        snowboard->firstPieces = (s16 *)storyFirstPieces;
        snowboard->lastPieces = (s16 *)storyLastPieces;
    }
}

/* WHAT IT DOES: Starts the snowboard game.
 * HOW: Opens the archive snowboard-us.lgp, loads for_ev.tmd when snowboardInStory is 1 and
 *      for_gs.tmd otherwise, makes the rider and the other parts of the game, and names the
 *      first function of the main loop. In the story the rider is always Cloud; at the Gold
 *      Saucer it is Tifa or Cid when the save data holds their number. In the story the music
 *      and the volumes are set here. If a constructor throws, the memory it was to fill is
 *      freed by code the compiler adds.
 * Entry: graphics = the game
 * Exit: returns 1, or 0 when a file or a part is missing */
/* @implements 0x007192AF ff7 StartSnowboard */
int StartSnowboard(int graphics)
{
    ChangeDiskDirectory((s8 *)GetSnowboardPath(), (u8 *)directoryBeforeSnowboard);
    if (!OpenArchive("snowboard-us.lgp", 10)) {
        return 0;
    }
    ChooseSlopeTables();
    snowboard->slopeDrawer = (int)(new SlopeFaceDrawer);
    if (!SetSnowboardProjection((GraphicsState *)graphics)) {
        return 0;
    }
    snowboard->models = (int)(new SlopeModels);
    if (snowboardInStory == 1) {
        if (!((Object *)snowboard->models)->LoadSlopeModels((void *)"for_ev.tmd", 0)) {
            return 0;
        }
        snowboard->riderKind = 0;
    } else {
        if (!((Object *)snowboard->models)->LoadSlopeModels((void *)"for_gs.tmd", 0)) {
            return 0;
        }
        switch (savedSnowboardRider) {
        case 2:
            snowboard->riderKind = 1;
            break;
        case 8:
            snowboard->riderKind = 2;
            break;
        default:
            snowboard->riderKind = 0;
        }
    }
    slopeIsChecked = 1;
    snowboard->riderModel = (RiderModelState *)(new RiderFigure(snowboard->models));
    ((Object *)snowboard->riderModel)->SetupRiderModel(snowboard->riderKind);
    snowboardPanel = (int)(new SnowboardPanel);
    if (!snowboardPanel) {
        return 0;
    }
    if (!((Object *)snowboardPanel)->LoadSnowboardPanel()) {
        return 0;
    }
    OpenSnowboardText(24, 240, 640, 240, 0, 0);
    LoadSnowboardSounds();
    if (snowboardInStory == 1) {
        snowboard->soundCommand->command = 186;
        snowboard->soundCommand->firstValue = 64;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        snowboard->soundCommand->command = 184;
        snowboard->soundCommand->firstValue = 127;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        snowboard->soundCommand->command = 188;
        snowboard->soundCommand->firstValue = 0;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        snowboard->soundCommand->command = 16;
        snowboard->soundCommand->firstValue = 65;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        snowboard->soundCommand->command = 192;
        snowboard->soundCommand->firstValue = 127;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
    }
    if (!snowboardInStory) {
        ReadSnowboardTimes();
        snowboardRunning = 1;
        snowboardStepRoutine = (int)BeginSnowboardStep;
    } else {
        ResetRide(0, 0, 16);
        ResetRiderModelAndSound();
        snowboardRunning = 1;
        snowboard->pathAngle = 0;
        snowboard->pieceAngle = 0;
        snowboardStepCount = 0;
        snowboardStepRoutine = (int)FadeInSnowboardStep;
    }
    return 1;
}

/* WHAT IT DOES: Ends the snowboard game.
 * HOW: At the Gold Saucer it writes the best times to the save data, frees the ghosts and stops
 *      the music. In the story it silences the music and leaves the end that was reached for
 *      the field. Then it frees the parts of the game and the models and closes the archive.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007197AA ff7 EndSnowboard */
void EndSnowboard(void)
{
    if (!snowboardInStory) {
        WriteSnowboardTimes();
        FreeGhostRides();
        StopMidi();
    }
    if (snowboardInStory == 1) {
        snowboard->soundCommand->command = 192;
        snowboard->soundCommand->firstValue = 0;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        SaveSnowboardRoute();
    }
    UnloadSnowboardSounds();
    CloseSnowboardText();
    delete (SnowboardPanel *)snowboardPanel;
    delete (SlopeModels *)snowboard->models;
    delete (RiderFigure *)snowboard->riderModel;
    delete (SlopeFaceDrawer *)snowboard->slopeDrawer;
    CloseArchive(10);
    ChangeDiskDirectory((s8 *)directoryBeforeSnowboard, 0);
}

/* WHAT IT DOES: Gives the place of the rider measured from his piece of the course.
 * HOW: The rider's place is kept 4096 times as fine as the course, so it is multiplied by
 *      1/4096 first.
 * Entry: where the place goes.
 * Exit: nothing. */
/* @implements 0x0071996E ff7 GetRiderPlace */
void GetRiderPlace(FloatVector *place)
{
    float scale;

    scale = 0.00024414062f;
    place->x = snowboard->riderX * scale - (float)snowboard->pieceX;
    place->y = snowboard->riderY * scale - (float)snowboard->pieceY;
    place->z = snowboard->riderZ * scale - (float)snowboard->pieceZ;
}

/* WHAT IT DOES: Runs the snowboard game for one picture: the steps the clock asks for, then the
 *      drawing.
 * HOW: The step routine runs as often as the clock demands; only the last run draws. After that
 *      come the things on the slope, the clock and the speed. The pause menu is looked after
 *      only while the race is on.
 * Entry: the graphics.
 * Exit: returns 1 when the game has ended. */
/* @implements 0x007199DC ff7 UpdateSnowboard */
int UpdateSnowboard(GraphicsState *graphics)
{
    if (snowboardRunning) {
        CountSnowboardFrames(graphics);
        ReadSnowboardButtons();
        ((Object *)snowboardPanel)->DrawSlopeBackground();
        while (snowboard->framesDone + 1.0f < snowboard->framesDue) {
            snowboard->drawsFrame = 0;
            ((int (*)())snowboardStepRoutine)();
            snowboard->framesDone += 1.0f;
        }
        snowboard->drawsFrame = 1;
        ((int (*)())snowboardStepRoutine)();
        snowboard->framesDone += 1.0f;
        DrawSlopeThings(0, 0, 0);
        ((Object *)snowboardPanel)->DrawRacePanel();
        if (snowboardStepRoutine == (int)RaceStep) {
            RunSnowboardPause();
            ((Object *)snowboardPanel)->DrawSnowboardMenus();
        } else if (snowboardStepRoutine == (int)ShowScoreStep || (snowboardStepRoutine == (int)ShowRecordStep || snowboardStepRoutine == (int)EndMenuStep)) {
            ((Object *)snowboardPanel)->DrawSnowboardMenus();
        }
        snowboard->frameNumber++;
    }
    return !snowboardRunning;
}

/* WHAT IT DOES: Works out how many steps the snowboard game has to run by now.
 * HOW: The time since the last call counts at 60 steps a second, but never for more than 32
 *      steps. The first call only reads the clock and sets both counts to 0.
 * Entry: the graphics, for the speed of the clock.
 * Exit: the number of steps that are due is raised. */
/* @implements 0x00719B20 ff7 CountSnowboardFrames */
void CountSnowboardFrames(GraphicsState *graphics)
{
    float frames;
    double seconds;
    int difference[2];
    int clockLow;
    int curClockHigh;

    if (snowboardClockUnset) {
        ReadClockCounter((int)&snowboardClockLow);
        snowboard->framesDue = 0.0f;
        snowboard->framesDone = 0.0f;
        snowboardClockUnset = 0;
    } else {
        ReadClockCounter((int)&clockLow);
        SubtractClockTime((int)&clockLow, (int)&snowboardClockLow, (int)difference);
        seconds = ClockTimeToDouble((ClockReading *)difference) / graphics->clockFrequency;
        frames = seconds * 60.0;
        if (frames >= 32.0f) {
            frames = 32.0f;
        }
        snowboard->framesDue += frames;
        snowboardClockLow = clockLow;
        snowboardClockHigh = curClockHigh;
    }
}

/* WHAT IT DOES: First step of the main loop at the Gold Saucer: puts all in place behind a
 *      black screen.
 * HOW: Sets the sounds, writes the times to the save data, puts the rider at the start, turns
 *      the music down to nothing and starts it, then goes on to FadeInSnowboardStep.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00719BF0 ff7 BeginSnowboardStep */
void BeginSnowboardStep(void)
{
    ResetSnowboardSound();
    WriteSnowboardTimes();
    ResetRide(0, 0, 16);
    if (!snowboardInStory) {
        SetMidiVolume(0);
    }
    PlaySnowboardSong();
    FillSnowboardScreen(0);
    snowboardStepRoutine = (int)FadeInSnowboardStep;
}

/* WHAT IT DOES: Lets the screen turn from black to white before the slope is shown.
 * HOW: The grey rises by 4 with each step. At 256 the counter starts anew and ShowStartStep
 *      follows.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00719C39 ff7 FadeInSnowboardStep */
void FadeInSnowboardStep(void)
{
    FillSnowboardScreen(*(u8 *)&snowboardStepCount << 16 | *(u8 *)&snowboardStepCount * 256 | *(u8 *)&snowboardStepCount);
    snowboardStepCount += 4;
    if (snowboardStepCount >= 256) {
        snowboardStepCount = 0;
        snowboardStepRoutine = (int)ShowStartStep;
    }
}

/* WHAT IT DOES: Shows the rider at the start while the camera swings round behind him.
 * HOW: Over 256 steps the camera makes half a turn, sinks its look and draws back from 96 to
 *      320. During the first 128 steps a white veil thins out and, at the Gold Saucer, the
 *      music grows louder. The start button jumps to the end of the swing. The race begins when
 *      the swing is over and the rider has left step 16. At the Gold Saucer the clock does not
 *      run yet; in the story it does.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00719C95 ff7 ShowStartStep */
void ShowStartStep(void)
{
    int count;
    int riderPlace[3];

    if (snowboard->buttonsPressed & 0x800) {
        ReportRiderEvent(0);
        snowboardStepCount = 255;
        if (!snowboardInStory) {
            SetMidiVolume(127);
        }
    }
    snowboardStepCount++;
    count = snowboardStepCount;
    if (count < 128) {
        DrawWhiteVeil(256 - count * 2);
        if (!snowboardInStory) {
            SetMidiVolume(count);
        }
    }
    if (count < 256) {
        *(s16 *)&slopeCameraTilt = (count * 96 >> 8) - 32;
        slopeCameraTurn = 0x1000 - (count * 0x800 >> 8);
        *(s16 *)&slopeCameraRoll = 0;
        *(s16 *)&slopeCameraDistanceX = 0;
        slopeCameraDistanceY = (count * 64 >> 8) + 64;
        slopeCameraDistanceZ = (count * 224 >> 8) + 96;
    } else {
        slopeCameraTilt = slopeCameraStartTilt;
        slopeCameraRoll = slopeCameraStartRoll;
        slopeCameraDistanceX = slopeCameraStartDistance;
        *(int *)&slopeCameraDistanceZ = slopeCameraStartDepth;
    }
    MoveRiderPlace((FloatVector *)((int)snowboard + 364), (FloatVector *)((int)snowboard + 364));
    TakePiecePlace();
    AimSlopeCamera((int)GetScratchpad(0));
    DrawSlope(1, 2);
    GetRiderPlace((FloatVector *)riderPlace);
    UpdateRider((FloatVector *)riderPlace, (EffectScratchWork *)GetScratchpad(0), 1, 1);
    if ((snowboard->riderStep & 0xff) != 16 && snowboardStepCount > 255) {
        snowboardStepRoutine = (int)RaceStep;
        if (!snowboardInStory) {
            snowboardStepCount = 0;
        } else {
            snowboard->isRacing = 1;
        }
    }
}

/* WHAT IT DOES: Leaves behind which end of the story's slope the rider has reached.
 * HOW: Looks the part of the course up in a table: the four last parts give 1, 2, 4 and 8, all
 *      others 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00719E7B ff7 SaveSnowboardRoute */
void SaveSnowboardRoute(void)
{
    savedSnowboardRoute = routeOfPart[snowboard->partNumber];
}

/* WHAT IT DOES: Shows the score after a ride without the clock.
 * HOW: The panel opens and its lines come one by one. After 80 steps the rider takes up a pose
 *      that goes with the score: step 27 for 100 points, 30 from 70, 0 from 50, 29 from 30 and
 *      31 below. Then the menu at the end follows.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00719E98 ff7 ShowScoreStep */
void ShowScoreStep(void)
{
    snowboard->buttonsPressed = 0;
    snowboard->buttonsHeld = 0;
    CircleOnStep();
    ((Object *)snowboardPanel)->DrawScorePanel((EffectScratchWork *)GetScratchpad(0), snowboardStepCount);
    if (snowboardStepCount++ >= 80) {
        snowboard->riderStep = snowboard->totalScore >= 100 ? 27 : snowboard->totalScore >= 70 ? 30 : snowboard->totalScore >= 50 ? 0 : snowboard->totalScore >= 30 ? 29 : 31;
        endMenuChoice = 0;
        resultPicture = ChooseResultPicture();
        snowboardStepRoutine = (int)EndMenuStep;
    }
}

/* WHAT IT DOES: Shows the list of the best times after a ride against the clock.
 * HOW: A new best time is met with sound 441. After 36 steps the rider takes up a pose: step 30
 *      for a new best time, else 0, 29 or 31 by the points for the time, and that sound fades.
 *      The fade is given as 300, of which the sound code keeps only the lower eight bits, so it
 *      takes 44 frames. Then the menu at the end follows.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00719F9E ff7 ShowRecordStep */
void ShowRecordStep(void)
{
    if (snowboardStepValue && !snowboardStepCount) {
        PlaySnowboardSound(4, 441, 127);
    }
    snowboard->buttonsPressed = 0;
    snowboard->buttonsHeld = 0;
    CircleOnStep();
    ((Object *)snowboardPanel)->DrawRecordPanel(snowboard->courseNumber - 1, recordRank, snowboardStepCount);
    snowboardStepCount++;
    if (snowboardStepCount > 36) {
        snowboard->riderStep = snowboardStepValue ? 30 : snowboard->timePoints >= 30 ? 0 : snowboard->timePoints >= 15 ? 29 : 31;
        snowboard->soundCommand->command = 167;
        snowboard->soundCommand->firstValue = 300;
        snowboard->soundCommand->secondValue = 0;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, snowboard->soundCommand->secondValue, 0, 0, 0, 0, 0, 0);
        endMenuChoice = 0;
        resultPicture = ChooseResultPicture();
        snowboardStepRoutine = (int)EndMenuStep;
    }
}

/* WHAT IT DOES: Asks at the end of a ride whether to try again or to leave.
 * HOW: Up and down move between the two answers. The slope is drawn with all buttons cleared,
 *      so that the rider does not answer to them, and they are put back for the menu. The list
 *      of times or the score stays on the screen with a picture that goes with the result. Any
 *      of the buttons 0x860 takes the answer.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071A120 ff7 EndMenuStep */
void EndMenuStep(void)
{
    if (endMenuChoice) {
        if (snowboard->buttonsPressed & 0x1000) {
            endMenuChoice = 0;
        }
    } else if (snowboard->buttonsPressed & 0x4000) {
        endMenuChoice = 1;
    }
    keptButtonsHeld = snowboard->buttonsHeld;
    keptButtonsPressed = snowboard->buttonsPressed;
    snowboard->buttonsPressed = 0;
    snowboard->buttonsHeld = 0;
    CircleOnStep();
    snowboard->buttonsHeld = keptButtonsHeld;
    snowboard->buttonsPressed = keptButtonsPressed;
    ((Object *)snowboardPanel)->DrawEndMenu(endMenuChoice);
    ((Object *)snowboardPanel)->DrawResultPicture(resultPicture);
    if (snowboard->isTimeAttack) {
        ((Object *)snowboardPanel)->DrawRecordPanel(snowboard->courseNumber - 1, recordRank, snowboardStepCount);
    } else {
        ((Object *)snowboardPanel)->DrawScorePanel((EffectScratchWork *)GetScratchpad(0), snowboardStepCount);
    }
    if (snowboard->buttonsPressed & 0x860) {
        snowboardStepCount = 0;
        snowboardStepRoutine = endMenuChoice ? (int)LeaveFadeStep : (int)RetryFadeStep;
    }
}

/* WHAT IT DOES: Fades to white and starts the ride anew.
 * HOW: The first step lets all sounds fade. When the screen is white, a ride against the clock
 *      that reached its end, fitted into the recording and beat the ghost of that course
 *      becomes the new ghost. Then RestartRideStep follows.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071A296 ff7 RetryFadeStep */
void RetryFadeStep(void)
{
    if (!snowboardStepCount) {
        FadeSnowboardSounds();
    } else {
        UpdateSound();
    }
    snowboardStepCount += 8;
    if (snowboardStepCount < 256) {
        DrawWhiteVeil(snowboardStepCount);
        snowboard->buttonsPressed = 0;
        snowboard->buttonsHeld = 0;
        snowboard->isMoving = 0;
        RideOnStep();
    } else if (!snowboardInStory) {
        if (rideFinished && (snowboard->isTimeAttack && (recordedFrameCount < 0x2220 && snowboard->raceTime < ghostRows[snowboard->courseNumber].time))) {
            KeepRideAsGhost();
        }
        FillSnowboardScreen(0xffffff);
        snowboardStepRoutine = (int)RestartRideStep;
    }
}

/* WHAT IT DOES: Puts the rider back to the start behind a white screen.
 * HOW: Starts the music, sets the ride to its beginning and goes on to ShowStartStep.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071A376 ff7 RestartRideStep */
void RestartRideStep(void)
{
    PlaySnowboardSong();
    ResetRide(0, 0, 16);
    FillSnowboardScreen(0xffffff);
    snowboardStepRoutine = (int)ShowStartStep;
}

/* WHAT IT DOES: Fades to black and ends the snowboard game.
 * HOW: The first step lets all sounds fade; the veil grows by 8 with each step.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071A3A5 ff7 LeaveFadeStep */
void LeaveFadeStep(void)
{
    if (!snowboardStepCount) {
        FadeSnowboardSounds();
    }
    snowboardStepCount += 8;
    if (snowboardStepCount < 256) {
        DrawBlackVeil(snowboardStepCount);
        snowboard->buttonsPressed = 0;
        snowboard->buttonsHeld = 0;
        snowboard->isMoving = 0;
        RideOnStep();
    } else {
        FillSnowboardScreen(0);
        snowboardRunning = 0;
    }
}

/* WHAT IT DOES: Runs one step of the race itself.
 * HOW: Keeps the old place, moves the rider unless the game is paused, draws the slope and the
 *      snow he throws up. In a ride against the clock it also records him and moves the ghost.
 *      At a piece marked with 0x80 the race is over: at the Gold Saucer the clock stops, the
 *      time is held against the best one and the tune for the end plays; in the story the
 *      camera is set for the leap off the end.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071A426 ff7 RaceStep */
void RaceStep(void)
{
    int riderPlace[3];

    KeepRiderPlace();
    snowboard->isMoving = !snowboard->isPaused;
    if (snowboard->isMoving) {
        MoveRiderOnSlope();
    }
    GetRiderPlace((FloatVector *)riderPlace);
    DrawSlope(1, snowboard->coursePart->viewCounts[snowboard->pieceInPart] + 1);
    if (snowboard->isMoving) {
        EaseRiderTilt();
    }
    UpdateRider((FloatVector *)riderPlace, (EffectScratchWork *)GetScratchpad(0), snowboard->isMoving, 1);
    if (snowboard->isMoving) {
        if (snowboard->groundCountdown-- < 0 && snowboard->airFrames < 4) {
            snowboard->groundCountdown = 8;
        }
        if (!(snowboard->isTimeAttack & slopeIsChecked)) {
            ((Object *)snowboard->models)->DrawSnowSpray((SprayRider *)((int)snowboard + 328), snowboard->isMoving);
        }
    }
    if (!snowboardInStory) {
        if (snowboard->isTimeAttack) {
            MatchTempoToSpeed();
            RecordRide();
            DrawGhost();
        }
        if (snowboard->coursePart->pieceFlags[snowboard->pieceInPart] & 0x80) {
            snowboard->isRacing = 0;
            snowboardStepCount = 0;
            snowboardStepValue = snowboard->isTimeAttack && (*(int *)((char *)snowboard + snowboard->courseNumber * 4 + 16) && *(int *)((char *)snowboard + snowboard->courseNumber * 4 + 16) > snowboard->raceTime);
            MeasureFinishStride();
            finishValue = 16;
            rideFinished = 1;
            snowboardStepRoutine = (int)StopRiderStep;
            if (!snowboardInStory) {
                snowboard->soundCommand->command = 160;
                snowboard->soundCommand->firstValue = 0;
                RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
                StopMidi();
                PlayMidiSong(46, 0, 127);
            }
        }
    } else if (snowboard->coursePart->pieceFlags[snowboard->pieceInPart] & 0x80) {
        SetLastPieceView((EndViewWork *)GetScratchpad(0));
        snowboardStepRoutine = (int)RunOffStep;
    }
}

/* WHAT IT DOES: Moves the point the story's last scene is seen from to the end of the slope.
 * HOW: Takes the corner at the lower end of the last piece that lies in front of the rider,
 *      goes 128 further, turns it by the angle of the piece and adds the place of the piece.
 *      From here on the rider's place is measured from there.
 * Entry: the work area.
 * Exit: the place of the present piece is set to that point. */
/* @implements 0x0071A708 ff7 SetLastPieceView */
void SetLastPieceView(EndViewWork *work)
{
    s16 pieceNumber;
    int shape;
    PsxShortVector *corner;
    s16 cornerNo;
    LastPiecePlace *curPlace;

    pieceNumber = snowboard->lastPieces[snowboard->partNumber];
    PsxMakeTurnY(snowboard->pieceAngle, (PsxTurnMatrix *)((int)work + 64));
    cornerNo = endRowCorners[(snowboard->faceNumber >> 1) % 6];
    shape = (int)snowboard->shapes + snowboard->shapeNumbers[pieceNumber] * 884;
    corner = (PsxShortVector *)(shape + cornerNo * 8 + 8);
    work->cornerX = corner->x;
    work->cornerY = corner->y;
    work->cornerZ = corner->z - 128;
    PsxTurnShortToLong((PsxTurnMatrix *)((int)work + 64), (PsxShortVector *)((int)work + 16), (int)work + 32);
    curPlace = (LastPiecePlace *)(snowboard->piecePlaces + pieceNumber * 12);
    snowboard->pieceX = work->turnedX + curPlace->x;
    snowboard->pieceY = work->turnedY + curPlace->y;
    snowboard->pieceZ = work->turnedZ + curPlace->z;
}

/* WHAT IT DOES: Runs one step of the story's ride past the end mark, with no key pressed.
 * HOW: Nothing more happens before the last piece. There, past face 60, states 1, 17 and 18
 *      turn into state 3, and when the rider has left the last piece the main loop goes on to
 *      LeapOffStep.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071A855 ff7 RunOffStep */
void RunOffStep(void)
{
    snowboard->buttonsPressed = 0;
    snowboard->buttonsHeld = 0;
    MoveOnLastSlope(1, 1);
    if (snowboard->pieceInCourse != snowboard->lastPieces[snowboard->partNumber]) {
        return;
    }
    if (snowboard->faceNumber >= 60) {
        switch ((s8)snowboard->riderStep) {
        case 1:
        case 17:
        case 18:
            snowboard->riderStep = 3;
        }
    }
    if (riderLeftSlope) {
        snowboardStepValue = 0;
        snowboardStepCount = snowboardStepValue;
        snowboardStepRoutine = (int)LeapOffStep;
    }
}

/* WHAT IT DOES: Lets the rider sail through the air after the end of the story's slope.
 * HOW: Takes 3072 from his fall with every step, so that he comes down slowly. In steps 3 to 6
 *      of the rider button 0x40 is held for him. After 60 steps a white veil grows by 2, and
 *      when it is nearly full WhiteToBlackStep follows.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071A924 ff7 LeapOffStep */
void LeapOffStep(void)
{
    snowboard->velocityY -= 3072.0f;
    if (*(s8 *)((char *)snowboard + 340) >= 3 && *(s8 *)((char *)snowboard + 340) <= 6) {
        snowboard->buttonsHeld |= 0x40;
        snowboard->buttonsPressed = 0;
    } else {
        snowboard->buttonsPressed = 0;
        snowboard->buttonsHeld = 0;
    }
    MoveOnLastSlope(1, 1);
    snowboardStepCount++;
    if (snowboardStepCount > 60) {
        snowboardStepValue += 2;
        DrawWhiteVeil(snowboardStepValue);
        if (snowboardStepValue >= 252) {
            snowboardStepRoutine = (int)WhiteToBlackStep;
        }
    }
}

/* WHAT IT DOES: Lets the white screen at the end of the story's ride turn black and ends the
 *      game.
 * HOW: The grey falls by 4 with each step. Only its low byte is filled in from the counter;
 *      that is all the colour needs.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071AA0B ff7 WhiteToBlackStep */
void WhiteToBlackStep(void)
{
    u8 grey;

    snowboardStepValue -= 4;
    *(int *)&grey = snowboardStepValue;
    FillSnowboardScreen(grey << 16 | grey * 256 | grey);
    if (snowboardStepValue <= 0) {
        snowboardRunning = 0;
    }
}

/* WHAT IT DOES: Moves and draws everything on the slope for one step at the end of the story's
 *      ride.
 * HOW: Moves the rider, finds the piece and the face he is on and the height of the ground
 *      there, then draws the slope, the actors and the rider. The first row of corners of a
 *      piece takes its heights from the last row of the piece before. Once the rider is past
 *      the end of the slope there is no ground any more: its height is set as low as can be.
 *      After more than 8 frames in the air the tilt goes back to level.
 * Entry: moves = 1 to move the rider; draws = 1 to draw the slope
 * Exit: the state of the game holds the height of the ground */
/* @implements 0x0071AA69 ff7 MoveOnLastSlope */
void MoveOnLastSlope(int moves, int draws)
{
    int cornerNumberHere;
    int index;
    s16 thisFirstCorner[2];
    int firstCornerRest;
    int secondCorner[2];
    int cornerC[2];
    void *theShape;
    LastRowCorner *lastRowHeld;

    KeepRiderPlace();
    snowboard->isMoving = 1;
    if (moves) {
        GetFaceUpright(snowboard->pieceInPart, snowboard->faceNumber, (FloatVector *)((int)snowboard + 444), GetScratchpad(0));
        AccelerateRider((RiderMotion *)((int)snowboard + 328), (int)GetScratchpad(0));
    }
    if (!riderLeftSlope) {
        MoveRiderPlace((FloatVector *)((int)snowboard + 364), (FloatVector *)((int)snowboard + 148));
        snowboard->pieceInCourse = snowboard->pieceInPart + snowboard->firstPieces[snowboard->partNumber];
    }
    theShape = (void *)((int)snowboard->shapes + snowboard->coursePart->shapeNumbers[snowboard->pieceInPart] * 884);
    AimCameraFromEnd((int)GetScratchpad(0));
    lastRowHeld = snowboard->pieceInPart > 0 ? (LastRowCorner *)((int)snowboard->shapes + snowboard->coursePart->shapeNumbers[snowboard->pieceInPart - 1] * 884 + 344) : (LastRowCorner *)((int)theShape + 8);
    for (index = 0; index < 3; index++) {
        cornerNumberHere = ((CoursePiece *)theShape)->face[snowboard->faceNumber][index];
        *(Block8 *)((char *)thisFirstCorner + index * 8) = ((Block8 *)theShape)[cornerNumberHere + 1];
        if (cornerNumberHere < 7) {
            *(s16 *)((char *)thisFirstCorner + index * 8 + 2) = lastRowHeld[cornerNumberHere].y - lastRowHeld->y;
        }
    }
    if (riderLeftSlope) {
        snowboard->groundHeight = 2.1474836e+09f;
    } else {
        snowboard->groundHeight = (float)(((PiecePlace *)snowboard->coursePart->piecePlaces)[snowboard->pieceInPart].y + HeightOnFace((FacePoint *)((int)snowboard + 246), (PsxShortVector *)thisFirstCorner, (PsxShortVector *)secondCorner, (PsxShortVector *)cornerC)) * 4096.0f;
    }
    if (moves) {
        LandRider((RiderFall *)((int)snowboard + 328));
    }
    if (snowboard->airFrames > 8) {
        snowboard->groundTiltZ = 0.0f;
        snowboard->groundTiltX = 0.0f;
    } else {
        GetSlopeAngles((SnowboardState *)((int)snowboard + 444), (SnowboardState *)((int)snowboard + 420));
    }
    GetRiderPlace((FloatVector *)lastSlopeRiderPlace);
    if (draws) {
        DrawSlope(2 - (snowboard->lastPieces[snowboard->partNumber] - snowboard->pieceInCourse) + 5, 8);
    }
    EaseRiderTilt();
    UpdateRider((FloatVector *)lastSlopeRiderPlace, (EffectScratchWork *)GetScratchpad(0), snowboard->isMoving, 0);
    MuffleSlopeMusic();
}

/* WHAT IT DOES: Lets the rider come to a stand after the end of a race at the Gold Saucer.
 * HOW: Steps 1, 2, 17, 18 and 22 of the rider turn into step 28, steps 19, 20, 21 and 25 into
 *      step 0. When he is in step 0 the score is worked out and CircleRiderStep follows. A new
 *      best time is shown all the while.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071ADCF ff7 StopRiderStep */
void StopRiderStep(void)
{
    switch ((u32)*(s8 *)((char *)snowboard + 340)) {
    case 1:
    case 2:
    case 17:
    case 18:
    case 22:
        snowboard->riderStep = 28;
        break;
    case 19:
    case 20:
    case 21:
    case 25:
        snowboard->riderStep = 0;
    }
    if (snowboardStepValue) {
        ((Object *)snowboardPanel)->DrawNewRecordTitle();
    }
    snowboard->buttonsPressed = 0;
    snowboard->buttonsHeld = 0;
    RideOnStep();
    snowboardStepCount++;
    if (!(snowboard->riderStep & 0xff)) {
        circleSpeed = 0;
        CountRidePoints();
        snowboardStepRoutine = (int)CircleRiderStep;
    }
}

/* WHAT IT DOES: Lets the camera circle round the rider before the result is shown.
 * HOW: Waits until 240 steps have passed since the end of the race. Then a ride against the
 *      clock goes into the list of times, any other into the best score, and the panel that
 *      belongs to it follows.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071AECF ff7 CircleRiderStep */
void CircleRiderStep(void)
{
    if (snowboardStepValue) {
        ((Object *)snowboardPanel)->DrawNewRecordTitle();
    }
    snowboard->buttonsPressed = 0;
    snowboard->buttonsHeld = 0;
    CircleOnStep();
    if (snowboardStepCount++ > 240) {
        snowboardStepCount = 0;
        if (snowboard->isTimeAttack) {
            recordRank = EnterRaceTime();
        } else {
            KeepBestScore();
        }
        snowboardStepRoutine = snowboard->isTimeAttack ? (int)ShowRecordStep : (int)ShowScoreStep;
    }
}

/* WHAT IT DOES: Looks after the pause of the race and its menus.
 * HOW: In the story the start button only stops and goes on. At the Gold Saucer it opens a
 *      menu: menu 0 for a common ride, menu 1 with one entry more for a ride against the clock.
 *      That entry leads to menu 2, from where menu 3 chooses the ghost and menu 4 the look of
 *      the slope. Up and down move the cursor, the buttons 0x860 take the entry. Entry 1 of
 *      menu 1 falls into the code of menu 0 after its number is lowered by one. Commands 153
 *      and 152 stop the sounds and let them go on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071AF7F ff7 RunSnowboardPause */
void RunSnowboardPause(void)
{
    if (snowboardInStory == 1) {
        if (snowboard->buttonsPressed & 0x800) {
            snowboard->isPaused ^= 1;
        }
        if (snowboard->isPaused) {
            snowboard->soundCommand->command = 153;
            RunSoundCommand(snowboard->soundCommand->command, 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            snowboard->soundCommand->command = 152;
            RunSoundCommand(snowboard->soundCommand->command, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    } else if (!snowboard->isPaused) {
        if (snowboard->buttonsPressed & 0x800) {
            snowboard->isPaused = 1;
            PauseMidi();
            if (snowboard->isTimeAttack) {
                pauseMenu = 1;
                pauseCursor = 1;
            } else {
                pauseMenu = 0;
                pauseCursor = 0;
            }
            snowboard->soundCommand->command = 153;
            RunSoundCommand(snowboard->soundCommand->command, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    } else {
        if (snowboard->buttonsPressed & 0x1000) {
            pauseCursor--;
        }
        if (snowboard->buttonsPressed & 0x4000) {
            pauseCursor++;
        }
        switch (pauseMenu) {
        case 0:
            if (pauseCursor < 0) {
                pauseCursor = 0;
            } else if (pauseCursor > 2) {
                pauseCursor = 2;
            }
            ((Object *)snowboardPanel)->DrawPauseMenu(pauseCursor);
            break;
        case 1:
            if (pauseCursor < 0) {
                pauseCursor = 0;
            } else if (pauseCursor > 3) {
                pauseCursor = 3;
            }
            ((Object *)snowboardPanel)->DrawTimeAttackPauseMenu(pauseCursor);
            break;
        case 2:
            if (pauseCursor < 0) {
                pauseCursor = 0;
            } else if (pauseCursor > 1) {
                pauseCursor = 1;
            }
            ((Object *)snowboardPanel)->DrawOptionMenu(pauseCursor);
            break;
        case 3:
            if (pauseCursor <= 0) {
                pauseCursor = 0;
                ghostChoice = 0;
            } else if (pauseCursor == 1) {
                ghostChoice = 1;
            } else if (pauseCursor == 2) {
                ghostChoice = 2;
            } else if (pauseCursor >= 3) {
                pauseCursor = 3;
                ghostChoice = 3;
            }
            ((Object *)snowboardPanel)->DrawGhostMenu(pauseCursor);
            break;
        case 4:
            if (pauseCursor <= 0) {
                pauseCursor = 0;
                slopeIsChecked = 0;
            } else if (pauseCursor >= 1) {
                pauseCursor = 1;
                slopeIsChecked = 1;
            }
            ((Object *)snowboardPanel)->DrawSurfaceMenu(pauseCursor);
        }
        if (snowboard->buttonsPressed & 0x860) {
            switch (pauseMenu) {
            case 1:
                if (!pauseCursor) {
                    pauseMenu = 2;
                    break;
                }
                pauseCursor--;
            case 0:
                switch (pauseCursor) {
                case 0:
                    snowboard->isPaused = 0;
                    break;
                case 1:
                    snowboardStepRoutine = (int)RetryFadeStep;
                    StopMidi();
                    snowboard->isPaused = 0;
                    break;
                case 2:
                    snowboardStepRoutine = (int)LeaveFadeStep;
                    StopMidi();
                    snowboard->isPaused = 0;
                }
                break;
            case 2:
                switch (pauseCursor) {
                case 0:
                    pauseMenu = 3;
                    pauseCursor = ghostChoice;
                    break;
                case 1:
                    pauseMenu = 4;
                    pauseCursor = slopeIsChecked;
                }
                break;
            case 3:
                switch (pauseCursor) {
                case 0:
                    ghostChoice = 0;
                    break;
                case 1:
                    ghostChoice = 1;
                    break;
                case 2:
                    ghostChoice = 2;
                    break;
                case 3:
                    ghostChoice = 3;
                }
                snowboard->isPaused = 0;
                break;
            case 4:
                switch (pauseCursor) {
                case 0:
                    slopeIsChecked = 0;
                    break;
                case 1:
                    slopeIsChecked = 1;
                }
                snowboard->isPaused = 0;
            }
        }
        if (!snowboard->isPaused && (snowboardStepRoutine != (int)RetryFadeStep && snowboardStepRoutine != (int)LeaveFadeStep)) {
            snowboard->soundCommand->command = 152;
            RunSoundCommand(snowboard->soundCommand->command, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!snowboardInStory) {
                ResumeMidi();
            }
        }
    }
}

/* WHAT IT DOES: Loads the fourteen sound effects of the snowboard game.
 * HOW: Also points the sound command at the room for it inside the state of the game.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071B538 ff7 LoadSnowboardSounds */
void LoadSnowboardSounds(void)
{
    int index;

    for (index = 13; index >= 0; index--) {
        LoadSoundEffect(snowboardSounds[index], 0);
    }
    snowboard->soundCommand = (SoundCommand *)((int)snowboard + 636);
}

/* WHAT IT DOES: Frees the fourteen sound effects of the snowboard game.
 * HOW: Goes over the same list as LoadSnowboardSounds, from the last to the first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071B585 ff7 UnloadSnowboardSounds */
void UnloadSnowboardSounds(void)
{
    int index;

    for (index = 13; index >= 0; index--) {
        UnloadSoundEffect(snowboardSounds[index], 15);
    }
}

/* WHAT IT DOES: Reads the best times and scores out of the save data.
 * HOW: Each of the three courses has a time of four bytes and one byte more for the score. The
 *      time also becomes the first of the list of five; the other four are cleared.
 * Entry: nothing.
 * Exit: the times in the game are set */
/* @implements 0x0071B5BC ff7 ReadSnowboardTimes */
void ReadSnowboardTimes(void)
{
    int place;
    int course;
    RaceTime time;
    SavedTimes *theSaved;

    theSaved = (SavedTimes *)savedSnowboardTimes;
    for (course = 0; course < 3; course++) {
        time.part.b0 = theSaved->best[course][0];
        time.part.b1 = theSaved->best[course][1];
        time.part.b2 = theSaved->best[course][2];
        time.part.b3 = theSaved->best[course][3];
        ((RaceTimes *)snowboard)->best[course] = time;
        ((RaceTimes *)snowboard)->bestScores[course] = theSaved->bestScores[course];
    }
    for (course = 0; course < 3; course++) {
        ((RaceTimes *)snowboard)->list[course][0] = ((RaceTimes *)snowboard)->best[course];
        for (place = 1; place < 5; place++) {
            ((RaceTimes *)snowboard)->list[course][place].all = 0;
        }
    }
}

/* WHAT IT DOES: Writes the best times and scores of the three courses to the save data.
 * HOW: Takes each time apart into four bytes, the lowest first. The rest of the list of five is
 *      not kept.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071B6FC ff7 WriteSnowboardTimes */
void WriteSnowboardTimes(void)
{
    int course;
    u32 time;
    void *theSaved;

    theSaved = savedSnowboardTimes;
    for (course = 0; course < 3; course++) {
        time = *(int *)((char *)snowboard + course * 4 + 20);
        *(u8 *)((char *)theSaved + course * 4) = time & 0xff;
        *(u8 *)((char *)theSaved + course * 4 + 1) = time >> 8 & 0xff;
        *(u8 *)((char *)theSaved + course * 4 + 2) = time >> 16 & 0xff;
        *(u8 *)((char *)theSaved + course * 4 + 3) = time >> 24 & 0xff;
        *(u8 *)((char *)theSaved + course + 12) = *(u8 *)((char *)snowboard + course + 32);
    }
}

/* WHAT IT DOES: Keeps the time and the score of a ride when they are better than the best ones
 *      of the course.
 * HOW: An empty best time counts as slower than any other.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071B7A3 ff7 KeepBestScore */
void KeepBestScore(void)
{
    int course;

    course = snowboard->courseNumber - 1;
    if (!*(int *)((char *)snowboard + course * 4 + 20) || *(int *)((char *)snowboard + course * 4 + 20) > snowboard->raceTime) {
        *(int *)((char *)snowboard + course * 4 + 20) = snowboard->raceTime;
    }
    if (*(u8 *)((char *)snowboard + course + 32) < snowboard->totalScore) {
        *(u8 *)((char *)snowboard + course + 32) = snowboard->totalScore;
    }
}

/* WHAT IT DOES: Puts the time of this race into the list of its course.
 * HOW: Finds the first entry that is empty or slower, moves the ones after it down and writes
 *      the time there. A new first entry is also the best time.
 * Entry: nothing.
 * Exit: returns the place in the list, 5 when the time is not in it */
/* @implements 0x0071B825 ff7 EnterRaceTime */
int EnterRaceTime(void)
{
    int place;
    int rowNow;
    RaceTime *ownList;
    RaceTime listed;
    RaceTime time;

    ownList = ((RaceTimes *)snowboard)->list[snowboard->courseNumber - 1];
    time = *(RaceTime *)&snowboard->raceTime;
    for (place = 0; place < 5; place++) {
        listed = ownList[place];
        if (!listed.all || time.all < listed.all) {
            break;
        }
    }
    if (place < 5) {
        for (rowNow = 3; rowNow >= place; rowNow--) {
            ownList[rowNow + 1] = ownList[rowNow];
        }
        ownList[place] = time;
        if (!place) {
            ((RaceTimes *)snowboard)->best[snowboard->courseNumber - 1] = time;
        }
    }
    return place;
}

/* WHAT IT DOES: Keeps the place of the rider before he is moved.
 * HOW: Copies his place, his piece and his face. RestoreRiderPlace puts them back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071B8ED ff7 KeepRiderPlace */
void KeepRiderPlace(void)
{
    *(Block12 *)((char *)snowboard + 148) = *(Block12 *)((char *)snowboard + 364);
    snowboard->pieceInPartBefore = snowboard->pieceInPart;
    snowboard->pieceInCourseBefore = snowboard->pieceInCourse;
    snowboard->faceNumberBefore = snowboard->faceNumber;
}

/* WHAT IT DOES: Puts the rider back to the place he was kept at.
 * HOW: Copies the place, the piece and the face that KeepRiderPlace has put aside.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071B966 ff7 RestoreRiderPlace */
void RestoreRiderPlace(void)
{
    *(Block12 *)((char *)snowboard + 364) = *(Block12 *)((char *)snowboard + 148);
    snowboard->pieceInPart = snowboard->pieceInPartBefore;
    snowboard->pieceInCourse = snowboard->pieceInCourseBefore;
    snowboard->faceNumber = snowboard->faceNumberBefore;
}

/* WHAT IT DOES: Sets the point from which all is measured to the piece the rider is on.
 * HOW: Reads the place of that piece from the table of his part of the course.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071B9DF ff7 TakePiecePlace */
void TakePiecePlace(void)
{
    PresentPiecePlace *place;

    place = (PresentPiecePlace *)(snowboard->coursePart->piecePlaces + snowboard->pieceInPart * 12);
    snowboard->pieceX = place->x;
    snowboard->pieceY = place->y;
    snowboard->pieceZ = place->z;
}

/* WHAT IT DOES: Lets the tilt of the rider follow the tilt of the ground softly.
 * HOW: Works in steps of 1/4096 of a turn. The tilt to the side goes an eighth of the way with
 *      each step, the tilt to the front a quarter, but always at least one unit.
 * Entry: nothing.
 * Exit: the tilt the rider is drawn with is changed. */
/* @implements 0x0071BA3F ff7 EaseRiderTilt */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void EaseRiderTilt(void)
{
    int thisDifference;
    int step;

    thisDifference = (int)((snowboard->groundTiltZ - snowboard->riderTiltZ) * 651.8986f);
    if (thisDifference) {
        step = abs(thisDifference) >> 3;
        if (!step) {
            step = 1;
        }
        if (thisDifference < 0) {
            step = -step;
        }
        snowboard->riderTiltZ = (float)step * 0.0015339808f + snowboard->riderTiltZ;
    }
    thisDifference = (int)((snowboard->groundTiltX - snowboard->riderTiltX) * 651.8986f);
    if (thisDifference) {
        step = abs(thisDifference) >> 2;
        if (!step) {
            step = 1;
        }
        if (thisDifference < 0) {
            step = -step;
        }
        snowboard->riderTiltX = (float)step * 0.0015339808f + snowboard->riderTiltX;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the memory of the ride that is recorded and of the three ghosts.
 * HOW: Only the pointer of the recorded ride is cleared; it alone tells whether the memory is
 *      there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071BB31 ff7 FreeGhostRides */
void FreeGhostRides(void)
{
    MemoryBlock *third;
    MemoryBlock *second;
    MemoryBlock *first;
    int *recorded;

    recorded = recordedRide;
    FreeSnowboardMemory((int)recorded);
    first = (MemoryBlock *)ghostRows[0].nextFrames;
    FreeSnowboardMemory((int)first);
    second = secondGhostFrames;
    FreeSnowboardMemory((int)second);
    third = thirdGhostFrames;
    FreeSnowboardMemory((int)third);
    recordedRide = 0;
}

/* WHAT IT DOES: Makes the ride that has just ended the ghost of its course.
 * HOW: Copies the whole recording of 0x8000 words and notes its length and its time.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071BB97 ff7 KeepRideAsGhost */
void KeepRideAsGhost(void)
{
    KeptGhost *ghost;
    int count;
    int *targetHere;
    int *source;

    ghost = (KeptGhost *)(snowboard->courseNumber * 16 + (int)snowboardRides);
    ghost->isKept = 1;
    ghost->frameCount = recordedFrameCount;
    ghost->time = snowboard->raceTime;
    source = recordedRide;
    targetHere = ghost->frames;
    count = 0x8000;
    while (count--) {
        *targetHere = *source;
        targetHere++;
        source++;
    }
}

/* WHAT IT DOES: Records where the rider is, for the ghost of a later ride.
 * HOW: One frame takes 15 bytes: the upper 24 bits of the three coordinates, then the tilt to
 *      the front, the turn and the tilt to the side as angles of two bytes, all with the high
 *      byte first. Stops at 0x2220 frames, when the memory is full, and does nothing on no
 *      course or in the pause.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071BC21 ff7 RecordRide */
void RecordRide(void)
{
    int number;
    RecordedFrame *record;

    if (!snowboard->courseNumber) {
        return;
    }
    if (!snowboard->isMoving) {
        return;
    }
    number = recordedFrameCount;
    if (number >= 0x2220) {
        return;
    }
    record = (RecordedFrame *)((int)recordedRide + number * 15);
    recordedFrameCount = number + 1;
    number = (int)snowboard->riderX;
    record->xHigh = number >> 24 & 0xff;
    record->xMiddle = number >> 16 & 0xff;
    record->xLow = number >> 8 & 0xff;
    number = (int)snowboard->riderY;
    record->yHigh = number >> 24 & 0xff;
    record->yMiddle = number >> 16 & 0xff;
    record->yLow = number >> 8 & 0xff;
    number = (int)snowboard->riderZ;
    record->zHigh = number >> 24 & 0xff;
    record->zMiddle = number >> 16 & 0xff;
    record->zLow = number >> 8 & 0xff;
    number = (int)(snowboard->riderTiltX * 651.8986f);
    record->frontTiltHigh = number >> 8 & 0xff;
    record->frontTiltLow = number & 0xff;
    number = (int)(snowboard->riderTurn * 651.8986f);
    record->turnHigh = number >> 8 & 0xff;
    record->turnLow = number & 0xff;
    number = (int)(snowboard->riderTiltZ * 651.8986f);
    record->sideTiltHigh = number >> 8 & 0xff;
    record->sideTiltLow = number & 0xff;
}

/* WHAT IT DOES: Moves the ghost of the best ride along and puts it into the list of things to
 *      draw.
 * HOW: Goes one frame further in the recording and stays at its last one. The place and the
 *      angles are put together from their bytes again, turned into a matrix and measured from
 *      the present piece. A ghost has two parts; the second uses the matrix of the first.
 *      Choices 1 and 2 have fixed parts, choice 3 shows part 280 and one of four parts in turn,
 *      choice 0 draws nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071BE0C ff7 DrawGhost */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawGhost(void)
{
    SecretGhostSecondThing *secretSecondUsed;
    SecretGhostFirstThing *theThingC;
    GhostSecondThing *thingB;
    GhostFirstThing *thingA;
    int drawWay;
    int matrix[16];
    PlayedGhost *ghost;
    int number;
    GhostFrame *record;
    ScratchCorners *work;

    if (!snowboard->courseNumber) {
        return;
    }
    ghost = (PlayedGhost *)(snowboard->courseNumber * 16 + (int)snowboardRides);
    if (!ghost->isKept) {
        return;
    }
    work = GetScratchpad(0);
    number = ghost->position;
    if (snowboard->isMoving && number + 1 < ghost->frameCount) {
        number++;
        ghost->position = number;
    }
    if (number < 0) {
        return;
    }
    if (!ghostChoice) {
        return;
    }
    if (snowboard->drawsFrame) {
        record = (GhostFrame *)(ghost->frames + number * 15);
        work->corner2X = record->frontTiltHigh * 256 | record->frontTiltLow;
        work->corner2Y = 0;
        work->corner2Z = record->sideTiltHigh * 256 | record->sideTiltLow;
        PsxMakeTurnYXZ((PsxShortVector *)((int)work + 16), (s16 *)((int)work + 64));
        PsxMakeTurnY(-(s16)(record->turnHigh * 256 | record->turnLow), (PsxTurnMatrix *)((int)work + 94));
        PsxMultiplyTurnsInPlace((s16 *)((int)work + 64), (s16 *)((int)work + 94), (int)work + 64);
        number = record->xHigh << 24 | record->xMiddle << 16 | record->xLow * 256;
        work->matrixShiftX = (number >> 12) - snowboard->pieceX;
        number = record->yHigh << 24 | record->yMiddle << 16 | record->yLow * 256;
        work->matrixShiftY = (number >> 12) - snowboard->pieceY;
        number = record->zHigh << 24 | record->zMiddle << 16 | record->zLow * 256;
        work->matrixShiftZ = (number >> 12) - snowboard->pieceZ;
        PsxMatrixToFloat((PsxMatrix *)((int)work + 64), (Matrix4 *)matrix);
        drawWay = 3;
        if (ghostChoice < 3) {
            number = ghostChoice * 2 + (-2);
            thingA = (GhostFirstThing *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            memcpy(thingA, (const void *)matrix, 64);
            thingA->matrixUse = 0;
            thingA->modelPart = ghostFirstParts[number];
            thingA->drawWay = drawWay;
            thingA->shade = 0;
            thingB = (GhostSecondThing *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            thingB->matrixUse = 2;
            thingB->modelPart = ghostSecondParts[number];
            thingB->drawWay = drawWay;
            thingB->shade = 0;
        } else {
            theThingC = (SecretGhostFirstThing *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            memcpy(theThingC, (const void *)matrix, 64);
            theThingC->matrixUse = 0;
            theThingC->modelPart = 280;
            theThingC->drawWay = drawWay;
            theThingC->shade = 0;
            secretSecondUsed = (SecretGhostSecondThing *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            secretSecondUsed->matrixUse = 2;
            secretSecondUsed->modelPart = secretGhostParts[snowboard->frameNumber >> 1 & 3];
            secretSecondUsed->drawWay = drawWay;
            secretSecondUsed->shade = 0;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the rider at the start of a ride and clears all that belongs to the last
 *      one.
 * HOW: Clears the clock, the points and the mistakes, puts him in the middle of the given piece
 *      and finds the face he stands on. The effects, the moving things and the ghosts start
 *      anew. At the Gold Saucer the second course opens with 70 points on the first one, the
 *      third with 70 on the second.
 * Entry: the part of the course, the piece in it and the step the rider begins with.
 * Exit: the ride is ready to begin. */
/* @implements 0x0071C1D5 ff7 ResetRide */
void ResetRide(int part, int piece, s16 firstStep)
{
    SearchedShape *shape;
    s16 place[2];
    s16 placeZ;
    int turn[8];

    snowboard->isTimeAttack = 0;
    snowboard->raceTime = 0;
    snowboard->isRacing = 0;
    snowboard->shownSpeed = 0;
    snowboard->isPaused = 0;
    snowboard->groundCountdown = 0;
    snowboard->mistakeCount = 0;
    snowboard->balloonPoints = 0;
    snowboard->hasBoost = 0;
    snowboard->clockBefore = 0;
    if (snowboardInStory == 1) {
        slopeMusicMuffled = 0;
        riderLeftSlope = 0;
    }
    snowboard->courseNumber = 0;
    snowboard->partNumber = part;
    snowboard->coursePart = (CoursePart *)((int)snowboard->courseParts + part * 32);
    snowboard->pieceInPart = piece;
    shape = (SearchedShape *)((int)snowboard->shapes + snowboard->coursePart->shapeNumbers[piece] * 884);
    slopeCameraTilt = slopeCameraStartTilt;
    slopeCameraRoll = slopeCameraStartRoll;
    slopeCameraDistanceX = slopeCameraStartDistance;
    *(int *)&slopeCameraDistanceZ = slopeCameraStartDepth;
    slopeCameraAngles = 0.0f;
    slopeCameraAngleTurn = 3.1415927f;
    slopeCameraAngleRoll = 0.0f;
    PsxMakeTurnY(-snowboard->coursePart->pieceAngles[piece], (PsxTurnMatrix *)turn);
    place[0] = shape->leftLimit + shape->rightLimit >> 1;
    place[1] = shape->startMiddleY + shape->endMiddleY >> 1;
    placeZ = shape->startLimit + shape->endLimit >> 1;
    PsxTurnShortToShort((PsxTurnMatrix *)turn, (PsxShortVector *)place, (int)place);
    snowboard->pieceX = ((PiecePlace *)snowboard->coursePart->piecePlaces)[piece].x;
    snowboard->pieceY = ((PiecePlace *)snowboard->coursePart->piecePlaces)[piece].y;
    snowboard->pieceZ = ((PiecePlace *)snowboard->coursePart->piecePlaces)[piece].z;
    snowboard->riderX = (float)(snowboard->pieceX + place[0] << 12);
    snowboard->riderY = (float)(snowboard->pieceY + place[1] << 12);
    snowboard->riderZ = (float)(snowboard->pieceZ + placeZ << 12);
    snowboard->velocityX = 0.0f;
    snowboard->velocityY = 0.0f;
    snowboard->velocityZ = 0.0f;
    snowboard->riderTurnX = 0;
    snowboard->riderTurn = (float)snowboard->coursePart->pieceAngles[piece] * 0.0015339808f;
    snowboard->riderTurnZ = 0;
    snowboard->riderTiltX = 0.0f;
    snowboard->groundTiltX = 0.0f;
    snowboard->riderTiltY = 0;
    snowboard->groundTiltY = 0;
    snowboard->riderTiltZ = 0.0f;
    snowboard->groundTiltZ = 0.0f;
    snowboard->riderStep = firstStep;
    snowboard->speed = 0;
    place[0] = (int)snowboard->riderX >> 12;
    place[1] = (int)snowboard->riderY >> 12;
    placeZ = (int)snowboard->riderZ >> 12;
    snowboard->faceNumber = FindSlopeFace((PsxShortVector *)place, shape, (SlopeSearch *)GetScratchpad(0));
    ResetRiderModelAndSound();
    SetupSlopeActors();
    ResetSlopeActors();
    if (!snowboardInStory) {
        ResetGhosts();
    }
    snowboard->pathAngle = 0;
    snowboard->pieceAngle = 0;
    if (!snowboardInStory) {
        snowboard->courseParts->secondCourseClosed = snowboard->firstCourseScore < 70;
        snowboard->courseParts->thirdCourseClosed = snowboard->secondCourseScore < 70;
    }
    rideFinished = 0;
    snowboardStepCount = 0;
}

/* WHAT IT DOES: Sets the recording and the three ghosts to their beginning.
 * HOW: Each ghost starts one before its first frame. The memory of 0x20000 bytes for each of
 *      the four is taken only the first time.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071C69D ff7 ResetGhosts */
void ResetGhosts(void)
{
    recordedFrameCount = 0;
    recordedRideLength = 0;
    ghostRows[0].nextPosition = 0xffff;
    secondGhostPosition = 0xffff;
    thirdGhostPosition = 0xffff;
    if (!recordedRide) {
        recordedRide = (int *)AllocSnowboardMemory(0x20000);
        ghostRows[0].nextFrames = (int)AllocSnowboardMemory(0x20000);
        secondGhostFrames = AllocSnowboardMemory(0x20000);
        thirdGhostFrames = AllocSnowboardMemory(0x20000);
    }
}

/* WHAT IT DOES: Draws the pieces of the slope from the rider on.
 * HOW: Starts piecesBehind pieces behind him and draws up to pieceLimit. When that lies before
 *      the first piece of his part, it goes on in the part before. A piece of kind 3 parts the
 *      way in two: the first way is drawn to its end and then the second, with as many pieces
 *      as the first one had. Steps that only catch up with the clock draw no ground, but the
 *      moving things are looked after all the same.
 * Entry: piecesBehind = how many pieces behind the rider; pieceLimit = how many to draw
 * Exit: nothing. */
/* @implements 0x0071C720 ff7 DrawSlope */
void DrawSlope(s16 piecesBehind, s16 pieceLimit)
{
    s16 part;
    s16 before;
    s16 piece;
    SlopeWork *ownWork;

    ownWork = (SlopeWork *)GetScratchpad(0);
    ownWork->otherWay = 0;
    ownWork->isChecked = snowboard->isTimeAttack & slopeIsChecked;
    ownWork->piecesLeft = pieceLimit;
    ownWork->riderPart = snowboard->partNumber;
    ownWork->riderPiece = snowboard->pieceInPart;
    ownWork->originX = snowboard->pieceX;
    ownWork->originY = snowboard->pieceY;
    ownWork->originZ = snowboard->pieceZ;
    ownWork->drawnCount = 0;
    piece = snowboard->pieceInPart - piecesBehind;
    part = snowboard->partNumber;
    if (piece < 0) {
        before = snowboard->coursePart->partBefore;
        if (before == 255) {
            piece = 0;
        } else {
            piece = *(s16 *)((char *)snowboard->courseParts + before * 32) + piece;
            if (piece < 0) {
                piece = 0;
            }
            part = before;
        }
    }
    ownWork->part = part;
    ownWork->piece = piece;
    ownWork->coursePart = (DrawnCoursePart *)((int)snowboard->courseParts + part * 32);
    ownWork->piecePlace = (DrawnPiecePlace *)(ownWork->coursePart->piecePlaces + ownWork->piece * 12);
    SetSlopePiece(ownWork);
    if (!snowboard->drawsFrame) {
        goto drawActors;
    }
    ProjectFirstPiece(ownWork);
    DrawSlopePiece(ownWork);
    NoteDrawnPiece(ownWork);
    for (;;) {
        ownWork->wayFlag = 0;
        while (ownWork->piecesLeft-- > 0) {
            if (ownWork->shape->kind == 3) {
                ownWork->part = ownWork->coursePart->firstWay;
                ownWork->otherWay = ownWork->coursePart->secondWay;
                ownWork->coursePart = (DrawnCoursePart *)((int)snowboard->courseParts + ownWork->part * 32);
                ownWork->piece = 0;
                ownWork->piecePlace = (DrawnPiecePlace *)ownWork->coursePart->piecePlaces;
                ownWork->piecesLeft--;
                ownWork->piecesAtFork = ownWork->piecesLeft;
                ownWork->startsWay = 1;
            } else {
                ownWork->piece++;
                if (ownWork->piece >= ownWork->coursePart->pieceCount) {
                    break;
                }
                ownWork->piecePlace++;
                ownWork->startsWay = 0;
            }
            SetSlopePiece(ownWork);
            if (ownWork->startsWay) {
                ProjectNextPiece(ownWork, (int)ownWork + 0x41c, (int *)((int)ownWork + 0x5b0));
            } else {
                ProjectNextPiece(ownWork, (int)ownWork + 908, (int *)((int)ownWork + 0x594));
            }
            DrawSlopePiece(ownWork);
            NoteDrawnPiece(ownWork);
        }
        if (ownWork->otherWay) {
            ownWork->part = ownWork->otherWay;
            ownWork->otherWay = 0;
            ownWork->coursePart = (DrawnCoursePart *)((int)snowboard->courseParts + ownWork->part * 32);
            ownWork->piece = 0;
            ownWork->piecePlace = (DrawnPiecePlace *)ownWork->coursePart->piecePlaces;
            ownWork->piecesLeft = ownWork->piecesAtFork;
            SetSlopePiece(ownWork);
            if (!ProjectNextPiece(ownWork, (int)ownWork + 0x47c, (int *)((int)ownWork + 0x5c8))) {
                DrawSlopePiece(ownWork);
                NoteDrawnPiece(ownWork);
                continue;
            }
        }
        break;
    }
    ((Object *)snowboard->slopeDrawer)->FlushSlopeLists();
    PlaceSlopeThings(ownWork);
drawActors:
    UpdatePieceActors(ownWork);
    DrawSlopeActors(ownWork);
}

/* WHAT IT DOES: Sets the matrix for one piece of the slope.
 * HOW: The turn comes from the angle of the piece (4096 steps to a turn), the place from the
 *      piece less the place of the piece the rider is on.
 * Entry: work = the work area
 * Exit: the matrix is handed to the drawer and the work area points at the shape of the piece */
/* @implements 0x0071CB4C ff7 SetSlopePiece */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetSlopePiece(SlopeWork *work)
{
    SlopePieceMatrix *matrix;
    float theSine;
    float cosine;
    float angle;

    angle = -((float)work->coursePart->pieceAngles[work->piece] * 0.0015339808f);
    matrix = (SlopePieceMatrix *)((int)work + 108);
    theSine = sinf(angle);
    cosine = cosf(angle);
    matrix->m00 = *(int *)&cosine;
    matrix->m01 = 0;
    matrix->m02 = *(int *)&theSine;
    matrix->m03 = 0;
    matrix->m10 = 0;
    matrix->m11 = 0x3f800000;
    matrix->m12 = 0;
    matrix->m13 = 0;
    matrix->m20 = -theSine;
    matrix->m21 = 0;
    matrix->m22 = *(int *)&cosine;
    matrix->m23 = 0;
    matrix->m30 = 0;
    matrix->m31 = 0;
    matrix->m32 = 0;
    matrix->m33 = 0x3f800000;
    work->matrixX = (float)(work->piecePlace->x - work->originX);
    work->matrixY = (float)(work->piecePlace->y - work->originY);
    work->matrixZ = (float)(work->piecePlace->z - work->originZ);
    ((Object *)snowboard->slopeDrawer)->SetSlopeMatrix((int)work + 108);
    work->shape = (DrawnShape *)((int)snowboard->shapes + work->coursePart->shapeNumbers[work->piece] * 884);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Works out the corners of a piece that joins on to one drawn before.
 * HOW: The first row of seven corners and their colours is taken over from the piece before, so
 *      that no gap shows. The other 42 are worked out. At a parting of the way the last row is
 *      widened.
 * Entry: the work area, the seven corners and the seven colours to take over.
 * Exit: returns 0. */
/* @implements 0x0071CCDC ff7 ProjectNextPiece */
int ProjectNextPiece(SlopeWork *work, int rowCorners, int *rowColours)
{
    PsxShortVector *oneCorner;
    int index;
    float pointX;
    float thisPointY;
    float pointZ;

    for (index = 0; index < 7; index++) {
        *(Block16 *)((char *)work + index * 16 + 236) = *(Block16 *)((char *)rowCorners + index * 16);
        *(int *)((char *)work + index * 4 + 0x4ec) = rowColours[index];
    }
    for (index = 7; index < 49; index++) {
        oneCorner = (PsxShortVector *)((int)work->shape + index * 8 + 8);
        pointX = (float)oneCorner->x;
        thisPointY = (float)oneCorner->y;
        pointZ = (float)oneCorner->z;
        ((Object *)snowboard->slopeDrawer)->ProjectSlopePoint((int)&pointX, (int)work + index * 16 + 236);
        *(int *)((char *)work + index * 4 + 0x4ec) = *(int *)((char *)work->shape + index * 4 + 400);
    }
    if (work->shape->kind == 3) {
        WidenForkRow(work);
    }
    return 0;
}

/* WHAT IT DOES: Works out the corners of the first piece of the slope that is drawn.
 * HOW: All 49 corners are worked out. The colours of the first row come from the last row of
 *      the piece before, which may lie in the part before; without one, the piece's own are
 *      used. At a parting of the way the last row is widened.
 * Entry: the work area.
 * Exit: nothing. */
/* @implements 0x0071CE07 ff7 ProjectFirstPiece */
void ProjectFirstPiece(SlopeWork *work)
{
    PsxShortVector *oneCorner;
    CoursePartBefore *partData;
    int *from;
    int *to;
    int piece;
    int partBefore;
    float theX;
    float curPointY;
    float ownPointZ;
    int indexKept;

    for (indexKept = 0; indexKept < 49; indexKept++) {
        oneCorner = (PsxShortVector *)((int)work->shape + indexKept * 8 + 8);
        theX = (float)oneCorner->x;
        curPointY = (float)oneCorner->y;
        ownPointZ = (float)oneCorner->z;
        ((Object *)snowboard->slopeDrawer)->ProjectSlopePoint((int)&theX, (int)work + indexKept * 16 + 236);
    }
    piece = work->piece - 1;
    if (piece < 0) {
        partBefore = work->coursePart->partBefore;
        if (partBefore == 255) {
            from = (int *)((int)work->shape + 400);
        } else {
            partData = (CoursePartBefore *)((int)snowboard->courseParts + partBefore * 32);
            piece = partData->pieceCount - 1;
            from = (int *)((int)snowboard->shapes + partData->shapeNumbers[piece] * 884 + 568);
        }
    } else {
        from = (int *)((int)snowboard->shapes + work->coursePart->shapeNumbers[piece] * 884 + 568);
    }
    to = (int *)((int)work + 0x4ec);
    for (indexKept = 0; indexKept < 7; indexKept++) {
        *to = *from;
        to++;
        from++;
    }
    for (from = (int *)((int)work->shape + 428); indexKept < 49; indexKept++) {
        *to = *from;
        to++;
        from++;
    }
    if (work->shape->kind == 3) {
        WidenForkRow(work);
    }
}

/* WHAT IT DOES: Makes the last row of a piece fine enough for the two ways that begin there.
 * HOW: Between each two of the seven corners it puts one in the middle, with the mean of the
 *      two colours. That makes 13 corners: the first way takes 0 to 6, the second 6 to 12.
 * Entry: the work area.
 * Exit: nothing. */
/* @implements 0x0071CFDE ff7 WidenForkRow */
void WidenForkRow(SlopeWork *work)
{
    ForkMiddleCorner *middle;
    ForkRightCorner *right;
    ForkLeftCorner *curLeft;
    u8 mixedColour[4];
    u8 oneColours[8];
    int corner;
    int oneTarget;

    oneTarget = 0;
    for (corner = 42; corner < 48; oneTarget += 2, corner++) {
        *(Block16 *)((char *)work + oneTarget * 16 + 0x41c) = *(Block16 *)((char *)work + corner * 16 + 236);
        middle = (ForkMiddleCorner *)((int)work + (oneTarget + 1) * 16 + 0x41c);
        right = (ForkRightCorner *)((int)work + (corner + 1) * 16 + 236);
        curLeft = (ForkLeftCorner *)((int)work + corner * 16 + 236);
        middle->x = (curLeft->x + right->x) * 0.5f;
        middle->y = (curLeft->y + right->y) * 0.5f;
        middle->z = (curLeft->z + right->z) * 0.5f;
        middle->w = (curLeft->w + right->w) * 0.5f;
        *(int *)((char *)oneColours + 4) = *(int *)((char *)work + corner * 4 + 0x4ec);
        *(int *)oneColours = *(int *)((char *)work + corner * 4 + 0x4f0);
        *(int *)((char *)work + oneTarget * 4 + 0x5b0) = *(int *)((char *)oneColours + 4);
        mixedColour[0] = oneColours[4] + oneColours[0] >> 1;
        mixedColour[1] = oneColours[5] + oneColours[1] >> 1;
        mixedColour[2] = oneColours[6] + oneColours[2] >> 1;
        mixedColour[3] = oneColours[7];
        *(int *)((char *)work + oneTarget * 4 + 0x5b4) = *(int *)mixedColour;
    }
    *(Block16 *)((char *)work + oneTarget * 16 + 0x41c) = *(Block16 *)((char *)work + corner * 16 + 236);
    *(int *)((char *)work + oneTarget * 4 + 0x5b0) = *(int *)((char *)work + corner * 4 + 0x4ec);
}

/* WHAT IT DOES: Draws the faces of one piece of the slope.
 * HOW: On snow it draws all 72 faces with the colour of each corner; on the checked slope it
 *      draws the 6 by 6 squares in two flat colours in turn. The two colours depend on the part
 *      of the course.
 * Entry: work = the work area, with the corners already worked out
 * Exit: nothing. */
/* @implements 0x0071D1CC ff7 DrawSlopePiece */
void DrawSlopePiece(SlopeWork *work)
{
    int colour;
    int square;
    int column;
    int first;
    int cornerB;
    int cornerC;
    int fourth;
    int evenColourVar;
    int oddColourHere;
    u32 curNumbers;
    int theI;
    int *faces;
    int firstNumberKept;
    int thirdNumberWord;
    int oneNumberB;
    int myPoints[12];
    int faceCount;
    int myColours[3];

    if (!work->isChecked) {
        faces = (int *)((int)work->shape + 596);
        for (faceCount = 0; faceCount < 72; faceCount++) {
            curNumbers = *faces;
            faces++;
            firstNumberKept = curNumbers & 0xff;
            oneNumberB = curNumbers >> 8 & 0xff;
            thirdNumberWord = curNumbers >> 16 & 0xff;
            for (theI = 0; theI < 3; theI++) {
                *(Block16 *)((char *)myPoints + theI * 16) = *(Block16 *)((char *)work + *(int *)((char *)&firstNumberKept + theI * 4) * 16 + 236);
                myColours[theI] = SwapColour(*(int *)((char *)work + *(int *)((char *)&firstNumberKept + theI * 4) * 4 + 0x4ec));
            }
            ((Object *)snowboard->slopeDrawer)->DrawSlopeTriangle((SlopeTriangle *)myPoints, myColours);
        }
    } else {
        column = 0;
        evenColourVar = checkColours[work->part].even;
        oddColourHere = checkColours[work->part].odd;
        for (square = 0; square < 42; square++) {
            column++;
            if (column >= 7) {
                column = 0;
                continue;
            }
            first = square;
            cornerB = square + 1;
            cornerC = square + 7;
            fourth = square + 8;
            colour = SwapColour(*(int *)((char *)&evenColourVar + (square & 1) * 4));
            ((Object *)snowboard->slopeDrawer)->DrawSlopeQuad((SlopeFirstCorner *)((int)work + first * 16 + 236), (SlopeSecondCorner *)((int)work + cornerB * 16 + 236), (SlopeThirdCorner *)((int)work + cornerC * 16 + 236), (SlopeFourthCorner *)((int)work + fourth * 16 + 236), colour);
        }
    }
}

/* WHAT IT DOES: Keeps a piece of the slope that was drawn, for the things that stand on it.
 * HOW: Notes the part, the piece, the shape and the matrix. After 20 pieces no more are taken.
 * Entry: the work area.
 * Exit: nothing. */
/* @implements 0x0071D425 ff7 NoteDrawnPiece */
void NoteDrawnPiece(SlopeWork *work)
{
    NewDrawnPiece *entry;

    if (work->drawnCount >= 20) {
    } else {
        entry = (NewDrawnPiece *)(work->drawnCount * 76 + (int)drawnPieces);
        entry->part = work->part;
        entry->piece = work->piece;
        entry->shape = (int)work->shape;
        *(Block64 *)((char *)entry + 12) = *(Block64 *)((char *)work + 108);
        work->drawnCount++;
    }
}

/* WHAT IT DOES: Puts the things that stand on the slope into the list of things to draw.
 * HOW: For each piece that was drawn a word names up to four things, one in each byte; those
 *      after the first use its matrix. When the word is 0, thing 231 in the story or 175 at the
 *      Gold Saucer is put at each of six corners along the edges.
 * Entry: work = the work area
 * Exit: entries are added to slopeThings */
/* @implements 0x0071D49D ff7 PlaceSlopeThings */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PlaceSlopeThings(SlopeWork *work)
{
    SaucerEdgeThing *edgeThingB;
    StoryEdgeThing *edgeThingA;
    PsxShortVector *corner_kept;
    float theTurnedX;
    float turnedY;
    float curTurnedZ;
    float pointX;
    float pointYVar;
    float pointZValue;
    int index;
    float originXNow;
    float originY;
    float thisOriginZ;
    PieceNextThing *nextThing;
    PieceFirstThing *firstThing;
    u32 theNumbers;
    int count;
    DrawnPiece *piece;

    if (!snowboard->drawsFrame) {
        return;
    }
    count = work->drawnCount;
    for (piece = (DrawnPiece *)drawnPieces; count--; *(int *)&piece += 76) {
        memcpy((void *)((int)work + 108), (const void *)((int)piece + 12), 64);
        theNumbers = *(int *)((char *)*(int *)((char *)snowboard->courseParts + piece->part * 32 + 20) + piece->piece * 4);
        if (theNumbers) {
            firstThing = (PieceFirstThing *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            memcpy(firstThing, (const void *)((int)work + 108), 64);
            firstThing->matrixUse = 0;
            firstThing->modelPart = theNumbers & 0xff;
            firstThing->drawWay = 0;
            firstThing->shade = 0;
            for (theNumbers >>= 8; theNumbers; theNumbers >>= 8) {
                nextThing = (PieceNextThing *)(slopeThingCount * 76 + (int)slopeThings);
                slopeThingCount++;
                nextThing->matrixUse = 2;
                nextThing->modelPart = theNumbers & 0xff;
                nextThing->drawWay = 0;
                nextThing->shade = 0;
            }
        } else {
            originXNow = work->matrixX;
            originY = work->matrixY;
            thisOriginZ = work->matrixZ;
            for (index = 0; index < 6; index++) {
                corner_kept = (PsxShortVector *)&((CoursePiece *)piece->shape)->corner[edgeThingCorners[index]];
                pointX = (float)corner_kept->x;
                pointYVar = (float)corner_kept->y;
                pointZValue = (float)corner_kept->z;
                RotateVector((int)work + 108, (int)&pointX, (int)&theTurnedX);
                work->matrixX = theTurnedX + originXNow;
                work->matrixY = turnedY + originY;
                work->matrixZ = curTurnedZ + thisOriginZ;
                if (snowboardInStory == 1) {
                    edgeThingA = (StoryEdgeThing *)(slopeThingCount * 76 + (int)slopeThings);
                    slopeThingCount++;
                    memcpy(edgeThingA, (const void *)((int)work + 108), 64);
                    edgeThingA->matrixUse = 0;
                    edgeThingA->modelPart = 231;
                    edgeThingA->drawWay = 2;
                    edgeThingA->shade = 0;
                } else {
                    edgeThingB = (SaucerEdgeThing *)(slopeThingCount * 76 + (int)slopeThings);
                    slopeThingCount++;
                    memcpy(edgeThingB, (const void *)((int)work + 108), 64);
                    edgeThingB->matrixUse = 0;
                    edgeThingB->modelPart = 175;
                    edgeThingB->drawWay = 2;
                    edgeThingB->shade = 0;
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Moves the things that belong to each piece that was drawn.
 * HOW: Works out the number of the piece in the whole course from its part and hands it on.
 * Entry: the work area.
 * Exit: nothing. */
/* @implements 0x0071D796 ff7 UpdatePieceActors */
void UpdatePieceActors(SlopeWork *work)
{
    s16 count;
    DrawnPieceNumber *piece;

    count = work->drawnCount;
    for (piece = (DrawnPieceNumber *)drawnPieces; count--; piece += 19) {
        UpdateSlopeActors(snowboard->firstPieces[piece->part] + piece->piece);
    }
}

/* WHAT IT DOES: Checks a move of the rider that is given in floating point.
 * HOW: Turns both places into whole numbers for FollowRiderPlace and back again.
 * Entry: the new place and the one before the move.
 * Exit: the new place is the old one when he hit the edge. */
/* @implements 0x0071D7FB ff7 MoveRiderPlace */
void MoveRiderPlace(FloatVector *place, FloatVector *placeBefore)
{
    int oldPlace[4];
    int newPlace[4];

    FloatVectorToLong((EffectScratchWork *)newPlace, place);
    FloatVectorToLong((EffectScratchWork *)oldPlace, placeBefore);
    FollowRiderPlace((EffectScratchWork *)newPlace, (EffectScratchWork *)oldPlace);
    LongVectorToFloat((EffectScratchWork *)newPlace, place);
    LongVectorToFloat((EffectScratchWork *)oldPlace, placeBefore);
}

/* WHAT IT DOES: Checks where a move takes the rider and finds the face he ends on.
 * HOW: Finds the row and the column of the piece from the limits kept with its first corners.
 *      One table gives a number for them and for the kind of the piece, another the routine for
 *      that number. When its answer is not 0 he has hit an edge: the new place becomes the old
 *      one again and HitSlopeEdge takes over. The count that would allow this only three times
 *      starts at 0 in each call, so it never stops anything.
 * Entry: place = the new place; placeBefore = the place before the move
 * Exit: when he stayed on the slope, the state of the game holds his place inside the piece */
/* @implements 0x0071D855 ff7 FollowRiderPlace */
void FollowRiderPlace(EffectScratchWork *place, EffectScratchWork *placeBefore)
{
    void *limits;
    int theRow;
    int column;
    int thisValue;
    SlopeSearch *work;

    work = (SlopeSearch *)GetScratchpad(0);
    work->tryCount = 0;
    work->part = snowboard->partNumber;
    work->piece = snowboard->pieceInPart;
    work->coursePart = snowboard->coursePart;
    work->placeX = place->x >> 12;
    work->placeZ = place->z >> 12;
    work->beforeX = placeBefore->x >> 12;
    work->beforeZ = placeBefore->z >> 12;
    TurnPlaceIntoPiece(work, work->piece);
    thisValue = work->insideX;
    limits = (void *)((int)work->shape + 8);
    for (column = 0; column < 3; column++) {
        if (thisValue < *(s16 *)((char *)limits + column * 8 + 6)) {
            break;
        }
    }
    thisValue = work->insideZ;
    for (theRow = 0; theRow < 3; theRow++) {
        if (thisValue > *(s16 *)((char *)limits + theRow * 8 + 30)) {
            break;
        }
    }
    thisValue = ((u8 *)slopeMoveTable)[theRow * 4 + column + work->shape->kind * 16];
    work->edgeKind = ((int (*)(int))slopeMoveRoutines[thisValue])((int)work);
    if (work->edgeKind && (++work->tryCount) < 4) {
        *(Block16 *)place = *(Block16 *)placeBefore;
        HitSlopeEdge(work, (int)place, (int)placeBefore);
    } else {
        snowboard->insideX = work->insideX;
        snowboard->insideZ = work->insideZ;
    }
}

/* WHAT IT DOES: Works out where a point lies inside a piece of the slope.
 * HOW: Takes the place of the piece off and turns the rest back by the angle of the piece.
 * Entry: the work area with the point, and the number of the piece in its part.
 * Exit: the work area holds the shape of the piece and the point inside it. */
/* @implements 0x0071DA30 ff7 TurnPlaceIntoPiece */
void TurnPlaceIntoPiece(SlopeSearch *work, s16 piece)
{
    SearchedPiecePlace *piecePlace;

    work->shape = (SearchedShape *)((int)snowboard->shapes + work->coursePart->shapeNumbers[piece] * 884);
    PsxMakeTurnY(-work->coursePart->pieceAngles[piece], (PsxTurnMatrix *)((int)work + 20));
    piecePlace = (SearchedPiecePlace *)(work->coursePart->piecePlaces + piece * 12);
    work->insideX = work->placeX - piecePlace->x;
    work->insideZ = work->placeZ - piecePlace->z;
    PsxTurnShortToShort((PsxTurnMatrix *)((int)work + 20), (PsxShortVector *)((int)work + 50), (int)work + 50);
}

/* WHAT IT DOES: Finds the face of a piece that a point is on.
 * HOW: Goes over the 72 faces from the last to the first. A face with a corner further away
 *      than the largest face of the piece is left out; then the point must be on the same side
 *      of all three edges. For that x and z are packed into one word and read back as two
 *      halves.
 * Entry: place = the point; shape = the piece; work = the work area
 * Exit: returns the number of the face, or -1; the work area holds its corners */
/* @implements 0x0071DADE ff7 FindSlopeFace */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FindSlopeFace(PsxShortVector *place, SearchedShape *shape, SlopeSearch *work)
{
    int curEdgeCEnd;
    int one_edge_cStart;
    int edgeCPointUsed;
    s16 oneEndCZ;
    s16 startCZHeld;
    SlopeEdgeEndC *endC;
    SlopeEdgeStartC *startC;
    s16 curEndCX;
    SlopeEdgePointC *pointC;
    s16 oneStartCX;
    int theEdgeBEnd;
    int cornerFive;
    int edgeBPoint;
    s16 end_bZ_kept;
    s16 startBZValue;
    SlopeEdgeEndB *ownEndB;
    SlopeEdgeStartB *startB;
    s16 end_bX_here;
    SlopeEdgePointB *pointB;
    s16 startBXValue;
    int myEdgeAEnd;
    int edgeAStart;
    int edgeAPoint;
    s16 endAZNow;
    s16 startAZNow;
    SlopeEdgeEndA *theEndA;
    SlopeEdgeStartA *startA;
    s16 oneEndAX;
    SlopeEdgePointA *pointA;
    s16 theStartAX;
    int face;
    SlopeCorner *thisCorner;
    int packedThird;
    int secondCorner;
    int packedPoint;
    int packedFirstHeld;
    int thisLimit;

    packedPoint = *(u16 *)place << 16 | *(u16 *)((char *)place + 4);
    thisLimit = shape->faceReach;
    face = 72;
    while (face--) {
        if (abs(*(s16 *)((char *)shape + *(u8 *)((char *)shape + face * 4 + 596) * 8 + 8) - place->x) > thisLimit) {
            continue;
        }
        if (abs(*(s16 *)((char *)shape + *(u8 *)((char *)shape + face * 4 + 596) * 8 + 12) - place->z) > thisLimit) {
            continue;
        }
        if (abs(*(s16 *)((char *)shape + *(u8 *)((char *)shape + face * 4 + 597) * 8 + 8) - place->x) > thisLimit) {
            continue;
        }
        if (abs(*(s16 *)((char *)shape + *(u8 *)((char *)shape + face * 4 + 597) * 8 + 12) - place->z) > thisLimit) {
            continue;
        }
        if (abs(*(s16 *)((char *)shape + *(u8 *)((char *)shape + face * 4 + 598) * 8 + 8) - place->x) > thisLimit) {
            continue;
        }
        if (abs(*(s16 *)((char *)shape + *(u8 *)((char *)shape + face * 4 + 598) * 8 + 12) - place->z) > thisLimit) {
            continue;
        }
        work->faceCorners = *(int *)((char *)shape + face * 4 + 596);
        thisCorner = (SlopeCorner *)(*(u8 *)((char *)work + 96) * 8 + (int)shape + 8);
        packedFirstHeld = thisCorner->x << 16 | thisCorner->z;
        thisCorner = (SlopeCorner *)(*(u8 *)((char *)work + 98) * 8 + (int)shape + 8);
        packedThird = thisCorner->x << 16 | thisCorner->z;
        myEdgeAEnd = packedFirstHeld;
        edgeAStart = packedThird;
        edgeAPoint = packedPoint;
        pointA = (SlopeEdgePointA *)&edgeAPoint;
        startA = (SlopeEdgeStartA *)&edgeAStart;
        theEndA = (SlopeEdgeEndA *)&myEdgeAEnd;
        theStartAX = startA->z - pointA->z;
        startAZNow = startA->x - pointA->x;
        oneEndAX = theEndA->z - pointA->z;
        endAZNow = theEndA->x - pointA->x;
        work->side = theStartAX * endAZNow - oneEndAX * startAZNow;
        if (work->side < 0) {
            continue;
        }
        thisCorner = (SlopeCorner *)(*(u8 *)((char *)work + 97) * 8 + (int)shape + 8);
        secondCorner = thisCorner->x << 16 | thisCorner->z;
        theEdgeBEnd = secondCorner;
        cornerFive = packedFirstHeld;
        edgeBPoint = packedPoint;
        pointB = (SlopeEdgePointB *)&edgeBPoint;
        startB = (SlopeEdgeStartB *)&cornerFive;
        ownEndB = (SlopeEdgeEndB *)&theEdgeBEnd;
        startBXValue = startB->z - pointB->z;
        startBZValue = startB->x - pointB->x;
        end_bX_here = ownEndB->z - pointB->z;
        end_bZ_kept = ownEndB->x - pointB->x;
        work->side = startBXValue * end_bZ_kept - end_bX_here * startBZValue;
        if (work->side < 0) {
            continue;
        }
        curEdgeCEnd = packedThird;
        one_edge_cStart = secondCorner;
        edgeCPointUsed = packedPoint;
        pointC = (SlopeEdgePointC *)&edgeCPointUsed;
        startC = (SlopeEdgeStartC *)&one_edge_cStart;
        endC = (SlopeEdgeEndC *)&curEdgeCEnd;
        oneStartCX = startC->z - pointC->z;
        startCZHeld = startC->x - pointC->x;
        curEndCX = endC->z - pointC->z;
        oneEndCZ = endC->x - pointC->x;
        work->side = oneStartCX * oneEndCZ - curEndCX * startCZHeld;
        if (work->side < 0) {
            continue;
        }
        break;
    }
    return face;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Finds the face for a rider who is still on the same piece.
 * HOW: The kind of the ground is the fourth byte of the face.
 * Entry: the work area.
 * Exit: returns 0, or 1 when he is on no face of the piece. */
/* @implements 0x0071DEBD ff7 StayOnPiece */
int StayOnPiece(SlopeSearch *work)
{
    work->face = FindSlopeFace((PsxShortVector *)((int)work + 50), work->shape, work);
    if (work->face < 0) {
        return 1;
    }
    snowboard->faceNumber = work->face;
    snowboard->groundKind = *(u8 *)((char *)work + 99);
    return 0;
}

/* WHAT IT DOES: Takes the rider on to the next piece of his part of the course.
 * HOW: After the last piece the story marks that he has left the slope and lets him go. A place
 *      that lies a little before the piece is moved to its beginning.
 * Entry: the work area.
 * Exit: returns 0; 1 when he is on no face of the piece; 2 at the end of the part at the Gold
 *        Saucer. */
/* @implements 0x0071DF1D ff7 EnterNextPiece */
int EnterNextPiece(SlopeSearch *work)
{
    work->piece++;
    if (work->piece >= work->coursePart->pieceCount) {
        if (!snowboardInStory) {
            return 2;
        }
        riderLeftSlope = 1;
        return 0;
    }
    TurnPlaceIntoPiece(work, work->piece);
    if (work->insideZ > 0) {
        work->insideZ = 0;
    }
    work->face = FindSlopeFace((PsxShortVector *)((int)work + 50), work->shape, work);
    if (work->face < 0) {
        return 1;
    }
    snowboard->pieceInPart = work->piece;
    snowboard->faceNumber = work->face;
    snowboard->groundKind = *(u8 *)((char *)work + 99);
    return 0;
}

/* WHAT IT DOES: Takes the rider back to the piece before.
 * HOW: Before the first piece it goes to the last piece of the part before, if there is one.
 * Entry: the work area.
 * Exit: returns 0, or 1 when there is no piece or he is on no face of it. */
/* @implements 0x0071E003 ff7 EnterPieceBefore */
int EnterPieceBefore(SlopeSearch *work)
{
    work->piece--;
    if (work->piece < 0) {
        if (work->coursePart->partBefore == 255) {
            return 1;
        }
        work->part = work->coursePart->partBefore;
        work->coursePart = (CoursePart *)((int)snowboard->courseParts + work->part * 32);
        work->piece = work->coursePart->pieceCount - 1;
        TurnPlaceIntoPiece(work, work->piece);
        work->face = FindSlopeFace((PsxShortVector *)((int)work + 50), work->shape, work);
        if (work->face < 0) {
            return 1;
        }
        snowboard->partNumber = work->part;
        snowboard->coursePart = work->coursePart;
    } else {
        TurnPlaceIntoPiece(work, work->piece);
        work->face = FindSlopeFace((PsxShortVector *)((int)work + 50), work->shape, work);
        if (work->face < 0) {
            return 1;
        }
    }
    snowboard->pieceInPart = work->piece;
    snowboard->faceNumber = work->face;
    snowboard->groundKind = *(u8 *)((char *)work + 99);
    return 0;
}

/* WHAT IT DOES: Finds the face of a rider who may just have left his piece at its lower end.
 * HOW: Tries his own piece first and the next one when he is on no face of it.
 * Entry: the work area.
 * Exit: returns 0, or the answer of EnterNextPiece. */
/* @implements 0x0071E17B ff7 StayOrEnterNext */
int StayOrEnterNext(SlopeSearch *work)
{
    work->face = FindSlopeFace((PsxShortVector *)((int)work + 50), work->shape, work);
    if (work->face < 0) {
        return EnterNextPiece(work);
    }
    snowboard->faceNumber = work->face;
    snowboard->groundKind = *(u8 *)((char *)work + 99);
    return 0;
}

/* WHAT IT DOES: Takes the rider into the first of the two ways where the course parts.
 * HOW: At the Gold Saucer a way may be closed.
 * Entry: the work area.
 * Exit: returns 0; 1 when he is on no face; 3 when the way is closed. */
/* @implements 0x0071E1E2 ff7 EnterFirstWay */
int EnterFirstWay(SlopeSearch *work)
{
    if (!snowboardInStory && *(s8 *)((char *)snowboard->courseParts + work->coursePart->firstWay * 32 + 2)) {
        return 3;
    }
    work->part = work->coursePart->firstWay;
    return EnterCoursePart(work);
}

/* WHAT IT DOES: Takes the rider to the first piece of another part of the course.
 * HOW: Finds the face there first; only when there is one is the part changed.
 * Entry: the work area with the number of the part.
 * Exit: returns 0, or 1 when he is on no face of the piece. */
/* @implements 0x0071E235 ff7 EnterCoursePart */
int EnterCoursePart(SlopeSearch *work)
{
    work->coursePart = (CoursePart *)((int)snowboard->courseParts + work->part * 32);
    work->piece = 0;
    TurnPlaceIntoPiece(work, work->piece);
    work->face = FindSlopeFace((PsxShortVector *)((int)work + 50), work->shape, work);
    if (work->face < 0) {
        return 1;
    }
    snowboard->partNumber = work->part;
    snowboard->pieceInPart = work->piece;
    snowboard->faceNumber = work->face;
    snowboard->coursePart = work->coursePart;
    snowboard->groundKind = *(u8 *)((char *)work + 99);
    return 0;
}

/* WHAT IT DOES: Takes the rider into the second of the two ways where the course parts.
 * HOW: At the Gold Saucer a way may be closed.
 * Entry: the work area.
 * Exit: returns 0; 1 when he is on no face; 4 when the way is closed. */
/* @implements 0x0071E308 ff7 EnterSecondWay */
int EnterSecondWay(SlopeSearch *work)
{
    if (!snowboardInStory && *(s8 *)((char *)snowboard->courseParts + work->coursePart->secondWay * 32 + 2)) {
        return 4;
    }
    work->part = work->coursePart->secondWay;
    return EnterCoursePart(work);
}

/* WHAT IT DOES: Finds the face of a rider who may just have left the fork toward the first way.
 * HOW: Tries his own piece first, then the first way, which may be closed at the Gold Saucer.
 * Entry: the work area.
 * Exit: returns 0; 1 when he is on no face; 3 when the way is closed. */
/* @implements 0x0071E35B ff7 StayOrEnterFirstWay */
int StayOrEnterFirstWay(SlopeSearch *work)
{
    work->face = FindSlopeFace((PsxShortVector *)((int)work + 50), work->shape, work);
    if (work->face < 0) {
        if (!snowboardInStory && *(s8 *)((char *)snowboard->courseParts + work->coursePart->firstWay * 32 + 2)) {
            return 3;
        }
        work->part = work->coursePart->firstWay;
        return EnterCoursePart(work);
    }
    snowboard->faceNumber = work->face;
    snowboard->groundKind = *(u8 *)((char *)work + 99);
    return 0;
}

/* WHAT IT DOES: Finds the face of a rider who may just have left the fork toward the second
 *      way.
 * HOW: Tries his own piece first, then the second way. Unlike its twin for the first way it
 *      looks at the mark of a closed way in the story too.
 * Entry: the work area.
 * Exit: returns 0; 1 when he is on no face; 4 when the way is closed. */
/* @implements 0x0071E403 ff7 StayOrEnterSecondWay */
int StayOrEnterSecondWay(SlopeSearch *work)
{
    work->face = FindSlopeFace((PsxShortVector *)((int)work + 50), work->shape, work);
    if (work->face < 0) {
        if (*(s8 *)((char *)snowboard->courseParts + work->coursePart->secondWay * 32 + 2)) {
            return 4;
        }
        work->part = work->coursePart->secondWay;
        return EnterCoursePart(work);
    }
    snowboard->faceNumber = work->face;
    snowboard->groundKind = *(u8 *)((char *)work + 99);
    return 0;
}

/* WHAT IT DOES: Answers for the places beside a piece: the rider has hit the edge.
 * HOW: Does nothing but give the answer.
 * Entry: nothing.
 * Exit: returns 1. */
/* @implements 0x0071E4A2 ff7 HitSideOfPiece */
int HitSideOfPiece(void)
{
    return 1;
}

/* WHAT IT DOES: Decides what happens when the rider hits the edge of the slope.
 * HOW: In step 2, or with a speed below 128, he simply stops. Otherwise his way is turned off
 *      the edge, and BounceRider gets the angle, brought to less than half a turn.
 * Entry: the work area, the new place and the old one; the places are not used.
 * Exit: nothing. */
/* @implements 0x0071E4AC ff7 HitSlopeEdge */
void HitSlopeEdge(SlopeSearch *work, int place, int placeBefore)
{
    int angle;

    if ((snowboard->riderStep & 0xff) == 2) {
        snowboard->velocityX = 0.0f;
        snowboard->velocityZ = 0.0f;
    } else if (snowboard->speed < 128) {
        snowboard->velocityX = 0.0f;
        snowboard->velocityZ = 0.0f;
    } else {
        angle = TurnFromSlopeEdge(work);
        if (angle > 0x800) {
            angle = 0x1000 - angle;
        }
        BounceRider((RiderBounce *)((int)snowboard + 328), angle);
    }
}

/* WHAT IT DOES: Turns the speed away from the edge of the slope.
 * HOW: The turn is twice the angle between the edge and the way he goes. At the side of a piece
 *      the angle of the edge comes from a corner of the piece, there being two for each row; at
 *      the end of the course or a closed way it lies across the path.
 * Entry: work = the work area, which says what kind of edge it is
 * Exit: the speed of the rider is turned; returns the angle of the turn */
/* @implements 0x0071E560 ff7 TurnFromSlopeEdge */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int TurnFromSlopeEdge(SlopeSearch *work)
{
    Matrix4 *turnMatrix;
    float theSine;
    float cosine;
    int matrixRoom[16];
    float radians;
    int myTurnedX;
    int turnedYHere;
    int ownTurnedZ;
    int thisEdgeAngle;
    int wayAngle;

    work->coursePart = snowboard->coursePart;
    work->piece = snowboard->pieceInPart;
    work->shape = (SearchedShape *)((int)snowboard->shapes + work->coursePart->shapeNumbers[work->piece] * 884);
    wayAngle = PsxArcTan((int)snowboard->velocityX, (int)snowboard->velocityZ) & 0xfff;
    switch (work->edgeKind) {
    case 1:
        thisEdgeAngle = ((CoursePiece *)work->shape)->corner[snowboard->faceNumber / 6 + 8].w + work->coursePart->pieceAngles[work->piece] + 0x800;
        break;
    case 2:
    case 3:
    case 4:
        thisEdgeAngle = snowboard->pathAngle + 0x400;
    }
    thisEdgeAngle = (0x800 - (wayAngle - (thisEdgeAngle & 0x7ff))) * 2 & 0xfff;
    radians = (float)thisEdgeAngle * 0.0015339808f;
    turnMatrix = (Matrix4 *)matrixRoom;
    theSine = sinf(radians);
    cosine = cosf(radians);
    *(int *)&turnMatrix->m00 = *(int *)&cosine;
    *(int *)&turnMatrix->m01 = 0;
    *(int *)&turnMatrix->m02 = *(int *)&theSine;
    turnMatrix->m03 = 0;
    *(int *)&turnMatrix->m10 = 0;
    *(int *)&turnMatrix->m11 = 0x3f800000;
    *(int *)&turnMatrix->m12 = 0;
    turnMatrix->m13 = 0;
    turnMatrix->m20 = -theSine;
    *(int *)&turnMatrix->m21 = 0;
    *(int *)&turnMatrix->m22 = *(int *)&cosine;
    turnMatrix->m23 = 0;
    *(int *)&turnMatrix->m30 = 0;
    *(int *)&turnMatrix->m31 = 0;
    *(int *)&turnMatrix->m32 = 0;
    turnMatrix->m33 = 0x3f800000;
    RotateVectorBack((int)matrixRoom, (int)snowboard + 376, (int)&myTurnedX);
    *(Block12 *)((char *)snowboard + 376) = *(Block12 *)&myTurnedX;
    return thisEdgeAngle;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Works out the height of the ground under a point of a face.
 * HOW: Solves the plane through the three corners for y. A face that stands upright would
 *      divide by 0; then only the height of the first corner is given.
 * Entry: the point and the three corners.
 * Exit: returns the height. */
/* @implements 0x0071E78E ff7 HeightOnFace */
int HeightOnFace(FacePoint *point, PsxShortVector *cornerA, PsxShortVector *cornerB, PsxShortVector *cornerC)
{
    int sumZ;
    int normalY;
    int partX;

    partX = ((cornerA->y - cornerB->y) * (cornerA->z - cornerC->z) - (cornerA->y - cornerC->y) * (cornerA->z - cornerB->z)) * (cornerA->x - point->x);
    normalY = (cornerA->z - cornerB->z) * (cornerA->x - cornerC->x) - (cornerA->z - cornerC->z) * (cornerA->x - cornerB->x);
    sumZ = ((cornerA->x - cornerB->x) * (cornerA->y - cornerC->y) - (cornerA->x - cornerC->x) * (cornerA->y - cornerB->y)) * (cornerA->z - point->z);
    if (normalY) {
        normalY = (partX + sumZ) / normalY;
    }
    return normalY + cornerA->y;
}

/* WHAT IT DOES: Works out the two angles of a slope.
 * HOW: The arc tangent of z over y and of x over y. Both arguments are three floats, not the
 *      state of the game whose name they carry.
 * Entry: upright = the upright of the face; angles = where the angles go
 * Exit: angles holds the angle about x, 0, and the angle about z */
/* @implements 0x0071E8B6 ff7 GetSlopeAngles */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void GetSlopeAngles(SnowboardState *upright, SnowboardState *angles)
{
    *(float *)&angles->models = atan2f(-*(float *)&upright->riderKind, *(float *)&upright->riderModel);
    angles->riderModel = 0;
    *(float *)&angles->riderKind = atan2f(*(float *)&upright->models, *(float *)&upright->riderModel);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Works out the upright of the face the rider is on.
 * HOW: Takes the product of two edges, makes it eight times smaller so that it fits into short
 *      words, and turns it by the angle of the piece. A face number below 0 is left out.
 * Entry: the piece in its part, the face, where the upright goes, and the work area.
 * Exit: the upright is set; its length is not 1. */
/* @implements 0x0071E913 ff7 GetFaceUpright */
void GetFaceUpright(int piece, int faceNo, FloatVector *upright, ScratchCorners *work)
{
    int edgeBZ;
    int edgeAZ;
    int edgeBYUsed;
    int edgeAY;
    int edgeBXNow;
    int theEdgeAX;
    int thisCorners;
    FaceCornerNumbers *face;
    PsxShortVector *thisCornerC;
    PsxShortVector *cornerB;
    PsxShortVector *theCornerA;
    s16 turnedHeld[2];
    s16 oneTurnedZ;

    if (faceNo < 0) {
    } else {
        face = (FaceCornerNumbers *)((int)snowboard->shapes + snowboard->coursePart->shapeNumbers[piece] * 884 + faceNo * 4 + 596);
        thisCorners = (int)snowboard->shapes + snowboard->coursePart->shapeNumbers[piece] * 884 + 8;
        theCornerA = (PsxShortVector *)(thisCorners + face->cornerA * 8);
        cornerB = (PsxShortVector *)(thisCorners + face->cornerB * 8);
        thisCornerC = (PsxShortVector *)(thisCorners + face->cornerC * 8);
        theEdgeAX = cornerB->x - theCornerA->x;
        edgeAY = cornerB->y - theCornerA->y;
        edgeAZ = cornerB->z - theCornerA->z;
        edgeBXNow = thisCornerC->x - cornerB->x;
        edgeBYUsed = thisCornerC->y - cornerB->y;
        edgeBZ = thisCornerC->z - cornerB->z;
        work->corner2X = -(edgeAY * edgeBZ - edgeAZ * edgeBYUsed) >> 3;
        work->corner2Y = edgeAZ * edgeBXNow - theEdgeAX * edgeBZ >> 3;
        work->corner2Z = -(theEdgeAX * edgeBYUsed - edgeAY * edgeBXNow) >> 3;
        PsxTurnShortToShort((PsxTurnMatrix *)((int)snowboard + 284), (PsxShortVector *)((int)work + 16), (int)turnedHeld);
        upright->x = (float)turnedHeld[0];
        upright->y = (float)turnedHeld[1];
        upright->z = (float)oneTurnedZ;
    }
}

/* WHAT IT DOES: Aims the camera at the rider from the angles and the distance that are set.
 * HOW: Works out the rider's place in his piece, turns the set angles into radians, taking the
 *      angle of the piece into account, and makes the camera matrix.
 * Entry: the work area, which is not used.
 * Exit: nothing. */
/* @implements 0x0071EACF ff7 AimSlopeCamera */
void AimSlopeCamera(int work)
{
    int offset[3];

    slopeCameraTarget = snowboard->riderX * 0.00024414062f - (float)snowboard->pieceX;
    slopeCameraTargetY = snowboard->riderY * 0.00024414062f - (float)snowboard->pieceY;
    slopeCameraTargetZ = snowboard->riderZ * 0.00024414062f - (float)snowboard->pieceZ;
    slopeCameraAngles = (float)*(s16 *)&slopeCameraTilt * 0.0015339808f;
    slopeCameraAngleTurn = WrapSlopeAngle((float)(-snowboard->pieceAngle + slopeCameraTurn) * 0.0015339808f);
    slopeCameraAngleRoll = (float)*(s16 *)&slopeCameraRoll * 0.0015339808f;
    ShortVectorToFloat((EffectScratchVector *)&slopeCameraDistanceX, (FloatVector *)offset);
    SetSlopeCamera((CameraAngles *)&slopeCameraAngles, (int)&slopeCameraTarget, (FloatVector *)offset);
}

/* WHAT IT DOES: Brings an angle into the range from 0 to a full turn.
 * HOW: Adds or takes off a full turn until it fits.
 * Entry: the angle in radians.
 * Exit: returns the angle. */
/* @implements 0x0071EBD2 ff7 WrapSlopeAngle */
float WrapSlopeAngle(float angle)
{
    while (angle > 6.2831855f) {
        angle -= 6.2831855f;
    }
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* WHAT IT DOES: Makes the camera matrix from three angles, the point it looks at and its
 *      distance.
 * HOW: The matrix is turned the other way round, for it takes the world to the camera. The
 *      place is the distance less the turned point.
 * Entry: the angles, the point the camera looks at, and the distance.
 * Exit: the camera matrix of the graphics is set. */
/* @implements 0x0071EC16 ff7 SetSlopeCamera */
void SetSlopeCamera(CameraAngles *angles, int target, FloatVector *distance)
{
    Matrix4 *camera;
    float vectorX;
    float vectorYValue;
    float vectorZ;
    int theMatrix[16];

    camera = GetGraphicsState()->cameraMatrix;
    *(int *)&vectorX = *(int *)&angles->tilt;
    *(int *)&vectorYValue = *(int *)&angles->turn;
    *(int *)&vectorZ = angles->roll;
    MakeTurnXYZ((FloatVector *)&vectorX, (Matrix4 *)theMatrix);
    TransposeRotation((Matrix4 *)theMatrix, camera);
    RotateVector((int)camera, target, (int)&vectorX);
    camera->m30 = distance->x - vectorX;
    camera->m31 = distance->y - vectorYValue;
    camera->m32 = distance->z - vectorZ;
}

/* WHAT IT DOES: Lets a camera that stands at the end of the story's slope look at the rider.
 * HOW: Turns the vector that GetRiderPlace gives into two angles and makes a matrix of them.
 * Entry: work = not used
 * Exit: the camera matrix of the graphics is set, with the place 0, 96, 0 */
/* @implements 0x0071ECA8 ff7 AimCameraFromEnd */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void AimCameraFromEnd(int work)
{
    int matrix[16];
    Matrix4 *camera;
    Vec3 theAngles;
    float distance;
    Vec3 theRiderPlace;

    camera = GetGraphicsState()->cameraMatrix;
    GetRiderPlace((FloatVector *)&theRiderPlace);
    distance = sqrtf(theRiderPlace.x * theRiderPlace.x + theRiderPlace.z * theRiderPlace.z);
    theAngles.x = atan2f(theRiderPlace.y, distance);
    theAngles.y = -atan2f(theRiderPlace.x, theRiderPlace.z);
    theAngles.z = 0.0f;
    MakeTurnXYZ((FloatVector *)&theAngles, (Matrix4 *)matrix);
    TransposeRotation((Matrix4 *)matrix, camera);
    camera->m30 = 0.0f;
    camera->m31 = 96.0f;
    camera->m32 = 0.0f;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Moves and draws the ride while the screen fades or the rider comes to a stand.
 * HOW: As in the race: keeps the old place, moves him if he may move, draws the slope and the
 *      rider. A ride against the clock is still recorded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071ED63 ff7 RideOnStep */
void RideOnStep(void)
{
    KeepRiderPlace();
    if (snowboard->isMoving) {
        MoveRiderOnSlope();
    }
    GetRiderPlace((FloatVector *)rollingRiderPlace);
    DrawSlope(1, snowboard->coursePart->viewCounts[snowboard->pieceInPart] + 1);
    if (snowboard->isMoving) {
        EaseRiderTilt();
    }
    UpdateRider((FloatVector *)rollingRiderPlace, (EffectScratchWork *)GetScratchpad(0), snowboard->isMoving, 1);
    if (!snowboardInStory && snowboard->isTimeAttack) {
        RecordRide();
        DrawGhost();
    }
}

/* WHAT IT DOES: Moves and draws the ride while the camera circles round the rider after the
 *      race.
 * HOW: Like RideOnStep, but the camera circles, the old place is not kept and nothing is
 *      recorded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071EE16 ff7 CircleOnStep */
void CircleOnStep(void)
{
    if (snowboard->isMoving) {
        MoveRiderOnSlope();
    }
    GetRiderPlace((FloatVector *)circledRiderPlace);
    CircleSlopeCamera((EffectScratchWork *)GetScratchpad(0));
    DrawSlope(1, snowboard->coursePart->viewCounts[snowboard->pieceInPart] + 1);
    if (snowboard->isMoving) {
        EaseRiderTilt();
    }
    UpdateRider((FloatVector *)circledRiderPlace, (EffectScratchWork *)GetScratchpad(0), snowboard->isMoving, 1);
    if (!snowboardInStory && snowboard->isTimeAttack) {
        DrawGhost();
    }
}

/* WHAT IT DOES: Lets the camera circle round the rider and come nearer.
 * HOW: The circling starts slowly: a counter runs up to 64 and a sixteenth of it is the turn
 *      for each step. Meanwhile the camera sinks from 128 to 48 and comes from 320 to 256.
 * Entry: the work area, which is handed on.
 * Exit: nothing. */
/* @implements 0x0071EED2 ff7 CircleSlopeCamera */
void CircleSlopeCamera(EffectScratchWork *work)
{
    s16 speed;

    speed = circleSpeed;
    if (speed < 64) {
        speed++;
        circleSpeed = speed;
    }
    slopeCameraTurn -= speed >> 4;
    if (slopeCameraDistanceY > 48) {
        slopeCameraDistanceY--;
    }
    if (slopeCameraDistanceZ > 256) {
        slopeCameraDistanceZ--;
    }
    AimSlopeCamera((int)work);
}

/* WHAT IT DOES: Moves the rider without drawing the slope.
 * HOW: Moves him, finds the piece and the face he is on, lets the camera follow, and works out
 *      the height of the ground and its angles. The first row of corners of a piece takes its
 *      heights from the last row of the piece before. After more than 8 frames in the air the
 *      tilt goes back to level.
 * Entry: nothing.
 * Exit: the places and angles of the rider are set */
/* @implements 0x0071EF63 ff7 MoveRiderOnSlope */
void MoveRiderOnSlope(void)
{
    int cornerNumber;
    int theIndex;
    void *theShape;

    GetFaceUpright(snowboard->pieceInPart, snowboard->faceNumber, (FloatVector *)((int)snowboard + 444), GetScratchpad(0));
    AccelerateRider((RiderMotion *)((int)snowboard + 328), (int)GetScratchpad(0));
    MoveRiderPlace((FloatVector *)((int)snowboard + 364), (FloatVector *)((int)snowboard + 148));
    snowboard->pieceInCourse = snowboard->pieceInPart + snowboard->firstPieces[snowboard->partNumber];
    theShape = (void *)((int)snowboard->shapes + snowboard->coursePart->shapeNumbers[snowboard->pieceInPart] * 884);
    TakePiecePlace();
    FollowSlopePath(0);
    rowBefore = snowboard->pieceInPart > 0 ? (RowBeforeCorner *)((int)snowboard->shapes + snowboard->coursePart->shapeNumbers[snowboard->pieceInPart - 1] * 884 + 344) : (RowBeforeCorner *)((int)theShape + 8);
    for (theIndex = 0; theIndex < 3; theIndex++) {
        cornerNumber = ((CoursePiece *)theShape)->face[snowboard->faceNumber][theIndex];
        *(Block8 *)((char *)groundCorners + theIndex * 8) = ((Block8 *)theShape)[cornerNumber + 1];
        if (cornerNumber < 7) {
            groundCornerHeights[theIndex].y = rowBefore[cornerNumber].y - rowBefore->y;
        }
    }
    snowboard->groundHeight = (float)(HeightOnFace((FacePoint *)((int)snowboard + 246), (PsxShortVector *)groundCorners, (PsxShortVector *)groundSecondCorner, (PsxShortVector *)groundThirdCorner) + ((PiecePlace *)snowboard->coursePart->piecePlaces)[snowboard->pieceInPart].y << 12);
    LandRider((RiderFall *)((int)snowboard + 328));
    if (snowboard->airFrames > 8) {
        snowboard->groundTiltZ = 0.0f;
        snowboard->groundTiltX = 0.0f;
    } else {
        GetSlopeAngles((SnowboardState *)((int)snowboard + 444), (SnowboardState *)((int)snowboard + 420));
    }
}

/* WHAT IT DOES: Works out the direction of the path at the rider and lets the camera follow
 *      him.
 * HOW: Keeps the angle of the path and that of the piece, each with its matrix. With an
 *      argument that is not 0 the routine called instead of the camera does nothing; the one
 *      caller passes 0.
 * Entry: 0 to let the camera follow.
 * Exit: nothing. */
/* @implements 0x0071F20D ff7 FollowSlopePath */
void FollowSlopePath(int otherCamera)
{
    PathShape *shape;

    shape = (PathShape *)((int)snowboard->shapes + snowboard->coursePart->shapeNumbers[snowboard->pieceInPart] * 884);
    snowboard->pathAngle = GetPathAngle((BendPoint *)((int)snowboard + 246), shape) & 0xfff;
    PsxMakeTurnY(snowboard->pathAngle, (PsxTurnMatrix *)((int)snowboard + 254));
    snowboard->pieceAngle = snowboard->coursePart->pieceAngles[snowboard->pieceInPart];
    PsxMakeTurnY(snowboard->pieceAngle, (PsxTurnMatrix *)((int)snowboard + 284));
    FindCameraTarget((PathPoint *)((int)snowboard + 246), shape, GetScratchpad(0));
    if (otherCamera) {
        FollowOtherCamera((int)GetScratchpad(0), otherCamera);
    } else {
        FollowRiderCamera((int)GetScratchpad(0));
    }
}

/* WHAT IT DOES: Gives the angle of the course at the place of the rider.
 * HOW: On a bend it adds the angle he has gone round the middle of the bend. The sign of the
 *      radius says to which side the bend goes. On a straight piece it is the angle of the
 *      piece.
 * Entry: the place of the rider inside the piece, and the shape of the piece.
 * Exit: returns the angle; the angle gone round the bend is kept. */
/* @implements 0x0071F33E ff7 GetPathAngle */
s16 GetPathAngle(BendPoint *point, PathShape *shape)
{
    s16 pieceTurn;

    pieceTurn = snowboard->coursePart->pieceAngles[snowboard->pieceInPart];
    if (shape->bendRadius > 0) {
        snowboard->bendAngle = -(s16)PsxArcTan(point->z, shape->bendRadius + point->x);
    } else if (shape->bendRadius < 0) {
        snowboard->bendAngle = PsxArcTan(point->z, -shape->bendRadius + (shape->rightX - point->x));
    } else {
        snowboard->bendAngle = 0;
    }
    return snowboard->coursePart->pieceAngles[snowboard->pieceInPart] + snowboard->bendAngle;
}

/* WHAT IT DOES: Finds the point the camera looks at during the race.
 * HOW: The height is that of the middle of the slope beside the rider, taken between the first
 *      and the last row of the piece. It is the higher one of that and a point 64 below the
 *      rider, y growing downwards. The other two coordinates are the rider's own. The point on
 *      the middle line is worked out too, but only into the work area, where nothing uses it.
 * Entry: the place of the rider inside the piece, the shape of the piece and the work area.
 * Exit: the point the camera looks at is set. */
/* @implements 0x0071F428 ff7 FindCameraTarget */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void FindCameraTarget(PathPoint *point, PathShape *shape, ScratchCorners *work)
{
    PathCorners *theCorners;
    int rightHeight;
    int pieceHeight;
    int leftHeight;
    int endHeightUsed;
    int ownRadius;
    int curHeight;

    pieceHeight = ((PiecePlace *)snowboard->coursePart->piecePlaces)[snowboard->pieceInPart].y;
    theCorners = (PathCorners *)((int)snowboard->shapes + snowboard->coursePart->shapeNumbers[snowboard->pieceInPart] * 884 + 8);
    leftHeight = pieceHeight;
    rightHeight = pieceHeight + theCorners->startRightY;
    curHeight = (leftHeight + rightHeight >> 1) - snowboard->pieceY;
    leftHeight = pieceHeight + theCorners->endLeftY;
    rightHeight = pieceHeight + theCorners->endRightY;
    endHeightUsed = (leftHeight + rightHeight >> 1) - snowboard->pieceY;
    ownRadius = shape->bendRadius;
    if (ownRadius) {
        work->corner2Y = 0;
        work->corner2Z = 0;
        PsxMakeTurnY(snowboard->bendAngle, (PsxTurnMatrix *)((int)work + 64));
        if (ownRadius > 0) {
            work->corner2X = ownRadius + shape->middleX;
            PsxTurnShortToShort((PsxTurnMatrix *)((int)work + 64), (PsxShortVector *)((int)work + 16), (int)work + 16);
            work->corner2X -= ownRadius;
        } else {
            ownRadius = -ownRadius + shape->middleX;
            work->corner2X = -*(s16 *)&ownRadius;
            PsxTurnShortToShort((PsxTurnMatrix *)((int)work + 64), (PsxShortVector *)((int)work + 16), (int)work + 16);
            work->corner2X += ownRadius + shape->middleX;
        }
        curHeight = (endHeightUsed - curHeight) * abs(snowboard->bendAngle) / shape->bendAngle + curHeight;
    } else {
        work->corner2X = shape->middleX;
        work->corner2Z = point->z;
        curHeight = (endHeightUsed - curHeight) * point->z / shape->endLimit + curHeight;
    }
    endHeightUsed = (int)(snowboard->riderY * 0.00024414062f) - snowboard->pieceY + 64;
    slopeCameraTargetY = (float)(curHeight < endHeightUsed ? curHeight : endHeightUsed);
    slopeCameraTarget = snowboard->riderX * 0.00024414062f - (float)snowboard->pieceX;
    slopeCameraTargetZ = snowboard->riderZ * 0.00024414062f - (float)snowboard->pieceZ;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lets the camera follow the rider during the race.
 * HOW: What the rider is doing decides whether the camera turns with his movement, with the
 *      path, or not at all. It never looks more than an eighth of a turn away from the path and
 *      turns faster the faster he goes. Its tilt follows the steepness of the piece by at most
 *      four units a step; pieces marked with 8 and long flights have fixed tilts. At last the
 *      rider is projected, and when he would leave the upper 85 parts in a hundred of the
 *      picture the camera is moved up or down.
 * Entry: the work area, which is not used.
 * Exit: nothing. */
/* @implements 0x0071F6D7 ff7 FollowRiderCamera */
void FollowRiderCamera(int work)
{
    int thePlace[3];
    float step;
    float thisPathRadians;
    CameraAngles *cameraNow;
    int theDistanceX;
    int distanceY;
    int myDistanceZ;
    int matrix[16];
    int theAngle;
    GraphicsState *graphics;
    float shift;
    int screen_x_cur;
    float screenYNow;
    int unused[2];
    int difference;

    thisPathRadians = (float)snowboard->pathAngle * 0.0015339808f;
    if (snowboard->pieceInPart < 0) {
        return;
    }
    cameraNow = (CameraAngles *)&slopeCameraAngles;
    switch (cameraWayOfStep[snowboard->riderStep & 0xff]) {
    case 1:
        theAngle = snowboard->speed > 128 ? (theAngle = PsxArcTan(-(int)snowboard->velocityX, -(int)snowboard->velocityZ) & 0xfff, theAngle) : snowboard->pathAngle;
        break;
    case 2:
        theAngle = snowboard->pathAngle;
        break;
    default:
        goto turnBoard;
    }
    difference = theAngle - snowboard->pathAngle & 0xfff;
    if (difference > 0x400 && difference < 0xc00) {
        theAngle = theAngle + 0x800 & 0xfff;
    }
    difference = theAngle - snowboard->pathAngle & 0xfff;
    if (difference > 512 && difference < 0x800) {
        theAngle = snowboard->pathAngle + 512;
    } else if (difference > 0x800 && difference < 0xe00) {
        theAngle = snowboard->pathAngle - 512;
    }
    difference = snowboard->speed >> 4;
    if (difference < 4) {
        difference = 4;
    }
    theAngle = 0x800 - theAngle & 0xfff;
    shift = (float)theAngle * 0.0015339808f;
    step = (float)difference * 0.0015339808f;
    cameraNow->turn = ((float (*)(int, int, int))TurnTowardAngle)(*(int *)&shift, *(int *)((char *)cameraNow + 4), *(int *)&step);
turnBoard:
    if (snowboard->coursePart->pieceFlags[snowboard->pieceInPart] & 8) {
        theAngle = 32;
    } else if (snowboard->airFrames > 8) {
        theAngle = 128;
    } else {
        theAngle = snowboard->shapes[snowboard->coursePart->shapeNumbers[snowboard->pieceInPart]].steepness * 3;
    }
    theAngle += 64;
    theAngle -= (int)(cameraNow->tilt * 651.8986f);
    if (theAngle > 4) {
        theAngle = 4;
    }
    if (theAngle < -4) {
        theAngle = -4;
    }
    cameraNow->tilt = (float)theAngle * 0.0015339808f + cameraNow->tilt;
    cameraNow->roll = 0;
    theDistanceX = 0;
    distanceY = 0x43000000;
    myDistanceZ = 0x43a00000;
    SetSlopeCamera((CameraAngles *)&slopeCameraAngles, (int)&slopeCameraTarget, (FloatVector *)&theDistanceX);
    MakeIdentityMatrix((Matrix4 *)matrix);
    GetRiderPlace((FloatVector *)thePlace);
    ((Object *)snowboard->slopeDrawer)->SetSlopeMatrix((int)matrix);
    ((Object *)snowboard->slopeDrawer)->ProjectSlopePointToScreen((int)thePlace, (int)&screen_x_cur);
    graphics = GetGraphicsState();
    step = (float)graphics->viewportHeight * 0.85f;
    shift = screenYNow - (float)graphics->viewportY;
    if (shift < 0.0f) {
        shift = -shift;
    } else if (shift > step) {
        shift = -(shift - step);
    } else {
        shift = 0.0f;
    }
    graphics->cameraMatrix->m31 += shift;
}

/* WHAT IT DOES: Would let the camera follow in another way; it is empty.
 * HOW: Does nothing.
 * Entry: work, choice.
 * Exit: nothing. */
/* @implements 0x0071FACD ff7 FollowOtherCamera */
void FollowOtherCamera(int work, int choice)
{
}

/* WHAT IT DOES: Lays white over the whole screen.
 * HOW: Hands the strength to the panel.
 * Entry: the strength, 0 to 255.
 * Exit: nothing. */
/* @implements 0x0071FAD2 ff7 DrawWhiteVeil */
void DrawWhiteVeil(int strength)
{
    ((Object *)snowboardPanel)->DrawPanelWhiteVeil(strength);
}

/* WHAT IT DOES: Lays black over the whole screen.
 * HOW: Hands the strength to the panel.
 * Entry: the strength, 0 to 255.
 * Exit: nothing. */
/* @implements 0x0071FAE6 ff7 DrawBlackVeil */
void DrawBlackVeil(int strength)
{
    ((Object *)snowboardPanel)->DrawPanelBlackVeil(strength);
}

/* WHAT IT DOES: Fills the whole screen with one colour.
 * HOW: Hands the colour to the panel.
 * Entry: the colour.
 * Exit: nothing. */
/* @implements 0x0071FAFA ff7 FillSnowboardScreen */
void FillSnowboardScreen(int colour)
{
    ((Object *)snowboardPanel)->FillPanelScreen(colour);
}

/* WHAT IT DOES: Works out the points of a ride: for its technique, its time and its balloons.
 * HOW: The technique gives 30 less a third of the mistakes. The time gives 30 less half a point
 *      for each second over the time set for the course. The balloons give at most 40.
 * Entry: nothing.
 * Exit: the three kinds of points and their sum are set. */
/* @implements 0x0071FB0E ff7 CountRidePoints */
void CountRidePoints(void)
{
    int points;
    int tenMinutesNow;
    int minutesUsed;
    int tenSeconds;
    int seconds;
    int thisFractions[3];

    points = 30 - snowboard->mistakeCount / 3;
    if (points < 0) {
        points = 0;
    }
    snowboard->techniquePoints = points;
    ((Object *)snowboardPanel)->SplitRaceTime((u32 *)((int)snowboard + 16), (RaceTimeDigits *)&tenMinutesNow);
    points = (seconds + tenSeconds * 10 + minutesUsed * 60 + tenMinutesNow * 600 - courseTargetSeconds[snowboard->courseNumber]) / 2;
    points = 30 - points;
    if (points > 30) {
        points = 30;
    } else if (points < 0) {
        points = 0;
    }
    snowboard->timePoints = points;
    snowboard->countedBalloonPoints = snowboard->balloonPoints > 40 ? 40 : snowboard->balloonPoints;
    snowboard->totalScore = snowboard->techniquePoints + snowboard->timePoints + snowboard->countedBalloonPoints;
}

/* WHAT IT DOES: Measures how far the rider went inside the last piece in his last step.
 * HOW: Works out the old and the new place inside the piece and takes the difference. Nothing
 *      reads the result.
 * Entry: nothing.
 * Exit: the work area holds both places and the difference. */
/* @implements 0x0071FC31 ff7 MeasureFinishStride */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MeasureFinishStride(void)
{
    SlopeSearch *work;

    work = (SlopeSearch *)GetScratchpad(0);
    work->part = snowboard->partNumber;
    work->piece = snowboard->pieceInPart;
    work->coursePart = snowboard->coursePart;
    work->placeX = (int)snowboard->riderXBefore >> 12;
    work->placeZ = (int)snowboard->riderZBefore >> 12;
    TurnPlaceIntoPiece(work, work->piece);
    work->finishBefore = work->insideZ;
    work->placeX = (int)snowboard->riderX >> 12;
    work->placeZ = (int)snowboard->riderZ >> 12;
    TurnPlaceIntoPiece(work, work->piece);
    work->finishAfter = work->insideZ;
    work->finishStride = abs(work->finishBefore - work->finishAfter);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Plays a sound effect on one of four channels and sets the volume of that
 *      channel.
 * HOW: The commands are 40 to 43 for the sound and 160 to 163 for the volume. The sound is
 *      placed in the middle. A volume of 0 stands for the loudest, 127.
 * Entry: the channel from 1 to 4, the sound and the volume.
 * Exit: nothing. */
/* @implements 0x0071FD41 ff7 PlaySnowboardSound */
void PlaySnowboardSound(int channel, int sound, int volume)
{
    switch (channel) {
    case 1:
        snowboard->soundCommand->command = 40;
        break;
    case 2:
        snowboard->soundCommand->command = 41;
        break;
    case 3:
        snowboard->soundCommand->command = 42;
        break;
    case 4:
        snowboard->soundCommand->command = 43;
    }
    snowboard->soundCommand->firstValue = 64;
    snowboard->soundCommand->secondValue = sound;
    RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, snowboard->soundCommand->secondValue, 0, 0, 0, 0, 0, 0);
    switch (channel) {
    case 1:
        snowboard->soundCommand->command = 160;
        break;
    case 2:
        snowboard->soundCommand->command = 161;
        break;
    case 3:
        snowboard->soundCommand->command = 162;
        break;
    case 4:
        snowboard->soundCommand->command = 163;
    }
    if (volume) {
        snowboard->soundCommand->firstValue = volume;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
    } else {
        snowboard->soundCommand->firstValue = 127;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* WHAT IT DOES: Sets the music and all sound channels of the snowboard game to their beginning.
 * HOW: Turns the music to its full volume, plays sound 0 on the channels, sets their volumes to
 *      127 and their pitches to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071FF38 ff7 ResetSnowboardSound */
void ResetSnowboardSound(void)
{
    SetMidiVolume(127);
    snowboard->soundCommand->command = 35;
    snowboard->soundCommand->firstValue = 64;
    snowboard->soundCommand->secondValue = 0;
    snowboard->soundCommand->thirdValue = 0;
    snowboard->soundCommand->fourthValue = 0;
    snowboard->soundCommand->fifthValue = 0;
    RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, snowboard->soundCommand->secondValue, snowboard->soundCommand->thirdValue, snowboard->soundCommand->fourthValue, snowboard->soundCommand->fifthValue, 0, 0, 0);
    snowboard->soundCommand->command = 184;
    snowboard->soundCommand->firstValue = 127;
    RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
    snowboard->soundCommand->command = 188;
    snowboard->soundCommand->firstValue = 0;
    RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Lets all sound effects fade away.
 * HOW: Gives command 185 a volume of 0 and 30 frames for it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007200CF ff7 FadeSnowboardSounds */
void FadeSnowboardSounds(void)
{
    snowboard->soundCommand->command = 185;
    snowboard->soundCommand->firstValue = 30;
    snowboard->soundCommand->secondValue = 0;
    RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, snowboard->soundCommand->secondValue, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Starts the music of the race at the Gold Saucer.
 * HOW: Plays song 44; in the story the music was started before.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0072014B ff7 PlaySnowboardSong */
void PlaySnowboardSong(void)
{
    if (!snowboardInStory) {
        PlayMidiSong(44, 0, 127);
    }
}

/* WHAT IT DOES: Turns the music nearly off on marked pieces of the story's slope and back on
 *      after them.
 * HOW: Looks at bit 4 of the piece and acts only when it changes: down to volume 1 over 30
 *      frames, up to 127 over 8 frames.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00720167 ff7 MuffleSlopeMusic */
void MuffleSlopeMusic(void)
{
    u8 mark;

    mark = snowboard->coursePart->pieceFlags[snowboard->pieceInPart] & 4;
    if (mark != slopeMusicMuffled) {
        slopeMusicMuffled = mark;
        if (slopeMusicMuffled) {
            snowboard->soundCommand->firstValue = 30;
            snowboard->soundCommand->secondValue = 1;
        } else {
            snowboard->soundCommand->firstValue = 8;
            snowboard->soundCommand->secondValue = 127;
        }
        snowboard->soundCommand->command = 193;
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, snowboard->soundCommand->secondValue, 0, 0, 0, 0, 0, 0);
    }
}

/* WHAT IT DOES: Lets the music play faster the faster the rider goes, in a ride against the
 *      clock.
 * HOW: Sets the tempo once in 16 frames from the speed divided by 32, of which it keeps six
 *      bits.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00720260 ff7 MatchTempoToSpeed */
void MatchTempoToSpeed(void)
{
    if (!(snowboard->frameNumber & 0xf)) {
        SetMidiTempo(snowboard->speed >> 5 & 0x3f);
    }
}

/* WHAT IT DOES: Chooses the picture that goes with the result of a ride.
 * HOW: Without the clock the points give 11 for 100, 10 from 70, 9 from 30 and 8 below. Against
 *      the clock it is the number of the first of eight limits of the course that the time
 *      stays under.
 * Entry: nothing.
 * Exit: returns the number of the picture, 0 to 11. */
/* @implements 0x00720293 ff7 ChooseResultPicture */
int ChooseResultPicture(void)
{
    int index;
    u32 result;

    if (!snowboard->isTimeAttack) {
        result = snowboard->totalScore;
        if (result >= 100) {
            return 11;
        }
        if (result >= 70) {
            return 10;
        }
        if (result >= 30) {
            return 9;
        }
        return 8;
    }
    result = snowboard->raceTime;
    for (index = 0; result >= *(int *)((char *)timeRankLimits + (snowboard->courseNumber - 1) * 32 + index * 4); index++) {
    }
    return index;
}

/* WHAT IT DOES: Frees the memory of a new in StartSnowboard when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB500 ff7 by StartSnowboard */

/* WHAT IT DOES: Frees the memory of a new in StartSnowboard when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB50B ff7 by StartSnowboard */

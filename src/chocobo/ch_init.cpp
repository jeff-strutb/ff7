#include "game.h"

#pragma pack(push, 1)
/* a colour, copied as one */
typedef struct RaceColour {
    u8 part[4];
} RaceColour;
#pragma pack(pop)

/* WHAT IT DOES: Keeps the folder the files of the chocobo race are read from.
 * HOW: Copies the text.
 * Entry: the folder.
 * Exit: nothing. */
/* @implements 0x00761A00 ff7 SetChocoboPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetChocoboPath(void *folder)
{
    strcpy(raceFilePath, (const char *)folder);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Takes over what the field script wants of the race and clears the state of the
 *      race.
 * HOW: Reads from the saved variables whether the player rides, whether the betting is left out
 *      (then the player always rides), the course and the class. The prizes of late in the
 *      story are offered once the story mark has reached 1000. A held combination on a second
 *      pad could choose Cid or Tifa as rider, but the buttons never have bits up there. All
 *      counters and marks are cleared.
 * Entry: nothing.
 * Exit: nothing; the settings of the race are set. */
/* @implements 0x00761A2E ff7 ReadRaceSettings */
void ReadRaceSettings(void)
{
    int secondPad;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (raceSkipsBetting) {
        racePlayerRides = 255;
    }
    if (racePlayerRides) {
        playerInRace = -1;
    } else {
        playerInRace = 0;
    }
    raceShowsPlayer = playerInRace;
    if (raceShortCourse) {
        raceOnShortCourse = 1;
    } else {
        raceOnShortCourse = 0;
    }
    raceClassLoaded = raceClassChosen;
    raceStage = 0;
    raceClass = raceClassChosen;
    if (!raceOnShortCourse) {
        courseSegmentCount = 0x49d;
    } else {
        courseSegmentCount = 945;
    }
    raceDecided = 0;
    raceFadeLevel = 255;
    raceFadeStep = -16;
    raceLatePrizes = savedVars[0] + savedVarsHigh[0] * 256 >= 1000 ? -1 : 0;
    raceCameraJumps = 1;
    ReadRaceButtons();
    JoinRaceButtons();
    secondPad = raceButtons >> 16;
    if ((secondPad & 0xf0) == 240) {
        if (secondPad & 8) {
            raceRider = 1;
        }
        if (secondPad & 2) {
            raceRider = 2;
        }
    }
    racerStepDivisor = raceClass * 2 + 6;
    raceFrameCount = 0;
    raceClearedValue = 0;
    watchedRacer = 0;
    raceClearedMark = -1;
    scriptedRacer = -1;
    raceRunFrames = 0;
    raceStillCount = 0;
    raceStarted = 0;
    raceCameraDistance = 1;
    cameraRacerSource = -1;
    raceSpurtBegun = 0;
    raceWinner = -1;
    chocoboRacers[0].bumpWait = 30;
    watchedRacer = 0;
}

/* WHAT IT DOES: Sends sound command 35 before the race and before the result.
 * HOW: The first value is 64, the middle between left and right, the others are 0, so no sound
 *      is named; it most likely silences the effects.
 * Entry: nothing.
 * Exit: nothing; the sound command is sent. */
/* @implements 0x00761C16 ff7 StopRaceSounds */
void StopRaceSounds(void)
{
    raceSound->command = 35;
    raceSound->value1 = 64;
    raceSound->value5 = 0;
    raceSound->value4 = 0;
    raceSound->value3 = 0;
    raceSound->value2 = 0;
    RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, raceSound->value3, raceSound->value4, raceSound->value5, 0, 0, 0);
}

/* WHAT IT DOES: Loads everything for a race and sets up the pictures that stand over it.
 * HOW: Loads the pictures of the class, the models, the lists of shapes, the scenery, the
 *      course and its sound effects. Sets the middle of the view to 160, 120 and its distance
 *      to 270. The first camera setting of the course is copied but its kind is set to 255, so
 *      that the camera follows the racers. Then come the marks on the course map, the
 *      background, the course map, and the stamina bar with its frame.
 * Entry: the graphics record and options for loading.
 * Exit: nothing. */
/* @implements 0x00761CAD ff7 LoadRace */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadRace(GraphicsState *graphics, GraphicsLoadOptions *options)
{
    int thisRacer;
    int screenLeft;
    int screenTop;
    int screenWidth;
    int viewHeight;

    screenLeft = 0;
    screenTop = 0;
    screenWidth = 320;
    viewHeight = 480;
    LoadRaceSprites(graphics, options, raceShowsPlayer, raceClassLoaded);
    LoadRaceModels(options, graphics, raceOnShortCourse);
    InitLoadOptions(options);
    options->flags |= 0x2000000;
    SetLoadBlendMode(4, options);
    CreateCourseLists(graphics, options);
    LoadScenerySprites(options, graphics, raceOnShortCourse);
    PsxSetGeomOffset(160, 120);
    PsxSetGeomScreen(270);
    raceClearedX = 0;
    raceClearedY = 0;
    raceClearedZ = 0;
    SetUpRaceNothing();
    LoadRaceCourse(raceShortCourse, raceClassChosen);
    LoadCourseEffects();
    memcpy(&raceCameraMode, (const void *)raceCourse->cameraScript, 20);
    if (playerInRace) {
        raceCameraMode = 255;
    }
    courseCameraCount = raceCourse->cameraCount;
    raceCameraMode = 255;
    for (thisRacer = 0; thisRacer < 6; thisRacer++) {
        courseMarks[thisRacer].sprite = 25;
        courseMarks[thisRacer].red = (thisRacer & 2 ? -1 : 0) & 0xff;
        courseMarks[thisRacer].green = (thisRacer & 4 ? -1 : 0) & 0xff;
        courseMarks[thisRacer].blue = (thisRacer & 1 ? -1 : 0) & 0xff;
        courseMarks[thisRacer].sourceY = 0;
        courseMarks[thisRacer].sourceX = 0;
        courseMarks[thisRacer].depth = 0x3e6353f8;
    }
    raceBackgroundY1 = 0;
    raceBackgroundY0 = raceBackgroundY1;
    raceBackgroundX2 = raceBackgroundY0;
    raceBackgroundX0 = raceBackgroundX2;
    raceBackgroundX3 = 320;
    raceBackgroundX1 = raceBackgroundX3;
    raceBackgroundY3 = 232;
    raceBackgroundY2 = raceBackgroundY3;
    raceBackgroundWidth = 320;
    raceBackgroundHeight = 232;
    raceBackgroundDepth = 0x3a83126f;
    raceBackgroundSourceY = 0;
    raceBackgroundSourceX = raceBackgroundSourceY;
    raceBackgroundFlag = 1;
    raceBackgroundPicture = 25;
    courseMapRed = courseMapPresetRed;
    courseMapGreen = courseMapPresetGreen;
    courseMapBlue = courseMapPresetBlue;
    courseMapX0 = courseMapPresetX0;
    courseMapY0 = courseMapPresetY0;
    courseMapX1 = courseMapPresetX1;
    courseMapY1 = courseMapPresetY1;
    courseMapX2 = courseMapPresetX2;
    courseMapY2 = courseMapPresetY2;
    courseMapX3 = courseMapPresetX3;
    courseMapY3 = courseMapPresetY3;
    courseMapSourceX = courseMapPresetSourceX;
    courseMapSourceY = courseMapPresetSourceY;
    courseMapWidth = 64;
    courseMapHeight = 32;
    courseMapSourceWidth = 0x3f7ae148;
    courseMapSourceHeight = 0x3f7851ec;
    courseMapDepth = 0x3ee353f8;
    courseMapPicture = 19;
    courseMapPalette = 0;
    courseMapFlag = 1;
    staminaFrameRed = staminaFramePresetRed;
    staminaFrameGreen = staminaFramePresetGreen;
    staminaFrameBlue = staminaFramePresetBlue;
    staminaFrameX0 = staminaFramePresetX0;
    staminaFrameY0 = staminaFramePresetY0;
    staminaFrameX1 = staminaFramePresetX1;
    staminaFrameY1 = staminaFramePresetY1;
    staminaFrameX2 = staminaFramePresetX2;
    staminaFrameY2 = staminaFramePresetY2;
    staminaFrameX3 = staminaFramePresetX3;
    staminaFrameY3 = staminaFramePresetY3;
    staminaFrameSourceX = 0;
    staminaFrameSourceY = 0;
    staminaFrameSourceU = 0;
    staminaFrameSourceV = 0;
    staminaFrameWidth = 16;
    staminaFrameHeight = 96;
    staminaFramePixelsX = 0x41800000;
    staminaFramePixelsY = 0x42c00000;
    staminaFrameSourceWidth = 0x3f70a3d7;
    staminaFrameSourceHeight = 0x3f400000;
    staminaFramePicture = 22;
    staminaFramePalette = 0;
    staminaFrameFlag = 0;
    staminaBarX2 = 25;
    staminaBarX0 = staminaBarX2;
    staminaBarX3 = 30;
    staminaBarX1 = staminaBarX3;
    staminaBarY3 = 209;
    staminaBarY2 = staminaBarY3;
    staminaBarWidth = 5;
    staminaBarRed = 255;
    staminaBarGreen = 20;
    staminaBarBlue = 20;
    staminaBarPicture = 24;
    ColourRaceModels(raceShortCourse);
    SetUpRacerColours();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sets up the models and the colours of the six racers of a chocobo race.
 * HOW: Gives each racer its number and its colour. The second racer gets a fixed grey when it
 *      is Teioh: 100 of 256 is taken off each part. The player's chocobo gets the colour of its
 *      kind, and all others take theirs from the table of racers. Then the rider of each racer
 *      is chosen: Cloud, Cid or Tifa for the player, a model of its own for the rider of Teioh,
 *      one of the common riders for the rest. All models of the race get their size and angles.
 * Entry: one value that is not used.
 * Exit: nothing; the racers, the colours used and the list of models are filled. */
/* @implements 0x007621CF ff7 ColourRaceModels */
void ColourRaceModels(int shortCourse)
{
    int kind;
    RaceModelColour *raceModelHeld;
    u32 index;
    int firstRider;
    GraphicsState *graphics;
    float addedBlue;
    float addedGreen;
    float addedRed;
    int alpha;

    graphics = GetGraphicsState();
    for (index = 0; index < 6; index++) {
        chocoboRacers[index].chocoboModel = index;
        raceModelHeld = (RaceModelColour *)((int)raceModels + index * 60);
        raceModelHeld->size = 640;
        if (raceAgainstTeioh && index == 1) {
            addedRed = -0.390625f;
            addedGreen = -0.390625f;
            addedBlue = -0.390625f;
            alpha = 0x3f800000;
            AddSkeletonColour((int)&addedBlue, raceModelHeld->animatedModel->skeleton, (int)graphics);
            *(u8 *)((char *)racerColoursUsed + index * 4 + 2) = 64;
            *(u8 *)((char *)racerColoursUsed + index * 4 + 1) = 64;
            *(u8 *)((char *)racerColoursUsed + index * 4) = 64;
        } else if (playerInRace && !index) {
            kind = raceChocoboKind;
            ((RaceColour *)racerColoursUsed)[index] = ((RaceColour *)chocoboKindColours)[kind];
            addedRed = (float)*(s8 *)((char *)chocoboKindColours + kind * 4) / 256.0f;
            addedGreen = (float)*(s8 *)((char *)chocoboKindColours + kind * 4 + 1) / 256.0f;
            addedBlue = (float)*(s8 *)((char *)chocoboKindColours + kind * 4 + 2) / 256.0f;
            alpha = 0x3f800000;
            AddSkeletonColour((int)&addedBlue, raceModelHeld->animatedModel->skeleton, (int)graphics);
        } else {
            ((RaceColour *)racerColoursUsed)[index] = ((RaceColour *)racerColours)[index];
            raceModelHeld->red = racerColours[index].red;
            raceModelHeld->green = racerColours[index].green;
            raceModelHeld->blue = racerColours[index].blue;
            addedRed = (float)racerColours[index].red / 256.0f;
            addedGreen = (float)racerColours[index].green / 256.0f;
            addedBlue = (float)racerColours[index].blue / 256.0f;
            alpha = 0x3f800000;
            AddSkeletonColour((int)&addedBlue, raceModelHeld->animatedModel->skeleton, (int)graphics);
        }
    }
    firstRider = 6;
    if (playerInRace) {
        chocoboRacers[0].riderModel = raceRider + 6;
        raceModelHeld = (RaceModelColour *)((int)raceModels + (raceRider + 6) * 60);
    } else {
        chocoboRacers[0].riderModel = 10;
        raceModelHeld = (RaceModelColour *)((int)raceModels + 600);
    }
    raceModelHeld->size = 640;
    if (raceAgainstTeioh) {
        teiohRiderModel = 9;
        raceModelHeld = (RaceModelColour *)((int)raceModels + 540);
    } else {
        teiohRiderModel = 11;
        raceModelHeld = (RaceModelColour *)((int)raceModels + 660);
    }
    raceModelHeld->size = 640;
    for (index = 12; index < 16; index++) {
        chocoboRacers[index - 10].riderModel = index;
        raceModelHeld = (RaceModelColour *)((int)raceModels + index * 60);
        raceModelHeld->size = 640;
    }
    for (index = 16; index < raceModelCount; index++) {
        raceModelHeld = (RaceModelColour *)((int)raceModels + index * 60);
        raceModelHeld->size = 640;
    }
    for (index = 0; index < raceModelCount; index++) {
        raceModelHeld = (RaceModelColour *)((int)raceModels + index * 60);
        raceModelHeld->angleX = 192;
        raceModelHeld->angleY = 0;
        raceModelHeld->angleZ = 128;
    }
}

/* WHAT IT DOES: Reads a whole file of the race into memory.
 * HOW: Reads it as a single file, or finds its name in the archive. Two bytes more are taken
 *      and a 0 is put behind the data.
 * Entry: the path of the file.
 * Exit: the data, or 0. */
/* @implements 0x00762571 ff7 LoadRaceFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
u8 *LoadRaceFile(int filePath)
{
    int drive;
    int folderPart[64];
    int ending[64];
    void *openFile;
    void *archiveEntry;
    u8 *data;
    int thisNamePart[64];
    int size;

    data = 0;
    if (!raceUsesArchive) {
        openFile = OpenFieldDataFile((char *)filePath, "rb");
        if (!openFile) {
            return 0;
        }
        size = GetFileLength(openFile);
        data = (u8 *)AllocateMemory(size + 2, "C:\\FF7\\chocobo\\ch_init.cpp", 515);
        if (!data) {
            return 0;
        }
        ReadFileBytes(openFile, (int)data, size);
        data[size] = 0;
        CloseFieldDataFile(openFile);
    } else {
        _splitpath(filePath, (int)&drive, (int)folderPart, (int)thisNamePart, (int)ending);
        strcat((char *)thisNamePart, (const char *)ending);
        archiveEntry = (void *)FindArchiveFile((char *)thisNamePart, 7);
        if (archiveEntry) {
            size = GetArchiveFileSize(archiveEntry, 7);
            data = (u8 *)AllocateMemory(size + 2, "C:\\FF7\\chocobo\\ch_init.cpp", 533);
            if (!data) {
                return 0;
            }
            ReadArchiveFile(archiveEntry, 7, (int)data, size);
            data[size] = 0;
        } else {
            return 0;
        }
    }
    return data;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads the race course: segments, lanes, shapes, scenery and marks.
 * HOW: The long course has 1181 segments, the short one 945; the short one lies behind the long
 *      one in the file chocobo.wat. The parts follow one another with a gap of a few bytes.
 *      Single files are read part by part into memory of their own; from the archive the whole
 *      file is read once and the parts are found in it. The scenery is taken as 40 bytes for
 *      each picture when it is read, though 22 are used. Then the shapes are made ready to
 *      draw.
 * Entry: nonzero for the short course, and the class of the race, which is not used.
 * Exit: nothing; the course is filled, or missing when there is no memory. */
/* @implements 0x0076272E ff7 LoadRaceCourse */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadRaceCourse(int shortCourse, int raceClassIn)
{
    int drawStartCount;
    int ownUnused;
    void *file;
    void *entry;
    int drawCount;
    CourseSegment *part;
    int filePath[64];
    int size;
    int curFileOffset;

    raceCourse = (RaceCourse *)AllocateMemory(85, "C:\\FF7\\chocobo\\ch_init.cpp", 749);
    if (!raceCourse) {
    } else {
        raceCourse->spurtSegment = GetSpurtSegment(shortCourse);
        raceCourse->cameraScript = GetCourseCameras(shortCourse);
        raceCourse->models = (int)GetCourseStandingModels(shortCourse);
        raceCourse->sounds = (int)GetCourseSounds(shortCourse);
        if (!raceOnShortCourse) {
            raceCourse->segmentCount = 0x49d;
            raceCourse->cameraCount = 15;
            raceCourse->quadCount = 0x1269;
            raceCourse->triangleCount = 0x2e49;
            raceCourse->backdropCount = 414;
            raceCourse->sceneryCount = 255;
            curFileOffset = 0;
            drawStartCount = 0x4a1;
            drawCount = 0x3c38;
        } else {
            raceCourse->segmentCount = 945;
            raceCourse->cameraCount = 19;
            raceCourse->quadCount = 0x103d;
            raceCourse->triangleCount = 0x27a2;
            raceCourse->backdropCount = 414;
            raceCourse->sceneryCount = 90;
            curFileOffset = 0x9e078;
            drawStartCount = 949;
            drawCount = 0x2f8a;
        }
        strcpy((char *)filePath, (const char *)raceFilePath);
        strcat((char *)filePath, (const char *)"chocobo.wat");
        if (!raceUsesArchive) {
            file = OpenFieldDataFile((char *)filePath, "rb");
            SeekFile(file, curFileOffset, 0);
            SeekFile(file, 2, 1);
            part = (CourseSegment *)AllocateMemory(raceCourse->segmentCount * 24, "C:\\FF7\\chocobo\\ch_init.cpp", 795);
            ReadFileBytes(file, (int)part, raceCourse->segmentCount * 24);
            raceCourse->segments = (int)part;
            SeekFile(file, 6, 1);
            part = (CourseSegment *)AllocateMemory(raceCourse->segmentCount * 8, "C:\\FF7\\chocobo\\ch_init.cpp", 801);
            ReadFileBytes(file, (int)part, raceCourse->segmentCount * 8);
            raceCourse->lanes = (int)part;
            part = (CourseSegment *)AllocateMemory(drawStartCount * 2, "C:\\FF7\\chocobo\\ch_init.cpp", 805);
            SeekFile(file, 12, 1);
            ReadFileBytes(file, (int)part, drawStartCount * 2);
            raceCourse->drawStarts = (int)part;
            part = (CourseSegment *)AllocateMemory(drawCount * 4, "C:\\FF7\\chocobo\\ch_init.cpp", 810);
            SeekFile(file, 11, 1);
            ReadFileBytes(file, (int)part, drawCount * 4);
            raceCourse->drawList = (int)part;
            part = (CourseSegment *)AllocateMemory(raceCourse->backdropCount * 36, "C:\\FF7\\chocobo\\ch_init.cpp", 815);
            SeekFile(file, 9, 1);
            ReadFileBytes(file, (int)part, raceCourse->backdropCount * 36);
            raceCourse->backdrop = (int)part;
            part = (CourseSegment *)AllocateMemory(raceCourse->triangleCount * 28, "C:\\FF7\\chocobo\\ch_init.cpp", 820);
            SeekFile(file, 6, 1);
            ReadFileBytes(file, (int)part, raceCourse->triangleCount * 28);
            raceCourse->triangles = (int)part;
            part = (CourseSegment *)AllocateMemory(raceCourse->quadCount * 40, "C:\\FF7\\chocobo\\ch_init.cpp", 825);
            SeekFile(file, 6, 1);
            ReadFileBytes(file, (int)part, raceCourse->quadCount * 40);
            raceCourse->quads = (int)part;
            part = (CourseSegment *)AllocateMemory(raceCourse->sceneryCount * 40, "C:\\FF7\\chocobo\\ch_init.cpp", 830);
            SeekFile(file, 9, 1);
            ReadFileBytes(file, (int)part, raceCourse->sceneryCount * 40);
            raceCourse->scenery = (int)part;
            CloseFieldDataFile(file);
        } else {
            entry = (void *)FindArchiveFile("chocobo.wat", 7);
            if (entry) {
                size = GetArchiveFileSize(entry, 7);
                part = (CourseSegment *)AllocateMemory(size + 2, "C:\\FF7\\chocobo\\ch_init.cpp", 841);
                ReadArchiveFile(entry, 7, (int)part, size);
                raceCourseFile = part;
                *(u8 *)((char *)part + size) = 0;
                part = (CourseSegment *)((int)part + curFileOffset + 2);
                raceCourse->segments = (int)part;
                part = (CourseSegment *)((int)part + raceCourse->segmentCount * 24 + 6);
                raceCourse->lanes = (int)part;
                part = (CourseSegment *)((int)part + raceCourse->segmentCount * 8 + 12);
                raceCourse->drawStarts = (int)part;
                part = (CourseSegment *)((int)part + drawStartCount * 2 + 11);
                raceCourse->drawList = (int)part;
                part = (CourseSegment *)((int)part + drawCount * 4 + 9);
                raceCourse->backdrop = (int)part;
                part = (CourseSegment *)((int)part + raceCourse->backdropCount * 36 + 6);
                raceCourse->triangles = (int)part;
                part = (CourseSegment *)((int)part + raceCourse->triangleCount * 28 + 6);
                raceCourse->quads = (int)part;
                part = (CourseSegment *)((int)part + raceCourse->quadCount * 40 + 9);
                raceCourse->scenery = (int)part;
            }
        }
        BuildBackdropTriangles();
        BuildCourseTriangles();
        BuildCourseQuads();
        courseSegments = (CourseSegment *)raceCourse->segments;
        raceExtraMemory = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the triangles of the backdrop ready to draw.
 * HOW: Turns the points into floating point numbers, makes the colours solid and swaps red and
 *      blue in them.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00762E51 ff7 BuildBackdropTriangles */
void BuildBackdropTriangles(void)
{
    BackdropTriangleBuild *built;
    BackdropTriangleData *oneSource;
    u16 triangle;
    u8 swapByte;

    raceCourse->backdropShapes = (int)AllocateMemory(raceCourse->backdropCount * 48 + 1, "C:\\FF7\\chocobo\\ch_init.cpp", 558);
    for (triangle = 0; triangle < raceCourse->backdropCount; triangle++) {
        built = (BackdropTriangleBuild *)(raceCourse->backdropShapes + triangle * 48);
        oneSource = (BackdropTriangleData *)(raceCourse->backdrop + triangle * 36);
        *(int *)((char *)built + 36) = oneSource->colour0 | ~0xffffff;
        swapByte = built->colour0Low;
        built->colour0Low = built->colour0High;
        built->colour0High = swapByte;
        *(int *)((char *)built + 40) = oneSource->colour1 | ~0xffffff;
        swapByte = built->colour1Low;
        built->colour1Low = built->colour1High;
        built->colour1High = swapByte;
        *(int *)((char *)built + 44) = oneSource->colour2 | ~0xffffff;
        swapByte = built->colour2Low;
        built->colour2Low = built->colour2High;
        built->colour2High = swapByte;
        built->x0 = (float)oneSource->x0;
        built->y0 = (float)oneSource->y0;
        built->z0 = (float)oneSource->z0;
        built->x1 = (float)oneSource->x1;
        built->y1 = (float)oneSource->y1;
        built->z1 = (float)oneSource->z1;
        built->x2 = (float)oneSource->x2;
        built->y2 = (float)oneSource->y2;
        built->z2 = (float)oneSource->z2;
    }
}

/* WHAT IT DOES: Makes the shapes with three corners of the course ready to draw.
 * HOW: The colours of the second and third corner lie in the gaps between the points and are
 *      put together first. Then the points become floating point numbers, and red and blue are
 *      swapped.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00763026 ff7 BuildCourseTriangles */
void BuildCourseTriangles(void)
{
    int firstColourLocal;
    CourseTriangleBuild *target;
    CourseTriangleData *sourceHeld;
    u16 triangleHere;
    u8 swap;
    int thirdColour;
    s16 joined[2];
    int secondColour;

    raceCourse->triangleShapes = (int)AllocateMemory(raceCourse->triangleCount * 48 + 1, "C:\\FF7\\chocobo\\ch_init.cpp", 610);
    for (triangleHere = 0; triangleHere < raceCourse->triangleCount; triangleHere++) {
        target = (CourseTriangleBuild *)(raceCourse->triangleShapes + triangleHere * 48);
        sourceHeld = (CourseTriangleData *)(raceCourse->triangles + triangleHere * 28);
        joined[0] = sourceHeld->colour1RedGreen;
        *(u8 *)((char *)joined + 2) = sourceHeld->bluePair & 0xff;
        secondColour = *(int *)joined;
        firstColourLocal = sourceHeld->colour0;
        joined[0] = sourceHeld->colour1RedGreen;
        *(u8 *)((char *)joined + 2) = sourceHeld->bluePair & 0xff;
        joined[0] = sourceHeld->colour2RedGreen;
        *(u8 *)((char *)joined + 2) = sourceHeld->bluePair >> 8;
        thirdColour = *(int *)joined;
        *(int *)((char *)target + 36) = firstColourLocal | ~0xffffff;
        swap = target->colour0Low;
        target->colour0Low = target->colour0High;
        target->colour0High = swap;
        *(int *)((char *)target + 40) = secondColour | ~0xffffff;
        swap = target->colour1Low;
        target->colour1Low = target->colour1High;
        target->colour1High = swap;
        *(int *)((char *)target + 44) = thirdColour | ~0xffffff;
        swap = target->colour2Low;
        target->colour2Low = target->colour2High;
        target->colour2High = swap;
        target->x0 = (float)sourceHeld->x0;
        target->y0 = (float)sourceHeld->y0;
        target->z0 = (float)sourceHeld->z0;
        target->x1 = (float)sourceHeld->x1;
        target->y1 = (float)sourceHeld->y1;
        target->z1 = (float)sourceHeld->z1;
        target->x2 = (float)sourceHeld->x2;
        target->y2 = (float)sourceHeld->y2;
        target->z2 = (float)sourceHeld->z2;
    }
}

/* WHAT IT DOES: Makes the shapes with four corners of the course ready to draw.
 * HOW: The colours of the second and third corner lie in the gaps between the points and are
 *      put together first. Then the points become floating point numbers, and red and blue are
 *      swapped.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076324F ff7 BuildCourseQuads */
void BuildCourseQuads(void)
{
    int firstColourLocal;
    CourseQuadBuild *target;
    CourseQuadData *sourceHeld;
    u16 thisQuad;
    u8 swap;
    int fourthColourHeld;
    int thirdColour;
    int joined[1];
    int secondColour;

    raceCourse->quadShapes = (int)AllocateMemory(raceCourse->quadCount * 64 + 1, "C:\\FF7\\chocobo\\ch_init.cpp", 675);
    for (thisQuad = 0; thisQuad < raceCourse->quadCount; thisQuad++) {
        target = (CourseQuadBuild *)(raceCourse->quadShapes + thisQuad * 64);
        sourceHeld = (CourseQuadData *)(raceCourse->quads + thisQuad * 40);
        firstColourLocal = sourceHeld->colour0;
        fourthColourHeld = sourceHeld->colour3;
        *(u8 *)((char *)joined + 2) = sourceHeld->colour1Blue >> 8;
        *(s16 *)joined = sourceHeld->colour1RedGreen;
        secondColour = joined[0];
        *(s16 *)joined = sourceHeld->colour2RedGreen;
        *(u8 *)((char *)joined + 2) = *(u8 *)((char *)sourceHeld + 35);
        thirdColour = joined[0];
        *(int *)((char *)target + 48) = firstColourLocal | ~0xffffff;
        swap = target->colour0Low;
        target->colour0Low = target->colour0High;
        target->colour0High = swap;
        *(int *)((char *)target + 52) = secondColour | ~0xffffff;
        swap = target->colour1Low;
        target->colour1Low = target->colour1High;
        target->colour1High = swap;
        *(int *)((char *)target + 56) = thirdColour | ~0xffffff;
        swap = target->colour2Low;
        target->colour2Low = target->colour2High;
        target->colour2High = swap;
        *(int *)((char *)target + 60) = fourthColourHeld | ~0xffffff;
        swap = target->colour3Low;
        target->colour3Low = target->colour3High;
        target->colour3High = swap;
        target->x0 = (float)sourceHeld->x0;
        target->y0 = (float)sourceHeld->y0;
        target->z0 = (float)sourceHeld->z0;
        target->x1 = (float)sourceHeld->x1;
        target->y1 = (float)sourceHeld->y1;
        target->z1 = (float)sourceHeld->z1;
        target->x2 = (float)sourceHeld->x2;
        target->y2 = (float)sourceHeld->y2;
        target->z2 = (float)sourceHeld->z2;
        target->x3 = (float)sourceHeld->x3;
        target->y3 = (float)sourceHeld->y3;
        target->z3 = (float)sourceHeld->z3;
    }
}

/* WHAT IT DOES: Does nothing while the race is loaded.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007634C6 ff7 SetUpRaceNothing */
void SetUpRaceNothing(void)
{
}

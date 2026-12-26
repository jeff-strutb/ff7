#include "game.h"

/* WHAT IT DOES: Tells how much of the camera data of a movie has been used.
 * HOW: Returns the counter that grows by ten words for each frame. No other routine of the
 *      program calls it by name.
 * Entry: nothing.
 * Exit: number of 32-bit words used so far. */
/* @implements 0x0040AC50 ff7 GetMovieCameraPosition */
int GetMovieCameraPosition(void)
{
    return movieCameraWordsUsed;
}

/* WHAT IT DOES: Returns the camera for the movie's current frame, so that the field's models
 *      fit the picture of the movie.
 * HOW: Clears the record of ten words first. It stays clear when the movie has no camera, the
 *      camera of movies is turned off, no movie runs, the data are used up or none were loaded.
 *      Otherwise copies the 40 bytes of the frame the movie is at and adds ten to the counter.
 * Entry: nothing.
 * Exit: the camera record, seen as a section of a field file. */
/* @implements 0x0040AC5A ff7 GetMovieCameraFrame */
FieldSection *GetMovieCameraFrame(void)
{
    u32 word;
    int stopped;
    int *reader;
    int movieFrame;

    for (word = 0; word < 10; word++) {
        movieCameraFrame[word] = 0;
    }
    if (movieHasNoCamera) {
        return (FieldSection *)&movieCameraFrame[0];
    }
    if (movieCameraOff == 1) {
        return (FieldSection *)&movieCameraFrame[0];
    }
    stopped = IsMovieStopped();
    if (stopped) {
        return (FieldSection *)&movieCameraFrame[0];
    }
    if (movieCameraOff != 1) {
        if (movieCameraWordsUsed > movieCameraWordLimit) {
            return (FieldSection *)&movieCameraFrame[0];
        }
        if (!movieCameraData) {
            return (FieldSection *)&movieCameraFrame[0];
        }
        movieFrame = GetMovieFrameNumber();
        reader = (int *)((int)movieCameraData + ((u32)(movieFrame * 40) >> 2) * 4);
        if (!stopped && reader) {
            for (word = 0; word < 10; word++) {
                movieCameraFrame[word] = *reader;
                reader++;
            }
            movieCameraWordsUsed += word;
        }
    }
    return (FieldSection *)&movieCameraFrame[0];
}

/* WHAT IT DOES: Opens a movie by the number a field script gives, and loads the camera that
 *      belongs to it.
 * HOW: Numbers 0 to 19 are the same on every disc; from 20 on they count in the list of the
 *      disc the story needs. Some movies have no camera: 36 on disc 1, 42 on disc 2, and 20,
 *      21, 23 and 28 on disc 3. For the others the camera file is read whole from the archive,
 *      with a zero byte after it. 42 on disc 2 and 20, 21, 23 and 28 on disc 3 are played over
 *      and over with the field still drawn. When a camera file is not found, the counter of its
 *      words is worked out from a size that was never set. When the movie can not be opened
 *      everything is closed again.
 * Entry: a value that is not used, and the number of the movie.
 * Exit: always 1. */
/* @implements 0x0040AD70 ff7 OpenFieldMovie */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int OpenFieldMovie(int result, int movieArg)
{
    int discMovie;
    int fileSize;
    int ownCameraName;
    int *theDirectDraw;
    int *drawInterface2;
    void *cameraFileAt;
    GraphicsState *state;
    int discIndex;
    int repeat;
    int movieName;
    int unusedNow[64];
    int fileName[64];

    theDirectDraw = 0;
    drawInterface2 = 0;
    repeat = 0;
    movieCameraWordsUsed = 0;
    movieHasNoCamera = 0;
    discIndex = requiredDisc;
    discIndex--;
    if (!discIndex && movieArg == 36) {
        movieHasNoCamera = 1;
    }
    if (discIndex == 1 && movieArg == 42) {
        movieHasNoCamera = 1;
    }
    if (discIndex == 2 && (movieArg == 20 || (movieArg == 21 || (movieArg == 23 || movieArg == 28)))) {
        movieHasNoCamera = 1;
    }
    if (!movieHasNoCamera) {
        if (movieArg >= 0 && movieArg <= 19) {
            ownCameraName = commonMovieCameraNames[movieArg];
        } else {
            discMovie = movieArg;
            discMovie -= 20;
            if (!discIndex) {
                ownCameraName = disc1MovieCameraNames[discMovie];
            } else if (discIndex == 1) {
                ownCameraName = disc2MovieCameraNames[discMovie];
            } else if (discIndex == 2) {
                ownCameraName = disc3MovieCameraNames[discMovie];
            }
        }
        strcpy((char *)fileName, (const char *)ownCameraName);
        cameraFileAt = (void *)FindArchiveFile((char *)fileName, 14);
        if (cameraFileAt) {
            fileSize = GetArchiveFileSize(cameraFileAt, 14);
            movieCameraBlock = AllocateMemory(fileSize + 2, "C:\\FF7\\Src\\movie\\sm_movie.cpp", 229);
            ReadArchiveFile(cameraFileAt, 14, (int)movieCameraBlock, fileSize);
            *(u8 *)((char *)movieCameraBlock + fileSize) = 0;
        }
        movieCameraData = movieCameraBlock;
        movieCameraWordLimit = fileSize / 4;
        movieCameraWordLimit -= 2;
    }
    result = 1;
    if (discIndex == 1) {
        if (movieArg == 42) {
            repeat = 1;
            fieldShownUnderMovie = 1;
        } else {
            fieldShownUnderMovie = 0;
        }
    }
    if (discIndex == 2) {
        if (movieArg == 20 || (movieArg == 21 || (movieArg == 23 || movieArg == 28))) {
            repeat = 1;
            fieldShownUnderMovie = 1;
        } else {
            fieldShownUnderMovie = 0;
        }
    }
    if (movieArg >= 0 && movieArg <= 19) {
        movieName = commonMovieNames[movieArg];
    } else {
        movieArg -= 20;
        if (!discIndex) {
            movieName = disc1MovieNames[movieArg];
        } else if (discIndex == 1) {
            movieName = disc2MovieNames[movieArg];
        } else if (discIndex == 2) {
            movieName = disc3MovieNames[movieArg];
        }
    }
    strcpy((char *)fileName, (const char *)moviePath);
    strcat((char *)fileName, (const char *)movieName);
    IgnoreDebugText("Opening movie: %s\n", (int)fileName);
    state = GetGraphicsState();
    theDirectDraw = state->directDraw;
    drawInterface2 = state->directDraw2;
    if (!OpenMovie((int)fileName, repeat, theDirectDraw, drawInterface2)) {
        CloseFieldMovie();
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the movie that has been opened.
 * HOW: Does so only when no movie runs. The graphics state is asked for and not used.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x0040B15D ff7 StartFieldMovie */
int StartFieldMovie(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (IsMovieStopped()) {
        StartMovie();
    }
    return 1;
}

/* WHAT IT DOES: Frees the camera data of a movie.
 * HOW: Does nothing when no data are loaded; clears both pointers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040B180 ff7 FreeMovieCamera */
void FreeMovieCamera(void)
{
    if (movieCameraData) {
        FreeMemory((int)movieCameraBlock, "C:\\FF7\\Src\\movie\\sm_movie.cpp", 361);
        movieCameraBlock = 0;
        movieCameraData = 0;
    }
}

/* WHAT IT DOES: Ends the movie of a field and goes back to the field.
 * HOW: Frees the camera, closes the movie, sets the module that ran before to 13 and starts the
 *      frame counter of the field anew. The part inside if (0) never runs; it would clear the
 *      screen to black.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040B1BA ff7 CloseFieldMovie */
void CloseFieldMovie(void)
{
    int screenMode;
    int theRed;
    int green;
    int ownBlue;
    int thisAlpha;
    GraphicsState *graphics;

    FreeMovieCamera();
    CloseMovie();
    if (0) {
        graphics = GetGraphicsState();
        screenMode = ReadScreenSizeMode();
        ownBlue = 0;
        green = 0;
        theRed = 0;
        thisAlpha = 0x3f800000;
        SetBackgroundColour((int)&theRed, graphics);
        FlipScreen(graphics);
        ClearScreen(graphics);
    }
    previousModule = 13;
    ResetFieldFrameCounter();
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty and nothing calls it by name.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040B236 ff7 UnusedMovieStep */
void UnusedMovieStep(void)
{
}

/* WHAT IT DOES: Does what a field script asks for with movies: opens one, starts it, and tells
 *      the script when it has ended.
 * HOW: A movie that has come to its end is closed and the request marked as done; request 20
 *      does the same at once. Request 3 opens the movie unless one is open. Request 4 starts it
 *      and leaves the request under way until the end.
 * Entry: nothing.
 * Exit: nothing; the state of the request and the flag of a playing movie are set. */
/* @implements 0x0040B23B ff7 UpdateFieldMovie */
void UpdateFieldMovie(void)
{
    int unusedValue;

    unusedValue = 0;
    if (IsMovieFinished() && !IsMovieStopped()) {
        CloseFieldMovie();
        moviePlaying = 0;
        fieldRequestState = 2;
    } else if (fieldRequest == 20) {
        CloseFieldMovie();
        moviePlaying = 0;
        fieldRequestState = 2;
    } else {
        if (fieldRequest == 3 && !fieldRequestState) {
            if (!IsMovieOpen()) {
                OpenFieldMovie(unusedValue, fieldRequestValue);
            }
            fieldRequestState = 1;
        }
        if (moviePlaying == 1) {
            moviePlaying = 0;
            fieldRequestState = 2;
        }
        if (fieldRequest == 3) {
            fieldRequestState = 2;
        }
        if (fieldRequest == 4) {
            fieldRequestState = 1;
            StartFieldMovie();
            moviePlaying = 1;
        }
    }
}

/* WHAT IT DOES: Gives a number for the movie that runs, by its size the length in frames.
 * HOW: Takes 20 from the movie number before anything else, so the list of the movies on every
 *      disc is read with the numbers of the disc's own movies. The disc is always taken as the
 *      first one, so the lists of discs 2 and 3 are never read. Nothing calls it by name.
 * Entry: the number of the movie.
 * Exit: the number from the list, or 0 when no movie runs. */
/* @implements 0x0040B333 ff7 GetMovieLength */
int GetMovieLength(int movie)
{
    int disc;
    int frames;

    frames = 0;
    movie -= 20;
    disc = 0;
    if (isMovieRunning) {
        if (movie >= 0 && movie <= 19) {
            frames = commonMovieLengths[movie];
        } else if (!disc) {
            frames = disc1MovieLengths[movie];
        } else if (disc == 1) {
            frames = disc2MovieLengths[movie];
        } else if (disc == 2) {
            frames = disc3MovieLengths[movie];
        }
    }
    return frames;
}

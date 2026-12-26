#include "game.h"

/* WHAT IT DOES: Sets the state of the movie player to nothing open and nothing running.
 * HOW: Clears the objects and the marks. On another display device than the first one the
 *      frames are to be drawn as textures, unless the software driver runs.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00415000 ff7 ClearMovieState */
void ClearMovieState(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    movieStream = 0;
    movieSurface = 0;
    movieSample = 0;
    movieCanStretch = 0;
    isMovieRunning = 0;
    movieEnded = 0;
    movieOpened = 0;
    if (!state->usePrimaryDevice) {
        if (state->driverKind != 1) {
            movieUsesTextures = 1;
        }
    } else {
        movieUsesTextures = 0;
    }
}

/* WHAT IT DOES: Works out where on the screen a movie is drawn.
 * HOW: Takes the corners of the two strips, 256 and 64 columns, from the tables for the screen
 *      size and for 224 or 240 lines; other heights leave the corners as they were. The tables
 *      for 240 lines hold the same places in the texture as those for 224, so the last 16 lines
 *      are cut off and the rest is stretched. For a screen of 640 by 480 the shown area is
 *      twice the movie's size.
 * Entry: width and height of the movie.
 * Exit: nothing. */
/* @implements 0x00415084 ff7 SetMovieArea */
void SetMovieArea(int frameWidth, int frameHeight)
{
    int corner;

    movieSizeMode = ReadScreenSizeMode();
    if (movieSizeMode == 2) {
        if (frameHeight == 224) {
            for (corner = 0; corner < 4; corner++) {
                *(Block32 *)((char *)movieLeftCorners + corner * 32) = *(Block32 *)((char *)movieDoubleLeft224 + corner * 32);
                *(Block32 *)((char *)movieRightCorners + corner * 32) = *(Block32 *)((char *)movieDoubleRight224 + corner * 32);
            }
        } else if (frameHeight == 240) {
            for (corner = 0; corner < 4; corner++) {
                *(Block32 *)((char *)movieLeftCorners + corner * 32) = *(Block32 *)((char *)movieDoubleLeft240 + corner * 32);
                *(Block32 *)((char *)movieRightCorners + corner * 32) = *(Block32 *)((char *)movieDoubleRight240 + corner * 32);
            }
        }
    } else if (!movieSizeMode) {
        if (frameHeight == 224) {
            for (corner = 0; corner < 4; corner++) {
                *(Block32 *)((char *)movieLeftCorners + corner * 32) = *(Block32 *)((char *)movieSmallLeft224 + corner * 32);
                *(Block32 *)((char *)movieRightCorners + corner * 32) = *(Block32 *)((char *)movieSmallRight224 + corner * 32);
            }
        } else if (frameHeight == 240) {
            for (corner = 0; corner < 4; corner++) {
                *(Block32 *)((char *)movieLeftCorners + corner * 32) = *(Block32 *)((char *)movieSmallLeft240 + corner * 32);
                *(Block32 *)((char *)movieRightCorners + corner * 32) = *(Block32 *)((char *)movieSmallRight240 + corner * 32);
            }
        }
    } else if (frameHeight == 224) {
        for (corner = 0; corner < 4; corner++) {
            *(Block32 *)((char *)movieLeftCorners + corner * 32) = *(Block32 *)((char *)movieCentredLeft224 + corner * 32);
            *(Block32 *)((char *)movieRightCorners + corner * 32) = *(Block32 *)((char *)movieCentredRight224 + corner * 32);
        }
    } else if (frameHeight == 240) {
        for (corner = 0; corner < 4; corner++) {
            *(Block32 *)((char *)movieLeftCorners + corner * 32) = *(Block32 *)((char *)movieCentredLeft240 + corner * 32);
            *(Block32 *)((char *)movieRightCorners + corner * 32) = *(Block32 *)((char *)movieCentredRight240 + corner * 32);
        }
    }
    if (movieSizeMode == 2 || movieSizeMode == 1) {
        movieShownWidth = frameWidth * 2;
        movieShownHeight = frameHeight * 2;
    }
}

/* WHAT IT DOES: Tells whether a movie is one of 24 that are listed by name.
 * HOW: Builds the full path of each listed movie from the movie directory and compares it with
 *      the one given, until one is the same.
 * Entry: the path of the movie.
 * Exit: the flag that the frame update looks at is 1 if the movie is in the list, else 0. */
/* @implements 0x00415331 ff7 CheckMovieMaySkip */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void CheckMovieMaySkip(int wantedPath)
{
    char path[256];

    movieMaySkip = 0;
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"junon.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"biskdead.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"boogdown.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"boogstar.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"boogup.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"fallpl.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"jairofly.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"mkup.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"northmk.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"opening.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"plrexp.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"smk.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"white2.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"lastmap.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"lastflor.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"last4_4.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"last4_3.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"last4_2.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"zmind03.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"zmind02.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"zmind01.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"parashot.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"meteosky.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
        return;
    }
    strcpy(path, (const char *)moviePath);
    strcat(path, (const char *)"greatpit.avi");
    if (!strcmp((const char *)wantedPath, (const char *)path)) {
        movieMaySkip = 1;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Opens a movie file and makes its surfaces.
 * HOW: Makes the stream object, adds the picture stream and the sound stream and opens the
 *      file; without sound the movie still runs. Then it asks for the format of the frames,
 *      works out the place on the screen and makes a surface in video memory if the driver can
 *      stretch, else in system memory; when video memory runs out, system memory is tried. With
 *      Direct3D it also makes two textures, 256 and 64 columns wide, each once in system memory
 *      for loading and once for drawing. At last the time is set to count in frames. When a
 *      step fails early, what was made before is let go; a failure with the textures leaves it.
 * Entry: path of the movie, 1 when it starts again at its end, DirectDraw for the frames,
 *        DirectDraw for the textures.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00416A95 ff7 OpenMovie */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int OpenMovie(int path, int repeats, int *frameDirectDraw, int *textureDirectDraw)
{
    int hardwareCaps;
    int driverAbilities;
    int unused[89];
    int widePath[130];
    int answer;
    GraphicsState *ownState;
    int myEmulationCaps[91];
    int *device;

    ownState = GetGraphicsState();
    answer = 0;
    device = 0;
    movieRepeats = repeats;
    CheckMovieMaySkip(path);
    ClearMovieState();
    answer = CoCreateInstance((int)amMultiMediaStreamClassId, 0, 1, (int)amMultiMediaStreamInterfaceId, (int)&movieStream);
    if (answer < 0) {
        IgnoreDebugText("Failed to create AMMultiMediaStream object (0x%8.8X)\n", answer);
        return 0;
    }
    answer = ((Com12_3 *)movieStream)->m12(0, 1, 0);
    if (answer < 0) {
        if (movieStream) {
            ((Com2_0 *)movieStream)->m2();
            movieStream = 0;
        }
        IgnoreDebugText("Failed to initialize amstream object (0x%8.8X)\n", answer);
        return 0;
    }
    answer = ((Com15_4 *)movieStream)->m15((int)frameDirectDraw, (int)primaryVideoId, 0, (int)&movieVideoStream);
    if (answer < 0) {
        if (movieStream) {
            ((Com2_0 *)movieStream)->m2();
            movieStream = 0;
        }
        IgnoreDebugText("Failed to add video stream (0x%8.8X)\n", answer);
        return 0;
    }
    answer = ((Com15_4 *)movieStream)->m15(0, (int)primaryAudioId, 1, 0);
    if (answer < 0) {
        IgnoreDebugText("Failed to add audio stream, so no sound (0x%8.8X)\n", answer);
    }
    if (!MultiByteToWideChar(0, 0, path, -1, (int)widePath, 260)) {
        if (movieVideoStream) {
            ((Com2_0 *)movieVideoStream)->m2();
            movieVideoStream = 0;
        }
        if (movieStream) {
            ((Com2_0 *)movieStream)->m2();
            movieStream = 0;
        }
        IgnoreDebugText("Failed to convert movie filename (0x%8.8X)\n", answer);
        return 0;
    }
    answer = ((Com16_2 *)movieStream)->m16((int)widePath, 0);
    if (answer < 0) {
        if (movieVideoStream) {
            ((Com2_0 *)movieVideoStream)->m2();
            movieVideoStream = 0;
        }
        if (movieStream) {
            ((Com2_0 *)movieStream)->m2();
            movieStream = 0;
        }
        IgnoreDebugText("Failed to open movie file (0x%8.8X)\n", answer);
        return 0;
    }
    CheckMovieStream(path, movieStream);
    answer = ((Com0_2 *)movieVideoStream)->m0((int)directDrawMediaStreamInterfaceId, (int)&movieDrawStream);
    if (answer < 0) {
        if (movieVideoStream) {
            ((Com2_0 *)movieVideoStream)->m2();
            movieVideoStream = 0;
        }
        if (movieStream) {
            ((Com2_0 *)movieStream)->m2();
            movieStream = 0;
        }
        IgnoreDebugText("Failed to get IDirectDrawMediaStream (0x%8.8X)\n", answer);
        return 0;
    }
    memset(&movieFormat, 0, 108);
    movieFormat = 108;
    answer = ((Com9_4 *)movieDrawStream)->m9((int)&movieFormat, 0, 0, 0);
    if (answer < 0) {
        if (movieDrawStream) {
            ((Com2_0 *)movieDrawStream)->m2();
            movieDrawStream = 0;
        }
        if (movieVideoStream) {
            ((Com2_0 *)movieVideoStream)->m2();
            movieVideoStream = 0;
        }
        if (movieStream) {
            ((Com2_0 *)movieStream)->m2();
            movieStream = 0;
        }
        IgnoreDebugText("Failed to get movie surface format (0x%8.8X)\n", answer);
        return 0;
    }
    IgnoreDebugText("Movie dimensions: %ux%u\n", movieWidth, movieHeight);
    memset(&hardwareCaps, 0, 364);
    memset(myEmulationCaps, 0, 364);
    hardwareCaps = 364;
    myEmulationCaps[0] = 364;
    if (CheckDirectXResult(((Com11_2 *)ownState->directDraw)->m11((int)&hardwareCaps, (int)myEmulationCaps), "C:\\lib\\src\\movie\\movie.cpp", 936) && 0) {
        LogText("HAL \n");
        LogDriverCaps((DirectDrawCaps *)&hardwareCaps);
        LogText("HEL \n");
        LogDriverCaps((DirectDrawCaps *)myEmulationCaps);
    }
    movieShownWidth = movieWidth;
    movieShownHeight = movieHeight;
    SetMovieArea(movieShownWidth, movieShownHeight);
    movieSourceLeft = 0;
    movieSourceTop = 0;
    movieSourceRight = movieWidth;
    movieSourceBottom = movieHeight;
    movieTargetLeft = movieSourceLeft;
    movieTargetTop = movieSourceTop;
    movieTargetRight = movieSourceRight;
    movieTargetBottom = movieSourceBottom;
    if (driverAbilities & 0x200) {
        movieCanStretch = 1;
    }
    if (ownState->driverKind != 1) {
        movieUsesTextures = 1;
    }
    if (movieSizeMode == 1 || !movieSizeMode) {
        movieCanStretch = 0;
    }
    if (movieCanStretch && movieSizeMode == 2) {
        while (movieTargetRight < movieShownWidth && movieTargetBottom < movieShownHeight) {
            movieTargetRight *= 2;
            movieTargetBottom *= 2;
        }
        if (movieTargetRight > movieShownWidth || movieTargetBottom > movieShownHeight) {
            movieTargetRight >>= 1;
            movieTargetBottom >>= 1;
        }
    }
    if (movieCanStretch) {
        movieTargetLeft = movieShownWidth - movieTargetRight >> 1;
        movieTargetRight += movieTargetLeft;
        movieTargetTop = (int *)(movieShownHeight - movieTargetBottom >> 1);
        movieTargetBottom += (int)movieTargetTop;
    } else {
        movieTargetLeft = movieShownWidth - movieTargetRight >> 1;
        movieTargetRight += movieTargetLeft;
        movieTargetTop = (int *)(movieShownHeight - movieTargetBottom >> 1);
        movieTargetBottom += (int)movieTargetTop;
    }
    IgnoreDebugText(movieRectFormat, movieSourceLeft, (int)movieSourceTop, movieSourceRight, movieSourceBottom);
    IgnoreDebugText(movieTargetFormat, movieTargetLeft, (int)movieTargetTop, movieTargetRight, movieTargetBottom);
    if (movieCanStretch) {
        if (movieSizeMode == 2) {
            movieSurfaceKind &= ~0x800;
            movieSurfaceKind |= 0x4000;
        }
    } else {
        movieSurfaceKind &= ~0x4000;
        movieSurfaceKind |= 0x800;
    }
    do {
        answer = ((Com6_3 *)frameDirectDraw)->m6((int)&movieFormat, (int)&movieSurface, 0);
        if (answer == -0x7789fe84) {
            movieSurfaceKind &= ~0x4000;
            movieSurfaceKind |= 0x800;
            IgnoreDebugText("Out of video memory for movie, trying system\n");
        } else {
            if (answer < 0) {
                if (movieDrawStream) {
                    ((Com2_0 *)movieDrawStream)->m2();
                    movieDrawStream = 0;
                }
                if (movieVideoStream) {
                    ((Com2_0 *)movieVideoStream)->m2();
                    movieVideoStream = 0;
                }
                if (movieStream) {
                    ((Com2_0 *)movieStream)->m2();
                    movieStream = 0;
                }
                IgnoreDebugText("Failed to create movie surface (0x%8.8X)\n", answer);
                return 0;
            }
            LogMovieSurface("Movie", movieSurface);
        }
    } while (answer == -0x7789fe84);
    answer = ((Com13_4 *)movieDrawStream)->m13((int)movieSurface, 0, 1, (int)&movieSample);
    if (answer < 0) {
        if (movieSurface) {
            ((Com2_0 *)movieSurface)->m2();
            movieSurface = 0;
        }
        if (movieDrawStream) {
            ((Com2_0 *)movieDrawStream)->m2();
            movieDrawStream = 0;
        }
        if (movieVideoStream) {
            ((Com2_0 *)movieVideoStream)->m2();
            movieVideoStream = 0;
        }
        if (movieStream) {
            ((Com2_0 *)movieStream)->m2();
            movieStream = 0;
        }
        IgnoreDebugText("Failed to create movie sample (0x%8.8X)\n", answer);
        return 0;
    }
    if (movieUsesTextures) {
        movieFormatFlags = 7;
        movieWidth = 256;
        movieHeight = 256;
        movieSurfaceKind = 0x1800;
        answer = ((Com6_3 *)textureDirectDraw)->m6((int)&movieFormat, (int)&movieLeftLoadSurface, 0);
        if (answer < 0) {
            IgnoreDebugText("Failed to create sts1 (0x%8.8X)\n", answer);
            return 0;
        }
        movieWidth = 64;
        answer = ((Com6_3 *)textureDirectDraw)->m6((int)&movieFormat, (int)&movieRightLoadSurface, 0);
        if (answer < 0) {
            IgnoreDebugText("Failed to create sts2 (0x%8.8X)\n", answer);
            return 0;
        }
        movieSurfaceKind = 0x4005000;
        answer = ((Com6_3 *)textureDirectDraw)->m6((int)&movieFormat, (int)&movieRightSurface, 0);
        if (answer < 0) {
            IgnoreDebugText("Failed to create vts2 (0x%8.8X)\n", answer);
            return 0;
        }
        movieWidth = 256;
        answer = ((Com6_3 *)textureDirectDraw)->m6((int)&movieFormat, (int)&movieLeftSurface, 0);
        if (answer < 0) {
            IgnoreDebugText("Failed to create vts1 (0x%8.8X)\n", answer);
            return 0;
        }
        answer = ((Com0_2 *)movieLeftLoadSurface)->m0((int)direct3DTexture2InterfaceId, (int)&movieLeftLoadTexture);
        if (answer < 0) {
            IgnoreDebugText("Failed to create st1 (0x%8.8X)\n", answer);
            return 0;
        }
        answer = ((Com0_2 *)movieRightLoadSurface)->m0((int)direct3DTexture2InterfaceId, (int)&movieRightLoadTexture);
        if (answer < 0) {
            IgnoreDebugText("Failed to create st2 (0x%8.8X)\n", answer);
            return 0;
        }
        answer = ((Com0_2 *)movieLeftSurface)->m0((int)direct3DTexture2InterfaceId, (int)&movieLeftTexture);
        if (answer < 0) {
            IgnoreDebugText("Failed to create vt1 (0x%8.8X)\n", answer);
            return 0;
        }
        answer = ((Com0_2 *)movieRightSurface)->m0((int)direct3DTexture2InterfaceId, (int)&movieRightTexture);
        if (answer < 0) {
            IgnoreDebugText("Failed to create vt2 (0x%8.8X)\n", answer);
            return 0;
        }
        device = ownState->d3dDevice2;
        answer = ((Com3_2 *)movieLeftTexture)->m3((int)device, (int)&movieLeftHandle);
        if (answer < 0) {
            IgnoreDebugText("Failed to get th1 (0x%8.8X)\n", answer);
            return 0;
        }
        answer = ((Com3_2 *)movieRightTexture)->m3((int)device, (int)&movieRightHandle);
        if (answer < 0) {
            IgnoreDebugText("Failed to get th2 (0x%8.8X)\n", answer);
            return 0;
        }
    }
    answer = ((Com13_1 *)movieStream)->m13((int)&movieFilterGraph);
    if (answer < 0) {
        IgnoreDebugText("Failed to get FilterGraph (0x%8.8X)\n", answer);
        return 0;
    }
    answer = ((Com0_2 *)movieFilterGraph)->m0((int)mediaSeekingInterfaceId, (int)&movieSeeking);
    if (answer < 0) {
        IgnoreDebugText("Failed to get MediaSeeking(0x%8.8X)\n", answer);
        if (movieFilterGraph) {
            ((Com2_0 *)movieFilterGraph)->m2();
            movieFilterGraph = 0;
        }
        return 0;
    }
    answer = ((Com9_1 *)movieSeeking)->m9((int)timeFormatFrameId);
    if (answer < 0) {
        IgnoreDebugText("Failed to set time format (0x%8.8X)\n", answer);
        if (movieSeeking) {
            ((Com2_0 *)movieSeeking)->m2();
            movieSeeking = 0;
        }
        if (movieFilterGraph) {
            ((Com2_0 *)movieFilterGraph)->m2();
            movieFilterGraph = 0;
        }
        return 0;
    }
    movieOpened = 1;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Stops the movie and frees all it used.
 * HOW: Stops it first, then releases textures, surfaces, the place in the movie, the frame
 *      object and the streams. Nothing happens when no movie is open.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00417841 ff7 CloseMovie */
void CloseMovie(void)
{
    if (movieSample) {
        movieOpened = 0;
        StopMovie();
        if (movieUsesTextures) {
            if (movieLeftLoadTexture) {
                ((Com2_0 *)movieLeftLoadTexture)->m2();
                movieLeftLoadTexture = 0;
            }
            if (movieRightLoadTexture) {
                ((Com2_0 *)movieRightLoadTexture)->m2();
                movieRightLoadTexture = 0;
            }
            if (movieLeftTexture) {
                ((Com2_0 *)movieLeftTexture)->m2();
                movieLeftTexture = 0;
            }
            if (movieRightTexture) {
                ((Com2_0 *)movieRightTexture)->m2();
                movieRightTexture = 0;
            }
            if (movieLeftLoadSurface) {
                ((Com2_0 *)movieLeftLoadSurface)->m2();
                movieLeftLoadSurface = 0;
            }
            if (movieRightLoadSurface) {
                ((Com2_0 *)movieRightLoadSurface)->m2();
                movieRightLoadSurface = 0;
            }
            if (movieLeftSurface) {
                ((Com2_0 *)movieLeftSurface)->m2();
                movieLeftSurface = 0;
            }
            if (movieRightSurface) {
                ((Com2_0 *)movieRightSurface)->m2();
                movieRightSurface = 0;
            }
            movieLeftLoadTexture = 0;
            movieRightLoadTexture = 0;
            movieLeftTexture = 0;
            movieRightTexture = 0;
            movieLeftLoadSurface = 0;
            movieRightLoadSurface = 0;
            movieLeftSurface = 0;
            movieLeftSurface = 0;
        }
        if (movieFilterGraph) {
            ((Com2_0 *)movieFilterGraph)->m2();
            movieFilterGraph = 0;
        }
        if (movieSeeking) {
            ((Com2_0 *)movieSeeking)->m2();
            movieSeeking = 0;
        }
        movieFilterGraph = 0;
        movieSeeking = 0;
        if (movieSample) {
            ((Com2_0 *)movieSample)->m2();
            movieSample = 0;
        }
        if (movieSurface) {
            ((Com2_0 *)movieSurface)->m2();
            movieSurface = 0;
        }
        if (movieStream) {
            ((Com2_0 *)movieStream)->m2();
            movieStream = 0;
        }
        movieSample = 0;
        movieSurface = 0;
        movieStream = 0;
        if (movieVideoStream) {
            ((Com2_0 *)movieVideoStream)->m2();
            movieVideoStream = 0;
        }
        if (movieDrawStream) {
            ((Com2_0 *)movieDrawStream)->m2();
            movieDrawStream = 0;
        }
        movieVideoStream = 0;
        movieDrawStream = 0;
    }
}

/* WHAT IT DOES: Brings back the movie's surface when it was lost.
 * HOW: Asks the surface whether it was lost and restores it.
 * Entry: nothing.
 * Exit: returns 1, or 0 when it could not be restored. */
/* @implements 0x00417B21 ff7 RestoreMovieSurface */
int RestoreMovieSurface(void)
{
    int result;

    result = 0;
    if (movieSurface && (((Com24_0 *)movieSurface)->m24() == -0x7789fe3e && (result = ((Com27_0 *)movieSurface)->m27()) < 0)) {
        IgnoreDebugText("Failed to restore movie surface (0x%8.8X)\n", result);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Starts the opened movie.
 * HOW: Sets the stream running, asks for the first frame and waits up to two seconds for it.
 *      When the movie runs already or none is open, nothing is done.
 * Entry: nothing.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00417B85 ff7 StartMovie */
int StartMovie(void)
{
    int theUnusedFirst;
    int unusedSecond;
    int resultWord;
    GraphicsState *state;
    int *device;

    theUnusedFirst = 0;
    unusedSecond = 0;
    resultWord = 0;
    device = 0;
    state = GetGraphicsState();
    device = state->d3dDevice2;
    if (!isMovieRunning && movieSample) {
        resultWord = ((Com7_1 *)movieStream)->m7(1);
        if (resultWord < 0) {
            IgnoreDebugText("Failed to start movie (0x%8.8X)\n", resultWord);
            return 0;
        }
        isMovieRunning = 1;
        resultWord = ((Com6_4 *)movieSample)->m6(0, 0, 0, 0);
        if (resultWord < 0) {
            IgnoreDebugText("AMStart: Failed to update movie sample (0x%8.8X)\n", resultWord);
            return 0;
        }
        resultWord = ((Com7_2 *)movieSample)->m7(2, 0x7d0);
        if (resultWord < 0) {
            IgnoreDebugText("AMStart: Failed to update first sample (0x%8.8X)\n", resultWord);
            return 0;
        }
    }
    return 1;
}

/* WHAT IT DOES: Stops the running movie.
 * HOW: Waits up to a tenth of a second for the frame that was asked for, then stops the stream.
 * Entry: nothing.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00417C87 ff7 StopMovie */
int StopMovie(void)
{
    int curResult;
    GraphicsState *state;
    int *device;

    curResult = 0;
    if (isMovieRunning) {
        state = GetGraphicsState();
        curResult = ((Com7_2 *)movieSample)->m7(2, 100);
        curResult = ((Com7_1 *)movieStream)->m7(0);
        if (curResult < 0) {
            IgnoreDebugText("Failed to stop movie (0x%8.8X)\n", curResult);
            return 0;
        }
        isMovieRunning = 0;
        movieEnded = 0;
        device = state->d3dDevice2;
    }
    return 1;
}

/* WHAT IT DOES: Draws the current frame of the movie on the picture of the software driver and
 *      asks for the next one.
 * HOW: Waits up to 10 ms for the frame, reads the size of the picture and copies it in one of
 *      three ways: at twice its size, at 160,120, or at the upper left corner. At the end of
 *      the movie it starts again or is marked as ended. The next frame is asked for with other
 *      flags if the movie is one of the listed ones, more than 50 frames are over and the game
 *      runs with less than 15 frames in a second. Each empty if (0) is a test the compiler left
 *      out: no code of it is left, only a gap in the order the registers are used.
 * Entry: one value that is not used.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00417D17 ff7 DrawMovieFrameInSoftware */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int DrawMovieFrameInSoftware(int unusedSurface)
{
    int framePlace[2];
    int topEdgeNow;
    int surfaceFormat[2];
    int linesHighHere;
    int pixelsWide;
    int theFramePitch;
    int ownNotUsed[4];
    int framePixelsKept;
    int spareUsed[8];
    int onePixelFormatSize;
    int notUsed[8];
    int myFrameHeight;
    int frameWidthKept;
    int picturePitchHeld;
    int picturePixels;
    int attempt;
    int answer;
    GraphicsState *ownState;
    int frameReady;

    frameReady = 1;
    answer = 0;
    ownState = GetGraphicsState();
    GetSoftwarePicture((SoftwarePictureInfo *)&picturePitchHeld, ownState);
    answer = ((Com7_2 *)movieSample)->m7(3, 10);
    if (answer == 0x40003) {
        if (movieRepeats) {
            ((Com10_2 *)movieStream)->m10(0, 0);
        } else {
            movieEnded = 1;
        }
    }
    if (answer == 0x40001) {
        IgnoreDebugText("Waiting for frame to update...\n");
        frameReady = 0;
    }
    if (answer < 0) {
        IgnoreDebugText("Error waiting for sample update (0x%8.8X)\n", answer);
        return 0;
    }
    if (answer >= 0) {
        myFrameHeight = movieHeight;
        frameWidthKept = movieWidth;
        memset(surfaceFormat, 0, 108);
        surfaceFormat[0] = 108;
        surfaceFormat[0] = 108;
        onePixelFormatSize = 32;
        do {
            answer = ((Com25_4 *)movieSurface)->m25(0, (int)surfaceFormat, 1, 0);
            if (answer < 0) {
                IgnoreDebugText("amsurf is busy\n", answer);
            }
        } while (answer == -0x7789fe52);
        myFrameHeight = linesHighHere;
        frameWidthKept = pixelsWide;
        if (movieSizeMode == 2) {
            CopyPixelRectDoubled(frameWidthKept, myFrameHeight, 0, 0, theFramePitch, framePixelsKept, 0, 0, picturePitchHeld, picturePixels);
        } else if (movieSizeMode == 1) {
            topEdgeNow = (480 - myFrameHeight) / 2;
            CopyPixelRect(frameWidthKept, myFrameHeight, 0, 0, theFramePitch, framePixelsKept, 160, 120, picturePitchHeld, picturePixels);
        } else if (!movieSizeMode) {
            CopyPixelRect(frameWidthKept, myFrameHeight, 0, 0, theFramePitch, framePixelsKept, 0, 0, picturePitchHeld, picturePixels);
        }
        answer = ((Com32_1 *)movieSurface)->m32(framePixelsKept);
    }
    if (frameReady) {
        if (0) {
            answer = ((Com12_1 *)movieSeeking)->m12((int)framePlace);
            answer = ((Com14_4 *)movieSeeking)->m14((int)framePlace, 1, 0, 0);
        }
        attempt = 0;
        if (attempt < 10) {
            if (0) {
                /* left out by the compiler */
            }
            if (ownState->framesPerSecond < 15.0 && (GetMovieFrameNumber() > 50 && movieMaySkip)) {
                answer = ((Com6_4 *)movieSample)->m6(3, 0, 0, 0);
            } else {
                answer = ((Com6_4 *)movieSample)->m6(0, 0, 0, 0);
            }
            if (answer < 0) {
                IgnoreDebugText("AMBlt: Failed to update movie sample (0x%8.8X): %d\n", answer, attempt);
                return 0;
            }
        }
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws the current frame of the movie on a surface and asks for the next one.
 * HOW: With the software driver another routine does all the work. Otherwise it waits up to 10
 *      ms for the frame, which is copied straight to the surface, or cut into two textures of
 *      256 and 64 columns and drawn as two strips. At the end of the movie it starts again or
 *      is marked as ended. The next frame is asked for with other flags if the movie is one of
 *      the listed ones, more than 25 frames are over and the game runs with less than 15 frames
 *      in a second. Each empty if (0) is a test the compiler left out: no code of it is left,
 *      only a gap in the order the registers are used.
 * Entry: the surface.
 * Exit: returns 1, or 0 on an error, when no movie runs and with the software driver. */
/* @implements 0x0041800E ff7 DrawMovieFrame */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int DrawMovieFrame(int *targetSurface)
{
    int framePlace[2];
    int textureFormat[4];
    int myTexturePitch;
    int spareUsed[4];
    int theStripPixels;
    int notUsed[17];
    int writeTo;
    int surfaceFormat[2];
    int lockedHeight;
    int unusedValue;
    int oneLineBytes;
    int thisUnused[4];
    int framePixelsWord;
    int unused[17];
    int source;
    int thisLine;
    int theFrameHeight;
    int attempt;
    int answer;
    GraphicsState *ownState;
    int *device;
    int frameReady;

    frameReady = 1;
    answer = 0;
    movieEnded = 0;
    if (!isMovieRunning || !movieSample) {
        return 0;
    }
    ownState = GetGraphicsState();
    if (ownState->driverKind == 1) {
        DrawMovieFrameInSoftware((int)targetSurface);
        return 0;
    }
    answer = ((Com7_2 *)movieSample)->m7(3, 10);
    if (answer == 0x40003) {
        if (movieRepeats) {
            ((Com10_2 *)movieStream)->m10(0, 0);
        } else {
            movieEnded = 1;
        }
    }
    if (answer == 0x40001) {
        IgnoreDebugText("Waiting for frame to update...\n");
        frameReady = 0;
    }
    if (answer < 0) {
        IgnoreDebugText("Error waiting for sample update (0x%8.8X)\n", answer);
        return 0;
    }
    if (answer >= 0) {
        if (!movieUsesTextures && movieCanStretch) {
            ((Com5_5 *)targetSurface)->m5((int)&movieTargetLeft, (int)movieSurface, 0, 0x1000000, 0);
        } else if (movieUsesTextures) {
            if (frameReady) {
                surfaceFormat[0] = 108;
                textureFormat[0] = 108;
                do {
                    answer = ((Com25_4 *)movieSurface)->m25(0, (int)surfaceFormat, 1, 0);
                    if (answer < 0) {
                        IgnoreDebugText("amsurf is busy\n", answer);
                    }
                } while (answer == -0x7789fe52);
                if (answer < 0) {
                    IgnoreDebugText("Failed to lock amsurf (0x%8.8X)\n", answer);
                    return 0;
                }
                answer = ((Com25_4 *)movieLeftLoadSurface)->m25(0, (int)textureFormat, 1, 0);
                if (answer < 0) {
                    IgnoreDebugText("Failed to lock sts1 (0x%8.8X)\n", answer);
                    return 0;
                }
                theFrameHeight = lockedHeight;
                source = framePixelsWord;
                writeTo = theStripPixels;
                for (thisLine = 0; thisLine < theFrameHeight; thisLine++) {
                    memcpy((void *)writeTo, (const void *)source, 512);
                    source += oneLineBytes;
                    writeTo += myTexturePitch;
                }
                answer = ((Com32_1 *)movieLeftLoadSurface)->m32(theStripPixels);
                if (answer < 0) {
                    IgnoreDebugText("Failed to unlock sts1 (0x%8.8X)\n", answer);
                    return 0;
                }
                answer = ((Com25_4 *)movieRightLoadSurface)->m25(0, (int)textureFormat, 1, 0);
                if (answer < 0) {
                    IgnoreDebugText("Failed to lock sts2 (0x%8.8X)\n", answer);
                    return 0;
                }
                source = framePixelsWord + 512;
                writeTo = theStripPixels;
                for (thisLine = 0; thisLine < theFrameHeight; thisLine++) {
                    memcpy((void *)writeTo, (const void *)source, 128);
                    source += oneLineBytes;
                    writeTo += myTexturePitch;
                }
                answer = ((Com32_1 *)movieRightLoadSurface)->m32(theStripPixels);
                if (answer < 0) {
                    IgnoreDebugText("Failed to unlock sts2 (0x%8.8X)\n", answer);
                    return 0;
                }
                answer = ((Com32_1 *)movieSurface)->m32(framePixelsWord);
                if (answer < 0) {
                    IgnoreDebugText("Failed to unlock amsurf (0x%8.8X)\n", answer);
                    return 0;
                }
            }
            if (frameReady) {
                answer = ((Com5_1 *)movieLeftTexture)->m5((int)movieLeftLoadTexture);
                if (answer < 0) {
                    IgnoreDebugText("Failed to load vt1 (0x%8.8X)\n", answer);
                    return 0;
                }
                answer = ((Com5_1 *)movieRightTexture)->m5((int)movieRightLoadTexture);
                if (answer < 0) {
                    IgnoreDebugText("Failed to load vt2 (0x%8.8X)\n", answer);
                    return 0;
                }
            }
            device = ownState->d3dDevice2;
            SetRenderFeature(21, 0, ownState);
            SetRenderFeature(2, 0, ownState);
            ((Com23_2 *)device)->m23(1, movieLeftHandle);
            answer = CheckDirectXResult(((Com29_5 *)device)->m29(6, 3, (int)movieLeftCorners, 4, 0), "C:\\lib\\src\\movie\\movie.cpp", 0x7bf);
            if (answer == -0x7789fd1d) {
                IgnoreDebugText("AMBlt: Invalid ramp texture.\n");
            }
            if (answer == -0x7ff8ffa9) {
                IgnoreDebugText("AMBlt: Invalid params.\n");
            }
            if (answer < 0) {
                IgnoreDebugText("AMBlt: DrawPrimitive failed (0x%8.8X)\n", answer);
            }
            ((Com23_2 *)device)->m23(1, movieRightHandle);
            answer = ((Com29_5 *)device)->m29(6, 3, (int)movieRightCorners, 4, 0);
            if (answer == -0x7789fd1d) {
                IgnoreDebugText("AMBlt: Invalid ramp texture.\n");
            }
            if (answer == -0x7ff8ffa9) {
                IgnoreDebugText("AMBlt: Invalid params.\n");
            }
            if (answer < 0) {
                IgnoreDebugText("AMBlt: DrawPrimitive failed (0x%8.8X)\n", answer);
            }
            SetRenderFeature(21, 1, ownState);
        } else {
            ((Com7_5 *)targetSurface)->m7(movieTargetLeft, (int)movieTargetTop, (int)movieSurface, 0, 16);
        }
    }
    if (frameReady) {
        if (0) {
            answer = ((Com12_1 *)movieSeeking)->m12((int)framePlace);
            answer = ((Com14_4 *)movieSeeking)->m14((int)framePlace, 1, 0, 0);
        }
        attempt = 0;
        if (attempt < 10) {
            if (0) {
                /* left out by the compiler */
            }
            if (ownState->framesPerSecond < 15.0 && (GetMovieFrameNumber() > 25 && movieMaySkip)) {
                answer = ((Com6_4 *)movieSample)->m6(3, 0, 0, 0);
            } else {
                answer = ((Com6_4 *)movieSample)->m6(0, 0, 0, 0);
            }
            if (answer < 0) {
                IgnoreDebugText("AMBlt: Failed to update movie sample (0x%8.8X): %d\n", answer, attempt);
                return 0;
            }
        }
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Asks the open movie what it can do, but does nothing with the answer.
 * HOW: Gets the plain stream interface, reads its flags and its kind and lets go of it.
 * Entry: path of the movie, which is not used; the stream.
 * Exit: returns 1, or 0 when there is no such interface. */
/* @implements 0x0041866F ff7 CheckMovieStream */
int CheckMovieStream(int unusedPath, int *openedStream)
{
    int curResult;
    int streamKind;
    int *plainStream;
    int streamFlags;

    curResult = 0;
    curResult = ((Com0_2 *)openedStream)->m0((int)multiMediaStreamInterfaceId, (int)&plainStream);
    if (curResult < 0) {
        return 0;
    }
    ((Com3_2 *)plainStream)->m3((int)&streamFlags, (int)&streamKind);
    if (plainStream) {
        ((Com2_0 *)plainStream)->m2();
        plainStream = 0;
    }
    return 1;
}

/* WHAT IT DOES: Returns the frame the movie is at.
 * HOW: Asks for the place in the movie, which counts in frames. When that fails, the objects
 *      for it are let go.
 * Entry: nothing.
 * Exit: returns the number, 0 when no movie runs or on an error. */
/* @implements 0x004186D3 ff7 GetMovieFrameNumber */
int GetMovieFrameNumber(void)
{
    int curResult;
    int frameNumber;
    int frameNumberHigh;

    frameNumber = 0;
    frameNumberHigh = 0;
    curResult = 0;
    if (!isMovieRunning || !movieSample) {
        return frameNumber;
    }
    curResult = ((Com12_1 *)movieSeeking)->m12((int)&frameNumber);
    if (curResult < 0) {
        if (movieSeeking) {
            ((Com2_0 *)movieSeeking)->m2();
            movieSeeking = 0;
        }
        if (movieFilterGraph) {
            ((Com2_0 *)movieFilterGraph)->m2();
            movieFilterGraph = 0;
        }
        return 0;
    }
    return frameNumber;
}

/* WHAT IT DOES: Tells whether no movie is running.
 * HOW: Looks at the mark of the player.
 * Entry: nothing.
 * Exit: returns 1 when none is running, else 0. */
/* @implements 0x00418776 ff7 IsMovieStopped */
int IsMovieStopped(void)
{
    return !isMovieRunning;
}

/* WHAT IT DOES: Tells whether the movie has come to its end.
 * HOW: Returns the mark that the drawing of a frame sets.
 * Entry: nothing.
 * Exit: returns 1 at the end, else 0. */
/* @implements 0x00418787 ff7 IsMovieFinished */
int IsMovieFinished(void)
{
    return movieEnded;
}

/* WHAT IT DOES: Tells whether a movie is open.
 * HOW: Returns the mark of the player.
 * Entry: nothing.
 * Exit: returns 1 when one is open, else 0. */
/* @implements 0x00418791 ff7 IsMovieOpen */
int IsMovieOpen(void)
{
    return movieOpened;
}

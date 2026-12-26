#include "game.h"

/* WHAT IT DOES: Prints the size, memory and colours of a surface as debug messages.
 * HOW: Asks the surface for its description and prints the parts that are marked as set. The
 *      message routine does nothing in this version, so nothing is seen.
 * Entry: a name for the surface, the surface.
 * Exit: nothing. */
/* @implements 0x004187A0 ff7 LogMovieSurface */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LogMovieSurface(char *surfaceName, int *surfaceArg)
{
    int result;

    result = 0;
    memset(&loggedSurface, 0, 108);
    loggedSurface = 108;
    result = ((Com22_1 *)surfaceArg)->m22((int)&loggedSurface);
    if (result < 0) {
        IgnoreDebugText("Failed to get surface description\n");
    }
    IgnoreDebugText("Surface (%s: 0x%8.8X) format: \n", (int)surfaceName, (int)surfaceArg);
    if (loggedSurfaceCaps & 0x800) {
        IgnoreDebugText("    Surface in system memory\n");
    } else if (loggedSurfaceCaps & 0x4000) {
        IgnoreDebugText("    Surface in video memory\n");
    }
    IgnoreDebugText("    dwFlags: %u\n", loggedSurfaceFlags);
    if (loggedSurfaceFlags & 4) {
        IgnoreDebugText("    dwWidth: %u\n", loggedSurfaceWidth);
    }
    if (loggedSurfaceFlags & 2) {
        IgnoreDebugText("    dwHeight: %u\n", loggedSurfaceHeight);
    }
    if (loggedSurfaceFlags & 8) {
        IgnoreDebugText(surfacePitchFormat, loggedSurfacePitch);
    }
    if (loggedSurfaceFlags & 0x20) {
        IgnoreDebugText("    dwBackBufferCount: %u\n", loggedBackBufferCount);
    }
    if (loggedSurfaceFlags & 0x1000 && loggedPixelFlags & 0x40) {
        IgnoreDebugText("    dwRGBBitCount: %u\n", loggedPixelBits);
        IgnoreDebugText("    dwRBitMask: %u\n", loggedRedMask);
        IgnoreDebugText("    dwGBitMask: %u\n", loggedGreenMask);
        IgnoreDebugText("    dwBBitMask: %u\n", loggedBlueMask);
    }
    IgnoreDebugText(surfaceCapsFormat, loggedSurfaceCaps);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes DirectDraw objects for a movie with a full screen of its own.
 * HOW: Tries the driver of a 3Dfx card first and takes the default driver when there is none.
 *      Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00418953 ff7 CreateMovieDirectDraw */
int CreateMovieDirectDraw(void)
{
    int result;

    result = 0;
    result = CoCreateInstance((int)directDrawClassId, 0, 7, (int)directDraw2InterfaceId, (int)&movieDirectDraw2);
    if (result < 0) {
        IgnoreDebugText("Failed to create DirectDraw object (0x%8.8X)\n", result);
        return 0;
    }
    if (((Com18_1 *)movieDirectDraw2)->m18((int)movie3dfxDriverId) < 0) {
        result = ((Com18_1 *)movieDirectDraw2)->m18(0);
    } else {
        movieUses3dfx = 1;
        IgnoreDebugText("Using 3Dfx...\n");
    }
    if (result < 0) {
        IgnoreDebugText("Failed to initialize DirectDraw object (0x%8.8X)\n", result);
        if (movieDirectDraw2) {
            ((Com2_0 *)movieDirectDraw2)->m2();
            movieDirectDraw2 = 0;
        }
        return 0;
    }
    result = ((Com0_2 *)movieDirectDraw2)->m0((int)directDrawInterfaceId, (int)&movieDirectDraw);
    if (result < 0) {
        IgnoreDebugText("Failed to get IDirectDraw (0x%8.8X)\n", result);
        if (movieDirectDraw2) {
            ((Com2_0 *)movieDirectDraw2)->m2();
            movieDirectDraw2 = 0;
        }
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Switches to the full screen for a movie of its own and makes its two surfaces.
 * HOW: Takes the screen for the program, sets the mode to 640 by 480 with 16 bits, makes a
 *      front surface in video memory with one back buffer, clears both and reads the abilities
 *      of the driver. When a step before the last fails, the window goes back to normal.
 *      Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00418A87 ff7 CreateMovieScreen */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int CreateMovieScreen(void)
{
    int resultKept;
    int surfaceSize;
    int surfaceFlags;
    int thisUnused[3];
    int backBuffers;
    int unused[20];
    int thisSurfaceKind;

    resultKept = 0;
    resultKept = ((Com20_2 *)movieDirectDraw2)->m20(movieWindow, 17);
    if (resultKept < 0) {
        IgnoreDebugText("Failed to set cooperative level for fullscreen (0x%8.8X)\n", resultKept);
        return 0;
    }
    resultKept = ((Com21_5 *)movieDirectDraw2)->m21(movieScreenWidth, movieScreenHeight, movieScreenBits, 0, 0);
    if (resultKept < 0) {
        ((Com20_2 *)movieDirectDraw2)->m20(movieWindow, 8);
        IgnoreDebugText("Failed to set display mode (0x%8.8X)\n", resultKept);
        return 0;
    }
    IgnoreDebugText("Set display mode to %ux%ux%u\n", movieScreenWidth, movieScreenHeight, movieScreenBits);
    memset(&surfaceSize, 0, 108);
    surfaceSize = 108;
    surfaceFlags = 33;
    thisSurfaceKind = 0x4218;
    thisSurfaceKind |= 0x2000;
    backBuffers = 1;
    resultKept = ((Com6_3 *)movieDirectDraw2)->m6((int)&surfaceSize, (int)&movieFrontSurface, 0);
    if (resultKept < 0) {
        ((Com20_2 *)movieDirectDraw2)->m20(movieWindow, 8);
        IgnoreDebugText("Failed to create primary surface (0x%8.8X)\n", resultKept);
        return 0;
    }
    LogMovieSurface("Primary", movieFrontSurface);
    movieBackBufferCaps = 4;
    resultKept = ((Com12_2 *)movieFrontSurface)->m12((int)&movieBackBufferCaps, (int)&movieBackSurface);
    if (resultKept < 0) {
        ((Com20_2 *)movieDirectDraw2)->m20(movieWindow, 8);
        IgnoreDebugText("Failed to get back buffer (0x%8.8X)\n", resultKept);
        return 0;
    }
    LogMovieSurface("Back", movieBackSurface);
    ClearMovieSurface(movieFrontSurface);
    ClearMovieSurface(movieBackSurface);
    memset(&movieDriverCaps, 0, 364);
    movieDriverCaps = 364;
    *(Block364 *)movieEmulationCaps = *(Block364 *)&movieDriverCaps;
    resultKept = ((Com11_2 *)movieDirectDraw2)->m11((int)&movieDriverCaps, (int)movieEmulationCaps);
    if (resultKept < 0) {
        IgnoreDebugText("Failed to get DirectDraw caps (0x%8.8X)\n", resultKept);
        ReleaseMovieDirectDraw();
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Leaves the full screen of a movie and lets go of its front surface.
 * HOW: Sets the window back to normal. The pointer to the back buffer stays. Nothing in the
 *      program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00418CF4 ff7 CloseMovieScreen */
void CloseMovieScreen(void)
{
    if (movieDirectDraw2) {
        ((Com20_2 *)movieDirectDraw2)->m20(movieWindow, 8);
        if (movieFrontSurface) {
            ((Com2_0 *)movieFrontSurface)->m2();
            movieFrontSurface = 0;
        }
    }
}

/* WHAT IT DOES: Lets go of the DirectDraw objects of a movie's own full screen.
 * HOW: Releases both interfaces and clears the pointers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00418D3F ff7 ReleaseMovieDirectDraw */
void ReleaseMovieDirectDraw(void)
{
    if (movieDirectDraw) {
        ((Com2_0 *)movieDirectDraw)->m2();
        movieDirectDraw = 0;
    }
    if (movieDirectDraw2) {
        ((Com2_0 *)movieDirectDraw2)->m2();
        movieDirectDraw2 = 0;
    }
}

/* WHAT IT DOES: Brings back the front surface of a movie's own full screen when it was lost.
 * HOW: Asks the surface whether it was lost and restores it. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 1, or 0 when it could not be restored. */
/* @implements 0x00418D8C ff7 RestoreMovieScreen */
int RestoreMovieScreen(void)
{
    int result;

    result = 0;
    if (movieFrontSurface && (((Com24_0 *)movieFrontSurface)->m24() == -0x7789fe3e && (result = ((Com27_0 *)movieFrontSurface)->m27()) < 0)) {
        IgnoreDebugText("Failed to restore primary surface (0x%8.8X)\n", result);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Shows the finished picture of a movie's own full screen.
 * HOW: Changes front and back surface and waits until that is done. Nothing in the program
 *      calls it.
 * Entry: nothing.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00418DF0 ff7 FlipMovieScreen */
int FlipMovieScreen(void)
{
    int result;

    result = 0;
    result = ((Com11_2 *)movieFrontSurface)->m11(0, 1);
    if (result < 0) {
        IgnoreDebugText("Failed to flip screen buffers (0x%8.8X)\n", result);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Fills a surface with black.
 * HOW: Uses the driver's fill with the colour 0 and waits for it.
 * Entry: the surface.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00418E37 ff7 ClearMovieSurface */
int ClearMovieSurface(int *surface)
{
    int curResult;
    int fillEffects[20];
    int theFillColour;
    int unused[4];

    curResult = 0;
    fillEffects[0] = 100;
    theFillColour = 0;
    curResult = ((Com5_5 *)surface)->m5(0, 0, 0, 0x1000400, (int)fillEffects);
    if (curResult < 0) {
        IgnoreDebugText("Failed to clear screen (0x%8.8X)\n", curResult);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Makes the Direct3D objects for a movie with a full screen of its own.
 * HOW: Asks for the hardware device and takes the software one when there is none. Makes a
 *      viewport of the size of the screen, adds it to the device and makes it the current one.
 *      The answer of the step that sets the size is not kept, so its error test looks at the
 *      step before. When a step fails, what was made before is let go. Nothing in the program
 *      calls it.
 * Entry: nothing.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00418E94 ff7 CreateMovieDirect3d */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int CreateMovieDirect3d(void)
{
    int viewportSizeNow;
    int viewLeft;
    int viewTop;
    int curViewWidth;
    int curViewHeight;
    int clipLeft;
    int clipTop;
    float clipWide;
    float clipHigh;
    int thisNearDepth;
    int farDepth;
    int result;

    result = 0;
    result = ((Com0_2 *)movieDirectDraw2)->m0((int)direct3D2InterfaceId, (int)&movieDirect3d);
    if (result < 0) {
        IgnoreDebugText("Failed to get IDirect3D (0x%8.8X)\n", result);
        return 0;
    }
    result = ((Com8_3 *)movieDirect3d)->m8((int)halDeviceId, (int)movieBackSurface, (int)&movieDirect3dDevice);
    if (result < 0 && (result = ((Com8_3 *)movieDirect3d)->m8((int)rgbDeviceId, (int)movieBackSurface, (int)&movieDirect3dDevice)) < 0) {
        if (movieDirect3d) {
            ((Com2_0 *)movieDirect3d)->m2();
            movieDirect3d = 0;
        }
        IgnoreDebugText("Failed to create Direct3D device (0x%8.8X)\n", result);
        return 0;
    }
    result = ((Com6_2 *)movieDirect3d)->m6((int)&movieViewport, 0);
    if (result < 0) {
        if (movieDirect3dDevice) {
            ((Com2_0 *)movieDirect3dDevice)->m2();
            movieDirect3dDevice = 0;
        }
        if (movieDirect3d) {
            ((Com2_0 *)movieDirect3d)->m2();
            movieDirect3d = 0;
        }
        IgnoreDebugText("Failed to create Direct3D viewport (0x%8.8X)\n", result);
        return 0;
    }
    result = ((Com6_1 *)movieDirect3dDevice)->m6((int)movieViewport);
    if (result < 0) {
        if (movieViewport) {
            ((Com2_0 *)movieViewport)->m2();
            movieViewport = 0;
        }
        if (movieDirect3dDevice) {
            ((Com2_0 *)movieDirect3dDevice)->m2();
            movieDirect3dDevice = 0;
        }
        if (movieDirect3d) {
            ((Com2_0 *)movieDirect3d)->m2();
            movieDirect3d = 0;
        }
        IgnoreDebugText("Failed to add Direct3D viewport to device (0x%8.8X)\n", result);
        return 0;
    }
    memset(&viewportSizeNow, 0, 44);
    viewportSizeNow = 44;
    viewportSizeNow = 44;
    viewLeft = 0;
    viewTop = 0;
    curViewWidth = movieScreenWidth;
    curViewHeight = movieScreenHeight;
    clipLeft = 0;
    clipTop = 0;
    clipWide = (float)movieScreenWidth;
    clipHigh = (float)movieScreenHeight;
    thisNearDepth = 0;
    farDepth = 0x3f800000;
    ((Com17_1 *)movieViewport)->m17((int)&viewportSizeNow);
    if (result < 0) {
        if (movieViewport) {
            ((Com2_0 *)movieViewport)->m2();
            movieViewport = 0;
        }
        if (movieDirect3dDevice) {
            ((Com2_0 *)movieDirect3dDevice)->m2();
            movieDirect3dDevice = 0;
        }
        if (movieDirect3d) {
            ((Com2_0 *)movieDirect3d)->m2();
            movieDirect3d = 0;
        }
        IgnoreDebugText("Failed to set viewport data (0x%8.8X)\n", result);
        return 0;
    }
    result = ((Com13_1 *)movieDirect3dDevice)->m13((int)movieViewport);
    if (result < 0) {
        if (movieViewport) {
            ((Com2_0 *)movieViewport)->m2();
            movieViewport = 0;
        }
        if (movieDirect3dDevice) {
            ((Com2_0 *)movieDirect3dDevice)->m2();
            movieDirect3dDevice = 0;
        }
        if (movieDirect3d) {
            ((Com2_0 *)movieDirect3d)->m2();
            movieDirect3d = 0;
        }
        IgnoreDebugText("Failed to set device current viewport (0x%8.8X)\n", result);
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lets go of the Direct3D objects of a movie's own full screen.
 * HOW: Releases viewport, device and interface and clears the pointers. Nothing in the program
 *      calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00419255 ff7 ReleaseMovieDirect3d */
void ReleaseMovieDirect3d(void)
{
    if (movieViewport) {
        ((Com2_0 *)movieViewport)->m2();
        movieViewport = 0;
    }
    if (movieDirect3dDevice) {
        ((Com2_0 *)movieDirect3dDevice)->m2();
        movieDirect3dDevice = 0;
    }
    if (movieDirect3d) {
        ((Com2_0 *)movieDirect3d)->m2();
        movieDirect3d = 0;
    }
}

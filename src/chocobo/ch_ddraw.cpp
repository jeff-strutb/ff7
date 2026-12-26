#include "game.h"

/* WHAT IT DOES: Keeps the DirectDraw object and the two surfaces for the race.
 * HOW: Copies them out of the graphics record.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0076F6A0 ff7 KeepRaceSurfaces */
void KeepRaceSurfaces(GraphicsState *graphics)
{
    raceDirectDraw = graphics->directDraw;
    raceFrontSurface = graphics->frontSurface;
    raceBackSurface = graphics->backSurface;
}

/* WHAT IT DOES: Opens the graphics for a race that runs by itself.
 * HOW: Keeps the surfaces when the opening went well.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x0076F6CB ff7 OpenRaceGraphics */
int OpenRaceGraphics(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (OpenGraphics(graphics)) {
        KeepRaceSurfaces(graphics);
    }
    return 1;
}

/* WHAT IT DOES: Closes the graphics of a race that runs by itself.
 * HOW: Does nothing when there is no DirectDraw object; forgets it and the surface that is
 *      shown.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076F6FC ff7 CloseRaceGraphics */
void CloseRaceGraphics(void)
{
    GraphicsState *graphics;

    if (raceDirectDraw) {
        graphics = GetGraphicsState();
        CloseGraphics(graphics);
        raceDirectDraw = 0;
        raceFrontSurface = 0;
    }
}

/* WHAT IT DOES: Finds out how a point of the screen is put together.
 * HOW: Looks at the numbers of bits in the graphics record: 5, 6 and 5 give 0, all else counts
 *      as 5, 5 and 5. Keeps the three values for red, green and blue too.
 * Entry: the graphics record.
 * Exit: always 1. */
/* @implements 0x0076F735 ff7 ReadScreenPixelLayout */
int ReadScreenPixelLayout(GraphicsState *graphics)
{
    ScreenPixelLayout *layout;

    layout = (ScreenPixelLayout *)((int)graphics + 0x79c);
    if (layout->redBits == 5 && (layout->greenBits == 6 && layout->blueBits == 5)) {
        raceScreen555 = 0;
    } else {
        raceScreen555 = 1;
    }
    raceRedShift = layout->redShift;
    raceGreenShift = layout->greenShift;
    raceBlueShift = layout->blueShift;
    return 1;
}

/* WHAT IT DOES: Shows the finished picture.
 * HOW: Hands the graphics record to the routine that flips the screen.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x0076F7A1 ff7 FlipRaceScreen */
int FlipRaceScreen(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    FlipScreen(graphics);
    return 1;
}

/* WHAT IT DOES: Locks a DirectDraw surface so that its points can be written.
 * HOW: Fills the size of the surface description and waits until the surface is free.
 * Entry: the surface and places for the address of its points and the bytes of a line.
 * Exit: 1 when it is locked, else 0. */
/* @implements 0x0076F7C2 ff7 LockRaceSurface */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LockRaceSurface(int *surface, int *pixelsOut, int *pitchOut)
{
    int description[4];
    int curLinePitch;
    int spare[4];
    int surfacePixels;
    int unused[17];
    int result;

    memset(description, 0, 108);
    description[0] = 108;
    result = ((Com25_4 *)surface)->m25(0, (int)description, 1, 0);
    if (result) {
        return 0;
    }
    *pixelsOut = surfacePixels;
    *pitchOut = curLinePitch;
    return !result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Unlocks a DirectDraw surface.
 * HOW: Calls the surface with no address.
 * Entry: the surface.
 * Exit: always 1. */
/* @implements 0x0076F81D ff7 UnlockRaceSurface */
int UnlockRaceSurface(int *surface)
{
    ((Com32_1 *)surface)->m32(0);
    return 1;
}

/* WHAT IT DOES: Copies a part of one surface to another, stretched when the sizes differ.
 * HOW: Tries again when the surface was lost, without bringing it back, so a surface that stays
 *      lost keeps the loop going. A surface that is still busy counts as done.
 * Entry: the target, the source, the part of the source, the part of the target, the flags and
 *        the settings of the copy.
 * Exit: 1, or 0 on any other error. */
/* @implements 0x0076F838 ff7 CopyRaceSurface */
int CopyRaceSurface(int *targetSurface, int source, int sourcePart, int targetPart, int copyFlags, int copySettings)
{
    int result;
    int *oneTarget;

    while (1) {
        oneTarget = targetSurface;
        result = ((Com5_5 *)oneTarget)->m5(targetPart, source, sourcePart, copyFlags, copySettings);
        switch (result) {
        case 0:
            return 1;
        case -0x7789fe3e:
            break;
        case -0x7789fde4:
            return 1;
        default:
            return 0;
        }
    }
    return 1;
}

/* WHAT IT DOES: Copies a part of one surface to a place on another without changing its size.
 * HOW: Tries again when the surface was lost, without bringing it back. A surface that is still
 *      busy counts as done.
 * Entry: the target, the source, the part of the source, the place on the target and the flags.
 * Exit: 1, or 0 on any other error. */
/* @implements 0x0076F8AF ff7 CopyRaceSurfaceFast */
int CopyRaceSurfaceFast(int *targetSurface, int source, int sourcePart, BlitPlace *place, int copyFlags)
{
    int result;
    int *oneTarget;

    while (1) {
        oneTarget = targetSurface;
        result = ((Com7_5 *)oneTarget)->m7(place->x, place->y, source, sourcePart, copyFlags);
        switch (result) {
        case 0:
            return 1;
        case -0x7789fe3e:
            break;
        case -0x7789fde4:
            return 1;
        default:
            return 0;
        }
    }
    return 1;
}

/* WHAT IT DOES: Sets the one colour of a surface that is not copied.
 * HOW: Gives the colour as both ends of a range.
 * Entry: the surface, the colour and the flags that say which copy it counts for.
 * Exit: nothing. */
/* @implements 0x0076F92B ff7 SetRaceColourKey */
void SetRaceColourKey(int *surface, int colour, int keyFlags)
{
    int lowColour;
    int highColour;

    lowColour = colour;
    highColour = colour;
    ((Com29_2 *)surface)->m29(keyFlags, (int)&lowColour);
}

/* WHAT IT DOES: Makes a surface in the memory of the computer.
 * HOW: Describes a plain surface that is not shown, makes it and sets black as the colour that
 *      is not copied.
 * Entry: width and height.
 * Exit: the surface, or 0. */
/* @implements 0x0076F955 ff7 CreateRaceSurface */
int *CreateRaceSurface(int width, int height)
{
    int *theSurface;
    int surfaceInfo;
    int givenParts;
    int surfaceHeight;
    int mySurfaceWidth;
    int unused[22];
    int surfaceCaps;
    int result;

    surfaceInfo = 108;
    givenParts = 7;
    surfaceCaps = 64;
    surfaceCaps |= 0x800;
    mySurfaceWidth = width;
    surfaceHeight = height;
    result = ((Com6_3 *)raceDirectDraw)->m6((int)&surfaceInfo, (int)&theSurface, 0);
    if (result) {
        return 0;
    }
    SetRaceColourKey(theSurface, 0, 8);
    return theSurface;
}

/* WHAT IT DOES: Takes memory for a picture with two bytes for each point.
 * HOW: Multiplies width and height by two.
 * Entry: width and height.
 * Exit: the memory, or 0. */
/* @implements 0x0076F9C5 ff7 AllocateRacePixels */
MemoryBlock *AllocateRacePixels(int width, int height)
{
    MemoryBlock *pixels;

    pixels = AllocateMemory(width * height * 2, "C:\\FF7\\chocobo\\ch_ddraw.cpp", 228);
    if (!pixels) {
        return 0;
    }
    return pixels;
}

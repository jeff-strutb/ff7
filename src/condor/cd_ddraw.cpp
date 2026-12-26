#include "game.h"

/* WHAT IT DOES: Notes the surfaces of the screen for the fort battle.
 * HOW: Copies the DirectDraw interface, the front and the back surface out of the graphics
 *      record.
 * Entry: the graphics record of the program.
 * Exit: nothing; the three globals are set. */
/* @implements 0x005FA5D0 ff7 TakeCondorSurfaces */
void TakeCondorSurfaces(GraphicsState *graphics)
{
    condorDirectDraw = graphics->directDraw;
    condorFrontSurface = graphics->frontSurface;
    condorBackSurface = graphics->backSurface;
}

/* WHAT IT DOES: Opens the graphics for a fort battle that runs as a program of its own.
 * HOW: Takes over the surfaces when the graphics could be opened. Nothing calls it.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x005FA5FB ff7 OpenCondorGraphics */
int OpenCondorGraphics(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (OpenGraphics(graphics)) {
        TakeCondorSurfaces(graphics);
    }
    return 1;
}

/* WHAT IT DOES: Closes the graphics of a fort battle that runs as a program of its own.
 * HOW: Does nothing when no DirectDraw interface was noted. Forgets the interface and the front
 *      surface. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FA62C ff7 CloseCondorGraphics */
void CloseCondorGraphics(void)
{
    GraphicsState *graphics;

    if (condorDirectDraw) {
        graphics = GetGraphicsState();
        CloseGraphics(graphics);
        condorDirectDraw = 0;
        condorFrontSurface = 0;
    }
}

/* WHAT IT DOES: Finds out how the bits of a pixel of the screen are shared among the colours.
 * HOW: Takes the description of the pixels in the graphics record. With 5, 6 and 5 bits the
 *      layout is 0, with any other numbers 1, which stands for 5, 5 and 5. Notes the three
 *      masks too.
 * Entry: the graphics record of the program.
 * Exit: always 1; the layout and the masks are set. */
/* @implements 0x005FA665 ff7 ReadCondorPixelFormat */
int ReadCondorPixelFormat(GraphicsState *graphics)
{
    CondorPixelFormat *pixelFormat;

    pixelFormat = (CondorPixelFormat *)((int)graphics + 0x79c);
    if (pixelFormat->redBits == 5 && (pixelFormat->greenBits == 6 && pixelFormat->blueBits == 5)) {
        condorPixelLayout = 0;
    } else {
        condorPixelLayout = 1;
    }
    condorRedMask = pixelFormat->redMask;
    condorGreenMask = pixelFormat->greenMask;
    condorBlueMask = pixelFormat->blueMask;
    return 1;
}

/* WHAT IT DOES: Shows the finished picture.
 * HOW: Calls the flip of the graphics record. Nothing calls it.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x005FA6D1 ff7 FlipCondorScreen */
int FlipCondorScreen(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    FlipScreen(graphics);
    return 1;
}

/* WHAT IT DOES: Locks a surface so that its pixels can be written.
 * HOW: Clears a surface description of 108 bytes, locks the whole surface and waits for it.
 * Entry: the surface, and the places for the address of the pixels and for the length of a
 *        line.
 * Exit: 1 when it is locked, else 0; the two places are filled. */
/* @implements 0x005FA6F2 ff7 LockCondorSurface */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LockCondorSurface(int *surface, int *pixelsOut, int *pitchOut)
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

/* WHAT IT DOES: Gives a locked surface free again.
 * HOW: Calls Unlock of the surface.
 * Entry: the surface.
 * Exit: always 1. */
/* @implements 0x005FA74D ff7 UnlockCondorSurface */
int UnlockCondorSurface(int *surface)
{
    ((Com32_1 *)surface)->m32(0);
    return 1;
}

/* WHAT IT DOES: Copies a part of one surface to another with Blt.
 * HOW: Tries again as long as the answer is that the surface is lost, without getting it back.
 *      An answer that the surface is still being drawn counts as success. Nothing calls it.
 * Entry: the target surface, the source surface, the source part, the target part, the flags
 *        and the effects.
 * Exit: 1 when it went well, else 0. */
/* @implements 0x005FA768 ff7 BlitCondorSurface */
int BlitCondorSurface(int *targetSurface, int sourceSurface, int sourceRect, int targetRect, int blitFlags, int blitEffects)
{
    int result;
    int *oneTarget;

    while (1) {
        oneTarget = targetSurface;
        result = ((Com5_5 *)oneTarget)->m5(targetRect, sourceSurface, sourceRect, blitFlags, blitEffects);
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

/* WHAT IT DOES: Copies a part of one surface to a place on another with BltFast.
 * HOW: Tries again as long as the answer is that the surface is lost, without getting it back.
 *      An answer that the surface is still being drawn counts as success. Nothing calls it.
 * Entry: the target surface, the source surface, the source part, the place on the target and
 *        the flags.
 * Exit: 1 when it went well, else 0. */
/* @implements 0x005FA7DF ff7 BlitCondorSurfaceFast */
int BlitCondorSurfaceFast(int *targetSurface, int sourceSurface, int sourceRect, CondorBlitPlace *targetPlace, int blitFlags)
{
    int result;
    int *oneTarget;

    while (1) {
        oneTarget = targetSurface;
        result = ((Com7_5 *)oneTarget)->m7(targetPlace->left, targetPlace->top, sourceSurface, sourceRect, blitFlags);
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

/* WHAT IT DOES: Sets the colour of a surface that is left out when it is copied.
 * HOW: Uses the same colour for both ends of the range.
 * Entry: the surface, the colour and the flags.
 * Exit: nothing. */
/* @implements 0x005FA85B ff7 SetCondorColourKey */
void SetCondorColourKey(int *surface, int colour, int keyFlags)
{
    int lowColour;
    int highColour;

    lowColour = colour;
    highColour = colour;
    ((Com29_2 *)surface)->m29(keyFlags, (int)&lowColour);
}

/* WHAT IT DOES: Makes a surface in system memory with black as the colour that is left out.
 * HOW: Fills the start of a surface description with the size and asks DirectDraw for a plain
 *      surface off the screen. The rest of the description is not cleared. Nothing calls it.
 * Entry: width and height.
 * Exit: the surface, or 0 when it could not be made. */
/* @implements 0x005FA885 ff7 CreateCondorSurface */
int *CreateCondorSurface(int width, int height)
{
    int *thisSurface;
    int thisDescriptionSize;
    int fieldFlags;
    int lines;
    int surfaceWidth;
    int unused[22];
    int caps;
    int result;

    thisDescriptionSize = 108;
    fieldFlags = 7;
    caps = 64;
    caps |= 0x800;
    surfaceWidth = width;
    lines = height;
    result = ((Com6_3 *)condorDirectDraw)->m6((int)&thisDescriptionSize, (int)&thisSurface, 0);
    if (result) {
        return 0;
    }
    SetCondorColourKey(thisSurface, 0, 8);
    return thisSurface;
}

/* WHAT IT DOES: Takes memory for a picture with 16 bits per pixel.
 * HOW: Takes two bytes for each pixel.
 * Entry: width and height.
 * Exit: the memory, or 0 when there is none. */
/* @implements 0x005FA8F5 ff7 AllocateCondorPicture */
MemoryBlock *AllocateCondorPicture(int width, int height)
{
    MemoryBlock *picture;

    picture = AllocateMemory(width * height * 2, "C:\\FF7\\condor\\cd_ddraw.cpp", 225);
    if (!picture) {
        return 0;
    }
    return picture;
}

/* WHAT IT DOES: Draws a line across the whole screen on a surface, two lines high.
 * HOW: Locks the surface and writes 320 pairs of pixels to the line and to the one below it.
 *      The place is moved down by the 20 lines of the black strip. Nothing calls it.
 * Entry: the surface, the line and the colour.
 * Exit: nothing. */
/* @implements 0x005FA929 ff7 DrawCondorSurfaceLine */
void DrawCondorSurfaceLine(int *surface, int lineY, u16 colour)
{
    u32 linePitch;
    u16 column;
    int *surfacePixels;
    int *pixels;
    int thisPixelPair;

    surfacePixels = 0;
    if (!surface) {
    } else {
        lineY += 20;
        if (LockCondorSurface(surface, (int *)&surfacePixels, (int *)&linePitch)) {
            thisPixelPair = colour << 16 | colour;
            pixels = surfacePixels;
            for (column = 0; column < 320; column++) {
                pixels[((lineY * linePitch >> 2) + column)] = thisPixelPair;
                pixels[((lineY * linePitch >> 2) + (linePitch >> 2) + column)] = thisPixelPair;
            }
            UnlockCondorSurface(surface);
        }
    }
}

/* WHAT IT DOES: Blackens the strips above and below the picture of the double size.
 * HOW: Locks the back surface and clears lines 0 to 19 and 460 to 479, 1280 bytes each. Nothing
 *      calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FAA01 ff7 BlackenCondorBorders */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BlackenCondorBorders(void)
{
    int pitch;
    u16 the_line;
    int writer;
    int firstLine;
    int surfacePixels;

    writer = 0;
    firstLine = 0;
    if (!LockCondorSurface(condorBackSurface, &surfacePixels, &pitch)) {
    } else {
        writer = surfacePixels;
        firstLine = writer;
        for (the_line = 0; the_line < 20; the_line++) {
            memset((void *)writer, 0, 0x500);
            writer += pitch;
        }
        writer = firstLine + pitch * 460;
        for (the_line = 460; the_line < 480; the_line++) {
            memset((void *)writer, 0, 0x500);
            writer += pitch;
        }
        UnlockCondorSurface(condorBackSurface);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

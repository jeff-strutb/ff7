#include "game.h"

/* WHAT IT DOES: Does nothing.
 * HOW: Gives back 1. Nothing is known to call it.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x00641410 ff7 FieldScreenStubFirst */
int FieldScreenStubFirst(void)
{
    return 1;
}

/* WHAT IT DOES: Takes over the program's DirectDraw interface and its two surfaces for the
 *      field.
 * HOW: Copies them from the graphics record and says that the background is drawn with
 *      textures.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0064141A ff7 TakeFieldSurfaces */
void TakeFieldSurfaces(GraphicsState *graphicsState)
{
    fieldDirectDraw = graphicsState->directDraw;
    fieldFrontSurface = graphicsState->frontSurface;
    fieldBackSurface = graphicsState->backSurface;
    fieldUsesHardware = 1;
}

/* WHAT IT DOES: Opens the graphics of the program and takes their surfaces over for the field.
 * HOW: Nothing is known to call it.
 * Entry: nothing.
 * Exit: 1, or 0 when the graphics cannot be opened. */
/* @implements 0x0064144F ff7 OpenFieldGraphics */
int OpenFieldGraphics(void)
{
    GraphicsState *graphicsState;

    graphicsState = GetGraphicsState();
    if (OpenGraphics(graphicsState)) {
        TakeFieldSurfaces(graphicsState);
    } else {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty but for a local that is never used. It is called when the field module
 *      is left.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00641486 ff7 FieldGraphicsStub */
void FieldGraphicsStub(void)
{
    int unused;
}

/* WHAT IT DOES: Hands a window message on to the system.
 * HOW: Calls the system's own routine and drops its answer. Nothing is known to call it.
 * Entry: the window, the message and its two values.
 * Exit: nothing. */
/* @implements 0x0064148E ff7 DefaultFieldWindowRoutine */
void __stdcall DefaultFieldWindowRoutine(int windowHandle, int message, int firstValue, int secondValue)
{
    DefWindowProcA(windowHandle, message, firstValue, secondValue);
}

/* WHAT IT DOES: Sets the display mode and makes a shown surface with one surface behind it.
 * HOW: Asks DirectDraw for the mode, for a surface that can be flipped, and for the surface
 *      behind it, whose see-through colour becomes 0. Nothing is known to call it.
 * Entry: width, height, bits per pixel, and the room for an error text.
 * Exit: 1, or 0 with an error text; without a DirectDraw interface 0 and no text. */
/* @implements 0x006414AB ff7 OpenFieldDisplay */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int OpenFieldDisplay(int width, int height, int bitsPerPixel, int errorText)
{
    int attachedCaps;
    int descriptionSize;
    int requestFlags;
    int thisUnused[3];
    int oneBackBufferCount;
    int unused[20];
    int surfaceCaps;
    int result;

    if (!fieldDirectDraw) {
        return 0;
    }
    result = ((Com21_3 *)fieldDirectDraw)->m21(width, height, bitsPerPixel);
    if (result) {
        strcpy((char *)errorText, (const char *)"this video mode is not supported!");
        return 0;
    }
    descriptionSize = 108;
    requestFlags = 33;
    surfaceCaps = 536;
    oneBackBufferCount = 1;
    result = ((Com6_3 *)fieldDirectDraw)->m6((int)&descriptionSize, (int)&fieldFrontSurface, 0);
    if (result) {
        strcpy((char *)errorText, (const char *)"Fail to create primary surface!");
        return 0;
    }
    attachedCaps = 4;
    result = ((Com12_2 *)fieldFrontSurface)->m12((int)&attachedCaps, (int)&fieldBackSurface);
    if (result) {
        strcpy((char *)errorText, (const char *)"Fail to create back surface!");
        return 0;
    }
    fieldSurfaceKey = 0;
    SetFieldSurfaceKey(fieldBackSurface, fieldSurfaceKey, 8);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Does nothing.
 * HOW: Gives back 1. Nothing is known to call it.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x00641601 ff7 FieldScreenStubSecond */
int FieldScreenStubSecond(void)
{
    return 1;
}

/* WHAT IT DOES: Finds out how red, green and blue stand in a pixel of the screen.
 * HOW: Reads the numbers of bits and the masks from the pixel form in the graphics record; 5, 6
 *      and 5 bits give the mark for six bits of green.
 * Entry: the graphics record.
 * Exit: always 1; the three masks and the mark are set. */
/* @implements 0x0064160B ff7 ReadScreenPixelFormat */
int ReadScreenPixelFormat(GraphicsState *graphicsState)
{
    ScreenPixelInfo *pixelFormat;

    pixelFormat = (ScreenPixelInfo *)((int)graphicsState + 0x79c);
    if (pixelFormat->redBits == 5 && (pixelFormat->greenBits == 6 && pixelFormat->blueBits == 5)) {
        screenIs565 = 1;
    } else {
        screenIs565 = 0;
    }
    screenRedMask = pixelFormat->redMask;
    screenGreenMask = pixelFormat->greenMask;
    screenBlueMask = pixelFormat->blueMask;
    return 1;
}

/* WHAT IT DOES: Shows the picture that was drawn.
 * HOW: Calls the program's own flip with the present graphics record.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x00641677 ff7 FlipFieldScreen */
int FlipFieldScreen(void)
{
    GraphicsState *graphicsState;

    graphicsState = GetGraphicsState();
    FlipScreen(graphicsState);
    return 1;
}

/* WHAT IT DOES: Opens a surface for writing and gives its pixels and the length of a row.
 * HOW: Clears a surface description, sets its size and waits until the surface can be locked.
 * Entry: the surface, the room for the address of the pixels and the room for the length of a
 *        row in bytes.
 * Exit: 1, or 0 when it cannot be locked. */
/* @implements 0x00641698 ff7 LockFieldSurface */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LockFieldSurface(int *surface, int *pixelsOut, int *rowBytesOut)
{
    int description[4];
    int theRowLength;
    int unused[4];
    int pixels;
    int unusedNow[17];
    int result;

    memset(description, 0, 108);
    description[0] = 108;
    result = ((Com25_4 *)surface)->m25(0, (int)description, 1, 0);
    if (result) {
        return 0;
    }
    *pixelsOut = pixels;
    *rowBytesOut = theRowLength;
    return !result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Closes a surface that was open for writing.
 * HOW: Calls the surface's own unlock for the whole surface.
 * Entry: the surface.
 * Exit: always 1. */
/* @implements 0x006416F3 ff7 UnlockFieldSurface */
int UnlockFieldSurface(int *surface)
{
    ((Com32_1 *)surface)->m32(0);
    return 1;
}

/* WHAT IT DOES: Copies one image of the field to the screen surface and shows it.
 * HOW: Locks the surface and writes row by row what paletteKind says the image holds: two
 *      pixels a byte or one pixel a byte through the palette, or 16 bit pixels that are
 *      converted. One pixel a byte starts at the column fieldSheetColumn. When the palette is
 *      missing the surface stays locked.
 * Entry: the images and the number of the image (0 or 1).
 * Exit: 1, or 0 when the image, the surface or the palette is missing. */
/* @implements 0x0064170E ff7 CopyFieldSheetToScreen */
int CopyFieldSheetToScreen(ImageSheet *sheets, u16 sheetNumber)
{
    s16 *curSheetWords;
    u32 rowLengthLocal;
    u16 secondColumn;
    u16 columnKept;
    u16 rowLocal;
    s16 *surfaceStart;
    u8 *imageBytes;
    s16 *screenPixels;
    int pixelKind;
    s16 colour;

    surfaceStart = 0;
    screenPixels = 0;
    curSheetWords = 0;
    imageBytes = 0;
    if (sheetNumber >= 2) {
        return 0;
    }
    if (!sheets[sheetNumber].pixels) {
        return 0;
    }
    if (!LockFieldSurface(fieldBackSurface, (int *)&surfaceStart, (int *)&rowLengthLocal)) {
        return 0;
    }
    imageBytes = sheets[sheetNumber].pixels;
    screenPixels = surfaceStart;
    pixelKind = paletteKind;
    switch (pixelKind) {
    case 0:
        if (!paletteColours) {
            return 0;
        }
        for (rowLocal = 0; rowLocal < sheets[sheetNumber].rows; rowLocal++) {
            columnKept = 0;
            for (secondColumn = 0; secondColumn < rowLengthLocal >> 1 && columnKept < sheets[sheetNumber].rowBytes; columnKept++, secondColumn += 2) {
                colour = paletteColours[currentPalette * coloursPerPalette + (imageBytes[rowLocal * sheets[sheetNumber].rowBytes + columnKept] & 0xf & 0xff)].pixel;
                screenPixels[((rowLocal * rowLengthLocal >> 1) + secondColumn)] = colour;
                if (secondColumn < rowLengthLocal >> 1) {
                    colour = paletteColours[currentPalette * coloursPerPalette + ((imageBytes[rowLocal * sheets[sheetNumber].rowBytes + columnKept] & 0xf0) >> 4 & 0xff)].pixel;
                    screenPixels[((rowLocal * rowLengthLocal >> 1) + secondColumn) + 1] = colour;
                }
            }
        }
        break;
    case 1:
        if (!paletteColours) {
            return 0;
        }
        for (rowLocal = 0; rowLocal < sheets[sheetNumber].rows; rowLocal++) {
            columnKept = 0;
            for (secondColumn = fieldSheetColumn; columnKept < rowLengthLocal >> 1 && secondColumn < sheets[sheetNumber].rowBytes; columnKept++, secondColumn++) {
                colour = paletteColours[currentPalette * coloursPerPalette + imageBytes[rowLocal * sheets[sheetNumber].rowBytes + secondColumn]].pixel;
                screenPixels[((rowLocal * rowLengthLocal >> 1) + columnKept)] = colour;
            }
        }
        break;
    case 2:
        curSheetWords = (s16 *)sheets[sheetNumber].pixels;
        for (rowLocal = 0; rowLocal < sheets[sheetNumber].rows; rowLocal++) {
            for (columnKept = 0; columnKept < (rowLengthLocal >> 1 < sheets[sheetNumber].rowBytes / 2 ? rowLengthLocal >> 1 : sheets[sheetNumber].rowBytes / 2); columnKept++) {
                colour = curSheetWords[(rowLocal * sheets[sheetNumber].rowBytes / 2 + columnKept)];
                screenPixels[((rowLocal * rowLengthLocal >> 1) + columnKept)] = ConvertPsxColour(colour, 2);
            }
        }
    }
    UnlockFieldSurface(fieldBackSurface);
    FlipFieldScreen();
    return 1;
}

/* WHAT IT DOES: Copies one image of the field to the screen surface, always from the first
 *      column, and shows it.
 * HOW: The same as CopyFieldSheetToScreen, but one pixel a byte ignores fieldSheetColumn and
 *      the kind of image is read before the surface is locked. When the palette is missing the
 *      surface stays locked. Nothing is known to call it.
 * Entry: the images and the number of the image (0 or 1).
 * Exit: 1, or 0 when the image, the surface or the palette is missing. */
/* @implements 0x00641C4B ff7 CopyWholeFieldSheetToScreen */
int CopyWholeFieldSheetToScreen(WholeImageSheet *sheets, u16 sheetNumber)
{
    s16 *curSheetWords;
    u32 rowLengthLocal;
    u16 secondColumn;
    u16 columnKept;
    u16 rowLocal;
    s16 *surfaceStart;
    u8 *imageBytes;
    s16 *screenPixels;
    int pixelKind;
    s16 colour;

    surfaceStart = 0;
    screenPixels = 0;
    curSheetWords = 0;
    imageBytes = 0;
    if (sheetNumber >= 2) {
        return 0;
    }
    if (!sheets[sheetNumber].pixels) {
        return 0;
    }
    pixelKind = paletteKind;
    if (!LockFieldSurface(fieldBackSurface, (int *)&surfaceStart, (int *)&rowLengthLocal)) {
        return 0;
    }
    imageBytes = sheets[sheetNumber].pixels;
    screenPixels = surfaceStart;
    switch (pixelKind) {
    case 0:
        if (!paletteColours) {
            return 0;
        }
        for (rowLocal = 0; rowLocal < sheets[sheetNumber].rows; rowLocal++) {
            columnKept = 0;
            for (secondColumn = 0; secondColumn < rowLengthLocal >> 1 && columnKept < sheets[sheetNumber].rowBytes; columnKept++, secondColumn += 2) {
                colour = paletteColours[currentPalette * coloursPerPalette + (imageBytes[rowLocal * sheets[sheetNumber].rowBytes + columnKept] & 0xf & 0xff)].pixel;
                screenPixels[((rowLocal * rowLengthLocal >> 1) + secondColumn)] = colour;
                if (secondColumn < rowLengthLocal >> 1) {
                    colour = paletteColours[currentPalette * coloursPerPalette + ((imageBytes[rowLocal * sheets[sheetNumber].rowBytes + columnKept] & 0xf0) >> 4 & 0xff)].pixel;
                    screenPixels[((rowLocal * rowLengthLocal >> 1) + secondColumn) + 1] = colour;
                }
            }
        }
        break;
    case 1:
        if (!paletteColours) {
            return 0;
        }
        for (rowLocal = 0; rowLocal < sheets[sheetNumber].rows; rowLocal++) {
            for (columnKept = 0; columnKept < (rowLengthLocal >> 1 < sheets[sheetNumber].rowBytes ? rowLengthLocal >> 1 : sheets[sheetNumber].rowBytes); columnKept++) {
                colour = paletteColours[currentPalette * coloursPerPalette + imageBytes[rowLocal * sheets[sheetNumber].rowBytes + columnKept]].pixel;
                screenPixels[((rowLocal * rowLengthLocal >> 1) + columnKept)] = colour;
            }
        }
        break;
    case 2:
        curSheetWords = (s16 *)sheets[sheetNumber].pixels;
        for (rowLocal = 0; rowLocal < sheets[sheetNumber].rows; rowLocal++) {
            for (columnKept = 0; columnKept < (rowLengthLocal >> 1 < sheets[sheetNumber].rowBytes / 2 ? rowLengthLocal >> 1 : sheets[sheetNumber].rowBytes / 2); columnKept++) {
                colour = curSheetWords[(rowLocal * sheets[sheetNumber].rowBytes / 2 + columnKept)];
                screenPixels[((rowLocal * rowLengthLocal >> 1) + columnKept)] = ConvertPsxColour(colour, 2);
            }
        }
    }
    UnlockFieldSurface(fieldBackSurface);
    FlipFieldScreen();
    return 1;
}

/* WHAT IT DOES: Paints the surface the field is drawn on black.
 * HOW: With fieldClearsByBlit it asks DirectDraw to fill the surface: when a surface was lost
 *      it brings the shown one back and tries again, when the drawing is still busy it tries
 *      again, on any other error it gives up. Otherwise it writes zeros into 480 rows itself.
 *      Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00642186 ff7 ClearFieldBackSurface */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ClearFieldBackSurface(void)
{
    int rowBytes;
    int answerValue;
    int theSurfaceStart;
    int fillRequest[20];
    int fillColour;
    int unused[4];

    theSurfaceStart = 0;
    fillRequest[0] = 100;
    fillColour = 0;
    if (fieldClearsByBlit) {
        while (1) {
            answerValue = ((Com5_5 *)fieldBackSurface)->m5(0, 0, 0, 0x400, (int)fillRequest);
            if (!answerValue) {
                break;
            }
            if (answerValue == -0x7789fe3e && (answerValue = ((Com27_0 *)fieldFrontSurface)->m27()) != 0) {
                return;
            }
            if (answerValue != -0x7789fde4) {
                return;
            }
        }
    } else {
        if (!LockFieldSurface(fieldBackSurface, &theSurfaceStart, &rowBytes)) {
        } else {
            memset((void *)theSurfaceStart, 0, rowBytes * 480);
            UnlockFieldSurface(fieldBackSurface);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Paints the surface the field is drawn on black by writing into it.
 * HOW: Locks the surface and writes zeros into 480 rows. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00642261 ff7 BlackenFieldBackSurface */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BlackenFieldBackSurface(void)
{
    int rowBytes;
    int pixels;

    pixels = 0;
    if (!LockFieldSurface(fieldBackSurface, &pixels, &rowBytes)) {
    } else {
        memset((void *)pixels, 0, rowBytes * 480);
        UnlockFieldSurface(fieldBackSurface);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives back a surface or another DirectDraw object.
 * HOW: Calls the object's own release when there is an object. Only the parameter is set to 0,
 *      not the caller's value. Nothing is known to call it.
 * Entry: the object, or 0.
 * Exit: nothing. */
/* @implements 0x006422BB ff7 ReleaseFieldSurface */
void ReleaseFieldSurface(int *surface)
{
    if (surface) {
        ((Com2_0 *)surface)->m2();
        surface = 0;
    }
}

/* WHAT IT DOES: Copies a rectangle from one surface to another.
 * HOW: Tries again for ever while a surface is lost, without bringing it back. When the drawing
 *      is still busy it gives up but answers 1.
 * Entry: the target and the source surface, the source rectangle, the target rectangle, the
 *        flags and the effects.
 * Exit: 1, or 0 on another error. */
/* @implements 0x006422D9 ff7 BlitFieldSurface */
int BlitFieldSurface(int *targetSurface, int *sourceSurface, int sourceArea, int targetArea, int flags, int effects)
{
    int result;
    int *oneTarget;

    while (1) {
        oneTarget = targetSurface;
        result = ((Com5_5 *)oneTarget)->m5(targetArea, (int)sourceSurface, sourceArea, flags, effects);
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

/* WHAT IT DOES: Copies a rectangle to a place on a surface the quick way.
 * HOW: Takes the place from the first two values of a rectangle. Tries again for ever while a
 *      surface is lost, without bringing it back. When the drawing is still busy it gives up
 *      but answers 1.
 * Entry: the target surface, the source surface, the source rectangle, the target rectangle and
 *        the flags.
 * Exit: 1, or 0 on another error. */
/* @implements 0x00642350 ff7 BlitFieldSurfaceFast */
int BlitFieldSurfaceFast(int *targetSurface, int sourceSurface, int sourceArea, GraphicsPaletteOrRect *targetArea, int flags)
{
    int result;
    int *oneTarget;

    while (1) {
        oneTarget = targetSurface;
        result = ((Com7_5 *)oneTarget)->m7(targetArea->options, targetArea->colourCount, sourceSurface, sourceArea, flags);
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

/* WHAT IT DOES: Sets the colour of a surface that is not copied.
 * HOW: Gives the surface a range of colours that starts and ends with the one colour.
 * Entry: the surface, the colour and the flags.
 * Exit: nothing. */
/* @implements 0x006423CC ff7 SetFieldSurfaceKey */
void SetFieldSurfaceKey(int *surface, int colour, int flags)
{
    int lowColour;
    int highColour;

    lowColour = colour;
    highColour = colour;
    ((Com29_2 *)surface)->m29(flags, (int)&lowColour);
}

/* WHAT IT DOES: Makes a surface that is not shown, in system memory.
 * HOW: Asks DirectDraw for the size and sets the see-through colour to 0. Nothing is known to
 *      call it.
 * Entry: width and height.
 * Exit: the surface, or 0. */
/* @implements 0x006423F6 ff7 CreateFieldSurface */
int *CreateFieldSurface(int width, int height)
{
    int *thisSurface;
    int descriptionSize;
    int requestFlags;
    int surfaceHeight;
    int mySurfaceWidth;
    int unused[22];
    int surfaceCaps;
    int result;

    descriptionSize = 108;
    requestFlags = 7;
    surfaceCaps = 64;
    surfaceCaps |= 0x800;
    mySurfaceWidth = width;
    surfaceHeight = height;
    result = ((Com6_3 *)fieldDirectDraw)->m6((int)&descriptionSize, (int)&thisSurface, 0);
    if (result) {
        return 0;
    }
    SetFieldSurfaceKey(thisSurface, 0, 8);
    return thisSurface;
}

/* WHAT IT DOES: Takes memory for a picture of 16-bit pixels.
 * HOW: Two bytes for each pixel.
 * Entry: width and height.
 * Exit: the memory, or 0. */
/* @implements 0x00642466 ff7 AllocFieldPicture */
MemoryBlock *AllocFieldPicture(int width, int height)
{
    MemoryBlock *picture;

    picture = AllocateMemory(width * height * 2, "C:\\FF7\\field\\src\\ad_ddraw.cpp", 920);
    if (!picture) {
        return 0;
    }
    return picture;
}

/* WHAT IT DOES: Paints the rows above and below the field black.
 * HOW: Writes zeros into the rows 0 to 15 and 464 to 479 of the surface the field is drawn on,
 *      640 pixels each. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064249A ff7 BlackenFieldBorders */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BlackenFieldBorders(void)
{
    int rowBytes;
    u16 row;
    int thePixels;
    int oneSurfaceStart;

    thePixels = 0;
    if (!LockFieldSurface(fieldBackSurface, &thePixels, &rowBytes)) {
    } else {
        oneSurfaceStart = thePixels;
        for (row = 0; row < 16; row++) {
            memset((void *)thePixels, 0, 0x500);
            thePixels += rowBytes;
        }
        thePixels = oneSurfaceStart + rowBytes * 464;
        for (row = 464; row < 480; row++) {
            memset((void *)thePixels, 0, 0x500);
            thePixels += rowBytes;
        }
        UnlockFieldSurface(fieldBackSurface);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Copies a texture page of the background straight to the shown surface, for
 *      checking.
 * HOW: Copies 256 rows of 512 bytes, so the page is taken as one with 16-bit pixels. Nothing is
 *      known to call it.
 * Entry: the number of the page.
 * Exit: nothing. */
/* @implements 0x00642567 ff7 ShowTilePage */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ShowTilePage(int page)
{
    int rowBytes[2];
    int theRow;
    int surfacePixels;
    int pagePixels;
    int screenRow;

    surfacePixels = 0;
    if (!LockFieldSurface(fieldFrontSurface, &surfacePixels, rowBytes)) {
        return;
    }
    screenRow = surfacePixels;
    pagePixels = *(int *)((char *)tilePages[page] + 4);
    for (theRow = 0; theRow < 256; theRow++) {
        memcpy((void *)screenRow, (const void *)pagePixels, 512);
        screenRow += rowBytes[0];
        *(&pagePixels) += 512;
    }
    UnlockFieldSurface(fieldFrontSurface);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

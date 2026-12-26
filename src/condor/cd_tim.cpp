#include "game.h"

/* WHAT IT DOES: Frees the help picture and its colours.
 * HOW: Frees each of the two when it is there and forgets it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F5BB0 ff7 FreeFortHelpPicture */
void FreeFortHelpPicture(void)
{
    if (fortHelpPicture) {
        FreeMemory((int)fortHelpPicture, "C:\\FF7\\condor\\cd_tim.cpp", 49);
        fortHelpPicture = 0;
    }
    if (fortColourList) {
        FreeMemory((int)fortColourList, "C:\\FF7\\condor\\cd_tim.cpp", 54);
        fortColourList = 0;
    }
}

/* WHAT IT DOES: Copies an 8-bit picture into a 32-bit buffer with each pixel doubled in both
 *      directions.
 * HOW: Looks each pixel up in the colour table, whose entries are 6 bytes long, writes the
 *      16-bit colour twice into one 32-bit word, and writes that word to a line and to the one
 *      below it.
 * Entry: the buffer, the record with the colour table, the pixels, width, height, and the step
 *        between two double lines in 32-bit words.
 * Exit: 1, or 0 when the pixels or the colour table are missing. */
/* @implements 0x005F5C06 ff7 CopyFortPictureDoubled */
int CopyFortPictureDoubled(int *buffer, FortColourTable *colourTable, u8 *sourcePixels, u16 width, u16 height, u32 lineStep)
{
    u16 columnUsed;
    u16 rowHeld;
    int *writer;
    u16 pixel;
    int pixelPair;

    writer = 0;
    if (!sourcePixels) {
        return 0;
    }
    writer = buffer;
    if (!colourTable->colours) {
        return 0;
    }
    for (rowHeld = 0; rowHeld < height; rowHeld++) {
        for (columnUsed = 0; columnUsed < width; columnUsed++) {
            pixel = *(s16 *)((char *)colourTable->colours + sourcePixels[rowHeld * width + columnUsed] * 6);
            pixelPair = pixel << 16 | pixel;
            writer[(rowHeld * lineStep + columnUsed)] = pixelPair;
            writer[(rowHeld * lineStep + (lineStep >> 1) + columnUsed)] = pixelPair;
        }
    }
    return 1;
}

/* WHAT IT DOES: Copies an 8-bit picture into a 16-bit buffer.
 * HOW: Looks each pixel up in the colour table, whose entries are 6 bytes long, and writes its
 *      colour.
 * Entry: the buffer, the record with the colour table, the pixels, width, height, and the
 *        length of a line in bytes.
 * Exit: 1, or 0 when the pixels or the colour table are missing. */
/* @implements 0x005F5D3B ff7 CopyFortPicture */
int CopyFortPicture(s16 *buffer, FortColourTable *colourTable, u8 *sourcePixels, u16 width, u16 height, int lineBytes)
{
    u16 column;
    u16 row;
    s16 *writerKept;
    s16 thisPixel;

    writerKept = 0;
    if (!sourcePixels) {
        return 0;
    }
    writerKept = buffer;
    if (!colourTable->colours) {
        return 0;
    }
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            thisPixel = *(s16 *)((char *)colourTable->colours + sourcePixels[row * width + column] * 6);
            writerKept[(((u32)(row * lineBytes) >> 1) + column)] = thisPixel;
        }
    }
    return 1;
}

/* WHAT IT DOES: Turns a colour of the PSX into a pixel of the screen.
 * HOW: Swaps red and blue, as the PSX has red in the lowest bits. With 5, 6 and 5 bits green
 *      moves up by one bit; with 5 of each it stays.
 * Entry: the colour with 5 bits for each part.
 * Exit: the pixel. */
/* @implements 0x005F5E2C ff7 ConvertFortColour */
s16 ConvertFortColour(u16 psxColour)
{
    s16 pixel;

    pixel = psxColour;
    if (condorPixelLayout == 1) {
        pixel = (psxColour & 0x1f) * 0x400 | psxColour & 0x3e0 | (psxColour & 0x7c00) >> 10;
    } else {
        pixel = (psxColour & 0x1f) * 0x800 | (psxColour & 0x3e0) * 2 | (psxColour & 0x7c00) >> 10;
    }
    return pixel;
}

/* WHAT IT DOES: Splits a colour of the PSX into red, green and blue.
 * HOW: Takes 5 bits for each; red is the lowest.
 * Entry: the colour and the places for the three parts.
 * Exit: nothing; the three parts are written. */
/* @implements 0x005F5EB9 ff7 SplitFortColour */
void SplitFortColour(u16 psxColour, u8 *redOut, u8 *greenOut, u8 *blueOut)
{
    *redOut = psxColour & 0x1f;
    *greenOut = (psxColour & 0x3e0) >> 5;
    *blueOut = (psxColour & 0x7c00) >> 10;
}

/* WHAT IT DOES: Makes the table of colours the help picture is copied with.
 * HOW: Frees the table that was there. Each colour gets its pixel for the screen and its three
 *      parts. Colour 0 stays 0. Black with its top bit set becomes the pixel 1, the darkest
 *      blue, so that it is not taken for the colour that is left out; both layouts of the
 *      pixels get the same value.
 * Entry: colours in a palette, number of palettes, and the colours of the file.
 * Exit: 1, or 0 without colours or memory; the table is made. */
/* @implements 0x005F5EFC ff7 MakeFortColourTable */
int MakeFortColourTable(u16 columns, u16 rows, u16 *fileColours)
{
    u16 column;
    u16 row;

    if (!fileColours) {
        return 0;
    }
    fortColourLayout = condorPixelLayout;
    fortColourRows = rows;
    fortColourColumns = columns;
    if (fortColourList) {
        FreeMemory((int)fortColourList, "C:\\FF7\\condor\\cd_tim.cpp", 144);
        fortColourList = 0;
    }
    fortColourList = (FortPictureColour *)AllocateMemory(rows * columns * 6 + 1, "C:\\FF7\\condor\\cd_tim.cpp", 148);
    if (!fortColourList) {
        return 0;
    }
    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            if (!*(u16 *)((char *)fileColours + (row * columns) * 2 + column * 2)) {
                fortColourList[row * columns + column].pixel = 0;
                fortColourList[row * columns + column].red = 0;
                fortColourList[row * columns + column].green = 0;
                fortColourList[row * columns + column].blue = 0;
            } else if (*(u16 *)((char *)fileColours + (row * columns) * 2 + column * 2) & 0x8000) {
                if (*(u16 *)((char *)fileColours + (row * columns) * 2 + column * 2) & 0x7fff) {
                    fortColourList[row * columns + column].pixel = ConvertFortColour(*(s16 *)((char *)fileColours + (row * columns) * 2 + column * 2));
                    SplitFortColour(*(s16 *)((char *)fileColours + (row * columns) * 2 + column * 2), (u8 *)((int)fortColourList + (row * columns + column) * 6 + 2), (u8 *)((int)fortColourList + (row * columns + column) * 6 + 3), (u8 *)((int)fortColourList + (row * columns + column) * 6 + 4));
                } else {
                    if (fortColourLayout == 1) {
                        fortColourList[row * columns + column].pixel = 1;
                    } else {
                        fortColourList[row * columns + column].pixel = 1;
                    }
                    fortColourList[row * columns + column].red = 0;
                    fortColourList[row * columns + column].green = 0;
                    fortColourList[row * columns + column].blue = 1;
                }
            } else {
                fortColourList[row * columns + column].pixel = ConvertFortColour(*(s16 *)((char *)fileColours + (row * columns) * 2 + column * 2));
                SplitFortColour(*(s16 *)((char *)fileColours + (row * columns) * 2 + column * 2), (u8 *)((int)fortColourList + (row * columns + column) * 6 + 2), (u8 *)((int)fortColourList + (row * columns + column) * 6 + 3), (u8 *)((int)fortColourList + (row * columns + column) * 6 + 4));
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Works out the pixels of the colour table anew at full brightness.
 * HOW: Puts the three parts of each colour together. Leaves out entries whose red is 128 or
 *      more, which does not happen. Nothing calls it.
 * Entry: nothing.
 * Exit: always 1; the pixels of the table are set. */
/* @implements 0x005F647B ff7 ResetFortColourTable */
int ResetFortColourTable(void)
{
    u16 column;
    u16 row;

    for (row = 0; row < fortColourRows; row++) {
        for (column = 0; column < fortColourColumns; column++) {
            if (fortColourList[row * fortColourColumns + column].red < 128) {
                if (fortColourLayout == 1) {
                    fortColourList[row * fortColourColumns + column].pixel = fortColourList[row * fortColourColumns + column].red * 0x400 | fortColourList[row * fortColourColumns + column].green * 32 | fortColourList[row * fortColourColumns + column].blue;
                } else {
                    fortColourList[row * fortColourColumns + column].pixel = fortColourList[row * fortColourColumns + column].red * 0x800 | fortColourList[row * fortColourColumns + column].green * 64 | fortColourList[row * fortColourColumns + column].blue;
                }
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Works out the pixels of the colour table a little darker.
 * HOW: Takes 80 parts of 128 of each colour part and puts them together.
 * Entry: nothing.
 * Exit: always 1; the pixels of the table are set. */
/* @implements 0x005F66B7 ff7 DimFortColourTable */
int DimFortColourTable(void)
{
    u16 column;
    u16 row;

    for (row = 0; row < fortColourRows; row++) {
        for (column = 0; column < fortColourColumns; column++) {
            if (fortColourLayout == 1) {
                fortColourList[row * fortColourColumns + column].pixel = fortColourList[row * fortColourColumns + column].red * 80 / 128 * 0x400 | fortColourList[row * fortColourColumns + column].green * 80 / 128 * 32 | fortColourList[row * fortColourColumns + column].blue * 80 / 128;
            } else {
                fortColourList[row * fortColourColumns + column].pixel = fortColourList[row * fortColourColumns + column].red * 80 / 128 * 0x800 | fortColourList[row * fortColourColumns + column].green * 80 / 128 * 64 | fortColourList[row * fortColourColumns + column].blue * 80 / 128;
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Works out the pixels of the colour table much darker.
 * HOW: Takes 48 parts of 128 of each colour part and puts them together.
 * Entry: nothing.
 * Exit: always 1; the pixels of the table are set. */
/* @implements 0x005F690A ff7 DarkenFortColourTable */
int DarkenFortColourTable(void)
{
    u16 column;
    u16 row;

    for (row = 0; row < fortColourRows; row++) {
        for (column = 0; column < fortColourColumns; column++) {
            if (fortColourLayout == 1) {
                fortColourList[row * fortColourColumns + column].pixel = fortColourList[row * fortColourColumns + column].red * 48 / 128 * 0x400 | fortColourList[row * fortColourColumns + column].green * 48 / 128 * 32 | fortColourList[row * fortColourColumns + column].blue * 48 / 128;
            } else {
                fortColourList[row * fortColourColumns + column].pixel = fortColourList[row * fortColourColumns + column].red * 48 / 128 * 0x800 | fortColourList[row * fortColourColumns + column].green * 48 / 128 * 64 | fortColourList[row * fortColourColumns + column].blue * 48 / 128;
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Reads the header of a picture file of the PSX and makes its table of colours.
 * HOW: Notes the mark, the kind, then size, place and colours of the palette block and size,
 *      place and pixels of the pixel block. The width in the file counts 16-bit words, so it is
 *      doubled. After that it reads one more pixel block header that would follow, whether it
 *      is there or not.
 * Entry: the loaded file.
 * Exit: 1, or 0 when the table of colours cannot be made; the globals of the file are set. */
/* @implements 0x005F6B5D ff7 ReadFortPictureFile */
int ReadFortPictureFile(int *pictureFile)
{
    int *reader;

    reader = pictureFile;
    fortFileMark = *reader;
    reader++;
    fortFileKind = *reader;
    reader++;
    fortFileColourSize = *reader;
    reader++;
    fortFileColourX = *reader & 0xffff;
    fortFileColourY = (u32)(*reader & ~0xffff) >> 16;
    reader++;
    fortFileColourCount = *reader & 0xffff;
    fortFilePaletteCount = (u32)(*reader & ~0xffff) >> 16;
    reader++;
    fortFileColours = reader;
    *(int *)&reader += ((u32)(fortFileColourSize - 12) >> 2) * 4;
    fortFilePixelSize = *reader;
    reader++;
    fortFilePixelX = *reader & 0xffff;
    fortFilePixelY = (u32)(*reader & ~0xffff) >> 16;
    reader++;
    fortFileWidth = (u16)(*reader & 0xffff) * 2;
    fortFileHeight = (u32)(*reader & ~0xffff) >> 16;
    reader++;
    fortFilePixels = reader;
    if (!MakeFortColourTable(fortFileColourCount, fortFilePaletteCount, (u16 *)fortFileColours)) {
        return 0;
    }
    reader = (int *)((int)reader + (fortFilePixelSize >> 2) * 4 + (-12));
    fortNextPixelSize = *reader;
    reader++;
    fortNextPixelX = *reader & 0xffff;
    fortNextPixelY = (u32)(*reader & ~0xffff) >> 16;
    reader++;
    fortNextWidth = (u16)(*reader & 0xffff) * 2;
    fortNextHeight = (u32)(*reader & ~0xffff) >> 16;
    reader++;
    fortNextPixels = reader;
    return 1;
}

/* WHAT IT DOES: Cuts the picture that was read last into eight files, map0 to map7.
 * HOW: The picture is 512 wide; the parts are 256 by 256, two beside each other in four rows.
 *      Each file gets the header and the colours of the whole picture. Nothing calls it. At the
 *      end it frees the wrong address, as the pointer has moved on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F6D64 ff7 WriteFortMapParts */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void WriteFortMapParts(void)
{
    u16 theLine;
    u16 part;
    void *openFile;
    MemoryBlock *curWriter;
    int sourceLine;
    int fileName[8];
    MemoryBlock *partPixels;

    curWriter = AllocateMemory(0x10000, "C:\\FF7\\condor\\cd_tim.cpp", 296);
    partPixels = curWriter;
    for (part = 0; part < 8; part++) {
        curWriter = partPixels;
        sprintf((int)fileName, (int)"map%d", part);
        strcat((char *)fileName, (const char *)".tim");
        openFile = OpenFieldDataFile((char *)fileName, "wb");
        if (openFile) {
            WriteFileLong(openFile, fortFileMark);
            WriteFileLong(openFile, fortFileKind);
            WriteFileLong(openFile, fortFileColourSize);
            WriteFileLong(openFile, fortFileColourY << 16 | fortFileColourX);
            WriteFileLong(openFile, fortFilePaletteCount << 16 | fortFileColourCount);
            WriteFileBytes(openFile, (char *)fortFileColours, fortFileColourSize - 12);
            WriteFileLong(openFile, 0x1000c);
            WriteFileLong(openFile, fortFilePixelY << 16 | fortFilePixelX);
            WriteFileLong(openFile, fortFileWidth / 4 | 0x1000000);
            sourceLine = (int)fortFilePixels + part / 2 * 256 * 512 + part % 2 * 256;
            for (theLine = 0; theLine < 256; theLine++) {
                memcpy(curWriter, (const void *)sourceLine, 256);
                *(int *)&curWriter += 256;
                sourceLine += 512;
            }
            WriteFileBytes(openFile, (char *)partPixels, 0x10000);
            CloseFieldDataFile(openFile);
        }
    }
    FreeMemory((int)curWriter, "C:\\FF7\\condor\\cd_tim.cpp", 331);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the help picture from its file.
 * HOW: Reads the file, takes memory for the picture and copies it with its colours turned into
 *      pixels of the screen.
 * Entry: the loaded file.
 * Exit: always 1; the picture is kept in a global. */
/* @implements 0x005F6FBC ff7 MakeFortHelpPicture */
int MakeFortHelpPicture(int *pictureFile)
{
    if (ReadFortPictureFile(pictureFile)) {
        fortHelpPicture = AllocateCondorPicture(fortFileWidth, fortFileHeight);
        if (fortHelpPicture) {
            CopyFortPicture((s16 *)fortHelpPicture, (FortColourTable *)&fortColourLayout, (u8 *)fortFilePixels, fortFileWidth, fortFileHeight, fortFileWidth * 2);
        }
    }
    return 1;
}

/* WHAT IT DOES: Makes three pictures of double size from a file: one bright, one darker and one
 *      much darker.
 * HOW: Takes the memory for all three, then copies the picture once for each after setting the
 *      table of colours to the shade. Nothing calls it; the brightness is worked out when the
 *      map is drawn.
 * Entry: the loaded file.
 * Exit: always 1; the pictures are kept in three globals. */
/* @implements 0x005F7035 ff7 MakeFortPictureShades */
int MakeFortPictureShades(int *pictureFile)
{
    if (ReadFortPictureFile(pictureFile)) {
        fortBrightPicture = AllocateCondorPicture(fortFileWidth * 2, fortFileHeight * 2);
        fortDimPicture = AllocateCondorPicture(fortFileWidth * 2, fortFileHeight * 2);
        fortDarkPicture = AllocateCondorPicture(fortFileWidth * 2, fortFileHeight * 2);
        if (fortBrightPicture) {
            CopyFortPictureDoubled((int *)fortBrightPicture, (FortColourTable *)&fortColourLayout, (u8 *)fortFilePixels, fortFileWidth, fortFileHeight, fortFileWidth * 2);
        }
        if (fortDimPicture && DimFortColourTable()) {
            CopyFortPictureDoubled((int *)fortDimPicture, (FortColourTable *)&fortColourLayout, (u8 *)fortFilePixels, fortFileWidth, fortFileHeight, fortFileWidth * 2);
        }
        if (fortDarkPicture && DarkenFortColourTable()) {
            CopyFortPictureDoubled((int *)fortDarkPicture, (FortColourTable *)&fortColourLayout, (u8 *)fortFilePixels, fortFileWidth, fortFileHeight, fortFileWidth * 2);
        }
    }
    return 1;
}

/* WHAT IT DOES: Copies a part of the help picture to a locked surface.
 * HOW: Locks the surface, works out both places and copies the width of the drawing area four
 *      bytes at a time.
 * Entry: the surface, the picture, the part to copy, the place on the surface and the length of
 *        a line of the picture in pixels.
 * Exit: nothing. */
/* @implements 0x005F718D ff7 CopyHelpToSurface */
void CopyHelpToSurface(int *surface, MemoryBlock *helpPixels, GraphicsPaletteOrRect *sourceRect, GraphicsPaletteOrRect *targetRect, int sourceWidth)
{
    int linePitch;
    int surfacePixels;

    surfacePixels = 0;
    if (!surface) {
    } else {
        if (LockCondorSurface(surface, &surfacePixels, &linePitch)) {
            surfacePixels += (((u32)(targetRect->colourCount * linePitch) >> 1) + targetRect->options) * 2;
            *(int *)&helpPixels += (sourceRect->colourCount * sourceWidth + sourceRect->options) * 2;
            CopyRectLongs(condorViewWidth * 2, sourceRect->paletteCount - sourceRect->colourCount, sourceWidth * 2 - condorViewWidth * 2, linePitch - condorViewWidth * 2, (int)helpPixels, surfacePixels);
            UnlockCondorSurface(surface);
        }
    }
}

/* WHAT IT DOES: Copies a part of the help picture into the picture of the software driver.
 * HOW: Works out both places and copies the width of the drawing area four bytes at a time.
 *      Does nothing without a picture to copy to.
 * Entry: the pixels to write to, the help picture, the part to copy, the place in the picture,
 *        the length of a line of the help picture in pixels and that of the target in bytes.
 * Exit: nothing. */
/* @implements 0x005F7245 ff7 CopyHelpToPicture */
void CopyHelpToPicture(int target, MemoryBlock *helpPixels, GraphicsPaletteOrRect *sourceRect, GraphicsPaletteOrRect *targetRect, int sourceWidth, int targetPitch)
{
    int unusedZero;

    unusedZero = 0;
    if (!target) {
    } else {
        target += (targetRect->colourCount * targetPitch / 2 + targetRect->options) * 2;
        *(int *)&helpPixels += (sourceRect->colourCount * sourceWidth + sourceRect->options) * 2;
        CopyRectLongs(condorViewWidth * 2, sourceRect->paletteCount - sourceRect->colourCount, sourceWidth * 2 - condorViewWidth * 2, targetPitch - condorViewWidth * 2, (int)helpPixels, target);
    }
}

/* WHAT IT DOES: Scales three colour parts and packs them into a 16-bit pixel.
 * HOW: Multiplies each part by the scale and divides by 128. The first part goes to bit 10 when
 *      the layout of the colour table is 1, and to bit 11 when it is not. The second goes to
 *      bit 5, the third to bit 0.
 * Entry: the three parts, and the scale, where 128 leaves a part as it is.
 * Exit: the pixel. */
/* @implements 0x005F72D4 ff7 ScaleFortPixel */
s16 ScaleFortPixel(u8 red, u8 green, u8 blue, u16 brightness)
{
    s16 pixel;

    if (fortColourLayout == 1) {
        pixel = red * brightness / 128 * 0x400 | green * brightness / 128 * 32 | blue * brightness / 128;
    } else {
        pixel = red * brightness / 128 * 0x800 | green * brightness / 128 * 32 | blue * brightness / 128;
    }
    return pixel;
}

/* WHAT IT DOES: Draws a part of a picture of 320 by 220 to a surface, doubled in both
 *      directions and with a given brightness.
 * HOW: Locks the surface, splits each pixel into its parts, scales them and writes the pixel
 *      twice to two lines. The picture starts 10 double lines down, below the black strip. The
 *      source has double size, so only every second pixel is read. Nothing calls it.
 * Entry: the surface, the picture, the left and upper edge of the part, the width of the
 *        picture and the brightness, 128 for full.
 * Exit: 1, or 0 without a surface. */
/* @implements 0x005F73B9 ff7 DrawFortPictureScaled */
int DrawFortPictureScaled(int *surface, s16 *sourcePixels, u16 left, u16 top, u16 sourceWidth, s16 brightness)
{
    u32 linePitch;
    u16 column;
    u16 sourceY;
    int *surfacePixels;
    u8 greenPart;
    int *thisWriter;
    u16 pixelWord;
    u8 oneRedPart;
    u8 blueHeld;
    int thisPixelPair;

    surfacePixels = 0;
    thisWriter = 0;
    if (!surface) {
        return 0;
    }
    if (LockCondorSurface(surface, (int *)&surfacePixels, (int *)&linePitch)) {
        thisWriter = surfacePixels;
        for (sourceY = top; sourceY < top + 220; sourceY++) {
            for (column = left; column < left + 320; column++) {
                pixelWord = sourcePixels[(sourceY * sourceWidth * 2 + column * 2)];
                if (fortColourLayout == 1) {
                    oneRedPart = (u32)(pixelWord & condorRedMask) >> 10;
                    greenPart = (u32)(pixelWord & condorGreenMask) >> 5;
                    blueHeld = pixelWord & condorBlueMask;
                    pixelWord = ScaleFortPixel(oneRedPart, greenPart, blueHeld, brightness);
                } else {
                    oneRedPart = (u32)(pixelWord & condorRedMask) >> 11;
                    greenPart = (u32)(pixelWord & condorGreenMask) >> 5;
                    blueHeld = pixelWord & condorBlueMask;
                    pixelWord = ScaleFortPixel(oneRedPart, greenPart, blueHeld, brightness);
                }
                thisPixelPair = pixelWord << 16 | pixelWord;
                thisWriter[(((sourceY - top + 10) * linePitch >> 2) * 2 + (column - left))] = thisPixelPair;
                thisWriter[(((sourceY - top + 10) * linePitch >> 2) * 2 + (linePitch >> 2) + (column - left))] = thisPixelPair;
            }
        }
        UnlockCondorSurface(surface);
    }
    return 1;
}

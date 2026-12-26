#include "game.h"

/* WHAT IT DOES: Counts the bits that are set in a number.
 * HOW: Tests all 32 bits.
 * Entry: the number.
 * Exit: the count. */
/* @implements 0x00685430 ff7 CountSetBits */
int CountSetBits(int bits)
{
    int mask;
    int i;
    int count;

    mask = 1;
    count = 0;
    for (i = 0; i < 32; i++) {
        if (bits & mask) {
            count++;
        }
        mask *= 2;
    }
    return count;
}

/* WHAT IT DOES: Gives the position of the lowest bit that is set, which is the place where a
 *      colour begins in a pixel.
 * HOW: Tests the bits from the lowest up and stops at the first one that is set.
 * Entry: the mask of a colour.
 * Exit: the position, or 0 when no bit is set. */
/* @implements 0x00685480 ff7 GetLowestSetBit */
int GetLowestSetBit(int bits)
{
    int mask;
    int i;
    int position;

    mask = 1;
    position = 0;
    for (i = 0; i < 32; i++) {
        if (bits & mask) {
            position = i;
            break;
        }
        mask *= 2;
    }
    return position;
}

/* WHAT IT DOES: Gives how many of the 8 bits of a colour are lost in a pixel format.
 * HOW: Takes the number of bits from 8. A colour that the format does not have loses nothing.
 * Entry: the number of bits of the colour in the format.
 * Exit: the number of lost bits. */
/* @implements 0x006854CF ff7 GetDroppedColourBits */
int GetDroppedColourBits(int bitCount)
{
    int dropped;

    dropped = 0;
    if (bitCount > 0) {
        dropped = 8 - bitCount;
    }
    return dropped;
}

/* WHAT IT DOES: Fills the masks, shifts and bit counts of a pixel format.
 * HOW: From the mask of each colour come the number of its bits, the place of the lowest, the
 *      bits lost from 8 and the largest value. The bytes of a pixel are the bits divided by 8,
 *      with one more for an odd number such as 15.
 * Entry: the bits of a pixel, the masks of red, green, blue and alpha, and the format.
 * Exit: the format can be used to pack and unpack colours. */
/* @implements 0x006854F2 ff7 SetPixelFormatMasks */
void SetPixelFormatMasks(int bitsPerPixel, int redMask, int greenMask, int blueMask, int alphaMask, TextureImage *format)
{
    *(int *)&format->bitsPerPixel = bitsPerPixel;
    format->bytesPerPixel = *(int *)&format->bitsPerPixel / 8 + (*(int *)&format->bitsPerPixel & 1);
    format->paletteCount = CountSetBits(redMask);
    format->paletteLength = CountSetBits(greenMask);
    format->sourceBits = CountSetBits(blueMask);
    format->imageWidth = CountSetBits(alphaMask);
    format->imageHeight = redMask;
    format->greenMask = greenMask;
    format->blueMask = blueMask;
    format->alphaMaskOrPalette = alphaMask;
    format->redShift = GetLowestSetBit(redMask);
    format->greenShift = GetLowestSetBit(greenMask);
    format->blueShiftOrColours = GetLowestSetBit(blueMask);
    format->alphaShift = GetLowestSetBit(alphaMask);
    format->redDropOrPalette = GetDroppedColourBits(format->paletteCount);
    format->greenDrop = GetDroppedColourBits(format->paletteLength);
    format->imagePixelBytes = GetDroppedColourBits(format->sourceBits);
    format->alphaDrop = GetDroppedColourBits(format->imageWidth);
    format->redMax = (1 << format->paletteCount) - 1;
    format->greenMax = (1 << format->paletteLength) - 1;
    format->blueMax = (1 << format->sourceBits) - 1;
    format->alphaMax = (1 << format->imageWidth) - 1;
}

/* WHAT IT DOES: Describes a pixel format from the one that DirectDraw reports.
 * HOW: Four flags stand for palettes with 1, 2, 4 and 8 bits, one for a palette that leads into
 *      an 8-bit palette. With RGB pixels the masks are filled in; without that flag the masks
 *      and the bits of a pixel stay as they were.
 * Entry: the pixel format of DirectDraw and the record to fill.
 * Exit: the record describes the format. */
/* @implements 0x00685680 ff7 ReadPixelFormat */
void ReadPixelFormat(TextureOrDeviceCaps *pixelFormat, TextureImage *format)
{
    format->isPaletted = 0;
    format->bitsPerIndex = 0;
    if (pixelFormat->flagsOrTexture & 0x800) {
        format->isPaletted = 1;
        format->bitsPerIndex = 1;
    }
    if (pixelFormat->flagsOrTexture & 0x1000) {
        format->isPaletted = 1;
        format->bitsPerIndex = 2;
    }
    if (pixelFormat->flagsOrTexture & 8) {
        format->isPaletted = 1;
        format->bitsPerIndex = 4;
    }
    if (pixelFormat->flagsOrTexture & 0x20) {
        format->isPaletted = 1;
        format->bitsPerIndex = 8;
    }
    format->paletteIsIndexed = 0;
    if (pixelFormat->flagsOrTexture & 0x10) {
        format->paletteIsIndexed = 1;
    }
    if (pixelFormat->flagsOrTexture & 0x40) {
        SetPixelFormatMasks(pixelFormat->widthOrCaps, pixelFormat->redMaskOrSize, pixelFormat->greenMaskOrCaps, pixelFormat->blueMaskOrClips, pixelFormat->alphaMaskOrSize, format);
    }
}

/* WHAT IT DOES: Describes a pixel format from a short record with the bit count and the masks.
 * HOW: With a palette the bits of a pixel are also the bits of a palette number.
 * Entry: the short record and the record to fill.
 * Exit: the record describes the format. */
/* @implements 0x0068577F ff7 SetPixelFormatFromRequest */
void SetPixelFormatFromRequest(PixelFormatMasks *request, TextureImage *format)
{
    format->isPaletted = request->hasPalette;
    if (format->isPaletted) {
        format->bitsPerIndex = request->bitsPerPixel;
    }
    SetPixelFormatMasks(request->bitsPerPixel, request->redMask, request->greenMask, request->blueMask, request->alphaMask, format);
}

/* WHAT IT DOES: Packs red, green and blue for a pixel of the screen. Nothing calls it.
 * HOW: Cuts off the bits that the screen does not have and moves each colour to its place;
 *      alpha, when there is any, becomes full. A screen with a palette gives 0.
 * Entry: red, green and blue from 0 to 255.
 * Exit: the pixel. */
/* @implements 0x006857D3 ff7 PackScreenColourParts */
int PackScreenColourParts(u32 red, u32 green, u32 blue)
{
    u32 curAlpha;
    ScreenPixelFormat *theFormat;
    int pixel;
    GraphicsState *state;

    pixel = 0;
    state = GetGraphicsState();
    if (state) {
        theFormat = (ScreenPixelFormat *)((int)state + 0x79c);
        if (theFormat->hasPalette) {
        } else {
            pixel = red >> theFormat->redDrop << theFormat->redShift | green >> theFormat->greenDrop << theFormat->greenShift | blue >> theFormat->blueDrop << theFormat->blueShift;
            if (theFormat->alphaBits > 0) {
                curAlpha = 255;
                pixel |= curAlpha >> theFormat->alphaDrop << theFormat->alphaShift;
            }
        }
    }
    return pixel;
}

/* WHAT IT DOES: Packs a colour of 32 bits for a pixel format.
 * HOW: Each colour is scaled to the largest value of the format and rounded, then moved to its
 *      place. Alpha is scaled but not rounded. For a format with a palette nothing is worked
 *      out and the answer is an accident.
 * Entry: the colour, with alpha in the top byte and blue in the lowest, and the format.
 * Exit: the pixel. */
/* @implements 0x0068587C ff7 PackColour */
int PackColour(int colour, TextureImage *format)
{
    u32 blueProduct;
    u32 greenProductWord;
    int greenNow;
    u32 scaledRed;
    int blue;
    int redPart;
    int pixel;

    if (*(int *)((char *)format + 16)) {
        colour = -1;
    } else {
        scaledRed = (*(int *)((char *)&colour + 2) & 0xff) * format->redMax;
        redPart = scaledRed / 255 + (127 < scaledRed % 255);
        greenProductWord = (*(int *)((char *)&colour + 1) & 0xff) * format->greenMax;
        greenNow = greenProductWord / 255 + (127 < greenProductWord % 255);
        blueProduct = (colour & 0xff) * format->blueMax;
        blue = blueProduct / 255 + (127 < blueProduct % 255);
        pixel = redPart << format->redShift | greenNow << format->greenShift | blue << format->blueShiftOrColours;
        if (format->imageWidth > 0) {
            pixel |= (u32)((*(int *)((char *)&colour + 3) & 0xff) * format->alphaMax) / 255 << format->alphaShift;
        }
    }
    return pixel;
}

/* WHAT IT DOES: Packs a colour of 32 bits with three tables. Nothing calls it.
 * HOW: Each of the bytes for red, green and blue is looked up in its table and the results are
 *      joined.
 * Entry: the tables for red, green and blue and the colour.
 * Exit: the pixel. */
/* @implements 0x006859AE ff7 PackColourByTables */
int PackColourByTables(int *redTable, int *greenTable, int *blueTable, u8 colour)
{
    return redTable[(*(int *)((char *)&colour + 2) & 0xff)] | greenTable[(*(int *)((char *)&colour + 1) & 0xff)] | blueTable[colour];
}

/* WHAT IT DOES: Packs a colour of 32 bits for the screen with the three colour tables.
 * HOW: Each of the bytes for red, green and blue is looked up in its table of the graphics
 *      record and the results are joined.
 * Entry: the colour and the graphics record.
 * Exit: the pixel. */
/* @implements 0x006859E1 ff7 PackScreenColour */
int PackScreenColour(int colour, GraphicsState *state)
{
    return state->redPixels[(*(int *)((char *)&colour + 2) & 0xff)] | state->greenPixels[(*(int *)((char *)&colour + 1) & 0xff)] | state->bluePixels[(colour & 0xff)];
}

/* WHAT IT DOES: Fills the three tables that turn red, green and blue into the bits of a pixel.
 * HOW: Each table has 260 entries: two for no colour, 256 for the values 0 to 255 and two for
 *      the full colour, so that a value a little outside the range still finds a good entry.
 *      Each entry is the packed colour with full alpha.
 * Entry: the tables for red, green and blue and the pixel format.
 * Exit: the tables are filled. */
/* @implements 0x00685A26 ff7 FillColourTables */
void FillColourTables(int *redTable, int *greenTable, int *blueTable, TextureImage *format)
{
    int index;
    int blueColour;
    int green[1];
    int redColour[1];

    redColour[0] = -0x1000000;
    green[0] = -0x1000000;
    blueColour = -0x1000000;
    for (index = 0; index < 2; index++) {
        redTable[index] = PackColour(redColour[0], format);
        greenTable[index] = PackColour(green[0], format);
        blueTable[index] = PackColour(blueColour, format);
    }
    for (index = 0; index < 256; index++) {
        *(u8 *)((char *)redColour + 2) = index;
        *(u8 *)((char *)green + 1) = index;
        *(u8 *)&blueColour = index;
        redTable[index + 2] = PackColour(redColour[0], format);
        greenTable[index + 2] = PackColour(green[0], format);
        blueTable[index + 2] = PackColour(blueColour, format);
    }
    for (index = 0; index < 2; index++) {
        *(u8 *)((char *)redColour + 2) = 255;
        *(u8 *)((char *)green + 1) = 255;
        *(u8 *)&blueColour = 255;
        redTable[index + 258] = PackColour(redColour[0], format);
        greenTable[index + 258] = PackColour(green[0], format);
        blueTable[index + 258] = PackColour(blueColour, format);
    }
}

/* WHAT IT DOES: Turns a pixel into a colour of 32 bits.
 * HOW: With a palette the pixel is the number of the colour; a number that is too high gives
 *      yellow. Otherwise each colour is cut out by its mask and scaled to 255. Alpha is 255
 *      when the format has none.
 * Entry: the pixel and its format.
 * Exit: the colour, with alpha in the top byte and blue in the lowest. */
/* @implements 0x00685BA4 ff7 UnpackColour */
int UnpackColour(u32 pixel, TextureImage *format)
{
    int colour[1];

    if (format->isPaletted) {
        colour[0] = -0x10000;
        if (pixel < (int)*(void **)&format->paletteSize && format->paletteColours) {
            colour[0] = *(int *)((char *)format->paletteColours + pixel * 4);
        }
    } else {
        *(u8 *)((char *)colour + 2) = ((pixel & format->imageHeight) >> format->redShift) * 255 / format->redMax;
        *(u8 *)((char *)colour + 1) = ((pixel & format->greenMask) >> format->greenShift) * 255 / format->greenMax;
        *(u8 *)colour = ((pixel & format->blueMask) >> format->blueShiftOrColours) * 255 / format->blueMax;
        if (format->imageWidth > 0) {
            *(u8 *)((char *)colour + 3) = ((pixel & format->alphaMaskOrPalette) >> format->alphaShift) * 255 / format->alphaMax;
        } else {
            *(u8 *)((char *)colour + 3) = 255;
        }
    }
    return colour[0];
}

/* WHAT IT DOES: Turns a pixel into a colour of 32 bits and may choose among several palettes.
 * HOW: With a palette the number of the palette times its size is added to the pixel; a number
 *      that is too high gives yellow. Otherwise each colour is cut out by its mask and scaled
 *      to 255. Alpha is 255 when the format has none.
 * Entry: the pixel, the number of the palette and the format.
 * Exit: the colour, with alpha in the top byte and blue in the lowest. */
/* @implements 0x00685C80 ff7 UnpackPalettePixel */
int UnpackPalettePixel(u32 pixel, int paletteNumber, PalettedPixelFormat *format)
{
    int colour[1];

    if (format->hasPalette) {
        colour[0] = -0x10000;
        if (format->colours) {
            pixel += paletteNumber * format->coloursPerPalette;
            if (pixel < format->colourCount) {
                colour[0] = format->colours[pixel];
            }
        }
    } else {
        *(u8 *)((char *)colour + 2) = ((pixel & format->redMask) >> format->redShift) * 255 / format->redMax;
        *(u8 *)((char *)colour + 1) = ((pixel & format->greenMask) >> format->greenShift) * 255 / format->greenMax;
        *(u8 *)colour = ((pixel & format->blueMask) >> format->blueShift) * 255 / format->blueMax;
        if (format->alphaBits > 0) {
            *(u8 *)((char *)colour + 3) = ((pixel & format->alphaMask) >> format->alphaShift) * 255 / format->alphaMax;
        } else {
            *(u8 *)((char *)colour + 3) = 255;
        }
    }
    return colour[0];
}

/* WHAT IT DOES: Chooses the texture format that suits an image.
 * HOW: The list of formats of the device is walked with three callbacks: IsPaletteTextureFormat
 *      for formats with a palette, IsDirectTextureFormat and IsScreenTextureFormat for formats
 *      without. The bits 0, 1 and 2 of the options ask for one of them each. When none was
 *      asked for or found, all three are tried in that order, and the near match of the second
 *      is kept as a way out. A test that would try the palette only for images with several
 *      palettes is overruled. Each empty if (0) is a test the compiler left out: no code of it
 *      is left, only a gap in the order the registers are used.
 * Entry: the options whose flags count, or 0; the image; the graphics record with the list of
 *        formats.
 * Exit: the format found, or 0. */
/* @implements 0x00685D6E ff7 FindTextureFormat */
int FindTextureFormat(GraphicsLoadOptions *options, TextureImage *image, GraphicsState *state)
{
    int thisTriesPalette;
    int ownChosen;
    int askedKinds;
    FormatSearch *searchLink;
    FormatSearch *search;
    int formats;
    int theSearchSpace[5];

    askedKinds = 0;
    if (options) {
        askedKinds = options->flags;
    }
    ownChosen = 0;
    search = (FormatSearch *)theSearchSpace;
    if (0) {
        LogText("FIND TEXTURE FORMAT\n");
    }
    if (state) {
        formats = (int)state->textureFormats;
        if (formats) {
            ClearMemory(20, (int)search);
            search->image = image;
            searchLink = search;
            if (askedKinds & 1) {
                ForEachListItemNested((void *)IsPaletteTextureFormat, (int)&searchLink, (void *)formats);
            }
            if (!search->found && askedKinds & 2) {
                ClearMemory(20, (int)search);
                search->image = image;
                ForEachListItemNested((void *)IsDirectTextureFormat, (int)&searchLink, (void *)formats);
            }
            if (!search->found && askedKinds & 4) {
                ClearMemory(20, (int)search);
                search->image = image;
                ForEachListItemNested((void *)IsScreenTextureFormat, (int)&searchLink, (void *)formats);
            }
            if (!search->found) {
                thisTriesPalette = 0;
                if (image->paletteCount > 1) {
                    thisTriesPalette = 1;
                }
                thisTriesPalette = 1;
                if (thisTriesPalette) {
                    ForEachListItemNested((void *)IsPaletteTextureFormat, (int)&searchLink, (void *)formats);
                }
                if (0) {
                    /* left out by the compiler */
                }
                if (thisTriesPalette && search->found) {
                    ownChosen = search->foundFormat;
                } else {
                    ClearMemory(20, (int)search);
                    search->image = image;
                    ForEachListItemNested((void *)IsDirectTextureFormat, (int)&searchLink, (void *)formats);
                    if (search->found) {
                        ownChosen = search->foundFormat;
                    } else {
                        ownChosen = search->nearMatch;
                        ForEachListItemNested((void *)IsScreenTextureFormat, (int)&searchLink, (void *)formats);
                        if (search->found) {
                            ownChosen = search->foundFormat;
                        }
                    }
                }
            } else {
                ownChosen = search->foundFormat;
            }
        }
    }
    if (0) {
        LogText("AFTER FIND TEXTURE FORMAT\n");
    }
    return ownChosen;
}

/* WHAT IT DOES: Is the callback that looks for a texture format without a palette.
 * HOW: The last format without a palette is noted as a near match. The answer is the first one
 *      whose bits per pixel, green bits and alpha bits lie between the limits of the image. An
 *      image that refuses such formats is passed over. The log lines for it are switched off.
 * Entry: the format, and the address of the pointer to the search record.
 * Exit: 0 to stop, when the format was found, 1 to go on. The search record holds the count,
 *        the near match and the answer. */
/* @implements 0x00685F72 ff7 IsDirectTextureFormat */
int IsDirectTextureFormat(TriedDirectFormat *format, int *searchLink)
{
    int theLine[50];
    DirectFormatLimits *image;
    DirectFormatSearch *search;
    int answer;

    answer = 0;
    if (format) {
        answer = 1;
        search = (DirectFormatSearch *)*searchLink;
        search->triedCount++;
        image = search->image;
        if (image) {
            if (0) {
                LogText("TEXTURE FORMAT CALLBACK\n");
                sprintf((int)theLine, (int)"PALETTE %d BITS %d RGBA %d:%d:%d:%d \n", format->hasPalette, format->bitsPerPixel, format->redBits, format->greenBits, format->blueBits, format->alphaBits);
                LogText((char *)theLine);
            }
            if (image->paletteOnly) {
            } else {
                if (!format->hasPalette) {
                    search->nearMatch = format;
                }
                if (format->bitsPerPixel >= image->minBitsPerPixel && (format->bitsPerPixel <= image->maxBitsPerPixel && (format->greenBits >= image->minColourBits && (format->greenBits <= image->maxColourBits && (format->alphaBits >= image->minAlphaBits && format->alphaBits <= image->maxAlphaBits))))) {
                    search->found = 1;
                    search->foundFormat = format;
                    answer = 0;
                    if (0) {
                        LogText("FOUND TEXTURE FORMAT\n");
                    }
                    if (0) {
                        sprintf((int)theLine, (int)"PALETTE %d BITS %d RGBA %d:%d:%d:%d\n", format->hasPalette, format->bitsPerPixel, format->redBits, format->greenBits, format->blueBits, format->alphaBits);
                        LogText((char *)theLine);
                    }
                }
            }
        } else {
            LogText("INVALID TEXTURE DATA POINTER\n");
        }
    }
    return answer;
}

/* WHAT IT DOES: Is the callback that looks for the texture format that is like the screen.
 * HOW: Only an image that does not refuse such formats is looked at. A format with enough bits
 *      per pixel and the depth of the screen is noted as a near match. It is the answer when
 *      its number of green bits lies between the limits of the image and its red, green and
 *      blue bits are those of the screen. The log lines for it are switched off. Each empty if
 *      (0) is a test the compiler left out: no code of it is left, only a gap in the order the
 *      registers are used.
 * Entry: the format, and the address of the pointer to the search record.
 * Exit: 0 to stop, when the format was found or there is nothing to look with, 1 to go on. The
 *        search record holds the count, the near match and the answer. */
/* @implements 0x0068613A ff7 IsScreenTextureFormat */
int IsScreenTextureFormat(TriedScreenFormat *format, int *searchLink)
{
    int theLine[50];
    ScreenFormatLimits *image;
    ScreenFormatSearch *theSearch;
    int goOn;
    GraphicsState *state;

    state = GetGraphicsState();
    goOn = 0;
    if (state && format) {
        goOn = 1;
        theSearch = (ScreenFormatSearch *)*searchLink;
        if (0) {
            LogText("TEXTURE FORMAT CALLBACK 2\n");
        }
        theSearch->triedCount++;
        image = theSearch->image;
        if (image) {
            if (0) {
                sprintf((int)theLine, (int)"2 PALETTE %d BITS %d RGBA %d:%d:%d:%d \n", format->hasPalette, format->bitsPerPixel, format->redBits, format->greenBits, format->blueBits, format->alphaBits);
                LogText((char *)theLine);
            }
            if (image->paletteOnly) {
                if (0) {
                    /* left out by the compiler */
                }
            } else if (format->bitsPerPixel >= image->minBitsPerPixel && format->bitsPerPixel == state->screenBits) {
                theSearch->nearMatch = format;
                if (format->greenBits >= image->minColourBits && (format->greenBits <= image->maxColourBits && (state->screenRedBits == format->redBits && (state->screenGreenBits == format->greenBits && state->screenBlueBits == format->blueBits)))) {
                    theSearch->found = 1;
                    theSearch->foundFormat = format;
                    goOn = 0;
                    if (0) {
                        LogText("FOUND TEXTURE FORMAT\n");
                    }
                }
            }
        } else {
            LogText("INVALID TEXTURE DATA POINTER\n");
        }
    }
    return goOn;
}

/* WHAT IT DOES: Is the callback that looks for a texture format with a palette.
 * HOW: The answer is the first one with a palette whose pixels have at least as many bits as
 *      those of the image. The log lines for it are switched off.
 * Entry: the format, and the address of the pointer to the search record.
 * Exit: 0 to stop, when the format was found, 1 to go on. The search record holds the count and
 *        the answer. */
/* @implements 0x006862CC ff7 IsPaletteTextureFormat */
int IsPaletteTextureFormat(TriedPaletteFormat *format, int *searchLink)
{
    int theLine[50];
    PaletteFormatLimits *image;
    PaletteFormatSearch *search;
    int answer;

    answer = 0;
    if (format) {
        answer = 1;
        search = (PaletteFormatSearch *)*searchLink;
        search->triedCount++;
        image = search->image;
        if (image) {
            if (0) {
                LogText("TEXTURE FORMAT CALLBACK\n");
                sprintf((int)theLine, (int)"PALETTE %d BITS %d RGBA %d:%d:%d:%d \n", format->hasPalette, format->bitsPerPixel, format->redBits, format->greenBits, format->blueBits, format->alphaBits);
                LogText((char *)theLine);
            }
            if (format->hasPalette && image->bitsPerPixel <= format->bitsPerPixel) {
                search->found = 1;
                search->foundFormat = format;
                answer = 0;
                if (0) {
                    LogText("FOUND TEXTURE FORMAT\n");
                }
                if (0) {
                    sprintf((int)theLine, (int)"PALETTE %d BITS %d RGBA %d:%d:%d:%d\n", format->hasPalette, format->bitsPerPixel, format->redBits, format->greenBits, format->blueBits, format->alphaBits);
                    LogText((char *)theLine);
                }
            }
        } else {
            LogText("INVALID TEXTURE DATA POINTER\n");
        }
    }
    return answer;
}

/* WHAT IT DOES: Frees the palette of a texture.
 * HOW: Frees the palette with its tables and forgets it.
 * Entry: the texture; it may be 0.
 * Exit: nothing. */
/* @implements 0x00686427 ff7 FreeTexturePalette */
void FreeTexturePalette(TextureOrDeviceCaps *texture)
{
    if (texture) {
        FreePalette((GraphicsPaletteOrRect *)texture->palette);
        texture->palette = 0;
    }
}

/* WHAT IT DOES: Makes the palette of a texture from the palette of its image.
 * HOW: Hands on the kind of the texture, the bits of a pixel, the number of colours in one
 *      palette, the number of all colours and the colours. The marks that tell which palettes
 *      have a colour that is left out come along.
 * Entry: the bits of a pixel, the image and the texture.
 * Exit: the palette, which the texture holds too, or 0 when the image has no palette or it
 *        could not be made. */
/* @implements 0x00686451 ff7 CreateTexturePalette */
GraphicsPaletteOrRect *CreateTexturePalette(int bitsPerPixel, TextureImage *image, TextureOrDeviceCaps *texture)
{
    GraphicsPaletteOrRect *palette;

    palette = 0;
    if (image->blueShiftOrColours > 0) {
        palette = CreatePalette(*(int *)((char *)image + 44), bitsPerPixel, image->paletteLength, image->blueShiftOrColours, (int *)image->redDropOrPalette);
        if (palette) {
            *(int *)((char *)palette + 28) = image->hasPaletteFlags;
            *(void **)&palette->largestY = (void *)image->paletteFlags;
            texture->palette = (int)palette;
        }
    }
    return palette;
}

/* WHAT IT DOES: Copies an image into a texture of another pixel format.
 * HOW: Every pixel is first made a colour of 32 bits: through the palette for one byte, through
 *      the masks of the source for two, three and four bytes. An alpha of 254 is replaced by
 *      the reference alpha of the image when that is not negative. A visible black pixel
 *      becomes 1,1,1 unless the image forbids it, so that it stays apart from the colour that
 *      stands for transparent. The colour is then packed for the target, which is written with
 *      its own pixel size and line length. Each empty if (0) is a test the compiler left out:
 *      no code of it is left, only a gap in the order the registers are used.
 * Entry: the image, the pixel format of the target and its first line.
 * Exit: the target holds the image. */
/* @implements 0x006864C7 ff7 CopyImageToFormat */
void CopyImageToFormat(TextureImage *image, TextureImage *format, PixelBytes *pixels)
{
    int fourByteColour;
    int thisThreeByteColour;
    int twoByteColour;
    int paletteColour;
    int liftsBlackHeld;
    PixelBytes *targetKept;
    u8 threeBytes[4];
    int onePixel;
    int rowNow;
    int column;
    SourcePixelBytes *source;
    int work[2];

    if (image) {
        source = (SourcePixelBytes *)image->pixels;
        work[1] = (int)pixels;
        for (rowNow = 0; rowNow < image->imageHeight; rowNow++) {
            targetKept = (PixelBytes *)work[1];
            for (column = 0; column < image->imageWidth; column++) {
                switch ((u32)image->imagePixelBytes) {
                case 1:
                    paletteColour = UnpackPalettePixel(source->lowByte, image->paletteNumber, (PalettedPixelFormat *)((int)image + 60));
                    work[0] = paletteColour;
                    break;
                case 2:
                    twoByteColour = UnpackColour(*(u16 *)source, (TextureImage *)((int)image + 60));
                    work[0] = twoByteColour;
                    break;
                case 3:
                    threeBytes[0] = source->lowByte;
                    threeBytes[1] = source->middleByte;
                    threeBytes[2] = source->highByte;
                    threeBytes[3] = 0;
                    thisThreeByteColour = UnpackColour(*(int *)threeBytes, (TextureImage *)((int)image + 60));
                    work[0] = thisThreeByteColour;
                    break;
                case 4:
                    fourByteColour = UnpackColour(*(int *)source, (TextureImage *)((int)image + 60));
                    work[0] = fourByteColour;
                }
                if (*(int *)((char *)work + 3) & 0xff) {
                    liftsBlackHeld = !image->keepsBlack;
                    if ((*(int *)((char *)work + 3) & 0xff) == 254 && image->blendAlpha >= 0) {
                        *(u8 *)((char *)work + 3) = image->blendAlpha;
                    }
                    if (0) {
                        /* left out by the compiler */
                    }
                    if (liftsBlackHeld && ((*(int *)((char *)work + 2) & 0xff) < 1 && ((*(int *)((char *)work + 1) & 0xff) < 1 && (work[0] & 0xff) < 1))) {
                        *(u8 *)((char *)work + 2) = 1;
                        *(u8 *)((char *)work + 1) = 1;
                        *(u8 *)work = 1;
                    }
                }
                onePixel = PackColour(work[0], format);
                switch ((u32)*(int *)((char *)format + 44)) {
                case 1:
                    targetKept->lowByte = onePixel;
                    break;
                case 2:
                    *(s16 *)targetKept = onePixel;
                    break;
                case 3:
                    targetKept->lowByte = work[0];
                    targetKept->middleByte = *(u8 *)((char *)work + 1);
                    targetKept->highByte = *(u8 *)((char *)work + 2);
                    break;
                case 4:
                    *(int *)targetKept = onePixel;
                }
                *(int *)&source += image->imagePixelBytes;
                *(int *)&targetKept += *(int *)((char *)format + 44);
            }
            work[1] += *(int *)((char *)format + 8);
        }
    }
}

/* WHAT IT DOES: Copies an image into the surface of a texture.
 * HOW: Locks the surface and works out its pixel format. With a palette of 16 colours two
 *      pixels go in a byte, with 256 colours one, and both are copied as they are. Without a
 *      palette the colours are turned into the format of the surface. A line for the log with
 *      the size is switched off.
 * Entry: the image, the description of the surface and the surface.
 * Exit: the surface holds the image and is unlocked again. Nothing is copied when the lock
 *        fails. */
/* @implements 0x00686744 ff7 CopyImageToSurface */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void CopyImageToSurface(TextureImage *image, TextureOrDeviceCaps *description, int *surface)
{
    u8 packedPair;
    s16 theTwoPixels;
    int myHasPalette;
    PixelBytes *target;
    s16 *pixelIn;
    PixelBytes *curTargetLine;
    int logsSize;
    int lockSpace[27];
    int lockLeft;
    int thisLockTop;
    int right;
    int theLockBottom;
    int curLockEvent;
    int rowNow;
    int column;
    int theSurfaceFormat;
    int rows;
    int myPitch;
    int thisUnused;
    int formatPaletteValue;
    int unused[5];
    int surfaceBits;
    int myPixelBytes;
    int unusedNow[20];
    GraphicsState *ownState;
    int line[50];
    LockedTextureSurface *locked;

    logsSize = 0;
    lockLeft = 0;
    thisLockTop = 0;
    right = image->imageWidth;
    theLockBottom = image->imageHeight;
    curLockEvent = 0;
    locked = (LockedTextureSurface *)lockSpace;
    memset(locked, 0, 108);
    locked->descriptionSize = 108;
    if (CheckDirectXResult(((Com25_4 *)surface)->m25((int)&lockLeft, (int)locked, 1, curLockEvent), "C:\\lib\\src\\graphics\\dx_graph.cpp", 917)) {
        ClearMemory(128, (int)&theSurfaceFormat);
        theSurfaceFormat = image->imageWidth;
        rows = image->imageHeight;
        myPitch = locked->pitch;
        ReadPixelFormat((TextureOrDeviceCaps *)((int)description + 72), (TextureImage *)&theSurfaceFormat);
        pixelIn = (s16 *)image->pixels;
        curTargetLine = (PixelBytes *)locked->pixels;
        if (logsSize) {
            sprintf((int)line, (int)"TEXTURE WIDTH %d HEIGHT %d\n", theSurfaceFormat, rows);
            LogText((char *)line);
        }
        ownState = GetGraphicsState();
        myHasPalette = formatPaletteValue;
        if (myHasPalette) {
            switch (surfaceBits) {
            case 4:
                for (rowNow = 0; rowNow < rows; rowNow++) {
                    target = curTargetLine;
                    for (column = 0; column < theSurfaceFormat; column += 2) {
                        theTwoPixels = *pixelIn;
                        packedPair = JoinPixelPair(theTwoPixels);
                        target->lowByte = packedPair;
                        pixelIn++;
                        (*(int *)&target)++;
                    }
                    *(int *)&curTargetLine += myPitch;
                }
                break;
            case 8:
                for (rowNow = 0; rowNow < rows; rowNow++) {
                    target = curTargetLine;
                    for (column = 0; column < theSurfaceFormat; column++) {
                        target->lowByte = *pixelIn;
                        *(int *)&pixelIn += image->imagePixelBytes;
                        *(int *)&target += myPixelBytes;
                    }
                    *(int *)&curTargetLine += myPitch;
                }
            }
        } else {
            CopyImageToFormat(image, (TextureImage *)&theSurfaceFormat, curTargetLine);
        }
        CheckDirectXResult(((Com32_1 *)surface)->m32(locked->pixels), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x458);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts two pixels of 4 bits into one byte.
 * HOW: The pixel of the low byte gets the low half, the one of the high byte the high half.
 * Entry: two pixels of one byte each.
 * Exit: the byte with both. */
/* @implements 0x00686AA0 ff7 JoinPixelPair */
u8 JoinPixelPair(u16 pair)
{
    u8 joined;

    joined = pair & 0xf | (pair & 0xf00) >> 4;
    return joined;
}

/* WHAT IT DOES: Releases the surfaces and the palette of a texture.
 * HOW: Releases the surface the device draws from with its texture interface, then the first
 *      surface with its own, and frees the palette.
 * Entry: the texture; it may be 0.
 * Exit: the texture is empty; its format and its image are still noted. */
/* @implements 0x00686ACD ff7 ReleaseTextureSurfaces */
void ReleaseTextureSurfaces(TextureOrDeviceCaps *texture)
{
    if (texture) {
        if (texture->deviceSurface) {
            ((Com2_0 *)texture->deviceSurface)->m2();
            texture->deviceSurface = 0;
        }
        if (texture->widthOrCaps) {
            ((Com2_0 *)texture->widthOrCaps)->m2();
        }
        texture->widthOrCaps = 0;
        if (texture->sizeOrSurface) {
            ((Com2_0 *)texture->sizeOrSurface)->m2();
            texture->sizeOrSurface = 0;
        }
        if (texture->flagsOrTexture) {
            ((Com2_0 *)texture->flagsOrTexture)->m2();
            texture->flagsOrTexture = 0;
        }
        FreeTexturePalette(texture);
    }
}

/* WHAT IT DOES: Releases the surfaces of a texture. It is the entry of the driver's table for
 *      that.
 * HOW: Releases the surface the device draws from with its texture interface, then the first
 *      surface with its own. The palette is left to the caller.
 * Entry: the surfaces at the start of the texture; it may be 0.
 * Exit: the texture has no surfaces. */
/* @implements 0x00686B78 ff7 UnloadDirect3dTexture */
void UnloadDirect3dTexture(TextureSurfaces *surfaces)
{
    if (surfaces) {
        if (surfaces->deviceSurface) {
            ((Com2_0 *)surfaces->deviceSurface)->m2();
            surfaces->deviceSurface = 0;
        }
        if (surfaces->deviceTexture) {
            ((Com2_0 *)surfaces->deviceTexture)->m2();
        }
        surfaces->deviceTexture = 0;
        if (surfaces->systemSurface) {
            ((Com2_0 *)surfaces->systemSurface)->m2();
            surfaces->systemSurface = 0;
        }
        if (surfaces->systemTexture) {
            ((Com2_0 *)surfaces->systemTexture)->m2();
            surfaces->systemTexture = 0;
        }
    }
}

/* WHAT IT DOES: Frees a texture.
 * HOW: Lets the driver release the surfaces, then frees the palette and the record.
 * Entry: the texture; it may be 0.
 * Exit: nothing. */
/* @implements 0x00686C17 ff7 FreeTexture */
void FreeTexture(TextureOrDeviceCaps *texture)
{
    DriverTable *driver;

    if (texture) {
        driver = GetDriverTable(GetGraphicsState());
        ((int (*)(int))driver->unloadTexture)((int)texture);
        FreeTexturePalette(texture);
        FreeMemory((int)texture, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x4bd);
    }
}

/* WHAT IT DOES: Gives a texture back and frees it when nobody uses it any more.
 * HOW: Looks for the texture in the registry of texture files. When it is found its count goes
 *      down, and the texture is freed at 0; the entry goes too when nobody uses the image
 *      either. A texture that is not in the registry is freed at once.
 * Entry: the texture; it may be 0.
 * Exit: nothing. */
/* @implements 0x00686C65 ff7 ReleaseTexture */
void ReleaseTexture(TextureOrDeviceCaps *texture)
{
    PolygonSet *found;
    PolygonSet *fileEntry;
    TextureOrDeviceCaps *ownWanted;
    GraphicsState *state;

    state = GetGraphicsState();
    if (texture) {
        ownWanted = texture;
        found = FindInRegistryByKeys(1, (int)ownWanted, (int)FileEntryHoldsObject, state->textureFiles);
        fileEntry = found;
        if (fileEntry) {
            fileEntry->textureUsers--;
            if (fileEntry->textureUsers <= 0) {
                FreeTexture((TextureOrDeviceCaps *)fileEntry->textureOrKind);
                if (fileEntry->partOrUserCount <= 0) {
                    RemoveFromRegistry(fileEntry, state->textureFiles);
                }
            }
        } else {
            FreeTexture(texture);
        }
    }
}

/* WHAT IT DOES: Allocates an empty record for a texture.
 * HOW: Takes 160 cleared bytes.
 * Entry: nothing.
 * Exit: the record, or 0 without memory. */
/* @implements 0x00686D07 ff7 NewTextureRecord */
TextureOrDeviceCaps *NewTextureRecord(void)
{
    int texture;

    texture = (int)AllocateClearedMemory(1, 160, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x4e6);
    return (TextureOrDeviceCaps *)texture;
}

/* WHAT IT DOES: Makes a texture from an image. It is the entry of the driver's table for that.
 * HOW: Makes a surface in system memory with the format, copies the image into it and makes the
 *      palette when the format has one. An image with a colour that is left out gives its
 *      surfaces the colour key. A second surface is made where the device wants it, and the
 *      texture is loaded into it from the first one, which is then released. With the Direct3D
 *      5 interface the handle of the texture is asked for; without that interface the texture
 *      counts as failed. A log line about the place of the texture is switched off.
 * Entry: a texture to use again or 0, the image and the format.
 * Exit: the texture, or 0 when something failed; what was made is freed then. */
/* @implements 0x00686D2E ff7 LoadDirect3dTexture */
TextureOrDeviceCaps *LoadDirect3dTexture(TextureOrDeviceCaps *texture, TextureImage *image, TextureImage *format)
{
    int gotHandleWord;
    int paletteFailed;
    int deviceRecordRoom[27];
    int systemRecord[27];
    TextureOrDeviceCaps *deviceDescription;
    int loaded;
    GraphicsState *state;
    int palette;
    TextureOrDeviceCaps *mySystemDescription;

    loaded = 0;
    deviceDescription = (TextureOrDeviceCaps *)deviceRecordRoom;
    mySystemDescription = (TextureOrDeviceCaps *)systemRecord;
    state = GetGraphicsState();
    if (state && format) {
        if (!texture) {
            texture = NewTextureRecord();
        }
        if (texture) {
            texture->textureImage = image;
            texture->textureFormat = format;
            *(Block108 *)mySystemDescription = *(Block108 *)format->surfaceDescription;
            mySystemDescription->pixelFormatSize = 32;
            mySystemDescription->flagsOrTexture = 0x1007;
            mySystemDescription->surfaceKinds = 0x1800;
            mySystemDescription->widthOrCaps = image->imageWidth;
            mySystemDescription->deviceSurface = (int *)image->imageHeight;
            *(Block108 *)deviceDescription = *(Block108 *)format->surfaceDescription;
            deviceDescription->pixelFormatSize = 32;
            deviceDescription->flagsOrTexture = 0x1007;
            deviceDescription->surfaceKinds = 0x4001000;
            deviceDescription->widthOrCaps = image->imageWidth;
            deviceDescription->deviceSurface = (int *)image->imageHeight;
            paletteFailed = 0;
            if (CheckDirectXResult(((Com6_3 *)state->directDraw)->m6((int)mySystemDescription, (int)texture, 0), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x52a)) {
                CopyImageToSurface(image, mySystemDescription, (int *)*(int *)texture);
                if (*(int *)((char *)image + 8)) {
                    SetSurfaceColourKey(state->surfaceColourKey, (int *)*(int *)texture);
                }
                palette = 0;
                if (*(int *)((char *)format + 16)) {
                    palette = (int)CreateTexturePalette(*(int *)((char *)format + 40), image, texture);
                    if (palette) {
                        texture->palette = palette;
                    } else {
                        paletteFailed = 1;
                    }
                }
                if (!paletteFailed && (*(int *)texture && (CheckDirectXResult(((Com0_2 *)*(int *)texture)->m0((int)direct3DTexture2InterfaceId, (int)texture + 4), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x549) && CheckDirectXResult(((Com6_3 *)state->directDraw)->m6((int)deviceDescription, (int)texture + 8, 0), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x54c)))) {
                    if (*(int *)((char *)format + 16) && palette) {
                        AttachPaletteToSurface((GraphicsPaletteOrRect *)palette, (int *)*(int *)((char *)texture + 8));
                    }
                    if (*(int *)((char *)image + 8)) {
                        SetSurfaceColourKey(state->surfaceColourKey, (int *)*(int *)((char *)texture + 8));
                    }
                    if (*(int *)((char *)texture + 8) && (CheckDirectXResult(((Com0_2 *)*(int *)((char *)texture + 8))->m0((int)direct3DTexture2InterfaceId, (int)texture + 12), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x564) && CheckDirectXResult(((Com5_1 *)*(int *)((char *)texture + 12))->m5(*(int *)((char *)texture + 4)), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x567))) {
                        gotHandleWord = 0;
                        if (state->useDirect3d2) {
                            gotHandleWord = 0;
                            if (CheckDirectXResult(((Com3_2 *)*(int *)((char *)texture + 12))->m3((int)state->d3dDevice2, (int)texture + 124), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x577)) {
                                gotHandleWord = 1;
                            }
                        }
                        if (gotHandleWord) {
                            texture->redMaskOrSize = 108;
                            if (CheckDirectXResult(((Com22_1 *)*(int *)((char *)texture + 8))->m22((int)texture + 16), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x580)) {
                                if (0) {
                                    if ((int)texture->loadedKinds & 0x4000) {
                                        LogText("TEXTURE LOADED INTO VIDEO MEMORY\n");
                                    } else {
                                        LogText("TEXTURE LOADED INTO SYSTEM MEMORY\n");
                                    }
                                }
                                loaded = 1;
                            }
                        }
                    }
                }
                if (*(int *)texture) {
                    ((Com2_0 *)*(int *)texture)->m2();
                    *(float *)&texture->sizeOrSurface = 0.0f;
                }
            }
        }
    }
    if (!loaded) {
        ReleaseTexture(texture);
        texture = 0;
    }
    return texture;
}

/* WHAT IT DOES: Loads a texture again whose surface was lost.
 * HOW: Restores the surface, then releases it all the same and makes the texture anew from its
 *      image. Palette 0 counts as shown.
 * Entry: the texture; it may be 0.
 * Exit: the texture, or 0 when it could not be made. */
/* @implements 0x00687155 ff7 RestoreLostTexture */
TextureOrDeviceCaps *RestoreLostTexture(TextureOrDeviceCaps *texture)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (texture && state) {
        CheckDirectXResult(((Com27_0 *)*(int *)((char *)texture + 8))->m27(), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x5b2);
        ReleaseTextureSurfaces(texture);
        texture = LoadDirect3dTexture(texture, texture->textureImage, texture->textureFormat);
        if (texture) {
            texture->shownPalette = 0;
        }
    }
    return texture;
}

/* WHAT IT DOES: Gives the texture of an image and makes it when nobody has asked for it yet.
 * HOW: When the image comes from a file it is in the registry of texture files, and all users
 *      share one texture: the first one makes it, the others only raise its count. An image
 *      that is not in the registry gets a texture of its own.
 * Entry: the options, which are not used, the image and the format.
 * Exit: the texture, or 0. */
/* @implements 0x006871DB ff7 GetTextureOfImage */
int GetTextureOfImage(int options, int image, int format)
{
    PolygonSet *found;
    int made;
    PolygonSet *fileEntry;
    DriverTable *driver;
    int sought;
    GraphicsState *ownState;

    made = 0;
    ownState = GetGraphicsState();
    if (image) {
        driver = GetDriverTable(ownState);
        sought = image;
        found = FindInRegistryByKeys(0, sought, (int)FileEntryHoldsObject, ownState->textureFiles);
        fileEntry = found;
        if (fileEntry) {
            if (fileEntry->textureUsers <= 0) {
                fileEntry->textureUsers = 1;
                made = ((int (*)(int, int, int))driver->loadTexture)(0, image, format);
                if (made) {
                    fileEntry->textureOrKind = made;
                }
            } else {
                fileEntry->textureUsers++;
                made = fileEntry->textureOrKind;
            }
        } else {
            made = ((int (*)(int, int, int))driver->loadTexture)(0, image, format);
        }
    }
    return made;
}

/* WHAT IT DOES: Finds a texture format for an image and makes the texture.
 * HOW: A value of the options that goes to the palette of the texture is noted in the image
 *      first.
 * Entry: the options, the image and the graphics record.
 * Exit: the texture, or 0. */
/* @implements 0x006872AC ff7 CreateTextureFromImage */
int CreateTextureFromImage(GraphicsLoadOptions *options, TextureImage *image, GraphicsState *state)
{
    int texture;
    int format;

    texture = 0;
    if (image && state) {
        *(int *)((char *)image + 44) = (int)options->paletteKind;
        format = FindTextureFormat(options, image, state);
        texture = GetTextureOfImage((int)options, (int)image, format);
    }
    return texture;
}

/* WHAT IT DOES: Frees the image of a texture with its pixels and palette.
 * HOW: Frees the copy in another format, the marks of left out colours, the palette, the pixels
 *      and the record.
 * Entry: the image; it may be 0.
 * Exit: nothing. */
/* @implements 0x00687306 ff7 FreeTextureImage */
void FreeTextureImage(TextureImage *image)
{
    if (image) {
        FreeMemory(image->convertedPixels, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x614);
        FreeMemory(image->paletteFlags, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x615);
        FreeMemory(image->redDropOrPalette, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x616);
        FreeMemory((int)image->pixels, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x617);
        FreeMemory((int)image, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x619);
    }
}

/* WHAT IT DOES: Gives the image of a texture back and frees it when nobody uses it any more.
 * HOW: Looks for the image in the registry of texture files. When it is found its count goes
 *      down, and the image is freed at 0; the entry goes too when nobody uses the texture
 *      either. An image that is not in the registry is freed at once.
 * Entry: the image; it may be 0.
 * Exit: nothing. */
/* @implements 0x00687398 ff7 ReleaseTextureImage */
void ReleaseTextureImage(int image)
{
    PolygonSet *found;
    PolygonSet *fileEntry;
    int ownWanted;
    GraphicsState *state;

    state = GetGraphicsState();
    if (image) {
        ownWanted = image;
        found = FindInRegistryByKeys(0, ownWanted, (int)FileEntryHoldsObject, state->textureFiles);
        fileEntry = found;
        if (fileEntry) {
            fileEntry->partOrUserCount--;
            if (fileEntry->partOrUserCount <= 0) {
                FreeTextureImage(fileEntry->heldObject);
                if (fileEntry->textureUsers <= 0) {
                    RemoveFromRegistry(fileEntry, state->textureFiles);
                }
            }
        } else {
            FreeTextureImage((TextureImage *)image);
        }
    }
}

/* WHAT IT DOES: Allocates an empty record for the image of a texture.
 * HOW: Takes 236 cleared bytes, the size of the head of a texture file. The version is 1, the
 *      reference alpha is 255, and another number is set to 4.
 * Entry: nothing.
 * Exit: the record, or 0 without memory. */
/* @implements 0x0068743A ff7 NewTextureImage */
TextureImage *NewTextureImage(void)
{
    TextureImage *image;

    image = (TextureImage *)AllocateClearedMemory(1, 236, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x643);
    if (image) {
        image->versionOrWidth = 1;
        image->blendAlpha = 255;
        image->blendMode = 4;
    }
    return image;
}

/* WHAT IT DOES: Reads the image of a texture from a file.
 * HOW: Reads the head of 236 bytes and clears the addresses in it, which mean nothing in a
 *      file. Only version 1 is read. Then follow the palette with 4 bytes a colour, the pixels
 *      and, when the head says so, one mark for each palette whether it has a colour that is
 *      left out.
 * Entry: the options, which say how the file is opened, and its name.
 * Exit: the image, or 0 when something could not be read. */
/* @implements 0x0068748A ff7 ReadTextureImage */
TextureImage *ReadTextureImage(GraphicsLoadOptions *options, int fileName)
{
    GameFile *file;
    int oneFailed;
    TextureImage *image;

    oneFailed = 1;
    image = NewTextureImage();
    if (image) {
        file = (GameFile *)OpenGameFileWithSettings(options, (void *)fileName);
        if (file) {
            if (ReadGameFile(236, (int)image, file)) {
                image->pixels = 0;
                image->convertedPixels = 0;
                image->paletteFlags = 0;
                image->redDropOrPalette = 0;
                if (*(int *)image == 1) {
                    oneFailed = 0;
                    if (image->alphaMaskOrPalette) {
                        image->redDropOrPalette = (int)ReadGameFileToNewMemory(4, image->blueShiftOrColours, file);
                        if (!image->redDropOrPalette) {
                            oneFailed = 1;
                        }
                    }
                    if (!oneFailed) {
                        image->pixels = (u8 *)ReadGameFileToNewMemory(image->imagePixelBytes, image->imageWidth * image->imageHeight, file);
                        if (!image->pixels) {
                            oneFailed = 1;
                        }
                    }
                    if (!oneFailed && image->hasPaletteFlags) {
                        image->paletteFlags = (int)ReadGameFileToNewMemory(1, image->paletteCount, file);
                        if (!image->paletteFlags) {
                            oneFailed = 1;
                        }
                    }
                }
            }
            CloseGameFile(file);
        }
    }
    if (oneFailed) {
        ReleaseTextureImage((int)image);
        image = 0;
    }
    return image;
}

/* WHAT IT DOES: Loads the image of a texture from a file, or gives the one that is already
 *      loaded.
 * HOW: Makes an entry with the name and looks for the same one in the registry of texture
 *      files. When it is there the image is shared and its count goes up; otherwise the file is
 *      read and the new entry goes in the registry with a count of 1. A failure is logged.
 *      Another log line is switched off.
 * Entry: the options and the name of the file.
 * Exit: the image, or 0. */
/* @implements 0x0068760D ff7 LoadTextureImage */
TextureImage *LoadTextureImage(GraphicsLoadOptions *options, int fileName)
{
    PolygonSet *found;
    int usageText[50];
    PolygonSet *old_entry_ref;
    int loaded;
    NewTextureFileEntry *fileEntry;
    GraphicsState *state;
    int line[50];

    loaded = 0;
    state = GetGraphicsState();
    fileEntry = (NewTextureFileEntry *)MakeFileEntry(0, (s8 *)fileName, 0);
    if (fileEntry) {
        found = FindInRegistry(fileEntry, (int)MatchFileEntries, state->textureFiles);
        old_entry_ref = found;
        if (old_entry_ref) {
            FreeFileEntry(fileEntry);
            old_entry_ref->partOrUserCount++;
            loaded = (int)old_entry_ref->heldObject;
            if (0) {
                sprintf((int)usageText, (int)"TEXTURE DATA %s USAGE %d\n", fileName, old_entry_ref->partOrUserCount);
                LogText((char *)usageText);
            }
        } else {
            loaded = (int)ReadTextureImage(options, fileName);
            if (loaded) {
                AddToRegistry(fileEntry, state->textureFiles);
                fileEntry->imageUsers = 1;
                *(int *)((char *)fileEntry + 20) = loaded;
            } else {
                FreeFileEntry(fileEntry);
            }
        }
    }
    if (!loaded) {
        sprintf((int)line, (int)"ERROR: COULD NOT LOAD TEXTURE DATA FILE %s\n", fileName);
        LogText((char *)line);
    }
    return (TextureImage *)loaded;
}

/* WHAT IT DOES: Writes the image of a texture to a file.
 * HOW: Writes the head of 236 bytes, the palette, the pixels and the marks of left out colours,
 *      in the order that ReadTextureImage expects. A palette without colours counts as a
 *      failure. A failure is logged.
 * Entry: the name of the file and the image.
 * Exit: 1 when all was written, 0 otherwise. */
/* @implements 0x00687798 ff7 SaveTextureImage */
int SaveTextureImage(MemoryBlock *fileName, TextureImage *image)
{
    WrittenGameFile *file;
    int failure;
    int line[50];
    int theReason;

    failure = 1;
    theReason = (int)noSaveReason;
    if (image && image->pixels) {
        file = (WrittenGameFile *)OpenGameFile(3, fileName);
        if (file) {
            if (WriteGameFile(236, (int)image, file)) {
                failure = 0;
                if (image->alphaMaskOrPalette && image->redDropOrPalette) {
                    if (image->blueShiftOrColours <= 0) {
                        theReason = (int)" NO PALETTE.";
                        failure = 1;
                    } else {
                        if (WriteGameFile(image->blueShiftOrColours * 4, image->redDropOrPalette, file)) {
                        } else {
                            failure = 1;
                        }
                    }
                }
                if (!failure) {
                    if (WriteGameFile(image->imagePixelBytes * image->imageWidth * image->imageHeight, (int)image->pixels, file)) {
                    } else {
                        failure = 1;
                    }
                }
                if (!failure && image->hasPaletteFlags) {
                    if (WriteGameFile(image->paletteCount, image->paletteFlags, file)) {
                    } else {
                        failure = 1;
                    }
                }
            }
            CloseGameFile(file);
        }
    }
    if (failure) {
        sprintf((int)line, (int)"ERROR: COULD NOT SAVE TEXTURE DATA TO FILE %s%s\n", (int)fileName, theReason);
        LogText((char *)line);
    }
    return !failure;
}

/* WHAT IT DOES: Writes an entry of the registry of texture files to the log and adds up the
 *      pixels.
 * HOW: Prints the name, the two counts of users and the size. An entry without an image is
 *      passed over.
 * Entry: the entry and the sum of the pixels so far.
 * Exit: always 1, to go on with the next entry; the sum has grown. */
/* @implements 0x00687954 ff7 LogTextureFile */
int LogTextureFile(TextureFileUsage *fileEntry, int *pixelTotal)
{
    LoggedTextureImage *image;
    int line[50];

    image = fileEntry->image;
    if (image) {
        sprintf((int)line, (int)"REGISTRY TEXTURE DATA FILE: %s  USAGE: %d %d W:%d H:%d \n", fileEntry->fileName, fileEntry->imageUsers, fileEntry->textureUsers, image->width, image->height);
        LogText((char *)line);
        *pixelTotal += image->width * image->height;
    }
    return 1;
}

/* WHAT IT DOES: Writes all entries of the registry of texture files to the log. Nothing calls
 *      it.
 * HOW: Walks the registry and prints the number of all pixels at the end.
 * Entry: the registry.
 * Exit: nothing. */
/* @implements 0x006879E6 ff7 LogTextureFiles */
void LogTextureFiles(int *registry)
{
    int pixelTotal;
    int line[50];

    pixelTotal = 0;
    ForEachInRegistry((int)LogTextureFile, (int)&pixelTotal, registry);
    sprintf((int)line, (int)"REGISTRY TEXTURE DATA TOTAL PIXEL SIZE: %d\n", pixelTotal);
    LogText((char *)line);
}

/* WHAT IT DOES: Writes colours into the palette of a texture and marks the shown palette as
 *      old.
 * HOW: Hands everything on to WritePalette; the number of the shown palette becomes -1, so that
 *      it is sent to the device again.
 * Entry: the first colour of the list that counts, the number of colours, the list, the first
 *        colour of the palette that is replaced, and the texture, which may be 0.
 * Exit: what WritePalette answers, or 0 when the texture has no palette. */
/* @implements 0x00687A3F ff7 WriteTexturePalette */
int WriteTexturePalette(int firstSource, int colourCount, int colours, int firstTarget, WritablePaletteTexture *texture)
{
    int result;

    result = 0;
    if (texture && texture->palette) {
        result = WritePalette(firstSource, colourCount, colours, firstTarget, texture->palette);
        texture->shownPalette = -1;
    }
    return result;
}

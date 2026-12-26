#include "game.h"

/* WHAT IT DOES: Turns a 16-bit PlayStation colour into a pixel of the screen.
 * HOW: Red and blue change places, and on a screen with 6 bits of green the green is moved up
 *      by a bit. For images without palettes (kind 2) a colour of 0 stays 0 and stands for no
 *      pixel, and the black with the top bit set becomes the darkest grey, so that it is not
 *      taken for none.
 * Entry: the colour, the kind of the image.
 * Exit: the pixel. */
/* @implements 0x00646BB0 ff7 ConvertPsxColour */
s16 ConvertPsxColour(u16 colour, int kind)
{
    s16 pixel;

    pixel = colour;
    switch (kind) {
    case 0:
    case 1:
        if (!screenIs565) {
            pixel = (colour & 0x1f) * 0x400 | colour & 0x3e0 | (colour & 0x7c00) >> 10;
        } else {
            pixel = (colour & 0x1f) * 0x800 | (colour & 0x3e0) * 2 | (colour & 0x7c00) >> 10;
        }
        break;
    case 2:
        if (!colour) {
            pixel = 0;
        } else if (colour == 0x8000) {
            if (!screenIs565) {
                pixel = 0x421;
            } else {
                pixel = 0x821;
            }
        } else if (!screenIs565) {
            pixel = (colour & 0x1f) * 0x400 | colour & 0x3e0 | (colour & 0x7c00) >> 10;
        } else {
            pixel = (colour & 0x1f) * 0x800 | (colour & 0x3e0) * 2 | (colour & 0x7c00) >> 10;
        }
    }
    return pixel;
}

/* WHAT IT DOES: Turns a 16-bit PlayStation colour into the opposite colour as a pixel of the
 *      screen.
 * HOW: Works only for images without palettes (kind 2); any other colour is given back as it
 *      is. Each part is taken from 255. Slips: green and blue keep bits above their 5, which
 *      run into the parts beside them, and on a screen with 6 bits of green the green is moved
 *      by 1 and not by 6 bits, and blue becomes 0.
 * Entry: the colour, the kind of the image.
 * Exit: the pixel. */
/* @implements 0x00646D22 ff7 ConvertPsxColourInverted */
s16 ConvertPsxColourInverted(u16 colour, int kind)
{
    s16 pixel;
    u8 green;
    u8 red;
    u8 theBlue;

    pixel = colour;
    switch (kind) {
    case 2:
        if (!colour) {
            pixel = 0;
        } else if (colour == 0x8000) {
            if (!screenIs565) {
                pixel = 0x421;
            } else {
                pixel = 0x821;
            }
        } else {
            red = 255 - colour & 0x1f;
            green = 255 - ((colour & 0x3e0) >> 5);
            theBlue = 255 - ((colour & 0x7c00) >> 10);
            if (!screenIs565) {
                pixel = red * 0x400 | green * 32 | theBlue;
            } else {
                pixel = red * 0x800 | green * 2 | theBlue >> 10;
            }
        }
    }
    return pixel;
}

/* WHAT IT DOES: Takes a 16-bit PlayStation colour apart into red, green and blue.
 * HOW: For images with palettes each part is brought to 0 to 255. For kind 2 the parts stay 0
 *      to 31, and green and blue go to each other's places; nothing uses that kind here.
 * Entry: the colour, the kind of the image, the places for the three parts.
 * Exit: the colour as it was. */
/* @implements 0x00646E35 ff7 SplitPsxColour */
s16 SplitPsxColour(u16 colour, int kind, u8 *red, u8 *green, u8 *blue)
{
    s16 result;

    result = colour;
    switch (kind) {
    case 0:
    case 1:
        *red = (colour & 0x1f) * 255 / 31;
        *green = ((colour & 0x3e0) >> 5) * 255 / 31;
        *blue = ((colour & 0x7c00) >> 10) * 255 / 31;
        break;
    case 2:
        *red = colour & 0x1f;
        *green = (colour & 0x7c00) >> 10;
        *blue = (colour & 0x3e0) >> 5;
    }
    return result;
}

/* WHAT IT DOES: Takes memory for the lists of black colours, one for each palette, and empties
 *      them.
 * HOW: Frees older lists first. Each list gets a count of 0 and 256, for none, as its first
 *      black colour.
 * Entry: the number of palettes.
 * Exit: nothing. */
/* @implements 0x00646F10 ff7 AllocPaletteBlackLists */
void AllocPaletteBlackLists(int count)
{
    u16 palette;

    FreePaletteBlackLists();
    if (!paletteBlackLists) {
        paletteBlackLists = (PaletteBlackList *)AllocateMemory(count * 0x40c, "C:\\FF7\\field\\src\\ad_pal.cpp", 166);
        if (paletteBlackLists) {
            for (palette = 0; palette < count; palette++) {
                paletteBlackLists[palette].listCount = count;
                paletteBlackLists[palette].blackCount = 0;
                paletteBlackLists[palette].firstBlack = 256;
            }
        }
    }
}

/* WHAT IT DOES: Gives the lists of black colours back.
 * HOW: Frees the block when there is one and sets its address to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00646FD0 ff7 FreePaletteBlackLists */
void FreePaletteBlackLists(void)
{
    if (paletteBlackLists) {
        FreeMemory((int)paletteBlackLists, "C:\\FF7\\field\\src\\ad_pal.cpp", 182);
        paletteBlackLists = 0;
    }
}

/* WHAT IT DOES: Takes over the palettes of a field: keeps each colour as a pixel of the screen,
 *      as red, green and blue, and with the way it is mixed.
 * HOW: With textures and a loaded field, colour 0 of a palette has to be the one that stands
 *      for no pixel. So the places of all colours that are 0 are listed, the first of them gets
 *      colour 0, and colour 0 becomes 0; this changes the source. Then each colour gets a kind:
 *      0 no pixel, 1 mixed (the top bit is set), 2 solid, 3 black. In fields 120 and 218 a blue
 *      of up to 20 with no red and green counts as black. For images without palettes only the
 *      kinds are stored.
 * Entry: the number of colours in a palette, the number of palettes, the colours, the kind.
 * Exit: 1, or 0 when there are no colours or no memory. */
/* @implements 0x00647000 ff7 SetFieldPalettes */
int SetFieldPalettes(u16 colours, u16 rows, u16 *source, int kind)
{
    u16 myBlackCount;
    u16 colour;
    u16 paletteVal;
    s16 firstColour;
    s16 unusedZero;

    myBlackCount = 0;
    unusedZero = 0;
    extraPaletteRows = 0;
    if (!source) {
        return 0;
    }
    if (kind == 2) {
        fieldImageKind = 2;
        paletteKind = 2;
        return 1;
    }
    extraPaletteRows = AllocateMemory(0x406, "C:\\FF7\\field\\src\\ad_pal.cpp", 205);
    if (!extraPaletteRows) {
        return 0;
    }
    fieldImageKind = 1;
    if (screenIs565) {
        palettesAre565 = 1;
    } else {
        palettesAre565 = 0;
    }
    paletteCount = rows;
    currentPalette = 0;
    paletteKind = kind;
    coloursPerPalette = colours;
    if (paletteColours) {
        FreeMemory((int)paletteColours, "C:\\FF7\\field\\src\\ad_pal.cpp", 220);
        paletteColours = 0;
    }
    if (fieldUsesHardware && fieldFileLoaded) {
        AllocPaletteBlackLists(rows);
        for (paletteVal = 0; paletteVal < rows; paletteVal++) {
            firstColour = source[paletteVal * colours];
            myBlackCount = 0;
            for (colour = 0; colour < colours; colour++) {
                if (!source[(paletteVal * colours + colour)]) {
                    *(int *)((char *)paletteBlackLists + paletteVal * 1036 + myBlackCount * 4 + 4) = colour;
                    if (!myBlackCount) {
                        source[(paletteVal * colours + colour)] = firstColour;
                        if (!colour) {
                            paletteBlackLists[paletteVal].firstBlack = 256;
                        } else {
                            paletteBlackLists[paletteVal].firstBlack = colour;
                        }
                    }
                    myBlackCount++;
                }
            }
            if (myBlackCount > 0) {
                source[paletteVal * colours] = 0;
                paletteBlackLists[paletteVal].blackCount = myBlackCount;
                paletteHasBlack[paletteVal] = 1;
            } else {
                paletteBlackLists[paletteVal].blackCount = 0;
                paletteHasBlack[paletteVal] = 0;
            }
        }
    }
    paletteColours = (FieldPaletteEntry *)AllocateMemory(rows * colours * 12 + 1, "C:\\FF7\\field\\src\\ad_pal.cpp", 256);
    if (!paletteColours) {
        return 0;
    }
    for (paletteVal = 0; paletteVal < rows; paletteVal++) {
        for (colour = 0; colour < colours; colour++) {
            paletteColours[paletteVal * colours + colour].isReplaced = 0;
            paletteColours[paletteVal * colours + colour].clearedByte = 0;
            if (!*(u16 *)((char *)source + (paletteVal * colours) * 2 + colour * 2)) {
                paletteColours[paletteVal * colours + colour].kind = 0;
                paletteColours[paletteVal * colours + colour].pixel = 0;
                paletteColours[paletteVal * colours + colour].red = 0;
                paletteColours[paletteVal * colours + colour].green = 0;
                paletteColours[paletteVal * colours + colour].blue = 0;
                paletteColours[paletteVal * colours + colour].alpha = 255;
            } else if (*(u16 *)((char *)source + (paletteVal * colours) * 2 + colour * 2) & 0x8000) {
                if (*(u16 *)((char *)source + (paletteVal * colours) * 2 + colour * 2) & 0x7fff) {
                    paletteColours[paletteVal * colours + colour].kind = 1;
                    paletteColours[paletteVal * colours + colour].pixel = ConvertPsxColour(*(s16 *)((char *)source + (paletteVal * colours) * 2 + colour * 2), kind);
                    SplitPsxColour(*(s16 *)((char *)source + (paletteVal * colours) * 2 + colour * 2), kind, (u8 *)((int)paletteColours + (paletteVal * colours + colour) * 12 + 2), (u8 *)((int)paletteColours + (paletteVal * colours + colour) * 12 + 3), (u8 *)((int)paletteColours + (paletteVal * colours + colour) * 12 + 4));
                    paletteColours[paletteVal * colours + colour].alpha = 255;
                } else {
                    paletteColours[paletteVal * colours + colour].kind = 3;
                    if (!screenIs565) {
                        paletteColours[paletteVal * colours + colour].pixel = 1;
                    } else {
                        paletteColours[paletteVal * colours + colour].pixel = 1;
                    }
                    paletteColours[paletteVal * colours + colour].alpha = 255;
                    paletteColours[paletteVal * colours + colour].red = 1;
                    paletteColours[paletteVal * colours + colour].green = 1;
                    paletteColours[paletteVal * colours + colour].blue = 1;
                }
            } else {
                paletteColours[paletteVal * colours + colour].kind = 2;
                paletteColours[paletteVal * colours + colour].pixel = ConvertPsxColour(*(s16 *)((char *)source + (paletteVal * colours) * 2 + colour * 2), kind);
                SplitPsxColour(*(s16 *)((char *)source + (paletteVal * colours) * 2 + colour * 2), kind, (u8 *)((int)paletteColours + (paletteVal * colours + colour) * 12 + 2), (u8 *)((int)paletteColours + (paletteVal * colours + colour) * 12 + 3), (u8 *)((int)paletteColours + (paletteVal * colours + colour) * 12 + 4));
                paletteColours[paletteVal * colours + colour].alpha = 255;
                if ((fieldNumber == 120 || fieldNumber == 218) && (!paletteColours[paletteVal * colours + colour].red && (!paletteColours[paletteVal * colours + colour].green && paletteColours[paletteVal * colours + colour].blue <= 20))) {
                    paletteColours[paletteVal * colours + colour].kind = 3;
                    if (!screenIs565) {
                        paletteColours[paletteVal * colours + colour].pixel = 0;
                    } else {
                        paletteColours[paletteVal * colours + colour].pixel = 0;
                    }
                    paletteColours[paletteVal * colours + colour].alpha = 255;
                    paletteColours[paletteVal * colours + colour].red = 0;
                    paletteColours[paletteVal * colours + colour].green = 0;
                    paletteColours[paletteVal * colours + colour].blue = 1;
                }
            }
        }
    }
    paletteWritten = 0;
    return 1;
}

/* WHAT IT DOES: Takes a rectangle of the field's palettes from the source again and marks its
 *      colours as replaced. Nothing is known to call it.
 * HOW: The same as in SetFieldPalettes, without the lists of black and the rule for two fields.
 * Entry: the rectangle in colours and palettes, the colours, the kind.
 * Exit: 1, or 0 when there is nothing to do. */
/* @implements 0x00647C29 ff7 ReplaceFieldColours */
int ReplaceFieldColours(PaletteArea *area, u16 *source, int kind)
{
    u16 colour;
    u16 palette;

    if (!source) {
        return 0;
    }
    if (kind == 2) {
        return 0;
    }
    if (!paletteColours) {
        return 0;
    }
    for (palette = area->firstPalette; palette < area->firstPalette + area->paletteCount; palette++) {
        for (colour = area->firstColour; colour < area->firstColour + area->colourCount; colour++) {
            paletteColours[palette * coloursPerPalette + colour].isReplaced = 1;
            if (!*(u16 *)((char *)source + (palette * coloursPerPalette) * 2 + colour * 2)) {
                paletteColours[palette * coloursPerPalette + colour].kind = 0;
                paletteColours[palette * coloursPerPalette + colour].pixel = 0;
                paletteColours[palette * coloursPerPalette + colour].red = 0;
                paletteColours[palette * coloursPerPalette + colour].green = 0;
                paletteColours[palette * coloursPerPalette + colour].blue = 0;
                paletteColours[palette * coloursPerPalette + colour].alpha = 255;
            } else if (*(u16 *)((char *)source + (palette * coloursPerPalette) * 2 + colour * 2) & 0x8000) {
                if (*(u16 *)((char *)source + (palette * coloursPerPalette) * 2 + colour * 2) & 0x7fff) {
                    paletteColours[palette * coloursPerPalette + colour].kind = 1;
                    paletteColours[palette * coloursPerPalette + colour].pixel = ConvertPsxColour(*(s16 *)((char *)source + (palette * coloursPerPalette) * 2 + colour * 2), kind);
                    SplitPsxColour(*(s16 *)((char *)source + (palette * coloursPerPalette) * 2 + colour * 2), kind, (u8 *)((int)paletteColours + (palette * coloursPerPalette + colour) * 12 + 2), (u8 *)((int)paletteColours + (palette * coloursPerPalette + colour) * 12 + 3), (u8 *)((int)paletteColours + (palette * coloursPerPalette + colour) * 12 + 4));
                    paletteColours[palette * coloursPerPalette + colour].alpha = 255;
                } else {
                    paletteColours[palette * coloursPerPalette + colour].kind = 3;
                    if (!screenIs565) {
                        paletteColours[palette * coloursPerPalette + colour].pixel = 1;
                    } else {
                        paletteColours[palette * coloursPerPalette + colour].pixel = 1;
                    }
                    paletteColours[palette * coloursPerPalette + colour].alpha = 255;
                    paletteColours[palette * coloursPerPalette + colour].red = 1;
                    paletteColours[palette * coloursPerPalette + colour].green = 1;
                    paletteColours[palette * coloursPerPalette + colour].blue = 1;
                }
            } else {
                paletteColours[palette * coloursPerPalette + colour].kind = 2;
                paletteColours[palette * coloursPerPalette + colour].pixel = ConvertPsxColour(*(s16 *)((char *)source + (palette * coloursPerPalette) * 2 + colour * 2), kind);
                SplitPsxColour(*(s16 *)((char *)source + (palette * coloursPerPalette) * 2 + colour * 2), kind, (u8 *)((int)paletteColours + (palette * coloursPerPalette + colour) * 12 + 2), (u8 *)((int)paletteColours + (palette * coloursPerPalette + colour) * 12 + 3), (u8 *)((int)paletteColours + (palette * coloursPerPalette + colour) * 12 + 4));
                paletteColours[palette * coloursPerPalette + colour].alpha = 255;
            }
        }
    }
    paletteWritten = 0;
    return 1;
}

/* WHAT IT DOES: Takes over the palettes of an extra image.
 * HOW: Keeps each colour as a pixel of the screen with its kind, as in SetFieldPalettes. A
 *      slip: to tell black from a mixed colour only the lowest bit is tested, so every mixed
 *      colour with an even red becomes black.
 * Entry: the number of colours in a palette, the number of palettes, the colours, the kind.
 * Exit: 1, or 0 when there are no colours or no memory. */
/* @implements 0x006482F8 ff7 SetExtraPalettes */
int SetExtraPalettes(u16 colours, u16 rows, u16 *source, int kind)
{
    u16 colour;
    u16 palette;

    if (!source) {
        return 0;
    }
    if (screenIs565) {
        palettesAre565 = 1;
    } else {
        palettesAre565 = 0;
    }
    extraPaletteCount = rows;
    extraCurrentPalette = 0;
    extraPaletteKind = kind;
    extraColoursPerPalette = colours;
    if (extraPaletteColours) {
        FreeMemory((int)extraPaletteColours, "C:\\FF7\\field\\src\\ad_pal.cpp", 449);
        extraPaletteColours = 0;
    }
    extraPaletteColours = (ExtraPaletteEntry *)AllocateMemory(rows * colours * 12 + 1, "C:\\FF7\\field\\src\\ad_pal.cpp", 453);
    if (!extraPaletteColours) {
        return 0;
    }
    for (palette = 0; palette < rows; palette++) {
        for (colour = 0; colour < colours; colour++) {
            if (!*(u16 *)((char *)source + (palette * colours) * 2 + colour * 2)) {
                extraPaletteColours[palette * colours + colour].kind = 0;
                extraPaletteColours[palette * colours + colour].pixel = 0;
            } else if (*(u16 *)((char *)source + (palette * colours) * 2 + colour * 2) & 0x8000) {
                if (*(u16 *)((char *)source + (palette * colours) * 2 + colour * 2) & 1) {
                    extraPaletteColours[palette * colours + colour].kind = 1;
                    extraPaletteColours[palette * colours + colour].pixel = ConvertPsxColour(*(s16 *)((char *)source + (palette * colours) * 2 + colour * 2), kind);
                } else {
                    extraPaletteColours[palette * colours + colour].kind = 3;
                    if (!screenIs565) {
                        extraPaletteColours[palette * colours + colour].pixel = 1;
                    } else {
                        extraPaletteColours[palette * colours + colour].pixel = 1;
                    }
                }
            } else {
                extraPaletteColours[palette * colours + colour].kind = 2;
                extraPaletteColours[palette * colours + colour].pixel = ConvertPsxColour(*(s16 *)((char *)source + (palette * colours) * 2 + colour * 2), kind);
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Chooses the palette that is used. Nothing is known to call it.
 * HOW: Compares the number with paletteCount and stores it in currentPalette.
 * Entry: the palette's number; one that is too big changes nothing.
 * Exit: nothing. */
/* @implements 0x006486E2 ff7 SelectFieldPalette */
void SelectFieldPalette(u16 palette)
{
    if (palette < paletteCount) {
        currentPalette = palette;
    }
}

/* WHAT IT DOES: Gives the palettes of the field and of the extra image back.
 * HOW: Frees extraPaletteRows, paletteColours and extraPaletteColours, each when it is there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00648707 ff7 FreeFieldPalettes */
void FreeFieldPalettes(void)
{
    if (extraPaletteRows) {
        FreeMemory((int)extraPaletteRows, "C:\\FF7\\field\\src\\ad_pal.cpp", 502);
        extraPaletteRows = 0;
    }
    if (paletteColours) {
        FreeMemory((int)paletteColours, "C:\\FF7\\field\\src\\ad_pal.cpp", 507);
        paletteColours = 0;
    }
    if (extraPaletteColours) {
        FreeMemory((int)extraPaletteColours, "C:\\FF7\\field\\src\\ad_pal.cpp", 512);
        extraPaletteColours = 0;
    }
}

/* WHAT IT DOES: Makes the four tables with which the program mixes pixels itself: half the
 *      light, a quarter, double, and double with black for what is too bright. Nothing is known
 *      to call it.
 * HOW: Makes them one after the other for pixels of 16 bits and stops at the first that fails;
 *      the ones made before stay.
 * Entry: nothing.
 * Exit: 1, or 0 when a table could not be made. */
/* @implements 0x0064878F ff7 MakeMixingTables */
int MakeMixingTables(void)
{
    halfLightTable = (u16 *)((int (*)(int, int, int, int))MakeDarkerColourTable)(0, 0x3fe00000, 16, (int)mixingPixelFormat);
    if (!halfLightTable) {
        return 0;
    }
    quarterLightTable = (u16 *)((int (*)(int, int, int, int))MakeDarkerColourTable)(0, 0x3fd00000, 16, (int)mixingPixelFormat);
    if (!quarterLightTable) {
        return 0;
    }
    doubleLightTable = MakeDoubledColourTable(16, (TextureImage *)mixingPixelFormat);
    if (!doubleLightTable) {
        return 0;
    }
    doubleOrBlackTable = MakeDoubledOrBlackColourTable(16, (TextureImage *)mixingPixelFormat);
    if (!doubleOrBlackTable) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Gives the four tables for mixing pixels back. Nothing is known to call it.
 * HOW: Does nothing when the background is drawn with textures.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064882B ff7 FreeMixingTables */
void FreeMixingTables(void)
{
    if (fieldUsesHardware) {
        return;
    }
    if (halfLightTable) {
        FreeMemory((int)halfLightTable, "C:\\FF7\\field\\src\\ad_pal.cpp", 547);
        halfLightTable = 0;
    }
    if (quarterLightTable) {
        FreeMemory((int)quarterLightTable, "C:\\FF7\\field\\src\\ad_pal.cpp", 552);
        quarterLightTable = 0;
    }
    if (doubleLightTable) {
        FreeMemory((int)doubleLightTable, "C:\\FF7\\field\\src\\ad_pal.cpp", 557);
        doubleLightTable = 0;
    }
    if (doubleOrBlackTable) {
        FreeMemory((int)doubleOrBlackTable, "C:\\FF7\\field\\src\\ad_pal.cpp", 562);
        doubleOrBlackTable = 0;
    }
}

/* WHAT IT DOES: Mixes a pixel of a tile with the pixel behind it, as the PlayStation does.
 * HOW: Works with half of each colour so that the sum stays in its bits. Way 0 gives the middle
 *      of both, 1 their sum, 2 the back less the tile, 3 the sum with a quarter of the tile; 1
 *      and 3 are doubled again and held at the brightest, 2 is doubled and too bright parts
 *      become 0.
 * Entry: the pixel behind, the tile's pixel, the way of mixing, nonzero when the tile's pixel
 *        was halved before.
 * Exit: the mixed pixel; the one behind when the tile's pixel is 0. */
/* @implements 0x006488EC ff7 MixFieldPixel */
u16 MixFieldPixel(u16 behind, u16 pixel, int way, int isPrepared)
{
    u16 prepared;

    if (!pixel) {
        return behind;
    }
    if (isPrepared) {
        prepared = pixel;
    } else {
        prepared = PrepareMixedPixel(pixel, way);
    }
    if (!way) {
        return halfLightTable[behind] + prepared;
    }
    if (way == 1) {
        return doubleLightTable[(halfLightTable[behind] + prepared)];
    }
    if (way == 2) {
        return doubleOrBlackTable[(halfLightTable[behind] - prepared)];
    }
    if (way == 3) {
        return doubleLightTable[(halfLightTable[behind] + prepared)];
    }
    return 0;
}

/* WHAT IT DOES: Darkens a tile's pixel for mixing.
 * HOW: Looks the pixel up in halfLightTable; for way 3 it goes through quarterLightTable
 *      before. A pixel of 0 stays 0, and so does the result for an unknown way.
 * Entry: the pixel, the way of mixing.
 * Exit: half of the pixel, for way 3 an eighth: a quarter that is halved. */
/* @implements 0x006489EE ff7 PrepareMixedPixel */
s16 PrepareMixedPixel(u16 pixel, int way)
{
    if (!pixel) {
        return 0;
    }
    if (!way) {
        return halfLightTable[pixel];
    }
    if (way == 1) {
        return halfLightTable[pixel];
    }
    if (way == 2) {
        return halfLightTable[pixel];
    }
    if (way == 3) {
        return halfLightTable[quarterLightTable[pixel]];
    }
    return 0;
}

/* WHAT IT DOES: Copies colours from the field's palettes for a script.
 * HOW: Row 480 of the picture memory is the first palette; rows above it count as 480. Behind
 *      the palettes of the field two more rows are kept in extraPaletteRows; slip: their places
 *      are counted in bytes and not in colours. When several rows are asked for they all go to
 *      the same place, so only the last stays.
 * Entry: the rectangle, the place for the colours.
 * Exit: nothing. */
/* @implements 0x00648A7D ff7 ReadFieldPalette */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ReadFieldPalette(PaletteRect *area, int target)
{
    u16 firstColour;
    u16 firstRow;
    int *palettesNow;
    u16 row;

    palettesNow = imagePalettes;
    if (area->x < 0) {
        firstColour = 0;
    } else {
        firstColour = area->x;
    }
    if (area->y < 480) {
        firstRow = 480;
    } else {
        firstRow = area->y;
    }
    if (firstRow + area->height + (-480) > paletteCount + 2) {
    } else {
        for (row = firstRow - 480; row < firstRow + area->height + (-480); row++) {
            if (row < paletteCount) {
                memcpy((void *)target, (const void *)((int)palettesNow + row * imagePaletteColours * 2 + firstColour * 2), area->width * 2);
            } else {
                memcpy((void *)target, (const void *)((int)extraPaletteRows + (row - paletteCount) * imagePaletteColours + firstColour), area->width * 2);
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Writes colours of a script into the field's palettes and gives the textures the
 *      new colours.
 * HOW: The same rows as in ReadFieldPalette; every row gets the same colours. The row in the
 *      rectangle is changed by 480 and stays so. Each row is then turned into 32-bit colours
 *      and handed to the textures.
 * Entry: the rectangle, the colours.
 * Exit: paletteWritten is 1. */
/* @implements 0x00648BE1 ff7 WriteFieldPalette */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void WriteFieldPalette(PaletteRect *area, int source)
{
    u16 firstColour;
    u16 firstRow;
    int *palettesNow;
    u16 row;
    int textureColoursUsed[256];

    palettesNow = imagePalettes;
    if (area->x < 0) {
        firstColour = 0;
    } else {
        firstColour = area->x;
    }
    if (area->y < 480) {
        firstRow = 0;
    } else {
        firstRow = area->y - 480;
    }
    area->y -= 480;
    if (firstRow + area->height > paletteCount + 2) {
    } else {
        for (row = firstRow; row < firstRow + area->height; row++) {
            if (row < paletteCount) {
                memcpy((void *)((int)palettesNow + row * imagePaletteColours * 2 + firstColour * 2), (const void *)source, area->width * 2);
            } else {
                memcpy((void *)((int)extraPaletteRows + (row - paletteCount) * imagePaletteColours + firstColour), (const void *)source, area->width * 2);
            }
        }
        for (row = area->y; row < area->y + area->height; row++) {
            ConvertPaletteRow(area, (u16 *)palettesNow, (TextureColour *)textureColoursUsed, row);
            UpdateTilePagePalettes(0, area->width, (int)textureColoursUsed, row * 256 + area->x);
        }
        paletteWritten = 1;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Turns a part of one palette into 32-bit colours for a texture.
 * HOW: 0 stays black, the black with the top bit set becomes 1, 1, 1, and all colours are
 *      solid.
 * Entry: the rectangle, the palettes, the place for the colours, the row.
 * Exit: 1, or 0 when there are no palettes. */
/* @implements 0x00648E15 ff7 ConvertPaletteRow */
int ConvertPaletteRow(PaletteRect *area, u16 *palettes, TextureColour *target, u16 row)
{
    u16 colour;

    if (!palettes) {
        return 0;
    }
    for (colour = area->x; colour < area->x + area->width; colour++) {
        if (!*(u16 *)((char *)palettes + (row * coloursPerPalette) * 2 + colour * 2)) {
            target[colour - area->x].red = 0;
            target[colour - area->x].green = 0;
            target[colour - area->x].blue = 0;
            target[colour - area->x].alpha = 255;
        } else if (*(u16 *)((char *)palettes + (row * coloursPerPalette) * 2 + colour * 2) & 0x8000) {
            if (*(u16 *)((char *)palettes + (row * coloursPerPalette) * 2 + colour * 2) & 0x7fff) {
                SplitPsxColour(*(s16 *)((char *)palettes + (row * coloursPerPalette) * 2 + colour * 2), 1, (u8 *)((int)target + (colour - area->x) * 4 + 2), (u8 *)((int)target + (colour - area->x) * 4 + 1), (u8 *)((int)target + (colour - area->x) * 4));
                target[colour - area->x].alpha = 255;
            } else {
                target[colour - area->x].alpha = 255;
                target[colour - area->x].red = 1;
                target[colour - area->x].green = 1;
                target[colour - area->x].blue = 1;
            }
        } else {
            SplitPsxColour(*(s16 *)((char *)palettes + (row * coloursPerPalette) * 2 + colour * 2), 1, (u8 *)((int)target + (colour - area->x) * 4 + 2), (u8 *)((int)target + (colour - area->x) * 4 + 1), (u8 *)((int)target + (colour - area->x) * 4));
            target[colour - area->x].alpha = 255;
        }
    }
    return 1;
}

/* WHAT IT DOES: Clears the mark of every colour that was replaced. Nothing is known to call it.
 * HOW: Goes through all colours of all palettes; does nothing when there are none.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006490C7 ff7 ClearReplacedColourMarks */
void ClearReplacedColourMarks(void)
{
    u16 colour;
    u16 palette;

    if (!paletteColours) {
    } else {
        for (palette = 0; palette < paletteCount; palette++) {
            for (colour = 0; colour < coloursPerPalette; colour++) {
                paletteColours[palette * coloursPerPalette + colour].isReplaced = 0;
            }
        }
    }
}

/* WHAT IT DOES: Keeps the news that a palette was written until the next field is entered.
 * HOW: When paletteWritten is set, sets paletteChangeKept and clears paletteWritten.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00649167 ff7 LatchPaletteChange */
void LatchPaletteChange(void)
{
    if (!paletteWritten) {
    } else {
        paletteChangeKept = 1;
        paletteWritten = 0;
    }
}

/* WHAT IT DOES: Forgets that a palette was written.
 * HOW: Sets paletteChangeKept to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064918B ff7 ClearPaletteChange */
void ClearPaletteChange(void)
{
    paletteChangeKept = 0;
}

/* WHAT IT DOES: Tells whether a palette was written. Nothing is known to call it.
 * HOW: Gives paletteChangeKept.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0064919A ff7 IsPaletteChanged */
int IsPaletteChanged(void)
{
    return paletteChangeKept;
}

#include "game.h"

/* A colour that is copied as a record. */
struct ColorWord {
    int word;
};

/* WHAT IT DOES: Puts back the original colours of one palette. Nothing calls it.
 * HOW: The colours come from the kept copy when there is one. Otherwise they are made from the
 *      colours as floats, value by value.
 * Entry: the number of the palette, and the palette record, which may be 0.
 * Exit: the colours of the palette are the original ones. Nothing happens when the number is
 *        too large. */
/* @implements 0x006A13B0 ff7 RestorePaletteColours */
void RestorePaletteColours(int paletteNumber, RestoredPalette *palette)
{
    PaletteFloatColour *floatColour;
    int *original;
    void *colourHere;
    int indexKept;

    if (palette && paletteNumber < palette->paletteCount) {
        colourHere = (void *)(paletteNumber * palette->coloursPerPalette * 4 + palette->colours);
        if (palette->originalColours) {
            original = (int *)(paletteNumber * palette->coloursPerPalette * 4 + palette->originalColours);
            for (indexKept = 0; indexKept < palette->coloursPerPalette; indexKept++) {
                *(ColorWord *)colourHere = *(ColorWord *)original;
                original++;
                (*(PaletteColourStep **)&colourHere)++;
            }
        } else if (palette->floatColours) {
            floatColour = (PaletteFloatColour *)(palette->floatColours + paletteNumber * palette->coloursPerPalette * 16);
            for (indexKept = 0; indexKept < palette->coloursPerPalette; indexKept++) {
                *(u8 *)((char *)colourHere + 2) = (int)floatColour->red;
                *(u8 *)((char *)colourHere + 1) = (int)floatColour->green;
                *(u8 *)colourHere = (int)floatColour->blue;
                *(u8 *)((char *)colourHere + 3) = (int)floatColour->opacity;
                floatColour++;
                (*(PaletteColourStep **)&colourHere)++;
            }
        }
    }
}

/* WHAT IT DOES: Multiplies the colours of one palette by a number.
 * HOW: Calls ScaleColourToBytes for each colour. The colours are taken from the floats and
 *      stored as bytes; the opacity stays.
 * Entry: the number as a float, the number of the palette and the palette record, which may be
 *        0.
 * Exit: nothing happens when the number is too large or the record keeps no floats. */
/* @implements 0x006A14E0 ff7 ScalePaletteColours */
void ScalePaletteColours(int factor, int paletteNumber, int palette)
{
    int colour;
    int colourIndex;
    int floatColour;

    if (palette && (paletteNumber < *(int *)((char *)palette + 12) && *(int *)((char *)palette + 36))) {
        floatColour = *(int *)((char *)palette + 36) + paletteNumber * *(int *)((char *)palette + 16) * 16;
        colour = *(int *)((char *)palette + 24) + paletteNumber * *(int *)((char *)palette + 16) * 4;
        for (colourIndex = 0; colourIndex < *(int *)((char *)palette + 16); colourIndex++) {
            ScaleColourToBytes(factor, floatColour, colour);
            floatColour += 16;
            colour += 4;
        }
    }
}

/* WHAT IT DOES: Mixes the colours of one palette with one colour.
 * HOW: Calls MixColours for each colour. The colours are taken from the floats and stored as
 *      bytes; the opacity stays.
 * Entry: the factor of the palette and the one of the mixed colour, that colour as floats, the
 *        number of the palette and the palette record, which may be 0.
 * Exit: nothing happens when the number is too large or the record keeps no floats. */
/* @implements 0x006A157B ff7 MixPaletteColours */
void MixPaletteColours(int ownFactor, int mixFactor, int mixColour, int paletteNumber, int palette)
{
    int colour;
    int colourIndex;
    int floatColour;

    if (palette && (paletteNumber < *(int *)((char *)palette + 12) && *(int *)((char *)palette + 36))) {
        floatColour = *(int *)((char *)palette + 36) + paletteNumber * *(int *)((char *)palette + 16) * 16;
        colour = *(int *)((char *)palette + 24) + paletteNumber * *(int *)((char *)palette + 16) * 4;
        for (colourIndex = 0; colourIndex < *(int *)((char *)palette + 16); colourIndex++) {
            ((int (*)(int, int, int, int, int))MixColours)(ownFactor, mixFactor, mixColour, floatColour, colour);
            floatColour += 16;
            colour += 4;
        }
    }
}

/* WHAT IT DOES: Multiplies the colours of one palette by a colour.
 * HOW: Calls MultiplyByteRangeColours for each colour. The colours are taken from the floats
 *      and stored as bytes; the opacity stays.
 * Entry: the colour as floats from 0 to 255, the number of the palette and the palette record,
 *        which may be 0.
 * Exit: nothing happens when the number is too large or the record keeps no floats. */
/* @implements 0x006A1622 ff7 MultiplyPaletteColours */
void MultiplyPaletteColours(int factorColour, int paletteNumber, int palette)
{
    int colour;
    int colourIndex;
    int floatColour;

    if (palette && (paletteNumber < *(int *)((char *)palette + 12) && *(int *)((char *)palette + 36))) {
        floatColour = *(int *)((char *)palette + 36) + paletteNumber * *(int *)((char *)palette + 16) * 16;
        colour = *(int *)((char *)palette + 24) + paletteNumber * *(int *)((char *)palette + 16) * 4;
        for (colourIndex = 0; colourIndex < *(int *)((char *)palette + 16); colourIndex++) {
            MultiplyByteRangeColours(factorColour, floatColour, colour);
            floatColour += 16;
            colour += 4;
        }
    }
}

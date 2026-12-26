#include "game.h"

/* A colour that is copied as a record. */
struct ColorWord {
    int word;
};

/* WHAT IT DOES: Makes the DirectDraw palette of a palette record.
 * HOW: Turns the number of bits per pixel into the flags for 1, 2, 4 or 8 bits; 8 bits is the
 *      default and allows all 256 entries to be set. The entries come from the device table of
 *      the record.
 * Entry: bitsPerPixel the depth of the texture; palette the palette record.
 * Exit: 1 when it was made, else 0; the record holds the device palette. */
/* @implements 0x006A16C0 ff7 CreateDevicePalette */
int CreateDevicePalette(int bitsPerPixel, GraphicsPaletteOrRect *palette)
{
    int thisMade;
    int capsFlags;

    thisMade = 0;
    if (palette) {
        capsFlags = 0;
        switch (bitsPerPixel) {
        case 1:
            capsFlags |= 0x100;
            break;
        case 2:
            capsFlags |= 0x200;
            break;
        case 4:
            capsFlags |= 1;
            break;
        default:
            capsFlags |= 4;
            capsFlags |= 0x40;
        }
        if (CheckDirectXResult(((Com5_4 *)GetGraphicsState()->directDraw)->m5(capsFlags, (int)palette->deviceColours, (int)palette + 48, 0), "C:\\lib\\src\\graphics\\dx_pal.cpp", 42)) {
            thisMade = 1;
        } else {
            thisMade = 0;
        }
    }
    return thisMade;
}

/* WHAT IT DOES: Ties the device palette of a palette record to a surface.
 * HOW: Calls the surface with the device palette of the record and checks the answer through
 *      CheckDirectXResult.
 * Entry: palette the palette record; surface the DirectDraw surface.
 * Exit: 1 when it went well, 0 on an error or when one of the two is missing. */
/* @implements 0x006A1780 ff7 AttachPaletteToSurface */
int AttachPaletteToSurface(GraphicsPaletteOrRect *palette, int *surface)
{
    int attached;

    attached = 0;
    if (palette && (surface && CheckDirectXResult(((Com31_1 *)surface)->m31((int)palette->devicePalette), "C:\\lib\\src\\graphics\\dx_pal.cpp", 62))) {
        attached = 1;
    }
    return attached;
}

/* WHAT IT DOES: Copies a run of colours into the table for a DirectDraw palette.
 * HOW: The program keeps blue in the lowest byte and the device wants red there, so red and
 *      blue change places; the fourth byte, the flags of the entry, becomes 0.
 * Entry: count how many; firstSource and colours where they come from; firstTarget and entries
 *        where they go.
 * Exit: nothing. */
/* @implements 0x006A17CC ff7 StoreDeviceColours */
void StoreDeviceColours(int count, int firstSource, SourcePaletteColour *colours, int firstTarget, DevicePaletteEntry *entries)
{
    int i;

    if (colours && entries) {
        for (i = 0; i < count; i++) {
            entries[firstTarget + i].red = colours[firstSource + i].red;
            entries[firstTarget + i].green = colours[firstSource + i].green;
            entries[firstTarget + i].blue = colours[firstSource + i].blue;
            entries[firstTarget + i].entryFlags = 0;
        }
    }
}

/* WHAT IT DOES: Copies a run of colours into a table that keeps each part as a float.
 * HOW: The parts keep their order, blue, green, red and alpha, and their range of 0 to 255.
 * Entry: count how many; firstSource and colours where they come from; firstTarget and
 *        floatColours where they go. Without one of the tables nothing happens.
 * Exit: nothing. */
/* @implements 0x006A1858 ff7 StoreFloatColours */
void StoreFloatColours(int count, int firstSource, SourcePaletteColour *colours, int firstTarget, FloatPaletteColour *floatColours)
{
    int i;

    if (colours && floatColours) {
        for (i = 0; i < count; i++) {
            floatColours[firstTarget + i].red = (float)colours[firstSource + i].red;
            floatColours[firstTarget + i].green = (float)colours[firstSource + i].green;
            floatColours[firstTarget + i].blue = (float)colours[firstSource + i].blue;
            floatColours[firstTarget + i].alpha = (float)colours[firstSource + i].alpha;
        }
    }
}

/* WHAT IT DOES: Packs a run of colours for the pixel format of the screen.
 * HOW: Each colour goes through PackScreenColour, which uses the three colour tables of the
 *      graphics record.
 * Entry: count how many; firstSource and colours where they come from; firstTarget and
 *        packedColours where they go.
 * Exit: nothing. */
/* @implements 0x006A192B ff7 PackPaletteColours */
void PackPaletteColours(int count, int firstSource, int *colours, int firstTarget, int *packedColours)
{
    int i;
    GraphicsState *graphics;

    if (colours && packedColours) {
        graphics = GetGraphicsState();
        for (i = 0; i < count; i++) {
            packedColours[(firstTarget + i)] = PackScreenColour(colours[(firstSource + i)], graphics);
        }
    }
}

/* WHAT IT DOES: Fills a run of entries by looking up another list in a table.
 * HOW: Each entry of the list is the number of the entry of the table that is copied.
 * Entry: count how many; firstSource and numbers the list; table the values; firstTarget and
 *        results where they go.
 * Exit: nothing. */
/* @implements 0x006A198A ff7 LookUpPaletteColours */
void LookUpPaletteColours(int count, int firstSource, int firstTarget, int *numbers, int *table, int *results)
{
    int i;

    if (numbers && results) {
        for (i = 0; i < count; i++) {
            results[(firstTarget + i)] = table[numbers[(firstSource + i)]];
        }
    }
}

/* WHAT IT DOES: Frees a palette with its tables.
 * HOW: The colours are freed only when the record made them itself. The device palette is
 *      released together with the table of its entries.
 * Entry: palette the palette record or 0.
 * Exit: nothing. */
/* @implements 0x006A19DA ff7 FreePalette */
void FreePalette(GraphicsPaletteOrRect *palette)
{
    if (palette) {
        FreeMemory(palette->floatColours, "C:\\lib\\src\\graphics\\dx_pal.cpp", 136);
        FreeMemory((int)palette->originalColours, "C:\\lib\\src\\graphics\\dx_pal.cpp", 137);
        FreeMemory((int)palette->packedColours, "C:\\lib\\src\\graphics\\dx_pal.cpp", 138);
        FreeMemory((int)palette->lookedUpColours, "C:\\lib\\src\\graphics\\dx_pal.cpp", 139);
        if (palette->ownsColours && palette->colours) {
            FreeMemory((int)palette->colours, "C:\\lib\\src\\graphics\\dx_pal.cpp", 143);
        }
        if (palette->deviceColours) {
            if (palette->devicePalette) {
                ((Com2_0 *)palette->devicePalette)->m2();
                palette->devicePalette = 0;
            }
            FreeMemory((int)palette->deviceColours, "C:\\lib\\src\\graphics\\dx_pal.cpp", 154);
        }
        FreeMemory(palette->extraTable, "C:\\lib\\src\\graphics\\dx_pal.cpp", 157);
        FreeMemory((int)palette, "C:\\lib\\src\\graphics\\dx_pal.cpp", 158);
    }
}

/* WHAT IT DOES: Creates a palette record with its tables.
 * HOW: The record is cleared and gets the number of colours, of colours for each palette and of
 *      palettes, rounded up. Three tables with an entry for each colour, and at least as many
 *      as bitsPerPixel bits can name, are always made; the colours themselves are the ones
 *      given or a new empty table. Bit 0 of options adds the colours as floats and bit 1 keeps
 *      a copy of the original colours. The tables for the device and for the screen are then
 *      filled from the colours, the floats a second time, and CreateDevicePalette makes the
 *      palette of the device when the driver is number 0. The third table is left empty here.
 * Entry: options which tables are added; bitsPerPixel the depth of the texture;
 *        coloursPerPalette; colourCount all the colours; colours the colours or 0.
 * Exit: the record, or 0 when something could not be made; what was made is freed then. */
/* @implements 0x006A1AEE ff7 CreatePalette */
GraphicsPaletteOrRect *CreatePalette(int options, int bitsPerPixel, int coloursPerPalette, int colourCount, int *colours)
{
    GraphicsState *theGraphics;
    int i;
    int failed;
    int entries;
    GraphicsPaletteOrRect *thisPalette;

    failed = 1;
    thisPalette = (GraphicsPaletteOrRect *)AllocateClearedMemory(1, 64, "C:\\lib\\src\\graphics\\dx_pal.cpp", 169);
    if (thisPalette) {
        thisPalette->options = options;
        thisPalette->bitsPerPixel = bitsPerPixel;
        thisPalette->colourCount = colourCount;
        thisPalette->coloursPerPalette = coloursPerPalette;
        thisPalette->paletteCount = colourCount / coloursPerPalette;
        if (colourCount % coloursPerPalette) {
            thisPalette->paletteCount++;
        }
        entries = colourCount;
        if (1 << bitsPerPixel > entries) {
            entries = 1 << bitsPerPixel;
        }
        thisPalette->deviceColours = (DevicePaletteEntry *)AllocateClearedMemory(entries, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 190);
        thisPalette->packedColours = AllocateClearedMemory(entries, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 191);
        thisPalette->lookedUpColours = AllocateClearedMemory(entries, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 192);
        if (thisPalette->deviceColours && (thisPalette->packedColours && thisPalette->lookedUpColours)) {
            if (colours) {
                thisPalette->colours = colours;
                failed = 0;
            } else {
                thisPalette->ownsColours = 1;
                thisPalette->colours = (int *)AllocateClearedMemory(colourCount, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 203);
                if (thisPalette->colours) {
                    failed = 0;
                } else {
                    failed = 1;
                }
            }
            if (!failed && thisPalette->options & 1) {
                thisPalette->floatColours = (int)AllocateClearedMemory(colourCount, 16, "C:\\lib\\src\\graphics\\dx_pal.cpp", 216);
                if (thisPalette->floatColours) {
                    if (colours) {
                        StoreFloatColours(colourCount, 0, (SourcePaletteColour *)colours, 0, (FloatPaletteColour *)thisPalette->floatColours);
                    }
                    failed = 0;
                } else {
                    failed = 1;
                }
            }
            if (!failed && thisPalette->options & 2) {
                thisPalette->originalColours = (int *)AllocateClearedMemory(colourCount, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 234);
                if (thisPalette->originalColours) {
                    if (colours) {
                        for (i = 0; i < colourCount; i++) {
                            ((ColorWord *)thisPalette->originalColours)[i] = ((ColorWord *)colours)[i];
                        }
                    }
                    failed = 0;
                } else {
                    failed = 1;
                }
            }
            if (!failed) {
                if (colours) {
                    StoreDeviceColours(colourCount, 0, (SourcePaletteColour *)colours, 0, thisPalette->deviceColours);
                    PackPaletteColours(colourCount, 0, colours, 0, (int *)thisPalette->packedColours);
                    StoreFloatColours(colourCount, 0, (SourcePaletteColour *)colours, 0, (FloatPaletteColour *)thisPalette->floatColours);
                }
                theGraphics = GetGraphicsState();
                if (!theGraphics->driverKind) {
                    if (CreateDevicePalette(bitsPerPixel, thisPalette)) {
                    } else {
                        failed = 1;
                    }
                }
            }
        }
    }
    if (failed) {
        FreePalette(thisPalette);
        thisPalette = 0;
    }
    return thisPalette;
}

/* WHAT IT DOES: Sends a run of entries from the device table of a palette to its DirectDraw
 *      palette.
 * HOW: A DirectDraw call with the address of the first entry in the table; an error is logged.
 * Entry: firstSource the first entry in the table; count how many; firstTarget the first entry
 *        in the device palette; palette the palette record.
 * Exit: 1 when it went well, else 0. */
/* @implements 0x006A1E00 ff7 SetDevicePaletteEntries */
int SetDevicePaletteEntries(int firstSource, int count, int firstTarget, GraphicsPaletteOrRect *palette)
{
    int sent;
    int flags;

    sent = 0;
    if (palette) {
        flags = 0;
        if (CheckDirectXResult(((Com6_4 *)palette->devicePalette)->m6(flags, firstTarget, count, *(int *)((char *)palette + 44) + firstSource * 4), "C:\\lib\\src\\graphics\\dx_pal.cpp", 305)) {
            sent = 1;
        }
    }
    return sent;
}

/* WHAT IT DOES: Sends colours of a palette to the device and tells the texture that its palette
 *      changed.
 * HOW: With Direct3D 5 the drawings that wait in the device are finished first (render state
 *      50). A texture whose surface was lost is loaded again, and its new palette is used from
 *      then on. After the entries were sent the texture is told which of them changed. When
 *      reselectTexture is set the texture is chosen on the device once more.
 * Entry: firstSource the first entry in the palette's table; count how many; firstTarget the
 *        first entry in the device palette; palette the palette record; texture the texture
 *        that shows it.
 * Exit: 1 when it went well, else 0. */
/* @implements 0x006A1E6A ff7 UploadPalette */
int UploadPalette(int firstSource, int count, int firstTarget, int palette, TextureOrDeviceCaps *texture)
{
    int lostCheck;
    GraphicsState *myGraphics;
    int done;

    done = 0;
    if (palette && (texture && *(int *)((char *)texture + 12))) {
        myGraphics = GetGraphicsState();
        if (myGraphics->useDirect3d2 && myGraphics->d3dDevice2) {
            ((Com23_2 *)myGraphics->d3dDevice2)->m23(50, 0);
        }
        if (texture && *(int *)((char *)texture + 8)) {
            lostCheck = ((Com24_0 *)*(int *)((char *)texture + 8))->m24();
            if (lostCheck == -0x7789fe3e) {
                texture = RestoreLostTexture(texture);
                if (texture) {
                    palette = texture->palette;
                } else {
                    palette = 0;
                }
            }
        }
        if (SetDevicePaletteEntries(firstSource, count, firstTarget, (GraphicsPaletteOrRect *)palette) && CheckDirectXResult(((Com4_2 *)*(int *)((char *)texture + 12))->m4(firstTarget, count), "C:\\lib\\src\\graphics\\dx_pal.cpp", 356)) {
            if (reselectTexture && myGraphics->useDirect3d2) {
                ((Com23_2 *)myGraphics->d3dDevice2)->m23(1, (int)texture->textureHandle);
            }
            done = 1;
        }
    }
    return done;
}

/* WHAT IT DOES: Writes colours into the device table of a palette.
 * HOW: StoreDeviceColours does the copying and turns the colours around for the device.
 * Entry: firstSource the first of the colours; count how many; colours; firstTarget the first
 *        entry that is written; palette the palette record.
 * Exit: 1, or 0 without a palette. The device itself does not change until UploadPalette is
 *        called. */
/* @implements 0x006A1FBC ff7 StorePaletteColours */
int StorePaletteColours(int firstSource, int count, SourcePaletteColour *colours, int firstTarget, PaletteDeviceTable *palette)
{
    int stored;

    stored = 0;
    if (palette) {
        StoreDeviceColours(count, firstSource, colours, firstTarget, palette->deviceColours);
        stored = 1;
    }
    return stored;
}

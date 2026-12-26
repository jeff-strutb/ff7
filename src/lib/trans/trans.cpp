#include "game.h"

/* WHAT IT DOES: Makes a table of all colours of a pixel format darkened by a factor.
 * HOW: Takes every colour apart, multiplies its parts by the factor and packs it again. Without
 *      alpha bits in the format, alpha is 255.
 * Entry: the factor, 0 up to but not including 1; bits per pixel; the pixel format.
 * Exit: returns the new table, or 0 if the factor is out of range or there is no memory. */
/* @implements 0x0069B250 ff7 MakeDarkerColourTable */
u16 *MakeDarkerColourTable(double factor, int pixelBits, TextureImage *pixelFormat)
{
    int fullColour;
    int *table;
    u8 theParts[8];
    u32 colourTotal;

    colourTotal = 1 << pixelBits;
    if (factor >= 0.0 && (factor < 1.0 && (table = (int *)AllocateClearedMemory(colourTotal, 4, "C:\\lib\\src\\trans\\trans.cpp", 40)) != 0)) {
        for (*(int *)((char *)theParts + 4) = 0; *(int *)((char *)theParts + 4) < colourTotal; (*(int *)((char *)theParts + 4))++) {
            fullColour = UnpackColour(*(int *)((char *)theParts + 4), pixelFormat);
            *(int *)theParts = fullColour;
            theParts[0] = (int)((float)theParts[0] * factor);
            theParts[1] = (int)((float)theParts[1] * factor);
            theParts[2] = (int)((float)theParts[2] * factor);
            if (pixelFormat->imageWidth > 0) {
                theParts[3] = (int)((float)theParts[3] * factor);
            } else {
                theParts[3] = 255;
            }
            table[*(int *)((char *)theParts + 4)] = PackColour(*(int *)theParts, pixelFormat);
        }
        return (u16 *)table;
    }
    return 0;
}

/* WHAT IT DOES: Makes a table of all colours at twice their light, held at the brightest.
 * HOW: Takes every colour apart, doubles its parts and packs it again. A part of 128 or more
 *      becomes 255. Alpha is treated the same when the format has it.
 * Entry: bits per pixel; the pixel format.
 * Exit: returns the new table, or 0 if there is no memory. */
/* @implements 0x0069B383 ff7 MakeDoubledColourTable */
u16 *MakeDoubledColourTable(int pixelBits, TextureImage *pixelFormat)
{
    int thisUnpacked;
    u8 parts[8];
    int *table;
    u32 colourTotal;

    colourTotal = 1 << pixelBits;
    table = (int *)AllocateClearedMemory(colourTotal, 4, "C:\\lib\\src\\trans\\trans.cpp", 91);
    if (table) {
        for (*(int *)((char *)parts + 4) = 0; *(int *)((char *)parts + 4) < colourTotal; (*(int *)((char *)parts + 4))++) {
            thisUnpacked = UnpackColour(*(int *)((char *)parts + 4), pixelFormat);
            *(int *)parts = thisUnpacked;
            if (parts[0] & 0x80) {
                parts[0] = 255;
            } else {
                parts[0] <<= 1;
            }
            if (parts[1] & 0x80) {
                parts[1] = 255;
            } else {
                parts[1] <<= 1;
            }
            if (parts[2] & 0x80) {
                parts[2] = 255;
            } else {
                parts[2] <<= 1;
            }
            if (pixelFormat->imageWidth > 0 && parts[3] & 0x80) {
                parts[3] = 255;
            } else if (pixelFormat->imageWidth > 0) {
                parts[3] <<= 1;
            }
            table[*(int *)((char *)parts + 4)] = PackColour(*(int *)parts, pixelFormat);
        }
        return (u16 *)table;
    }
    return 0;
}

/* WHAT IT DOES: Makes a table of all colours at twice their light, where a part that is too
 *      bright becomes 0.
 * HOW: Takes every colour apart, doubles its parts and packs it again. A part of 128 or more
 *      becomes 0. Alpha is held at 255 instead when the format has it.
 * Entry: bits per pixel; the pixel format.
 * Exit: returns the new table, or 0 if there is no memory. */
/* @implements 0x0069B4AC ff7 MakeDoubledOrBlackColourTable */
s16 *MakeDoubledOrBlackColourTable(int pixelBits, TextureImage *pixelFormat)
{
    int thisUnpacked;
    u8 parts[8];
    int *table;
    u32 colourTotal;

    colourTotal = 1 << pixelBits;
    table = (int *)AllocateClearedMemory(colourTotal, 4, "C:\\lib\\src\\trans\\trans.cpp", 166);
    if (table) {
        for (*(int *)((char *)parts + 4) = 0; *(int *)((char *)parts + 4) < colourTotal; (*(int *)((char *)parts + 4))++) {
            thisUnpacked = UnpackColour(*(int *)((char *)parts + 4), pixelFormat);
            *(int *)parts = thisUnpacked;
            if (parts[0] & 0x80) {
                parts[0] = 0;
            } else {
                parts[0] <<= 1;
            }
            if (parts[1] & 0x80) {
                parts[1] = 0;
            } else {
                parts[1] <<= 1;
            }
            if (parts[2] & 0x80) {
                parts[2] = 0;
            } else {
                parts[2] <<= 1;
            }
            if (pixelFormat->imageWidth > 0 && parts[3] & 0x80) {
                parts[3] = 255;
            } else if (pixelFormat->imageWidth > 0) {
                parts[3] <<= 1;
            }
            table[*(int *)((char *)parts + 4)] = PackColour(*(int *)parts, pixelFormat);
        }
        return (s16 *)table;
    }
    return 0;
}

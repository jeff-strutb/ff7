#include "game.h"

/* WHAT IT DOES: Fills the table that tells how many zeros a byte begins with.
 * HOW: The first four entries one by one, the rest in runs that double their length from 4 to
 *      128.
 * Entry: nothing.
 * Exit: nothing; the table is filled. */
/* @implements 0x00798E50 ff7 FillLeadingZeroTable */
void FillLeadingZeroTable(void)
{
    int value;

    leadingZeroTable[0] = 8;
    leadingZeroEntryOne = 7;
    leadingZeroEntryThree = 6;
    leadingZeroEntryTwo = leadingZeroEntryThree;
    for (value = 4; value < 8; value++) {
        leadingZeroTable[value] = 5;
    }
    for (value = 8; value < 16; value++) {
        leadingZeroTable[value] = 4;
    }
    for (value = 16; value < 32; value++) {
        leadingZeroTable[value] = 3;
    }
    for (value = 32; value < 64; value++) {
        leadingZeroTable[value] = 2;
    }
    for (value = 64; value < 128; value++) {
        leadingZeroTable[value] = 1;
    }
    for (value = 128; value < 256; value++) {
        leadingZeroTable[value] = 0;
    }
}

/* WHAT IT DOES: Fills the table that tells how many ones a byte begins with.
 * HOW: Runs that halve their length from 128 to 4, then the last four entries one by one.
 * Entry: nothing.
 * Exit: nothing; the table is filled. */
/* @implements 0x00798F76 ff7 FillLeadingOneTable */
void FillLeadingOneTable(void)
{
    int value;

    for (value = 0; value < 128; value++) {
        leadingOneTable[value] = 0;
    }
    for (value = 128; value < 192; value++) {
        leadingOneTable[value] = 1;
    }
    for (value = 192; value < 224; value++) {
        leadingOneTable[value] = 2;
    }
    for (value = 224; value < 240; value++) {
        leadingOneTable[value] = 3;
    }
    for (value = 240; value < 248; value++) {
        leadingOneTable[value] = 4;
    }
    for (value = 248; value < 252; value++) {
        leadingOneTable[value] = 5;
    }
    leadingOneEntry253 = 6;
    leadingOneEntry252 = leadingOneEntry253;
    leadingOneEntry254 = 7;
    leadingOneEntry255 = 8;
}

/* WHAT IT DOES: Counts how many bits at the top of a number are like its sign, as a register of
 *      the PSX's geometry unit does.
 * HOW: Goes from the upper byte down and adds what the table says, until a byte breaks the row.
 *      Numbers above 0 use the table of zeros, all others the table of ones, so 0 itself gives
 *      0 and not 32.
 * Entry: the number.
 * Exit: the count. */
/* @implements 0x007990A8 ff7 CountLeadingSignBits */
int CountLeadingSignBits(int number)
{
    u8 partBits;
    int total;
    u8 part;

    total = 0;
    if (number > 0) {
        part = number >> 24;
        partBits = leadingZeroTable[part];
        total += partBits;
        if (partBits != 8) {
            return total;
        }
        part = number * 256 >> 24;
        partBits = leadingZeroTable[part];
        total += partBits;
        if (partBits != 8) {
            return total;
        }
        part = number << 16 >> 24;
        partBits = leadingZeroTable[part];
        total += partBits;
        if (partBits != 8) {
            return total;
        }
        part = number << 24 >> 24;
        partBits = leadingZeroTable[part];
        total += partBits;
        return total;
    }
    part = number >> 24;
    partBits = leadingOneTable[part];
    total += partBits;
    if (partBits != 8) {
        return total;
    }
    part = number * 256 >> 24;
    partBits = leadingOneTable[part];
    total += partBits;
    if (partBits != 8) {
        return total;
    }
    part = number << 16 >> 24;
    partBits = leadingOneTable[part];
    total += partBits;
    if (partBits != 8) {
        return total;
    }
    part = number << 24 >> 24;
    partBits = leadingOneTable[part];
    total += partBits;
    return total;
}

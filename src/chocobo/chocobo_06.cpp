#include "game.h"

/* WHAT IT DOES: Puts together the colours of the ten kinds of chocobo.
 * HOW: Joins four bytes each to one number, eight numbers for a palette of sixteen colours. The
 *      first byte becomes the highest, so the colours come out with their bytes the other way
 *      round; nothing in the race reads them.
 * Entry: nothing.
 * Exit: nothing; ten palettes are filled. */
/* @implements 0x0076FA00 ff7 BuildChocoboColours */
void BuildChocoboColours(void)
{
    u16 index;

    for (index = 0; index < 8; index++) {
        chocoboGreenPalette[index] = chocoboGreenBytes[index].byte0 << 24 | chocoboGreenBytes[index].byte1 << 16 | chocoboGreenBytes[index].byte2 * 256 | chocoboGreenBytes[index].byte3;
        chocoboWhitePalette[index] = chocoboWhiteBytes[index].byte0 << 24 | chocoboWhiteBytes[index].byte1 << 16 | chocoboWhiteBytes[index].byte2 * 256 | chocoboWhiteBytes[index].byte3;
        chocoboPinkPalette[index] = chocoboPinkBytes[index].byte0 << 24 | chocoboPinkBytes[index].byte1 << 16 | chocoboPinkBytes[index].byte2 * 256 | chocoboPinkBytes[index].byte3;
        chocoboRedPalette[index] = chocoboRedBytes[index].byte0 << 24 | chocoboRedBytes[index].byte1 << 16 | chocoboRedBytes[index].byte2 * 256 | chocoboRedBytes[index].byte3;
        chocoboPurplePalette[index] = chocoboPurpleBytes[index].byte0 << 24 | chocoboPurpleBytes[index].byte1 << 16 | chocoboPurpleBytes[index].byte2 * 256 | chocoboPurpleBytes[index].byte3;
        chocoboCreamPalette[index] = chocoboCreamBytes[index].byte0 << 24 | chocoboCreamBytes[index].byte1 << 16 | chocoboCreamBytes[index].byte2 * 256 | chocoboCreamBytes[index].byte3;
        chocoboSlatePalette[index] = chocoboSlateBytes[index].byte0 << 24 | chocoboSlateBytes[index].byte1 << 16 | chocoboSlateBytes[index].byte2 * 256 | chocoboSlateBytes[index].byte3;
        chocoboBluePalette[index] = chocoboBlueBytes[index].byte0 << 24 | chocoboBlueBytes[index].byte1 << 16 | chocoboBlueBytes[index].byte2 * 256 | chocoboBlueBytes[index].byte3;
        chocoboSecondGreenPalette[index] = chocoboSecondGreenBytes[index].byte0 << 24 | chocoboSecondGreenBytes[index].byte1 << 16 | chocoboSecondGreenBytes[index].byte2 * 256 | chocoboSecondGreenBytes[index].byte3;
        chocoboYellowPalette[index] = chocoboYellowBytes[index].byte0 << 24 | chocoboYellowBytes[index].byte1 << 16 | chocoboYellowBytes[index].byte2 * 256 | chocoboYellowBytes[index].byte3;
    }
}

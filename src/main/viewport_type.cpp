#include "game.h"

/* WHAT IT DOES: Reads from the registry how large the picture of the game is.
 * HOW: Reads the value Mode under the graphics key of the game. When there is none, the full
 *      size is taken. The registry is read anew at each call.
 * Entry: nothing.
 * Exit: returns 0 for 320 by 240, 1 for a picture of 320 by 240 in the middle of 640 by 480, 2
 *        for the full 640 by 480. */
/* @implements 0x00404D80 ff7 ReadScreenSizeMode */
int ReadScreenSizeMode(void)
{
    int valueDataUsed;
    int screenMode;
    int theRegistryKey;
    int status;
    int valueType;
    int valueSize;

    screenMode = 2;
    status = RegOpenKeyExA(-0x7ffffffe, (int)screenModeKey, 0, 0x20019, (int)&theRegistryKey);
    if (!status) {
        valueSize = 256;
        status = RegQueryValueExA(theRegistryKey, (int)screenModeValueName, 0, (int)&valueType, (int)&valueDataUsed, (int)&valueSize);
        if (!status) {
            screenMode = valueDataUsed;
        }
        RegCloseKey(theRegistryKey);
    }
    return screenMode;
}

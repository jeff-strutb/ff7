#include "game.h"

/* WHAT IT DOES: Reads the display settings from a text file into the game's main record.
 * HOW: The first file holds only the name of the second one. The words of the second file are
 *      read by their place: width, height, primary device or not, hardware or not, system
 *      memory, full screen, log of the abilities, blending, Direct3D 5, kind of driver, log,
 *      debugger, software lock, and the name of a driver DLL. The word for the hardware is read
 *      and then thrown away: the flag is always cleared after it. If the DLL cannot be loaded,
 *      the software driver is taken.
 * Entry: name of the first file, the main record.
 * Exit: the settings in the main record are changed. A file or word that is missing leaves them
 *        as they are. */
/* @implements 0x00699D60 ff7 LoadDisplayConfigFile */
void LoadDisplayConfigFile(void *pointerFileName, GraphicsState *state)
{
    int driverChoice;
    void *driverName;
    int unused[7];
    int thisHeight;
    int width;
    s8 *myWord;
    TokenFile *settingsFile;
    TokenFile *thisPointerFile;

    if (state) {
        thisPointerFile = LoadTokenFile(0, pointerFileName);
        if (thisPointerFile) {
            myWord = GetTokenText(0, thisPointerFile);
            if (*myWord) {
                settingsFile = LoadTokenFile(0, myWord);
                if (settingsFile) {
                    myWord = GetTokenText(0, settingsFile);
                    if (*myWord) {
                        width = atoi((int)myWord);
                        state->screenWidth = width;
                    }
                    myWord = GetTokenText(1, settingsFile);
                    if (*myWord) {
                        thisHeight = atoi((int)myWord);
                        state->screenHeight = thisHeight;
                    }
                    myWord = GetTokenText(2, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configPrimaryWord)) {
                            state->usePrimaryDevice = 1;
                        }
                        if (!_strcmpi((int)myWord, configNotPrimaryWord)) {
                            state->usePrimaryDevice = 0;
                        }
                    }
                    myWord = GetTokenText(3, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configSoftwareWord)) {
                            state->useSoftware3d = 1;
                        }
                        if (!_strcmpi((int)myWord, configHardwareWord)) {
                            state->useSoftware3d = 0;
                        }
                    }
                    state->useSoftware3d = 0;
                    myWord = GetTokenText(4, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configSystemMemoryWord)) {
                            state->useSystemMemory = 1;
                        } else {
                            state->useSystemMemory = 0;
                        }
                    }
                    myWord = GetTokenText(5, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configFullScreenWord)) {
                            state->fullScreen = 1;
                        } else {
                            state->fullScreen = 0;
                        }
                    }
                    myWord = GetTokenText(6, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configLogCapsWord)) {
                            state->logCaps = 1;
                        } else {
                            state->logCaps = 0;
                        }
                    }
                    myWord = GetTokenText(7, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configAlphaWord)) {
                            state->blendOption = 1;
                        } else {
                            state->blendOption = 0;
                        }
                    }
                    myWord = GetTokenText(8, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configDirect3d2Word)) {
                            state->useDirect3d2 = 1;
                        } else {
                            state->useDirect3d2 = 0;
                        }
                    }
                    myWord = GetTokenText(9, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configDirectXDriverWord)) {
                            state->driverKind = 0;
                        }
                        if (!_strcmpi((int)myWord, configSoftwareDriverWord)) {
                            state->driverKind = 1;
                        }
                        if (!_strcmpi((int)myWord, configDllDriverWord)) {
                            myWord = GetTokenText(13, settingsFile);
                            if (*myWord) {
                                state->driverKind = 2;
                                state->driverFileName = DuplicateString(myWord);
                                InitDriverChoice(2, (GraphicsDriverChoice *)&driverChoice);
                                driverName = state->driverFileName;
                                if (ChooseGraphicsDriver((GraphicsDriverChoice *)&driverChoice, state)) {
                                } else {
                                    state->driverKind = 1;
                                }
                            }
                        }
                    }
                    myWord = GetTokenText(10, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configLogWord)) {
                            state->logEnabled = 1;
                        } else {
                            state->logEnabled = 0;
                        }
                    }
                    myWord = GetTokenText(11, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configDebugWord)) {
                            state->debugOutput = 1;
                        } else {
                            state->debugOutput = 0;
                        }
                    }
                    myWord = GetTokenText(12, settingsFile);
                    if (*myWord) {
                        if (!_strcmpi((int)myWord, configSoftwareLockWord)) {
                            state->lockDuringScene = 1;
                        } else {
                            state->lockDuringScene = 0;
                        }
                    }
                    FreeTokenFile(settingsFile);
                }
            }
            FreeTokenFile(thisPointerFile);
        }
    }
}

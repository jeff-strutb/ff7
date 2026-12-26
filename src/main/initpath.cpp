#include "game.h"

/* WHAT IT DOES: Tells whether the program writes its log.
 * HOW: Looks for a secret word under the value SSI_DEBUG in the registry key of the game.
 *      Capital letters do not matter. The value must take 16 bytes in the registry, which is
 *      the length of the word with its end.
 * Entry: nothing.
 * Exit: returns 1 when the word is there, else 0. */
/* @implements 0x004067A0 ff7 IsLogWanted */
int IsLogWanted(void)
{
    int valueText[64];
    int valueType;
    int oneIsWanted;
    int valueSize;
    int thisRegistryKey;

    oneIsWanted = 0;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)logSettingKey, 0, 1, (int)&thisRegistryKey)) {
        valueSize = 16;
        if (!RegQueryValueExA(thisRegistryKey, (int)logSettingValueName, 0, (int)&valueType, (int)valueText, (int)&valueSize) && (valueSize == 16 && !_strcmpi((int)("SHOWMETHEAPPLOG"), (int)valueText))) {
            oneIsWanted = 1;
        }
        RegCloseKey(thisRegistryKey);
    }
    return oneIsWanted;
}

/* WHAT IT DOES: Reads the settings of the graphics from the registry: display device, kind of
 *      driver, picture size and options.
 * HOW: The display device is 16 bytes; all zero stands for the first one. The path of the
 *      driver is only read when the kind is 2 or more. It goes on after a value that is
 *      missing.
 * Entry: the record for the settings.
 * Exit: returns 1 when every value was read, else 0. */
/* @implements 0x0040682D ff7 ReadGraphicsSettings */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ReadGraphicsSettings(PathBuffer *settings)
{
    int zeroDevice;
    int theZeroIdSecond;
    int zeroThird;
    int zeroIdFourth;
    int driverPath[65];
    int result;
    int valueTypeUsed;
    int graphicsKey;
    int valueSizeValue;

    result = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)graphicsSettingsKey, 0, 0xf003f, (int)&graphicsKey)) {
        valueSizeValue = 16;
        if (!RegQueryValueExA(graphicsKey, (int)graphicsDeviceValueName, 0, (int)&valueTypeUsed, (int)settings, (int)&valueSizeValue)) {
            memset(&zeroDevice, 0, 16);
            if (memcmp((const void *)settings, (const void *)&zeroDevice, 16)) {
                settings->hasDeviceId = 1;
            } else {
                settings->hasDeviceId = 0;
            }
        } else {
            result = 0;
        }
        valueSizeValue = 4;
        if (RegQueryValueExA(graphicsKey, (int)driverKindValueName, 0, (int)&valueTypeUsed, (int)settings + 20, (int)&valueSizeValue)) {
            result = 0;
        }
        if (settings->driverSetting >= 2) {
            valueSizeValue = 260;
            if (RegQueryValueExA(graphicsKey, (int)driverPathValueName, 0, (int)&valueTypeUsed, (int)driverPath, (int)&valueSizeValue)) {
                result = 0;
                settings->driverPath = 0;
            } else {
                strcpy((char *)((int)settings + 24), (const char *)driverPath);
            }
        }
        valueSizeValue = 4;
        if (RegQueryValueExA(graphicsKey, (int)pictureSizeValueName, 0, (int)&valueTypeUsed, (int)settings + 284, (int)&valueSizeValue)) {
            result = 0;
        }
        valueSizeValue = 4;
        if (RegQueryValueExA(graphicsKey, (int)graphicsOptionsValueName, 0, (int)&valueTypeUsed, (int)settings + 288, (int)&valueSizeValue)) {
            result = 0;
        }
        RegCloseKey(graphicsKey);
    } else {
        result = 0;
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the graphics settings of the registry into the graphics record before the
 *      graphics are opened.
 * HOW: Picture size 0 asks for a screen of 320 by 240, sizes 1 and 2 for 640 by 480. Bit 0 of
 *      the options keeps the drawing surface in system memory. Kind of driver 0 is the software
 *      renderer, 1 Direct3D, 2 a driver in a DLL; when the DLL cannot be used, the software
 *      renderer takes its place, as it does for any other number. The game always asks for the
 *      full screen and the newer Direct3D interface. When a value is missing in the registry,
 *      nothing is set at all.
 * Entry: the graphics record.
 * Exit: returns 1 when the settings were read, else 0. */
/* @implements 0x004069FD ff7 ApplyGraphicsSettings */
int ApplyGraphicsSettings(GraphicsState *graphics)
{
    int driverChoice;
    void *chosenDriverName;
    int spare[7];
    int wantsLogWord;
    int succeededHere;
    int deviceId[4];
    int hasDeviceId;
    int driverSettingUsed;
    int pathTextUsed[65];
    int sizeMode;
    int myOptionFlags;
    int unused[96];

    succeededHere = ReadGraphicsSettings((PathBuffer *)deviceId);
    if (succeededHere) {
        switch (sizeMode) {
        case 0:
            graphics->screenWidth = 320;
            graphics->screenHeight = 240;
            break;
        case 1:
            graphics->screenWidth = 640;
            graphics->screenHeight = 480;
            break;
        case 2:
            graphics->screenWidth = 640;
            graphics->screenHeight = 480;
        }
        switch (hasDeviceId) {
        case 0:
            graphics->usePrimaryDevice = 1;
            break;
        case 1:
            graphics->usePrimaryDevice = 0;
        }
        graphics->useSoftware3d = 0;
        if (myOptionFlags & 1) {
            graphics->useSystemMemory = 1;
        } else {
            graphics->useSystemMemory = 0;
        }
        graphics->fullScreen = 1;
        graphics->logCaps = 0;
        graphics->blendOption = 1;
        graphics->useDirect3d2 = 1;
        switch (driverSettingUsed) {
        case 0:
            graphics->driverKind = 1;
            break;
        case 1:
            graphics->driverKind = 0;
            break;
        case 2:
            graphics->driverKind = 2;
            graphics->driverFileName = DuplicateString((s8 *)pathTextUsed);
            InitDriverChoice(2, (GraphicsDriverChoice *)&driverChoice);
            chosenDriverName = graphics->driverFileName;
            if (ChooseGraphicsDriver((GraphicsDriverChoice *)&driverChoice, graphics)) {
            } else {
                graphics->driverKind = 1;
            }
            break;
        default:
            graphics->driverKind = 1;
        }
        wantsLogWord = IsLogWanted();
        graphics->logEnabled = wantsLogWord;
        graphics->debugOutput = wantsLogWord;
        graphics->lockDuringScene = 1;
    }
    return succeededHere;
}

/* WHAT IT DOES: Works out where the files of the game lie and whether sound and music are
 *      switched on.
 * HOW: Takes nine blocks of 256 bytes for the paths and fills them from the registry key of the
 *      game. Without a value it takes /ff7/ and folders below it. The files of the field, the
 *      world map and the minigames are read from the data folder after a full install, else
 *      from the folder ff7 of the disc. The folders for sound, music and MIDI lie in the data
 *      folder. Sound and music count as on unless their value is there and is not ON. After
 *      some of the calls the text of the last error is asked for and never used. When the key
 *      cannot be opened, all paths stay empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00406C50 ff7 ReadGamePaths */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ReadGamePaths(void)
{
    int gameKey;
    int soundValueName;
    s16 soundNameRest;
    int errorCode;
    int midiValueNameUsed;
    u8 midiNameRest;
    int dataType;
    int myErrorText[64];
    int theText[64];
    int valueSizeValue;

    soundValueName = soundSwitchName;
    soundNameRest = soundSwitchNameEnd;
    midiValueNameUsed = midiSwitchName;
    midiNameRest = midiSwitchNameEnd;
    installPath = AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 55);
    moviePath = AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 56);
    discDrive = (int)AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 57);
    dataPath = AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 58);
    soundPath = AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 59);
    musicPath = AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 60);
    midiPath = AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 61);
    minigamePath = AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 62);
    installDataPath = AllocateClearedMemory(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 63);
    errorCode = RegOpenKeyExA(-0x7ffffffe, (int)gamePathsKey, 0, 0x20019, (int)&gameKey);
    FormatMessageA(0x1000, 0, GetLastError(), 0, (int)myErrorText, 256, 0);
    if (!errorCode) {
        valueSizeValue = 256;
        errorCode = RegQueryValueExA(gameKey, (int)discDriveValueName, 0, (int)&dataType, (int)theText, (int)&valueSizeValue);
        strcpy((char *)discDrive, (const char *)theText);
        valueSizeValue = 256;
        errorCode = RegQueryValueExA(gameKey, (int)&soundValueName, 0, (int)&dataType, (int)theText, (int)&valueSizeValue);
        if (!errorCode) {
            if (!strcmp((const char *)theText, (const char *)"ON")) {
                isSoundOn = 1;
            } else {
                isSoundOn = 0;
            }
        } else {
            isSoundOn = 1;
        }
        valueSizeValue = 256;
        errorCode = RegQueryValueExA(gameKey, (int)&midiValueNameUsed, 0, (int)&dataType, (int)theText, (int)&valueSizeValue);
        if (!errorCode) {
            if (!strcmp((const char *)theText, (const char *)"ON")) {
                isMidiOn = 1;
            } else {
                isMidiOn = 0;
            }
        } else {
            isMidiOn = 1;
        }
        valueSizeValue = 256;
        errorCode = RegQueryValueExA(gameKey, (int)installPathValueName, 0, (int)&dataType, (int)theText, (int)&valueSizeValue);
        FormatMessageA(0x1000, 0, GetLastError(), 0, (int)myErrorText, 256, 0);
        if (!errorCode) {
            strcpy((char *)installPath, (const char *)theText);
        } else {
            strcpy((char *)installPath, (const char *)"/ff7/");
        }
        valueSizeValue = 256;
        errorCode = RegQueryValueExA(gameKey, (int)dataPathValueName, 0, (int)&dataType, (int)theText, (int)&valueSizeValue);
        FormatMessageA(0x1000, 0, GetLastError(), 0, (int)myErrorText, 256, 0);
        if (!errorCode) {
            strcpy((char *)dataPath, (const char *)theText);
        } else {
            strcpy((char *)dataPath, (const char *)"/ff7/data/");
        }
        valueSizeValue = 256;
        errorCode = RegQueryValueExA(gameKey, (int)moviePathValueName, 0, (int)&dataType, (int)theText, (int)&valueSizeValue);
        FormatMessageA(0x1000, 0, GetLastError(), 0, (int)myErrorText, 256, 0);
        if (!errorCode) {
            strcpy((char *)moviePath, (const char *)theText);
        } else {
            strcpy((char *)moviePath, (const char *)"/ff7/data/movies/");
        }
        valueSizeValue = 4;
        errorCode = RegQueryValueExA(gameKey, (int)fullInstallValueName, 0, (int)&dataType, (int)&isFullInstall, (int)&valueSizeValue);
        if (!errorCode) {
            if (isFullInstall) {
                strcpy((char *)installDataPath, (const char *)dataPath);
            } else {
                strcpy((char *)installDataPath, (const char *)discDrive);
                strcat((char *)installDataPath, (const char *)"ff7/");
            }
        } else {
            strcpy((char *)installDataPath, (const char *)discDrive);
            strcat((char *)installDataPath, (const char *)"ff7/");
        }
        strcpy((char *)soundPath, (const char *)dataPath);
        strcat((char *)soundPath, (const char *)"sound");
        strcpy((char *)musicPath, (const char *)dataPath);
        strcat((char *)musicPath, (const char *)"music");
        strcpy((char *)midiPath, (const char *)dataPath);
        strcat((char *)midiPath, (const char *)"midi");
        errorCode = RegCloseKey(gameKey);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the memory of the paths when the program ends.
 * HOW: Frees the nine blocks. The pointers stay as they are.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00407337 ff7 FreeGamePaths */
void FreeGamePaths(void)
{
    FreeMemory((int)installPath, "C:\\FF7\\Src\\main\\initpath.cpp", 222);
    FreeMemory((int)moviePath, "C:\\FF7\\Src\\main\\initpath.cpp", 223);
    FreeMemory(discDrive, "C:\\FF7\\Src\\main\\initpath.cpp", 224);
    FreeMemory((int)dataPath, "C:\\FF7\\Src\\main\\initpath.cpp", 225);
    FreeMemory((int)soundPath, "C:\\FF7\\Src\\main\\initpath.cpp", 226);
    FreeMemory((int)musicPath, "C:\\FF7\\Src\\main\\initpath.cpp", 227);
    FreeMemory((int)midiPath, "C:\\FF7\\Src\\main\\initpath.cpp", 228);
    FreeMemory((int)minigamePath, "C:\\FF7\\Src\\main\\initpath.cpp", 229);
    FreeMemory((int)installDataPath, "C:\\FF7\\Src\\main\\initpath.cpp", 230);
}

/* WHAT IT DOES: Writes the volume of the music and of the sound effects to the registry.
 * HOW: Opens the MIDI key for the music and the sound key for the effects and writes one number
 *      each. The answer only speaks for the second of the two whenever its key could be opened.
 * Entry: the volume of the music and of the effects, 0 to 100 each.
 * Exit: returns 0 when that worked, else 1. */
/* @implements 0x0040741A ff7 SaveVolumeSettings */
int SaveVolumeSettings(int musicVolume, int effectVolume)
{
    int registryKey;
    int failed;
    int statusNow;

    failed = 1;
    statusNow = RegOpenKeyExA(-0x7ffffffe, (int)musicVolumeKey, 0, 0x20006, (int)&registryKey);
    if (!statusNow) {
        failed = 1;
        statusNow = RegSetValueExA(registryKey, (int)musicVolumeValueName, 0, 4, (int)&musicVolume, 4);
        if (!statusNow) {
            failed = 0;
        }
        statusNow = RegCloseKey(registryKey);
    }
    statusNow = RegOpenKeyExA(-0x7ffffffe, (int)effectVolumeKey, 0, 0x20006, (int)&registryKey);
    if (!statusNow) {
        failed = 1;
        statusNow = RegSetValueExA(registryKey, (int)effectVolumeValueName, 0, 4, (int)&effectVolume, 4);
        if (!statusNow) {
            failed = 0;
        }
        statusNow = RegCloseKey(registryKey);
    }
    return failed;
}

/* WHAT IT DOES: Reads the volume of the music and of the sound effects from the registry and
 *      sets them.
 * HOW: Keeps each number between 0 and 100. The volumes are only set when neither value was
 *      missing. When a key itself cannot be opened, that is not noticed and the volume is
 *      whatever was on the stack. A key whose value was read is closed twice.
 * Entry: nothing.
 * Exit: returns 1 when the volumes were set, else 0. */
/* @implements 0x004074F0 ff7 LoadVolumeSettings */
int LoadVolumeSettings(void)
{
    int theOpenKey;
    int succeeded;
    int thisEffectVolume;
    int status;
    int valueType;
    int oneMusicVolume;
    int valueSize;

    succeeded = 1;
    status = RegOpenKeyExA(-0x7ffffffe, (int)musicVolumeKey, 0, 1, (int)&theOpenKey);
    if (!status) {
        valueSize = 4;
        status = RegQueryValueExA(theOpenKey, (int)musicVolumeValueName, 0, (int)&valueType, (int)&oneMusicVolume, (int)&valueSize);
        if (!status) {
            if (oneMusicVolume < 0) {
                oneMusicVolume = 0;
            }
            if (oneMusicVolume > 100) {
                oneMusicVolume = 100;
            }
            status = RegCloseKey(theOpenKey);
        } else {
            succeeded = 0;
        }
        RegCloseKey(theOpenKey);
    }
    status = RegOpenKeyExA(-0x7ffffffe, (int)effectVolumeKey, 0, 1, (int)&theOpenKey);
    if (!status) {
        valueSize = 4;
        status = RegQueryValueExA(theOpenKey, (int)effectVolumeValueName, 0, (int)&valueType, (int)&thisEffectVolume, (int)&valueSize);
        if (!status) {
            if (thisEffectVolume < 0) {
                thisEffectVolume = 0;
            }
            if (thisEffectVolume > 100) {
                thisEffectVolume = 100;
            }
            status = RegCloseKey(theOpenKey);
        } else {
            succeeded = 0;
        }
        RegCloseKey(theOpenKey);
    }
    if (succeeded) {
        SetGameVolumes(oneMusicVolume, thisEffectVolume);
    }
    return succeeded;
}

/* WHAT IT DOES: Gives the folder with the data of the game on the hard disk.
 * HOW: Returns the path that was read at the start.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x0040762A ff7 GetDataPath */
void *GetDataPath(void)
{
    return dataPath;
}

/* WHAT IT DOES: Gives the folder with the files of the field, the world map and the minigames.
 *      No place in the program calls it.
 * HOW: Returns the path that was worked out at the start: the hard disk after a full install,
 *      else the disc.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x00407634 ff7 GetInstallDataPath */
void *GetInstallDataPath(void)
{
    return installDataPath;
}

/* WHAT IT DOES: Gives the folder with the archive of the chocobo race.
 * HOW: Puts minigame/ behind the folder that depends on the kind of install. The text lies in
 *      one buffer that all the minigames share.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x0040763E ff7 GetChocoboPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *GetChocoboPath(void)
{
    memset(minigamePath, 0, 256);
    strcpy((char *)minigamePath, (const char *)installDataPath);
    strcat((char *)minigamePath, (const char *)"minigame/");
    return minigamePath;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the folder with the archive of the fort battle.
 * HOW: Puts minigame/ behind the folder that depends on the kind of install. The text lies in
 *      one buffer that all the minigames share.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x004076AF ff7 GetCondorPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *GetCondorPath(void)
{
    memset(minigamePath, 0, 256);
    strcpy((char *)minigamePath, (const char *)installDataPath);
    strcat((char *)minigamePath, (const char *)"minigame/");
    return minigamePath;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the folder with the archive of the motorcycle chase.
 * HOW: Puts minigame/ behind the folder that depends on the kind of install. The text lies in
 *      one buffer that all the minigames share.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x00407720 ff7 GetHighwayPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *GetHighwayPath(void)
{
    memset(minigamePath, 0, 256);
    strcpy((char *)minigamePath, (const char *)installDataPath);
    strcat((char *)minigamePath, (const char *)"minigame/");
    return minigamePath;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the folder with the archive of the roller coaster.
 * HOW: Puts minigame/ behind the folder that depends on the kind of install. The text lies in
 *      one buffer that all the minigames share.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x00407791 ff7 GetCoasterPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *GetCoasterPath(void)
{
    memset(minigamePath, 0, 256);
    strcpy((char *)minigamePath, (const char *)installDataPath);
    strcat((char *)minigamePath, (const char *)"minigame/");
    return minigamePath;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the folder with the archive of the snowboard game.
 * HOW: Puts minigame/ behind the folder that depends on the kind of install. The text lies in
 *      one buffer that all the minigames share.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x00407802 ff7 GetSnowboardPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *GetSnowboardPath(void)
{
    memset(minigamePath, 0, 256);
    strcpy((char *)minigamePath, (const char *)installDataPath);
    strcat((char *)minigamePath, (const char *)"minigame/");
    return minigamePath;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the folder with the archive of the submarine game.
 * HOW: Puts minigame/ behind the folder that depends on the kind of install. The text lies in
 *      one buffer that all the minigames share.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x00407873 ff7 GetSubmarinePath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *GetSubmarinePath(void)
{
    memset(minigamePath, 0, 256);
    strcpy((char *)minigamePath, (const char *)installDataPath);
    strcat((char *)minigamePath, (const char *)"minigame/");
    return minigamePath;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the folder with the MIDI music. No place in the program calls it.
 * HOW: Returns the path that was worked out at the start.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x004078E4 ff7 GetMidiFolder */
void *GetMidiFolder(void)
{
    return midiPath;
}

/* WHAT IT DOES: Gives the folder with the sound effects. No place in the program calls it.
 * HOW: Returns the path that was worked out at the start.
 * Entry: nothing.
 * Exit: returns the path. */
/* @implements 0x004078EE ff7 GetSoundFolder */
void *GetSoundFolder(void)
{
    return soundPath;
}

/* WHAT IT DOES: Gives the path of an archive by the number it is opened under. No place in the
 *      program calls it.
 * HOW: The numbers are 0 models of the field, 1 fields, 2 battle, 3 magic, 4 menu, 5 world map,
 *      6 fort battle, 7 chocobo race, 8 motorcycle chase, 9 roller coaster, 10 snowboard, 11
 *      MIDI music, 14 cameras of the movies, 15 closing part, 16 disc change and game over, 17
 *      submarine. For any other number the last path comes back.
 * Entry: number of the archive.
 * Exit: returns the path, in a buffer that the next call writes over. */
/* @implements 0x004078F8 ff7 GetArchivePath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int GetArchivePath(int archiveNumber)
{
    int midiArchive;

    switch (archiveNumber) {
    case 0:
        strcpy(archivePath, (const char *)installDataPath);
        strcat(archivePath, (const char *)"field/char.lgp");
        break;
    case 1:
        strcpy(archivePath, (const char *)installDataPath);
        strcat(archivePath, (const char *)"field/flevel.lgp");
        break;
    case 2:
        strcpy(archivePath, (const char *)dataPath);
        strcat(archivePath, (const char *)"battle/battle.lgp");
        break;
    case 3:
        strcpy(archivePath, (const char *)dataPath);
        strcat(archivePath, (const char *)"battle/magic.lgp");
        break;
    case 4:
        strcpy(archivePath, (const char *)dataPath);
        strcat(archivePath, (const char *)"menu/menu_us.lgp");
        break;
    case 5:
        strcpy(archivePath, (const char *)installDataPath);
        strcat(archivePath, (const char *)"wm/world_us.lgp");
        break;
    case 6:
        strcpy(archivePath, (const char *)GetCondorPath());
        strcat(archivePath, (const char *)"condor.lgp");
        break;
    case 7:
        strcpy(archivePath, (const char *)GetChocoboPath());
        strcat(archivePath, (const char *)"chocobo.lgp");
        break;
    case 8:
        strcpy(archivePath, (const char *)GetHighwayPath());
        strcat(archivePath, (const char *)"high-us.lgp");
        break;
    case 9:
        strcpy(archivePath, (const char *)GetCoasterPath());
        strcat(archivePath, (const char *)"coaster.lgp");
        break;
    case 10:
        strcpy(archivePath, (const char *)GetSnowboardPath());
        strcat(archivePath, (const char *)"snowboard-us.lgp");
        break;
    case 11:
        midiArchive = GetMidiArchivePath();
        if (midiArchive) {
            strcpy(archivePath, (const char *)midiArchive);
        }
        break;
    case 14:
        strcpy(archivePath, (const char *)dataPath);
        strcat(archivePath, (const char *)"cd/moviecam.lgp");
        break;
    case 15:
        strcpy(archivePath, (const char *)dataPath);
        strcat(archivePath, (const char *)"cd/cr_us.lgp");
        break;
    case 16:
        strcpy(archivePath, (const char *)GetDataPath());
        strcat(archivePath, (const char *)"cd/disc_us.lgp");
        break;
    case 17:
        strcpy(archivePath, (const char *)GetSubmarinePath());
        strcat(archivePath, (const char *)"sub.lgp");
    }
    return (int)archivePath;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

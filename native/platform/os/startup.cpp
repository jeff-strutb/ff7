/* startup.cpp: what the game read from the registry and from the disc drive at its start
 * (src/main/initpath.cpp, registry.cpp, viewport_type.cpp, the check in main.cpp and in
 * disc_change.cpp). It is told of a full install in C:\ff7 with every disc in its drive, drawing
 * 640 x 480 on the graphics card; os/path.c finds the files behind those paths. What the player can
 * choose is in ff7.cfg (os/sys.c). */
#include <string.h>

#include "game.h"
#include "os.h"

/* ---- where things are ------------------------------------------------------------------------ */
static void *path_new(const char *text)
{
    void *p = AllocateClearedMemory(256, 1, "initpath", 0);
    if (!p)
        ff7_die("There is no memory for the game's paths.");
    strcpy((char *)p, text);
    return p;
}

void ReadGamePaths(void)
{
    installPath = path_new("C:/ff7/");
    moviePath = path_new("C:/ff7/data/movies/");
    discDrive = REF(path_new("D:/"));
    dataPath = path_new("C:/ff7/data/");
    installDataPath = path_new("C:/ff7/data/");       /* a full install: what else would be on the disc */
    soundPath = path_new("C:/ff7/data/sound");
    musicPath = path_new("C:/ff7/data/music");
    midiPath = path_new("C:/ff7/data/midi");
    minigamePath = path_new("");                   /* the minigames' folder is put together in it */
    isFullInstall = 1;
    isSoundOn = ff7_setting("Sound", 1) != 0;
    isMidiOn = ff7_setting("Music", 1) != 0;
}

void FreeGamePaths(void)
{
    ref<void> *all[] = {
        &installPath, &moviePath, (ref<void> *)&discDrive, &dataPath, &soundPath, &musicPath, &midiPath, &minigamePath, &installDataPath
    };
    for (auto *p : all) {
        FreeMemory(REF(*p), "initpath", 0);
        *p = 0;
    }
}

void *GetDataPath(void) { return dataPath; }
void *GetInstallDataPath(void) { return installDataPath; }
void *GetMidiFolder(void) { return midiPath; }
void *GetSoundFolder(void) { return soundPath; }

static void *minigame(void)
{
    memset((char *)minigamePath, 0, 256);
    strcpy((char *)minigamePath, (char *)installDataPath);
    strcat((char *)minigamePath, "minigame/");
    return minigamePath;
}
void *GetChocoboPath(void) { return minigame(); }
void *GetCondorPath(void) { return minigame(); }
void *GetHighwayPath(void) { return minigame(); }
void *GetCoasterPath(void) { return minigame(); }
void *GetSnowboardPath(void) { return minigame(); }
void *GetSubmarinePath(void) { return minigame(); }

/* the path of the archive of that number */
int GetArchivePath(int arg0)
{
    static const struct { int number; const char *name; } archive[] = {
        { 0, "field/char.lgp" },        { 1, "field/flevel.lgp" },       { 2, "battle/battle.lgp" },
        { 3, "battle/magic.lgp" },      { 4, "menu/menu_us.lgp" },       { 5, "wm/world_us.lgp" },
        { 6, "minigame/condor.lgp" },   { 7, "minigame/chocobo.lgp" },   { 8, "minigame/high-us.lgp" },
        { 9, "minigame/coaster.lgp" },  { 10, "minigame/snowboard-us.lgp" },
        { 14, "cd/moviecam.lgp" },      { 15, "cd/cr_us.lgp" },          { 16, "cd/disc_us.lgp" },
        { 17, "minigame/sub.lgp" },
    };
    if (arg0 == 11) {                            /* the music's, which the sound code knows */
        int name = GetMidiArchivePath();
        if (name)
            strcpy(archivePath, AT(char *, name));
    }
    for (auto &a : archive)
        if (a.number == arg0) {
            strcpy(archivePath, (char *)dataPath);
            strcat(archivePath, a.name);
        }
    return REF(archivePath);
}

/* ---- what ff7config.exe kept ------------------------------------------------------------------- */
/* 0: 320 x 240, 1: 640 x 480 with 320 x 240 pictures, 2: 640 x 480 */
int ReadScreenSizeMode(void) { return 2; }

int ApplyGraphicsSettings(GraphicsState *arg0)
{
    arg0->screenWidth = 640;
    arg0->screenHeight = 480;
    arg0->usePrimaryDevice = 1;                              /* the system's first graphics card */
    arg0->useSoftware3d = 0;
    arg0->useSystemMemory = 0;
    arg0->fullScreen = 1;
    arg0->logCaps = 0;
    arg0->blendOption = 1;
    arg0->useDirect3d2 = 1;
    arg0->driverKind = 0;                              /* Direct3D, not the software driver */
    arg0->debugOutput = arg0->logEnabled = 0;                 /* no message boxes for the developers */
    arg0->lockDuringScene = 1;
    return 1;
}

int ReadSoundDeviceId(u8 *) { return 0; }            /* no sound card of the player's choosing: the system's */
int ReadMidiDeviceNumber(int) { return 0; }             /* nor a MIDI one */

int ReadSoundOptions(int arg0)                      /* bit 0: left and right are the other way round */
{
    *AT(int *, arg0) = ff7_setting("SwapSpeakers", 0) & 1;
    return 1;
}

int ReadMidiOptions(int arg0)
{
    *AT(int *, arg0) = 0;
    return 1;
}

int ReadMidiDataType(int arg0)                      /* the music made for the disc's own SoundFont */
{
    strcpy(AT(char *, arg0), "SOUNDFONT_MIDI");
    return 1;
}

/* the volumes, 0 to 100: kept when the player leaves the menu, and put back at the start */
int SaveVolumeSettings(int arg0, int arg1)
{
    ff7_setting_put("MusicVolume", arg0);
    ff7_setting_put("SFXVolume", arg1);
    return 0;
}

static int volume(const char *name)
{
    int v = ff7_setting(name, 100);
    return v < 0 ? 0 : v > 100 ? 100 : v;
}

int LoadVolumeSettings(void)
{
    SetGameVolumes(volume("MusicVolume"), volume("SFXVolume"));
    return 1;
}

/* ---- the discs --------------------------------------------------------------------------------------
 * Which disc is in the drive: the one the game wants, so it never asks for another. */
int GetInsertedDisc(void)
{
    discDriveLetter[0] = 'D';
    discDriveLetter[1] = ':';
    insertedDisc = requiredDisc >= 1 && requiredDisc <= 3 ? requiredDisc : 1;
    return insertedDisc;
}

/* Windows said that a drive changed: no drive is used here */
void OnDiscMessage(int, int) {}

/* ---- the start ---------------------------------------------------------------------------------------
 * The original looked for swap space and for the set-up program's choices first, and ran that program
 * when there were none. */
void SetUpGame(int, int)
{
    GraphicsState *app;
    SetMemoryTracking(reportsMemory);
    ReadGamePaths();
    GetInsertedDisc();
    app = NewDefaultGraphicsState();
    if (!app)
        ff7_die("There is no memory for the game to start.");
    app->viewAngle = 90.0f;
    app->nearPlane = 0x42fa0000;                      /* 125.0f */
    app->farPlane = 50000.0f;
    ApplyGraphicsSettings(app);
    app->startProgram = REF(StartGame);
    app->runMode = REF(RunMainMode);
    app->endProgram = REF(EndGame);
    app->enterMode = REF(EnterMainMode);
    app->leaveMode = REF(LeaveMainMode);
    app->activateHandler = REF(OnGameActivated);
    app->deviceChangeHandler = REF(OnDeviceChanged);
    app->quitHandler = REF(RunQuitQuestion);
    app->mayQuitHandler = REF(MayQuitNow);
    app->mouseHandler = REF(OnMainMouseMove);
    app->keyboardHandler = REF(OnMainKey);
    SetGraphicsState(app);
}

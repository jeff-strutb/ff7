/* game.cpp: what the pause menu takes from the game's own records and sets in them, and the way out of any
 * part of the game to the title. */
#include <string.h>

#include "bindings.h"
#include "game.h"
#include "menu.h"
#include "os.h"
#include "pause.h"


/* The player's colours are in the saved game's data; the title has the game's blue. */
void game_look(uint32_t window[4])
{
    const int *from = windowColours;
    int i;
    if (pause_on_title() || !(from[0] | from[1] | from[2] | from[3]))
        from = (const int *)startWindowColours;
    for (i = 0; i < 4; i++)
        window[i] = (uint32_t)from[i];
}

int pause_on_title(void)
{
    return currentGameMode == 20 || currentGameMode == 27 || currentGameMode == 0;
}

/* The same volumes as the game's Config has: its page shows what is set here, too. */
int game_volume(int effects) { return effects ? GetEffectsMasterVolume() : GetWaveMusicMasterVolume(); }

void game_set_volume(int effects, int percent)
{
    if (effects)
        SetEffectsMasterVolume(percent);
    else
        SetWaveMusicMasterVolume(percent);
    configMusicVolume = GetWaveMusicMasterVolume();
    configEffectsVolume = GetEffectsMasterVolume();
    SaveVolumeSettings(configMusicVolume, configEffectsVolume);
}

/* ---- to the title -------------------------------------------------------------------------------------
 * Each part of the game has a routine that ends it, which the main loop calls before the next one begins
 * (SwitchGameMode). That one here is the game's main mode, and beginning it clears away what is left, as the
 * end of the program does (EndGame), and sets a new game's values, as after a lost battle (EnterMainMode). */
static int s_leaving;

int game_leaving(void) { return s_leaving; }

static void enter_title(refarg<GraphicsState> graphics_in)
{
    GraphicsState *graphics = graphics_in;
    int menu_gone = previousModule == 26;        /* the game over has freed the menu's pictures */
    s_leaving = 0;
    currentGameMode = 20;
    fieldRequest = 0;
    fieldRequestState = 0;

    StopGameTimer();
    RunSoundCommand(240, 0, 0, 0, 0, 0, 0, 0, 0);          /* the song */
    StopAllSoundEffects();
    FreeMovieCamera();
    CloseMovie();
    QuitFieldModule(REF(graphics));
    scriptModels = 0;                            /* or the next field after a battle goes on with this one's scripts */
    CloseWorldMapFromMenu();
    if (!menu_gone)
        FreeMenuGraphics();

    /* the menus' and the battles' own marks of how far they were */
    worldMenuOpen = 0;
    screenChangeStep = 0;
    battleResultsDone = 0;
    menuIsFinished = 0;
    mainMenuStarted = 0;
    mainMenuState = 0;
    currentMenuScreen = 0;
    menuTransition = 0;
    menuTutorialRuns = 0;
    menuMessageState = 0;
    separateScreenOpen = 0;
    loadScreenOpen = 0;
    saveScreenOpen = 0;
    nameScreenOpen = 0;
    phsScreenOpen = 0;
    shopScreenOpen = 0;
    isBattlePaused = 0;
    battlePaused = 0;
    battlesLocked = 0;

    randomBattlePending = 0;
    encounterStepCount = 0;
    encounterDanger = 0;
    startingBattleFlags = 0;
    encountersOff = 0;
    SetNewGamePosition();
    LoadKernelFiles();
    ResetMenuSettings();
    ResetFieldPreload();
    ResetBattleStartFlags();
    SetInputRepeat(200, 50);

    previousModule = 27;                         /* as the title comes after the opening pictures */
    graphics->flipOn = 0;
}

/* The next round of the main loop goes over to it. A loop of the game's own that stands in the way (the
 * fort's list, the question whether to quit) is told to end. */
void game_to_title(void)
{
    GraphicsState *graphics = GetGraphicsState();
    s_leaving = 1;
    fortListClosed = 1;
    quitChoosesNo = 1;
    quitIsAnswered = 1;
    graphics->quitRequested = 0;
    graphics->nextEnterMode = REF(enter_title);
    graphics->nextRunMode = REF(RunMainMode);
    graphics->nextLeaveMode = REF(LeaveMainMode);
    graphics->nextMouseHandler = REF(OnMainMouseMove);
    graphics->nextKeyboardHandler = REF(OnMainKey);
    graphics->modeRequested = 1;
}

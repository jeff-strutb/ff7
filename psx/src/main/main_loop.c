/* The main routine: starts the machine, then runs the field, the battle, the world map, the menus
 * and the minigames in turn, each from a program loaded over the last one. */
#include "ff7.h"

/* Where the programs go. */
#define PACKED_PROGRAM 0x80180000       /* read here, unpacked to PROGRAM */
#define NEXT_PROGRAM 0x801C0000         /* read here during a battle */
#define PROGRAM 0x800A0000
#define KEPT_FIELD 0x801B0000

/* The game's modes, game_mode. */
enum {
    MODE_FIELD = 1, MODE_BATTLE = 2, MODE_WORLD = 3, MODE_BATTLE_TEST = 4, MODE_MENU = 5,
    MODE_HIGHWAY = 6, MODE_CHOCOBO = 7, MODE_SNOWBOARD = 8, MODE_CONDOR = 9, MODE_SUBMARINE = 10,
    MODE_COASTER = 11, MODE_DISC = 12, MODE_SCRIPT_MENU = 13, MODE_SNOWBOARD_2 = 14, MODE_INSTRUMENTS = 16
};

/* What the field asks for, GameRequest.request. */
enum { ASK_MODE = 1, ASK_ENDING = 5, ASK_NEW_LOOP = 10, ASK_GAME_OVER = 26 };

/* What draws the picture after the screen's blank, blank_picture. */
enum { PICTURE_NONE, PICTURE_FADE, PICTURE_BATTLE_MENU, PICTURE_SWIRL, PICTURE_MENU };

typedef struct {
    s32 sector;
    s32 size;
} DiscFile;

/* The numbers of the entries of program_files. */
enum {
    FILE_INSTRUMENTS = 0, FILE_INSTRUMENTS_2 = 1, FILE_EFFECTS = 2, FILE_SOUND_TABLES = 3, FILE_SOUNDS = 4,
    FILE_FIELD = 5, FILE_WORLD = 6, FILE_CONDOR = 7, FILE_SNOWBOARD = 8, FILE_SNOWBOARD_2 = 9,
    FILE_DISC_CHANGE = 10, FILE_ENDING = 11, FILE_CHOCOBO = 12, FILE_COASTER = 13, FILE_SUBMARINE = 14,
    FILE_HIGHWAY = 15
};

/* The start of a command for the sound driver. The command's two values follow it in sound_first_value and
 * sound_second_value. */
typedef struct {
    s16 op;
    s16 pad;
} SoundCommand;

/* What the field leaves for the main routine. */
typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 request;
    /* 0x02 */ s16 value;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ u8 unk08[26];
    /* 0x22 */ s16 triangle;
    /* 0x24 */ s16 direction;
    /* 0x26 */ s16 requestState;
    /* 0x28 */ u8 unk28[19];
    /* 0x3B */ u8 encountersOff;
    /* 0x3C */ u8 unk3C;
    /* 0x3D */ u8 noGameOver;
    /* 0x3E */ u16 battleFlags;
    /* 0x40 */ u8 unk40[4];
    /* 0x44 */ s32 music;
    /* 0x48 */ u8 unk48[28];
    /* 0x64 */ s16 previousField;
} GameRequest;

/* What the battle gets, and what it leaves. */
typedef struct {
    /* 0x0 */ s16 battle;
    /* 0x2 */ u16 flags;                /* afterwards 1: lost, 8: the party ran away */
} BattleRequest;

/* One who walks in the field. */
typedef struct {
    /* 0x00 */ u8 unk00[12];
    /* 0x0C */ s32 x;
    /* 0x10 */ s32 y;
    /* 0x14 */ u8 unk14[34];
    /* 0x36 */ u8 direction;
    /* 0x37 */ u8 unk37[59];
    /* 0x72 */ s16 triangle;
    /* 0x74 */ u8 unk74[16];
} FieldModel;                                       /* 0x84 bytes */

/* The saved game. It is read again at every use, as the clock changes it from outside. */
extern u8 savedGame[];
#define SAVE8(at) (*(volatile u8 *)&savedGame[(at) - 0x8009C6E4])
#define SAVE16(at) (*(volatile s16 *)&savedGame[(at) - 0x8009C6E4])
#define SAVE32(at) (*(volatile s32 *)&savedGame[(at) - 0x8009C6E4])
#define SECONDS SAVE32(0x8009D264)
#define COUNTDOWN SAVE32(0x8009D268)
#define SECOND_PART SAVE32(0x8009D26C)              /* 65536ths of a second */
#define COUNTDOWN_PART SAVE32(0x8009D270)
#define SAVED_WORLD_STATE SAVE32(0x8009D274)
#define SAVED_MODE SAVE16(0x8009D278)
#define SAVED_MAP SAVE16(0x8009D27A)
#define SAVED_X SAVE16(0x8009D27E)
#define SAVED_Y SAVE16(0x8009D280)
#define SAVED_TRIANGLE SAVE16(0x8009D282)
#define SAVED_DIRECTION SAVE8(0x8009D284)
#define SAVED_STEP SAVE8(0x8009D285)
#define SAVED_STEP_OFFSET SAVE8(0x8009D286)
#define BATTLES_LOW SAVE8(0x8009D2A0)
#define BATTLES_HIGH SAVE8(0x8009D2A1)
#define ESCAPES_LOW SAVE8(0x8009D2A2)
#define ESCAPES_HIGH SAVE8(0x8009D2A3)
#define TIMER_FLAGS SAVE8(0x8009D2E7)
#define COASTER_SCORE_LOW SAVE8(0x8009D3EA)
#define COASTER_SCORE_HIGH SAVE8(0x8009D3EB)
#define DISC SAVE8(0x8009D588)
#define SUBMARINE_GAME SAVE8(0x8009D5E5)
#define SUBMARINE_SCORE_LOW SAVE8(0x8009D5E6)
#define SUBMARINE_SCORE_HIGH SAVE8(0x8009D5E7)

extern DiscFile program_files[];
extern u8 battle_paused;
extern u8 isBattlePaused;
extern BattleRequest battleRequest;
extern u8 battle_request_flags;
extern s16 encounter_danger;
extern s32 next_program_sector;
extern u8 loading_fade;
extern s16 kept_field;
extern s32 world_map_state;
extern u8 battles_are_off;
extern u8 party_has_changed;
extern s32 next_program_memory;
extern s32 world_place_number;
extern volatile FieldModel field_models[];
extern volatile s16 screen_buffer;
extern s16 screen_blank_passed;
extern u32 fade_lists[];
extern DRAWENV draw_settings[];
extern DISPENV display_settings[];
extern u8 randomBattlePending;
extern volatile s16 blank_picture;
extern s32 next_program_size;
extern s32 world_battle_request;
extern s16 player_model;
extern s16 preloadState;
extern volatile s16 last_game_mode;
extern SoundCommand sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s16 field_number;
extern GameRequest field_state;
extern u8 encounter_shift;
extern u8 encounter_place;
extern volatile s16 game_mode;
extern u8 encounterStepCount;
extern u8 saved_battle_sound_flags;
extern s32 fieldTutorialScript;

extern void StartNothing(void);
extern void LoadingFadeStep(void);
extern void SwirlDraw(void);
extern void BattleRun(void);
extern void BattleSettingsClear(void);
extern s32 KernelInit(void);
extern void SavedGameInit(void);
extern void UnpackBinWithClearedEnd(void *packed, void *dest);
extern void PadStart(void);
extern void RunBattleResults(void);
extern void RunMainMenu(s32 value);
extern void NameMenuRun(s32 value);
extern void PartyMenuRun(s32 value);
extern void ShopMenuRun(s32 value);
extern s32 LoadMenuRun(void);
extern void SaveMenuRun(void);
extern void MateriaStealRun(void);
extern void MateriaReturnRun(void);
extern void CharacterUnequipRun(s32 value);
extern void FlashbackPartyRestoreRun(s32 value);
extern void FlashbackPartyStoreRun(s32 value);
extern void StoreCharacterLevels(void);
extern void HitPointsScaleRun(void);
extern void MasteredMateriaCheckRun(s32 value);
extern void MasteredMateriaTradeRun(s32 value);
extern void UpdatePartyLimits(void);
extern void ComputePartyStats(void);
extern void ResetMenuSettings(void);
extern void InstrumentsLoadMore(void *tables, void *sounds);
extern void SoundDriverStart(void *instruments, void *effects);
extern void EffectScriptsLoad(void *instruments);
extern void SoundDriverStop(void);
extern void RunSoundCommand(void);
extern void ResetSavedVars(void);
extern void DiscStart(void);
extern void DiscReset(void);
extern void DiscRead(s32 sector, s32 size, void *dest, void (*done)(void));
extern void DiscReadWait(s32 sector, s32 size, void *dest, void (*done)(void));
extern s32 GetDiscNumber(void);
extern s32 DiscStep(void);
extern void SpuInit(void);
extern void InitGeom(void);
extern void ResetCallback(void);
extern void VSyncCallback(void (*handler)(void));
extern void StopCallback(void);
extern void SetMem(s32 mode);
extern void SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern void SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern void ResetGraph(s32 mode);
extern void SetGraphDebug(s32 level);
extern void SetDispMask(s32 on);
extern s32 DrawSync(s32 mode);
extern void ClearImage(RECT *area, s32 r, s32 g, s32 b);
extern void DrawOTag(u32 *ot);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);
extern s32 DiscChangeRun(s32 disc);
extern void FirstPictureShow(void);
extern u32 UpdateSubmarine(s32 game);
extern void RunChase(void);
extern void RunRaceStage(void);
extern void RunSnowboardGame(void);
extern void RunSaucerSnowboard(void);
extern u32 CoasterRun(void);
extern void EndingRun(s32 kind);
extern void GameOverRun(void);
extern void EnterField(void);
extern s32 RunWorldMapFrame(s32 *state, s32 *map, s32 *battle, void *field);
extern void SetupFortBattle(void);
extern void SyncFieldParty(void);
extern void RunBattleMenu(void);

#define LOAD(file, dest) DiscRead(program_files[file].sector, program_files[file].size, (void *)(dest), 0)
#define LOAD_AND_WAIT(file, dest) DiscReadWait(program_files[file].sector, program_files[file].size, (void *)(dest), 0)
#define WAIT_FOR_DISC() while (DiscStep() != 0) { }
#define UNPACK(source) UnpackBinWithClearedEnd((void *)(source), (void *)PROGRAM)

/*
 * @routine main 8001117C SoundPlayMenu
 * WHAT IT DOES: Plays a sound effect of the menu's kind.
 * HOW: Sends the sound driver command 241 and then command 32, with 64 for the middle and the sound.
 * Entry: the sound. Exit: sound_command holds the last command.
 */
void SoundPlayMenu(u16 sound)
{
    sound_command.op = 241;
    RunSoundCommand();
    sound_command.op = 32;
    sound_first_value = 64;
    sound_second_value = sound;
    RunSoundCommand();
}

/*
 * @routine main 800111E4 PrepareBattleStart
 * WHAT IT DOES: Goes from the field or the world map into a battle, and comes back when it is over.
 * HOW: Sends the sound driver command 244, plays sound 43 unless a setting of the saved game forbids
 *      it, hands over which battle it is and its flags, and runs the battle.
 * Entry: GameRequest.value and battleFlags, battle_request_flags. Exit: the battle's result in battleRequest.flags.
 */
void PrepareBattleStart(void)
{
    sound_command.op = 244;
    RunSoundCommand();
    if ((saved_battle_sound_flags & 0x30) == 0) {
        SoundPlayMenu(43);
    }
    battleRequest.battle = field_state.value;
    battleRequest.flags = field_state.battleFlags;
    battleRequest.flags |= battle_request_flags;
    BattleRun();
    battle_request_flags = 0;
}

/*
 * @routine main 80011274 SoundLoadAgain
 * WHAT IT DOES: Loads the sound driver's effects again.
 * HOW: Reads two files, waiting for each, and gives both to the driver.
 * Entry: nothing. Exit: nothing.
 */
void SoundLoadAgain(void)
{
    LOAD(FILE_SOUNDS, 0x800E0000);
    WAIT_FOR_DISC();
    LOAD(FILE_SOUND_TABLES, 0x800A0000);
    WAIT_FOR_DISC();
    InstrumentsLoadMore((void *)0x800A0000, (void *)0x800E0000);
}

/*
 * @routine main 800112E8 WorldMapRun
 * WHAT IT DOES: Loads the world map's program and runs it.
 * HOW: After a battle the program was read during the battle already. The program gets where the
 *      party stands and says why it ended. When the field that was left is entered again its data
 *      is still in memory, and the program is told so.
 * Entry: the mode before in last_game_mode. Exit: world_map_state says why it ended, field_number is the map.
 */
void WorldMapRun(void)
{
    if (last_game_mode == MODE_BATTLE) {
        WAIT_FOR_DISC();
        UNPACK(NEXT_PROGRAM);
    } else {
        WAIT_FOR_DISC();
        LOAD(FILE_WORLD, PACKED_PROGRAM);
        WAIT_FOR_DISC();
        UNPACK(PACKED_PROGRAM);
    }
    if (world_map_state != 2) {
        if (last_game_mode == MODE_BATTLE) {
            world_map_state = 1;
        } else {
            world_map_state = 0;
        }
        world_place_number = field_number;
    }
    if (field_number != kept_field || field_number == 0) {
        screen_buffer = RunWorldMapFrame(&world_map_state, &world_place_number, &world_battle_request, 0);
    } else {
        screen_buffer = RunWorldMapFrame(&world_map_state, &world_place_number, &world_battle_request, (void *)KEPT_FIELD);
        kept_field = 0;
        preloadState = 0;
    }
    field_number = field_state.value;
}

/*
 * @routine main 8001146C LoadingFadeDraw
 * WHAT IT DOES: Goes on fading the screen while the next program is loaded.
 * HOW: Changes over the two pictures, works out the next step of the fade and draws it.
 * Entry: loading_fade says whether there is a fade. Exit: screen_buffer is the other picture.
 */
void LoadingFadeDraw(void)
{
    if (loading_fade != 0) {
        screen_buffer++;
        screen_buffer &= 1;
        LoadingFadeStep();
        PutDispEnv(&display_settings[screen_buffer]);
        PutDrawEnv(&draw_settings[screen_buffer]);
        DrawOTag(&fade_lists[screen_buffer]);
    }
}

/*
 * @routine main 8001155C ScreenBlankRun
 * WHAT IT DOES: Runs at every blank of the screen: draws what must go on while the disc is read, and
 *      moves the clocks.
 * HOW: blank_picture says what is to be drawn. A blank is 1092 of 65536 parts of a second. The game's
 *      clock goes up. The countdown goes down to 0, or up when a flag says so. Both stand still while
 *      one of two bytes is set.
 * Entry: nothing. Exit: the clocks in the saved game, screen_blank_passed is 1.
 */
void ScreenBlankRun(void)
{
    switch (blank_picture) {
    case PICTURE_NONE:
        break;
    case PICTURE_FADE:
        LoadingFadeDraw();
        break;
    case PICTURE_BATTLE_MENU:
        RunBattleMenu();
        break;
    case PICTURE_SWIRL:
        SwirlDraw();
        break;
    case PICTURE_MENU:
        RunBattleResults();
        break;
    }
    if (battle_paused == 0 && isBattlePaused == 0) {
        SECOND_PART += 0x444;
        if ((u32)SECOND_PART >> 16) {
            SECONDS++;
            SECOND_PART &= 0xFFFF;
        }
        COUNTDOWN_PART += 0x444;
        if ((u32)COUNTDOWN_PART >> 16) {
            if ((TIMER_FLAGS & 2) == 0) {
                if (COUNTDOWN != 0) {
                    COUNTDOWN--;
                }
            } else {
                COUNTDOWN++;
            }
            COUNTDOWN_PART &= 0xFFFF;
        }
    }
    screen_blank_passed = 1;
}

/*
 * @routine main 8001171C LibrariesStart
 * WHAT IT DOES: Starts the libraries for the screen, the geometry, the sound and the buttons.
 * HOW: Calls each one's start and sets the routine that runs at every blank of the screen.
 * Entry: nothing. Exit: nothing.
 */
void LibrariesStart(void)
{
    StopCallback();
    ResetCallback();
    ResetGraph(0);
    SpuInit();
    blank_picture = PICTURE_NONE;
    VSyncCallback(ScreenBlankRun);
    SetGraphDebug(0);
    SetDispMask(0);
    InitGeom();
}

/*
 * @routine main 80011784 ScreenBuffersInit
 * WHAT IT DOES: Sets up the two pictures that are drawn and shown in turn.
 * HOW: Each is 320 wide. One is shown while the other is drawn. Both are drawn with dither and are not
 *      cleared.
 * Entry: nothing. Exit: display_settings and draw_settings; the first of each is in use.
 */
void ScreenBuffersInit(void)
{
    SetDefDispEnv(&display_settings[0], 0, 232, 320, 240);
    SetDefDispEnv(&display_settings[1], 0, 0, 320, 240);
    SetDefDrawEnv(&draw_settings[0], 0, 8, 320, 224);
    SetDefDrawEnv(&draw_settings[1], 0, 240, 320, 224);
    draw_settings[0].dtd = 1;
    draw_settings[1].dtd = 1;
    draw_settings[0].isbg = 0;
    draw_settings[1].isbg = 0;
    PutDispEnv(&display_settings[0]);
    PutDrawEnv(&draw_settings[0]);
}

/*
 * @routine main 80011860 FieldRun
 * WHAT IT DOES: Loads the field's program and runs it.
 * HOW: After a menu it is still in memory. After a battle it was read during the battle already.
 * Entry: the mode before in last_game_mode. Exit: nothing, when the field is left.
 */
void FieldRun(void)
{
    if (last_game_mode != MODE_MENU && last_game_mode != MODE_SCRIPT_MENU) {
        if (last_game_mode != MODE_BATTLE) {
            LOAD(FILE_FIELD, PACKED_PROGRAM);
            WAIT_FOR_DISC();
            UNPACK(PACKED_PROGRAM);
        } else {
            WAIT_FOR_DISC();
            UNPACK(NEXT_PROGRAM);
        }
    }
    SyncFieldParty();
    EnterField();
}

/*
 * @routine main 80011920 KeptFieldForget
 * WHAT IT DOES: Forgets the field whose data was kept in memory.
 * HOW: Sets its two numbers to 0.
 * Entry: nothing. Exit: preloadState and kept_field are 0.
 */
void KeptFieldForget(void)
{
    preloadState = 0;
    kept_field = 0;
}

/*
 * @routine main 80011938 SoundLoadAtStart
 * WHAT IT DOES: Loads the sound driver's instruments and effects when the game starts.
 * HOW: Reads three files, waiting for each, and gives them to the driver.
 * Entry: nothing. Exit: nothing.
 */
void SoundLoadAtStart(void)
{
    LOAD(FILE_INSTRUMENTS, 0x800F0000);
    WAIT_FOR_DISC();
    LOAD(FILE_INSTRUMENTS_2, 0x801B0000);
    WAIT_FOR_DISC();
    LOAD(FILE_EFFECTS, 0x801BC800);
    WAIT_FOR_DISC();
    SoundDriverStart((void *)0x800F0000, (void *)0x801BC800);
    EffectScriptsLoad((void *)0x801B0000);
}

/*
 * @routine main 800119E4 SavePlaceWrite
 * WHAT IT DOES: Writes into the saved game where the party stands.
 * HOW: On the world map or in a field, the map's number, the place, the way the leader looks, and how
 *      far the count of steps to the next battle is.
 * Entry: nothing. Exit: the saved game.
 */
void SavePlaceWrite(void)
{
    if (game_mode == MODE_WORLD) {
        SAVED_WORLD_STATE = 2;
        SAVED_MODE = MODE_WORLD;
    } else {
        SAVED_WORLD_STATE = 0;
        SAVED_MODE = MODE_FIELD;
    }
    SAVED_MAP = field_number;
    SAVED_X = field_models[player_model].x >> 12;
    SAVED_Y = field_models[player_model].y >> 12;
    SAVED_TRIANGLE = field_models[player_model].triangle;
    SAVED_DIRECTION = field_models[player_model].direction;
    SAVED_STEP = encounter_place;
    SAVED_STEP_OFFSET = encounter_shift;
}

/*
 * @routine main 80011AEC SavePlaceRead
 * WHAT IT DOES: Puts the party where the saved game says.
 * HOW: The reverse of the routine before it. A mode of 0 becomes the field.
 * Entry: the saved game. Exit: world_map_state, game_mode, field_number and the field's request.
 */
void SavePlaceRead(void)
{
    world_map_state = SAVED_WORLD_STATE;
    game_mode = SAVED_MODE;
    if (game_mode == 0) {
        game_mode = MODE_FIELD;
    }
    field_number = SAVED_MAP;
    field_state.previousField = SAVED_MAP;
    field_state.x = SAVED_X;
    field_state.y = SAVED_Y;
    field_state.triangle = SAVED_TRIANGLE;
    field_state.direction = SAVED_DIRECTION;
    encounter_place = SAVED_STEP;
    encounter_shift = SAVED_STEP_OFFSET;
}

/*
 * @routine main 80011BB4 SetNewGamePosition
 * WHAT IT DOES: Sets the place a new game starts at.
 * HOW: Disc 1, field 116, at the origin.
 * Entry: nothing. Exit: the saved game.
 */
void SetNewGamePosition(void)
{
    DISC = 1;
    SAVED_WORLD_STATE = 0;
    SAVED_MODE = MODE_FIELD;
    SAVED_MAP = 116;
    SAVED_X = 0;
    SAVED_Y = 0;
    SAVED_TRIANGLE = 0;
    SAVED_DIRECTION = 0;
    SAVED_STEP = 0;
    SAVED_STEP_OFFSET = 0;
}

/*
 * @routine main 80011C1C RunMainMode
 * WHAT IT DOES: The game's main routine. It never ends.
 * HOW: Starts the machine and shows the opening pictures. Then, for ever: the title's menu, a new or a
 *      saved game, and the game itself. In the game the mode says which program runs next. The
 *      program leaves a request, and the request and the mode before say what comes after it. During a
 *      battle the program that follows is read from the disc. Request 5 shows the ending, 26 the
 *      picture of the lost game, and 10 goes back to the title. The code that would leave the routine is
 *      still there in the original, at 80012810, and nothing reaches it. In the Japanese release no
 *      publisher's picture is shown when the console is switched on.
 * Entry: nothing. Exit: never.
 */
void RunMainMode(void)
{
    StartNothing();
    {
        char name[] = "battle.x";
        RECT screen = { 0, 0, 480, 472 };
        u32 score;

        SetMem(8);
        LibrariesStart();
        DiscStart();
#ifndef JAPAN
        LOAD_AND_WAIT(FILE_ENDING, PROGRAM);
        FirstPictureShow();
#endif
        KernelInit();
        for (;;) {
            field_state.battleFlags = 0;
            field_state.encountersOff = 0;
            BattleSettingsClear();
            SoundLoadAtStart();
            PadStart();
            LOAD_AND_WAIT(FILE_ENDING, PROGRAM);
            EndingRun(0);
            sound_command.op = 192;
            sound_first_value = 127;
            RunSoundCommand();
            ClearImage(&screen, 0, 0, 0);
            ResetMenuSettings();
            KeptFieldForget();
            ResetSavedVars();
            if (LoadMenuRun() == 1) {
                SavedGameInit();
                ResetMenuSettings();
                ResetSavedVars();
                SetNewGamePosition();
            }
            UpdatePartyLimits();
            for (;;) {
                if (DISC != GetDiscNumber()) {
                    LOAD_AND_WAIT(FILE_DISC_CHANGE, PROGRAM);
                    if (DiscChangeRun(DISC) == 1) {
                        field_state.request = 0;
                        DiscReset();
                        SoundDriverStop();
                        break;
                    }
                }
                ScreenBuffersInit();
                randomBattlePending = 0;
                encounterStepCount = 0;
                encounter_danger = 0;
                SavePlaceRead();
                last_game_mode = 0;
                for (;;) {
                    switch (game_mode) {
                    case MODE_FIELD:
                        FieldRun();
                        break;
                    case MODE_BATTLE:
                    case MODE_BATTLE_TEST:
                        BATTLES_LOW += 1;
                        if (BATTLES_LOW == 0) {
                            BATTLES_HIGH += 1;
                        }
                        if (party_has_changed == 1) {
                            ComputePartyStats();
                            UpdatePartyLimits();
                            party_has_changed = 0;
                        }
                        if (last_game_mode == MODE_FIELD) {
                            if (battles_are_off == 0) {
                                if (field_state.music != 0) {
                                    sound_command.op = 20;
                                    sound_first_value = field_state.music;
                                    RunSoundCommand();
                                }
                                next_program_sector = program_files[FILE_FIELD].sector;
                                next_program_size = program_files[FILE_FIELD].size;
                                next_program_memory = NEXT_PROGRAM;
                                PrepareBattleStart();
                                if (battleRequest.flags & 8) {
                                    ESCAPES_LOW += 1;
                                    if (ESCAPES_LOW == 0) {
                                        ESCAPES_HIGH += 1;
                                    }
                                }
                            }
                            if ((battleRequest.flags & 1) && field_state.noGameOver == 0) {
                                field_state.request = ASK_GAME_OVER;
                                battleRequest.flags = 0;
                            }
                            last_game_mode = MODE_BATTLE;
                            game_mode = MODE_FIELD;
                        } else {
                            if (world_battle_request < 0) {
                                battle_request_flags = 4;
                            } else {
                                battle_request_flags = 0;
                            }
                            if (world_battle_request & 0x20000000) {
                                battle_request_flags |= 2;
                            }
                            field_state.value = world_battle_request;
                            next_program_sector = program_files[FILE_WORLD].sector;
                            next_program_size = program_files[FILE_WORLD].size;
                            next_program_memory = NEXT_PROGRAM;
                            PrepareBattleStart();
                            if (battleRequest.flags & 8) {
                                ESCAPES_LOW += 1;
                                if (ESCAPES_LOW == 0) {
                                    ESCAPES_HIGH += 1;
                                }
                            } else if ((battleRequest.flags & 1) || (COUNTDOWN == 0 && (world_battle_request & 0x20000000))) {
                                battleRequest.flags = 0;
                                field_state.request = ASK_GAME_OVER;
                            } else if (world_battle_request & 0x40000000) {
                                while (blank_picture != PICTURE_NONE) {
                                }
                                last_game_mode = MODE_FIELD;
                                game_mode = MODE_FIELD;
                                break;
                            }
                            last_game_mode = MODE_BATTLE;
                            game_mode = MODE_WORLD;
                        }
                        break;
                    case MODE_WORLD:
                        SavePlaceWrite();
                        WorldMapRun();
                        switch (world_map_state) {
                        case 0:
                            last_game_mode = MODE_WORLD;
                            game_mode = MODE_FIELD;
                            break;
                        case 1:
                            last_game_mode = MODE_WORLD;
                            game_mode = MODE_BATTLE;
                            break;
                        case 2:
                            field_state.request = ASK_NEW_LOOP;
                            break;
                        }
                        break;
                    case MODE_INSTRUMENTS:
                        SoundLoadAgain();
                        field_state.requestState = 2;
                        last_game_mode = MODE_INSTRUMENTS;
                        game_mode = MODE_FIELD;
                        break;
                    case MODE_MENU:
                        while (blank_picture != PICTURE_NONE) {
                        }
                        while (DrawSync(1) != 0) {
                        }
                        SavePlaceWrite();
                        if (party_has_changed == 1) {
                            ComputePartyStats();
                            UpdatePartyLimits();
                            party_has_changed = 0;
                        }
                        switch (field_state.request) {
                        case 6:
                            NameMenuRun(field_state.value);
                            break;
                        case 7:
                            PartyMenuRun(field_state.value);
                            ComputePartyStats();
                            UpdatePartyLimits();
                            break;
                        case 8:
                            ShopMenuRun(field_state.value);
                            break;
                        case 9:
                            if (field_state.value == 1) {
                                RunMainMenu(fieldTutorialScript);
                            } else {
                                RunMainMenu(0);
                                field_state.request = 0;
                            }
                            break;
                        case 14:
                            SaveMenuRun();
                            break;
                        case 18:
                            FlashbackPartyStoreRun(field_state.value);
                            break;
                        case 19:
                            FlashbackPartyRestoreRun(field_state.value);
                            break;
                        }
                        SyncFieldParty();
                        field_state.requestState = 2;
                        last_game_mode = MODE_MENU;
                        game_mode = MODE_FIELD;
                        break;
                    case MODE_SCRIPT_MENU:
                        SavePlaceWrite();
                        switch (field_state.request) {
                        case 15:
                            MateriaStealRun();
                            break;
                        case 16:
                            MateriaReturnRun();
                            break;
                        case 17:
                            CharacterUnequipRun(field_state.value);
                            break;
                        case 21:
                            HitPointsScaleRun();
                            break;
                        case 22:
                            MasteredMateriaCheckRun(field_state.value);
                            break;
                        case 23:
                            MasteredMateriaTradeRun(field_state.value);
                            break;
                        case 24:
                            StoreCharacterLevels();
                            break;
                        }
                        if (field_state.request != 25) {
                            SyncFieldParty();
                        }
                        field_state.requestState = 2;
                        last_game_mode = MODE_SCRIPT_MENU;
                        game_mode = MODE_FIELD;
                        break;
                    case MODE_DISC:
                        if (DISC != GetDiscNumber()) {
                            LOAD_AND_WAIT(FILE_DISC_CHANGE, PROGRAM);
                            if (DiscChangeRun(DISC) == 1) {
                                field_state.request = ASK_NEW_LOOP;
                                break;
                            }
                        }
                        ScreenBuffersInit();
                        field_state.requestState = 2;
                        last_game_mode = MODE_DISC;
                        game_mode = MODE_FIELD;
                        break;
                    case MODE_HIGHWAY:
                        LOAD(FILE_HIGHWAY, PACKED_PROGRAM);
                        WAIT_FOR_DISC();
                        UNPACK(PACKED_PROGRAM);
                        RunChase();
                        last_game_mode = MODE_HIGHWAY;
                        game_mode = MODE_FIELD;
                        field_state.request = ASK_MODE;
                        break;
                    case MODE_CHOCOBO:
                        LOAD(FILE_CHOCOBO, PACKED_PROGRAM);
                        WAIT_FOR_DISC();
                        UNPACK(PACKED_PROGRAM);
                        RunRaceStage();
                        last_game_mode = MODE_CHOCOBO;
                        game_mode = MODE_FIELD;
                        field_state.request = ASK_MODE;
                        break;
                    case MODE_SNOWBOARD:
                        LOAD(FILE_SNOWBOARD, PACKED_PROGRAM);
                        WAIT_FOR_DISC();
                        UNPACK(PACKED_PROGRAM);
                        RunSnowboardGame();
                        last_game_mode = MODE_SNOWBOARD;
                        game_mode = MODE_FIELD;
                        field_state.request = ASK_MODE;
                        break;
                    case MODE_SNOWBOARD_2:
                        LOAD(FILE_SNOWBOARD_2, PACKED_PROGRAM);
                        WAIT_FOR_DISC();
                        UNPACK(PACKED_PROGRAM);
                        RunSaucerSnowboard();
                        last_game_mode = MODE_SNOWBOARD_2;
                        game_mode = MODE_FIELD;
                        field_state.request = ASK_MODE;
                        break;
                    case MODE_CONDOR:
                        LOAD(FILE_CONDOR, PACKED_PROGRAM);
                        WAIT_FOR_DISC();
                        UNPACK(PACKED_PROGRAM);
                        SetupFortBattle();
                        last_game_mode = MODE_CONDOR;
                        game_mode = MODE_FIELD;
                        field_state.request = ASK_MODE;
                        break;
                    case MODE_COASTER:
                        {
                            u8 high;

                            LOAD(FILE_COASTER, PACKED_PROGRAM);
                            WAIT_FOR_DISC();
                            UNPACK(PACKED_PROGRAM);
                            score = CoasterRun();
                            high = score >> 8;
                            COASTER_SCORE_LOW = score;
                            COASTER_SCORE_HIGH = high;
                            last_game_mode = MODE_COASTER;
                            game_mode = MODE_FIELD;
                            field_state.request = ASK_MODE;
                        }
                        break;
                    case MODE_SUBMARINE:
                        {
                            u8 high;

                            LOAD(FILE_SUBMARINE, PACKED_PROGRAM);
                            WAIT_FOR_DISC();
                            UNPACK(PACKED_PROGRAM);
                            score = UpdateSubmarine(SUBMARINE_GAME);
                            high = score >> 8;
                            SUBMARINE_SCORE_LOW = score;
                            SUBMARINE_SCORE_HIGH = high;
                            last_game_mode = MODE_SUBMARINE;
                            game_mode = MODE_FIELD;
                            field_state.request = ASK_MODE;
                        }
                        break;
                    }
                    if (field_state.request == ASK_ENDING) {
                        break;
                    }
                    if (field_state.request == ASK_GAME_OVER) {
                        break;
                    }
                    if (field_state.request == ASK_NEW_LOOP) {
                        break;
                    }
                }
                if (field_state.request == ASK_ENDING) {
                    LOAD_AND_WAIT(FILE_ENDING, PROGRAM);
                    EndingRun(1);
                    DiscReset();
                    SoundDriverStop();
                    break;
                }
                if (field_state.request == ASK_GAME_OVER) {
                    field_state.request = 0;
                    RunSoundCommand();
                    LOAD_AND_WAIT(FILE_DISC_CHANGE, PROGRAM);
                    GameOverRun();
                    sound_command.op = 192;
                    sound_first_value = 127;
                    RunSoundCommand();
                    DiscReset();
                    SoundDriverStop();
                    break;
                }
                if (field_state.request == ASK_NEW_LOOP) {
                    field_state.request = 0;
                    DiscReset();
                    SoundDriverStop();
                    break;
                }
            }
        }
    }
}

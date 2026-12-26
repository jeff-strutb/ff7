/* The start and the end of the battle, and what is asked for between two frames. */
#include "fort_battle.h"

/* The part of the pictures file that holds the music. Its first words are the places of its pieces. */
#define FORT_MUSIC ((s32 *)0x80188000)
#define MUSIC_OF_BATTLE 3
#define MUSIC_OF_LESSON 0
#define KEPT_UNITS 20
#define NUMBERED_KINDS 32

/* What the frame loop asks for. */
enum { ASKS_FOR_FRAME = 0, ASKS_FOR_RESTART = 1, ASKS_FOR_OTHER_KIND = 2, ASKS_FOR_SAME_UNITS = 3 };

/* The part of the saved game the battle uses. */
typedef struct {
    u8 unk000[0xB7C];
    s32 gil;                         /* 0B7C */
    u8 unkB80[0xCD];
    u8 battleNumber;                 /* 0C4D */
    u8 alliesLeft;
    u8 enemiesBeaten;
    u8 defeated;                     /* 0C50 */
    u8 unkC51[2];
    u8 enemiesLeft;                  /* 0C53 */
    u8 unkC54[3];
    u8 hireChoice;                   /* 0C57 */
} FortSavedGame;

/* A unit whose place was kept for another try. */
typedef struct {
    s16 x, y;                        /* x is -1 behind the last one */
    u16 kind;
    u16 turn;
} KeptFortUnit;                      /* 0x08 */

extern FortSavedGame savedGame;
extern KeptFortUnit kept_fort_units[];
extern s32 last_fort_buttons;
extern s16 fort_hire_choice;
extern u16 fort_cursor_hold_time;
extern s16 fort_hire_request;
extern s16 fort_unit_too_dear;
extern s16 fort_button_wait;
extern s16 hire_first_kind;
extern s32 fort_enemies_sent;
extern s32 fort_no_choice_first;
extern s32 fort_no_choice_second;
extern s32 fort_wave_time;
extern u16 fort_target_allowed;
extern s16 next_enemy_time;
extern s16 fort_aim_angle;
extern s32 fort_shown_frames;
extern s32 fort_start_zero_first;
extern s32 fort_start_zero_second;
extern s32 fort_start_zero_third;
extern s32 fort_start_zero_fourth;
extern s32 fort_ground_view;
extern s16 fort_start_minus_one;
extern s32 fort_warning_time;
extern u16 fort_minutes;
extern volatile u16 fort_minute_frames;
extern u16 fort_blink_time;
extern VECTOR fort_unread_vector;
extern s16 fort_unread_size;
extern s16 fort_unread_angle;
extern VECTOR fort_unread_scale;

extern s32 SetDefDrawEnv();
extern s32 SetDefDispEnv();
extern s32 PutDrawEnv();
extern s32 ClearOTagR();
extern s32 PadReadBoth(void);

void UpdateFortBattle(void);
void SetupFortPictures(void);

/* The place of a part, moved up to the next word. */
extern __inline__ s32 AlignFortPart(s32 offset)
{
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    return offset;
}

#define PLAY_FORT_MUSIC(part)                                           \
    {                                                                   \
        s32 place;                                                      \
                                                                        \
        place = AlignFortPart(FORT_MUSIC[part]) + (s32)FORT_MUSIC;      \
        FORT_SOUND.command = 16;                                        \
        FORT_SOUND.values[0] = place;                                   \
        RunSoundCommand();                                                \
    }

extern __inline__ void StopFortMusic(void)
{
    sound_command = 240;
    RunSoundCommand();
}

/* Keeps the place of all own units for another try. */
extern __inline__ void KeepFortUnits(void)
{
    s16 i;
    FortUnit *unit;
    KeptFortUnit *kept;

    unit = fort_units;
    kept = kept_fort_units;
    for (i = 0; i < KEPT_UNITS; i++) {
        if (unit->flags) {
            kept->x = unit->x;
            kept->y = MAP_TOP - unit->y;
            kept->kind = unit->kind;
            kept->turn = unit->heading;
            kept++;
        }
        unit++;
    }
    kept->x = -1;
}

/*
 * @routine condor 800B6B58 SetupFortBattle
 * WHAT IT DOES: Runs the whole game: loads it, shows frame after frame, and keeps the outcome in the saved game.
 * HOW: The number of the battle and the party's gil come from the saved game. A battle number above 6 counts as 0. The
 *      loop ends when a way out was set.
 * Entry: nothing. Exit: the gil, the units left on both sides, the enemies beaten and whether the battle was lost.
 */
void SetupFortBattle(void)
{
    s32 running;
    FortSavedGame *saved;

    saved = &savedGame;
    fort_model_divisor = 10;
    fort_phase = 1;
    fort_battle_number = saved->battleNumber;
    if (fort_battle_number >= 7) {
        fort_battle_number = 0;
    }
    fort_way_out = 0;
    fort_hire_choice = saved->hireChoice;
    fort_money = saved->gil;
    LoadFortCamera(160, 120, 1);
    LoadFortUnitData();
    StartFortBattle();
    PLAY_FORT_MUSIC(MUSIC_OF_BATTLE)
    running = 1;
    do {
        RunFortRequest(ControlFortBattle(&fort_camera, &fort_view));
        if (fort_way_out >= 4) {
            running = 0;
        }
    } while (running);
    DrawSync(0);
    SetDispMask(0);
    saved->alliesLeft = fort_ally_count;
    saved->enemiesLeft = fort_enemy_count;
    saved->enemiesBeaten = fort_enemies_sent - fort_enemy_count;
    saved->defeated = fort_way_out == 4;
    saved->gil = fort_money;
}

/*
 * @routine condor 800B6CF8 RunFortRequest
 * WHAT IT DOES: Does what the frame loop asks for.
 * HOW: 0 goes on with the battle. 1 starts it again, 2 changes between the lesson and the battle, 3 starts it again with
 *      the own units where they stood. In front of each of these the music ends and the screen goes dark. Anything else
 *      only ends the music.
 * Entry: the request. Exit: nothing.
 */
void RunFortRequest(s16 request)
{
    switch (request) {
    case ASKS_FOR_FRAME:
        UpdateFortBattle();
        break;
    case ASKS_FOR_RESTART:
        DrawSync(0);
        StopFortMusic();
        SetDispMask(0);
        while (PadReadBoth()) {
            VSync(0);
        }
        StartFortBattle();
        if (fort_phase == 1) {
            PLAY_FORT_MUSIC(MUSIC_OF_LESSON)
        } else {
            PLAY_FORT_MUSIC(MUSIC_OF_BATTLE)
        }
        break;
    case ASKS_FOR_OTHER_KIND:
        DrawSync(0);
        StopFortMusic();
        SetDispMask(0);
        if (fort_phase == 1) {
            fort_phase = 0;
        } else {
            fort_phase = 1;
        }
        StartFortBattle();
        if (fort_phase == 1) {
            PLAY_FORT_MUSIC(MUSIC_OF_BATTLE)
        } else {
            PLAY_FORT_MUSIC(MUSIC_OF_LESSON)
        }
        next_fort_message = 12;
        break;
    case ASKS_FOR_SAME_UNITS:
        DrawSync(0);
        StopFortMusic();
        SetDispMask(0);
        KeepFortUnits();
        PLAY_FORT_MUSIC(MUSIC_OF_LESSON)
        StartFortBattle();
        PLAY_FORT_MUSIC(MUSIC_OF_LESSON)
        break;
    default:
        DrawSync(0);
        StopFortMusic();
        break;
    }
    DrawSync(0);
}

/*
 * @routine condor 800B70C8 StartFortBattle
 * WHAT IT DOES: Sets the battle up from its beginning.
 * HOW: Clears all counters, states and camera values, sets the two buffers up with their drawing and display areas, puts
 *      the first units and the pictures of the panels in place and makes the markers. The whole picture memory that is
 *      shown is cleared once in front of that.
 * Entry: nothing. Exit: the state is FORT_OPENS, the screen is on.
 */
void StartFortBattle(void)
{
    s16 i;
    u16 page;
    u16 palette;

    if (fort_way_out == 3) {
        fort_phase = 2;
    }
    next_enemy_time = 0;
    fort_start_zero_third = 0;
    fort_shown_frames = 0;
    fort_blink_time = 0;
    fort_minute_frames = 0;
    fort_minutes = 0;
    fort_wave_time = 0;
    fort_way_out = 0;
    fort_outcome = 0;
    fort_start_zero_fourth = 0;
    fort_warning_time = 0;
    fort_target_mark_time = 0;
    fort_speed = 2;
    fort_unit_fading = 0;
    fort_hire_request = 0;
    fort_colour_change_count = 0;
    fort_fade_second_buffer = 0;
    fort_fade_first_buffer = 0;
    fort_fade = 0;
    last_fort_fade = 0;
    fort_aim_range = 0;
    damage_number_added = 0;
    next_fort_message = -1;
    fort_cursor_hold_time = 0;
    fort_enemies_sent = 0;
    fort_enemy_count = 0;
    fort_ally_count = 0;
    fort_next_sprite = 0;
    fort_limit_glow = 0;
    fort_enemy_advance = 0;
    fort_camera_turn.vx = 0;
    fort_camera_turn.vy = 0;
    fort_camera_turn.vz = 0;
    fort_second_turn.vx = 0;
    fort_second_turn.vy = 0;
    fort_second_turn.vz = 0;
    fort_camera_place.vx = 0;
    fort_camera_place.vy = 0;
    fort_camera_place.vz = 0;
    fort_unread_vector.vx = 0;
    fort_unread_vector.vy = 0;
    fort_unread_vector.vz = 256;
    fort_unread_size = 256;
    fort_aim_angle = 0;
    fort_unread_angle = 0;
    fort_unread_scale.vz = fort_unread_scale.vy = fort_unread_scale.vx = fort_camera_distance / fort_model_divisor;
    fort_state_time = 0;
    fort_notice = 0;
    last_fort_buttons = 0;
    fort_paused = 0;
    fort_start_minus_one = -1;
    fort_target_unit = -1;
    chosen_fort_unit = -1;
    fort_cursor_moved = 0;
    fort_ground_view = 0;
    fort_no_choice_first = 256;
    fort_no_choice_second = 0;
    fort_chosen_ground = 0;
    fort_start_zero_second = 0;
    fort_button_wait = 10;
    fort_cursor_mode = CURSOR_CHOOSES;
    fort_message_y = 96;
    fort_state = FORT_OPENS;
    fort_start_zero_first = 0;
    fort_target_allowed = 0;
    hire_first_kind = 0;
    fort_unit_too_dear = 0;
    for (i = 0; i < NUMBERED_KINDS; i++) {
        next_fort_unit_numbers[i] = 1;
    }
    SetDefDrawEnv(&fort_buffers[0].drawEnv, 0, 0, 320, 480);
    fort_buffers[0].drawEnv.isbg = 1;
    fort_buffers[0].drawEnv.r0 = 0;
    fort_buffers[0].drawEnv.g0 = 0;
    fort_buffers[0].drawEnv.b0 = 0;
    PutDrawEnv(&fort_buffers[0].drawEnv);
    DrawSync(0);
    SetDefDrawEnv(&fort_buffers[1].drawEnv, 0, 0, 320, 480);
    fort_buffers[1].drawEnv.isbg = 1;
    fort_buffers[1].drawEnv.r0 = 0;
    fort_buffers[1].drawEnv.g0 = 0;
    fort_buffers[1].drawEnv.b0 = 0;
    PutDrawEnv(&fort_buffers[1].drawEnv);
    DrawSync(0);
    fort_buffers[0].drawEnv.isbg = 0;
    fort_buffers[1].drawEnv.isbg = 0;
#ifdef JAPAN
    SetDefDispEnv(&fort_buffers[0].dispEnv, 0, 240, 320, 240);
    SetDefDispEnv(&fort_buffers[1].dispEnv, 0, 0, 320, 240);
    SetDefDrawEnv(&fort_buffers[0].drawEnv, 0, 8, 320, 220);
    SetDefDrawEnv(&fort_buffers[1].drawEnv, 0, 248, 320, 220);
#else
    SetDefDrawEnv(&fort_buffers[0].drawEnv, 0, 8, 320, 220);
    SetDefDispEnv(&fort_buffers[0].dispEnv, 0, 240, 320, 240);
    SetDefDrawEnv(&fort_buffers[1].drawEnv, 0, 248, 320, 220);
    SetDefDispEnv(&fort_buffers[1].dispEnv, 0, 0, 320, 240);
#endif
    fort_buffers[0].dispEnv.screen.x = 0;
    fort_buffers[0].dispEnv.screen.y = 8;
    fort_buffers[0].dispEnv.screen.w = 256;
    fort_buffers[0].dispEnv.screen.h = 216;
    fort_buffers[1].dispEnv.screen.x = 0;
    fort_buffers[1].dispEnv.screen.y = 8;
    fort_buffers[1].dispEnv.screen.w = 256;
    fort_buffers[1].dispEnv.screen.h = 216;
    page = GetTPage(0, 0, 960, 0);
    palette = GetClut(960, 240);
    fort_current_buffer = &fort_buffers[1];
    SetupFortPackets(&fort_buffers[0], page, palette, 0);
    SetupFortPackets(&fort_buffers[1], page, palette, 1);
    PlaceFirstFortUnits();
    SetupFortPictures();
    CreateFortMarkers();
    if (fort_current_buffer == &fort_buffers[0]) {
        fort_current_buffer = &fort_buffers[1];
        fort_draw_buffer = 1;
    } else {
        fort_current_buffer = &fort_buffers[0];
        fort_draw_buffer = 0;
    }
    ClearOTagR(fort_current_buffer->ot, 4096);
    SetDispMask(1);
    if (fort_phase == 1) {
        next_fort_message = 12;
    } else {
        next_fort_message = 1;
    }
}

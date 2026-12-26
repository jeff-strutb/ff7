/* One frame of the battle: the draw buffers change over, the units move, and the end of the battle is noticed. */
#include "condor.h"
#include "condor_inline.h"
#include "fort_panels.h"

/* The music file. Its first words are the places of the pieces. */
#define FORT_MUSIC 0x80188000

#define MUSIC_WON 1
#define MUSIC_LOST_LAST_BATTLE 2
#define MUSIC_LOST 4

#define MINUTE 3600                  /* frames, at 60 in a second */
#define LOWEST_PRICE 400

#define SET_RECT(r, left, top, width, height) \
    (r)->x = (left), (r)->y = (top), (r)->w = (width), (r)->h = (height)

/* The sound driver's next command as one record. The routine that ends the sounds reaches it that way. */
typedef struct {
    s16 command;
    s32 values[2];
} SoundCommand;

#define SOUND_COMMAND ((SoundCommand *)&sound_command)

/* Ends the sound of one channel. */
extern __inline__ void StopFortSound(s16 channel)
{
    SOUND_COMMAND->command = channel + 39;
    SOUND_COMMAND->values[0] = 64;
    SOUND_COMMAND->values[1] = 0;
    RunSoundCommand();
}

/* Starts a piece of the first three in the music file. Its place is rounded up to a full word. */
extern __inline__ void PlayFortMusic(s32 piece)
{
    s32 *file;
    s32 place;

    file = (s32 *)FORT_MUSIC;
    place = file[piece];
    if (place & 3) {
        place &= ~3;
        place += 4;
    }
    sound_command = 16;
    sound_first_value = place + (s32)file;
    RunSoundCommand();
}

/* The same with the place given. The original has both forms. */
extern __inline__ void PlayFortMusicAt(s32 place)
{
    if (place & 3) {
        place &= ~3;
        place += 4;
    }
    sound_command = 16;
    sound_first_value = place + FORT_MUSIC;
    RunSoundCommand();
}

/* Opens the ring of units when the player has asked for it, unless 21 own units stand already. */
extern __inline__ void UpdateFortHiring(void)
{
    if (fort_hire_request) {
        fort_hire_request = 0;
        if (!fort_state && !fort_notice) {
            if (fort_ally_count < 21) {
                PlayFortSound(0, 2);
                if (OpenHireWheel() == 1) {
                    BrightenFort();
                    fort_paused = 0;
                }
            } else {
                PlayFortSound(3, 4);
            }
        }
    }
}

/* AnimateFortUnits: moves on the animation of all units. It also exists by itself, with the same body. */
extern __inline__ void AnimateFortUnits(void)
{
    FortUnit *unit;
    s32 i;

    unit = fort_units;
    for (i = 0; i < 40; i++, unit++) {
        if (unit->flags) {
            AnimateFortUnit(unit);
        }
    }
}

/* Ends the battle with a victory. */
extern __inline__ void BeginFortVictory(void)
{
    BeginFortEnding();
    next_fort_message = 2;
    PlayFortMusic(MUSIC_WON);
    fort_state = FORT_ENDS_IN_VICTORY;
}

/*
 * @routine condor 800B7630 DoNothingForFort
 * WHAT IT DOES: Nothing. Only its address is taken.
 * HOW: Its body is empty. The two routines that load a file hand it to the disc driver as the routine to call when
 *      the file is there.
 * Entry: nothing. Exit: nothing.
 */
void DoNothingForFort(void)
{
}

/*
 * @routine condor 800B7638 BeginFortEnding
 * WHAT IT DOES: Gets the battle ready for its ending.
 * HOW: Ends the sounds on all four channels, lets the units wait, puts the message above the screen and dims the map.
 * Entry: nothing. Exit: chosen_fort_unit is -1, fort_state_time is 0.
 */
void BeginFortEnding(void)
{
    StopFortSound(1);
    StopFortSound(2);
    StopFortSound(3);
    StopFortSound(4);
    chosen_fort_unit = -1;
    fort_paused = 1;
    fort_state_time = 0;
    fort_message_y = -32;
    StartFortDimming();
}

/*
 * @routine condor 800B779C BeginFortDefeat
 * WHAT IT DOES: Starts the ending of a battle that is lost.
 * HOW: Shows message 7 with one piece of music in the last battle, number 6, and with another in all others.
 * Entry: nothing. Exit: fort_state is state 11.
 */
void BeginFortDefeat(void)
{
    BeginFortEnding();
    next_fort_message = 7;
    if (fort_battle_number == 6) {
        PlayFortMusic(MUSIC_LOST_LAST_BATTLE);
    } else {
        PlayFortMusicAt(((s32 *)FORT_MUSIC)[MUSIC_LOST]);
    }
    fort_state = FORT_ENDS_IN_DEFEAT;
}

/*
 * @routine condor 800B7874 BeginFortFrame
 * WHAT IT DOES: Shows the frame that is drawn and starts the next one.
 * HOW: Loads the digits of new damage numbers and the next message, whose lines stand in two sheets of 16. Waits for the
 *      picture's end, shows one draw buffer while the packets of the other are drawn, and changes them over. The screen
 *      is cleared when only the outlines of the ground are drawn, and behind the help.
 * Entry: nothing. Exit: fort_current_buffer and fort_draw_buffer are the buffer to fill, next_fort_message is -1.
 */
void BeginFortFrame(void)
{
    if (damage_number_added) {
        damage_number_added = 0;
        SET_RECT(&fort_picture_area, 960, 176, 64, 8);
        LoadImage(&fort_picture_area, damage_number_pixels);
    }
    if (next_fort_message != -1) {
        SET_RECT(&fort_picture_area, 960, 224, 64, 16);
        if (next_fort_message < 16) {
            LoadImage(&fort_picture_area, 0x80190040 + next_fort_message * 2048);
        } else {
            LoadImage(&fort_picture_area, 0x801A0040 + (next_fort_message & 15) * 2048);
        }
        next_fort_message = -1;
    }
    fort_work_time = VSync(1);
    DrawSync(0);
    fort_frame_time = VSync(0);
    PutDrawEnv(fort_shown_frames & 1 ? &fort_buffers[0].drawEnv : &fort_buffers[1].drawEnv);
    PutDispEnv(fort_shown_frames & 1 ? &fort_buffers[0].dispEnv : &fort_buffers[1].dispEnv);
    if (fort_ground_view == 2 || fort_state == FORT_SHOWS_HELP) {
        ClearImage(fort_shown_frames & 1 ? &fort_buffers[0].drawEnv.clip : &fort_buffers[1].drawEnv.clip, 0, 0, 48);
    }
    DrawOTag(&fort_current_buffer->ot[4095]);
    fort_shown_frames++;
    fort_blink_time++;
    if (fort_ground_view) {
        ChooseFortGround();
    }
    if (fort_current_buffer == &fort_buffers[0]) {
        fort_current_buffer = &fort_buffers[1];
        fort_draw_buffer = 1;
    } else {
        fort_current_buffer = &fort_buffers[0];
        fort_draw_buffer = 0;
    }
    ClearOTagR(fort_current_buffer->ot, 4096);
    UpdateFortBrightness();
}

/*
 * @routine condor 800B7AEC UpdateFortBattle
 * WHAT IT DOES: Runs one frame of the battle: the enemies, the units, the end of the battle and the panels.
 * HOW: In the states in which the cursor walks to a unit or a unit is placed or aimed, nothing moves. Else, while no
 *      menu is open, the time runs, enemies come and the ring of units can open. The units and the shots move on; in the
 *      first part of the battle only their animations do. The battle is won when no enemy is left, and lost when no own
 *      unit is left and the money is below 400.
 * Entry: nothing. Exit: fort_outcome is 1 when the battle is won and 2 when it is lost.
 */
void UpdateFortBattle(void)
{
    BeginFortFrame();
    switch (fort_state) {
    case FORT_WALKS_TO_NOTICE:
    case FORT_WALKS_TO_UNIT:
    case FORT_HIRES:
    case FORT_AIMS_NEW_UNIT:
    case FORT_AIMS_UNIT:
        break;
    default:
        if (!(fort_paused | fort_state) && fort_cursor_mode < 2) {
            fort_minute_frames += 1;
            if (fort_minute_frames >= MINUTE) {
                fort_minute_frames = 0;
                fort_minutes++;
            }
            SendFortEnemies();
            UpdateFortHiring();
        }
        if (fort_state != FORT_LOOKS_ROUND && !fort_notice) {
            if (fort_phase != 1) {
                UpdateFortUnits();
                UpdateFortEffects();
            } else {
                AnimateFortUnits();
            }
        }
        break;
    }
    if (!fort_state && !fort_notice && fort_phase != 1) {
        if (!fort_enemy_count && !fort_outcome) {
            fort_outcome = 1;
        }
        if (!fort_ally_count && !fort_outcome && fort_money < LOWEST_PRICE) {
            fort_outcome = 2;
        }
    }
    if (!fort_state && !fort_notice) {
        if (fort_outcome == 1) {
            BeginFortVictory();
        }
        if (fort_outcome == 2) {
            BeginFortDefeat();
        }
    }
    DrawFortPanels();
}

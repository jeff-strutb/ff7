/* The variables that are kept in a saved game. */
#include "ff7.h"

#define SAVED_BYTES 0x500
#define NOBODY 255

extern u8 saved_bytes_end[];                 /* the last of the bytes */
extern u8 party_members[];
extern u8 fieldParty[];
extern u16 available_characters[];
extern u8 musicLocked;
extern u8 moviesLocked;
extern u8 battles_are_off;
extern u8 party_has_changed;
extern u8 mapName[];
extern u8 visible_menu_items_low[];
extern u32 play_seconds;
extern s32 countdownTime[];
extern s16 field_fade_from_red;
extern s16 field_fade_from_green;
extern s16 field_fade_from_blue;
extern u8 field_movie_camera_off;

/*
 * @routine main 80033A90 ResetSavedVars
 * WHAT IT DOES: Clears everything that a saved game keeps, for a new game.
 * HOW: Sets the 1280 bytes to 0, empties the party's three places, and gives the few values that are not 0.
 *      Then the first member is Cloud, whose number is 0.
 * Entry: nothing. Exit: the saved variables and some marks of the kernel.
 */
void ResetSavedVars(void)
{
    s32 i;
    u8 *saved;

    i = SAVED_BYTES - 1;
    saved = saved_bytes_end;
    do {
        *saved = 0;
        i--;
        saved--;
    } while (i >= 0);
    for (i = 0; i < 3; i++) {
        party_members[i] = NOBODY;
        fieldParty[i] = NOBODY;
    }
    available_characters[0] = 1;
    musicLocked = 0;
    moviesLocked = 0;
    battles_are_off = 0;
    party_members[0] = 0;
    fieldParty[0] = 0;
    mapName[0] = 255;
    visible_menu_items_low[0] = 255;
    visible_menu_items_low[1] = 255;
    play_seconds = 0;
    countdownTime[0] = 0;
    field_fade_from_red = 0;
    field_fade_from_green = 0;
    field_fade_from_blue = 0;
    field_movie_camera_off = 0;
    party_has_changed = 0;
}

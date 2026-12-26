/* The piece of ground under the chosen unit. */
#include "condor.h"

/*
 * @routine condor 800BE77C ChooseFortGround
 * WHAT IT DOES: Chooses the piece of ground whose outline is filled: the one the chosen unit stands on.
 * HOW: Reads the piece's number from the unit's record. A unit counts only while the cursor is used for something,
 *      that is, while its mode is above 0.
 * Entry: nothing. Exit: fort_chosen_ground is the piece, or -1 without a chosen unit or while the cursor is not used.
 */
void ChooseFortGround(void)
{
    if (fort_cursor_mode > 0 && chosen_fort_unit != -1) {
        fort_chosen_ground = fort_units[chosen_fort_unit].ground;
    } else {
        fort_chosen_ground = NO_PIECE;
    }
}

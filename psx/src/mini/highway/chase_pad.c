/* What the pad does in the motorcycle chase. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

/* Takes the buttons that are held, or none while the player has no hold of the motorcycle. Always gives 0. */
extern __inline__ s32 TakePad(void)
{
    if (player_out_of_control == 0) {
        chase_pad_held = PadReadBoth(1);
        return 0;
    } else {
        chase_pad_held = 0;
        return 0;
    }
}

/*
 * @routine highway 800AC518 ClearChasePad
 * WHAT IT DOES: clears what the pad does, for the start of the chase.
 * HOW: four values are set to 0.
 * Entry: nothing. Exit: chase_pad_unread, chase_pad_direction, player_swing, player_out_of_control.
 */
void ClearChasePad(void)
{
    chase_pad_unread = 0;
    chase_pad_direction = 0;
    player_swing = 0;
    player_out_of_control = 0;
}

/*
 * @routine highway 800AC540 ReadHighwayButtons
 * WHAT IT DOES: reads the pad for the player.
 * HOW: the direction becomes a number as on a number pad, 0 for none. Square swings the sword to one side and circle to
 *      the other.
 * Entry: player_out_of_control = the player has no hold. Exit: chase_pad_held the buttons, chase_pad_direction the direction, player_swing the
 *      swing.
 */
void ReadHighwayButtons(void)
{
    s32 unused[4];

    if (TakePad() == 0) {
        chase_pad_direction = 0;
        player_swing = 0;
        if (chase_pad_held & PAD_LEFT) {
            chase_pad_direction = 4;
        }
        if (chase_pad_held & PAD_RIGHT) {
            chase_pad_direction = 6;
        }
        if (chase_pad_held & PAD_UP) {
            chase_pad_direction = 8;
            if (chase_pad_held & PAD_LEFT) {
                chase_pad_direction = 7;
            }
            if (chase_pad_held & PAD_RIGHT) {
                chase_pad_direction = 9;
            }
        }
        if (chase_pad_held & PAD_DOWN) {
            chase_pad_direction = 2;
            if (chase_pad_held & PAD_LEFT) {
                chase_pad_direction = 1;
            }
            if (chase_pad_held & PAD_RIGHT) {
                chase_pad_direction = 3;
            }
        }
        if (chase_pad_held & PAD_SQUARE) {
            player_swing = 1;
        }
        if (chase_pad_held & PAD_CIRCLE) {
            player_swing = 2;
        }
    }
}

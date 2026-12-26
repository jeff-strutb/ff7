#include "game.h"

/* WHAT IT DOES: Forgets all buttons of the chase.
 * HOW: Sets the raw keys, the swing, the direction, the buttons and the lock to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00651B90 ff7 ClearHighwayInput */
void ClearHighwayInput(void)
{
    highwayKeyBits = 0;
    highwaySwing = 0;
    highwayDirection = 0;
    highwayButtons = 0;
    highwayInputLocked = 0;
}

/* WHAT IT DOES: Turns a word of key bits into the swing and the direction.
 * HOW: Bit 1 is the swing to the left, bit 2 the one to the right; bit 1 wins. Bits 4, 8, 0x10
 *      and 0x20 are up, down, left and right; the direction is the number of the key on a
 *      number pad. Nothing calls it and nothing fills the word: the buttons are read by
 *      ReadHighwayButtons.
 * Entry: nothing.
 * Exit: swing, direction and buttons are set. */
/* @implements 0x00651BC7 ff7 ReadHighwayKeyBits */
void ReadHighwayKeyBits(void)
{
    highwayDirection = 0;
    highwaySwing = highwayDirection;
    highwayButtons = highwayKeyBits;
    if (!highwayInputLocked) {
        if (highwayKeyBits & 2) {
            highwaySwing = 2;
        }
        if (highwayKeyBits & 1) {
            highwaySwing = 1;
        }
        if (highwayKeyBits & 4) {
            highwayDirection = 8;
        }
        if (highwayKeyBits & 8) {
            highwayDirection = 2;
        }
        if (highwayKeyBits & 0x20) {
            if (highwayKeyBits & 4) {
                highwayDirection = 9;
            } else if (highwayKeyBits & 8) {
                highwayDirection = 3;
            } else {
                highwayDirection = 6;
            }
        }
        if (highwayKeyBits & 0x10) {
            if (highwayKeyBits & 4) {
                highwayDirection = 7;
            } else if (highwayKeyBits & 8) {
                highwayDirection = 1;
            } else {
                highwayDirection = 4;
            }
        }
    }
}

/* WHAT IT DOES: Reads the buttons that steer Cloud's bike.
 * HOW: Circle, newly pressed, swings the sword to the right, square to the left; square wins.
 *      The four direction keys give a direction as on a number pad, 8 for ahead and 2 for back.
 *      While the input is locked everything stays 0.
 * Entry: nothing.
 * Exit: highwaySwing, highwayDirection and highwayButtons are set. */
/* @implements 0x00651CE4 ff7 ReadHighwayButtons */
void ReadHighwayButtons(void)
{
    highwayButtons = 0;
    highwayDirection = highwayButtons;
    highwaySwing = highwayDirection;
    if (!highwayInputLocked) {
        if (AreButtonsPressed(32)) {
            highwayButtons |= 1;
            highwaySwing = 2;
        }
        if (AreButtonsPressed(128)) {
            highwaySwing = 1;
            highwayButtons |= 2;
        }
        if (AreButtonsHeld(0x1000)) {
            highwayDirection = 8;
            highwayButtons |= 4;
        }
        if (AreButtonsHeld(0x4000)) {
            highwayDirection = 2;
            highwayButtons |= 8;
        }
        if (AreButtonsHeld(0x2000)) {
            highwayButtons |= 0x20;
            if (AreButtonsHeld(0x1000)) {
                highwayDirection = 9;
            } else {
                if (AreButtonsHeld(0x4000)) {
                    highwayDirection = 3;
                } else {
                    highwayDirection = 6;
                }
            }
        }
        if (AreButtonsHeld(0x8000)) {
            highwayButtons |= 0x10;
            if (AreButtonsHeld(0x1000)) {
                highwayDirection = 7;
            } else {
                if (AreButtonsHeld(0x4000)) {
                    highwayDirection = 1;
                } else {
                    highwayDirection = 4;
                }
            }
        }
    }
}

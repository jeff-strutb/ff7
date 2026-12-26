#include "game.h"

/* WHAT IT DOES: Forgets every button that was pressed.
 * HOW: Sets the fourteen marks to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00649240 ff7 ClearFieldKeys */
void ClearFieldKeys(void)
{
    buttonLeftSeen = 0;
    buttonUpSeen = 0;
    buttonDownSeen = 0;
    buttonRightSeen = 0;
    buttonSquareSeen = 0;
    buttonCircleSeen = 0;
    buttonTriangleSeen = 0;
    buttonCrossSeen = 0;
    buttonR1Seen = 0;
    buttonR2Seen = 0;
    buttonL1Seen = 0;
    buttonL2Seen = 0;
    buttonStartSeen = 0;
    buttonSelectSeen = 0;
}

/* WHAT IT DOES: Tells whether a button is held.
 * HOW: Asks the input for the button and gives plain 1 or 0.
 * Entry: bit of the button.
 * Exit: 1 when it is held, else 0. */
/* @implements 0x006492D1 ff7 IsFieldKeyHeld */
int IsFieldKeyHeld(int button)
{
    if (AreButtonsHeld(button)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether a button is newly pressed.
 * HOW: Asks the input for the button and gives plain 1 or 0.
 * Entry: bit of the button.
 * Exit: 1 when it is new, else 0. */
/* @implements 0x006492EF ff7 IsFieldKeyPressed */
int IsFieldKeyPressed(int button)
{
    if (AreButtonsPressed(button)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether Control and F2 are held together.
 * HOW: Asks Windows for the state of both keys; the upper bit is set for a key that is down.
 * Entry: nothing.
 * Exit: 1 when both are down, else 0. */
/* @implements 0x0064930D ff7 IsControlF2Held */
int IsControlF2Held(void)
{
    s16 keyState;

    keyState = GetAsyncKeyState(17);
    if (keyState < 0 && (keyState = GetKeyState(113)) < 0) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Reads the input devices and marks every button that is down.
 * HOW: Select and the two rear shoulder buttons count only when they are newly pressed, all
 *      others while they are held. The marks stay until ClearFieldKeys.
 * Entry: nothing.
 * Exit: nothing; the marks are set. */
/* @implements 0x00649346 ff7 CollectFieldKeys */
void CollectFieldKeys(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    ReadInputDevices(graphics);
    if (IsFieldKeyHeld(0x1000)) {
        buttonUpSeen = 1;
    }
    if (IsFieldKeyHeld(0x4000)) {
        buttonDownSeen = 1;
    }
    if (IsFieldKeyHeld(0x8000)) {
        buttonLeftSeen = 1;
    }
    if (IsFieldKeyHeld(0x2000)) {
        buttonRightSeen = 1;
    }
    if (IsFieldKeyHeld(128)) {
        buttonSquareSeen = 1;
    }
    if (IsFieldKeyHeld(32)) {
        buttonCircleSeen = 1;
    }
    if (IsFieldKeyHeld(16)) {
        buttonTriangleSeen = 1;
    }
    if (IsFieldKeyHeld(0x800)) {
        buttonStartSeen = 1;
    }
    if (IsFieldKeyPressed(256)) {
        buttonSelectSeen = 1;
    }
    if (IsFieldKeyHeld(8)) {
        buttonR1Seen = 1;
    }
    if (IsFieldKeyPressed(2)) {
        buttonR2Seen = 1;
    }
    if (IsFieldKeyHeld(4)) {
        buttonL1Seen = 1;
    }
    if (IsFieldKeyPressed(1)) {
        buttonL2Seen = 1;
    }
    if (IsFieldKeyHeld(64)) {
        buttonCrossSeen = 1;
    }
}

/* WHAT IT DOES: Reads the buttons for one frame of the field.
 * HOW: Puts the marks of the buttons together to one number and works out which are new and
 *      which were let go. The same is done twice, for the buttons as they are read and after
 *      the player's own settings, though both get the same number here.
 * Entry: two addresses that are not used.
 * Exit: the buttons that are down. */
/* @implements 0x006494C7 ff7 ReadFieldKeys */
int ReadFieldKeys(int unusedX, int unusedY)
{
    int buttons;

    CollectFieldKeys();
    buttons = buttonLeftSeen << 15 | buttonDownSeen << 14 | buttonRightSeen << 13 | buttonUpSeen << 12 | buttonStartSeen * 0x800 | buttonSelectSeen * 256 | buttonSquareSeen * 128 | buttonCrossSeen * 64 | buttonCircleSeen * 32 | buttonTriangleSeen * 16 | buttonR1Seen * 8 | buttonR2Seen * 2 | buttonL1Seen * 4 | buttonL2Seen;
    heldKeysBefore = heldKeys;
    heldKeys = buttons;
    newKeys = (heldKeys ^ heldKeysBefore) & heldKeys;
    releasedKeys = (heldKeys ^ heldKeysBefore) & ~heldKeys;
    fieldKeysHeldBefore = fieldKeysHeld;
    fieldKeysHeld = buttons;
    fieldKeysPressed = (fieldKeysHeld ^ fieldKeysHeldBefore) & fieldKeysHeld;
    fieldKeysReleased = (fieldKeysHeld ^ fieldKeysHeldBefore) & ~fieldKeysHeld;
    return fieldKeysHeld;
}

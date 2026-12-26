/* @flags /Od /Ob1 */
#include "game.h"

/* WHAT IT DOES: Ends a tutorial of the menu at once.
 * HOW: Clears the flag. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070E3C0 ff7 StopMenuTutorial */
void StopMenuTutorial(void)
{
    menuTutorialRuns = 0;
}

/* WHAT IT DOES: Starts a tutorial of the menu.
 * HOW: Notes the script and waits 20 frames before the first order.
 * Entry: the script.
 * Exit: nothing. */
/* @implements 0x0070E3CF ff7 StartMenuTutorial */
void StartMenuTutorial(GameText *script)
{
    tutorialPosition = script;
    tutorialWait = 20;
}

/* WHAT IT DOES: Reads the devices for a short message and keeps the buttons from the screen
 *      behind it.
 * HOW: Clears both sets of buttons after it has read them.
 * Entry: none.
 * Exit: the buttons that went down. */
/* @implements 0x0070E3E6 ff7 TakeMessageButtons */
int TakeMessageButtons(void)
{
    int pressed;

    ReadInputDevices(0);
    pressed = buttonsPressed;
    heldButtons = 0;
    buttonsPressed = heldButtons;
    return pressed;
}

/* WHAT IT DOES: Lets the tutorial go on when its message is closed.
 * HOW: Asks whether a short message is still on the screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070E419 ff7 CheckTutorialText */
void CheckTutorialText(void)
{
    if (!IsMenuMessageOpen()) {
        tutorialTextOpen = 0;
    }
}

/* The first set of buttons, read when menuTutorialRuns is set and kept in two globals. When it is clear,
 * the value is not set. */
inline int PadReadFirst(void)
{
    int buttons;

    if (!menuTutorialRuns) {
    } else {
        buttons = ReadTutorialButtons();
        buttonsPressed = buttons;
        heldButtons = buttonsPressed;
    }
    return buttons;
}

/* The second set of buttons, from two bytes with every bit turned over. 0 when the first byte of the
 * record is 255 or the second is not 65. */
inline int PadReadSecond(void)
{
    return secondPadStatus != 255 && secondPadKind == 65 ? ~(secondPadLowButtons | secondPadHighButtons * 256) : 0;
}

/* WHAT IT DOES: Reads the input for the menu and puts two sets of buttons together in one
 *      value.
 * HOW: Two inline functions, one for each half. The first takes the buttons from a tutorial;
 *      without a tutorial the lower half is not set and holds what was on the stack. The one
 *      caller known does not use the value.
 * Entry: nothing.
 * Exit: the second pad in the upper half, the buttons of the tutorial in the lower; with a
 *        tutorial they are also the pressed and the held buttons. */
/* @implements 0x0070E42E ff7 ReadMenuPads */
int ReadMenuPads(void)
{
    int unused;

    return PadReadFirst() | PadReadSecond() << 16;
}

/* WHAT IT DOES: Gives the buttons the tutorial presses in this frame.
 * HOW: Counts the wait down. The script goes on only when a screen or the main menu is open,
 *      not while the screen changes.
 * Entry: none.
 * Exit: the buttons, or 0. */
/* @implements 0x0070E4A9 ff7 ReadTutorialButtons */
int ReadTutorialButtons(void)
{
    int buttons;

    buttons = 0;
    if (tutorialWait) {
        tutorialWait--;
    } else {
        if (!GetMenuTransition() || GetMenuTransition() == 1) {
            buttons = StepMenuTutorial();
        }
    }
    return buttons;
}

/* WHAT IT DOES: Carries out the next order of the tutorial.
 * HOW: Order 0 waits a number of frames; 2 to 13 press one button and wait 20 frames; 16 shows
 *      a text and waits 80; 18 sets the place of the texts and waits 60; 17 ends the tutorial.
 *      Other bytes do nothing. While a text is open nothing is read.
 * Entry: none.
 * Exit: the button that is pressed, or 0. */
/* @implements 0x0070E4EE ff7 StepMenuTutorial */
int StepMenuTutorial(void)
{
    int button;
    u8 orderCode;

    button = 0;
    if (tutorialTextOpen) {
        CheckTutorialText();
    } else {
        orderCode = tutorialPosition->letter;
        (*(int *)&tutorialPosition)++;
        switch (orderCode) {
        case 0:
            tutorialWait = tutorialPosition->letter;
            (*(int *)&tutorialPosition)++;
            tutorialWait += tutorialPosition->letter * 256;
            (*(int *)&tutorialPosition)++;
            break;
        case 2:
            button = 0x1000;
            tutorialWait = 20;
            break;
        case 3:
            button = 0x4000;
            tutorialWait = 20;
            break;
        case 4:
            button = 0x8000;
            tutorialWait = 20;
            break;
        case 5:
            button = 0x2000;
            tutorialWait = 20;
            break;
        case 8:
            button = 128;
            tutorialWait = 20;
            break;
        case 9:
            button = 32;
            tutorialWait = 20;
            break;
        case 6:
            button = 16;
            tutorialWait = 20;
            break;
        case 7:
            button = 64;
            tutorialWait = 20;
            break;
        case 10:
            button = 8;
            tutorialWait = 20;
            break;
        case 11:
            button = 2;
            tutorialWait = 20;
            break;
        case 12:
            button = 4;
            tutorialWait = 20;
            break;
        case 13:
            button = 1;
            tutorialWait = 20;
            break;
        case 16:
            tutorialPosition = ShowTutorialText(tutorialPosition);
            tutorialWait = 80;
            break;
        case 18:
            tutorialTextX = tutorialPosition->letter;
            (*(int *)&tutorialPosition)++;
            tutorialTextX += tutorialPosition->letter * 256;
            (*(int *)&tutorialPosition)++;
            tutorialTextY = tutorialPosition->letter;
            (*(int *)&tutorialPosition)++;
            tutorialTextY += tutorialPosition->letter * 256;
            (*(int *)&tutorialPosition)++;
            tutorialWait = 60;
            break;
        case 17:
            SetMenuMessagePlace(0, 0, 0);
            menuTutorialRuns = 0;
            tutorialWait = 0;
        }
    }
    return button;
}

/* WHAT IT DOES: Opens a text of the tutorial as a short message and gives the place behind it
 *      in the script.
 * HOW: Codes 250 to 254 take two bytes, as the letter is in the second. The text ends at 255 or
 *      after 256 letters.
 * Entry: the text in the script.
 * Exit: the place behind the text. */
/* @implements 0x0070E7D3 ff7 ShowTutorialText */
GameText *ShowTutorialText(GameText *text)
{
    int i;

    tutorialTextOpen = 1;
    SetMenuMessagePlace(1, tutorialTextX, tutorialTextY);
    OpenMenuMessage((char *)text, 7);
    for (i = 0; i < 256; i++) {
        switch (text->letter) {
        case 250:
        case 251:
        case 252:
        case 253:
        case 254:
            (*(int *)&text)++;
            (*(int *)&text)++;
            break;
        default:
            (*(int *)&text)++;
        }
        if (text->letter == 255) {
            (*(int *)&text)++;
            break;
        }
    }
    return text;
}

/* WHAT IT DOES: Gives the buttons that are held down.
 * HOW: Reads the global.
 * Entry: none.
 * Exit: one bit for each button. */
/* @implements 0x0070E879 ff7 GetButtonsHeld */
int GetButtonsHeld(void)
{
    return heldButtons;
}

/* WHAT IT DOES: Does nothing. It stands among the routines that read the pads for the menu;
 *      purpose not known.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070E883 ff7 IdleMenuPads */
void IdleMenuPads(void)
{
}

/* WHAT IT DOES: Reads the buttons for a frame of the main menu.
 * HOW: Calls the routine that takes them from a tutorial and keeps copies of both sets.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070E888 ff7 ReadMenuButtons */
void ReadMenuButtons(void)
{
    ReadMenuPads();
    menuButtonsPressed = buttonsPressed;
    menuButtonsHeld = heldButtons;
}

/* WHAT IT DOES: Forgets the buttons that went down.
 * HOW: Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070E8A8 ff7 ClearPressedButtons */
void ClearPressedButtons(void)
{
    buttonsPressed = 0;
}

/* WHAT IT DOES: Forgets the buttons that are held.
 * HOW: Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070E8B7 ff7 ClearHeldButtons */
void ClearHeldButtons(void)
{
    heldButtons = 0;
}

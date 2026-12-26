#include "game.h"

/* WHAT IT DOES: Resets the message windows of the world map.
 * HOW: Uses the window variables of the field: the texts take the place of the field's script
 *      section, with the list of the texts 8 bytes behind its start. The world map owns the
 *      windows as entity 255.
 * Entry: the message file.
 * Exit: nothing. */
/* @implements 0x00755000 ff7 StartWorldMessages */
void StartWorldMessages(FieldSection *messageFile)
{
    windowOwner[0] = 255;
    currentEntity = 255;
    fieldScript = messageFile;
    *(s16 *)((char *)fieldScript + 4) = 8;
    ResetWorldWindows();
    fieldState = (FieldState *)&fieldStateBuffer;
}

/* WHAT IT DOES: Opens the message window with a text that asks nothing.
 * HOW: Does nothing while the window is in use. Both ends of the choice are set to 0, which
 *      stands for no choice.
 * Entry: the number of the text.
 * Exit: nothing. */
/* @implements 0x00755036 ff7 ShowWorldMessage */
void ShowWorldMessage(u8 textNumber)
{
    if (!fieldWindows[0].state) {
        worldChoiceLast = 0;
        worldChoiceFirst = worldChoiceLast;
        RunWorldWindow(0, textNumber);
    }
}

/* WHAT IT DOES: Opens the message window with a text that has a choice.
 * HOW: Does nothing while the window is in use.
 * Entry: the number of the text and the first and last line that can be chosen.
 * Exit: nothing. */
/* @implements 0x0075506B ff7 AskWorldChoice */
void AskWorldChoice(s16 textNumber, s16 firstLine, s16 lastLine)
{
    if (!fieldWindows[0].state) {
        worldChoiceFirst = firstLine;
        worldChoiceLast = lastLine;
        RunWorldChoiceWindow(0, textNumber, worldChoiceFirst, worldChoiceLast, &worldChoiceLine);
    }
}

/* WHAT IT DOES: Tells whether the message window is in use.
 * HOW: Its state is 0 when it is closed.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x007550B1 ff7 IsWorldMessageOpen */
int IsWorldMessageOpen(void)
{
    return fieldWindows[0].state ? 1 : 0;
}

/* WHAT IT DOES: Starts to close the message window and tells whether it is still in use.
 * HOW: Does not start again when the window closes already.
 * Entry: nothing.
 * Exit: 1 while the window is in use, else 0. */
/* @implements 0x007550C3 ff7 CloseWorldMessage */
int CloseWorldMessage(void)
{
    if (fieldWindows[0].state && fieldWindows[0].state != 7) {
        AskWorldWindowToClose(0);
    }
    return fieldWindows[0].state ? 1 : 0;
}

/* WHAT IT DOES: Moves the message window of the world map on by one frame.
 * HOW: Copies the buttons into the state of the field, which the window routines read, and
 *      works out the newly pressed ones. The buttons after the player's own settings are the
 *      same ones here. Then runs the window with or without a choice.
 * Entry: nothing.
 * Exit: worldMessageDrawn is set when the window is in use. */
/* @implements 0x007550F6 ff7 UpdateWorldMessages */
void UpdateWorldMessages(void)
{
    int isClosed;
    int buttons;

    if (fieldWindows[0].state) {
        buttons = GetButtonsHeld();
        fieldState->keysPressed = buttons & ~fieldState->keysHeld;
        fieldState->keysHeld = buttons;
        buttons = GetButtonsHeld();
        fieldState->mappedKeysPressed = buttons & ~fieldState->mappedKeysHeld;
        fieldState->mappedKeysHeld = buttons;
        if (!worldChoiceFirst && !worldChoiceLast) {
            isClosed = RunWorldWindow(0, 0);
        } else {
            isClosed = RunWorldChoiceWindow(0, 0, worldChoiceFirst, worldChoiceLast, &worldChoiceLine);
        }
        worldMessageDrawn = 1;
    }
}

/* WHAT IT DOES: Gives the line that was chosen in the last message.
 * HOW: The answer is only there when the window is closed.
 * Entry: nothing.
 * Exit: the line, or -1 while the window is in use. */
/* @implements 0x007551BE ff7 GetWorldChoice */
s16 GetWorldChoice(void)
{
    return !fieldWindows[0].state ? worldChoiceLine : -1;
}

/* WHAT IT DOES: Sets place and size of the message window.
 * HOW: Hands the four numbers on; the window routine keeps it inside the picture.
 * Entry: left edge, upper edge, width and height in one record, or 0.
 * Exit: nothing. */
/* @implements 0x007551E8 ff7 SetWorldMessageFrame */
void SetWorldMessageFrame(PsxShortVector *frame)
{
    if (frame) {
        SetWorldWindowFrame(0, frame->x, frame->y, frame->z, frame->height);
    }
}

/* WHAT IT DOES: Sets the look of the message window and whether the player can close it.
 * HOW: Hands both on to the window routine.
 * Entry: the style and the lock flags.
 * Exit: nothing. */
/* @implements 0x0075521C ff7 SetWorldMessageStyle */
void SetWorldMessageStyle(int style, int lockFlags)
{
    SetWorldWindowStyle(0, style, lockFlags);
}

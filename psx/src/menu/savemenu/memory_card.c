/* The state of the two memory cards. */
#include "save_menu.h"

#define CARD_CHANNEL_2 0x10             /* the second slot, as Sony's library counts */

/*
 * @routine savemenu 801D32C0 ClearCardEvents
 * WHAT IT DOES: Throws away what the card has told before.
 * HOW: Asking for an event clears it.
 * Entry: nothing. Exit: nothing.
 */
void ClearCardEvents(void)
{
    TestEvent(card_events[0]);
    TestEvent(card_events[1]);
    TestEvent(card_events[2]);
    TestEvent(card_events[3]);
}

/*
 * @routine savemenu 801D3318 ClearCardDriverEvents
 * WHAT IT DOES: Throws away what the card's driver has told before.
 * HOW: Asking for an event clears it.
 * Entry: nothing. Exit: nothing.
 */
void ClearCardDriverEvents(void)
{
    TestEvent(card_events[4]);
    TestEvent(card_events[5]);
    TestEvent(card_events[6]);
    TestEvent(card_events[7]);
}

/*
 * @routine savemenu 801D3370 WaitForCard
 * WHAT IT DOES: Waits until the card answers.
 * HOW: It asks for the four events one after the other until one has come.
 * Entry: nothing. Exit: CARD_DONE, CARD_FAILED, CARD_MISSING or CARD_NEW.
 */
s32 WaitForCard(void)
{
    while (1) {
        if (TestEvent(card_events[0]) == 1) {
            return CARD_DONE;
        }
        if (TestEvent(card_events[1]) == 1) {
            return CARD_FAILED;
        }
        if (TestEvent(card_events[2]) == 1) {
            return CARD_MISSING;
        }
        if (TestEvent(card_events[3]) == 1) {
            return CARD_NEW;
        }
    }
}

/*
 * @routine savemenu 801D33F4 WaitForCardDriver
 * WHAT IT DOES: Waits until the card's driver answers.
 * HOW: It asks for the four events one after the other until one has come.
 * Entry: nothing. Exit: CARD_DONE, CARD_FAILED, CARD_MISSING or CARD_NEW.
 */
s32 WaitForCardDriver(void)
{
    while (1) {
        if (TestEvent(card_events[4]) == 1) {
            return CARD_DONE;
        }
        if (TestEvent(card_events[5]) == 1) {
            return CARD_FAILED;
        }
        if (TestEvent(card_events[6]) == 1) {
            return CARD_MISSING;
        }
        if (TestEvent(card_events[7]) == 1) {
            return CARD_NEW;
        }
    }
}

/*
 * @routine savemenu 801D3478 CheckMemoryCard
 * WHAT IT DOES: Finds out whether a card is in the slot and whether it is formatted.
 * HOW: It asks for the card. A card that was known before needs nothing more. A new one is cleared, then
 *      its first block is read; if that answers "new" the card is not formatted.
 * Entry: the slot, 0 or 1. Exit: the slot's record in card_states. It has no result, though it is declared
 *        with one.
 */
s32 CheckMemoryCard(s32 slot)
{
    s32 channel;

    channel = slot != 0 ? CARD_CHANNEL_2 : 0;
    _card_info(channel);
    switch (WaitForCard()) {
    case CARD_DONE:
        if (card_states[slot].present) {
            return;
        }
        card_states[slot].present = 1;
        break;
    case CARD_MISSING:
        card_states[slot].present = 0;
        card_states[slot].failed = 0;
        card_states[slot].notFormatted = 0;
        return;
    case CARD_NEW:
        ClearCardDriverEvents();
        _card_clear(channel);
        WaitForCardDriver();
        break;
    case CARD_FAILED:
    default:
        card_states[slot].failed = 1;
        return;
    }
    ClearCardEvents();
    _card_load(channel);
    switch (WaitForCard()) {
    case CARD_DONE:
        card_states[slot].notFormatted = 0;
        break;
    case CARD_MISSING:
        card_states[slot].present = 0;
        break;
    case CARD_NEW:
        card_states[slot].notFormatted = 1;
        break;
    case CARD_FAILED:
    default:
        card_states[slot].failed = 1;
        break;
    }
}

/*
 * @routine savemenu 801D3668 CheckMemoryCards
 * WHAT IT DOES: Looks at both cards about once a second.
 * HOW: Only in every 64th frame.
 * Entry: the frame's number. Exit: nothing.
 */
void CheckMemoryCards(s32 frame)
{
    if ((frame & 63) == 0) {
        CheckMemoryCard(0);
        CheckMemoryCard(1);
    }
}

/*
 * @routine savemenu 801D3698 TryReadSavePreview
 * WHAT IT DOES: Reads the preview of one file.
 * HOW: Up to twenty tries.
 * Entry: the slot and the file's number. Exit: 0 done, 1 it cannot be read.
 */
s32 TryReadSavePreview(s32 slot, s32 number)
{
    s32 tries;
    s32 failed;

    for (tries = 0; tries < 20; tries++) {
        if (ReadSavePreview(slot != 0 ? number | FILE_IN_SLOT_2 : number) == 0) {
            failed = 0;
            break;
        }
        failed = 1;
    }
    return failed;
}

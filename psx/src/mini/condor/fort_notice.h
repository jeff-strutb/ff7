/* The notice of what has happened to a unit. It holds the battle until it is answered. */
#ifndef FORT_NOTICE_H
#define FORT_NOTICE_H

/* Shows a message with the name of a unit: closes the menu of orders, ends the sounds of the battle and dims the map. */
extern __inline__ void ShowFortNotice(s16 message, s16 slot)
{
    fort_notice = message + 1;
    fort_state_time = 0;
    fort_notice_unit = slot;
    next_fort_message = message;
    SetFortUnitTitle(fort_units[slot].kind, slot);
    fort_order_line = 0;
    fort_order_hand_x = fort_order_hand_x_copy = -8;
    fort_answer_y = fort_order_top_y = 1;
    PlayFortSound(2, 1);
    PlayFortSound(0, 2);
    PlayFortSound(0, 3);
    PlayFortSound(0, 4);
    fort_paused = 1;
    fort_state_time = 0;
    fort_message_y = -32;
    StartFortDimming();
    fort_state = FORT_SHOWS_NOTICE;
}

#endif

/* The same code as magic/m_alex/camera_script.c, with the addresses of m_dise (tools/clone.py). */
#include "ff7.h"
extern u8 dice_battle_data[];
extern void StartDice(void);

/*
 * @routine m_dise 801B0054 DiceEntry
 * WHAT IT DOES: Calls StartDice, which gets the throw of the dice ready.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *DiceEntry(void)
{
    StartDice();
    return dice_battle_data;
}

/* The same code as magic/m_alex/camera_script.c, with the addresses of m_joker1 (tools/clone.py). */
#include "ff7.h"
extern u8 joker1_data[];
extern void StartJoker1Tasks(void);

/*
 * @routine m_joker1 801B0054 StartJoker1Effect
 * WHAT IT DOES: Calls StartJoker1Tasks, which gets the attack with a card ready.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartJoker1Effect(void)
{
    StartJoker1Tasks();
    return joker1_data;
}

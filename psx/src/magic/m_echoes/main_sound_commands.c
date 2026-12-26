/* The same code as main/sound_commands.c, with the addresses of m_echoes (tools/clone.py). */
#include "ff7.h"
void StartEchoScreen(void);
void StartEchoScreenEffect(void);

/*
 * @routine m_echoes 801B0000 StartEchoScreenEffect
 * WHAT IT DOES: Calls StartEchoScreen, which starts the item Echo Screen.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartEchoScreenEffect(void)
{
    StartEchoScreen();
}

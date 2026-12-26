/* The same code as main/sound_commands.c, with the addresses of m_antlion (tools/clone.py). */
#include "ff7.h"
void StartWhirlsand(void);
void PlayWhirlsand(void);

/*
 * @routine m_antlion 801B0040 PlayWhirlsand
 * WHAT IT DOES: Calls StartWhirlsand, which starts the effect Whirlsand.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayWhirlsand(void)
{
    StartWhirlsand();
}

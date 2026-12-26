/* The same code as main/sound_commands.c, with the addresses of m_ho_den (tools/clone.py). */
#include "ff7.h"
void StartHoDen(void);
void StartHoDenEffect(void);

/*
 * @routine m_ho_den 801B0000 StartHoDenEffect
 * WHAT IT DOES: Calls StartHoDen, which starts the discharge.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartHoDenEffect(void)
{
    StartHoDen();
}

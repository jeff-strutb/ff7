/* The same code as main/sound_commands.c, with the addresses of m_ayasii (tools/clone.py). */
#include "ff7.h"
void StartEerieCloud(void);
void PlayEerieCloud(void);

/*
 * @routine m_ayasii 801B0054 PlayEerieCloud
 * WHAT IT DOES: Calls StartEerieCloud, which starts the eerie cloud.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayEerieCloud(void)
{
    StartEerieCloud();
}

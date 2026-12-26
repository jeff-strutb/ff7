/* The same code as magic/m_alex/camera_script.c, with the addresses of m_jinrai (tools/clone.py). */
#include "ff7.h"
extern u8 greased_lightning_data[];
extern void StartGreasedLightningTargets(void);

/*
 * @routine m_jinrai 801B0000 StartGreasedLightningEffect
 * WHAT IT DOES: Calls StartGreasedLightningTargets, which starts the limit break.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartGreasedLightningEffect(void)
{
    StartGreasedLightningTargets();
    return greased_lightning_data;
}

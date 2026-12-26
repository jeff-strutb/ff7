/* The same code as magic/m_alex/camera_script.c, with the addresses of m_meikyo (tools/clone.py). */
#include "ff7.h"
extern u8 clear_tranquil_data[];
extern void StartClearTranquilTask(void);

/*
 * @routine m_meikyo 801B0000 StartClearTranquil
 * WHAT IT DOES: Calls StartClearTranquilTask, which begins Clear Tranquil.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartClearTranquil(void)
{
    StartClearTranquilTask();
    return clear_tranquil_data;
}

/* The same code as magic/m_alex/camera_script.c, with the addresses of m_shinra (tools/clone.py). */
#include "ff7.h"
extern u8 all_creation_movements[];
extern void StartAllCreation(void);

/*
 * @routine m_shinra 801B0000 StartAllCreationEffect
 * WHAT IT DOES: Calls StartAllCreation, which starts All Creation.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartAllCreationEffect(void)
{
    StartAllCreation();
    return all_creation_movements;
}

/* The same code as magic/m_alex/camera_script.c, with the addresses of m_s_guard (tools/clone.py). */
#include "ff7.h"
extern u8 planet_protector_movements[];
extern void StartPlanetProtector(void);

/*
 * @routine m_s_guard 801B0000 PlayPlanetProtector
 * WHAT IT DOES: Calls StartPlanetProtector, which starts Aerith's limit break Planet Protector.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *PlayPlanetProtector(void)
{
    StartPlanetProtector();
    return planet_protector_movements;
}

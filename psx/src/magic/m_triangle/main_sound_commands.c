/* The same code as main/sound_commands.c, with the addresses of m_triangle (tools/clone.py). */
#include "ff7.h"
void StartTriangleAttackOnTargets(void);
void StartTriangleAttackEffect(void);

/*
 * @routine m_triangle 801B0000 StartTriangleAttackEffect
 * WHAT IT DOES: Calls StartTriangleAttackOnTargets, which starts Triangle Attack at all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTriangleAttackEffect(void)
{
    StartTriangleAttackOnTargets();
}

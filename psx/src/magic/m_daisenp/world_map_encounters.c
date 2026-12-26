/* The same code as world/map_encounters.c, with the addresses of m_daisenp (tools/clone.py). */
#include "ff7.h"
extern s32 whirlwind_crosses_field;
void StartGreatWhirlwind(void);

/*
 * @routine m_daisenp 801B0054 StartGreatWhirlwindStanding
 * WHAT IT DOES: Calls StartGreatWhirlwind, which starts the whirlwind, in the form that stays at the targets.
 * HOW: The same few steps as ResetWorldEncounters of world.
 * Entry and exit: those of what it calls.
 */
void StartGreatWhirlwindStanding(void)
{
    whirlwind_crosses_field = 0;
    StartGreatWhirlwind();
}

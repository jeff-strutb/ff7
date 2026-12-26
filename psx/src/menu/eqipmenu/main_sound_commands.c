/* The same code as main/sound_commands.c, with the addresses of eqipmenu (tools/clone.py). */
#include "ff7.h"
void MenuNothing(void);
void EquipMenuNothing(void);

/*
 * @routine eqipmenu 801D0164 EquipMenuNothing
 * WHAT IT DOES: Calls MenuNothing, which does nothing. Nothing is known to call this one.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void EquipMenuNothing(void)
{
    MenuNothing();
}

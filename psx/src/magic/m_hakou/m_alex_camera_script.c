/* The same code as magic/m_alex/camera_script.c, with the addresses of m_hakou (tools/clone.py). */
#include "ff7.h"
extern u8 blade_beam_movements[];
extern void StartBladeBeam(void);
extern void StartBladeBeamSplit(void);

/*
 * @routine m_hakou 801B0010 PlayBladeBeam
 * WHAT IT DOES: Calls StartBladeBeam, which starts the first beam of Blade Beam.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *PlayBladeBeam(void)
{
    StartBladeBeam();
    return blade_beam_movements;
}

/*
 * @routine m_hakou 801B0038 PlayBladeBeamSplit
 * WHAT IT DOES: Calls StartBladeBeamSplit, which starts a smaller beam from the first target to every other target.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *PlayBladeBeamSplit(void)
{
    StartBladeBeamSplit();
    return blade_beam_movements;
}

/* The same code as magic/m_alex/camera_script.c, with the addresses of m_s_beam (tools/clone.py). */
#include "ff7.h"
extern u8 satellite_battle_data[];
extern void StartSatelliteBeam(void);

/*
 * @routine m_s_beam 801B0000 PlaySatelliteBeam
 * WHAT IT DOES: Calls StartSatelliteBeam, which starts Barret's limit break Satellite Beam.
 * HOW: Hands the data that belongs to it back to the battle.
 * Entry: that of what it calls. Exit: the address of the data.
 */
u8 *PlaySatelliteBeam(void)
{
    StartSatelliteBeam();
    return satellite_battle_data;
}

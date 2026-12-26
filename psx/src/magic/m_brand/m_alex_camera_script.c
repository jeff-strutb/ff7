/* The same code as magic/m_alex/camera_script.c, with the addresses of m_brand (tools/clone.py). */
#include "ff7.h"
extern u8 fury_brand_battle_data[];
extern void StartFuryBrand(void);

/*
 * @routine m_brand 801B0020 FuryBrandEntry
 * WHAT IT DOES: Calls StartFuryBrand, which starts the limit break.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *FuryBrandEntry(void)
{
    StartFuryBrand();
    return fury_brand_battle_data;
}

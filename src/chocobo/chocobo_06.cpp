#include "game.h"

/* @draft 0x0076FA00 ff7 func_0076FA00 */
void func_0076FA00(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        D_00E65238[local_4i] = D_0096DE28[local_4i].f00 << 24 | D_0096DE28[local_4i].f01 << 16 | D_0096DE28[local_4i].f02 * 256 | D_0096DE28[local_4i].f03;
        D_00E65338[local_4i] = D_0096DE48[local_4i].f00 << 24 | D_0096DE48[local_4i].f01 << 16 | D_0096DE48[local_4i].f02 * 256 | D_0096DE48[local_4i].f03;
        D_00E65278[local_4i] = D_0096DE68[local_4i].f00 << 24 | D_0096DE68[local_4i].f01 << 16 | D_0096DE68[local_4i].f02 * 256 | D_0096DE68[local_4i].f03;
        D_00E652F8[local_4i] = D_0096DE88[local_4i].f00 << 24 | D_0096DE88[local_4i].f01 << 16 | D_0096DE88[local_4i].f02 * 256 | D_0096DE88[local_4i].f03;
        D_00E652D8[local_4i] = D_0096DEA8[local_4i].f00 << 24 | D_0096DEA8[local_4i].f01 << 16 | D_0096DEA8[local_4i].f02 * 256 | D_0096DEA8[local_4i].f03;
        D_00E65218[local_4i] = D_0096DEC8[local_4i].f00 << 24 | D_0096DEC8[local_4i].f01 << 16 | D_0096DEC8[local_4i].f02 * 256 | D_0096DEC8[local_4i].f03;
        D_00E65298[local_4i] = D_0096DEE8[local_4i].f00 << 24 | D_0096DEE8[local_4i].f01 << 16 | D_0096DEE8[local_4i].f02 * 256 | D_0096DEE8[local_4i].f03;
        D_00E65318[local_4i] = D_0096DF08[local_4i].f00 << 24 | D_0096DF08[local_4i].f01 << 16 | D_0096DF08[local_4i].f02 * 256 | D_0096DF08[local_4i].f03;
        D_00E652B8[local_4i] = D_0096DF28[local_4i].f00 << 24 | D_0096DF28[local_4i].f01 << 16 | D_0096DF28[local_4i].f02 * 256 | D_0096DF28[local_4i].f03;
        D_00E65258[local_4i] = D_0096DF48[local_4i].f00 << 24 | D_0096DF48[local_4i].f01 << 16 | D_0096DF48[local_4i].f02 * 256 | D_0096DF48[local_4i].f03;
    }
}

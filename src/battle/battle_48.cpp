#include "game.h"

/* @draft 0x005DC300 ff7 func_005DC300 */
void func_005DC300(void)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = D_00999F46;
    local_8h = D_0098E4BC->f50;
    if (!(D_0098E4BC->f90 & 0x1000000)) {
        local_Ci &= D_00999F44;
        if (!(D_0098E4BC->f6C & 0x100) || !(D_0098E4BC->f6C & 0x800)) {
            local_10a = D_00999F52;
            local_10a &= ~D_0099C3D4;
            local_Ci |= local_10a;
        }
    } else {
        local_Ci |= D_00999F52;
    }
    local_4i = (D_0098E4BC->f18 ^ local_Ci) & D_0098E4BC->f18;
    if (local_4i) {
        for (local_14c = 0; local_14c < 10; local_14c++) {
            if (local_4i & 1 << local_14c && D_0099A1C0[local_14c].f0C != 255) {
                D_0098E4BC->f18 |= 1 << D_0099A1C0[local_14c].f0C;
            }
        }
    }
    if (!local_8h) {
        D_0098E4BC->f18 = 1 << D_0098E4BC->f00;
    } else if (local_8h & 0x40) {
        D_0098E4BC->f18 = D_00999F44 & ~D_00999F52;
    } else {
        local_18e = 0;
        local_20f = 0;
        local_1Cg = 0;
        if (local_8h & 2) {
            local_20f ^= 1;
        }
        if (D_0098E4BC->f00 < 4) {
            local_20f ^= 1;
        }
        switch (D_0098E4BC->f28) {
        case 3:
        case 20:
            break;
        default:
            if (D_0099C78C[D_0098E4BC->f00].f00 & 0x400040) {
                local_20f ^= 1;
            }
            if (D_0099C78C[D_0098E4BC->f00].f00 & 0x40) {
                local_1Cg = 1;
            }
        }
        if ((local_8h & 0xc) == 4) {
            local_18e = 1;
        }
        if (D_0098E4BC->fAC) {
            local_18e = 1;
            local_8h |= 4;
        }
        local_24i = local_20f ? 15 : 0x3f0;
        if (local_1Cg) {
            D_0098E4BC->f18 = local_24i;
            if (!(D_0098E4BC->f90 & 0x200)) {
                D_0098E4BC->f18 = func_005C8025(D_0098E4BC->f18);
            }
        }
        if (local_8h & 0x10) {
            local_Ci &= local_24i;
        } else if (local_8h & 0x20) {
            local_Ci &= D_00999F48;
        }
        D_0098E4BC->f18 &= local_Ci;
        local_24i &= local_Ci;
        if (!(D_0098E4BC->f90 & 0x200000)) {
            if ((D_0098E4BC->f18 && func_005C7FF0(D_0098E4BC->f94) > 1) || local_18e) {
                local_Ci &= D_0098E4BC->f18 & 0xf ? 15 : 0x3f0;
                if (!(D_0098E4BC->f18 & D_00999F5A[0])) {
                    local_Ci &= ~D_00999F5A[0];
                }
                if (!(D_0098E4BC->f18 & D_00999F5E)) {
                    local_Ci &= ~D_00999F5E;
                }
                D_0098E4BC->f18 = local_Ci;
            }
            if (!D_0098E4BC->f18) {
                if (local_8h & 4 && (local_8h & 8 && !(D_0098E4BC->f90 & 0x200))) {
                    local_24i = func_005C8025(local_24i);
                }
                D_0098E4BC->f18 = local_24i;
            }
            if (!(local_8h & 4) || (D_0098E4BC->f90 & 0x100200) == 0x100200) {
                D_0098E4BC->f18 = func_005C8025(D_0098E4BC->f18);
            }
        }
        if (D_0098E4BC->f18 & D_00999F5A[0] && D_0098E4BC->f18 & D_00999F5E) {
            local_28k = func_005C8B11() & 2;
            D_0098E4BC->f18 &= D_00999F5A[local_28k];
            D_0098E4BC->fEC &= D_00999F5A[local_28k];
        }
    }
    if (!D_0098E4BC->f94) {
        D_0098E4BC->f94 = D_0098E4BC->f18;
    }
}

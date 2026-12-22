#include "game.h"

/* @draft 0x005D0C10 ff7 func_005D0C10 */
void func_005D0C10(void)
{
    int local_28k;
    int local_24i;
    int local_20f;
    u16 local_1Cg;
    s16 local_18e[2];
    u16 local_14c;
    s16 local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    *(int *)&local_10a = D_0099C76A;
    local_4i = D_0099C768;
    local_Ci = 5;
    if (D_00999E12 == 7) {
        local_Ci ^= ~0x0;
    }
    local_8h = D_007AD5D8[D_0099C3D0];
    if (local_8h != 255 && D_0099C778 != 982) {
        func_005C7D09(local_8h);
    }
    local_1Cg = 0;
    local_18e[0] = 0;
    local_18e[1] = 0;
    local_14c = 0;
    switch (D_0099C3D0) {
    case 0:
        local_1Cg = local_10a;
    case 1:
        local_18e[0] = local_4i;
        local_18e[1] = local_10a;
        break;
    case 2:
        local_1Cg = local_4i;
        local_18e[0] = local_10a;
        local_18e[1] = local_4i;
        break;
    case 4:
        local_18e[1] = local_4i;
        for (local_20f = 0; local_20f < 6; local_20f++) {
            if (*(int *)&local_10a & 1 << local_20f + 4) {
                local_24i = D_0099C78C[local_20f + 4].f04 & 2 ? 2 : 0;
                local_18e[local_24i] |= 1 << local_20f + 4;
            }
        }
        local_1Cg = local_4i & 2 | local_14c;
        if (D_0099C778 == 982) {
            local_1Cg &= ~local_4i;
        }
        break;
    default:
        local_18e[0] = local_4i & local_Ci;
        local_18e[1] = local_10a;
        local_14c = local_4i & ~local_Ci;
        local_1Cg = local_14c;
        for (local_20f = 0; local_20f < 6; local_20f++) {
            if (*(int *)&local_10a & 1 << local_20f + 4 && D_00999E44[local_20f].f06 >= 0) {
                local_1Cg |= 1 << local_20f + 4;
            }
        }
    }
    for (local_20f = 0; local_20f < 10; local_20f++) {
        D_0099C78C[local_20f].f04 &= ~0x82;
        if (local_14c & 1 << local_20f) {
            D_0099C78C[local_20f].f04 |= 2;
        }
        if (local_1Cg & 1 << local_20f) {
            D_0099C78C[local_20f].f04 |= 0x80;
        }
    }
    for (local_20f = 0; local_20f < 3; local_20f++) {
        local_28k = D_0099C78C[local_20f].f04 & 0x40 ? 1 : 0;
        switch (D_0099C3D0) {
        case 0:
        case 1:
            break;
        case 2:
            local_28k = !local_28k;
            D_0099C78C[local_20f].f04 ^= 0x40;
            break;
        default:
            local_28k = 0;
            D_0099C78C[local_20f].f04 &= ~0x40;
        }
        D_00999EA4[local_20f].f06 = local_28k;
    }
    D_00999F5A[0] = local_18e[0];
    D_00999F5C = local_18e[1];
    D_00999F5E = local_14c;
}

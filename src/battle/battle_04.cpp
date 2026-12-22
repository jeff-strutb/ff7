#include "game.h"

/* @draft 0x00432BD0 ff7 func_00432BD0 */
void func_00432BD0(void)
{
    int local_44i;
    u16 local_40k;
    u16 local_3Ck;
    u16 local_38h;
    s16 local_34f;
    int local_30g;
    int local_2Cg;
    u16 local_28e;
    s16 local_24b;
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    u16 local_10o;
    u16 local_Ck;
    u16 local_8i;
    int local_4i;

    local_Ck = 0;
    local_28e = 0;
    local_10o = 0;
    local_24b = 0;
    local_8i = 0;
    for (local_14n = 0; local_14n < 10; local_14n++) {
        local_34f = 1 << local_14n;
        local_30g = D_0099C78C[local_14n].f04;
        local_2Cg = D_0099C78C[local_14n].f00;
        if (local_30g & 8) {
            local_Ck |= local_34f;
        }
        if (local_30g & 0x10) {
            local_10o |= local_34f;
        }
        if (local_2Cg & 0x4000) {
            local_24b |= local_34f;
        }
        if (local_2Cg & 1) {
            local_8i |= local_34f;
        }
        if (local_2Cg & ~0x7fffffff) {
            switch (D_0099C3CE) {
            case 0:
            case 3:
                local_8i |= local_34f;
            }
        }
    }
    D_0099C3D6 = local_24b;
    D_00999F44 = local_Ck;
    D_00999F54 = local_10o;
    D_00999F52 = local_8i;
    local_20c = 0xffff;
    for (local_14n = 0; local_14n < 6; local_14n++) {
        local_38h = 1 << local_14n + 4;
        if (local_Ck & local_38h) {
            local_3Ck = 0;
            local_40k = D_0099C78C[local_14n + 4].f4E;
            D_0099C78C[local_14n + 4].f04 &= ~0x840;
            for (local_1Cc = 0; local_1Cc < 6; local_1Cc++) {
                if (local_Ck & 1 << local_1Cc + 4 && D_0099C78C[local_1Cc + 4].f4E < local_40k) {
                    local_3Ck |= D_00999E44[local_1Cc].f0A;
                }
            }
            if (local_3Ck & D_00999E44[local_14n].f0A) {
                local_28e |= local_38h;
                D_0099C78C[local_14n + 4].f04 |= 0x800;
            }
            if (local_20c > local_40k) {
                local_20c = local_40k;
            }
        }
    }
    for (local_14n = 0; local_14n < 6; local_14n++) {
        if (local_Ck & 1 << local_14n + 4 && D_0099C78C[local_14n + 4].f4E != local_20c) {
            D_0099C78C[local_14n + 4].f04 |= 0x40;
        }
    }
    D_00999F48 = local_Ck ^ local_28e;
    D_00999F4A = local_Ck;
    local_4i = ~local_8i & 0xf;
    local_18a = (local_10o | local_Ck) & 0x3f0;
    D_00999F46 = D_0099C75A & (local_4i | local_18a);
    if (D_0099C3D0 == 4) {
        local_44i = D_00999F46 & 0x3f0;
        for (local_14n = 0; local_14n < 2; local_14n++) {
            if (!(local_44i & D_00999F5A[local_14n * 2])) {
                break;
            }
        }
        D_00999F6C = local_14n;
    }
}

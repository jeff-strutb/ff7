#include "game.h"

/* @draft 0x005C7000 ff7 func_005C7000 */
int func_005C7000(S_005C7542_C *arg0, int arg1, int arg2)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    u16 *local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    u16 local_Cj;
    int local_8h;
    int local_4i;

    local_14a = arg0->f00;
    local_4i = arg0->f0E - 1 & 3;
    local_8h = arg0->f24;
    local_10n = arg0->f22;
    local_Cj = local_10n;
    local_8h += arg1;
    if (local_8h > 0xffff) {
        local_8h = 0xffff;
    }
    if (local_14a < 9) {
        local_1Ce = 8;
        for (local_18c = 0; local_18c < 2; local_18c++) {
            if (!(local_10n & local_1Ce)) {
                local_20e = *(u16 *)((char *)D_0098E4CA + local_14a * 56 + local_18c * 2 + 14);
                if (local_20e != 0xffff && local_20e <= local_8h) {
                    local_10n |= local_1Ce;
                }
            }
            local_1Ce *= 8;
        }
    }
    if (local_4i < 3) {
        local_24d = *(u16 *)((char *)arg0 + local_4i * 2 + 38);
        local_24d += arg2;
        if (local_24d > 0xffff) {
            local_24d = 0xffff;
        }
        if (local_14a < 9) {
            local_28f = (u16 *)((int)D_0098E4DC + local_14a * 56 + local_4i * 4);
            local_30 = 2;
            for (local_2Cl = 0; local_2Cl < local_4i; local_2Cl++) {
                local_30 *= 8;
            }
            for (local_2Cl = 0; local_2Cl < 2; local_2Cl++) {
                if (!(local_10n & local_30)) {
                    local_34k = local_28f[local_2Cl];
                    if (local_34k != 0xffff && local_34k <= local_24d) {
                        local_10n |= local_30;
                    }
                }
                local_30 *= 2;
            }
        }
        *(s16 *)((char *)arg0 + local_4i * 2 + 38) = local_24d;
    }
    arg0->f24 = local_8h;
    arg0->f22 = local_10n;
    return local_Cj ^ local_10n;
}

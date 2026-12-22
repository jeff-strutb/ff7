#include "game.h"

/* @draft 0x005D0600 ff7 func_005D0600 */
void func_005D0600(void)
{
    S_005D0600_m34 *local_34k;
    int local_30;
    int local_2Cl;
    u16 local_28f;
    S_005D0600_m24 *local_24d;
    S_005D0600_m20 *local_20e;
    int local_1Ce;
    s16 local_18c;
    S_005D0600_m14 *local_14a;
    S_005D0600_m10 *local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 0;
    D_0099C76A = 0;
    for (local_8h = 0; local_8h < 3; local_8h++) {
        D_0099C3DC[local_8h] = 0;
    }
    for (local_8h = 0; local_8h < 6; local_8h++) {
        for (local_Cj = 0; local_Cj < 32; local_Cj++) {
            *(int *)((char *)D_0099CB9C + (local_8h + 4) * 128 + local_Cj * 4) = 0;
        }
    }
    for (local_8h = 0; local_8h < 6; local_8h++) {
        local_10n = (S_005D0600_m10 *)((local_8h + 4) * 68 + (int)&D_0099A1C0[0].f00);
        local_14a = (S_005D0600_m14 *)((local_8h + 4) * 104 + (int)&D_0099C78C[0].f00);
        local_18c = D_00999E44[local_8h].f00;
        local_14a->f08 = 255;
        local_14a->f24 = 0xffff;
        local_14a->f04 = 0;
        local_14a->f00 = 0;
        local_14a->f4F = 255;
        D_0099B15C[local_8h].f00 = 255;
        for (local_Cj = 0; local_Cj < 16; local_Cj++) {
            *(u8 *)((char *)local_10n + local_Cj + 16) = 0;
        }
        for (local_Cj = 0; local_Cj < 8; local_Cj++) {
            *(u8 *)((char *)local_10n + local_Cj + 32) = 0;
        }
        if (local_18c != -1) {
            local_14a->f24 = local_18c;
            for (local_Cj = 0; local_Cj < 3; local_Cj++) {
                if (D_00999DF8[local_Cj] == local_18c) {
                    break;
                }
            }
            D_0099C3DC[local_Cj]++;
            local_18c = local_Cj;
            local_20e = (S_005D0600_m20 *)(local_18c * 184 + (int)D_0099A54C);
            D_00999E44[local_8h].f00 = local_18c;
            local_14a->f08 = local_18c;
            local_14a->f30 = local_20e->fA4;
            local_14a->f2C = local_14a->f30;
            local_14a->f2A = local_20e->f9C;
            local_14a->f28 = local_14a->f2A;
            local_14a->f0D = local_20e->f24;
            local_14a->f0E = local_20e->f26;
            local_14a->f20 = local_20e->f25 * 2;
            local_14a->f22 = local_20e->f27 * 2;
            local_14a->f0F = local_20e->f23;
            local_14a->f14 = local_20e->f21;
            local_14a->f15 = local_20e->f22;
            local_14a->f09 = local_20e->f20;
            local_14a->f12 = local_20e->fA2;
            local_14a->f58 = local_20e->fAC;
            local_14a->f5C = local_20e->fA8;
            local_14a->f11 = 1;
            local_14a->f4C = 1;
            local_14a->f56 = 2;
            local_14a->f10 = 0;
            local_14a->f00 = 0;
            local_14a->f44 = 0;
            local_14a->f50 = 0;
            local_14a->f52 = 0xffff;
            local_14a->f04 = D_00999E44[local_8h].f0C & 0x1f;
            local_14a->f4E = D_00999E44[local_8h].f08;
            local_10n->f38 = local_20e;
            local_10n->f0D = 255;
            local_10n->f0C = 255;
            local_10n->f0F = 255;
            local_10n->f34 = ~local_20e->fB0;
            D_0099C76A |= 1 << local_8h + 4;
            local_14a->f0C = 0;
            for (local_Cj = 0; local_Cj < local_8h; local_Cj++) {
                if (D_0099C78C[local_Cj + 4].f24 == local_14a->f24) {
                    local_14a->f0C++;
                }
            }
            local_1Ce = 3;
            for (local_Cj = 0; local_Cj < local_1Ce; local_Cj++) {
                local_24d = (S_005D0600_m24 *)((int)D_0099D7C4 + local_8h * 96 + local_Cj * 6);
                local_28f = *(s16 *)((char *)local_20e + local_Cj * 2 + 148);
                local_24d->f00 = 255;
                local_24d->f01 = 0;
                local_24d->f02 = 0;
                local_24d->f03 = 3;
                if (local_28f != 0xffff) {
                    for (local_2Cl = 0; local_2Cl < 32; local_2Cl++) {
                        if (D_0099AAF4[local_2Cl] == local_28f) {
                            local_30 = D_0099A780[local_2Cl].f00;
                            if (local_30) {
                                local_30 ^= 2;
                            }
                            local_24d->f00 = local_2Cl;
                            local_24d->f02 = local_30;
                            local_24d->f03 = 0;
                            break;
                        }
                    }
                }
            }
            for (local_Cj = local_1Ce; local_Cj < 16; local_Cj++) {
                local_34k = (S_005D0600_m34 *)((int)D_0099D7C4 + local_8h * 96 + local_Cj * 6);
                local_34k->f00 = 255;
                local_34k->f01 = 0;
                local_34k->f02 = 0;
                local_34k->f03 = 3;
            }
            local_10n->f29 = 0;
        }
    }
    for (local_8h = 0; local_8h < 6; local_8h++) {
        if (D_0099C3DC[D_00999E44[local_8h].f00] > 1) {
            D_0099A1C0[local_8h + 4].f0F = D_0099C78C[local_8h + 4].f0C;
        }
    }
}

/* @draft 0x005D0B4F ff7 func_005D0B4F */
void func_005D0B4F(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 6; local_4i++) {
        if (D_00999E44[local_4i].f00 != -1) {
            func_005C8650(local_4i + 4, 0, 0);
        }
    }
    for (local_4i = 0; local_4i < 6; local_4i++) {
        D_00999E44[local_4i].f0C = D_0099C78C[local_4i + 4].f04;
        D_00999EA4[local_4i + 4].f01 = D_0099C78C[local_4i + 4].f10;
        D_0099C78C[local_4i + 4].f44 = D_0099C78C[local_4i + 4].f00;
    }
}

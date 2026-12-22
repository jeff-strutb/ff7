#include "game.h"

/* @draft 0x004351C0 ff7 func_004351C0 */
int func_004351C0(int arg0)
{
    return *(int *)((char *)D_009A0028 + D_0099FF50 * 40 + arg0 * 4) >> 12;
}

/* @draft 0x004351DA ff7 func_004351DA */
void func_004351DA(void)
{
    int local_40j;
    int local_3Cn;
    int local_38g;
    int local_34i;
    int local_30f;
    int local_2Cj;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int *local_Cj;
    int *local_8h;
    int local_4i;

    local_10n = D_0099FF50;
    D_0099FF50 ^= 1;
    local_Cj = (int *)(local_10n * 40 + (int)D_0099FFD8);
    local_8h = (int *)(local_10n * 40 + (int)&D_009A0028[0].f00);
    local_4i = D_0099FF80[local_10n] >> 13;
    D_0099FF80[local_10n] &= 0x1fff;
    for (local_14a = 0; local_14a < 10; local_14a++) {
        local_30f = D_0099A1C0[local_14a].f06;
        local_28 = local_Cj[local_14a];
        local_20b = local_8h[local_14a];
        D_0099FFB0[local_14a] += local_28;
        local_1Cf = D_0099FFB0[local_14a] >> 13;
        D_0099FFB0[local_14a] &= 0x1fff;
        D_0099FF88[local_14a] += local_20b;
        local_24e = D_0099FF88[local_14a] >> 12;
        D_0099FF88[local_14a] &= 0xfff;
        D_0099FF58[local_14a] += local_28 * local_30f;
        local_2Cj = D_0099FF58[local_14a] >> 15;
        D_0099FF58[local_14a] &= 0x7fff;
        local_Cj[local_14a] = 0;
        local_8h[local_14a] = 0;
        if (!(D_0099C78C[local_14a].f00 & 1)) {
            local_38g = D_0099C78C[local_14a].f2C + local_2Cj;
            local_34i = D_0099C78C[local_14a].f30;
            if (local_38g < 0) {
                D_0099C78C[local_14a].f00 |= 1;
                func_005C8952(local_14a, local_14a, 1);
                func_005C88A1();
                local_38g = 0;
            } else if (local_38g > local_34i) {
                local_38g = local_34i;
            }
            D_0099C78C[local_14a].f2C = local_38g;
        }
        for (local_18p = 0; local_18p < 16; local_18p++) {
            local_3Cn = *(u8 *)((char *)D_0099A1C0 + local_14a * 68 + local_18p + 16);
            if (local_3Cn) {
                switch (local_18p) {
                case 0:
                    local_40j = local_4i;
                    break;
                case 2:
                case 3:
                    local_40j = local_24e;
                    break;
                default:
                    local_40j = local_1Cf;
                }
                local_3Cn -= local_40j;
                if (local_3Cn < 0) {
                    local_3Cn = 0;
                }
                if (!local_3Cn) {
                    func_004350A9(2, local_14a, local_18p, local_18p);
                }
                *(u8 *)((char *)D_0099A1C0 + local_14a * 68 + local_18p + 16) = local_3Cn;
            }
        }
    }
}

/* @draft 0x004354AF ff7 func_004354AF */
void func_004354AF(void)
{
    int *local_10i;
    int local_Cd;
    int *local_8e;
    int *local_4i;

    local_8e = (int *)(D_0099FF50 * 40 + (int)D_0099FFD8);
    local_4i = (int *)(D_0099FF50 * 40 + (int)&D_009A0028[0].f00);
    local_10i = (int *)((int)&D_0099FF80[0] + D_0099FF50 * 4);
    *local_10i += D_0099C3AE;
    for (local_Cd = 0; local_Cd < 10; local_Cd++) {
        local_8e[local_Cd] += D_0099A1C0[local_Cd].f00;
        local_4i[local_Cd] += D_0099A1C0[local_Cd].f0A;
    }
}

/* @draft 0x00435560 ff7 func_00435560 */
void func_00435560(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int *local_4i;

    local_4i = (int *)(D_0099FF50 * 40 + (int)D_0099FFD8);
    for (local_8g = 0; local_8g < 3; local_8g++) {
        local_20k = D_0099A1C0[local_8g].f06;
        local_10c = D_0099A1C0[local_8g].f3C;
        local_1Cl = D_0099A1C0[local_8g].f3E;
        local_Ch = D_0099A1C0[local_8g].f14;
        local_18g = D_0099A1C0[local_8g].f15;
        local_14e = local_4i[local_8g];
        local_10c += local_20k * local_14e >> 15;
        if (local_10c < 0) {
            local_10c = 0;
        } else if (local_10c > D_0099C78C[local_8g].f30) {
            local_10c = D_0099C78C[local_8g].f30;
        }
        local_Ch -= local_14e >> 13;
        local_18g -= local_14e >> 13;
        if (local_Ch < 0) {
            local_Ch = 0;
        }
        if (local_18g < 0) {
            local_18g = 0;
        }
        if (!(D_0099C77C & 2)) {
            D_00DABA81[local_8g].f0F = local_10c;
            D_00DABA81[local_8g].f13 = local_1Cl;
        }
        D_00DABA81[local_8g].f1B = local_Ch * 2;
        D_00DABA81[local_8g].f1D = local_18g * 2;
    }
}

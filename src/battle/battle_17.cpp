#include "game.h"

/* @draft 0x005C6AD0 ff7 func_005C6AD0 */
void func_005C6AD0(int arg0, int arg1)
{
    int local_28k;
    int local_24i;
    S_005C6AD0_m20 *local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    for (local_Ci = 0; (u32)local_Ci < 4; local_Ci++) {
        *(u8 *)((char *)&local_8h + local_Ci) = D_00DB21C6[local_Ci];
    }
    local_8h += D_0098F974;
    for (local_Ci = 0; (u32)local_Ci < 4; local_Ci++) {
        D_00DB21C6[local_Ci] = *(u8 *)((char *)&local_8h + local_Ci);
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_1Cg = D_0099E860[local_4i];
        local_14c = D_0099C78C[local_4i].f2C;
        local_18e = D_0099C78C[local_4i].f28;
        if (D_0099C3DA & 1 << local_4i) {
            local_14c = arg0;
            local_18e = arg1;
        }
        if (local_14c == 0x1e61) {
            local_14c = 1;
        }
        for (local_Ci = 0; local_Ci < 9; local_Ci++) {
            local_20f = (S_005C6AD0_m20 *)(local_Ci * 132 + (int)&D_00DB1374[0].f00);
            if (local_1Cg == local_20f->f00) {
                local_20f->f2C = local_14c;
                local_20f->f30 = local_18e;
                local_20f->f0F = D_0099A468[local_4i].f08;
                local_20f->f1F = D_0099C78C[local_4i].f00 & 0x30;
                if (D_0099C77C & 0x10 && !local_20f->f00) {
                    for (local_10a = 0; local_10a < 12; local_10a++) {
                        local_24i = func_005C85F4(local_1Cg, local_10a);
                        if (local_24i != 127) {
                            local_20f->f22 |= 1 << local_10a;
                        }
                    }
                    local_20f->f0E = 4;
                    local_20f->f0F = 0;
                }
                break;
            }
        }
    }
    if (D_00999F56 & 0x40) {
        local_28k = D_0099E184;
        for (local_Ci = 0; local_Ci < 9; local_Ci++) {
            if (local_28k == D_00DB1374[local_Ci].f00) {
                *(Block132 *)((char *)D_00DB1374 + local_Ci * 132) = *(Block132 *)&D_0099E184;
                break;
            }
        }
    }
}

/* @draft 0x005C6D25 ff7 func_005C6D25 */
void func_005C6D25(S_005C7542_C *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    arg1 *= 256;
    for (local_4i = 0; local_4i < 8; local_4i++) {
        local_8a = *(int *)((char *)arg0 + local_4i * 4 + 64) & 0xff;
        if (local_8a != 255 && (D_00DAF546[local_8a].f0F & 0xf) == 7) {
            *(int *)((char *)arg0 + local_4i * 4 + 64) |= arg1;
        }
        local_8a = *(int *)((char *)arg0 + local_4i * 4 + 96) & 0xff;
        if (local_8a != 255 && (D_00DAF546[local_8a].f0F & 0xf) == 7) {
            *(int *)((char *)arg0 + local_4i * 4 + 96) |= arg1;
        }
    }
}

/* @draft 0x005C6DEB ff7 func_005C6DEB */
void func_005C6DEB(int arg0)
{
    S_005C7542_C *local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (D_00DB1374[local_4i].f00 < 9 && arg0 & 1 << D_00DB1374[local_4i].f00) {
            local_18 = (S_005C7542_C *)(local_4i * 132 + (int)&D_00DB1374[0].f00);
            local_8g = local_18->f01;
            local_14g = D_0098F970 / 2;
            local_Cg = local_18->f2E;
            local_10e = local_18->f32;
            func_005C71D0(local_18, local_14g, -1);
            if (local_18->f2C) {
                if (local_18->f2E > local_Cg) {
                    local_18->f2C += local_18->f2E - local_Cg;
                }
                if (local_18->f32 > local_10e) {
                    local_18->f30 += local_18->f32 - local_10e;
                }
            }
        }
    }
}

/* @draft 0x005C6F0C ff7 func_005C6F0C */
void func_005C6F0C(void)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    D_0098F970 = 0;
    D_0098F974 = 0;
    D_0098F978 = 0;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_0098F9A0[local_4i].f00 = 0xffff;
        D_0098F9A0[local_4i].f04 = 0;
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_0098F97C[local_4i].f0A = 0;
        D_0098F97C[local_4i].f09 = 0;
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00DB1818[local_4i] == 255) {
            local_8a |= 1 << local_4i;
        }
    }
    func_005C80F0(local_8a);
}

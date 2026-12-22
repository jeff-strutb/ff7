#include "game.h"

/* @draft 0x00795770 ff7 func_00795770 */
void func_00795770(s8 *arg0)
{
    int local_14i;
    s8 *local_10d;
    int local_Cf;
    S_00795770_m8 *local_8f;
    int local_4i;

    local_4i = D_00979BBC;
    local_10d = arg0;
    local_8f = (S_00795770_m8 *)&D_00EB9090[0].f00;
    do {
        local_14i = *local_10d + local_4i + (-48);
        local_10d++;
        if (local_14i < 0) {
            local_14i = 0;
        }
        if (local_14i > 16) {
            local_14i = 16;
        }
        local_8f->f0E = local_14i * 64;
        local_8f->f00 = local_8f->f0E;
        local_8f->f0C = local_8f->f00;
        local_8f->f0A = 0;
        *(int *)&local_8f += 16;
    } while ((u32)(int)local_8f < (int)D_00EC9090);
    local_Cf = 0;
    local_8f = (S_00795770_m8 *)&D_00EB9090[0].f00;
    do {
        local_8f->f06 = local_Cf % 64 == 63 ? 960 : local_8f->f10;
        local_8f->f04 = !(local_Cf % 64) ? 960 : *(u16 *)((char *)local_8f - 16);
        local_8f->f02 = local_Cf / 64 == 63 ? 960 : local_8f->f400;
        local_8f->f08 = !(local_Cf / 64) ? 960 : *(u16 *)((char *)local_8f - 0x400);
        *(int *)&local_8f += 16;
        local_Cf++;
    } while (local_Cf < 0x1000);
}

/* @draft 0x007958FF ff7 func_007958FF */
void func_007958FF(s16 arg0)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_8h = D_00979BC0 / 0x1000;
    local_10 = D_00978A88;
    local_4i = local_10 / 64;
    local_Ci = local_10 % 64;
    if (arg0 > 500) {
        arg0 = 500;
    }
    while (arg0 > 0) {
        local_18e = 0;
        local_14b = 0;
        do {
            if (!(D_00EB9090[local_14b].f0A & 0x2000)) {
                local_18e = 1;
                local_20i = local_14b / 64 - local_4i;
                local_1Cj = local_14b % 64 - local_Ci;
                if (local_20i >= -2 && (local_20i <= 2 && (local_1Cj >= -2 && local_1Cj <= 2))) {
                } else if (D_00EB9090[local_14b].f0E <= local_8h) {
                } else {
                    if ((s16)rand() < 127) {
                        D_00EB9090[local_14b].f0A = 0x2000;
                        local_24k = rand() * 8 / 0x7fff;
                        local_24k = 0x400 - local_24k * 64;
                        if (local_24k < 0) {
                            local_24k = 0;
                        }
                        if (local_24k > D_00EB9090[local_14b].f0E) {
                            local_24k = D_00EB9090[local_14b].f0E;
                        }
                        D_00EB9090[local_14b].f0C = local_24k;
                        arg0--;
                        if (arg0 <= 0) {
                            break;
                        }
                    }
                }
            }
        } while ((++local_14b) < 0x1000);
        if (!local_18e) {
            return;
        }
    }
}

/* @draft 0x00795AB3 ff7 func_00795AB3 */
void func_00795AB3(void)
{
    int local_28k;
    int local_24i;
    S_00795AB3_m20 *local_20f;
    S_00795AB3_m1C *local_1Cg;
    S_00795AB3_m18 *local_18e;
    int local_14c;
    S_00795AB3_m10 *local_10a;
    S_00795AB3_mC *local_Ci;
    int local_8h;
    u32 local_4i;

    local_4i = 0;
    local_10a = (S_00795AB3_m10 *)&D_00EB9090[0].f00;
    local_Ci = (S_00795AB3_mC *)((int)local_10a - 16);
    local_20f = (S_00795AB3_m20 *)((int)local_10a + 16);
    local_1Cg = (S_00795AB3_m1C *)((int)local_10a - 0x400);
    local_18e = (S_00795AB3_m18 *)((int)local_10a + 0x400);
    do {
        local_14c = local_10a->f00;
        local_8h = local_10a->f0E;
        if (local_10a->f0A & 0x1000) {
            local_8h = local_10a->f0C;
        }
        if (local_14c != local_8h) {
            if (local_14c < local_8h) {
                local_24i = local_8h - local_14c;
                if (local_24i > 2) {
                    local_14c += 2;
                } else {
                    local_14c++;
                }
            } else {
                local_28k = local_14c - local_8h;
                if (local_28k > 4) {
                    local_14c -= local_28k / 4;
                } else {
                    local_14c--;
                }
            }
            local_10a->f00 = local_14c;
            if (local_4i % 64) {
                local_Ci->f06 = local_14c;
            }
            if (local_4i % 64 != 63) {
                local_20f->f04 = local_14c;
            }
            if (local_4i >> 6 != 63) {
                local_18e->f08 = local_14c;
            }
            if (local_4i >> 6) {
                local_1Cg->f02 = local_14c;
            }
        } else {
            local_10a->f0A &= 0xefff;
        }
        if (local_10a->f0A & 0x8000) {
            local_14c = local_10a->f0A & 0xff;
            local_8h = local_10a->f0A & 0xff00;
            local_14c--;
            if (local_14c < 0) {
                local_14c = 0;
                local_8h = 0;
                local_10a->f0C = local_10a->f0E;
            }
            local_10a->f0A = local_8h | local_14c;
        }
        local_10a++;
        local_Ci += 2;
        local_20f += 2;
        *(int *)&local_18e += 16;
        local_1Cg += 4;
        local_4i++;
    } while (local_4i < 0x1000);
}

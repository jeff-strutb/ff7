#include "game.h"

/* @draft 0x0079B210 ff7 func_0079B210 */
void func_0079B210(double arg0, int arg1)
{
    D_00F40A68 = D_00F40A60 * arg0;
}

/* @draft 0x0079B224 ff7 func_0079B224 */
void func_0079B224(void)
{
    if (!D_00F40920) {
    } else if (!D_00F40924) {
        D_00F40924 = 0;
    }
}

/* @draft 0x0079B247 ff7 func_0079B247 */
void func_0079B247(int arg0)
{
    switch (D_00F3ECD8[arg0].f50) {
    case 0:
        D_00F3ECD8[arg0].f58 = 0;
        D_00F3ECD8[arg0].f08 += D_00F3ECD8[arg0].f18;
        if (D_00F3ECD8[arg0].f08 < D_00F3ECD8[arg0].f40) {
            D_00F3ECD8[arg0].f08 = D_00F3ECD8[arg0].f40;
            D_00F3ECD8[arg0].f58 = 1;
        }
        if (D_00F3ECD8[arg0].f08 - D_00F3ECD8[arg0].f40 <= D_00F3ECD8[arg0].f48) {
            D_00F3ECD8[arg0].f00 += D_00F3ECD8[arg0].f10;
            if (D_00F3ECD8[arg0].f00 > D_00F3ECD8[arg0].f38) {
                D_00F3ECD8[arg0].f00 = D_00F3ECD8[arg0].f38;
                D_00F3ECD8[arg0].f58 |= 2;
            }
        }
        if (D_00F3ECD8[arg0].f54) {
            D_00F3ECD8[arg0].f58 = 0;
            if (D_00F3ECD8[arg0 - 1].f08 - D_00F3ECD8[arg0 - 1].f40 <= D_00F3ECD8[arg0].f4C) {
                D_00F3ECD8[arg0].f0C += D_00F3ECD8[arg0].f1C;
                if (D_00F3ECD8[arg0].f0C < D_00F3ECD8[arg0].f44) {
                    D_00F3ECD8[arg0].f0C = D_00F3ECD8[arg0].f44;
                    D_00F3ECD8[arg0].f58 = 1;
                }
                if (D_00F3ECD8[arg0].f44 - D_00F3ECD8[arg0].f0C >= D_00F3ECD8[arg0].f48) {
                    D_00F3ECD8[arg0].f04 += D_00F3ECD8[arg0].f14;
                    if (D_00F3ECD8[arg0].f04 > D_00F3ECD8[arg0].f3C) {
                        D_00F3ECD8[arg0].f04 = D_00F3ECD8[arg0].f3C;
                        D_00F3ECD8[arg0].f58 |= 2;
                    }
                }
                if (D_00F3ECD8[arg0 - 1].f58 & D_00F3ECD8[arg0].f58 == 3) {
                    D_00F40920 = 1;
                    func_0079B224();
                } else {
                    D_00F40920 = 0;
                }
            }
        }
        break;
    case 1:
        D_00F3ECD8[arg0].f58 = 0;
        D_00F3ECD8[arg0].f08 += D_00F3ECD8[arg0].f18;
        if (D_00F3ECD8[arg0].f08 > D_00F3ECD8[arg0].f40) {
            D_00F3ECD8[arg0].f08 = D_00F3ECD8[arg0].f40;
            D_00F3ECD8[arg0].f58 = 1;
        }
        if (D_00F3ECD8[arg0].f40 - D_00F3ECD8[arg0].f08 <= D_00F3ECD8[arg0].f48) {
            D_00F3ECD8[arg0].f00 += D_00F3ECD8[arg0].f10;
            if (D_00F3ECD8[arg0].f00 < D_00F3ECD8[arg0].f38) {
                D_00F3ECD8[arg0].f00 = D_00F3ECD8[arg0].f38;
                D_00F3ECD8[arg0].f58 |= 2;
            }
        }
        if (D_00F3ECD8[arg0].f54) {
            D_00F3ECD8[arg0].f58 = 0;
            if (D_00F3ECD8[arg0 - 1].f40 - D_00F3ECD8[arg0 - 1].f08 <= D_00F3ECD8[arg0].f4C) {
                D_00F3ECD8[arg0].f0C += D_00F3ECD8[arg0].f1C;
                if (D_00F3ECD8[arg0].f0C < D_00F3ECD8[arg0].f44) {
                    D_00F3ECD8[arg0].f0C = D_00F3ECD8[arg0].f44;
                    D_00F3ECD8[arg0].f58 = 1;
                }
                if (D_00F3ECD8[arg0].f44 - D_00F3ECD8[arg0].f0C >= D_00F3ECD8[arg0].f48) {
                    D_00F3ECD8[arg0].f04 += D_00F3ECD8[arg0].f14;
                    if (D_00F3ECD8[arg0].f04 > D_00F3ECD8[arg0].f3C) {
                        D_00F3ECD8[arg0].f04 = D_00F3ECD8[arg0].f3C;
                        D_00F3ECD8[arg0].f58 |= 2;
                    }
                }
                if (D_00F3ECD8[arg0 - 1].f58 & D_00F3ECD8[arg0].f58 == 3) {
                    D_00F40920 = 1;
                    func_0079B224();
                } else {
                    D_00F40920 = 0;
                }
            }
        }
        break;
    case 2:
        D_00F3ECD8[arg0].f58 = 0;
        D_00F3ECD8[arg0].f08 += D_00F3ECD8[arg0].f18;
        if (D_00F3ECD8[arg0].f08 < D_00F3ECD8[arg0].f40) {
            D_00F3ECD8[arg0].f08 = D_00F3ECD8[arg0].f40;
            D_00F3ECD8[arg0].f58 = 1;
        }
        if (D_00F3ECD8[arg0].f08 - D_00F3ECD8[arg0].f40 <= D_00F3ECD8[arg0].f48) {
            D_00F3ECD8[arg0].f00 += D_00F3ECD8[arg0].f10;
            if (D_00F3ECD8[arg0].f00 > D_00F3ECD8[arg0].f38) {
                D_00F3ECD8[arg0].f00 = D_00F3ECD8[arg0].f38;
                D_00F3ECD8[arg0].f58 |= 2;
            }
        }
        if (D_00F3ECD8[arg0].f54) {
            D_00F3ECD8[arg0].f58 = 0;
            if (D_00F3ECD8[arg0 - 1].f08 - D_00F3ECD8[arg0 - 1].f40 <= D_00F3ECD8[arg0].f4C) {
                D_00F3ECD8[arg0].f0C += D_00F3ECD8[arg0].f1C;
                if (D_00F3ECD8[arg0].f0C > D_00F3ECD8[arg0].f44) {
                    D_00F3ECD8[arg0].f0C = D_00F3ECD8[arg0].f44;
                    D_00F3ECD8[arg0].f58 = 1;
                }
                if (D_00F3ECD8[arg0].f44 - D_00F3ECD8[arg0].f0C <= D_00F3ECD8[arg0].f48) {
                    D_00F3ECD8[arg0].f04 += D_00F3ECD8[arg0].f14;
                    if (D_00F3ECD8[arg0].f04 < D_00F3ECD8[arg0].f3C) {
                        D_00F3ECD8[arg0].f04 = D_00F3ECD8[arg0].f3C;
                        D_00F3ECD8[arg0].f58 |= 2;
                    }
                }
                if (D_00F3ECD8[arg0 - 1].f58 & D_00F3ECD8[arg0].f58 == 3) {
                    D_00F40920 = 1;
                    func_0079B224();
                } else {
                    D_00F40920 = 0;
                }
            }
        }
        break;
    case 3:
        D_00F3ECD8[arg0].f58 = 0;
        D_00F3ECD8[arg0].f08 += D_00F3ECD8[arg0].f18;
        if (D_00F3ECD8[arg0].f08 > D_00F3ECD8[arg0].f40) {
            D_00F3ECD8[arg0].f08 = D_00F3ECD8[arg0].f40;
            D_00F3ECD8[arg0].f58 = 1;
        }
        if (D_00F3ECD8[arg0].f40 - D_00F3ECD8[arg0].f08 <= D_00F3ECD8[arg0].f48) {
            D_00F3ECD8[arg0].f00 += D_00F3ECD8[arg0].f10;
            if (D_00F3ECD8[arg0].f00 < D_00F3ECD8[arg0].f38) {
                D_00F3ECD8[arg0].f00 = D_00F3ECD8[arg0].f38;
                D_00F3ECD8[arg0].f58 |= 2;
            }
        }
        if (D_00F3ECD8[arg0].f54) {
            D_00F3ECD8[arg0].f58 = 0;
            if (D_00F3ECD8[arg0 - 1].f40 - D_00F3ECD8[arg0 - 1].f08 <= D_00F3ECD8[arg0].f4C) {
                D_00F3ECD8[arg0].f0C += D_00F3ECD8[arg0].f1C;
                if (D_00F3ECD8[arg0].f0C > D_00F3ECD8[arg0].f44) {
                    D_00F3ECD8[arg0].f0C = D_00F3ECD8[arg0].f44;
                    D_00F3ECD8[arg0].f58 = 1;
                }
                if (D_00F3ECD8[arg0].f44 - D_00F3ECD8[arg0].f0C <= D_00F3ECD8[arg0].f48) {
                    D_00F3ECD8[arg0].f04 += D_00F3ECD8[arg0].f14;
                    if (D_00F3ECD8[arg0].f04 < D_00F3ECD8[arg0].f3C) {
                        D_00F3ECD8[arg0].f04 = D_00F3ECD8[arg0].f3C;
                        D_00F3ECD8[arg0].f58 |= 2;
                    }
                }
                if (D_00F3ECD8[arg0 - 1].f58 & D_00F3ECD8[arg0].f58 == 3) {
                    D_00F40920 = 1;
                    func_0079B224();
                } else {
                    D_00F40920 = 0;
                }
            }
        }
    }
}

/* @draft 0x0079BD0A ff7 func_0079BD0A */
void func_0079BD0A(int *arg0, int *arg1)
{
    u8 local_8a[4];
    int local_4i[1];

    if (D_00F4091C > 3) {
        D_00F40918 = 1;
    }
    if (!D_00F40920 && !D_00F40918) {
    } else {
        D_00F4091C++;
        if (!D_00F40914 && D_00F40918) {
            ((int (*)(int, int))func_0079D154)(0, 0x408f4000);
            D_00F40914 = 1;
        }
        local_4i[0] = *arg0;
        *(int *)local_8a = *arg1;
        if (D_00F40924 > 91) {
            local_4i[0] = 0;
            *(u8 *)((char *)local_4i + 3) -= D_00F40924;
        }
        local_8a[3] -= D_00F40924;
        local_8a[0] = local_8a[3];
        local_8a[1] = local_8a[0];
        local_8a[2] = local_8a[1];
        *arg0 = local_4i[0];
        *arg1 = *(int *)local_8a;
        D_00F40924 += 4;
        if (D_00F40924 > 256) {
            D_00F4090C++;
            D_00F40924 = 0;
            D_00F40920 = 0;
            D_00F40918 = 0;
            D_00F40914 = D_00F40918;
            D_00F4091C = D_00F40914;
        }
    }
}

/* @draft 0x0079BE2E ff7 func_0079BE2E */
void func_0079BE2E(void)
{
    S_0079BE2E_m58 *local_58i;
    S_0079BE2E_m54 *local_54j;
    S_0079BE2E_m50 *local_50g;
    S_0079BE2E_m4C *local_4Cj;
    S_0079BE2E_m48 *local_48h;
    S_0079BE2E_m44 *local_44e;
    S_0079BE2E_m40 *local_40g;
    S_0079BE2E_m3C *local_3C;
    float local_38c;
    float local_34e;
    int local_30e;
    int local_2Ce;
    int local_28c;
    int local_24p;
    int local_20p;
    int local_1Cd;
    int local_18n;
    float local_14o;
    float local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_28c = -0x60000000;
    local_2Ce = -1;
    func_0079BD0A((int *)(int)&local_28c, (int *)(int)&local_2Ce);
    local_30e = D_00F4090C;
    for (local_4i = D_0098CBC0[local_30e].f00; local_4i < D_0098CBC0[local_30e].f04; local_4i++) {
        local_24p = 0x3dcccccd;
        local_8i = D_00F3ECD8[local_4i].f24;
        *(int *)&local_10o = D_00F3ECD8[local_4i].f64;
        *(int *)&local_14o = D_00F3ECD8[local_4i].f68;
        *(int *)&local_34e = D_00F3ECD8[local_4i].f6C;
        *(int *)&local_38c = D_00F3ECD8[local_4i].f70;
        local_18n = D_00F3ECD8[local_4i].f74;
        if (func_0066DC3B(1, (S_00428FFC_mC *)D_00F4098C[local_8i])) {
            local_1Cd = D_00F3ECD8[local_4i].f08 + D_00F40A00;
            local_20p = D_00F3ECD8[local_4i].f0C + D_00F40A04;
            local_3C = (S_0079BE2E_m3C *)*(int *)((char *)D_00F4098C[local_8i] + 112);
            local_3C->f00 = (float)local_1Cd;
            local_3C->f04 = (float)local_20p;
            local_3C->f08 = local_24p;
            local_3C->f0C = 0x3f800000;
            local_3C->f10 = local_28c;
            local_3C->f14 = -0x1000000;
            local_3C->f18 = *(int *)&local_10o;
            local_3C->f1C = *(int *)&local_14o;
            local_40g = (S_0079BE2E_m40 *)(*(int *)((char *)D_00F4098C[local_8i] + 112) + 32);
            local_40g->f00 = (float)local_1Cd;
            local_40g->f04 = (float)local_20p + (float)local_18n;
            local_40g->f08 = local_24p;
            local_40g->f0C = 0x3f800000;
            local_40g->f10 = local_28c;
            local_40g->f14 = -0x1000000;
            local_40g->f18 = *(int *)&local_10o;
            local_40g->f1C = local_14o + local_38c;
            local_44e = (S_0079BE2E_m44 *)(*(int *)((char *)D_00F4098C[local_8i] + 112) + 64);
            local_44e->f00 = (float)local_1Cd + (float)D_0098CB90;
            local_44e->f04 = (float)local_20p;
            local_44e->f08 = local_24p;
            local_44e->f0C = 0x3f800000;
            local_44e->f10 = local_28c;
            local_44e->f14 = -0x1000000;
            local_44e->f18 = local_10o + local_34e;
            local_44e->f1C = *(int *)&local_14o;
            local_48h = (S_0079BE2E_m48 *)(*(int *)((char *)D_00F4098C[local_8i] + 112) + 96);
            local_48h->f00 = (float)local_1Cd + (float)D_0098CB90;
            local_48h->f04 = (float)local_20p + (float)local_18n;
            local_48h->f08 = local_24p;
            local_48h->f0C = 0x3f800000;
            local_48h->f10 = local_28c;
            local_48h->f14 = -0x1000000;
            local_48h->f18 = local_10o + local_34e;
            local_48h->f1C = local_14o + local_38c;
        }
        local_Ck = D_00F3ECD8[local_4i].f20;
        local_24p = 0;
        if (func_0066DC3B(1, (S_00428FFC_mC *)D_00F4094C[local_Ck])) {
            local_1Cd = D_00F3ECD8[local_4i].f00 + D_00F40A00;
            local_20p = D_00F3ECD8[local_4i].f04 + D_00F40A04;
            local_4Cj = (S_0079BE2E_m4C *)*(int *)((char *)D_00F4094C[local_Ck] + 112);
            local_4Cj->f00 = (float)local_1Cd;
            local_4Cj->f04 = (float)local_20p;
            local_4Cj->f08 = local_24p;
            local_4Cj->f0C = 0x3f800000;
            local_4Cj->f10 = local_2Ce;
            local_4Cj->f14 = -0x1000000;
            local_4Cj->f18 = *(int *)&local_10o;
            local_4Cj->f1C = *(int *)&local_14o;
            local_50g = (S_0079BE2E_m50 *)(*(int *)((char *)D_00F4094C[local_Ck] + 112) + 32);
            local_50g->f00 = (float)local_1Cd;
            local_50g->f04 = (float)local_20p + (float)local_18n;
            local_50g->f08 = local_24p;
            local_50g->f0C = 0x3f800000;
            local_50g->f10 = local_2Ce;
            local_50g->f14 = -0x1000000;
            local_50g->f18 = *(int *)&local_10o;
            local_50g->f1C = local_14o + local_38c;
            local_54j = (S_0079BE2E_m54 *)(*(int *)((char *)D_00F4094C[local_Ck] + 112) + 64);
            local_54j->f00 = (float)local_1Cd + (float)D_0098CB90;
            local_54j->f04 = (float)local_20p;
            local_54j->f08 = local_24p;
            local_54j->f0C = 0x3f800000;
            local_54j->f10 = local_2Ce;
            local_54j->f14 = -0x1000000;
            local_54j->f18 = local_10o + local_34e;
            local_54j->f1C = *(int *)&local_14o;
            local_58i = (S_0079BE2E_m58 *)(*(int *)((char *)D_00F4094C[local_Ck] + 112) + 96);
            local_58i->f00 = (float)local_1Cd + (float)D_0098CB90;
            local_58i->f04 = (float)local_20p + (float)local_18n;
            local_58i->f08 = local_24p;
            local_58i->f0C = 0x3f800000;
            local_58i->f10 = local_2Ce;
            local_58i->f14 = -0x1000000;
            local_58i->f18 = local_10o + local_34e;
            local_58i->f1C = local_14o + local_38c;
        }
        func_0079B247(local_4i);
    }
}

/* WHAT IT DOES: Sets up the 60 picture pieces of the credits.
 * HOW: Each piece gets the number of its group, its place scaled by D_0098DC78, the distance to its second place (even
 *      pieces go sideways, odd ones up or down), its size and its corner in the texture. The high resolution
 *      has one set of tables, the low one (D_00F40A24 is 1) another at half the size. A few pieces have values of
 *      their own.
 * Entry: nothing. Exit: nothing; D_00F3ECD8 is filled, and D_0098DC78 is 1 in low resolution. */
/* @implements 0x0079C2B6 ff7 func_0079C2B6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0079C2B6(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0;
    local_Ch = 0;
    if (D_00F40A24 != 1) {
        for (local_8g = 0; local_8g < 60; local_8g++) {
            if (!(local_8g % 4) & local_8g != 0) {
                local_4i++;
            }
            D_00F3ECD8[local_8g].f20 = local_4i;
            D_00F3ECD8[local_8g].f24 = local_4i;
            if (local_8g == 54 || (local_8g == 58 || local_8g == 59)) {
                D_00F3ECD8[local_8g].f20++;
                D_00F3ECD8[local_8g].f24++;
            }
            D_00F3ECD8[local_8g].f00 = D_00F3ECB0[local_8g].f00 * D_0098DC78;
            D_00F3ECD8[local_8g].f04 = D_00F3ECB0[local_8g].f04 * D_0098DC78;
            D_00F3ECD8[local_8g].f08 = D_00F3ECB0[local_8g].f08 * D_0098DC78 + 1;
            D_00F3ECD8[local_8g].f0C = D_00F3ECB0[local_8g].f0C * D_0098DC78 + 1;
            if (!(local_8g % 2)) {
                D_00F3ECD8[local_8g].f48 = abs(D_00F3ECD8[local_8g].f00 - D_00F3ECB0[local_8g].f10 * D_0098DC78);
                D_00F3ECD8[local_8g].f4C = abs(D_00F3ECD8[local_8g].f08 - D_00F3ECB0[local_8g].f18 * D_0098DC78);
                D_00F3ECD8[local_8g].f38 = D_00F3ECB0[local_8g].f10 * D_0098DC78;
                D_00F3ECD8[local_8g].f40 = D_00F3ECB0[local_8g].f18 * D_0098DC78;
                D_00F3ECD8[local_8g].f3C = D_00F3ECD8[local_8g].f04;
                D_00F3ECD8[local_8g].f44 = D_00F3ECD8[local_8g].f0C;
            } else {
                if (local_8g % 4 == 1 || local_8g == 39) {
                    D_00F3ECD8[local_8g].f48 = -abs(D_00F3ECD8[local_8g].f04 - D_00F3ECB0[local_8g].f14 * D_0098DC78);
                } else {
                    D_00F3ECD8[local_8g].f48 = abs(D_00F3ECD8[local_8g].f04 - D_00F3ECB0[local_8g].f14 * D_0098DC78);
                }
                D_00F3ECD8[local_8g].f4C = abs(D_00F3ECD8[local_8g].f0C - D_00F3ECB0[local_8g].f1C * D_0098DC78);
                D_00F3ECD8[local_8g].f38 = D_00F3ECD8[local_8g].f00;
                D_00F3ECD8[local_8g].f3C = D_00F3ECB0[local_8g].f14 * D_0098DC78;
                D_00F3ECD8[local_8g].f40 = D_00F3ECD8[local_8g].f08;
                D_00F3ECD8[local_8g].f44 = D_00F3ECB0[local_8g].f1C * D_0098DC78;
            }
            if (local_8g > 37 && local_8g < 40) {
                local_10c = (local_8g == 39) + 4;
                D_00F3ECD8[local_8g].f10 = D_0098DBF8[local_10c];
                D_00F3ECD8[local_8g].f18 = D_0098DC18[local_10c];
                D_00F3ECD8[local_8g].f14 = D_0098DC38[local_10c];
                D_00F3ECD8[local_8g].f1C = D_0098DC58[local_10c];
                D_00F3ECD8[local_8g].f64 = 0;
                *(float *)&D_00F3ECD8[local_8g].f68 = local_8g == 39 ? 0.55078125f : 0.3984375f;
                D_00F3ECD8[local_8g].f6C = 0x3f800000;
                D_00F3ECD8[local_8g].f70 = 0x3e1c0000;
                D_00F3ECD8[local_8g].f74 = 39;
                D_00F3ECD8[local_8g].f50 = D_0098DBA8[local_10c];
                D_00F3ECD8[local_8g].f54 = local_8g == 39;
            } else {
                local_14d = local_8g == 37 || (local_8g == 56 || (local_8g == 57 || local_8g == 58));
                D_00F3ECD8[local_8g].f10 = D_0098DBF8[local_8g % 8];
                D_00F3ECD8[local_8g].f18 = D_0098DC18[local_8g % 8];
                D_00F3ECD8[local_8g].f14 = D_0098DC38[local_8g % 8];
                D_00F3ECD8[local_8g].f1C = D_0098DC58[local_8g % 8];
                D_00F3ECD8[local_8g].f64 = 0;
                D_00F3ECD8[local_8g].f68 = D_0098DBC8[local_8g % 4];
                D_00F3ECD8[local_8g].f6C = 0x3f800000;
                if (local_8g == 54) {
                    D_00F3ECD8[local_8g].f68 = 0;
                }
                if (local_8g == 56) {
                    D_00F3ECD8[local_8g].f68 = 0x3f000000;
                }
                if (local_8g == 57) {
                    D_00F3ECD8[local_8g].f68 = 0x3f380000;
                }
                if (local_8g == 58) {
                    D_00F3ECD8[local_8g].f68 = 0x3f000000;
                }
                if (local_8g == 59) {
                    D_00F3ECD8[local_8g].f68 = 0x3e800000;
                }
                if (local_14d) {
                    switch ((u32)local_8g) {
                    case 37:
                        D_00F3ECD8[local_8g].f70 = 0x3e1c0000;
                        D_00F3ECD8[local_8g].f74 = 39;
                        break;
                    case 56:
                        D_00F3ECD8[local_8g].f70 = 0x3e580000;
                        D_00F3ECD8[local_8g].f74 = 54;
                        break;
                    case 57:
                    case 58:
                        D_00F3ECD8[local_8g].f70 = 0x3e900000;
                        D_00F3ECD8[local_8g].f74 = 72;
                    }
                } else {
                    D_00F3ECD8[local_8g].f70 = 0x3e800000;
                    D_00F3ECD8[local_8g].f74 = 64;
                }
                D_00F3ECD8[local_8g].f50 = D_0098DBA8[local_8g % 8];
                D_00F3ECD8[local_8g].f54 = local_8g % 2 ? 1 : 0;
            }
        }
    } else {
        D_0098DC78 = 1;
        for (local_8g = 0; local_8g < 60; local_8g++) {
            if (!(local_8g % 8) & local_8g != 0) {
                local_4i++;
            }
            D_00F3ECD8[local_8g].f20 = local_4i;
            D_00F3ECD8[local_8g].f24 = local_4i;
            if (local_8g == 54) {
                D_00F3ECD8[local_8g].f20++;
                D_00F3ECD8[local_8g].f24++;
            }
            D_00F3ECD8[local_8g].f00 = D_00F3ECB0[local_8g].f00 * D_0098DC78;
            D_00F3ECD8[local_8g].f04 = D_00F3ECB0[local_8g].f04 * D_0098DC78;
            D_00F3ECD8[local_8g].f08 = D_00F3ECB0[local_8g].f08 * D_0098DC78 + 1;
            D_00F3ECD8[local_8g].f0C = D_00F3ECB0[local_8g].f0C * D_0098DC78 + 1;
            if (!(local_8g % 2)) {
                D_00F3ECD8[local_8g].f48 = abs(D_00F3ECD8[local_8g].f00 - D_00F3ECB0[local_8g].f10 * D_0098DC78);
                D_00F3ECD8[local_8g].f4C = abs(D_00F3ECD8[local_8g].f08 - D_00F3ECB0[local_8g].f18 * D_0098DC78);
                D_00F3ECD8[local_8g].f38 = D_00F3ECB0[local_8g].f10 * D_0098DC78;
                D_00F3ECD8[local_8g].f40 = D_00F3ECB0[local_8g].f18 * D_0098DC78;
                D_00F3ECD8[local_8g].f3C = D_00F3ECD8[local_8g].f04;
                D_00F3ECD8[local_8g].f44 = D_00F3ECD8[local_8g].f0C;
            } else {
                if (local_8g % 4 == 1 || local_8g == 39) {
                    D_00F3ECD8[local_8g].f48 = -abs(D_00F3ECD8[local_8g].f04 - D_00F3ECB0[local_8g].f14 * D_0098DC78);
                } else {
                    D_00F3ECD8[local_8g].f48 = abs(D_00F3ECD8[local_8g].f04 - D_00F3ECB0[local_8g].f14 * D_0098DC78);
                }
                D_00F3ECD8[local_8g].f4C = abs(D_00F3ECD8[local_8g].f0C - D_00F3ECB0[local_8g].f1C * D_0098DC78);
                D_00F3ECD8[local_8g].f38 = D_00F3ECD8[local_8g].f00;
                D_00F3ECD8[local_8g].f3C = D_00F3ECB0[local_8g].f14 * D_0098DC78;
                D_00F3ECD8[local_8g].f40 = D_00F3ECD8[local_8g].f08;
                D_00F3ECD8[local_8g].f44 = D_00F3ECB0[local_8g].f1C * D_0098DC78;
            }
            if (local_8g > 37 && local_8g < 40) {
                local_18f = (local_8g == 39) + 4;
                D_00F3ECD8[local_8g].f10 = D_0098DBF8[local_18f] >> 1;
                D_00F3ECD8[local_8g].f18 = D_0098DC18[local_18f] >> 1;
                D_00F3ECD8[local_8g].f14 = D_0098DC38[local_18f] >> 1;
                D_00F3ECD8[local_8g].f1C = D_0098DC58[local_18f] >> 1;
                D_00F3ECD8[local_8g].f64 = 0;
                *(float *)&D_00F3ECD8[local_8g].f68 = local_8g == 39 ? 0.859375f : 0.7265625f;
                D_00F3ECD8[local_8g].f6C = 0x3f800000;
                D_00F3ECD8[local_8g].f70 = 0x3db00000;
                D_00F3ECD8[local_8g].f74 = 22;
                D_00F3ECD8[local_8g].f50 = D_0098DBA8[local_18f];
                D_00F3ECD8[local_8g].f54 = local_8g == 39;
            } else {
                local_1Ck = local_8g == 37 || (local_8g == 54 || (local_8g == 56 || (local_8g == 57 || local_8g == 58)));
                D_00F3ECD8[local_8g].f10 = D_0098DBF8[local_8g % 8] >> 1;
                D_00F3ECD8[local_8g].f18 = D_0098DC18[local_8g % 8] >> 1;
                D_00F3ECD8[local_8g].f14 = D_0098DC38[local_8g % 8] >> 1;
                D_00F3ECD8[local_8g].f1C = D_0098DC58[local_8g % 8] >> 1;
                D_00F3ECD8[local_8g].f64 = 0;
                D_00F3ECD8[local_8g].f68 = D_0098DBD8[local_8g % 8];
                D_00F3ECD8[local_8g].f6C = 0x3f800000;
                if (local_8g == 59) {
                    D_00F3ECD8[local_8g].f68 = 0x3f200000;
                }
                if (local_1Ck) {
                    switch ((u32)local_8g) {
                    case 37:
                        D_00F3ECD8[local_8g].f70 = 0x3db00000;
                        D_00F3ECD8[local_8g].f74 = 22;
                        break;
                    case 54:
                        D_00F3ECD8[local_8g].f68 = 0;
                        D_00F3ECD8[local_8g].f70 = 0x3e180000;
                        D_00F3ECD8[local_8g].f74 = 38;
                        break;
                    case 56:
                        D_00F3ECD8[local_8g].f68 = 0x3e800000;
                        D_00F3ECD8[local_8g].f70 = 0x3dd00000;
                        D_00F3ECD8[local_8g].f74 = 26;
                        break;
                    case 57:
                        D_00F3ECD8[local_8g].f68 = 0x3eb40000;
                        D_00F3ECD8[local_8g].f70 = 0x3e300000;
                        D_00F3ECD8[local_8g].f74 = 44;
                        break;
                    case 58:
                        D_00F3ECD8[local_8g].f68 = 0x3f400000;
                        D_00F3ECD8[local_8g].f70 = 0x3e180000;
                        D_00F3ECD8[local_8g].f74 = 38;
                    }
                } else {
                    D_00F3ECD8[local_8g].f70 = 0x3e000000;
                    D_00F3ECD8[local_8g].f74 = 32;
                }
                D_00F3ECD8[local_8g].f50 = D_0098DBA8[local_8g % 8];
                D_00F3ECD8[local_8g].f54 = local_8g % 2 ? 1 : 0;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0079D154 ff7 func_0079D154 */
void func_0079D154(double arg0, int arg1)
{
    int local_34h[2];
    double local_2Ci[1];
    int local_24d[2];
    double local_1Cf;
    S_0040AA70_m8 *local_14a;
    double local_10o[1];
    int local_8i[2];

    local_14a = func_00675C8B();
    *(int *)local_2Ci = 0;
    *(int *)((char *)local_2Ci + 4) = 0;
    *(int *)local_10o = *(int *)&D_00F40A60;
    *(int *)((char *)local_10o + 4) = D_00F40A64;
    local_1Cf = local_10o[0] * arg0;
    func_0065FE40((int)local_8i);
    do {
        func_0065FE40((int)local_24d);
        func_0065FE70((int)local_24d, (int)local_8i, (int)local_34h);
        local_2Ci[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_34h);
    } while (local_2Ci[0] < local_1Cf);
}

/* @draft 0x0079D1D6 ff7 func_0079D1D6 */
void func_0079D1D6(void)
{
    func_007A05AA(1);
    D_00F4090C = 0;
    func_0079C2B6();
    func_0079FFE8();
}

/* @draft 0x0079D1F9 ff7 func_0079D1F9 */
void func_0079D1F9(void)
{
    if (D_00F40A24 != 1) {
        func_007A0B3B();
    } else {
        func_007A1549();
    }
}

/* @draft 0x0079D213 ff7 func_0079D213 */
void func_0079D213(void)
{
    switch (D_00F409F8) {
    case 0:
        if (!D_00F40A28) {
            func_00417B85();
            D_00F40A28 = 1;
        }
        if (func_00418787()) {
            func_00417841();
            D_00F40A28 = 0;
            D_00F409F8 = 1;
            func_0079C2B6();
            func_00736F40(192, 127, 0, 0, 0, 0, 0, 0, 0);
        }
        break;
    case 1:
        func_00736F40(16, 95, 0, 0, 0, 0, 0, 0, 0);
        ((int (*)(int, int))func_0079D154)(0, 0x40a77000);
        func_007A0900(D_00F40A00, D_00F40A04, D_00F40A08, D_00F40A0C);
        func_007A092D(10);
        D_00F409F8 = 2;
        D_00F40A38 = 0;
        break;
    case 2:
        if (D_00F4090C >= 29) {
            func_007A05AA(2);
            D_00F409F8 = 3;
            D_00F40A38 = 1;
            func_0079FC05();
            func_0079FE02();
        } else {
            func_0079D1F9();
            func_0079BE2E();
        }
        break;
    case 3:
        if (!D_00F40A28) {
            func_00417B85();
            D_00F40A28 = 1;
        }
        D_00F40A18 = func_004186D3();
        D_00F40A10 = (int)((float)D_00F40A18 * 8.5f);
        if (D_00F40A24 != 1) {
            func_007A18FC(D_00F40A10);
        } else {
            func_007A2197(D_00F40A10);
        }
        if (func_00418787()) {
            func_00417841();
            D_00F40A28 = 0;
            D_00F409F8 = 4;
            func_0065FE40((int)D_00F40A40);
            ((int (*)(int, int))func_0079B210)(0, 0x40a77000);
        }
        break;
    case 4:
        func_0065FE40((int)D_00F40A48);
        func_0065FE70((int)D_00F40A48, (int)D_00F40A40, (int)D_00F40A50);
        D_00F40A58 = func_0065FEFD((S_0065FEFD_8 *)D_00F40A50);
        if (D_00F40A24 != 1) {
            func_007A18FC(255);
            if (D_00F40A58 > D_00F40A68) {
                func_007A0900(160, 408, 320, 32);
                func_007A27D8();
                func_007A092D(4);
                D_00F409F8 = 5;
                func_0065FE40((int)D_00F40A40);
                ((int (*)(int, int))func_0079B210)(0, 0x40cf4000);
            }
        } else {
            func_007A2197(255);
            if (D_00F40A58 > D_00F40A68) {
                func_007A0900(D_00F40A00 + 80, D_00F40A04 + 204, 160, 16);
                func_007A2B6A();
                func_007A092D(4);
                D_00F409F8 = 5;
                func_0065FE40((int)D_00F40A40);
                ((int (*)(int, int))func_0079B210)(0, 0x40cf4000);
            }
        }
        break;
    case 5:
        func_0065FE40((int)D_00F40A48);
        func_0065FE70((int)D_00F40A48, (int)D_00F40A40, (int)D_00F40A50);
        D_00F40A58 = func_0065FEFD((S_0065FEFD_8 *)D_00F40A50);
        if (D_00F40A24 != 1) {
            func_007A18FC(255);
            func_007A27D8();
        } else {
            func_007A2197(255);
            func_007A2B6A();
        }
        if (D_00F40A58 > D_00F40A68) {
            func_007A0900(D_00F40A00, D_00F40A04, D_00F40A08, D_00F40A0C);
            func_007A0950(10);
            D_00F409F8 = 6;
            func_00736F40(193, 60, 0, 0, 0, 0, 0, 0, 0);
        }
        break;
    case 6:
        if (!func_007A0971()) {
            func_00736F40(240, 0, 0, 0, 0, 0, 0, 0, 0);
            func_0079FFB3();
            func_0079D1D6();
            D_00F409F8 = 0;
        } else if (D_00F40A24 != 1) {
            func_007A18FC(255);
            func_007A27D8();
        } else {
            func_007A2197(255);
            func_007A2B6A();
        }
        break;
    case 7:
        if (!D_00F40A28) {
            func_00417B85();
            D_00F40A28 = 1;
        }
        if (func_00418787()) {
            func_00417841();
            D_00F40A28 = 0;
            D_00F409F8 = 0;
            func_007A05AA(1);
        }
    }
    if (D_00F40A30 == 1) {
        func_007A0900(D_00F40A00, D_00F40A04, D_00F40A08, D_00F40A0C);
    }
}

/* @draft 0x0079D6EA ff7 func_0079D6EA */
void func_0079D6EA(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_4i = func_00404D80() - 2 ? 3 : 0;
    local_Cf = 0;
    for (local_14i = 0; local_14i < 11; local_14i++) {
        local_8f = *(int *)((char *)D_00F40A14 + (local_14i + D_00F40910) * 64) + local_4i;
        local_10d = local_Cf;
        ((int (*)(int, int, int, int))D_0098CB98[local_8f])(*(int *)((char *)D_00F40A14 + (local_14i + D_00F40910) * 64 + 8), local_10d + D_00F40928, (int)D_00F40A14 + (local_14i + D_00F40910) * 64 + 12, *(int *)((char *)D_00F40A14 + (local_14i + D_00F40910) * 64 + 4));
        local_Cf += *(int *)((char *)D_00F40A14 + (local_14i + D_00F40910) * 64 + 60);
        if (!local_14i) {
            D_00F3ECA0 = (S_00428FFC_mC *)*(int *)((char *)D_00F40A14 + (local_14i + D_00F40910) * 64 + 60);
        }
    }
}

/* @draft 0x0079D7E6 ff7 func_0079D7E6 */
void func_0079D7E6(void)
{
    switch ((u32)D_00F409FC) {
    case 0:
        func_0079D6EA();
        break;
    case 1:
        if (D_00F40A24 != 1) {
            func_007A2D8D();
        } else {
            func_007A3144();
        }
        if (func_007A3632()) {
            D_00F40A3C = 0;
            func_007A0900(D_00F40A00, D_00F40A04, D_00F40A08, D_00F40A0C);
            func_007A0950(10);
            D_00F409FC = 2;
        }
        break;
    case 2:
        if (!func_007A0971()) {
            func_007A05AA(3);
            D_00F409FC = 3;
        } else if (D_00F40A24 != 1) {
            func_007A2D8D();
        } else {
            func_007A3144();
        }
        break;
    case 3:
        if (!D_00F40A28) {
            func_00417B85();
            D_00F40A28 = 1;
        }
        if (func_00418787()) {
            func_00417841();
            D_00F40A28 = 0;
            D_00F40A2C = 1;
        }
    }
}

/* @draft 0x0079D8F5 ff7 func_0079D8F5 */
void func_0079D8F5(void)
{
    switch (D_00F409F0) {
    case 0:
        func_0079D213();
        break;
    case 1:
        func_0079D7E6();
    }
}

/* @draft 0x0079D91F ff7 func_0079D91F */
void func_0079D91F(S_0079D91F_8 *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    func_006648F0("START OF CREDITS!!!\n");
    D_00F40A60 = arg0->f30 / 1000.0;
    local_4i = func_00404D80();
    D_00F40908 = 0;
    if (!local_4i) {
        D_00F40A00 = 0;
        D_00F40A04 = 0;
        D_00F40A08 = 320;
        D_00F40A0C = 240;
        D_00F40A24 = 1;
    } else if (local_4i == 1) {
        D_00F40A00 = 160;
        D_00F40A04 = 120;
        D_00F40A08 = 320;
        D_00F40A0C = 240;
        D_00F40A24 = 1;
    } else {
        D_00F40A00 = 0;
        D_00F40A04 = 0;
        D_00F40A08 = 640;
        D_00F40A0C = 480;
        D_00F40A24 = 0;
    }
    if (!D_00F409F0) {
        local_8 = local_4i != 2;
        func_007A050A();
        D_0098CB90 = 256 >> local_8;
        if (D_00F40A24 != 1) {
            D_00F3ECB0 = (P_00F3ECB0 *)D_0098CCA8;
        } else {
            D_00F3ECB0 = (P_00F3ECB0 *)D_0098CCA8;
        }
        if (D_00F409F4 == 7) {
            func_007A05AA(0);
        } else {
            func_007A05AA(1);
        }
        func_0079FAA0();
        D_00F40918 = 0;
        D_00F40914 = D_00F40918;
        D_00F4091C = D_00F40914;
        D_00F4090C = 0;
        D_00F409F8 = D_00F409F4;
    } else {
        local_Cb = local_4i != 2;
        D_00F40A04 += 62 >> local_Cb;
        D_00F40A08 = 640 >> local_Cb;
        D_00F40A0C = 356 >> local_Cb;
        func_007A0555();
        func_0079FAFD();
        D_00F409FC = 0;
        D_00F40910 = 0;
        D_00F40928 = 0;
        D_00F3EC90 = arg0->f30 / D_00F40A70;
        D_0098CB94 = 2 >> local_Cb;
        func_00736F40(192, 127, 0, 0, 0, 0, 0, 0, 0);
        func_00736F40(16, 98, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* @draft 0x0079DB6E ff7 func_0079DB6E */
void func_0079DB6E(void)
{
    D_00F40A28 = 0;
    func_00417841();
    if (!D_00F409F0) {
        func_0079FCFD();
        D_00CB2434 = 27;
        D_00CB108C = 20;
    } else {
        func_0079FB9B();
        D_00CB2439 = 0;
        D_00CB2434 = 28;
        D_00CB108C = 19;
    }
    func_0067563D(15);
    func_006648F0("END OF CREDITS!!!\n");
}

/* @draft 0x0079DBD9 ff7 func_0079DBD9 */
void func_0079DBD9(void)
{
}

/* @draft 0x0079DBDE ff7 func_0079DBDE */
void func_0079DBDE(void)
{
}

/* WHAT IT DOES: Runs one frame of the credits.
 * HOW: Clears the screen, draws, and moves the state on. While D_00F40A34 is set the place D_00F40928 goes down by
 *      D_0098CB94, and each time it has passed a whole line the line number D_00F40910 grows. After line 528 the
 *      closing part starts. A last block is switched off in the source by a constant.
 * Entry: the renderer. Exit: nothing; the state in D_00F40908 to D_00F40A3C is moved on. */
/* @implements 0x0079DBE3 ff7 func_0079DBE3 */
void func_0079DBE3(S_0040AA70_m8 *arg0)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (D_00F40A3C) {
        if (D_00F40908) {
            func_0079E17B((int)arg0);
        }
        D_00F40908 = 1;
        func_0065FE40((int)D_00F3ECA8);
    }
    local_14g = 1;
    func_0041A18E(0);
    func_00666863(arg0);
    func_00666880(arg0);
    local_8g = 0;
    local_Cg = 0;
    local_10e = 0;
    local_4i = 0x3f800000;
    func_0066022C((int)&local_10e, arg0);
    func_0066011A(D_00F40A38, 1, 0, arg0);
    if (func_00660990(0, arg0)) {
        func_0079D8F5();
        if (D_00F40A28) {
            func_0041800E(func_00676FBB(1));
        }
        func_007A097B();
        if (D_00F40A30 == 1 && !func_007A0971()) {
            D_00F40A2C = 1;
            func_00736F40(240, 0, 0, 0, 0, 0, 0, 0, 0);
        }
        func_0079DF44(arg0);
        func_006609BB(arg0);
    }
    func_006847EB(arg0->f794);
    if (!D_00F409F0) {
        if (func_0041AAE4(-1) && D_00F40A30 != 1) {
            func_007A0900(D_00F40A00, D_00F40A04, D_00F40A08, D_00F40A0C);
            func_007A0950(4);
            D_00F40A30 = 1;
            func_00736F40(193, 60, 0, 0, 0, 0, 0, 0, 0);
        }
    } else if (D_00F40A34) {
        D_00F40928 -= D_0098CB94;
        if (D_00F40928 <= -(int)D_00F3ECA0) {
            D_00F40928 = 0;
            if (D_00F40910 != 528) {
                D_00F40910++;
            } else {
                local_18 = func_00404D80() != 2;
                D_00F409FC = 1;
                D_00F40A34 = 0;
                D_00F40A04 -= 62 >> local_18;
                D_00F40A0C = 480 >> local_18;
                func_007A3566();
                func_0079E2C4(0, 0x40240000);
                func_00736F40(193, 60, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    } else if (0) {
        if (D_00F40A30 != 1) {
            func_007A0900(D_00F40A00, D_00F40A04, D_00F40A08, D_00F40A0C);
            func_007A0950(4);
            D_00F40A30 = 1;
            func_00736F40(240, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    if (D_00F40A2C) {
        func_00666807((S_00666807_8 *)D_00F3ECB8, arg0);
        D_00F3ECC0 = (int)func_00408EE6;
        D_00F3ECCC = (int)func_00409D31;
        D_00F3ECD0 = (int)func_00409D79;
        D_00F3ECC8 = (int)func_00409026;
        D_00F3ECC4 = (int)func_00409007;
        func_006667B2((int)D_00F3ECB8, arg0);
        D_00F40A2C = 0;
    }
    func_0073ACD3();
}

/* @draft 0x0079DF44 ff7 func_0079DF44 */
void func_0079DF44(S_0040AA70_m8 *arg0)
{
    int local_4i;

    func_00660965(0, arg0);
    func_0066070A(2, 0, arg0);
    if (!D_00F409F0) {
        if (D_00F40A24 != 1) {
            for (local_4i = 0; local_4i < 6; local_4i++) {
                func_0066E00A((S_00428FFC_mC *)D_00F40934[local_4i], arg0);
            }
        } else {
            for (local_4i = 0; local_4i < 2; local_4i++) {
                func_0066E00A((S_00428FFC_mC *)D_00F40934[local_4i], arg0);
            }
        }
        func_00660965(1, arg0);
        func_0066070A(2, 0, arg0);
        if (D_00F40A24 != 1) {
            for (local_4i = 0; local_4i < 16; local_4i++) {
                func_0066E00A((S_00428FFC_mC *)D_00F4098C[local_4i], arg0);
                func_0066E00A((S_00428FFC_mC *)D_00F4094C[local_4i], arg0);
            }
            for (local_4i = 0; local_4i < 4; local_4i++) {
                func_0066E00A((S_00428FFC_mC *)D_00F409CC[local_4i], arg0);
            }
        } else {
            for (local_4i = 0; local_4i < 8; local_4i++) {
                func_0066E00A((S_00428FFC_mC *)D_00F4098C[local_4i], arg0);
                func_0066E00A((S_00428FFC_mC *)D_00F4094C[local_4i], arg0);
            }
            func_0066E00A((S_00428FFC_mC *)D_00F409CC[0], arg0);
        }
    } else {
        for (local_4i = 0; local_4i < 5; local_4i++) {
            func_0066E00A((S_00428FFC_mC *)D_00F409DC[local_4i], arg0);
        }
        func_00660965(1, arg0);
        func_0066070A(2, 0, arg0);
    }
    func_0066070A(9, 1, arg0);
    func_0066E00A(D_00F40930, arg0);
    func_0066014A(D_00F40A00, D_00F40A04, D_00F40A08, D_00F40A0C, arg0);
}

/* @draft 0x0079E17B ff7 func_0079E17B */
void func_0079E17B(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    func_0065FE40((int)D_00F3EC98);
    func_0065FE70((int)D_00F3EC98, (int)D_00F3ECA8, (int)local_10e);
    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
    if (!D_00F408F8) {
        if (local_8i[0] <= D_00F3EC90) {
            while (local_8i[0] < D_00F3EC90) {
                func_0065FE40((int)D_00F3EC98);
                func_0065FE70((int)D_00F3EC98, (int)D_00F3ECA8, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00F408F8 = 0;
            *(int *)&D_00F40900 = 0;
            D_00F40904 = 0;
        }
    } else {
        while (D_00F3EC90 - D_00F40900 > local_8i[0]) {
            func_0065FE40((int)D_00F3EC98);
            func_0065FE70((int)D_00F3EC98, (int)D_00F3ECA8, (int)local_10e);
            local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        }
        D_00F408F8 = 0;
        *(int *)&D_00F40900 = 0;
        D_00F40904 = 0;
    }
}

/* @draft 0x0079E2AA ff7 func_0079E2AA */
void func_0079E2AA(int arg0)
{
    D_00F409F0 = arg0;
}

/* @draft 0x0079E2B7 ff7 func_0079E2B7 */
void func_0079E2B7(int arg0)
{
    D_00F409F4 = arg0;
}

/* @draft 0x0079E2C4 ff7 func_0079E2C4 */
void func_0079E2C4(int arg0, int arg1)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    *(int *)&D_00F40A70 = arg0;
    D_00F40A74 = arg1;
    D_00F3EC90 = local_4i->f30 / D_00F40A70;
}

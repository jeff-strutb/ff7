#include "game.h"

/* @draft 0x007669B0 ff7 func_007669B0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_007669B0(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1, int arg2, int arg3)
{
    u16 local_118k;
    int *local_114j;
    int local_110;
    int local_10C;
    int *local_108e;
    int *local_104c;
    int local_100a[64];

    D_00E643F4 = 0;
    switch (arg3) {
    case 0:
        if (!D_00963834) {
            if (D_00E2D054 == 2) {
                local_108e = (int *)D_00963508;
            } else {
                local_108e = (int *)D_009636C8;
            }
        } else if (D_00E2D054 == 2) {
            local_108e = (int *)D_009635E8;
        } else {
            local_108e = (int *)D_009637A8;
        }
        local_110 = 0;
        break;
    case 1:
        if (!D_00963834) {
            if (D_00E2D054 == 2) {
                local_108e = (int *)D_009634E0;
            } else {
                local_108e = (int *)D_009636A0;
            }
        } else if (D_00E2D054 == 2) {
            local_108e = (int *)D_009635C0;
        } else {
            local_108e = (int *)D_00963780;
        }
        local_110 = 1;
        break;
    case 2:
        if (!D_00963834) {
            if (D_00E2D054 == 2) {
                local_108e = (int *)D_009634B8;
            } else {
                local_108e = (int *)D_00963678;
            }
        } else if (D_00E2D054 == 2) {
            local_108e = (int *)D_00963598;
        } else {
            local_108e = (int *)D_00963758;
        }
        local_110 = 1;
        break;
    case 3:
        if (!D_00963834) {
            if (D_00E2D054 == 2) {
                local_108e = (int *)D_00963530;
            } else {
                local_108e = (int *)D_009636F0;
            }
        } else if (D_00E2D054 == 2) {
            local_108e = (int *)D_00963610;
        } else {
            local_108e = (int *)D_009637D0;
        }
        local_110 = 0;
    }
    strcpy((char *)(int)local_100a, D_00E2CC28);
    strcat((char *)(int)local_100a, (char *)D_009634A0[arg3]);
    arg1->f24 = (S_00428FFC_mC *)(int)local_100a;
    arg1->f00 |= 0x10;
    for (local_118k = 0; local_118k < 10; local_118k++) {
        if (D_00E2D054 != 2 && local_118k == 7) {
            D_00E643F4++;
            continue;
        }
        D_00E63F78[D_00E643F4].f18 = 0;
        if ((local_118k != 2 && local_118k != 3) || !local_110) {
            local_10C = 4;
            func_00673D06(local_10C, arg1);
            if (D_00963834) {
                arg1->f44 = 1;
                arg1->f48 = 7;
                arg1->f4C = 0;
            }
            strcpy((char *)(int)local_100a, D_00E2CC28);
            strcat((char *)(int)local_100a, (char *)D_009634A0[arg3]);
            arg1->f24 = (S_00428FFC_mC *)(int)local_100a;
            arg1->f00 |= 0x10;
        } else {
            D_00E63F78[D_00E643F4].f18 = 1;
            local_10C = 0;
            func_00673D06(local_10C, arg1);
            if (D_00963834) {
                arg1->f44 = 1;
                arg1->f48 = 7;
                arg1->f4C = 0;
            }
            strcpy((char *)(int)local_100a, D_00E2CC28);
            strcat((char *)(int)local_100a, (char *)D_009634A0[arg3]);
            arg1->f24 = (S_00428FFC_mC *)(int)local_100a;
            arg1->f00 |= 0x10;
        }
        D_00E63F78[D_00E643F4].f00 = (int)func_00670A6F(1, 12, arg1, (char *)local_108e[local_118k], arg0->f910);
        D_00E63F78[D_00E643F4].f10 = 1;
        D_00E63F78[D_00E643F4].f14 = 0;
        D_00E643F4++;
    }
    if (local_110) {
        local_10C = 4;
        func_00673D06(local_10C, arg1);
        if (D_00963834) {
            arg1->f44 = 1;
            arg1->f48 = 7;
            arg1->f4C = 0;
        }
        strcpy((char *)(int)local_100a, D_00E2CC28);
        strcat((char *)(int)local_100a, (char *)D_009634A0[arg3]);
        arg1->f24 = (S_00428FFC_mC *)(int)local_100a;
        arg1->f00 |= 0x10;
        D_00E64268 = 0;
        D_00E64250 = func_00670A6F(1, 12, arg1, (char *)local_108e[3], arg0->f910);
        D_00E64260 = 1;
        D_00E64264 = 0;
    }
    strcpy((char *)(int)local_100a, D_00E2CC28);
    strcat((char *)(int)local_100a, (char *)D_009634B0);
    arg1->f24 = (S_00428FFC_mC *)(int)local_100a;
    arg1->f00 |= 0x10;
    if (!D_00963834) {
        if (D_00E2D054 == 2) {
            local_114j = (int *)D_00963558;
        } else {
            local_114j = (int *)D_00963718;
        }
    } else if (D_00E2D054 == 2) {
        local_114j = (int *)D_00963638;
    } else {
        local_114j = (int *)D_009637F8;
    }
    for (local_118k = 0; local_118k < 4; local_118k++) {
        D_00E63F78[D_00E643F4].f18 = 0;
        D_00E63F78[D_00E643F4].f00 = (int)func_00670A6F(1, 12, arg1, (char *)local_114j[local_118k], arg0->f910);
        D_00E63F78[D_00E643F4].f10 = 1;
        D_00E63F78[D_00E643F4].f14 = 0;
        D_00E643F4++;
    }
    strcpy((char *)(int)local_100a, D_00E2CC28);
    strcat((char *)(int)local_100a, (char *)D_009634B4);
    arg1->f24 = (S_00428FFC_mC *)(int)local_100a;
    arg1->f00 |= 0x10;
    if (!D_00963834) {
        if (D_00E2D054 == 2) {
            local_104c = (int *)D_00963568;
        } else {
            local_104c = (int *)D_00963728;
        }
    } else if (D_00E2D054 == 2) {
        local_104c = (int *)D_00963648;
    } else {
        local_104c = (int *)D_00963808;
    }
    for (local_118k = 0; local_118k < 11; local_118k++) {
        if (local_118k == 4) {
            D_00E643F4++;
            continue;
        }
        D_00E63F78[D_00E643F4].f18 = 0;
        if (!D_00E2CD34 && local_118k == 6) {
            continue;
        }
        if (D_00E2CD34 == 1 && local_118k == 5) {
            continue;
        }
        if (local_118k != 6 && local_118k != 5) {
            local_10C = 4;
            func_00673D06(local_10C, arg1);
            if (D_00963834) {
                arg1->f44 = 1;
                arg1->f48 = 7;
                arg1->f4C = 0;
            }
            strcpy((char *)(int)local_100a, D_00E2CC28);
            strcat((char *)(int)local_100a, (char *)D_009634B4);
            arg1->f24 = (S_00428FFC_mC *)(int)local_100a;
            arg1->f00 |= 0x10;
        } else {
            D_00E63F78[D_00E643F4].f18 = 1;
            local_10C = 0;
            func_00673D06(local_10C, arg1);
            if (D_00963834) {
                arg1->f44 = 1;
                arg1->f48 = 7;
                arg1->f4C = 0;
            }
            strcpy((char *)(int)local_100a, D_00E2CC28);
            strcat((char *)(int)local_100a, (char *)D_009634B4);
            arg1->f24 = (S_00428FFC_mC *)(int)local_100a;
            arg1->f00 |= 0x10;
        }
        if (local_118k < 7 || arg2) {
            if (local_118k == 10 || local_118k == 9) {
                if (D_00E2D054 == 2) {
                    arg1->f70 |= 0x40;
                } else {
                    arg1->f70 |= 0x20;
                }
            }
            if (local_118k == 8 || local_118k == 7) {
                arg1->f70 |= 0x20;
            }
            D_00E63F78[D_00E643F4].f00 = (int)func_00670A6F(1, 12, arg1, (char *)local_104c[local_118k], arg0->f910);
            D_00E63F78[D_00E643F4].f10 = 1;
            D_00E63F78[D_00E643F4].f14 = 0;
            D_00E643F4++;
        }
    }
    D_00E643F4 = 24;
    D_00E64218 = func_00670A6F(1, 8, arg1, 0, arg0->f910);
    D_00E64228 = 1;
    D_00E6422C = 0;
    D_00E643F4++;
    local_10C = 0;
    func_00673D06(local_10C, arg1);
    arg1->f70 |= 0x4000;
    if (D_00963834) {
        arg1->f44 = 1;
        arg1->f48 = 7;
        arg1->f4C = 0;
    }
    D_00E63F78[D_00E643F4].f00 = (int)func_00670A6F(1, 8, arg1, 0, arg0->f910);
    D_00E63F78[D_00E643F4].f10 = 1;
    D_00E63F78[D_00E643F4].f14 = 0;
    D_00E63F78[D_00E643F4].f18 = 1;
    D_00E643F4++;
    if (D_00E2D050) {
        local_10C = 1;
        func_00673D06(local_10C, arg1);
        arg1->f70 |= 0x4000;
        D_00E643D8 = func_00670A6F(1, 8, arg1, 0, arg0->f910);
        D_00E643EC = 0;
        D_00E643E8 = 1;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00767699 ff7 func_00767699 */
void func_00767699(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 40; local_4i++) {
        if (D_00E63F78[local_4i].f10) {
            func_00670996((S_00428FFC_mC *)D_00E63F78[local_4i].f00);
            D_00E63F78[local_4i].f00 = 0;
            D_00E63F78[local_4i].f10 = 0;
        }
    }
    if (D_00E2D050 && D_00E643E8) {
        func_00670996(D_00E643D8);
        D_00E643D8 = 0;
        D_00E643E8 = 0;
    }
}

/* @draft 0x00767754 ff7 func_00767754 */
void func_00767754(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 40; local_4i++) {
        if (D_00E63F78[local_4i].f10 && D_00E63F78[local_4i].f14) {
            func_006710B8((S_00428FFC_mC *)D_00E63F78[local_4i].f00);
            D_00E63F78[local_4i].f14 = 0;
        }
    }
    if (D_00E2D050 && D_00E643EC) {
        func_006710B8(D_00E643D8);
        D_00E643EC = 0;
    }
}

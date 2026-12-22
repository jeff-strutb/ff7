#include "game.h"

/* @draft 0x00649B40 ff7 func_00649B40 */
int func_00649B40(int arg0, S_0063922B_m4 *arg1, S_0064EA90_C *arg2, int arg3, int arg4, int arg5, int *arg6)
{
    int local_5C0m;
    int local_5BCa;
    S_00649B40_m5B8 *local_5B8k;
    S_0064DC80_18 *local_5B4k;
    int local_5B0m;
    S_0064E410_10 *local_5ACm;
    S_00649B40_m5A8 *local_5A8i;
    S_00649B40_m5A4 *local_5A4k;
    int local_5A0h[16];
    int local_560o[16];
    S_00649B40_m520 *local_520a;
    int local_51Ca;
    S_0069AF9A_18 *local_518n;
    S_00649B40_m514 *local_514o;
    S_00649B40_m510 *local_510l;
    int local_50Cp;
    int local_508m[16];
    int local_4C8b;
    int local_4C4c;
    S_00428FFC_mC *local_4C0c;
    int local_4BCc[2];
    int local_4B4a[300];
    S_0069AF9A_18 *local_4i;

    local_4BCc[0] = 0;
    local_4i = (S_0069AF9A_18 *)(int)local_4BCc;
    local_4C0c = arg1->fB4;
    func_006846B8((int)local_4i, (int)func_0064AB60, local_4C0c);
    if (D_00CF0830[arg5] && arg0 == 13) {
        D_00CF2860[arg5].f00 = 1;
        D_00D767A0[arg5] = 1;
        func_0069A290(0, 0x7530, arg5 * 0x7534 + (int)&D_00CF2860[0].f04);
    }
    if ((D_00CB1078[arg5] == 2 || D_00CB1078[arg5] == 1) && arg0 != 13) {
        arg0 = 13;
        D_00CB1078[arg5] = 255;
    }
    if (arg0 == -1) {
        for (local_4C8b = 0; local_4C8b < local_4BCc[0]; local_4C8b++) {
            *(int *)((char *)local_4B4a + local_4C8b * 12) = 1;
        }
        func_006846B8(local_4C4c, (int)func_0064AC1E, local_4C0c);
        *arg6 = arg0;
        return 1;
    }
    switch ((u32)arg0) {
    case 0:
        arg0 = -1;
        *arg6 = arg0;
        return 1;
    case 6:
        local_510l = (S_00649B40_m510 *)D_00CF2418;
        func_0066C3F4((int)D_00CF1030, (int)D_00CF0F48, (int)local_508m);
        func_0069AD1F((S_005EF440_m4 *)(int)local_508m, D_00CF1240[arg5]);
        if (!arg2->f00) {
            *(u8 *)((char *)local_510l + arg5 * 2 + 2) = 0;
            *(u8 *)((char *)local_510l + arg5 * 2 + 3) = arg5;
            arg2->f01 = arg5;
            local_50Cp = func_0064EEF0(local_4C0c, arg2);
            *(int *)D_00CF1240[arg5] |= 1;
            local_4i = (S_0069AF9A_18 *)D_00CF1240[arg5];
            func_006846B8((int)local_4i, (int)func_0064C517, local_4C0c);
            *(int *)D_00CF1240[arg5] &= ~0x1;
            *arg6 = arg0;
            return local_50Cp;
        }
        if (*(u8 *)((char *)local_510l + arg5 * 2 + 2) == 1) {
            local_50Cp = func_0064EEF0(local_4C0c, (S_0064EA90_C *)(arg5 * 2 + (int)local_510l + 2));
            *(int *)D_00CF1240[arg5] |= 1;
            local_4i = (S_0069AF9A_18 *)D_00CF1240[arg5];
            func_006846B8((int)local_4i, (int)func_0064C517, local_4C0c);
            *(int *)D_00CF1240[arg5] &= ~0x1;
            *arg6 = arg0;
            return local_50Cp;
        }
        if (arg2->f00 == 1) {
            *(u8 *)((char *)local_510l + arg5 * 2 + 2) = 1;
            *(u8 *)((char *)local_510l + arg5 * 2 + 3) = arg5;
            local_50Cp = func_0064EEF0(local_4C0c, (S_0064EA90_C *)(arg5 * 2 + (int)local_510l + 2));
            *(int *)D_00CF1240[arg5] |= 1;
            local_4i = (S_0069AF9A_18 *)D_00CF1240[arg5];
            func_006846B8((int)local_4i, (int)func_0064C517, local_4C0c);
            *(int *)D_00CF1240[arg5] &= ~0x1;
            *arg6 = arg0;
            return local_50Cp;
        }
        break;
    case 7:
        local_514o = (S_00649B40_m514 *)D_00CF2418;
        if (!arg2->f00) {
            *(u8 *)((char *)local_514o + arg5 * 2 + 2) = 0;
            *(u8 *)((char *)local_514o + arg5 * 2 + 3) = arg5;
            arg2->f01 = arg5;
            *arg6 = arg0;
            return func_0064EA90(local_4C0c, arg2);
        }
        if (*(u8 *)((char *)local_514o + arg5 * 2 + 2) == 1) {
            *arg6 = arg0;
            return func_0064EA90(local_4C0c, (S_0064EA90_C *)(arg5 * 2 + (int)local_514o + 2));
        }
        if (arg2->f00 == 1) {
            *(u8 *)((char *)local_514o + arg5 * 2 + 2) = 1;
            *(u8 *)((char *)local_514o + arg5 * 2 + 3) = arg5;
            *arg6 = arg0;
            return func_0064EA90(local_4C0c, (S_0064EA90_C *)(arg5 * 2 + (int)local_514o + 2));
        }
        break;
    case 8:
    case 9:
        *(int *)D_00CF1240[arg5] &= ~0x1;
        local_4C0c->f04 = 0.0f;
        *(int *)((char *)local_4C0c + 12) |= 0x400;
        func_0068376A(arg1->f20, arg1->f34, (S_0068376A_10 *)((int)arg1 + 56), arg1->fB4, arg1->fB8);
        local_4C0c->f04 = 1e-45f;
        local_520a = (S_00649B40_m520 *)D_00CF2418;
        if (!arg2->f00) {
            *(u8 *)((char *)local_520a + arg5 * 2 + 2) = 0;
            *(u8 *)((char *)local_520a + arg5 * 2 + 3) = arg5;
            arg2->f01 = arg5;
            local_51Ca = func_00644E00(arg1, arg2);
            *(int *)D_00CF1240[arg5] |= 1;
            local_518n = (S_0069AF9A_18 *)D_00CF1240[arg5];
            if (D_00CF1158 == 1) {
                func_006846B8((int)local_518n, (int)func_0064BE34, local_4C0c);
            } else {
                func_006846B8((int)local_518n, (int)func_0064C517, local_4C0c);
            }
            *(int *)D_00CF1240[arg5] &= ~0x1;
            *arg6 = arg0;
            return local_51Ca;
        }
        if (*(u8 *)((char *)local_520a + arg5 * 2 + 2) == 1) {
            local_51Ca = func_00644E00(arg1, (S_0064EA90_C *)(arg5 * 2 + (int)local_520a + 2));
            *(int *)D_00CF1240[arg5] |= 1;
            local_518n = (S_0069AF9A_18 *)D_00CF1240[arg5];
            if (D_00CF1158 == 1) {
                func_006846B8((int)local_518n, (int)func_0064BE34, local_4C0c);
            } else {
                func_006846B8((int)local_518n, (int)func_0064C517, local_4C0c);
            }
            *(int *)D_00CF1240[arg5] &= ~0x1;
            *arg6 = arg0;
            return local_51Ca;
        }
        if (arg2->f00 == 1) {
            *(u8 *)((char *)local_520a + arg5 * 2 + 2) = 1;
            *(u8 *)((char *)local_520a + arg5 * 2 + 3) = arg5;
            local_51Ca = func_00644E00(arg1, (S_0064EA90_C *)(arg5 * 2 + (int)local_520a + 2));
            *(int *)D_00CF1240[arg5] |= 1;
            local_518n = (S_0069AF9A_18 *)D_00CF1240[arg5];
            if (D_00CF1158 == 1) {
                func_006846B8((int)local_518n, (int)func_0064BE34, local_4C0c);
            } else {
                func_006846B8((int)local_518n, (int)func_0064C517, local_4C0c);
            }
            *(int *)D_00CF1240[arg5] &= ~0x1;
            *arg6 = arg0;
            return local_51Ca;
        }
        break;
    case 1:
        func_0066C3F4((int)D_00CF1030, (int)D_00CF0F48, (int)local_560o);
        func_0069AD1F((S_005EF440_m4 *)(int)local_560o, D_00CF1240[arg5]);
        *(int *)D_00CF1240[arg5] |= 1;
        local_4i = (S_0069AF9A_18 *)D_00CF1240[arg5];
        func_006846B8((int)local_4i, (int)func_0064C517, local_4C0c);
        *(int *)D_00CF1240[arg5] &= ~0x1;
        arg0 = -1;
        *arg6 = arg0;
        return 1;
    case 2:
        func_0066C3F4((int)D_00CF1030, (int)D_00CF0F48, (int)local_5A0h);
        func_0069AD1F((S_005EF440_m4 *)(int)local_5A0h, D_00CF1240[arg5]);
        func_0064E9B0(local_4C0c, arg2);
        *(int *)D_00CF1240[arg5] |= 1;
        local_4i = (S_0069AF9A_18 *)D_00CF1240[arg5];
        func_006846B8((int)local_4i, (int)func_0064C517, local_4C0c);
        *(int *)D_00CF1240[arg5] &= ~0x1;
        arg0 = -1;
        *arg6 = arg0;
        return 1;
    case 3:
        func_0064E730(local_4C0c, arg2);
        arg0 = -1;
        *arg6 = arg0;
        return 1;
    case 4:
        arg0 = -1;
        *arg6 = arg0;
        return 1;
    case 10:
        func_0064E620(arg1, (S_0064E620_C *)(int)local_4BCc, arg2);
        arg0 = -1;
        *arg6 = arg0;
        return 1;
    case 5:
        local_5ACm = (S_0064E410_10 *)D_00CF2438;
        *(int *)D_00CF1240[arg5] &= ~0x1;
        local_5A8i = (S_00649B40_m5A8 *)func_00660AC0(0);
        local_5A4k = (S_00649B40_m5A4 *)((int)local_5A8i + 8);
        local_5A8i->f00 = arg2->f01 * 256 & 0xff00 | arg2->f00 & 0xff;
        local_5A8i->f02 = arg2->f03 * 256 & 0xff00 | arg2->f02 & 0xff;
        local_5A8i->f04 = arg2->f05 * 256 & 0xff00 | arg2->f04 & 0xff;
        local_5ACm->f00 = local_5A4k->f00 & 0xff;
        local_5ACm->f01 = local_5A4k->f00 >> 8 & 0xff;
        local_5ACm->f02 = local_5A4k->f02 & 0xff;
        local_5ACm->f03 = local_5A4k->f02 >> 8 & 0xff;
        local_5ACm->f04 = local_5A4k->f04 & 0xff;
        local_5ACm->f05 = local_5A4k->f04 >> 8 & 0xff;
        local_5ACm->f06 = (s16)(arg2->f07 * 256 & 0xff00 | arg2->f06 & 0xff) & 0xff;
        local_5ACm->f07 = (s16)(arg2->f07 * 256 & 0xff00 | arg2->f06 & 0xff) >> 8 & 0xff;
        local_5ACm->f08 = (s16)(arg2->f09 * 256 & 0xff00 | arg2->f08 & 0xff) & 0xff;
        local_5ACm->f09 = (s16)(arg2->f09 * 256 & 0xff00 | arg2->f08 & 0xff) >> 8 & 0xff;
        local_5ACm->f0A = (s16)(arg2->f0B * 256 & 0xff00 | arg2->f0A & 0xff) & 0xff;
        local_5ACm->f0B = (s16)(arg2->f0B * 256 & 0xff00 | arg2->f0A & 0xff) >> 8 & 0xff;
        local_5ACm->f0C = (s16)(arg2->f0D * 256 & 0xff00 | arg2->f0C & 0xff) & 0xff;
        local_5ACm->f0D = (s16)(arg2->f0D * 256 & 0xff00 | arg2->f0C & 0xff) >> 8 & 0xff;
        local_5ACm->f0E = (s16)(arg2->f0F * 256 & 0xff00 | arg2->f0E & 0xff) & 0xff;
        local_5ACm->f0F = (s16)(arg2->f0F * 256 & 0xff00 | arg2->f0E & 0xff) >> 8 & 0xff;
        local_5ACm->f10 = (s16)(arg2->f11 * 256 & 0xff00 | arg2->f10 & 0xff) & 0xff;
        local_5ACm->f11 = (s16)(arg2->f11 * 256 & 0xff00 | arg2->f10 & 0xff) >> 8 & 0xff;
        local_5ACm->f12 = (s16)(arg2->f13 * 256 & 0xff00 | arg2->f12 & 0xff) & 0xff;
        local_5ACm->f13 = (s16)(arg2->f13 * 256 & 0xff00 | arg2->f12 & 0xff) >> 8 & 0xff;
        func_0064E410(arg1, (S_0064DC80_C *)(int)local_4BCc, local_5ACm, -1, -1, 0);
        arg0 = -1;
        *arg6 = arg0;
        return 1;
    case 13:
        local_5B4k = (S_0064DC80_18 *)D_00CF2438;
        local_5B8k = (S_00649B40_m5B8 *)D_00CF2418;
        local_5BCa = 0;
        *(int *)D_00CF1240[arg5] &= ~0x1;
        if (arg2->f00 == 2) {
            D_00CB1078[arg5] = 255;
            arg0 = -1;
            *(u8 *)((char *)local_5B8k + arg5 * 2 + 2) = 0;
            for (local_5B0m = 0; local_5B0m < local_4BCc[0]; local_5B0m++) {
                *(int *)((char *)local_4B4a + local_5B0m * 12) = 1;
                func_006846B8(local_5C0m, (int)func_0064AC1E, local_4C0c);
            }
            *(int *)D_00CF1240[arg5] |= 1;
            *arg6 = arg0;
            return 0;
        }
        if (*(u8 *)((char *)local_5B8k + arg5 * 2 + 2) == 1) {
            D_00CB1078[arg5] = 2;
            local_5B4k->f00 = 1;
        } else if (D_00CB1078[arg5] == -1) {
            D_00CB1078[arg5] = 1;
            local_5B4k->f00 = 0;
        } else if (D_00CB1078[arg5] == 1) {
            D_00CB1078[arg5] = 2;
            *(u8 *)((char *)local_5B8k + arg5 * 2 + 2) = 1;
            *(u8 *)((char *)local_5B8k + arg5 * 2 + 3) = arg5;
            local_5B4k->f00 = 1;
        }
        local_5B4k->f01 = arg5;
        func_0064DC80(arg1, (S_0064DC80_C *)(int)local_4BCc, arg3, arg4, local_5B4k);
        *arg6 = arg0;
        return 0;
    }
    *arg6 = arg0;
    return 1;
}

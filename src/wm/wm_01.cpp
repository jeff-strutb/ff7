#include "game.h"

/* @draft 0x00754950 ff7 func_00754950 */
S_0069AF9A_18 *func_00754950(int arg0)
{
    int local_84h;
    int local_80j;
    int local_7Cj;
    int local_78g;
    int local_74e;
    int local_70f;
    S_0069AF9A_18 *local_6Cf;
    int local_68d;
    int local_64d;
    int local_60a;
    int local_5Ce;
    int local_58o;
    int local_54p;
    int local_50m;
    u8 local_4Ca[4];
    int local_48[16];
    int local_8i;
    int local_4i;

    func_007541D9((S_005EF440_m4 *)(int)local_48);
    if (arg0 != 2) {
        local_68d = 0x3e24c000;
        local_64d = -0x42328000;
        local_60a = -0x4083e000;
        local_84h = -0x41400000;
        local_80j = 0x3f515000;
        local_7Cj = 0x3ee5e000;
        local_78g = 0x3f368000;
        local_74e = 0x3eb84000;
        local_70f = 0x3f1b4000;
        local_5Ce = local_68d;
        local_58o = local_64d;
        local_54p = local_60a;
        func_0066C9EE((int)local_48, (int)&local_5Ce, (int)&local_68d);
        local_5Ce = local_84h;
        local_58o = local_80j;
        local_54p = local_7Cj;
        func_0066C9EE((int)local_48, (int)&local_5Ce, (int)&local_84h);
        local_5Ce = local_78g;
        local_58o = local_74e;
        local_54p = local_70f;
        func_0066C9EE((int)local_48, (int)&local_5Ce, (int)&local_78g);
        local_50m = -0x919192;
        local_4i = -0x555556;
        local_8i = -0xc3c3c4;
        local_4Ca[2] = 64;
        local_4Ca[1] = 64;
        local_4Ca[0] = 64;
        local_4Ca[3] = 255;
    } else {
        local_68d = 0;
        local_64d = 0x3f800000;
        local_60a = 0;
        local_84h = 0;
        local_80j = 0;
        local_7Cj = 0;
        local_78g = 0;
        local_74e = 0;
        local_70f = 0;
        local_5Ce = local_68d;
        local_58o = local_64d;
        local_54p = local_60a;
        func_0066C9EE((int)local_48, (int)&local_5Ce, (int)&local_68d);
        local_5Ce = local_84h;
        local_58o = local_80j;
        local_54p = local_7Cj;
        func_0066C9EE((int)local_48, (int)&local_5Ce, (int)&local_84h);
        local_5Ce = local_78g;
        local_58o = local_74e;
        local_54p = local_70f;
        func_0066C9EE((int)local_48, (int)&local_5Ce, (int)&local_78g);
        local_50m = -1;
        local_4i = -0x1000000;
        local_8i = -0x1000000;
        local_4Ca[2] = 32;
        local_4Ca[1] = 32;
        local_4Ca[0] = 48;
        local_4Ca[3] = 255;
    }
    local_6Cf = func_0069B0D3((int)&local_68d, (int)&local_84h, (int)&local_78g, local_50m, local_4i, local_8i, *(int *)local_4Ca);
    return local_6Cf;
}

/* @draft 0x00754B63 ff7 func_00754B63 */
S_0069AF9A_18 *func_00754B63(int arg0)
{
    int local_38j;
    int local_34h;
    int local_30i;
    int local_2Ci;
    int local_28g;
    int local_24d;
    S_0069AF9A_18 *local_20e;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    u8 local_Cj[4];
    int local_8h;
    int local_4i;

    switch (arg0) {
    case 0:
    case 3:
        local_1Cf = 0x3f800000;
        local_18p = 0x3f800000;
        local_14a = 0x3f800000;
        local_38j = 0;
        local_34h = 0;
        local_30i = 0;
        local_2Ci = 0;
        local_28g = 0;
        local_24d = 0;
        local_10n = -0x919192;
        local_4i = -0x1000000;
        local_8h = -0x1000000;
        local_Cj[2] = 64;
        local_Cj[1] = 64;
        local_Cj[0] = 64;
        local_Cj[3] = 255;
        break;
    case 2:
        local_1Cf = 0;
        local_18p = 0x3f800000;
        local_14a = 0;
        local_38j = 0;
        local_34h = 0;
        local_30i = 0;
        local_2Ci = 0;
        local_28g = 0;
        local_24d = 0;
        local_10n = -0x919192;
        local_4i = -0x1000000;
        local_8h = -0x1000000;
        local_Cj[2] = 32;
        local_Cj[1] = 32;
        local_Cj[0] = 32;
        local_Cj[3] = 255;
    }
    local_20e = func_0069B0D3((int)&local_1Cf, (int)&local_38j, (int)&local_2Ci, local_10n, local_4i, local_8h, *(int *)local_Cj);
    return local_20e;
}

/* @draft 0x00754C7E ff7 func_00754C7E */
void func_00754C7E(void)
{
    if (D_00E276DC) {
        func_0069AD4F(1, D_00E276DC);
        D_00E276DC = 0;
    }
}

/* @draft 0x00754CA6 ff7 func_00754CA6 */
void func_00754CA6(void)
{
    if (D_00E276E0) {
        func_0069AD4F(1, D_00E276E0);
        D_00E276E0 = 0;
    }
}

/* @draft 0x00754CCE ff7 func_00754CCE */
void func_00754CCE(void)
{
    func_00754CA6();
    func_00754C7E();
}

/* @draft 0x00754CDD ff7 func_00754CDD */
void func_00754CDD(int arg0)
{
    if (D_00E276DC) {
        switch (arg0) {
        case 0:
            D_00E276DC->f08->f08 = 0x3f800000;
            D_00E276DC->f08->f0C = 0x3f800000;
            D_00E276DC->f08->f10 = 0x3f800000;
            D_00E276DC->f0C->f08 = 0;
            D_00E276DC->f0C->f0C = 0;
            D_00E276DC->f0C->f10 = 0;
            D_00E276DC->f10->f08 = 0;
            D_00E276DC->f10->f0C = 0;
            D_00E276DC->f10->f10 = 0;
            D_00E276DC->f08->f04 = -0x919192;
            D_00E276DC->f0C->f04 = -0x1000000;
            D_00E276DC->f10->f04 = -0x1000000;
            break;
        case 1:
            D_00E276DC->f08->f08 = 0;
            D_00E276DC->f08->f0C = 0x3f800000;
            D_00E276DC->f08->f10 = 0;
            D_00E276DC->f0C->f08 = 0;
            D_00E276DC->f0C->f0C = 0;
            D_00E276DC->f0C->f10 = 0;
            D_00E276DC->f10->f08 = 0;
            D_00E276DC->f10->f0C = 0;
            D_00E276DC->f10->f10 = 0;
            D_00E276DC->f08->f04 = -0x919192;
            D_00E276DC->f0C->f04 = -0x1000000;
            D_00E276DC->f10->f04 = -0x1000000;
            break;
        case 2:
            D_00E276DC->f08->f04 = D_00E276D8;
            D_00E276DC->f0C->f04 = -0x1000000;
            D_00E276DC->f10->f04 = -0x1000000;
            break;
        case 3:
            D_00E276DC->f08->f04 = -0x919192;
            D_00E276DC->f0C->f04 = -0x1000000;
            D_00E276DC->f10->f04 = -0x1000000;
        }
        func_0069A610(D_00E276DC->f08->f04, (S_0069A610_C *)((int)D_00E276DC->f08 + 20));
        func_0069A79F((S_0069A79F_8 *)((int)D_00E276DC->f08 + 20));
        D_00E276DC->f0C->f1C = 0;
        D_00E276DC->f0C->f18 = 0;
        D_00E276DC->f0C->f14 = 0;
        D_00E276DC->f0C->f20 = 0x3f800000;
        D_00E276DC->f10->f1C = 0;
        D_00E276DC->f10->f18 = 0;
        D_00E276DC->f10->f14 = 0;
        D_00E276DC->f10->f20 = 0x3f800000;
        func_0069AC6E(D_00E276DC);
    }
}

/* @draft 0x00754FC0 ff7 func_00754FC0 */
void func_00754FC0(S_00754FC0_8 *arg0)
{
    D_00E276DA = arg0->f00 >> 4;
    D_00E276D9 = arg0->f06 >> 4;
    *(u8 *)&D_00E276D8 = arg0->f0C >> 4;
    D_00E276DB = 255;
}

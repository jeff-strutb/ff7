#include "game.h"

/* @draft 0x005ACE60 ff7 func_005ACE60 */
void func_005ACE60(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BCB48C) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008E9200;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/REZA1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BCB48C, local_18e);
    }
}

/* @draft 0x005ACEF0 ff7 func_005ACEF0 */
void func_005ACEF0(int arg0, int arg1)
{
    func_005ACE60();
    func_005BFCAE(arg0, arg1, 1, (int)func_005ACF11);
}

/* @draft 0x005ACF11 ff7 func_005ACF11 */
void func_005ACF11(s16 arg0, s16 arg1)
{
    S_005ACF11_m4 *local_4i;

    local_4i = (S_005ACF11_m4 *)(func_005BEBC0((int)func_005ACF4A) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f14 = arg0;
    local_4i->f16 = arg1;
}

/* @draft 0x005ACF4A ff7 func_005ACF4A */
void func_005ACF4A(void)
{
    int unused_48d[8];
    s16 local_28i;
    s16 local_24g;
    s16 local_20e;
    int unused_1Ca;
    S_005ACF4A_m18 *local_18p;
    int unused_14j[2];
    S_005ACF4A_mC *local_Ck;
    int unused_8l[2];

    local_Ck = (S_005ACF4A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_Ck->f02 == 3) {
            local_18p = (S_005ACF4A_m18 *)(func_005BEBC0((int)func_005AD0CA) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Ck->f16, D_00BD2828[local_Ck->f16].f34, (P_00BADF18 *)((int)local_18p + 4));
            func_005D2D70(local_Ck->f14, D_00BD2828[local_Ck->f14].f2B, (P_00BADF18 *)((int)local_18p + 12));
            local_18p = (S_005ACF4A_m18 *)(func_005BEBC0((int)func_005AD398) * 32 + (int)&D_00BECDC8[0].f00);
            local_18p->f04 = local_28i;
            local_18p->f06 = local_24g;
            local_18p->f08 = local_20e;
            func_005BFF63(32, (int)local_18p + 12, 58);
        } else if (local_Ck->f02 == 7) {
            local_18p = (S_005ACF4A_m18 *)(func_005BEBC0((int)func_005AD463) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Ck->f14, D_00BD2828[local_Ck->f14].f2B, (P_00BADF18 *)((int)local_18p + 4));
            func_005C00C8(local_Ck->f14);
            local_Ck->f00 = 0xffff;
        }
        local_Ck->f02++;
    }
}

/* @draft 0x005AD0CA ff7 func_005AD0CA */
void func_005AD0CA(void)
{
    P_00824EA0 *local_80i;
    int local_7Cm;
    S_005AD0CA_m78 *local_78i;
    int unused_74n[4];
    float local_64h;
    float local_60h;
    int unused_5Cd[2];
    int local_54f;
    int local_50f;
    s16 local_4Cf[6];
    float local_40e;
    float local_3Ch;
    s16 local_38a[2];
    int local_34c;
    int unused_30m[2];
    int local_28p;
    int local_24a;
    int local_20a;
    S_005AD0CA_m1C *local_1Ca;
    int local_18o;
    int local_14o;
    int local_10l;
    int unused_Cp;
    int local_8i[2];

    local_1Ca = (S_005AD0CA_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    local_7Cm = func_00662D3E((P_009E5084 *)((int)local_1Ca + 4), (S_004A9F41_10 *)(int)local_38a, (P_00A21A58 *)(int)local_8i, (int *)(int)&local_20a);
    local_40e = func_00660AE7();
    local_28p = *(int *)&local_40e;
    local_3Ch = func_00660AF4();
    local_24a = *(int *)&local_3Ch;
    local_7Cm += func_00662D3E((P_009E5084 *)((int)local_1Ca + 12), (S_004A9F41_10 *)(int)local_4Cf, (P_00A21A58 *)(int)local_8i, (int *)(int)&local_20a);
    local_64h = func_00660AE7();
    local_54f = *(int *)&local_64h;
    local_60h = func_00660AF4();
    local_50f = *(int *)&local_60h;
    local_7Cm /= 2;
    if (local_7Cm > 0) {
        local_78i = (S_005AD0CA_m78 *)func_00666D07();
        *(u8 *)((char *)local_78i + 7) |= 2;
        local_78i->f00 = local_78i->f00 & 0xffffff | 0x9000000;
        *(u8 *)((char *)local_78i + 7) = 44;
        local_18o = local_4Cf[0] - local_38a[0];
        local_14o = local_4Cf[1] - local_38a[1];
        local_10l = 0;
        func_00663370((P_00A21A58 *)(int)&local_18o, (P_00A21A58 *)(int)&local_18o);
        local_34c = func_006615D2();
        local_18o = local_18o * local_34c / local_7Cm >> 6;
        local_14o = local_14o * local_34c / local_7Cm >> 6;
        local_78i->f00 = 0x9000000;
        local_78i->f04 = 0x2e808080;
        local_78i->f08 = local_38a[0] + local_14o;
        local_78i->f0A = local_38a[1] - local_18o;
        local_78i->f10 = local_38a[0] - local_14o;
        local_78i->f12 = local_38a[1] + local_18o;
        local_78i->f18 = local_4Cf[0] + local_14o;
        local_78i->f1A = local_4Cf[1] - local_18o;
        local_78i->f20 = local_4Cf[0] - local_14o;
        local_78i->f22 = local_4Cf[1] + local_18o;
        local_78i->f14 = 0;
        local_78i->f0C = 0;
        local_78i->f24 = 255;
        local_78i->f1C = 255;
        local_78i->f1D = local_1Ca->f02 * 32;
        local_78i->f0D = local_78i->f1D;
        local_78i->f25 = local_1Ca->f02 * 32 + 31;
        local_78i->f15 = local_78i->f25;
        local_78i->f16 = 46;
        local_78i->f0E = 0x7808;
        local_80i = func_00688945(2, D_00BCB48C);
        if (local_80i) {
            func_00666D6A(11, 1, (S_00428FFC_mC *)local_80i);
        }
        func_00666A17(local_28p, local_24a, local_54f, local_50f, *(int *)&local_40e, *(int *)&local_3Ch, *(int *)&local_64h, *(int *)&local_60h);
        func_00669EEE((S_00669EEE_m64 *)local_78i);
    }
    if (!D_00DB2454 && local_1Ca->f02++ == 7) {
        local_1Ca->f00 = 0xffff;
    }
}

/* @draft 0x005AD398 ff7 func_005AD398 */
void func_005AD398(void)
{
    S_005AD398_m4 *local_4i;

    local_4i = (S_005AD398_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E9240 = func_00688985(0, D_00BCB48C);
    D_008E9244 = func_00688945(0, D_00BCB48C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, -200);
    D_008E924C = local_4i->f02 % 3;
    D_00BCB488 = func_005D1F6B((S_005D1F6B_8 *)&D_008E9240, D_00BD27D8 + 112, 12, D_00BCB488);
    if (!D_00DB2454 && local_4i->f02++ == 7) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005AD463 ff7 func_005AD463 */
void func_005AD463(void)
{
    S_005AD463_m4 *local_4i;

    local_4i = (S_005AD463_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E9250 = func_00688985(1, D_00BCB48C);
    D_008E9254 = func_00688945(1, D_00BCB48C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, -200);
    D_008E925C = local_4i->f02;
    D_00BCB488 = func_005D1F6B((S_005D1F6B_8 *)&D_008E9250, D_00BD27D8 + 112, 12, D_00BCB488);
    if (!D_00DB2454 && local_4i->f02++ == 7) {
        local_4i->f00 = 0xffff;
    }
}

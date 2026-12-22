#include "game.h"

/* @draft 0x00571D90 ff7 func_00571D90 */
void func_00571D90(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B97624) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A1CD8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/hatena", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B97624, local_18e);
    }
}

/* @draft 0x00571E20 ff7 func_00571E20 */
void func_00571E20(int arg0, int arg1)
{
    func_00571D90();
    func_00571E3A(arg0, arg1);
}

/* @draft 0x00571E3A ff7 func_00571E3A */
void func_00571E3A(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B97620 = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_00571ED6);
    func_005BFF63(32, func_005C00A2(arg0), 133);
}

/* @draft 0x00571ED6 ff7 func_00571ED6 */
void func_00571ED6(void)
{
    S_00571ED6_mC *local_Cb;
    S_00571ED6_m8 *local_8;
    int unused_4m;

    local_Cb = (S_00571ED6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f00 = 0xffff;
    local_Cb = (S_00571ED6_mC *)(func_005BEBC0((int)func_00571F9A) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B97620, D_00BD2828[D_00B97620].f2B, (P_00BADF18 *)((int)local_Cb + 4));
    local_Cb->f06 = 0;
    local_Cb->f0C = 0xdb6;
    local_Cb->f10 = 0xf254;
    local_Cb->f12 = 583;
    local_8 = (S_00571ED6_m8 *)(func_005BEBC0((int)func_00572882) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_8 + 4) = *(Block8 *)((char *)local_Cb + 4);
    local_8->f0C = 0x1b6d;
}

/* @draft 0x00571F9A ff7 func_00571F9A */
void func_00571F9A(void)
{
    s16 local_48j[2];
    s16 local_44g;
    S_00571F9A_m40 *local_40i;
    S_00572178_8 *local_3Ci;
    int unused_38;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    int unused_14k;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_40i = (S_00571F9A_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_48j[0] = 0;
    local_48j[1] = 0xabe;
    local_44g = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_48j, (S_00663133_8 *)(int)local_34e);
    *(int *)((char *)local_24b + 2) = local_40i->f04;
    *(int *)((char *)local_24b + 6) = local_40i->f06 + local_40i->f10;
    *(int *)((char *)local_1Cf + 2) = local_40i->f08;
    local_8h = local_40i->f0C;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34e, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34e, (S_00660E0B_8 *)(int)local_34e);
    func_00663133((S_00663133_8 *)(int)local_34e);
    func_006631C7((S_00660E0B_8 *)(int)local_34e);
    func_00666D40();
    local_3Ci = (S_00572178_8 *)func_00660AC0(0);
    local_3Ci->f00 = (int *)D_008A1020;
    local_3Ci->f04 = D_00BD27D8 + 112;
    local_3Ci->f08 = 12;
    local_3Ci->f0C = (S_0044246C_m50 *)func_00666D07();
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(0, D_00B97624));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(0, D_00B97624));
    D_00C10118 = func_00572178(local_3Ci);
    if (local_40i->f02 >= 24) {
        local_40i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_40i->f02 == 18) {
            func_005C00C8(D_00B97620);
        }
        if (local_40i->f02 < 6) {
            local_40i->f10 += local_40i->f12;
        }
        if (local_40i->f02 == 6) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_40i + 4)), 166);
        }
        local_40i->f02++;
    }
}

/* @draft 0x00572178 ff7 func_00572178 */
S_0044246C_m50 *func_00572178(S_00572178_8 *arg0)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f24 = 0;
    local_4i = func_00572216(arg0, local_8a, local_4i);
    local_4i = func_0057239E(arg0, local_8a, local_4i);
    local_4i = func_00572564(arg0, local_8a, local_4i);
    local_4i = func_005726D2(arg0, local_8a, local_4i);
    return arg0->f0C;
}

/* @draft 0x00572216 ff7 func_00572216 */
int *func_00572216(S_00572178_8 *arg0, int arg1, int *arg2)
{
    int local_20k;
    int unused_1Cf;
    int local_18g;
    int local_14e;
    S_00572216_m10 *local_10c;
    S_00572216_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20k = *arg2 & 0xffff;
    local_18g = arg0->f24;
    local_8g = 14 - arg0->f08;
    local_4i = 0x26808080;
    local_Ch = (S_00572216_mC *)((int)arg2 + 4);
    local_10c = (S_00572216_m10 *)arg0->f0C;
    for (local_14e = 0; local_14e < local_20k; local_14e++, local_18g++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x7000000;
        local_10c->f04 = local_4i;
        local_10c->f14 = local_Ch->f0C | arg0->f10;
        local_10c->f0C = local_Ch->f08;
        local_10c->f1C = local_Ch->f0E;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f24 = local_18g;
    arg0->f0C = (S_0044246C_m50 *)local_10c;
    return (int *)local_Ch;
}

/* @draft 0x0057239E ff7 func_0057239E */
int *func_0057239E(S_00572178_8 *arg0, int arg1, int *arg2)
{
    int local_20k;
    int unused_1Cf;
    int local_18g;
    int local_14e;
    S_0057239E_m10 *local_10c;
    S_0057239E_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20k = *arg2 & 0xffff;
    local_18g = arg0->f24;
    local_8g = 14 - arg0->f08;
    local_4i = 0x2e808080;
    local_Ch = (S_0057239E_mC *)((int)arg2 + 4);
    local_10c = (S_0057239E_m10 *)arg0->f0C;
    for (local_14e = 0; local_14e < local_20k; local_14e++, local_18g++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        *(Block8 *)((char *)arg0 + 64) = *(Block8 *)((char *)arg1 + local_Ch->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x9000000;
        local_10c->f04 = local_4i;
        local_10c->f14 = local_Ch->f0C | arg0->f10;
        local_10c->f0C = local_Ch->f08;
        local_10c->f1C = local_Ch->f0E;
        local_10c->f24 = local_Ch->f10;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 64));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f24 = local_18g;
    arg0->f0C = (S_0044246C_m50 *)local_10c;
    return (int *)local_Ch;
}

/* @draft 0x00572564 ff7 func_00572564 */
int *func_00572564(S_00572178_8 *arg0, int arg1, int *arg2)
{
    int local_18;
    int local_14g;
    int local_10e;
    S_00572564_mC *local_Cg;
    S_00572564_m8 *local_8g;
    int local_4i;

    local_18 = *arg2;
    local_14g = arg0->f24;
    local_4i = 14 - arg0->f08;
    local_8g = (S_00572564_m8 *)((int)arg2 + 4);
    local_Cg = (S_00572564_mC *)arg0->f0C;
    for (local_10e = 0; local_10e < local_18; local_10e++, local_14g++, local_8g++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_8g->f00);
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_8g->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_8g->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        local_Cg->f04 = local_8g->f08;
        local_Cg->f0C = local_8g->f0C;
        local_Cg->f14 = local_8g->f10;
        local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x6000000;
        *(u8 *)((char *)local_Cg + 7) = 48;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_Cg);
        }
    }
    arg0->f24 = local_14g;
    arg0->f0C = (S_0044246C_m50 *)local_Cg;
    return (int *)local_8g;
}

/* @draft 0x005726D2 ff7 func_005726D2 */
int *func_005726D2(S_00572178_8 *arg0, int arg1, int *arg2)
{
    int local_18;
    int local_14g;
    int local_10e;
    S_005726D2_mC *local_Cg;
    S_005726D2_m8 *local_8g;
    int local_4i;

    local_18 = *arg2 & 0xffff;
    local_14g = arg0->f24;
    local_4i = 14 - arg0->f08;
    local_8g = (S_005726D2_m8 *)((int)arg2 + 4);
    local_Cg = (S_005726D2_mC *)arg0->f0C;
    for (local_10e = 0; local_10e < local_18; local_10e++, local_14g++, local_8g++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_8g->f00);
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_8g->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_8g->f04);
        *(Block8 *)((char *)arg0 + 64) = *(Block8 *)((char *)arg1 + local_8g->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        local_Cg->f04 = local_8g->f08;
        local_Cg->f0C = local_8g->f0C;
        local_Cg->f14 = local_8g->f10;
        local_Cg->f1C = local_8g->f14;
        local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_Cg + 7) = 56;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 64));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_Cg);
        }
    }
    arg0->f24 = local_14g;
    arg0->f0C = (S_0044246C_m50 *)local_Cg;
    return (int *)local_8g;
}

/* @draft 0x00572882 ff7 func_00572882 */
void func_00572882(void)
{
    S_00572882_m24 *local_24k;
    S_00572882_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_00572882_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= 6 && local_24k->f02 <= 9) {
            for (local_14b = 0; local_14b < 20; local_14b++) {
                local_20i = (S_00572882_m20 *)(func_005BEBC0((int)func_00572A0F) * 32 + (int)&D_00BECDC8[0].f00);
                local_10 = rand() % 0x708 - 900;
                local_Ci = 0;
                local_8h = rand() % 0x708 - 900;
                func_00663370((P_00A21A58 *)(int)&local_10, (P_00A21A58 *)(int)&local_10);
                local_1Cj = rand() % 400 + 600;
                local_20i->f04 = local_24k->f04 + (local_1Cj * local_10 >> 12);
                local_20i->f06 = 0;
                local_20i->f08 = local_24k->f08 + (local_1Cj * local_8h >> 12);
                local_20i->f0C = local_24k->f0C;
                local_18e = rand() % 32 + 100;
                local_20i->f10 = local_18e * local_10 >> 12;
                local_20i->f12 = local_18e * local_8h >> 12;
            }
        }
        if (local_24k->f02 >= 24) {
            local_24k->f00 = 0xffff;
        }
        local_24k->f02++;
    }
}

/* @draft 0x00572A0F ff7 func_00572A0F */
void func_00572A0F(void)
{
    S_00572A0F_m4 *local_4i;

    local_4i = (S_00572A0F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A1D0C = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0C, 0);
    D_008A1D00 = func_00688985(1, D_00B97624);
    D_008A1D04 = func_00688945(1, D_00B97624);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A1D00, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 11) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f10;
        local_4i->f08 += local_4i->f12;
        local_4i->f02++;
    }
}

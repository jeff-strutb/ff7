#include "game.h"

/* Sets or clears the semi transparency bit of a primitive. The value is the code byte, read back. */
#define SET_SEMI_TRANS(p, on) ((on) ? ((p)->f07 = (p)->f07 | 2) : ((p)->f07 = (p)->f07 & ~2))

/* @draft 0x0056F220 ff7 func_0056F220 */
void func_0056F220(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B96104) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A0550;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/dethfo", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B96104, local_18e);
    }
}

/* @draft 0x0056F2B0 ff7 func_0056F2B0 */
void func_0056F2B0(int arg0, int arg1)
{
    func_0056F220();
    func_0056F2CA(arg0, arg1);
}

/* @draft 0x0056F2CA ff7 func_0056F2CA */
void func_0056F2CA(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B96100 = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_0056F366);
    func_005BFF63(32, func_005C00A2(arg0), 361);
}

/* @draft 0x0056F366 ff7 func_0056F366 */
void func_0056F366(void)
{
    S_0056F366_m8 *local_8a;
    int local_4i;

    local_8a = (S_0056F366_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_0056F366_m8 *)(func_005BEBC0((int)func_0056F406) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B96100, D_00BD2828[D_00B96100].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_4i = D_00BD2828[D_00B96100].f12 + 384;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_8a->f18 = local_4i;
}

/* @draft 0x0056F406 ff7 func_0056F406 */
void func_0056F406(void)
{
    S_0056F406_m1C *local_1Ck;
    S_0056F406_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    s16 local_4i;

    local_1Ck = (S_0056F406_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ch = 32;
    local_10c = local_1Ck->f02 * 128;
    if (local_1Ck->f02 <= 20) {
        local_8g = func_00661FBD(local_1Ck->f02 * 51);
        local_8g = local_8g * 128 >> 12;
    } else if (local_1Ck->f02 >= 50) {
        local_8g = func_00661FF8((local_1Ck->f02 - 50) * 51);
        local_8g = local_8g * 256 >> 12;
    } else {
        local_8g = 0;
    }
    if (local_1Ck->f02 < 16) {
        local_14d = local_1Ck->f02 * 8;
    } else if (local_1Ck->f02 >= 58) {
        local_14d = 128 - (local_1Ck->f02 - 58) * 10;
    } else {
        local_14d = 128;
    }
    if (local_1Ck->f02 == 21) {
        local_18f = (S_0056F406_m18 *)(func_005BEBC0((int)func_0056F660) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
        local_18f->f0C = 0;
        local_18f->f0E = 132;
        local_18f->f10 = 0;
        local_18f->f12 = 48;
        local_18f->f14 = 0;
        local_18f->f16 = 0xffae;
        local_18f->f18 = (local_1Ck->f18 << 12) / 800;
        local_18f->f1A = local_1Ck->f18;
    }
    func_0056FA28(local_8g, local_Ch, local_10c, local_14d);
    if (local_1Ck->f02 < 12) {
        D_00BF757A = 0;
        D_00BF7579 = D_00BF757A;
        D_00BF7578 = D_00BF7579;
        local_4i = local_1Ck->f02 * 256;
    } else if (local_1Ck->f02 >= 62) {
        local_4i = 0xc00 - (local_1Ck->f02 - 62) * 384;
    } else {
        local_4i = 0xc00;
    }
    if (local_1Ck->f02 >= 70) {
        local_4i = 0;
        local_1Ck->f00 = 0xffff;
    }
    D_00BF757C = local_4i;
    if (D_00DB2454) {
    } else {
        if (local_1Ck->f02 == 55) {
            func_005C00C8(D_00B96100);
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x0056F660 ff7 func_0056F660 */
void func_0056F660(void)
{
    s16 local_54i[2];
    s16 local_50j;
    S_0056F660_m4C *local_4Cj;
    S_0056F660_m48 *local_48h;
    int local_44e;
    int local_40g;
    int local_3Cg;
    int local_38d;
    int local_34b[4];
    int local_24c[2];
    int local_1Cc[2];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_4Cj = (S_0056F660_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_54i[0] = local_4Cj->f0C;
    local_54i[1] = local_4Cj->f10;
    local_50j = local_4Cj->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_54i, (S_00663133_8 *)(int)local_34b);
    *(int *)((char *)local_24c + 2) = local_4Cj->f04;
    *(int *)((char *)local_24c + 6) = local_4Cj->f06;
    *(int *)((char *)local_1Cc + 2) = local_4Cj->f08;
    local_8h = local_4Cj->f18;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34b, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34b, (S_00660E0B_8 *)(int)local_34b);
    func_00663133((S_00663133_8 *)(int)local_34b);
    func_006631C7((S_00660E0B_8 *)(int)local_34b);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(1, D_00B96104);
    local_14a->f04 = 136;
    local_14a->f08 = 0;
    local_14a->f0A = 0;
    local_14a->f0C = 0;
    local_14a->f0E = 0;
    if (local_4Cj->f02 < 8) {
        local_14a->f0A = 0x1000 - local_4Cj->f02 * 512;
    } else if (local_4Cj->f02 >= 16) {
        local_14a->f0A = (local_4Cj->f02 - 16) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4Cj->f02 >= 24) {
        local_4Cj->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_4Cj->f02 < 20) {
            local_3Cg = (local_4Cj->f1A << 12) / 350;
            local_40g = local_4Cj->f1A;
            local_44e = local_40g * 2;
            for (local_38d = 0; local_38d < 4; local_38d++) {
                local_48h = (S_0056F660_m48 *)(func_005BEBC0((int)func_0056F96D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_48h + 4) = *(Block8 *)((char *)local_4Cj + 4);
                local_48h->f04 += rand() % local_44e - local_40g;
                local_48h->f06 += rand() % local_44e - local_40g;
                local_48h->f08 += rand() % local_44e - local_40g;
                local_48h->f18 = rand() % 0x1000 + 0x800;
                local_48h->f18 = local_48h->f18 * local_3Cg >> 12;
            }
        }
        local_4Cj->f0C += local_4Cj->f0E;
        local_4Cj->f10 += local_4Cj->f12;
        local_4Cj->f14 += local_4Cj->f16;
        local_4Cj->f02++;
    }
}

/* @draft 0x0056F96D ff7 func_0056F96D */
void func_0056F96D(void)
{
    S_0056F96D_m4 *local_4i;

    D_008A0D90 = func_00428470(1, D_0099F688);
    local_4i = (S_0056F96D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A0D84 = local_4i->f02 * 32;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, -(local_4i->f18 >> 4));
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_008A0D80, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* WHAT IT DOES: Draws a picture of 166 lines as strips, each moved sideways by a wave.
 * HOW: For each line it takes the wave value for the running phase and scales it. The strip is
 *      written as a sprite, then as a textured quad at the place and size that the screen mode
 *      (D_0099E20C) asks for. The quad is made semi transparent and drawn. The macro tests a
 *      constant at run time, and the comma keeps the compiler from working it out.
 * Entry: the height of the wave (0 is none), the phase step for a line, the first phase, the
 *        brightness.
 * Exit: nothing. */
/* @implements 0x0056FA28 ff7 func_0056FA28 */
void func_0056FA28(int arg0, int arg1, int arg2, int arg3)
{
    int local_6Cj[10];
    int local_44h[5];
    int local_30f;
    int local_2Cj;
    S_0056FA28_m28 *local_28;
    int local_24e;
    int local_20b;
    s16 local_1Cf;
    int local_18p;
    int local_14a;
    int unused_10j;
    s16 local_Cj;
    int local_8h;
    S_0056FA28_m4 *local_4i;

    local_4i = (S_0056FA28_m4 *)(int)local_44h;
    local_28 = (S_0056FA28_m28 *)(int)local_6Cj;
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(0, D_00B96104));
    local_18p = arg2;
    local_8h = (arg3 << 16) + arg3 * 256 + arg3;
    local_Cj = 77;
    local_1Cf = 0;
    local_2Cj = 0x3ff00000;
    local_20b = 0x200a6;
    for (local_14a = 0; local_14a < 166; local_14a++) {
        if (arg0) {
            local_24e = func_0056FEB2(local_18p);
            local_18p += arg1;
            local_30f = arg0 * local_24e >> 12;
        } else {
            local_30f = 0;
        }
        local_4i->f04 = local_8h;
        local_4i->f08 = local_Cj + local_30f;
        local_4i->f0A = local_1Cf;
        local_1Cf++;
        *(int *)((char *)local_4i + 12) = local_2Cj;
        *(int *)((char *)local_4i + 16) = local_20b;
        local_2Cj += 256;
        local_4i->f00 = local_4i->f00 & 0xffffff | 0x4000000;
        *(u8 *)((char *)local_4i + 7) = 102;
        switch (D_0099E20C) {
        case 0:
            local_28->f08 = local_4i->f08;
            local_28->f0A = local_4i->f0A;
            local_28->f18 = local_4i->f08;
            local_28->f1A = local_4i->f0A + local_4i->f12;
            local_28->f10 = local_4i->f08 + local_4i->f10;
            local_28->f12 = local_4i->f0A;
            local_28->f20 = local_4i->f08 + local_4i->f10;
            local_28->f22 = local_4i->f0A + local_4i->f12;
            break;
        case 1:
            local_4i->f08 += 160;
            local_4i->f0A += 120;
            local_28->f08 = local_4i->f08;
            local_28->f0A = local_4i->f0A;
            local_28->f18 = local_4i->f08;
            local_28->f1A = local_4i->f0A + local_4i->f12;
            local_28->f10 = local_4i->f08 + local_4i->f10;
            local_28->f12 = local_4i->f0A;
            local_28->f20 = local_4i->f08 + local_4i->f10;
            local_28->f22 = local_4i->f0A + local_4i->f12;
            break;
        case 2:
            local_4i->f08 <<= 1;
            local_4i->f0A <<= 1;
            local_28->f08 = local_4i->f08;
            local_28->f0A = local_4i->f0A;
            local_28->f18 = local_4i->f08;
            local_28->f1A = local_4i->f0A + local_4i->f12 * 2;
            local_28->f10 = local_4i->f08 + local_4i->f10 * 2;
            local_28->f12 = local_4i->f0A;
            local_28->f20 = local_4i->f08 + local_4i->f10 * 2;
            local_28->f22 = local_4i->f0A + local_4i->f12 * 2;
        }
        local_28->f00 = local_28->f00 & 0xffffff | 0x9000000;
        local_28->f07 = 44;
        local_28->f04 = local_4i->f04;
        local_28->f05 = *(u8 *)((char *)local_4i + 5);
        local_28->f06 = *(u8 *)((char *)local_4i + 6);
        local_28->f0C = local_4i->f0C;
        local_28->f0D = local_4i->f0D;
        local_28->f1C = local_4i->f0C;
        local_28->f1D = local_4i->f0D + local_4i->f12;
        local_28->f14 = local_4i->f0C + local_4i->f10;
        local_28->f15 = local_4i->f0D;
        local_28->f24 = local_4i->f0C + local_4i->f10;
        local_28->f25 = local_4i->f0D + local_4i->f12;
        func_006669F7(0.5f, 1.0f);
        SET_SEMI_TRANS(local_28, (0, 1));
        func_00669EEE((S_00669EEE_m64 *)local_28);
    }
}

/* @draft 0x0056FEB2 ff7 func_0056FEB2 */
int func_0056FEB2(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? (s16)(arg0 < 0x400 ? D_008A0578[arg0] : D_008A0578[0x800 - arg0]) : arg0 < 0xc00 ? -D_0089F578[arg0] : -D_008A0578[0x1000 - arg0];
}

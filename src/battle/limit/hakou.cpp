#include "game.h"

/* @draft 0x0046E760 ff7 func_0046E760 */
void func_0046E760(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A45C14) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_007E3DE0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/HAKOU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A45C14, local_18e);
    }
}

/* @draft 0x0046E7F0 ff7 func_0046E7F0 */
int func_0046E7F0(int arg0, int arg1)
{
    func_0046E760();
    func_0046E828(arg0, arg1);
    return 0;
}

/* @draft 0x0046E80C ff7 func_0046E80C */
int func_0046E80C(int arg0, int arg1)
{
    func_0046E760();
    func_0046FBF4(arg0, arg1);
    return 0;
}

/* @draft 0x0046E828 ff7 func_0046E828 */
void func_0046E828(int arg0, int arg1)
{
    int unused_Cj;
    S_0046E828_m8 *local_8;
    int local_4i;

    D_00A45C20 = 0;
    D_00A45B1C = 1;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            break;
        }
    }
    D_00A45C18 = local_4i;
    local_8 = (S_0046E828_m8 *)(func_005BED02((int)func_0046E8B6) * 32 + (int)&D_00BEDA50[0].f00);
    local_8->f04 = local_4i;
    local_8->f05 = arg1;
    D_00A45B08 = (S_005D2B8F_C *)D_00A45B20;
}

/* @draft 0x0046E8B6 ff7 func_0046E8B6 */
void func_0046E8B6(void)
{
    S_0046E8B6_m8 *local_8a;
    S_0046E8B6_m4 *local_4i;

    local_4i = (S_0046E8B6_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_8a = (S_0046E8B6_m8 *)(func_005BED02((int)func_0046E969) * 32 + (int)&D_00BEDA50[0].f00);
            local_8a->f04 = local_4i->f04;
            local_8a->f05 = local_4i->f05;
            local_4i->f00 = 0xffff;
            func_005BFF63(32, func_005C0035((P_009E5084 *)(local_4i->f05 * 0x1aec + (int)&D_00BD2828[0].f166)), 371);
        }
    }
}

/* @draft 0x0046E969 ff7 func_0046E969 */
void func_0046E969(void)
{
    S_0046E969_m2C *local_2C;
    S_005D2B8F_C *local_28i;
    P_009E5084 *local_24f;
    int local_20d;
    P_00BADF18 *local_1Ch;
    s16 local_18c[2];
    s16 local_14a;
    S_0046E969_m10 *local_10n;
    int unused_Co[2];
    S_0046E969_m4 *local_4i;

    local_10n = (S_0046E969_m10 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_1Ch = (P_00BADF18 *)func_00660AC0(0);
    local_24f = (P_009E5084 *)((int)local_1Ch + 8);
    local_28i = (S_005D2B8F_C *)((int)local_24f + 8);
    if (D_00DB2454) {
    } else {
        if (!local_10n->f02) {
            local_2C = (S_0046E969_m2C *)(func_005BED02((int)func_0046EE16) * 32 + (int)&D_00BEDA50[0].f00);
            func_005D2D70(local_10n->f05, D_00BD2828[local_10n->f05].f2B, (P_00BADF18 *)((int)local_2C + 8));
            func_005D2D70(local_10n->f04, D_00BD2828[local_10n->f04].f2B, (P_00BADF18 *)&D_00A45320);
            D_00A45328 = D_00A45320;
            D_00A4532C = D_00A45324;
            local_2C->f10 = (*(s16 *)&D_00A45320 - local_2C->f08) / 8;
            local_2C->f12 = (D_00A45322 - local_2C->f0A) / 8;
            local_2C->f14 = (*(s16 *)&D_00A45324 - local_2C->f0C) / 8;
            local_18c[0] = -local_2C->f10;
            local_18c[1] = -local_2C->f12;
            local_14a = -local_2C->f14;
            func_005D2B8F((P_00A76A1C *)(int)local_18c, D_00A45B08);
            local_2C->f18 = D_00A45B08;
            *(int *)&D_00A45B08 += 30;
        }
        if (local_10n->f02 == 8) {
            if (!D_00BEC950) {
                for (local_20d = 0; local_20d < 50; local_20d++) {
                    local_4i = (S_0046E969_m4 *)(local_20d * 20 + (int)D_00A45330);
                    local_4i->f00 = (rand() & 1) + 1;
                    local_4i->f02 = rand() % 0x1000 + 0x2000;
                    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)&D_00A45320;
                    local_1Ch->f00 = 0;
                    local_1Ch->f02 = 0;
                    local_1Ch->f04 = rand() % 600 + 200;
                    local_24f->f00 = rand() % 0x900 - 128;
                    local_24f->f02 = rand() & 0xfff;
                    local_24f->f04 = 0;
                    func_00662598(local_24f, local_28i);
                    func_006617FF(local_28i, (P_009E5084 *)local_1Ch, (P_00BADF18 *)((int)local_4i + 12));
                }
                func_005BED02((int)func_0046F9F9);
                local_2C = (S_0046E969_m2C *)(func_005BED02((int)func_0046F839) * 32 + (int)&D_00BEDA50[0].f00);
                func_005D2D70(local_10n->f04, D_00BD2828[local_10n->f04].f2B, (P_00BADF18 *)((int)local_2C + 8));
            } else {
                for (local_20d = 0; local_20d < 100; local_20d++) {
                    local_4i = (S_0046E969_m4 *)(local_20d * 20 + (int)D_00A45330);
                    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)&D_00A45320;
                    local_4i->f00 = 0;
                    local_4i->f02 = 0;
                    local_1Ch->f00 = 0;
                    local_1Ch->f02 = 0;
                    local_1Ch->f04 = rand() % 600 + 200;
                    local_24f->f00 = rand() % 0x900 - 128;
                    local_24f->f02 = rand() & 0xfff;
                    local_24f->f04 = 0;
                    func_00662598(local_24f, local_28i);
                    func_006617FF(local_28i, (P_009E5084 *)local_1Ch, (P_00BADF18 *)((int)local_4i + 12));
                }
                func_005BED02((int)func_0046F5AD);
                func_005D2D70(local_10n->f04, D_00BD2828[local_10n->f04].f2B, local_1Ch);
                local_2C = (S_0046E969_m2C *)(func_005BED02((int)func_0046F839) * 32 + (int)&D_00BEDA50[0].f00);
                *(Block8 *)((char *)local_2C + 8) = *(Block8 *)local_1Ch;
            }
        }
        if (local_10n->f02 == 8) {
            func_005C00C8(local_10n->f04);
            func_005BFF63(32, func_005C0035((P_009E5084 *)(local_10n->f04 * 0x1aec + (int)&D_00BD2828[0].f166)), 27);
        }
        if (local_10n->f02 == 20) {
            local_10n->f00 = 0xffff;
        }
        local_10n->f02++;
    }
}

/* @draft 0x0046EE16 ff7 func_0046EE16 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0046EE16(void)
{
    int unused_2Ch[2];
    int local_24i;
    int local_20f;
    S_0046EE16_m1C *local_1Cg;
    P_00A21A58 *local_18e;
    int local_14c;
    int local_10a;
    S_0046EE16_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = (S_0046EE16_mC *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_007E3E58 = func_00688905(0, D_00A45C14);
    local_18e = func_00660AC0(0);
    local_14c = (int)local_18e + 30;
    local_8h = local_Ci->f02;
    if (local_8h < 8) {
        local_24i = 0;
    } else {
        local_8h -= 8;
        if (local_8h < 4) {
            if (D_00A45B1C >= 1) {
                local_Ci->f00 = 0xffff;
                return;
            }
            local_24i = (local_8h << 12) / 4;
        } else {
            local_Ci->f00 = 0xffff;
            return;
        }
    }
    local_Ci->f18->f12 = local_Ci->f08;
    local_Ci->f18->f16 = local_Ci->f0A;
    local_Ci->f18->f1A = local_Ci->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_Ci->f18, (S_00660E0B_8 *)local_18e);
    func_00663133((S_00663133_8 *)local_18e);
    func_006631C7((S_00660E0B_8 *)local_18e);
    func_00662E1F(0, 0, 0);
    D_007E3E62 = local_24i / 2 + 0x800;
    D_00A45B00 = func_005D1B14((S_005D1B14_8 *)&D_007E3E58, D_00BD27D8 + 112, 12, D_00A45B00);
    if (!D_00DB2454) {
        for (local_10a = 0; local_10a < 2; local_10a++) {
            local_1Cg = (S_0046EE16_m1C *)(func_005BEBC0((int)func_0046F19D) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cg->f02 = local_10a;
            local_1Cg->f08 = local_Ci->f08 - local_Ci->f10 * local_10a / 2;
            local_1Cg->f0A = 0;
            local_1Cg->f0C = local_Ci->f0C - local_Ci->f14 * local_10a / 2;
            local_1Cg->f10 = -local_Ci->f10;
            local_1Cg->f12 = 0;
            local_1Cg->f14 = -local_Ci->f14;
            local_1Cg->f06 = rand() % 0x800 + 0x1000;
        }
        if (local_Ci->f02 > 0 && D_00A45B1C >= 1) {
            for (local_10a = 0; local_10a < 6; local_10a++) {
                local_1Cg = (S_0046EE16_m1C *)(func_005BED02((int)func_0046F47E) * 32 + (int)&D_00BEDA50[0].f00);
                local_1Cg->f00 = rand() % 3;
                local_4i = rand() & 0xfff;
                local_1Cg->f08 = local_Ci->f08 - (local_Ci->f10 * local_4i >> 12);
                local_1Cg->f0C = local_Ci->f0C - (local_Ci->f14 * local_4i >> 12);
                local_20f = rand() % 600 - 300;
                local_1Cg->f0A = local_Ci->f0A + local_20f;
                local_1Cg->f02 = abs(local_20f) * 5 / 300;
                local_1Cg->f18 = local_Ci->f18;
            }
        }
        local_Ci->f02++;
        local_Ci->f08 += local_Ci->f10;
        local_Ci->f0A += local_Ci->f12;
        local_Ci->f0C += local_Ci->f14;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws the wave of the effect twice, once on each side of its path.
 * HOW: The side vector is the direction of the flight, scaled down. The model is turned by an
 *      eighth of a circle one way, moved to one side and drawn, then the same the other way.
 *      The frame number goes up by 2 and the slot is freed at 10.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0046F19D ff7 func_0046F19D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0046F19D(void)
{
    int local_2C;
    int local_28h;
    S_00663133_8 *local_24f;
    S_005D2B8F_C *local_20g;
    S_0046F19D_m1C *local_1Ch;
    S_0046F19D_m8 *local_8h;
    P_00A97BB4 *local_4i;

    local_8h = (S_0046F19D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    s16 local_10a[4] = {0, 0, 512};
    s16 local_18b[4] = {0, 0, -512};
    D_007E3E30 = func_00688985(2, D_00A45C14);
    D_007E3E34 = func_00688945(2, D_00A45C14);
    local_20g = (S_005D2B8F_C *)func_00660AC0(0);
    local_24f = (S_00663133_8 *)((int)local_20g + 30);
    local_28h = (int)local_24f + 30;
    local_2C = local_28h + 30;
    local_4i = (P_00A97BB4 *)(local_2C + 16);
    local_1Ch = (S_0046F19D_m1C *)((int)local_4i + 16);
    local_4i->f08 = local_8h->f06;
    local_4i->f04 = local_4i->f08;
    local_4i->f00 = local_4i->f04;
    func_005D2B8F((P_00A76A1C *)((int)local_8h + 16), local_20g);
    local_1Ch->f00 = local_20g->f0C >> 6;
    local_1Ch->f02 = 0;
    local_1Ch->f04 = local_20g->f10 >> 6;
    func_00662598((P_009E5084 *)(int)local_10a, (S_005D2B8F_C *)local_24f);
    func_00661BF4(local_20g, (S_00660E0B_8 *)local_24f);
    local_24f->f12 = local_8h->f08 + local_1Ch->f04;
    local_24f->f16 = local_8h->f0A;
    local_24f->f1A = local_8h->f0C + local_1Ch->f00;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_24f, (S_00660E0B_8 *)local_24f);
    func_005D2C8B((S_005D2C8B_8 *)local_24f);
    func_00662E50((S_005D2B8F_C *)local_24f, local_4i);
    func_00663133(local_24f);
    func_006631C7((S_00660E0B_8 *)local_24f);
    D_007E3E3C = local_8h->f02 / 2;
    D_00A45B00 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3E30, D_00BD27D8 + 112, 12, D_00A45B00);
    func_00662598((P_009E5084 *)(int)local_18b, (S_005D2B8F_C *)local_24f);
    func_00661BF4(local_20g, (S_00660E0B_8 *)local_24f);
    local_24f->f12 = local_8h->f08 - local_1Ch->f04;
    local_24f->f16 = local_8h->f0A;
    local_24f->f1A = local_8h->f0C - local_1Ch->f00;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_24f, (S_00660E0B_8 *)local_24f);
    func_005D2C8B((S_005D2C8B_8 *)local_24f);
    func_00662E50((S_005D2B8F_C *)local_24f, local_4i);
    func_00663133(local_24f);
    func_006631C7((S_00660E0B_8 *)local_24f);
    D_00A45B00 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3E30, D_00BD27D8 + 112, 12, D_00A45B00);
    if (!D_00DB2454) {
        local_8h->f02 += 2;
        if (local_8h->f02 >= 10) {
            local_8h->f00 = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0046F47E ff7 func_0046F47E */
void func_0046F47E(void)
{
    S_00663133_8 *local_8a;
    S_0046F47E_m4 *local_4i;

    local_4i = (S_0046F47E_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_007E3E40 = func_00688985(1, D_00A45C14);
    D_007E3E44 = func_00688945(1, D_00A45C14);
    local_8a = (S_00663133_8 *)func_00660AC0(0);
    func_00662598((P_009E5084 *)D_007E3E50, (S_005D2B8F_C *)local_8a);
    func_00661BF4(local_4i->f18, (S_00660E0B_8 *)local_8a);
    local_8a->f12 = local_4i->f08;
    local_8a->f16 = local_4i->f0A;
    local_8a->f1A = local_4i->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_8a, (S_00660E0B_8 *)local_8a);
    func_00663133(local_8a);
    func_006631C7((S_00660E0B_8 *)local_8a);
    D_007E3E4C = local_4i->f00;
    D_00A45B00 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3E40, D_00BD27D8 + 112, 12, D_00A45B00);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 5) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046F5AD ff7 func_0046F5AD */
void func_0046F5AD(void)
{
    int local_Cb;
    u8 local_8[4];
    S_0046F5AD_m4 *local_4i;

    local_4i = (S_0046F5AD_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_8[2] = local_4i->f02 * -255 / 10 + 255;
    local_8[1] = local_8[2];
    local_8[0] = local_8[1];
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    for (local_Cb = 0; local_Cb < 100; local_Cb++) {
        func_0046F675((S_0046F675_8 *)(local_Cb * 20 + (int)D_00A45330), (S_0046F675_C *)(int)local_8);
    }
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046F675 ff7 func_0046F675 */
void func_0046F675(S_0046F675_8 *arg0, S_0046F675_C *arg1)
{
    int local_1Ck;
    int unused_18b;
    P_00A488B4 *local_14d;
    int local_10c;
    int local_Ch;
    S_0046F675_m8 *local_8g;
    int local_4i;

    local_8g = (S_0046F675_m8 *)func_00666D07();
    local_14d = (P_00A488B4 *)func_00660AC0(0);
    local_14d->f00 = arg0->f04;
    local_14d->f02 = arg0->f06;
    local_14d->f04 = arg0->f08;
    local_1Ck = arg0->f02;
    if (local_1Ck > 3) {
        local_1Ck = 3;
    }
    for (local_10c = 0; local_10c < local_1Ck; local_10c++) {
        local_14d->f00 -= arg0->f0C;
        local_14d->f02 -= arg0->f0E;
        local_14d->f04 -= arg0->f10;
    }
    func_00667651((P_00A9D7E0 *)((int)arg0 + 4), local_14d, local_14d, (int)&local_4i, (int *)(int)&local_Ch);
    if (!(local_Ch & 0x60000)) {
        local_8g->f00 = local_8g->f00 & 0xffffff | 0x4000000;
        local_8g->f07 = 80;
        local_8g->f07 |= 2;
        local_8g->f04 = arg1->f00;
        local_8g->f05 = arg1->f01;
        local_8g->f06 = arg1->f02;
        local_8g->f0C = 0;
        local_8g->f0D = 0;
        local_8g->f0E = 0;
        func_00669EEE((S_00669EEE_m64 *)local_8g);
    }
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 >= 10) {
            arg0->f00 = 0xffff;
        } else {
            arg0->f04 += arg0->f0C;
            arg0->f06 += arg0->f0E;
            arg0->f08 += arg0->f10;
        }
    }
}

/* @draft 0x0046F839 ff7 func_0046F839 */
void func_0046F839(void)
{
    int local_8a;
    S_0046F839_m4 *local_4i;

    local_4i = (S_0046F839_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 2)) {
            local_8a = func_005BED02((int)func_0046F8CD) * 32 + (int)&D_00BEDA50[0].f00;
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        local_4i->f02++;
        if (local_4i->f02 >= 6) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046F8CD ff7 func_0046F8CD */
void func_0046F8CD(void)
{
    S_0046F8CD_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_0046F8CD_mC *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_007E3E68 = func_00688985(3, D_00A45C14);
    D_007E3E6C = func_00688945(3, D_00A45C14);
    local_4i = (local_Cb->f02 << 14) / 8;
    local_8 = local_Cb->f02;
    if (local_8 < 0) {
        D_007E3E72 = 128;
        D_007E3E71 = D_007E3E72;
        D_007E3E70 = D_007E3E71;
    } else {
        local_8 = local_8;
        if (local_8 < 8) {
            D_007E3E72 = local_8 * -128 / 8 + 128;
            D_007E3E71 = D_007E3E72;
            D_007E3E70 = D_007E3E71;
        } else {
            local_Cb->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_Cb + 8), local_4i, 0);
    D_00A45B00 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3E68, D_00BD27D8 + 112, 12, D_00A45B00);
    if (!D_00DB2454) {
        local_Cb->f02++;
    }
}

/* @draft 0x0046F9F9 ff7 func_0046F9F9 */
void func_0046F9F9(void)
{
    int local_Cb;
    u8 local_8[4];
    S_0046F9F9_m4 *local_4i;

    local_4i = (S_0046F9F9_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_8[2] = local_4i->f02 * -128 / 15 + 128;
    local_8[1] = local_8[2];
    local_8[0] = local_8[1];
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    for (local_Cb = 0; local_Cb < 50; local_Cb++) {
        func_0046FAB9((S_0046FAB9_8 *)(local_Cb * 20 + (int)D_00A45330), (S_0046FAB9_C *)(int)local_8);
    }
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046FAB9 ff7 func_0046FAB9 */
void func_0046FAB9(S_0046FAB9_8 *arg0, S_0046FAB9_C *arg1)
{
    D_007E3E78 = func_00688985(3, D_00A45C14);
    D_007E3E7C = func_00688945(3, D_00A45C14);
    D_007E3E84 = arg0->f00;
    D_007E3E80 = arg1->f00;
    D_007E3E81 = arg1->f01;
    D_007E3E82 = arg1->f02;
    func_005D2AB4((P_009E5084 *)((int)arg0 + 4), arg0->f02, 0);
    D_00A45B00 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3E78, D_00BD27D8 + 112, 12, D_00A45B00);
    if (!D_00DB2454) {
        arg0->f04 += arg0->f0C;
        arg0->f06 += arg0->f0E;
        arg0->f08 += arg0->f10;
        arg0->f0C -= arg0->f0C >> 2;
        arg0->f0E -= arg0->f0E >> 2;
        arg0->f10 -= arg0->f10 >> 2;
    }
}

/* @draft 0x0046FBF4 ff7 func_0046FBF4 */
void func_0046FBF4(int arg0, int arg1)
{
    int unused_Cp[3];

    if (arg0 & 1 << arg1) {
        D_00A45C20 = 1;
    } else {
        D_00A45B1C = 0;
        D_00A45B08 = (S_005D2B8F_C *)D_00A45B20;
        func_005BFCAE(D_00A45B04 = arg0, D_00A45C18, 0, (int)func_0046FC81);
        func_005BFF63(32, func_005C0035((P_009E5084 *)(D_00A45C18 * 0x1aec + (int)&D_00BD2828[0].f166)), 419);
    }
}

/* @draft 0x0046FC81 ff7 func_0046FC81 */
void func_0046FC81(u8 arg0)
{
    S_0046FC81_m4 *local_4i;

    local_4i = (S_0046FC81_m4 *)(func_005BED02((int)func_0046FCB9) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i->f04 = arg0;
    local_4i->f05 = D_00A45C18;
}

/* @draft 0x0046FCB9 ff7 func_0046FCB9 */
void func_0046FCB9(void)
{
    S_0046FCB9_m2C *local_2C;
    int local_28i;
    int local_24g;
    int unused_20o;
    P_00A21A58 *local_1Ce;
    s16 local_18p[2];
    s16 local_14n;
    S_0046FCB9_m10 *local_10l;
    int unused_Cp[3];

    local_10l = (S_0046FCB9_m10 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_1Ce = func_00660AC0(0);
    local_24g = (int)local_1Ce + 8;
    local_28i = local_24g + 8;
    if (D_00DB2454) {
    } else {
        if (!local_10l->f02) {
            local_2C = (S_0046FCB9_m2C *)(func_005BED02((int)func_0046EE16) * 32 + (int)&D_00BEDA50[0].f00);
            *(Block8 *)((char *)local_2C + 8) = *(Block8 *)&D_00A45328;
            func_005D2D70(local_10l->f04, D_00BD2828[local_10l->f04].f2B, (P_00BADF18 *)&D_00A45B10);
            local_2C->f10 = (D_00A45B10 - local_2C->f08) / 8;
            local_2C->f12 = (D_00A45B12 - local_2C->f0A) / 8;
            local_2C->f14 = (D_00A45B14 - local_2C->f0C) / 8;
            local_18p[0] = -local_2C->f10;
            local_18p[1] = -local_2C->f12;
            local_14n = -local_2C->f14;
            func_005D2B8F((P_00A76A1C *)(int)local_18p, D_00A45B08);
            local_2C->f18 = D_00A45B08;
            *(int *)&D_00A45B08 += 30;
        }
        if (local_10l->f02 == 8) {
            func_005C00C8(local_10l->f04);
        }
        if (local_10l->f02 == 20) {
            D_00A45C20 = 1;
            local_10l->f00 = 0xffff;
        }
        local_10l->f02++;
    }
}

#include "game.h"

/* @draft 0x005B3160 ff7 func_005B3160 */
void func_005B3160(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD1B14) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008F2410;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/BARSAC", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD1B14, local_18e);
    }
}

/* @draft 0x005B31F0 ff7 func_005B31F0 */
void func_005B31F0(int arg0, int arg1)
{
    int local_4i;

    func_005B3160();
    local_4i = func_005BFDEF(arg0) <= 3 ? 0 : 8;
    func_005BFCAE(arg0, arg1, local_4i, (int)func_005B3234);
}

/* @draft 0x005B3234 ff7 func_005B3234 */
void func_005B3234(int arg0, s16 arg1)
{
    S_005B3234_m8 *local_8a;
    int unused_4m;

    local_8a = (S_005B3234_m8 *)(func_005BEBC0((int)func_005B32C4) * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f04 = arg0;
    local_8a->f06 = arg1;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 8));
    func_005C00C8(arg0);
    func_005BFF63(32, func_005C0035((P_009E5084 *)(arg0 * 0x1aec + (int)&D_00BD2828[0].f166)), 66);
}

/* @draft 0x005B32C4 ff7 func_005B32C4 */
void func_005B32C4(void)
{
    S_005B32C4_m10 *local_10i;
    int local_Cd;
    S_005B32C4_m8 *local_8e;
    int local_4i;

    local_8e = (S_005B32C4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8e->f02) {
            local_10i = (S_005B32C4_m10 *)(func_005BEBC0((int)func_005B34B9) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 8) = *(Block8 *)((char *)local_8e + 8);
            local_10i->f0A = 0;
        }
        if (!local_8e->f02) {
            local_10i = (S_005B32C4_m10 *)(func_005BEBC0((int)func_005B3679) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 8) = *(Block8 *)((char *)local_8e + 8);
            local_10i->f18 = -D_00BD2828[local_8e->f04].f12;
        }
        if (local_8e->f02 >= 0 && local_8e->f02 < 8) {
            for (local_Cd = 0; local_Cd < 3; local_Cd++) {
                local_10i = (S_005B32C4_m10 *)(func_005BEBC0((int)func_005B37A7) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10i + 8) = *(Block8 *)((char *)local_8e + 8);
                local_10i->f0A = 0;
                local_4i = rand() & 0xfff;
                local_10i->f08 += func_00661FF8(local_4i) * 250 >> 12;
                local_10i->f0C += func_00661FBD(local_4i) * 250 >> 12;
                local_10i->f10 = func_00661FF8(local_4i) * 70 >> 12;
                local_10i->f14 = func_00661FBD(local_4i) * 70 >> 12;
                local_10i->f12 = 0;
            }
        }
        if (local_8e->f02 == 8) {
            local_8e->f00 = 0xffff;
        }
        local_8e->f02++;
    }
}

/* @draft 0x005B34B9 ff7 func_005B34B9 */
void func_005B34B9(void)
{
    int unused_68c[8];
    int local_48h[4];
    int local_38e[2];
    int local_30d[2];
    int local_28e;
    S_005B34B9_m24 *local_24c;
    int local_20a;
    int local_1Ca;
    int local_18l;
    int unused_14g[5];

    local_24c = (S_005B34B9_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F2450 = func_00688905(0, D_00BD1B14);
    local_28e = local_24c->f02 & 3;
    D_008F2458 = (local_28e & 1) * 128;
    D_008F245C = (local_28e & 2) >> 1 | 0x20;
    D_00BD1B1A = local_24c->f02 * 80 & 0xfff;
    if (local_24c->f02 < 0) {
        local_18l = (local_24c->f02 << 12) / 0;
        local_1Ca = local_18l;
        local_20a = local_1Ca;
    } else {
        local_18l = 0x1000;
        local_1Ca = local_18l;
        local_20a = local_1Ca;
    }
    if (local_24c->f02 < 12) {
        D_008F245A = 128;
    } else {
        D_008F245A = 128 - (local_24c->f02 - 12) * 128 / 10;
    }
    func_00662E1F(0, 0, 0);
    func_00662598((P_009E5084 *)D_00BD1B18, (S_005D2B8F_C *)(int)local_48h);
    func_00662E50((S_005D2B8F_C *)(int)local_48h, (P_00A97BB4 *)(int)&local_20a);
    *(int *)((char *)local_38e + 2) = local_24c->f08;
    *(int *)((char *)local_38e + 6) = local_24c->f0A;
    *(int *)((char *)local_30d + 2) = local_24c->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48h, (S_00660E0B_8 *)(int)local_48h);
    func_00663133((S_00663133_8 *)(int)local_48h);
    func_006631C7((S_00660E0B_8 *)(int)local_48h);
    D_00BD1B10 = func_005D1B14((S_005D1B14_8 *)&D_008F2450, D_00BD27D8 + 112, 12, D_00BD1B10);
    if (!D_00DB2454) {
        local_24c->f02++;
        if (local_24c->f02 >= 22) {
            local_24c->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B3679 ff7 func_005B3679 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005B3679(void)
{
    P_00824EA0 *local_14i;
    P_00824EA0 *local_10d;
    u8 local_Cf[4];
    s16 local_8f;
    S_005B3679_m4 *local_4i;

    local_4i = (S_005B3679_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = 0;
    local_10d = 0;
    local_Cf[0] = 128;
    local_Cf[1] = 128;
    local_Cf[2] = 128;
    local_Cf[3] = 46;
    memset((char *)(int)&local_8f, 0, 4);
    local_14i = func_00688985(1, D_00BD1B14);
    local_10d = func_00688945(1, D_00BD1B14);
    local_8f = local_4i->f02 & 3;
    if (local_4i->f02 < 12) {
        local_Cf[2] = 128;
        local_Cf[1] = local_Cf[2];
        local_Cf[0] = local_Cf[1];
    } else {
        local_Cf[2] = 128 - (local_4i->f02 - 12) * 128 / 5;
        local_Cf[1] = local_Cf[2];
        local_Cf[0] = local_Cf[1];
    }
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0x2500, local_4i->f18);
    D_00BD1B10 = func_005D1F6B((S_005D1F6B_8 *)(int)&local_14i, D_00BD27D8 + 112, 12, D_00BD1B10);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 17) {
            local_4i->f00 = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005B37A7 ff7 func_005B37A7 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005B37A7(void)
{
    P_00824EA0 *local_14i;
    P_00824EA0 *local_10d;
    u8 local_Cf[4];
    s16 local_8f;
    S_005B37A7_m4 *local_4i;

    local_4i = (S_005B37A7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = 0;
    local_10d = 0;
    local_Cf[0] = 128;
    local_Cf[1] = 128;
    local_Cf[2] = 128;
    local_Cf[3] = 46;
    memset((char *)(int)&local_8f, 0, 4);
    local_14i = func_00688985(2, D_00BD1B14);
    local_10d = func_00688945(2, D_00BD1B14);
    local_8f = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0x1500, 0);
    D_00BD1B10 = func_005D1F6B((S_005D1F6B_8 *)(int)&local_14i, D_00BD27D8 + 112, 12, D_00BD1B10);
    if (!D_00DB2454) {
        local_4i->f08 += local_4i->f10;
        local_4i->f0A += local_4i->f12;
        local_4i->f0C += local_4i->f14;
        local_4i->f12 -= 8;
        local_4i->f02++;
        if (local_4i->f02 >= 14) {
            local_4i->f00 = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

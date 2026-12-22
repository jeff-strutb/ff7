#include "game.h"

/* @draft 0x00528170 ff7 func_00528170 */
void func_00528170(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4F484) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_00894A80;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/DENGEKI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4F484, local_18e);
    }
}

/* @draft 0x00528200 ff7 func_00528200 */
void func_00528200(s16 arg0, s16 arg1)
{
    S_00528200_m4 *local_4i;

    func_00528170();
    local_4i = (S_00528200_m4 *)(func_005BEBC0((int)func_0052823E) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
}

/* @draft 0x0052823E ff7 func_0052823E */
void func_0052823E(void)
{
    S_0052823E_m8 *local_8a;
    S_0052823E_m4 *local_4i;

    local_4i = (S_0052823E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = (S_0052823E_m8 *)(func_005BEBC0((int)func_00528D9A) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_4i->f06, D_00BD2828[local_4i->f06].f33, (P_00BADF18 *)((int)local_8a + 8));
            local_8a->f18 = -D_00BD2828[local_4i->f06].f12;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_8a + 8)), 319);
        }
        if (local_4i->f02 == 15) {
            func_005BFCAE(local_4i->f04, local_4i->f06, 0, (int)func_00528343);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x00528343 ff7 func_00528343 */
void func_00528343(s16 arg0, s16 arg1)
{
    S_00528343_m4 *local_4i;

    local_4i = (S_00528343_m4 *)(func_005BEBC0((int)func_0052837C) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
}

/* @draft 0x0052837C ff7 func_0052837C */
void func_0052837C(void)
{
    S_0052837C_m10 *local_10i;
    S_0052837C_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_0052837C_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cd->f02) {
            local_10i = (S_0052837C_m10 *)(func_005BEBC0((int)func_005286DE) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cd->f06, D_00BD2828[local_Cd->f06].f33, (P_00BADF18 *)((int)local_10i + 8));
            func_005D2D70(local_Cd->f04, D_00BD2828[local_Cd->f04].f2B, (P_00BADF18 *)(int)local_8e);
            local_10i->f10 = (local_8e[0] - local_10i->f08) / 8;
            local_10i->f12 = (local_8e[1] - local_10i->f0A) / 8;
            local_10i->f14 = (local_4i - local_10i->f0C) / 8;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_10i + 8)), 80);
        }
        if (local_Cd->f02 == 8) {
            local_10i = (S_0052837C_m10 *)(func_005BEBC0((int)func_0052886B) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cd->f04, D_00BD2828[local_Cd->f04].f2B, (P_00BADF18 *)((int)local_10i + 8));
            local_10i->f18 = -D_00BD2828[local_Cd->f04].f12;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_10i + 8)), 75);
        }
        if (local_Cd->f02 == 8) {
            func_005D2D70(local_Cd->f04, D_00BD2828[local_Cd->f04].f2B, (P_00BADF18 *)(int)local_8e);
            local_10i = (S_0052837C_m10 *)(func_005BEBC0((int)func_00528997) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 8) = *(Block8 *)local_8e;
            local_10i->f18 = -D_00BD2828[local_Cd->f04].f12;
            local_10i->f14 = 0;
            local_10i->f12 = 0;
            local_10i->f10 = 0;
            local_10i = (S_0052837C_m10 *)(func_005BEBC0((int)func_00528997) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 8) = *(Block8 *)local_8e;
            local_10i->f18 = -D_00BD2828[local_Cd->f04].f12;
            local_10i->f10 = 0;
            local_10i->f12 = 0x400;
            local_10i->f14 = 0;
        }
        if (local_Cd->f02 == 8) {
            local_10i = (S_0052837C_m10 *)(func_005BEBC0((int)func_00528BD4) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cd->f04, D_00BD2828[local_Cd->f04].f2B, (P_00BADF18 *)((int)local_10i + 8));
            local_10i->f18 = -D_00BD2828[local_Cd->f04].f12;
        }
        if (local_Cd->f02 == 8) {
            func_005C00C8(local_Cd->f04);
        }
        if (local_Cd->f02 >= 8) {
            local_Cd->f00 = 0xffff;
        }
        local_Cd->f02++;
    }
}

/* @draft 0x005286DE ff7 func_005286DE */
void func_005286DE(void)
{
    int local_8a;
    S_005286DE_m4 *local_4i;

    local_4i = (S_005286DE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f08 += local_4i->f10;
        local_4i->f0A += local_4i->f12;
        local_4i->f0C += local_4i->f14;
        local_8a = func_005BEBC0((int)func_0052879E) * 32 + (int)&D_00BECDC8[0].f00;
        *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        local_4i->f02++;
        if (local_4i->f02 >= 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052879E ff7 func_0052879E */
void func_0052879E(void)
{
    S_00663133_8 *local_8a;
    S_0052879E_m4 *local_4i;

    local_4i = (S_0052879E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894AE8 = func_00688985(0, D_00B4F484);
    D_00894AEC = func_00688945(0, D_00B4F484);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0xd00, 0);
    if (local_8a->f1A > 0) {
        D_00894AF4 = local_4i->f02;
        D_00B4F480 = func_005D1F6B((S_005D1F6B_8 *)&D_00894AE8, D_00BD27D8 + 112, 12, D_00B4F480);
    }
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 5) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052886B ff7 func_0052886B */
void func_0052886B(void)
{
    S_00663133_8 *local_10i;
    S_0052886B_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_0052886B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894B08 = func_00688945(4, D_00B4F484);
    local_4i = local_Cd->f02 * -0x3000 / 40 + 0x3000;
    local_8e = local_Cd->f02;
    if (local_8e < 20) {
        D_00894B02 = local_8e * 128 / 20;
        D_00894B01 = D_00894B02;
        D_00894B00 = D_00894B01;
    } else {
        local_8e -= 20;
        if (local_8e < 20) {
            D_00894B02 = 128;
            D_00894B01 = D_00894B02;
            D_00894B00 = D_00894B01;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    local_10i = func_005D2AB4((P_009E5084 *)((int)local_Cd + 8), local_4i, local_Cd->f18);
    if (local_10i->f1A > 0) {
        D_00B4F480 = func_005D2532((S_005D2532_8 *)D_00894AF8, D_00BD27D8 + 112, 12, D_00B4F480);
    }
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x00528997 ff7 func_00528997 */
void func_00528997(void)
{
    int local_34h[8];
    int local_14g;
    S_00528997_m10 *local_10e;
    s16 local_Cg[2];
    s16 local_8g;
    int local_4i;

    local_10e = (S_00528997_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894B20 = func_00688945(4, D_00B4F484);
    local_4i = local_10e->f02;
    if (local_4i < 5) {
        D_00894B1A = local_4i * 128 / 5;
        D_00894B19 = D_00894B1A;
        D_00894B18 = D_00894B19;
    } else {
        local_4i -= 5;
        if (local_4i < 15) {
            D_00894B1A = 128;
            D_00894B19 = D_00894B1A;
            D_00894B18 = D_00894B19;
        } else {
            local_4i -= 15;
            if (local_4i < 5) {
                D_00894B1A = local_4i * -128 / 5 + 128;
                D_00894B19 = D_00894B1A;
                D_00894B18 = D_00894B19;
            } else {
                local_10e->f00 = 0xffff;
                return;
            }
        }
    }
    for (local_14g = 0; local_14g < 16; local_14g++) {
        local_Cg[0] = func_00661FF8((local_14g << 12) / 16) * 500 >> 12;
        local_Cg[1] = func_00661FBD((local_14g << 12) / 16) * 500 >> 12;
        local_8g = 0;
        func_00662598((P_009E5084 *)((int)local_10e + 16), (S_005D2B8F_C *)(int)local_34h);
        func_006617FF((S_005D2B8F_C *)(int)local_34h, (P_009E5084 *)(int)local_Cg, (P_00BADF18 *)(int)local_Cg);
        local_Cg[0] += local_10e->f08;
        local_Cg[1] += local_10e->f0A;
        local_8g += local_10e->f0C;
        func_005D2AB4((P_009E5084 *)(int)local_Cg, 0x600, local_10e->f18);
        D_00B4F480 = func_005D2532((S_005D2532_8 *)D_00894B10, D_00BD27D8 + 112, 12, D_00B4F480);
    }
    if (!D_00DB2454) {
        local_10e->f10 += 80;
        local_10e->f12 += 64;
        local_10e->f14 += 80;
        local_10e->f02++;
    }
}

/* @draft 0x00528BD4 ff7 func_00528BD4 */
void func_00528BD4(void)
{
    S_00528BD4_m8 *local_8a;
    int local_4i;

    local_8a = (S_00528BD4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8a->f02;
    if (local_4i < 5) {
        D_00894B32 = local_4i * 128 / 5;
        D_00894B31 = D_00894B32;
        D_00894B30 = D_00894B31;
    } else {
        local_4i -= 5;
        if (local_4i < 35) {
            D_00894B32 = 128;
            D_00894B31 = D_00894B32;
            D_00894B30 = D_00894B31;
        } else {
            local_4i -= 35;
            if (local_4i < 5) {
                D_00894B32 = local_4i * -128 / 5 + 128;
                D_00894B31 = D_00894B32;
                D_00894B30 = D_00894B31;
            } else {
                local_8a->f00 = 0xffff;
                return;
            }
        }
    }
    D_00894B34 = local_8a->f02 % 12;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), 0x2000, local_8a->f18);
    D_00894B28 = func_00688985(1, D_00B4F484);
    D_00894B2C = func_00688945(1, D_00B4F484);
    if (D_00894B28) {
        D_00894B28->f20 = func_00688945(1, D_00B4F484);
        *(int *)((char *)D_00894B28 + 36) = (int)func_00688945(2, D_00B4F484);
        *(int *)((char *)D_00894B28 + 40) = (int)func_00688945(3, D_00B4F484);
    }
    D_00B4F480 = func_005D1F6B((S_005D1F6B_8 *)&D_00894B28, D_00BD27D8 + 112, 12, D_00B4F480);
    if (!D_00DB2454) {
        local_8a->f02++;
    }
}

/* @draft 0x00528D9A ff7 func_00528D9A */
void func_00528D9A(void)
{
    S_00528D9A_m8 *local_8a;
    int local_4i;

    local_8a = (S_00528D9A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8a->f02;
    if (local_4i < 5) {
        D_00894B42 = local_4i * 128 / 5;
        D_00894B41 = D_00894B42;
        D_00894B40 = D_00894B41;
    } else {
        local_4i -= 5;
        if (local_4i < 10) {
            D_00894B42 = 128;
            D_00894B41 = D_00894B42;
            D_00894B40 = D_00894B41;
        } else {
            local_4i -= 10;
            if (local_4i < 5) {
                D_00894B42 = local_4i * -128 / 5 + 128;
                D_00894B41 = D_00894B42;
                D_00894B40 = D_00894B41;
            } else {
                local_8a->f00 = 0xffff;
                return;
            }
        }
    }
    D_00894B44 = local_8a->f02 % 12;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), 0x1000, local_8a->f18);
    D_00894B38 = func_00688985(1, D_00B4F484);
    D_00894B3C = func_00688945(1, D_00B4F484);
    if (D_00894B38) {
        D_00894B38->f20 = func_00688945(1, D_00B4F484);
        *(int *)((char *)D_00894B38 + 36) = (int)func_00688945(2, D_00B4F484);
        *(int *)((char *)D_00894B38 + 40) = (int)func_00688945(3, D_00B4F484);
    }
    D_00B4F480 = func_005D1F6B((S_005D1F6B_8 *)&D_00894B38, D_00BD27D8 + 112, 12, D_00B4F480);
    if (!D_00DB2454) {
        local_8a->f02++;
    }
}

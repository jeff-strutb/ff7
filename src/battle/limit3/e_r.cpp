#include "game.h"

/* @draft 0x004C67D0 ff7 func_004C67D0 */
void func_004C67D0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AF8008) {
        local_E4o = 11;
        local_4i = (S_00428FFC_mC *)D_008228E8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit3/e_r", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AF8008, local_18e);
    }
}

/* @draft 0x004C6860 ff7 func_004C6860 */
int func_004C6860(int arg0, int arg1)
{
    func_004C67D0();
    func_004C687C(arg0, arg1);
    return 0;
}

/* @draft 0x004C687C ff7 func_004C687C */
void func_004C687C(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_004C68BD);
    D_00AF7FE0 = arg0;
    D_00AF7FF0 = arg1;
}

/* @draft 0x004C68BD ff7 func_004C68BD */
void func_004C68BD(void)
{
    S_004C68BD_m8 *local_8a;
    int unused_4m;

    local_8a = (S_004C68BD_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_004C68BD_m8 *)(func_005BEBC0((int)func_004C6918) * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f14 = 0;
    local_8a->f16 = 0;
    local_8a->f1A = 0;
}

/* @draft 0x004C6918 ff7 func_004C6918 */
void func_004C6918(void)
{
    S_004C6918_m20 *local_20k;
    S_004C6918_m1C *local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int unused_Cl;
    S_004FAA1C_m14 *local_8g;
    u8 local_4i;

    local_20k = (S_004C6918_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_20k->f02 < 1) {
        local_4i = 0;
    } else if (local_20k->f02 < 17) {
        local_4i = local_20k->f02 * 3;
    } else if (local_20k->f02 >= 119) {
        local_4i = 48 - (local_20k->f02 - 119) * 3;
    } else {
        local_4i = 48;
    }
    D_00BEC990 = func_005BD3A6(local_4i, 0, 0);
    if (D_00DB2454) {
    } else {
        if (!local_20k->f02) {
            *(Block8 *)&D_00AF50F0 = *(Block8 *)((char *)D_00BD2828 + D_00AF7FF0 * 6892 + 358);
            *(int *)&D_00AF8000 = D_00AF50F0;
            *(int *)&D_00AF8004 = D_00AF50F4;
            *(Block8 *)D_00AF50F8 = *(Block8 *)((char *)D_00BD2828 + D_00AF7FF0 * 6892 + 350);
            local_20k->f18 = func_004C800E(local_20k->f1A);
            D_00BD2828[D_00AF7FF0].f160 = D_00AF7FFE;
        } else if (local_20k->f02 >= 15 && local_20k->f02 < 21) {
            if (local_20k->f02 == 15) {
                local_18g = D_00AF7FF8 - D_00AF8000;
                local_14e = 0;
                local_10c = D_00AF7FFC - D_00AF8004;
                func_00663370((P_00A21A58 *)(int)&local_18g, (P_00A21A58 *)(int)&local_18g);
                D_00AF7FE8 = local_18g * 50 >> 12;
                D_00AF7FEC = local_10c * 50 >> 12;
            }
            D_00AF8000 += D_00AF7FE8;
            D_00AF8004 += D_00AF7FEC;
        } else if (local_20k->f02 >= 21 && local_20k->f02 < 24) {
            if (local_20k->f02 == 21) {
                D_00AF7FE8 = (D_00AF7FF8 - D_00AF8000) / 3;
                D_00AF7FEC = (D_00AF7FFC - D_00AF8004) / 3;
            }
            D_00AF8000 += D_00AF7FE8;
            D_00AF8004 += D_00AF7FEC;
        } else if (local_20k->f02 >= 114 && local_20k->f02 < 122) {
            if (local_20k->f02 == 114) {
                D_00AF7FE8 = (*(s16 *)&D_00AF50F0 - D_00AF8000) / 8;
                D_00AF7FEC = (*(s16 *)&D_00AF50F4 - D_00AF8004) / 8;
            }
            D_00AF8000 += D_00AF7FE8;
            D_00AF8004 += D_00AF7FEC;
        } else if (local_20k->f02 >= 122 && local_20k->f02 < 126) {
            *(int *)&D_00AF8000 = D_00AF50F0;
            *(int *)&D_00AF8004 = D_00AF50F4;
        }
        if (local_20k->f02 == D_00822A28[local_20k->f1A] && local_20k->f1A < 5) {
            local_20k->f18 = func_004C7F0F(local_20k->f1A);
            D_00AF8000 = D_00AF7FF8;
            D_00AF8004 = D_00AF7FFC;
            D_00BD2828[D_00AF7FF0].f160 = D_00AF7FFE;
        }
        if (local_20k->f02 == D_00822A40[local_20k->f1A] && local_20k->f1A < 5) {
            local_8g = func_005BFA10(10);
            local_8g->f00 = local_20k->f18;
            local_8g->f10 = local_20k->f1A;
            local_1Cl = (S_004C6918_m1C *)(func_005BEBC0((int)func_004C6EB2) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(D_00AF7FF0, D_00BD2828[D_00AF7FF0].f35, (P_00BADF18 *)((int)local_1Cl + 4));
            local_1Cl->f18 = local_20k->f1A;
            local_1Cl->f1A = D_00BE40F0[local_20k->f1A].f00;
            local_20k->f1A++;
        }
        if (local_20k->f02 == D_00822A58[local_20k->f14]) {
            func_005BE400(D_00AF7FF0);
            local_20k->f14++;
        }
        if (local_20k->f02 == D_00822A80[local_20k->f16]) {
            func_005D2D70(D_00AF7FF0, D_00BD2828[D_00AF7FF0].f35, (P_00BADF18 *)((int)local_20k + 4));
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_20k + 4)), D_00822AA0[local_20k->f16]);
            local_20k->f16++;
        }
        *(Block8 *)((char *)D_00BD2828 + D_00AF7FF0 * 6892 + 358) = *(Block8 *)&D_00AF8000;
        if (local_20k->f02 >= 135) {
            *(Block8 *)((char *)D_00BD2828 + D_00AF7FF0 * 6892 + 358) = *(Block8 *)&D_00AF50F0;
            local_20k->f00 = 0xffff;
        }
        local_20k->f02++;
    }
}

/* @draft 0x004C6EB2 ff7 func_004C6EB2 */
void func_004C6EB2(void)
{
    S_004C6EB2_m20 *local_20k;
    S_004C6EB2_m1C *local_1Cl;
    S_004C6EB2_m18 *local_18g;
    S_004C6EB2_m14 *local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_1Cl = (S_004C6EB2_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_1Cl->f02) {
            local_18g = (S_004C6EB2_m18 *)(func_005BEBC0((int)func_004C737B) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18g + 4) = *(Block8 *)((char *)local_1Cl + 4);
            local_18g->f18 = local_1Cl->f18;
            if (!local_1Cl->f18) {
                local_18g->f1A = 0xffff;
            } else {
                local_18g->f1A = local_1Cl->f1A;
            }
        }
        if (local_1Cl->f1A < 0) {
            local_1Cl->f00 = 0xffff;
        } else {
            if (local_1Cl->f02 == 1 && local_1Cl->f18 >= 2) {
                for (local_4i = 0; local_4i < 12; local_4i++) {
                    local_20k = (S_004C6EB2_m20 *)(func_005BEBC0((int)func_004C7917) * 32 + (int)&D_00BECDC8[0].f00);
                    *(Block8 *)((char *)local_20k + 4) = *(Block8 *)((char *)local_1Cl + 4);
                    local_20k->f0A = rand() % 280 + 68;
                    local_20k->f0C = rand() % 0x1000 - 0x800;
                    local_20k->f10 = rand() % 0x1000 - 0x800;
                    local_20k->f14 = rand() % 0x1000 - 0x800;
                    func_00663370((P_00A21A58 *)((int)local_20k + 12), (P_00A21A58 *)((int)local_20k + 12));
                    local_8g = 0x2580;
                    local_Ch = rand() % 0x600 + 0xa00;
                    local_20k->f1C = local_8g * local_Ch >> 12;
                    local_20k->f1E = local_20k->f1C;
                }
            }
            if (!local_1Cl->f02 && local_1Cl->f18 >= 3) {
                local_18g = (S_004C6EB2_m18 *)(func_005BEBC0((int)func_004C7B18) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18g + 4) = *(Block8 *)((char *)local_1Cl + 4);
                local_18g->f06 = 0;
                local_18g->f0C = rand() % 0x1000;
                local_18g->f0E = rand() % 220 + 240;
                local_18g->f10 = ((local_1Cl->f18 - 2) * 200 + 0x514 << 12) / 1000;
                local_18g->f12 = local_18g->f10 / 7;
            }
            if (!local_1Cl->f02 && local_1Cl->f18 >= 3) {
                local_10c = local_1Cl->f18 * 16 + 200;
                for (local_4i = 0; local_4i < local_1Cl->f18 + 8; local_4i++) {
                    local_14e = (S_004C6EB2_m14 *)(func_005BEBC0((int)func_004C7CEA) * 32 + (int)&D_00BECDC8[0].f00);
                    local_14e->f04 = local_1Cl->f04 + rand() % 0x708 + (-900);
                    local_14e->f06 = -(rand() % 780 + (local_1Cl->f18 - 2) * 30 + 70);
                    local_14e->f08 = local_1Cl->f08 + rand() % 0x708 + (-900);
                    local_14e->f0E = -(rand() % 98 + (local_1Cl->f18 - 2) * 10 + 16);
                    local_14e->f18 = rand() % 0x1000;
                    local_14e->f14 = local_14e->f18;
                    local_14e->f16 = rand() % 72 + 96;
                    local_14e->f1A = rand() % 128 + 74;
                    local_8g = (local_10c << 12) / 600;
                    local_Ch = rand() % 0xa00 + 0x500;
                    local_14e->f1C = local_8g * local_Ch >> 12;
                    local_14e->f1E = rand() % 4;
                }
            }
            if (local_1Cl->f02 >= 0 && (local_1Cl->f02 <= 2 && local_1Cl->f18 >= 3)) {
                D_00BEE208 = (local_1Cl->f02 + 1 & 1) * 140;
            }
            if (local_1Cl->f02 >= 3) {
                D_00BEE208 = 0;
                local_1Cl->f00 = 0xffff;
            }
            local_1Cl->f02++;
        }
    }
}

/* @draft 0x004C737B ff7 func_004C737B */
void func_004C737B(void)
{
    S_004C737B_m24 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int unused_10l;
    S_004C737B_mC *local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_004C737B_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ci = (S_004C737B_mC *)(local_24k->f18 * 0x960 + (int)D_00AF5100);
    D_00822A08 = func_00688985(1, D_00AF8008);
    D_00822A0C = func_00688945(1, D_00AF8008);
    for (local_8h = 0; local_8h < 100; local_8h++) {
        if (local_Ci[local_8h].f00) {
            D_00822A12 = 128 - local_Ci[local_8h].f02 * 8;
            D_00822A11 = D_00822A12;
            D_00822A10 = D_00822A11;
            func_005D2AB4((P_009E5084 *)((int)local_Ci + local_8h * 24 + 4), local_Ci[local_8h].f16, -(local_Ci[local_8h].f16 >> 3));
            D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00822A08, D_00BD27D8 + 112, 12, D_00C10118);
            if (!D_00DB2454) {
                local_Ci[local_8h].f04 += local_Ci[local_8h].f0C;
                local_Ci[local_8h].f06 += local_Ci[local_8h].f0E;
                local_Ci[local_8h].f08 += local_Ci[local_8h].f10;
                local_Ci[local_8h].f0E += local_Ci[local_8h].f12;
                local_Ci[local_8h].f12 += local_Ci[local_8h].f12 >> 4;
                local_Ci[local_8h].f16 -= 64;
                if (local_Ci[local_8h].f06 > 0 || local_Ci[local_8h].f02 >= 15) {
                    local_Ci[local_8h].f00 = 0;
                }
                local_Ci[local_8h].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= 20) {
            local_24k->f00 = 0xffff;
        }
        if (local_24k->f02 < 2) {
            local_18e = 0x1800;
            for (local_8h = 0; local_8h < 12; local_8h++) {
                for (local_14b = 0; local_14b < 100 && local_Ci[local_14b].f00; local_14b++) {
                }
                if (local_14b >= 100) {
                    break;
                }
                local_Ci[local_14b].f00 = 1;
                local_Ci[local_14b].f02 = 0;
                local_Ci[local_14b].f04 = local_24k->f04 + rand() % 200 + (-100);
                local_Ci[local_14b].f06 = local_24k->f06 + rand() % 200 + (-100);
                local_Ci[local_14b].f08 = local_24k->f08 + rand() % 200 + (-100);
                if (local_24k->f1A > 0) {
                    local_1Cj = rand() % 0x1000;
                    local_20i = rand() % 190 + 140;
                    local_Ci[local_14b].f0C = -(func_00661FF8(local_1Cj) * local_20i >> 12);
                    local_Ci[local_14b].f0E = -(rand() % 270 + 120);
                    local_Ci[local_14b].f10 = func_00661FBD(local_1Cj) * local_20i >> 12;
                    local_Ci[local_14b].f12 = rand() % 20 + 16;
                    local_1Cj = rand() % 0x900 + 0x600 - local_24k->f02 * 512;
                    local_Ci[local_14b].f16 = local_18e * local_1Cj >> 12;
                } else {
                    local_1Cj = rand() % 0x1000;
                    local_20i = rand() % 90 + 70;
                    local_Ci[local_14b].f0C = -(func_00661FF8(local_1Cj) * local_20i >> 12);
                    local_Ci[local_14b].f0E = -(rand() % 140 + 60);
                    local_Ci[local_14b].f10 = func_00661FBD(local_1Cj) * local_20i >> 12;
                    local_Ci[local_14b].f12 = rand() % 10 + 8;
                    local_1Cj = rand() % 0x700 + 0x400 - local_24k->f02 * 384;
                    local_Ci[local_14b].f16 = local_18e * local_1Cj >> 12;
                }
            }
        }
        local_24k->f02++;
    }
}

/* @draft 0x004C7917 ff7 func_004C7917 */
void func_004C7917(void)
{
    S_004C7917_m5C *local_5Cm;
    int local_58[4];
    int local_48h[2];
    int local_40f[2];
    int local_38f;
    int local_34;
    int local_30e;
    int local_2Cf;
    int local_28p;
    int local_24a[4];
    int local_14n;
    int local_10o;
    int local_Ck;
    int unused_8l[2];

    local_5Cm = (S_004C7917_m5C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *(Block16 *)&local_38f = *(Block16 *)((char *)local_5Cm + 12);
    local_28p = func_005D31B0((P_00A97BB4 *)D_008229C8, (P_00A97BB4 *)(int)&local_38f, (P_00A21A58 *)(int)local_24a);
    func_005D3261(local_28p, (S_005D3261_C *)(int)local_58, (S_005D3261_10 *)(int)local_24a);
    *(int *)((char *)local_48h + 2) = local_5Cm->f04;
    *(int *)((char *)local_48h + 6) = local_5Cm->f06;
    *(int *)((char *)local_40f + 2) = local_5Cm->f08;
    local_Ck = local_5Cm->f1C;
    local_14n = local_Ck;
    local_10o = local_5Cm->f1E;
    func_00662E50((S_005D2B8F_C *)(int)local_58, (P_00A97BB4 *)(int)&local_14n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58, (S_00660E0B_8 *)(int)local_58);
    func_00663133((S_00663133_8 *)(int)local_58);
    func_006631C7((S_00660E0B_8 *)(int)local_58);
    D_00822A24 = local_5Cm->f02;
    D_00822A18 = func_00688985(0, D_00AF8008);
    D_00822A1C = func_00688945(0, D_00AF8008);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00822A18, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_5Cm->f02 >= 15) {
        local_5Cm->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_5Cm->f04 += local_5Cm->f0A * local_38f >> 12;
        local_5Cm->f06 += local_5Cm->f0A * local_34 >> 12;
        local_5Cm->f08 += local_5Cm->f0A * local_30e >> 12;
        local_5Cm->f0A -= local_5Cm->f0A >> 4;
        local_5Cm->f1E += local_5Cm->f1E >> 4;
        local_5Cm->f02++;
    }
}

/* @draft 0x004C7B18 ff7 func_004C7B18 */
void func_004C7B18(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004C7B18_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004C7B18_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f0C;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f10;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(10, D_00AF8008);
    local_14p->f04 = 40;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 8) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E >> 5;
        local_20g->f10 -= local_20g->f12;
        local_20g->f12 -= local_20g->f12 >> 4;
        if (local_20g->f10 < 0) {
            local_20g->f00 = 0xffff;
        }
        local_20g->f02++;
    }
}

/* @draft 0x004C7CEA ff7 func_004C7CEA */
void func_004C7CEA(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004C7CEA_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004C7CEA_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = local_20g->f14;
    local_1Ch[1] = 0;
    local_18b = local_20g->f18;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f1C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(D_008229E8[local_20g->f1E], D_00AF8008);
    local_14p->f04 = 0;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 10) {
        local_14p->f04 |= 8;
        local_14p->f0A = 128 - (local_20g->f02 - 10) * 21;
        local_14p->f00 = func_00688905(D_008229F8[local_20g->f1E], D_00AF8008);
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 16) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f06 += local_20g->f0E;
        local_20g->f0E += local_20g->f0E / 7;
        local_20g->f14 += local_20g->f16;
        local_20g->f18 += local_20g->f1A;
        local_20g->f02++;
    }
}

/* @draft 0x004C7F0F ff7 func_004C7F0F */
int func_004C7F0F(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = D_00BF7518[arg0];
    func_005D2D70(local_4i, D_00BD2828[local_4i].f2B, (P_00BADF18 *)&D_00AF7FF8);
    local_8 = (D_00BD2828[D_00AF7FF0].f12 * D_00BD2828[D_00AF7FF0].f06 >> 12) + (D_00BD2828[local_4i].f12 * D_00BD2828[local_4i].f06 >> 12);
    local_Cb = D_00BD2828[local_4i].f18;
    D_00AF7FF8 += func_00661FF8(local_Cb) * local_8 >> 12;
    D_00AF7FFC -= func_00661FBD(local_Cb) * local_8 >> 12;
    D_00AF7FFE = local_Cb + 0x800;
    return local_4i;
}

/* @draft 0x004C800E ff7 func_004C800E */
int func_004C800E(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = D_00BF7518[arg0];
    func_005D2D70(local_4i, D_00BD2828[local_4i].f2B, (P_00BADF18 *)&D_00AF7FF8);
    local_8e = (D_00BD2828[D_00AF7FF0].f12 * D_00BD2828[D_00AF7FF0].f06 >> 12) + (D_00BD2828[local_4i].f12 * D_00BD2828[local_4i].f06 >> 12);
    local_Cd = func_00662033(D_00BD2828[local_4i].f166 - D_00BD2828[D_00AF7FF0].f166, D_00BD2828[local_4i].f16A - D_00BD2828[D_00AF7FF0].f16A);
    local_10i = 0x1000 - (local_Cd + 0x800);
    D_00AF7FF8 -= func_00661FF8(local_10i) * local_8e >> 12;
    D_00AF7FFC += func_00661FBD(local_10i) * local_8e >> 12;
    D_00AF7FFE = local_Cd + 0x800;
    return local_4i;
}

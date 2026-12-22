#include "game.h"

/* @draft 0x004C8170 ff7 func_004C8170 */
void func_004C8170(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AFDDE0) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_00822B68;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit2/lunatic", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AFDDE0, local_18e);
    }
}

/* @draft 0x004C8200 ff7 func_004C8200 */
int func_004C8200(int arg0, int arg1)
{
    func_004C8170();
    func_004C821C(arg0, arg1);
    return 0;
}

/* @draft 0x004C821C ff7 func_004C821C */
void func_004C821C(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00AFDDD8 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00AF8010 = local_4i;
            }
        }
    }
    D_00AFDDDC = arg1;
    func_005BEBC0((int)func_004C82AD);
}

/* @draft 0x004C82AD ff7 func_004C82AD */
void func_004C82AD(void)
{
    S_004C82AD_m10 *local_10i;
    S_004C82AD_mC *local_Cd;
    int local_8e;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_10i = (S_004C82AD_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_10i->f02) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00AFDDD8 & 1 << local_8e) {
                    local_Cd = (S_004C82AD_mC *)(func_005BEBC0((int)func_004C84BA) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_8e, D_00BD2828[local_8e].f2B, (P_00BADF18 *)((int)local_Cd + 4));
                    local_Cd->f06 = 0;
                    local_Cd->f0C = D_00BD2828[local_8e].f12 + 300;
                    local_Cd->f14 = local_8e;
                }
            }
            func_005BFF63(32, func_005C00A2(D_00AFDDD8), 386);
        }
        if (local_10i->f02 < 8) {
            D_00BF7578 = 72;
            D_00BF7579 = 64;
            D_00BF757A = 0;
            local_4i = local_10i->f02 * 256;
        } else if (local_10i->f02 >= 32) {
            local_4i = 0x800 - (local_10i->f02 - 32) * 256;
        } else {
            local_4i = 0x800;
        }
        if (local_10i->f02 == 35) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00AFDDD8 & 1 << local_8e) {
                    func_005C00C8(local_8e);
                }
            }
        }
        if (local_10i->f02 >= 40) {
            local_4i = 0;
            D_00BF7579 = local_4i;
            D_00BF7578 = D_00BF7579;
            local_10i->f00 = 0xffff;
            func_005BFF63(32, func_005C00A2(D_00AFDDD8), 0);
        }
        D_00BF757C = local_4i;
        local_10i->f02++;
    }
}

/* @draft 0x004C84BA ff7 func_004C84BA */
void func_004C84BA(void)
{
    int unused_28;
    S_004C84BA_m24 *local_24g;
    S_004C84BA_m20 *local_20e;
    int unused_1Co[5];
    int local_8g;
    int unused_4m;

    if (D_00DB2454) {
    } else {
        local_24g = (S_004C84BA_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_24g->f02 == 1) {
            local_20e = (S_004C84BA_m20 *)(func_005BEBC0((int)func_004C8A80) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20e + 4) = *(Block8 *)((char *)local_24g + 4);
            local_20e->f0C = (local_24g->f0C << 12) * 2 / 750;
            local_20e = (S_004C84BA_m20 *)(func_005BEBC0((int)func_004C8C38) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20e + 4) = *(Block8 *)((char *)local_24g + 4);
            local_20e->f0C = (local_24g->f0C << 12) * 2 / 350;
        }
        if (local_24g->f02 == 1) {
            local_20e = (S_004C84BA_m20 *)(func_005BEBC0((int)func_004C863F) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20e + 4) = *(Block8 *)((char *)local_24g + 4);
            local_20e->f0C = local_24g->f0C;
            local_20e->f14 = local_24g->f14;
            for (local_8g = 0; local_8g < 100; local_8g++) {
                *(s16 *)((char *)D_00AF8018 + local_24g->f14 * 2400 + local_8g * 24) = 0;
            }
        }
        if (local_24g->f02 >= 40) {
            local_24g->f00 = 0xffff;
        }
        local_24g->f02++;
    }
}

/* @draft 0x004C863F ff7 func_004C863F */
void func_004C863F(void)
{
    S_004C863F_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int unused_Cl;
    S_004C863F_m8 *local_8g;
    int local_4i;

    local_20k = (S_004C863F_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = (S_004C863F_m8 *)(local_20k->f14 * 0x960 + (int)&D_00AF8018[0].f00);
    D_00822BA8 = func_00688985(0, D_00AFDDE0);
    D_00822BAC = func_00688945(0, D_00AFDDE0);
    for (local_4i = 0; local_4i < 100; local_4i++) {
        if (local_8g[local_4i].f00) {
            D_00822BB4 = local_8g[local_4i].f02;
            func_005D2AB4((P_009E5084 *)((int)local_8g + local_4i * 24 + 4), local_8g[local_4i].f16, -(local_8g[local_4i].f16 >> 3));
            D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00822BA8, D_00BD27D8 + 112, 12, D_00C10118);
            if (!D_00DB2454) {
                local_8g[local_4i].f04 += local_8g[local_4i].f0C;
                local_8g[local_4i].f06 += local_8g[local_4i].f0E;
                local_8g[local_4i].f08 += local_8g[local_4i].f10;
                local_8g[local_4i].f0C -= local_8g[local_4i].f0C >> 3;
                local_8g[local_4i].f10 -= local_8g[local_4i].f10 >> 3;
                if (local_8g[local_4i].f02 >= 15) {
                    local_8g[local_4i].f00 = 0;
                }
                local_8g[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
        return;
    }
    if (local_20k->f02 >= 35) {
        local_20k->f00 = 0xffff;
    }
    if (local_20k->f02 < 19) {
        local_14e = 0xdc0;
        for (local_4i = 0; local_4i < 5; local_4i++) {
            for (local_10c = 0; local_10c < 100 && local_8g[local_10c].f00; local_10c++) {
            }
            if (local_10c >= 100) {
                break;
            }
            local_8g[local_10c].f00 = 1;
            local_8g[local_10c].f02 = 0;
            local_18g = rand() % 0x1000;
            local_1Cl = local_20k->f0C / 3 * 2 + rand() % 100;
            local_8g[local_10c].f04 = local_20k->f04 + (func_00661FBD(local_18g) * local_1Cl >> 12);
            local_8g[local_10c].f06 = local_20k->f06;
            local_8g[local_10c].f08 = local_20k->f08 + (func_00661FF8(local_18g) * local_1Cl >> 12);
            local_1Cl = rand() % 90 + 90;
            local_8g[local_10c].f0C = func_00661FBD(local_18g) * local_1Cl >> 12;
            local_8g[local_10c].f0E = -(rand() % 10 + 20);
            local_8g[local_10c].f10 = func_00661FF8(local_18g) * local_1Cl >> 12;
            local_18g = rand() % 0xb00 + 0xe00;
            local_8g[local_10c].f16 = local_14e * local_18g >> 12;
        }
    }
    local_20k->f02++;
}

/* @draft 0x004C8A80 ff7 func_004C8A80 */
void func_004C8A80(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_004C8A80_m24 *local_24g;
    int local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_004C8A80_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_8h = local_24g->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
    func_00663133((S_00663133_8 *)(int)local_44j);
    func_006631C7((S_00660E0B_8 *)(int)local_44j);
    local_20d = local_24g->f02 & 3;
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(1, D_00AFDDE0);
    local_14p->f04 = 40;
    local_14p->f08 = (local_20d & 1) * 128;
    local_14p->f0A = 128;
    local_14p->f0C = (local_20d & 2) >> 1 | 0x20;
    local_14p->f0E = 0;
    if (local_24g->f02 < 8) {
        local_14p->f0A = local_24g->f02 * 16;
    } else if (local_24g->f02 >= 22) {
        local_14p->f0A = 128 - (local_24g->f02 - 22) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_24g->f02 >= 30) {
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_24g->f02++;
    }
}

/* @draft 0x004C8C38 ff7 func_004C8C38 */
void func_004C8C38(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_004C8C38_m24 *local_24g;
    int local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_004C8C38_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_8h = local_24g->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
    func_00663133((S_00663133_8 *)(int)local_44j);
    func_006631C7((S_00660E0B_8 *)(int)local_44j);
    local_20d = local_24g->f02 + 2 & 3;
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(2, D_00AFDDE0);
    local_14p->f04 = 40;
    local_14p->f08 = (local_20d & 1) * 128;
    local_14p->f0A = 128;
    local_14p->f0C = (local_20d & 2) >> 1 | 0x20;
    local_14p->f0E = 0;
    if (local_24g->f02 < 8) {
        local_14p->f0A = local_24g->f02 * 16;
    } else if (local_24g->f02 >= 22) {
        local_14p->f0A = 128 - (local_24g->f02 - 22) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_24g->f02 >= 30) {
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_24g->f02++;
    }
}

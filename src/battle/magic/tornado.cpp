#include "game.h"

/* @draft 0x005AB390 ff7 func_005AB390 */
void func_005AB390(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BCB098) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008E9010;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/TORNADO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BCB098, local_18e);
    }
}

/* @draft 0x005AB420 ff7 func_005AB420 */
void func_005AB420(int arg0, int arg1)
{
    func_005AB390();
    D_00BC92CC = (S_0044246C_m50 *)D_00D7FB00;
    func_005AB444(arg0, arg1);
}

/* @draft 0x005AB444 ff7 func_005AB444 */
void func_005AB444(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 90, (int)func_005AB460);
}

/* @draft 0x005AB460 ff7 func_005AB460 */
void func_005AB460(int arg0, s16 arg1)
{
    S_005AB460_m8 *local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00BC7518[local_4i].f00 = 0xffff;
    }
    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00BC92E0[local_4i].f00 = 0xffff;
    }
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)&D_00BCB090);
    D_00BCB092 = 0;
    D_00BC92DC = 0x1000;
    local_8a = (S_005AB460_m8 *)(func_005BEBC0((int)func_005AB53D) * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f04 = arg0;
    local_8a->f06 = arg1;
    func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00BCB090), 78);
}

/* @draft 0x005AB53D ff7 func_005AB53D */
void func_005AB53D(void)
{
    int unused_20d;
    S_005AB53D_m1C *local_1Ci;
    int unused_18p[2];
    S_005AB53D_m10 *local_10c;
    S_005AB53D_mC *local_Ch;
    int unused_8n;
    int local_4i;

    local_10c = (S_005AB53D_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_10c->f02 == 4) {
            D_00BC92C8 = (s16 *)(func_005BEBC0((int)func_005AB865) * 32 + (int)&D_00BECDC8[0].f00);
            *D_00BC92C8 = 0;
            D_00BC92D8 = (s16 *)(func_005BEBC0((int)func_005ABBE1) * 32 + (int)&D_00BECDC8[0].f00);
            *D_00BC92D8 = 0;
            D_00BC92D4 = func_005BEBC0((int)func_005AC0B2) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)D_00BC92D4 + 8) = *(Block8 *)&D_00BCB090;
        }
        if (local_10c->f02 == 34) {
            func_005C00C8(local_10c->f04);
        }
        if (!local_10c->f02) {
            func_005BFBD5(0x400, 4);
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 0;
        }
        local_4i = local_10c->f02 - 4;
        if (local_4i >= 0) {
            if (local_4i < 30) {
                if (!(local_4i % 5)) {
                    local_1Ci = func_005AB7F5();
                    if (local_1Ci) {
                        local_1Ci->f04 = rand() % 1000 + 0x1388;
                        local_1Ci->f06 = 0;
                        local_1Ci->f08 = rand() & 0xfff;
                    }
                }
                if (!(local_4i % 1)) {
                    local_Ch = func_005AB785();
                    if (local_Ch) {
                        local_Ch->f04 = rand() % 1000 + 0x1388;
                        local_Ch->f06 = 0;
                        local_Ch->f08 = rand() & 0xfff;
                        local_Ch->f00 = 0;
                    }
                }
            } else {
                local_4i -= 30;
                if (local_4i < 15) {
                    D_00BC92DC = local_4i * -0x1000 / 15 + 0x1000;
                } else {
                    *D_00BC92C8 = 0xffff;
                    *D_00BC92D8 = 0xffff;
                }
            }
        }
        if (local_10c->f02 == 49) {
            local_10c->f00 = 0xffff;
        }
        local_10c->f02++;
    }
}

/* @draft 0x005AB785 ff7 func_005AB785 */
S_005AB53D_mC *func_005AB785(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        if (D_00BC7518[local_4i].f00 == -1) {
            D_00BC7518[local_4i].f00 = 0;
            D_00BC7518[local_4i].f02 = 0;
            D_00BC7518[local_4i].f0A = 0;
            return (S_005AB53D_mC *)(local_4i * 76 + (int)&D_00BC7518[0].f00);
        }
    }
    return 0;
}

/* @draft 0x005AB7F5 ff7 func_005AB7F5 */
S_005AB53D_m1C *func_005AB7F5(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        if (D_00BC92E0[local_4i].f00 == -1) {
            D_00BC92E0[local_4i].f00 = 0;
            D_00BC92E0[local_4i].f02 = 0;
            D_00BC92E0[local_4i].f0A = 0;
            return (S_005AB53D_m1C *)(local_4i * 76 + (int)&D_00BC92E0[0].f00);
        }
    }
    return 0;
}

/* @draft 0x005AB865 ff7 func_005AB865 */
void func_005AB865(void)
{
    int local_Cb;
    int local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 0;
    for (local_8 = 0; local_8 < 100; local_8++) {
        if (D_00BC7518[local_8].f00 != -1) {
            func_005AB8EB((S_005AB8EB_8 *)(local_8 * 76 + (int)&D_00BC7518[0].f00));
            local_Cb++;
        }
    }
    if (*local_4i == 1 && !local_Cb) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x005AB8EB ff7 func_005AB8EB */
void func_005AB8EB(S_005AB8EB_8 *arg0)
{
    P_009E5084 *local_20k;
    S_005D2B8F_C *local_1Cl;
    int local_18g;
    S_00663133_8 *local_14e;
    int local_10c;
    int unused_Cl;
    int local_8g;
    P_00BADF18 *local_4i;

    local_4i = (P_00BADF18 *)func_00660AC0(0);
    local_20k = (P_009E5084 *)((int)local_4i + 8);
    local_1Cl = (S_005D2B8F_C *)((int)local_20k + 8);
    D_008E9060 = func_00688945(2, D_00BCB098);
    if (!D_00DB2454) {
        for (local_10c = 0; local_10c < 3; local_10c++) {
            arg0->f08 += 0x25000 / arg0->f04;
            arg0->f06 -= 0x3a98 / (arg0->f04 - 300);
            arg0->f04 -= (arg0->f06 >> 3 > -110 ? arg0->f06 >> 4 : -110) + 100;
            if (arg0->f04 < 400) {
                arg0->f04 = 400;
            }
            local_4i->f00 = arg0->f04;
            local_4i->f02 = arg0->f06;
            local_4i->f04 = 0;
            local_20k->f00 = 0;
            local_20k->f04 = 0;
            local_20k->f02 = arg0->f08;
            func_00662598(local_20k, local_1Cl);
            func_006617FF(local_1Cl, (P_009E5084 *)local_4i, local_4i);
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 12) = local_4i->f00 + D_00BCB090;
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 14) = local_4i->f02;
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 16) = local_4i->f04 + D_00BCB094;
            arg0->f0A = arg0->f0A + 1 & 7;
        }
    }
    local_8g = arg0->f02 < 5 ? arg0->f02 : 5;
    local_18g = arg0->f0A - local_8g & 7;
    for (local_10c = 1; local_10c < local_8g; local_10c++) {
        local_14e = func_005D2AB4((P_009E5084 *)((int)arg0 + local_18g * 8 + 12), 0x1000, 0);
        if (local_14e->f1A > 0 && local_14e->f1A < 0x7530) {
            D_008E905A = local_10c * 128 / 5 * D_00BC92DC >> 12;
            D_008E9059 = D_008E905A;
            D_008E9058 = D_008E9059;
            D_00BC92CC = func_005D2532((S_005D2532_8 *)D_008E9050, D_00BD27D8 + 112, 12, D_00BC92CC);
        }
        local_18g = local_18g + 1 & 7;
    }
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 > 50) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x005ABBE1 ff7 func_005ABBE1 */
void func_005ABBE1(void)
{
    int local_Cb;
    int local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 0;
    for (local_8 = 0; local_8 < 100; local_8++) {
        if (D_00BC92E0[local_8].f00 != -1) {
            func_005ABC81((S_005ABC81_8 *)(local_8 * 76 + (int)&D_00BC92E0[0].f00));
            local_Cb++;
        }
    }
    if (*local_4i == 1 && !local_Cb) {
        *local_4i = 0xffff;
    }
    if (!D_00DB2454) {
        D_00BCB09C++;
    }
}

/* @draft 0x005ABC81 ff7 func_005ABC81 */
void func_005ABC81(S_005ABC81_8 *arg0)
{
    P_009E5084 *local_48i;
    int unused_44d;
    S_005D2B8F_C *local_40h;
    P_00824EA0 *local_3Cl;
    int unused_38a;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int local_28e;
    S_005ABC81_m24 *local_24b;
    S_006672BF_14 *local_20c;
    int local_1Cc;
    int local_18a;
    P_00BADF18 *local_14n;
    S_006672BF_10 *local_10o;
    S_006672BF_C *local_Ck;
    P_00A2AB88 *local_8i;
    int local_4i;

    local_14n = (P_00BADF18 *)func_00660AC0(0);
    local_48i = (P_009E5084 *)((int)local_14n + 8);
    local_8i = (P_00A2AB88 *)((int)local_48i + 8);
    local_Ck = (S_006672BF_C *)((int)local_8i + 8);
    local_10o = (S_006672BF_10 *)((int)local_Ck + 8);
    local_20c = (S_006672BF_14 *)((int)local_10o + 8);
    local_40h = (S_005D2B8F_C *)((int)local_20c + 8);
    local_18a = 0x3a000000;
    if (!D_00DB2454) {
        for (local_30d = 0; local_30d < 3; local_30d++) {
            arg0->f08 += 0x25000 / arg0->f04;
            arg0->f06 -= 0x3a98 / (arg0->f04 - 300);
            arg0->f04 -= (arg0->f06 >> 3 > -110 ? arg0->f06 >> 4 : -110) + 100;
            if (arg0->f04 < 400) {
                arg0->f04 = 400;
            }
            local_14n->f00 = arg0->f04;
            local_14n->f02 = arg0->f06;
            local_14n->f04 = 0;
            local_48i->f00 = 0;
            local_48i->f04 = 0;
            local_48i->f02 = arg0->f08;
            func_00662598(local_48i, local_40h);
            func_006617FF(local_40h, (P_009E5084 *)local_14n, local_14n);
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 12) = local_14n->f00 + D_00BCB090;
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 14) = local_14n->f02;
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 16) = local_14n->f04 + D_00BCB094;
            arg0->f0A = arg0->f0A + 1 & 7;
        }
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_28e = arg0->f02 < 8 ? arg0->f02 : 8;
    local_34g = arg0->f0A - local_28e & 7;
    for (local_30d = 1; local_30d < local_28e; local_30d++) {
        local_24b = (S_005ABC81_m24 *)D_00BC92CC;
        local_Ck->f00 = *(s16 *)((char *)arg0 + local_34g * 8 + 12);
        local_8i->f00 = local_Ck->f00;
        local_8i->f02 = *(s16 *)((char *)arg0 + local_34g * 8 + 14) - 25;
        local_Ck->f02 = *(s16 *)((char *)arg0 + local_34g * 8 + 14) + 25;
        local_Ck->f04 = *(s16 *)((char *)arg0 + local_34g * 8 + 16);
        local_8i->f04 = local_Ck->f04;
        local_2Ch = local_34g + 1 & 7;
        local_20c->f00 = *(s16 *)((char *)arg0 + local_2Ch * 8 + 12);
        local_10o->f00 = local_20c->f00;
        local_10o->f02 = *(s16 *)((char *)arg0 + local_2Ch * 8 + 14) - 25;
        local_20c->f02 = *(s16 *)((char *)arg0 + local_2Ch * 8 + 14) + 25;
        local_20c->f04 = *(s16 *)((char *)arg0 + local_2Ch * 8 + 16);
        local_10o->f04 = local_20c->f04;
        local_3Cl = func_0066767F(local_8i, local_Ck, local_10o, local_20c, (int)&local_4i, (int *)(int)&local_1Cc);
        if (!(local_1Cc & 0x60000)) {
            local_24b->f00 = 0x8000000;
            local_24b->f0C = local_18a;
            local_24b->f04 = local_18a;
            if (local_30d == local_28e - 1) {
                local_18a = 0x3a000000;
            } else {
                local_18a += D_00BC92DC * 16 >> 12 << 16 | (D_00BC92DC * 16 >> 12) * 256 | D_00BC92DC * 16 >> 12;
            }
            local_24b->f1C = local_18a;
            local_24b->f14 = local_18a;
            func_00669EEE((S_00669EEE_m64 *)local_24b);
        }
        local_34g = local_2Ch;
    }
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 > 50) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x005AC0B2 ff7 func_005AC0B2 */
void func_005AC0B2(void)
{
    S_00663133_8 *local_10i;
    S_005AC0B2_mC *local_Cd;
    int local_8e;
    P_00A97BB4 *local_4i;

    local_Cd = (S_005AC0B2_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = (S_00663133_8 *)func_00660AC0(0);
    local_4i = (P_00A97BB4 *)((int)local_10i + 30);
    local_8e = local_Cd->f02;
    if (local_8e < 15) {
        D_008E9072 = local_8e * 128 / 15;
        local_4i->f08 = local_8e * 0x1500 / 15;
        local_4i->f00 = local_4i->f08;
        local_4i->f04 = 0 * local_8e / 15 + 0x1500;
    } else {
        local_8e -= 15;
        if (local_8e < 0) {
            D_008E9072 = 128;
            local_4i->f08 = 0x1500;
            local_4i->f00 = 0x1500;
            local_4i->f04 = 0x1500;
        } else {
            local_8e = local_8e;
            if (local_8e < 30) {
                D_008E9072 = local_8e * -128 / 30 + 128;
                local_4i->f08 = (local_8e << 12) / 30 + 0x1500;
                local_4i->f00 = local_4i->f08;
                local_4i->f04 = (local_8e << 12) / 30 + 0x1500;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    func_00662598((P_009E5084 *)D_00BCB0A0, (S_005D2B8F_C *)local_10i);
    func_00662E50((S_005D2B8F_C *)local_10i, local_4i);
    local_10i->f12 = local_Cd->f08;
    local_10i->f16 = 0;
    local_10i->f1A = local_Cd->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_008E9068 = func_00688905(0, D_00BCB098);
    D_00BC92CC = func_005D1B14((S_005D1B14_8 *)&D_008E9068, D_00BD27D8 + 112, 12, D_00BC92CC);
    D_008E9068 = func_00688905(1, D_00BCB098);
    D_00BC92CC = func_005D1B14((S_005D1B14_8 *)&D_008E9068, D_00BD27D8 + 112, 12, D_00BC92CC);
    if (!D_00DB2454) {
        D_00BCB0A2 -= -128;
        local_Cd->f02++;
    }
}

#include "game.h"

/* @draft 0x0049F9B0 ff7 func_0049F9B0 */
void func_0049F9B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AB7748) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007F5C30;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit2/dise", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AB7748, local_18e);
    }
}

/* @draft 0x0049FA40 ff7 func_0049FA40 */
int func_0049FA40(int arg0, int arg1)
{
    func_0049F9B0();
    func_0049FA5C(arg0, arg1);
    return 0;
}

/* @draft 0x0049FA5C ff7 func_0049FA5C */
void func_0049FA5C(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    D_00AB7740 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00AB7588 = local_4i;
            }
        }
    }
    D_00AB7744 = arg1;
    func_005BEBC0((int)func_0049FAF7);
}

/* @draft 0x0049FAF7 ff7 func_0049FAF7 */
void func_0049FAF7(void)
{
    S_0049FAF7_m8 *local_8a;
    int local_4i;

    local_8a = (S_0049FAF7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_0049FAF7_m8 *)(func_005BEBC0((int)func_0049FB67) * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f14 = 0;
    for (local_4i = 0; local_4i < 6; local_4i++) {
        D_00AB7710[local_4i].f06 = 1;
    }
}

/* @draft 0x0049FB67 ff7 func_0049FB67 */
void func_0049FB67(void)
{
    int local_68i[8];
    S_0049FB67_m48 *local_48j;
    S_0049FB67_m44 *local_44g;
    int unused_40b[2];
    int local_38e;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int local_28e;
    int local_24b;
    int local_20c;
    int local_1Cc;
    s16 local_18a[2];
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_48j = (S_0049FB67_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_48j->f02 == 9) {
            func_005D2D70(D_00AB7744, D_00BD2828[D_00AB7744].f31, (P_00BADF18 *)(int)&local_8i);
            local_10o = D_00BD2828[D_00AB7744].f160;
            local_20c = *(int *)D_00999F60;
            local_1Cc = 0;
            for (local_24b = 0; local_1Cc < 6; local_1Cc++) {
                local_Ck = local_20c & 0xf;
                local_20c >>= 4;
                if (local_Ck == 15) {
                    continue;
                }
                local_44g = (S_0049FB67_m44 *)(func_005BEBC0((int)func_0049FE9E) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_44g + 4) = *(Block8 *)&local_8i;
                local_44g->f04 += rand() % 200 - 100;
                local_44g->f08 += rand() % 200 - 100;
                local_44g->f0A = 0;
                local_44g->f0C = 0x5d1;
                local_44g->f14 = 0;
                local_44g->f16 = local_24b;
                local_18a[1] = local_10o + rand() % 700 + (-350);
                local_14n = 0;
                local_18a[0] = local_14n;
                func_0066239E((P_00B3F1F0 *)(int)local_18a, (S_00663133_8 *)(int)local_68i);
                func_00661763((S_005D2B8F_C *)(int)local_68i, (P_00A21A58 *)D_007F5D68, (S_00661763_10 *)(int)&local_38e);
                local_28e = rand() % 30 + 80;
                D_00AB7590[local_24b].f00 = local_28e * local_38e >> 12;
                D_00AB7590[local_24b].f02 = -(rand() % 90 + 320);
                D_00AB7590[local_24b].f04 = local_28e * local_30d >> 12;
                D_00AB7590[local_24b].f06 = rand() % 20 + 80;
                D_00AB7590[local_24b].f12 = 0;
                D_00AB7590[local_24b].f10 = 0;
                D_00AB7590[local_24b].f0C = 0;
                D_00AB7590[local_24b].f08 = 0;
                D_00AB7590[local_24b].f0A = rand() % 100 + 400;
                D_00AB7590[local_24b].f0E = rand() % 90 + 340;
                *(Block16 *)((char *)D_00AB75C0 + local_24b * 64) = *(Block16 *)&local_38e;
                D_00AB7590[local_24b].f14 = local_Ck;
                local_24b++;
            }
            func_005BFF63(32, func_005C0035((P_009E5084 *)(int)&local_8i), 21);
        }
        if (local_48j->f02 == 55) {
            func_005C00C8(D_00AB7588);
        }
        if (local_48j->f02 >= 60) {
            local_48j->f00 = 0xffff;
        }
        local_48j->f02++;
    }
}

/* @draft 0x0049FE9E ff7 func_0049FE9E */
void func_0049FE9E(void)
{
    int local_90h[4];
    int local_80j[2];
    int local_78f[2];
    S_0049FE9E_m70 *local_70h;
    S_0049FE9E_m6C *local_6Ck;
    int local_68e;
    int local_64f;
    int local_60c;
    int local_5Cf;
    int local_58d;
    int local_54a;
    int local_50b;
    s16 local_4C[2];
    s16 local_48o;
    int local_44p[8];
    int local_24n[4];
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_70h = (S_0049FE9E_m70 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_6Ck = (S_0049FE9E_m6C *)(local_70h->f16 * 64 + (int)&D_00AB7590[0].f00);
    *(Block8 *)((char *)D_00AB7710 + local_70h->f16 * 8) = *(Block8 *)((char *)local_70h + 4);
    if (local_70h->f02 > 7) {
        for (local_50b = 0; local_50b < 6; local_50b++) {
            if (D_00AB7710[local_50b].f06 || local_50b == local_70h->f16) {
                continue;
            }
            local_68e = D_00AB7710[local_50b].f00 - local_70h->f04;
            local_64f = D_00AB7710[local_50b].f02 - local_70h->f06;
            local_60c = D_00AB7710[local_50b].f04 - local_70h->f08;
            local_54a = func_00663370((P_00A21A58 *)(int)&local_68e, (P_00A21A58 *)(int)&local_68e);
            local_58d = func_006631F6(local_54a);
            if (local_58d > 150) {
                continue;
            }
            local_64f = 0;
            func_00663370((P_00A21A58 *)(int)&local_68e, (P_00A21A58 *)(int)&local_68e);
            local_54a = func_005D31B0((P_00A97BB4 *)((int)local_6Ck + 48), (P_00A97BB4 *)(int)&local_68e, (P_00A21A58 *)(int)local_24n);
            local_58d = -(rand() % 200 + 400);
            func_005D3261(local_58d, (S_005D3261_C *)(int)local_44p, (S_005D3261_10 *)(int)local_24n);
            local_68e = local_6Ck->f00;
            local_64f = 0;
            local_60c = local_6Ck->f04;
            func_00661763((S_005D2B8F_C *)(int)local_44p, (P_00A21A58 *)(int)&local_68e, (S_00661763_10 *)(int)&local_68e);
            local_6Ck->f00 = local_68e;
            local_6Ck->f04 = local_60c;
            func_00663370((P_00A21A58 *)(int)&local_68e, (P_00A21A58 *)(int)&local_68e);
            *(Block16 *)((char *)local_6Ck + 48) = *(Block16 *)&local_68e;
            local_70h->f04 += local_6Ck->f00 + (local_6Ck->f00 >> 1);
            local_70h->f08 += local_6Ck->f04 + (local_6Ck->f04 >> 1);
        }
    }
    local_4C[0] = local_6Ck->f08;
    local_4C[1] = 0;
    local_48o = local_6Ck->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_4C, (S_00663133_8 *)(int)local_90h);
    *(int *)((char *)local_80j + 2) = local_70h->f04;
    *(int *)((char *)local_80j + 6) = local_70h->f06;
    *(int *)((char *)local_78f + 2) = local_70h->f08;
    switch (local_70h->f14) {
    case 0:
        if (D_00DB2454) {
            break;
        }
        if (local_70h->f06 < -100) {
            local_70h->f04 += local_6Ck->f00;
            local_70h->f06 += local_6Ck->f02;
            local_70h->f08 += local_6Ck->f04;
            local_6Ck->f02 += local_6Ck->f06;
            local_6Ck->f06 -= local_6Ck->f06 >> 4;
            local_6Ck->f08 += local_6Ck->f0A;
            local_6Ck->f0C += local_6Ck->f0E;
            if (local_70h->f06 > -100) {
                local_70h->f06 = 0xff9c;
            }
        } else {
            func_00661763((S_005D2B8F_C *)(int)local_90h, (P_00A21A58 *)(local_6Ck->f14 * 16 + (int)D_007F5C58), (S_00661763_10 *)(int)&local_68e);
            local_50b = func_005D31B0((P_00A97BB4 *)(int)&local_68e, (P_00A97BB4 *)D_007F5D58, (P_00A21A58 *)((int)local_6Ck + 32));
            if (local_50b > 512) {
                local_70h->f14 = 1;
                if (local_50b & 1) {
                    local_58d = rand() % 0x1000;
                    local_4C[0] = 0;
                    local_4C[1] = local_58d;
                    local_48o = 0;
                    func_0066239E((P_00B3F1F0 *)(int)local_4C, (S_00663133_8 *)(int)local_44p);
                    func_006617FF((S_005D2B8F_C *)(int)local_44p, (P_009E5084 *)local_6Ck, (P_00BADF18 *)local_6Ck);
                    local_6Ck->f00 = local_6Ck->f00 / 3 * 2;
                    local_6Ck->f04 = local_6Ck->f04 / 3 * 2;
                    local_6Ck->f02 = -(rand() % 40 + 100);
                    local_6Ck->f06 = rand() % 16 + 32;
                    local_54a = func_004A0949(0, local_6Ck->f02, local_6Ck->f06, 0);
                    local_6Ck->f10 = 0;
                    if (local_50b > 0x400) {
                        local_50b = 0x400;
                    }
                    local_6Ck->f12 = (local_50b + 0x1000) / local_54a;
                    local_6Ck->f1C = local_54a;
                    local_70h->f06 += local_6Ck->f02;
                    local_6Ck->f02 += local_6Ck->f06;
                    local_6Ck->f06 -= local_6Ck->f06 >> 4;
                } else {
                    local_58d = rand() % 600 - 300;
                    local_4C[0] = 0;
                    local_4C[1] = local_58d;
                    local_48o = 0;
                    func_0066239E((P_00B3F1F0 *)(int)local_4C, (S_00663133_8 *)(int)local_44p);
                    func_006617FF((S_005D2B8F_C *)(int)local_44p, (P_009E5084 *)local_6Ck, (P_00BADF18 *)local_6Ck);
                    local_6Ck->f00 = local_6Ck->f00 / 3 * 2;
                    local_6Ck->f04 = local_6Ck->f04 / 3 * 2;
                    local_70h->f06 = 0xff9b;
                    local_6Ck->f06 = 0;
                    local_6Ck->f02 = 0;
                    local_54a = rand() % 4 + 6;
                    local_6Ck->f10 = 0;
                    local_6Ck->f12 = (local_50b + 0x2000) / local_54a;
                    local_6Ck->f1C = local_54a;
                    local_70h->f04 += local_6Ck->f00;
                    local_70h->f08 += local_6Ck->f04;
                    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_70h + 4)), 550);
                }
            } else {
                local_70h->f14 = 2;
                local_6Ck->f10 = local_50b;
                local_6Ck->f12 = 0;
                local_6Ck->f1C = 1;
            }
        }
        break;
    case 1:
        if (!D_00DB2454) {
            if (local_70h->f06 < -100 && local_6Ck->f1C > 0) {
                local_70h->f04 += local_6Ck->f00;
                local_70h->f06 += local_6Ck->f02;
                local_70h->f08 += local_6Ck->f04;
                local_6Ck->f02 += local_6Ck->f06;
                local_6Ck->f06 -= local_6Ck->f06 >> 4;
                if (local_70h->f06 > -100) {
                    local_70h->f06 = 0xff9c;
                }
            } else {
                local_70h->f14 = 2;
            }
        }
    case 2:
        func_005D3261(local_6Ck->f10, (S_005D3261_C *)(int)local_44p, (S_005D3261_10 *)((int)local_6Ck + 32));
        func_00661BF4((S_005D2B8F_C *)(int)local_44p, (S_00660E0B_8 *)(int)local_90h);
        if (local_6Ck->f1C > 0) {
            local_6Ck->f10 += local_6Ck->f12;
            local_6Ck->f1C--;
        } else {
            func_00661763((S_005D2B8F_C *)(int)local_90h, (P_00A21A58 *)(local_6Ck->f14 * 16 + (int)D_007F5C58), (S_00661763_10 *)(int)&local_68e);
            local_50b = func_005D31B0((P_00A97BB4 *)(int)&local_68e, (P_00A97BB4 *)D_007F5D58, (P_00A21A58 *)(int)local_24n);
            if (local_50b > 512) {
                local_58d = rand() % 0x1000;
                local_4C[0] = 0;
                local_4C[1] = local_58d;
                local_48o = 0;
                func_0066239E((P_00B3F1F0 *)(int)local_4C, (S_00663133_8 *)(int)local_44p);
                func_006617FF((S_005D2B8F_C *)(int)local_44p, (P_009E5084 *)local_6Ck, (P_00BADF18 *)local_6Ck);
                local_70h->f14 = 1;
                local_6Ck->f00 = local_6Ck->f00 / 3 * 2;
                local_6Ck->f04 = local_6Ck->f04 / 3 * 2;
                local_6Ck->f02 = -(rand() % 30 + 80);
                local_6Ck->f06 = rand() % 10 + 26;
                local_54a = func_004A0949(0, local_6Ck->f02, local_6Ck->f06, 0);
                local_6Ck->f12 = local_50b / local_54a;
                local_6Ck->f1C = local_54a;
                local_70h->f06 += local_6Ck->f02;
                local_6Ck->f02 += local_6Ck->f06;
                local_6Ck->f06 -= local_6Ck->f06 >> 4;
            } else {
                local_6Ck->f10 += local_50b;
                local_6Ck->f12 = 0;
                local_6Ck->f1C = 1;
                local_70h->f06 = 0xff9c;
            }
        }
    }
    local_8i = local_70h->f0C;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_90h, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_90h, (S_00660E0B_8 *)(int)local_90h);
    func_00663133((S_00663133_8 *)(int)local_90h);
    func_006631C7((S_00660E0B_8 *)(int)local_90h);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(0, D_00AB7748);
    local_14n->f04 = 0;
    local_14n->f08 = 0;
    local_14n->f0A = 128;
    local_14n->f0C = 32;
    local_14n->f0E = 0;
    if (local_70h->f02 >= 42) {
        local_14n->f04 |= 8;
        local_14n->f0A -= (local_70h->f02 - 42) * 16;
        local_14n->f00 = func_00688905(1, D_00AB7748);
    }
    if (local_6Ck->f14 > 6) {
        local_14n->f0A = 0;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_70h->f02 >= 50) {
        local_70h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_70h->f02++;
    }
}

/* @draft 0x004A0949 ff7 func_004A0949 */
int func_004A0949(int arg0, int arg1, int arg2, int arg3)
{
    int local_4i;

    arg0 += arg1;
    arg1 += arg2;
    for (local_4i = 0; local_4i < 99; local_4i++) {
        arg0 += arg1;
        arg1 += arg2;
        arg2 -= arg2 >> 4;
        if (arg0 >= arg3 && arg1 > 0) {
            break;
        }
    }
    return local_4i;
}

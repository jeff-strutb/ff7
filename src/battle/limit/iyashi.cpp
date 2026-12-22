#include "game.h"

/* @draft 0x005AF2C0 ff7 func_005AF2C0 */
void func_005AF2C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BCE02C) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008E95B8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/IYASHI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BCE02C, local_18e);
    }
}

/* @draft 0x005AF350 ff7 func_005AF350 */
int func_005AF350(int arg0, int arg1)
{
    func_005AF2C0();
    D_00BCBC2C = (S_0044246C_m50 *)D_00D7FB00;
    func_005AF376(arg0, arg1);
    return 0;
}

/* @draft 0x005AF376 ff7 func_005AF376 */
void func_005AF376(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_8a = func_005BEBC0((int)func_005AF3FE) * 32 + (int)&D_00BECDC8[0].f00;
    D_00BCBC30 = arg0;
    D_00BCBC34 = arg1;
    D_00BCBC28 = arg1 * 0x1aec + (int)&D_00BD2828[0].f00;
    D_00BCE028 = (P_00BCE028 *)(arg1 * 0x1aec + (int)&D_00BD2828[0].f166);
    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00BCBC38[local_4i].f00 = 0;
    }
}

/* @draft 0x005AF3FE ff7 func_005AF3FE */
void func_005AF3FE(void)
{
    int local_64j;
    int unused_60b[8];
    S_005AF3FE_m40 *local_40f;
    int local_3Cg;
    int unused_38n;
    S_005AF3FE_m34 *local_34c;
    int local_30a;
    S_005AF3FE_m2C *local_2Ca;
    int local_28l;
    int unused_24g[9];

    local_34c = (S_005AF3FE_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_28l = local_34c->f02;
        if (!local_28l) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)(D_00BCBC34 * 0x1aec + (int)&D_00BD2828[0].f166)), 34);
        }
        if (local_28l == 11) {
            local_40f = (S_005AF3FE_m40 *)(func_005BEBC0((int)func_005AF635) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (local_28l == 11) {
            func_005BEBC0((int)func_005AFAAD);
        }
        if (local_28l == 52) {
            for (local_3Cg = 0; local_3Cg < 10; local_3Cg++) {
                if (D_00BCBC30 & 1 << local_3Cg) {
                    local_40f = (S_005AF3FE_m40 *)(func_005BEBC0((int)func_005AF81A) * 32 + (int)&D_00BECDC8[0].f00);
                    local_40f->f04 = local_3Cg;
                    local_40f->f08 = D_00BD2828[local_3Cg].f12;
                    local_40f->f0A = 0xfc18;
                    local_40f->f0C = 0;
                    local_40f->f10 = rand() & 0xfff;
                    local_40f->f12 = 512;
                }
            }
        }
        if (local_28l < 11) {
        } else {
            local_28l -= 11;
            if (local_28l < 80 && !(local_28l % 4)) {
                local_2Ca = func_005AFE8B();
                if (local_2Ca) {
                    local_64j = local_28l * 25 + 1000;
                    local_30a = local_28l * 6 + 500;
                    local_2Ca->f0C = rand() % local_64j + local_64j;
                    local_2Ca->f0E = -(rand() % local_30a) - local_30a;
                    local_2Ca->f10 = 0;
                    local_2Ca->f04 = rand() & 0xfff;
                    local_2Ca->f06 = (rand() & 0x3f) + 128;
                    local_2Ca->f02 = 0;
                    local_2Ca->f08 = 0;
                }
            }
        }
        if (local_34c->f02 == 91) {
            local_34c->f00 = 0xffff;
        }
        local_34c->f02++;
    }
}

/* @draft 0x005AF635 ff7 func_005AF635 */
void func_005AF635(void)
{
    int local_90i[8];
    int local_70[8];
    int local_50h[8];
    int local_30f;
    S_005AF635_m2C *local_2Cj;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int unused_18l;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_2Cj = (S_005AF635_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E9600 = func_00688905(0, D_00BCE02C);
    func_00429328(D_00BCBC34, 12, (S_00663133_8 *)(int)local_70);
    func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(int)local_70, (S_00663133_8 *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)local_50h);
    func_006631C7((S_00660E0B_8 *)(int)local_50h);
    func_0066298C((P_009E5084 *)D_008E95F8, (P_00A21A58 *)(int)&local_10n, (int *)(int)&local_30f);
    func_00429328(D_00BCBC34, 17, (S_00663133_8 *)(int)local_90i);
    func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(int)local_90i, (S_00663133_8 *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)local_50h);
    func_006631C7((S_00660E0B_8 *)(int)local_50h);
    func_0066298C((P_009E5084 *)D_008E95F8, (P_00A21A58 *)(int)&local_24e, (int *)(int)&local_30f);
    local_2Cj->f08 = (local_10n + local_24e) / 2;
    local_2Cj->f0A = (local_Cj + local_20b) / 2;
    local_2Cj->f0C = (local_8h + local_1Cf) / 2;
    local_28 = local_2Cj->f02;
    if (local_28 < 10) {
        local_14a = local_28 * 0x800 / 10;
    } else {
        local_28 -= 10;
        if (local_28 < 30) {
            local_14a = 0x800;
        } else {
            local_28 -= 30;
            if (local_28 < 10) {
                local_14a = local_28 * -0x800 / 10 + 0x800;
            } else {
                local_2Cj->f00 = 0xffff;
                return;
            }
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_2Cj + 8), local_14a, 0);
    D_00BCBC2C = func_005D1B14((S_005D1B14_8 *)&D_008E9600, D_00BD27D8 + 112, 12, D_00BCBC2C);
    if (!D_00DB2454) {
        local_2Cj->f02++;
    }
}

/* @draft 0x005AF81A ff7 func_005AF81A */
void func_005AF81A(void)
{
    int local_34h[8];
    S_005AF81A_m14 *local_14g;
    int unused_10o;
    S_005AF81A_mC *local_Cg;
    s16 local_8g[2];
    s16 local_4i;

    local_Cg = (S_005AF81A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!(local_Cg->f02 % 1)) {
        D_00BCE032 = local_Cg->f10;
        func_00662598((P_009E5084 *)D_00BCE030, (S_005D2B8F_C *)(int)local_34h);
        func_006617FF((S_005D2B8F_C *)(int)local_34h, (P_009E5084 *)((int)local_Cg + 8), (P_00BADF18 *)(int)local_8g);
        local_8g[0] += D_00BD2828[local_Cg->f04].f166;
        local_8g[1] += D_00BD2828[local_Cg->f04].f168;
        local_4i += D_00BD2828[local_Cg->f04].f16A;
        local_14g = (S_005AF81A_m14 *)(func_005BEBC0((int)func_005AF9EF) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_14g + 8) = *(Block8 *)local_8g;
        if (local_Cg->f02 & 1) {
            local_14g->f14 = func_00688985(1, D_00BCE02C);
            local_14g->f18 = func_00688945(1, D_00BCE02C);
        } else {
            local_14g->f14 = func_00688985(2, D_00BCE02C);
            local_14g->f18 = func_00688945(2, D_00BCE02C);
        }
        local_14g->f1C = 0x1000;
    }
    local_Cg->f10 = local_Cg->f10 + local_Cg->f12 & 0xfff;
    local_Cg->f0A -= -33;
    local_Cg->f02++;
    if (local_Cg->f02 >= 30) {
        func_005C00C8(local_Cg->f04);
        local_Cg->f00 = 0xffff;
    }
}

/* @draft 0x005AF9EF ff7 func_005AF9EF */
void func_005AF9EF(void)
{
    S_005AF9EF_m4 *local_4i;

    local_4i = (S_005AF9EF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E9610 = local_4i->f14;
    D_008E9614 = local_4i->f18;
    D_008E961C = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), local_4i->f1C, 0);
    D_00BCBC2C = func_005D1F6B((S_005D1F6B_8 *)&D_008E9610, D_00BD27D8 + 112, 12, D_00BCBC2C);
    if (!D_00DB2454 && D_008E9610) {
        local_4i->f02++;
        if (local_4i->f02 >= *(int *)((char *)*D_008E9610 + 4)) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005AFAAD ff7 func_005AFAAD */
void func_005AFAAD(void)
{
    int local_Cb;
    int local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 0;
    for (local_8 = 0; local_8 < 100; local_8++) {
        if (D_00BCBC38[local_8].f00) {
            func_005AFB27((S_005AFB27_8 *)(local_8 * 92 + (int)&D_00BCBC38[0].f00));
            local_Cb++;
        }
    }
    if (!local_Cb) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x005AFB27 ff7 func_005AFB27 */
void func_005AFB27(S_005AFB27_8 *arg0)
{
    int local_2Cp[11];

    if (!D_00DB2454 && (D_00BCE03A = arg0->f04, func_00662598((P_009E5084 *)D_00BCE038, (S_005D2B8F_C *)(int)local_2Cp), func_006617FF((S_005D2B8F_C *)(int)local_2Cp, (P_009E5084 *)((int)arg0 + 12), (P_00BADF18 *)(arg0->f02 * 8 + (int)arg0 + 28)), *(s16 *)((char *)arg0 + arg0->f02 * 8 + 28) += D_00BCE028->f00, *(s16 *)((char *)arg0 + arg0->f02 * 8 + 30) += D_00BCE028->f02, *(s16 *)((char *)arg0 + arg0->f02 * 8 + 32) += D_00BCE028->f04, arg0->f02 = arg0->f02 + 1 & 7, arg0->f04 = arg0->f04 + arg0->f06 & 0xfff, arg0->f0C -= arg0->f0C >> 2, arg0->f0E -= arg0->f0E >> 3, (++arg0->f08) > 19)) {
        arg0->f00 = 0;
    } else {
        func_005AFC93(arg0);
    }
}

/* @draft 0x005AFC93 ff7 func_005AFC93 */
void func_005AFC93(S_005AFB27_8 *arg0)
{
    P_00824EA0 *local_44i;
    int local_40k;
    s16 local_3Ck[2];
    s16 local_38h;
    s16 local_34f[2];
    s16 local_30g;
    s16 local_2Cg[2];
    s16 local_28e;
    int local_24b;
    s16 local_20c[2];
    s16 local_1Cc;
    S_005AFC93_m18 *local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_Ck = 0x3a000000;
    if (arg0->f08 <= 8) {
        local_14n = arg0->f08;
    } else if (arg0->f08 <= 12) {
        local_14n = 8;
    } else if (arg0->f08 <= 20) {
        local_14n = 20 - arg0->f08;
    } else {
        return;
    }
    if (local_14n < 2) {
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        local_8i = local_14n * 20;
        local_40k = arg0->f02 - local_14n & 7;
        for (local_24b = 1; local_24b < local_14n; local_24b++) {
            local_2Cg[0] = *(s16 *)((char *)arg0 + local_40k * 8 + 28);
            local_20c[0] = local_2Cg[0];
            local_20c[1] = *(s16 *)((char *)arg0 + local_40k * 8 + 30) - local_8i;
            local_2Cg[1] = *(s16 *)((char *)arg0 + local_40k * 8 + 30) + local_8i;
            local_28e = *(s16 *)((char *)arg0 + local_40k * 8 + 32);
            local_1Cc = local_28e;
            local_40k = local_40k + 1 & 7;
            local_8i -= 20;
            local_3Ck[0] = *(s16 *)((char *)arg0 + local_40k * 8 + 28);
            local_34f[0] = local_3Ck[0];
            local_34f[1] = *(s16 *)((char *)arg0 + local_40k * 8 + 30) - local_8i;
            local_3Ck[1] = *(s16 *)((char *)arg0 + local_40k * 8 + 30) + local_8i;
            local_38h = *(s16 *)((char *)arg0 + local_40k * 8 + 32);
            local_30g = local_38h;
            local_18a = (S_005AFC93_m18 *)D_00BCBC2C;
            local_44i = func_0066767F((P_00A2AB88 *)(int)local_20c, (S_006672BF_C *)(int)local_2Cg, (S_006672BF_10 *)(int)local_34f, (S_006672BF_14 *)(int)local_3Ck, (int)&local_4i, (int *)(int)&local_10o);
            if ((int)local_44i > 0) {
                local_18a->f00 = 0x8000000;
                local_18a->f0C = local_Ck;
                local_18a->f04 = local_Ck;
                local_Ck += 0x101010;
                local_18a->f1C = local_Ck;
                local_18a->f14 = local_Ck;
                func_00669EEE((S_00669EEE_m64 *)local_18a);
            }
        }
    }
}

/* @draft 0x005AFE8B ff7 func_005AFE8B */
S_005AF3FE_m2C *func_005AFE8B(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        if (!D_00BCBC38[local_4i].f00) {
            D_00BCBC38[local_4i].f00 = 1;
            return (S_005AF3FE_m2C *)(local_4i * 92 + (int)&D_00BCBC38[0].f00);
        }
    }
    return 0;
}

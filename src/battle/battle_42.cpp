#include "game.h"

/* @draft 0x005D4F00 ff7 func_005D4F00 */
void func_005D4F00(int arg0, int arg1)
{
    D_00C110C0 = (S_005D51D6_m18 *)D_00D7FB00;
    D_008F5098 = 16;
    D_00C110C4 = 0;
    func_005D4F31(arg0, arg1);
}

/* @draft 0x005D4F31 ff7 func_005D4F31 */
void func_005D4F31(int arg0, int arg1)
{
    int local_4i;

    func_005BFCAE(arg0, arg1, 4, (int)func_005D4F7C);
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00C10120[local_4i].f00 = 0;
    }
}

/* @draft 0x005D4F7C ff7 func_005D4F7C */
void func_005D4F7C(int arg0)
{
    S_005D4F7C_m4 *local_4i;

    local_4i = (S_005D4F7C_m4 *)(func_005BEBC0((int)func_005D4FE2) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    func_00430CA2(163, arg0, 64);
}

/* @draft 0x005D4FE2 ff7 func_005D4FE2 */
void func_005D4FE2(void)
{
    S_005D4FE2_mC *local_Cb;
    s16 local_8;
    S_005D4FE2_m4 *local_4i;

    local_4i = (S_005D4FE2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D518C();
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 >= 0 && (local_4i->f02 < 16 && !(local_4i->f02 % 2))) {
            local_Cb = (S_005D4FE2_mC *)(func_005BEBC0((int)func_005D549D) * 32 + (int)&D_00BECDC8[0].f00);
            local_8 = D_008F50D0[local_4i->f02 >> 1] * 128;
            local_Cb->f04 = local_4i->f0C;
            local_Cb->f06 = local_4i->f0E + local_8 + rand() % 100 + (-562);
            local_Cb->f08 = local_4i->f10;
            local_Cb->f16 = (func_00661FF8(local_8 * 2) * 600 >> 12) + 200;
            local_Cb->f18 = (func_00661FF8(local_8 * 2) * 5 >> 12) + 5;
            local_Cb->f14 = rand() % 0x1000;
        }
        if (local_4i->f02 == 50) {
            func_005C00C8(local_4i->f1C);
        }
        if (local_4i->f02 > 44) {
            D_008F5098--;
        }
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            D_00C110C4 = 1;
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D518C ff7 func_005D518C */
void func_005D518C(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_00C10120[local_4i].f00) {
            func_005D51D6((S_005D51D6_8 *)(local_4i * 20 + (int)&D_00C10120[0].f00));
        }
    }
}

/* @draft 0x005D51D6 ff7 func_005D51D6 */
void func_005D51D6(S_005D51D6_8 *arg0)
{
    u8 local_48i[8];
    P_00824EA0 *local_40k;
    int unused_3Cg;
    s16 local_38h[2];
    s16 local_34f;
    s16 local_30g[2];
    s16 local_2Cg;
    s16 local_28e[2];
    s16 local_24b;
    s16 local_20c[2];
    s16 local_1Cc;
    S_005D51D6_m18 *local_18a;
    int local_14n;
    int local_10o;
    s16 local_Ck;
    s16 local_8i;
    int local_4i;

    local_10o = 0x3a000000;
    local_Ck = 50;
    local_8i = 50;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_20c[0] = arg0->f04;
    local_20c[1] = arg0->f06 - local_Ck;
    local_1Cc = arg0->f08;
    local_28e[0] = arg0->f0C;
    local_28e[1] = arg0->f0E - local_8i;
    local_24b = arg0->f10;
    local_30g[0] = arg0->f04;
    local_30g[1] = arg0->f06 + local_Ck;
    local_2Cg = arg0->f08;
    local_38h[0] = arg0->f0C;
    local_38h[1] = arg0->f0E + local_8i;
    local_34f = arg0->f10;
    local_18a = D_00C110C0;
    local_40k = func_0066767F((P_00A2AB88 *)(int)local_20c, (S_006672BF_C *)(int)local_28e, (S_006672BF_10 *)(int)local_30g, (S_006672BF_14 *)(int)local_38h, (int)&local_4i, (int *)(int)&local_14n);
    if ((int)local_40k > 0) {
        local_48i[4] = D_008F50A0[arg0->f02 % 7].f00 * D_008F5098 >> 1;
        local_48i[5] = D_008F50A0[arg0->f02 % 7].f02 * D_008F5098 >> 1;
        local_48i[6] = D_008F50A0[arg0->f02 % 7].f04 * D_008F5098 >> 1;
        local_48i[0] = D_008F50A0[(arg0->f02 + 1) % 7].f00 * D_008F5098 >> 1;
        local_48i[1] = D_008F50A0[(arg0->f02 + 1) % 7].f02 * D_008F5098 >> 1;
        local_48i[2] = D_008F50A0[(arg0->f02 + 1) % 7].f04 * D_008F5098 >> 1;
        local_18a->f00 = 0x8000000;
        local_18a->f14 = local_10o | local_48i[4] | local_48i[5] * 256 | local_48i[6] << 16;
        local_18a->f04 = local_18a->f14;
        local_18a->f1C = local_10o | local_48i[0] | local_48i[1] * 256 | local_48i[2] << 16;
        local_18a->f0C = local_18a->f1C;
        func_00669EEE((S_00669EEE_m64 *)local_18a);
    }
    if (D_00DB2454) {
    } else {
        arg0->f02 += 2;
        if (arg0->f02 >= 16) {
            arg0->f00 = 0;
        }
    }
}

/* @draft 0x005D549D ff7 func_005D549D */
void func_005D549D(void)
{
    s16 local_1Ck;
    s16 local_18f;
    s16 local_14d;
    s16 local_10c;
    s16 local_Ch;
    S_005D549D_m8 *local_8g;
    S_005D549D_m4 *local_4i;

    local_8g = (S_005D549D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_Ch = 0; local_Ch < 2; local_Ch++) {
            local_1Ck = func_00661FBD(local_8g->f14) * local_8g->f16 >> 12;
            local_18f = func_00661FF8(local_8g->f14) * local_8g->f16 >> 12;
            local_8g->f14 += 256;
            local_8g->f16 += local_8g->f18;
            local_14d = func_00661FBD(local_8g->f14) * local_8g->f16 >> 12;
            local_10c = func_00661FF8(local_8g->f14) * local_8g->f16 >> 12;
            local_4i = func_005D563A();
            if (local_4i) {
                local_4i->f04 = local_14d + local_8g->f04;
                local_4i->f06 = local_8g->f06;
                local_4i->f08 = local_10c + local_8g->f08;
                local_4i->f0C = local_1Ck + local_8g->f04;
                local_4i->f0E = local_8g->f06;
                local_4i->f10 = local_18f + local_8g->f08;
                local_4i->f02 = 1 - local_Ch;
            }
        }
        if (D_00C110C4) {
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D563A ff7 func_005D563A */
S_005D549D_m4 *func_005D563A(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00C10120[local_4i].f00) {
            D_00C10120[local_4i].f00 = 1;
            return (S_005D549D_m4 *)(local_4i * 20 + (int)&D_00C10120[0].f00);
        }
    }
    return 0;
}

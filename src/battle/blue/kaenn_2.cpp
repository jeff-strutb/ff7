#include "game.h"

/* @draft 0x0058BC80 ff7 func_0058BC80 */
void func_0058BC80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BAF838) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008AA168;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("BLUE/KAENN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BAF838, local_18e);
        func_0073F54D(D_008AA160);
    }
}

/* @draft 0x0058BD21 ff7 func_0058BD21 */
void func_0058BD21(int arg0, int arg1)
{
    func_0058BC80();
    D_00BADF30 = 0;
    func_0058BED2(arg0, arg1);
    func_005BFF63(32, func_005C00A2(arg0), 478);
}

/* @draft 0x0058BD61 ff7 func_0058BD61 */
void func_0058BD61(int arg0, int arg1)
{
    func_0058BC80();
    D_00BADF30 = 1;
    func_0058BED2(D_00BEE7A8, arg1);
    func_005BFF63(32, func_005C00A2(D_00BEE7A8), 506);
}

/* @draft 0x0058BDA9 ff7 func_0058BDA9 */
void func_0058BDA9(int arg0, int arg1)
{
    func_0058BC80();
    D_00BADF30 = 1;
    func_0058C5A8(D_00BEE7A8, arg1);
    func_005BFF63(32, func_005C00A2(D_00BEE7A8), 506);
}

/* @draft 0x0058BDF1 ff7 func_0058BDF1 */
void func_0058BDF1(int arg0, int arg1)
{
    func_0058BC80();
    D_00BADF30 = 0;
    func_0058C674(arg0, arg1);
    func_005BFF63(32, func_005C00A2(arg0), 478);
}

/* @draft 0x0058BE31 ff7 func_0058BE31 */
void func_0058BE31(int arg0, int arg1)
{
    func_0058BC80();
    D_00BADF30 = 1;
    func_0058C674(arg0, arg1);
}

/* @draft 0x0058BE55 ff7 func_0058BE55 */
void func_0058BE55(int arg0, int arg1)
{
    func_0058BC80();
    D_00BADF30 = 2;
    func_0058C674(arg0, arg1);
    func_005BFF63(33, func_005C00A2(arg0), 0);
}

/* @draft 0x0058BE92 ff7 func_0058BE92 */
void func_0058BE92(int arg0, int arg1)
{
    func_0058BC80();
    D_00BADF30 = 0;
    func_0058C9C0(arg0, arg1);
    func_005BFF63(32, func_005C00A2(arg0), 478);
}

/* @draft 0x0058BED2 ff7 func_0058BED2 */
void func_0058BED2(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_0058BEEE);
}

/* @draft 0x0058BEEE ff7 func_0058BEEE */
void func_0058BEEE(int arg0, int arg1)
{
    S_0058BEEE_m14 *local_14i;
    int unused_10o[2];
    s16 local_8e[2];
    s16 local_4i;

    local_14i = (S_0058BEEE_m14 *)(func_005BEBC0((int)func_0058BF9E) * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8e);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_14i + 4));
    local_14i->f0C = local_8e[0] - local_14i->f04;
    local_14i->f0E = local_8e[1] - local_14i->f06;
    local_14i->f10 = local_4i - local_14i->f08;
}

/* @draft 0x0058BF9E ff7 func_0058BF9E */
void func_0058BF9E(void)
{
    S_0058BF9E_m4 *local_4i;

    local_4i = (S_0058BF9E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_0058C32E();
            func_005BEBC0((int)func_0058C07C);
        }
        if (local_4i->f02 >= 0 && local_4i->f02 < 18) {
            func_0058C362((S_0058C362_8 *)((int)local_4i + 4), (P_00BADF18 *)((int)local_4i + 12), local_4i->f02, 4);
        }
        if (local_4i->f02 == 30) {
            func_005C00C8(local_4i->f00);
        }
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
            func_0073BF7B(478, 15);
            func_0073BF7B(506, 15);
        }
        local_4i->f02++;
    }
}

/* @draft 0x0058C07C ff7 func_0058C07C */
void func_0058C07C(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 200; local_Cb++) {
        if (D_00BADF38[local_Cb].f00 != -1) {
            func_0058C106((S_0058C106_8 *)(local_Cb * 32 + (int)&D_00BADF38[0].f00));
            local_4i++;
        }
    }
    if (!local_4i && D_00BF756C <= 2) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x0058C106 ff7 func_0058C106 */
void func_0058C106(S_0058C106_8 *arg0)
{
    int local_8a;
    int local_4i;

    if (!(D_00BADF24 & 1)) {
        D_00BADF24 |= 1;
        D_00BADF2C = (P_009E5084 *)func_00660AC0(0);
    }
    D_008AA190 = func_00688985(0, D_00BAF838);
    D_008AA194 = func_00688945(0, D_00BAF838);
    if (D_008AA190) {
        D_008AA190->f20 = func_00688945(0, D_00BAF838);
        *(int *)((char *)D_008AA190 + 36) = (int)func_00688945(1, D_00BAF838);
    }
    local_4i = func_00661FF8(arg0->f1A * arg0->f02 / 20);
    D_00BADF2C->f00 = arg0->f04 + (arg0->f0C * local_4i >> 12);
    local_8a = arg0->f14 < 0 ? arg0->f14 : arg0->f14 / 4;
    D_00BADF2C->f02 = arg0->f06 + (arg0->f0E * local_4i >> 12) + arg0->f14;
    D_00BADF2C->f04 = arg0->f08 + (arg0->f10 * local_4i >> 12);
    D_008AA19C = arg0->f02 * 10 / arg0->f1E | 0x8000;
    D_008AA19E = arg0->f1C;
    func_005D2AB4(D_00BADF2C, 0x1800, -384);
    D_00BADF1C = func_005D1F6B((S_005D1F6B_8 *)&D_008AA190, D_00BD27D8 + 112, 12, D_00BADF1C);
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 >= arg0->f1E) {
            arg0->f00 = 0xffff;
        } else {
            arg0->f14 += arg0->f16;
            arg0->f16 += arg0->f18;
        }
    }
}

/* @draft 0x0058C32E ff7 func_0058C32E */
void func_0058C32E(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00BADF38[local_4i].f00 = 0xffff;
    }
}

/* @draft 0x0058C362 ff7 func_0058C362 */
void func_0058C362(S_0058C362_8 *arg0, P_00BADF18 *arg1, int arg2, int arg3)
{
    int local_14i;
    int local_10d;
    S_0058C362_mC *local_Cf;
    int local_8f;
    int local_4i;

    for (local_8f = 0; local_8f < arg3; local_8f++) {
        local_Cf = func_0058C544();
        local_Cf->f1E = rand() % 15 + 10;
        local_Cf->f04 = arg0->f00 + rand() % 200 + (-100);
        local_Cf->f06 = arg0->f02 + rand() % 200 + (-100);
        local_Cf->f08 = arg0->f04 + rand() % 200 + (-100);
        local_4i = (func_00661FF8((arg2 << 12) / 6) * 0x400 >> 12) + rand() % 0x400 + 0xe00;
        local_Cf->f0C = arg1->f00 * local_4i >> 12;
        local_Cf->f0E = arg1->f02 * local_4i >> 12;
        local_Cf->f10 = arg1->f04 * local_4i >> 12;
        local_Cf->f14 = 0;
        local_Cf->f16 = 75;
        if (0) {
            local_10d = 20;
        } else {
            local_10d = rand() % 15 + 5;
        }
        local_Cf->f18 = -local_10d;
        if (0) {
            local_14i = 0x5c0;
        } else {
            local_14i = rand() % 384 + 0x440;
        }
        local_Cf->f1A = local_14i;
        switch (D_00BADF30) {
        case 0:
            local_Cf->f1C = 0;
            break;
        case 1:
            local_Cf->f1C = 64;
            break;
        case 2:
            local_Cf->f1C = D_00BAF83C;
        }
    }
    D_00BAF83C ^= 0x40;
}

/* @draft 0x0058C544 ff7 func_0058C544 */
S_0058C362_mC *func_0058C544(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_00BADF38[local_4i].f00 == -1) {
            D_00BADF38[local_4i].f00 = 0;
            D_00BADF38[local_4i].f02 = 0;
            return (S_0058C362_mC *)(local_4i * 32 + (int)&D_00BADF38[0].f00);
        }
    }
    return 0;
}

/* @draft 0x0058C5A8 ff7 func_0058C5A8 */
void func_0058C5A8(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_0058C5C4);
}

/* @draft 0x0058C5C4 ff7 func_0058C5C4 */
void func_0058C5C4(int arg0, int arg1)
{
    S_0058C5C4_m14 *local_14i;
    int unused_10o[2];
    s16 local_8e[2];
    s16 local_4i;

    local_14i = (S_0058C5C4_m14 *)(func_005BEBC0((int)func_0058BF9E) * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8e);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_14i + 4));
    local_14i->f0C = local_8e[0] - local_14i->f04;
    local_14i->f0E = local_8e[1] - local_14i->f06;
    local_14i->f10 = local_4i - local_14i->f08;
}

/* @draft 0x0058C674 ff7 func_0058C674 */
void func_0058C674(int arg0, int arg1)
{
    S_0058C674_m14 *local_14i;
    s16 local_10d[2];
    s16 local_Cf;
    s16 local_8f[2];
    s16 local_4i;

    func_005BFE39(D_00BADF20 = arg0, (S_005BFE39_C *)(int)local_8f);
    local_8f[1] = 0xfe0c;
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)(int)local_10d);
    local_8f[0] -= local_10d[0];
    local_8f[1] -= local_10d[1];
    local_4i -= local_Cf;
    local_14i = (S_0058C674_m14 *)(func_005BEBC0((int)func_0058C72C) * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = arg1;
    *(Block8 *)((char *)local_14i + 12) = *(Block8 *)local_8f;
    local_14i->f14 = 512;
    local_14i->f16 = 0xffc8;
}

/* @draft 0x0058C72C ff7 func_0058C72C */
void func_0058C72C(void)
{
    int local_8a;
    S_0058C72C_m4 *local_4i;

    local_4i = (S_0058C72C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BADF14 & 1)) {
        D_00BADF14 |= 1;
        D_00BADF10 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_0058C32E();
            func_005BEBC0((int)func_0058C07C);
        }
        if (local_4i->f02 >= 0 && local_4i->f02 < 18) {
            D_00BADF10->f00 = 0;
            D_00BADF10->f02 = local_4i->f14;
            D_00BADF10->f04 = 0;
            func_00662598((P_009E5084 *)D_00BADF10, (S_005D2B8F_C *)((int)D_00BADF10 + 16));
            func_006617FF((S_005D2B8F_C *)((int)D_00BADF10 + 16), (P_009E5084 *)((int)local_4i + 12), D_00BADF10);
            func_005D2D70(local_4i->f00, D_00BD2828[local_4i->f00].f33, (P_00BADF18 *)((int)D_00BADF10 + 8));
            func_0058C362((S_0058C362_8 *)((int)D_00BADF10 + 8), D_00BADF10, local_4i->f02, 4);
            D_00BADF10->f00 = 0;
            D_00BADF10->f02 = -local_4i->f14;
            D_00BADF10->f04 = 0;
            func_00662598((P_009E5084 *)D_00BADF10, (S_005D2B8F_C *)((int)D_00BADF10 + 16));
            func_006617FF((S_005D2B8F_C *)((int)D_00BADF10 + 16), (P_009E5084 *)((int)local_4i + 12), D_00BADF10);
            func_005D2D70(local_4i->f00, D_00BD2828[local_4i->f00].f34, (P_00BADF18 *)((int)D_00BADF10 + 8));
            func_0058C362((S_0058C362_8 *)((int)D_00BADF10 + 8), D_00BADF10, local_4i->f02, 4);
            local_4i->f14 += local_4i->f16;
        }
        if (local_4i->f02 == 30) {
            for (local_8a = 0; local_8a < 10; local_8a++) {
                if (D_00BADF20 & 1 << local_8a) {
                    func_005C00C8(local_8a);
                }
            }
        }
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
            func_0073BF7B(478, 15);
            func_0073BF7B(506, 15);
        }
        local_4i->f02++;
    }
}

/* @draft 0x0058C9C0 ff7 func_0058C9C0 */
void func_0058C9C0(int arg0, int arg1)
{
    S_0058C9C0_m14 *local_14i;
    s16 local_10d[2];
    s16 local_Cf;
    s16 local_8f[2];
    s16 local_4i;

    func_005BFE39(D_00BADF20 = arg0, (S_005BFE39_C *)(int)local_8f);
    local_8f[1] = 0xfe0c;
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)(int)local_10d);
    local_8f[0] -= local_10d[0];
    local_8f[1] -= local_10d[1];
    local_4i -= local_Cf;
    local_14i = (S_0058C9C0_m14 *)(func_005BEBC0((int)func_0058CA78) * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = arg1;
    *(Block8 *)((char *)local_14i + 12) = *(Block8 *)local_8f;
    local_14i->f14 = 512;
    local_14i->f16 = 0xffc8;
}

/* @draft 0x0058CA78 ff7 func_0058CA78 */
void func_0058CA78(void)
{
    int local_28g[8];
    int local_8;
    S_0058CA78_m4 *local_4i;

    local_4i = (S_0058CA78_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BADF28 & 1)) {
        D_00BADF28 |= 1;
        D_00BADF18 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_0058C32E();
            func_005BEBC0((int)func_0058C07C);
        }
        if (local_4i->f02 >= 0 && local_4i->f02 < 18) {
            func_00429328(local_4i->f00, 2, (S_00663133_8 *)(int)local_28g);
            func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(int)local_28g, (S_00663133_8 *)((int)D_00BADF18 + 48));
            func_00663133((S_00663133_8 *)((int)D_00BADF18 + 48));
            func_006631C7((S_00660E0B_8 *)((int)D_00BADF18 + 48));
            func_0066298C((P_009E5084 *)D_008AA1A0, (P_00A21A58 *)((int)D_00BADF18 + 16), (int *)((int)D_00BADF18 + 108));
            func_0066298C((P_009E5084 *)D_008AA1A8, (P_00A21A58 *)((int)D_00BADF18 + 32), (int *)((int)D_00BADF18 + 108));
            D_00BADF18->f00 = 0;
            D_00BADF18->f02 = local_4i->f14;
            D_00BADF18->f04 = 0;
            func_00662598((P_009E5084 *)D_00BADF18, (S_005D2B8F_C *)((int)D_00BADF18 + 48));
            func_006617FF((S_005D2B8F_C *)((int)D_00BADF18 + 48), (P_009E5084 *)((int)local_4i + 12), D_00BADF18);
            D_00BADF18->f08 = D_00BADF18->f10;
            D_00BADF18->f0A = D_00BADF18->f14;
            D_00BADF18->f0C = D_00BADF18->f18;
            func_0058C362((S_0058C362_8 *)((int)D_00BADF18 + 8), D_00BADF18, local_4i->f02, 4);
            D_00BADF18->f00 = 0;
            D_00BADF18->f02 = -local_4i->f14;
            D_00BADF18->f04 = 0;
            func_00662598((P_009E5084 *)D_00BADF18, (S_005D2B8F_C *)((int)D_00BADF18 + 48));
            func_006617FF((S_005D2B8F_C *)((int)D_00BADF18 + 48), (P_009E5084 *)((int)local_4i + 12), D_00BADF18);
            D_00BADF18->f08 = D_00BADF18->f20;
            D_00BADF18->f0A = D_00BADF18->f24;
            D_00BADF18->f0C = D_00BADF18->f28;
            func_0058C362((S_0058C362_8 *)((int)D_00BADF18 + 8), D_00BADF18, local_4i->f02, 4);
            local_4i->f14 += local_4i->f16;
        }
        if (local_4i->f02 == 30) {
            for (local_8 = 0; local_8 < 10; local_8++) {
                if (D_00BADF20 & 1 << local_8) {
                    func_005C00C8(local_8);
                }
            }
        }
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
            func_0073BF7B(478, 15);
            func_0073BF7B(506, 15);
        }
        local_4i->f02++;
    }
}

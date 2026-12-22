#include "game.h"

/* @draft 0x004D3E80 ff7 func_004D3E80 */
void func_004D3E80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B2A780) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_00824E78;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("BLUE/KAENN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B2A780, local_18e);
    }
}

/* @draft 0x004D3F10 ff7 func_004D3F10 */
void func_004D3F10(int arg0, int arg1)
{
    func_004D3E80();
    func_004D3F2A(arg0, arg1);
}

/* @draft 0x004D3F2A ff7 func_004D3F2A */
void func_004D3F2A(int arg0, int arg1)
{
    D_00B28E68 = arg0;
    D_00B28E70 = arg1;
    func_005BEBC0((int)func_004D3F4D);
}

/* @draft 0x004D3F4D ff7 func_004D3F4D */
void func_004D3F4D(void)
{
    int local_28g[8];
    int local_8;
    S_004D3F4D_m4 *local_4i;

    local_4i = (S_004D3F4D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B28E60 & 1)) {
        D_00B28E60 |= 1;
        D_00B28E78 = (P_00B28E78 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_004D44C7();
            func_005BEBC0((int)func_004D4201);
        }
        if (!local_4i->f02) {
            func_005BFF63(32, 64, 136);
        }
        if (local_4i->f02 >= 0 && local_4i->f02 < 58) {
            func_00429328(D_00B28E70, 2, (S_00663133_8 *)(int)local_28g);
            func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(int)local_28g, (S_00663133_8 *)((int)D_00B28E78 + 32));
            func_00663133((S_00663133_8 *)((int)D_00B28E78 + 32));
            func_006631C7((S_00660E0B_8 *)((int)D_00B28E78 + 32));
            for (local_8 = 0; local_8 < 4; local_8++) {
                func_0066298C((P_009E5084 *)((int)&D_00824EB0[0].f00 + local_8 * 8), (P_00A21A58 *)((int)D_00B28E78 + 16), (int *)((int)D_00B28E78 + 64));
                D_00B28E78->f00 = D_00B28E78->f10;
                D_00B28E78->f02 = D_00B28E78->f14;
                D_00B28E78->f04 = D_00B28E78->f18;
                D_00B28E78->f08 = D_00824EB0[local_8].f00 * 8;
                D_00B28E78->f0A = D_00824EB0[local_8].f02 * 8;
                D_00B28E78->f0C = 0x960;
                func_0066189E((P_009E5084 *)((int)D_00B28E78 + 8), (P_00A21A58 *)((int)D_00B28E78 + 16));
                D_00B28E78->f08 = D_00B28E78->f10;
                D_00B28E78->f0A = D_00B28E78->f14;
                D_00B28E78->f0C = D_00B28E78->f18;
                func_004D44FB(D_00B28E78, (S_004D44FB_C *)((int)D_00B28E78 + 8), local_4i->f02, 2);
            }
        }
        if (local_4i->f02 == 50) {
            for (local_8 = 0; local_8 < 10; local_8++) {
                if (D_00B28E68 & 1 << local_8) {
                    func_005C00C8(local_8);
                }
            }
        }
        if (local_4i->f02 == 78) {
            func_005BFF63(32, 64, 0);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004D4201 ff7 func_004D4201 */
void func_004D4201(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 200; local_Cb++) {
        if (D_00B28E80[local_Cb].f00 != -1) {
            func_004D428B((S_004D428B_8 *)(local_Cb * 32 + (int)&D_00B28E80[0].f00));
            local_4i++;
        }
    }
    if (!local_4i && D_00BF756C <= 2) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x004D428B ff7 func_004D428B */
void func_004D428B(S_004D428B_8 *arg0)
{
    int local_8a;
    int local_4i;

    if (!(D_00B28E6C & 1)) {
        D_00B28E6C |= 1;
        D_00B28E74 = (P_009E5084 *)func_00660AC0(0);
    }
    D_00824EA0 = func_00688985(0, D_00B2A780);
    D_00824EA4 = func_00688945(0, D_00B2A780);
    if (D_00824EA0) {
        D_00824EA0->f20 = func_00688945(0, D_00B2A780);
        *(int *)((char *)D_00824EA0 + 36) = (int)func_00688945(1, D_00B2A780);
    }
    local_4i = func_00661FF8(arg0->f1A * arg0->f02 / 20);
    local_8a = arg0->f14 < 0 ? arg0->f14 : arg0->f14 / 4;
    D_00B28E74->f02 = arg0->f06 + (arg0->f0E * local_4i >> 12) + arg0->f14;
    if (D_00B28E74->f02 > 0) {
        D_00B28E74->f02 = -rand() % 100;
    }
    D_00B28E74->f00 = arg0->f04 + (arg0->f0C * local_4i >> 12);
    D_00B28E74->f04 = arg0->f08 + (arg0->f10 * local_4i >> 12);
    D_00824EAC = arg0->f02 * 10 / arg0->f1E;
    func_005D2AB4(D_00B28E74, 0x1800, -384);
    D_00B28E64 = func_005D1F6B((S_005D1F6B_8 *)&D_00824EA0, D_00BD27D8 + 112, 12, D_00B28E64);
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

/* @draft 0x004D44C7 ff7 func_004D44C7 */
void func_004D44C7(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B28E80[local_4i].f00 = 0xffff;
    }
}

/* @draft 0x004D44FB ff7 func_004D44FB */
void func_004D44FB(P_00B28E78 *arg0, S_004D44FB_C *arg1, int arg2, int arg3)
{
    int local_14i;
    int local_10d;
    S_004D44FB_mC *local_Cf;
    int local_8f;
    int local_4i;

    for (local_8f = 0; local_8f < arg3; local_8f++) {
        local_Cf = func_004D4692();
        local_Cf->f1E = rand() % 15 + 10;
        local_Cf->f04 = arg0->f00 + rand() % 100 + (-50);
        local_Cf->f06 = arg0->f02 + rand() % 100 + (-50);
        local_Cf->f08 = arg0->f04 + rand() % 100 + (-50);
        local_4i = (func_00661FF8((arg2 << 12) / 6) * 0x400 >> 12) + rand() % 0x400 + 0xe00;
        local_Cf->f0C = arg1->f00 * local_4i >> 12;
        local_Cf->f0E = arg1->f02 * local_4i >> 12;
        local_Cf->f10 = arg1->f04 * local_4i >> 12;
        local_Cf->f14 = 0;
        local_Cf->f16 = 75;
        if (0) {
            local_10d = 10;
        } else {
            local_10d = rand() % 5 + 5;
        }
        local_Cf->f18 = -local_10d;
        if (0) {
            local_14i = 0x480;
        } else {
            local_14i = rand() % 128 + 0x400;
        }
        local_Cf->f1A = local_14i;
    }
}

/* @draft 0x004D4692 ff7 func_004D4692 */
S_004D44FB_mC *func_004D4692(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_00B28E80[local_4i].f00 == -1) {
            D_00B28E80[local_4i].f00 = 0;
            D_00B28E80[local_4i].f02 = 0;
            return (S_004D44FB_mC *)(local_4i * 32 + (int)&D_00B28E80[0].f00);
        }
    }
    return 0;
}

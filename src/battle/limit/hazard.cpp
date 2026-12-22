#include "game.h"

/* @draft 0x00466900 ff7 func_00466900 */
void func_00466900(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A334D4) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007E3560;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/HAZARD", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A334D4, local_18e);
        func_0073F54D("05~");
    }
}

/* @draft 0x004669A1 ff7 func_004669A1 */
int func_004669A1(int arg0, int arg1)
{
    func_00466900();
    D_00A33100 = (S_004671C6_m14 *)D_00D7FB00;
    func_004669C7(arg0, arg1);
    return 0;
}

/* @draft 0x004669C7 ff7 func_004669C7 */
void func_004669C7(int arg0, int arg1)
{
    D_00A33104 = arg0;
    D_00A334C8 = arg1;
    func_005BEBC0((int)func_004669EA);
}

/* @draft 0x004669EA ff7 func_004669EA */
void func_004669EA(void)
{
    S_004669EA_mC *local_Cb;
    int local_8;
    S_004669EA_m4 *local_4i;

    local_4i = (S_004669EA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A330F8 & 1)) {
        D_00A330F8 |= 1;
        D_00A334D0 = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 36) {
            func_005BFAB7(1);
        }
        if (local_4i->f02 == 37) {
            local_Cb = (S_004669EA_mC *)(func_005BEBC0((int)func_0046731A) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(D_00A334C8 * 64 + (int)D_00BD24E0), (S_00663133_8 *)((int)D_00A334D0 + 8));
            D_00A334D0->f00 = 0;
            D_00A334D0->f02 = 0;
            D_00A334D0->f04 = 0xfe0c;
            func_006617FF((S_005D2B8F_C *)((int)D_00A334D0 + 8), D_00A334D0, (P_00BADF18 *)D_00A334D0);
            local_Cb->f04 = D_00A334D0->f00 + D_00A334D0->f1A;
            local_Cb->f06 = D_00A334D0->f02 + D_00A334D0->f1E;
            local_Cb->f08 = D_00A334D0->f04 + D_00A334D0->f22;
            local_Cb->f12 = 0xfc18;
            func_005BFBAC(5);
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_Cb + 4)), 18);
        }
        if (local_4i->f02 == 56) {
            local_Cb = (S_004669EA_mC *)(func_005BEBC0((int)func_00466C42) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f00 = 0;
        }
        if (local_4i->f02 == 59) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)(D_00A334C8 * 0x1aec + (int)&D_00BD2828[0].f166)), 27);
        }
        if (local_4i->f02 == 79) {
            for (local_8 = 0; local_8 < 10; local_8++) {
                if (D_00A33104 & 1 << local_8) {
                    func_005C00C8(local_8);
                }
            }
            local_4i->f00 = 0xffff;
            func_0073BF7B(18, 15);
            func_0073BF7B(27, 15);
        }
        local_4i->f02++;
    }
}

/* @draft 0x00466C42 ff7 func_00466C42 */
void func_00466C42(void)
{
    S_00466C42_m10 *local_10i;
    int local_Cd;
    int local_8e;
    S_00466C42_m4 *local_4i;

    local_4i = (S_00466C42_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A330FC & 1)) {
        D_00A330FC |= 1;
        D_00A334CC = (P_00A334CC *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(D_00A334C8 * 64 + (int)D_00BD24E0), (S_00663133_8 *)((int)D_00A334CC + 72));
        func_00663133((S_00663133_8 *)((int)D_00A334CC + 72));
        func_006631C7((S_00660E0B_8 *)((int)D_00A334CC + 72));
        func_0066298C((P_009E5084 *)D_007E3578, (P_00A21A58 *)((int)D_00A334CC + 40), (int *)((int)D_00A334CC + 104));
        func_0066298C((P_009E5084 *)D_007E3580, (P_00A21A58 *)((int)D_00A334CC + 56), (int *)((int)D_00A334CC + 104));
        if (local_4i->f00) {
            *(Block8 *)D_00A334CC = *(Block8 *)((char *)D_00A33108 + (local_4i->f00 - 1) * 16);
            *(Block8 *)((char *)D_00A334CC + 8) = *(Block8 *)((char *)D_00A33108 + (local_4i->f00 - 1) * 16 + 8);
            for (local_8e = 1; local_8e <= 4; local_8e++) {
                local_Cd = (local_8e << 12) / 4;
                D_00A334CC->f10 = D_00A334CC->f28 * local_Cd + D_00A334CC->f00 * (0x1000 - local_Cd) >> 12;
                D_00A334CC->f12 = D_00A334CC->f2C * local_Cd + D_00A334CC->f02 * (0x1000 - local_Cd) >> 12;
                D_00A334CC->f14 = D_00A334CC->f30 * local_Cd + D_00A334CC->f04 * (0x1000 - local_Cd) >> 12;
                D_00A334CC->f18 = D_00A334CC->f38 * local_Cd + D_00A334CC->f08 * (0x1000 - local_Cd) >> 12;
                D_00A334CC->f1A = D_00A334CC->f3C * local_Cd + D_00A334CC->f0A * (0x1000 - local_Cd) >> 12;
                D_00A334CC->f1C = D_00A334CC->f40 * local_Cd + D_00A334CC->f0C * (0x1000 - local_Cd) >> 12;
                func_0046710F((S_0046710F_8 *)((int)D_00A334CC + 16), (S_0046710F_C *)((int)D_00A334CC + 24), 1000, (S_0046710F_14 *)((int)D_00A334CC + 32));
                D_00A33108[local_4i->f00].f00 = D_00A334CC->f10 + D_00A334CC->f20;
                D_00A33108[local_4i->f00].f02 = D_00A334CC->f12 + D_00A334CC->f22;
                D_00A33108[local_4i->f00].f04 = D_00A334CC->f14 + D_00A334CC->f24;
                D_00A33108[local_4i->f00].f08 = D_00A334CC->f18 + D_00A334CC->f20 * 2;
                D_00A33108[local_4i->f00].f0A = D_00A334CC->f1A + D_00A334CC->f22 * 2;
                D_00A33108[local_4i->f00].f0C = D_00A334CC->f1C + D_00A334CC->f24 * 2;
                local_10i = (S_00466C42_m10 *)(func_005BEBC0((int)func_004671C6) * 32 + (int)&D_00BECDC8[0].f00);
                local_10i->f00 = local_8e + local_4i->f02 * 4 + (-1);
                local_10i->f02 = 4 - local_8e;
                local_10i->f0C = local_4i->f00 * 16 + (int)&D_00A33108[0].f00;
                local_4i->f00++;
            }
        } else {
            D_00A33108[local_4i->f00].f00 = D_00A334CC->f28;
            D_00A33108[local_4i->f00].f02 = D_00A334CC->f2C;
            D_00A33108[local_4i->f00].f04 = D_00A334CC->f30;
            D_00A33108[local_4i->f00].f08 = D_00A334CC->f38;
            D_00A33108[local_4i->f00].f0A = D_00A334CC->f3C;
            D_00A33108[local_4i->f00].f0C = D_00A334CC->f40;
            local_4i->f00++;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046710F ff7 func_0046710F */
void func_0046710F(S_0046710F_8 *arg0, S_0046710F_C *arg1, int arg2, S_0046710F_14 *arg3)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int unused_4m;

    local_10i = arg1->f00 - arg0->f00;
    local_Cd = arg1->f02 - arg0->f02;
    local_8e = arg1->f04 - arg0->f04;
    func_00663370((P_00A21A58 *)(int)&local_10i, (P_00A21A58 *)(int)&local_10i);
    arg3->f00 = arg0->f00 + (local_10i * arg2 >> 12) - arg1->f00;
    arg3->f02 = arg0->f02 + (local_Cd * arg2 >> 12) - arg1->f02;
    arg3->f04 = arg0->f04 + (local_8e * arg2 >> 12) - arg1->f04;
}

/* @draft 0x004671C6 ff7 func_004671C6 */
void func_004671C6(void)
{
    P_00824EA0 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_004671C6_m14 *local_14b;
    int local_10;
    S_004671C6_mC *local_Ci;
    int unused_8k;
    int local_4i;

    local_Ci = (S_004671C6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (local_Ci->f02 + 1 << 12) / 40;
    local_1Cj = (local_Ci->f02 << 12) / 40;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_14b = D_00A33100;
    local_24k = func_0066767F((P_00A2AB88 *)((int)local_Ci->f0C - 16), (S_006672BF_C *)((int)local_Ci->f0C - 8), local_Ci->f0C, (S_006672BF_14 *)((int)local_Ci->f0C + 8), (int)&local_4i, (int *)(int)&local_10);
    if (!(local_10 & 0x60000)) {
        local_14b->f00 = 0x8000000;
        func_0066BCF7((S_0066BCF7_8 *)D_007E3574, local_18e, (P_00A76A28 *)(int)&local_20i);
        local_14b->f0C = local_20i | 0x3a000000;
        local_14b->f04 = local_14b->f0C;
        func_0066BCF7((S_0066BCF7_8 *)D_007E3574, local_1Cj, (P_00A76A28 *)(int)&local_20i);
        local_14b->f1C = local_20i;
        local_14b->f14 = local_20i;
        func_00669EEE((S_00669EEE_m64 *)local_14b);
    }
    if (!D_00DB2454) {
        local_Ci->f02 += 4;
        if (local_Ci->f02 >= 40) {
            local_Ci->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046731A ff7 func_0046731A */
void func_0046731A(void)
{
    S_0046731A_m4 *local_4i;

    local_4i = (S_0046731A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3588 = func_00688985(0, D_00A334D4);
    D_007E358C = func_00688945(0, D_00A334D4);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, local_4i->f12);
    D_007E3594 = local_4i->f02;
    D_00A33100 = (S_004671C6_m14 *)func_005D1F6B((S_005D1F6B_8 *)&D_007E3588, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A33100);
    if (!D_00DB2454 && D_007E3588) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007E3588->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

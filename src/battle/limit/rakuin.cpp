#include "game.h"

/* @draft 0x00496AC0 ff7 func_00496AC0 */
void func_00496AC0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AA1014) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_007F1BA8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/RAKUIN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AA1014, local_18e);
        func_0073F54D(D_007F1B98);
    }
}

/* @draft 0x00496B61 ff7 func_00496B61 */
int func_00496B61(int arg0, int arg1)
{
    func_00496AC0();
    func_00496B7D(arg0, arg1);
    return 0;
}

/* @draft 0x00496B7D ff7 func_00496B7D */
void func_00496B7D(int arg0, int arg1)
{
    int local_4i;

    func_005BFCAE(arg0, arg1, 0, (int)func_00496BCB);
    local_4i = func_005BEBC0((int)func_00497640) * 32 + (int)&D_00BECDC8[0].f00;
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 4));
}

/* @draft 0x00496BCB ff7 func_00496BCB */
void func_00496BCB(int arg0)
{
    S_00496BCB_m4 *local_4i;

    local_4i = (S_00496BCB_m4 *)(func_005BEBC0((int)func_00496C35) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f14 = -D_00BD2828[arg0].f12;
}

/* @draft 0x00496C35 ff7 func_00496C35 */
void func_00496C35(void)
{
    S_00496C35_m10 *local_10i;
    int local_Cd;
    S_00496C35_m8 *local_8e;
    int local_4i;

    local_8e = (S_00496C35_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8e->f02 == 55) {
            local_10i = (S_00496C35_m10 *)(func_005BEBC0((int)func_00496FF6) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = 0;
            local_10i->f04 = local_8e->f04;
            local_10i->f06 = 0;
            local_10i->f08 = local_8e->f08;
            local_10i->f0C = 0;
            local_10i->f0E = 0;
            local_10i->f10 = 0xff00;
            local_10i->f14 = local_8e->f14;
            func_005BFAB7(1);
        }
        if (local_8e->f02 == 56) {
            func_005BFBAC(1);
        }
        if (local_8e->f02 == 57) {
            local_10i = (S_00496C35_m10 *)(func_005BEBC0((int)func_00496FF6) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = 0;
            local_10i->f04 = local_8e->f04;
            local_10i->f06 = 0;
            local_10i->f08 = local_8e->f08;
            local_10i->f0C = 0;
            local_10i->f0E = 0;
            local_10i->f10 = 256;
            local_10i->f14 = local_8e->f14;
            func_005BFAB7(1);
        }
        if (local_8e->f02 == 58) {
            func_005BFBAC(1);
        }
        if (local_8e->f02 == 59) {
            local_10i = (S_00496C35_m10 *)(func_005BEBC0((int)func_00496FF6) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = 1;
            local_10i->f04 = local_8e->f04;
            local_10i->f06 = 0;
            local_10i->f08 = local_8e->f08;
            local_10i->f0C = 0;
            local_10i->f0E = 0;
            local_10i->f10 = 0;
            local_10i->f14 = local_8e->f14;
            func_005BFAB7(1);
        }
        if (local_8e->f02 == 60) {
            func_005BFBAC(1);
        }
        if (local_8e->f02 >= 65 && local_8e->f02 < 70) {
            for (local_Cd = 0; local_Cd < 3; local_Cd++) {
                local_10i = (S_00496C35_m10 *)(func_005BEBC0((int)func_0049715F) * 32 + (int)&D_00BECDC8[0].f00);
                local_10i->f00 = rand() & 1;
                local_4i = rand() & 0xfff;
                local_10i->f04 = local_8e->f04 + (func_00661FF8(local_4i) * 400 >> 12);
                local_10i->f06 = -(rand() % 1000);
                local_10i->f08 = local_8e->f08 + (func_00661FBD(local_4i) * 400 >> 12);
                local_10i->f0E = -(rand() % 50 + 50);
                local_10i->f14 = 0;
            }
        }
        if (local_8e->f02 == 75) {
            local_10i = (S_00496C35_m10 *)(func_005BEBC0((int)func_00497280) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_8e + 4);
        }
        if (local_8e->f02 == 75) {
            local_10i = (S_00496C35_m10 *)(func_005BEBC0((int)func_004974EA) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f04 = local_8e->f04;
            local_10i->f08 = local_8e->f08;
        }
        if (local_8e->f02 == 85) {
            func_005C00C8(local_8e->f00);
        }
        if (local_8e->f02 == 85) {
            local_8e->f00 = 0xffff;
        }
        local_8e->f02++;
    }
}

/* @draft 0x00496FF6 ff7 func_00496FF6 */
void func_00496FF6(void)
{
    P_00A21A58 *local_Cb;
    S_00496FF6_m8 *local_8;
    int local_4i;

    local_8 = (S_00496FF6_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F1C10 = func_00688985(2, D_00AA1014);
    D_007F1C14 = func_00688945(2, D_00AA1014);
    local_Cb = func_00660AC0(0);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_007F1C18 = 0x2e808080;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            D_007F1C1A = local_4i * -128 / 5 + 128;
            D_007F1C19 = D_007F1C1A;
            *(u8 *)&D_007F1C18 = D_007F1C19;
            D_007F1C1B = 46;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)local_Cb);
    func_00662E50((S_005D2B8F_C *)local_Cb, (P_00A97BB4 *)D_007F1C20);
    func_005D2A15((P_009E5084 *)((int)local_8 + 4), local_8->f14, (S_005D2B8F_C *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    D_007F1C1C = local_8->f00;
    D_00AA1010 = func_005D1F6B((S_005D1F6B_8 *)&D_007F1C10, D_00BD27D8 + 112, 12, D_00AA1010);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0049715F ff7 func_0049715F */
void func_0049715F(void)
{
    S_0049715F_m4 *local_4i;

    local_4i = (S_0049715F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!local_4i->f00) {
        D_007F1C30 = func_00688985(3, D_00AA1014);
        D_007F1C34 = func_00688945(3, D_00AA1014);
    } else {
        D_007F1C30 = func_00688985(4, D_00AA1014);
        D_007F1C34 = func_00688945(4, D_00AA1014);
    }
    D_007F1C3C = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, local_4i->f14);
    D_00AA1010 = func_005D1F6B((S_005D1F6B_8 *)&D_007F1C30, D_00BD27D8 + 112, 12, D_00AA1010);
    if (!D_00DB2454) {
        local_4i->f06 += local_4i->f0E;
        if (D_007F1C30) {
            local_4i->f02++;
            if (local_4i->f02 >= D_007F1C30->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00497280 ff7 func_00497280 */
void func_00497280(void)
{
    S_00497280_m10 *local_10i;
    int local_Cd;
    S_00497280_m8 *local_8e;
    int local_4i;

    local_8e = (S_00497280_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_Cd = 0; local_Cd < 2; local_Cd++) {
            local_10i = (S_00497280_m10 *)(func_005BEBC0((int)func_00497387) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = (local_Cd + local_8e->f02 * 2) * 0x800 / 30;
            local_10i->f04 = local_8e->f04;
            local_10i->f06 = -((0x1000 - func_00661FBD(local_4i)) * 500 >> 12);
            local_10i->f08 = local_8e->f08;
            local_10i->f16 = func_00661FF8(local_4i) * 768 >> 12;
        }
        local_8e->f02++;
        if (local_8e->f02 >= 15) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x00497387 ff7 func_00497387 */
void func_00497387(void)
{
    P_00A21A58 *local_8;
    S_00497387_m4 *local_4i;

    local_4i = (S_00497387_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    Matrix local_28g = {0, 0, 0,  0, 0, 0,  0, 0, 0};
    D_007F1C40 = func_00688905(1, D_00AA1014);
    local_8 = func_00660AC0(0);
    D_007F1C4A = (local_4i->f02 << 12) / 8;
    *(s16 *)((char *)&local_28g + 16) = local_4i->f16;
    *(s16 *)((char *)&local_28g + 8) = *(s16 *)((char *)&local_28g + 16);
    *(s16 *)&local_28g = *(s16 *)((char *)&local_28g + 8);
    *(int *)((char *)&local_28g + 18) = local_4i->f04;
    *(int *)((char *)&local_28g + 22) = local_4i->f06;
    *(int *)((char *)&local_28g + 26) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)&local_28g, (S_00660E0B_8 *)local_8);
    func_00663133((S_00663133_8 *)local_8);
    func_006631C7((S_00660E0B_8 *)local_8);
    func_00662E1F(0, 0, 0);
    D_00AA1010 = func_005D1B14((S_005D1B14_8 *)&D_007F1C40, D_00BD27D8 + 112, 12, D_00AA1010);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004974EA ff7 func_004974EA */
void func_004974EA(void)
{
    P_00A21A58 *local_Cb;
    S_004974EA_m8 *local_8;
    int local_4i;

    local_8 = (S_004974EA_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F1C50 = func_00688905(0, D_00AA1014);
    local_Cb = func_00660AC0(0);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_007F1C5A = 0;
    } else {
        local_4i -= 5;
        if (local_4i < 10) {
            D_007F1C5A = (local_4i << 12) / 10;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    D_00AA1028 = (local_8->f02 << 12) / 15;
    D_00AA1020 = D_00AA1028;
    D_00AA1018 = D_00AA1020;
    D_00AA102A = local_8->f04;
    D_00AA1032 = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00AA1018, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    func_00662E1F(0, 0, 0);
    D_00AA1010 = func_005D1B14((S_005D1B14_8 *)&D_007F1C50, D_00BD27D8 + 112, 12, D_00AA1010);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00497640 ff7 func_00497640 */
void func_00497640(void)
{
    S_00497640_m4 *local_4i;

    local_4i = (S_00497640_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 55) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 314);
        } else if (local_4i->f02 == 75) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 372);
            local_4i->f00 = 0xffff;
            func_0073BF7B(314, 15);
            func_0073BF7B(372, 15);
        }
        local_4i->f02++;
    }
}

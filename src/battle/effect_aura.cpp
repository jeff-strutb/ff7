#include "game.h"

/* @draft 0x005BFA10 ff7 func_005BFA10 */
S_004FAA1C_m14 *func_005BFA10(int arg0)
{
    S_004FAA1C_m14 *local_4i;

    D_00BF7AD8[D_00BF7C58] = arg0;
    local_4i = (S_004FAA1C_m14 *)(D_00BF7C58 * 20 + (int)D_00BF7B18);
    D_00BF7C58 = D_00BF7C58 + 1 & 0xf;
    return local_4i;
}

/* @draft 0x005BFA4C ff7 func_005BFA4C */
int func_005BFA4C(int *arg0)
{
    int local_4i;

    if (D_00BF7C58 == D_00BF7C5C) {
        *arg0 = (D_00BF7C5C - 1 & 0xf) * 20 + (int)D_00BF7B18;
        return 0;
    }
    local_4i = D_00BF7AD8[D_00BF7C5C];
    *arg0 = D_00BF7C5C * 20 + (int)D_00BF7B18;
    D_00BF7C5C = D_00BF7C5C + 1 & 0xf;
    return local_4i;
}

/* @draft 0x005BFAB7 ff7 func_005BFAB7 */
void func_005BFAB7(int arg0)
{
    if (!D_00BF7C60) {
        D_00BF7C60 = (P_00BF7C60 *)(func_005BEBC0((int)func_005BFB01) * 32 + (int)&D_00BECDC8[0].f00);
    }
    D_00BF7C60->f04 = 0;
    D_00BF7C60->f0C = 0x10000 / arg0;
}

/* @draft 0x005BFB01 ff7 func_005BFB01 */
void func_005BFB01(void)
{
    u8 local_8a;
    S_005BFB01_m4 *local_4i;

    local_4i = (S_005BFB01_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454 && local_4i->f0C) {
        local_4i->f04 += local_4i->f0C;
        if (local_4i->f04 <= 0) {
            local_4i->f00 = 0xffff;
            D_00BF7C60 = 0;
            return;
        }
        if (local_4i->f04 > 0xffff) {
            local_4i->f04 = 0xffff;
            local_4i->f0C = 0;
        }
    }
    *(int *)&local_8a = (u8)(local_4i->f04 >> 8);
    D_00BEC990 = func_005BD3A6(local_8a, local_8a, local_8a);
}

/* @draft 0x005BFBAC ff7 func_005BFBAC */
void func_005BFBAC(int arg0)
{
    if (!D_00BF7C60) {
    } else {
        D_00BF7C60->f0C = (0 - D_00BF7C60->f04) / arg0;
    }
}

/* @draft 0x005BFBD5 ff7 func_005BFBD5 */
void func_005BFBD5(int arg0, int arg1)
{
    if (D_00BF7C64) {
    } else {
        D_00BF7C64 = (P_00BF7C64 *)(func_005BEBC0((int)func_005BFC3C) * 32 + (int)&D_00BECDC8[0].f00);
        D_00BF7C64->f04 = D_00BF757C << 16;
        D_00BF7C64->f08 = ((arg0 << 16) - D_00BF7C64->f04) / arg1;
        D_00BF7C64->f0C = arg1;
    }
}

/* @draft 0x005BFC3C ff7 func_005BFC3C */
void func_005BFC3C(void)
{
    S_005BFC3C_m4 *local_4i;

    local_4i = (S_005BFC3C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f08;
        D_00BF757C = local_4i->f04 >> 16;
        local_4i->f0C--;
        if (!local_4i->f0C) {
            D_00BF7C64 = 0;
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005BFCAE ff7 func_005BFCAE */
void func_005BFCAE(int arg0, int arg1, int arg2, int arg3)
{
    S_005BFCAE_m4 *local_4i;

    local_4i = (S_005BFCAE_m4 *)(func_005BEBC0((int)func_005BFD03) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0;
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f08 = arg2;
    local_4i->f0C = arg3;
}

/* @draft 0x005BFD03 ff7 func_005BFD03 */
void func_005BFD03(void)
{
    S_005BFD03_m4 *local_4i;

    local_4i = (S_005BFD03_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            do {
                while (!(local_4i->f04 & 1 << local_4i->f00)) {
                    local_4i->f00++;
                }
                ((int (*)(int, int))local_4i->f0C)(local_4i->f00, local_4i->f06);
                local_4i->f00++;
                if (local_4i->f04 < 1 << local_4i->f00) {
                    local_4i->f00 = 0xffff;
                    return;
                }
            } while (!local_4i->f08);
        }
        local_4i->f02++;
        if (local_4i->f02 >= local_4i->f08) {
            local_4i->f02 = 0;
        }
    }
}

/* @draft 0x005BFDEF ff7 func_005BFDEF */
int func_005BFDEF(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
        }
    }
    return local_8a;
}

/* @draft 0x005BFE39 ff7 func_005BFE39 */
S_005BFE39_C *func_005BFE39(int arg0, S_005BFE39_C *arg1)
{
    int local_18;
    S_005BFE39_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_18 = 0x7fff;
    local_4i = 0x7fff;
    local_8g = -0x8000;
    local_Cg = -0x8000;
    for (local_10e = 0; local_10e < 10; local_10e++) {
        if (arg0 & 1 << local_10e) {
            local_14g = (S_005BFE39_m14 *)(local_10e * 0x1aec + (int)&D_00BD2828[0].f166);
            if (local_14g->f00 < local_18) {
                local_18 = local_14g->f00;
            }
            if (local_14g->f00 > local_8g) {
                local_8g = local_14g->f00;
            }
            if (local_14g->f04 < local_4i) {
                local_4i = local_14g->f04;
            }
            if (local_14g->f04 > local_Cg) {
                local_Cg = local_14g->f04;
            }
        }
    }
    arg1->f00 = (local_18 + local_8g) / 2;
    arg1->f02 = 0;
    arg1->f04 = (local_4i + local_Cg) / 2;
    return arg1;
}

/* @draft 0x005BFF24 ff7 func_005BFF24 */
int func_005BFF24(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = D_00BD2828[arg0].f12;
    local_4i = local_8a * 16 * D_00BD2828[arg0].f06 >> 12;
    return local_4i;
}

/* @draft 0x005BFF63 ff7 func_005BFF63 */
void func_005BFF63(int arg0, int arg1, int arg2)
{
    int unused_Ch[2];
    int local_4i;

    local_4i = (int)&arg0;
    switch (arg0) {
    case 33:
    case 34:
    case 35:
        func_0073F5C4(arg1, arg2);
        break;
    case 40:
        func_0073B320(arg1, arg2, 1);
        break;
    case 41:
        func_0073B320(arg1, arg2, 2);
        break;
    case 42:
        func_0073B320(arg1, arg2, 3);
        break;
    case 43:
        func_0073B320(arg1, arg2, 4);
        break;
    default:
        func_0073B7C6(arg1, arg2, 0, 0, 0);
    }
}

/* @draft 0x005C0035 ff7 func_005C0035 */
int func_005C0035(P_009E5084 *arg0)
{
    s16 local_Cb;
    int local_8;
    int local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00662B3D(arg0, (S_00662B3D_C *)(int)&local_Cb, (int *)(int)&local_4i, (int *)(int)&local_8);
    if (local_Cb < 0) {
        local_Cb = 0;
    } else if (local_Cb >= 320) {
        local_Cb = 319;
    }
    return local_Cb * 128 / 320;
}

/* @draft 0x005C00A2 ff7 func_005C00A2 */
int func_005C00A2(int arg0)
{
    int local_8i[2];

    func_005BFE39(arg0, (S_005BFE39_C *)(int)local_8i);
    return func_005C0035((P_009E5084 *)(int)local_8i);
}

/* @draft 0x005C00C8 ff7 func_005C00C8 */
S_004FAA1C_m14 *func_005C00C8(int arg0)
{
    S_004FAA1C_m14 *local_4i;

    if (D_00BF7620 & 1 << arg0) {
        local_4i = func_005BFA10(6);
    } else {
        local_4i = func_005BFA10(4);
    }
    local_4i->f00 = arg0;
    return local_4i;
}

/* @draft 0x005C0110 ff7 func_005C0110 */
void func_005C0110(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BF7C80) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008F42B8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = (S_00428FFC_mC *)1;
        local_8g->f08 = func_005DFEA7("MAGIC/LIMIT", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BF7C80, local_18e);
    }
}

/* @draft 0x005C01A0 ff7 func_005C01A0 */
void func_005C01A0(int arg0, int arg1)
{
    S_005C01A0_m8 *local_8a;
    int local_4i;

    func_005C0110();
    local_8a = (S_005C01A0_m8 *)(func_005BED02((int)func_005C0A6F) * 32 + (int)&D_00BEDA50[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 4));
    switch (arg1) {
    case 0:
        local_8a->f1C = (int)func_005C0270;
        break;
    case 1:
        local_8a->f1C = (int)func_005C04E2;
        break;
    case 2:
        local_8a->f1C = (int)func_005C062F;
        break;
    case 3:
        local_8a->f1C = (int)func_005C0270;
        local_4i = func_005BED02((int)func_005C07C0) * 32 + (int)&D_00BEDA50[0].f00;
        *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
    }
}

/* @draft 0x005C0270 ff7 func_005C0270 */
void func_005C0270(void)
{
    S_005C0270_m4 *local_4i;

    local_4i = (S_005C0270_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (!(D_00BF7C7C & 1)) {
        D_00BF7C7C |= 1;
        D_00BF7C74 = func_00660AC0(0);
    }
    D_00BF7C90 = func_00661FF8(local_4i->f02 * 128) + 0x1000;
    D_00BF7C98 = local_4i->f02 * 0x400;
    D_00BF7C88 = D_00BF7C98;
    if (local_4i->f02 < 8) {
        D_008F4312 = 0;
    } else {
        D_008F4312 = (local_4i->f02 - 8 << 12) / 8;
    }
    D_00BF7C9A = local_4i->f04;
    D_00BF7C9E = 0;
    D_00BF7CA2 = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00BF7C88, (S_00660E0B_8 *)D_00BF7C74);
    D_008F4308 = func_00688905(1, D_00BF7C80);
    func_005C03B7((S_00663133_8 *)D_00BF7C74);
    if (!D_00DB2454 && local_4i->f02++ == 15) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005C03B7 ff7 func_005C03B7 */
void func_005C03B7(S_00663133_8 *arg0)
{
    func_00662E1F(0, 0, 0);
    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)arg0);
    D_008F430C &= ~0x5;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F4308, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00663133(arg0);
    D_008F430C |= 1;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F4308, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00663133(arg0);
    D_008F430C |= 4;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F4308, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00663133(arg0);
    D_008F430C &= ~0x1;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F4308, D_00BD27D8 + 112, 12, D_00BEC990);
    D_008F4310 = 0;
    D_008F4316 = 0;
}

/* @draft 0x005C04E2 ff7 func_005C04E2 */
void func_005C04E2(void)
{
    S_005C04E2_m4 *local_4i;

    local_4i = (S_005C04E2_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (!(D_00BF7C70 & 1)) {
        D_00BF7C70 |= 1;
        D_00BF7C6C = func_00660AC0(0);
    }
    D_008F4328 = local_4i->f02 * 0x600;
    D_008F4318 = D_008F4328;
    if (local_4i->f02 < 8) {
        D_008F4320 = local_4i->f02 * 0xc00;
        D_008F4312 = 0;
    } else if (local_4i->f02 < 16) {
        D_008F4320 = 0x6000;
        D_008F4312 = (local_4i->f02 - 8) * 512;
    }
    D_008F432A = local_4i->f04;
    D_008F432E = 0;
    D_008F4332 = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_008F4318, (S_00660E0B_8 *)D_00BF7C6C);
    D_008F4308 = func_00688905(0, D_00BF7C80);
    func_005C03B7((S_00663133_8 *)D_00BF7C6C);
    if (!D_00DB2454 && local_4i->f02++ == 15) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005C062F ff7 func_005C062F */
void func_005C062F(void)
{
    S_005C062F_m4 *local_4i;

    local_4i = (S_005C062F_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (!(D_00BF7C68 & 1)) {
        D_00BF7C68 |= 1;
        D_00BF7C78 = func_00660AC0(0);
    }
    if (0) {
        OutputDebugStringA((int)"BLUE \n");
    }
    D_00BF7CB0 = func_00661FF8((14 - local_4i->f02) * 128) + 0x1000;
    D_00BF7CB8 = (14 - local_4i->f02) * 0x400;
    D_00BF7CA8 = D_00BF7CB8;
    if (local_4i->f02 < 8) {
        D_008F4312 = local_4i->f02 * -0x1000 / 8 + 0x1000;
    } else {
        D_008F4312 = (local_4i->f02 - 8 << 12) / 8;
    }
    D_00BF7CBA = local_4i->f04;
    D_00BF7CBE = 0;
    D_00BF7CC2 = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00BF7CA8, (S_00660E0B_8 *)D_00BF7C78);
    D_008F4308 = func_00688905(2, D_00BF7C80);
    D_008F4310 = 128;
    D_008F4316 = 128;
    func_005C03B7((S_00663133_8 *)D_00BF7C78);
    if (!D_00DB2454 && local_4i->f02++ == 15) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005C07C0 ff7 func_005C07C0 */
void func_005C07C0(void)
{
    S_005C07C0_m10 *local_10i;
    int local_Cd;
    S_005C07C0_m8 *local_8e;
    int local_4i;

    local_8e = (S_005C07C0_m8 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cd = 1;
        local_10i = (S_005C07C0_m10 *)(func_005BED02((int)func_005C08C3) * 32 + (int)&D_00BEDA50[0].f00);
        local_10i->f00 = (local_8e->f02 + local_Cd) % 5;
        *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_8e + 4);
        local_4i = rand() & 0xfff;
        local_10i->f0C = func_00661FF8(local_4i) * 200 >> 12;
        local_10i->f0E = func_00661FBD(local_4i) * 200 >> 12;
        local_10i->f14 = local_10i->f0E;
        local_10i->f16 = -local_10i->f0C;
        local_8e->f02++;
        if (local_8e->f02 > 22) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x005C08C3 ff7 func_005C08C3 */
void func_005C08C3(void)
{
    S_00663133_8 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_005C08C3_m14 *local_14c;
    int local_10a[2];
    int local_8g;
    int unused_4m;

    local_14c = (S_005C08C3_m14 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_008F4338 = func_00688985(3, D_00BF7C80);
    D_008F433C = func_00428470(1, D_0099F688);
    local_1Cj = 0x1000 - (local_14c->f02 << 12) / 8;
    local_20i = func_00661FF8(local_1Cj / 2);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_14c + 4), (P_00A21A58 *)(int)local_10a, (int *)(int)&local_18e);
    local_24k = func_005D2AB4((P_009E5084 *)((int)local_14c + 4), (local_1Cj * -0x500 >> 12) + 0xa00, (512 - local_8g) * local_1Cj >> 12);
    local_24k->f12 += (local_14c->f0C * local_1Cj >> 12) + (local_14c->f14 * local_20i >> 11);
    local_24k->f16 += (local_14c->f0E * local_1Cj >> 12) + (local_14c->f16 * local_20i >> 11);
    func_006631C7((S_00660E0B_8 *)local_24k);
    D_008F4346 = D_008F4348[local_14c->f00];
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008F4338, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_14c->f02++;
        if (local_14c->f02 >= 8) {
            local_14c->f00 = 0xffff;
        }
    }
}

/* @draft 0x005C0A6F ff7 func_005C0A6F */
void func_005C0A6F(void)
{
    int local_Cb;
    int local_8;
    S_005C0A6F_m4 *local_4i;

    local_4i = (S_005C0A6F_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 & 3)) {
            local_Cb = func_005BED02(local_4i->f1C);
            local_8 = local_Cb * 32 + (int)&D_00BEDA50[0].f00;
            *(Block8 *)((char *)local_8 + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02++ == 12) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005C0B03 ff7 func_005C0B03 */
void func_005C0B03(void)
{
    func_005BEBC0((int)func_005C0B15);
}

/* @draft 0x005C0B15 ff7 func_005C0B15 */
void func_005C0B15(void)
{
    S_005C0B15_m4 *local_4i;

    local_4i = (S_005C0B15_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_005BFAB7(1);
        }
        if (local_4i->f02 == 2) {
            func_005BFBAC(1);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

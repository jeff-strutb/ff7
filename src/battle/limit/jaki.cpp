#include "game.h"

/* @draft 0x00472E30 ff7 func_00472E30 */
void func_00472E30(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A483C8) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007E4308;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/JAKI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A483C8, local_18e);
    }
}

/* @draft 0x00472EC0 ff7 func_00472EC0 */
int func_00472EC0(int arg0, int arg1)
{
    func_00472E30();
    func_00472EDC(arg0, arg1);
    return 0;
}

/* @draft 0x00472EDC ff7 func_00472EDC */
void func_00472EDC(int arg0, int arg1)
{
    int local_8a;
    int unused_4m;

    D_00A45F84 = arg0;
    local_8a = func_005BFDEF(D_00A45F84);
    D_00A483C0 = 14 / local_8a;
    D_00A45F88 = D_00A483C0;
    func_00472F50();
    func_005BFCAE(arg0, arg1, 0, (int)func_0047302E);
    func_005BEBC0((int)func_00472F83);
    func_005BEBC0((int)func_0047384E);
}

/* @draft 0x00472F50 ff7 func_00472F50 */
void func_00472F50(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 170; local_4i++) {
        D_00A45CD8[local_4i] = 0;
    }
}

/* @draft 0x00472F83 ff7 func_00472F83 */
void func_00472F83(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 170; local_Cb++) {
        if (D_00A45CD8[local_Cb]) {
            ((int (*)(int))D_00A45CD8[local_Cb])(local_Cb * 28 + (int)&D_00A47128[0].f00);
            if (D_00A47128[local_Cb].f00 == -1) {
                D_00A45CD8[local_Cb] = 0;
            } else {
                local_4i++;
            }
        }
    }
    if (!local_4i && D_00BF756C <= 1) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x0047302E ff7 func_0047302E */
void func_0047302E(int arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_0047307F) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
}

/* @draft 0x0047307F ff7 func_0047307F */
void func_0047307F(void)
{
    int local_8a;
    S_0047307F_m4 *local_4i;

    local_4i = (S_0047307F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (0) {
    } else {
        if (!local_4i->f02) {
            local_8a = func_005BEBC0((int)func_0047311D) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 15) {
            func_005C00C8(local_4i->f00);
        }
        if (local_4i->f02 == 35) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x0047311D ff7 func_0047311D */
void func_0047311D(void)
{
    S_0047311D_m14 *local_14i;
    S_005D2B8F_C *local_10d;
    P_00BADF18 *local_Cf;
    int local_8f;
    S_0047311D_m4 *local_4i;

    local_4i = (S_0047311D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (0) {
    } else {
        local_Cf = (P_00BADF18 *)func_00660AC0(0);
        local_10d = (S_005D2B8F_C *)((int)local_Cf + 8);
        for (local_8f = 0; local_8f < D_00A45F88; local_8f++) {
            local_14i = func_00473498((int)func_00473504);
            local_Cf->f00 = 0;
            local_Cf->f02 = rand() & 0xfff;
            local_Cf->f04 = -(rand() & 0x7ff);
            func_00662598((P_009E5084 *)local_Cf, local_10d);
            local_Cf->f00 = rand() % 500 + 500;
            local_Cf->f02 = 0;
            local_Cf->f04 = 0;
            func_006617FF(local_10d, (P_009E5084 *)local_Cf, local_Cf);
            local_14i->f04 = local_4i->f04 + local_Cf->f00 * 5;
            local_14i->f06 = local_4i->f06 + local_Cf->f02 * 5;
            local_14i->f08 = local_4i->f08 + local_Cf->f04 * 5;
            local_14i->f0C = -local_Cf->f00;
            local_14i->f0E = -local_Cf->f02;
            local_14i->f10 = -local_Cf->f04;
            local_14i->f18 = rand() % 0x1000 + 0x1000;
            local_14i->f00 = rand() % 3;
        }
        for (local_8f = 0; local_8f < D_00A483C0; local_8f++) {
            local_14i = func_00473498((int)func_00473660);
            local_Cf->f00 = 0;
            local_Cf->f02 = rand() & 0xfff;
            local_Cf->f04 = -(rand() & 0x7ff);
            func_00662598((P_009E5084 *)local_Cf, local_10d);
            local_Cf->f00 = rand() % 500 + 500;
            local_Cf->f02 = 0;
            local_Cf->f04 = 0;
            func_006617FF(local_10d, (P_009E5084 *)local_Cf, local_Cf);
            local_14i->f04 = local_4i->f04 + local_Cf->f00 * 5;
            local_14i->f06 = local_4i->f06 + local_Cf->f02 * 5;
            local_14i->f08 = local_4i->f08 + local_Cf->f04 * 5;
            local_14i->f0C = -local_Cf->f00;
            local_14i->f0E = -local_Cf->f02;
            local_14i->f10 = -local_Cf->f04;
            local_14i->f18 = rand() % 0x1000 + 0x1000;
            local_14i->f00 = rand() % 3;
            func_005D2B8F((P_00A76A1C *)local_Cf, local_10d);
            func_00661AF5(local_10d, (S_005D2B8F_C *)D_007E4350, (S_00663133_8 *)(D_00A483C4 * 30 + (int)D_00A45F90));
            local_14i->f14 = D_00A483C4 * 30 + (int)D_00A45F90;
            D_00A483C4 = (D_00A483C4 + 1) % 150;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00473498 ff7 func_00473498 */
S_0047311D_m14 *func_00473498(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 170; local_4i++) {
        if (!D_00A45CD8[local_4i]) {
            D_00A45CD8[local_4i] = arg0;
            D_00A47128[local_4i].f00 = 0;
            D_00A47128[local_4i].f02 = 0;
            return (S_0047311D_m14 *)(local_4i * 28 + (int)&D_00A47128[0].f00);
        }
    }
    return 0;
}

/* @draft 0x00473504 ff7 func_00473504 */
void func_00473504(S_00473504_8 *arg0)
{
    int local_4i;

    D_007E4330 = func_00688985(1, D_00A483C8);
    D_007E4334 = func_00688945(1, D_00A483C8);
    local_4i = arg0->f02;
    if (local_4i < 2) {
        D_007E433A = local_4i * 128 / 2;
        D_007E4339 = D_007E433A;
        D_007E4338 = D_007E4339;
    } else {
        local_4i -= 2;
        if (local_4i < 3) {
            D_007E433A = local_4i * -128 / 2 + 128;
            D_007E4339 = D_007E433A;
            D_007E4338 = D_007E4339;
        } else {
            arg0->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)arg0 + 4), arg0->f18, 0);
    D_007E433C = arg0->f00;
    D_00A45F80 = func_005D1F6B((S_005D1F6B_8 *)&D_007E4330, D_00BD27D8 + 112, 12, D_00A45F80);
    if (1) {
        arg0->f02++;
        arg0->f04 += arg0->f0C;
        arg0->f06 += arg0->f0E;
        arg0->f08 += arg0->f10;
    }
}

/* @draft 0x00473660 ff7 func_00473660 */
void func_00473660(S_00473660_8 *arg0)
{
    P_00A21A58 *local_Cb;
    P_00A97BB4 *local_8;
    int local_4i;

    D_007E4340 = func_00688985(0, D_00A483C8);
    D_007E4344 = func_00688945(0, D_00A483C8);
    local_Cb = func_00660AC0(0);
    local_8 = (P_00A97BB4 *)((int)local_Cb + 30);
    local_4i = arg0->f02;
    if (local_4i < 2) {
        D_007E434A = local_4i * 128 / 2;
        D_007E4349 = D_007E434A;
        D_007E4348 = D_007E4349;
    } else {
        local_4i -= 2;
        if (local_4i < 3) {
            D_007E434A = local_4i * -128 / 3 + 128;
            D_007E4349 = D_007E434A;
            D_007E4348 = D_007E4349;
        } else {
            arg0->f00 = 0xffff;
            return;
        }
    }
    arg0->f14->f12 = arg0->f04;
    arg0->f14->f16 = arg0->f06;
    arg0->f14->f1A = arg0->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)arg0->f14, (S_00660E0B_8 *)local_Cb);
    func_005D2C8B((S_005D2C8B_8 *)local_Cb);
    local_8->f08 = arg0->f18;
    local_8->f04 = local_8->f08;
    local_8->f00 = local_8->f04;
    func_00662E50((S_005D2B8F_C *)local_Cb, local_8);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    D_00A45F80 = func_005D1F6B((S_005D1F6B_8 *)&D_007E4340, D_00BD27D8 + 112, 12, D_00A45F80);
    if (1) {
        arg0->f02++;
        arg0->f04 += arg0->f0C;
        arg0->f06 += arg0->f0E;
        arg0->f08 += arg0->f10;
    }
}

/* @draft 0x0047384E ff7 func_0047384E */
void func_0047384E(void)
{
    S_0047384E_m4 *local_4i;

    local_4i = (S_0047384E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_005BFF63(32, func_005C00A2(D_00A45F84), 577);
        }
        if (local_4i->f02 == 25) {
            func_005BFAB7(1);
            func_005BFF63(32, 64, 393);
        } else if (local_4i->f02 == 26) {
            func_005BFBAC(5);
        } else if (local_4i->f02 == 30) {
            func_005BFAB7(1);
            func_005BFF63(32, 64, 393);
        } else if (local_4i->f02 == 31) {
            func_005BFBAC(10);
        }
        if (local_4i->f02 == 35) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

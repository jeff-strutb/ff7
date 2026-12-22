#include "game.h"

/* @draft 0x0058CDC0 ff7 func_0058CDC0 */
void func_0058CDC0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BAF850) {
        local_E4o = 9;
        local_4i = (S_00428FFC_mC *)D_008AA208;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/FREEZE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BAF850, local_18e);
        func_0073F54D(D_008AA200);
    }
}

/* @draft 0x0058CE61 ff7 func_0058CE61 */
void func_0058CE61(int arg0, int arg1)
{
    func_0058CDC0();
    func_0058CE7B(arg0, arg1);
}

/* @draft 0x0058CE7B ff7 func_0058CE7B */
void func_0058CE7B(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_0058CE97);
}

/* @draft 0x0058CE97 ff7 func_0058CE97 */
void func_0058CE97(int arg0)
{
    int local_4i;

    D_00BAF840 = arg0;
    local_4i = func_005BEBC0((int)func_0058CEF9) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)&D_00BAF848);
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)&D_00BAF848;
}

/* @draft 0x0058CEF9 ff7 func_0058CEF9 */
void func_0058CEF9(void)
{
    S_0058CEF9_mC *local_Cb;
    int unused_8g;
    S_0058CEF9_m4 *local_4i;

    local_4i = (S_0058CEF9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_005BFBD5(0x400, 4);
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 128;
        }
        if (local_4i->f02 == 4) {
            func_005BFF63(33, func_005C0035((P_009E5084 *)&D_00BAF848), 0);
            local_Cb = (S_0058CEF9_mC *)(func_005BEBC0((int)func_0058D180) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (local_4i->f02 == 34) {
            local_Cb = (S_0058CEF9_mC *)(func_005BEBC0((int)func_0058D575) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = D_00BAF848;
            local_Cb->f06 = 0xfa88;
            local_Cb->f08 = D_00BAF84C;
        }
        if (local_4i->f02 == 34) {
            local_Cb = (S_0058CEF9_mC *)(func_005BEBC0((int)func_0058D71F) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = D_00BAF848;
            local_Cb->f06 = 0xfa88;
            local_Cb->f08 = D_00BAF84C;
        }
        if (local_4i->f02 == 54) {
            local_Cb = (S_0058CEF9_mC *)(func_005BEBC0((int)func_0058D8C2) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (local_4i->f02 == 44) {
            local_Cb = (S_0058CEF9_mC *)(func_005BEBC0((int)func_0058DAE4) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = D_00BAF848;
            local_Cb->f06 = 0;
            local_Cb->f08 = D_00BAF84C;
        }
        if (local_4i->f02 == 79) {
            local_Cb = (S_0058CEF9_mC *)(func_005BEBC0((int)func_0058DCFB) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 39) {
            local_Cb = (S_0058CEF9_mC *)(func_005BEBC0((int)func_0058DF6A) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 79) {
            func_005C00C8(D_00BAF840);
        }
        if (local_4i->f02 == 94) {
            func_005BFBD5(0, 4);
            local_4i->f00 = 0xffff;
            func_0073BF7B(452, 15);
            func_0073BF7B(453, 15);
        }
        local_4i->f02++;
    }
}

/* @draft 0x0058D180 ff7 func_0058D180 */
void func_0058D180(void)
{
    S_0058D180_m24 *local_24k;
    S_00663133_8 *local_20i;
    int local_1Cj;
    P_009E5084 *local_18e;
    int local_14b;
    int *local_10;
    S_0058D180_mC *local_Ci;
    S_0058D180_m8 *local_8h;
    int unused_4m;

    local_Ci = (S_0058D180_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_20i = (S_00663133_8 *)func_00660AC0(0);
        local_18e = (P_009E5084 *)((int)local_20i + 30);
        local_8h = (S_0058D180_m8 *)((int)local_18e + 8);
        local_10 = (int *)((int)local_8h + 16);
        for (local_1Cj = 0; local_1Cj < 3; local_1Cj++) {
            local_24k = (S_0058D180_m24 *)(func_005BEBC0((int)func_0058D351) * 32 + (int)&D_00BECDC8[0].f00);
            local_24k->f00 = local_Ci->f02;
            local_14b = rand() % 0xbb8 + 0x7d0;
            local_18e->f00 = 0;
            local_18e->f02 = rand() & 0xfff;
            local_18e->f04 = -(rand() % 0xa00 - 256);
            func_00662598(local_18e, (S_005D2B8F_C *)local_20i);
            local_20i->f12 = D_00BAF848;
            local_20i->f16 = D_00BAF84A;
            local_20i->f1A = D_00BAF84C;
            func_00663133(local_20i);
            func_006631C7((S_00660E0B_8 *)local_20i);
            local_18e->f00 = local_14b;
            local_18e->f02 = 0;
            local_18e->f04 = 0;
            func_0066298C(local_18e, (P_00A21A58 *)local_8h, local_10);
            local_24k->f04 = local_8h->f00;
            local_24k->f06 = local_8h->f04;
            local_24k->f08 = local_8h->f08;
            local_24k->f14 = rand() % 0xd00 + 0x500;
        }
        local_Ci->f02++;
        if (local_Ci->f02 >= 20) {
            local_Ci->f00 = 0xffff;
        }
    }
}

/* @draft 0x0058D351 ff7 func_0058D351 */
void func_0058D351(void)
{
    S_0058D351_m8 *local_8a;
    int local_4i;

    local_8a = (S_0058D351_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008AA2C0 = func_00688985(0, D_00BAF850);
    D_008AA2C4 = func_00688945(0, D_00BAF850);
    if (local_8a->f02 < 5) {
        D_008AA2CA = local_8a->f02 * 128 / 5;
        D_008AA2C9 = D_008AA2CA;
        D_008AA2C8 = D_008AA2C9;
    } else {
        D_008AA2CA = 128;
        D_008AA2C9 = D_008AA2CA;
        D_008AA2C8 = D_008AA2C9;
    }
    local_4i = local_8a->f02 + local_8a->f00;
    if (local_4i < 25) {
        if (!D_00DB2454) {
            local_8a->f06 += func_00661FF8((local_8a->f02 << 12) / 40) * 70 >> 12;
        }
    } else {
        local_4i -= 25;
        if (local_4i < 5) {
            if (!local_4i) {
                local_8a->f0C = (D_00BAF848 - local_8a->f04) / 5;
                local_8a->f0E = (D_00BAF84A - local_8a->f06) / 5;
                local_8a->f10 = (D_00BAF84C - local_8a->f08) / 5;
            }
            if (!D_00DB2454) {
                local_8a->f04 += local_8a->f0C;
                local_8a->f06 += local_8a->f0E;
                local_8a->f08 += local_8a->f10;
            }
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, 0);
    D_00BAF844 = func_005D1F6B((S_005D1F6B_8 *)&D_008AA2C0, D_00BD27D8 + 112, 12, D_00BAF844);
    if (!D_00DB2454) {
        local_8a->f02++;
    }
}

/* @draft 0x0058D575 ff7 func_0058D575 */
void func_0058D575(void)
{
    P_00A21A58 *local_Cb;
    S_0058D575_m8 *local_8;
    int local_4i;

    local_8 = (S_0058D575_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_008AA2D4 = 136;
        D_008AA2DA = local_4i * -0x1000 / 5 + 0x1000;
        D_008AA2D0 = func_00688905(2, D_00BAF850);
    } else {
        local_4i -= 5;
        if (local_4i < 40) {
            D_008AA2D4 = 128;
            D_008AA2DA = 0;
            D_008AA2D0 = func_00688905(1, D_00BAF850);
        } else {
            local_4i -= 40;
            if (local_4i < 15) {
                D_008AA2D4 = 136;
                D_008AA2DA = (local_4i << 12) / 15;
                D_008AA2D0 = func_00688905(2, D_00BAF850);
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    D_008AA2F2 = local_8->f04;
    D_008AA2F6 = local_8->f06;
    D_008AA2FA = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008AA2E0, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    func_00662E1F(0, 0, 0);
    D_00BAF844 = func_005D1B14((S_005D1B14_8 *)&D_008AA2D0, D_00BD27D8 + 112, 12, D_00BAF844);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0058D71F ff7 func_0058D71F */
void func_0058D71F(void)
{
    s16 local_20k[2];
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_0058D71F_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_0058D71F_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008AA300 = func_00688905(8, D_00BAF850);
    local_Ch = local_10c->f02;
    if (local_Ch < 4) {
        D_008AA30A = 0;
        local_8g = local_Ch * 0x1100 / 4 + 0x400;
    } else {
        local_Ch -= 4;
        if (local_Ch < 4) {
            D_008AA30A = (local_Ch << 12) / 4;
            local_8g = 0x1500;
        } else {
            local_10c->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00662B3D((P_009E5084 *)((int)local_10c + 4), (S_00662B3D_C *)(int)local_20k, (int *)(int)&local_4i, (int *)(int)&local_14e);
    func_006615B1((int *)(int)&local_18g, (int *)(int)&local_1Cl);
    D_008AA322 = (local_20k[0] - local_18g) * 32;
    D_008AA326 = (local_20k[1] - local_1Cl) * 32;
    D_008AA32A = func_006615D2() * 32;
    D_008AA320 = local_8g;
    D_008AA318 = D_008AA320;
    D_008AA310 = D_008AA318;
    func_00663133((S_00663133_8 *)&D_008AA310);
    func_006631C7((S_00660E0B_8 *)&D_008AA310);
    func_00662E1F(0, 0, 0);
    D_00BAF844 = func_005D1B14((S_005D1B14_8 *)&D_008AA300, D_00BD27D8 + 0x4084, 0, D_00BAF844);
    if (!D_00DB2454) {
        local_10c->f02++;
    }
}

/* @draft 0x0058D8C2 ff7 func_0058D8C2 */
void func_0058D8C2(void)
{
    S_0058D8C2_m8 *local_8a;
    S_0058D8C2_m4 *local_4i;

    local_4i = (S_0058D8C2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 5)) {
            local_8a = (S_0058D8C2_m8 *)(func_005BEBC0((int)func_0058D966) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = D_00BAF848;
            local_8a->f06 = 0;
            local_8a->f08 = D_00BAF84C;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 5) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0058D966 ff7 func_0058D966 */
void func_0058D966(void)
{
    P_00A21A58 *local_Cb;
    S_0058D966_m8 *local_8;
    int local_4i;

    local_8 = (S_0058D966_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    D_008AA330 = func_00688905(5, D_00BAF850);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_008AA33A = 0;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_008AA33A = (local_4i << 12) / 5;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    D_00BAF868 = local_8->f02 * 0xf00 / 15 + 256;
    D_00BAF858 = D_00BAF868;
    D_00BAF860 = local_8->f02 * 0x700 / 15 + 256;
    D_00BAF86A = local_8->f04;
    D_00BAF86E = local_8->f06;
    D_00BAF872 = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00BAF858, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    func_00662E1F(0, 0, 0);
    D_00BAF844 = func_005D1B14((S_005D1B14_8 *)&D_008AA330, D_00BD27D8 + 112, 12, D_00BAF844);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0058DAE4 ff7 func_0058DAE4 */
void func_0058DAE4(void)
{
    P_00A21A58 *local_Cb;
    S_0058DAE4_m8 *local_8;
    int local_4i;

    local_8 = (S_0058DAE4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_008AA344 = 128;
        D_008AA34A = 0;
        D_00BAF888 = local_8->f02 * 720 / 5 + 128;
        D_00BAF880 = D_00BAF888;
        D_00BAF878 = D_00BAF880;
        D_008AA340 = func_00688905(3, D_00BAF850);
    } else {
        local_4i -= 5;
        if (local_4i < 30) {
            D_008AA344 = 128;
            D_008AA34A = 0;
            D_00BAF888 = 848;
            D_00BAF880 = D_00BAF888;
            D_00BAF878 = D_00BAF880;
            D_008AA340 = func_00688905(3, D_00BAF850);
        } else {
            local_4i -= 30;
            if (local_4i < 15) {
                D_008AA344 = 136;
                D_008AA34A = (local_4i << 12) / 15;
                D_00BAF888 = 848;
                D_00BAF880 = D_00BAF888;
                D_00BAF878 = D_00BAF880;
                D_008AA340 = func_00688905(4, D_00BAF850);
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    D_00BAF88A = local_8->f04;
    D_00BAF88E = local_8->f06;
    D_00BAF892 = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00BAF878, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    func_00662E1F(0, 0, 0);
    D_00BAF844 = func_005D1B14((S_005D1B14_8 *)&D_008AA340, D_00BD27D8 + 112, 12, D_00BAF844);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0058DCFB ff7 func_0058DCFB */
void func_0058DCFB(void)
{
    S_0058DCFB_m8 *local_8a;
    S_0058DCFB_m4 *local_4i;

    local_4i = (S_0058DCFB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 3)) {
            local_8a = (S_0058DCFB_m8 *)(func_005BEBC0((int)func_0058DDF2) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04;
            local_8a->f06 = -(rand() % 0x884 + 320);
            local_8a->f08 = local_4i->f08;
            local_8a->f14 = rand() % 768 + 0x400;
            local_8a->f16 = rand() % 256 + 768;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 9) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0058DDF2 ff7 func_0058DDF2 */
void func_0058DDF2(void)
{
    P_00A21A58 *local_Cb;
    S_0058DDF2_m8 *local_8;
    int local_4i;

    local_8 = (S_0058DDF2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    D_008AA350 = func_00688905(7, D_00BAF850);
    local_4i = local_8->f02;
    if (local_4i < 3) {
        D_008AA35A = 0;
    } else {
        local_4i -= 3;
        if (local_4i < 10) {
            D_008AA35A = (local_4i << 12) / 10;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    D_00BAF8A8 = local_8->f14;
    D_00BAF898 = D_00BAF8A8;
    D_00BAF8AA = local_8->f04;
    D_00BAF8AE = local_8->f06;
    D_00BAF8B2 = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00BAF898, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    func_00662E1F(0, 0, 0);
    D_00BAF844 = func_005D1B14((S_005D1B14_8 *)&D_008AA350, D_00BD27D8 + 112, 12, D_00BAF844);
    if (!D_00DB2454) {
        local_8->f14 += local_8->f16;
        local_8->f16 = local_8->f16 * 0x950 >> 12;
        local_8->f02++;
    }
}

/* @draft 0x0058DF6A ff7 func_0058DF6A */
void func_0058DF6A(void)
{
    S_0058DF6A_m14 *local_14i;
    int local_10d;
    int local_Cf;
    S_0058DF6A_m8 *local_8f;
    int local_4i;

    local_8f = (S_0058DF6A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_10d = 0; local_10d < 3; local_10d++) {
            local_14i = (S_0058DF6A_m14 *)(func_005BEBC0((int)func_0058E1BF) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() & 0xfff;
            local_Cf = rand() % 500 + 1000;
            local_14i->f04 = local_8f->f04 + (func_00661FF8(local_4i) * local_Cf >> 12);
            local_14i->f06 = -(rand() % 0x9c4 + 500);
            local_14i->f08 = local_8f->f08 + (func_00661FBD(local_4i) * local_Cf >> 12);
            local_14i->f0C = 0;
            local_14i->f0E = 50;
            local_14i->f10 = 0;
            local_14i->f14 = rand() % 0x2800 + 0x1000;
        }
        for (local_10d = 0; local_10d < 3; local_10d++) {
            local_14i = (S_0058DF6A_m14 *)(func_005BEBC0((int)func_0058E1BF) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() & 0xfff;
            local_Cf = rand() % 500 + 1000;
            local_14i->f04 = local_8f->f04 + (func_00661FF8(local_4i) * local_Cf >> 12);
            local_14i->f06 = 0;
            local_14i->f08 = local_8f->f08 + (func_00661FBD(local_4i) * local_Cf >> 12);
            local_14i->f0C = func_00661FF8(local_4i) * 130 >> 12;
            local_14i->f0E = 0;
            local_14i->f10 = func_00661FBD(local_4i) * 130 >> 12;
            local_14i->f14 = rand() % 0x2800 + 0x1000;
        }
        local_8f->f02++;
        if (local_8f->f02 >= 40) {
            local_8f->f00 = 0xffff;
        }
    }
}

/* @draft 0x0058E1BF ff7 func_0058E1BF */
void func_0058E1BF(void)
{
    S_0058E1BF_m4 *local_4i;

    local_4i = (S_0058E1BF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008AA360 = func_00688985(6, D_00BAF850);
    D_008AA364 = func_00688945(6, D_00BAF850);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_008AA36C = local_4i->f02;
    D_00BAF844 = func_005D1F6B((S_005D1F6B_8 *)&D_008AA360, D_00BD27D8 + 112, 12, D_00BAF844);
    if (!D_00DB2454) {
        local_4i->f02++;
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_008AA360 && local_4i->f02 >= D_008AA360->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

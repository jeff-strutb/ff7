#include "game.h"

/* @draft 0x0050E220 ff7 func_0050E220 */
void func_0050E220(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B41268) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_0088F0F8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KAKUSAN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B41268, local_18e);
    }
}

/* @draft 0x0050E2B0 ff7 func_0050E2B0 */
void func_0050E2B0(int arg0, int arg1)
{
    D_00B41254 = 8;
    D_00B41264 = 8;
    func_0050E2D7(arg0, arg1);
}

/* @draft 0x0050E2D7 ff7 func_0050E2D7 */
void func_0050E2D7(int arg0, int arg1)
{
    S_0050E2D7_mC *local_Cb;
    s16 local_8[2];
    s16 local_4i;

    func_0050E220();
    D_00B4125C = arg0;
    local_Cb = (S_0050E2D7_mC *)(func_005BEBC0((int)func_0050E403) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_Cb + 4));
    func_005D2EB0(arg0, (S_005D2EB0_C *)&D_00B41248);
    local_8[0] = D_00B41248 - local_Cb->f04;
    local_8[1] = D_00B4124A - local_Cb->f06;
    local_4i = D_00B4124C - local_Cb->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_8, (S_005D2B8F_C *)D_00B41228);
    D_00B41260 = func_006631F6(local_8[0] * local_8[0] + local_8[1] * local_8[1] + local_4i * local_4i);
    func_00430CA2(305, arg1, 0);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0xc00, 10);
}

/* @draft 0x0050E403 ff7 func_0050E403 */
void func_0050E403(void)
{
    int unused_38c[9];
    S_0050E403_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    int unused_8n;
    S_0050E403_m4 *local_4i;

    local_4i = (S_0050E403_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!local_4i->f02) {
        for (local_Cg = 0; local_Cg < 20; local_Cg++) {
            local_14g = (S_0050E403_m14 *)(func_005BEBC0((int)func_0050EAE6) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
            local_14g->f18 = D_00B41260 * 0x1800 / 0x7d0;
            local_14g->f0C = rand() % 512 - 256;
            local_14g->f0E = rand() % 512 + 768;
            local_14g->f10 = 0x400;
            local_14g->f14 = rand() % 8;
            local_14g->f16 = local_Cg % 2;
        }
        local_14g = (S_0050E403_m14 *)(func_005BEBC0((int)func_0050EF1B) * 32 + (int)&D_00BECDC8[0].f00);
        local_14g->f04 = local_4i->f04;
        local_14g->f06 = local_4i->f06;
        local_14g->f08 = local_4i->f08;
        local_14g = (S_0050E403_m14 *)(func_005BEBC0((int)func_0050ED1E) * 32 + (int)&D_00BECDC8[0].f00);
        local_14g->f04 = local_4i->f04;
        local_14g->f06 = local_4i->f06;
        local_14g->f08 = local_4i->f08;
        local_14g = (S_0050E403_m14 *)(func_005BEBC0((int)func_0050E910) * 32 + (int)&D_00BECDC8[0].f00);
        local_14g->f04 = local_4i->f04;
        local_14g->f06 = local_4i->f06;
        local_14g->f08 = local_4i->f08;
        local_14g->f04 = local_4i->f04;
        local_14g->f06 = 0;
        local_14g->f08 = local_4i->f08;
        local_14g->f0C = 0x400;
        local_14g->f0E = func_00662033(D_00B41248 - local_4i->f04, D_00B4124C - local_4i->f08);
        local_14g->f10 = 0;
    }
    if (local_4i->f02 < 40 && !(local_4i->f02 % 2)) {
        for (local_Cg = 0; local_Cg < 10; local_Cg++) {
            if (D_00B4125C & 1 << local_Cg) {
                local_14g = (S_0050E403_m14 *)(func_005BEBC0((int)func_0050E83F) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Cg, D_00BD2828[local_Cg].f2B, (P_00BADF18 *)((int)local_14g + 4));
                local_14g->f04 += rand() % 0x578 - 700;
                local_14g->f06 += rand() % 0x578 - 700;
                local_14g->f08 += rand() % 0x578 - 700;
                local_14g->f16 = 1;
            }
        }
    }
    if (local_4i->f02 == 40) {
        for (local_Cg = 0; local_Cg < 10; local_Cg++) {
            if (D_00B4125C & 1 << local_Cg) {
                func_00438B54(local_Cg, 58, 0x1000);
                func_005C00C8(local_Cg);
            }
        }
        func_00430CA2(149, -1, 64);
    }
    local_4i->f02++;
    if (local_4i->f02 == 50) {
        func_005BFBD5(0, 20);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0050E83F ff7 func_0050E83F */
void func_0050E83F(void)
{
    S_0050E83F_m4 *local_4i;

    local_4i = (S_0050E83F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F1C0 = func_00688985(9, D_00B41268);
    D_0088F1C4 = func_00688945(9, D_00B41268);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0088F1CC = local_4i->f02;
    D_00B41258 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F1C0, D_00BD27D8 + 112, 12, D_00B41258);
    if (!D_00DB2454 && D_0088F1C0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0088F1C0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050E910 ff7 func_0050E910 */
void func_0050E910(void)
{
    int local_4Cm[8];
    s16 local_2Cl[2];
    s16 local_28g;
    s16 local_24e;
    int unused_20n;
    s16 local_1Cc[8];
    s16 local_Ci;
    int local_8h;
    S_0050E910_m4 *local_4i;

    local_4i = (S_0050E910_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F1D0 = func_00688985(5, D_00B41268);
    D_0088F1D4 = func_00688945(5, D_00B41268);
    for (local_Ci = 0; local_Ci < 3; local_Ci++) {
        *(s16 *)((char *)&local_28g + local_Ci * 6) = 0;
        *(s16 *)((char *)local_2Cl + local_Ci * 6 + 2) = 0;
        *(s16 *)((char *)local_2Cl + local_Ci * 6) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cc + 2), (int *)(int)&local_8h);
    local_1Cc[0] = 0x2000;
    local_24e = local_1Cc[0];
    local_2Cl[0] = local_24e;
    func_006619F6((S_00663133_8 *)(int)local_2Cl, (S_005D2B8F_C *)D_00BEE1E0);
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)(int)local_4Cm);
    func_006619F6((S_00663133_8 *)(int)local_2Cl, (S_005D2B8F_C *)(int)local_4Cm);
    func_00663133((S_00663133_8 *)(int)local_2Cl);
    func_006631C7((S_00660E0B_8 *)(int)local_2Cl);
    D_0088F1DA = D_00B41254 * 16;
    D_0088F1D9 = D_0088F1DA;
    D_0088F1D8 = D_0088F1D9;
    D_0088F1DC = local_4i->f02 % 3;
    D_00B41258 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F1D0, D_00BD27D8 + 112, 12, D_00B41258);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 > 32) {
            D_00B41254--;
        }
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050EAE6 ff7 func_0050EAE6 */
void func_0050EAE6(void)
{
    int unused_7Cb[12];
    int local_4Ck[4];
    int local_3C[2];
    int local_34e[2];
    s16 local_2Cf;
    s16 local_28a;
    S_0050EAE6_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0050EAE6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2Cf = local_24o->f02 < 32 ? 8 : 40 - local_24o->f02;
    func_0066239E((P_00B3F1F0 *)((int)local_24o + 12), (S_00663133_8 *)(int)local_4Ck);
    func_00661AF5((S_005D2B8F_C *)D_00B41228, (S_005D2B8F_C *)(int)local_4Ck, (S_00663133_8 *)(int)local_4Ck);
    D_0088F1F4 = local_24o->f18;
    D_0088F1F8 = 0x3000;
    D_0088F1F0 = D_0088F1F8;
    func_00662E50((S_005D2B8F_C *)(int)local_4Ck, (P_00A97BB4 *)&D_0088F1F0);
    *(int *)((char *)local_3C + 2) = local_24o->f04;
    *(int *)((char *)local_3C + 6) = local_24o->f06;
    *(int *)((char *)local_34e + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Ck, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088F1EC = *(s16 *)((char *)D_0088F240[local_24o->f16] + local_24o->f14 * 2);
    if (!local_24o->f16) {
        D_0088F1E0 = func_00688985(7, D_00B41268);
        D_0088F1E4 = func_00688945(7, D_00B41268);
    } else {
        D_0088F1E0 = func_00688985(8, D_00B41268);
        D_0088F1E4 = func_00688945(8, D_00B41268);
    }
    D_0088F1EA = local_2Cf * 16;
    D_0088F1E9 = D_0088F1EA;
    D_0088F1E8 = D_0088F1E9;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F1E0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_28a = local_24o->f16 ? 12 : 20;
        local_24o->f14++;
        if (local_24o->f14 == local_28a) {
            local_24o->f14 -= 4;
        }
        local_24o->f02++;
        if (local_24o->f02 == 40) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050ED1E ff7 func_0050ED1E */
void func_0050ED1E(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    int local_34e;
    int local_30b;
    int local_2Cc;
    int local_28n;
    S_0050ED1E_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_0050ED1E_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F248 = func_00688985(4, D_00B41268);
    D_0088F24C = func_00688945(4, D_00B41268);
    local_34e = 0;
    local_30b = 1;
    local_2Cc = 2;
    local_28n = 3;
    func_00662598((P_009E5084 *)D_00B41270, (S_005D2B8F_C *)(int)local_54j);
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)D_0088F268);
    *(int *)((char *)local_44h + 2) = local_24l->f04;
    *(int *)((char *)local_44h + 6) = local_24l->f06;
    *(int *)((char *)local_3C + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088F262 = D_00B41264 * 16;
    D_0088F258 = func_00688905(*(int *)((char *)&local_34e + (local_24l->f02 % 4) * 4), D_00B41268);
    D_00B41258 = func_005D1B14((S_005D1B14_8 *)&D_0088F258, D_00BD27D8 + 112, 12, D_00B41258);
    func_005D2AB4((P_009E5084 *)((int)local_24l + 4), 0x2000, 0);
    D_0088F252 = D_00B41264 * 16;
    D_0088F251 = D_0088F252;
    D_0088F250 = D_0088F251;
    D_0088F254 = local_24l->f02 % 2;
    D_00B41258 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F248, D_00BD27D8 + 112, 12, D_00B41258);
    if (D_00DB2454) {
    } else {
        if (local_24l->f02 > 32) {
            D_00B41264--;
        }
        local_24l->f02++;
        if (local_24l->f02 == 40) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050EF1B ff7 func_0050EF1B */
void func_0050EF1B(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0050EF1B_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0050EF1B_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F278 = func_00688985(6, D_00B41268);
    D_0088F27C = func_00688945(6, D_00B41268);
    func_0066239E((P_00B3F1F0 *)D_0088F288, (S_00663133_8 *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B41228, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    local_10 = (D_00B41260 << 12) / 0x7d0;
    local_8h = 0x4000;
    local_Ci = local_8h;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    D_0088F284 = local_34e->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F278, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else if (D_0088F278) {
        local_34e->f02++;
        if (local_34e->f02 >= D_0088F278->f00->f04) {
            local_34e->f00 = 0xffff;
        }
    }
}

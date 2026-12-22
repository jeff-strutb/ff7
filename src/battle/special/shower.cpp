#include "game.h"

/* @draft 0x00525100 ff7 func_00525100 */
void func_00525100(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4F434) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_008944F8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SHOWER", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4F434, local_18e);
    }
}

/* @draft 0x00525190 ff7 func_00525190 */
void func_00525190(int arg0, int arg1)
{
    func_005251A5(arg0, arg1);
}

/* @draft 0x005251A5 ff7 func_005251A5 */
void func_005251A5(int arg0, int arg1)
{
    func_00525100();
    func_005BFCAE(arg0, arg1, 4, (int)func_005251C6);
}

/* @draft 0x005251C6 ff7 func_005251C6 */
void func_005251C6(int arg0, int arg1)
{
    S_005251C6_m8 *local_8a;
    int unused_4m;

    local_8a = (S_005251C6_m8 *)(func_005BEBC0((int)func_00525252) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_8a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 12));
    local_8a->f1C = arg0;
    func_00430CA2(287, arg1, 0);
}

/* @draft 0x00525252 ff7 func_00525252 */
void func_00525252(void)
{
    int unused_48c[11];
    S_00525252_m1C *local_1Ci;
    int unused_18p[2];
    s16 local_10c;
    S_00525252_mC *local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_Ch = (S_00525252_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Ch->f02) {
            local_1Ci = (S_00525252_m1C *)(func_005BEBC0((int)func_00525A8F) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f14 = func_00662033(local_Ch->f0C - local_Ch->f04, local_Ch->f10 - local_Ch->f08);
            local_1Ci->f04 = local_Ch->f04;
            local_1Ci->f06 = local_Ch->f06;
            local_1Ci->f08 = local_Ch->f08;
            local_8g = local_Ch->f0C - local_1Ci->f04;
            local_4i = local_Ch->f10 - local_1Ci->f08;
            local_1Ci->f18 = func_006631F6(local_8g * local_8g + local_4i * local_4i) / 24;
        }
        if (local_Ch->f02 == 32) {
            func_00430CA2(267, local_Ch->f1C, 0);
        }
        if (local_Ch->f02 == 48) {
            local_1Ci = (S_00525252_m1C *)(func_005BEBC0((int)func_005256C6) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f04 = local_Ch->f0C;
            local_1Ci->f06 = local_Ch->f0E;
            local_1Ci->f08 = local_Ch->f10;
        }
        if (local_Ch->f02 > 40 && local_Ch->f02 < 48) {
            local_10c = (local_Ch->f02 - 40) * 512 - 0x400;
            local_1Ci = (S_00525252_m1C *)(func_005BEBC0((int)func_005255A5) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Ci + 4));
            local_1Ci->f04 += func_00661FBD(local_10c) * 800 >> 12;
            local_1Ci->f06 += func_00661FF8(local_10c) * 800 >> 12;
            local_1Ci->f1A = 1;
            local_1Ci = (S_00525252_m1C *)(func_005BEBC0((int)func_005255A5) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Ci + 4));
            local_1Ci->f04 += rand() % 600 - 300;
            local_1Ci->f06 += rand() % 600 - 300;
            local_1Ci->f08 += rand() % 600 - 300;
            local_1Ci->f1A = 0;
        }
        if (local_Ch->f02 == 90) {
            func_005C00C8(local_Ch->f1C);
        }
        local_Ch->f02++;
        if (local_Ch->f02 == 100) {
            local_Ch->f00 = 0xffff;
        }
    }
}

/* @draft 0x005255A5 ff7 func_005255A5 */
void func_005255A5(void)
{
    S_005255A5_m4 *local_4i;

    local_4i = (S_005255A5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1A ? 0x3000 : 0x2000, 0);
    D_0089457C = local_4i->f02;
    D_00894570 = func_00688985(D_00894580[local_4i->f1A], D_00B4F434);
    if (local_4i->f1A) {
        D_00894574 = func_00688945(D_00894580[local_4i->f1A], D_00B4F434);
    } else {
        D_00894574 = func_00428470(3, D_0099F688);
    }
    D_00B4F430 = func_005D1F6B((S_005D1F6B_8 *)&D_00894570, D_00BD27D8 + 112, 12, D_00B4F430);
    if (D_00DB2454) {
    } else if (D_00894570) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00894570->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005256C6 ff7 func_005256C6 */
void func_005256C6(void)
{
    int local_60j;
    int local_5Cj[9];
    s16 local_38h;
    s16 local_34f[2];
    s16 local_30d;
    s16 local_2Ch;
    s16 local_28b[8];
    S_005256C6_m18 *local_18c;
    s16 local_14a;
    int unused_10j;
    S_005256C6_mC *local_Cj;
    int unused_8k;
    s16 local_4i;

    local_Cj = (S_005256C6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894598 = func_00688905(0, D_00B4F434);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        *(s16 *)((char *)&local_2Ch + local_14a * 2) = 0;
        local_34f[local_14a + 1] = 0;
        *(s16 *)((char *)&local_38h + local_14a * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_Cj + 4), (P_00A21A58 *)(int)(char *)((char *)local_28b + 2), (int *)(int)&local_60j);
    local_28b[0] = local_Cj->f02 * 200 + 0x800;
    local_30d = local_28b[0];
    local_38h = local_30d;
    func_00662598((P_009E5084 *)D_008945A8, (S_005D2B8F_C *)(int)local_5Cj);
    func_006619F6((S_00663133_8 *)(int)&local_38h, (S_005D2B8F_C *)(int)local_5Cj);
    func_00663133((S_00663133_8 *)(int)&local_38h);
    func_006631C7((S_00660E0B_8 *)(int)&local_38h);
    func_00662E1F(0, 0, 0);
    D_008945A2 = local_Cj->f02 * 64;
    D_00B4F430 = func_005D1B14((S_005D1B14_8 *)&D_00894598, D_00BD27D8 + 112, 12, D_00B4F430);
    if (D_00DB2454) {
    } else {
        if (local_Cj->f02 < 35) {
            for (local_14a = 0; local_14a < 2; local_14a++) {
                local_18c = (S_005256C6_m18 *)(func_005BEBC0((int)func_0052593D) * 32 + (int)&D_00BECDC8[0].f00);
                local_18c->f04 = local_Cj->f04;
                local_18c->f06 = 0;
                local_18c->f08 = local_Cj->f08;
                local_4i = rand() % 0x1000;
                local_18c->f0C = func_00661FF8(local_4i) * 60 >> 12;
                local_18c->f10 = func_00661FBD(local_4i) * 60 >> 12;
                local_18c->f0E = -150 - rand() % 50;
                local_18c->f18 = rand() % 3 * 256 + 0x600;
            }
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 60) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052593D ff7 func_0052593D */
void func_0052593D(void)
{
    S_0052593D_m4 *local_4i;

    local_4i = (S_0052593D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894588 = func_00688985(2, D_00B4F434);
    D_0089458C = func_00688945(2, D_00B4F434);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, 0);
    D_00894592 = (local_4i->f02 < 22 ? 8 : 30 - local_4i->f02) * 16;
    D_00894591 = D_00894592;
    D_00894590 = D_00894591;
    D_00B4F430 = func_005D1F6B((S_005D1F6B_8 *)&D_00894588, D_00BD27D8 + 112, 12, D_00B4F430);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += 10;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00525A8F ff7 func_00525A8F */
void func_00525A8F(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    int local_38e;
    s16 local_34g[2];
    s16 local_30e;
    int local_2Ce[4];
    int local_1Cc[2];
    int local_14a[2];
    S_00525A8F_mC *local_Cj;
    s16 local_8h;
    S_00525A8F_m4 *local_4i;

    local_4i = (S_00525A8F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8h = (func_00661FF8(local_4i->f02 * 64) * 320 >> 12) + 320;
        local_Cj = (S_00525A8F_mC *)(func_005BEBC0((int)func_00525C3E) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cj->f04 = local_4i->f04;
        local_Cj->f06 = local_4i->f06;
        local_Cj->f08 = local_4i->f08;
        local_Cj->f1A = local_4i->f02 >> 1;
        local_Cj->f18 = local_8h * 5;
        local_Cj->f16 = local_8h;
        local_Cj->f14 = rand() % 0x1000;
        local_34g[0] = 0;
        local_34g[1] = 0;
        local_30e = local_4i->f18;
        local_40k[0] = 0;
        local_40k[1] = -func_00661FF8(local_4i->f02 * 136) / 16;
        local_3Ck = 512;
        func_00662792((S_00662792_8 *)(int)local_40k, (S_00660E0B_8 *)(int)local_2Ce);
        func_0066217C(local_4i->f14, (S_005D2B8F_C *)(int)local_2Ce);
        *(int *)((char *)local_14a + 2) = 0;
        *(int *)((char *)local_1Cc + 6) = *(int *)((char *)local_14a + 2);
        *(int *)((char *)local_1Cc + 2) = *(int *)((char *)local_1Cc + 6);
        func_00663133((S_00663133_8 *)(int)local_2Ce);
        func_006631C7((S_00660E0B_8 *)(int)local_2Ce);
        func_00662A63((P_009E5084 *)(int)local_34g, (S_00662A63_C *)((int)local_Cj + 12), (int *)(int)&local_38e);
        local_4i->f02++;
        if (local_4i->f02 == 32) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00525C3E ff7 func_00525C3E */
void func_00525C3E(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_00525C3E_m4 *local_4i;

    local_4i = (S_00525C3E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008945B0 = func_00688985(1, D_00B4F434);
    D_008945B4 = func_00688945(1, D_00B4F434);
    D_008945C0 = func_00688985(3, D_00B4F434);
    D_008945C4 = func_00688945(3, D_00B4F434);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008945BC = local_4i->f1A;
    D_00B4F430 = func_005D1F6B((S_005D1F6B_8 *)&D_008945B0, D_00BD27D8 + 112, 12, D_00B4F430);
    local_Cb[0] = local_4i->f04 + (func_00661FBD(local_4i->f14) * local_4i->f16 >> 12);
    local_Cb[1] = local_4i->f06 + (func_00661FF8(local_4i->f14) * local_4i->f16 >> 12);
    local_8 = local_4i->f08;
    func_005D2AB4((P_009E5084 *)(int)local_Cb, local_4i->f18, 0);
    D_00B4F430 = func_005D1F6B((S_005D1F6B_8 *)&D_008945C0, D_00BD27D8 + 112, 12, D_00B4F430);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f14 += 256;
        if (D_008945B0) {
            local_4i->f02++;
            if (local_4i->f02 >> 1 >= D_008945B0->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

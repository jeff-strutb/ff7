#include "game.h"

/* @draft 0x004AD8C0 ff7 func_004AD8C0 */
void func_004AD8C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0E58) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007FC490;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT2/ISSHOKU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0E58, local_18e);
        func_0073F54D(D_007FC488);
    }
}

/* @draft 0x004AD961 ff7 func_004AD961 */
int func_004AD961(int arg0, int arg1)
{
    func_004AD8C0();
    D_00AE0E48 = (S_0044246C_m50 *)D_00D7FB00;
    D_00AE0E54 = 0;
    D_00AE0E38 = 0x800;
    D_00AE0E4C = 0;
    func_004AD9A2(arg0, arg1);
    return 0;
}

/* @draft 0x004AD9A2 ff7 func_004AD9A2 */
void func_004AD9A2(int arg0, int arg1)
{
    S_004AD9A2_m4 *local_4i;

    D_00AE0E50 = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00AE0E40);
    local_4i = (S_004AD9A2_m4 *)(func_005BEBC0((int)func_004AD9EC) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
}

/* @draft 0x004AD9EC ff7 func_004AD9EC */
void func_004AD9EC(void)
{
    int unused_34[3];
    S_004AD9EC_m28 *local_28f;
    int unused_24p[2];
    s16 local_1Cf;
    int unused_18k[3];
    S_004AD9EC_mC *local_Cj;
    int unused_8l[2];

    local_Cj = (S_004AD9EC_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_Cj->f02 == 20) {
            func_0073F5C4(func_005C00A2(D_00AE0E50), 0);
        }
        if (local_Cj->f02 == 30) {
            local_28f = (S_004AD9EC_m28 *)(func_005BEBC0((int)func_004ADE23) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = D_00AE0E40;
            local_28f->f06 = D_00AE0E42;
            local_28f->f08 = D_00AE0E44;
            D_00BF7579 = 0;
            D_00BF7578 = D_00BF7579;
            D_00BF757A = 64;
            func_005BFBD5(0x1000, 10);
        }
        if (local_Cj->f02 >= 20 && local_Cj->f02 < 80) {
            for (local_1Cf = 0; local_1Cf < (80 - local_Cj->f02) / 10; local_1Cf++) {
                local_28f = (S_004AD9EC_m28 *)(func_005BEBC0((int)func_004ADFAC) * 32 + (int)&D_00BECDC8[0].f00);
                local_28f->f04 = D_00AE0E40;
                local_28f->f06 = D_00AE0E42;
                local_28f->f08 = D_00AE0E44;
                local_28f->f0C = 0;
                local_28f->f0E = rand() % 0x1000;
                local_28f->f10 = 0;
            }
        }
        if (local_Cj->f02 == 40) {
            local_28f = (S_004AD9EC_m28 *)(func_005BEBC0((int)func_004ADC75) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = D_00AE0E40;
            local_28f->f06 = D_00AE0E42;
            local_28f->f08 = D_00AE0E44;
        }
        if (local_Cj->f02 == 80) {
            for (local_1Cf = 0; local_1Cf < 10; local_1Cf++) {
                if (D_00AE0E50 & 1 << local_1Cf) {
                    func_005C00C8(local_1Cf);
                }
            }
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 100) {
            local_Cj->f00 = 0xffff;
            func_005BFBD5(0, 10);
            func_0073BF7B(304, 15);
            func_0073BF7B(325, 15);
        }
    }
}

/* @draft 0x004ADC75 ff7 func_004ADC75 */
void func_004ADC75(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004ADC75_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004ADC75_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00AE0E62 = local_34e->f02 * 128;
    func_0066239E((P_00B3F1F0 *)D_00AE0E60, (S_00663133_8 *)(int)local_54j);
    local_8h = D_00AE0E38;
    local_Ci = local_8h;
    local_10 = local_Ci;
    D_007FC4B8 = func_00688905(0, D_00AE0E58);
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_007FC4C2 = 0x1000 - D_00AE0E54 * 512;
    D_00AE0E48 = func_005D1B14((S_005D1B14_8 *)&D_007FC4B8, D_00BD27D8 + 112, 12, D_00AE0E48);
    if (D_00DB2454) {
    } else {
        if (local_34e->f02 < 30) {
            D_00AE0E38 += 600;
        } else {
            local_34e->f06 -= 300;
        }
        if (local_34e->f02 < 8) {
            D_00AE0E54++;
        }
        if (local_34e->f02 > 42) {
            D_00AE0E54--;
        }
        local_34e->f02++;
        if (local_34e->f02 == 50) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004ADE23 ff7 func_004ADE23 */
void func_004ADE23(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004ADE23_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004ADE23_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC4C8 = func_00688905(1, D_00AE0E58);
    D_00AE0E6A = local_34e->f02 * 32;
    func_0066239E((P_00B3F1F0 *)D_00AE0E68, (S_00663133_8 *)(int)local_54j);
    local_8h = local_34e->f02 * 200 + 0x800;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_007FC4D2 = 0x1000 - D_00AE0E4C * 256;
    D_00AE0E48 = func_005D1B14((S_005D1B14_8 *)&D_007FC4C8, D_00BD27D8 + 112, 12, D_00AE0E48);
    if (D_00DB2454) {
    } else {
        if (local_34e->f02 < 8) {
            D_00AE0E4C += 2;
        }
        if (local_34e->f02 >= 44) {
            D_00AE0E4C--;
        }
        local_34e->f02++;
        if (local_34e->f02 == 60) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004ADFAC ff7 func_004ADFAC */
void func_004ADFAC(void)
{
    u8 local_48j[4];
    int local_44g;
    s16 local_40i[2];
    s16 local_3Ci;
    s16 local_38c[2];
    s16 local_34e;
    int local_30b;
    int local_2Cf[4];
    int local_1Cd[2];
    int local_14n[2];
    int local_Cj;
    S_004ADFAC_m8 *local_8h;
    S_004ADFAC_m4 *local_4i;

    local_8h = (S_004ADFAC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)((int)local_8h + 12), (S_005D2B8F_C *)(int)local_2Cf);
    *(int *)((char *)local_1Cd + 2) = local_8h->f04;
    *(int *)((char *)local_1Cd + 6) = local_8h->f06;
    *(int *)((char *)local_14n + 2) = local_8h->f08;
    func_00663133((S_00663133_8 *)(int)local_2Cf);
    func_006631C7((S_00660E0B_8 *)(int)local_2Cf);
    func_00666D40();
    local_34e = (10 - local_8h->f02) * 800;
    local_38c[1] = 0;
    local_38c[0] = local_38c[1];
    func_00662A63((P_009E5084 *)(int)local_38c, (S_00662A63_C *)(int)local_38c, (int *)(int)&local_44g);
    local_3Ci = (10 - local_8h->f02) * 200;
    local_40i[1] = 0;
    local_40i[0] = local_40i[1];
    func_00662A63((P_009E5084 *)(int)local_40i, (S_00662A63_C *)(int)local_40i, (int *)(int)&local_44g);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_4i = (S_004ADFAC_m4 *)D_00AE0E48;
    local_4i->f00 = local_4i->f00 & 0xffffff | 0x4000000;
    local_4i->f07 = 80;
    if (1) {
        local_4i->f07 = local_4i->f07 | 2;
        local_48j[3] = local_4i->f07;
    } else {
        local_4i->f07 = local_4i->f07 & ~0x2;
        local_48j[3] = local_4i->f07;
    }
    local_30b = func_00667605((P_00A9D7E0 *)(int)local_38c, (int)&local_Cj, (int *)(int)&local_44g);
    if (local_30b > 0) {
        local_4i->f06 = 0;
        local_4i->f05 = 0;
        local_4i->f04 = 0;
        local_4i->f0E = 128;
        local_4i->f0D = 128;
        local_4i->f0C = 128;
        func_0066762B((S_00667052_8 *)(int)local_40i, (int)&local_Cj, (int *)(int)&local_44g);
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    if (D_00DB2454) {
    } else {
        local_8h->f02++;
        if (local_8h->f02 == 10) {
            local_8h->f00 = 0xffff;
        }
    }
}

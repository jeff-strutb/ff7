#include "game.h"

/* @draft 0x00548A30 ff7 func_00548A30 */
void func_00548A30(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5F758) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_0089B070;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/DOKUFUKI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5F758, local_18e);
    }
}

/* @draft 0x00548AC0 ff7 func_00548AC0 */
void func_00548AC0(int arg0, int arg1)
{
    func_00548A30();
    func_0073BEB3(107, 0);
    func_0073BEB3(178, 0);
    D_0089B0AC = 6;
    func_005BFCAE(arg0, arg1, 4, (int)func_00548B4E);
    func_00430CA2(107, arg1, 0);
    func_00736F40(40, 64, 178, 0, 0, 0, 0, 0, 0);
    func_0073BF7B(107, 15);
    func_0073BF7B(178, 15);
}

/* @draft 0x00548B4E ff7 func_00548B4E */
void func_00548B4E(int arg0, int arg1)
{
    S_00548B4E_m8 *local_8a;
    int unused_4m;

    local_8a = (S_00548B4E_m8 *)(func_005BEBC0((int)func_00548BCE) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, *(s8 *)((char *)D_00BD2828 + arg1 * 6892 + D_0089B0AC + 43), (P_00BADF18 *)((int)local_8a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 12));
    local_8a->f1C = arg0;
}

/* @draft 0x00548BCE ff7 func_00548BCE */
void func_00548BCE(void)
{
    int unused_48c[11];
    S_00548BCE_m1C *local_1Ci;
    int unused_18p[2];
    s16 local_10c;
    S_00548BCE_mC *local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_Ch = (S_00548BCE_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Ch->f02) {
            local_1Ci = (S_00548BCE_m1C *)(func_005BEBC0((int)func_00549041) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f14 = func_00662033(local_Ch->f0C - local_Ch->f04, local_Ch->f10 - local_Ch->f08);
            local_1Ci->f04 = local_Ch->f04;
            local_1Ci->f06 = local_Ch->f06;
            local_1Ci->f08 = local_Ch->f08;
            local_8g = local_Ch->f0C - local_1Ci->f04;
            local_4i = local_Ch->f10 - local_1Ci->f08;
            local_1Ci->f18 = func_006631F6(local_8g * local_8g + local_4i * local_4i) / 24;
        }
        if (local_Ch->f02 == 50) {
            func_005C00C8(local_Ch->f1C);
            func_00736F40(41, 64, 149, 0, 0, 0, 0, 0, 0);
        }
        if (local_Ch->f02 > 40 && local_Ch->f02 < 48) {
            local_10c = (local_Ch->f02 - 40) * 512 - 0x400;
            local_1Ci = (S_00548BCE_m1C *)(func_005BEBC0((int)func_00548ECA) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Ci + 4));
            local_1Ci->f04 += func_00661FBD(local_10c) * 800 >> 12;
            local_1Ci->f06 += func_00661FF8(local_10c) * 800 >> 12;
            local_1Ci->f1A = 1;
            local_1Ci = (S_00548BCE_m1C *)(func_005BEBC0((int)func_00548ECA) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Ci + 4));
            local_1Ci->f04 += rand() % 600 - 300;
            local_1Ci->f06 += rand() % 600 - 300;
            local_1Ci->f08 += rand() % 600 - 300;
            local_1Ci->f1A = 0;
        }
        local_Ch->f02++;
        if (local_Ch->f02 == 60) {
            local_Ch->f00 = 0xffff;
        }
    }
}

/* @draft 0x00548ECA ff7 func_00548ECA */
void func_00548ECA(void)
{
    S_00663133_8 *local_10i;
    int local_Cd;
    int local_8e;
    S_00548ECA_m4 *local_4i;

    local_4i = (S_00548ECA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd = 1;
    local_8e = 2;
    local_10i = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1A ? 0x3000 : 0x2000, 0);
    D_0089B0BC = local_4i->f02;
    D_0089B0BA = local_4i->f1A - 4 ? 96 : 64;
    D_0089B0B9 = D_0089B0BA;
    D_0089B0B8 = D_0089B0B9;
    D_0089B0B0 = func_00688985(*(int *)((char *)&local_Cd + local_4i->f1A * 4), D_00B5F758);
    D_0089B0B4 = func_00688945(*(int *)((char *)&local_Cd + local_4i->f1A * 4), D_00B5F758);
    if (!local_4i->f1A && local_10i->f1A > 0) {
        D_00B5F754 = func_005D1F6B((S_005D1F6B_8 *)&D_0089B0B0, D_00BD27D8 + 112, 12, D_00B5F754);
    } else {
        D_00B5F754 = func_005D1F6B((S_005D1F6B_8 *)&D_0089B0B0, D_00BD27D8 + 112, 12, D_00B5F754);
    }
    if (D_00DB2454) {
    } else if (D_0089B0B0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089B0B0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00549041 ff7 func_00549041 */
void func_00549041(void)
{
    s16 local_3Cn[2];
    s16 local_38h;
    int local_34f;
    s16 local_30d[2];
    s16 local_2Ch;
    int local_28c[4];
    int local_18a[2];
    int local_10n[2];
    S_00549041_m8 *local_8h;
    S_00549041_m4 *local_4i;

    local_4i = (S_00549041_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8h = (S_00549041_m8 *)(func_005BEBC0((int)func_00549198) * 32 + (int)&D_00BECDC8[0].f00);
        local_8h->f04 = local_4i->f04;
        local_8h->f06 = local_4i->f06;
        local_8h->f08 = local_4i->f08;
        local_8h->f1A = local_4i->f02 >> 1;
        local_30d[0] = 0;
        local_30d[1] = 0;
        local_2Ch = local_4i->f18;
        local_3Cn[0] = 0;
        local_3Cn[1] = -func_00661FF8(local_4i->f02 * 136) / 16;
        local_38h = 512;
        func_00662792((S_00662792_8 *)(int)local_3Cn, (S_00660E0B_8 *)(int)local_28c);
        func_0066217C(local_4i->f14, (S_005D2B8F_C *)(int)local_28c);
        *(int *)((char *)local_10n + 2) = 0;
        *(int *)((char *)local_18a + 6) = *(int *)((char *)local_10n + 2);
        *(int *)((char *)local_18a + 2) = *(int *)((char *)local_18a + 6);
        func_00663133((S_00663133_8 *)(int)local_28c);
        func_006631C7((S_00660E0B_8 *)(int)local_28c);
        func_00662A63((P_009E5084 *)(int)local_30d, (S_00662A63_C *)((int)local_8h + 12), (int *)(int)&local_34f);
        local_4i->f02++;
        if (local_4i->f02 == 32) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00549198 ff7 func_00549198 */
void func_00549198(void)
{
    S_00663133_8 *local_18;
    S_00549198_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int unused_4m;

    local_14g = (S_00549198_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089B0C0 = func_00688985(0, D_00B5F758);
    D_0089B0C4 = func_00688945(0, D_00B5F758);
    local_10e = local_14g->f18;
    local_8g = 0x4000;
    local_Cg = local_8g;
    local_18 = func_005D2AB4((P_009E5084 *)((int)local_14g + 4), 0x1800, 0);
    D_0089B0CC = local_14g->f1A;
    if (local_18->f1A > 0) {
        D_00B5F754 = func_005D1F6B((S_005D1F6B_8 *)&D_0089B0C0, D_00BD27D8 + 112, 12, D_00B5F754);
    }
    if (D_00DB2454) {
    } else {
        local_14g->f04 += local_14g->f0C;
        local_14g->f06 += local_14g->f0E;
        local_14g->f08 += local_14g->f10;
        if (D_0089B0C0) {
            local_14g->f02++;
            if (local_14g->f02 >= D_0089B0C0->f00->f04) {
                local_14g->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x005492CE ff7 func_005492CE */
void func_005492CE(int arg0, int arg1)
{
    D_0089B0AC = 8;
    func_00548A30();
    func_0073BEB3(107, 0);
    func_0073BEB3(178, 0);
    func_005BFCAE(arg0, arg1, 4, (int)func_00548B4E);
    func_00430CA2(107, arg1, 0);
    func_00736F40(40, 64, 178, 0, 0, 0, 0, 0, 0);
    func_0073BF7B(107, 15);
    func_0073BF7B(178, 15);
}

#include "game.h"

/* @draft 0x006C4990 ff7 func_006C4990 */
void func_006C4990(void)
{
}

/* @draft 0x006C4995 ff7 func_006C4995 */
void func_006C4995(void)
{
}

/* @draft 0x006C499A ff7 func_006C499A */
void func_006C499A(void)
{
    D_00DB3530 = 0;
}

/* @draft 0x006C49A9 ff7 func_006C49A9 */
void func_006C49A9(int arg0)
{
    D_00DB2F88[D_00DB3530] = arg0;
    D_00DB3530++;
}

/* @draft 0x006C49CC ff7 func_006C49CC */
void func_006C49CC(void)
{
}

/* @draft 0x006C49D1 ff7 func_006C49D1 */
void func_006C49D1(u8 arg0)
{
    D_0090D42C = arg0;
}

/* @draft 0x006C49DE ff7 func_006C49DE */
int func_006C49DE(void)
{
    int local_4i;

    D_00BD27D8 = (int)(D_00BD27D8 == (int)D_00BE4660 ? D_00BE8754 : D_00BE4660);
    D_00BE3EF8 ^= 1;
    return local_4i;
}

/* @draft 0x006C4A1E ff7 func_006C4A1E */
void func_006C4A1E(void)
{
    if (D_00DB2458) {
        func_006C4A42(152);
    }
    D_00DB2458 = 0;
}

/* @draft 0x006C4A42 ff7 func_006C4A42 */
void func_006C4A42(u16 arg0)
{
    func_00736F40(arg0, arg0, arg0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x006C4A73 ff7 func_006C4A73 */
void func_006C4A73(void)
{
    int unused_8l[2];

    D_00DAAB68 = 0;
    if (D_0090D428 != D_00BE3EF8) {
        D_00DAAB68 = 1;
        D_00DB3524 = D_00999F4E;
        func_006C6DB1();
        D_00DB3530 = 0;
    }
    D_00DB3528 ^= 1;
    func_006C7E38();
    if (D_00DB28F4 != 1) {
        func_006C7D48(D_00DB3528 * 16 + (int)D_00DB2D50);
        func_006CE588();
    } else {
        func_006C7DC0(D_00DB3528 * 16 + (int)D_00DB2D50);
        func_006CE710();
    }
    func_0041A18E(func_00675C8B());
    if (D_0090D428 != D_00BE3EF8) {
        D_0090D428 = D_00BE3EF8;
        D_00DB2454 = D_00DB2458;
    }
    if (!D_00DB2458) {
        func_006D12AE();
    }
    if (func_0041AAE4(0x800) && D_00BEE4AC == 4) {
        D_00DB2458 ^= 1;
        if (D_00DB2458) {
            func_006C4A42(153);
        } else {
            func_006C4A42(152);
        }
    }
    if (!D_00DB2458) {
        func_0043201C();
    }
    D_00DB352C++;
}

/* @draft 0x006C4BC8 ff7 func_006C4BC8 */
void func_006C4BC8(int arg0, int arg1, int arg2, u8 arg3, u8 arg4, u8 arg5)
{
    int local_4i;

    local_4i = 240;
}

/* @draft 0x006C4BD7 ff7 func_006C4BD7 */
void func_006C4BD7(void)
{
    int local_84i;
    int local_80g[9];
    int local_5Ck;
    int unused_58a[7];
    int local_3Cg;
    int local_38d;
    int local_34b;
    int local_30c;
    int unused_2Cn[7];
    int local_10n;
    int local_Cj;
    S_0040AA70_m8 *local_8h;
    int local_4i;

    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        if (D_00DB1818[local_Cj] != 255 && D_00DB1374[D_0090AFE8[D_00DB1818[local_Cj]]].f00 == 6) {
            D_00DB3520 = 1;
        }
    }
    local_8h = func_00675C8B();
    local_4i = func_00673C50();
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_80g);
    local_3Cg = 1;
    local_38d = 4;
    local_34b = 0;
    local_5Ck = (int)D_00DB3538;
    local_30c |= 1;
    local_10n |= 0x20;
    if (func_00404D80() == 2) {
        if (D_00DB3520) {
            func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
            local_84i = (int)"ketcy2a.tim";
            D_00DB2F80 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
            func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
            local_84i = (int)"ketcy2b.tim";
            D_00DB2CC4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        }
        local_10n &= ~0x20;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)"zeni_h.tim";
        D_00DB2F78 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_10n |= 0x20;
        local_80g[0] |= 0x10;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)"coloa.tim";
        D_00DB2F7C = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)"colob.tim";
        D_00DB2CCC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)"coloc.tim";
        D_00DB2CC0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
    } else {
        if (D_00DB3520) {
            func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
            local_84i = (int)"ketcy2.tim";
            D_00DB2CC8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        }
        local_10n &= ~0x20;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)"zeni.tim";
        D_00DB2F78 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_10n |= 0x20;
        local_80g[0] |= 0x10;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)"colo.tim";
        D_00DB2D70 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
    }
    func_006D2A5A();
    D_0090D42C = 2;
    func_006C53B4();
    func_006C3DBC(1);
    func_006D127C();
    if (local_8h->fA78 & 1) {
        D_00DB2654 = 1;
    } else {
        D_00DB2654 = 0;
    }
    func_00673C5A(local_4i);
}

/* @draft 0x006C4F6D ff7 func_006C4F6D */
void func_006C4F6D(void)
{
    if (D_00DB4EAC) {
        func_0065F610((int)D_00DB4EAC, "C:\\FF7\\src\\menu\\btlmenu\\english\\callback.cpp", 525);
        D_00DB4EAC = 0;
    }
    if (func_00404D80() == 2) {
        if (D_00DB3520) {
            func_00670A45((int *)&D_00DB2F80);
            func_00670A45((int *)&D_00DB2CC4);
            D_00DB3520 = 0;
        }
        func_00670A45((int *)&D_00DB2F7C);
        func_00670A45((int *)&D_00DB2CCC);
        func_00670A45((int *)&D_00DB2CC0);
        func_00670A45((int *)&D_00DB2F78);
    } else {
        if (D_00DB3520) {
            func_00670A45((int *)&D_00DB2CC8);
            D_00DB3520 = 0;
        }
        func_00670A45((int *)&D_00DB2D70);
        func_00670A45((int *)&D_00DB2F78);
    }
}

/* @draft 0x006C5044 ff7 func_006C5044 */
void func_006C5044(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (D_00DB28F4 != 1) {
        func_00660965(0, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066093A((int)D_00DB25E4, local_4i);
        func_0066E00A(D_00DB25D8, local_4i);
        func_0066E00A(D_00DB25B0, local_4i);
        func_0066E00A(D_00DB25B4, local_4i);
        func_0066E00A(D_00DB25B8, local_4i);
        func_0066E00A(D_00DB25C0, local_4i);
        func_0066E00A(D_00DB25BC, local_4i);
        func_0066E00A(D_00DB25F4, local_4i);
        func_0066E00A(D_00DB25F8, local_4i);
        func_00660965(1, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066E00A(D_00DB25E8, local_4i);
        func_0066E00A(D_00DB25EC, local_4i);
        func_0066E00A(D_00DB25DC, local_4i);
        func_0066E00A(D_00DB25E0, local_4i);
        func_0066E00A(D_00DB25C4, local_4i);
        func_0066E00A(D_00DB25C8, local_4i);
        func_0066E00A(D_00DB25D0, local_4i);
        func_0066E00A(D_00DB25CC, local_4i);
        func_0066E00A(D_00DB25D4, local_4i);
        func_0066E00A(D_00DB25F0, local_4i);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25E8);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25EC);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25E0);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25F0);
    } else {
        func_00660965(0, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066093A((int)D_00DB25E4, local_4i);
        func_0066E00A(D_00DB25D8, local_4i);
        func_0066E00A(D_00DB2634, local_4i);
        func_0066E00A(D_00DB2630, local_4i);
        func_0066E00A(D_00DB25C0, local_4i);
        func_00660965(1, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066E00A(D_00DB25E8, local_4i);
        func_0066E00A(D_00DB25EC, local_4i);
        func_0066E00A(D_00DB25DC, local_4i);
        func_0066E00A(D_00DB25E0, local_4i);
        func_0066E00A(D_00DB2638, local_4i);
        func_0066E00A(D_00DB263C, local_4i);
        func_0066E00A(D_00DB25F0, local_4i);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25E8);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25EC);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25E0);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25F0);
    }
}

/* @draft 0x006C53B4 ff7 func_006C53B4 */
void func_006C53B4(void)
{
    int local_4i;

    local_4i = func_00404D80();
    if (!local_4i) {
        D_00DB2644 = 0;
        D_00DB2648 = 0;
        D_00DB264C = 320;
        D_00DB2650 = 240;
        D_00DB28F4 = 1;
    } else if (local_4i == 1) {
        D_00DB2644 = 160;
        D_00DB2648 = 120;
        D_00DB264C = 320;
        D_00DB2650 = 240;
        D_00DB28F4 = 1;
    } else {
        D_00DB2644 = 0;
        D_00DB2648 = 0;
        D_00DB264C = 640;
        D_00DB2650 = 480;
        D_00DB28F4 = 0;
    }
}

/* @draft 0x006C546A ff7 func_006C546A */
void func_006C546A(S_006C546A_8 *arg0, S_00673C7E_8 *arg1, S_00428FFC_mC *arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = func_00404D80();
    local_4i = func_00673C50();
    func_00673C5A(0);
    arg1->f08 = 0;
    arg1->f44 = 1;
    arg1->f48 = 4;
    arg1->f4C = 0;
    arg1->f24 = (S_00428FFC_mC *)D_00DB353C;
    arg1->f00 |= 0x10;
    arg1->f50 |= 1;
    arg1->f70 |= 0x20;
    if (local_8 == 2) {
        func_00673D79(4, arg1);
        local_Cb = (int)"usfont_a_l.tim";
        arg0->f10 = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
        func_00673D79(4, arg1);
        local_Cb = (int)"usfont_b_l.tim";
        arg0->f14 = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
        arg1->f70 &= ~0x20;
        arg1->f70 |= 0x80;
        local_Cb = (int)"btl_win_a_l.tim";
        func_00673D79(0, arg1);
        arg0->f00 = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
        local_Cb = (int)"btl_win_b_l.tim";
        func_00673D79(4, arg1);
        arg0->f04 = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
        local_Cb = (int)"btl_win_c_l.tim";
        func_00673D79(4, arg1);
        arg0->f08 = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
        local_Cb = (int)"btl_win_d_l.tim";
        func_00673D79(4, arg1);
        arg0->f0C = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
    } else {
        func_00673D79(4, arg1);
        local_Cb = (int)"usfont_l.tim";
        arg0->f10 = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
        arg1->f70 &= ~0x20;
        arg1->f70 |= 0x80;
        local_Cb = (int)"btl_win_l.tim";
        func_00673D79(4, arg1);
        arg0->f04 = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
        func_00673D79(0, arg1);
        arg0->f00 = func_00670A6F(1, 12, arg1, (char *)local_Cb, arg2);
        arg0->f14 = 0;
        arg0->f0C = 0;
        arg0->f08 = 0;
    }
    func_00673D79(0, arg1);
    arg0->f18 = func_00670A6F(1, 10, arg1, 0, arg2);
    func_00673D79(1, arg1);
    arg0->f1C = func_00670A6F(1, 8, arg1, 0, arg2);
    func_00673C5A(local_4i);
    arg1->f08 = local_4i;
}

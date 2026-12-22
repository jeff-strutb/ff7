#include "game.h"

/* @draft 0x0070A800 ff7 func_0070A800 */
void func_0070A800(int arg0)
{
    switch (arg0) {
    case 0:
        break;
    case 1:
        func_0070A91D((int)&D_00DB181C[0], 320, (int)func_0070AE4D, (int)func_0070B063);
        break;
    case 2:
        func_0070A91D((int)&D_00DB181C[0], 320, (int)func_0070AEFF, (int)func_0070B063);
        break;
    case 3:
        func_0070A91D((int)&D_00DB181C[0], 320, (int)func_0070AFB1, (int)func_0070B063);
        break;
    case 4:
        func_0070A91D((int)&D_00DB181C[0], 320, (int)func_0070AC1B, (int)func_0070B063);
        break;
    case 5:
        func_0070A91D((int)&D_00DB181C[0], 320, (int)func_0070ADA8, (int)func_0070B063);
        break;
    case 6:
        func_0070A91D((int)&D_00DB181C[0], 320, (int)func_0070AC91, (int)func_0070B063);
        break;
    case 7:
        func_0070A91D((int)&D_00DB181C[0], 320, (int)func_0070AD18, (int)func_0070B063);
    }
}

/* WHAT IT DOES: Sorts the list of items, with the order and the exchange given as functions.
 * HOW: A quicksort without recursion: the first entry of a part divides it, two arrays of 64 hold the
 *      parts still to do, and the larger part is put there first. The exchange inside a part moves both
 *      ends on after it has taken their values.
 * Entry: the list, its length, function that compares two entries by index, function that exchanges two.
 *      Exit: 1 when sorted, 0 when 64 parts or more are waiting. */
/* @implements 0x0070A91D ff7 func_0070A91D */
s16 func_0070A91D(int arg0, u32 arg1, int arg2, int arg3)
{
    int local_210k[64];
    u32 local_110k;
    u32 local_10Cl;
    u32 local_108d;
    u32 local_104c;
    int local_100a[64];

    if (arg1 < 2) {
        return 1;
    }
    local_104c = 1;
    local_210k[0] = 0;
    local_100a[0] = arg1 - 1;
    while (local_104c--) {
        local_108d = local_210k[local_104c];
        local_10Cl = local_108d + 1;
        local_110k = local_100a[local_104c];
        arg1 = local_110k;
        while (local_10Cl < local_110k) {
            while (local_10Cl < local_110k && ((s16 (*)(s16, s16, int))arg2)(local_10Cl, local_108d, (int)&arg0) < 1) {
                local_10Cl++;
            }
            while (local_10Cl <= local_110k && ((s16 (*)(s16, s16, int))arg2)(local_108d, local_110k, (int)&arg0) < 1) {
                local_110k--;
            }
            if (local_10Cl < local_110k) {
                ((int (*)(s16, s16, int))arg3)(local_10Cl++, local_110k--, (int)&arg0);
            }
        }
        if (((s16 (*)(s16, s16, int))arg2)(local_108d, local_110k, (int)&arg0) > 0) {
            ((int (*)(s16, s16, int))arg3)(local_108d, local_110k, (int)&arg0);
        }
        if (local_110k > local_108d) {
            local_110k--;
        }
        if (local_110k > local_108d && (arg1 > local_10Cl && local_110k - local_108d < arg1 - local_10Cl)) {
            func_0070ABF9((int *)(int)&local_110k, (int *)(int)&arg1);
            func_0070ABF9((int *)(int)&local_108d, (int *)(int)&local_10Cl);
        }
        if (local_110k > local_108d) {
            local_210k[local_104c] = local_108d;
            local_100a[local_104c] = local_110k;
            local_104c++;
        }
        if (arg1 > local_10Cl) {
            local_210k[local_104c] = local_10Cl;
            local_100a[local_104c] = arg1;
            local_104c++;
        }
        if (local_104c >= 64) {
            return 0;
        }
    }
    return 1;
}

/* @draft 0x0070ABF9 ff7 func_0070ABF9 */
void func_0070ABF9(int *arg0, int *arg1)
{
    int local_4i;

    local_4i = *arg0;
    *arg0 = *arg1;
    *arg1 = local_4i;
}

/* @draft 0x0070AC1B ff7 func_0070AC1B */
void func_0070AC1B(s16 arg0, s16 arg1, int *arg2)
{
    u16 local_8a;
    u16 local_4i;

    local_4i = *(u16 *)((char *)*arg2 + arg0 * 2) & 0x1ff;
    local_8a = *(u16 *)((char *)*arg2 + arg1 * 2) & 0x1ff;
    func_0070AC73(local_4i - local_8a);
}

/* @draft 0x0070AC73 ff7 func_0070AC73 */
int func_0070AC73(int arg0)
{
    if (arg0) {
        return arg0 < 0 ? -1 : 1;
    }
    return 0;
}

/* WHAT IT DOES: Compares two entries of the item list by how many there are, the larger number first, for
 *      the sort.
 * HOW: The number is in the upper seven bits. An empty entry (0xFFFF) counts as 0.
 * Entry: two indexes, address of the list pointer. Exit: sign of the second number less the first, left
 *      in the return register by func_0070AC73. */
/* @implements 0x0070AC91 ff7 func_0070AC91 */
void func_0070AC91(s16 arg0, s16 arg1, int *arg2)
{
    s16 value_b;
    s16 value_a;

    if (*(u16 *)((char *)*arg2 + arg0 * 2) == 0xffff) {
        value_a = 0;
    } else {
        value_a = *(u16 *)((char *)*arg2 + arg0 * 2) >> 9;
    }
    if (*(u16 *)((char *)*arg2 + arg1 * 2) == 0xffff) {
        value_b = 0;
    } else {
        value_b = *(u16 *)((char *)*arg2 + arg1 * 2) >> 9;
    }
    func_0070AC73(value_b - value_a);
}

/* WHAT IT DOES: Compares two entries of the item list by how many there are, the smaller number first,
 *      for the sort.
 * HOW: The number is in the upper seven bits. An empty entry (0xFFFF) counts as 20000 and goes to the
 *      end.
 * Entry: two indexes, address of the list pointer. Exit: sign of the first number less the second, left
 *      in the return register by func_0070AC73. */
/* @implements 0x0070AD18 ff7 func_0070AD18 */
void func_0070AD18(s16 arg0, s16 arg1, int *arg2)
{
    u16 value_b;
    u16 value_a;

    if (*(u16 *)((char *)*arg2 + arg0 * 2) == 0xffff) {
        value_a = 0x4e20;
    } else {
        value_a = *(u16 *)((char *)*arg2 + arg0 * 2) >> 9;
    }
    if (*(u16 *)((char *)*arg2 + arg1 * 2) == 0xffff) {
        value_b = 0x4e20;
    } else {
        value_b = *(u16 *)((char *)*arg2 + arg1 * 2) >> 9;
    }
    func_0070AC73(value_a - value_b);
}

/* WHAT IT DOES: Compares two entries of the item list by their place in the table D_00912C08, for the
 *      sort.
 * HOW: The item is in the lower nine bits. An empty entry (0xFFFF) counts as 20000 and goes to the end.
 * Entry: two indexes, address of the list pointer. Exit: sign of the first place less the second, left in
 *      the return register by func_0070AC73. */
/* @implements 0x0070ADA8 ff7 func_0070ADA8 */
void func_0070ADA8(s16 arg0, s16 arg1, int *arg2)
{
    u16 value_b;
    u16 value_a;

    if (*(u16 *)((char *)*arg2 + arg0 * 2) == 0xffff) {
        value_a = 0x4e20;
    } else {
        value_a = D_00912C08[*(u16 *)((char *)*arg2 + arg0 * 2) & 0x1ff];
    }
    if (*(u16 *)((char *)*arg2 + arg1 * 2) == 0xffff) {
        value_b = 0x4e20;
    } else {
        value_b = D_00912C08[*(u16 *)((char *)*arg2 + arg1 * 2) & 0x1ff];
    }
    func_0070AC73(value_a - value_b);
}

/* WHAT IT DOES: Compares two entries of the item list by bit 4 of the flags func_006BB29D gives for an
 *      item, for the sort.
 * HOW: An item with the bit clear is 2, one with it set is 1, an empty entry (0xFFFF) 0; the larger goes
 *      first.
 * Entry: two indexes, address of the list pointer. Exit: sign of the second value less the first, left in
 *      the return register by func_0070AC73. */
/* @implements 0x0070AE4D ff7 func_0070AE4D */
void func_0070AE4D(s16 arg0, s16 arg1, int *arg2)
{
    s16 value_b;
    s16 value_a;

    if (*(u16 *)((char *)*arg2 + arg0 * 2) == 0xffff) {
        value_a = 0;
    } else {
        value_a = func_006BB29D(*(u16 *)((char *)*arg2 + arg0 * 2) & 0x1ff) & 4 ? 1 : 2;
    }
    if (*(u16 *)((char *)*arg2 + arg1 * 2) == 0xffff) {
        value_b = 0;
    } else {
        value_b = func_006BB29D(*(u16 *)((char *)*arg2 + arg1 * 2) & 0x1ff) & 4 ? 1 : 2;
    }
    func_0070AC73(value_b - value_a);
}

/* WHAT IT DOES: Compares two entries of the item list by bit 2 of the flags func_006BB29D gives for an
 *      item, for the sort.
 * HOW: An item with the bit clear is 2, one with it set is 1, an empty entry (0xFFFF) 0; the larger goes
 *      first.
 * Entry: two indexes, address of the list pointer. Exit: sign of the second value less the first, left in
 *      the return register by func_0070AC73. */
/* @implements 0x0070AEFF ff7 func_0070AEFF */
void func_0070AEFF(s16 arg0, s16 arg1, int *arg2)
{
    s16 value_b;
    s16 value_a;

    if (*(u16 *)((char *)*arg2 + arg0 * 2) == 0xffff) {
        value_a = 0;
    } else {
        value_a = func_006BB29D(*(u16 *)((char *)*arg2 + arg0 * 2) & 0x1ff) & 2 ? 1 : 2;
    }
    if (*(u16 *)((char *)*arg2 + arg1 * 2) == 0xffff) {
        value_b = 0;
    } else {
        value_b = func_006BB29D(*(u16 *)((char *)*arg2 + arg1 * 2) & 0x1ff) & 2 ? 1 : 2;
    }
    func_0070AC73(value_b - value_a);
}

/* WHAT IT DOES: Compares two entries of the item list by bit 8 of the flags func_006BB29D gives for an
 *      item, for the sort.
 * HOW: An item with the bit clear is 2, one with it set is 1, an empty entry (0xFFFF) 0; the larger goes
 *      first.
 * Entry: two indexes, address of the list pointer. Exit: sign of the second value less the first, left in
 *      the return register by func_0070AC73. */
/* @implements 0x0070AFB1 ff7 func_0070AFB1 */
void func_0070AFB1(s16 arg0, s16 arg1, int *arg2)
{
    s16 value_b;
    s16 value_a;

    if (*(u16 *)((char *)*arg2 + arg0 * 2) == 0xffff) {
        value_a = 0;
    } else {
        value_a = func_006BB29D(*(u16 *)((char *)*arg2 + arg0 * 2) & 0x1ff) & 8 ? 1 : 2;
    }
    if (*(u16 *)((char *)*arg2 + arg1 * 2) == 0xffff) {
        value_b = 0;
    } else {
        value_b = func_006BB29D(*(u16 *)((char *)*arg2 + arg1 * 2) & 0x1ff) & 8 ? 1 : 2;
    }
    func_0070AC73(value_b - value_a);
}

/* @draft 0x0070B063 ff7 func_0070B063 */
void func_0070B063(s16 arg0, s16 arg1, int *arg2)
{
    func_0070B08A((s16 *)(*arg2 + arg0 * 2), (s16 *)(*arg2 + arg1 * 2));
}

/* @draft 0x0070B08A ff7 func_0070B08A */
void func_0070B08A(s16 *arg0, s16 *arg1)
{
    s16 local_4i;

    local_4i = *arg0;
    *arg0 = *arg1;
    *arg1 = local_4i;
}

/* @draft 0x0070B0B2 ff7 func_0070B0B2 */
void func_0070B0B2(void)
{
    D_00DC2FB0 = 1;
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC3000, 0, 0, 3, 1, 0, 0, 3, 1, 0, 0, 1, 0, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC3014[0].f24, 0, 0, 1, 10, 0, 0, 1, 320, 0, 0, 0, 0, 0, 1);
    func_006EAEF0((S_006EAEF0_8 *)D_00DC3070, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    func_0070B163();
    if (D_00DB28F4 != 1) {
        D_00DC2EA8 = (P_00DC5CF8 *)D_00913338;
    } else {
        D_00DC2EA8 = (P_00DC5CF8 *)D_00913358;
    }
}

/* @draft 0x0070B163 ff7 func_0070B163 */
void func_0070B163(void)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    for (local_4i = local_8a; local_8a < 64; local_8a++) {
        if (D_00DB1F04[local_8a / 8] & 1 << (local_8a & 7)) {
            D_00DC2FB8[local_4i] = local_8a;
            local_4i++;
        }
    }
    for (; local_4i < 64; local_4i++) {
        D_00DC2FB8[local_4i] = 255;
    }
}

/* @draft 0x0070B1E6 ff7 func_0070B1E6 */
int func_0070B1E6(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    for (local_4i = local_8a; local_8a < 10; local_8a++) {
        if (func_005C85F4(arg0, local_8a) != 127) {
            local_4i |= 1 << local_8a;
        }
    }
    local_4i &= ~0x200;
    if (D_00DB1374[arg0].f22 == local_4i) {
        return 1;
    }
    return 0;
}

/* @draft 0x0070B260 ff7 func_0070B260 */
int func_0070B260(int arg0)
{
    int local_4i;

    local_4i = func_006BB29D(arg0);
    switch (arg0) {
    case 98:
        if (!(D_00DB2224 & 2)) {
            local_4i |= 4;
        }
        break;
    case 70:
        if (D_00DB2718 & 0x200) {
            local_4i |= 4;
        }
    }
    return local_4i;
}

/* WHAT IT DOES: Draws the item menu and handles its input, for one frame.
 * HOW: D_00DC2FB0 is the step: 0 the row at the top, 1 the list, 2 who gets the item, 3 the key items, 4
 *      the ways to sort, 5 the list to be sorted by hand. The drawing stands there twice, for the 640 by
 *      480 and the 320 by 240 screen. The input part moves the cursor of the step and uses the item: each
 *      item has its own case.
 * Entry: frame counter, its bit 1 makes the cursors that wait blink. Exit: nothing. */
/* @implements 0x0070B2C5 ff7 func_0070B2C5 */
void func_0070B2C5(int arg0)
{
    int local_44i;
    int local_40k;
    int local_3Ck;
    int local_38h;
    int local_34f;
    int local_30g;
    int local_2Cg;
    int local_28e;
    int local_24b;
    int local_20c;
    int local_1Cc;
    s16 local_18a;
    int local_14n;
    int local_10o[2];
    S_006EBCC3_10 *local_8h;
    u8 local_4i;

    if (D_00DB28F4 != 1) {
        func_006BFA66(D_00DB27F8);
        if (D_00DC2FB0 == 2) {
            if (!D_00DC3014[0].f24) {
                local_44i = D_00DC3150 * 64 + 320;
            } else {
                local_44i = D_00DC3150 * -64;
            }
            if (!D_00DC3150) {
                switch (D_00DB181C[D_00DC3014[0].f28 + D_00DC304C] & 0x1ff) {
                case 6:
                case 70:
                    func_006E1578(0, arg0 % 3 * 120 + 161, 0);
                    break;
                default:
                    func_006E1578(0, D_00DC3074 * 120 + 161, 0);
                }
            }
            if (arg0 & 2) {
                func_006E1578(298, D_00DC3014[0].f28 * 37 + 109, 0x3dcccccd);
            }
            if (D_00DC3150) {
                D_00DC3150--;
            }
        }
        func_006EB650(128);
        switch ((u32)D_00DC2FB0) {
        case 0:
            func_006E1578(D_00DC3000 * 93 + 13, 26, 0x3dcccccd);
            break;
        case 1:
            if (arg0 & 2) {
                func_006E1578(D_00DC3000 * 93 + 13, 26, 0x3dcccccd);
            }
            func_006E1578(298, D_00DC3014[0].f28 * 37 + 109, 0x3dcccccd);
            local_3Ck = D_00DC3014[0].f28 + D_00DC304C;
            if (D_00DB181C[local_3Ck] != 0xffff) {
                func_006EBCC3(27, 64, (char *)func_004195AC(4, D_00DB181C[local_3Ck] & 0x1ff, 0), 7, 0x3dced917);
            }
            break;
        case 2:
            if (arg0 & 2) {
                func_006E1578(D_00DC3000 * 93 + 13, 26, 0);
            }
            local_3Ck = D_00DC3014[0].f28 + D_00DC304C;
            if (D_00DB181C[local_3Ck] != 0xffff) {
                func_006EBCC3(27, 64, (char *)func_004195AC(4, D_00DB181C[local_3Ck] & 0x1ff, 0), 7, 0x3dced917);
            }
            break;
        case 3:
            if (arg0 & 2) {
                func_006E1578(D_00DC3000 * 93 + 13, 26, 0x3a83126f);
            }
            func_006E1578(D_00DC30A8 * 293 + 5, D_00DC30AC * 36 + 129, 0x3a83126f);
            local_3Ck = D_00DC30BC * 2 + D_00DC30A8 + D_00DC30AC * 2;
            if (D_00DC2FB8[local_3Ck] != 255) {
                func_006EBCC3(27, 64, (char *)func_004195AC(14, D_00DC2FB8[local_3Ck], 0), 7, 0x3dced917);
            }
            break;
        case 4:
            if (arg0 & 2) {
                func_006E1578(D_00DC3000 * 93 + 13, 26, 0x3a83126f);
            }
            func_006E1578(D_00DC2EA8->f18 - 30, D_00DC2EA8->f1A + D_00DC30E4 * 26 + 17, 0x3a83126f);
            for (local_20c = 0; local_20c < 8; local_20c++) {
                func_006EBCC3(D_00DC2EA8->f18 + 13, D_00DC2EA8->f1A + local_20c * 26 + 13, (char *)((local_20c + 3) * 12 + (int)D_00912828), 7, 0x3c23d70a);
            }
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2EA8 + 24), 0.01f);
            break;
        case 5:
            if (arg0 & 2) {
                func_006E1578(D_00DC3000 * 93 + 13, 26, 0);
            }
            local_3Ck = D_00DC311C + D_00DC312C;
            if (D_00DB181C[local_3Ck] != 0xffff) {
                func_006EBCC3(27, 64, (char *)func_004195AC(4, D_00DB181C[local_3Ck] & 0x1ff, 0), 7, 0x3dced917);
            }
        }
        if (D_00DC3000 != 2) {
            for (local_20c = 0; local_20c < 3; local_20c++) {
                if (D_00DB1818[local_20c] != 255) {
                    func_006BC462(133, local_20c * 120 + 126, local_20c, 0x3dcccccd);
                    func_006DCE1B(37, local_20c * 120 + 116, local_20c, 0x3dcccccd);
                }
            }
            func_006DDD61((S_006DDD61_8 *)(int)local_10o, 0, 96, 300, 384);
            func_006DDEE0((P_00DC5CF8 *)(int)local_10o, 0.1f);
        }
        for (local_34f = 0; local_34f < 3; local_34f++) {
            func_006EBCC3(local_34f * 93 + 57, 17, (char *)(local_34f * 12 + (int)D_00912828), 7, 0x3dced917);
        }
        func_006F02EA(0, 102, 640, 372);
        if (D_00DC3000 != 2) {
            if (D_00DC2FB0 == 5) {
                if (D_00DC3154 && arg0 & 2) {
                    local_30g = D_00DC2FFC * 37 - D_00DC312C * 37 + D_00DC313C * 9 + (-9);
                    if (local_30g > -37 && local_30g < 0x559) {
                        func_006E1578(291, local_30g + 113, 0);
                    }
                }
                func_006E1578(298, D_00DC311C * 37 + 113, 0x3c23d70a);
                local_14n = 5;
            } else {
                local_14n = 1;
            }
            D_00DC2DD8 = 10;
            D_00DC2DDA = 320;
            D_00DC2DDC = D_00DC3014[local_14n].f00;
            D_00DC2DDE = 618;
            D_00DC2DE0 = 102;
            D_00DC2DE2 = 17;
            D_00DC2DE4 = 372;
            func_006ED430((S_006ED430_8 *)&D_00DC2DD8, 0x3dcccccd);
            local_38h = (D_00DC3014[local_14n].f1C != 0) + 10;
            func_006EB650(9);
            for (local_34f = 0; local_34f < local_38h; local_34f++) {
                local_44i = D_00DC3014[local_14n].f00 + local_34f;
                if (D_00DB181C[local_44i] != 0xffff) {
                    local_3Ck = D_00DB181C[local_44i] & 0x1ff;
                    local_1Cc = func_0070B260(local_3Ck);
                    *(int *)&local_4i = local_1Cc & 4 ? 0 : 7;
                    local_8h = func_004195AC(4, local_3Ck, 8);
                    func_006EBCC3(373, local_34f * 37 + D_00DC3014[local_14n].f10 * 9 + 109, (char *)local_8h, local_4i, 0x3dced917);
                }
            }
            for (local_34f = 0; local_34f < local_38h; local_34f++) {
                local_44i = D_00DC3014[local_14n].f00 + local_34f;
                if (D_00DB181C[local_44i] != 0xffff) {
                    local_3Ck = D_00DB181C[local_44i] & 0x1ff;
                    local_28e = D_00DB181C[local_44i] >> 9;
                    local_1Cc = func_0070B260(local_3Ck);
                    *(int *)&local_4i = local_1Cc & 4 ? 0 : 7;
                    func_0070D851(343, local_34f * 37 + D_00DC3014[local_14n].f10 * 9 + 105, local_3Ck, 0, 0x3dced917);
                    func_006EBDCC(548, local_34f * 37 + D_00DC3014[local_14n].f10 * 9 + 114, 213, local_4i, 0x3dced917);
                    func_006EF8F4(550, local_34f * 37 + D_00DC3014[local_14n].f10 * 9 + 112, local_28e, 3, local_4i, 0x3dced917);
                }
            }
        } else {
            D_00DC2DD8 = 10;
            D_00DC2DDA = 32;
            D_00DC2DDC = D_00DC30BC;
            D_00DC2DDE = 618;
            D_00DC2DE0 = 102;
            D_00DC2DE2 = 17;
            D_00DC2DE4 = 372;
            func_006ED430((S_006ED430_8 *)&D_00DC2DD8, 0x3dcccccd);
            for (local_34f = 0; local_34f < 12; local_34f++) {
                local_44i = D_00DC30BC * 2 + local_34f * 2;
                for (local_2Cg = 0; local_2Cg < 2; local_2Cg++) {
                    local_3Ck = local_44i + local_2Cg;
                    if (D_00DC2FB8[local_3Ck] != 255) {
                        local_8h = func_004195AC(14, D_00DC2FB8[local_3Ck], 8);
                        func_006EBCC3(local_2Cg * 293 + 53, local_34f * 36 + D_00DC30CC * 9 + 124, (char *)local_8h, 7, 0x3dced917);
                    }
                }
            }
        }
        func_006F0502();
        func_006DDEE0(D_00DC2EA8, 0.111f);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2EA8 + 8), 0.2f);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2EA8 + 16), 0.3f);
    } else {
        func_006BFEC7(D_00DB27F8);
        if (D_00DC2FB0 == 2) {
            if (!D_00DC3014[0].f24) {
                local_44i = D_00DC3150 * 32 + 160;
            } else {
                local_44i = D_00DC3150 * -32;
            }
            if (!D_00DC3150) {
                switch (D_00DB181C[D_00DC3014[0].f28 + D_00DC304C] & 0x1ff) {
                case 6:
                case 70:
                    func_006E6F3D(0, arg0 % 3 * 60 + 81, 0);
                    break;
                default:
                    func_006E6F3D(0, D_00DC3074 * 60 + 81, 0);
                }
            }
            if (arg0 & 2) {
                func_006E6F3D(149, D_00DC3014[0].f28 * 19 + 55, 0x3dcccccd);
            }
            if (D_00DC3150) {
                D_00DC3150--;
            }
        }
        func_006EB650(128);
        switch ((u32)D_00DC2FB0) {
        case 0:
            func_006E6F3D(D_00DC3000 * 47 + 7, 13, 0x3dcccccd);
            break;
        case 1:
            if (arg0 & 2) {
                func_006E6F3D(D_00DC3000 * 47 + 7, 13, 0x3dcccccd);
            }
            func_006E6F3D(149, D_00DC3014[0].f28 * 19 + 55, 0x3dcccccd);
            local_3Ck = D_00DC3014[0].f28 + D_00DC304C;
            if (D_00DB181C[local_3Ck] != 0xffff) {
                func_006F0CEA(14, 32, (char *)func_004195AC(4, D_00DB181C[local_3Ck] & 0x1ff, 0), 7, 0x3dced917);
            }
            break;
        case 2:
            if (arg0 & 2) {
                func_006E6F3D(D_00DC3000 * 47 + 7, 13, 0);
            }
            local_3Ck = D_00DC3014[0].f28 + D_00DC304C;
            if (D_00DB181C[local_3Ck] != 0xffff) {
                func_006F0CEA(14, 32, (char *)func_004195AC(4, D_00DB181C[local_3Ck] & 0x1ff, 0), 7, 0x3dced917);
            }
            break;
        case 3:
            if (arg0 & 2) {
                func_006E6F3D(D_00DC3000 * 47 + 7, 13, 0);
            }
            func_006E6F3D(D_00DC30A8 * 146 + 3, D_00DC30AC * 18 + 65, 0);
            local_3Ck = D_00DC30BC * 2 + D_00DC30A8 + D_00DC30AC * 2;
            if (D_00DC2FB8[local_3Ck] != 255) {
                func_006F0CEA(14, 32, (char *)func_004195AC(14, D_00DC2FB8[local_3Ck], 0), 7, 0x3dced917);
            }
            break;
        case 4:
            if (arg0 & 2) {
                func_006E6F3D(D_00DC3000 * 47 + 7, 13, 0);
            }
            func_006E6F3D(D_00DC2EA8->f18 - 15, D_00DC2EA8->f1A + D_00DC30E4 * 13 + 9, 0);
            for (local_20c = 0; local_20c < 8; local_20c++) {
                func_006F0CEA(D_00DC2EA8->f18 + 7, D_00DC2EA8->f1A + local_20c * 13 + 7, (char *)((local_20c + 3) * 12 + (int)D_00912828), 7, 0x3c23d70a);
            }
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2EA8 + 24), 0.01f);
            break;
        case 5:
            if (arg0 & 2) {
                func_006E6F3D(D_00DC3000 * 47 + 7, 13, 0);
            }
            local_3Ck = D_00DC311C + D_00DC312C;
            if (D_00DB181C[local_3Ck] != 0xffff) {
                func_006F0CEA(14, 32, (char *)func_004195AC(4, D_00DB181C[local_3Ck] & 0x1ff, 0), 7, 0x3dced917);
            }
        }
        func_006EB650(8);
        if (D_00DC3000 != 2) {
            for (local_20c = 0; local_20c < 3; local_20c++) {
                if (D_00DB1818[local_20c] != 255) {
                    func_006BC888(67, local_20c * 60 + 63, local_20c, 0x3dcccccd);
                    func_006E308E(19, local_20c * 60 + 58, local_20c, 0x3dcccccd);
                }
            }
            func_006DDD61((S_006DDD61_8 *)(int)local_10o, 0, 48, 150, 192);
            func_006E3FDD((P_00DC5CF8 *)(int)local_10o, 0.1f);
        }
        for (local_34f = 0; local_34f < 3; local_34f++) {
            func_006F0CEA(local_34f * 47 + 29, 9, (char *)(local_34f * 12 + (int)D_00912828), 7, 0x3dced917);
        }
        func_006F3B5E(0, 51, 320, 186);
        if (D_00DC3000 != 2) {
            if (D_00DC2FB0 == 5) {
                if (D_00DC3154 && arg0 & 2) {
                    local_30g = D_00DC2FFC * 19 - D_00DC312C * 19 + D_00DC313C * 5 + (-5);
                    if (local_30g > -19 && local_30g < 361) {
                        func_006E6F3D(145, local_30g + 57, 0);
                    }
                }
                func_006E6F3D(149, D_00DC311C * 19 + 57, 0x3c23d70a);
                local_14n = 5;
            } else {
                local_14n = 1;
            }
            D_00DC2DD8 = 10;
            D_00DC2DDA = 320;
            D_00DC2DDC = D_00DC3014[local_14n].f00;
            D_00DC2DDE = 309;
            D_00DC2DE0 = 51;
            D_00DC2DE2 = 9;
            D_00DC2DE4 = 186;
            func_006F2547((S_006F2547_8 *)&D_00DC2DD8, 0x3dcccccd);
            local_38h = (D_00DC3014[local_14n].f1C != 0) + 10;
            func_006EB650(9);
            for (local_34f = 0; local_34f < local_38h; local_34f++) {
                local_44i = D_00DC3014[local_14n].f00 + local_34f;
                if (D_00DB181C[local_44i] != 0xffff) {
                    local_3Ck = D_00DB181C[local_44i] & 0x1ff;
                    local_1Cc = func_0070B260(local_3Ck);
                    *(int *)&local_4i = local_1Cc & 4 ? 0 : 7;
                    local_8h = func_004195AC(4, local_3Ck, 8);
                    func_006F0CEA(186, local_34f * 19 + D_00DC3014[local_14n].f10 * 5 + 55, (char *)local_8h, local_4i, 0x3dced917);
                }
            }
            for (local_34f = 0; local_34f < local_38h; local_34f++) {
                local_44i = D_00DC3014[local_14n].f00 + local_34f;
                if (D_00DB181C[local_44i] != 0xffff) {
                    local_3Ck = D_00DB181C[local_44i] & 0x1ff;
                    local_28e = D_00DB181C[local_44i] >> 9;
                    local_1Cc = func_0070B260(local_3Ck);
                    *(int *)&local_4i = local_1Cc & 4 ? 0 : 7;
                    func_0070D968(171, local_34f * 19 + D_00DC3014[local_14n].f10 * 5 + 53, local_3Ck, 0, 0x3dced917);
                    func_006F0DF3(274, local_34f * 19 + D_00DC3014[local_14n].f10 * 5 + 57, 213, local_4i, 0x3dced917);
                    func_006F3116(275, local_34f * 19 + D_00DC3014[local_14n].f10 * 5 + 56, local_28e, 3, local_4i, 0x3dced917);
                }
            }
        } else {
            D_00DC2DD8 = 10;
            D_00DC2DDA = 32;
            D_00DC2DDC = D_00DC30BC;
            D_00DC2DDE = 309;
            D_00DC2DE0 = 51;
            D_00DC2DE2 = 9;
            D_00DC2DE4 = 186;
            func_006F2547((S_006F2547_8 *)&D_00DC2DD8, 0x3dcccccd);
            func_006EB650(9);
            for (local_34f = 0; local_34f < 12; local_34f++) {
                local_44i = D_00DC30BC * 2 + local_34f * 2;
                for (local_2Cg = 0; local_2Cg < 2; local_2Cg++) {
                    local_3Ck = local_44i + local_2Cg;
                    if (D_00DC2FB8[local_3Ck] != 255) {
                        local_8h = func_004195AC(14, D_00DC2FB8[local_3Ck], 8);
                        func_006F0CEA(local_2Cg * 146 + 27, local_34f * 18 + D_00DC30CC * 5 + 62, (char *)local_8h, 7, 0x3dced917);
                    }
                }
            }
        }
        func_006F3CA6();
        func_006E3FDD(D_00DC2EA8, 0.111f);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2EA8 + 8), 0.2f);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2EA8 + 16), 0.3f);
    }
    if (!func_006BF9C8()) {
        func_006EAF72((S_006EAF72_8 *)(D_00DC2FB0 * 56 + (int)&D_00DC3000));
        switch ((u32)D_00DC2FB0) {
        case 0:
            if (func_0041AAE4(32)) {
                func_0073B9CA(1);
                switch (D_00DC3000) {
                case 0:
                    D_00DC2FB0 = 1;
                    break;
                case 1:
                    func_006EAEF0((S_006EAEF0_8 *)D_00DC30E0, 0, 0, 1, 8, 0, 0, 1, 8, 0, 0, 0, 1, 0, 0);
                    D_00DC2FB0 = 4;
                    break;
                case 2:
                    func_006EAEF0((S_006EAEF0_8 *)&D_00DC30A8, 0, 0, 2, 10, 0, 0, 2, 32, 0, 0, 2, 0, 0, 1);
                    D_00DC2FB0 = 3;
                }
            } else {
                if (func_006EB5B1(64)) {
                    func_0073B9CA(4);
                    func_006BF9D2(5, 0);
                    func_006BCCAE(0);
                }
            }
            break;
        case 1:
            if (!D_00DC3068) {
                if (func_0041AAE4(32)) {
                    local_3Ck = D_00DC3014[0].f28 + D_00DC304C;
                    if (D_00DB181C[local_3Ck] != 0xffff) {
                        local_3Ck = D_00DB181C[local_3Ck] & 0x1ff;
                        local_1Cc = func_0070B260(local_3Ck);
                        if (!(local_1Cc & 4)) {
                            switch (local_3Ck) {
                            case 103:
                                func_0073B9CA(263);
                                D_00DB168D = 1;
                                D_00DB168C = 6;
                                D_00DB169A = 1;
                                D_00DB169B = 255;
                                D_00DB16C8 = 0xffffff;
                                D_00DB1711 = 1;
                                D_00DB1710 = 7;
                                D_00DB171E = 1;
                                D_00DB171F = 255;
                                D_00DB174C = 0xffffff;
                                break;
                            case 98:
                                func_0073B9CA(263);
                                D_00DB2224 |= 1;
                                func_006BF9D2(5, 0);
                                func_006BCCAE(0);
                                func_006C04ED();
                                break;
                            default:
                                func_0073B9CA(1);
                                D_00DC3150 = 0;
                                D_00DC2FB0 = 2;
                            }
                        } else {
                            func_0073B9CA(3);
                        }
                    } else {
                        func_0073B9CA(3);
                    }
                } else {
                    if (func_0041AAE4(64)) {
                        func_0073B9CA(4);
                        D_00DC2FB0 = 0;
                    }
                }
            }
            break;
        case 2:
            if (!D_00DC3150) {
                if (func_0041AAE4(32)) {
                    local_3Ck = D_00DB181C[D_00DC3014[0].f28 + D_00DC304C] & 0x1ff;
                    local_40k = D_00DB1818[D_00DC3074];
                    if (local_40k == 255 && (local_3Ck != 6 && local_3Ck != 70)) {
                        func_0073B9CA(3);
                    } else {
                        switch ((u32)local_3Ck) {
                        case 13:
                            if (D_00DB1374[local_40k].f1F & 0x20) {
                                func_0073B9CA(3);
                                break;
                            }
                            if (D_00DB1374[local_40k].f1F & 0x10) {
                                D_00DB1374[local_40k].f1F &= 0xef;
                            } else {
                                D_00DB1374[local_40k].f1F |= 0x20;
                            }
                            func_0073B9CA(263);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 14:
                            if (D_00DB1374[local_40k].f1F & 0x20) {
                                D_00DB1374[local_40k].f1F &= 0xdf;
                            } else {
                                if (D_00DB1374[local_40k].f1F & 0x10) {
                                    func_0073B9CA(3);
                                    break;
                                }
                                D_00DB1374[local_40k].f1F |= 0x10;
                            }
                            func_0073B9CA(263);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 87:
                        case 88:
                        case 89:
                        case 90:
                        case 91:
                        case 92:
                        case 93:
                        case 94:
                            if (local_40k == D_009132D9[local_3Ck]) {
                                if (func_0070B1E6(D_009132D9[local_3Ck])) {
                                    func_0073B9CA(384);
                                    D_00DB1374[D_009132D9[local_3Ck]].f22 |= 0x200;
                                    func_006C201F(local_3Ck | 0x200);
                                    if (func_006C2117(local_3Ck) == 0xffff) {
                                        D_00DC2FB0 = 1;
                                    }
                                    func_0070DAE3((u8 *)((local_3Ck - 87) * 3 * 34 + (int)D_009128B0));
                                    func_006BAB3C((char *)&D_00DC2EB0[0], 7);
                                } else {
                                    func_0070DAE3((u8 *)(((local_3Ck - 87) * 3 + 1) * 34 + (int)D_009128B0));
                                    func_006BAB3C((char *)&D_00DC2EB0[0], 7);
                                    func_0073B9CA(3);
                                }
                            } else if (local_40k == 6) {
                                func_0070DAE3((u8 *)D_00912BE0);
                                func_006BAB3C((char *)&D_00DC2EB0[0], 7);
                                func_0073B9CA(3);
                            } else {
                                func_0070DAE3((u8 *)(((local_40k < 6 ? local_40k : local_40k - 1) * 3 + 2) * 34 + (int)D_009128B0));
                                func_006BAB3C((char *)&D_00DC2EB0[0], 7);
                                func_0073B9CA(3);
                            }
                            break;
                        case 71:
                        case 72:
                        case 73:
                        case 74:
                        case 75:
                        case 76:
                            switch ((u32)(local_3Ck - 71)) {
                            case 0:
                                if (D_00DB1374[local_40k].f08 < 255) {
                                    D_00DB1374[local_40k].f08++;
                                } else {
                                    func_0073B9CA(3);
                                    goto L_0070CEF8;
                                }
                                break;
                            case 1:
                                if (D_00DB1374[local_40k].f09 < 255) {
                                    D_00DB1374[local_40k].f09++;
                                } else {
                                    func_0073B9CA(3);
                                    goto L_0070CEF8;
                                }
                                break;
                            case 2:
                                if (D_00DB1374[local_40k].f0A < 255) {
                                    D_00DB1374[local_40k].f0A++;
                                } else {
                                    func_0073B9CA(3);
                                    goto L_0070CEF8;
                                }
                                break;
                            case 3:
                                if (D_00DB1374[local_40k].f0B < 255) {
                                    D_00DB1374[local_40k].f0B++;
                                } else {
                                    func_0073B9CA(3);
                                    goto L_0070CEF8;
                                }
                                break;
                            case 4:
                                if (D_00DB1374[local_40k].f0C < 255) {
                                    D_00DB1374[local_40k].f0C++;
                                } else {
                                    func_0073B9CA(3);
                                    goto L_0070CEF8;
                                }
                                break;
                            case 5:
                                if (D_00DB1374[local_40k].f0D < 255) {
                                    D_00DB1374[local_40k].f0D++;
                                } else {
                                    func_0073B9CA(3);
                                    goto L_0070CEF8;
                                }
                            }
                            func_0073B9CA(263);
                            func_006BB61B(D_00DC3074);
                            func_005CB23C(D_00DC3074);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
L_0070CEF8:
                            break;
                        case 0:
                            if (func_0070DA7F(D_00DC3074) || !D_00DABA81[D_00DC3074].f0F) {
                                func_0073B9CA(3);
                                break;
                            }
                            func_0073B9CA(263);
                            func_006C1C2A(D_00DC3074, 100);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 1:
                            if (func_0070DA7F(D_00DC3074) || !D_00DABA81[D_00DC3074].f0F) {
                                func_0073B9CA(3);
                                break;
                            }
                            func_0073B9CA(263);
                            func_006C1C2A(D_00DC3074, 500);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 3:
                            if (func_0070DAB1(D_00DC3074) || !D_00DABA81[D_00DC3074].f0F) {
                                func_0073B9CA(3);
                                break;
                            }
                            func_0073B9CA(263);
                            func_006C1D7F(D_00DC3074, 100);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 4:
                            if (func_0070DAB1(D_00DC3074) || !D_00DABA81[D_00DC3074].f0F) {
                                func_0073B9CA(3);
                                break;
                            }
                            func_0073B9CA(263);
                            func_006C1D7F(D_00DC3074, 0x2710);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 7:
                            if (D_00DABA81[D_00DC3074].f0F) {
                                func_0073B9CA(3);
                                break;
                            }
                            func_0073B9CA(263);
                            func_006C1C2A(D_00DC3074, D_00DABA81[D_00DC3074].f11 / 4);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 70:
                            local_20c = 0;
                            for (local_24b = local_20c; local_20c < 3; local_20c++) {
                                if (D_00DB1818[local_20c] != 255 && (!func_0070DA7F(local_20c) || !func_0070DAB1(local_20c))) {
                                    local_24b = 1;
                                }
                            }
                            if (local_24b) {
                                for (local_20c = 0; local_20c < 3; local_20c++) {
                                    if (!D_00DABA81[local_20c].f0F || D_00DB1818[local_20c] == 255) {
                                        continue;
                                    }
                                    func_006C1C2A(local_20c, 0x2710);
                                    func_006C1D7F(local_20c, 0x2710);
                                }
                                func_0073B9CA(263);
                                func_006C201F(local_3Ck | 0x200);
                                if (func_006C2117(local_3Ck) == 0xffff) {
                                    D_00DC2FB0 = 1;
                                }
                            } else {
                                func_0073B9CA(3);
                            }
                            break;
                        case 2:
                            if (func_0070DA7F(D_00DC3074) || !D_00DABA81[D_00DC3074].f0F) {
                                func_0073B9CA(3);
                                break;
                            }
                            func_0073B9CA(263);
                            func_006C1C2A(D_00DC3074, 0x2710);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 5:
                            if ((func_0070DA7F(D_00DC3074) && func_0070DAB1(D_00DC3074)) || !D_00DABA81[D_00DC3074].f0F) {
                                func_0073B9CA(3);
                                break;
                            }
                            func_0073B9CA(263);
                            func_006C1C2A(D_00DC3074, 0x2710);
                            func_006C1D7F(D_00DC3074, 0x2710);
                            func_006C201F(local_3Ck | 0x200);
                            if (func_006C2117(local_3Ck) == 0xffff) {
                                D_00DC2FB0 = 1;
                            }
                            break;
                        case 6:
                            local_20c = 0;
                            for (local_24b = local_20c; local_20c < 3; local_20c++) {
                                if (D_00DB1818[local_20c] != 255 && (!func_0070DA7F(local_20c) || !func_0070DAB1(local_20c))) {
                                    local_24b = 1;
                                }
                            }
                            if (local_24b) {
                                for (local_20c = 0; local_20c < 3; local_20c++) {
                                    if (!D_00DABA81[local_20c].f0F || D_00DB1818[local_20c] == 255) {
                                        continue;
                                    }
                                    func_006C1C2A(local_20c, 0x2710);
                                    func_006C1D7F(local_20c, 0x2710);
                                }
                                func_0073B9CA(263);
                                func_006C201F(local_3Ck | 0x200);
                                if (func_006C2117(local_3Ck) == 0xffff) {
                                    D_00DC2FB0 = 1;
                                }
                            } else {
                                func_0073B9CA(3);
                            }
                        }
                    }
                } else {
                    if (func_006EB5B1(64)) {
                        func_0073B9CA(4);
                        D_00DC2FB0 = 1;
                    }
                }
            }
            break;
        case 3:
            if (func_0041AAE4(64)) {
                func_0073B9CA(4);
                D_00DC2FB0 = 0;
            }
            break;
        case 4:
            if (func_0041AAE4(32)) {
                func_0073B9CA(1);
                if (!D_00DC30E4) {
                    func_006EAEF0((S_006EAEF0_8 *)&D_00DC3118, 0, 0, 1, 10, 0, 0, 1, 320, 0, 0, 0, 0, 0, 1);
                    D_00DC3154 = 0;
                    D_00DC2FF8 = 0;
                    D_00DC2FFC = 0;
                    D_00DC2FB0 = 5;
                } else {
                    func_0070A800(D_00DC30E4);
                    D_00DC2FB0 = 0;
                }
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    D_00DC2FB0 = 0;
                }
            }
            break;
        case 5:
            if (func_0041AAE4(32)) {
                switch (D_00DC3154) {
                case 0:
                    func_0073B9CA(1);
                    D_00DC2FF8 = D_00DC3118;
                    D_00DC2FFC = D_00DC311C + D_00DC312C;
                    D_00DC3154++;
                    break;
                case 1:
                    func_0073B9CA(1);
                    local_18a = D_00DB181C[D_00DC2FFC];
                    D_00DB181C[D_00DC2FFC] = D_00DB181C[D_00DC311C + D_00DC312C];
                    D_00DB181C[D_00DC311C + D_00DC312C] = local_18a;
                    D_00DC3154 = 0;
                }
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    D_00DC2FB0 = 0;
                }
            }
        }
    }
}

/* @draft 0x0070D851 ff7 func_0070D851 */
void func_0070D851(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (arg2 < 128) {
        local_10i = 0;
    } else if (arg2 < 256) {
        local_4i = arg2 - 128;
        if (local_4i < 16) {
            local_10i = 1;
        } else if (local_4i < 32) {
            local_10i = 3;
        } else if (local_4i < 48) {
            local_10i = 2;
        } else if (local_4i < 62) {
            local_10i = 5;
        } else if (local_4i < 73) {
            local_10i = 4;
        } else if (local_4i < 87) {
            local_10i = 9;
        } else if (local_4i < 101) {
            local_10i = 6;
        } else if (local_4i < 114) {
            local_10i = 7;
        } else {
            local_10i = 8;
        }
    } else if (arg2 < 288) {
        local_10i = 10;
    } else {
        local_10i = 11;
    }
    local_8e = (local_10i & 1) * 16 + 96;
    local_Cd = local_10i / 2 * 16 + 112;
    func_006EDDBB(arg0, arg1, local_8e, local_Cd, 16, 16, 1, 0, 0, arg4);
}

/* @draft 0x0070D968 ff7 func_0070D968 */
void func_0070D968(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (arg2 < 128) {
        local_10i = 0;
    } else if (arg2 < 256) {
        local_4i = arg2 - 128;
        if (local_4i < 16) {
            local_10i = 1;
        } else if (local_4i < 32) {
            local_10i = 3;
        } else if (local_4i < 48) {
            local_10i = 2;
        } else if (local_4i < 62) {
            local_10i = 5;
        } else if (local_4i < 73) {
            local_10i = 4;
        } else if (local_4i < 87) {
            local_10i = 9;
        } else if (local_4i < 101) {
            local_10i = 6;
        } else if (local_4i < 114) {
            local_10i = 7;
        } else {
            local_10i = 8;
        }
    } else if (arg2 < 288) {
        local_10i = 10;
    } else {
        local_10i = 11;
    }
    local_8e = (local_10i & 1) * 16 + 96;
    local_Cd = local_10i / 2 * 16 + 112;
    func_006F2F00(arg0, arg1, local_8e, local_Cd, 16, 16, 1, 0, 0, arg4);
}

/* @draft 0x0070DA7F ff7 func_0070DA7F */
int func_0070DA7F(int arg0)
{
    if (D_00DABA81[arg0].f11 == D_00DABA81[arg0].f0F) {
        return 1;
    }
    return 0;
}

/* @draft 0x0070DAB1 ff7 func_0070DAB1 */
int func_0070DAB1(int arg0)
{
    if (D_00DABA81[arg0].f15 == D_00DABA81[arg0].f13) {
        return 1;
    }
    return 0;
}

/* @draft 0x0070DAE3 ff7 func_0070DAE3 */
void func_0070DAE3(u8 *arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 80; local_4i++) {
        D_00DC2EB0[local_4i] = *arg0;
        arg0++;
    }
}

/* @draft 0x0070DB1C ff7 func_0070DB1C */
void func_0070DB1C(void)
{
}

/* @draft 0x0070DB21 ff7 func_0070DB21 */
void func_0070DB21(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    for (local_8f = 0; local_8f < 48; local_8f++) {
        D_00DC2DE8[local_8f] = -1;
    }
    for (local_10d = 0; local_10d < 9; local_10d++) {
        if (!(D_00DB23C6 & 1 << local_10d)) {
            continue;
        }
        for (local_Cf = 0; local_Cf < 8; local_Cf++) {
            func_0070DC2F((int *)((int)&D_00DB1374[0].f40 + local_10d * 132 + local_Cf * 4));
        }
        for (local_14i = 0; local_14i < 8; local_14i++) {
            func_0070DC2F((int *)((int)&D_00DB1374[0].f60 + local_10d * 132 + local_14i * 4));
        }
    }
    for (local_4i = 0; local_4i < 200; local_4i++) {
        func_0070DC2F((int *)((int)&D_00DB1A9C[0] + local_4i * 4));
    }
    func_0070DD63();
}

/* @draft 0x0070DC2F ff7 func_0070DC2F */
void func_0070DC2F(int *arg0)
{
    int local_8a;
    int local_4i;

    if (*arg0 == -1) {
    } else {
        for (local_8a = 0; local_8a < 48; local_8a++) {
            if (D_00DC2DE8[local_8a] == -1) {
                D_00DC2DE8[local_8a] = *arg0;
                return;
            }
        }
        local_4i = func_0070DCFD();
        if (D_00912E88[*arg0 & 0xff] < local_4i) {
        } else {
            func_0070DCAF(*arg0, local_4i);
        }
    }
}

/* @draft 0x0070DCAF ff7 func_0070DCAF */
void func_0070DCAF(int arg0, int arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < 48; local_4i++) {
        if (D_00912E88[D_00DC2DE8[local_4i] & 0xff] == arg1) {
            D_00DC2DE8[local_4i] = arg0;
            break;
        }
    }
}

/* @draft 0x0070DCFD ff7 func_0070DCFD */
int func_0070DCFD(void)
{
    int local_8a;
    int local_4i;

    local_8a = 255;
    for (local_4i = 0; local_4i < 48; local_4i++) {
        if (D_00912E88[D_00DC2DE8[local_4i] & 0xff] < local_8a) {
            local_8a = D_00912E88[D_00DC2DE8[local_4i] & 0xff];
        }
    }
    return local_8a;
}

/* @draft 0x0070DD63 ff7 func_0070DD63 */
void func_0070DD63(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 48; local_4i++) {
        if (D_00DC2DE8[local_4i] == -1) {
            continue;
        }
        func_0070DDD5(D_00DC2DE8[local_4i]);
    }
    for (local_4i = 0; local_4i < 48; local_4i++) {
        D_00DB1DBC[local_4i] = D_00DC2DE8[local_4i];
    }
}

/* @draft 0x0070DDD5 ff7 func_0070DDD5 */
void func_0070DDD5(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    for (local_Cd = 0; local_Cd < 9; local_Cd++) {
        if (!(D_00DB23C6 & 1 << local_Cd)) {
            continue;
        }
        for (local_8e = 0; local_8e < 8; local_8e++) {
            if (*(int *)((char *)D_00DB1374 + local_Cd * 132 + local_8e * 4 + 64) == arg0) {
                *(int *)((char *)D_00DB1374 + local_Cd * 132 + local_8e * 4 + 64) = -1;
                return;
            }
        }
        for (local_10i = 0; local_10i < 8; local_10i++) {
            if (*(int *)((char *)D_00DB1374 + local_Cd * 132 + local_10i * 4 + 96) == arg0) {
                *(int *)((char *)D_00DB1374 + local_Cd * 132 + local_10i * 4 + 96) = -1;
                return;
            }
        }
    }
    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_00DB1A9C[local_4i] == arg0) {
            D_00DB1A9C[local_4i] = -1;
            break;
        }
    }
}

/* @draft 0x0070DEF2 ff7 func_0070DEF2 */
void func_0070DEF2(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 48; local_4i++) {
        if (D_00DB1DBC[local_4i] == -1) {
            continue;
        }
        if (func_0070DF4D(D_00DB1DBC[local_4i])) {
            func_006C22AA(D_00DB1DBC[local_4i]);
        }
    }
}

/* @draft 0x0070DF4D ff7 func_0070DF4D */
int func_0070DF4D(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    for (local_8 = 8; local_8 != -1; local_8--) {
        if (!(D_00DB23C6 & 1 << local_8)) {
            continue;
        }
        for (local_4i = 0; local_4i < 8; local_4i++) {
            if (*(int *)((char *)D_00DB1374 + local_8 * 132 + local_4i * 4 + 64) == -1 && *(u8 *)((char *)D_00DAFD18 + D_00DB1374[local_8].f1C * 44 + local_4i + 28)) {
                *(int *)((char *)D_00DB1374 + local_8 * 132 + local_4i * 4 + 64) = arg0;
                return 0;
            }
        }
        for (local_Cb = 0; local_Cb < 8; local_Cb++) {
            if (*(int *)((char *)D_00DB1374 + local_8 * 132 + local_Cb * 4 + 96) == -1 && *(u8 *)((char *)D_00DAE2CA + D_00DB1374[local_8].f1D * 36 + local_Cb + 7)) {
                *(int *)((char *)D_00DB1374 + local_8 * 132 + local_Cb * 4 + 96) = arg0;
                return 0;
            }
        }
    }
    return 1;
}

/* @draft 0x0070E076 ff7 func_0070E076 */
void func_0070E076(int arg0)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        if (*(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 64) == -1) {
            continue;
        }
        func_006C22AA(*(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 64));
        *(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 64) = -1;
    }
    for (local_8a = 0; local_8a < 8; local_8a++) {
        if (*(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 96) == -1) {
            continue;
        }
        func_006C22AA(*(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 96));
        *(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 96) = -1;
    }
    if (D_00DB1374[arg0].f1E != 255) {
        func_006C21BA(D_00DB1374[arg0].f1E + 288 | 0x200);
        D_00DB1374[arg0].f1E = 255;
    }
}

/* @draft 0x0070E196 ff7 func_0070E196 */
void func_0070E196(int arg0)
{
    S_0070E196_m8 *local_8a;
    int local_4i;

    local_8a = (S_0070E196_m8 *)&D_00DB1DBC[0];
    for (local_4i = 0; local_4i < 3; local_4i++) {
        *(u8 *)((char *)local_8a + local_4i) = D_00DB1818[local_4i];
    }
    local_8a->f04 = D_00DB1374[arg0].f1C;
    local_8a->f05 = D_00DB1374[arg0].f1D;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        *(int *)((char *)local_8a + local_4i * 4 + 72) = D_00DB1A9C[local_4i];
        D_00DB1A9C[local_4i] = -1;
    }
    for (local_4i = 0; local_4i < 8; local_4i++) {
        *(int *)((char *)local_8a + local_4i * 4 + 8) = *(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 64);
        *(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 64) = -1;
        *(int *)((char *)local_8a + local_4i * 4 + 40) = *(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 96);
        *(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 96) = -1;
    }
    D_00DB1374[arg0].f1C = 0;
}

/* @draft 0x0070E2CC ff7 func_0070E2CC */
void func_0070E2CC(int arg0)
{
    S_0070E2CC_m8 *local_8a;
    int local_4i;

    local_8a = (S_0070E2CC_m8 *)&D_00DB1DBC[0];
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00DB1818[local_4i] = *(u8 *)((char *)local_8a + local_4i);
    }
    D_00DB1374[arg0].f1C = local_8a->f04;
    D_00DB1374[arg0].f1D = local_8a->f05;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00DB1A9C[local_4i] = *(int *)((char *)local_8a + local_4i * 4 + 72);
    }
    for (local_4i = 0; local_4i < 8; local_4i++) {
        *(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 64) = *(int *)((char *)local_8a + local_4i * 4 + 8);
        *(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 96) = *(int *)((char *)local_8a + local_4i * 4 + 40);
    }
}

#include "game.h"

/* @draft 0x006796F0 ff7 func_006796F0 */
void func_006796F0(int *arg0)
{
    if (arg0) {
        ((Com2_0 *)arg0)->m2();
    }
}

/* @draft 0x00679707 ff7 func_00679707 */
void func_00679707(int *arg0)
{
    func_006796F0((int *)*arg0);
    *arg0 = 0;
}

/* @draft 0x00679723 ff7 func_00679723 */
int func_00679723(S_0040AA70_m8 *arg0)
{
    int local_4i;

    local_4i = 0;
    func_006646C9(((Com6_2 *)arg0->f2C0)->m6((int)&local_4i, 0), "C:\\lib\\src\\graphics\\dx_mat.cpp", 36);
    return local_4i;
}

/* @draft 0x00679763 ff7 func_00679763 */
void func_00679763(int arg0)
{
    if (arg0) {
        func_0065F610(arg0, "C:\\lib\\src\\graphics\\dx_mat.cpp", 49);
    }
}

/* @draft 0x00679781 ff7 func_00679781 */
S_00428FFC_mC *func_00679781(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 80, "C:\\lib\\src\\graphics\\dx_mat.cpp", 57);
    if (local_4i) {
        local_4i->f00 = 1.12e-43f;
        local_4i->f4C = (S_00428FFC_mC *)1;
    }
    return local_4i;
}

/* WHAT IT DOES: sets one of the four colors of a material.
 * HOW: The place is chosen first, then the four values are stored with the first and the third
 *      exchanged.
 * Entry: arg0 the color to set, 0 to 3. arg1 the color, blue first. arg2 the material, it may be
 *      0.
 * Exit: the color is stored, red first. Another number than 0 to 3 changes nothing. */
/* @implements 0x006797BB ff7 func_006797BB */
void func_006797BB(int arg0, S_006797BB_C *arg1, S_006A2B67_m54 *arg2)
{
    S_006797BB_m4 *local_4i;

    if (arg2) {
        local_4i = 0;
        switch ((u32)arg0) {
        case 0:
            local_4i = (S_006797BB_m4 *)((int)arg2 + 20);
            break;
        case 1:
            local_4i = (S_006797BB_m4 *)((int)arg2 + 4);
            break;
        case 2:
            local_4i = (S_006797BB_m4 *)((int)arg2 + 36);
            break;
        case 3:
            local_4i = (S_006797BB_m4 *)((int)arg2 + 52);
        }
        if (local_4i) {
            local_4i->f00 = (double)arg1->f08;
            local_4i->f04 = (double)arg1->f04;
            local_4i->f08 = arg1->f00;
            local_4i->f0C = (double)arg1->f0C;
        }
    }
}

/* @draft 0x00679856 ff7 func_00679856 */
void func_00679856(int arg0)
{
    if (arg0) {
        func_0065F610(arg0, "C:\\lib\\src\\graphics\\dx_mat.cpp", 107);
    }
}

/* @draft 0x00679874 ff7 func_00679874 */
S_00428FFC_mC *func_00679874(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 100, "C:\\lib\\src\\graphics\\dx_mat.cpp", 115);
    if (local_4i) {
        local_4i->f00 = 1e-45f;
        local_4i->f04 = 1e-45f;
        *(int *)((char *)local_4i + 12) = -1;
        local_4i->f24 = 3e-45f;
        *(int *)((char *)local_4i + 40) = -1;
        local_4i->f34 = (S_00428FFC_mC *)2;
        local_4i->f38 = (S_00428FFC_mC *)1;
        local_4i->f3C = (S_00428FFC_mC *)2;
        local_4i->f44 = (S_00428FFC_mC *)4;
    }
    return local_4i;
}

/* @draft 0x006798F4 ff7 func_006798F4 */
float func_006798F4(float arg0)
{
    float local_4i;

    local_4i = arg0 * 0.017453292519944444;
    return local_4i;
}

/* @draft 0x00679908 ff7 func_00679908 */
float func_00679908(float arg0)
{
    float local_4i;

    local_4i = arg0 * 57.29577951307855;
    return local_4i;
}

/* @draft 0x0067991C ff7 func_0067991C */
void func_0067991C(int arg0, S_0040AA70_m8 *arg1)
{
    if (arg0 && (arg1 && arg1->f2C4)) {
        func_006646C9(((Com18_1 *)arg1->f2C4)->m18(arg0), "C:\\lib\\src\\graphics\\dx_mat.cpp", 163);
    }
}

/* @draft 0x00679968 ff7 func_00679968 */
S_00428FFC_mC *func_00679968(S_0040AA70_m8 *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0 && arg0->f2C4) {
        func_006646C9(((Com15_1 *)arg0->f2C4)->m15((int)&local_4i), "C:\\lib\\src\\graphics\\dx_mat.cpp", 178);
    }
    return local_4i;
}

/* @draft 0x006799BB ff7 func_006799BB */
void func_006799BB(int arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2)
{
    if (arg0 && (arg1 && arg2)) {
        func_006646C9(((Com16_2 *)arg2->f2C4)->m16((int)arg1, arg0), "C:\\lib\\src\\graphics\\dx_mat.cpp", 203);
    }
}

/* @draft 0x00679A05 ff7 func_00679A05 */
void func_00679A05(int arg0, int arg1, S_00679A05_10 *arg2)
{
    if (arg0 && (arg1 && arg2)) {
        func_006646C9(((Com17_2 *)arg2->f2C4)->m17(arg1, arg0), "C:\\lib\\src\\graphics\\dx_mat.cpp", 223);
    }
}

/* @draft 0x00679A4F ff7 func_00679A4F */
void func_00679A4F(int arg0)
{
    if (arg0) {
        func_0065F610(arg0, "C:\\lib\\src\\graphics\\dx_mat.cpp", 234);
    }
}

/* @draft 0x00679A70 ff7 func_00679A70 */
S_00428FFC_mC *func_00679A70(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 64, "C:\\lib\\src\\graphics\\dx_mat.cpp", 242);
    if (local_4i) {
        local_4i->f00 = 1.0f;
        local_4i->f14 = 1.0f;
        local_4i->f28 = 1.0f;
        local_4i->f3C = (S_00428FFC_mC *)0x3f800000;
    }
    return local_4i;
}

/* WHAT IT DOES: Multiplies the upper left 3 by 3 parts of two matrices. Nothing is known to reach
 *      it.
 * HOW: The first row is hand-written assembly in the original, with the additions in another
 *      order.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *      floats.
 * Exit: nothing; nine numbers of the result are written, the fourth row and column stay. */
/* @draft 0x00679AC1 ff7 func_00679AC1 */
void func_00679AC1(float (*left)[4], float (*right)[4], float (*result)[4])
{
    int i;

    result[0][0] = left[0][0] * right[0][0] + left[0][1] * right[1][0] + left[0][2] * right[2][0];
    result[0][1] = left[0][0] * right[0][1] + (left[0][1] * right[1][1] + left[0][2] * right[2][1]);
    result[0][2] = left[0][2] * right[2][2] + left[0][0] * right[0][2] + left[0][1] * right[1][2];
    for (i = 1; i < 3; i++) {
        result[i][0] = left[i][0] * right[0][0] + left[i][1] * right[1][0] + left[i][2] * right[2][0];
        result[i][1] = left[i][0] * right[0][1] + left[i][1] * right[1][1] + left[i][2] * right[2][1];
        result[i][2] = left[i][0] * right[0][2] + left[i][1] * right[1][2] + left[i][2] * right[2][2];
    }
}

/* @draft 0x00679C4F ff7 func_00679C4F */
void func_00679C4F(S_00679C4F_8 *arg0, S_005EF440_m4 *arg1, S_00679C4F_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f04 + arg0->f08 * arg1->f08;
    arg2->f04 = arg0->f00 * arg1->f10 + arg0->f04 * arg1->f14 + arg0->f08 * arg1->f18;
    arg2->f08 = arg0->f00 * arg1->f20 + arg0->f04 * arg1->f24 + arg0->f08 * arg1->f28;
    arg2->f10 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f18 * arg1->f08;
    arg2->f14 = arg0->f10 * arg1->f10 + arg0->f14 * arg1->f14 + arg0->f18 * arg1->f18;
    arg2->f18 = arg0->f10 * arg1->f20 + arg0->f14 * arg1->f24 + arg0->f18 * arg1->f28;
    arg2->f20 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f04 + arg0->f28 * arg1->f08;
    arg2->f24 = arg0->f20 * arg1->f10 + arg0->f24 * arg1->f14 + arg0->f28 * arg1->f18;
    arg2->f28 = arg0->f20 * arg1->f20 + arg0->f24 * arg1->f24 + arg0->f28 * arg1->f28;
}

/* @draft 0x00679DEB ff7 func_00679DEB */
void func_00679DEB(S_00679DEB_8 *arg0, S_00679DEB_C *arg1, S_00679DEB_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f10 + arg0->f08 * arg1->f20;
    arg2->f04 = arg0->f00 * arg1->f04 + arg0->f04 * arg1->f14 + arg0->f08 * arg1->f24;
    arg2->f08 = arg0->f00 * arg1->f08 + arg0->f04 * arg1->f18 + arg0->f08 * arg1->f28;
    arg2->f10 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f10 + arg0->f18 * arg1->f20;
    arg2->f14 = arg0->f10 * arg1->f04 + arg0->f14 * arg1->f14 + arg0->f18 * arg1->f24;
    arg2->f18 = arg0->f10 * arg1->f08 + arg0->f14 * arg1->f18 + arg0->f18 * arg1->f28;
    arg2->f20 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f10 + arg0->f28 * arg1->f20;
    arg2->f24 = arg0->f20 * arg1->f04 + arg0->f24 * arg1->f14 + arg0->f28 * arg1->f24;
    arg2->f28 = arg0->f20 * arg1->f08 + arg0->f24 * arg1->f18 + arg0->f28 * arg1->f28;
    arg2->f30 = arg0->f30 * arg1->f00 + arg0->f34 * arg1->f10 + arg0->f38 * arg1->f20 + arg1->f30;
    arg2->f34 = arg0->f30 * arg1->f04 + arg0->f34 * arg1->f14 + arg0->f38 * arg1->f24 + arg1->f34;
    arg2->f38 = arg0->f30 * arg1->f08 + arg0->f34 * arg1->f18 + arg0->f38 * arg1->f28 + arg1->f38;
}

/* @draft 0x0067A022 ff7 func_0067A022 */
void func_0067A022(S_0067A022_8 *arg0, S_0067A022_C *arg1, S_0067A022_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f10 + arg0->f08 * arg1->f20;
    arg2->f04 = arg0->f00 * arg1->f04 + arg0->f04 * arg1->f14 + arg0->f08 * arg1->f24;
    arg2->f08 = arg0->f00 * arg1->f08 + arg0->f04 * arg1->f18 + arg0->f08 * arg1->f28;
    arg2->f10 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f10 + arg0->f18 * arg1->f20;
    arg2->f14 = arg0->f10 * arg1->f04 + arg0->f14 * arg1->f14 + arg0->f18 * arg1->f24;
    arg2->f18 = arg0->f10 * arg1->f08 + arg0->f14 * arg1->f18 + arg0->f18 * arg1->f28;
    arg2->f20 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f10 + arg0->f28 * arg1->f20;
    arg2->f24 = arg0->f20 * arg1->f04 + arg0->f24 * arg1->f14 + arg0->f28 * arg1->f24;
    arg2->f28 = arg0->f20 * arg1->f08 + arg0->f24 * arg1->f18 + arg0->f28 * arg1->f28;
    arg2->f0C = arg0->f00 * arg1->f0C + arg0->f04 * arg1->f1C + arg0->f08 * arg1->f2C + arg0->f0C;
    arg2->f1C = arg0->f10 * arg1->f0C + arg0->f14 * arg1->f1C + arg0->f18 * arg1->f2C + arg0->f1C;
    arg2->f2C = arg0->f30 * arg1->f0C + arg0->f34 * arg1->f1C + arg0->f38 * arg1->f2C + arg0->f2C;
}

/* @draft 0x0067A259 ff7 func_0067A259 */
void func_0067A259(S_0067A259_8 *arg0, S_0067A259_C *arg1, S_0067A259_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f10 + arg0->f08 * arg1->f20 + arg0->f0C * arg1->f30;
    arg2->f04 = arg0->f00 * arg1->f04 + arg0->f04 * arg1->f14 + arg0->f08 * arg1->f24 + arg0->f0C * arg1->f34;
    arg2->f08 = arg0->f00 * arg1->f08 + arg0->f04 * arg1->f18 + arg0->f08 * arg1->f28 + arg0->f0C * arg1->f38;
    arg2->f0C = arg0->f00 * arg1->f0C + arg0->f04 * arg1->f1C + arg0->f08 * arg1->f2C + arg0->f0C * arg1->f3C;
    arg2->f10 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f10 + arg0->f18 * arg1->f20 + arg0->f1C * arg1->f30;
    arg2->f14 = arg0->f10 * arg1->f04 + arg0->f14 * arg1->f14 + arg0->f18 * arg1->f24 + arg0->f1C * arg1->f34;
    arg2->f18 = arg0->f10 * arg1->f08 + arg0->f14 * arg1->f18 + arg0->f18 * arg1->f28 + arg0->f1C * arg1->f38;
    arg2->f1C = arg0->f10 * arg1->f0C + arg0->f14 * arg1->f1C + arg0->f18 * arg1->f2C + arg0->f1C * arg1->f3C;
    arg2->f20 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f10 + arg0->f28 * arg1->f20 + arg0->f2C * arg1->f30;
    arg2->f24 = arg0->f20 * arg1->f04 + arg0->f24 * arg1->f14 + arg0->f28 * arg1->f24 + arg0->f2C * arg1->f34;
    arg2->f28 = arg0->f20 * arg1->f08 + arg0->f24 * arg1->f18 + arg0->f28 * arg1->f28 + arg0->f2C * arg1->f38;
    arg2->f2C = arg0->f20 * arg1->f0C + arg0->f24 * arg1->f1C + arg0->f28 * arg1->f2C + arg0->f2C * arg1->f3C;
    arg2->f30 = arg0->f30 * arg1->f00 + arg0->f34 * arg1->f10 + arg0->f38 * arg1->f20 + arg0->f3C * arg1->f30;
    arg2->f34 = arg0->f30 * arg1->f04 + arg0->f34 * arg1->f14 + arg0->f38 * arg1->f24 + arg0->f3C * arg1->f34;
    arg2->f38 = arg0->f30 * arg1->f08 + arg0->f34 * arg1->f18 + arg0->f38 * arg1->f28 + arg0->f3C * arg1->f38;
    arg2->f3C = arg0->f30 * arg1->f0C + arg0->f34 * arg1->f1C + arg0->f38 * arg1->f2C + arg0->f3C * arg1->f3C;
}

/* @draft 0x0067A615 ff7 func_0067A615 */
void func_0067A615(S_006612A9_C *arg0, S_005EF440_m4 *arg1)
{
    int local_40m[16];

    *(Block64 *)local_40m = *(Block64 *)arg1;
    func_0066C3F4((int)local_40m, (int)arg0, (int)arg1);
}

/* @draft 0x0067A644 ff7 func_0067A644 */
void func_0067A644(S_0067A644_8 *arg0, S_0067A644_C *arg1, S_0067A644_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f04 + arg0->f08 * arg1->f08 + arg0->f0C * arg1->f0C;
    arg2->f04 = arg0->f00 * arg1->f10 + arg0->f04 * arg1->f14 + arg0->f08 * arg1->f18 + arg0->f0C * arg1->f1C;
    arg2->f08 = arg0->f00 * arg1->f20 + arg0->f04 * arg1->f24 + arg0->f08 * arg1->f28 + arg0->f0C * arg1->f2C;
    arg2->f0C = arg0->f00 * arg1->f30 + arg0->f04 * arg1->f34 + arg0->f08 * arg1->f38 + arg0->f0C * arg1->f3C;
    arg2->f10 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f18 * arg1->f08 + arg0->f1C * arg1->f0C;
    arg2->f14 = arg0->f10 * arg1->f10 + arg0->f14 * arg1->f14 + arg0->f18 * arg1->f18 + arg0->f1C * arg1->f1C;
    arg2->f18 = arg0->f10 * arg1->f20 + arg0->f14 * arg1->f24 + arg0->f18 * arg1->f28 + arg0->f1C * arg1->f2C;
    arg2->f1C = arg0->f10 * arg1->f30 + arg0->f14 * arg1->f34 + arg0->f18 * arg1->f38 + arg0->f1C * arg1->f3C;
    arg2->f20 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f2C * arg1->f0C;
    arg2->f24 = arg0->f20 * arg1->f10 + arg0->f24 * arg1->f14 + arg0->f28 * arg1->f18 + arg0->f2C * arg1->f1C;
    arg2->f28 = arg0->f20 * arg1->f20 + arg0->f24 * arg1->f24 + arg0->f28 * arg1->f28 + arg0->f2C * arg1->f2C;
    arg2->f2C = arg0->f20 * arg1->f30 + arg0->f24 * arg1->f34 + arg0->f28 * arg1->f38 + arg0->f2C * arg1->f3C;
    arg2->f30 = arg0->f30 * arg1->f00 + arg0->f34 * arg1->f04 + arg0->f38 * arg1->f08 + arg0->f3C * arg1->f0C;
    arg2->f34 = arg0->f30 * arg1->f10 + arg0->f34 * arg1->f14 + arg0->f38 * arg1->f18 + arg0->f3C * arg1->f1C;
    arg2->f38 = arg0->f30 * arg1->f20 + arg0->f34 * arg1->f24 + arg0->f38 * arg1->f28 + arg0->f3C * arg1->f2C;
    arg2->f3C = arg0->f30 * arg1->f30 + arg0->f34 * arg1->f34 + arg0->f38 * arg1->f38 + arg0->f3C * arg1->f3C;
}

/* @draft 0x0067AA00 ff7 func_0067AA00 */
void func_0067AA00(S_0067AA00_8 *arg0, S_0067AA00_C *arg1, S_0067AA00_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f10 * arg1->f04 + arg0->f20 * arg1->f08;
    arg2->f04 = arg0->f04 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f24 * arg1->f08;
    arg2->f08 = arg0->f08 * arg1->f00 + arg0->f18 * arg1->f04 + arg0->f28 * arg1->f08;
}

/* @draft 0x0067AA8A ff7 func_0067AA8A */
void func_0067AA8A(S_0067AA8A_8 *arg0, S_0067AA8A_C *arg1, S_0067AA8A_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f10 * arg1->f04 + arg0->f20 * arg1->f08 + arg0->f30;
    arg2->f04 = arg0->f04 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f24 * arg1->f08 + arg0->f34;
    arg2->f08 = arg0->f08 * arg1->f00 + arg0->f18 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f38;
    arg2->f0C = arg0->f0C * arg1->f00 + arg0->f1C * arg1->f04 + arg0->f2C * arg1->f08 + arg0->f3C;
}

/* @draft 0x0067AB59 ff7 func_0067AB59 */
void func_0067AB59(S_0067AB59_8 *arg0, S_0067AB59_C *arg1, S_0067AB59_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f10 * arg1->f04 + arg0->f20 * arg1->f08 + arg0->f30;
    arg2->f04 = arg0->f04 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f24 * arg1->f08 + arg0->f34;
    arg2->f08 = arg0->f08 * arg1->f00 + arg0->f18 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f38;
}

/* @draft 0x0067ABF5 ff7 func_0067ABF5 */
void func_0067ABF5(S_0067ABF5_8 *arg0, S_0067ABF5_C *arg1, S_0067ABF5_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f04 + arg0->f08 * arg1->f08 + arg0->f0C * arg1->f0C;
    arg2->f04 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f18 * arg1->f08 + arg0->f1C * arg1->f0C;
    arg2->f08 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f2C * arg1->f0C;
    arg2->f0C = arg0->f30 * arg1->f00 + arg0->f34 * arg1->f04 + arg0->f38 * arg1->f08 + arg0->f3C * arg1->f0C;
}

/* @draft 0x0067ACE4 ff7 func_0067ACE4 */
void func_0067ACE4(S_0067ACE4_8 *arg0, S_0067ACE4_C *arg1, S_0067ACE4_10 *arg2)
{
    arg2->f08 = arg0->f08 * arg1->f00 + arg0->f18 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f38;
}

/* @draft 0x0067AD1C ff7 func_0067AD1C */
void func_0067AD1C(S_0067AD1C_8 *arg0, S_0067AD1C_C *arg1, S_0067AD1C_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f04 + arg0->f08 * arg1->f08;
    arg2->f04 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f18 * arg1->f08;
    arg2->f08 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f04 + arg0->f28 * arg1->f08;
}

/* @draft 0x0067ADA6 ff7 func_0067ADA6 */
void func_0067ADA6(S_0067ADA6_8 *arg0, S_0067ADA6_C *arg1, S_0067ADA6_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f04 + arg0->f08 * arg1->f08 + arg0->f0C;
    arg2->f04 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f18 * arg1->f08 + arg0->f1C;
    arg2->f08 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f2C;
    arg2->f0C = arg0->f30 * arg1->f00 + arg0->f34 * arg1->f04 + arg0->f38 * arg1->f08 + arg0->f3C;
}

/* @draft 0x0067AE75 ff7 func_0067AE75 */
void func_0067AE75(S_0067AE75_8 *arg0, S_0067AE75_C *arg1, S_0067AE75_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f04 + arg0->f08 * arg1->f08 + arg0->f0C;
    arg2->f04 = arg0->f10 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f18 * arg1->f08 + arg0->f1C;
    arg2->f08 = arg0->f20 * arg1->f00 + arg0->f24 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f2C;
}

/* @draft 0x0067AF11 ff7 func_0067AF11 */
void func_0067AF11(S_0067AF11_8 *arg0, S_0067AF11_C *arg1, S_0067AF11_10 *arg2)
{
    arg2->f00 = arg0->f00 * arg1->f00 + arg0->f10 * arg1->f04 + arg0->f20 * arg1->f08 + arg0->f30 * arg1->f0C;
    arg2->f04 = arg0->f04 * arg1->f00 + arg0->f14 * arg1->f04 + arg0->f24 * arg1->f08 + arg0->f34 * arg1->f0C;
    arg2->f08 = arg0->f08 * arg1->f00 + arg0->f18 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f38 * arg1->f0C;
    arg2->f0C = arg0->f0C * arg1->f00 + arg0->f1C * arg1->f04 + arg0->f2C * arg1->f08 + arg0->f3C * arg1->f0C;
}

/* @draft 0x0067B000 ff7 func_0067B000 */
void func_0067B000(S_0067B000_8 *arg0, S_0067B000_C *arg1, S_0067B000_10 *arg2)
{
    arg2->f08 = arg0->f08 * arg1->f00 + arg0->f18 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f38;
}

/* @draft 0x0067B038 ff7 func_0067B038 */
void func_0067B038(S_0067B038_8 *arg0)
{
    float local_4i;

    if (arg0->f0C > 0.0f) {
        local_4i = 1.0f / arg0->f0C;
        arg0->f00 *= local_4i;
        arg0->f04 *= local_4i;
        arg0->f08 *= local_4i;
        arg0->f0C = 1.0f;
    }
}

/* @draft 0x0067B097 ff7 func_0067B097 */
void func_0067B097(S_0067B097_8 *arg0, S_0067B097_C *arg1)
{
    float local_4i;

    if (arg0->f0C > 0.0f) {
        local_4i = 1.0f / arg0->f0C;
        arg1->f00 = arg0->f00 * local_4i;
        arg1->f04 = arg0->f04 * local_4i;
        arg1->f08 = arg0->f08 * local_4i;
        arg1->f0C = 0x3f800000;
    }
}

/* @draft 0x0067B0F6 ff7 func_0067B0F6 */
void func_0067B0F6(S_0067B0F6_8 *arg0, S_0067B0F6_C *arg1)
{
    float local_4i;

    if (arg0->f0C > 0.0f) {
        local_4i = 1.0f / arg0->f0C;
        arg1->f00 = arg0->f00 * local_4i;
        arg1->f04 = arg0->f04 * local_4i;
        arg1->f08 = arg0->f08 * local_4i;
        arg1->f0C = *(int *)&local_4i;
    }
}

/* @draft 0x0067B154 ff7 func_0067B154 */
void func_0067B154(S_0067B154_8 *arg0, S_006AEDD1_10 *arg1)
{
    float local_4i;

    if (arg0->f0C > 0.0f) {
        local_4i = 1.0f / arg0->f0C;
        arg1->f00 = arg0->f00 * local_4i;
        arg1->f04 = arg0->f04 * local_4i;
        arg1->f08 = arg0->f08 * local_4i;
        arg1->f10 = *(int *)((char *)arg0 + 12);
        arg1->f0C = *(int *)&local_4i;
    } else {
        arg1->f10 = *(int *)((char *)arg0 + 12);
    }
}

/* @draft 0x0067B1CC ff7 func_0067B1CC */
void func_0067B1CC(S_0067B1CC_8 *arg0)
{
    arg0->f00 = 0x3f800000;
    arg0->f04 = 0;
    arg0->f08 = 0;
    arg0->f0C = 0;
    arg0->f10 = 0;
    arg0->f14 = 0x3f800000;
    arg0->f18 = 0;
    arg0->f1C = 0;
    arg0->f20 = 0;
    arg0->f24 = 0;
    arg0->f28 = 0x3f800000;
    arg0->f2C = 0;
    arg0->f30 = 0;
    arg0->f34 = 0;
    arg0->f38 = 0;
    arg0->f3C = 0x3f800000;
}

/* @draft 0x0067B270 ff7 func_0067B270 */
void func_0067B270(S_0067B270_8 *arg0)
{
    arg0->f00 = 0x3f800000;
    arg0->f04 = 0;
    arg0->f08 = 0;
    arg0->f10 = 0;
    arg0->f14 = 0x3f800000;
    arg0->f18 = 0;
    arg0->f20 = 0;
    arg0->f24 = 0;
    arg0->f28 = 0x3f800000;
}

/* @draft 0x0067B2CE ff7 func_0067B2CE */
void func_0067B2CE(S_00679C4F_10 *arg0)
{
    arg0->f30 = 0;
    arg0->f34 = 0;
    arg0->f38 = 0;
    arg0->f3C = 0x3f800000;
}

/* @draft 0x0067B2FB ff7 func_0067B2FB */
void func_0067B2FB(S_0067B2FB_8 *arg0)
{
    arg0->f0C = 0;
    arg0->f1C = 0;
    arg0->f2C = 0;
    arg0->f3C = 0x3f800000;
}

/* @draft 0x0067B328 ff7 func_0067B328 */
void func_0067B328(S_0067B328_8 *arg0)
{
    arg0->f0C = 0;
    arg0->f1C = 0;
    arg0->f2C = 0;
    arg0->f3C = 0x3f800000;
    arg0->f30 = 0;
    arg0->f34 = 0;
    arg0->f38 = 0;
}

/* @draft 0x0067B373 ff7 func_0067B373 */
void func_0067B373(int arg0, S_005EF440_m4 *arg1)
{
    func_0066BF60(arg1);
    *(int *)arg1 = arg0;
    *(int *)((char *)arg1 + 20) = arg0;
    *(int *)((char *)arg1 + 40) = arg0;
}

/* @draft 0x0067B39E ff7 func_0067B39E */
void func_0067B39E(S_0067B39E_8 *arg0, S_005EF440_m4 *arg1)
{
    func_0066BF60(arg1);
    *(int *)arg1 = arg0->f00;
    *(int *)((char *)arg1 + 20) = arg0->f04;
    *(int *)((char *)arg1 + 40) = arg0->f08;
}

/* @draft 0x0067B3D1 ff7 func_0067B3D1 */
void func_0067B3D1(S_0067B3D1_8 *arg0, S_005EF440_m4 *arg1)
{
    *(int *)((char *)arg1 + 48) = arg0->f00;
    *(int *)((char *)arg1 + 52) = arg0->f04;
    *(int *)((char *)arg1 + 56) = arg0->f08;
}

/* @draft 0x0067B3F9 ff7 func_0067B3F9 */
void func_0067B3F9(S_0067B3F9_8 *arg0, S_0067B3F9_C *arg1)
{
    arg1->f30 = arg0->f00;
    arg1->f34 = arg0->f04;
    arg1->f38 = arg0->f08;
}

/* @draft 0x0067B421 ff7 func_0067B421 */
void func_0067B421(S_0067B3D1_8 *arg0, S_005EF440_m4 *arg1)
{
    func_0066BF60(arg1);
    func_0067B3D1(arg0, arg1);
}

/* @draft 0x0067B442 ff7 func_0067B442 */
void func_0067B442(S_0067B442_8 *arg0, S_005EF440_m4 *arg1)
{
    arg1->f0C = arg0->f00;
    arg1->f1C = arg0->f04;
    *(int *)((char *)arg1 + 44) = arg0->f08;
}

/* @draft 0x0067B46A ff7 func_0067B46A */
void func_0067B46A(S_0067B46A_8 *arg0, S_0067B46A_C *arg1)
{
    arg1->f0C = arg0->f00;
    arg1->f1C = arg0->f04;
    arg1->f2C = arg0->f08;
}

/* @draft 0x0067B492 ff7 func_0067B492 */
void func_0067B492(S_0067B442_8 *arg0, S_005EF440_m4 *arg1)
{
    func_0066BF60(arg1);
    func_0067B442(arg0, arg1);
}

/* @draft 0x0067B4B3 ff7 func_0067B4B3 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067B4B3(float arg0, S_005EF440_m4 *arg1)
{
    float local_Cb;
    float local_8;
    float local_4i;

    func_0066BF60(arg1);
    local_8 = ((float (*)(int))func_006798F4)(*(int *)&arg0);
    local_4i = cos(local_8);
    local_Cb = sin(local_8);
    arg1->f14 = local_4i;
    arg1->f18 = local_Cb;
    arg1->f24 = -local_Cb;
    arg1->f28 = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067B511 ff7 func_0067B511 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067B511(float arg0, S_005EF440_m4 *arg1)
{
    float local_Cb;
    float local_8;
    float local_4i;

    func_0066BF60(arg1);
    local_8 = ((float (*)(int))func_006798F4)(*(int *)&arg0);
    local_4i = cos(local_8);
    local_Cb = sin(local_8);
    arg1->f00 = local_4i;
    arg1->f08 = -local_Cb;
    arg1->f20 = local_Cb;
    arg1->f28 = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067B56E ff7 func_0067B56E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067B56E(float arg0, S_005EF440_m4 *arg1)
{
    float local_Cb;
    float local_8;
    float local_4i;

    func_0066BF60(arg1);
    local_8 = ((float (*)(int))func_006798F4)(*(int *)&arg0);
    local_4i = cos(local_8);
    local_Cb = sin(local_8);
    arg1->f00 = local_4i;
    arg1->f04 = local_Cb;
    arg1->f10 = -local_Cb;
    arg1->f14 = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067B5CB ff7 func_0067B5CB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067B5CB(float arg0, S_005EF440_m4 *arg1)
{
    float local_Cb;
    float local_8;
    float local_4i;

    func_0066BF60(arg1);
    local_8 = ((float (*)(int))func_006798F4)(*(int *)&arg0);
    local_4i = cos(local_8);
    local_Cb = sin(local_8);
    arg1->f14 = local_4i;
    arg1->f18 = -local_Cb;
    arg1->f24 = local_Cb;
    arg1->f28 = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067B629 ff7 func_0067B629 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067B629(float arg0, S_005EF440_m4 *arg1)
{
    float local_Cb;
    float local_8;
    float local_4i;

    func_0066BF60(arg1);
    local_8 = ((float (*)(int))func_006798F4)(*(int *)&arg0);
    local_4i = cos(local_8);
    local_Cb = sin(local_8);
    arg1->f00 = local_4i;
    arg1->f08 = local_Cb;
    arg1->f20 = -local_Cb;
    arg1->f28 = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067B686 ff7 func_0067B686 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067B686(float arg0, S_005EF440_m4 *arg1)
{
    float local_Cb;
    float local_8;
    float local_4i;

    func_0066BF60(arg1);
    local_8 = ((float (*)(int))func_006798F4)(*(int *)&arg0);
    local_4i = cos(local_8);
    local_Cb = sin(local_8);
    arg1->f00 = local_4i;
    arg1->f04 = -local_Cb;
    arg1->f10 = local_Cb;
    arg1->f14 = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067B6E3 ff7 func_0067B6E3 */
void func_0067B6E3(S_0067B3D1_8 *arg0, int arg1, int arg2)
{
    int local_40m[16];

    func_0067B421(arg0, (S_005EF440_m4 *)(int)local_40m);
    func_0066C3F4(arg1, (int)local_40m, arg2);
}

/* @draft 0x0067B711 ff7 func_0067B711 */
void func_0067B711(S_0067B711_8 *arg0, S_0067B711_C *arg1)
{
    arg1->f30 += arg0->f00;
    arg1->f34 += arg0->f04;
    arg1->f38 += arg0->f08;
}

/* @draft 0x0067B74B ff7 func_0067B74B */
void func_0067B74B(S_0067B442_8 *arg0, int arg1, int arg2)
{
    int local_40m[16];

    func_0067B492(arg0, (S_005EF440_m4 *)(int)local_40m);
    func_0066C3F4((int)local_40m, arg1, arg2);
}

/* @draft 0x0067B779 ff7 func_0067B779 */
void func_0067B779(S_0067B779_8 *arg0, S_0067B779_C *arg1)
{
    arg1->f0C += arg0->f00;
    arg1->f1C += arg0->f04;
    arg1->f2C += arg0->f08;
}

/* @draft 0x0067B7B3 ff7 func_0067B7B3 */
void func_0067B7B3(int arg0, int arg1, int arg2, int arg3)
{
    int local_40m[16];

    switch (arg0) {
    case 0:
        ((int (*)(int, int))func_0067B4B3)(arg1, (int)local_40m);
        break;
    case 1:
        ((int (*)(int, int))func_0067B511)(arg1, (int)local_40m);
        break;
    case 2:
        ((int (*)(int, int))func_0067B56E)(arg1, (int)local_40m);
    }
    func_0066C3F4(arg2, (int)local_40m, arg3);
}

/* @draft 0x0067B81F ff7 func_0067B81F */
void func_0067B81F(int arg0, int arg1, S_005EF440_m4 *arg2)
{
    int local_40m[16];

    *(Block64 *)local_40m = *(Block64 *)arg2;
    func_0067B7B3(arg0, arg1, (int)local_40m, (int)arg2);
}

/* @draft 0x0067B852 ff7 func_0067B852 */
void func_0067B852(int arg0, int arg1, int arg2, int arg3)
{
    int local_40m[16];

    switch (arg0) {
    case 0:
        ((int (*)(int, int))func_0067B5CB)(arg1, (int)local_40m);
        break;
    case 1:
        ((int (*)(int, int))func_0067B629)(arg1, (int)local_40m);
        break;
    case 2:
        ((int (*)(int, int))func_0067B686)(arg1, (int)local_40m);
    }
    func_0066C3F4((int)local_40m, arg2, arg3);
}

/* @draft 0x0067B8BE ff7 func_0067B8BE */
void func_0067B8BE(int arg0, int arg1, int arg2)
{
    int local_40m[16];

    *(Block64 *)local_40m = *(Block64 *)arg2;
    func_0067B852(arg0, arg1, (int)local_40m, arg2);
}

/* @draft 0x0067B8F1 ff7 func_0067B8F1 */
void func_0067B8F1(S_0067B8F1_8 *arg0, S_0067B8F1_C *arg1)
{
    arg1->f00 = arg0->f00;
    arg1->f04 = arg0->f10;
    arg1->f08 = arg0->f20;
    arg1->f10 = arg0->f04;
    arg1->f14 = arg0->f14;
    arg1->f18 = arg0->f24;
    arg1->f20 = arg0->f08;
    arg1->f24 = arg0->f18;
    arg1->f28 = arg0->f28;
}

/* @draft 0x0067B960 ff7 func_0067B960 */
void func_0067B960(S_0067B960_8 *arg0, S_0067CD44_C *arg1)
{
    *(int *)arg1 = arg0->f00;
    *(int *)((char *)arg1 + 4) = arg0->f10;
    *(int *)((char *)arg1 + 8) = arg0->f20;
    *(int *)((char *)arg1 + 12) = arg0->f30;
    *(int *)((char *)arg1 + 16) = arg0->f04;
    *(int *)((char *)arg1 + 20) = arg0->f14;
    *(int *)((char *)arg1 + 24) = arg0->f24;
    *(int *)((char *)arg1 + 28) = arg0->f34;
    *(int *)((char *)arg1 + 32) = arg0->f08;
    *(int *)((char *)arg1 + 36) = arg0->f18;
    *(int *)((char *)arg1 + 40) = arg0->f28;
    *(int *)((char *)arg1 + 44) = arg0->f38;
    *(int *)((char *)arg1 + 48) = arg0->f0C;
    *(int *)((char *)arg1 + 52) = arg0->f1C;
    *(int *)((char *)arg1 + 56) = arg0->f2C;
    *(int *)((char *)arg1 + 60) = arg0->f3C;
}

/* @draft 0x0067BA23 ff7 func_0067BA23 */
void func_0067BA23(S_0067CD44_C *arg0)
{
    int local_40m[16];

    *(Block64 *)local_40m = *(Block64 *)arg0;
    func_0067B960((S_0067B960_8 *)(int)local_40m, arg0);
}

/* @draft 0x0067BA4E ff7 func_0067BA4E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067BA4E(float arg0, int arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, S_00428FFC_mC *arg8)
{
    float local_98i;
    float local_94g;
    S_005EF440_m4 *local_90e;
    float local_8Cf;
    int local_88a[16];
    int local_48p[16];
    S_0040AA70_m8 *local_8g;
    S_005EF440_m4 *local_4i;

    local_8g = func_00675C8B();
    local_4i = (S_005EF440_m4 *)(int)local_88a;
    local_90e = (S_005EF440_m4 *)(int)local_48p;
    func_0066BF60(local_4i);
    func_0066BF60(local_90e);
    if (arg8 && (local_4i && (local_90e && (arg2 > 0.0f && arg2 < arg3)))) {
        if (local_8g->f860) {
            local_4i->f00 = 0.75f;
        } else {
            local_4i->f00 = arg0;
        }
        local_4i->f14 = -1.0f;
        local_4i->f28 = 1.0f;
        if (arg6 > 0.0f && arg7 > 0.0f) {
            if (local_8g->f860) {
                local_98i = arg0 / 0.75f * 2.0f;
            } else {
                local_98i = 2.0f;
            }
            local_4i->f30 = arg4 * 2.0f / arg6;
            local_4i->f34 = -(arg5 * local_98i) / arg7;
        }
        local_8Cf = ((float (*)(int))func_006798F4)(arg1);
        local_94g = arg2 * tan(local_8Cf / 2.0f);
        local_90e->f28 = local_94g * arg3 / ((arg3 - arg2) * arg2);
        local_90e->f2C = local_94g / arg2;
        local_90e->f38 = -local_94g * arg3 / (arg3 - arg2);
        local_90e->f3C = 0;
        func_0066C3F4((int)local_90e, (int)local_4i, (int)arg8);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067BC13 ff7 func_0067BC13 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067BC13(int arg0, float arg1, float arg2, S_005EF440_m4 *arg3)
{
    float local_90f;
    S_005EF440_m4 *local_8Ch;
    float local_88c;
    int local_84[16];
    int local_44n[16];
    S_005EF440_m4 *local_4i;

    local_4i = (S_005EF440_m4 *)(int)local_84;
    local_8Ch = (S_005EF440_m4 *)(int)local_44n;
    func_0066BF60(local_4i);
    func_0066BF60(local_8Ch);
    if (arg3 && (local_4i && (local_8Ch && (arg1 > 0.0f && arg1 < arg2)))) {
        func_0066BF60(arg3);
        local_88c = ((float (*)(int))func_006798F4)(arg0);
        local_90f = arg1 * tan(local_88c / 2.0f);
        local_4i->f00 = arg2 / local_90f;
        local_4i->f14 = arg2 / local_90f;
        local_8Ch->f28 = arg1 / (arg1 - arg2);
        local_8Ch->f2C = 1.0f;
        local_8Ch->f38 = -arg1 * arg2 / (arg1 - arg2);
        local_8Ch->f3C = 0;
        func_0066C3F4((int)local_8Ch, (int)local_4i, (int)arg3);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067BD46 ff7 func_0067BD46 */
void func_0067BD46(S_0067BD46_8 *arg0)
{
    S_0040AA70_m8 *local_4i;

    if (arg0) {
        if (arg0->f00) {
            func_0065F610(arg0->f0C, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6a9);
            func_0065F610(arg0->f10, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6aa);
        }
        func_00679A4F(arg0->f14);
        func_00679A4F(arg0->f18);
        func_00679A4F(arg0->f1C);
        local_4i = func_00675C8B();
        if (local_4i) {
            func_0067991C(arg0->f20, local_4i);
            func_0067991C(arg0->f24, local_4i);
            func_0067991C(arg0->f28, local_4i);
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6ba);
    }
}

/* @draft 0x0067BE1C ff7 func_0067BE1C */
S_00428FFC_mC *func_0067BE1C(S_00428FFC_mC *arg0)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 44, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6c2);
    if (local_4i && (int)arg0 > 0) {
        local_4i->f00 = 1e-45f;
        *(int *)((char *)local_4i + 4) = (int)arg0;
        *(int *)((char *)local_4i + 12) = (int)func_0065FA29((int)arg0, 1, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6cb);
        *(int *)((char *)local_4i + 16) = (int)func_0065FA29((int)arg0, 64, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6cc);
        if (*(int *)((char *)local_4i + 16)) {
            for (local_8a = 0; local_8a < (int)arg0; local_8a++) {
                func_0066BF60((S_005EF440_m4 *)(*(int *)((char *)local_4i + 16) + local_8a * 64));
            }
        }
        local_4i->f20 = func_00679968(func_00675C8B());
    }
    return local_4i;
}

/* @draft 0x0067BEF4 ff7 func_0067BEF4 */
S_00428FFC_mC *func_0067BEF4(void)
{
    return func_0067BE1C(0);
}

/* @draft 0x0067BF03 ff7 func_0067BF03 */
void func_0067BF03(int arg0, int arg1, S_0067BF03_10 *arg2, S_0040AA70_m8 *arg3)
{
    if (arg2) {
        switch (arg0) {
        case 0:
            if (arg2->f14) {
                *(Block64 *)arg2->f14 = *(Block64 *)arg1;
            } else {
                arg2->f14 = arg1;
            }
            if (!arg2->f20) {
                arg2->f20 = func_00679968(arg3);
            }
            if (arg2->f14) {
                func_006799BB(arg1, arg2->f20, arg3);
            }
            break;
        case 1:
            if (arg2->f18) {
                *(Block64 *)arg2->f18 = *(Block64 *)arg1;
            } else {
                arg2->f18 = arg1;
            }
            if (!arg2->f24) {
                arg2->f24 = func_00679968(arg3);
            }
            if (arg2->f18) {
                func_006799BB(arg1, arg2->f24, arg3);
            }
            break;
        case 2:
            if (arg2->f1C) {
                *(Block64 *)arg2->f1C = *(Block64 *)arg1;
            } else {
                arg2->f1C = arg1;
            }
            if (!arg2->f28) {
                arg2->f28 = func_00679968(arg3);
            }
            if (arg2->f1C) {
                func_006799BB(arg1, arg2->f28, arg3);
            }
        }
    }
}

/* @draft 0x0067C05E ff7 func_0067C05E */
S_0066118F_C *func_0067C05E(int arg0, S_0068A349_m10 *arg1)
{
    S_0066118F_C *local_4i;

    local_4i = 0;
    if (arg1) {
        switch (arg0) {
        case 0:
            local_4i = arg1->f14;
            break;
        case 1:
            local_4i = arg1->f18;
            break;
        case 2:
            local_4i = arg1->f1C;
        }
    }
    return local_4i;
}

/* @draft 0x0067C0B1 ff7 func_0067C0B1 */
void func_0067C0B1(int arg0, int arg1, S_0067C0B1_10 *arg2)
{
    if (arg2 && (arg2->f00 && arg1 < arg2->f04)) {
        arg2->f0C[arg1] = arg0;
    }
}

/* @draft 0x0067C0DE ff7 func_0067C0DE */
void func_0067C0DE(int arg0, int arg1, int arg2, S_0067C0B1_10 *arg3)
{
    if (arg3 && (arg3->f00 && (arg1 >= 0 && arg1 < arg3->f04))) {
        func_0067C0B1(arg0, arg1, arg3);
        *(Block64 *)((char *)arg3->f10 + arg1 * 64) = *(Block64 *)arg2;
    }
}

/* @draft 0x0067C132 ff7 func_0067C132 */
void func_0067C132(int arg0, int arg1, S_0067C132_10 *arg2, S_0040AA70_m8 *arg3)
{
    if (arg2 && (arg2->f00 && arg1 < arg2->f04)) {
        func_006606B3(arg0, arg2->f10 + arg1 * 64, (int)arg2, arg3);
    }
}

/* @draft 0x0067C173 ff7 func_0067C173 */
void func_0067C173(int arg0, int arg1, S_0067C173_10 *arg2, S_0040AA70_m8 *arg3)
{
    int local_40m[16];

    if (arg2) {
        switch (arg0) {
        case 0:
            if (arg2->f14) {
                *(Block64 *)local_40m = *(Block64 *)arg2->f14;
                func_0066C3F4((int)local_40m, arg1, arg2->f14);
                func_006799BB(arg2->f14, arg2->f20, arg3);
            }
            break;
        case 1:
            if (arg2->f18) {
                *(Block64 *)local_40m = *(Block64 *)arg2->f18;
                func_0066C3F4((int)local_40m, arg1, arg2->f18);
                func_006799BB(arg2->f18, arg2->f24, arg3);
            }
            break;
        case 2:
            if (arg2->f1C) {
                *(Block64 *)local_40m = *(Block64 *)arg2->f1C;
                func_0066C3F4((int)local_40m, arg1, arg2->f1C);
                func_006799BB(arg2->f1C, arg2->f28, arg3);
            }
        }
    }
}

/* @draft 0x0067C291 ff7 func_0067C291 */
void func_0067C291(int arg0, S_0040AA70_m8 *arg1)
{
    if (arg1 && arg1->f2FC) {
        *(Block64 *)arg1->f2FC = *(Block64 *)arg0;
    }
}

/* @draft 0x0067C2BF ff7 func_0067C2BF */
void func_0067C2BF(int arg0, S_0067C2BF_C *arg1)
{
    int local_40m[16];

    if (arg1 && arg1->f2FC) {
        *(Block64 *)local_40m = *(Block64 *)arg1->f2FC;
        func_0066C3F4((int)local_40m, arg0, arg1->f2FC);
    }
}

/* @draft 0x0067C30C ff7 func_0067C30C */
void func_0067C30C(int arg0, S_0040AA70_m8 *arg1)
{
    S_005F42BB_m4 *local_4i;

    if (arg1 && arg1->f2EC) {
        local_4i = arg1->f2EC->f40;
        if (local_4i) {
            func_006606B3(1, arg0, (int)local_4i, arg1);
        }
        func_0067C89B((int)arg1 + 0x890);
        func_0067B960((S_0067B960_8 *)((int)arg1 + 0x890), (S_0067CD44_C *)((int)arg1 + 0x8d0));
    }
}

/* @draft 0x0067C37E ff7 func_0067C37E */
void func_0067C37E(int arg0, int arg1, int arg2, int arg3, int arg4, float arg5, float arg6, S_0040AA70_m8 *arg7)
{
    S_0068A349_m10 *local_48f;
    int local_44[16];
    float local_4i;

    if (arg7 && arg7->f2EC) {
        local_48f = (S_0068A349_m10 *)arg7->f2EC->f40;
        if (local_48f) {
            local_4i = func_0066009C(arg7);
            ((int (*)(int, int, int, int, int, int, int, int, int))func_0067BA4E)(*(int *)&local_4i, arg0, arg1, arg2, arg3, arg4, *(int *)&arg5, *(int *)&arg6, (int)local_44);
            func_006606B3(2, (int)local_44, (int)local_48f, arg7);
            *(int *)((char *)arg7 + 0x99c) = arg0;
            arg7->f9A0 = arg1;
            *(int *)((char *)arg7 + 0x9a4) = arg2;
            *(int *)((char *)arg7 + 0x9a8) = arg3;
            *(int *)((char *)arg7 + 0x9ac) = arg4;
        }
        func_0067C89B((int)arg7 + 0x890);
        func_0067B960((S_0067B960_8 *)((int)arg7 + 0x890), (S_0067CD44_C *)((int)arg7 + 0x8d0));
    }
}

/* @draft 0x0067C475 ff7 func_0067C475 */
void func_0067C475(S_005EF440_m4 *arg0, S_0040AA70_m8 *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    func_0066BF60(arg0);
    local_4i = (int)arg1->f850 / 2;
    arg0->f00 = (float)local_4i;
    if (arg1->f860) {
        local_8e = -(arg1->f860 / 2);
        arg0->f14 = (float)local_8e;
    } else {
        local_Cd = -((int)arg1->f854 / 2);
        arg0->f14 = (float)local_Cd;
    }
    arg0->f30 = (float)(int)arg1->f848 + arg0->f00;
    arg0->f34 = (float)(int)arg1->f84C - (float)(local_10i = -((int)arg1->f854 / 2));
}

/* @draft 0x0067C523 ff7 func_0067C523 */
int func_0067C523(S_00428FFC_mC *arg0, int arg1)
{
    func_0067C95F((int)arg0, arg1);
    return 1;
}

/* @draft 0x0067C53D ff7 func_0067C53D */
int func_0067C53D(S_00428FFC_mC *arg0, int arg1, S_0067B097_8 *arg2, S_0067B097_C *arg3)
{
    int local_44d[16];
    int local_4i;

    local_4i = 0;
    if (func_0067C523(arg0, (int)local_44d)) {
        func_0066C8B0((int)local_44d, arg1, (int)arg2);
        func_0067B097(arg2, arg3);
        if (arg2->f0C > 0.0) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x0067C5A3 ff7 func_0067C5A3 */
int func_0067C5A3(int arg0, int arg1)
{
    int local_D4b[16];
    S_0068A349_m10 *local_94g;
    int local_90e[16];
    S_0066118F_C *local_50d;
    int local_4C;
    S_0066118F_C *local_48p;
    int local_44n[16];
    S_0040AA70_m8 *local_4i;

    local_4C = 0;
    local_4i = func_00675C8B();
    if (local_4i && local_4i->f2EC) {
        local_94g = (S_0068A349_m10 *)local_4i->f2EC->f40;
        local_50d = func_0067C05E(1, local_94g);
        local_48p = func_0067C05E(2, local_94g);
        if (local_50d && local_48p) {
            func_0066C6AB(arg0, (int)local_50d, (int)local_D4b);
            func_0067B2FB((S_0067B2FB_8 *)(int)local_D4b);
            func_0066C3F4((int)local_D4b, (int)local_48p, (int)local_90e);
            func_0067C475((S_005EF440_m4 *)(int)local_44n, local_4i);
            func_0066C3F4((int)local_90e, (int)local_44n, arg1);
            local_4C = 1;
        }
    }
    return local_4C;
}

/* @draft 0x0067C690 ff7 func_0067C690 */
int func_0067C690(S_0067B8F1_C *arg0, int arg1, S_0067B097_8 *arg2, S_0067B097_C *arg3)
{
    int local_44d[16];
    int local_4i;

    local_4i = 0;
    if (func_0067C5A3((int)arg0, (int)local_44d)) {
        func_0066C8B0((int)local_44d, arg1, (int)arg2);
        func_0067B097(arg2, arg3);
        if (arg2->f0C > 0.0) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x0067C6F6 ff7 func_0067C6F6 */
int func_0067C6F6(S_00428FFC_mC *arg0, S_0067B097_8 *arg1, S_0067B097_C *arg2)
{
    int local_44g[12];
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_4i = 0;
    if (func_0067C523(arg0, (int)local_44g)) {
        *(int *)arg1 = local_14g;
        *(int *)((char *)arg1 + 4) = local_10e;
        *(int *)((char *)arg1 + 8) = local_Cg;
        *(int *)((char *)arg1 + 12) = local_8g;
        func_0067B097(arg1, arg2);
        if (arg1->f0C > 0.0) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x0067C76B ff7 func_0067C76B */
int func_0067C76B(int arg0, S_0067B097_8 *arg1, S_0067B097_C *arg2)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    local_8a = 0;
    local_4i = func_00675C8B();
    if (local_4i) {
        local_8a = func_0067C53D((S_00428FFC_mC *)local_4i->f2FC, arg0, arg1, arg2);
    }
    return local_8a;
}

/* @draft 0x0067C7AE ff7 func_0067C7AE */
int func_0067C7AE(int arg0, S_0067B097_8 *arg1, S_0067B097_C *arg2)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    local_8a = 0;
    local_4i = func_00675C8B();
    if (local_4i) {
        local_8a = func_0067C690(local_4i->f2FC, arg0, arg1, arg2);
    }
    return local_8a;
}

/* @draft 0x0067C7F1 ff7 func_0067C7F1 */
int func_0067C7F1(int arg0, int arg1)
{
    int local_54g[16];
    S_0068A349_m10 *local_14g;
    S_0066118F_C *local_10e;
    int local_Cg;
    S_0066118F_C *local_8g;
    S_0040AA70_m8 *local_4i;

    local_Cg = 0;
    local_4i = func_00675C8B();
    if (local_4i && local_4i->f2EC) {
        local_14g = (S_0068A349_m10 *)local_4i->f2EC->f40;
        local_10e = func_0067C05E(1, local_14g);
        local_8g = func_0067C05E(2, local_14g);
        if (local_10e && local_8g) {
            func_0066C6AB(arg0, (int)local_10e, (int)local_54g);
            func_0067B2FB((S_0067B2FB_8 *)(int)local_54g);
            func_0066C3F4((int)local_54g, (int)local_8g, arg1);
            local_Cg = 1;
        }
    }
    return local_Cg;
}

/* @draft 0x0067C89B ff7 func_0067C89B */
int func_0067C89B(int arg0)
{
    S_0068A349_m10 *local_94f;
    int local_90d[16];
    S_0066118F_C *local_50c;
    int local_4C;
    S_0066118F_C *local_48p;
    int local_44n[16];
    S_0040AA70_m8 *local_4i;

    local_4C = 0;
    local_4i = func_00675C8B();
    if (local_4i && local_4i->f2EC) {
        local_94f = (S_0068A349_m10 *)local_4i->f2EC->f40;
        local_50c = func_0067C05E(1, local_94f);
        local_48p = func_0067C05E(2, local_94f);
        if (local_50c && local_48p) {
            func_0066C3F4((int)local_50c, (int)local_48p, (int)local_90d);
            func_0067C475((S_005EF440_m4 *)(int)local_44n, local_4i);
            func_0066C3F4((int)local_90d, (int)local_44n, arg0);
            local_4C = 1;
        }
    }
    return local_4C;
}

/* @draft 0x0067C95F ff7 func_0067C95F */
void func_0067C95F(int arg0, int arg1)
{
    func_0066C13D(arg0, (int)func_00675C8B() + 0x8d0, arg1);
}

/* @draft 0x0067C97F ff7 func_0067C97F */
float func_0067C97F(int arg0, int arg1, float *arg2)
{
    float local_1Ck;
    float *local_18f;
    float *local_14d;
    float *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_1Ck = 0.0f;
    switch (arg1) {
    case 1:
        local_8g = 1;
        local_4i = 2;
        local_Ch = 3;
        break;
    case 2:
        local_8g = 0;
        local_4i = 2;
        local_Ch = 3;
        break;
    case 3:
        local_8g = 0;
        local_4i = 1;
        local_Ch = 3;
        break;
    case 4:
        local_8g = 0;
        local_4i = 1;
        local_Ch = 2;
    }
    switch (arg0) {
    case 1:
        local_10c = (float *)((int)arg2 + 16);
        local_14d = (float *)((int)arg2 + 32);
        local_18f = (float *)((int)arg2 + 48);
        break;
    case 2:
        local_10c = arg2;
        local_14d = (float *)((int)arg2 + 32);
        local_18f = (float *)((int)arg2 + 48);
        break;
    case 3:
        local_10c = arg2;
        local_14d = (float *)((int)arg2 + 16);
        local_18f = (float *)((int)arg2 + 48);
        break;
    case 4:
        local_10c = arg2;
        local_14d = (float *)((int)arg2 + 16);
        local_18f = (float *)((int)arg2 + 32);
    }
    local_1Ck = (local_14d[local_4i] * local_18f[local_Ch] - local_14d[local_Ch] * local_18f[local_4i]) * local_10c[local_8g] + (local_10c[local_Ch] * local_18f[local_4i] - local_10c[local_4i] * local_18f[local_Ch]) * local_14d[local_8g] + (local_10c[local_4i] * local_14d[local_Ch] - local_10c[local_Ch] * local_14d[local_4i]) * local_18f[local_8g];
    return local_1Ck;
}

/* @draft 0x0067CB47 ff7 func_0067CB47 */
float func_0067CB47(int arg0, int arg1, float *arg2)
{
    float local_4i;

    local_4i = func_0067C97F(arg0, arg1, arg2);
    if (arg0 + arg1 & 1) {
        local_4i = -local_4i;
    }
    return local_4i;
}

/* @draft 0x0067CB7E ff7 func_0067CB7E */
void func_0067CB7E(int arg0, float *arg1, S_0067CB7E_10 *arg2)
{
    switch (arg0) {
    case 1:
        arg2->f00 = func_0067CB47(arg0, 1, arg1);
        arg2->f04 = func_0067CB47(arg0, 2, arg1);
        arg2->f08 = func_0067CB47(arg0, 3, arg1);
        arg2->f0C = func_0067CB47(arg0, 4, arg1);
        break;
    case 2:
        arg2->f10 = func_0067CB47(arg0, 1, arg1);
        arg2->f14 = func_0067CB47(arg0, 2, arg1);
        arg2->f18 = func_0067CB47(arg0, 3, arg1);
        arg2->f1C = func_0067CB47(arg0, 4, arg1);
        break;
    case 3:
        arg2->f20 = func_0067CB47(arg0, 1, arg1);
        arg2->f24 = func_0067CB47(arg0, 2, arg1);
        arg2->f28 = func_0067CB47(arg0, 3, arg1);
        arg2->f2C = func_0067CB47(arg0, 4, arg1);
        break;
    case 4:
        arg2->f30 = func_0067CB47(arg0, 1, arg1);
        arg2->f34 = func_0067CB47(arg0, 2, arg1);
        arg2->f38 = func_0067CB47(arg0, 3, arg1);
        arg2->f3C = func_0067CB47(arg0, 4, arg1);
    }
}

/* @draft 0x0067CD44 ff7 func_0067CD44 */
void func_0067CD44(float arg0, S_0067CD44_C *arg1)
{
    arg1->f00 *= arg0;
    arg1->f04 *= arg0;
    arg1->f08 *= arg0;
    arg1->f0C *= arg0;
    arg1->f10 *= arg0;
    arg1->f14 *= arg0;
    arg1->f18 *= arg0;
    arg1->f1C *= arg0;
    arg1->f20 *= arg0;
    arg1->f24 *= arg0;
    arg1->f28 *= arg0;
    arg1->f2C *= arg0;
    arg1->f30 *= arg0;
    arg1->f34 *= arg0;
    arg1->f38 *= arg0;
    arg1->f3C *= arg0;
}

/* @draft 0x0067CE37 ff7 func_0067CE37 */
void func_0067CE37(float arg0, S_0067CD44_C *arg1)
{
    float local_4i;

    if (arg0 != 0.0f) {
        local_4i = 1.0f / arg0;
        ((int (*)(int, int))func_0067CD44)(*(int *)&local_4i, (int)arg1);
    }
}

/* @draft 0x0067CE6B ff7 func_0067CE6B */
float func_0067CE6B(float *arg0, S_0067CE6B_C *arg1)
{
    float local_4i;

    local_4i = *arg0 * arg1->f00 + arg0[1] * arg1->f04 + arg0[2] * arg1->f08 + arg0[3] * arg1->f0C;
    return local_4i;
}

/* @draft 0x0067CEAA ff7 func_0067CEAA */
int func_0067CEAA(float *arg0, S_0067CD44_C *arg1)
{
    float local_48f;
    int local_44[16];
    int local_4i;

    local_4i = 0;
    func_0067CB7E(1, arg0, (S_0067CB7E_10 *)(int)local_44);
    local_48f = func_0067CE6B(arg0, (S_0067CE6B_C *)(int)local_44);
    if (local_48f != 0.0f) {
        func_0067CB7E(2, arg0, (S_0067CB7E_10 *)(int)local_44);
        func_0067CB7E(3, arg0, (S_0067CB7E_10 *)(int)local_44);
        func_0067CB7E(4, arg0, (S_0067CB7E_10 *)(int)local_44);
        func_0067B960((S_0067B960_8 *)(int)local_44, arg1);
        ((int (*)(int, int))func_0067CE37)(*(int *)&local_48f, (int)arg1);
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0067CF50 ff7 func_0067CF50 */
void func_0067CF50(S_0040AA70_m8 *arg0)
{
    int local_58i;
    int local_54j;
    S_00428FFC_mC *local_50g;
    float local_4Ck;
    int local_48e;
    int local_44f;
    int local_40g;
    int local_3Cg;
    S_00428FFC_mC *local_38d;
    int local_34b;
    int local_30c;
    int local_2Cc;
    int local_28p[4];
    float local_18a;
    S_00428FFC_mC *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    S_00428FFC_mC *local_4i;

    local_58i = 0;
    local_54j = 0;
    local_4Ck = (float)(int)arg0->f850;
    local_18a = (float)(int)arg0->f850;
    local_10o = 0;
    local_Ck = 0;
    local_8i = 0;
    local_34b = 0x41200000;
    local_30c = 0x42c80000;
    local_2Cc = 0x447a0000;
    local_50g = func_00679A70();
    local_38d = func_00679A70();
    local_14n = func_00679A70();
    local_4i = func_00679A70();
    if (local_50g && (local_38d && (local_14n && local_4i))) {
        func_0067B421((S_0067B3D1_8 *)(int)&local_10o, (S_005EF440_m4 *)local_50g);
        func_0067B421((S_0067B3D1_8 *)(int)&local_34b, (S_005EF440_m4 *)local_38d);
        func_0066C3F4((int)local_50g, (int)local_38d, (int)local_14n);
        func_0066C3F4((int)local_14n, (int)local_38d, (int)local_4i);
        func_0066BF60((S_005EF440_m4 *)local_14n);
        ((int (*)(float, int, int, int, int, int, int, int, int))func_0067BA4E)(func_0066009C(arg0), 0x41f00000, 0x41200000, 0x447a0000, local_58i, local_54j, *(int *)&local_4Ck, *(int *)&local_18a, (int)local_14n);
        ((int (*)(float, int, int, int, int, int, int, int, int))func_0067BA4E)(func_0066009C(arg0), 0x42b40000, 0x42c80000, 0x447a0000, local_58i, local_54j, *(int *)&local_4Ck, *(int *)&local_18a, (int)local_14n);
        local_48e = 0x41200000;
        local_44f = 0x41200000;
        local_40g = 0x4479c000;
        local_40g = 0x447a0000;
        local_48e = 0x41a00000;
        local_44f = 0x41a00000;
        local_40g = 0x43480000;
        local_3Cg = 0x3f800000;
        func_0067ABF5((S_0067ABF5_8 *)local_14n, (S_0067ABF5_C *)(int)&local_48e, (S_0067ABF5_10 *)(int)local_28p);
        func_0067B038((S_0067B038_8 *)(int)local_28p);
        local_48e = 0x41200000;
        local_44f = 0x41200000;
        local_40g = 0x41200000;
        local_48e = 0x41a00000;
        local_44f = 0x41a00000;
        local_40g = 0x4447c000;
        local_3Cg = 0x3f800000;
        func_0067ABF5((S_0067ABF5_8 *)local_14n, (S_0067ABF5_C *)(int)&local_48e, (S_0067ABF5_10 *)(int)local_28p);
        func_0067B038((S_0067B038_8 *)(int)local_28p);
        local_48e = 0x41200000;
        local_44f = 0x41200000;
        local_40g = 0x40a00000;
        local_3Cg = 0x3f800000;
        func_0067ABF5((S_0067ABF5_8 *)local_14n, (S_0067ABF5_C *)(int)&local_48e, (S_0067ABF5_10 *)(int)local_28p);
        func_0067B038((S_0067B038_8 *)(int)local_28p);
    }
    func_00679A4F((int)local_4i);
    func_00679A4F((int)local_14n);
    func_00679A4F((int)local_38d);
    func_00679A4F((int)local_50g);
}

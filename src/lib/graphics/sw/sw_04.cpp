#include "game.h"

/* @draft 0x006A5FD0 ff7 func_006A5FD0 */
void func_006A5FD0(int arg0, int arg1, int *arg2, S_006A5FD0_14 *arg3)
{
    int local_18;
    int local_14g;
    S_006A462F_8 *local_10e;
    S_006A462F_8 *local_Cg;
    S_006A462F_8 *local_8g;
    int local_4i;

    local_Cg = (S_006A462F_8 *)arg2[arg0];
    local_10e = (S_006A462F_8 *)arg2[arg1];
    local_4i = *(int *)((char *)arg3 + (arg0 + arg1 * 4) * 4 + 24);
    local_8g = (S_006A462F_8 *)arg2[local_4i];
    if (local_Cg->f34 != local_8g->f34) {
        if (local_10e->f34 == local_8g->f34) {
            local_14g = *(int *)((char *)arg3 + arg0 * 4);
            local_18 = *(int *)((char *)arg3 + arg0 * 4 + 12);
            arg2[3] = 1;
            arg2[5] = arg0;
            arg2[6] = local_14g;
            func_006B1FFD(arg0, local_14g, (S_006B1FFD_10 *)((int)arg2 + 20), arg2, arg3);
            arg2[4] = 1;
            arg2[23] = arg0;
            arg2[24] = local_18;
            func_006B1FFD(arg0, local_18, (S_006B1FFD_10 *)((int)arg2 + 92), arg2, arg3);
        } else {
            local_14g = *(int *)((char *)arg3 + arg0 * 4);
            if (local_4i == local_14g) {
                arg2[3] = 2;
                arg2[5] = arg0;
                arg2[6] = local_4i;
                arg2[14] = local_4i;
                arg2[15] = arg1;
                func_006B1FFD(arg0, local_4i, (S_006B1FFD_10 *)((int)arg2 + 20), arg2, arg3);
                func_006B1FFD(local_4i, arg1, (S_006B1FFD_10 *)((int)arg2 + 56), arg2, arg3);
                arg2[4] = 1;
                arg2[23] = arg0;
                arg2[24] = arg1;
                func_006B1FFD(arg0, arg1, (S_006B1FFD_10 *)((int)arg2 + 92), arg2, arg3);
            } else {
                arg2[3] = 1;
                arg2[5] = arg0;
                arg2[6] = arg1;
                func_006B1FFD(arg0, arg1, (S_006B1FFD_10 *)((int)arg2 + 20), arg2, arg3);
                arg2[4] = 2;
                arg2[23] = arg0;
                arg2[24] = local_4i;
                arg2[32] = local_4i;
                arg2[33] = arg1;
                func_006B1FFD(arg0, local_4i, (S_006B1FFD_10 *)((int)arg2 + 92), arg2, arg3);
                func_006B1FFD(local_4i, arg1, (S_006B1FFD_10 *)((int)arg2 + 128), arg2, arg3);
            }
        }
    } else if (local_Cg->f2C == local_8g->f2C) {
        arg2[3] = 0;
        arg2[4] = 0;
    } else if (local_Cg->f2C < local_8g->f2C) {
        arg2[3] = 1;
        arg2[5] = arg0;
        arg2[6] = arg1;
        func_006B1FFD(arg0, arg1, (S_006B1FFD_10 *)((int)arg2 + 20), arg2, arg3);
        arg2[4] = 1;
        arg2[23] = local_4i;
        arg2[24] = arg1;
        func_006B1FFD(local_4i, arg1, (S_006B1FFD_10 *)((int)arg2 + 92), arg2, arg3);
    } else {
        arg2[3] = 1;
        arg2[5] = local_4i;
        arg2[6] = arg1;
        func_006B1FFD(local_4i, arg1, (S_006B1FFD_10 *)((int)arg2 + 20), arg2, arg3);
        arg2[4] = 1;
        arg2[23] = arg0;
        arg2[24] = arg1;
        func_006B1FFD(arg0, arg1, (S_006B1FFD_10 *)((int)arg2 + 92), arg2, arg3);
    }
}

/* @draft 0x006A6364 ff7 func_006A6364 */
void func_006A6364(S_006A6364_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_00666656(arg1);
    if (local_4i) {
        if (*(int *)((char *)local_4i + 16)) {
            arg0->f04 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 36);
            arg0->f08 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 40);
        } else if (*(int *)((char *)local_4i + 8)) {
            arg0->f04 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 36);
            arg0->f08 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 40);
        } else {
            arg0->f04 = arg1->f7A4;
            arg0->f08 = arg1->f7A8;
        }
    }
    arg0->f124 = arg1->fA34;
    arg0->f128 = arg1->fA38;
    arg0->f12C = arg1->fA3C;
    arg0->f148 = (int)local_4i + 0x45fc;
    arg0->f134 = (int)local_4i + 0x3bf8;
    arg0->f150 = (int)local_4i + 0x48fc;
    arg0->f154 = (int)local_4i + 0x448fc;
}

/* @draft 0x006A6461 ff7 func_006A6461 */
void func_006A6461(S_00428FFC_mC *arg0, S_006A6364_8 *arg1)
{
    arg1->f3C = (S_00428FFC_mC *)*(int *)((char *)arg0 + 20);
    arg1->f40 = (S_00428FFC_mC *)*(int *)((char *)arg0 + 28);
}

/* @draft 0x006A647E ff7 func_006A647E */
void func_006A647E(S_006A647E_8 *arg0)
{
    S_0040AA70_m8 *local_8a;
    u8 *local_4i;

    local_4i = (u8 *)(arg0->f154 + arg0->f14F * 256);
    arg0->f14E = local_4i[arg0->f14E];
    arg0->f14D = local_4i[arg0->f14D];
    arg0->f14C = local_4i[arg0->f14C];
    arg0->f14 = arg0->f124[arg0->f14E] | arg0->f128[arg0->f14D] | arg0->f12C[arg0->f14C];
    local_8a = func_00675C8B();
    arg0->f14 ^= local_8a->f7E8;
    arg0->f70 = 255 - arg0->f14F;
}

/* @draft 0x006A6574 ff7 func_006A6574 */
void func_006A6574(int arg0, S_006A6574_C *arg1, int *arg2)
{
    arg1->f14 = func_006859E1(*(int *)((char *)*arg2 + 84), func_00675C8B());
}

/* @draft 0x006A6596 ff7 func_006A6596 */
void func_006A6596(S_006B23CE_14 *arg0, S_006A6596_C *arg1, S_006A6596_10 *arg2)
{
    S_006A6F01_m14 *local_14i;
    float local_10d;
    S_006B23CE_8 *local_Cf;
    S_006A67F0_mC *local_8f;
    float local_4i;

    local_Cf = arg2->f00;
    local_14i = arg2->f04;
    local_8f = arg2->f08;
    func_006B23CE(local_Cf, local_14i, local_8f, arg0);
    arg1->f14 = func_006859E1(local_Cf->f54, func_00675C8B());
    local_4i = local_14i->f08 - local_Cf->f08;
    local_10d = local_8f->f08 - local_Cf->f08;
    arg0->f20 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f40 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 32), (int)arg1 + 92);
}

/* @draft 0x006A6655 ff7 func_006A6655 */
void func_006A6655(S_006B23CE_14 *arg0, S_006A6655_C *arg1, S_006A6655_10 *arg2)
{
    S_006A6F01_m14 *local_14i;
    float local_10d;
    S_006B23CE_8 *local_Cf;
    S_006A67F0_mC *local_8f;
    float local_4i;

    local_Cf = arg2->f00;
    local_14i = arg2->f04;
    local_8f = arg2->f08;
    func_006B23CE(local_Cf, local_14i, local_8f, arg0);
    arg1->f14 = func_006859E1(local_Cf->f54, func_00675C8B());
    local_4i = local_14i->f08 - local_Cf->f08;
    local_10d = local_8f->f08 - local_Cf->f08;
    arg0->f20 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f40 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 32), (int)arg1 + 92);
    arg1->f14C = local_Cf->f54;
    func_006A647E((S_006A647E_8 *)arg1);
}

/* WHAT IT DOES: works out the color of a flat triangle.
 * HOW: The bytes of each color are added over the three corners and the table in f148 turns the
 *      sum into one byte. func_006859E1 packs the result for the screen.
 * Entry: arg0 is not used. arg1 the renderer record. arg2 the triangle with its three corners.
 * Exit: f14 of the renderer record is the color. */
/* @implements 0x006A672F ff7 func_006A672F */
void func_006A672F(int arg0, S_006A672F_C *arg1, S_006A672F_10 *arg2)
{
    S_006A672F_m10 *local_10i;
    S_006A672F_mC *local_Cd;
    S_006A672F_m8 *local_8e;
    u8 local_4i[4];

    local_Cd = arg2->f00;
    local_10i = arg2->f04;
    local_8e = arg2->f08;
    local_4i[2] = ((u8 *)arg1->f148)[local_Cd->f56 + local_10i->f56 + local_8e->f56];
    local_4i[1] = ((u8 *)arg1->f148)[local_Cd->f55 + local_10i->f55 + local_8e->f55];
    local_4i[0] = ((u8 *)arg1->f148)[local_Cd->f54 + local_10i->f54 + local_8e->f54];
    local_4i[3] = 255;
    arg1->f14 = func_006859E1(*(int *)local_4i, func_00675C8B());
}

/* WHAT IT DOES: works out the color and the depth steps of a flat triangle.
 * HOW: func_006B23CE prepares the differences of the corners. The color is made as in
 *      func_006A672F. The depth differences of the second and the third corner to the first then
 *      give the steps in f20 and f40, and func_006B1DE4 stores the first of them as a fixed point
 *      number at +92 of the renderer record.
 * Entry: arg0 the record of the steps. arg1 the renderer record. arg2 the triangle with its three
 *      corners.
 * Exit: f14 of the renderer record is the color, f20 and f40 of the step record the depth steps. */
/* @implements 0x006A67F0 ff7 func_006A67F0 */
void func_006A67F0(S_006B23CE_14 *arg0, S_006A67F0_C *arg1, S_006A67F0_10 *arg2)
{
    S_006A6F01_m14 *local_18;
    float local_14g;
    S_006A67F0_m10 *local_10e;
    S_006A67F0_mC *local_Cg;
    float local_8g;
    u8 local_4i[4];

    local_10e = arg2->f00;
    local_18 = arg2->f04;
    local_Cg = arg2->f08;
    func_006B23CE((S_006B23CE_8 *)local_10e, local_18, local_Cg, arg0);
    local_4i[2] = ((u8 *)arg1->f148)[local_10e->f56 + local_18->f56 + local_Cg->f56];
    local_4i[1] = ((u8 *)arg1->f148)[local_10e->f55 + local_18->f55 + local_Cg->f55];
    local_4i[0] = ((u8 *)arg1->f148)[local_10e->f54 + local_18->f54 + local_Cg->f54];
    local_4i[3] = 255;
    arg1->f14 = func_006859E1(*(int *)local_4i, func_00675C8B());
    local_8g = local_18->f08 - local_10e->f08;
    local_14g = local_Cg->f08 - local_10e->f08;
    arg0->f20 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_8g, *(int *)&local_14g, (int)arg0);
    arg0->f40 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_8g, *(int *)&local_14g, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 32), (int)arg1 + 92);
}

/* @draft 0x006A6931 ff7 func_006A6931 */
void func_006A6931(S_006B23CE_14 *arg0, S_006A6931_C *arg1, S_006A6931_10 *arg2)
{
    S_006A6F01_m14 *local_14i;
    float local_10d;
    S_006B23CE_8 *local_Cf;
    S_006A67F0_mC *local_8f;
    float local_4i;

    local_Cf = arg2->f00;
    local_14i = arg2->f04;
    local_8f = arg2->f08;
    func_006B23CE(local_Cf, local_14i, local_8f, arg0);
    local_4i = local_14i->f40 - local_Cf->f40;
    local_10d = local_8f->f40 - local_Cf->f40;
    arg0->f34 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f54 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    local_4i = local_14i->f44 - local_Cf->f44;
    local_10d = local_8f->f44 - local_Cf->f44;
    arg0->f38 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f58 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 52), (int)arg1 + 116);
    func_006B1DE4(*(int *)((char *)arg0 + 56), (int)arg1 + 132);
    arg1->f14C = arg2->fA8;
}

/* @draft 0x006A6A52 ff7 func_006A6A52 */
void func_006A6A52(S_006B23CE_14 *arg0, S_006A6A52_C *arg1, S_006A6A52_10 *arg2)
{
    S_006A6F01_m14 *local_14i;
    float local_10d;
    S_006B23CE_8 *local_Cf;
    S_006A67F0_mC *local_8f;
    float local_4i;

    local_Cf = arg2->f00;
    local_14i = arg2->f04;
    local_8f = arg2->f08;
    func_006B23CE(local_Cf, local_14i, local_8f, arg0);
    local_4i = local_14i->f08 - local_Cf->f08;
    local_10d = local_8f->f08 - local_Cf->f08;
    arg0->f20 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f40 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 32), (int)arg1 + 92);
    local_4i = local_14i->f40 - local_Cf->f40;
    local_10d = local_8f->f40 - local_Cf->f40;
    arg0->f34 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f54 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    local_4i = local_14i->f44 - local_Cf->f44;
    local_10d = local_8f->f44 - local_Cf->f44;
    arg0->f38 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f58 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 52), (int)arg1 + 116);
    func_006B1DE4(*(int *)((char *)arg0 + 56), (int)arg1 + 132);
    arg1->f14C = arg2->fA8;
}

/* @draft 0x006A6BDB ff7 func_006A6BDB */
void func_006A6BDB(S_006B23CE_14 *arg0, S_006A6BDB_C *arg1, S_006A6BDB_10 *arg2)
{
    S_006A6F01_m14 *local_14i;
    float local_10d;
    S_006B23CE_8 *local_Cf;
    S_006A67F0_mC *local_8f;
    float local_4i;

    local_Cf = arg2->f00;
    local_14i = arg2->f04;
    local_8f = arg2->f08;
    func_006B23CE(local_Cf, local_14i, local_8f, arg0);
    local_4i = local_14i->f08 - local_Cf->f08;
    local_10d = local_8f->f08 - local_Cf->f08;
    arg0->f20 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f40 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 32), (int)arg1 + 92);
    local_4i = local_14i->f40 - local_Cf->f40;
    local_10d = local_8f->f40 - local_Cf->f40;
    arg0->f34 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f54 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    local_4i = local_14i->f44 - local_Cf->f44;
    local_10d = local_8f->f44 - local_Cf->f44;
    arg0->f38 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f58 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 52), (int)arg1 + 116);
    func_006B1DE4(*(int *)((char *)arg0 + 56), (int)arg1 + 132);
    func_006B24A0(arg2->fA4, arg1->f134, (int)arg1);
    arg1->f14C = arg2->fA8;
}

/* @draft 0x006A6D84 ff7 func_006A6D84 */
void func_006A6D84(S_006B23CE_14 *arg0, int arg1, S_006A6D84_10 *arg2)
{
    S_006A6F01_m14 *local_14i;
    float local_10d;
    S_006B23CE_8 *local_Cf;
    S_006A67F0_mC *local_8f;
    float local_4i;

    local_Cf = arg2->f00;
    local_14i = arg2->f04;
    local_8f = arg2->f08;
    func_006B23CE(local_Cf, local_14i, local_8f, arg0);
    local_4i = local_14i->f48 - local_Cf->f48;
    local_10d = local_8f->f48 - local_Cf->f48;
    arg0->f28 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f48 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    local_4i = local_14i->f4C - local_Cf->f4C;
    local_10d = local_8f->f4C - local_Cf->f4C;
    arg0->f2C = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f4C = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    local_4i = local_14i->f50 - local_Cf->f50;
    local_10d = local_8f->f50 - local_Cf->f50;
    arg0->f30 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f50 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 40), arg1 + 148);
    func_006B1DE4(*(int *)((char *)arg0 + 44), arg1 + 164);
    func_006B1DE4(*(int *)((char *)arg0 + 48), arg1 + 180);
}

/* @draft 0x006A6F01 ff7 func_006A6F01 */
void func_006A6F01(S_006B23CE_14 *arg0, int arg1, S_006A6F01_10 *arg2)
{
    S_006A6F01_m14 *local_14i;
    float local_10d;
    S_006B23CE_8 *local_Cf;
    S_006A67F0_mC *local_8f;
    float local_4i;

    local_Cf = arg2->f00;
    local_14i = arg2->f04;
    local_8f = arg2->f08;
    func_006B23CE(local_Cf, local_14i, local_8f, arg0);
    local_4i = local_14i->f08 - local_Cf->f08;
    local_10d = local_8f->f08 - local_Cf->f08;
    arg0->f20 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f40 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 32), arg1 + 92);
    local_4i = local_14i->f48 - local_Cf->f48;
    local_10d = local_8f->f48 - local_Cf->f48;
    arg0->f28 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f48 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    local_4i = local_14i->f4C - local_Cf->f4C;
    local_10d = local_8f->f4C - local_Cf->f4C;
    arg0->f2C = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f4C = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    local_4i = local_14i->f50 - local_Cf->f50;
    local_10d = local_8f->f50 - local_Cf->f50;
    arg0->f30 = ((float (*)(int, int, int))func_006B245C)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    arg0->f50 = ((float (*)(int, int, int))func_006B247B)(*(int *)&local_4i, *(int *)&local_10d, (int)arg0);
    func_006B1DE4(*(int *)((char *)arg0 + 40), arg1 + 148);
    func_006B1DE4(*(int *)((char *)arg0 + 44), arg1 + 164);
    func_006B1DE4(*(int *)((char *)arg0 + 48), arg1 + 180);
}

/* @draft 0x006A70E6 ff7 func_006A70E6 */
int func_006A70E6(S_006A70E6_8 *arg0, int *arg1)
{
    S_006A70E6_m10 *local_10i;
    S_006A70E6_mC *local_Cd;
    int local_8e;
    S_006A70E6_m4 *local_4i;

    local_10i = (S_006A70E6_m10 *)((int)arg1 + 20);
    local_Cd = (S_006A70E6_mC *)((int)arg1 + 92);
    if (local_10i->f10 == local_Cd->f10) {
        arg0->f10 = local_10i->f10;
        local_8e = 0;
    } else if (local_10i->f10 > local_Cd->f10) {
        arg0->f10 = local_Cd->f10;
        local_8e = 2;
    } else {
        arg0->f10 = local_10i->f10;
        local_8e = 1;
    }
    local_4i = (S_006A70E6_m4 *)arg1[local_10i->f00];
    arg0->f0C = local_4i->f34;
    arg0->f18 = 0;
    arg0->f1C = local_4i->f2C;
    arg0->f20 = local_10i->f18;
    arg0->f24 = local_10i->f1C;
    local_4i = (S_006A70E6_m4 *)arg1[local_Cd->f00];
    arg0->f28 = 0;
    arg0->f2C = local_4i->f2C;
    arg0->f30 = local_Cd->f18;
    arg0->f34 = local_Cd->f1C;
    return local_8e;
}

/* @draft 0x006A71E2 ff7 func_006A71E2 */
void func_006A71E2(int arg0, S_006A71E2_C *arg1, int *arg2)
{
    S_006A71E2_mC *local_Cb;
    S_006A71E2_m8 *local_8;
    S_006A71E2_m4 *local_4i;

    if (arg0 == 1) {
        local_8 = (S_006A71E2_m8 *)((int)arg2 + 56);
        arg1->f10 = local_8->f10;
        local_4i = (S_006A71E2_m4 *)arg2[local_8->f00];
        arg1->f0C = local_4i->f34;
        arg1->f18 = 0;
        arg1->f1C = local_4i->f2C;
        arg1->f20 = local_8->f18;
        arg1->f24 = local_8->f1C;
    } else {
        local_Cb = (S_006A71E2_mC *)((int)arg2 + 128);
        arg1->f10 = local_Cb->f10;
        local_4i = (S_006A71E2_m4 *)arg2[local_Cb->f00];
        arg1->f0C = local_4i->f34;
        arg1->f28 = 0;
        arg1->f2C = local_4i->f2C;
        arg1->f30 = local_Cb->f18;
        arg1->f34 = local_Cb->f1C;
    }
}

/* @draft 0x006A72B0 ff7 func_006A72B0 */
int func_006A72B0(S_006A72B0_8 *arg0, int *arg1, S_006B21B1_10 *arg2)
{
    S_006A72B0_m10 *local_10i;
    S_006A72B0_mC *local_Cd;
    int local_8e;
    S_006A72B0_m4 *local_4i;

    local_10i = (S_006A72B0_m10 *)((int)arg1 + 20);
    local_Cd = (S_006A72B0_mC *)((int)arg1 + 92);
    if (local_10i->f10 == local_Cd->f10) {
        arg0->f10 = local_10i->f10;
        local_8e = 0;
    } else if (local_10i->f10 > local_Cd->f10) {
        arg0->f10 = local_Cd->f10;
        local_8e = 2;
    } else {
        arg0->f10 = local_10i->f10;
        local_8e = 1;
    }
    local_4i = (S_006A72B0_m4 *)arg1[local_10i->f00];
    ((int (*)(int, int, int, int))func_006B214D)(local_10i->f14, local_4i->f48, (int)arg2, (int)arg0);
    ((int (*)(int, int, int, int))func_006B21B1)(local_10i->f14, local_4i->f4C, (int)arg2, (int)arg0);
    ((int (*)(int, int, int, int))func_006B2215)(local_10i->f14, local_4i->f50, (int)arg2, (int)arg0);
    arg0->f0C = local_4i->f34;
    arg0->f18 = 0;
    arg0->f1C = local_4i->f2C;
    arg0->f20 = local_10i->f18;
    arg0->f24 = local_10i->f1C;
    local_4i = (S_006A72B0_m4 *)arg1[local_Cd->f00];
    arg0->f28 = 0;
    arg0->f2C = local_4i->f2C;
    arg0->f30 = local_Cd->f18;
    arg0->f34 = local_Cd->f1C;
    return local_8e;
}

/* @draft 0x006A7406 ff7 func_006A7406 */
void func_006A7406(int arg0, S_006A7796_8 *arg1, int *arg2, S_006B21B1_10 *arg3)
{
    S_006A7406_mC *local_Cb;
    S_006A7406_m8 *local_8;
    S_006A7406_m4 *local_4i;

    if (arg0 == 1) {
        local_8 = (S_006A7406_m8 *)((int)arg2 + 56);
        arg1->f10 = local_8->f10;
        local_4i = (S_006A7406_m4 *)arg2[local_8->f00];
        arg1->f0C = local_4i->f34;
        arg1->f18 = 0;
        arg1->f1C = local_4i->f2C;
        arg1->f20 = local_8->f18;
        arg1->f24 = local_8->f1C;
        ((int (*)(int, int, int, int))func_006B20E6)(local_8->f14, local_4i->f08, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B214D)(local_8->f14, local_4i->f48, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B21B1)(local_8->f14, local_4i->f4C, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B2215)(local_8->f14, local_4i->f50, (int)arg3, (int)arg1);
    } else {
        local_Cb = (S_006A7406_mC *)((int)arg2 + 128);
        arg1->f10 = local_Cb->f10;
        local_4i = (S_006A7406_m4 *)arg2[local_Cb->f00];
        arg1->f0C = local_4i->f34;
        arg1->f28 = 0;
        arg1->f2C = local_4i->f2C;
        arg1->f30 = local_Cb->f18;
        arg1->f34 = local_Cb->f1C;
    }
}

/* @draft 0x006A7550 ff7 func_006A7550 */
int func_006A7550(S_006A7550_8 *arg0, int *arg1, S_006B21B1_10 *arg2)
{
    S_006A7550_m10 *local_10i;
    S_006A7550_mC *local_Cd;
    int local_8e;
    S_006A7550_m4 *local_4i;

    local_10i = (S_006A7550_m10 *)((int)arg1 + 20);
    local_Cd = (S_006A7550_mC *)((int)arg1 + 92);
    if (local_10i->f10 == local_Cd->f10) {
        arg0->f10 = local_10i->f10;
        local_8e = 0;
    } else if (local_10i->f10 > local_Cd->f10) {
        arg0->f10 = local_Cd->f10;
        local_8e = 2;
    } else {
        arg0->f10 = local_10i->f10;
        local_8e = 1;
    }
    local_4i = (S_006A7550_m4 *)arg1[local_10i->f00];
    ((int (*)(int, int, int, int))func_006B2279)(local_10i->f14, local_4i->f40, (int)arg2, (int)arg0);
    ((int (*)(int, int, int, int))func_006B22D7)(local_10i->f14, local_4i->f44, (int)arg2, (int)arg0);
    arg0->f0C = local_4i->f34;
    arg0->f18 = 0;
    arg0->f1C = local_4i->f2C;
    arg0->f20 = local_10i->f18;
    arg0->f24 = local_10i->f1C;
    local_4i = (S_006A7550_m4 *)arg1[local_Cd->f00];
    arg0->f28 = 0;
    arg0->f2C = local_4i->f2C;
    arg0->f30 = local_Cd->f18;
    arg0->f34 = local_Cd->f1C;
    return local_8e;
}

/* @draft 0x006A7688 ff7 func_006A7688 */
void func_006A7688(int arg0, S_006A7688_C *arg1, int *arg2, S_006B21B1_10 *arg3)
{
    S_006A7688_mC *local_Cb;
    S_006A7688_m8 *local_8;
    S_006A7688_m4 *local_4i;

    if (arg0 == 1) {
        local_8 = (S_006A7688_m8 *)((int)arg2 + 56);
        arg1->f10 = local_8->f10;
        local_4i = (S_006A7688_m4 *)arg2[local_8->f00];
        arg1->f0C = local_4i->f34;
        arg1->f18 = 0;
        arg1->f1C = local_4i->f2C;
        arg1->f20 = local_8->f18;
        arg1->f24 = local_8->f1C;
        ((int (*)(int, int, int, int))func_006B2279)(local_8->f14, local_4i->f40, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B22D7)(local_8->f14, local_4i->f44, (int)arg3, (int)arg1);
    } else {
        local_Cb = (S_006A7688_mC *)((int)arg2 + 128);
        arg1->f10 = local_Cb->f10;
        local_4i = (S_006A7688_m4 *)arg2[local_Cb->f00];
        arg1->f0C = local_4i->f34;
        arg1->f28 = 0;
        arg1->f2C = local_4i->f2C;
        arg1->f30 = local_Cb->f18;
        arg1->f34 = local_Cb->f1C;
    }
}

/* @draft 0x006A7796 ff7 func_006A7796 */
int func_006A7796(S_006A7796_8 *arg0, int *arg1, S_006B21B1_10 *arg2)
{
    S_006A7796_m10 *local_10i;
    S_006A7796_mC *local_Cd;
    int local_8e;
    S_006A7796_m4 *local_4i;

    local_10i = (S_006A7796_m10 *)((int)arg1 + 20);
    local_Cd = (S_006A7796_mC *)((int)arg1 + 92);
    if (local_10i->f10 == local_Cd->f10) {
        arg0->f10 = local_10i->f10;
        local_8e = 0;
    } else if (local_10i->f10 > local_Cd->f10) {
        arg0->f10 = local_Cd->f10;
        local_8e = 2;
    } else {
        arg0->f10 = local_10i->f10;
        local_8e = 1;
    }
    local_4i = (S_006A7796_m4 *)arg1[local_10i->f00];
    ((int (*)(int, int, int, int))func_006B20E6)(local_10i->f14, local_4i->f08, (int)arg2, (int)arg0);
    arg0->f0C = local_4i->f34;
    arg0->f18 = 0;
    arg0->f1C = local_4i->f2C;
    arg0->f20 = local_10i->f18;
    arg0->f24 = local_10i->f1C;
    local_4i = (S_006A7796_m4 *)arg1[local_Cd->f00];
    arg0->f28 = 0;
    arg0->f2C = local_4i->f2C;
    arg0->f30 = local_Cd->f18;
    arg0->f34 = local_Cd->f1C;
    return local_8e;
}

/* @draft 0x006A78B0 ff7 func_006A78B0 */
void func_006A78B0(int arg0, S_006A7796_8 *arg1, int *arg2, S_006B21B1_10 *arg3)
{
    S_006A78B0_mC *local_Cb;
    S_006A78B0_m8 *local_8;
    S_006A78B0_m4 *local_4i;

    if (arg0 == 1) {
        local_8 = (S_006A78B0_m8 *)((int)arg2 + 56);
        arg1->f10 = local_8->f10;
        local_4i = (S_006A78B0_m4 *)arg2[local_8->f00];
        arg1->f0C = local_4i->f34;
        arg1->f18 = 0;
        arg1->f1C = local_4i->f2C;
        arg1->f20 = local_8->f18;
        arg1->f24 = local_8->f1C;
        ((int (*)(int, int, int, int))func_006B20E6)(local_8->f14, local_4i->f08, (int)arg3, (int)arg1);
    } else {
        local_Cb = (S_006A78B0_mC *)((int)arg2 + 128);
        arg1->f10 = local_Cb->f10;
        local_4i = (S_006A78B0_m4 *)arg2[local_Cb->f00];
        arg1->f0C = local_4i->f34;
        arg1->f28 = 0;
        arg1->f2C = local_4i->f2C;
        arg1->f30 = local_Cb->f18;
        arg1->f34 = local_Cb->f1C;
    }
}

/* @draft 0x006A799C ff7 func_006A799C */
int func_006A799C(S_006A7796_8 *arg0, int *arg1, S_006B21B1_10 *arg2)
{
    S_006A799C_m10 *local_10i;
    S_006A799C_mC *local_Cd;
    int local_8e;
    S_006A799C_m4 *local_4i;

    local_10i = (S_006A799C_m10 *)((int)arg1 + 20);
    local_Cd = (S_006A799C_mC *)((int)arg1 + 92);
    if (local_10i->f10 == local_Cd->f10) {
        arg0->f10 = local_10i->f10;
        local_8e = 0;
    } else if (local_10i->f10 > local_Cd->f10) {
        arg0->f10 = local_Cd->f10;
        local_8e = 2;
    } else {
        arg0->f10 = local_10i->f10;
        local_8e = 1;
    }
    local_4i = (S_006A799C_m4 *)arg1[local_10i->f00];
    ((int (*)(int, int, int, int))func_006B20E6)(local_10i->f14, local_4i->f08, (int)arg2, (int)arg0);
    ((int (*)(int, int, int, int))func_006B214D)(local_10i->f14, local_4i->f48, (int)arg2, (int)arg0);
    ((int (*)(int, int, int, int))func_006B21B1)(local_10i->f14, local_4i->f4C, (int)arg2, (int)arg0);
    ((int (*)(int, int, int, int))func_006B2215)(local_10i->f14, local_4i->f50, (int)arg2, (int)arg0);
    arg0->f0C = local_4i->f34;
    arg0->f18 = 0;
    arg0->f1C = local_4i->f2C;
    arg0->f20 = local_10i->f18;
    arg0->f24 = local_10i->f1C;
    local_4i = (S_006A799C_m4 *)arg1[local_Cd->f00];
    arg0->f28 = 0;
    arg0->f2C = local_4i->f2C;
    arg0->f30 = local_Cd->f18;
    arg0->f34 = local_Cd->f1C;
    return local_8e;
}

/* @draft 0x006A7B10 ff7 func_006A7B10 */
void func_006A7B10(int arg0, S_006A7796_8 *arg1, int *arg2, S_006B21B1_10 *arg3)
{
    S_006A7B10_mC *local_Cb;
    S_006A7B10_m8 *local_8;
    S_006A7B10_m4 *local_4i;

    if (arg0 == 1) {
        local_8 = (S_006A7B10_m8 *)((int)arg2 + 56);
        arg1->f10 = local_8->f10;
        local_4i = (S_006A7B10_m4 *)arg2[local_8->f00];
        arg1->f0C = local_4i->f34;
        arg1->f18 = 0;
        arg1->f1C = local_4i->f2C;
        arg1->f20 = local_8->f18;
        arg1->f24 = local_8->f1C;
        ((int (*)(int, int, int, int))func_006B20E6)(local_8->f14, local_4i->f08, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B214D)(local_8->f14, local_4i->f48, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B21B1)(local_8->f14, local_4i->f4C, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B2215)(local_8->f14, local_4i->f50, (int)arg3, (int)arg1);
    } else {
        local_Cb = (S_006A7B10_mC *)((int)arg2 + 128);
        arg1->f10 = local_Cb->f10;
        local_4i = (S_006A7B10_m4 *)arg2[local_Cb->f00];
        arg1->f0C = local_4i->f34;
        arg1->f28 = 0;
        arg1->f2C = local_4i->f2C;
        arg1->f30 = local_Cb->f18;
        arg1->f34 = local_Cb->f1C;
    }
}

/* @draft 0x006A7C5A ff7 func_006A7C5A */
int func_006A7C5A(S_006A7796_8 *arg0, int *arg1, S_006B21B1_10 *arg2)
{
    S_006A7C5A_m10 *local_10i;
    S_006A7C5A_mC *local_Cd;
    int local_8e;
    S_006A7C5A_m4 *local_4i;

    local_10i = (S_006A7C5A_m10 *)((int)arg1 + 20);
    local_Cd = (S_006A7C5A_mC *)((int)arg1 + 92);
    if (local_10i->f10 == local_Cd->f10) {
        arg0->f10 = local_10i->f10;
        local_8e = 0;
    } else if (local_10i->f10 > local_Cd->f10) {
        arg0->f10 = local_Cd->f10;
        local_8e = 2;
    } else {
        arg0->f10 = local_10i->f10;
        local_8e = 1;
    }
    local_4i = (S_006A7C5A_m4 *)arg1[local_10i->f00];
    ((int (*)(int, int, int, int))func_006B20E6)(local_10i->f14, local_4i->f08, (int)arg2, (int)arg0);
    ((int (*)(int, int, int, int))func_006B2279)(local_10i->f14, local_4i->f40, (int)arg2, (int)arg0);
    ((int (*)(int, int, int, int))func_006B22D7)(local_10i->f14, local_4i->f44, (int)arg2, (int)arg0);
    arg0->f0C = local_4i->f34;
    arg0->f18 = 0;
    arg0->f1C = local_4i->f2C;
    arg0->f20 = local_10i->f18;
    arg0->f24 = local_10i->f1C;
    local_4i = (S_006A7C5A_m4 *)arg1[local_Cd->f00];
    arg0->f28 = 0;
    arg0->f2C = local_4i->f2C;
    arg0->f30 = local_Cd->f18;
    arg0->f34 = local_Cd->f1C;
    return local_8e;
}

/* @draft 0x006A7DB0 ff7 func_006A7DB0 */
void func_006A7DB0(int arg0, S_006A7796_8 *arg1, int *arg2, S_006B21B1_10 *arg3)
{
    S_006A7DB0_mC *local_Cb;
    S_006A7DB0_m8 *local_8;
    S_006A7DB0_m4 *local_4i;

    if (arg0 == 1) {
        local_8 = (S_006A7DB0_m8 *)((int)arg2 + 56);
        arg1->f10 = local_8->f10;
        local_4i = (S_006A7DB0_m4 *)arg2[local_8->f00];
        arg1->f0C = local_4i->f34;
        arg1->f18 = 0;
        arg1->f1C = local_4i->f2C;
        arg1->f20 = local_8->f18;
        arg1->f24 = local_8->f1C;
        ((int (*)(int, int, int, int))func_006B20E6)(local_8->f14, local_4i->f08, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B2279)(local_8->f14, local_4i->f40, (int)arg3, (int)arg1);
        ((int (*)(int, int, int, int))func_006B22D7)(local_8->f14, local_4i->f44, (int)arg3, (int)arg1);
    } else {
        local_Cb = (S_006A7DB0_mC *)((int)arg2 + 128);
        arg1->f10 = local_Cb->f10;
        local_4i = (S_006A7DB0_m4 *)arg2[local_Cb->f00];
        arg1->f0C = local_4i->f34;
        arg1->f28 = 0;
        arg1->f2C = local_4i->f2C;
        arg1->f30 = local_Cb->f18;
        arg1->f34 = local_Cb->f1C;
    }
}

/* @draft 0x006A7EDC ff7 func_006A7EDC */
void func_006A7EDC(S_00428FFC_mC *arg0, S_006A6364_8 *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = arg0->f84;
    arg1->f10C = func_00685480((int)local_4i->f3C);
    arg1->f110 = (int)local_4i->f3C - 1;
    arg1->f114 = (int)local_4i->f40 - 1;
    if (local_4i->fD8) {
        arg1->f118 = local_4i->fD8;
    } else {
        arg1->f118 = local_4i->fD4;
    }
}

/* @draft 0x006A7F5E ff7 func_006A7F5E */
void func_006A7F5E(S_00428FFC_mC *arg0, S_006A6364_8 *arg1)
{
    int local_10i;
    S_00428FFC_mC *local_Cd;
    S_00428FFC_mC *local_8e;
    int local_4i;

    local_8e = arg0->f8C;
    local_Cd = arg0->f84;
    arg1->f10C = func_00685480((int)local_Cd->f3C);
    arg1->f110 = (int)local_Cd->f3C - 1;
    arg1->f114 = (int)local_Cd->f40 - 1;
    arg1->f118 = local_Cd->fD4;
    local_10i = (int)arg0->f88;
    if (local_10i < 0) {
        local_10i = 0;
    }
    local_4i = local_10i * *(int *)((char *)local_8e + 16);
    arg1->f11C = (int)local_8e->f34 + local_4i * 4;
    arg1->f120 = (int)local_8e->f38 + local_4i * 4;
}

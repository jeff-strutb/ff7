#include "game.h"

/* @draft 0x006AD9B0 ff7 func_006AD9B0 */
void func_006AD9B0(float arg0, float arg1, S_006ADA1A_10 *arg2, S_006ADA1A_14 *arg3, S_006AE482_14 *arg4, int arg5)
{
    arg4->f08 = arg0 * arg2->f20 + arg3->f08 + arg1 * arg2->f40;
}

/* @draft 0x006AD9D5 ff7 func_006AD9D5 */
void func_006AD9D5(float arg0, float arg1, S_006ADA1A_10 *arg2, S_006ADA1A_14 *arg3, S_006AE482_14 *arg4, int arg5)
{
    arg4->f40 = arg0 * arg2->f34 + arg3->f40 + arg1 * arg2->f54;
    arg4->f44 = arg0 * arg2->f38 + arg3->f44 + arg1 * arg2->f58;
}

/* @draft 0x006ADA1A ff7 func_006ADA1A */
void func_006ADA1A(float arg0, float arg1, S_006ADA1A_10 *arg2, S_006ADA1A_14 *arg3, S_006AE482_14 *arg4, int arg5)
{
    arg4->f48 = arg0 * arg2->f28 + arg3->f48 + arg1 * arg2->f48;
    if (arg4->f48 < 0.0f) {
        arg4->f48 = 0.0f;
    }
    if (arg4->f48 > 255.0f) {
        arg4->f48 = 255.0f;
    }
    arg4->f4C = arg0 * arg2->f2C + arg3->f4C + arg1 * arg2->f4C;
    if (arg4->f4C < 0.0f) {
        arg4->f4C = 0.0f;
    }
    if (arg4->f4C > 255.0f) {
        arg4->f4C = 255.0f;
    }
    arg4->f50 = arg0 * arg2->f30 + arg3->f50 + arg1 * arg2->f50;
    if (arg4->f50 < 0.0f) {
        arg4->f50 = 0.0f;
    }
    if (arg4->f50 > 255.0f) {
        arg4->f50 = 255.0f;
    }
}

/* @draft 0x006ADB2D ff7 func_006ADB2D */
int func_006ADB2D(S_006ADA1A_10 *arg0, S_006ADB2D_C *arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_10i;
    float local_Cd;
    S_0040AA70_m8 *local_8e;
    int local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    local_8e = func_00675C8B();
    local_4i = 0;
    if (arg3->f2C < (int)local_8e->f848) {
        local_4i = 1;
    }
    if (arg3->f2C > (int)local_8e->f858) {
        local_4i = 1;
    }
    if (arg3->f34 < (int)local_8e->f84C) {
        local_4i = 1;
    }
    if (arg3->f34 > (int)local_8e->f85C) {
        local_4i = 1;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_10i = arg3->f00 - arg2->f00;
    local_Cd = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006AD9B0)(*(int *)&local_10i, *(int *)&local_Cd, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    ((int (*)(int, int, int, int, int, int))func_006AD9D5)(*(int *)&local_10i, *(int *)&local_Cd, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    ((int (*)(int, int, int, int, int, int))func_006ADA1A)(*(int *)&local_10i, *(int *)&local_Cd, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg1->f14;
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
    return local_4i;
}

/* @draft 0x006ADCD5 ff7 func_006ADCD5 */
void func_006ADCD5(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006AD9B0)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006ADDB3 ff7 func_006ADDB3 */
void func_006ADDB3(int arg0, int arg1, S_006ADDB3_10 *arg2, S_006ADDB3_14 *arg3, int *arg4)
{
    func_006B1DE4(arg3->f00, (int)arg3 + 40);
    func_006B1DE4(arg3->f04, (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    arg3->f00 = arg4[arg3->f2C + 2542];
    arg3->f04 = arg4[arg3->f34 + 2542];
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006ADE4A ff7 func_006ADE4A */
void func_006ADE4A(S_006ADA1A_10 *arg0, S_006ADE4A_C *arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006AD9B0)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    ((int (*)(int, int, int, int, int, int))func_006ADA1A)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg1->f14;
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006ADF5A ff7 func_006ADF5A */
void func_006ADF5A(S_006ADA1A_10 *arg0, S_006ADF5A_C *arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006ADA1A)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg1->f14;
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE044 ff7 func_006AE044 */
void func_006AE044(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006AD9B0)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    ((int (*)(int, int, int, int, int, int))func_006AD9D5)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE148 ff7 func_006AE148 */
void func_006AE148(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006AD9D5)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE226 ff7 func_006AE226 */
void func_006AE226(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f28 & ~0x7fffffff) {
        arg3->f2C++;
    }
    if (arg3->f30 & ~0x7fffffff) {
        arg3->f34++;
    }
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006AD9B0)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    ((int (*)(int, int, int, int, int, int))func_006AD9D5)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE367 ff7 func_006AE367 */
void func_006AE367(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f28 & ~0x7fffffff) {
        arg3->f2C++;
    }
    if (arg3->f30 & ~0x7fffffff) {
        arg3->f34++;
    }
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006AD9D5)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE482 ff7 func_006AE482 */
void func_006AE482(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    if (arg3->f28 & ~0x7fffffff) {
        arg3->f2C++;
    }
    if (arg3->f30 & ~0x7fffffff) {
        arg3->f34++;
    }
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    ((int (*)(int, int, int, int, int, int))func_006AD9B0)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    ((int (*)(int, int, int, int, int, int))func_006AD9D5)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE5C4 ff7 func_006AE5C4 */
void func_006AE5C4(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    if (arg3->f28 & ~0x7fffffff) {
        arg3->f2C++;
    }
    if (arg3->f30 & ~0x7fffffff) {
        arg3->f34++;
    }
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    ((int (*)(int, int, int, int, int, int))func_006AD9D5)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE6E0 ff7 func_006AE6E0 */
void func_006AE6E0(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006AD9B0)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    ((int (*)(int, int, int, int, int, int))func_006ADA1A)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE7E4 ff7 func_006AE7E4 */
void func_006AE7E4(S_006ADA1A_10 *arg0, int arg1, S_006ADA1A_14 *arg2, S_006AE482_14 *arg3, int *arg4)
{
    float local_8a;
    float local_4i;

    func_006B1DE4(*(int *)arg3, (int)arg3 + 40);
    func_006B1DE4(*(int *)((char *)arg3 + 4), (int)arg3 + 48);
    if (arg3->f2C < 0) {
        arg3->f2C = 0;
    }
    if (arg3->f34 < 0) {
        arg3->f34 = 0;
    }
    *(int *)arg3 = arg4[arg3->f2C + 2542];
    *(int *)((char *)arg3 + 4) = arg4[arg3->f34 + 2542];
    local_8a = arg3->f00 - arg2->f00;
    local_4i = arg3->f04 - arg2->f04;
    ((int (*)(int, int, int, int, int, int))func_006ADA1A)(*(int *)&local_8a, *(int *)&local_4i, (int)arg0, (int)arg2, (int)arg3, arg4[99]);
    arg3->f54 = arg2->f54;
    arg3->f3C = 1;
}

/* @draft 0x006AE8C2 ff7 func_006AE8C2 */
void func_006AE8C2(S_006AE8C2_8 *arg0, int *arg1)
{
    S_006AE8C2_mC *local_Cb;
    S_006AE8C2_m8 *local_8;
    S_006AE8C2_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = (S_006AE8C2_m4 *)arg1[99];
        arg0->f3C = 1;
        local_8 = arg0->f38;
        arg0->f08 *= local_4i->f38;
        arg0->f40 = local_8->f18 * local_4i->f3C;
        arg0->f44 = local_8->f1C * local_4i->f40;
        local_Cb = (S_006AE8C2_mC *)((int)local_8 + 16);
        arg0->f48 = arg1[*(u8 *)((char *)local_Cb + 2) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)local_Cb + 1) + 2542];
        arg0->f50 = arg1[*(u8 *)local_Cb + 2542];
        arg0->f54 = local_Cb->f00;
    }
}

/* @draft 0x006AE989 ff7 func_006AE989 */
void func_006AE989(S_006AE989_8 *arg0, S_006AE989_C *arg1)
{
    int *local_Cb;
    int local_8;
    S_006AE989_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = arg1->f18C;
        arg0->f3C = 1;
        local_8 = arg0->f38;
        arg0->f08 *= local_4i->f38;
        local_Cb = (int *)(local_8 + 16);
        arg0->f54 = *local_Cb;
    }
}

/* @draft 0x006AE9E1 ff7 func_006AE9E1 */
void func_006AE9E1(S_006AE9E1_8 *arg0, S_006AE9E1_C *arg1)
{
    int *local_Cb;
    int local_8;
    int local_4i;

    if (!arg0->f3C) {
        local_4i = arg1->f18C;
        arg0->f3C = 1;
        local_8 = arg0->f38;
        local_Cb = (int *)(local_8 + 16);
        arg0->f54 = *local_Cb;
    }
}

/* @draft 0x006AEA27 ff7 func_006AEA27 */
void func_006AEA27(S_006AEA27_8 *arg0, S_006AEA27_C *arg1)
{
    int *local_Cb;
    S_006AEA27_m8 *local_8;
    S_006AEA27_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = arg1->f18C;
        arg0->f3C = 1;
        local_8 = arg0->f38;
        arg0->f08 *= local_4i->f38;
        arg0->f40 = local_8->f18 * local_4i->f3C;
        arg0->f44 = local_8->f1C * local_4i->f40;
        local_Cb = (int *)((int)local_8 + 16);
        arg0->f54 = *local_Cb;
    }
}

/* @draft 0x006AEAA3 ff7 func_006AEAA3 */
void func_006AEAA3(S_006AEAA3_8 *arg0, S_006AEAA3_C *arg1)
{
    int *local_Cb;
    S_006AEAA3_m8 *local_8;
    S_006AEAA3_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = arg1->f18C;
        arg0->f3C = 1;
        local_8 = arg0->f38;
        arg0->f40 = local_8->f18 * local_4i->f3C;
        arg0->f44 = local_8->f1C * local_4i->f40;
        local_Cb = (int *)((int)local_8 + 16);
        arg0->f54 = *local_Cb;
    }
}

/* @draft 0x006AEB0D ff7 func_006AEB0D */
void func_006AEB0D(S_006AEB0D_8 *arg0, int *arg1)
{
    S_006AEB0D_mC *local_Cb;
    int local_8;
    S_006AEB0D_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = (S_006AEB0D_m4 *)arg1[99];
        arg0->f3C = 1;
        local_8 = arg0->f38;
        arg0->f08 *= local_4i->f38;
        local_Cb = (S_006AEB0D_mC *)(local_8 + 16);
        arg0->f48 = arg1[*(u8 *)((char *)local_Cb + 2) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)local_Cb + 1) + 2542];
        arg0->f50 = arg1[*(u8 *)local_Cb + 2542];
        arg0->f54 = local_Cb->f00;
    }
}

/* @draft 0x006AEBB0 ff7 func_006AEBB0 */
void func_006AEBB0(S_006AEBB0_8 *arg0, int *arg1)
{
    S_006AEBB0_mC *local_Cb;
    int local_8;
    int local_4i;

    if (!arg0->f3C) {
        local_4i = arg1[99];
        arg0->f3C = 1;
        local_8 = arg0->f38;
        local_Cb = (S_006AEBB0_mC *)(local_8 + 16);
        arg0->f48 = arg1[*(u8 *)((char *)local_Cb + 2) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)local_Cb + 1) + 2542];
        arg0->f50 = arg1[*(u8 *)local_Cb + 2542];
        arg0->f54 = local_Cb->f00;
    }
}

/* @draft 0x006AEC3D ff7 func_006AEC3D */
void func_006AEC3D(S_006AEDD1_10 *arg0, S_006AEC3D_C *arg1, int arg2, int *arg3)
{
    int local_14e[4];
    S_0040AA70_m8 *local_4i;

    if (!arg0->f20 && !arg0->f3C) {
        local_4i = func_00675C8B();
        func_0066C8B0((int)local_4i + 0x890, (int)arg0 + 20, (int)local_14e);
        func_0067B154((S_0067B154_8 *)(int)local_14e, arg0);
        arg0->f20 = 0;
        arg0->f3C = 0;
        arg0->f24 = 0;
        func_006B1DE4(*(int *)arg0, (int)arg0 + 40);
        func_006B1DE4(*(int *)((char *)arg0 + 4), (int)arg0 + 48);
        if ((int)arg0->f2C < arg1->f14) {
            arg0->f24 |= 1;
        }
        if ((int)arg0->f2C > arg1->f24) {
            arg0->f24 |= 2;
        }
        if ((int)arg0->f34 < arg1->f18) {
            arg0->f24 |= 4;
        }
        if ((int)arg0->f34 > arg1->f28) {
            arg0->f24 |= 8;
        }
        if (!arg0->f24) {
            *(int *)arg0 = arg3[(int)arg0->f2C + 2542];
            *(int *)((char *)arg0 + 4) = arg3[(int)arg0->f34 + 2542];
            arg0->f20 = 1;
        }
        arg0->f3C = 1;
        arg0->f08 *= arg1->f38;
        arg0->f40 *= arg1->f3C;
        arg0->f44 *= arg1->f40;
    }
}

/* @draft 0x006AEDD1 ff7 func_006AEDD1 */
void func_006AEDD1(int arg0, int arg1, S_006AEDD1_10 *arg2, S_006AEDD1_10 *arg3, S_006AEDD1_10 *arg4, int arg5, int *arg6)
{
    S_006AEDD1_m7C *local_7Cl;
    S_006AEDD1_10 *local_78i;
    int local_74j;
    int local_70[8];
    int local_50h;
    S_006A5CE6_1C *local_4Ck;
    S_006AEDD1_10 *local_48e;
    int local_44f;
    S_006AEDD1_m40 *local_40g;
    int local_3Cg;
    S_006AEDD1_10 *local_38d;
    S_006AEDD1_m34 *local_34e;
    S_006AEDD1_m30 *local_30b;
    S_006AEDD1_m2C *local_2Cf;
    S_006A5CE6_1C *local_28c;
    int local_24p;
    int local_20a;
    S_006AEDD1_m1C *local_1Cd;
    S_0067FB25_C *local_18n;
    S_006AEC3D_C *local_14o;
    int local_10o;
    int local_Ck;
    S_0040AA70_m8 *local_8i;
    int local_4i;

    local_8i = func_00675C8B();
    local_4i = arg2->f24 & arg3->f24 & arg4->f24;
    if (local_4i) {
    } else {
        local_10o = (int)arg6 + 244;
        local_18n = (S_0067FB25_C *)((int)arg6 + 72);
        local_1Cd = (S_006AEDD1_m1C *)((int)arg6 + 340);
        local_20a = arg6[98];
        local_14o = (S_006AEC3D_C *)arg6[99];
        local_Ck = arg2->f24 | arg3->f24 | arg4->f24;
        if (local_Ck & 0x130) {
            if (arg0) {
                local_28c = (S_006A5CE6_1C *)((int)arg6 + 0x1484);
                if (!arg2->f20) {
                    *(int *)((char *)arg2 + 64) = arg2->f38->f18;
                    *(int *)((char *)arg2 + 68) = arg2->f38->f1C;
                    local_2Cf = (S_006AEDD1_m2C *)((int)arg2->f38 + 16);
                    *(int *)((char *)arg2 + 72) = arg6[*(u8 *)((char *)local_2Cf + 2) + 2542];
                    *(int *)((char *)arg2 + 76) = arg6[*(u8 *)((char *)local_2Cf + 1) + 2542];
                    *(int *)((char *)arg2 + 80) = arg6[*(u8 *)local_2Cf + 2542];
                    arg2->f54 = local_2Cf->f00;
                    arg2->f3C = 0;
                }
                if (!arg3->f20) {
                    *(int *)((char *)arg3 + 64) = arg3->f38->f18;
                    *(int *)((char *)arg3 + 68) = arg3->f38->f1C;
                    local_30b = (S_006AEDD1_m30 *)((int)arg3->f38 + 16);
                    *(int *)((char *)arg3 + 72) = arg6[*(u8 *)((char *)local_30b + 2) + 2542];
                    *(int *)((char *)arg3 + 76) = arg6[*(u8 *)((char *)local_30b + 1) + 2542];
                    *(int *)((char *)arg3 + 80) = arg6[*(u8 *)local_30b + 2542];
                    arg3->f54 = local_30b->f00;
                    arg3->f3C = 0;
                }
                if (!arg4->f20) {
                    *(int *)((char *)arg4 + 64) = arg4->f38->f18;
                    *(int *)((char *)arg4 + 68) = arg4->f38->f1C;
                    local_34e = (S_006AEDD1_m34 *)((int)arg4->f38 + 16);
                    *(int *)((char *)arg4 + 72) = arg6[*(u8 *)((char *)local_34e + 2) + 2542];
                    *(int *)((char *)arg4 + 76) = arg6[*(u8 *)((char *)local_34e + 1) + 2542];
                    *(int *)((char *)arg4 + 80) = arg6[*(u8 *)local_34e + 2542];
                    arg4->f54 = local_34e->f00;
                    arg4->f3C = 0;
                }
                if (local_Ck & 0x100) {
                    func_006A5E34(arg2, arg3, arg4, 4, local_28c, arg6);
                } else if (local_Ck & 0x20) {
                    func_006A5E34(arg2, arg3, arg4, 5, local_28c, arg6);
                } else {
                    func_006A5E34(arg2, arg3, arg4, 4, local_28c, arg6);
                }
                local_24p = local_28c->f12EC;
                if (local_24p >= 3) {
                    for (local_3Cg = 0; local_3Cg < local_24p; local_3Cg++) {
                        local_38d = (S_006AEDD1_10 *)local_28c->f12F0[local_3Cg];
                        func_006AEC3D(local_38d, local_14o, (int)arg6 + 340, arg6);
                    }
                    local_40g = (S_006AEDD1_m40 *)D_0090AEC0;
                    for (local_3Cg = local_24p - 2; local_3Cg > 0; local_3Cg--) {
                        func_006AEDD1(0, arg1, (S_006AEDD1_10 *)local_28c->f12F0[local_40g->f00], (S_006AEDD1_10 *)local_28c->f12F0[local_40g->f04], (S_006AEDD1_10 *)local_28c->f12F0[local_40g->f08], (int)local_1Cd, arg6);
                        local_40g++;
                    }
                }
            }
        } else {
            if ((arg2->f00 - arg3->f00) * (arg4->f04 - arg3->f04) < (arg2->f04 - arg3->f04) * (arg4->f00 - arg3->f00)) {
                local_44f = 1;
            } else if (arg1) {
                local_48e = arg2;
                arg2 = arg4;
                arg4 = local_48e;
                local_44f = 1;
            } else {
                local_44f = 0;
            }
            if (local_44f) {
                if (0) {
                    local_18n->f00 = arg2;
                    local_18n->f04 = arg3;
                    local_18n->f08 = arg4;
                    func_0067FB25(0xffff, local_18n, local_8i);
                }
                local_4Ck = (S_006A5CE6_1C *)((int)arg6 + 400);
                func_006A5CE6(local_Ck, arg2, arg3, arg4, 3, local_4Ck);
                local_50h = local_4Ck->f12EC;
                if (local_50h >= 3) {
                    local_18n->f00 = arg2;
                    local_18n->f04 = arg3;
                    local_18n->f08 = arg4;
                    if (!arg2->f20) {
                        ((int (*)(int, int))local_1Cd->f20)((int)arg2, (int)arg6);
                    }
                    if (!arg3->f20) {
                        ((int (*)(int, int))local_1Cd->f20)((int)arg3, (int)arg6);
                    }
                    if (!arg4->f20) {
                        ((int (*)(int, int))local_1Cd->f20)((int)arg4, (int)arg6);
                    }
                    ((int (*)(int, int, int))local_1Cd->f0C)(local_10o, local_20a, (int)local_18n);
                    for (local_74j = 0; local_74j < local_50h; local_74j++) {
                        local_78i = (S_006AEDD1_10 *)local_4Ck->f12F0[local_74j];
                        if (local_78i->f20) {
                            local_70[local_74j] = (int)local_78i;
                        } else {
                            ((int (*)(int, int, int, int, int))local_1Cd->f24)(local_10o, local_20a, (int)arg2, (int)local_78i, (int)arg6);
                            local_70[local_74j] = (int)local_78i;
                        }
                    }
                    local_7Cl = (S_006AEDD1_m7C *)D_0090AEC0;
                    for (local_74j = local_50h - 2; local_74j > 0; local_74j--) {
                        ((int (*)(int, int, int, int, int))local_1Cd->f2C)(local_70[local_7Cl->f00], local_70[local_7Cl->f04], local_70[local_7Cl->f08], (int)local_1Cd, (int)arg6);
                        local_7Cl++;
                    }
                }
            }
        }
    }
}

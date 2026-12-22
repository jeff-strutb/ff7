#include "game.h"

/* @draft 0x006B1F80 ff7 func_006B1F80 */
void func_006B1F80(int arg0, int arg1, S_006B1F80_10 *arg2, int *arg3, float *arg4)
{
    arg2->f20 = *(float *)arg3[arg1] - *(float *)arg3[arg0];
    arg2->f0C = *(int *)((char *)arg3[arg1] + 52) - *(int *)((char *)arg3[arg0] + 52);
    arg2->f10 = arg2->f0C;
    arg2->f14 = arg2->f20 * arg4[arg2->f0C + 3183];
    func_006B1DE4(*(int *)((char *)arg2 + 20), (int)arg2 + 24);
}

/* @draft 0x006B1FFD ff7 func_006B1FFD */
void func_006B1FFD(int arg0, int arg1, S_006B1FFD_10 *arg2, int *arg3, S_006A5FD0_14 *arg4)
{
    arg2->f08 = *(int *)((char *)arg3[arg1] + 44) - *(int *)((char *)arg3[arg0] + 44);
    arg2->f0C = *(int *)((char *)arg3[arg1] + 52) - *(int *)((char *)arg3[arg0] + 52);
    arg2->f10 = arg2->f0C;
    if (!arg2->f08) {
        arg2->f14 = 0.0f;
        arg2->f1C = 0;
        arg2->f18 = 0;
    } else {
        if (arg2->f08 >= 0) {
            arg2->f14 = *(float *)((char *)arg4 + arg2->f08 * 4 + 0x27b8) * *(float *)((char *)arg4 + arg2->f0C * 4 + 0x31bc);
        } else {
            arg2->f14 = -(*(float *)((char *)arg4 + -arg2->f08 * 4 + 0x27b8) * *(float *)((char *)arg4 + arg2->f0C * 4 + 0x31bc));
        }
        func_006B1DE4(*(int *)((char *)arg2 + 20), (int)arg2 + 24);
    }
}

/* @draft 0x006B20E6 ff7 func_006B20E6 */
void func_006B20E6(float arg0, int arg1, S_006B21B1_10 *arg2, S_006A7796_8 *arg3)
{
    float local_4i;

    local_4i = arg2->f20 * arg0 + arg2->f40;
    func_006B1DE4(arg1, (int)arg3 + 68);
    arg3->f48 += arg3->f144;
    *(Block8 *)((char *)arg3 + 84) = *(Block8 *)((char *)arg3 + 68);
    func_006B1DE4(*(int *)&local_4i, (int)arg3 + 76);
}

/* @draft 0x006B214D ff7 func_006B214D */
void func_006B214D(float arg0, int arg1, S_006B21B1_10 *arg2, int arg3)
{
    float local_4i;

    local_4i = arg2->f28 * arg0 + arg2->f48;
    func_006B1DE4(arg1, arg3 + 188);
    *(Block8 *)((char *)arg3 + 140) = *(Block8 *)((char *)arg3 + 188);
    func_006B1DE4(*(int *)&local_4i, arg3 + 196);
}

/* @draft 0x006B21B1 ff7 func_006B21B1 */
void func_006B21B1(float arg0, int arg1, S_006B21B1_10 *arg2, int arg3)
{
    float local_4i;

    local_4i = arg2->f2C * arg0 + arg2->f4C;
    func_006B1DE4(arg1, arg3 + 204);
    *(Block8 *)((char *)arg3 + 156) = *(Block8 *)((char *)arg3 + 204);
    func_006B1DE4(*(int *)&local_4i, arg3 + 212);
}

/* @draft 0x006B2215 ff7 func_006B2215 */
void func_006B2215(float arg0, int arg1, S_006B21B1_10 *arg2, int arg3)
{
    float local_4i;

    local_4i = arg2->f30 * arg0 + arg2->f50;
    func_006B1DE4(arg1, arg3 + 220);
    *(Block8 *)((char *)arg3 + 172) = *(Block8 *)((char *)arg3 + 220);
    func_006B1DE4(*(int *)&local_4i, arg3 + 228);
}

/* @draft 0x006B2279 ff7 func_006B2279 */
void func_006B2279(float arg0, int arg1, S_006B21B1_10 *arg2, int arg3)
{
    float local_4i;

    local_4i = arg2->f34 * arg0 + arg2->f54;
    func_006B1DE4(arg1, arg3 + 236);
    *(Block8 *)((char *)arg3 + 108) = *(Block8 *)((char *)arg3 + 236);
    func_006B1DE4(*(int *)&local_4i, arg3 + 244);
}

/* @draft 0x006B22D7 ff7 func_006B22D7 */
void func_006B22D7(float arg0, int arg1, S_006B21B1_10 *arg2, int arg3)
{
    float local_4i;

    local_4i = arg2->f38 * arg0 + arg2->f58;
    func_006B1DE4(arg1, arg3 + 252);
    *(Block8 *)((char *)arg3 + 124) = *(Block8 *)((char *)arg3 + 252);
    func_006B1DE4(*(int *)&local_4i, arg3 + 260);
}

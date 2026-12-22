#include "game.h"

/* @draft 0x0068B6D0 ff7 func_0068B6D0 */
void func_0068B6D0(void)
{
}

/* @draft 0x0068B6D5 ff7 func_0068B6D5 */
void func_0068B6D5(int arg0, S_0043033C_m14 *arg1)
{
    S_0068B6D5_m4 *local_4i;

    local_4i = (S_0068B6D5_m4 *)arg1;
    local_4i->f00 = 0;
    local_4i->f04 = 0;
    arg1->f00 = arg0;
    arg1->f30 = 0;
    local_4i = (S_0068B6D5_m4 *)((int)arg1 + 52);
    local_4i->f00 = 0;
    local_4i->f04 = 0;
    local_4i->f08 = 0;
    local_4i->f0C = 0;
}

/* @draft 0x0068B738 ff7 func_0068B738 */
void func_0068B738(int arg0, S_00428FFC_mC *arg1)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0068B7DE_mC *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg0, arg1, local_4i);
    if (local_8f) {
        if (local_8f->f1C) {
            local_Cf = local_8f->f1C;
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                local_10d->f18 = local_Cf->f00;
                local_10d->f1C = local_Cf->f04;
                local_10d++;
                local_Cf++;
            }
        }
        func_0066FB04(arg0, arg1, local_4i);
    }
}

/* @draft 0x0068B7DE ff7 func_0068B7DE */
void func_0068B7DE(float arg0, float arg1, int arg2, S_00428FFC_mC *arg3)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0068B7DE_mC *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg2, arg3, local_4i);
    if (local_8f) {
        if (local_8f->f1C) {
            local_Cf = local_8f->f1C;
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                local_10d->f18 = local_Cf->f00 + arg0;
                if (local_10d->f18 >= 1.0f) {
                    local_10d->f18 -= 1.0f;
                }
                local_10d->f1C = local_Cf->f04 + arg1;
                if (local_10d->f1C >= 1.0f) {
                    local_10d->f1C -= 1.0f;
                }
                local_10d++;
                local_Cf++;
            }
        }
        func_0066FB04(arg2, arg3, local_4i);
    }
}

/* @draft 0x0068B8DF ff7 func_0068B8DF */
void func_0068B8DF(int arg0, S_00428FFC_mC *arg1)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0068B7DE_mC *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg0, arg1, local_4i);
    if (local_8f) {
        if (local_8f->f1C) {
            local_Cf = local_8f->f1C;
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                local_10d->f1C = local_Cf->f04;
                local_10d++;
                local_Cf++;
            }
        }
        func_0066FB04(arg0, arg1, local_4i);
    }
}

/* @draft 0x0068B97A ff7 func_0068B97A */
void func_0068B97A(float arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0068B7DE_mC *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg1, arg2, local_4i);
    if (local_8f) {
        if (local_8f->f1C) {
            local_Cf = local_8f->f1C;
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                local_10d->f1C = arg0 - local_Cf->f04;
                local_10d++;
                local_Cf++;
            }
        }
        func_0066FB04(arg1, arg2, local_4i);
    }
}

/* @draft 0x0068BA18 ff7 func_0068BA18 */
void func_0068BA18(int arg0, S_00428FFC_mC *arg1, S_0068BA18_10 *arg2)
{
    int local_24[4];
    float local_14g;
    float local_10e;
    float local_Cg;
    int local_8g;
    float local_4i;

    switch (arg2->f00) {
    case 0:
        break;
    case 1:
        func_0068C795(*(u8 *)((char *)arg2 + 11), arg0, arg1);
        break;
    case 5:
        func_0068C718((S_00428FFC_mC *)arg2->f08, arg0, arg1);
        break;
    case 8:
        func_0068C821(*(u8 *)((char *)arg2 + 11), arg0, arg1);
        break;
    case 9:
        local_4i = (float)*(u8 *)((char *)arg2 + 11) * 0.003921569f;
        local_14g = (float)*(u8 *)((char *)arg2 + 8);
        local_10e = (float)*(u8 *)((char *)arg2 + 9);
        local_Cg = (float)*(u8 *)((char *)arg2 + 10);
        local_8g = 0x437f0000;
        func_0068D8C2(*(int *)&local_4i, 1.0f - local_4i, (int)&local_14g, arg0, arg1);
        break;
    case 10:
        local_4i = (float)*(u8 *)((char *)arg2 + 11) * 0.003921569f;
        func_0068D81C(*(int *)&local_4i, arg0, arg1);
        break;
    case 11:
        local_4i = (float)*(u8 *)((char *)arg2 + 11) * 0.003921569f;
        local_14g = (float)*(u8 *)((char *)arg2 + 8);
        local_10e = (float)*(u8 *)((char *)arg2 + 9);
        local_Cg = (float)*(u8 *)((char *)arg2 + 10);
        local_8g = 0x437f0000;
        if (arg0 < 16) {
            func_0068DB2C(*(int *)&local_4i, 1.0f - local_4i, (int)&local_14g, *(u8 *)((char *)arg2 + arg0 + 52), arg0, arg1);
        }
        break;
    case 12:
        local_4i = (float)*(u8 *)((char *)arg2 + 11) * 0.003921569f;
        if (arg0 < 16) {
            func_0068D9FA(*(int *)&local_4i, *(u8 *)((char *)arg2 + arg0 + 52), arg0, arg1);
        }
        break;
    case 13:
        if (arg0 < 16) {
            func_0069A610(arg2->f08, (S_0069A610_C *)(int)local_24);
            func_0068DC65((int)local_24, *(u8 *)((char *)arg2 + arg0 + 52), arg0, arg1);
        }
        break;
    case 15:
        func_0068CAC1(arg0, arg1);
        break;
    case 16:
        func_0068C913(arg2->f10, arg2, arg0, arg1);
        break;
    case 17:
        func_0068C998(arg2->f10, arg0, arg1);
        break;
    case 18:
        func_0068CA1D(arg2->f10, arg0, arg1);
    }
    switch (arg2->f05) {
    case 0:
        break;
    case 1:
        func_006607C6(arg2->f30, func_00675C8B());
    }
    switch (arg2->f02) {
    case 0:
        break;
    case 1:
        func_0068B738(arg0, arg1);
        break;
    case 2:
        ((int (*)(int, int, int, int))func_0068B7DE)(arg2->f24, arg2->f28, arg0, (int)arg1);
    }
    switch (arg2->f03) {
    case 0:
        break;
    case 1:
        func_0068B8DF(arg0, arg1);
        break;
    case 2:
        ((int (*)(int, int, int))func_0068B97A)(arg2->f28, arg0, (int)arg1);
    }
    switch (arg2->f04) {
    case 0:
        break;
    case 1:
        func_00689A29(arg2->f2C, arg2->f30);
    }
}

/* @draft 0x0068BDEF ff7 func_0068BDEF */
void func_0068BDEF(S_0042F358_m48 *arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    if (arg1) {
        arg1->f94 = 1;
        arg1->f9C = arg0;
        for (local_4i = 0; local_4i < *(int *)((char *)arg1 + 16); local_4i++) {
            func_0068BA18(local_4i, arg1, (S_0068BA18_10 *)arg0);
        }
    }
}

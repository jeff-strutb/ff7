#include "game.h"

/* @draft 0x005FA1F0 ff7 func_005FA1F0 */
void func_005FA1F0(S_00673C7E_8 *arg0, S_0040AA70_m8 *arg1)
{
    int unused_98n;
    int local_94d;
    int local_90b;
    int local_8C;
    int local_88o;
    u16 local_84m;
    int unused_80a[32];

    if (D_008F7A40) {
        func_005FA319();
        arg0->f44 = 1;
        arg0->f48 = 6;
        arg0->f4C = 0;
    }
    for (local_84m = 0; local_84m < 29; local_84m++) {
        D_00CB07D8[local_84m].f00 = D_008F7B80[local_84m].f00;
        func_00674229((S_00428FFC_mC *)(int)&local_94d);
        local_8C = D_00CB07D8[local_84m].f00;
        local_94d = 0;
        local_88o = local_84m * 124 + (int)&D_008F7B80[0].f04;
        local_90b = 1;
        arg0->f38 = 16.0f;
        D_00CB07D8[local_84m].f04 = (int)func_0067435E((S_0067435E_8 *)(int)&local_94d, arg0, arg1);
    }
}

/* @draft 0x005FA319 ff7 func_005FA319 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005FA319(void)
{
    int local_50h;
    int local_4Cf;
    int local_48b;
    int local_44m[16];
    int local_4i;

    local_48b = 0;
    for (local_4Cf = 0; local_4Cf < 29; local_4Cf++) {
        local_4i = D_008F7B80[local_4Cf].f00;
        for (local_50h = 0; local_50h < local_4i; local_50h++) {
            func_005FA3E2(local_48b, (int)local_44m);
            strcat((char *)(int)local_44m, ".rsd");
            strcpy((char *)*(int *)((char *)D_008F7B80 + local_4Cf * 124 + local_50h * 4 + 4), (char *)(int)local_44m);
            local_48b++;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005FA3E2 ff7 func_005FA3E2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005FA3E2(int arg0, int arg1)
{
    u8 local_4i[4];

    local_4i[0] = arg0 / 26 + 65;
    local_4i[1] = arg0 - arg0 / 26 * 26 + 65;
    local_4i[2] = 0;
    strcpy((char *)arg1, (char *)(int)local_4i);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005FA43F ff7 func_005FA43F */
void func_005FA43F(S_0040AA70_m8 *arg0)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 29; local_4i++) {
        func_0067426F((S_0067426F_8 *)D_00CB07D8[local_4i].f04, arg0);
    }
}

/* @draft 0x005FA489 ff7 func_005FA489 */
void func_005FA489(S_0040AA70_m8 *arg0, S_00601957_m4 *arg1, S_005D2B8F_C *arg2, int arg3, int arg4)
{
    int local_48f[16];
    S_00428FFC_mC *local_8;
    u8 local_4i[4];

    if (arg4 == 1) {
        local_4i[2] = 128;
        local_4i[1] = 0;
        local_4i[0] = 0;
        local_4i[3] = 255;
    } else {
        local_4i[2] = arg1->f05 * 2;
        local_4i[1] = 0;
        local_4i[0] = 0;
        local_4i[3] = 255;
    }
    func_00660CBB(arg2, (S_00660CBB_C *)(int)local_48f);
    local_8 = (S_00428FFC_mC *)D_00CB07D8[arg1->f06].f04;
    func_0067476F((int)local_48f, (S_0067476F_C *)local_8, arg0);
    if (arg3) {
        func_00660965(1, arg0);
        if (D_00C51FE0) {
            func_006607EE(1, arg0);
            func_006668CF(1, arg0);
        }
    } else {
        func_00660965(0, arg0);
    }
    if (arg4) {
        func_006741FD((S_00428FFC_mC *)*(int *)local_4i, (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_8 + 4) + arg1->f2B * 4));
    }
    func_0068B135((S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_8 + 4) + arg1->f2B * 4), arg0);
    if (arg4 > 1) {
        func_00674215((S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_8 + 4) + arg1->f2B * 4));
    }
    if (arg3 && D_00C51FE0) {
        func_00666903(arg0);
    }
}

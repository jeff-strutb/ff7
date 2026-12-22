#include "game.h"

/* @draft 0x00401000 ff7 func_00401000 */
void func_00401000(void)
{
    D_0098E4B8 = 0;
    D_00DAAB72 = 0;
}

/* @draft 0x00401018 ff7 func_00401018 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00401018(void)
{
    int local_104i;
    int local_100a[64];

    func_00401000();
    D_0098E4BC = (P_0098E4BC *)D_0098F9B8;
    D_00DAAB74 = (u8 *)D_0098F458;
    func_004192D0();
    strcpy((char *)(int)local_100a, (char *)D_00991D68);
    strcat((char *)(int)local_100a, "kernel/window.bin");
    func_00414E90((S_00428FFC_mC *)(int)local_100a, 0, 0, (int *)&D_00992A58, (int)func_00401372);
    func_0065F610((int)D_00992A58, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 222);
    D_00992A58 = 0;
    strcpy((char *)(int)local_100a, (char *)D_00991D68);
    strcat((char *)(int)local_100a, "kernel/kernel.bin");
    func_00414E90((S_00428FFC_mC *)(int)local_100a, 0, 0, (int *)&D_00992A58, (int)func_004012DA);
    func_0065F610((int)D_00992A58, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 234);
    D_00992A58 = 0;
    strcpy((char *)(int)local_100a, (char *)D_00991D68);
    strcat((char *)(int)local_100a, "kernel/kernel2.bin");
    local_104i = 1;
    if (local_104i) {
        func_00401228((S_00428FFC_mC *)(int)local_100a);
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00401228 ff7 func_00401228 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00401228(S_00428FFC_mC *arg0)
{
    u8 *local_14i;
    int local_10d;
    int *local_Cf;
    int local_8f;
    int *local_4i;

    local_4i = 0;
    local_Cf = 0;
    func_00414F59(arg0, 0x6c00, (int *)(int)&local_4i, 0);
    local_Cf = local_4i;
    func_004192D0();
    for (local_8f = 0; local_8f < 18; local_8f++) {
        local_14i = 0;
        local_10d = *local_Cf;
        local_Cf++;
        local_14i = func_004192E9(local_10d);
        memcpy((char *)local_14i, (char *)local_Cf, local_10d);
        *(int *)&local_Cf += local_10d;
    }
    func_0065F610((int)local_4i, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 87);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004012DA ff7 func_004012DA */
void func_004012DA(void)
{
    int local_Cb;
    int local_8;
    u16 local_4i;

    func_00419DC0((P_009997D8 *)D_00992A58);
    while (local_4i = func_00419DCD(), local_4i != 0xffff) {
        local_8 = func_00419E1A();
        if (local_4i == 9) {
            local_Cb = func_00419E67(func_004192E9(local_8));
        } else if (D_007B0070[local_4i]) {
            local_Cb = func_00419E67((u8 *)D_007B0070[local_4i]);
        }
    }
}

/* @draft 0x00401372 ff7 func_00401372 */
void func_00401372(void)
{
    u16 local_8a;
    int local_4i;

    D_00992A5C = func_0065F871(0x10000, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 137);
    func_00419DC0((P_009997D8 *)D_00992A58);
    while (local_8a = func_00419DCD(), local_8a != 0xffff) {
        switch (local_8a) {
        case 0:
            local_4i = func_00419E67((u8 *)D_00992A5C);
            break;
        case 1:
            local_4i = func_00419E67((u8 *)D_0098F458);
        }
    }
    func_0065F610((int)D_00992A5C, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 173);
    D_00992A5C = 0;
}

/* @draft 0x00401422 ff7 func_00401422 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00401422(void)
{
    int local_100a[64];

    func_00401000();
    strcpy((char *)(int)local_100a, (char *)D_00991D68);
    strcat((char *)(int)local_100a, "kernel/kernel.bin");
    func_00414E90((S_00428FFC_mC *)(int)local_100a, 0, 0, (int *)&D_00992A58, 0);
    func_00419F01((S_00419F01_8 *)D_00992A58, &D_00DB1374[0].f00, 3);
    func_0065F610((int)D_00992A58, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 319);
    D_00992A58 = 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

#include "game.h"

/* @draft 0x00674800 ff7 func_00674800 */
void func_00674800(int arg0)
{
    D_00DA4158 = arg0;
}

/* @draft 0x0067480D ff7 func_0067480D */
int func_0067480D(void)
{
    return D_00DA4158;
}

/* @draft 0x00674817 ff7 func_00674817 */
S_00428FFC_mC *func_00674817(int arg0, int arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = (S_00428FFC_mC *)fopen(arg0, arg1);
    return local_4i;
}

/* @draft 0x00674835 ff7 func_00674835 */
s16 func_00674835(int arg0)
{
    s16 local_4i;

    if (arg0) {
        local_4i = fclose(arg0);
    }
    return local_4i;
}

/* @draft 0x00674857 ff7 func_00674857 */
void func_00674857(int arg0, int arg1, u16 arg2)
{
    fseek(arg0, arg1, arg2);
}

/* @draft 0x00674875 ff7 func_00674875 */
int func_00674875(int arg0)
{
    return ftell(arg0);
}

/* @draft 0x00674886 ff7 func_00674886 */
int func_00674886(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = func_00674875(arg0);
    func_00674857(arg0, 0, 2);
    local_4i = func_00674875(arg0);
    func_00674857(arg0, local_8a, 0);
    return local_4i;
}

/* @draft 0x006748D3 ff7 func_006748D3 */
int func_006748D3(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fread(arg1, 1, 1, arg0);
    local_8a = local_4i != 1;
    return !local_8a;
}

/* @draft 0x00674909 ff7 func_00674909 */
int func_00674909(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fread(arg1, 1, 2, arg0);
    local_8a = local_4i != 2;
    return !local_8a;
}

/* @draft 0x0067493F ff7 func_0067493F */
int func_0067493F(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fread(arg1, 1, 4, arg0);
    local_8a = local_4i != 4;
    return !local_8a;
}

/* @draft 0x00674975 ff7 func_00674975 */
s16 func_00674975(int arg0, int arg1, u32 arg2)
{
    int local_8a;
    int local_4i;

    if (arg2 < 0) {
        return 0;
    }
    local_4i = fread(arg1, 1, arg2, arg0);
    local_8a = local_4i != arg2;
    return !local_8a;
}

/* @draft 0x006749BA ff7 func_006749BA */
S_00428FFC_mC *func_006749BA(int arg0, int arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = (S_00428FFC_mC *)_open(arg0, arg1);
    return local_4i;
}

/* @draft 0x006749D8 ff7 func_006749D8 */
s16 func_006749D8(S_00428FFC_mC *arg0)
{
    s16 local_4i;

    if ((int)arg0 != -1) {
        local_4i = _close((int)arg0);
    }
    return local_4i;
}

/* @draft 0x006749FA ff7 func_006749FA */
void func_006749FA(S_00428FFC_mC *arg0, int arg1, u16 arg2)
{
    _lseek((int)arg0, arg1, arg2);
}

/* @draft 0x00674A18 ff7 func_00674A18 */
int func_00674A18(S_00428FFC_mC *arg0)
{
    return _tell((int)arg0);
}

/* @draft 0x00674A29 ff7 func_00674A29 */
int func_00674A29(S_00428FFC_mC *arg0)
{
    int local_8a;
    int local_4i;

    local_8a = func_00674A18(arg0);
    func_006749FA(arg0, 0, 2);
    local_4i = func_00674A18(arg0);
    func_006749FA(arg0, local_8a, 0);
    return local_4i;
}

/* @draft 0x00674A76 ff7 func_00674A76 */
int func_00674A76(S_00428FFC_mC *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = _read((int)arg0, arg1, 1);
    local_8a = local_4i != 1;
    return !local_8a;
}

/* @draft 0x00674AAA ff7 func_00674AAA */
int func_00674AAA(S_00428FFC_mC *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = _read((int)arg0, arg1, 2);
    local_8a = local_4i != 2;
    return !local_8a;
}

/* @draft 0x00674ADE ff7 func_00674ADE */
int func_00674ADE(S_00428FFC_mC *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = _read((int)arg0, arg1, 4);
    local_8a = local_4i != 4;
    return !local_8a;
}

/* @draft 0x00674B12 ff7 func_00674B12 */
u16 func_00674B12(S_00428FFC_mC *arg0, int arg1, u32 arg2)
{
    int local_8a;
    int local_4i;

    if (arg2 < 0) {
        return 0;
    }
    local_4i = _read((int)arg0, arg1, arg2);
    local_8a = local_4i != arg2;
    return !local_8a;
}

/* @draft 0x00674B55 ff7 func_00674B55 */
int func_00674B55(int arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    local_4i = fwrite(arg1, 1, arg2, arg0);
    local_8a = local_4i != arg2;
    return !local_8a;
}

/* @draft 0x00674B8F ff7 func_00674B8F */
int func_00674B8F(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fwrite((int)&arg1, 1, 1, arg0);
    local_8a = local_4i != 1;
    return !local_8a;
}

/* @draft 0x00674BC5 ff7 func_00674BC5 */
int func_00674BC5(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fwrite((int)&arg1, 1, 2, arg0);
    local_8a = local_4i != 2;
    return !local_8a;
}

/* @draft 0x00674BFB ff7 func_00674BFB */
int func_00674BFB(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fwrite((int)&arg1, 1, 4, arg0);
    local_8a = local_4i != 4;
    return !local_8a;
}

/* @draft 0x00674C31 ff7 func_00674C31 */
int func_00674C31(char *arg0, int arg1)
{
    int local_Cb;
    int local_8;
    S_00428FFC_mC *local_4i;

    if (arg1 >= 18) {
        return 0;
    }
    local_4i = func_006749BA((int)arg0, 0x8000);
    if ((int)local_4i == -1) {
        return 0;
    }
    D_00DA4040[arg1] = (int)local_4i;
    if (!func_00674D6E(local_4i, arg1)) {
        return 0;
    }
    D_00DA4108[arg1] = (int)func_0065F871(0xe10, "C:\\lib\\src\\file\\is_lib.cpp", 402);
    if (!D_00DA4108[arg1]) {
        return 0;
    }
    for (local_8 = 0; local_8 < 30; local_8++) {
        for (local_Cb = 0; local_Cb < 30; local_Cb++) {
            func_00674AAA(local_4i, D_00DA4108[arg1] + local_8 * 30 * 4 + local_Cb * 4);
            func_00674AAA(local_4i, D_00DA4108[arg1] + local_8 * 30 * 4 + local_Cb * 4 + 2);
        }
    }
    func_00674E9A(local_4i, arg1);
    D_00DA4150++;
    return 1;
}

/* @draft 0x00674D6E ff7 func_00674D6E */
int func_00674D6E(S_00428FFC_mC *arg0, int arg1)
{
    u32 local_1Cl;
    int local_18e;
    u32 local_14a;
    int local_10m[4];

    func_00674AAA(arg0, (int)&local_18e);
    func_00674B12(arg0, (int)local_10m, 10);
    func_00674ADE(arg0, (int)&local_14a);
    D_00D80CE8[arg1].f04 = local_14a;
    D_00D80CE8[arg1].f00 = (int)func_0065F871(local_14a * 24, "C:\\lib\\src\\file\\is_lib.cpp", 460);
    if (!D_00D80CE8[arg1].f00) {
        return 0;
    }
    for (local_1Cl = 0; local_1Cl < local_14a; local_1Cl++) {
        func_00674B12(arg0, D_00D80CE8[arg1].f00 + local_1Cl * 24, 20);
        func_00674ADE(arg0, D_00D80CE8[arg1].f00 + local_1Cl * 24 + 16);
        func_00674A76(arg0, D_00D80CE8[arg1].f00 + local_1Cl * 24 + 20);
        func_00674AAA(arg0, D_00D80CE8[arg1].f00 + local_1Cl * 24 + 22);
    }
    return 1;
}

/* @draft 0x00674E9A ff7 func_00674E9A */
void func_00674E9A(S_00428FFC_mC *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00D80D78[arg1] = 0;
    func_00674AAA(arg0, (int)&D_00D80D78[0] + arg1 * 4);
    for (local_4i = 0; local_4i < D_00D80D78[arg1]; local_4i++) {
        func_00674AAA(arg0, (int)&D_00D80DC0[0].f00 + arg1 * 0x1f40 + local_4i * 8);
        *(int *)((char *)D_00D80DC0 + arg1 * 8000 + local_4i * 8 + 4) = (int)func_0065F871(*(s8 *)((char *)D_00D80DC0 + arg1 * 8000 + local_4i * 8) * 130, "C:\\lib\\src\\file\\is_lib.cpp", 499);
        for (local_8a = 0; local_8a < *(s8 *)((char *)D_00D80DC0 + arg1 * 8000 + local_4i * 8); local_8a++) {
            func_00674B12(arg0, *(int *)((char *)D_00D80DC0 + arg1 * 8000 + local_4i * 8 + 4) + local_8a * 130, 128);
            func_00674AAA(arg0, *(int *)((char *)D_00D80DC0 + arg1 * 8000 + local_4i * 8 + 4) + local_8a * 130 + 128);
        }
    }
}

/* @draft 0x00674FE3 ff7 func_00674FE3 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00674FE3(s8 *arg0)
{
    int local_4i;

    strcpy((char *)&D_00DA4088[0], (char *)arg0);
    local_4i = strlen((char *)&D_00DA4088[0]);
    if (D_00DA4087[local_4i] != 92 && D_00DA4087[local_4i] != 47) {
        D_00DA4088[local_4i] = 47;
        D_00DA4089[local_4i] = 0;
    }
    D_00DA4154 = 1;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00675069 ff7 func_00675069 */
int func_00675069(void)
{
    D_00DA4154 = 0;
    return 1;
}

/* @draft 0x0067507D ff7 func_0067507D */
s8 func_0067507D(int arg0)
{
    s8 local_4i;

    local_4i = tolower(*(s8 *)&arg0);
    if (local_4i >= 97 && local_4i <= 122) {
        return local_4i;
    }
    if (local_4i >= 48 && local_4i <= 57) {
        return local_4i + 49;
    }
    if (local_4i == 95) {
        return 107;
    }
    if (local_4i == 45) {
        return 108;
    }
    if (local_4i == 46) {
        return local_4i;
    }
    return local_4i;
}

/* WHAT IT DOES: Finds a file in one of the opened archives and gives the place of its data.
 * HOW: Splits the path. The first two letters of the file name pick a row of the lookup table,
 * which says where in the list of contents to look and how many entries to compare. An entry
 * with no directory number is taken at once. Otherwise the directory of the path, or the
 * current one if the path has none, is compared with the list of directories that share this
 * file name.
 * Entry: path of the file, number of the archive (0 to 17).
 * Exit: returns the offset from the list of contents, or 0 if the file is not there. */
/* @implements 0x006750F2 ff7 func_006750F2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_006750F2(char *arg0, int arg1)
{
    int local_5B0o[32];
    int local_530c;
    int local_52Cg;
    s8 local_528a[256];
    int local_428c[64];
    int local_328e[64];
    int local_228g;
    int local_224d;
    int local_220f;
    u8 local_21Cf[256];
    int local_11Ch[1];
    u8 local_118a[256];
    int local_18o;
    u8 local_14[16];
    int local_4i;

    if (arg1 >= 18) {
        return 0;
    }
    _splitpath((int)arg0, (int)&local_530c, (int)local_528a, (int)local_428c, (int)local_328e);
    if (D_00DA4154) {
        strcpy((char *)(int)local_5B0o, (char *)(int)local_528a);
        strcpy((char *)(int)local_528a, (char *)&D_00DA4088[0]);
        strcat((char *)(int)local_528a, (char *)(int)local_5B0o);
    }
    strcpy((char *)(int)local_14, (char *)(int)local_428c);
    strcat((char *)(int)local_14, (char *)(int)local_328e);
    local_14[strlen((char *)(int)local_14)] = 0;
    local_11Ch[0] = ((s8 (*)(u8))func_0067507D)(local_14[0]) - 97;
    if (*(s8 *)((char *)local_14 + 1) == 46) {
        local_220f = 0;
    } else {
        local_220f = ((s8 (*)(u8))func_0067507D)(local_14[1]) - 96;
    }
    local_228g = *(u16 *)((char *)D_00DA4108[arg1] + (local_11Ch[0] * 30) * 4 + local_220f * 4);
    if (local_228g <= 0) {
        return 0;
    }
    local_228g--;
    local_4i = *(u16 *)((char *)D_00DA4108[arg1] + (local_11Ch[0] * 30) * 4 + local_220f * 4 + 2);
    for (local_11Ch[0] = local_228g; local_11Ch[0] < local_228g + local_4i; local_11Ch[0]++) {
        if (!_strcmpi((int)local_14, D_00D80CE8[arg1].f00 + local_11Ch[0] * 24)) {
            if (!*(u16 *)((char *)D_00D80CE8[arg1].f00 + local_11Ch[0] * 24 + 22)) {
                return (S_00428FFC_mC *)*(int *)((char *)D_00D80CE8[arg1].f00 + local_11Ch[0] * 24 + 16);
            }
            local_52Cg = *(u16 *)((char *)D_00D80CE8[arg1].f00 + local_11Ch[0] * 24 + 22) - 1;
            if (!local_528a[0]) {
                GetCurrentDirectoryA(256, (int)local_21Cf);
                local_21Cf[strlen((char *)(int)local_21Cf)] = 47;
                _splitpath((int)local_21Cf, (int)&local_530c, (int)local_528a, (int)local_428c, (int)local_328e);
            }
            if (local_528a[0] == 92 || local_528a[0] == 47) {
                strncpy((int)local_118a, (int)(char *)((char *)local_528a + 1), strlen((char *)(int)local_528a) - 1);
                *(u8 *)((char *)local_11Ch + strlen((char *)(int)local_528a) + 3) = 0;
            } else {
                strcpy((char *)(int)local_118a, (char *)(int)local_528a);
            }
            local_224d = strlen((char *)(int)local_118a);
            if (*(s8 *)((char *)local_11Ch + local_224d + 3) == 92 || *(s8 *)((char *)local_11Ch + local_224d + 3) == 47) {
                *(u8 *)((char *)local_11Ch + local_224d + 3) = 0;
                local_224d--;
            } else {
                local_118a[local_224d] = 0;
            }
            for (local_220f = 0; local_220f < *(s8 *)((char *)D_00D80DC0 + arg1 * 8000 + local_52Cg * 8); local_220f++) {
                strncpy((int)local_21Cf, *(int *)((char *)D_00D80DC0 + arg1 * 8000 + local_52Cg * 8 + 4) + local_220f * 130, strlen((char *)(*(int *)((char *)D_00D80DC0 + arg1 * 8000 + local_52Cg * 8 + 4) + local_220f * 130)));
                local_21Cf[strlen((char *)(*(int *)((char *)D_00D80DC0 + arg1 * 8000 + local_52Cg * 8 + 4) + local_220f * 130))] = 0;
                if (!_strcmpi((int)local_118a, (int)local_21Cf)) {
                    local_18o = *(u16 *)((char *)*(int *)((char *)D_00D80DC0 + arg1 * 8000 + local_52Cg * 8 + 4) + local_220f * 130 + 128);
                    return (S_00428FFC_mC *)*(int *)((char *)D_00D80CE8[arg1].f00 + local_18o * 24 + 16);
                }
            }
        }
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067563D ff7 func_0067563D */
int func_0067563D(int arg0)
{
    if (arg0 >= 18) {
        return 0;
    }
    if (D_00DA4040[arg0] != -1) {
        func_006749D8((S_00428FFC_mC *)D_00DA4040[arg0]);
        D_00DA4040[arg0] = 0;
    }
    if (D_00D80CE8[arg0].f00) {
        func_0065F610(D_00D80CE8[arg0].f00, "C:\\lib\\src\\file\\is_lib.cpp", 727);
        D_00D80CE8[arg0].f00 = 0;
    }
    if (D_00DA4108[arg0]) {
        func_0065F610(D_00DA4108[arg0], "C:\\lib\\src\\file\\is_lib.cpp", 732);
        D_00DA4108[arg0] = 0;
    }
    func_006756FE(arg0);
    return 1;
}

/* @draft 0x006756FE ff7 func_006756FE */
void func_006756FE(int arg0)
{
    int local_4i;

    if (arg0 >= 18) {
    } else {
        for (local_4i = 0; local_4i < D_00D80D78[arg0]; local_4i++) {
            if (*(int *)((char *)D_00D80DC0 + arg0 * 8000 + local_4i * 8 + 4)) {
                func_0065F610(*(int *)((char *)D_00D80DC0 + arg0 * 8000 + local_4i * 8 + 4), "C:\\lib\\src\\file\\is_lib.cpp", 563);
                *(int *)((char *)D_00D80DC0 + arg0 * 8000 + local_4i * 8 + 4) = 0;
            }
        }
    }
}

/* @draft 0x00675784 ff7 func_00675784 */
int func_00675784(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 18; local_4i++) {
        if (D_00DA4040[local_4i] != -1) {
            func_006749D8((S_00428FFC_mC *)D_00DA4040[local_4i]);
            D_00DA4040[local_4i] = 0;
        }
        if (D_00D80CE8[local_4i].f00) {
            func_0065F610(D_00D80CE8[local_4i].f00, "C:\\lib\\src\\file\\is_lib.cpp", 762);
            D_00D80CE8[local_4i].f00 = 0;
        }
        if (D_00DA4108[local_4i]) {
            func_0065F610(D_00DA4108[local_4i], "C:\\lib\\src\\file\\is_lib.cpp", 767);
            D_00DA4108[local_4i] = 0;
        }
    }
    func_00675892();
    return 1;
}

/* @draft 0x00675892 ff7 func_00675892 */
void func_00675892(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 18; local_4i++) {
        for (local_8a = 0; local_8a < D_00D80D78[local_4i]; local_8a++) {
            if (*(int *)((char *)D_00D80DC0 + local_4i * 8000 + local_8a * 8 + 4)) {
                func_0065F610(*(int *)((char *)D_00D80DC0 + local_4i * 8000 + local_8a * 8 + 4), "C:\\lib\\src\\file\\is_lib.cpp", 548);
                *(int *)((char *)D_00D80DC0 + local_4i * 8000 + local_8a * 8 + 4) = 0;
            }
        }
    }
}

/* @draft 0x0067592F ff7 func_0067592F */
S_00428FFC_mC *func_0067592F(int arg0)
{
    if (arg0 >= 18) {
        return 0;
    }
    return (S_00428FFC_mC *)D_00DA4040[arg0];
}

/* @draft 0x00675948 ff7 func_00675948 */
int func_00675948(S_00428FFC_mC *arg0, int arg1)
{
    int unused_4m;

    if (arg1 >= 18) {
        return 0;
    }
    if (!D_00DA4040[arg1]) {
        return 0;
    }
    func_006749FA((S_00428FFC_mC *)D_00DA4040[arg1], 0, 0);
    func_006749FA((S_00428FFC_mC *)D_00DA4040[arg1], (int)arg0, 1);
    if (func_00674A18((S_00428FFC_mC *)D_00DA4040[arg1]) != (int)arg0) {
        func_006749FA((S_00428FFC_mC *)D_00DA4040[arg1], (int)arg0, 0);
        func_00674A18((S_00428FFC_mC *)D_00DA4040[arg1]);
    }
    return 1;
}

/* @draft 0x006759E7 ff7 func_006759E7 */
int func_006759E7(int arg0, int arg1)
{
    func_006749FA((S_00428FFC_mC *)D_00DA4040[arg1], arg0, 1);
    return 1;
}

/* @draft 0x00675A0A ff7 func_00675A0A */
int func_00675A0A(S_00428FFC_mC *arg0, int arg1)
{
    int local_4i;

    local_4i = 0;
    if (func_00675948(arg0, arg1)) {
        func_006749FA((S_00428FFC_mC *)D_00DA4040[arg1], 20, 1);
        func_00674ADE((S_00428FFC_mC *)D_00DA4040[arg1], (int)&local_4i);
    }
    return local_4i;
}

/* @draft 0x00675A5E ff7 func_00675A5E */
int func_00675A5E(S_00428FFC_mC *arg0, int arg1, int arg2, int arg3)
{
    if (!arg2) {
        return 0;
    }
    if (func_00675948(arg0, arg1) && (func_006749FA((S_00428FFC_mC *)D_00DA4040[arg1], 24, 1), !func_00674B12((S_00428FFC_mC *)D_00DA4040[arg1], arg2, arg3))) {
        return 0;
    }
    return 1;
}

/* @draft 0x00675AC5 ff7 func_00675AC5 */
int func_00675AC5(int arg0, int arg1, int arg2)
{
    if (!arg1) {
        return 0;
    }
    if (!func_00674B12((S_00428FFC_mC *)D_00DA4040[arg0], arg1, arg2)) {
        return 0;
    }
    return 1;
}

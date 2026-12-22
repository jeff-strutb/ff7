#include "game.h"

/* @draft 0x0065F590 ff7 func_0065F590 */
void func_0065F590(int arg0)
{
    if (arg0) {
        func_00699831((S_00698356_m4 *)(arg0 + 4));
        free(arg0);
    }
}

/* @draft 0x0065F5B6 ff7 func_0065F5B6 */
S_00428FFC_mC *func_0065F5B6(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 8, "C:\\lib\\src\\mem\\mem.cpp", 40);
    if (local_4i) {
        local_4i->f00 = 1e-45f;
    }
    return local_4i;
}

/* @draft 0x0065F5E6 ff7 func_0065F5E6 */
void func_0065F5E6(int arg0, int *arg1)
{
    if (arg1) {
        *arg1 = arg0;
    }
}

/* @draft 0x0065F5F9 ff7 func_0065F5F9 */
void func_0065F5F9(int arg0)
{
    if (arg0) {
        free(arg0);
    }
}

/* @draft 0x0065F610 ff7 func_0065F610 */
void func_0065F610(int arg0, char *arg1, int arg2)
{
    int local_E8b;
    u8 *local_E4p;
    u8 *local_E0n;
    u8 *local_DCo;
    S_0065F610_mD8 *local_D8i;
    S_00699940_m8 *local_D4g;
    int local_D0f;
    S_00699940_C *local_CCg;
    int local_C8d[50];

    if (arg0) {
        if (D_00900818 && D_00900818->f00) {
            if (D_00900818->f04) {
                local_D0f = 0;
                local_CCg = D_00900818->f04;
                local_D4g = local_CCg->f0C;
                while (local_D4g) {
                    local_D8i = local_D4g->f04;
                    if (local_D8i->f10 == arg0) {
                        local_E4p = local_D8i->f14;
                        local_E0n = local_E4p;
                        local_DCo = (u8 *)((int)local_E4p + local_D8i->f00 * local_D8i->f04 + 16);
                        for (local_E8b = 0; local_E8b < 16; local_E8b++) {
                            if (local_E0n[local_E8b] != local_E8b + 77) {
                                sprintf((int)local_C8d, (int)"MEMORY ERROR: MEMORY HEADER CORRUPTED %d %d :MEMORY POINTER %p IN FILE %s LINE %d \n", local_E8b, local_E0n[local_E8b], arg0, (int)arg1, arg2);
                                func_006648F0((char *)(int)local_C8d);
                                break;
                            }
                            if (local_DCo[local_E8b] != local_E8b + 77) {
                                sprintf((int)local_C8d, (int)"MEMORY ERROR: MEMORY FOOTER CORRUPTED %d %d :MEMORY POINTER %p IN FILE %s LINE %d \n", local_E8b, local_DCo[local_E8b], arg0, (int)arg1, arg2);
                                func_006648F0((char *)(int)local_C8d);
                                break;
                            }
                        }
                        free((int)local_D8i->f14);
                        func_00699940(local_D4g->f04, D_00900818->f04);
                        local_D0f = 1;
                        break;
                    }
                    local_D4g = local_D4g->f00;
                }
                if (!local_D0f) {
                    sprintf((int)local_C8d, (int)"MEMORY ERROR: TRIED TO FREE UNALLOCATED MEMORY POINTER %p IN FILE %s LINE %d \n", arg0, (int)arg1, arg2);
                    func_006648F0((char *)(int)local_C8d);
                }
            }
        } else {
            free(arg0);
        }
    }
}

/* @draft 0x0065F871 ff7 func_0065F871 */
S_005F42BB_m4 *func_0065F871(int arg0, char *arg1, int arg2)
{
    int local_1Ck;
    u8 *local_18f;
    u8 *local_14d;
    S_00428FFC_mC *local_10c;
    S_00428FFC_mC *local_Ch;
    S_00428FFC_mC *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_00900818 && D_00900818->f00) {
        local_4i = (S_00428FFC_mC *)malloc(arg0 + 32);
        if (local_4i) {
            if (!D_00900818->f04) {
                D_00900818->f04 = func_00699774((int)func_0065F5F9);
            }
            local_8g = (S_00428FFC_mC *)malloc(24);
            local_10c = local_8g;
            if (local_10c) {
                local_Ch = local_4i;
                local_10c->f00 = 1e-45f;
                *(int *)((char *)local_10c + 4) = arg0;
                *(int *)((char *)local_10c + 8) = arg2;
                *(int *)((char *)local_10c + 12) = (int)arg1;
                *(int *)((char *)local_10c + 16) = (int)local_Ch + 16;
                *(int *)((char *)local_10c + 20) = (int)local_4i;
                local_18f = (u8 *)local_Ch;
                local_14d = (u8 *)((int)local_Ch + *(int *)local_10c * *(int *)((char *)local_10c + 4) + 16);
                for (local_1Ck = 0; local_1Ck < 16; local_1Ck++) {
                    local_18f[local_1Ck] = local_1Ck + 77;
                    local_14d[local_1Ck] = local_1Ck + 77;
                }
                local_4i = (S_00428FFC_mC *)*(int *)((char *)local_10c + 16);
                func_006998CF((int)local_8g, (S_00428FFC_mC *)D_00900818->f04);
            }
        } else {
            func_0065F9E9(1, arg0, (S_00428FFC_mC *)arg1, arg2);
        }
    } else {
        local_4i = (S_00428FFC_mC *)malloc(arg0);
        if (!local_4i) {
            func_0065F9E9(1, arg0, (S_00428FFC_mC *)arg1, arg2);
        }
    }
    return (S_005F42BB_m4 *)local_4i;
}

/* @draft 0x0065F9E9 ff7 func_0065F9E9 */
void func_0065F9E9(int arg0, int arg1, S_00428FFC_mC *arg2, int arg3)
{
    int local_C8d[50];

    sprintf((int)local_C8d, (int)"MEMORY ERROR: COULD NOT ALLOCATE MEMORY IN FILE %s LINE %d SIZE %d * %d \n", (int)arg2, arg3, arg0, arg1);
    func_006648F0((char *)(int)local_C8d);
}

/* @draft 0x0065FA29 ff7 func_0065FA29 */
S_00428FFC_mC *func_0065FA29(int arg0, int arg1, char *arg2, int arg3)
{
    int local_20k;
    u8 *local_1Cl;
    u8 *local_18g;
    S_00428FFC_mC *local_14e;
    S_00428FFC_mC *local_10c;
    S_00428FFC_mC *local_Ch;
    int local_8g;
    S_00428FFC_mC *local_4i;

    if (D_00900818 && D_00900818->f00) {
        local_8g = arg0 * arg1 + 32;
        local_4i = (S_00428FFC_mC *)malloc(local_8g);
        if (local_4i) {
            func_0065FBC2(local_8g, (int)local_4i);
            if (!D_00900818->f04) {
                D_00900818->f04 = func_00699774((int)func_0065F5F9);
            }
            local_Ch = (S_00428FFC_mC *)malloc(24);
            local_14e = local_Ch;
            if (local_14e) {
                local_10c = local_4i;
                *(int *)local_14e = arg0;
                *(int *)((char *)local_14e + 4) = arg1;
                *(int *)((char *)local_14e + 8) = arg3;
                *(int *)((char *)local_14e + 12) = (int)arg2;
                *(int *)((char *)local_14e + 16) = (int)local_10c + 16;
                *(int *)((char *)local_14e + 20) = (int)local_4i;
                local_1Cl = (u8 *)local_10c;
                local_18g = (u8 *)((int)local_10c + *(int *)local_14e * *(int *)((char *)local_14e + 4) + 16);
                for (local_20k = 0; local_20k < 16; local_20k++) {
                    local_1Cl[local_20k] = local_20k + 77;
                    local_18g[local_20k] = local_20k + 77;
                }
                local_4i = (S_00428FFC_mC *)*(int *)((char *)local_14e + 16);
                func_006998CF((int)local_Ch, (S_00428FFC_mC *)D_00900818->f04);
            }
        } else {
            func_0065F9E9(arg0, arg1, (S_00428FFC_mC *)arg2, arg3);
        }
    } else {
        local_4i = (S_00428FFC_mC *)calloc(arg0, arg1);
        if (!local_4i) {
            func_0065F9E9(arg0, arg1, (S_00428FFC_mC *)arg2, arg3);
        }
    }
    return local_4i;
}

/* @draft 0x0065FBC2 ff7 func_0065FBC2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0065FBC2(int arg0, int arg1)
{
    memset((char *)arg1, 0, arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065FBDF ff7 func_0065FBDF */
void func_0065FBDF(S_0065FCF6_8 *arg0)
{
    int local_CCp[50];
    int local_4i;

    local_4i = 0;
    if (arg0 && (arg0->f00 && arg0->f04)) {
        func_006648F0("HEAP START \n");
        func_00699A61((int)func_0065FC63, (int)&local_4i, arg0->f04);
        sprintf((int)local_CCp, (int)"  HEAP USAGE %d \n", local_4i);
        func_006648F0((char *)(int)local_CCp);
        func_006648F0("HEAP END \n");
    }
}

/* @draft 0x0065FC63 ff7 func_0065FC63 */
int func_0065FC63(S_0065FC63_mCC *arg0, int *arg1)
{
    S_0065FC63_mCC *local_CCp;
    int local_C8d[50];

    if (arg0) {
        local_CCp = arg0;
        sprintf((int)local_C8d, (int)"  MEMORY BLOCK: FILE %s LINE %d PTR 0x%p SIZE %d * %d \n", local_CCp->f0C, local_CCp->f08, local_CCp->f10, local_CCp->f00, local_CCp->f04);
        *arg1 += local_CCp->f00 * local_CCp->f04;
        func_006648F0((char *)(int)local_C8d);
    }
    return 1;
}

/* @draft 0x0065FCF6 ff7 func_0065FCF6 */
void func_0065FCF6(S_0065FCF6_8 *arg0)
{
    int local_CCp[50];
    int local_4i;

    local_4i = 0;
    if (arg0 && (arg0->f00 && arg0->f04)) {
        func_00699A61((int)func_0065FD60, (int)&local_4i, arg0->f04);
        sprintf((int)local_CCp, (int)"  HEAP USAGE %d \n", local_4i);
        func_006648F0((char *)(int)local_CCp);
    }
}

/* @draft 0x0065FD60 ff7 func_0065FD60 */
int func_0065FD60(S_0065FD60_m4 *arg0, int *arg1)
{
    S_0065FD60_m4 *local_4i;

    if (arg0) {
        local_4i = arg0;
        *arg1 += local_4i->f00 * local_4i->f04;
    }
    return 1;
}

/* @draft 0x0065FD91 ff7 func_0065FD91 */
void func_0065FD91(int arg0)
{
    if (D_00900818) {
        D_00900818->f00 = arg0;
    }
}

/* @draft 0x0065FDA9 ff7 func_0065FDA9 */
void func_0065FDA9(void)
{
    func_0065FBDF(D_00900818);
}

/* @draft 0x0065FDBC ff7 func_0065FDBC */
void func_0065FDBC(void)
{
    func_0065FCF6(D_00900818);
}

/* @draft 0x0065FDCF ff7 func_0065FDCF */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_0065FDCF(int arg0, int arg1)
{
    S_005F42BB_m4 *local_4i;

    local_4i = func_0065F871(arg0, "C:\\lib\\src\\mem\\mem.cpp", 394);
    if (local_4i) {
        memcpy((char *)local_4i, (char *)arg1, arg0);
    }
    return (S_00428FFC_mC *)local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065FE14 ff7 func_0065FE14 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_0065FE14(s8 *arg0)
{
    return func_0065FDCF(strlen((char *)arg0) + 1, (int)arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065FE34 ff7 func_0065FE34 */
int func_0065FE34(void)
{
    return 0;
}

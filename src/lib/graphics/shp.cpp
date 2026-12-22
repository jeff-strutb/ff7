#include "game.h"

/* @draft 0x0069E3F0 ff7 func_0069E3F0 */
void func_0069E3F0(S_0069E45C_m10 *arg0)
{
    if (arg0) {
        func_0065F610((int)arg0->f04, "C:\\lib\\src\\graphics\\shp.cpp", 15);
        func_0065F610((int)arg0->f08, "C:\\lib\\src\\graphics\\shp.cpp", 16);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\shp.cpp", 17);
    }
}

/* @draft 0x0069E43A ff7 func_0069E43A */
void func_0069E43A(int *arg0)
{
    if (arg0) {
        func_0069E3F0((S_0069E45C_m10 *)*arg0);
        *arg0 = 0;
    }
}

/* @draft 0x0069E45C ff7 func_0069E45C */
S_0069E45C_m10 *func_0069E45C(S_00428FFC_mC *arg0, S_0069E45C_C *arg1)
{
    int local_1A4d[50];
    int local_DCp;
    int local_D8k[50];
    S_0069E45C_m10 *local_10c;
    int local_Ch;
    int local_8g;
    S_005F42BB_m4 *local_4i;

    local_Ch = 1;
    local_10c = (S_0069E45C_m10 *)func_0065FA29(1, 12, "C:\\lib\\src\\graphics\\shp.cpp", 38);
    if (local_10c) {
        if (arg1 && arg1->f24) {
            func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), arg1->f24, (u8 *)(int)local_D8k);
        }
        local_10c->f08 = func_0067DF89((int *)(int)&local_8g, (char *)arg0);
        if (local_10c->f08) {
            local_4i = local_10c->f08;
            local_10c->f00 = (S_0069E45C_m10_0 *)local_4i;
            *(int *)&local_4i += 8;
            if (local_10c->f00->f00 == 35 && (local_10c->f00->f01 == 16 || local_10c->f00->f01 == 32)) {
                local_10c->f04 = (S_0069E45C_m10_4 *)func_0065FA29(local_10c->f00->f04, 8, "C:\\lib\\src\\graphics\\shp.cpp", 58);
                if (local_10c->f04) {
                    for (local_DCp = 0; local_DCp < local_10c->f00->f04; local_DCp++) {
                        local_10c->f04[local_DCp].f00 = local_4i;
                        *(int *)&local_4i += 4;
                        local_10c->f04[local_DCp].f04 = local_4i;
                        *(int *)&local_4i += *(u16 *)((char *)local_10c->f04[local_DCp].f00 + 2) * 20;
                        local_Ch = 0;
                    }
                }
            } else {
                sprintf((int)local_1A4d, (int)"SHP ERROR: INCORRECT FILE TYPE OR VERSION %s \n", (int)arg0);
                func_006648F0((char *)(int)local_1A4d);
            }
        }
        if (arg1 && arg1->f24) {
            func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)(int)local_D8k, 0);
        }
    }
    if (local_Ch) {
        func_0069E3F0(local_10c);
        local_10c = 0;
    }
    return local_10c;
}

/* @draft 0x0069E64E ff7 func_0069E64E */
int func_0069E64E(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_1A0d;
    int local_19C[50];
    int local_D4l[50];
    int local_Cg;
    int local_8g;
    u8 *local_4i;

    local_8g = 0;
    local_4i = func_006AC9FE((int)func_006AC971, (int *)(int)&local_Cg, arg0);
    if (local_4i) {
        func_0067E201(arg0, (s8 *)(int)local_19C);
        sprintf((int)local_D4l, (int)D_0090877C, (int)local_19C, (int)D_009086BC);
        local_1A0d = func_0067DB47(3, (S_00428FFC_mC *)(int)local_D4l);
        if (local_1A0d) {
            if (func_0067DC95(local_Cg, (int)local_4i, (S_0067DC95_10 *)local_1A0d)) {
                local_8g = 1;
            }
            func_0067D601(local_1A0d);
        }
        func_0065F610((int)local_4i, "C:\\lib\\src\\graphics\\shp.cpp", 144);
    }
    return local_8g;
}

/* @draft 0x0069E721 ff7 func_0069E721 */
void func_0069E721(int *arg0)
{
    if (arg0) {
        func_0065F610(arg0[2], "C:\\lib\\src\\graphics\\shp.cpp", 155);
        func_0065F610(arg0[1], "C:\\lib\\src\\graphics\\shp.cpp", 156);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\shp.cpp", 157);
    }
}

/* @draft 0x0069E774 ff7 func_0069E774 */
void func_0069E774(int *arg0)
{
    if (arg0) {
        func_0069E721((int *)*arg0);
        *arg0 = 0;
    }
}

/* @draft 0x0069E796 ff7 func_0069E796 */
S_00428FFC_mC *func_0069E796(S_00428FFC_mC *arg0, S_00673C7E_8 *arg1)
{
    int local_34Co;
    int local_348;
    int local_344j;
    int local_340g;
    int local_33Ck;
    S_0069E796_m338 *local_338;
    int local_334f;
    int local_330c[50];
    int local_268d;
    int local_264a[50];
    int local_19Cf;
    int *local_198o;
    S_00428FFC_mC *local_194a;
    int local_190n[50];
    int local_C8d[50];

    local_268d = 1;
    local_198o = (int *)func_0065FA29(1, 48, "C:\\lib\\src\\graphics\\shp.cpp", 182);
    if (local_198o) {
        if (arg1 && arg1->f24) {
            func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)arg1->f24, (u8 *)(int)local_330c);
        }
        if (arg1->f08) {
            func_0069E64E(arg0);
        }
        func_0067E201(arg0, (s8 *)(int)local_264a);
        sprintf((int)local_C8d, (int)D_00908810, (int)local_264a, (int)D_009086BC);
        local_198o[2] = (int)func_0067DF6E((S_0067D642_8 *)((int)arg1 + 64), (int *)(int)&local_19Cf, (S_00428FFC_mC *)(int)local_C8d);
        if (local_198o[2]) {
            local_334f = 0;
            local_194a = (S_00428FFC_mC *)local_198o[2];
            *local_198o = (int)local_194a;
            *(int *)&local_194a += 8;
            if (*(u8 *)*local_198o == 35 && (*(u8 *)((char *)*local_198o + 1) == 16 || *(u8 *)((char *)*local_198o + 1) == 32)) {
                local_198o[1] = (int)func_0065FA29(*(int *)((char *)*local_198o + 4), 8, "C:\\lib\\src\\graphics\\shp.cpp", 217);
                if (local_198o[1]) {
                    for (local_340g = 0; local_340g < *(int *)((char *)*local_198o + 4); local_340g++) {
                        *(int *)((char *)local_198o[1] + local_340g * 8) = (int)local_194a;
                        *(int *)&local_194a += 4;
                        local_33Ck = *(u16 *)((char *)*(int *)((char *)local_198o[1] + local_340g * 8) + 2);
                        *(int *)((char *)local_198o[1] + local_340g * 8 + 4) = (int)local_194a;
                        local_338 = (S_0069E796_m338 *)*(int *)((char *)local_198o[1] + local_340g * 8 + 4);
                        for (local_344j = 0; local_344j < local_33Ck; local_344j++) {
                            if (!local_334f) {
                                local_198o[local_334f + 4] = local_338->f0C;
                                local_334f++;
                            } else {
                                local_34Co = 0;
                                for (local_348 = 0; local_348 < local_334f; local_348++) {
                                    if (local_198o[local_348 + 4] == local_338->f0C) {
                                        local_34Co = 1;
                                        break;
                                    }
                                }
                                if (local_34Co) {
                                } else if (local_334f >= 4) {
                                    sprintf((int)local_190n, (int)"SPT ERROR: FILE %s, MAXIMUM TEXTURE PAGES EXCEEDED \n", (int)arg0);
                                    func_006648F0((char *)(int)local_190n);
                                } else {
                                    local_198o[local_334f + 4] = local_338->f0C;
                                    local_334f++;
                                }
                            }
                            *(int *)&local_338 += 20;
                        }
                        *(int *)&local_194a += local_33Ck * 20;
                        local_268d = 0;
                    }
                }
            } else {
                sprintf((int)local_190n, (int)"SPT ERROR: FILE %s, INCORRECT FILE TYPE OR VERSION \n", (int)arg0);
                func_006648F0((char *)(int)local_190n);
            }
            local_198o[3] = local_334f;
        }
        if (arg1 && arg1->f24) {
            func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)(int)local_330c, 0);
        }
    }
    if (local_268d) {
        func_0069E721(local_198o);
        local_198o = 0;
    }
    return (S_00428FFC_mC *)local_198o;
}

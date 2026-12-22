#include "game.h"

/* @draft 0x0069B5E0 ff7 func_0069B5E0 */
void func_0069B5E0(int *arg0, S_0069C7D9_18 *arg1)
{
    int local_4i[1];

    if (arg1 && arg1->f08 & 0x400) {
        local_4i[0] = *arg0;
        *(u8 *)((char *)local_4i + 3) = arg1->f5C;
        *arg0 = local_4i[0];
    }
}

/* @draft 0x0069B617 ff7 func_0069B617 */
void func_0069B617(S_00428FFC_mC *arg0)
{
    int local_4i;

    if (arg0) {
        func_0065F610((int)arg0->f58, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4bf);
        func_0066FAA0((S_00428FFC_mC *)*(int *)((char *)arg0 + 16), arg0->f5C);
        func_0065F610((int)arg0->f3C, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4c3);
        if (arg0->f50) {
            for (local_4i = 0; local_4i < *(int *)((char *)arg0 + 16); local_4i++) {
                func_0069EE08((int *)arg0->f50[local_4i]);
            }
            func_0065F610((int)arg0->f50, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4cc);
        }
        if (arg0->f48) {
            for (local_4i = 0; local_4i < *(int *)((char *)arg0 + 16); local_4i++) {
                if (*(int *)((char *)arg0->f48 + local_4i * 4)) {
                    ((Com2_0 *)*(int *)((char *)arg0->f48 + local_4i * 4))->m2();
                    *(int *)((char *)arg0->f48 + local_4i * 4) = 0;
                }
            }
            func_0065F610((int)arg0->f48, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4da);
        }
        if (arg0->f4C) {
            for (local_4i = 0; local_4i < *(int *)((char *)arg0 + 16); local_4i++) {
                if (*(int *)((char *)arg0->f4C + local_4i * 4)) {
                    ((Com2_0 *)*(int *)((char *)arg0->f4C + local_4i * 4))->m2();
                    *(int *)((char *)arg0->f4C + local_4i * 4) = 0;
                }
            }
            func_0065F610((int)arg0->f4C, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4e8);
        }
        func_0065F610(arg0->fAC, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4eb);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4ed);
    }
}

/* @draft 0x0069B7F5 ff7 func_0069B7F5 */
S_00428FFC_mC *func_0069B7F5(void)
{
    S_0069B7F5_m4 *local_4i;

    local_4i = (S_0069B7F5_m4 *)func_0065FA29(1, 176, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4f5);
    if (local_4i) {
        local_4i->f00 = 1;
        local_4i->f04 = 1;
        local_4i->f2C = 1;
    }
    return (S_00428FFC_mC *)local_4i;
}

/* @draft 0x0069B83F ff7 func_0069B83F */
int func_0069B83F(S_0069B83F_8 *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0) {
        arg0->f48 = func_0065FA29(arg0->f10, 4, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x508);
        arg0->f4C = func_0065FA29(arg0->f10, 4, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x509);
        if (arg0->f48 && arg0->f4C) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x0069B8B2 ff7 func_0069B8B2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0069B8B2(int arg0, S_0069BCD0_C *arg1, S_0069C7D9_18 *arg2, S_0069C296_10 *arg3, S_0069C296_14 *arg4, S_0069C296_18 *arg5, S_0040AA70_m8 *arg6)
{
    int local_164l;
    int local_160n;
    int local_15Ca;
    int local_158j;
    int local_154l;
    int local_150l;
    int unused_14Cp[6];
    S_0069B8B2_m10C *local_134j;
    int local_130j[7];
    int local_114h;
    int local_110i;
    S_0069B8B2_m10C *local_10Cl;
    int local_108f;
    int local_104f;
    int local_100g;
    int local_FCj;
    int local_F8g;
    int local_F4h;
    int local_F0e;
    int local_ECh;
    int local_E8f;
    int local_E4c[50];
    int local_1Co[5];
    int local_8i;
    int local_4i;

    local_8i = 0;
    local_10Cl = (S_0069B8B2_m10C *)(int)local_1Co;
    local_4i = func_0066668C(arg6);
    func_006666B0(0, arg6);
    func_0069BCBD((int)local_130j);
    func_0069BCBD((int)&local_108f);
    local_8i = 0;
    if (arg5 && func_0069BCD0(0, arg1, arg2, arg3, arg4, (S_0069BCD0_1C *)(int)local_130j, arg5)) {
        memset((char *)local_10Cl, 0, 20);
        local_10Cl->f00 = 20;
        local_10Cl->f04 = 1;
        local_10Cl->f0C = local_130j[0];
        sprintf((int)local_E4c, (int)"EXECUTE BUFFER COMPILE SIZE %d. \n", local_130j[0]);
        func_006648F0((char *)(int)local_E4c);
        sprintf((int)local_E4c, (int)"RENDER STATES %d. \n", local_114h);
        func_006648F0((char *)(int)local_E4c);
        sprintf((int)local_E4c, (int)"LIGHT STATES  %d. \n", local_110i);
        func_006648F0((char *)(int)local_E4c);
        if (func_006646C9(((Com6_3 *)arg6->f2C4)->m6((int)local_10Cl, (int)arg5->f4C + arg0 * 4, 0), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x53e)) {
            sprintf((int)local_E4c, (int)"EXECUTE BUFFER OBJECT %p \n", arg5->f4C[arg0]);
            func_006648F0((char *)(int)local_E4c);
            local_134j = local_10Cl;
            if (func_006646C9(((Com4_1 *)arg5->f4C[arg0])->m4((int)local_134j), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x557)) {
                sprintf((int)local_E4c, (int)"EXECUTE BUFFER POINTER %p  SIZE %d. \n", local_134j->f10, local_134j->f0C);
                func_006648F0((char *)(int)local_E4c);
                if (local_134j->f10) {
                    local_108f = local_130j[0];
                    local_104f = local_134j->f10;
                    local_E8f = local_110i;
                    local_ECh = local_114h;
                    if (func_0069BCD0(1, arg1, arg2, arg3, arg4, (S_0069BCD0_1C *)(int)&local_108f, arg5)) {
                        func_006648F0("AFTER DATA COMPILE \n");
                        if (func_006646C9(((Com5_0 *)arg5->f4C[arg0])->m5(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x575)) {
                            func_006648F0("AFTER UNLOCK \n");
                            memset((char *)(int)&local_164l, 0, 48);
                            local_164l = 48;
                            local_160n = local_100g;
                            local_15Ca = local_FCj;
                            local_158j = local_F8g;
                            local_154l = local_F4h;
                            local_150l = local_F0e;
                            if (func_006646C9(((Com6_1 *)arg5->f4C[arg0])->m6((int)&local_164l), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x58d)) {
                                func_006648F0("EXECUTE BUFFER CREATED AND SET \n");
                                local_8i = 1;
                            }
                        }
                    }
                } else {
                    func_006648F0("ERROR: INVALID EXECUTION BUFFER DATA POINTER. \n");
                    func_006646C9(((Com5_0 *)arg5->f4C[arg0])->m5(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x59e);
                }
            }
        }
    }
    func_006666B0(local_4i, arg6);
    return local_8i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0069BCBD ff7 func_0069BCBD */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0069BCBD(int arg0)
{
    memset((char *)arg0, 0, 36);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0069BCD0 ff7 func_0069BCD0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0069BCD0(int arg0, S_0069BCD0_C *arg1, S_0069C7D9_18 *arg2, S_0069C296_10 *arg3, S_0069C296_14 *arg4, S_0069BCD0_1C *arg5, S_0069C296_18 *arg6)
{
    int local_FCe;
    int local_F8o;
    S_0069BCD0_mF4 *local_F4;
    int local_F0m;
    int local_ECa;
    int local_E8k;
    int local_E4l;
    int local_E0j;
    int local_DC;
    int local_D8h;
    int local_D4e;
    S_0069BCD0_mF4 *local_D0g;
    int local_CCg;
    int local_C8d[50];

    local_D0g = 0;
    local_CCg = 0;
    if (arg3) {
        local_E0j = arg3->f10;
    } else if (arg4) {
        local_E0j = arg4->f0C;
    } else {
        local_E0j = 0;
    }
    if (!arg0) {
        arg5->f00 = 0;
        arg5->f04 = 0;
    } else {
        local_D0g = arg5->f04;
    }
    local_D8h = 0;
    local_DC = 0;
    if (arg4) {
        local_D8h = func_0069C78D(arg4);
        local_DC = local_E0j * local_D8h;
        if (arg0 == 1) {
            local_D0g = func_0069C296((S_0069C296_m34 *)local_D0g, arg2, arg3, arg4, arg6);
        }
    }
    func_006648F0("AFTER VERTEX LIST \n");
    local_D4e = 0;
    if (arg2) {
        local_D0g = func_0069C7D9(local_DC, arg0, (int *)(int)&local_E4l, local_D0g, arg2, arg5);
        local_D4e += local_E4l;
    }
    func_006648F0("AFTER INSTRUCTION LIST \n");
    if (arg1) {
        local_ECa = 0;
        local_E8k = 0;
        if (arg1->f20) {
            local_D0g = func_0069C1F6(6, 8, 1, (int *)(int)&local_ECa, (S_0069C1F6_m4 *)local_D0g);
            local_D0g = func_0069C245(1, arg1->f20, (int *)(int)&local_E8k, (int *)(int)&local_ECa, (S_0069C245_m4 *)local_D0g);
        }
        if (arg1->f24) {
            local_D0g = func_0069C1F6(6, 8, 1, (int *)(int)&local_ECa, (S_0069C1F6_m4 *)local_D0g);
            local_D0g = func_0069C245(2, arg1->f24, (int *)(int)&local_E8k, (int *)(int)&local_ECa, (S_0069C245_m4 *)local_D0g);
        }
        if (arg1->f28) {
            local_D0g = func_0069C1F6(6, 8, 1, (int *)(int)&local_ECa, (S_0069C1F6_m4 *)local_D0g);
            local_D0g = func_0069C245(3, arg1->f28, (int *)(int)&local_E8k, (int *)(int)&local_ECa, (S_0069C245_m4 *)local_D0g);
        }
        local_D4e += local_ECa;
    }
    func_006648F0("AFTER TRANSFORM \n");
    if (arg4) {
        func_006648F0("STARTING PROCESS VERTICES \n");
        switch (arg4->f08) {
        case 0:
            local_F0m = 0;
            break;
        case 1:
            local_F0m = 1;
            break;
        case 2:
            local_F0m = 2;
            break;
        default:
            local_F0m = 0;
        }
        local_D0g = func_0069C1F6(9, 16, 1, (int *)(int)&local_D4e, (S_0069C1F6_m4 *)local_D0g);
        if (local_D0g) {
            local_F4 = local_D0g;
            memset((char *)local_F4, 0, 16);
            local_F4->f00 = local_F0m;
            local_F4->f04 = 0;
            local_F4->f06 = 0;
            local_F4->f08 = local_E0j;
            local_F4->f0C = 0;
            local_F4++;
            local_D0g = local_F4;
        }
        local_D4e += 16;
    }
    func_006648F0("AFTER PROCESS VERTICES \n");
    local_D0g = func_0069C75B(8, (int *)(int)&local_D4e, local_D0g);
    local_D0g = func_0069D275(arg0, (int *)(int)&local_F8o, local_D0g, arg3, arg4);
    local_D4e += local_F8o;
    func_006648F0("AFTER TRIANGLE LIST \n");
    local_D0g = func_0069C1F6(11, 0, 0, (int *)(int)&local_D4e, (S_0069C1F6_m4 *)local_D0g);
    func_006648F0("AFTER D3DOP_EXIT \n");
    if (arg0 == 1) {
        local_FCe = (int)local_D0g - (int)arg5->f04;
        if (local_FCe == arg5->f00) {
            arg5->f08 = 0;
            arg5->f0C = 0;
            if (arg4) {
                arg5->f0C = local_E0j;
            }
            arg5->f10 = local_DC;
            arg5->f14 = local_D4e;
            arg5->f18 = 0;
            local_CCg = 1;
        } else {
            sprintf((int)local_C8d, (int)"ERROR: EXECUTION BUFFER COMPILE SIZE %d != COMPILE DATA SIZE %d \n", arg5->f00, local_FCe);
            func_006648F0((char *)(int)local_C8d);
        }
    } else {
        arg5->f00 = local_DC + local_D4e;
        local_CCg = 1;
    }
    return local_CCg;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0069C1F6 ff7 func_0069C1F6 */
S_0069BCD0_mF4 *func_0069C1F6(u8 arg0, u8 arg1, int arg2, int *arg3, S_0069C1F6_m4 *arg4)
{
    S_0069C1F6_m4 *local_4i;

    *arg3 += 4;
    if (arg4) {
        local_4i = arg4;
        local_4i->f00 = arg0;
        local_4i->f01 = arg1;
        local_4i->f02 = arg2;
        local_4i++;
        arg4 = local_4i;
    }
    return (S_0069BCD0_mF4 *)arg4;
}

/* @draft 0x0069C245 ff7 func_0069C245 */
S_0069BCD0_mF4 *func_0069C245(int arg0, int arg1, int *arg2, int *arg3, S_0069C245_m4 *arg4)
{
    S_0069C245_m4 *local_4i;

    *arg3 += 8;
    (*arg2)++;
    if (arg4) {
        local_4i = arg4;
        local_4i->f00 = arg0;
        local_4i->f04 = arg1;
        local_4i++;
        arg4 = local_4i;
    }
    return (S_0069BCD0_mF4 *)arg4;
}

/* @draft 0x0069C296 ff7 func_0069C296 */
S_0069BCD0_mF4 *func_0069C296(S_0069C296_m34 *arg0, S_0069C7D9_18 *arg1, S_0069C296_10 *arg2, S_0069C296_14 *arg3, S_0069C296_18 *arg4)
{
    S_0069C296_m34 *local_34k;
    float local_30;
    S_00428FFC_mC *local_2Cl;
    S_0069C296_m34 *local_28f;
    S_00428FFC_mC *local_24d;
    S_00428FFC_mC *local_20e;
    S_0069C296_m34 *local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_18c = 0;
    if (arg2) {
        local_10n = arg2->f10;
        local_Cj = arg2->f0C;
        local_4i = arg2->f2C;
        local_8h = local_4i;
        local_18c = arg2->f30;
    } else {
        local_10n = arg3->f0C;
        local_Cj = 0;
        local_4i = 0;
        local_8h = local_4i;
        local_18c = arg3->f18 > 0;
    }
    switch (arg3->f08) {
    case 0:
        local_1Ce = arg0;
        for (local_14a = local_Cj; local_14a < local_Cj + local_10n; local_14a++) {
            local_1Ce->f00 = arg3->f40[local_14a].f00;
            local_1Ce->f04 = arg3->f40[local_14a].f04;
            local_1Ce->f08 = arg3->f40[local_14a].f08;
            if (arg3->f10 > 0) {
                *(int *)((char *)local_1Ce + 12) = arg3->f44[local_14a].f00;
                local_1Ce->f10 = arg3->f44[local_14a].f04;
                local_1Ce->f14 = arg3->f44[local_14a].f08;
            } else {
                local_1Ce->f0C = 1.0f;
                local_1Ce->f10 = 0;
                local_1Ce->f14 = 0;
            }
            if (local_18c && local_8h < arg3->f18) {
                local_1Ce->f18 = arg3->f4C[local_8h].f00;
                local_1Ce->f1C = arg3->f4C[local_8h].f04;
            } else {
                local_1Ce->f18 = 0;
                local_1Ce->f1C = 0;
            }
            local_1Ce++;
            local_8h++;
        }
        arg0 = local_1Ce;
        break;
    case 1:
        if (arg3->f78) {
            local_2Cl = func_0065FA29(1, local_10n * 32, D_00907F20, 284);
            local_24d = func_0065FA29(1, local_10n * 32, "C:\\lib\\src\\graphics\\dx_rend.cpp", 285);
            local_20e = func_0065FA29(1, local_10n * 16, "C:\\lib\\src\\graphics\\dx_rend.cpp", 286);
            arg4->f60 = 52;
            arg4->f64 = local_2Cl;
            arg4->f68 = 32;
            arg4->f6C = local_24d;
            arg4->f70 = 32;
            arg4->f74 = local_20e;
            arg4->f78 = 63;
        }
        local_28f = arg0;
        for (local_14a = local_Cj; local_14a < local_Cj + local_10n; local_14a++) {
            local_28f->f00 = arg3->f40[local_14a].f00;
            local_28f->f04 = arg3->f40[local_14a].f04;
            local_28f->f08 = arg3->f40[local_14a].f08;
            local_28f->f0C = 0.0f;
            local_28f->f10 = arg3->f50[local_14a];
            func_0069B5E0((int *)((int)local_28f + 16), arg1);
            local_28f->f14 = -0x1000000;
            if (local_18c > 0 && local_8h < arg3->f18) {
                local_28f->f18 = arg3->f4C[local_8h].f00;
                local_28f->f1C = arg3->f4C[local_8h].f04;
            } else {
                local_28f->f18 = 0;
                local_28f->f1C = 0;
            }
            if (arg3->f78) {
                *(Block32 *)((char *)local_2Cl + local_14a * 32) = *(Block32 *)local_28f;
            }
            local_28f++;
            local_8h++;
        }
        arg0 = local_28f;
        break;
    case 2:
        local_34k = arg0;
        for (local_14a = local_Cj; local_14a < local_Cj + local_10n; local_14a++) {
            local_34k->f00 = arg3->f40[local_14a].f00;
            local_34k->f04 = arg3->f40[local_14a].f04;
            local_34k->f08 = arg3->f40[local_14a].f08;
            local_30 = 1.0f;
            local_34k->f0C = 1.0f / local_30;
            local_34k->f10 = arg3->f50[local_14a];
            func_0069B5E0((int *)((int)local_34k + 16), arg1);
            local_34k->f14 = -0x1000000;
            if (local_18c > 0 && local_8h < arg3->f18) {
                local_34k->f18 = arg3->f4C[local_8h].f00;
                local_34k->f1C = arg3->f4C[local_8h].f04;
            } else {
                local_34k->f18 = 0;
                local_34k->f1C = 0;
            }
            local_34k++;
            local_8h++;
        }
        arg0 = local_34k;
    }
    return (S_0069BCD0_mF4 *)arg0;
}

/* @draft 0x0069C75B ff7 func_0069C75B */
S_0069BCD0_mF4 *func_0069C75B(int arg0, int *arg1, S_0069BCD0_mF4 *arg2)
{
    if (*arg1 & arg0 - 1) {
        arg2 = func_0069C1F6(3, 8, 0, arg1, (S_0069C1F6_m4 *)arg2);
    }
    return arg2;
}

/* @draft 0x0069C78D ff7 func_0069C78D */
int func_0069C78D(S_0069C296_14 *arg0)
{
    int local_4i;

    switch (arg0->f08) {
    case 0:
        local_4i = 32;
        break;
    case 1:
        local_4i = 32;
        break;
    case 2:
        local_4i = 32;
        break;
    default:
        local_4i = 32;
    }
    return local_4i;
}

/* @draft 0x0069C7D9 ff7 func_0069C7D9 */
S_0069BCD0_mF4 *func_0069C7D9(int arg0, int arg1, int *arg2, S_0069BCD0_mF4 *arg3, S_0069C7D9_18 *arg4, S_0069BCD0_1C *arg5)
{
    int local_F4b;
    int local_F0o;
    S_0040AA70_m8 *local_ECc;
    int local_E8n;
    int local_E4k;
    int local_E0l;
    int local_DCm;
    int local_D8g;
    int local_D4[50];
    int local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = 0;
    local_8h = arg4->f0C;
    local_4i = 0;
    local_E0l = 0;
    if (!arg1) {
        arg3 = 0;
        local_E8n = 0;
        local_DCm = 0;
    } else {
        local_E8n = arg5->f20;
        local_DCm = arg5->f1C;
    }
    if (arg4->f04) {
        arg3 = func_0069C1F6(8, 8, local_DCm, (int *)(int)&local_Cj, (S_0069C1F6_m4 *)arg3);
        func_006648F0("AFTER D3DOP_STATERENDER \n");
        if (arg1 == 1) {
            sprintf((int)local_D4, (int)"SIZE %u \n", (int)arg3 - (int)arg5->f04);
        } else {
            sprintf((int)local_D4, (int)"SIZE %u \n", local_Cj + arg0);
        }
        func_006648F0((char *)(int)local_D4);
        if (local_8h & 1) {
            if (arg4->f08 & 1) {
                local_E4k = 2;
            } else {
                local_E4k = 3;
            }
            arg3 = func_0069D1D3(8, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 0x200) {
            if (arg4->f08 & 0x200) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(26, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 4) {
            if (arg4->f08 & 4) {
                local_ECc = func_00675C8B();
                if (local_ECc) {
                    if (local_ECc->f988) {
                        local_E4k = 1;
                    } else {
                        local_E4k = 2;
                    }
                } else {
                    local_E4k = 1;
                }
            } else {
                local_E4k = 1;
            }
            arg3 = func_0069D1D3(17, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            arg3 = func_0069D1D3(18, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 8) {
            if (arg4->f08 & 8) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(4, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 0x4000) {
            if (arg4->f08 & 0x4000) {
                local_E4k = 1;
                arg3 = func_0069D1D3(22, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            } else if (local_8h & 0x2000) {
                if (arg4->f08 & 0x2000) {
                    local_E4k = 2;
                } else {
                    local_E4k = 3;
                }
                arg3 = func_0069D1D3(22, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            }
        } else if (local_8h & 0x2000) {
            if (arg4->f08 & 0x2000) {
                local_E4k = 2;
            } else {
                local_E4k = 3;
            }
            arg3 = func_0069D1D3(22, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 0x8000) {
            if (arg4->f08 & 0x8000) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(7, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            arg3 = func_0069D1D3(23, 4, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        func_006648F0("AFTER D3DRENDERSTATE_ZENABLE \n");
        if (arg1 == 1) {
            sprintf((int)local_D4, (int)"SIZE %u \n", (int)arg3 - (int)arg5->f04);
        } else {
            sprintf((int)local_D4, (int)"SIZE %u \n", local_Cj + arg0);
        }
        func_006648F0((char *)(int)local_D4);
        if (local_8h & 0x10000) {
            if (arg4->f08 & 0x10000) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(14, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 0x400) {
            if (arg4->f08 & 0x400) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(27, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            if (local_D8g) {
                local_E4k = arg4->f34;
                arg3 = func_0069D1D3(19, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
                local_E4k = arg4->f38;
                arg3 = func_0069D1D3(20, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            } else {
                local_E4k = 2;
                arg3 = func_0069D1D3(19, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
                local_E4k = 1;
                arg3 = func_0069D1D3(20, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            }
        }
        func_006648F0("AFTER D3DRENDERSTATE_BLENDENABLE \n");
        if (local_8h & 0x10) {
            if (arg4->f08 & 0x10) {
                local_E4k = 2;
            } else {
                local_E4k = 2;
            }
            arg3 = func_0069D1D3(21, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 0x800) {
            if (arg4->f08 & 0x800) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(15, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            if (local_D8g) {
                local_E4k = 5;
                local_F0o = arg4->f40;
                arg3 = func_0069D1D3(25, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
                arg3 = func_0069D1D3(24, local_F0o, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            } else {
                local_E4k = 8;
                arg3 = func_0069D1D3(25, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
                arg3 = func_0069D1D3(24, arg4->f40, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
            }
        }
        if (local_8h & 0x1000) {
            if (arg4->f08 & 0x1000) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(2, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 0x100000) {
            if (arg4->f08 & 0x100000) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(28, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        if (local_8h & 0x40000) {
            if (arg4->f08 & 0x40000) {
                local_D8g = 1;
            } else {
                local_D8g = 0;
            }
            arg3 = func_0069D1D3(29, local_D8g, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        func_006648F0("AFTER D3DRENDERSTATE_SPECULARENABLE \n");
        if (local_8h & 0x20000) {
            if (arg4->f08 & 0x20000) {
                local_E4k = arg4->f24;
            } else {
                local_E4k = 1;
            }
            arg3 = func_0069D1D3(9, local_E4k, (int *)(int)&local_E0l, (int *)(int)&local_Cj, (S_0069D1D3_m4 *)arg3);
        }
        func_006648F0("AFTER D3DRENDERSTATE_SHADEMODE \n");
        if (local_8h & 0x80000) {
            local_F4b = arg4->f28;
            arg3 = func_0069C1F6(7, 8, local_E8n, (int *)(int)&local_Cj, (S_0069C1F6_m4 *)arg3);
            func_006648F0("AFTER D3DOP_STATELIGHT \n");
            if (arg4->f30 && arg4->f08 & 0x80000) {
                arg3 = func_0069D224(1, *arg4->f30, (int *)(int)&local_4i, (int *)(int)&local_Cj, (S_0069D224_m4 *)arg3);
                arg3 = func_0069D224(2, local_F4b, (int *)(int)&local_4i, (int *)(int)&local_Cj, (S_0069D224_m4 *)arg3);
            } else {
                arg3 = func_0069D224(1, 0, (int *)(int)&local_4i, (int *)(int)&local_Cj, (S_0069D224_m4 *)arg3);
                arg3 = func_0069D224(2, local_F4b, (int *)(int)&local_4i, (int *)(int)&local_Cj, (S_0069D224_m4 *)arg3);
            }
            func_006648F0(("AFTER D3DLIGHTSTATE_MATERIAL, D3DLIGHTSTATE_AMBIENT\n"));
        }
    }
    arg5->f20 = local_4i;
    arg5->f1C = local_E0l;
    *arg2 = local_Cj;
    if (arg1 == 1) {
        if (local_4i != local_E8n) {
            func_006648F0("TOTAL LIGHT STATES ERROR \n");
        }
        if (local_E0l != local_DCm) {
            func_006648F0("TOTAL RENDER STATES ERROR \n");
        }
    }
    return arg3;
}

/* @draft 0x0069D1D3 ff7 func_0069D1D3 */
S_0069BCD0_mF4 *func_0069D1D3(int arg0, int arg1, int *arg2, int *arg3, S_0069D1D3_m4 *arg4)
{
    S_0069D1D3_m4 *local_4i;

    *arg3 += 8;
    (*arg2)++;
    if (arg4) {
        local_4i = arg4;
        local_4i->f00 = arg0;
        local_4i->f04 = arg1;
        local_4i++;
        arg4 = local_4i;
    }
    return (S_0069BCD0_mF4 *)arg4;
}

/* @draft 0x0069D224 ff7 func_0069D224 */
S_0069BCD0_mF4 *func_0069D224(int arg0, int arg1, int *arg2, int *arg3, S_0069D224_m4 *arg4)
{
    S_0069D224_m4 *local_4i;

    *arg3 += 8;
    (*arg2)++;
    if (arg4) {
        local_4i = arg4;
        local_4i->f00 = arg0;
        local_4i->f04 = arg1;
        local_4i++;
        arg4 = local_4i;
    }
    return (S_0069BCD0_mF4 *)arg4;
}

/* @draft 0x0069D275 ff7 func_0069D275 */
S_0069BCD0_mF4 *func_0069D275(int arg0, int *arg1, S_0069BCD0_mF4 *arg2, S_0069C296_10 *arg3, S_0069C296_14 *arg4)
{
    int local_10i;
    S_0069D275_mC *local_Cd;
    int local_8e;
    int local_4i;

    *arg1 = 0;
    if (arg4) {
        if (arg3) {
            local_8e = arg3->f08;
            local_4i = arg3->f04;
        } else {
            local_8e = arg4->f24;
            local_4i = 0;
        }
        arg2 = func_0069C1F6(3, 8, local_8e, arg1, (S_0069C1F6_m4 *)arg2);
        *arg1 += local_8e * 8;
        if (arg0 == 1) {
            local_Cd = (S_0069D275_mC *)arg2;
            for (local_10i = local_4i; local_10i < local_4i + local_8e; local_10i++) {
                local_Cd->f00 = arg4->f5C[local_10i].f02;
                local_Cd->f02 = arg4->f5C[local_10i].f04;
                local_Cd->f04 = arg4->f5C[local_10i].f06;
                local_Cd->f06 = 0x700;
                local_Cd++;
            }
            arg2 = (S_0069BCD0_mF4 *)local_Cd;
        }
    }
    return arg2;
}

/* WHAT IT DOES: draws the objects of a layer through the execute buffers of the device.
 * HOW: The layer holds a list of objects, and every object has parts with a texture record of 100
 *      bytes and an execute buffer. arg0 0 draws the parts whose texture flags have none of the
 *      bits 0x410, arg0 1 the parts that have one. A texture whose surface reports itself lost is
 *      restored through func_00687155 first. An object with a list of places is drawn once for
 *      each of them, with the matrix of the place, when the stamp of the list is the present one.
 *      The buffer is executed without clipping when f04 of the object is 0.
 * Entry: arg0 the pass, 0 or 1. arg1 the layer. arg2 the graphics record.
 * Exit: the parts of the pass are drawn. */
/* @implements 0x0069D377 ff7 func_0069D377 */
void func_0069D377(int arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2)
{
    int local_60i;
    int local_5Cm;
    int local_58j;
    int local_54g;
    int local_50h;
    S_0069D377_m4C *local_4Ck;
    int local_48e;
    S_00428FFC_mC *local_44f;
    int local_40g;
    int *local_3Cg;
    int local_38d;
    int local_34e;
    int local_30b;
    S_0069D377_m2C *local_2Cf;
    int local_28c;
    S_00428FFC_mC *local_24p;
    int local_20a;
    int local_1Cd;
    S_0069D377_m18 *local_18n;
    int *local_14o;
    int local_10o;
    int *local_Ck;
    int local_8i;
    S_0069D377_m4 *local_4i;

    local_8i = 0;
    local_Ck = arg2->f2C4;
    local_14o = arg2->f2D0;
    if (arg1 && (arg2 && (local_Ck && local_14o))) {
        local_18n = (S_0069D377_m18 *)*(int *)((char *)arg1 + 12);
        while (local_18n) {
            local_4i = local_18n->f04;
            if (local_4i && local_4i->f00) {
                local_1Cd = local_4i->f40;
                local_2Cf = (S_0069D377_m2C *)((int)local_4i + 20);
                local_20a = 0;
                if (local_2Cf->f00) {
                    local_20a = 1;
                    if (*local_2Cf->f14 == local_2Cf->f0C) {
                        local_28c = 1;
                    } else {
                        local_28c = 0;
                    }
                }
                local_24p = local_4i->f34;
                local_38d = 0;
                local_3Cg = local_4i->f44;
                if (local_3Cg && *local_3Cg & 2) {
                    local_38d = 1;
                }
                func_0066070A(18, local_38d, arg2);
                local_34e = 0;
                if (local_4i->f30) {
                    local_34e = local_4i->f30->f6C;
                }
                for (local_30b = 0; local_30b < local_4i->f10; local_30b++) {
                    if (local_24p) {
                        switch (arg0) {
                        case 0:
                            local_40g = !(*(int *)((char *)local_24p + 8) & 0x410);
                            break;
                        case 1:
                            local_40g = *(int *)((char *)local_24p + 8) & 0x410;
                            break;
                        default:
                            local_40g = 0;
                        }
                    } else {
                        local_40g = 1;
                    }
                    if (local_40g) {
                        if (local_24p) {
                            local_44f = (S_00428FFC_mC *)*(int *)((char *)local_24p + 20);
                            if (local_44f && *(int *)((char *)local_44f + 8)) {
                                local_48e = ((Com24_0 *)*(int *)((char *)local_44f + 8))->m24();
                                if (local_48e == -0x7789fe3e) {
                                    *(int *)((char *)local_24p + 20) = (int)func_00687155(local_44f);
                                    if (!*(int *)((char *)local_24p + 20)) {
                                        break;
                                    }
                                }
                            }
                        }
                        if (local_20a) {
                            if (local_28c) {
                                local_4Ck = local_2Cf->f10;
                                if (local_4Ck) {
                                    switch (local_4Ck->f04) {
                                    case 0:
                                        do {
                                            switch (local_2Cf->f08) {
                                            case 0:
                                                local_50h = 0;
                                                break;
                                            case 1:
                                                local_50h = (int)local_4Ck + 12;
                                                break;
                                            case 2:
                                                func_0066C6AB((int)local_4Ck + 12, (int)arg2->f2FC, (int)D_00907EE0);
                                                local_50h = (int)D_00907EE0;
                                                break;
                                            default:
                                                local_50h = 0;
                                            }
                                            if (local_50h && local_1Cd) {
                                                func_006606B3(0, local_50h, local_1Cd, arg2);
                                            }
                                            local_10o = local_4i->f4C[local_30b];
                                            if (local_10o) {
                                                if (local_4i->f04) {
                                                    local_54g = 1;
                                                } else {
                                                    local_54g = 2;
                                                }
                                                func_006646C9(((Com8_3 *)local_Ck)->m8(local_10o, (int)local_14o, local_54g), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x69f);
                                            }
                                            local_4Ck = local_4Ck->f00;
                                        } while (local_4Ck);
                                        break;
                                    case 2:
                                        do {
                                            func_00671105(0, local_24p, local_4Ck->f08);
                                            switch (local_2Cf->f08) {
                                            case 0:
                                                local_58j = 0;
                                                break;
                                            case 1:
                                                local_58j = (int)local_4Ck + 12;
                                                break;
                                            case 2:
                                                func_0066C6AB((int)local_4Ck + 12, (int)arg2->f2FC, (int)D_00907EE0);
                                                local_58j = (int)D_00907EE0;
                                                break;
                                            default:
                                                local_58j = 0;
                                            }
                                            if (local_58j && local_1Cd) {
                                                func_006606B3(0, local_58j, local_1Cd, arg2);
                                            }
                                            local_10o = local_4i->f4C[local_30b];
                                            if (local_10o) {
                                                if (local_4i->f04) {
                                                    local_5Cm = 1;
                                                } else {
                                                    local_5Cm = 2;
                                                }
                                                func_006646C9(((Com8_3 *)local_Ck)->m8(local_10o, (int)local_14o, local_5Cm), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x6fa);
                                            }
                                            local_4Ck = local_4Ck->f00;
                                        } while (local_4Ck);
                                    }
                                }
                            }
                        } else {
                            local_10o = local_4i->f4C[local_30b];
                            if (local_10o) {
                                if (local_4i->f04) {
                                    local_60i = 1;
                                } else {
                                    local_60i = 2;
                                }
                                func_006646C9(((Com8_3 *)local_Ck)->m8(local_10o, (int)local_14o, local_60i), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x749);
                            }
                        }
                    }
                    if (local_24p) {
                        *(int *)&local_24p += 100;
                    }
                    if (local_34e) {
                        local_34e += 56;
                    }
                }
            }
            local_18n = local_18n->f00;
        }
    }
}

/* @draft 0x0069D83B ff7 func_0069D83B */
void func_0069D83B(int arg0, S_0040AA70_m8 *arg1)
{
    int *local_Cb;
    int *local_8;
    int local_4i;

    if (arg1 && (!arg1->f20 && arg1->f2C4)) {
        local_4i = 0;
        if (arg1->f1CC && ((Com24_0 *)arg1->f1CC)->m24() == -0x7789fe3e) {
            local_4i |= func_006646C9(((Com27_0 *)arg1->f1CC)->m27(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x77d);
        }
        if (!local_4i) {
            if (arg1->f984) {
                if (func_0069ECFA(0, 1, func_00676FBB(1), arg1->f2E4, arg1)) {
                    local_8 = arg1->f2E0;
                    if (local_8 && func_006646C9(((Com10_0 *)local_8)->m10(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x793)) {
                        if (!arg0 || arg0 == 5) {
                            arg1->f2EC->f00 = 1e-45f;
                            arg1->f2F0->f00 = 0.0f;
                            func_006A00EE(0, arg1->f2E8, arg1);
                        }
                        if (arg0 == 1 || arg0 == 5) {
                            arg1->f2EC->f00 = 0.0f;
                            arg1->f2F0->f00 = 1e-45f;
                            func_006A00EE(1, arg1->f2E8, arg1);
                        }
                        func_006646C9(((Com11_0 *)local_8)->m11(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x7b4);
                    }
                }
            } else {
                local_Cb = arg1->f2C4;
                if (local_Cb && func_006646C9(((Com19_0 *)local_Cb)->m19(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x7c0)) {
                    if (!arg0 || arg0 == 5) {
                        arg1->f2EC->f00 = 1e-45f;
                        arg1->f2F0->f00 = 0.0f;
                        func_0069D377(0, arg1->f2E8, arg1);
                    }
                    if (arg0 == 1 || arg0 == 5) {
                        arg1->f2EC->f00 = 0.0f;
                        arg1->f2F0->f00 = 1e-45f;
                        func_0069D377(1, arg1->f2E8, arg1);
                    }
                    func_006646C9(((Com20_0 *)local_Cb)->m20(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x7de);
                }
            }
        }
    }
}

/* @draft 0x0069DADD ff7 func_0069DADD */
void func_0069DADD(S_0040AA70_m8 *arg0)
{
    func_0069D83B(5, arg0);
}

/* @draft 0x0069DAF0 ff7 func_0069DAF0 */
void func_0069DAF0(void)
{
}

/* @draft 0x0069DAF5 ff7 func_0069DAF5 */
void func_0069DAF5(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_4i;

    if (arg0) {
        local_4i = arg0;
        func_006998CF((int)local_4i, arg1->f2E8);
    }
}

/* @draft 0x0069DB1F ff7 func_0069DB1F */
void func_0069DB1F(S_0065F610_mD8 *arg0, S_0040AA70_m8 *arg1)
{
    S_0065F610_mD8 *local_4i;

    if (arg0) {
        local_4i = arg0;
        func_00699940(local_4i, (S_00699940_C *)arg1->f2E8);
    }
}

/* @draft 0x0069DB49 ff7 func_0069DB49 */
S_00428FFC_mC *func_0069DB49(S_0040AA70_m8 *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_00679874();
    if (local_4i) {
        local_4i->f08 = 0.0f;
        if (!arg0->f988) {
            *(int *)((char *)local_4i + 8) |= 4;
        }
        *(int *)((char *)local_4i + 8) |= 8;
        *(int *)((char *)local_4i + 8) |= 0x200;
        *(int *)((char *)local_4i + 8) |= 0x100;
        *(int *)((char *)local_4i + 8) |= 0x8000;
        *(int *)((char *)local_4i + 8) |= 0x10000;
        *(int *)((char *)local_4i + 8) |= 0x20000;
        local_4i->f24 = 3e-45f;
        *(int *)((char *)local_4i + 40) = -1;
        local_4i->f34 = (S_00428FFC_mC *)2;
        local_4i->f38 = (S_00428FFC_mC *)1;
    }
    return local_4i;
}

/* @draft 0x0069DC0F ff7 func_0069DC0F */
S_00428FFC_mC *func_0069DC0F(S_0040AA70_m8 *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_00679874();
    if (local_4i) {
        local_4i->f08 = 0.0f;
        if (!arg0->f988) {
            *(int *)((char *)local_4i + 8) |= 4;
        }
        *(int *)((char *)local_4i + 8) |= 8;
        *(int *)((char *)local_4i + 8) |= 0x400;
        *(int *)((char *)local_4i + 8) |= 0x100;
        *(int *)((char *)local_4i + 8) |= 0x8000;
        *(int *)((char *)local_4i + 8) &= ~0x10000;
        *(int *)((char *)local_4i + 8) |= 0x20000;
        local_4i->f24 = 3e-45f;
        *(int *)((char *)local_4i + 40) = -1;
        local_4i->f34 = (S_00428FFC_mC *)5;
        local_4i->f38 = (S_00428FFC_mC *)6;
        local_4i->f38 = (S_00428FFC_mC *)2;
    }
    return local_4i;
}

/* @draft 0x0069DCDF ff7 func_0069DCDF */
void func_0069DCDF(S_0040AA70_m8 *arg0)
{
    S_00428FFC_mC *local_98i;
    S_00428FFC_mC *local_94g;
    S_00428FFC_mC *local_90d;
    S_00428FFC_mC *local_8Ce;
    S_00673C7E_8 *local_88c;
    S_00428FFC_mC *local_84a;
    S_00428FFC_mC *local_80p;
    int local_7Cp[29];
    S_00428FFC_mC *local_8h;
    S_00428FFC_mC *local_4i;

    if (arg0) {
        local_88c = (S_00673C7E_8 *)(int)local_7Cp;
        func_00673C7E(local_88c);
        local_8Ce = 0;
        local_84a = func_0069DB49(arg0);
        local_80p = func_0069DC0F(arg0);
        if (local_84a && local_80p) {
            local_8Ce = func_0067BEF4();
            if (local_8Ce) {
                local_90d = func_00679A70();
                if (local_90d) {
                    ((int (*)(float, int, int, int, int, int, float, float, int))func_0067BA4E)(func_0066009C(arg0), *(int *)((char *)arg0 + 0x99c), arg0->f9A0, *(int *)((char *)arg0 + 0x9a4), *(int *)((char *)arg0 + 0x9a8), *(int *)((char *)arg0 + 0x9ac), (float)(int)arg0->f850, (float)(int)arg0->f854, (int)local_90d);
                    func_006606B3(2, (int)local_90d, (int)local_8Ce, arg0);
                }
                local_94g = func_00679A70();
                if (local_94g) {
                    func_0067B511(0.0f, (S_005EF440_m4 *)local_94g);
                    func_006606B3(1, (int)local_94g, (int)local_8Ce, arg0);
                }
                local_98i = func_00679A70();
                if (local_98i) {
                    func_0067B56E(0.0f, (S_005EF440_m4 *)local_98i);
                    func_006606B3(0, (int)local_98i, (int)local_8Ce, arg0);
                }
                func_006A25B6(arg0);
            }
            local_8h = func_00660273((S_005F42BB_m4 *)local_8Ce, local_84a, 0, local_88c, arg0);
            if (local_8h) {
                func_0069DAF5(local_8h, arg0);
                arg0->f2EC = local_8h;
            }
            local_4i = func_00660273(0, local_80p, 0, local_88c, arg0);
            if (local_4i) {
                func_0069DAF5(local_4i, arg0);
                arg0->f2F0 = local_4i;
            }
            func_0067C37E(*(int *)((char *)arg0 + 0x99c), arg0->f9A0, *(int *)((char *)arg0 + 0x9a4), *(int *)((char *)arg0 + 0x9a8), *(int *)((char *)arg0 + 0x9ac), (float)(int)arg0->f850, (float)(int)arg0->f854, arg0);
        }
    }
}

/* @draft 0x0069DF71 ff7 func_0069DF71 */
void func_0069DF71(S_0040AA70_m8 *arg0)
{
    if (arg0) {
        func_0069DB1F((S_0065F610_mD8 *)arg0->f2F0, arg0);
        func_0069DB1F((S_0065F610_mD8 *)arg0->f2EC, arg0);
        func_0067BD46((S_0067BD46_8 *)arg0->f2EC->f40);
        func_00679856((int)arg0->f2F0->f34);
        func_00679856((int)arg0->f2EC->f34);
        func_0069B617(arg0->f2F0);
        func_0069B617(arg0->f2EC);
        arg0->f2EC = 0;
    }
}

/* @draft 0x0069E01C ff7 func_0069E01C */
void func_0069E01C(int arg0, S_0069E01C_C *arg1)
{
    if (arg1) {
        arg1->f2C = arg0;
    }
}

/* @draft 0x0069E030 ff7 func_0069E030 */
int func_0069E030(int arg0, S_0069E030_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg1 && arg1->f34) {
        local_4i = arg1->f34 + arg0 * 100;
    }
    return local_4i;
}

/* @draft 0x0069E062 ff7 func_0069E062 */
void func_0069E062(int arg0, S_0069E062_C *arg1)
{
    if (arg1) {
        arg1->f38 = arg0;
    }
}

/* @draft 0x0069E076 ff7 func_0069E076 */
void func_0069E076(S_00649620_m14 *arg0)
{
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < arg0->f10; local_4i++) {
            func_0069E0C2(local_4i, (int)arg0->f34 + local_4i * 100, arg0);
        }
    }
}

/* @draft 0x0069E0C2 ff7 func_0069E0C2 */
void func_0069E0C2(int arg0, int arg1, S_00649620_m14 *arg2)
{
    if (arg2 && (arg1 && arg0 < arg2->f10)) {
        arg2->f3C[arg0] = arg1;
    }
}

/* @draft 0x0069E0ED ff7 func_0069E0ED */
void func_0069E0ED(int arg0, S_00649620_m14 *arg1)
{
    int local_4i;

    if (arg1 && arg0) {
        for (local_4i = 0; local_4i < arg1->f10; local_4i++) {
            func_0069E0C2(local_4i, arg0, arg1);
        }
    }
}

/* @draft 0x0069E134 ff7 func_0069E134 */
void func_0069E134(S_0069E1A5_8 *arg0)
{
    if (arg0) {
        func_006A0D80(arg0->f00);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x930);
    }
}

/* @draft 0x0069E163 ff7 func_0069E163 */
int *func_0069E163(int arg0)
{
    int *local_4i;

    local_4i = (int *)func_0065FA29(1, 12, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x938);
    if (local_4i) {
        *local_4i = (int)func_006A0F99(arg0, 160, 0);
    }
    return local_4i;
}

/* @draft 0x0069E1A5 ff7 func_0069E1A5 */
S_0068A349_m50 *func_0069E1A5(S_0069E1A5_8 *arg0)
{
    S_00428FFC_mC *local_8a;
    S_0068A349_m50 *local_4i;

    local_8a = func_006A1035(arg0->f00);
    local_4i = (S_0068A349_m50 *)local_8a;
    if (local_4i) {
        local_4i->f00 = 0;
        if (arg0->f04) {
            arg0->f08->f00 = local_4i;
        } else {
            arg0->f04 = local_4i;
        }
        arg0->f08 = local_4i;
    }
    return local_4i;
}

/* @draft 0x0069E200 ff7 func_0069E200 */
void func_0069E200(S_0069E1A5_8 *arg0)
{
    if (arg0) {
        arg0->f04 = 0;
        arg0->f08 = 0;
        func_006A0FC6(arg0->f00);
    }
}

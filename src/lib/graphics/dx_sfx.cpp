#include "game.h"

/* @draft 0x0066FAA0 ff7 func_0066FAA0 */
void func_0066FAA0(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    if (arg1) {
        local_4i = arg1;
        for (local_8a = 0; local_8a < (int)arg0; local_8a++) {
            func_0065F610(*(int *)((char *)local_4i + 24), "C:\\lib\\src\\graphics\\dx_sfx.cpp", 24);
            *(int *)&local_4i += 36;
        }
        func_0065F610((int)arg1, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 29);
    }
}

/* @draft 0x0066FB04 ff7 func_0066FB04 */
void func_0066FB04(int arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2)
{
    if (arg1 && arg0 < *(int *)((char *)arg1 + 16)) {
        if (arg2->f984) {
        } else {
            func_006646C9(((Com5_0 *)*(int *)((char *)arg1->f4C + arg0 * 4))->m5(), "C:\\lib\\src\\graphics\\dx_sfx.cpp", 44);
        }
    }
}

/* @draft 0x0066FB56 ff7 func_0066FB56 */
S_0068DC65_m8 *func_0066FB56(int arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2)
{
    int local_20i[5];
    S_0066FB56_mC *local_Cd;
    int *local_8e;
    S_0068DC65_m8 *local_4i;

    local_4i = 0;
    if (arg1 && (arg1->f5C && arg0 < *(int *)((char *)arg1 + 16))) {
        if (arg2->f984) {
            if (arg1->f50) {
                local_8e = (int *)arg1->f50[arg0];
                if (local_8e) {
                    local_4i = (S_0068DC65_m8 *)((int)arg1->f5C + arg0 * 36);
                    local_4i->f08 = (S_0069F135_m28 *)local_8e[4];
                }
            }
        } else {
            local_Cd = (S_0066FB56_mC *)(int)local_20i;
            local_Cd->f00 = 20;
            local_Cd->f04 = 0;
            if (func_006646C9(((Com4_1 *)*(int *)((char *)arg1->f4C + arg0 * 4))->m4((int)local_Cd), "C:\\lib\\src\\graphics\\dx_sfx.cpp", 82) && local_Cd->f10) {
                local_4i = (S_0068DC65_m8 *)((int)arg1->f5C + arg0 * 36);
                local_4i->f08 = local_Cd->f10;
            }
        }
    }
    return local_4i;
}

/* @draft 0x0066FC4E ff7 func_0066FC4E */
S_00428FFC_mC *func_0066FC4E(int arg0)
{
    int local_4i;

    switch (arg0) {
    case 0:
        local_4i = 1;
        break;
    case 1:
        local_4i = 2;
        break;
    default:
        local_4i = 1;
    }
    return (S_00428FFC_mC *)local_4i;
}

/* @draft 0x0066FC88 ff7 func_0066FC88 */
void func_0066FC88(int arg0, int arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3)
{
    int local_4i;

    if (arg3) {
        local_4i = 0x20002;
        *(int *)((char *)arg3 + 12) = local_4i;
        arg3->f08 = 0.0f;
        *(int *)((char *)arg3 + 8) |= 0x20000;
        *(int *)((char *)arg3 + 36) = (int)func_0066FC4E(arg1);
        *(int *)((char *)arg3 + 8) |= 0x200;
        *(int *)((char *)arg3 + 8) |= 0x8000;
        *(int *)((char *)arg3 + 40) = -1;
        func_00693383(arg0, arg2, arg3);
    }
}

/* @draft 0x0066FD10 ff7 func_0066FD10 */
S_00428FFC_mC *func_0066FD10(int arg0, S_00673C7E_8 *arg1, int arg2)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_00679874();
    if (local_4i) {
        func_0066FC88(1, arg0, arg1->f20, local_4i);
    }
    return local_4i;
}

/* @draft 0x0066FD42 ff7 func_0066FD42 */
void func_0066FD42(int arg0, int arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3)
{
    int local_4i;

    if (arg3) {
        local_4i = 0x20002;
        *(int *)((char *)arg3 + 12) = local_4i;
        arg3->f08 = 0.0f;
        *(int *)((char *)arg3 + 8) |= 2;
        *(int *)((char *)arg3 + 8) |= 0x20000;
        *(int *)((char *)arg3 + 36) = (int)func_0066FC4E(arg1);
        *(int *)((char *)arg3 + 8) |= 4;
        *(int *)((char *)arg3 + 8) |= 8;
        *(int *)((char *)arg3 + 8) |= 0x200;
        *(int *)((char *)arg3 + 8) |= 0x8000;
        *(int *)((char *)arg3 + 40) = -1;
        func_00693383(arg0, arg2, arg3);
    }
}

/* @draft 0x0066FDF9 ff7 func_0066FDF9 */
void func_0066FDF9(int arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        if (*(int *)((char *)arg1 + 20)) {
            if (arg0) {
                func_00687398((S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)arg1 + 20) + 132));
            }
            func_00686C65((S_00686ACD_8 *)*(int *)((char *)arg1 + 20));
        }
        func_00679856((int)arg1);
    }
}

/* @draft 0x0066FE43 ff7 func_0066FE43 */
void func_0066FE43(S_00428FFC_mC *arg0)
{
    func_0066FDF9(1, arg0);
}

/* @draft 0x0066FE56 ff7 func_0066FE56 */
S_00428FFC_mC *func_0066FE56(int arg0, int arg1, S_00428FFC_mC *arg2, S_00673C7E_8 *arg3, S_0040AA70_m8 *arg4)
{
    int local_30k[3];
    int local_24i;
    S_00695761_mD0 *local_20f;
    S_00428FFC_mC *local_1Cg;
    S_00428FFC_mC *local_18e;
    int local_14c;
    int local_10a;
    S_00695761_mD0 *local_Ci;
    S_00428FFC_mC *local_8h;
    S_00428FFC_mC *local_4i;

    local_4i = func_00679874();
    if (local_4i) {
        if (arg3->f28) {
            local_10a = 0;
            local_Ci = 0;
            local_8h = arg3->f28;
        } else {
            *(Block12 *)&local_24i = *(Block12 *)func_00692E04((int)local_30k, arg3, arg2);
            local_10a = local_24i;
            local_Ci = local_20f;
            local_8h = local_1Cg;
        }
        local_14c = local_10a;
        if (!local_14c) {
            if (local_8h) {
                if (arg3->f00 & 0x20) {
                    local_8h->fCC = 1;
                }
                local_8h->fD0 = arg3->f5C;
            }
            func_0066FD42(1, arg1, arg3->f20, local_4i);
            func_00691F2E(local_8h, local_4i);
            local_18e = func_006872AC(arg3, local_8h, arg4);
            if (local_18e) {
                *(int *)((char *)local_4i + 16) = arg0;
                *(int *)((char *)local_4i + 20) = (int)local_18e;
                func_006956BA(local_Ci);
            } else {
                local_14c = 1;
            }
        } else {
            local_14c = 1;
        }
        if (local_14c) {
            if (!arg3->f28) {
                func_00692DCD((S_00692DCD_8 *)(int)&local_10a);
            }
            func_00679856((int)local_4i);
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x0066FFB0 ff7 func_0066FFB0 */
int func_0066FFB0(int arg0, S_00428FFC_mC *arg1)
{
    int local_A8b;
    int local_A4c;
    S_0066FFB0_mA0 *local_A0p;
    int local_9Cj;
    int local_98d;
    int local_94e;
    int local_90e;
    S_0066FFB0_m8C *local_8Ce;
    int local_88c;
    int local_84p;
    int local_80b[2];
    int local_78[3];
    int *local_6Cb;
    S_0066FFB0_m68 *local_68p;
    S_00698728_mCC *local_64m;
    S_0066FFB0_m60 *local_60n;
    int local_5Cn[14];
    int local_24m[3];
    int local_18m[6];

    local_60n = (S_0066FFB0_m60 *)(int)local_80b;
    local_8Ce = (S_0066FFB0_m8C *)(int)local_24m;
    local_A4c = (int)local_78;
    local_A4c = 0;
    local_6Cb = (int *)(int)&local_90e;
    local_68p = (S_0066FFB0_m68 *)(int)local_18m;
    local_88c = 0;
    local_A8b = 0;
    local_64m = 0;
    local_9Cj = 0;
    local_84p = 0;
    local_94e = 0;
    switch (arg0) {
    case 0:
        local_9Cj = 0;
        local_84p = 1;
        local_94e = 3;
        local_64m = func_00697EC9(1, 2);
        break;
    case 1:
        local_9Cj = 0;
        local_84p = 1;
        local_94e = 3;
        local_64m = func_00697EC9(1, 1);
        break;
    case 2:
        local_9Cj = 1;
        local_84p = 1;
        local_94e = 3;
        local_64m = func_00697EC9(1, 2);
        break;
    case 3:
        local_9Cj = 1;
        local_84p = 1;
        local_94e = 3;
        local_64m = func_00697EC9(1, 1);
        break;
    case 4:
        local_A8b = 1;
        local_9Cj = 2;
        local_84p = 1;
        local_94e = 3;
        local_64m = func_00697EC9(1, 2);
        break;
    case 5:
        local_A8b = 1;
        local_9Cj = 2;
        local_84p = 1;
        local_94e = 3;
        local_64m = func_00697EC9(1, 1);
        break;
    case 6:
        local_A8b = 1;
        local_9Cj = 4;
        local_84p = 1;
        local_94e = 3;
        local_64m = func_00697EC9(1, 2);
        break;
    case 7:
        local_A8b = 1;
        local_9Cj = 4;
        local_84p = 1;
        local_94e = 3;
        local_64m = func_00697EC9(1, 1);
        break;
    case 8:
        local_9Cj = 0;
        local_84p = 2;
        local_94e = 6;
        local_64m = func_00697EC9(1, 2);
        break;
    case 9:
        local_9Cj = 0;
        local_84p = 2;
        local_94e = 6;
        local_64m = func_00697EC9(1, 1);
        break;
    case 10:
        local_9Cj = 1;
        local_84p = 2;
        local_94e = 6;
        local_64m = func_00697EC9(1, 2);
        break;
    case 11:
        local_9Cj = 1;
        local_84p = 2;
        local_94e = 6;
        local_64m = func_00697EC9(1, 1);
        break;
    case 12:
        local_A8b = 1;
        local_9Cj = 2;
        local_84p = 2;
        local_94e = 6;
        local_64m = func_00697EC9(1, 2);
        break;
    case 13:
        local_A8b = 1;
        local_9Cj = 2;
        local_84p = 2;
        local_94e = 6;
        local_64m = func_00697EC9(1, 1);
        break;
    case 14:
        local_A8b = 1;
        local_9Cj = 4;
        local_84p = 2;
        local_94e = 6;
        local_64m = func_00697EC9(1, 2);
        break;
    case 15:
        local_A8b = 1;
        local_9Cj = 4;
        local_84p = 2;
        local_94e = 6;
        local_64m = func_00697EC9(1, 1);
    }
    if (local_64m) {
        for (local_98d = 0; local_98d < local_94e; local_98d++) {
            local_8Ce->f00 = D_00902BA8[local_98d].f00;
            local_8Ce->f04 = D_00902BA8[local_98d].f04;
            local_8Ce->f08 = D_00902BA8[local_98d].f08;
            local_60n->f00 = D_00902BF0[local_98d].f00;
            local_60n->f04 = D_00902BF0[local_98d].f04;
            *local_6Cb = -1;
            if (local_A8b) {
                func_00698072(local_98d, local_6Cb, local_60n, local_A4c, local_8Ce, local_64m);
            } else {
                func_00698072(local_98d, local_6Cb, 0, local_A4c, local_8Ce, local_64m);
            }
        }
        func_0065FBC2(24, (int)local_68p);
        local_68p->f00 = 0;
        local_68p->f02 = 2;
        local_68p->f04 = 1;
        local_68p->f06 = 0;
        func_0069817A((int)local_68p, local_64m);
        if (local_84p > 1) {
            func_0065FBC2(24, (int)local_68p);
            local_68p->f00 = 0;
            local_68p->f02 = 5;
            local_68p->f04 = 4;
            local_68p->f06 = 3;
            func_0069817A((int)local_68p, local_64m);
        }
        local_A0p = (S_0066FFB0_mA0 *)(int)local_5Cn;
        func_0065FBC2(56, (int)local_A0p);
        local_A0p->f00 = local_9Cj;
        local_A0p->f04 = 0;
        local_A0p->f08 = local_84p;
        local_A0p->f0C = 0;
        local_A0p->f10 = local_94e;
        local_A0p->f2C = 0;
        local_A0p->f30 = local_A8b;
        local_A0p->f34 = 0;
        func_00698300((int)local_A0p, local_64m);
        func_00698356(local_64m);
        func_00698D11(arg1, local_64m);
        func_00697EB6(local_64m);
        local_88c = 1;
    }
    return local_88c;
}

/* @draft 0x0067065A ff7 func_0067065A */
void func_0067065A(int *arg0)
{
    int local_4i;

    if (arg0) {
        func_0065F610(arg0[22], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 595);
        func_0065F610(arg0[23], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 596);
        func_0065F610(arg0[24], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 597);
        func_0065F610(arg0[25], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 598);
        func_0065F610(arg0[26], "C:\\lib\\src\\graphics\\dx_sfx.cpp", 599);
        for (local_4i = 0; local_4i < 16; local_4i++) {
            func_00697EB6((S_00698728_mCC *)arg0[local_4i + 4]);
        }
        func_006A0D80((S_006A118A_C *)arg0[2]);
        func_006A0D80((S_006A118A_C *)arg0[3]);
        func_006A0D80((S_006A118A_C *)*arg0);
        func_006A0D80((S_006A118A_C *)arg0[1]);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 611);
    }
}

/* @draft 0x00670767 ff7 func_00670767 */
S_00428FFC_mC *func_00670767(int arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4)
{
    int local_28h[4];
    int local_18f;
    S_00428FFC_mC *local_14d;
    int local_10c;
    S_00428FFC_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 512;
    local_8g = 1;
    local_Ch = func_0065FA29(1, 112, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 648);
    if (local_Ch) {
        *(int *)local_Ch = (int)func_006A0F70(224, arg0 * 224, 0);
        if (*(int *)local_Ch) {
            local_10c = 160;
            local_Ch->f6C = arg4;
            *(int *)((char *)local_Ch + 4) = (int)func_006A0F70(132, arg1 * 132, 0);
            *(int *)((char *)local_Ch + 8) = (int)func_006A0F70(52, arg2 * 52, 0);
            *(int *)((char *)local_Ch + 12) = (int)func_006A0F70(local_10c, arg3 * local_10c, 0);
            if (*(int *)((char *)local_Ch + 4) && (*(int *)((char *)local_Ch + 8) && *(int *)((char *)local_Ch + 12))) {
                local_8g = 0;
                for (local_18f = 0; local_18f < 16; local_18f++) {
                    local_14d = (S_00428FFC_mC *)D_00902C20[local_18f];
                    if (func_0066FFB0(local_18f, local_14d)) {
                        func_0067D5E6(0, (int *)(int)local_28h);
                        *(int *)((char *)local_Ch + local_18f * 4 + 16) = (int)func_00698728((S_0067D642_8 *)(int)local_28h, 0, local_14d);
                        if (*(int *)((char *)local_Ch + local_18f * 4 + 16)) {
                        } else {
                            local_8g = 1;
                            break;
                        }
                    } else {
                        local_8g = 1;
                        break;
                    }
                }
                func_0066DACD(local_4i, local_Ch);
            }
        }
    }
    if (local_8g) {
        func_0067065A((int *)local_Ch);
        local_Ch = 0;
    }
    return local_Ch;
}

/* @draft 0x00670912 ff7 func_00670912 */
void func_00670912(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_006A0FC6((S_006A118A_C *)*(int *)((char *)arg0 + 4));
        func_006A0FC6((S_006A118A_C *)*(int *)((char *)arg0 + 8));
        func_006A0FC6((S_006A118A_C *)*(int *)((char *)arg0 + 12));
        arg0->f50 = 0;
        arg0->f54 = 0;
    }
}

/* @draft 0x0067095E ff7 func_0067095E */
void func_0067095E(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_006A1007((S_006A118A_C *)*(int *)((char *)arg0 + 4));
        func_006A1007((S_006A118A_C *)*(int *)((char *)arg0 + 8));
        func_006A1007((S_006A118A_C *)*(int *)((char *)arg0 + 12));
    }
}

/* @draft 0x00670996 ff7 func_00670996 */
void func_00670996(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_4i;

    if (arg0 && *(int *)((char *)arg0 + 44)) {
        func_0069DB1F((S_0065F610_mD8 *)*(int *)((char *)arg0 + 20), (S_0040AA70_m8 *)*(int *)((char *)*(int *)((char *)arg0 + 44) + 108));
        func_0066FDF9(*(int *)((char *)arg0 + 24), (S_00428FFC_mC *)*(int *)((char *)arg0 + 12));
        func_0067BD46((S_0067BD46_8 *)*(int *)((char *)arg0 + 16));
        func_0069B617((S_00428FFC_mC *)*(int *)((char *)arg0 + 20));
        func_00672773((S_00428FFC_mC *)*(int *)((char *)arg0 + 28));
        func_0065F610((int)arg0->f20, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 750);
        local_4i = arg0;
        func_006A118A(local_4i, (S_006A118A_C *)*(int *)*(int *)((char *)arg0 + 44));
    }
}

/* @draft 0x00670A45 ff7 func_00670A45 */
void func_00670A45(int *arg0)
{
    if (arg0 && *arg0) {
        func_00670996((S_00428FFC_mC *)*arg0);
        *arg0 = 0;
    }
}

/* @draft 0x00670A6F ff7 func_00670A6F */
S_00428FFC_mC *func_00670A6F(int arg0, int arg1, S_00673C7E_8 *arg2, char *arg3, S_00428FFC_mC *arg4)
{
    S_00428FFC_mC *local_124m;
    int local_120o[2];
    int local_118k;
    int local_114m;
    S_00428FFC_mC *local_110m;
    S_00428FFC_mC *local_10Cm;
    S_00428FFC_mC *local_108k;
    int local_104[2];
    int local_FCn;
    int local_F8;
    int local_F4i[2];
    int local_ECm;
    int local_E8j;
    int local_E4g;
    int local_E0[50];
    int local_18n;
    int local_14n;
    S_00428FFC_mC *local_10o;
    int local_Ck;
    S_00428FFC_mC *local_8i;
    S_00428FFC_mC *local_4i;

    local_14n = 1;
    local_Ck = 1;
    local_8i = (S_00428FFC_mC *)arg1;
    local_10o = 0;
    if (arg1 == 17) {
        arg1 = 12;
    }
    if (arg2 && arg4) {
        local_18n = 0;
        switch (arg1) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
            local_E4g = 0;
            break;
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
        case 15:
            local_E4g = 1;
            break;
        case 18:
        case 19:
            local_E4g = 0;
            break;
        default:
            local_E4g = 0;
        }
        switch (arg1) {
        case 0:
        case 1:
        case 8:
        case 9:
            local_4i = func_0066FD10(0, arg2, (int)arg4->f6C);
            break;
        case 2:
        case 3:
        case 10:
        case 11:
            local_4i = func_0066FD10(1, arg2, (int)arg4->f6C);
            break;
        case 4:
        case 5:
        case 12:
        case 13:
            if (arg2 && arg2->f24) {
                func_0068E8DD((S_0067D642_8 *)((int)arg2 + 64), (s8 *)arg2->f24, (u8 *)(int)local_E0);
            }
            local_4i = func_0066FE56(local_18n, 0, (S_00428FFC_mC *)arg3, arg2, (S_0040AA70_m8 *)arg4->f6C);
            if (arg2 && arg2->f24) {
                func_0068E8DD((S_0067D642_8 *)((int)arg2 + 64), (s8 *)(int)local_E0, 0);
            }
            if (func_0067260F((S_0067260F_8 *)(int)local_F4i, (S_0067260F_C *)local_10o)) {
                local_10o->f24 = 1.0f / (float)local_ECm;
                local_10o->f28 = 1.0f / (float)local_E8j;
            }
            break;
        case 6:
        case 7:
        case 14:
        case 15:
            if (arg2 && arg2->f24) {
                func_0068E8DD((S_0067D642_8 *)((int)arg2 + 64), (s8 *)arg2->f24, (u8 *)(int)local_E0);
            }
            local_4i = func_0066FE56(local_18n, 1, (S_00428FFC_mC *)arg3, arg2, (S_0040AA70_m8 *)arg4->f6C);
            if (arg2 && arg2->f24) {
                func_0068E8DD((S_0067D642_8 *)((int)arg2 + 64), (s8 *)(int)local_E0, 0);
            }
            if (func_0067260F((S_0067260F_8 *)(int)local_104, (S_0067260F_C *)local_10o)) {
                local_10o->f24 = 1.0f / (float)local_FCn;
                local_10o->f28 = 1.0f / (float)local_F8;
            }
            break;
        case 18:
            local_4i = func_0066FD10(0, arg2, (int)arg4->f6C);
            local_Ck = 0;
            break;
        case 19:
            local_4i = func_0066FD10(1, arg2, (int)arg4->f6C);
            local_Ck = 0;
        }
        if (local_4i) {
            local_124m = func_006A1035((S_006A118A_C *)*(int *)arg4);
            local_10o = local_124m;
            if (local_10o) {
                func_0065FBC2(224, (int)local_10o);
                *(int *)local_10o = (int)local_8i;
                *(int *)((char *)local_10o + 12) = (int)local_4i;
                *(int *)((char *)local_10o + 4) = (int)arg2->f14 > 0;
                local_10o->f18 = 1e-45f;
                if (arg2->f28) {
                    local_10o->f18 = 0.0f;
                }
                *(int *)((char *)local_10o + 44) = (int)arg4;
                local_10o->f30 = arg4->f6C->f300;
                if (arg2->f18) {
                    local_10o->f30 = arg2->f18;
                }
                local_108k = 0;
                if (local_Ck) {
                    local_108k = (S_00428FFC_mC *)*(int *)((char *)arg4 + arg1 * 4 + 16);
                }
                if (local_108k) {
                    local_10Cm = func_0067BE1C(arg2->f14);
                    if (local_10Cm) {
                        local_110m = func_00679A70();
                        if (local_110m) {
                            func_006606B3(0, (int)local_110m, (int)local_10Cm, (S_0040AA70_m8 *)arg4->f6C);
                        }
                        *(int *)((char *)local_10o + 16) = (int)local_10Cm;
                        *(int *)((char *)local_10o + 20) = (int)func_00660273((S_005F42BB_m4 *)local_10Cm, local_4i, local_108k, arg2, (S_0040AA70_m8 *)arg4->f6C);
                        if (*(int *)((char *)local_10o + 20)) {
                            *(int *)((char *)*(int *)((char *)local_10o + 20) + 28) = local_E4g;
                            if (*(int *)((char *)local_10o + 4)) {
                                *(int *)((char *)*(int *)((char *)local_10o + 20) + 20) = 1;
                            }
                            *(int *)((char *)*(int *)((char *)local_10o + 20) + 4) = arg0;
                            func_0069DAF5((S_00428FFC_mC *)*(int *)((char *)local_10o + 20), (S_0040AA70_m8 *)arg4->f6C);
                            local_14n = 0;
                        }
                    }
                } else {
                    *(int *)((char *)local_10o + 20) = (int)func_00660273(0, local_4i, 0, arg2, (S_0040AA70_m8 *)arg4->f6C);
                    if (*(int *)((char *)local_10o + 20)) {
                        local_14n = 0;
                    }
                }
                switch (arg1) {
                case 4:
                case 5:
                case 6:
                case 7:
                case 12:
                case 13:
                case 14:
                case 15:
                    if (func_0067260F((S_0067260F_8 *)(int)local_120o, (S_0067260F_C *)local_10o)) {
                        local_10o->f24 = 1.0f / (float)local_118k;
                        local_10o->f28 = 1.0f / (float)local_114m;
                    }
                }
                func_0066D326(arg2->f2C, (S_0066D326_C *)local_10o);
            }
            if (local_14n) {
                func_00670996(local_10o);
                local_10o = 0;
            }
        }
    }
    return local_10o;
}

/* @draft 0x00671051 ff7 func_00671051 */
void func_00671051(int arg0, S_00671051_C *arg1)
{
    if (arg1 && arg1->f14) {
        arg1->f14->f04 = arg0;
    }
}

/* @draft 0x00671071 ff7 func_00671071 */
void func_00671071(int arg0, S_00671071_C *arg1)
{
    if (arg1 && arg1->f14) {
        *arg1->f14 = arg0;
    }
}

/* @draft 0x00671090 ff7 func_00671090 */
void func_00671090(S_0066EFC8_8 *arg0)
{
    if (arg0->f00 == 17 && arg0->f1C) {
        func_006A0FC6(arg0->f1C->f38);
    }
}

/* @draft 0x006710B8 ff7 func_006710B8 */
void func_006710B8(S_00428FFC_mC *arg0)
{
    S_006710B8_m4 *local_4i;

    if (arg0 && *(int *)((char *)arg0 + 20)) {
        local_4i = (S_006710B8_m4 *)(*(int *)((char *)arg0 + 20) + 20);
        local_4i->f04 = 0;
        local_4i->f0C = 0;
        arg0->f54 = 0;
        func_00671090((S_0066EFC8_8 *)arg0);
    }
}

/* @draft 0x00671105 ff7 func_00671105 */
void func_00671105(int arg0, S_00428FFC_mC *arg1, S_0066585A_18 *arg2)
{
    S_0069F135_m28 *local_48i;
    int local_44j;
    S_0069F135_m28 *local_40h;
    int local_3Cl;
    S_0069F135_m28 *local_38e;
    int local_34g;
    S_0069F135_m28 *local_30d;
    int local_2Ch;
    S_0069F135_m28 *local_28e;
    int local_24b;
    S_0069F135_m28 *local_20c;
    int local_1Cc;
    int local_18a;
    S_00671105_m14 *local_14n;
    int local_10o;
    S_00671105_mC *local_Ck;
    S_0068DC65_m8 *local_8i;
    S_00428FFC_mC *local_4i;

    local_Ck = arg2->f00;
    if (local_Ck) {
        local_14n = local_Ck->f2C;
        if (local_14n) {
            local_4i = local_Ck->f14;
            local_8i = func_0066FB56(0, local_4i, local_14n->f6C);
            if (local_8i) {
                if (!arg0) {
                    func_00689A29(arg2->f80, arg1);
                }
                if (arg2->f04 <= 7) {
                    local_18a = 3;
                } else {
                    local_18a = 4;
                }
                switch (arg2->f04) {
                case 0:
                case 8:
                    local_20c = local_8i->f08;
                    local_1Cc = local_8i->f0C;
                    for (local_10o = 0; local_10o < local_18a; local_10o++) {
                        *(int *)local_20c = *(int *)((char *)arg2 + local_10o * 12 + 12);
                        *(int *)((char *)local_20c + 4) = *(int *)((char *)arg2 + local_10o * 12 + 16);
                        *(int *)((char *)local_20c + 8) = *(int *)((char *)arg2 + local_10o * 12 + 20);
                        *(int *)((char *)local_20c + 12) = *(int *)((char *)arg2 + local_10o * 4 + 108);
                        local_20c->f10 = (S_00428FFC_mC *)*(int *)((char *)arg2 + local_10o * 4 + 92);
                        local_1Cc += 32;
                        local_20c++;
                    }
                    break;
                case 1:
                case 9:
                    local_28e = local_8i->f08;
                    local_24b = local_8i->f0C;
                    for (local_10o = 0; local_10o < local_18a; local_10o++) {
                        *(int *)local_28e = *(int *)((char *)arg2 + local_10o * 12 + 12);
                        *(int *)((char *)local_28e + 4) = *(int *)((char *)arg2 + local_10o * 12 + 16);
                        *(int *)((char *)local_28e + 8) = *(int *)((char *)arg2 + local_10o * 12 + 20);
                        local_28e->f0C = 0.0f;
                        local_28e->f10 = (S_00428FFC_mC *)*(int *)((char *)arg2 + local_10o * 4 + 92);
                        local_24b += 32;
                        local_28e++;
                    }
                    break;
                case 2:
                case 10:
                    local_30d = local_8i->f08;
                    local_2Ch = local_8i->f0C;
                    for (local_10o = 0; local_10o < local_18a; local_10o++) {
                        *(int *)local_30d = *(int *)((char *)arg2 + local_10o * 12 + 12);
                        *(int *)((char *)local_30d + 4) = *(int *)((char *)arg2 + local_10o * 12 + 16);
                        *(int *)((char *)local_30d + 8) = *(int *)((char *)arg2 + local_10o * 12 + 20);
                        *(int *)((char *)local_30d + 12) = *(int *)((char *)arg2 + local_10o * 4 + 108);
                        local_30d->f10 = (S_00428FFC_mC *)*(int *)((char *)arg2 + local_10o * 4 + 92);
                        local_2Ch += 32;
                        local_30d++;
                    }
                    break;
                case 3:
                case 11:
                    local_38e = local_8i->f08;
                    local_34g = local_8i->f0C;
                    for (local_10o = 0; local_10o < local_18a; local_10o++) {
                        *(int *)local_38e = *(int *)((char *)arg2 + local_10o * 12 + 12);
                        *(int *)((char *)local_38e + 4) = *(int *)((char *)arg2 + local_10o * 12 + 16);
                        *(int *)((char *)local_38e + 8) = *(int *)((char *)arg2 + local_10o * 12 + 20);
                        local_38e->f0C = 0.0f;
                        local_38e->f10 = (S_00428FFC_mC *)*(int *)((char *)arg2 + local_10o * 4 + 92);
                        local_34g += 32;
                        local_38e++;
                    }
                    break;
                case 4:
                case 6:
                case 12:
                case 14:
                    local_40h = local_8i->f08;
                    local_3Cl = local_8i->f0C;
                    for (local_10o = 0; local_10o < local_18a; local_10o++) {
                        *(int *)local_40h = *(int *)((char *)arg2 + local_10o * 12 + 12);
                        *(int *)((char *)local_40h + 4) = *(int *)((char *)arg2 + local_10o * 12 + 16);
                        *(int *)((char *)local_40h + 8) = *(int *)((char *)arg2 + local_10o * 12 + 20);
                        *(int *)((char *)local_40h + 12) = *(int *)((char *)arg2 + local_10o * 4 + 108);
                        local_40h->f10 = (S_00428FFC_mC *)*(int *)((char *)arg2 + local_10o * 4 + 92);
                        *(int *)((char *)local_40h + 24) = *(int *)((char *)arg2 + local_10o * 8 + 60);
                        *(int *)((char *)local_40h + 28) = *(int *)((char *)arg2 + local_10o * 8 + 64);
                        local_3Cl += 32;
                        local_40h++;
                    }
                    break;
                case 5:
                case 7:
                case 13:
                case 15:
                    local_48i = local_8i->f08;
                    local_44j = local_8i->f0C;
                    for (local_10o = 0; local_10o < local_18a; local_10o++) {
                        *(int *)local_48i = *(int *)((char *)arg2 + local_10o * 12 + 12);
                        *(int *)((char *)local_48i + 4) = *(int *)((char *)arg2 + local_10o * 12 + 16);
                        *(int *)((char *)local_48i + 8) = *(int *)((char *)arg2 + local_10o * 12 + 20);
                        local_48i->f0C = 0.0f;
                        local_48i->f10 = (S_00428FFC_mC *)*(int *)((char *)arg2 + local_10o * 4 + 92);
                        *(int *)((char *)local_48i + 24) = *(int *)((char *)arg2 + local_10o * 8 + 60);
                        *(int *)((char *)local_48i + 28) = *(int *)((char *)arg2 + local_10o * 8 + 64);
                        local_44j += 32;
                        local_48i++;
                    }
                }
                func_0066FB04(0, local_4i, local_14n->f6C);
            }
        }
    }
}

/* @draft 0x006715EB ff7 func_006715EB */
S_00428FFC_mC *func_006715EB(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_14i;
    S_00428FFC_mC *local_10d;
    S_00428FFC_mC *local_Cf;
    S_00428FFC_mC *local_8f;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0 && *(int *)((char *)arg0 + 44)) {
        local_8f = (S_00428FFC_mC *)*(int *)((char *)arg0 + 44);
        if (*(int *)((char *)arg0 + 4)) {
            local_Cf = local_8f->f6C;
            local_14i = func_006A1035((S_006A118A_C *)*(int *)((char *)local_8f + 4));
            local_10d = local_14i;
            if (local_10d) {
                local_10d->f04 = arg0->f00;
                local_10d->f08 = 0.0f;
                *(int *)local_10d = (int)arg0;
                local_4i = func_0068DF60((S_0068DF60_8 *)(*(int *)((char *)arg0 + 20) + 20), (S_0068DF60_C *)*(int *)((char *)*(int *)((char *)arg0 + 20) + 40));
                if (local_4i) {
                    local_4i->f04 = 3e-45f;
                    *(int *)((char *)local_4i + 8) = (int)local_10d;
                }
            }
        }
    }
    return local_4i;
}

/* @draft 0x006716A4 ff7 func_006716A4 */
S_006027DB_mC *func_006716A4(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, S_00428FFC_mC *arg7)
{
    int local_20k;
    float local_1Cl;
    float local_18g;
    float local_14e;
    float local_10c;
    int local_Ch;
    S_00428FFC_mC *local_8g;
    S_00428FFC_mC *local_4i;

    local_8g = 0;
    local_4i = func_006715EB(arg7);
    if (local_4i) {
        local_Ch = 0x3f800000;
        local_20k = 0;
        local_8g = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
        local_18g = (float)arg0;
        local_1Cl = (float)arg1;
        local_10c = (float)arg2;
        local_14e = (float)arg3;
        *(int *)((char *)local_8g + local_20k * 12 + 12) = *(int *)&local_18g;
        *(int *)((char *)local_8g + local_20k * 12 + 16) = *(int *)&local_1Cl;
        *(int *)((char *)local_8g + local_20k * 12 + 20) = arg6;
        *(int *)((char *)local_8g + local_20k * 4 + 92) = arg4;
        *(int *)((char *)local_8g + local_20k * 4 + 108) = local_Ch;
        local_20k++;
        *(int *)((char *)local_8g + local_20k * 12 + 12) = *(int *)&local_18g;
        *(float *)((char *)local_8g + local_20k * 12 + 16) = local_1Cl + local_14e;
        *(int *)((char *)local_8g + local_20k * 12 + 20) = arg6;
        *(int *)((char *)local_8g + local_20k * 4 + 92) = arg4;
        *(int *)((char *)local_8g + local_20k * 4 + 108) = local_Ch;
        local_20k++;
        *(float *)((char *)local_8g + local_20k * 12 + 12) = local_18g + local_10c;
        *(int *)((char *)local_8g + local_20k * 12 + 16) = *(int *)&local_1Cl;
        *(int *)((char *)local_8g + local_20k * 12 + 20) = arg6;
        *(int *)((char *)local_8g + local_20k * 4 + 92) = arg4;
        *(int *)((char *)local_8g + local_20k * 4 + 108) = local_Ch;
        local_20k++;
        *(float *)((char *)local_8g + local_20k * 12 + 12) = local_18g + local_10c;
        *(float *)((char *)local_8g + local_20k * 12 + 16) = local_1Cl + local_14e;
        *(int *)((char *)local_8g + local_20k * 12 + 20) = arg6;
        *(int *)((char *)local_8g + local_20k * 4 + 92) = arg4;
        *(int *)((char *)local_8g + local_20k * 4 + 108) = local_Ch;
    }
    return (S_006027DB_mC *)local_8g;
}

/* @draft 0x0067184F ff7 func_0067184F */
S_00428FFC_mC *func_0067184F(int arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5, S_00428FFC_mC *arg6, S_00428FFC_mC *arg7, int arg8, S_00428FFC_mC *arg9, S_00428FFC_mC *arg10)
{
    int local_20k;
    float local_1Cl;
    float local_18g;
    float local_14e;
    float local_10c;
    int local_Ch;
    S_00428FFC_mC *local_8g;
    S_00428FFC_mC *local_4i;

    local_8g = 0;
    local_4i = func_006715EB(arg10);
    if (local_4i) {
        local_Ch = 0x3f800000;
        local_20k = 0;
        local_8g = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
        local_18g = (float)arg0;
        local_1Cl = (float)arg1;
        local_10c = (float)arg2;
        local_14e = (float)arg3;
        *(int *)((char *)local_8g + local_20k * 12 + 12) = *(int *)&local_18g;
        *(int *)((char *)local_8g + local_20k * 12 + 16) = *(int *)&local_1Cl;
        *(int *)((char *)local_8g + local_20k * 12 + 20) = (int)arg9;
        *(int *)((char *)local_8g + local_20k * 4 + 92) = (int)arg4;
        *(int *)((char *)local_8g + local_20k * 4 + 108) = local_Ch;
        local_20k++;
        *(int *)((char *)local_8g + local_20k * 12 + 12) = *(int *)&local_18g;
        *(float *)((char *)local_8g + local_20k * 12 + 16) = local_1Cl + local_14e;
        *(int *)((char *)local_8g + local_20k * 12 + 20) = (int)arg9;
        *(int *)((char *)local_8g + local_20k * 4 + 92) = (int)arg5;
        *(int *)((char *)local_8g + local_20k * 4 + 108) = local_Ch;
        local_20k++;
        *(float *)((char *)local_8g + local_20k * 12 + 12) = local_18g + local_10c;
        *(int *)((char *)local_8g + local_20k * 12 + 16) = *(int *)&local_1Cl;
        *(int *)((char *)local_8g + local_20k * 12 + 20) = (int)arg9;
        *(int *)((char *)local_8g + local_20k * 4 + 92) = (int)arg6;
        *(int *)((char *)local_8g + local_20k * 4 + 108) = local_Ch;
        local_20k++;
        *(float *)((char *)local_8g + local_20k * 12 + 12) = local_18g + local_10c;
        *(float *)((char *)local_8g + local_20k * 12 + 16) = local_1Cl + local_14e;
        *(int *)((char *)local_8g + local_20k * 12 + 20) = (int)arg9;
        *(int *)((char *)local_8g + local_20k * 4 + 92) = (int)arg7;
        *(int *)((char *)local_8g + local_20k * 4 + 108) = local_Ch;
    }
    return local_8g;
}

/* @draft 0x006719FA ff7 func_006719FA */
S_007711EE_mC *func_006719FA(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, S_00428FFC_mC *arg11)
{
    float local_3Cn;
    float local_38g;
    float local_34i;
    int local_30f;
    float local_2Cj;
    float local_28;
    float local_24e;
    float local_20b;
    float local_1Cf;
    float local_18p;
    float local_14a;
    float local_10n;
    float local_Cj;
    S_00428FFC_mC *local_8h;
    S_00428FFC_mC *local_4i;

    local_8h = 0;
    local_4i = func_006715EB(arg11);
    if (local_4i) {
        local_18p = (float)arg4 * arg11->f24;
        local_1Cf = (float)arg5 * arg11->f28;
        local_14a = (float)arg6 * arg11->f24;
        local_10n = (float)arg7 * arg11->f28;
        local_30f = 0;
        local_8h = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
        if (arg8 & 0x10000) {
            local_24e = local_18p;
            local_20b = local_18p + local_14a;
        } else {
            local_20b = local_18p;
            local_24e = local_18p + local_14a;
        }
        if (arg8 & 0x20000) {
            local_Cj = local_1Cf;
            local_3Cn = local_1Cf + local_10n;
        } else {
            local_3Cn = local_1Cf;
            local_Cj = local_1Cf + local_10n;
        }
        local_2Cj = (float)arg0;
        local_28 = (float)arg1;
        local_38g = (float)arg2 + local_2Cj;
        local_34i = (float)arg3 + local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_2Cj;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = arg9;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = -1;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_20b;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_3Cn;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = arg10;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_2Cj;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_34i;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = arg9;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = -1;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_20b;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_Cj;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = arg10;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_38g;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = arg9;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = -1;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_24e;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_3Cn;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = arg10;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_38g;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_34i;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = arg9;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = -1;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_24e;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_Cj;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = arg10;
        local_8h->f80 = (S_00428FFC_mC *)(arg8 & 0xff);
    }
    return (S_007711EE_mC *)local_8h;
}

/* @draft 0x00671C9F ff7 func_00671C9F */
S_007711EE_mC *func_00671C9F(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, S_00428FFC_mC *arg10, int arg11, S_00428FFC_mC *arg12)
{
    float local_3Cn;
    float local_38g;
    float local_34i;
    int local_30f;
    float local_2Cj;
    float local_28;
    float local_24e;
    float local_20b;
    float local_1Cf;
    float local_18p;
    float local_14a;
    float local_10n;
    float local_Cj;
    S_00428FFC_mC *local_8h;
    S_00428FFC_mC *local_4i;

    local_8h = 0;
    local_4i = func_006715EB(arg12);
    if (local_4i) {
        local_18p = (float)arg4 * arg12->f24;
        local_1Cf = (float)arg5 * arg12->f28;
        local_14a = (float)arg6 * arg12->f24;
        local_10n = (float)arg7 * arg12->f28;
        local_30f = 0;
        local_8h = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
        if (arg9 & 0x10000) {
            local_24e = local_18p;
            local_20b = local_18p + local_14a;
        } else {
            local_20b = local_18p;
            local_24e = local_18p + local_14a;
        }
        if (arg9 & 0x20000) {
            local_Cj = local_1Cf;
            local_3Cn = local_1Cf + local_10n;
        } else {
            local_3Cn = local_1Cf;
            local_Cj = local_1Cf + local_10n;
        }
        local_2Cj = (float)arg0;
        local_28 = (float)arg1;
        local_38g = (float)arg2 + local_2Cj;
        local_34i = (float)arg3 + local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_2Cj;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = (int)arg10;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = arg8;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_20b;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_3Cn;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = arg11;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_2Cj;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_34i;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = (int)arg10;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = arg8;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_20b;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_Cj;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = arg11;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_38g;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = (int)arg10;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = arg8;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_24e;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_3Cn;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = arg11;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_38g;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_34i;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = (int)arg10;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = arg8;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_24e;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_Cj;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = arg11;
        local_8h->f80 = (S_00428FFC_mC *)(arg9 & 0xff);
    }
    return (S_007711EE_mC *)local_8h;
}

/* @draft 0x00671F41 ff7 func_00671F41 */
S_00428FFC_mC *func_00671F41(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, S_00428FFC_mC *arg8, S_00428FFC_mC *arg9, S_00428FFC_mC *arg10, S_00428FFC_mC *arg11, int arg12, S_00428FFC_mC *arg13, S_00428FFC_mC *arg14, S_00428FFC_mC *arg15)
{
    float local_3Cn;
    float local_38g;
    float local_34i;
    int local_30f;
    float local_2Cj;
    float local_28;
    float local_24e;
    float local_20b;
    float local_1Cf;
    float local_18p;
    float local_14a;
    float local_10n;
    float local_Cj;
    S_00428FFC_mC *local_8h;
    S_00428FFC_mC *local_4i;

    local_8h = 0;
    local_4i = func_006715EB(arg15);
    if (local_4i) {
        local_18p = (float)arg4 * arg15->f24;
        local_1Cf = (float)arg5 * arg15->f28;
        local_14a = (float)arg6 * arg15->f24;
        local_10n = (float)arg7 * arg15->f28;
        local_30f = 0;
        local_8h = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
        if (arg12 & 0x10000) {
            local_24e = local_18p;
            local_20b = local_18p + local_14a;
        } else {
            local_20b = local_18p;
            local_24e = local_18p + local_14a;
        }
        if (arg12 & 0x20000) {
            local_Cj = local_1Cf;
            local_3Cn = local_1Cf + local_10n;
        } else {
            local_3Cn = local_1Cf;
            local_Cj = local_1Cf + local_10n;
        }
        local_2Cj = (float)arg0;
        local_28 = (float)arg1;
        local_38g = (float)arg2 + local_2Cj;
        local_34i = (float)arg3 + local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_2Cj;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = (int)arg13;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = (int)arg8;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_20b;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_3Cn;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = (int)arg14;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_2Cj;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_34i;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = (int)arg13;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = (int)arg9;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_20b;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_Cj;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = (int)arg14;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_38g;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_28;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = (int)arg13;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = (int)arg10;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_24e;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_3Cn;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = (int)arg14;
        local_30f++;
        *(int *)((char *)local_8h + local_30f * 12 + 12) = *(int *)&local_38g;
        *(int *)((char *)local_8h + local_30f * 12 + 16) = *(int *)&local_34i;
        *(int *)((char *)local_8h + local_30f * 12 + 20) = (int)arg13;
        *(int *)((char *)local_8h + local_30f * 4 + 92) = (int)arg11;
        *(int *)((char *)local_8h + local_30f * 8 + 60) = *(int *)&local_24e;
        *(int *)((char *)local_8h + local_30f * 8 + 64) = *(int *)&local_Cj;
        *(int *)((char *)local_8h + local_30f * 4 + 108) = (int)arg14;
        local_8h->f80 = (S_00428FFC_mC *)(arg12 & 0xff);
    }
    return local_8h;
}

/* @draft 0x006721E3 ff7 func_006721E3 */
S_00428FFC_mC *func_006721E3(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, S_00428FFC_mC *arg6, int arg7, S_00428FFC_mC *arg8, S_00428FFC_mC *arg9)
{
    int local_10i;
    int local_Cd;
    S_00428FFC_mC *local_8e;
    S_00428FFC_mC *local_4i;

    local_8e = 0;
    local_4i = func_006715EB(arg9);
    if (local_4i) {
        local_Cd = 0x3f800000;
        local_10i = 0;
        local_8e = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
        *(float *)((char *)local_8e + local_10i * 12 + 12) = (float)arg0;
        *(float *)((char *)local_8e + local_10i * 12 + 16) = (float)arg1;
        *(int *)((char *)local_8e + local_10i * 12 + 20) = (int)arg8;
        *(int *)((char *)local_8e + local_10i * 4 + 92) = (int)arg6;
        *(int *)((char *)local_8e + local_10i * 4 + 108) = local_Cd;
        local_10i++;
        *(float *)((char *)local_8e + local_10i * 12 + 12) = (float)arg2;
        *(float *)((char *)local_8e + local_10i * 12 + 16) = (float)arg3;
        *(int *)((char *)local_8e + local_10i * 12 + 20) = (int)arg8;
        *(int *)((char *)local_8e + local_10i * 4 + 92) = (int)arg6;
        *(int *)((char *)local_8e + local_10i * 4 + 108) = local_Cd;
        local_10i++;
        *(float *)((char *)local_8e + local_10i * 12 + 12) = (float)arg4;
        *(float *)((char *)local_8e + local_10i * 12 + 16) = (float)arg5;
        *(int *)((char *)local_8e + local_10i * 12 + 20) = (int)arg8;
        *(int *)((char *)local_8e + local_10i * 4 + 92) = (int)arg6;
        *(int *)((char *)local_8e + local_10i * 4 + 108) = local_Cd;
    }
    return local_8e;
}

/* @draft 0x00672317 ff7 func_00672317 */
S_00428FFC_mC *func_00672317(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, S_00428FFC_mC *arg6, S_00428FFC_mC *arg7, S_00428FFC_mC *arg8, int arg9, S_00428FFC_mC *arg10, S_00428FFC_mC *arg11)
{
    int local_10i;
    int local_Cd;
    S_00428FFC_mC *local_8e;
    S_00428FFC_mC *local_4i;

    local_8e = 0;
    local_4i = func_006715EB(arg11);
    if (local_4i) {
        local_Cd = 0x3f800000;
        local_10i = 0;
        local_8e = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
        *(float *)((char *)local_8e + local_10i * 12 + 12) = (float)arg0;
        *(float *)((char *)local_8e + local_10i * 12 + 16) = (float)arg1;
        *(int *)((char *)local_8e + local_10i * 12 + 20) = (int)arg10;
        *(int *)((char *)local_8e + local_10i * 4 + 92) = (int)arg6;
        *(int *)((char *)local_8e + local_10i * 4 + 108) = local_Cd;
        local_10i++;
        *(float *)((char *)local_8e + local_10i * 12 + 12) = (float)arg2;
        *(float *)((char *)local_8e + local_10i * 12 + 16) = (float)arg3;
        *(int *)((char *)local_8e + local_10i * 12 + 20) = (int)arg10;
        *(int *)((char *)local_8e + local_10i * 4 + 92) = (int)arg7;
        *(int *)((char *)local_8e + local_10i * 4 + 108) = local_Cd;
        local_10i++;
        *(float *)((char *)local_8e + local_10i * 12 + 12) = (float)arg4;
        *(float *)((char *)local_8e + local_10i * 12 + 16) = (float)arg5;
        *(int *)((char *)local_8e + local_10i * 12 + 20) = (int)arg10;
        *(int *)((char *)local_8e + local_10i * 4 + 92) = (int)arg8;
        *(int *)((char *)local_8e + local_10i * 4 + 108) = local_Cd;
    }
    return local_8e;
}

/* @draft 0x0067244B ff7 func_0067244B */
S_00428FFC_mC *func_0067244B(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, S_00428FFC_mC *arg6, S_005F42BB_m4 *arg7, S_00428FFC_mC *arg8, S_005F42BB_m4 *arg9, S_00428FFC_mC *arg10, S_005F42BB_m4 *arg11, u8 arg12, S_00428FFC_mC *arg13, S_00428FFC_mC *arg14, S_00428FFC_mC *arg15)
{
    int local_Cb;
    S_00428FFC_mC *local_8;
    S_00428FFC_mC *local_4i;

    local_8 = 0;
    local_4i = func_006715EB(arg15);
    if (local_4i) {
        local_Cb = 0;
        local_8 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
        *(float *)((char *)local_8 + local_Cb * 12 + 12) = (float)arg0;
        *(float *)((char *)local_8 + local_Cb * 12 + 16) = (float)arg1;
        *(int *)((char *)local_8 + local_Cb * 12 + 20) = (int)arg13;
        *(int *)((char *)local_8 + local_Cb * 4 + 92) = -1;
        *(int *)((char *)local_8 + local_Cb * 8 + 60) = (int)arg6;
        *(int *)((char *)local_8 + local_Cb * 8 + 64) = (int)arg7;
        *(int *)((char *)local_8 + local_Cb * 4 + 108) = (int)arg14;
        local_Cb++;
        *(float *)((char *)local_8 + local_Cb * 12 + 12) = (float)arg2;
        *(float *)((char *)local_8 + local_Cb * 12 + 16) = (float)arg3;
        *(int *)((char *)local_8 + local_Cb * 12 + 20) = (int)arg13;
        *(int *)((char *)local_8 + local_Cb * 4 + 92) = -1;
        *(int *)((char *)local_8 + local_Cb * 8 + 60) = (int)arg8;
        *(int *)((char *)local_8 + local_Cb * 8 + 64) = (int)arg9;
        *(int *)((char *)local_8 + local_Cb * 4 + 108) = (int)arg14;
        local_Cb++;
        *(float *)((char *)local_8 + local_Cb * 12 + 12) = (float)arg4;
        *(float *)((char *)local_8 + local_Cb * 12 + 16) = (float)arg5;
        *(int *)((char *)local_8 + local_Cb * 12 + 20) = (int)arg13;
        *(int *)((char *)local_8 + local_Cb * 4 + 92) = -1;
        *(int *)((char *)local_8 + local_Cb * 8 + 60) = (int)arg10;
        *(int *)((char *)local_8 + local_Cb * 8 + 64) = (int)arg11;
        *(int *)((char *)local_8 + local_Cb * 4 + 108) = (int)arg14;
        local_8->f80 = (S_00428FFC_mC *)arg12;
    }
    return local_8;
}

/* @draft 0x006725DB ff7 func_006725DB */
void func_006725DB(S_006725DB_8 *arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_006715EB(arg1);
    if (local_4i) {
        arg0->f00 = (S_005EF440_m4 *)((int)local_4i + 12);
        arg0->f04 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 8);
    }
}

/* @draft 0x0067260F ff7 func_0067260F */
int func_0067260F(S_0067260F_8 *arg0, S_0067260F_C *arg1)
{
    S_0067260F_m8 *local_8a;
    int local_4i;

    local_4i = 0;
    if (arg1 && arg1->f0C) {
        arg0->f00 = arg1->f00;
        if (arg1->f0C->f14) {
            local_8a = arg1->f0C->f14->f84;
            if (local_8a) {
                arg0->f04 = local_8a->f30;
                arg0->f08 = local_8a->f3C;
                arg0->f0C = local_8a->f40;
                local_4i = 1;
            }
        } else {
            arg0->f08 = 0;
            arg0->f0C = 0;
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x006726A8 ff7 func_006726A8 */
void func_006726A8(int arg0, S_006726A8_C *arg1, S_00428FFC_mC *arg2)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = arg2;
    if (local_4i) {
        for (local_8a = 0; local_8a < arg0; local_8a++) {
            arg1->f00 = 0;
            arg1->f04 = 0;
            arg1->f08 = local_4i->f30;
            arg1->f0C = 0x3f800000;
            arg1->f10 = -1;
            arg1->f14 = -0x1000000;
            arg1->f18 = 0;
            arg1->f1C = 0;
            arg1++;
        }
    }
}

/* @draft 0x00672734 ff7 func_00672734 */
void func_00672734(S_00428FFC_mC *arg0, S_00672734_C *arg1)
{
    S_00428FFC_mC *local_8a;
    S_006726A8_C *local_4i;

    local_8a = arg0;
    if (local_8a && arg1) {
        local_4i = arg1->f10;
        func_006726A8((int)local_8a->f34 * 4, local_4i, arg0);
    }
}

/* @draft 0x00672773 ff7 func_00672773 */
void func_00672773(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_006A0D80((S_006A118A_C *)arg0->f38);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 0x922);
    }
}

/* @draft 0x006727A3 ff7 func_006727A3 */
S_00428FFC_mC *func_006727A3(int arg0, int arg1, int arg2, int arg3, int arg4, S_00428FFC_mC *arg5, int arg6, S_00673C7E_8 *arg7, int arg8, S_00428FFC_mC *arg9)
{
    S_00428FFC_mC *local_24k;
    S_00428FFC_mC *local_20i;
    int local_1Cj[2];
    int local_14e;
    int local_10c;
    S_00428FFC_mC *local_Ch;
    S_00428FFC_mC *local_8g;
    S_00428FFC_mC *local_4i;

    local_8g = func_00670A6F(arg6, 17, arg7, (char *)arg8, arg9);
    if (local_8g) {
        local_Ch = func_0065FA29(1, 60, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 0x931);
        if (local_Ch) {
            *(int *)local_Ch = arg0;
            *(int *)((char *)local_Ch + 4) = arg1;
            local_Ch->f08 = (float)arg0;
            local_Ch->f0C = (float)arg1;
            if (func_0067260F((S_0067260F_8 *)(int)local_1Cj, (S_0067260F_C *)local_8g)) {
                *(int *)((char *)local_Ch + 16) = local_14e;
                *(int *)((char *)local_Ch + 20) = local_10c;
                local_Ch->f18 = 1.0f / (float)local_14e;
                local_Ch->f1C = 1.0f / (float)local_10c;
                local_Ch->f20 = (S_00428FFC_mC *)arg2;
                *(int *)((char *)local_Ch + 36) = arg3;
                local_Ch->f28 = (float)arg2 * local_Ch->f18;
                local_Ch->f2C = (float)arg3 * local_Ch->f1C;
                local_Ch->f30 = arg5;
                local_Ch->f34 = (S_00428FFC_mC *)arg4;
                local_4i = local_Ch;
                local_Ch->f38 = func_006A0DD8(128, arg4 * 128, 0, local_4i, (S_00428FFC_mC *)(int)func_00672734);
                if (arg7->f00 & 0x200000) {
                    local_20i = local_Ch;
                    local_8g->f08 = 1e-45f;
                    local_8g->f20 = func_0065FA29(4, 32, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 0x955);
                    local_24k = local_8g->f20;
                    if (local_24k) {
                        func_006726A8(4, (S_006726A8_C *)local_24k, local_20i);
                    }
                }
                *(int *)((char *)local_8g + 28) = (int)local_Ch;
            }
        }
    }
    return local_8g;
}

/* @draft 0x00672936 ff7 func_00672936 */
void func_00672936(int arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4)
{
    S_00428FFC_mC *local_40j;
    float local_3Cn;
    float local_38g;
    float local_34i;
    float local_30f;
    S_00672936_m2C *local_2Cj;
    S_00428FFC_mC *local_28;
    S_00428FFC_mC *local_24e;
    float local_20b;
    S_00428FFC_mC *local_1Cf;
    float local_18p;
    float local_14a;
    float local_10n;
    S_00428FFC_mC *local_Cj;
    float local_8h;
    float local_4i;

    if (arg4) {
        if (*(int *)((char *)arg4 + 8)) {
            local_24e = (S_00428FFC_mC *)*(int *)((char *)arg4 + 28);
            local_2Cj = (S_00672936_m2C *)arg4->f20;
            *(int *)((char *)*(int *)((char *)arg4 + 20) + 84) = (int)local_2Cj;
            if (local_2Cj) {
                local_30f = (float)arg2 * local_24e->f18;
                local_34i = (float)arg3 * local_24e->f1C;
                local_8h = (float)arg0;
                local_4i = (float)arg1;
                local_2Cj->f00 = (S_00428FFC_mC *)*(int *)&local_8h;
                local_2Cj->f04 = (S_00428FFC_mC *)*(int *)&local_4i;
                local_2Cj->f18 = (S_00428FFC_mC *)*(int *)&local_30f;
                local_2Cj->f1C = (S_00428FFC_mC *)*(int *)&local_34i;
                local_2Cj++;
                local_18p = local_8h + local_24e->f08;
                local_20b = local_4i + local_24e->f0C;
                local_10n = local_30f + local_24e->f28;
                local_14a = local_34i + local_24e->f2C;
                local_2Cj->f00 = (S_00428FFC_mC *)*(int *)&local_8h;
                local_2Cj->f04 = (S_00428FFC_mC *)*(int *)&local_20b;
                local_2Cj->f18 = (S_00428FFC_mC *)*(int *)&local_30f;
                local_2Cj->f1C = (S_00428FFC_mC *)*(int *)&local_14a;
                local_2Cj++;
                local_2Cj->f00 = (S_00428FFC_mC *)*(int *)&local_18p;
                local_2Cj->f04 = (S_00428FFC_mC *)*(int *)&local_4i;
                local_2Cj->f18 = (S_00428FFC_mC *)*(int *)&local_10n;
                local_2Cj->f1C = (S_00428FFC_mC *)*(int *)&local_34i;
                local_2Cj++;
                local_2Cj->f00 = (S_00428FFC_mC *)*(int *)&local_18p;
                local_2Cj->f04 = (S_00428FFC_mC *)*(int *)&local_20b;
                local_2Cj->f18 = (S_00428FFC_mC *)*(int *)&local_10n;
                local_2Cj->f1C = (S_00428FFC_mC *)*(int *)&local_14a;
            }
            func_006A2050((S_00428FFC_mC *)*(int *)((char *)arg4 + 20), func_00675C8B());
        } else {
            local_Cj = func_006715EB(arg4);
            local_24e = (S_00428FFC_mC *)*(int *)((char *)arg4 + 28);
            if (local_Cj && local_24e) {
                local_40j = func_006A1035((S_006A118A_C *)local_24e->f38);
                local_1Cf = local_40j;
                if (local_1Cf) {
                    local_38g = (float)arg2 * local_24e->f18;
                    local_3Cn = (float)arg3 * local_24e->f1C;
                    local_28 = (S_00428FFC_mC *)*(int *)((char *)local_Cj + 8);
                    local_28->f7C = local_1Cf;
                    local_28->f80 = 0;
                    local_8h = (float)arg0;
                    local_4i = (float)arg1;
                    local_1Cf->f00 = local_8h;
                    local_1Cf->f04 = local_4i;
                    local_1Cf->f18 = local_38g;
                    local_1Cf->f1C = local_3Cn;
                    *(int *)&local_1Cf += 32;
                    local_18p = local_8h + local_24e->f08;
                    local_20b = local_4i + local_24e->f0C;
                    local_10n = local_38g + local_24e->f28;
                    local_14a = local_3Cn + local_24e->f2C;
                    local_1Cf->f00 = local_8h;
                    local_1Cf->f04 = local_20b;
                    local_1Cf->f18 = local_38g;
                    local_1Cf->f1C = local_14a;
                    *(int *)&local_1Cf += 32;
                    local_1Cf->f00 = local_18p;
                    local_1Cf->f04 = local_4i;
                    local_1Cf->f18 = local_10n;
                    local_1Cf->f1C = local_3Cn;
                    *(int *)&local_1Cf += 32;
                    local_1Cf->f00 = local_18p;
                    local_1Cf->f04 = local_20b;
                    local_1Cf->f18 = local_10n;
                    local_1Cf->f1C = local_14a;
                }
            }
        }
    }
}

/* @draft 0x00672BFC ff7 func_00672BFC */
void func_00672BFC(int arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5)
{
    S_00428FFC_mC *local_40j;
    float local_3Cn;
    float local_38g;
    float local_34i;
    float local_30f;
    S_00672BFC_m2C *local_2Cj;
    S_00428FFC_mC *local_28;
    S_00428FFC_mC *local_24e;
    float local_20b;
    S_00428FFC_mC *local_1Cf;
    float local_18p;
    float local_14a;
    float local_10n;
    S_00428FFC_mC *local_Cj;
    float local_8h;
    float local_4i;

    if (arg5) {
        if (*(int *)((char *)arg5 + 8)) {
            local_24e = (S_00428FFC_mC *)*(int *)((char *)arg5 + 28);
            local_2Cj = (S_00672BFC_m2C *)arg5->f20;
            *(int *)((char *)*(int *)((char *)arg5 + 20) + 84) = (int)local_2Cj;
            if (local_2Cj) {
                local_30f = (float)arg2 * local_24e->f18;
                local_34i = (float)arg3 * local_24e->f1C;
                local_8h = (float)arg0;
                local_4i = (float)arg1;
                local_2Cj->f00 = (S_00428FFC_mC *)*(int *)&local_8h;
                local_2Cj->f04 = (S_00428FFC_mC *)*(int *)&local_4i;
                local_2Cj->f18 = (S_00428FFC_mC *)*(int *)&local_30f;
                local_2Cj->f1C = (S_00428FFC_mC *)*(int *)&local_34i;
                local_2Cj++;
                local_18p = local_8h + local_24e->f08;
                local_20b = local_4i + local_24e->f0C;
                local_10n = local_30f + local_24e->f28;
                local_14a = local_34i + local_24e->f2C;
                local_2Cj->f00 = (S_00428FFC_mC *)*(int *)&local_8h;
                local_2Cj->f04 = (S_00428FFC_mC *)*(int *)&local_20b;
                local_2Cj->f18 = (S_00428FFC_mC *)*(int *)&local_30f;
                local_2Cj->f1C = (S_00428FFC_mC *)*(int *)&local_14a;
                local_2Cj++;
                local_2Cj->f00 = (S_00428FFC_mC *)*(int *)&local_18p;
                local_2Cj->f04 = (S_00428FFC_mC *)*(int *)&local_4i;
                local_2Cj->f18 = (S_00428FFC_mC *)*(int *)&local_10n;
                local_2Cj->f1C = (S_00428FFC_mC *)*(int *)&local_34i;
                local_2Cj++;
                local_2Cj->f00 = (S_00428FFC_mC *)*(int *)&local_18p;
                local_2Cj->f04 = (S_00428FFC_mC *)*(int *)&local_20b;
                local_2Cj->f18 = (S_00428FFC_mC *)*(int *)&local_10n;
                local_2Cj->f1C = (S_00428FFC_mC *)*(int *)&local_14a;
            }
            func_006A2050((S_00428FFC_mC *)*(int *)((char *)arg5 + 20), func_00675C8B());
        } else {
            local_Cj = func_006715EB(arg5);
            local_24e = (S_00428FFC_mC *)*(int *)((char *)arg5 + 28);
            if (local_Cj && local_24e) {
                local_40j = func_006A1035((S_006A118A_C *)local_24e->f38);
                local_1Cf = local_40j;
                if (local_1Cf) {
                    local_38g = (float)arg2 * local_24e->f18;
                    local_3Cn = (float)arg3 * local_24e->f1C;
                    local_28 = (S_00428FFC_mC *)*(int *)((char *)local_Cj + 8);
                    local_28->f7C = local_1Cf;
                    local_28->f80 = arg4;
                    local_8h = (float)arg0;
                    local_4i = (float)arg1;
                    local_1Cf->f00 = local_8h;
                    local_1Cf->f04 = local_4i;
                    local_1Cf->f18 = local_38g;
                    local_1Cf->f1C = local_3Cn;
                    *(int *)&local_1Cf += 32;
                    local_18p = local_8h + local_24e->f08;
                    local_20b = local_4i + local_24e->f0C;
                    local_10n = local_38g + local_24e->f28;
                    local_14a = local_3Cn + local_24e->f2C;
                    local_1Cf->f00 = local_8h;
                    local_1Cf->f04 = local_20b;
                    local_1Cf->f18 = local_38g;
                    local_1Cf->f1C = local_14a;
                    *(int *)&local_1Cf += 32;
                    local_1Cf->f00 = local_18p;
                    local_1Cf->f04 = local_4i;
                    local_1Cf->f18 = local_10n;
                    local_1Cf->f1C = local_3Cn;
                    *(int *)&local_1Cf += 32;
                    local_1Cf->f00 = local_18p;
                    local_1Cf->f04 = local_20b;
                    local_1Cf->f18 = local_10n;
                    local_1Cf->f1C = local_14a;
                }
            }
        }
    }
}

/* @draft 0x00672EC1 ff7 func_00672EC1 */
void func_00672EC1(int arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5)
{
    S_00428FFC_mC *local_34k;
    float local_30;
    float local_2Cl;
    S_00428FFC_mC *local_28f;
    S_00428FFC_mC *local_24d;
    float local_20e;
    S_00428FFC_mC *local_1Ce;
    float local_18c;
    float local_14a;
    float local_10n;
    S_00428FFC_mC *local_Cj;
    float local_8h;
    float local_4i;

    if (arg5) {
        local_Cj = func_006715EB(arg5);
        local_24d = (S_00428FFC_mC *)*(int *)((char *)arg5 + 28);
        if (local_Cj && local_24d) {
            local_34k = func_006A1035((S_006A118A_C *)local_24d->f38);
            local_1Ce = local_34k;
            if (local_1Ce) {
                local_2Cl = (float)arg2 * local_24d->f18;
                local_30 = (float)arg3 * local_24d->f1C;
                local_28f = (S_00428FFC_mC *)*(int *)((char *)local_Cj + 8);
                local_28f->f7C = local_1Ce;
                local_28f->f80 = 0;
                local_8h = (float)arg0;
                local_4i = (float)arg1;
                local_1Ce->f00 = local_8h;
                local_1Ce->f04 = local_4i;
                *(int *)((char *)local_1Ce + 8) = (int)arg4;
                local_1Ce->f18 = local_2Cl;
                local_1Ce->f1C = local_30;
                *(int *)&local_1Ce += 32;
                local_18c = local_8h + local_24d->f08;
                local_20e = local_4i + local_24d->f0C;
                local_10n = local_2Cl + local_24d->f28;
                local_14a = local_30 + local_24d->f2C;
                local_1Ce->f00 = local_8h;
                local_1Ce->f04 = local_20e;
                *(int *)((char *)local_1Ce + 8) = (int)arg4;
                local_1Ce->f18 = local_2Cl;
                local_1Ce->f1C = local_14a;
                *(int *)&local_1Ce += 32;
                local_1Ce->f00 = local_18c;
                local_1Ce->f04 = local_4i;
                *(int *)((char *)local_1Ce + 8) = (int)arg4;
                local_1Ce->f18 = local_10n;
                local_1Ce->f1C = local_30;
                *(int *)&local_1Ce += 32;
                local_1Ce->f00 = local_18c;
                local_1Ce->f04 = local_20e;
                *(int *)((char *)local_1Ce + 8) = (int)arg4;
                local_1Ce->f18 = local_10n;
                local_1Ce->f1C = local_14a;
            }
        }
    }
}

/* @draft 0x00673061 ff7 func_00673061 */
void func_00673061(int arg0, int arg1, float arg2, float arg3, S_00428FFC_mC *arg4)
{
    S_00428FFC_mC *local_2C;
    S_00428FFC_mC *local_28h;
    S_00428FFC_mC *local_24f;
    float local_20g;
    S_00428FFC_mC *local_1Ch;
    float local_18b;
    float local_14p;
    float local_10a;
    S_00428FFC_mC *local_Cj;
    float local_8h;
    float local_4i;

    if (arg4) {
        local_Cj = func_006715EB(arg4);
        local_24f = (S_00428FFC_mC *)*(int *)((char *)arg4 + 28);
        if (local_Cj && local_24f) {
            local_2C = func_006A1035((S_006A118A_C *)local_24f->f38);
            local_1Ch = local_2C;
            if (local_1Ch) {
                local_28h = (S_00428FFC_mC *)*(int *)((char *)local_Cj + 8);
                local_28h->f7C = local_1Ch;
                local_28h->f80 = 0;
                local_8h = (float)arg0;
                local_4i = (float)arg1;
                local_1Ch->f00 = local_8h;
                local_1Ch->f04 = local_4i;
                local_1Ch->f18 = arg2;
                local_1Ch->f1C = arg3;
                *(int *)&local_1Ch += 32;
                local_18b = local_8h + local_24f->f08;
                local_20g = local_4i + local_24f->f0C;
                local_10a = arg2 + local_24f->f28;
                local_14p = arg3 + local_24f->f2C;
                local_1Ch->f00 = local_8h;
                local_1Ch->f04 = local_20g;
                local_1Ch->f18 = arg2;
                local_1Ch->f1C = local_14p;
                *(int *)&local_1Ch += 32;
                local_1Ch->f00 = local_18b;
                local_1Ch->f04 = local_4i;
                local_1Ch->f18 = local_10a;
                local_1Ch->f1C = arg3;
                *(int *)&local_1Ch += 32;
                local_1Ch->f00 = local_18b;
                local_1Ch->f04 = local_20g;
                local_1Ch->f18 = local_10a;
                local_1Ch->f1C = local_14p;
            }
        }
    }
}

/* @draft 0x006731C5 ff7 func_006731C5 */
void func_006731C5(int arg0, int arg1, float arg2, float arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5)
{
    S_00428FFC_mC *local_2C;
    S_00428FFC_mC *local_28h;
    S_00428FFC_mC *local_24f;
    float local_20g;
    S_00428FFC_mC *local_1Ch;
    float local_18b;
    float local_14p;
    float local_10a;
    S_00428FFC_mC *local_Cj;
    float local_8h;
    float local_4i;

    if (arg5) {
        local_Cj = func_006715EB(arg5);
        local_24f = (S_00428FFC_mC *)*(int *)((char *)arg5 + 28);
        if (local_Cj && local_24f) {
            local_2C = func_006A1035((S_006A118A_C *)local_24f->f38);
            local_1Ch = local_2C;
            if (local_1Ch) {
                local_28h = (S_00428FFC_mC *)*(int *)((char *)local_Cj + 8);
                local_28h->f7C = local_1Ch;
                local_28h->f80 = 0;
                local_8h = (float)arg0;
                local_4i = (float)arg1;
                local_1Ch->f00 = local_8h;
                local_1Ch->f04 = local_4i;
                *(int *)((char *)local_1Ch + 8) = (int)arg4;
                local_1Ch->f18 = arg2;
                local_1Ch->f1C = arg3;
                *(int *)&local_1Ch += 32;
                local_18b = local_8h + local_24f->f08;
                local_20g = local_4i + local_24f->f0C;
                local_10a = arg2 + local_24f->f28;
                local_14p = arg3 + local_24f->f2C;
                local_1Ch->f00 = local_8h;
                local_1Ch->f04 = local_20g;
                *(int *)((char *)local_1Ch + 8) = (int)arg4;
                local_1Ch->f18 = arg2;
                local_1Ch->f1C = local_14p;
                *(int *)&local_1Ch += 32;
                local_1Ch->f00 = local_18b;
                local_1Ch->f04 = local_4i;
                *(int *)((char *)local_1Ch + 8) = (int)arg4;
                local_1Ch->f18 = local_10a;
                local_1Ch->f1C = arg3;
                *(int *)&local_1Ch += 32;
                local_1Ch->f00 = local_18b;
                local_1Ch->f04 = local_20g;
                *(int *)((char *)local_1Ch + 8) = (int)arg4;
                local_1Ch->f18 = local_10a;
                local_1Ch->f1C = local_14p;
            }
        }
    }
}

/* @draft 0x0067334D ff7 func_0067334D */
int func_0067334D(int arg0, int arg1, S_00428FFC_mC *arg2, int arg3, S_00428FFC_mC *arg4)
{
    int local_4i;

    local_4i = 0;
    if (arg4 && (*(int *)((char *)arg4 + 12) && *(int *)((char *)*(int *)((char *)arg4 + 12) + 20))) {
        local_4i = func_00687A3F(arg0, (S_00428FFC_mC *)arg1, arg2, arg3, (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)arg4 + 12) + 20));
    }
    return local_4i;
}

/* @draft 0x0067339F ff7 func_0067339F */
void func_0067339F(int arg0, S_00428FFC_mC *arg1)
{
    S_0069F135_m28 *local_18;
    int local_14g;
    S_0069F135_m28 *local_10e;
    int local_Cg;
    S_0068DC65_m8 *local_8g;
    S_0040AA70_m8 *local_4i;

    if (arg0 && arg1) {
        local_4i = func_00675C8B();
        for (local_Cg = 0; local_Cg < *(int *)((char *)arg1 + 16); local_Cg++) {
            local_8g = func_0066FB56(local_Cg, arg1, local_4i);
            if (local_8g) {
                local_10e = local_8g->f08;
                for (local_14g = 0; local_14g < local_8g->f04; local_14g++) {
                    local_18 = local_10e;
                    ((int (*)(int, int))arg0)(local_14g, (int)local_18);
                    local_10e++;
                }
                func_0066FB04(local_Cg, arg1, local_4i);
            }
        }
    }
}

/* @draft 0x0067345D ff7 func_0067345D */
void func_0067345D(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    S_0069F135_m28 *local_2C;
    S_0069F135_m28 *local_28h;
    int local_24f;
    S_0069F135_m28 *local_20g;
    int local_1Ch;
    S_0069F135_m28 *local_18b;
    int local_14p;
    int local_10a;
    S_0068DC65_m8 *local_Cj;
    S_0040AA70_m8 *local_8h;
    S_0068DC65_m8 *local_4i;

    if (arg0 && arg1) {
        local_8h = func_00675C8B();
        if (*(int *)((char *)arg1 + 16) == *(int *)((char *)arg2 + 16)) {
            for (local_10a = 0; local_10a < *(int *)((char *)arg1 + 16); local_10a++) {
                local_Cj = func_0066FB56(local_10a, arg1, local_8h);
                local_4i = func_0066FB56(local_10a, arg2, local_8h);
                if (local_Cj && local_4i) {
                    if (local_Cj->f04 == local_4i->f04) {
                        local_18b = local_Cj->f08;
                        local_20g = local_4i->f08;
                        local_14p = local_4i->f14;
                        for (local_1Ch = 0; local_1Ch < local_Cj->f04; local_1Ch++) {
                            local_2C = local_18b;
                            local_28h = local_20g;
                            local_24f = local_14p;
                            ((int (*)(int, int, int, int))arg0)(local_1Ch, (int)local_2C, local_24f, (int)local_28h);
                            local_18b++;
                        }
                    } else {
                        break;
                    }
                }
                if (local_Cj) {
                    func_0066FB04(local_10a, arg1, local_8h);
                }
                if (local_4i) {
                    func_0066FB04(local_10a, arg2, local_8h);
                }
            }
        }
    }
}

/* @draft 0x006735AA ff7 func_006735AA */
void func_006735AA(int arg0, S_00428FFC_mC *arg1)
{
    S_0069F135_m28 *local_20k;
    int local_1Cl;
    int local_18g;
    S_0069F135_m28 *local_14e;
    int local_10c;
    int local_Ch;
    S_0068DC65_m8 *local_8g;
    S_0040AA70_m8 *local_4i;

    if (arg0 && arg1) {
        local_4i = func_00675C8B();
        for (local_Ch = 0; local_Ch < *(int *)((char *)arg1 + 16); local_Ch++) {
            local_8g = func_0066FB56(local_Ch, arg1, local_4i);
            if (local_8g && local_8g->f10) {
                local_14e = local_8g->f08;
                local_10c = local_8g->f14;
                for (local_18g = 0; local_18g < local_8g->f04; local_18g++) {
                    local_20k = local_14e;
                    local_1Cl = local_10c;
                    ((int (*)(int, int, int))arg0)(local_8g->f10[local_18g], local_1Cl, (int)local_20k);
                    local_10c += 12;
                    local_14e++;
                }
            }
            if (local_8g) {
                func_0066FB04(local_Ch, arg1, local_4i);
            }
        }
    }
}

/* @draft 0x006736A0 ff7 func_006736A0 */
void func_006736A0(S_006736A0_8 *arg0)
{
    s16 *local_44i;
    int local_40k;
    int local_3Ck;
    int local_38h;
    int local_34f;
    s16 *local_30g;
    S_0040AA70_m8 *local_2Cg;
    s16 *local_28e;
    int local_24b;
    s16 *local_20c;
    int local_1Cc;
    int local_18a;
    S_005F42BB_m4 *local_14n;
    s16 *local_10o;
    int local_Ck;
    int local_8i;
    s16 *local_4i;

    if (!arg0->f14 && !arg0->f18) {
        local_18a = (int)arg0->f0C * (int)arg0->f2C;
        local_14n = arg0->f10;
        local_Ck = (int)arg0->f28 - (int)arg0->f0C * (int)arg0->f2C;
        local_1Cc = 0;
        local_10o = arg0->f30;
        local_8i = (int)local_10o + arg0->f04 * (int)arg0->f2C + arg0->f08 * (int)arg0->f28;
        local_4i = arg0->fB4;
        func_0069A57B(local_18a, (int)local_14n, local_Ck, local_1Cc, local_8i, (int)local_4i);
    } else if ((int)arg0->f2C == 2) {
        local_2Cg = func_00675C8B();
        local_40k = arg0->f04 + (int)arg0->f0C * arg0->f14;
        local_34f = arg0->f08 + (int)arg0->f10 * arg0->f18;
        local_24b = ((int)arg0->f28 >> 1) * arg0->f18;
        local_28e = arg0->f30;
        *(int *)&local_28e += (arg0->f04 + arg0->f08 * ((int)arg0->f28 >> 1)) * 2;
        local_20c = arg0->fB4;
        for (local_3Ck = arg0->f08; local_3Ck < local_34f; local_3Ck += arg0->f18) {
            local_30g = local_28e;
            local_44i = local_20c;
            if (local_3Ck < (int)local_2Cg->f958) {
                for (local_38h = arg0->f04; local_38h < local_40k; local_38h += arg0->f14) {
                    if (local_38h < (int)local_2Cg->f954) {
                        *local_44i = *local_30g;
                    } else {
                        *local_44i = 0;
                    }
                    *(int *)&local_30g += arg0->f14 * 2;
                    local_44i++;
                }
            } else {
                for (local_38h = arg0->f04; local_38h < local_40k; local_38h += arg0->f14) {
                    *local_44i = 0;
                    local_44i++;
                }
            }
            *(int *)&local_28e += local_24b * 2;
            *(int *)&local_20c += (int)arg0->f0C * 2;
        }
    }
}

/* @draft 0x006738D6 ff7 func_006738D6 */
S_00428FFC_mC *func_006738D6(S_006736A0_8 *arg0)
{
    S_00428FFC_mC *local_18;
    S_0040AA70_m8 *local_14g;
    int local_10e;
    S_00428FFC_mC *local_Cg;
    int local_8g;
    S_006738D6_m4 *local_4i;

    local_10e = 1;
    local_Cg = 0;
    if (arg0) {
        local_14g = func_00675C8B();
        local_Cg = func_0068743A();
        if (local_Cg) {
            if (arg0->f1C) {
                local_Cg->f08 = 1e-45f;
                local_Cg->fCC = 1;
            }
            local_Cg->f14 = 6e-45f;
            local_Cg->f18 = 1.1e-44f;
            local_Cg->f1C = 0.0f;
            local_Cg->f20 = 0;
            local_Cg->f24 = 2.2e-44f;
            local_Cg->f28 = 4.5e-44f;
            local_4i = 0;
            switch (arg0->f00) {
            case 0:
            case 1:
                local_4i = (S_006738D6_m4 *)((int)local_14g + 0x79c);
                break;
            case 2:
                local_4i = (S_006738D6_m4 *)((int)arg0 + 52);
            }
            if (local_4i) {
                local_Cg->fD4 = (S_00428FFC_mC *)func_0065F871((int)arg0->f0C * (int)arg0->f10 * (int)local_4i->f2C, "C:\\lib\\src\\graphics\\dx_sfx.cpp", 0xc7b);
                if (local_Cg->fD4) {
                    arg0->fB4 = (s16 *)local_Cg->fD4;
                    local_Cg->f38 = local_4i->f28;
                    *(Block128 *)((char *)local_Cg + 60) = *(Block128 *)local_4i;
                    local_Cg->f3C = arg0->f0C;
                    local_Cg->f40 = arg0->f10;
                    local_Cg->f44 = local_4i->f2C;
                    local_Cg->f48 = 0;
                    switch (arg0->f00) {
                    case 0:
                    case 1:
                        if (!arg0->f00) {
                            local_8g = 0;
                        } else {
                            local_8g = 1;
                        }
                        arg0->f20 = local_4i->f00;
                        arg0->f24 = local_4i->f04;
                        arg0->f2C = local_4i->f2C;
                        arg0->f28 = local_4i->f08;
                        arg0->f30 = local_4i->f0C;
                        if (local_14g->fA60 == 1) {
                            local_18 = local_14g->f930;
                            if (*(int *)((char *)local_18 + 16)) {
                                arg0->f28 = (S_00428FFC_mC *)*(int *)((char *)local_18 + 36);
                                arg0->f30 = (s16 *)*(int *)((char *)local_18 + 44);
                            }
                        }
                        if (func_00660010(local_8g)) {
                            func_006736A0(arg0);
                            local_10e = 0;
                            func_0066003E(local_8g);
                        }
                        break;
                    case 2:
                        func_006736A0(arg0);
                        local_10e = 0;
                    }
                }
            }
        }
        if (local_10e) {
            func_00687306(local_Cg);
            local_Cg = 0;
        }
    }
    return local_Cg;
}

/* @draft 0x00673B65 ff7 func_00673B65 */
void func_00673B65(int arg0)
{
    func_0065FBC2(184, arg0);
}

/* @draft 0x00673B7B ff7 func_00673B7B */
S_00428FFC_mC *func_00673B7B(int arg0, int arg1, int arg2, S_006736A0_8 *arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5)
{
    int local_84g;
    S_00428FFC_mC *local_80;
    S_00673C7E_8 *local_7Ce;
    S_00428FFC_mC *local_78l;
    int local_74l[29];

    local_80 = 0;
    local_84g = 0;
    local_7Ce = (S_00673C7E_8 *)(int)local_74l;
    func_00673D06(arg1, local_7Ce);
    local_7Ce->f00 |= 4;
    if (arg2) {
        local_7Ce->f2C |= 2;
    }
    local_7Ce->f18 = arg4;
    local_78l = func_006738D6(arg3);
    if (local_78l) {
        local_7Ce->f28 = local_78l;
        local_80 = func_00670A6F(1, arg0, local_7Ce, (char *)local_84g, arg5);
        if (local_80) {
            switch (arg3->f00) {
            case 0:
            case 1:
                local_80->f18 = 1e-45f;
            }
        }
    }
    return local_80;
}

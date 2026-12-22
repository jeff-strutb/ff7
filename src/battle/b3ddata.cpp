#include "game.h"

/* @draft 0x00428470 ff7 func_00428470 */
P_00824EA0 *func_00428470(int arg0, S_00428FFC_mC *arg1)
{
    P_00824EA0 *local_4i;

    local_4i = 0;
    if (arg1) {
        switch (arg0) {
        case 1:
            local_4i = (P_00824EA0 *)*(int *)((char *)arg1 + 16);
            break;
        case 2:
            local_4i = (P_00824EA0 *)*(int *)((char *)arg1 + 20);
            break;
        case 3:
            local_4i = (P_00824EA0 *)*(int *)((char *)arg1 + 24);
            break;
        case 4:
            local_4i = (P_00824EA0 *)*(int *)((char *)arg1 + 40);
            break;
        case 5:
            local_4i = (P_00824EA0 *)*(int *)((char *)arg1 + 44);
            break;
        case 6:
            local_4i = (P_00824EA0 *)arg1->f30;
            break;
        case 7:
            local_4i = (P_00824EA0 *)arg1->f34;
        }
    }
    return local_4i;
}

/* @draft 0x00428510 ff7 func_00428510 */
S_00428FFC_mC *func_00428510(int arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg1) {
        switch (arg0) {
        case 1:
            local_4i = (S_00428FFC_mC *)*(int *)((char *)arg1 + 28);
            break;
        case 2:
            local_4i = arg1->f20;
            break;
        case 3:
            local_4i = (S_00428FFC_mC *)*(int *)((char *)arg1 + 36);
            break;
        case 4:
            local_4i = (S_00428FFC_mC *)*(int *)((char *)arg1 + 40);
            break;
        case 5:
            local_4i = (S_00428FFC_mC *)*(int *)((char *)arg1 + 44);
            break;
        case 6:
            local_4i = arg1->f30;
            break;
        case 7:
            local_4i = arg1->f34;
        }
    }
    return local_4i;
}

/* @draft 0x004286A0 ff7 func_004286A0 */
void func_004286A0(S_00428FFC_mC *arg0)
{
    S_00673C7E_8 *local_F0b;
    int local_ECb[6];
    S_00428FFC_mC *local_D4m;
    int local_D0o;
    int unused_CCi;
    int local_C8i;
    int unused_C4c;
    int local_C0i;
    int unused_BCd[17];
    int local_78j[29];
    S_00428FFC_mC *local_4i;

    if (arg0) {
        local_4i = arg0->f4C;
        if (local_4i) {
            local_F0b = (S_00673C7E_8 *)(int)local_78j;
            func_00673D06(1, local_F0b);
            local_F0b->f10 = (S_00428FFC_mC *)1;
            local_F0b->f1C |= 1;
            local_F0b->f18 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24);
            local_F0b->f24 = (S_00428FFC_mC *)func_005DFD61();
            local_F0b->f50 |= 1;
            local_F0b->f54 |= ~0xdbdbdb;
            *(int *)((char *)arg0 + 16) = (int)func_00670A6F(1, 13, local_F0b, "SEFFECT1.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            *(int *)((char *)arg0 + 20) = (int)func_00670A6F(1, 13, local_F0b, "SEFFECT2.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            *(int *)((char *)arg0 + 24) = (int)func_00670A6F(1, 13, local_F0b, "SEFFECT3.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            *(int *)((char *)arg0 + 28) = (int)func_00670A6F(1, 12, local_F0b, "SEFFECT1.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            arg0->f20 = func_00670A6F(1, 12, local_F0b, "SEFFECT2.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            *(int *)((char *)arg0 + 36) = (int)func_00670A6F(1, 12, local_F0b, "SEFFECT3.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            func_00673D06(4, (S_00673C7E_8 *)(int)local_ECb);
            local_C0i |= 2;
            local_D0o |= 1;
            local_D4m = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24);
            local_C8i = func_005DFEE9();
            func_006C546A((S_006C546A_8 *)((int)arg0 + 40), (S_00673C7E_8 *)(int)local_ECb, (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
        }
    }
}

/* @draft 0x004288F5 ff7 func_004288F5 */
void func_004288F5(S_00428FFC_mC *arg0)
{
    S_00673C7E_8 *local_F0p;
    int unused_ECi[29];
    int local_78o[29];
    S_00428FFC_mC *local_4i;

    if (arg0) {
        local_4i = arg0->f4C;
        if (local_4i) {
            local_F0p = (S_00673C7E_8 *)(int)local_78o;
            func_00673D06(1, local_F0p);
            local_F0p->f10 = (S_00428FFC_mC *)1;
            local_F0p->f1C |= 1;
            local_F0p->f18 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24);
            local_F0p->f24 = (S_00428FFC_mC *)func_005DFD61();
            local_F0p->f50 |= 1;
            local_F0p->f54 |= ~0xdbdbdb;
            *(int *)((char *)arg0 + 16) = (int)func_00670A6F(1, 13, local_F0p, "SEFFECT1.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            *(int *)((char *)arg0 + 20) = (int)func_00670A6F(1, 13, local_F0p, "SEFFECT2.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            *(int *)((char *)arg0 + 24) = (int)func_00670A6F(1, 13, local_F0p, "SEFFECT3.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            *(int *)((char *)arg0 + 28) = (int)func_00670A6F(1, 12, local_F0p, "SEFFECT1.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            arg0->f20 = func_00670A6F(1, 12, local_F0p, "SEFFECT2.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
            *(int *)((char *)arg0 + 36) = (int)func_00670A6F(1, 12, local_F0p, "SEFFECT3.TIM", (S_00428FFC_mC *)*(int *)((char *)local_4i + 20));
        }
    }
}

/* @draft 0x00428A82 ff7 func_00428A82 */
S_00428FFC_mC *func_00428A82(void)
{
    S_00428FFC_mC *local_3Cl;
    int local_38c;
    int local_34c[11];
    S_00428A82_m8 *local_8f;
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 0x4f4, "C:\\FF7\\src\\Battle\\b3ddata.cpp", 299);
    if (local_4i) {
        *(int *)((char *)local_4i + 4) = (int)func_005E00E3(0);
        *(int *)((char *)local_4i + 8) = (int)func_005E00E3(1);
        *(int *)((char *)local_4i + 12) = (int)func_005E00C4(0, 6, "MARK.DAT", 0);
        local_8f = (S_00428A82_m8 *)(int)local_34c;
        func_0065FBC2(44, (int)local_8f);
        local_8f->f00 = 1;
        local_8f->f04 = 50;
        local_8f->f08 = 100;
        local_8f->f0C = 100;
        local_8f->f10 = 128;
        local_8f->f14 = 1;
        local_8f->f18 = 100;
        local_8f->f1C = 0;
        if (D_007B70DC) {
            local_8f->f20 = 1;
        } else {
            local_8f->f20 = 0;
        }
        local_8f->f24 = 3;
        local_8f->f28 = 0;
        local_38c = 50;
        local_3Cl = func_00688E28((S_00428FFC_mC *)local_38c, local_8f);
        if (local_3Cl) {
            local_4i->f4C = local_3Cl;
            if (func_0066B9FE((S_00428FFC_mC *)*(int *)((char *)local_3Cl + 24), (S_00428FFC_mC *)*(int *)((char *)local_3Cl + 20))) {
            } else {
                func_006648F0("BATTLE ERROR: COULD NOT CREATE PRIMITIVE SYSTEM \n");
            }
            func_004286A0(local_4i);
        } else {
            func_006648F0("BATTLE ERROR: COULD NOT CREATE RENDER SYSTEM LIST \n");
        }
        D_0099F688 = local_4i;
        func_005C0110();
        func_00438580();
    }
    func_00429715();
    return local_4i;
}

/* @draft 0x00428C09 ff7 func_00428C09 */
void func_00428C09(S_00428C09_8 *arg0)
{
    if (arg0) {
        func_0066B978();
        func_005E0170(arg0->f50);
        arg0->f50 = 0;
        FUN_004285B0(arg0);
        func_00688D57(arg0->f4C);
        arg0->f4C = 0;
        func_00673D8D(arg0->f0C, func_00675C8B());
        arg0->f0C = 0;
        func_00673D8D(arg0->f08, func_00675C8B());
        arg0->f08 = 0;
        func_00673D8D(arg0->f04, func_00675C8B());
        arg0->f04 = 0;
        func_005E2E70(arg0->f00);
        arg0->f00 = 0;
        func_0065F610((int)arg0, "C:\\FF7\\src\\Battle\\b3ddata.cpp", 433);
    }
}

/* @draft 0x00428CE5 ff7 func_00428CE5 */
S_0042E49E_m4 *func_00428CE5(S_00428CE5_8 *arg0)
{
    S_0042E49E_m4 *local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = arg0->f04;
    }
    return local_4i;
}

/* @draft 0x00428D06 ff7 func_00428D06 */
int func_00428D06(int *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0 && (*arg0 && *(int *)((char *)*arg0 + 8))) {
        local_4i = *(int *)*(int *)((char *)*arg0 + 8);
    }
    return local_4i;
}

/* @draft 0x00428D3E ff7 func_00428D3E */
S_0042E49E_m4 *func_00428D3E(int *arg0)
{
    S_0042E49E_m4 *local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = func_00428CE5((S_00428CE5_8 *)*arg0);
    }
    return local_4i;
}

/* @draft 0x00428D67 ff7 func_00428D67 */
void func_00428D67(int arg0, S_00428FFC_mC *arg1, int *arg2)
{
    S_00673C7E_8 *local_188k;
    int local_184[50];
    int local_BCn[17];
    S_005DFD30_8 *local_78l;
    int local_74l[29];

    local_188k = (S_00673C7E_8 *)(int)local_74l;
    func_00673C7E(local_188k);
    local_188k->f00 |= 0x2000000;
    local_188k->f50 |= 2;
    local_188k->f50 |= 4;
    *(int *)((char *)local_188k + 88) |= 1;
    *(int *)((char *)local_188k + 88) |= 2;
    local_188k->f70 |= 0x8000;
    local_78l = (S_005DFD30_8 *)(int)local_BCn;
    func_005DFD30(local_78l);
    func_00429982(arg0, 1, local_78l, local_188k);
    if (arg2) {
        sprintf((int)local_184, (int)"STAGE%02d.DAT", (int)arg1);
        if (local_78l->f28 || !local_78l->f2C) {
            *arg2 = (int)func_005E2EB9(arg1, local_78l, local_188k, (S_00428FFC_mC *)(int)local_184);
        }
        if (local_78l->f2C) {
            func_005E2E70((S_00428FFC_mC *)*arg2);
            *arg2 = (int)func_005E1B36(arg0, arg1, local_78l, local_188k, (S_00428FFC_mC *)(int)local_184);
        }
    }
}

/* @draft 0x00428EC9 ff7 func_00428EC9 */
void func_00428EC9(void)
{
    int local_4i;

    func_0068283B(4, (S_0068280E_8 *)((int)D_0099F688 + 84));
    for (local_4i = 0; local_4i < 7; local_4i++) {
        func_005E0170((int *)D_00BEC968[local_4i]);
        D_00BEC968[local_4i] = 0;
    }
    func_0065FBC2(0x10d38, (int)&D_00BD2828[0].f00);
    func_0065FBC2(0x488, (int)&D_00BE3A70[0].f00);
    func_0065FBC2(624, (int)&D_00BEE220[0].f00);
    func_0065FBC2(78, (int)&D_00BF7518[0]);
    func_0065FBC2(10, (int)&D_00BD2758[0]);
    D_00BF756C = 0;
    D_00BE3A68 = 0;
    D_00BD2798 = 0;
    D_00BE44A4 = 0;
    D_00BEE798 = 0;
    D_00BF7570 = 0;
    D_00BEE748 = 0;
    D_00BD2768 = 0;
    func_00428C09((S_00428C09_8 *)D_0099F688);
    D_0099F688 = 0;
}

/* @draft 0x00428FD4 ff7 func_00428FD4 */
void func_00428FD4(void)
{
    S_00428FFC_mC *local_4i;

    if (D_0099F688) {
        local_4i = D_0099F688->f4C;
        func_00689061(local_4i);
    }
}

/* @draft 0x00428FFC ff7 func_00428FFC */
void func_00428FFC(int arg0, int arg1)
{
    S_00428FFC_mC *local_Cb;
    S_00428FFC_mC *local_8;
    S_0040AA70_m8 *local_4i;

    local_Cb = D_0099F688;
    if (local_Cb) {
        local_4i = func_00675C8B();
        local_8 = local_Cb->f4C;
        switch (arg1) {
        case 0:
            func_0068908A(arg0, arg1, (S_0068900C_10 *)local_8);
            func_0066BC0E(arg1);
            func_006829A1(0, 4, (S_006829A1_m8 *)((int)local_Cb + 84));
            func_0066070A(2, 0, local_4i);
            func_0066070A(14, 1, local_4i);
            func_0066E00A((S_00428FFC_mC *)*(int *)((char *)local_Cb + 40), local_4i);
            func_0066E00A((S_00428FFC_mC *)*(int *)((char *)local_Cb + 44), local_4i);
            func_0066E00A(local_Cb->f30, local_4i);
            func_0066E00A(local_Cb->f34, local_4i);
            func_0066E00A(local_Cb->f38, local_4i);
            func_0066E00A(local_Cb->f3C, local_4i);
            func_0066070A(2, 1, local_4i);
            func_0066070A(14, 0, local_4i);
            break;
        case 1:
            func_0068908A(arg0, arg1, (S_0068900C_10 *)local_8);
            func_0068B135((S_00428FFC_mC *)*(int *)((char *)local_Cb + 8), local_4i);
            func_0066BC0E(arg1);
            func_0066E00A(local_Cb->f48, local_4i);
            func_006829A1(1, 4, (S_006829A1_m8 *)((int)local_Cb + 84));
            func_0066070A(14, 1, local_4i);
            func_0066E00A((S_00428FFC_mC *)local_Cb->f40, local_4i);
            func_0066E00A(local_Cb->f44, local_4i);
            func_0066093A(*(int *)((char *)local_Cb + 16), local_4i);
            func_0066093A(*(int *)((char *)local_Cb + 20), local_4i);
            func_0066093A(*(int *)((char *)local_Cb + 24), local_4i);
            func_0066E00A((S_00428FFC_mC *)*(int *)((char *)local_Cb + 28), local_4i);
            func_0066E00A(local_Cb->f20, local_4i);
            func_0066E00A((S_00428FFC_mC *)*(int *)((char *)local_Cb + 36), local_4i);
            func_0066070A(14, 0, local_4i);
            break;
        case 2:
            func_0068908A(arg0, arg1, (S_0068900C_10 *)local_8);
            func_0066BC0E(arg1);
            break;
        case 3:
            func_0068908A(arg0, arg1, (S_0068900C_10 *)local_8);
            func_0066BC0E(arg1);
        }
    }
}

/* @draft 0x00429292 ff7 func_00429292 */
void func_00429292(void)
{
    if (D_0099F688) {
        func_00689141(0, D_0099F688->f4C);
    }
}

/* @draft 0x004292B3 ff7 func_004292B3 */
int func_004292B3(int arg0)
{
    int local_4i;

    local_4i = arg0 >> 4;
    if (local_4i >= 256) {
        local_4i = 0;
    } else {
        local_4i = 255 - local_4i;
    }
    return local_4i;
}

/* @draft 0x004292E4 ff7 func_004292E4 */
void func_004292E4(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_005E0170(arg0->f50);
        arg0->f50 = 0;
    }
}

/* @draft 0x00429308 ff7 func_00429308 */
void func_00429308(int *arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        func_004292E4(arg1);
        arg1->f50 = arg0;
    }
}

/* @draft 0x00429328 ff7 func_00429328 */
void func_00429328(int arg0, int arg1, S_00663133_8 *arg2)
{
    S_0066118F_C *local_4i;

    if (arg1 == -1) {
        *(Block30 *)arg2 = *(Block30 *)((char *)D_00BD24E0 + arg0 * 64);
    } else {
        local_4i = (S_0066118F_C *)((int)D_00BD366C + arg0 * 0x1aec + arg1 * 64);
        func_0066118F(arg2, local_4i);
    }
}

/* @draft 0x0042937D ff7 func_0042937D */
int func_0042937D(int arg0)
{
    float local_1Ck;
    S_00428FFC_mC *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    S_00428FFC_mC *local_4i;

    local_Ch = 0;
    local_8g = D_00BD2828[arg0].fBA0;
    local_4i = (S_00428FFC_mC *)D_00BD2828[arg0].fBA8;
    if (local_4i) {
        local_18f = 0;
        if (D_00BD2828[arg0].f1AC4) {
            local_14d = 8;
        } else {
            local_14d = 52;
        }
        local_10c = D_00BD2828[arg0].fBA4 + local_14d;
        if (D_00BD2828[arg0].f1AC4) {
            if (local_10c >= 0 && local_10c < *(int *)((char *)local_4i + 16)) {
                local_18f = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_4i + 20) + local_10c * 4);
            }
        } else if (local_10c >= 0 && local_10c < *(int *)((char *)local_4i + 8)) {
            local_18f = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_4i + 12) + local_10c * 4);
        }
        if (local_18f) {
            *(int *)&local_1Ck = *(int *)((char *)*(int *)((char *)*(int *)((char *)local_18f + 20) + D_00BD2828[arg0].fBA0 * 8) + 8);
            local_Ch = (int)(local_1Ck * 11.377778f);
        }
    }
    return local_Ch;
}

/* @draft 0x00429486 ff7 func_00429486 */
void func_00429486(int arg0, int arg1)
{
    func_0065FBC2(arg0 * 16, arg1);
}

/* @draft 0x0042949E ff7 func_0042949E */
void func_0042949E(int arg0, int arg1, int arg2, S_0042976D_m4 *arg3)
{
    S_0042949E_mC *local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    for (local_8 = 0; local_8 < 3; local_8++) {
        if (D_00BE3A70[local_8].f0C & 1) {
            local_4i = 1;
        }
    }
    if (local_4i) {
        for (local_8 = arg2 - 1; local_8 >= 0; local_8--) {
            local_Cb = (S_0042949E_mC *)((int)arg3 + local_8 * 16);
            if (arg1 + local_8 != 3 && (local_Cb->f00 && (!D_0099F5C0[arg1 + local_8] && arg0 == local_Cb->f0C))) {
                if (arg0) {
                    func_006607EE(1, func_00675C8B());
                }
                func_0042F358(arg1 + local_8);
                if (local_Cb->f08) {
                    if (arg0) {
                        func_006607EE(1, func_00675C8B());
                    }
                    if (local_Cb->f04) {
                        func_004306DB(arg1 + local_8);
                    } else {
                        func_0043033C(arg1 + local_8);
                    }
                }
            }
        }
    } else {
        for (local_8 = 0; local_8 < arg2; local_8++) {
            local_Cb = (S_0042949E_mC *)((int)arg3 + local_8 * 16);
            if (arg1 + local_8 != 3 && (local_Cb->f00 && (!D_0099F5C0[arg1 + local_8] && arg0 == local_Cb->f0C))) {
                if (arg0) {
                    func_006607EE(1, func_00675C8B());
                }
                func_0042F358(arg1 + local_8);
                if (local_Cb->f08) {
                    if (arg0) {
                        func_006607EE(1, func_00675C8B());
                    }
                    if (local_Cb->f04) {
                        func_004306DB(arg1 + local_8);
                    } else {
                        func_0043033C(arg1 + local_8);
                    }
                }
            }
        }
    }
}

/* @draft 0x0042969D ff7 func_0042969D */
void func_0042969D(int arg0, int arg1, int arg2, S_0042976D_m4 *arg3)
{
    int local_4i;

    for (local_4i = 0; local_4i < arg2; local_4i++) {
        if (arg3->f00 && ((!D_0099F5C0[arg1 + local_4i] || D_00DB2454) && arg0 == arg3->f0C)) {
            if (arg0) {
                func_006607EE(1, func_00675C8B());
            }
            func_0042F358(arg1 + local_4i);
        }
    }
}

/* @draft 0x00429715 ff7 func_00429715 */
void func_00429715(void)
{
    func_00429486(10, (int)D_0099F5E8);
}

/* @draft 0x00429729 ff7 func_00429729 */
void func_00429729(int arg0)
{
    func_0042949E(arg0, 0, 10, (S_0042976D_m4 *)D_0099F5E8);
}

/* @draft 0x00429743 ff7 func_00429743 */
void func_00429743(int arg0)
{
    func_0042969D(arg0, 3, 1, (S_0042976D_m4 *)D_0099F618);
}

/* @draft 0x0042975D ff7 func_0042975D */
S_0042976D_m4 *func_0042975D(int arg0)
{
    return (S_0042976D_m4 *)(arg0 * 16 + (int)D_0099F5E8);
}

/* @draft 0x0042976D ff7 func_0042976D */
void func_0042976D(int arg0, int arg1, int arg2)
{
    S_0042976D_m4 *local_4i;

    D_0099F5C0[arg2] = 0;
    local_4i = func_0042975D(arg2);
    if (arg0) {
        local_4i->f00 = 1;
    } else {
        local_4i->f00 = 0;
    }
    if (local_4i->f00) {
        local_4i->f04 = arg1;
        if (D_00BD2828[arg2].f27 & 0x80) {
            local_4i->f08 = 1;
        } else {
            local_4i->f08 = 0;
        }
        if (D_00BD2828[arg2].f3F & 8) {
            local_4i->f0C = 1;
        } else {
            local_4i->f0C = 0;
        }
        if (local_4i->f0C) {
        } else {
            if (arg2 == 3) {
                func_0042969D(0, arg2, 1, local_4i);
            } else {
                func_0042949E(0, arg2, 1, local_4i);
            }
            D_0099F5C0[arg2] = 1;
        }
    }
}

/* @draft 0x00429868 ff7 func_00429868 */
void func_00429868(int arg0)
{
    if (D_0099F688 && (arg0 >= 0 && arg0 < 4)) {
        func_0068280E((S_0068280E_8 *)((int)D_0099F688 + arg0 * 292 + 84));
    }
}

/* @draft 0x0042989E ff7 func_0042989E */
S_004A9F41_m10 *func_0042989E(void)
{
    S_004A9F41_m10 *local_8a;
    S_0068287F_m8 *local_4i;

    local_8a = 0;
    if (D_0099F688) {
        local_4i = func_0068287F(4, (S_0068287F_m8 *)((int)D_0099F688 + 84));
        if (local_4i) {
            local_8a = (S_004A9F41_m10 *)((int)local_4i + 12);
            func_00682410(local_8a);
            local_8a->fD8 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688->f4C + 20);
            local_8a->fD4 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688->f4C + 24);
            local_8a->f114 = local_4i->f04;
        }
    }
    return local_8a;
}

/* @draft 0x00429924 ff7 func_00429924 */
S_00428FFC_mC *func_00429924(int arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (D_0099F688 && (arg0 >= 0 && arg0 < 4)) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + arg0 * 292 + 92);
    }
    return local_4i;
}

/* @draft 0x00429961 ff7 func_00429961 */
void func_00429961(void)
{
    if (D_0099F688) {
        func_006828F3(4, (S_0068280E_8 *)((int)D_0099F688 + 84));
    }
}

/* @draft 0x00429982 ff7 func_00429982 */
void func_00429982(int arg0, int arg1, S_005DFD30_8 *arg2, S_00673C7E_8 *arg3)
{
    S_00429982_m4 *local_4i;

    local_4i = (S_00429982_m4 *)(arg1 * 20 + (int)D_007B7FC8);
    arg2->f28 = local_4i->f00;
    if (arg0) {
        arg2->f28 = 1;
    }
    arg2->f2C = local_4i->f04;
    switch (arg1) {
    case 0:
    case 1:
    case 2:
        arg3->f44 = local_4i->f08;
        break;
    case 3:
    case 4:
    case 5:
        arg3->f44 = D_007B70DC;
    }
    arg3->f48 = local_4i->f0C;
    arg3->f4C = local_4i->f10;
}

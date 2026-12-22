#include "game.h"

/* @draft 0x005D94C0 ff7 func_005D94C0 */
void func_005D94C0(int arg0, int arg1, int arg2)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    D_00C309E8 = arg1;
    D_00C309EC = arg2;
    if (arg0 < 0) {
    } else {
        local_1Cj = D_0099C78C[arg0].f00;
        local_Ci = D_00999F52;
        local_8h = D_0099C768 & D_00999F4A;
        local_4i = D_0099C76A & D_00999F4A;
        local_24k = local_8h & ~local_Ci;
        local_10 = local_8h & local_Ci;
        local_20i = local_4i & ~local_Ci;
        local_14b = local_4i & local_Ci;
        if (func_005C7BC0(arg0)) {
            local_18e = local_24k;
            local_24k = local_20i;
            local_20i = local_18e;
            local_18e = local_10;
            local_10 = local_14b;
            local_14b = local_18e;
        }
        local_24k &= ~D_0099C3D6;
        D_0099C75C = 1 << arg0;
        D_0099C760 = local_20i;
        D_0099C762 = local_14b;
        D_0099C764 = local_24k;
        D_0099C766 = local_10;
        D_0099C75E = local_24k;
        D_0099C76C = D_00999F46 & D_0099C75A;
        D_0099C788 = D_00DB1E9C;
    }
}

/* @draft 0x005D960C ff7 func_005D960C */
void func_005D960C(s16 arg0, s16 arg1, s16 arg2)
{
    s16 local_18;
    u32 local_14g;
    u8 local_10e[4];
    u8 local_Cg[4];
    u8 local_8g[4];
    s16 local_4i[2];

    local_Cg[0] = 3;
    local_Cg[1] = 13;
    local_10e[0] = 56;
    local_10e[1] = 72;
    for (local_14g = 0; local_14g < 2; local_14g++) {
        if (arg1 == local_Cg[local_14g]) {
            arg2 -= local_10e[local_14g];
        }
    }
    if (arg1 == 32) {
        arg2 = func_005C7DEA(arg2);
    }
    local_18 = D_0099C75E;
    D_0099C78C[arg0].f18 = local_18;
    local_8g[0] = D_00C309E8;
    local_8g[2] = arg0;
    local_8g[3] = arg1;
    local_4i[0] = arg2;
    local_4i[1] = local_18;
    func_004324FA((S_004324FA_m4 *)(int)local_8g);
}

/* @draft 0x005D96CB ff7 func_005D96CB */
int func_005D96CB(int arg0)
{
    S_005D96CB_m8 *local_8a;
    int local_4i;

    local_4i = 0;
    if (arg0 < 0xffff) {
        local_8a = func_005DEFF0(arg0);
        if (local_8a) {
            local_4i = local_8a->f04;
        }
    }
    return local_4i;
}

/* @draft 0x005D9709 ff7 func_005D9709 */
void func_005D9709(int arg0, int arg1)
{
    switch (arg0) {
    case 0:
        D_0099C752 = D_00DB1EC4[arg1];
        break;
    case 1:
        D_00DB1EC4[arg1] = D_0099C752;
    }
}

/* @draft 0x005D9745 ff7 func_005D9745 */
void func_005D9745(int arg0, int arg1)
{
    int local_4i;

    D_0099A1C0[arg1].f0C = arg0;
    D_0099A1C0[arg1].f34 |= 1;
    D_0099C78C[arg0].f2C = D_0099C78C[arg1].f2C;
    D_0099C78C[arg0].f28 = D_0099C78C[arg1].f28;
    D_0099C78C[arg0].f00 = D_0099C78C[arg1].f00;
    D_0099C78C[arg0].f44 = D_0099C78C[arg1].f44;
    D_0099A1C0[arg0].f06 = D_0099A1C0[arg1].f06;
    D_0099A1C0[arg0].f28 = D_0099A1C0[arg1].f28;
    D_0099A1C0[arg0].f29 = D_0099A1C0[arg1].f29;
    for (local_4i = 0; local_4i < 16; local_4i++) {
        *(u8 *)((char *)D_0099A1C0 + arg0 * 68 + local_4i + 16) = *(u8 *)((char *)D_0099A1C0 + arg1 * 68 + local_4i + 16);
    }
    for (local_4i = 0; local_4i < 8; local_4i++) {
        *(u8 *)((char *)D_0099A1C0 + arg0 * 68 + local_4i + 32) = *(u8 *)((char *)D_0099A1C0 + arg1 * 68 + local_4i + 32);
    }
    func_00433932(arg0);
    func_005C7D20(arg0);
}

/* @draft 0x005D98B0 ff7 func_005D98B0 */
void func_005D98B0(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    D_00C30A14 = 0;
    if (D_0098E4BC->f20 == -1) {
    } else if (D_0098E4BC->fDC != -1) {
        func_005DBCB0(D_0098E4BC->fDC);
    } else {
        if (D_0098E4BC->f28 <= 32 && func_005DBDDF()) {
        } else {
            if (D_0098E4BC->fF0) {
                func_005CA940(D_0098E4BC->fF0);
            }
            D_0098E4BC->fEC = D_0098E4BC->f18;
            D_0098E4BC->fC4 = D_0098E4BC->f48;
            while (D_0098E4BC->fB4--) {
                for (local_4i = 0; local_4i < 8; local_4i++) {
                    if (*(u8 *)((char *)D_0098E4BC + local_4i + 208) != 255) {
                        local_Ch = *(u8 *)((char *)D_0098E4BC + local_4i + 208);
                        *(u8 *)((char *)D_0098E4BC + local_4i + 208) = 255;
                        D_0098E4BC->f2C = local_Ch & ~0x80;
                        D_0098E4BC->f98 = D_0098E4BC->f2C;
                        D_0098E4BC->f50 = 255;
                        func_005CA777();
                        if (local_Ch & 0x80) {
                            D_0098E4BC->f6C &= ~0x2000;
                        }
                        break;
                    }
                }
                D_00C30A2C = 0;
                D_0098E4BC->f18 = D_0098E4BC->fEC;
                D_0098E4BC->fFC = D_0098E4BC->fB0;
                func_005DC300();
                func_005DA1E8();
                if (D_0098E4BC->f90 & 0x80000) {
                    for (local_4i = 0; local_4i < 10; local_4i++) {
                        if (D_0098E4BC->f18 & 1 << local_4i && D_0099C78C[local_4i].f00 & 1) {
                            D_0098E4BC->f18 &= ~(1 << local_4i);
                        }
                    }
                    if (!D_0098E4BC->f18) {
                        func_005CAAEC(D_0098E4BC->f20);
                        break;
                    }
                }
                if (!D_0098E4BC->f18) {
                    func_005DBCB0(D_0098E4BC->fDC);
                    break;
                }
                for (local_4i = 0; local_4i < 10; local_4i++) {
                    D_00C30A18[local_4i] = 0;
                    D_00C30A08[local_4i] = 255;
                }
                func_005D1737();
                D_00C30A18[D_0098E4BC->f00] = D_0098E4BC->f18;
                D_00C30A14 |= 9;
                while (D_00C30A14 & 1) {
                    if (D_00C30A14 & 6) {
                        D_00C30A14 &= ~0x2;
                        if (D_0098E4BC->f28 != 3) {
                            D_0098E4BC->f1C = 3;
                        }
                    }
                    for (local_4i = 0; local_4i < 10; local_4i++) {
                        D_00C309F0[local_4i] = D_00C30A18[local_4i];
                        D_00C30A18[local_4i] = 0;
                    }
                    for (local_4i = 0; local_4i < 10; local_4i++) {
                        local_10c = D_00C309F0[local_4i];
                        if (local_10c) {
                            D_0098E4BC->fF4 = local_4i;
                            D_0098E4BC->fE0 = 0;
                            D_0098E4BC->fB0 = D_0098E4BC->fFC;
                            func_00436BA0();
                            func_005DA057(local_10c);
                            while (1) {
                                local_14e = 0;
                                D_0098E4BC->f18 = local_10c;
                                if (D_0098E4BC->fB0) {
                                    local_14e = 1;
                                }
                                if (D_0098E4BC->fAC && (D_0098E4BC->f50 & 0xc) != 4) {
                                    local_14e = 1;
                                }
                                if (D_0098E4BC->f50 & 0x80) {
                                    local_14e = 1;
                                }
                                if (D_0098E4BC->f28 == 3) {
                                    local_14e = 0;
                                }
                                if (local_14e) {
                                    D_0098E4BC->f18 = func_005C8025(D_0098E4BC->f18);
                                }
                                for (local_8g = 0; local_8g < 10; local_8g++) {
                                    if (D_0098E4BC->f18 & 1 << local_8g) {
                                        func_005DA54A(local_4i, local_8g);
                                    }
                                }
                                if (D_0098E4BC->fB0) {
                                    D_0098E4BC->fB0--;
                                }
                                if (!D_0098E4BC->fB0) {
                                    break;
                                }
                            }
                            func_00436D6F();
                            func_005DC7F0(5);
                        }
                    }
                    for (local_4i = 0; local_4i < 10; local_4i++) {
                        if (D_0099A1C0[local_4i].f2C) {
                            func_005DA2F0(local_4i, 0);
                        }
                        if (D_0099A1C0[local_4i].f30) {
                            func_005DA2F0(local_4i, 1);
                        }
                    }
                    if (!(D_00C30A14 & 2)) {
                        if (D_0098E4BC->fAC) {
                            D_0098E4BC->fAC--;
                        }
                        if (D_0098E4BC->fAC) {
                            local_1Cl = D_0098E4BC->f18;
                            if (D_0098E4BC->f28 == 3) {
                                local_1Cl = D_00999F44 & 0x3f0;
                            }
                            if (local_1Cl) {
                                for (local_18g = 0; local_18g < 10; local_18g++) {
                                    local_20k = D_0099C78C[local_18g].f00;
                                    if (local_20k & 1) {
                                        local_1Cl &= ~(1 << local_18g);
                                    }
                                }
                                D_00C30A18[D_0098E4BC->f00] = local_1Cl;
                                if (!local_1Cl) {
                                    D_0098E4BC->fAC = 0;
                                }
                            }
                        }
                        if (D_0098E4BC->fAC) {
                            D_00C30A14 |= 4;
                        } else {
                            D_00C30A14 &= ~0x1;
                        }
                    }
                    if (D_0098E4BC->f90 & 0x1000) {
                        D_0098E4BC->f60 = -4;
                    } else {
                        D_0098E4BC->f60 = -1;
                    }
                    D_0098E4BC->f64 = D_0098E4BC->f60;
                }
                if (D_0098E4BC->f20 == 24) {
                    D_0098E4BC->f20 = 25;
                } else if (D_0098E4BC->f20 == 25) {
                    D_0098E4BC->f20 = 26;
                } else if (D_0098E4BC->f20 == 26) {
                    D_0098E4BC->f20 = 27;
                } else if (D_0098E4BC->f20 == 22) {
                    D_0098E4BC->f20 = 23;
                    D_0098E4BC->fEC = D_0098E4BC->f18;
                }
            }
            if (D_0098E4BC->f90 & 0x10000) {
                func_005CAAEC(71);
            }
            if (D_0098E4BC->fE4 != -1) {
                func_005C7D09(D_0098E4BC->fE4);
            }
        }
    }
}

/* @draft 0x005DA057 ff7 func_005DA057 */
void func_005DA057(int arg0)
{
    int local_8a;
    S_005C7D5A_m4 *local_4i;

    local_4i = func_00436BD6();
    D_0098E4BC->fB8 = func_005C7FF0(arg0);
    local_4i->f00 = D_0098E4BC->f00;
    local_4i->f01 = D_0098E4BC->f1C;
    local_4i->f05 = D_0098E4BC->f20;
    if (D_0098E4BC->f00 >= 4 && (D_0098E4BC->fC8 & 0x800 && local_4i->f05 != 52)) {
        if (D_0098E4BC->f28 == 32 && D_0098E4BC->f24 == 255) {
            local_4i->f05 = 20;
        } else if (D_0098E4BC->f28 <= 32) {
            local_4i->f05 = 29;
        }
    }
    if (D_0098E4BC->f00 < 3 && (D_0098E4BC->fB8 > 1 || D_0098E4BC->f90 & 0x20000)) {
        for (local_8a = 0; local_8a < 7; local_8a++) {
            if (local_4i->f05 == D_008F51E8[local_8a].f00) {
                local_4i->f05 = D_008F51E8[local_8a].f01;
                break;
            }
        }
    }
    local_4i->f03 = D_0098E4BC->f28;
    local_4i->f02 = D_0098E4BC->f24;
    local_4i->f08 = D_0098E4BC->fB8 > 1 ? D_0098E4BC->f64 : D_0098E4BC->f60;
    local_4i->f06 = D_0098E4BC->f98;
    local_4i->f04 = 0;
}

/* @draft 0x005DA1E8 ff7 func_005DA1E8 */
void func_005DA1E8(void)
{
    int local_8a;
    int local_4i;

    if (D_0098E4BC->f90 & 0x10) {
    } else if (D_0098E4BC->f00 < 3 && (D_0098E4BC->f44 & 0x1c00 || D_0098E4BC->f28 == 5)) {
        local_8a = D_0098E4BC->f18;
        for (local_4i = 4; local_4i < 10; local_4i++) {
            if (D_0099C78C[local_4i].f4E >= 16) {
                local_8a &= ~(1 << local_4i);
            }
        }
        if (local_8a != D_0098E4BC->f18) {
            if (D_00DABA81[D_0098E4BC->f00].f22 & 4) {
                D_0098E4BC->f90 |= 0x20000;
            } else {
                D_0098E4BC->f18 = local_8a;
                if (!local_8a) {
                    D_0098E4BC->fDC = 119;
                }
            }
        }
    }
}

/* @draft 0x005DA2F0 ff7 func_005DA2F0 */
void func_005DA2F0(int arg0, int arg1)
{
    S_005C7D5A_m4 *local_4i;

    if (!(D_0099C78C[arg0].f00 & 1)) {
        local_4i = func_00436BD6();
        local_4i->f00 = arg0;
        local_4i->f01 = 1;
        local_4i->f05 = 46;
        local_4i->f03 = 0;
        local_4i->f02 = 0;
        local_4i->f08 = 0xffff;
        local_4i->f06 = 0;
        local_4i->f04 = 0;
        func_005DA365(arg0, arg1);
        func_00436D6F();
    }
}

/* @draft 0x005DA365 ff7 func_005DA365 */
void func_005DA365(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    S_005C7D5A_m8 *local_4i;

    local_Cb = 1;
    if (arg1) {
        local_8 = D_0099A1C0[arg0].f30;
        D_0099A1C0[arg0].f30 = 0;
    } else {
        local_8 = D_0099A1C0[arg0].f2C;
        D_0099A1C0[arg0].f2C = 0;
    }
    D_0098E4BC->f208 = arg0;
    D_0098E4BC->f220 = arg1 ? 4 : 0;
    if (local_8 < 0) {
        local_8 = -local_8;
        D_0098E4BC->f220 |= 1;
    }
    if (func_005DC05A(arg0)) {
        local_8 = 0;
    }
    D_0098E4BC->f214 = local_8;
    func_005DF060();
    if (D_0099C78C[arg0].f00 & 1) {
        local_Cb |= 4;
        D_0098E4BC->f7C |= 1 << arg0;
    }
    local_4i = func_00436C25();
    local_4i->f00 = arg0;
    local_4i->f01 = arg0;
    local_4i->f02 = 46;
    local_4i->f04 = local_Cb;
    local_4i->f08 = D_0099C78C[arg0].f00;
    func_005DA4D2(local_4i, D_0098E4BC->f214, D_0098E4BC->f220, -1, -1);
}

/* @draft 0x005DA4D2 ff7 func_005DA4D2 */
int func_005DA4D2(S_005C7D5A_m8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4)
{
    int local_8a;
    S_005DA4D2_m4 *local_4i;

    local_8a = arg0->f00;
    local_4i = func_00436D17(arg0);
    local_4i->f02 = arg1;
    local_4i->f04 = arg2;
    local_4i->f0A = arg3;
    local_4i->f0C = arg4;
    local_4i->f06 = D_0099C78C[local_8a].f2C;
    local_4i->f08 = D_0099C78C[local_8a].f28;
    return 0;
}

/* WHAT IT DOES: Carries out an attack on one target and records the result.
 * HOW: Starts a result record, sets up the target and runs the tests that can make the attack miss or be
 *      cancelled, then limits the damage to the maximum. The status changes come next: a table holds two
 *      pairs of statuses that stand against each other, and the masks to set, clear and flip are applied to
 *      the target. At the end the flags of the record are filled in and the actions that follow from the
 *      hit are started.
 * Entry: index of the attacker, index of the target. Exit: nothing; the attack context, the target and the
 *      result record are changed. */
/* @implements 0x005DA54A ff7 func_005DA54A */
void func_005DA54A(int arg0, int arg1)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    int local_10a;
    S_005C7D5A_m8 *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = func_00436C25();
    local_Cj->f00 = arg1;
    local_Cj->f01 = arg0;
    local_Cj->f04 = 0;
    D_0099C78C[arg1].f17 = 255;
    func_005DB146(local_Cj);
    func_005DB8D0(local_Cj->f00);
    if (local_Cj->f00 != arg1) {
        func_00436E02();
        D_0098E4BC->f218 |= 0x20;
    }
    arg1 = D_0098E4BC->f208;
    func_004337F7();
    func_005DB354();
    if (D_0098E4BC->f44 & 0x200) {
        D_0098E4BC->f220 |= 1;
    }
    if (!(D_0098E4BC->f6C & 1)) {
        D_0098E4BC->f220 |= 4;
    }
    if (D_0099C78C[arg1].f04 & 0x4000) {
        D_0098E4BC->f218 |= 1;
    }
    if (!(D_0098E4BC->f218 & 1)) {
        func_005D16AF();
    }
    func_005DC7F0(3);
    if (!D_0098E4BC->f48) {
        D_0098E4BC->f218 |= 2;
    }
    if (func_005DBFFE(arg1)) {
        D_0098E4BC->f230 = 32;
    }
    func_005DB503();
    local_14p = !(D_0098E4BC->f6C & 0x200) && (!(D_00C30A2C & 1 << arg1) && D_0098E4BC->f228 & 0x40000);
    if (!(D_0098E4BC->f6C & 0x100) && (!local_14p && (!(D_0098E4BC->f228 & 1) && !(D_0098E4BC->f230 & 0xc1)))) {
        D_0098E4BC->f218 |= 1;
    }
    if (!(D_0098E4BC->f218 & 1)) {
        D_0098E4BC->fE0++;
        local_Cj->f04 |= 1;
        func_005DC7F0(4);
        if (D_0098E4BC->f00 != arg1) {
            D_0098E4BC->f78 |= 1 << arg1;
        }
        if (D_0098E4BC->f218 & 4 && D_0098E4BC->fB0 <= 8) {
            func_005CA7D0();
        }
        if (local_14p) {
            if (func_005DB0D6(arg0, arg1)) {
                local_18c = arg0;
            } else {
                if (D_00C30A08[arg1] == -1) {
                    local_1Ch = func_005DB109(arg1);
                    D_00C30A08[arg1] = func_005C7FB1(local_1Ch);
                }
                local_18c = D_00C30A08[arg1];
            }
            D_00C30A14 |= 2;
            D_00C30A18[arg1] |= 1 << local_18c;
            func_005DBC4D();
            if (D_0098E4BC->f200->f34 & 0x40000) {
                D_00C30A2C |= 1 << arg1;
            } else if (D_0098E4BC->f200->f28) {
                D_0098E4BC->f200->f28--;
            } else {
                D_0098E4BC->f23C |= 0x40000;
            }
            D_0098E4BC->f218 |= 2;
            local_Cj->f04 |= 2;
            if (arg1 < 3) {
                D_0098E4BC->f224 = 10;
            }
        }
        if (D_0098E4BC->f218 & 0x4000) {
            local_Cj->f04 |= 0x10;
        }
        if (D_0098E4BC->f218 & 0x8000) {
            local_Cj->f04 |= 0x20;
        }
    } else {
        func_005DBC4D();
    }
    if (arg1 < 3) {
        local_4i = D_0099A468[arg1].f16;
        local_10a = D_0099A468[arg1].f14;
    } else {
        local_4i = 0x270f;
        local_10a = 999;
    }
    if (D_0098E4BC->f220 & 4) {
        local_8h = local_10a;
    } else {
        local_8h = local_4i;
    }
    if (D_0098E4BC->f214 > local_8h) {
        D_0098E4BC->f214 = local_8h;
    }
    if (func_005DC05A(arg1)) {
        D_0098E4BC->f214 = 0;
    }
    if (D_0098E4BC->f214 && D_0099A1C0[D_0098E4BC->f00].f3C == 0x1e61) {
        D_0098E4BC->f214 = 0x1e61;
    }
    if (!(D_0098E4BC->f218 & 3)) {
        if (!(D_0098E4BC->f220 & 1) && D_0098E4BC->f00 != arg1) {
            D_0098E4BC->fA8 |= 1 << arg1;
        }
        if (D_0098E4BC->f250 == -1) {
            D_0098E4BC->f250 = D_0098E4BC->f214;
        }
        D_0098E4BC->f24C = D_0098E4BC->f68;
        if (D_0098E4BC->f220 & 2) {
            D_0098E4BC->f248 = D_0098E4BC->f58;
        } else {
            D_0098E4BC->f248 = D_0098E4BC->f54;
        }
        if (D_0098E4BC->f220 & 1 || !D_0098E4BC->f250) {
            D_0098E4BC->f224 = 51;
        } else {
            func_005DB846(0);
        }
    } else if (D_0098E4BC->f218 & 1) {
        D_0098E4BC->f248 = D_0098E4BC->f5C;
    } else {
        D_0098E4BC->f248 = D_0098E4BC->f54;
        if (D_0098E4BC->f230 & 1) {
            func_005DB846(0);
        }
    }
    if (!(D_0098E4BC->f218 & 1)) {
        local_20d = ~D_0098E4BC->f22C;
        local_24g = D_0098E4BC->f228;
        local_30k = local_24g;
        for (local_28i = 0; local_28i < 2; local_28i++) {
            for (local_2Ck = 0; local_2Ck < 2; local_2Ck++) {
                if (D_0098E4BC->f238 & ((int (*)[2])D_007AD628)[local_28i][local_2Ck]) {
                    if (local_28i == 1 && local_24g & ((int (*)[2])D_007AD628)[local_28i][local_2Ck ^ 1]) {
                        D_0098E4BC->f238 &= ~((int (*)[2])D_007AD628)[local_28i][local_2Ck];
                    }
                    D_0098E4BC->f23C |= ((int (*)[2])D_007AD628)[local_28i][local_2Ck ^ 1];
                }
            }
        }
        if (D_0098E4BC->f250 == -2) {
            local_20d |= 1;
        }
        local_24g |= D_0098E4BC->f238 & local_20d;
        local_24g &= ~(D_0098E4BC->f23C & local_20d);
        local_24g ^= D_0098E4BC->f240 & local_20d;
        D_0098E4BC->f228 = local_24g;
        D_0099C78C[arg1].f00 = local_24g;
        if (local_30k != local_24g) {
            if (local_24g & D_0098E4BC->f244 && D_0098E4BC->f00 != arg1) {
                D_0098E4BC->fA8 |= 1 << arg1;
            }
            if ((local_30k ^ local_24g) & 1) {
                func_005DB846(local_30k & 1);
            } else {
                local_Cj->f04 |= 8;
            }
        } else {
            D_0098E4BC->f218 |= (int)D_00800000;
        }
    } else {
        D_0098E4BC->f218 |= (int)D_00800000;
    }
    func_005DF060();
    if ((D_0098E4BC->f218 & 0x40001) == 0x40001) {
        D_0098E4BC->f218 &= ~0x2;
    }
    if (!(D_0098E4BC->f218 & 2)) {
        func_005DA4D2(local_Cj, D_0098E4BC->f250, D_0098E4BC->f220, D_0098E4BC->f248, D_0098E4BC->f24C);
    } else if (D_0098E4BC->f218 & (int)D_00800000) {
        func_005DC293(local_Cj);
    }
    if (!(D_0098E4BC->f6C & 0x10)) {
        func_005DF35D();
    }
    if (D_0098E4BC->f90 & 0x80) {
        func_005DF27B(D_0098E4BC->fF4, D_0098E4BC->f208, D_0098E4BC->f214 / 100, 1);
    }
    if (D_0098E4BC->f90 & 0x40) {
        func_005DF27B(D_0098E4BC->fF4, D_0098E4BC->f208, D_0098E4BC->f214 / 10, 2);
    }
    if (arg1 < 3 && (D_0098E4BC->f00 >= 4 && (D_0098E4BC->f204->f24 && D_0098E4BC->f28 == 13))) {
        func_005DB782();
    }
    local_Cj->f08 = D_0099C78C[arg1].f00;
    local_Cj->f02 = D_0098E4BC->f224;
    if (D_0098E4BC->f218 & 0x20) {
        local_Cj->f02 = 9;
    }
    if (D_0099C78C[arg1].f00 & 1) {
        local_Cj->f04 |= 4;
        *(u16 *)((char *)local_Cj + 4) &= 0xfff7;
        D_0098E4BC->f7C |= 1 << arg1;
        if (D_0098E4BC->f28 == 26) {
            if (D_00999EA4[arg1].f04 < 17) {
                D_00999EA4[arg1].f04 = 8;
            }
            func_005DA4D2(local_Cj, -2, 0, D_0098E4BC->f248, D_0098E4BC->f68);
        }
    }
}

/* @draft 0x005DB0D6 ff7 func_005DB0D6 */
int func_005DB0D6(int arg0, int arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg0 < 4) {
        local_4i++;
    }
    if (arg1 < 4) {
        local_4i++;
    }
    return local_4i & 1;
}

/* @draft 0x005DB109 ff7 func_005DB109 */
int func_005DB109(int arg0)
{
    int local_4i;

    local_4i = arg0 < 4 ? 0x3f0 : 15;
    local_4i = func_005D1914(D_00999F44 & local_4i);
    return local_4i;
}

/* @draft 0x005DB146 ff7 func_005DB146 */
void func_005DB146(S_005C7D5A_m8 *arg0)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = arg0->f00;
    local_4i = 0;
    for (local_8g = 0; local_8g < 3; local_8g++) {
        local_4i = D_00999F5A[local_8g];
        if (local_4i & 1 << local_Ch) {
            break;
        }
    }
    if (local_Ch < 3 && (D_0098E4BC->f48 && (local_Ch != D_0098E4BC->f00 && D_0098E4BC->fB8 == 1))) {
        local_10c = D_0098E4BC->f80 | D_0098E4BC->f84 | D_0098E4BC->f88;
        if (!(D_0098E4BC->f6C & 4) && (!(local_10c & 0x800) && (D_0098E4BC->f28 != 32 || D_0098E4BC->f24 == 255))) {
            local_14d = 0;
            for (local_18f = 0; local_18f < 3; local_18f++) {
                if (!(D_0099A1C0[local_18f].f29 & 8) && local_4i & 1 << local_18f) {
                    local_1Ck = D_00DABA81[local_18f].f00;
                    if (local_1Ck && (D_0098E4BC->f00 != local_18f && (local_Ch != local_18f && (!(D_0099C78C[local_18f].f00 & ~0x797fa3ba) && local_1Ck > func_005C8B4C(100))))) {
                        local_14d |= 1 << local_18f;
                    }
                }
            }
            local_14d = func_005C8025(local_14d & D_0099C768);
            if (local_14d) {
                arg0->f00 = func_005C7FB1(local_14d);
                arg0->f01 = local_Ch;
                D_0099C78C[arg0->f00].f17 = D_0099C78C[local_Ch].f0C;
            }
        }
    }
}

/* @draft 0x005DB354 ff7 func_005DB354 */
void func_005DB354(void)
{
    int local_4i;

    if (D_0098E4BC->f230 & 0x40) {
        local_4i = D_0098E4BC->f23C;
        D_0098E4BC->f23C = D_0098E4BC->f238;
        D_0098E4BC->f238 = local_4i;
        if (D_0098E4BC->f238 & 1) {
            D_0098E4BC->f238 &= ~0x1;
            D_0098E4BC->f230 = 1;
        }
        if (D_0098E4BC->f23C & 1) {
            D_0098E4BC->f23C &= ~0x1;
            D_0098E4BC->f230 = 128;
        }
    }
    if (D_0098E4BC->f230 & 1) {
        switch (D_0098E4BC->fA4) {
        case 3:
        case 4:
            if (func_005C8B4C(32) >= D_0098E4BC->f48) {
                D_0098E4BC->f230 &= ~0x1;
                D_0098E4BC->f230 |= 0x20;
            }
        }
    }
    if (!D_0098E4BC->f48) {
        if (D_0098E4BC->f230 & 4) {
            D_0098E4BC->f260 *= 2;
        }
        if (D_0098E4BC->f230 & 0x10) {
            D_0098E4BC->f260 >>= 1;
        }
    }
}

/* @draft 0x005DB503 ff7 func_005DB503 */
void func_005DB503(void)
{
    if (D_0098E4BC->f230 & 0x40) {
        D_0098E4BC->f220 ^= 1;
    } else {
        if (D_0098E4BC->f230 & 4) {
            D_0098E4BC->f214 *= 2;
        }
        if (D_0098E4BC->f230 & 0x10) {
            D_0098E4BC->f214++;
            D_0098E4BC->f214 >>= 1;
        }
    }
    if (D_0098E4BC->f230 & 1) {
        if (D_0098E4BC->f228 & 1) {
            D_0098E4BC->f218 |= 3;
            func_005DBC4D();
        } else {
            D_0098E4BC->f238 |= 1;
            D_0098E4BC->f23C &= ~0x1;
            D_0098E4BC->f218 &= ~0x2;
            D_0098E4BC->f220 &= ~0x1;
            D_0098E4BC->f250 = -2;
        }
    } else if (D_0098E4BC->f230 & 0x80) {
        D_0099C78C[D_0098E4BC->f208].f2C = D_0099C78C[D_0098E4BC->f208].f30;
        D_0099C78C[D_0098E4BC->f208].f28 = D_0099C78C[D_0098E4BC->f208].f2A;
        D_0098E4BC->f220 = 1;
        D_0098E4BC->f218 &= ~0x2;
        D_0098E4BC->f238 &= ~0x1;
        D_0098E4BC->f250 = -3;
    } else if (D_0098E4BC->f230 & 0x20) {
        if (D_0098E4BC->f244 || D_0098E4BC->f44 & 8) {
            D_0098E4BC->f218 |= 1;
        }
        func_005DBC4D();
    }
}

/* @draft 0x005DB782 ff7 func_005DB782 */
void func_005DB782(void)
{
    u16 local_8a;
    int local_4i;

    local_4i = 1 << D_0098E4BC->f2C - 72;
    if (!(D_00999F56 & 0x40) && !(D_0098E4BC->f204->f24 & local_4i)) {
        D_0098E4BC->f204->f24 |= local_4i;
        local_8a = D_0098E4BC->f2C;
        func_005C7CC9(D_0098E4BC->f208, 115, 1, (u16 *)(int)&local_8a);
        func_004350A9(2, D_0098E4BC->f208, 18, local_8a);
        D_0098E4BC->f224 = 10;
    }
}

/* @draft 0x005DB846 ff7 func_005DB846 */
void func_005DB846(int arg0)
{
    if (arg0) {
        if (D_0098E4BC->f208 >= 4) {
            D_0098E4BC->f224 = 57;
        }
    } else if (D_0098E4BC->f228 & 0x400) {
        D_0098E4BC->f224 = 48;
    } else if (D_0098E4BC->f228 & 0x800) {
        D_0098E4BC->f224 = 5;
    } else {
        D_0098E4BC->f224 = func_005CAB2A();
    }
}

/* @draft 0x005DB8D0 ff7 func_005DB8D0 */
void func_005DB8D0(int arg0)
{
    int local_4i;

    D_0098E4BC->f208 = arg0;
    D_0098E4BC->f20C = -1;
    D_0098E4BC->f21C = 0;
    D_0098E4BC->f220 = 0;
    D_0098E4BC->f210 = 0;
    D_0098E4BC->f214 = 0;
    D_0098E4BC->f234 = 0;
    D_0098E4BC->f218 = D_0098E4BC->f90;
    D_0098E4BC->f260 = D_0098E4BC->f3C;
    D_0098E4BC->f224 = D_0099C78C[arg0].f56;
    D_0098E4BC->f228 = D_0099C78C[arg0].f00;
    D_0098E4BC->f254 = D_0099C78C[arg0].f09;
    D_0098E4BC->f258 = D_0099C78C[arg0].f2C;
    D_0098E4BC->f25C = D_0099C78C[arg0].f28;
    D_0098E4BC->f200 = (P_0098E4BC_200 *)(arg0 * 68 + (int)&D_0099A1C0[0].f00);
    D_0098E4BC->f204 = (P_0098E4BC_204 *)(arg0 < 3 ? arg0 * 52 + (int)&D_0099A468[0].f00 : -1);
    D_0098E4BC->f248 = -1;
    D_0098E4BC->f24C = -1;
    D_0098E4BC->f250 = -1;
    func_005DBC4D();
    if (!D_0098E4BC->f48) {
        D_0098E4BC->f224 = 51;
    }
    if (func_005DC099()) {
        D_0098E4BC->f244 = 0;
        for (local_4i = 0; local_4i < 3; local_4i++) {
            *(int *)((char *)D_0098E4BC + local_4i * 4 + 568) = *(int *)((char *)D_0098E4BC + local_4i * 4 + 128);
            if (!local_4i && D_0098E4BC->f228 & 0x4000) {
                *(int *)((char *)D_0098E4BC + local_4i * 4 + 568) = 0;
            }
            D_0098E4BC->f244 |= *(int *)((char *)D_0098E4BC + local_4i * 4 + 568);
        }
    } else if (!D_0098E4BC->f48) {
        D_0098E4BC->f218 |= 1;
    }
    D_0098E4BC->f22C = func_004344D8(D_0098E4BC->f208, 1, D_0098E4BC->f23C & 1 ? 1 : 0);
    if (D_0098E4BC->f6C & 0x400) {
        if (!(D_0098E4BC->f6C & 4)) {
            D_0098E4BC->f210 = func_005C7E23(arg0, D_0099C78C[arg0].f20, 2);
        } else {
            D_0098E4BC->f210 = func_005C7E23(arg0, D_0099C78C[arg0].f22, 3);
        }
    }
    if (D_0098E4BC->f210 > 512) {
        D_0098E4BC->f210 = 512;
    }
    if (arg0 >= 4) {
        D_0098E4BC->f20C = D_00999E44[arg0 - 4].f00;
    }
}

/* @draft 0x005DBC4D ff7 func_005DBC4D */
void func_005DBC4D(void)
{
    D_0098E4BC->f238 = 0;
    D_0098E4BC->f23C = 0;
    D_0098E4BC->f240 = 0;
    D_0098E4BC->f244 = 0;
    D_0098E4BC->f230 = 0;
    D_0098E4BC->f214 = 0;
}

/* @draft 0x005DBCB0 ff7 func_005DBCB0 */
void func_005DBCB0(int arg0)
{
    s16 local_8a[2];
    int local_4i;

    local_4i = 3;
    switch (D_0098E4BC->f28) {
    case 2:
        local_4i = 56;
        break;
    case 3:
        local_4i = 54;
        break;
    case 13:
        local_4i = 55;
        break;
    case 20:
        local_4i = 53;
    }
    if (D_0098E4BC->f00 < 3) {
        func_005CAAEC(local_4i);
        if (arg0 != -1) {
            func_005C7D09(arg0);
            func_005CAAEC(59);
        }
        if (local_4i == 3) {
            func_005CAAEC(4);
        }
    } else if (arg0 != -1) {
        local_8a[0] = D_0098E4BC->f00;
        local_8a[1] = 0xffff;
        if (D_0099A1C0[D_0098E4BC->f00].f0F != 255) {
            local_8a[1] = D_0099A1C0[D_0098E4BC->f00].f0F;
        }
        func_005C7CC9(D_0098E4BC->f00, arg0, 1, (u16 *)(int)local_8a);
    }
}

/* @draft 0x005DBDDF ff7 func_005DBDDF */
int func_005DBDDF(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    if (!(D_0099C78C[D_0098E4BC->f00].f04 & 0x400) && D_0098E4BC->f20 != 52) {
        local_8 = 0;
        if (D_0098E4BC->fC8 & 0x80) {
            switch (D_0098E4BC->f28) {
            case 2:
            case 3:
            case 13:
            case 21:
            case 22:
                local_8 = 1;
                break;
            case 32:
                if (D_0098E4BC->f38) {
                    local_8 = 1;
                }
            }
        }
        if (D_0098E4BC->fC8 & 0x800) {
            switch (D_0098E4BC->f28) {
            case 1:
            case 4:
                break;
            case 2:
            case 21:
                if (D_0098E4BC->f2C != 10) {
                    local_8 = 1;
                }
                break;
            case 32:
                if (D_0098E4BC->f38) {
                    local_8 = 1;
                }
                break;
            default:
                local_8 = 1;
            }
        }
        if (local_8) {
            func_005DBCB0(-1);
            local_4i = 1;
        } else if (D_0099C78C[D_0098E4BC->f00].f28 >= D_0098E4BC->f38) {
            D_0099C78C[D_0098E4BC->f00].f28 -= D_0098E4BC->f38;
        } else {
            local_Cb = (D_0098E4BC->f00 >= 3) + 91;
            func_005DBCB0(local_Cb);
            local_4i = 1;
        }
    }
    D_0098E4BC->f38 = 0;
    return local_4i;
}

/* @draft 0x005DBFFE ff7 func_005DBFFE */
int func_005DBFFE(int arg0)
{
    int local_4i;

    local_4i = 0;
    if (D_0098E4BC->f6C & 4) {
        if (D_0099C78C[arg0].f04 & 0x200) {
            local_4i = 1;
        }
    } else if (D_0099C78C[arg0].f04 & 0x100) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x005DC05A ff7 func_005DC05A */
int func_005DC05A(int arg0)
{
    int local_4i;

    local_4i = 0;
    if (func_005DBFFE(arg0) || D_0099C78C[arg0].f00 & 0x1004000) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x005DC099 ff7 func_005DC099 */
int func_005DC099(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_4i = D_0098E4BC->f8C;
    local_10d = D_0098E4BC->f04 - D_0098E4BC->f254;
    local_14i = D_0099C78C[D_0098E4BC->f00].f0E - D_0099C78C[D_0098E4BC->f208].f22;
    local_Cf = D_0098E4BC->f80 | D_0098E4BC->f84 | D_0098E4BC->f88;
    local_8f = 1;
    if (D_0098E4BC->f04 < D_0098E4BC->f254) {
        local_10d *= 2;
        local_14i /= 16;
    } else {
        local_10d /= 2;
        local_14i /= 8;
    }
    if ((D_0098E4BC->f228 & 0x800) == local_Cf) {
        local_4i = 252;
    }
    if ((D_0098E4BC->f228 & 0x1000) == local_Cf) {
        local_4i = 252;
    }
    if (D_0098E4BC->f208 < 3 && local_Cf & (int)"iraa.rsd") {
        local_4i = 252;
    }
    if (local_4i < 252) {
        local_4i += local_4i * D_0098E4BC->fE8 / 100;
        if ((D_0098E4BC->f50 & 0xc) != 4 && D_0098E4BC->fB8 > 1) {
            local_4i = local_4i * 2 / 3;
        }
        if (D_0098E4BC->fAC) {
            local_4i >>= 1;
        }
        if (func_005C8B4C(100) + 1 >= local_4i) {
            local_8f = 0;
        }
    }
    if (local_Cf & 1 && D_0099C3D4 & 1 << D_0098E4BC->f208) {
        local_8f = 0;
    }
    return local_8f;
}

/* @draft 0x005DC293 ff7 func_005DC293 */
void func_005DC293(S_005C7D5A_m8 *arg0)
{
    int local_8a;
    int local_4i;

    local_4i = D_0098E4BC->f80 | D_0098E4BC->f84 | D_0098E4BC->f88;
    local_8a = ~D_0098E4BC->f22C;
    if (local_4i & local_8a && arg0->f03 == -1) {
        func_005DA4D2(arg0, -1, 0, -1, -1);
    }
}

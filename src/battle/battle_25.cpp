#include "game.h"

/* @draft 0x005C8F20 ff7 func_005C8F20 */
void func_005C8F20(void)
{
    D_0098E4BC->f2C = D_0098E4BC->f10;
}

/* @draft 0x005C8F36 ff7 func_005C8F36 */
void func_005C8F36(void)
{
    D_0098E4BC->f2C = D_0098E4BC->f10 + 56;
}

/* @draft 0x005C8F4F ff7 func_005C8F4F */
void func_005C8F4F(void)
{
    D_0098E4BC->f2C = D_0098E4BC->f10;
    D_0098E4BC->f24 = D_0098E4BC->f10;
    func_00432FCC(D_0098E4BC->f00, D_0098E4BC->f2C);
    if (D_0098E4BC->f18 & 0xf) {
        D_0098E4BC->f20 = 32;
    } else {
        D_0098E4BC->f20 = 33;
    }
}

/* @draft 0x005C8FBD ff7 func_005C8FBD */
void func_005C8FBD(void)
{
    int local_4i;

    if (D_0098E4BC->f10 == 0xffff) {
        D_0098E4BC->f10 = func_00433334();
    }
    if (D_0098E4BC->f10 != 0xffff) {
        D_0098E4BC->f2C = D_0098E4BC->f10;
        D_0098E4BC->f98 = D_0098E4BC->f10;
        D_0098E4BC->f24 = D_0098E4BC->f10 - 128;
        func_00432FCC(D_0098E4BC->f00, D_0098E4BC->f2C);
        local_4i = D_0098E4BC->f24;
        D_0098E4BC->f48 = 16;
        D_0098E4BC->fD8 = D_00DAFD18[local_4i].f04 + D_00DABA81[D_0098E4BC->f00].f01;
        D_0098E4BC->f68 = D_00DAFD18[local_4i].f27;
    } else {
        D_0098E4BC->f20 = -1;
    }
}

/* @draft 0x005C90C0 ff7 func_005C90C0 */
void func_005C90C0(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_4i = D_0098E4BC->f10 * 10;
    if (D_0098E4BC->f10 == 0xffff) {
        local_8f = 0;
        local_Cf = 0;
        local_14i = D_00999F44 & 0x3f0;
        for (local_10d = 4; local_10d < 10; local_10d++) {
            if (local_14i & 1 << local_10d) {
                if (local_8f < D_0099C78C[local_10d].f2C) {
                    local_8f = D_0099C78C[local_10d].f2C;
                }
                local_Cf++;
            }
        }
        if (local_8f > 0x2710) {
            local_8f = 0x2710;
        }
        local_4i = local_8f * local_Cf * 10;
    }
    if (local_4i > 0x927c0) {
        local_4i = 0x927c0;
    }
    if (!(D_0098E4BC->f90 & 0x400000)) {
        if (local_4i > D_00DB1E9C) {
            local_4i = D_00DB1E9C;
        }
        D_00DB1E9C -= local_4i;
    }
    D_0098E4BC->f10 = local_4i / 10;
    D_0098E4BC->f48 = D_0098E4BC->f10;
    D_0098E4BC->f98 = D_0098E4BC->f10;
}

/* @draft 0x005C91FE ff7 func_005C91FE */
void func_005C91FE(void)
{
    D_0098E4BC->f2C = D_0098E4BC->f10 + 72;
}

/* @draft 0x005C9217 ff7 func_005C9217 */
void func_005C9217(void)
{
    D_0098E4BC->f20 = -1;
    if (func_005C7ED0()) {
        D_0098E4BC->f20 = D_0099C78C[D_0098E4BC->f00].f04 & 0x40 ? 3 : 4;
        D_0099C78C[D_0098E4BC->f00].f04 ^= 0x40;
    }
}

/* @draft 0x005C927A ff7 func_005C927A */
void func_005C927A(void)
{
}

/* @draft 0x005C927F ff7 func_005C927F */
void func_005C927F(void)
{
    int local_4i;

    local_4i = D_0098E4BC->f00;
    D_0098E4BC->f2C = D_0098E4BC->f10;
    if (D_0098E4BC->f2C < 96) {
        D_0098E4BC->f2C += 128;
        D_0099A468[local_4i].f08 = 0;
        D_0099A468[local_4i].f04++;
        if (!(D_0099C77C & 8)) {
            func_004350A9(2, local_4i, 17, 0);
        }
    }
}

/* @draft 0x005C9311 ff7 func_005C9311 */
void func_005C9311(void)
{
    u8 local_14i[4];
    u32 local_10d;
    u16 local_Cf[2];
    s16 local_8f[2];
    s16 local_4i;

    D_0098E4BC->f2C = D_0099AAF4[D_0098E4BC->f10];
    if (D_0098E4BC->f0C == 32) {
        local_Cf[0] = 0;
        local_Cf[1] = 56;
        local_8f[0] = 72;
        local_8f[1] = 96;
        local_4i = 256;
        local_14i[0] = 2;
        local_14i[1] = 3;
        local_14i[2] = 13;
        local_14i[3] = 20;
        for (local_10d = 0; local_10d < 4; local_10d++) {
            if (D_0098E4BC->f2C < local_Cf[local_10d + 1]) {
                D_0098E4BC->f28 = local_14i[local_10d];
                D_0098E4BC->f98 = D_0098E4BC->f2C - local_Cf[local_10d];
                break;
            }
        }
    }
}

/* @draft 0x005C93D7 ff7 func_005C93D7 */
void func_005C93D7(void)
{
    D_0098E4BC->f80 = 0x400000;
    D_0098E4BC->fE4 = 89;
}

/* @draft 0x005C93FB ff7 func_005C93FB */
void func_005C93FB(void)
{
    func_005C7D09(D_0098E4BC->f10);
}

/* @draft 0x005C9411 ff7 func_005C9411 */
void func_005C9411(void)
{
    func_005DC300();
}

/* @draft 0x005C941B ff7 func_005C941B */
void func_005C941B(void)
{
    D_0098E4BC->f50 = 0;
    D_0098E4BC->f18 = 1 << D_0098E4BC->f00;
}

/* @draft 0x005C9443 ff7 func_005C9443 */
void func_005C9443(void)
{
    int local_40j;
    int local_3Cn;
    S_005C9443_m38 *local_38g;
    S_005C9443_m34 *local_34i;
    int local_30f;
    int local_2Cj;
    int local_28;
    int local_24e;
    u8 *local_20b;
    int local_1Cf;
    int local_18p;
    S_005C9443_m14 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 0xffff;
    local_Cj = 0;
    local_14a = 0;
    D_0098E4BC->f38 = -1;
    if (D_0098E4BC->f28 == 32) {
        local_18p = func_005C7DEA(D_0098E4BC->f2C);
        local_14a = (S_005C9443_m14 *)(local_18p * 28 + (int)D_0099A774);
        D_0098E4BC->f98 = local_18p;
    } else if (D_0098E4BC->f2C < 128) {
        local_14a = (S_005C9443_m14 *)(D_0098E4BC->f2C * 28 + (int)D_00DAAC78);
        if (D_0098E4BC->f2C >= 96) {
            local_1Cf = D_0098E4BC->f2C - 96;
            if (D_007AD590[local_1Cf] != 255) {
                D_0098E4BC->f20 = D_007AD590[local_1Cf];
            }
            D_0098E4BC->f14 = -1;
        }
    } else if (D_0098E4BC->f00 < 3) {
        local_24e = D_00999EA4[D_0098E4BC->f00].f00;
        local_20b = (u8 *)(D_0098E4BC->f00 * 0x440 + (int)&D_00DABA81[0].fAB);
        for (local_8h = 0; local_8h < 3; local_8h++) {
            local_28 = local_20b[local_8h];
            if (local_28 + 128 == D_0098E4BC->f2C) {
                local_2Cj = 0;
                for (local_10n = 0; local_10n < 12; local_10n++) {
                    local_30f = func_005C85F4(local_24e, local_10n);
                    if (local_30f != 127) {
                        if (local_30f == local_28) {
                            break;
                        }
                        local_2Cj++;
                    }
                }
                D_0098E4BC->f20 = local_2Cj + 60;
                local_14a = (S_005C9443_m14 *)((int)local_20b + local_8h * 28 + 8);
                break;
            }
        }
    }
    if (D_0098E4BC->f0C == 2 && D_0098E4BC->f2C == 54) {
        local_Cj = 1;
    }
    if (D_0098E4BC->f14 != -1 && !(D_0098E4BC->f90 & 0x400000)) {
        local_34i = (S_005C9443_m34 *)((int)D_00DABB88 + D_0098E4BC->f00 * 0x440 + D_0098E4BC->f14 * 8);
        D_0098E4BC->f38 = local_34i->f01;
        if (local_34i->f04 && local_34i->f03) {
            local_34i->f04--;
            func_005CA781(local_34i->f03);
            func_004350A9(2, D_0098E4BC->f00, 21, 6);
        } else if (D_0098E4BC->f28 == 3) {
            if (local_34i->f02) {
                if (local_34i->f02 != 255) {
                    local_34i->f02--;
                    func_004350A9(2, D_0098E4BC->f00, 21, 4);
                }
            } else {
                D_0098E4BC->fDC = 121;
            }
        } else if (D_0098E4BC->f90 & 0x200) {
            if (local_34i->f02) {
                if (local_34i->f02 != 255) {
                    local_34i->f02--;
                    func_004350A9(2, D_0098E4BC->f00, 21, 2);
                }
            } else if (local_14a->f0C & 8) {
                D_0098E4BC->f90 |= 0x100000;
            }
        }
        if (D_0099AF34 >= 5 && !(D_0098E4BC->f90 & 0x400000)) {
            D_0098E4BC->fF0 = local_34i->f07;
        }
    }
    if (!local_Cj) {
        if (D_0098E4BC->f00 >= 4) {
            local_38g = (S_005C9443_m38 *)(D_0098E4BC->f08 * 184 + (int)D_0099A54C);
            for (local_3Cn = 0; local_3Cn < 16; local_3Cn++) {
                if (D_0098E4BC->f2C == *(u16 *)((char *)local_38g + local_3Cn * 2 + 72)) {
                    D_0098E4BC->f20 = *(u8 *)((char *)local_38g + local_3Cn + 56);
                    local_4i = *(u16 *)((char *)local_38g + local_3Cn * 2 + 104);
                    break;
                }
            }
        }
    } else {
        D_0098E4BC->f20 = 52;
    }
    if (D_0098E4BC->f38 < 0) {
        D_0098E4BC->f38 = local_14a->f04;
    }
    if (D_0099AF34 == 3 || D_0098E4BC->f90 & 0x400000) {
        D_0098E4BC->f38 = 0;
    }
    D_0098E4BC->f3C = local_14a->f00;
    D_0098E4BC->f40 = local_14a->f0E;
    D_0098E4BC->f44 = local_14a->f18 == 0xffff ? 0 : local_14a->f18;
    D_0098E4BC->f48 = local_14a->f0F;
    D_0098E4BC->fCC = local_14a->f02;
    func_005CA673(local_14a->f0C);
    if (D_0098E4BC->f28 == 20) {
        local_40j = D_0099C77C & 8 ? 1 : 0;
        local_4i = *(u16 *)((char *)local_14a + local_40j * 2 + 8);
    }
    if (local_4i == 0xffff) {
        D_0098E4BC->f60 = local_14a->f08;
        D_0098E4BC->f64 = local_14a->f0A;
    } else {
        D_0098E4BC->f60 = local_4i;
        D_0098E4BC->f64 = local_4i;
    }
    if (local_14a->f01 != 255) {
        D_0098E4BC->f68 = local_14a->f01;
    }
    D_0098E4BC->f24 = local_14a->f0D;
    D_0098E4BC->f6C = local_14a->f1A;
    D_0098E4BC->f54 = local_14a->f06;
    D_0098E4BC->f58 = local_14a->f06;
    D_0098E4BC->f5C = local_14a->f06;
    if (!(D_0098E4BC->f6C & 4) && D_0099C78C[D_0098E4BC->f00].f00 & 0x4000000) {
        D_0098E4BC->f3C >>= 1;
    }
    func_005CA6D6(local_14a->f11, local_14a->f14);
    if (local_Cj) {
        D_0099C78C[D_0098E4BC->f00].f00 &= ~0x200000;
    }
    func_005CA692(local_14a->f12, local_14a->f13);
}

/* @draft 0x005C9ADC ff7 func_005C9ADC */
void func_005C9ADC(void)
{
    S_005C9ADC_m4 *local_4i;

    local_4i = (S_005C9ADC_m4 *)(D_0098E4BC->f2C * 28 + (int)D_00DAE748);
    D_0098E4BC->f3C = 255;
    D_0098E4BC->f40 = local_4i->f0E;
    D_0098E4BC->f48 = local_4i->f0F;
    if (local_4i->f18 != 0xffff) {
        D_0098E4BC->f44 = local_4i->f18;
    }
    D_0098E4BC->f60 = local_4i->f08;
    D_0098E4BC->f64 = local_4i->f08;
    D_0098E4BC->f24 = local_4i->f0D;
    D_0098E4BC->f6C = local_4i->f1A;
    func_005CA673(local_4i->f0C);
    func_005CA6D6(local_4i->f11, local_4i->f14);
    func_005CA692(local_4i->f12, local_4i->f13);
}

/* @draft 0x005C9BD4 ff7 func_005C9BD4 */
void func_005C9BD4(void)
{
    int local_8a;
    S_005C9BD4_m4 *local_4i;

    D_0098E4BC->f48 = 16;
    if (D_0098E4BC->f00 < 3) {
        local_4i = (S_005C9BD4_m4 *)(D_0098E4BC->f00 * 24 + (int)&D_0099A504[0].f00);
        D_0098E4BC->f24 = local_4i->f01;
        D_0098E4BC->f40 = local_4i->f02;
        D_0098E4BC->f3C = local_4i->f03;
        D_0098E4BC->f68 = local_4i->f04;
        D_0098E4BC->f44 = local_4i->f0E;
        func_005CA6D6(5, local_4i->f14);
        if (D_0098E4BC->f60 == 0xffff) {
            D_0098E4BC->f60 = local_4i->f10;
        }
        if (D_0098E4BC->f64 == 0xffff) {
            D_0098E4BC->f64 = local_4i->f10;
        }
        D_0098E4BC->f6C = local_4i->f12;
        func_005CA673(local_4i->f00);
        for (local_8a = 0; local_8a < 3; local_8a++) {
            *(int *)((char *)D_0098E4BC + local_8a * 4 + 84) = *(s16 *)((char *)local_4i + local_8a * 2 + 8);
        }
        D_0098E4BC->f44 |= D_00DABA81[D_0098E4BC->f00].f3B;
    }
    if (D_0099C78C[D_0098E4BC->f00].f00 & 0x4000000) {
        D_0098E4BC->f3C >>= 1;
    }
    if (D_0099C78C[D_0098E4BC->f00].f00 & 0x800) {
        D_0098E4BC->f54 = 363;
        D_0098E4BC->f58 = 364;
        D_0098E4BC->f5C = 5;
        D_0098E4BC->f68 = 0;
    }
    if (D_0099A1C0[D_0098E4BC->f00].f3C == 0x1e61) {
        D_0098E4BC->f44 = 0;
        D_0098E4BC->f80 = 0;
        D_0098E4BC->f84 = 0;
        D_0098E4BC->f88 = 0;
    }
}

/* @draft 0x005C9DFD ff7 func_005C9DFD */
void func_005C9DFD(void)
{
    S_005C7D5A_m8 *local_Cb;
    int unused_8g;
    S_005C7D5A_m4 *local_4i;

    if (D_0098E4BC->f20 < 0) {
    } else {
        local_4i = func_00436BD6();
        local_4i->f00 = D_0098E4BC->f00;
        local_4i->f01 = D_0098E4BC->f1C;
        local_4i->f05 = D_0098E4BC->f20;
        local_4i->f03 = D_0098E4BC->f28;
        local_4i->f02 = D_0098E4BC->f24;
        local_4i->f08 = D_0098E4BC->f60;
        local_4i->f04 = 0;
        local_Cb = func_00436C25();
        local_Cb->f00 = D_0098E4BC->f00;
        local_Cb->f01 = D_0098E4BC->f00;
        local_Cb->f02 = 0;
        local_Cb->f04 = 0;
        func_00436D6F();
    }
}

/* @draft 0x005C9EB6 ff7 func_005C9EB6 */
void func_005C9EB6(void)
{
    D_0098E4BC->fB4 = 4;
}

/* @draft 0x005C9ECA ff7 func_005C9ECA */
void func_005C9ECA(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 10; local_4i++) {
        if (D_0098E4BC->f18 & 1 << local_4i) {
            func_005C8650(local_4i, D_0098E4BC->f10, 0);
        }
    }
}

/* @draft 0x005C9F1C ff7 func_005C9F1C */
void func_005C9F1C(void)
{
    D_0098E4BC->fB4 = 2;
}

/* @draft 0x005C9F30 ff7 func_005C9F30 */
void func_005C9F30(void)
{
    D_0098E4BC->f44 = 16;
    D_0098E4BC->f48 = 1;
    D_0098E4BC->f50 = 0;
    if (!(D_00999F46 & 1 << D_0098E4BC->f00)) {
        D_0098E4BC->f20 = -1;
    }
}

/* @draft 0x005C9F84 ff7 func_005C9F84 */
void func_005C9F84(void)
{
    if (D_0098E4BC->f00 < 3) {
        D_0098E4BC->f20 = -1;
    } else {
        D_0098E4BC->f0C = 1;
        D_0098E4BC->f50 = 0;
        D_0098E4BC->f18 = func_005D1914(D_0098E4BC->f18);
        D_0098E4BC->f00 = func_005C7FB1(D_0098E4BC->f18);
        D_0098E4BC->f20 = 47;
    }
}

/* WHAT IT DOES: Shows what is known of each unit in the target mask: name and level, HP and MP, and its
 *      weak elements.
 * HOW: Takes units with a maximum HP of 30000 or more out of the mask, and shows one message if none is
 *      left. Units of a kind already listed get no list of elements. The time each message stays up is
 *      shorter the more messages there are, and never below 4. The call that carries the number 727 passes
 *      it whole, though its parameter is a byte.
 * Entry: nothing. Exit: nothing; messages are queued. */
/* @implements 0x005CA003 ff7 func_005CA003 */
void func_005CA003(void)
{
    int local_68j;
    int local_64;
    int local_60h;
    int local_5Ch;
    int local_58f;
    int local_54c;
    int local_50d;
    int local_4Cd;
    int local_48b;
    int local_44;
    s16 local_40a[2];
    s16 local_3Ca[2];
    int local_38n[10];
    int local_10l;
    int local_Cl[3];

    local_10l = 32;
    local_58f = 0;
    local_4Cd = 0;
    local_5Ch = D_0098E4BC->f18;
    for (local_50d = 0; local_50d < 3; local_50d++) {
        local_Cl[local_50d] = -1;
    }
    for (local_50d = 0; local_50d < 10; local_50d++) {
        if (local_5Ch & 1 << local_50d && D_0099C78C[local_50d].f30 >= 0x7530) {
            local_5Ch &= ~(1 << local_50d);
        }
    }
    if (!local_5Ch) {
        func_005C7CC9(D_0098E4BC->f00, 118, local_10l, (u16 *)(int)local_40a);
    } else {
        for (local_50d = 0; local_50d < 10; local_50d++) {
            local_38n[local_50d] = 0;
            if (local_5Ch & 1 << local_50d) {
                local_60h = D_0099C78C[local_50d].f24;
                for (local_54c = 0; local_54c < 3; local_54c++) {
                    if (local_60h == local_Cl[local_54c]) {
                        break;
                    }
                }
                if (local_54c == 3) {
                    for (local_54c = 0; local_54c < 3; local_54c++) {
                        if (local_Cl[local_54c] == -1) {
                            local_Cl[local_54c] = local_60h;
                            break;
                        }
                    }
                    for (local_54c = 0; local_54c < 16; local_54c++) {
                        if (func_00433480(local_50d, 1 << local_54c, 0) < 3) {
                            local_38n[local_50d] |= 1 << local_54c;
                            local_58f++;
                        }
                    }
                }
                local_4Cd++;
            }
        }
        local_44 = local_4Cd > 1 ? 90 : 60;
        local_48b = local_4Cd * 2 + local_58f;
        if (local_48b) {
            local_44 /= local_48b;
        }
        if (local_44 < 4) {
            local_44 = 4;
        }
        for (local_50d = 0; local_50d < 10; local_50d++) {
            if (local_5Ch & 1 << local_50d) {
                local_68j = local_50d;
                func_004350A9(2, local_50d, 22, 0);
                local_40a[0] = local_68j;
                local_40a[1] = 0xffff;
                if (D_0099A1C0[local_68j].f0F != 255) {
                    local_40a[1] = D_0099A1C0[local_68j].f0F;
                }
                local_3Ca[0] = D_0099C78C[local_68j].f09;
                func_005C7CC9(D_0098E4BC->f00, 116, local_10l, (u16 *)(int)local_40a);
                ((void (*)(int, int))func_00436DCC)(local_44, 727);
                local_40a[0] = D_0099C78C[local_68j].f2C;
                local_40a[1] = D_0099C78C[local_68j].f30;
                local_3Ca[0] = D_0099C78C[local_68j].f28;
                local_3Ca[1] = D_0099C78C[local_68j].f2A;
                local_64 = D_0099C78C[local_68j].f2A ? 117 : 114;
                func_005C7CC9(D_0098E4BC->f00, local_64, 1, (u16 *)(int)local_40a);
                func_00436DCC(local_44, 0);
                for (local_54c = 0; local_54c < 16; local_54c++) {
                    if (local_38n[local_50d] & 1 << local_54c) {
                        local_40a[0] = local_54c + 93;
                        func_005C7CC9(D_0098E4BC->f00, 109, 1, (u16 *)(int)local_40a);
                        func_00436DCC(local_44, 0);
                    }
                }
                local_10l = 1;
            }
        }
    }
}

/* @draft 0x005CA3D5 ff7 func_005CA3D5 */
void func_005CA3D5(void)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    int local_20d;
    s16 local_1Ch[2];
    int local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_24g = D_0098E4BC->f00;
    local_1Ch[0] = local_24g;
    local_20d = 0;
    local_28i = -1;
    local_8h = 3;
    local_30k = D_00999EA4[local_24g].f00;
    for (local_10a = 0; local_10a < 2; local_10a++) {
        *(s16 *)((char *)D_0099A468 + local_24g * 52 + local_10a * 2 + 24) = 0xffff;
        if (D_0099B18D[local_10a].f01 != -1) {
            local_4i = D_0099B18D[local_10a].f02 & 0x3f;
            local_Cj = D_0099B18D[local_10a].f03;
            local_2Ck = D_0099B18D[local_10a].f05;
            switch (local_4i) {
            case 12:
                break;
            case 20:
                for (local_14p = 0; local_14p < 12; local_14p++) {
                    if (func_005C85F4(local_30k, local_14p) == local_Cj) {
                        break;
                    }
                }
                if (local_14p == 12) {
                    D_0098E4BC->f98 = local_Cj;
                    local_1Ch[1] = local_Cj + 128;
                    local_28i = 87;
                    local_8h = 53;
                    break;
                }
            default:
                local_18c = D_0099C3C2;
                if (local_18c != 1) {
                    local_18c = 4;
                }
                D_0099E864++;
                func_004325F7(local_24g, local_18c, local_4i | 0x40, local_Cj, local_2Ck);
                *(s16 *)((char *)D_0099A468 + local_24g * 52 + local_10a * 2 + 24) = D_0099C3E2[local_10a];
                local_20d++;
            }
        }
    }
    if (!local_20d) {
        if (local_28i == -1) {
            local_28i = 88;
        }
        func_005CAAEC(local_8h);
        func_005C7CC9(local_24g, local_28i, 1, (u16 *)(int)local_1Ch);
        if (local_8h == 3) {
            func_005CAAEC(59);
            func_005CAAEC(4);
        }
    }
}

/* @draft 0x005CA5C1 ff7 func_005CA5C1 */
void func_005CA5C1(void)
{
    D_0098E4BC->f80 |= 1;
    D_0098E4BC->f8C = 255;
    D_0098E4BC->f40 = 176;
    D_0098E4BC->f3C >>= 1;
}

/* @draft 0x005CA610 ff7 func_005CA610 */
void func_005CA610(void)
{
    D_0098E4BC->f3C /= 3;
    D_0098E4BC->f6C &= ~0x2000;
}

/* @draft 0x005CA642 ff7 func_005CA642 */
void func_005CA642(void)
{
    D_0098E4BC->f48 = 2;
}

/* @draft 0x005CA653 ff7 func_005CA653 */
void func_005CA653(void)
{
    func_005CA673(D_0099A504[D_0098E4BC->f00].f00);
}

/* @draft 0x005CA673 ff7 func_005CA673 */
void func_005CA673(int arg0)
{
    if (D_0098E4BC->f50 == 255) {
        D_0098E4BC->f50 = arg0;
    }
}

/* @draft 0x005CA692 ff7 func_005CA692 */
void func_005CA692(int arg0, int arg1)
{
    D_0098E4BC->fBC = -1;
    if (arg0 != 255) {
        D_0098E4BC->fBC = arg0;
        D_0098E4BC->fC0 = arg1;
        func_005DC7F0(2);
    }
}

/* @draft 0x005CA6D6 ff7 func_005CA6D6 */
void func_005CA6D6(u32 arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = arg0 >> 6;
    D_0098E4BC->f80 = 0;
    D_0098E4BC->f84 = 0;
    D_0098E4BC->f88 = 0;
    if (local_4i < 3) {
        local_8a = (arg0 & 0x3f) * 4;
        if (arg1 & ~0x7fffffff) {
            D_0098E4BC->f80 = -0x80000000;
            D_0099C3CE = arg1 & 3;
        } else {
            D_0098E4BC->f8C = local_8a;
            *(int *)((char *)D_0098E4BC + local_4i * 4 + 128) = arg1;
        }
    }
}

/* @draft 0x005CA777 ff7 func_005CA777 */
void func_005CA777(void)
{
    func_005C9443();
}

/* @draft 0x005CA781 ff7 func_005CA781 */
void func_005CA781(int arg0)
{
    D_0098E4BC->fF8 = arg0;
    D_0098E4BC->fAC = D_0098E4BC->fF8 + 3;
    if (D_0098E4BC->fAC > 8) {
        D_0098E4BC->fAC = 8;
    }
}

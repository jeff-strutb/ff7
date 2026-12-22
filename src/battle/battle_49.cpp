#include "game.h"

/* @draft 0x005DC7F0 ff7 func_005DC7F0 */
int func_005DC7F0(int arg0)
{
    int local_5Cl;
    int local_58j;
    int local_54g;
    int local_50g;
    int local_4Ck;
    int local_48e;
    int local_44e;
    int local_40g;
    int local_3Cg;
    int local_38c;
    int local_34e;
    int local_30b;
    int local_2Cf;
    int local_28c;
    int local_24p;
    int local_20a;
    u16 local_1Cd;
    int local_18n;
    int local_14o;
    S_005DC7F0_m10 *local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_4i = 0;
    if (D_0098E4BC->fBC == -1) {
        return local_4i;
    }
    if (D_007AD638[D_0098E4BC->fBC] & 1 << arg0) {
        local_14o = D_0098E4BC->f00;
        local_10o = (S_005DC7F0_m10 *)(local_14o * 52 + (int)&D_0099A468[0].f00);
        switch (D_0098E4BC->fBC) {
        case 0:
            D_0098E4BC->fB0 = D_0098E4BC->fC0;
            break;
        case 1:
            switch (arg0) {
            case 2:
                D_0098E4BC->f90 |= 0x40000;
                break;
            case 3:
                if (D_0098E4BC->f230 & 0x80) {
                    D_0098E4BC->f218 |= 1;
                }
                break;
            case 4:
                if (D_0098E4BC->f208 >= 4) {
                    D_0099C3E8 |= 1 << D_0098E4BC->f208;
                }
                break;
            case 5:
                if (!D_0098E4BC->fE0) {
                    D_0098E4BC->fB4++;
                    D_0098E4BC->f98 = 97;
                    func_00436BBB();
                    func_005CAB77(D_0098E4BC->f98);
                }
            }
            break;
        case 2:
            if (func_005C8B11() < D_0098E4BC->fC0) {
                D_0098E4BC->f2C = 96;
                D_0098E4BC->f98 = D_0098E4BC->f2C;
                func_005CA777();
            }
            break;
        case 3:
            func_005DF8CA();
            break;
        case 4:
            local_18n = D_0099C78C[D_0098E4BC->f208].f04 & 0x80 ? 1 : 0;
            local_18n ^= D_0098E4BC->fC0;
            D_0098E4BC->f234 &= ~0x1;
            D_0098E4BC->f220 &= ~0x2;
            if (!local_18n) {
                D_0098E4BC->f234 |= 1;
            }
            break;
        case 5:
            switch (arg0) {
            case 2:
                if (!(D_00999E10 & 4)) {
                    D_0098E4BC->fDC = 54;
                }
                break;
            case 5:
                D_0099C772 |= 8;
            }
            break;
        case 6:
            if (D_0098E4BC->f208 < 3) {
                local_1Cd = D_0098E4BC->f04 * 20;
                if (local_1Cd > D_00DB1E9C) {
                    local_1Cd = D_00DB1E9C;
                }
                if (local_1Cd && local_1Cd + D_0099C78C[local_14o].f50 < 0xffff) {
                    D_0099C78C[local_14o].f50 += local_1Cd;
                    D_00DB1E9C -= local_1Cd;
                    func_005C7CC9(local_14o, 85, 1, (u16 *)(int)&local_1Cd);
                }
            }
            if (!D_0098E4BC->f48) {
                D_0098E4BC->f218 |= 2;
                D_0098E4BC->f224 = D_0099C78C[D_0098E4BC->f208].f11;
            }
            break;
        case 7:
            if (D_0099C78C[local_14o].f52 == 0xffff && D_0098E4BC->f208 < 3) {
                func_004350A9(0, local_14o, 11, 0);
            }
            if (!D_0098E4BC->f48) {
                D_0098E4BC->f218 |= 2;
                D_0098E4BC->f224 = D_0099C78C[D_0098E4BC->f208].f11;
            }
            break;
        case 8:
            D_0098E4BC->f48 = func_005C8B4C(7);
            D_0098E4BC->f24 += D_0098E4BC->f48;
            D_0098E4BC->f48 += 4;
            D_0098E4BC->f48 *= 8;
            break;
        case 9:
            if (D_0098E4BC->f04 == D_0098E4BC->f254) {
                D_0098E4BC->f214 *= 8;
            }
            break;
        case 10:
            func_005DFACC();
            break;
        case 11:
            func_005DFB5E();
            break;
        case 12:
            func_005DFCCB();
            break;
        case 13:
            if (1) {
                local_20a = 0;
                local_24p = 0;
                for (local_28c = 4; local_28c < 10; local_28c++) {
                    if (D_0098E4BC->f18 & 1 << local_28c) {
                        local_20a += D_0099C78C[local_28c].f09;
                        local_24p++;
                    }
                }
                if (local_24p) {
                    local_20a /= local_24p;
                }
                D_0098E4BC->f48 = local_20a;
            }
            break;
        case 14:
            for (local_8i = 0; local_8i < 3; local_8i++) {
                if (D_0099C78C[local_8i].f00 & 1) {
                    D_0099C78C[local_8i].f00 &= ~0x1;
                    D_0099C78C[local_8i].f2C = D_0099C78C[local_8i].f30;
                }
            }
            break;
        case 15:
            func_005DF3D0();
            break;
        case 16:
            switch (arg0) {
            case 2:
                if (1) {
                    local_2Cf = 0;
                    for (local_8i = 0; local_8i < 3; local_8i++) {
                        if (D_0099C78C[local_8i].f08 != -1) {
                            local_2Cf++;
                        }
                    }
                    if (local_2Cf < 2) {
                        D_0098E4BC->fDC = 80;
                    }
                }
                break;
            case 5:
                func_005DF547();
            }
            break;
        case 17:
            if (D_0098E4BC->f208 < 3) {
                local_30b = 1 << D_0098E4BC->f208;
                func_004350A9(2, D_0098E4BC->f208, 19, local_30b);
            }
            D_0098E4BC->f224 = func_005CAB2A();
            break;
        case 18:
            if (1) {
                local_34e = 1 << D_0098E4BC->f208;
                if (D_0098E4BC->f208 < 3) {
                    func_004350A9(2, D_0098E4BC->f208, 19, local_34e);
                }
                D_0099C3D4 |= local_34e;
                D_0098E4BC->f224 = func_005CAB2A();
            }
            break;
        case 19:
            if (1) {
                D_0098E4BC->f18 = 0;
                D_0098E4BC->fB4 = 0;
                local_40g = D_00999EA4[local_14o].f00;
                local_38c = *(u16 *)((char *)D_0099A468[local_14o].f00 + 34);
                local_3Cg = func_005C85F4(local_40g, 0);
                for (local_8i = 0; local_8i < 7; local_8i++) {
                    local_44e = D_00999F64[local_8i];
                    local_48e = 127;
                    for (local_Ck = 0; local_Ck < 12; local_Ck++) {
                        if (local_38c & 1 << local_Ck) {
                            local_48e = func_005C85F4(local_40g, local_Ck);
                            local_38c &= ~(1 << local_Ck);
                            break;
                        }
                    }
                    if (local_44e && local_48e - local_3Cg < 7) {
                        local_48e -= local_3Cg;
                        local_48e += 98;
                        if (local_44e > 1) {
                            local_48e |= 0x80;
                        }
                        func_005CAB77(local_48e);
                        D_0098E4BC->fB4++;
                    }
                }
                D_0098E4BC->f90 |= 0x10000;
            }
            break;
        case 20:
            for (local_8i = 0; local_8i < 3; local_8i++) {
                if (local_14o != local_8i) {
                    D_0099A468[local_8i].f08 = 255;
                }
            }
            break;
        case 21:
            func_005C7E55(D_0098E4BC->f208, D_0098E4BC->fC0 - 100, 15);
            break;
        case 22:
            func_005C7E55(local_14o, D_0098E4BC->fC0 - 100, 16);
            break;
        case 23:
            func_005C7E55(local_14o, D_0098E4BC->fC0 - 100, 1);
            break;
        case 24:
            switch (arg0) {
            case 4:
                if (D_0098E4BC->f208 >= 4) {
                    D_0099C3E8 |= 1 << D_0098E4BC->f208;
                }
                break;
            case 5:
                D_0098E4BC->fB4++;
                D_0098E4BC->f98 = D_0098E4BC->fC0;
                D_0098E4BC->fEC = D_0098E4BC->f18;
                func_005CAB77(D_0098E4BC->f98);
                D_0098E4BC->f90 |= 0x81000;
            }
            break;
        case 25:
            if (func_005C7ED0() && D_0098E4BC->f208 < 3) {
                D_0098E4BC->f224 = D_0099C78C[D_0098E4BC->f208].f04 & 0x40 ? 50 : 49;
                D_0099C78C[D_0098E4BC->f208].f04 ^= 0x40;
            }
            break;
        case 26:
            if (1) {
                local_4Ck = D_0098E4BC->f18;
                local_50g = local_4Ck & 0xf ? 15 : 0x3f0;
                local_54g = D_00999F44 & ~D_00999F52;
                local_54g &= local_50g;
                local_54g &= ~local_4Ck;
                D_0098E4BC->fEC = local_54g;
                D_0098E4BC->fB4++;
                D_0098E4BC->f98 = D_0098E4BC->fC0;
                func_005CAB77(D_0098E4BC->f98);
                D_0098E4BC->f90 |= 0x281000;
            }
            break;
        case 27:
            if (D_0098E4BC->f208 >= 4) {
                local_58j = 1 << D_0098E4BC->f208;
                D_0099C3D4 |= local_58j;
            }
            break;
        case 28:
            func_005C7E55(D_0098E4BC->f208, D_0098E4BC->fC0 - 100, 12);
            break;
        case 29:
            switch (arg0) {
            case 2:
                D_0098E4BC->f90 |= 0x1000000;
                break;
            case 4:
                D_0098E4BC->f224 = 51;
            }
            break;
        case 30:
            D_0098E4BC->f48 = D_0098E4BC->fC4 * 3 * D_0099A1C0[local_14o].f3C / D_0099C78C[local_14o].f30 + 1;
            break;
        case 31:
            D_0098E4BC->f48 = D_0098E4BC->fC4 * 3 * D_0099A1C0[local_14o].f3E / D_0099C78C[local_14o].f2A + 1;
            break;
        case 32:
            func_005DFBC2();
            break;
        case 33:
            D_0098E4BC->f48 = local_10o->f00->f24 / 128 * D_0098E4BC->fC4 / 16 + 10;
            break;
        case 34:
            D_0098E4BC->f48 = (local_10o->f0A * (local_10o->f05 + 1) >> 4) * D_0098E4BC->fC4 / 16 + 1;
            break;
        case 35:
            switch (arg0) {
            case 3:
                if (D_0098E4BC->f230 & 0x80) {
                    D_0098E4BC->f218 |= 1;
                }
                break;
            case 4:
                if (D_0098E4BC->f208 >= 4) {
                    local_5Cl = 1 << D_0098E4BC->f208;
                    D_0099C3E8 |= local_5Cl;
                    D_0099A1C0[D_0098E4BC->f208].f29 |= 1;
                    D_0099C78C[D_0098E4BC->f208].f58 = 0;
                }
            }
        }
    }
    return local_4i;
}

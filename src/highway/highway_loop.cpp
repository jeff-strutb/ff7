/* @flags /Od /Ob1 /GX */
#include "game.h"

/* The parts of the motorcycle game that are made at its start and thrown away at its end. */
struct C_00651A4F {
    char _00[24];

    C_00651A4F();
    ~C_00651A4F();
};

struct C_00659E70 {
    char _00[192];

    C_00659E70();
};

struct C_00659A20 {
    char _00[8];

    C_00659A20();
    ~C_00659A20();
};

struct C_0065977D {
    char _00[51324];

    C_0065977D();
};

struct C_006590B0 {
    char _00[24];

    C_006590B0();
};

struct C_0065825E {
    char _00[120];

    C_0065825E();
    ~C_0065825E();
};

struct C_00656C73 {
    char _00[284];

    C_00656C73();
    ~C_00656C73();
};

/* One part of a colour, cut off at full. */
inline u8 ColourPart(float v)
{
    if (v >= 255.0f) {
        return 255;
    }
    return (int)v;
}

/* @draft 0x0064FF90 ff7 func_0064FF90 */
void func_0064FF90(void)
{
    func_0064FF9F();
    func_0064FFB8();
}

/* @draft 0x0064FF9F ff7 func_0064FF9F */
void func_0064FF9F(void)
{
    D_00D76F58 = 0;
    D_00D76F68 = 0;
}

/* @draft 0x0064FFB8 ff7 func_0064FFB8 */
void func_0064FFB8(void)
{
    atexit((void (__cdecl *)())(int)func_0064FFCA);
}

/* @draft 0x0064FFCA ff7 func_0064FFCA */
void func_0064FFCA(void)
{
    ((Object *)&D_00D76F58)->func_006520D5();
}

/* @draft 0x0064FFD9 ff7 func_0064FFD9 */
void func_0064FFD9(void)
{
    int local_10i;
    P_00D77008 *local_Cd;
    int local_8e;
    int local_4i;

    D_00D76FDC = D_00DB2037;
    D_00D77000 = 0;
    D_00D77004 = 0;
    D_00D77004 += D_00DB2132 * 256;
    D_00D77004 += D_00DB2131;
    D_00D76FC8 = 0xbb8;
    D_00D76F6C = 0x1770;
    D_00D76F78 = 0x41a0;
    D_00D76FC4 = 0x4f4c;
    D_00D76FF0 = 122;
    D_00D77010 = 0;
    D_00D77014 = 0;
    D_00D77018 = 0;
    D_00D76FF4 = 0;
    D_00D76FF8 = 0;
    D_00D76FEC = 0;
    D_00D76F7C = 0;
    D_00D76F70 = 128;
    D_00D76F80 = 0;
    D_00D76FC0 = 0;
    D_00D76FB0 = 0;
    D_00D76F74 = 0;
    D_00D76F4C = 0;
    D_00D76FAC = 0;
    D_00D76F18[0].f00 = 0xffff;
    D_00D76F2C = 0xffff;
    D_00D76F40 = 0xffff;
    D_00D76F22 = 0xffff;
    D_00D76F36 = 0xffff;
    for (local_4i = 0; local_4i < 5; local_4i++) {
        D_00D76F18[local_4i].f04 = 0;
        D_00D76F18[local_4i].f06 = 0;
        D_00D76F18[local_4i].f08 = 0;
        D_00D76F18[local_4i].f02 = D_00D76F18[local_4i].f00;
        D_00D76F18[local_4i].f09 = 1;
    }
    D_00D7701C = 0;
    D_00D77020 = 0;
    D_00D77028 = 1;
    if (D_00D76FE0 & 2) {
        D_00D76FF0 = 0;
    }
    if (!D_00D76FDC) {
        local_8e = Entry_00D76F64(17);
        if (local_8e >= D_00D76F5C) {
            local_Cd = 0;
        } else {
            local_Cd = (P_00D77008 *)(D_00D76F58 + local_8e);
        }
        D_00D77008 = local_Cd;
    } else {
        local_10i = Entry_00D76F64(31);
        D_00D77008 = (P_00D77008 *)(local_10i >= D_00D76F5C ? 0 : D_00D76F58 + local_10i);
    }
    D_00D7700C = 0;
}

/* WHAT IT DOES: Starts the motorcycle game.
 * HOW: Opens the archive high-us.lgp, reads aaaa.adr and baaa.bin, makes the parts of the game one after
 *      the other and runs the set-up functions. If a constructor throws, the memory it was to fill is freed by
 *      code the compiler adds.
 * Entry: nothing
 * Exit: returns 1, or 0 when a file or a part is missing; D_00D76FE4 = 1 on success */
/* @draft 0x0065023D ff7 func_0065023D */
int func_0065023D(void)
{
    S_0040AA70_m8 *local_18f;
    int local_14c;
    int local_10l;

    D_00D76FE4 = 0;
    local_18f = func_00675C8B();
    func_00661426(1);
    func_00673C5A(D_00D76FD8);
    D_00D76F54 = (s8 *)func_00407720();
    if (D_008FF2B8 && !func_00674C31("high-us.lgp", 8)) {
        return 0;
    }
    if (!((Object *)&D_00D76F58)->func_00651F53((S_00428FFC_mC *)"aaaa.adr", (S_00428FFC_mC *)"baaa.bin")) {
        return 0;
    }
    D_00D76F50 = (S_006505A5_m44 *)new C_00651A4F;
    func_0064FFD9();
    D_00D7EAC8 = (S_00650C1E_mC *)new C_00659E70;
    if (!D_00D7EAC8) {
        return 0;
    }
    D_00D7EAC0 = (int)new C_00659A20;
    if (!D_00D7EAC0) {
        return 0;
    }
    ((Object *)D_00D7EAC0)->func_00659B72();
    D_00D7EABC = (S_006592CD_8 *)new C_0065977D;
    D_00D7EAB8 = (S_00650C1E_m18 *)new C_006590B0;
    ((Object *)D_00D7EAB8)->func_006590F8();
    D_00D7EAB4 = (S_00650C1E_m40 *)new C_0065825E;
    D_00D7EAB0 = (S_006505A5_m38 *)new C_00656C73;
    if (!D_00D7EAB0) {
        return 0;
    }
    local_10l = ((int (*)(S_0040AA70_m8 *))func_0065281F)(func_00675C8B());
    func_00652140();
    func_0065E735(24, 240, 640, 240, 0, 0);
    func_00651B90();
    for (local_14c = 9; local_14c >= 0; local_14c--) {
        func_0073BEB3(D_008FF290[local_14c], 0);
    }
    func_00651678();
    func_006516CC(179, 4, 0);
    func_006516CC(299, 3, 0);
    D_00D76FE4 = 1;
    return 1;
}

/* WHAT IT DOES: Ends the motorcycle game.
 * HOW: Writes the results into the save data (the best score, or the state of the actors), then frees the
 *      parts of the game and closes the archive.
 * Entry: nothing
 * Exit: nothing */
/* @implements 0x006505A5 ff7 func_006505A5 */
void func_006505A5(void)
{
    int local_8i;
    int local_4i;

    func_00738FEB();
    D_008FF2C0->f00 = 184;
    D_008FF2C0->f04 = 0;
    func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, 0, 0, 0, 0, 0, 0, 0);
    for (local_4i = 9; local_4i >= 0; local_4i--) {
        func_0073BF7B(D_008FF290[local_4i], 15);
    }
    func_0065E7F7();
    if (D_00D76FDC == 1) {
        if (D_00D77000 > D_00D77004) {
            D_00D77004 = D_00D77000;
        }
        D_00DB2132 = (D_00D77004 & 0xff00) >> 8;
        D_00DB2131 = D_00D77004 & 0xff;
        D_00DB2130 = (D_00D77000 & 0xff00) >> 8;
        D_00DB212F = D_00D77000 & 0xff;
    } else {
        local_8i = 372;
        D_00DB1EC4[local_8i] = D_00D76F18[0].f02 & 0xff;
        local_8i++;
        D_00DB1EC4[local_8i] = (D_00D76F18[0].f02 & 0xff00) >> 8;
        local_8i++;
        D_00DB1EC4[local_8i] = D_00D76F24 & 0xff;
        local_8i++;
        D_00DB1EC4[local_8i] = (D_00D76F24 & 0xff00) >> 8;
        local_8i++;
        D_00DB1EC4[local_8i] = D_00D76F38 & 0xff;
        local_8i++;
        D_00DB1EC4[local_8i] = (D_00D76F38 & 0xff00) >> 8;
        local_8i++;
        D_00DB1EC4[local_8i] = D_00D76F2E & 0xff;
        local_8i++;
        D_00DB1EC4[local_8i] = (D_00D76F2E & 0xff00) >> 8;
        local_8i++;
        D_00DB1EC4[local_8i] = D_00D76F42 & 0xff;
        local_8i++;
        D_00DB1EC4[local_8i] = (D_00D76F42 & 0xff00) >> 8;
        local_8i++;
    }
    func_00652B37();
    delete (C_00659E70 *)D_00D7EAC8;
    delete (C_00656C73 *)D_00D7EAB0;
    delete (C_0065825E *)D_00D7EAB4;
    delete (C_006590B0 *)D_00D7EAB8;
    delete (C_0065977D *)D_00D7EABC;
    delete (C_00659A20 *)D_00D7EAC0;
    delete (C_00651A4F *)D_00D76F50;
    ((Object *)&D_00D76F58)->func_00652039();
    if (D_008FF2B8) {
        func_0067563D(8);
    }
}

/* @draft 0x00650958 ff7 func_00650958 */
void func_00650958(S_0040AA70_m8 *arg0)
{
    int local_18i;
    int local_14e;
    double local_10a;
    int local_8i[2];

    if (D_008FF2C4) {
        func_0065FE40((int)&D_00D76FD0);
        D_00D76FB8 = 1.0 / arg0->f30;
        D_008FF2C4 = 0;
    } else {
        func_0065FE40((int)&local_18i);
        func_0065FE70((int)&local_18i, (int)&D_00D76FD0, (int)local_8i);
        local_10a = func_0065FEFD((S_0065FEFD_8 *)(int)local_8i) * D_00D76FB8;
        D_008FF2BC = local_10a * 25.0;
        if (D_008FF2BC >= 16.0f) {
            D_008FF2BC = 16.0f;
        }
        D_00D76FD0 = local_18i;
        D_00D76FD4 = local_14e;
    }
}

/* @draft 0x00650A06 ff7 func_00650A06 */
void func_00650A06(S_0040AA70_m8 *arg0)
{
    int local_4i;

    if (func_00660990(0, arg0)) {
        func_00666863(arg0);
        func_00666880(arg0);
        func_0066689D(arg0);
        for (local_4i = 0; local_4i < 22; local_4i++) {
            func_0066070A(local_4i, 0, arg0);
        }
        func_0066070A(15, 1, arg0);
        func_0066070A(16, 1, arg0);
        func_0066070A(3, 1, arg0);
        func_0066070A(2, 1, arg0);
        func_0066070A(9, 1, arg0);
        func_00650C1E();
        func_00650958(arg0);
        func_00650B41();
        func_006528AA(D_00D76FE8, arg0);
        func_00650BFE();
        func_00650BEE();
        func_006523B4();
        func_00650C0E();
        func_00650BDE();
        func_0065E7E8(-1);
        func_00660965(1, arg0);
        func_006668B4(arg0);
        ((Object *)D_00D7EAB4)->func_00659002();
        func_006609BB(arg0);
    }
}

/* @draft 0x00650B41 ff7 func_00650B41 */
void func_00650B41(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = D_00D76FF0;
    D_00D76FF4 += local_4i;
    D_00D76FEC += local_4i;
    local_Cb = D_00D76FEC >> 8;
    D_00D76FEC &= 0xff;
    D_00D76FF8 += local_Cb;
    D_00D76FE8 = D_00D76FF4 + 0x2300;
    for (local_8 = 0; local_8 < local_Cb; local_8++) {
        ((Object *)D_00D7EAB0)->func_00657712();
        ((Object *)D_00D7EAB0)->func_00657183();
    }
}

/* @draft 0x00650BDE ff7 func_00650BDE */
void func_00650BDE(void)
{
    ((Object *)D_00D7EAC8)->func_0065A2A8();
}

/* @draft 0x00650BEE ff7 func_00650BEE */
void func_00650BEE(void)
{
    ((Object *)D_00D7EAB0)->func_00657773();
}

/* @draft 0x00650BFE ff7 func_00650BFE */
void func_00650BFE(void)
{
    ((Object *)D_00D7EAB8)->func_006591A7();
}

/* @draft 0x00650C0E ff7 func_00650C0E */
void func_00650C0E(void)
{
    ((Object *)D_00D7EAB4)->func_00658FDC();
}

/* @draft 0x00650C1E ff7 func_00650C1E */
void func_00650C1E(void)
{
    S_00650C1E_m40 *local_44i;
    S_00650C1E_m40 *local_40k;
    S_00650C1E_m40 *local_3Ck;
    S_00650C1E_m40 *local_38h;
    S_00650C1E_m40 *local_34f;
    S_00650C1E_m40 *local_30g;
    S_00650C1E_m18 *local_2Cg;
    S_00650C1E_m18 *local_28e;
    S_00650C1E_m18 *local_24b;
    S_00650C1E_m18 *local_20c;
    S_00650C1E_m18 *local_1Cc;
    S_00650C1E_m18 *local_18a;
    S_00650C1E_m18 *local_14n;
    S_00650C1E_m18 *local_10o;
    S_00650C1E_mC *local_Ck;
    int local_8i;
    S_00650C1E_m4 *local_4i;

    if (D_00D76F4C > 0) {
        D_00D76F4C--;
    }
    if (D_00D76FAC > 0) {
        D_00D76FAC--;
    }
    if (D_00D76FF8 - 45 > D_00D77008[D_00D7700C].f00) {
        switch (D_00D77008[D_00D7700C].f04) {
        case 18:
            if (!(D_00D76FE0 & 3)) {
                ((Object *)D_00D7EAC8)->func_0065B42D(5, 4, 0x27100);
            }
            break;
        case 5:
            if (!(D_00D76FE0 & 3)) {
                ((Object *)D_00D7EAC8)->func_0065B6BE();
            }
            break;
        case 19:
            if (!(D_00D76FE0 & 3)) {
                ((Object *)D_00D7EAC8)->func_0065B700();
            }
            break;
        case 6:
            if (!(D_00D76FE0 & 3)) {
                local_Ck = D_00D7EAC8;
                local_Ck->f04 = 1;
            }
            break;
        case 11:
            local_10o = D_00D7EAB8;
            local_10o->f01 = 0;
            break;
        case 10:
            local_14n = D_00D7EAB8;
            local_14n->f01 = 1;
            break;
        case 13:
            local_18a = D_00D7EAB8;
            local_18a->f02 = 0;
            break;
        case 12:
            local_1Cc = D_00D7EAB8;
            local_1Cc->f02 = 1;
            break;
        case 17:
            local_20c = D_00D7EAB8;
            local_20c->f03 = 0;
            break;
        case 16:
            local_24b = D_00D7EAB8;
            local_24b->f03 = 1;
            break;
        case 26:
            local_28e = D_00D7EAB8;
            local_28e->f04 = 0;
            break;
        case 25:
            local_2Cg = D_00D7EAB8;
            local_2Cg->f04 = 1;
            break;
        case 8:
            D_00D7CE5C = 1;
            D_00D7D004 = 1;
            D_00D7D1AC = 1;
            D_00D77018 = 1;
            break;
        case 14:
            func_006516CC(0, 3, 0);
            func_006516CC(294, 3, 0);
            D_00D7D240 = 0;
            ((Object *)D_00D7D1E4)->func_0065BCEC(1);
            break;
        case 20:
            local_4i = (S_00650C1E_m4 *)&D_00D7C9B8[0].f40;
            local_4i->f108 = 0;
            local_4i->f3C = -0xc800;
            local_4i->f40 = 0x38400;
            ((Object *)D_00D7EAC8)->func_0065B742(0, 7);
            local_4i = (S_00650C1E_m4 *)&D_00D7D240;
            local_4i->f3C = 0xaa00;
            local_4i->f40 = 0x1f400;
            local_4i->f00 = 6;
            ((Object *)D_00D7EAC8)->func_0065B742(5, 6);
            local_4i = (S_00650C1E_m4 *)&D_00D7CBA0;
            local_4i->f3C = -0xb400;
            local_4i->f40 = 0x5dc00;
            local_4i->f00 = 6;
            ((Object *)D_00D7EAC8)->func_0065B742(1, 8);
            ((Object *)D_00D7EAC8)->func_0065B42D(2, 4, 0x10000);
            D_00D7703C = 1;
            D_00D7701C = 1;
            D_00D77024 = 0;
            break;
        case 21:
            if (!D_00D77020) {
                D_00D7C9B8[0].f50--;
                D_00D7C9B8[0].f148 = 74;
                D_00D7CC9C = 49;
                ((Object *)D_00D7EAC8)->func_0065B42D(9, 4, 0x10000);
                D_00D7703C = 1;
                D_00D77020 = 1;
                D_00D77024 = 0;
                local_30g = D_00D7EAB4;
                local_30g->f00 = 2;
            }
            break;
        case 22:
            local_34f = D_00D7EAB4;
            local_34f->f00 = 1;
            break;
        case 23:
            local_38h = D_00D7EAB4;
            local_38h->f00 = 3;
            break;
        case 24:
            local_3Ck = D_00D7EAB4;
            local_3Ck->f00 = 0;
            break;
        case 28:
            D_00D7C9B8[0].f40 = 6;
        }
        D_00D7700C++;
    }
    if (D_00D77020) {
        if (D_00D77024 > 5) {
            if (D_00D76FF0 > 0) {
                D_00D76FF0 -= 10;
            }
            if (D_00D76FF0 < 0) {
                D_00D76FF0 = 0;
            }
        }
        if (D_00D77024 == 265) {
            func_0065161E();
            local_40k = D_00D7EAB4;
            local_40k->f74 = 1;
        }
        if (D_00D77024 == 5) {
            func_0065193D(127, 3);
            func_0065193D(127, 4);
            func_006518C1(1, 3);
            func_006518C1(1, 4);
            func_006516CC(577, 3, 0);
            func_006516CC(577, 4, 0);
            D_00D7C9B8[0].f60 -= 0x2800;
            D_00D7CBC0 += 0x6400;
        }
        if (D_00D77024 == 25) {
            func_006516CC(0, 3, 0);
            func_006516CC(0, 4, 0);
            func_0065193D(0, 3);
            func_0065193D(0, 4);
        }
        if (D_00D77024 == 330) {
            D_00D77028 = 2;
        }
        if (D_00D77024 == 400) {
            D_00D77010 = 1;
        }
        D_00D77024++;
    }
    if (D_00D7701C) {
        if (D_00D77024 > 220) {
            D_00D7D36C++;
        }
        if (D_00D77024 > 180) {
            if (D_00D76FF0 > 0) {
                D_00D76FF0 -= 3;
            }
            if (D_00D76FF0 < 0) {
                D_00D76FF0 = 0;
            }
        }
        if (D_00D77024 == 315) {
            func_0065161E();
            local_44i = D_00D7EAB4;
            local_44i->f74 = 1;
        }
        if (D_00D77024 > 315) {
            local_8i = 127 - (D_00D77024 - 315);
            if (local_8i < 0) {
                local_8i = 0;
            }
            func_007390F7(local_8i);
            func_0073ACD3();
        }
        if (D_00D77024 == 184) {
            func_0065193D(127, 3);
            func_0065193D(127, 4);
            func_006518C1(1, 3);
            func_006518C1(1, 4);
            func_006516CC(577, 3, 0);
            func_006516CC(577, 4, 0);
        }
        if (D_00D77024 == 203) {
            func_006516CC(0, 3, 0);
            func_006516CC(0, 4, 0);
            func_0065193D(0, 3);
            func_0065193D(0, 4);
        }
        if (D_00D77024 == 380) {
            D_00D77028 = 2;
        }
        if (D_00D77024 == 450) {
            D_00D77010 = 1;
        }
        D_00D77024++;
    }
}

/* @draft 0x00651314 ff7 func_00651314 */
void func_00651314(s8 arg0, s16 arg1)
{
    s8 local_Cb;
    s8 local_8;
    s8 local_4i;

    if (D_00D76F2E < 30 && arg0 == 2) {
        arg1 = 0;
    }
    D_00D76F18[arg0].f08 = 112;
    D_00D76F18[arg0].f04 += arg1;
    if (D_00D76F18[arg0].f02 > arg1) {
        D_00D76F18[arg0].f02 -= arg1;
    } else {
        D_00D76F18[arg0].f02 = 0;
    }
    if (D_00D76F18[arg0].f02 < 1) {
        local_Cb = 0;
        for (local_4i = 0; local_4i < 4; local_4i++) {
            local_8 = (arg0 + local_4i) % 4 + 1;
            if (D_00D76F18[local_8].f02) {
                arg0 = local_8;
                local_Cb = 1;
            }
        }
        if (local_Cb == 1) {
            D_00D76F18[arg0].f08 = 112;
            D_00D76F18[arg0].f04 += arg1;
            if (D_00D76F18[arg0].f02 > arg1) {
                D_00D76F18[arg0].f02 -= arg1;
            } else {
                D_00D76F18[arg0].f02 = 0;
            }
        }
    }
}

/* @draft 0x006514A3 ff7 func_006514A3 */
float func_006514A3(float arg0)
{
    int local_4i;

    if ((float)D_00D76FC8 > arg0) {
        return 1.0f;
    }
    if ((float)D_00D76F6C < arg0) {
        return 0.0f;
    }
    return 1.0f - (arg0 - (float)D_00D76FC8) / (float)(local_4i = D_00D76F6C - D_00D76FC8);
}

/* @draft 0x006514FB ff7 func_006514FB */
float func_006514FB(S_006612A9_C *arg0, S_006514FB_C *arg1)
{
    return arg0->f08 * arg1->f00 + arg0->f18 * arg1->f04 + arg0->f28 * arg1->f08 + arg0->f38;
}

/* @draft 0x0065152D ff7 func_0065152D */
void func_0065152D(S_006612A9_C *arg0)
{
    D_00D76F50->f14 = arg0;
}

/* WHAT IT DOES: Darkens a colour with its depth.
 * HOW: Func_006514FB gives the depth and func_006514A3 the factor for it, 1 near and 0 far; each part of
 *      the colour is multiplied by it and cut off at 255.
 * Entry: arg0 = the colour; arg1 = the place; arg2 = where the result goes
 * Exit: arg2 holds the three parts */
/* @implements 0x0065153D ff7 func_0065153D */
void func_0065153D(S_0065153D_8 *arg0, S_006514FB_C *arg1, S_0065153D_10 *arg2)
{
    float local_8g;
    float local_4i;

    local_8g = func_006514FB(D_00D76F50->f14, arg1);
    local_4i = ((float (*)(int))func_006514A3)(*(int *)&local_8g);
    arg2->f02 = ColourPart((float)arg0->f02 * local_4i);
    arg2->f01 = ColourPart((float)arg0->f01 * local_4i);
    arg2->f00 = ColourPart((float)arg0->f00 * local_4i);
}

/* @draft 0x0065161E ff7 func_0065161E */
void func_0065161E(void)
{
    D_008FF2C0->f00 = 185;
    D_008FF2C0->f04 = 240;
    D_008FF2C0->f08 = 0;
    func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, D_008FF2C0->f08, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x00651678 ff7 func_00651678 */
void func_00651678(void)
{
    D_008FF2C0->f00 = 184;
    D_008FF2C0->f04 = 127;
    func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, 0, 0, 0, 0, 0, 0, 0);
    func_00738215(38, 0, 127);
}

/* @draft 0x006516CC ff7 func_006516CC */
void func_006516CC(int arg0, int arg1, int arg2)
{
    int local_4i;

    local_4i = 0;
    if (arg1 == 1 && D_00D76F4C > 0) {
        local_4i = 1;
    }
    if (arg1 == 2 && D_00D76FAC > 0) {
        local_4i = 1;
    }
    if (arg1 == 1 && arg2 < 0) {
        local_4i = 0;
        D_008FF2C0->f00 = 40;
        D_008FF2C0->f04 = 0;
        D_008FF2C0->f08 = arg0;
        func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, D_008FF2C0->f08, 0, 0, 0, 0, 0, 0);
    }
    if (arg1 == 2 && arg2 < 0) {
        local_4i = 0;
        D_008FF2C0->f00 = 41;
        D_008FF2C0->f04 = 0;
        D_008FF2C0->f08 = arg0;
        func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, D_008FF2C0->f08, 0, 0, 0, 0, 0, 0);
    }
    if (local_4i != 1) {
        if (arg1 == 1) {
            D_008FF2C0->f00 = 40;
        }
        if (arg1 == 2) {
            D_008FF2C0->f00 = 41;
        }
        if (arg1 == 3) {
            D_008FF2C0->f00 = 42;
        }
        if (arg1 == 4) {
            D_008FF2C0->f00 = 43;
        }
        D_008FF2C0->f04 = 64;
        D_008FF2C0->f08 = arg0;
        func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, D_008FF2C0->f08, 0, 0, 0, 0, 0, 0);
    }
    if (!local_4i && arg1 == 1) {
        D_00D76F4C = arg2;
    }
    if (!local_4i && arg1 == 2) {
        D_00D76FAC = arg2;
    }
    if (arg1 == 1 && arg2 < 0) {
        D_00D76F4C = -arg2;
    }
    if (arg1 == 2 && arg2 < 0) {
        D_00D76FAC = -arg2;
    }
}

/* @draft 0x006518C1 ff7 func_006518C1 */
void func_006518C1(int arg0, int arg1)
{
    if (arg1 == 1) {
        D_008FF2C0->f00 = 176;
    }
    if (arg1 == 2) {
        D_008FF2C0->f00 = 177;
    }
    if (arg1 == 3) {
        D_008FF2C0->f00 = 178;
    }
    if (arg1 == 4) {
        D_008FF2C0->f00 = 179;
    }
    D_008FF2C0->f04 = arg0;
    func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x0065193D ff7 func_0065193D */
void func_0065193D(int arg0, s8 arg1)
{
    if (arg1 == 1) {
        D_008FF2C0->f00 = 160;
    }
    if (arg1 == 2) {
        D_008FF2C0->f00 = 161;
    }
    if (arg1 == 3) {
        D_008FF2C0->f00 = 162;
    }
    if (arg1 == 4) {
        D_008FF2C0->f00 = 163;
    }
    D_008FF2C0->f04 = arg0;
    func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x006519C6 ff7 func_006519C6 */
void func_006519C6(s16 arg0, s8 arg1)
{
    if (arg1 == 1) {
        D_008FF2C0->f00 = 168;
    }
    if (arg1 == 2) {
        D_008FF2C0->f00 = 169;
    }
    if (arg1 == 3) {
        D_008FF2C0->f00 = 170;
    }
    if (arg1 == 4) {
        D_008FF2C0->f00 = 171;
    }
    D_008FF2C0->f04 = arg0;
    func_00736F40(D_008FF2C0->f00, D_008FF2C0->f04, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x00651A4F ff7 Object::func_00651A4F */
S_00651A4F_m8 *Object::func_00651A4F(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    ((S_00651A4F_m8 *)this)->f00 = local_4i->f2FC;
    ((S_00651A4F_m8 *)this)->f04 = func_0065E6F0(64);
    ((S_00651A4F_m8 *)this)->f08 = func_0065E6F0(64);
    ((S_00651A4F_m8 *)this)->f0C = func_0065E6F0(64);
    ((S_00651A4F_m8 *)this)->f10 = func_0065E6F0(64);
    func_0066BF60((S_005EF440_m4 *)((S_00651A4F_m8 *)this)->f08);
    func_0066BF60((S_005EF440_m4 *)((S_00651A4F_m8 *)this)->f0C);
    func_0066BF60((S_005EF440_m4 *)((S_00651A4F_m8 *)this)->f10);
    return (S_00651A4F_m8 *)this;
}

/* @draft 0x00651AE2 ff7 Object::func_00651AE2 */
void Object::func_00651AE2(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = ((S_00651AE2_m14 *)this)->f04;
    func_0065E70A(local_4i);
    local_8e = ((S_00651AE2_m14 *)this)->f08;
    func_0065E70A(local_8e);
    local_Cd = ((S_00651AE2_m14 *)this)->f0C;
    func_0065E70A(local_Cd);
    local_10i = ((S_00651AE2_m14 *)this)->f10;
    func_0065E70A(local_10i);
}

/* @draft 0x00651B43 ff7 func_00651B43 */
void func_00651B43(int arg0, int arg1)
{
    int local_CCp;
    int local_C8d[50];

    local_CCp = (int)&arg1;
    vsprintf((int)local_C8d, arg0, local_CCp);
    func_006648F0((char *)(int)local_C8d);
    local_CCp = 0;
}

/* WHAT IT DOES: Frees the memory of a new in func_0065023D when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB450 ff7 by func_0065023D */

/* WHAT IT DOES: Frees the memory of a new in func_0065023D when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB45B ff7 by func_0065023D */

/* WHAT IT DOES: Frees the memory of a new in func_0065023D when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB466 ff7 by func_0065023D */

/* WHAT IT DOES: Frees the memory of a new in func_0065023D when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB471 ff7 by func_0065023D */

/* WHAT IT DOES: Frees the memory of a new in func_0065023D when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB47C ff7 by func_0065023D */

/* WHAT IT DOES: Frees the memory of a new in func_0065023D when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB487 ff7 by func_0065023D */

/* WHAT IT DOES: Frees the memory of a new in func_0065023D when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB492 ff7 by func_0065023D */

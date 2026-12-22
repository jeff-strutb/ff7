#include "game.h"

/* @draft 0x0060B940 ff7 func_0060B940 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0060B940(int arg0)
{
    int unused_108n;
    int local_104d;
    int local_100a[64];

    if (!arg0) {
        return 0;
    }
    strcpy((char *)(int)local_100a, D_00CF0960);
    strcat((char *)(int)local_100a, (char *)arg0);
    strcpy(D_00CB35A0, (char *)arg0);
    func_0060DA44(func_00675C8B());
    local_104d = strlen(D_00CB35A0);
    D_00CB359C[local_104d] = 0;
    if (!func_006306A4((int)D_00CB35A0)) {
        return 0;
    }
    D_00CB0C98 = func_0063083A(0);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0060BA3A ff7 func_0060BA3A */
void func_0060BA3A(void)
{
}

/* @draft 0x0060BA3F ff7 func_0060BA3F */
void func_0060BA3F(P_00CB2210 *arg0)
{
    int local_4i;

    local_4i = D_00CB24A0 >> 16;
    if (!D_00CB0C98) {
    } else {
        D_00CB1088 = (P_00CB1088 *)&D_00CB2438;
        D_00CB2210 = arg0;
        D_00CB0D68 = 1;
        func_006308B0();
        func_0060BC6A();
        if (D_00CF0C60 || (D_00CF0C64 || D_00CF0908)) {
            D_008FBAB0 = 0;
            if (!D_00CF0904) {
                func_0060BB0B();
            }
        }
        func_0063089A((int)D_008FBABC, 0);
        func_0060C5F3();
    }
}

/* @draft 0x0060BAC8 ff7 func_0060BAC8 */
void func_0060BAC8(void)
{
    int local_8a;
    int local_4i;

    local_4i = D_00CB1088->f68 >> 16;
    local_8a = D_00CB1088->f70 >> 16;
    if (D_00CB0D68) {
        func_00630B5A();
        D_00CB0D68 = 0;
    }
    func_0060C8BD();
}

/* @draft 0x0060BB0B ff7 func_0060BB0B */
void func_0060BB0B(void)
{
    int local_104i;
    int unused_100i[64];

    if (D_00991D7C) {
        D_00CB2490 = 0;
        D_00CB2492 = 0;
        D_00CB2494 = 0;
        D_00CB2471 = 0;
        D_00991D7C = 0;
    } else {
        D_00CB1070 = 0;
        D_00CB2218 = 0;
        D_00CB121C = 0;
        for (local_104i = 0; local_104i < 0x500; local_104i++) {
            D_00DB1EC4[local_104i] = 0;
        }
        for (local_104i = 0; local_104i < 3; local_104i++) {
            D_00DB1818[local_104i] = 255;
            D_00DB1FCD[local_104i] = 255;
        }
        D_00DB1818[0] = 0;
        D_00DB23C6 = 1;
        D_00DB1FCD[0] = 0;
        D_00DB222C[0] = 255;
        D_00DB1EE0 = 255;
        D_00DB1EE1 = 255;
        D_00DB1EA0 = 0;
        D_00DB1EA4 = 0;
        D_00CB2490 = 0;
        D_00CB2492 = 0;
        D_00CB2494 = 0;
        D_00CB2471 = 0;
        D_00CB1F38 = 0;
        D_00CB243C = 0x7fff;
        D_00CB243E = 0x7fff;
        D_00CB245A = 0;
        D_00CB245C = 0;
    }
}

/* @draft 0x0060BC6A ff7 func_0060BC6A */
void func_0060BC6A(void)
{
    int local_8a;
    int local_4i;

    D_00CB1088->f01 = 0;
    D_00CB1088->f02 = 0;
    D_00CB1088->f26 = 0;
    D_00CB1088->f28 = D_00CB0C98->f03;
    D_00CB1088->f2A = 0;
    D_00CB1088->f2C = 0;
    D_00CB1088->f2E = 1;
    D_00CB1088->f30 = 2;
    D_00CB1088->f32 = 0;
    D_00CB1ABC = 0;
    D_00CB1088->f33 = 0;
    D_00CB1088->f34 = 0;
    D_00CB1088->f35 = 0;
    D_00CB1088->f3B = 0;
    D_00CB1088->f36 = 0;
    D_00CB1088->f37 = 0;
    D_00CB1088->f38 = 0;
    D_00CB1088->f48 = 0x157c0;
    D_00CB1088->f44 = 0;
    D_00CB1088->f40 = 0;
    D_00CB1088->f3E = 0;
    D_00CB1088->f3D = 0;
    D_00CB1088->f3C = 0;
    D_00CB1088->f12 = 0;
    D_00CB1088->f13 = 0;
    D_00CB1088->f14 = 0;
    D_00CB1088->f18 = 0;
    D_00CB1088->f1A = 0;
    D_00CB1088->f8A = 0;
    D_00CB1088->f98 = 0;
    D_00CB1088->f8B = 0;
    D_00CB1088->f99 = 0;
    D_00CB1088->f8E = 0;
    D_00CB1088->f9C = 0;
    D_00CB1088->f94 = 0;
    D_00CB1088->fA2 = 0;
    D_00CB1088->f96 = 0;
    D_00CB1088->fA4 = 0;
    D_00CB1088->f68 = 0;
    D_00CB1088->f78 = 0;
    D_00CB1088->f3A = 0;
    D_00CB1088->f1D = 0;
    D_00CB1088->f10 = *(s16 *)((char *)D_00CB0C98 + 8);
    for (local_4i = 0; local_4i < 256; local_4i++) {
        D_00CB2B80[local_4i] = 0;
    }
    for (local_4i = 0; local_4i < 8; local_4i++) {
        for (local_8a = 0; local_8a < D_00CB0C98->f02; local_8a++) {
            *(s16 *)((char *)D_00CB0D70 + local_8a * 16 + local_4i * 2) = 0;
            *(u8 *)((char *)D_00CB2228 + local_4i + local_8a * 8) = 0;
            *(u8 *)((char *)D_00CB2060 + local_4i + local_8a * 8) = 255;
            *(u8 *)((char *)D_00CB1098 + local_4i + local_8a * 8) = 0;
        }
    }
    for (local_4i = 0; local_4i < D_00CB0C98->f02; local_4i++) {
        D_00CB21E0[local_4i] = 7;
        D_00CB1220[local_4i] = 255;
        D_00CB1FB0[local_4i] = 0;
        D_00CB1EE0[local_4i] = 0;
        D_00CB0CB0[local_4i] = 255;
    }
    for (local_4i = 0; local_4i < D_00CB0C98->f03; local_4i++) {
        D_00CB2210[local_4i].f6C = 0;
        D_00CB2210[local_4i].f0C = 0;
        D_00CB2210[local_4i].f10 = 0;
        D_00CB2210[local_4i].f14 = 0;
        D_00CB2210[local_4i].f78 = 0;
        D_00CB2210[local_4i].f7A = 0;
        D_00CB2210[local_4i].f36 = 0;
        D_00CB2210[local_4i].f38 = 0;
        D_00CB2210[local_4i].f3B = 0;
        D_00CB2210[local_4i].f39 = 0;
        D_00CB2210[local_4i].f3A = 0;
        D_00CB2210[local_4i].f3C = 0;
        D_00CB2210[local_4i].f3E = 0;
        D_00CB2210[local_4i].f40 = 0;
        D_00CB2210[local_4i].f48 = 0;
        D_00CB2210[local_4i].f50 = 0;
        D_00CB2210[local_4i].f44 = 0;
        D_00CB2210[local_4i].f4C = 0;
        D_00CB2210[local_4i].f54 = 0;
        D_00CB2210[local_4i].f46 = 0;
        D_00CB2210[local_4i].f4E = 0;
        D_00CB2210[local_4i].f56 = 0;
        D_00CB2210[local_4i].f58 = 0;
        D_00CB2210[local_4i].f5A = 0;
        D_00CB2210[local_4i].f5C = 0;
        D_00CB2210[local_4i].f64 = 0;
        D_00CB2210[local_4i].f66 = 16;
        D_00CB2210[local_4i].f7C = 0;
        D_00CB2210[local_4i].f80 = 0;
        D_00CB2210[local_4i].f84 = 0;
        D_00CB2210[local_4i].f68 = 0;
        D_00CB2210[local_4i].f6A = 0;
        D_00CB2210[local_4i].f62 = 0;
        D_00CB2210[local_4i].f76 = D_00CB1088->f10 * 0x400 / 512;
        D_00CB2210[local_4i].f63 = 0;
        D_00CB2210[local_4i].f6E = 0;
        D_00CB2210[local_4i].f70 = 0;
        D_00CB2210[local_4i].f60 = 0;
        D_00CB2210[local_4i].f5E = 0;
        D_00CB2210[local_4i].f5F = 0;
        D_00CB2210[local_4i].f61 = 0;
        D_00CB2210[local_4i].f37 = 0;
        D_00CB2210[local_4i].f72 = D_00CB1088->f10 * 30 / 512;
        D_00CB2210[local_4i].f74 = D_00CB1088->f10 * 80 / 512;
        D_00CB1F28[local_4i] = 0;
        D_00CB2030[local_4i] = 0;
        D_00CB2410[local_4i] = 16;
        D_00CB0C70[local_4i] = 16;
        D_00CB2210[local_4i].f00 = 0;
        D_00CB2210[local_4i].f02 = 0;
        D_00CB2210[local_4i].f04 = 0;
        D_00CB2210[local_4i].f08 = 0;
        D_00CB2210[local_4i].f0A = 0;
    }
    for (local_4i = 0; local_4i < 64; local_4i++) {
        *(u8 *)((char *)D_00CB1088 + local_4i + 242) = 0;
    }
    for (local_4i = 0; local_4i < 64; local_4i++) {
        *(u8 *)((char *)D_00CB1088 + local_4i + 178) = 0;
    }
    for (local_4i = 0; local_4i < 64; local_4i++) {
        for (local_8a = 0; local_8a < 16; local_8a++) {
            *(s16 *)((char *)D_00CB12B8 + local_4i * 32 + local_8a * 2) = 0;
        }
    }
    for (local_4i = 0; local_4i < 32; local_4i++) {
        D_00CB3620[local_4i].f11 = 0;
        D_00CB3620[local_4i].f10 = 0;
        D_00CB3620[local_4i].f0F = 0;
        D_00CB3620[local_4i].f0E = 0;
        D_00CB3620[local_4i].f12 = 0;
        D_00CB3620[local_4i].f13 = 0;
        D_00CB3620[local_4i].f0C = 0;
        D_00CB3620[local_4i].f0D = 0;
        D_00CB3620[local_4i].f16 = 0;
        D_00CB3620[local_4i].f00 = 0;
        D_00CB3620[local_4i].f02 = 0;
        D_00CB3620[local_4i].f04 = 0;
        D_00CB3620[local_4i].f06 = 0;
        D_00CB3620[local_4i].f08 = 0;
        D_00CB3620[local_4i].f0A = 0;
    }
    D_00CB1F3C = 0;
    for (local_4i = 0; local_4i < 9; local_4i++) {
        D_00CB2048[local_4i] = 255;
    }
    D_00CB1F9C = 255;
    D_00DB1EE3 |= 3;
    D_00CB1218 = 0;
}

/* WHAT IT DOES: Runs the start script of every entity of the field, before the field is shown.
 * HOW: Reads the entity's first script offset from the table behind the names, runs its opcodes until one is 0, and
 *      leaves the entity's script at the opcode after that.
 * Entry: nothing. Exit: nothing; D_00CB23A8 holds where each entity goes on. */
/* @implements 0x0060C5F3 ff7 func_0060C5F3 */
void func_0060C5F3(void)
{
    s16 local_4i;

    D_00CB1F48 = 0;
    for (D_00CB2014 = 0; D_00CB2014 < D_00CB0C98->f02; D_00CB2014++) {
        local_4i = *(u16 *)((char *)D_00CB0C98 + 6) * 4;
        D_00CB23A8[D_00CB2014] = ((u8 *)D_00CB0C98)[D_00CB0C98->f02 * 8 + D_00CB2014 * 64 + local_4i + 32];
        D_00CB23A8[D_00CB2014] |= ((u8 *)D_00CB0C98 + (D_00CB0C98->f02 * 8 + D_00CB2014 * 64 + 32))[local_4i + 1] * 256;
        while ((D_00CB1F40 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014])) != 0) {
            ((int (*)())D_008FB5A0[D_00CB1F40])();
        }
        D_00CB23A8[D_00CB2014]++;
    }
    D_00CB2014 = 0;
}

/* @draft 0x0060C73B ff7 func_0060C73B */
void func_0060C73B(void)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    for (local_10i = 0; local_10i < 3; local_10i++) {
        local_4i = D_00DB1FCD[local_10i];
        if (local_4i != 255) {
            local_Cd = D_00CB2048[local_4i];
            if (local_Cd != 255) {
                local_8e = D_00CB1220[local_Cd];
                if (local_8e != 255 && (local_8e < D_00CF0DEE && D_00CF0DE8)) {
                    D_00CF0DE8[local_8e].f00 = 1;
                }
            }
        }
    }
    for (local_10i = 0; local_10i < D_00CF0DEE; local_10i++) {
        if (!D_00CF0DE8[local_10i].f00) {
            for (local_Cd = 0; local_Cd < D_00CB0C98->f02; local_Cd++) {
                if (D_00CB1220[local_Cd] == local_10i) {
                    D_00CB1220[local_Cd] = 255;
                    D_00CB2210[local_10i].f62 = 0;
                    D_00CB2210[local_10i].f5F = 1;
                    D_00CB2210[local_10i].f61 = 1;
                }
            }
        }
    }
}

/* @draft 0x0060C8BD ff7 func_0060C8BD */
void func_0060C8BD(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    s16 local_10c;
    int local_Ch;
    u16 local_8g;
    u16 local_4i;

    local_14d = 0;
    local_8g = D_00DB1EA0 / 0xe10;
    if (local_8g > 255) {
        local_8g = 255;
    }
    D_00DB1ED4 = local_8g;
    local_8g = D_00DB1EA0 % 0xe10;
    local_10c = local_8g / 60;
    D_00DB1ED5 = local_10c;
    local_4i = local_8g % 60;
    if (D_00DB1ED6 != local_4i) {
        D_00DB1ED6 = local_4i;
        D_00DB1ED7 = 0;
    } else {
        D_00DB1ED7++;
    }
    local_8g = D_00DB1EA4 / 0xe10;
    if (local_8g > 255) {
        local_8g = 255;
    }
    D_00DB1ED8 = local_8g;
    local_8g = D_00DB1EA4 % 0xe10;
    local_10c = local_8g / 60;
    D_00DB1ED9 = local_10c;
    local_4i = local_8g % 60;
    if (D_00DB1EDA[0] != local_4i) {
        D_00DB1EDA[0] = local_4i;
        D_00DB1EDB = 30;
    } else if (D_00DB1EDB) {
        D_00DB1EDB--;
    }
    local_Ch = D_00CB0C98->f03;
    for (local_18f = 0; local_18f < local_Ch; local_18f++) {
        if (D_00CB2210[local_18f].f60) {
            if (!D_00CB1088->f32 && !local_14d) {
                func_0060D20B(D_00CB2210[local_18f].f5D, 1, 1);
                local_14d = 1;
            }
            D_00CB2210[local_18f].f60 = 0;
        }
        if (D_00CB2210[local_18f].f5E) {
            func_0060D20B(D_00CB2210[local_18f].f5D, 1, 2);
            D_00CB2210[local_18f].f5E = 0;
        }
    }
    for (local_18f = 0; local_18f < D_00CB1F3C; local_18f++) {
        if (D_00CB3620[local_18f].f11) {
            if (!D_00CB1088->f32) {
                func_0060D20B(D_00CB3620[local_18f].f0D, 1, 1);
            }
            D_00CB3620[local_18f].f11 = 0;
        }
        if (D_00CB3620[local_18f].f10) {
            func_0060D20B(D_00CB3620[local_18f].f0D, 1, 2);
            D_00CB3620[local_18f].f10 = 0;
        }
        if (D_00CB3620[local_18f].f0F) {
            func_0060D20B(D_00CB3620[local_18f].f0D, 1, 3);
            D_00CB3620[local_18f].f0F = 0;
        }
        if (D_00CB3620[local_18f].f12) {
            func_0060D20B(D_00CB3620[local_18f].f0D, 1, 5);
            D_00CB3620[local_18f].f12 = 0;
        }
        if (D_00CB3620[local_18f].f13) {
            func_0060D20B(D_00CB3620[local_18f].f0D, 1, 6);
            D_00CB3620[local_18f].f13 = 0;
        }
        if (D_00CB3620[local_18f].f0E) {
            func_0060D20B(D_00CB3620[local_18f].f0D, 1, 4);
        }
    }
    local_Ch = D_00CB0C98->f02;
    do {
        if (D_00CB2014 >= D_00CB0C98->f02) {
            D_00CB2014 = 0;
        }
        if (D_00CB1EE0[D_00CB2014] && D_00CB1F9C != D_00CB2014) {
            goto L_0060CD3A;
        }
        local_1Ck = 8;
        do {
            D_00CB1F40 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014]) & 0xff;
            if (((int (*)())D_008FB5A0[D_00CB1F40])()) {
                goto L_0060CD3A;
            }
            local_1Ck--;
        } while (local_1Ck);
L_0060CD3A:
        D_00CB2014++;
        local_Ch--;
    } while (local_Ch);
    func_0060CD96();
    if (D_008FBAD0 && D_00CF0B18 == 169) {
        D_00CB246A = 0;
    }
    D_008FBAD0 = 0;
}

/* @draft 0x0060CD96 ff7 func_0060CD96 */
void func_0060CD96(void)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    for (local_4i = 0; local_4i < D_00CB0C98->f02; local_4i++) {
        if (D_00CB1220[local_4i] != 255 && (D_00CB1088->f2A != D_00CB1220[local_4i] || D_00CB1088->f32)) {
            switch (D_00CB2030[D_00CB1220[local_4i]]) {
            case 0:
                if (D_00CB2210[D_00CB1220[local_4i]].f64 != D_00CB1F28[D_00CB1220[local_4i]]) {
                    D_00CB2210[D_00CB1220[local_4i]].f64 = D_00CB1F28[D_00CB1220[local_4i]];
                    D_00CB2210[D_00CB1220[local_4i]].f66 = D_00CB0C70[D_00CB1220[local_4i]];
                    D_00CB2210[D_00CB1220[local_4i]].f68 = 0;
                    if (D_00CF0DE8) {
                        func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[local_4i] * 400), D_00CB2210[D_00CB1220[local_4i]].f64);
                        D_00CB2210[D_00CB1220[local_4i]].f6A = D_00CF0DE8[D_00CB1220[local_4i]].f178->f08 - 1;
                    }
                } else {
                    if (D_00CF0DE8) {
                        D_00CB2210[D_00CB1220[local_4i]].f6A = D_00CF0DE8[D_00CB1220[local_4i]].f178->f08 - 1;
                    }
                    if (D_00CB2210[D_00CB1220[local_4i]].f68 >> 4 >= D_00CB2210[D_00CB1220[local_4i]].f6A) {
                        D_00CB2210[D_00CB1220[local_4i]].f68 = 0;
                    }
                }
                break;
            case 1:
                if (D_00CB2210[D_00CB1220[local_4i]].f68 >> 4 >= D_00CB2210[D_00CB1220[local_4i]].f6A) {
                    D_00CB2210[D_00CB1220[local_4i]].f68 = 0;
                }
                break;
            case 2:
                if (D_00CB2210[D_00CB1220[local_4i]].f68 >> 4 >= D_00CB2210[D_00CB1220[local_4i]].f6A) {
                    D_00CB2030[D_00CB1220[local_4i]] = 4;
                    D_00CB2210[D_00CB1220[local_4i]].f68 = D_00CB2210[D_00CB1220[local_4i]].f6A * 16;
                }
                break;
            case 3:
            case 4:
                D_00CB2210[D_00CB1220[local_4i]].f68 = D_00CB2210[D_00CB1220[local_4i]].f6A * 16;
                break;
            case 5:
                if (D_00CB2210[D_00CB1220[local_4i]].f68 >> 4 >= D_00CB2210[D_00CB1220[local_4i]].f6A) {
                    D_00CB2030[D_00CB1220[local_4i]] = 0;
                }
                break;
            case 6:
                if (D_00CB2210[D_00CB1220[local_4i]].f68 >> 4 >= D_00CB2210[D_00CB1220[local_4i]].f6A) {
                    D_00CB2030[D_00CB1220[local_4i]] = 3;
                }
            }
        }
    }
}

/* WHAT IT DOES: Asks an entity to run one of its scripts at a given priority.
 * HOW: When the entity is busy with something less urgent and nothing waits at that priority, its present place is put
 *      aside and it goes on at the script's start. A script that is empty is not started. The model of the
 *      entity gets its f63 cleared.
 * Entry: entity, priority (lower is more urgent), script. Exit: 0 when the entity does something as urgent or more,
 *      else 1. */
/* @implements 0x0060D20B ff7 func_0060D20B */
int func_0060D20B(s16 arg0, s16 arg1, s16 arg2)
{
    u8 local_8Cj;
    u16 local_88c;
    int unused_84e[32];
    s16 local_4i;

    if (D_00CB21E0[arg0] > arg1) {
        if (!*(u8 *)((char *)D_00CB2228 + arg0 * 8 + arg1)) {
            local_4i = *(u16 *)((char *)D_00CB0C98 + 6) * 4;
            local_88c = ((u8 *)D_00CB0C98)[D_00CB0C98->f02 * 8 + arg0 * 64 + arg2 * 2 + local_4i + 32];
            local_88c |= ((u8 *)D_00CB0C98 + (D_00CB0C98->f02 * 8 + arg0 * 64 + 32) + arg2 * 2)[local_4i + 1] * 256;
            local_8Cj = *(u8 *)((char *)D_00CB0C98 + local_88c) & 0xff;
            if (local_8Cj) {
                *(u8 *)((char *)D_00CB1098 + arg0 * 8 + arg1) = arg2;
                *(s16 *)((char *)D_00CB0D70 + arg0 * 16 + D_00CB21E0[arg0] * 2) = D_00CB23A8[arg0];
                D_00CB23A8[arg0] = local_88c;
                D_00CB21E0[arg0] = arg1;
                if (D_00CB1220[arg0] != 255) {
                    if (D_00CB2210[D_00CB1220[arg0]].f63 == 1) {
                        D_00CB2210[D_00CB1220[arg0]].f64 = 0;
                        D_00CB2210[D_00CB1220[arg0]].f68 = 0;
                        D_00CB2210[D_00CB1220[arg0]].f6A = 0;
                    }
                    D_00CB2210[D_00CB1220[arg0]].f63 = 0;
                }
                D_00CB1FB0[arg0] = 0;
                return 1;
            }
            return 1;
        }
    } else {
        return 0;
    }
    return 1;
}

/* @draft 0x0060D435 ff7 func_0060D435 */
void func_0060D435(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    D_00CB1AC4 = 0x7fff;
    D_00CB1AC0 = 0x7fff;
    D_00CB2020 = 0;
    func_00630310(arg0, arg1);
}

/* @draft 0x0060D463 ff7 func_0060D463 */
void func_0060D463(void)
{
    if (D_00CB1088->f80 & 0x100) {
        D_00DB21E2 ^= 1;
    }
    if ((D_00DB21E2 == 1 && !D_00CB1088->f32) || D_00DB21E2 & 2) {
        func_0060D4E2();
    }
}

/* @draft 0x0060D4B9 ff7 func_0060D4B9 */
void func_0060D4B9(void)
{
    if (D_00CB1088->f80 & 0x100) {
        D_00DB21E2 ^= 1;
    }
}

/* @draft 0x0060D4E2 ff7 func_0060D4E2 */
void func_0060D4E2(void)
{
    S_00428FFC_mC *local_4Cl;
    float local_48j;
    float local_44g;
    int local_40i;
    float local_3Ci;
    float local_38f;
    int local_34g;
    int local_30d;
    int local_2Ch;
    float local_28b;
    float local_24c;
    int local_20p;
    float local_1Cc;
    float local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    if (D_00CB1218) {
        return;
    }
    if (D_00CB1AC4 == 0x7fff && D_00CB1AC0 == 0x7fff) {
        return;
    }
    if (D_00CB1AC4 < -100 || D_00CB1AC0 < -100) {
        return;
    }
    if (D_00CB1AC4 > D_00CF08A0 * 320 + D_00CF08B4) {
        D_00CB1AC4 = D_00CF08A0 * 320 + D_00CF08B4;
    }
    if (D_00CB1AC4 < D_00CF08B4) {
        D_00CB1AC4 = D_00CF08B4;
    }
    if (D_00CB1AC0 > D_00CF08A0 * 224 + D_00CF08B4) {
        D_00CB1AC0 = D_00CF08A0 * 224 + D_00CF08B4;
    }
    if (D_00CB1AC0 < D_00CF08B4 - 32) {
        D_00CB1AC0 = D_00CF08B4 - 32;
    }
    if (D_00CB1AC4 > D_00CF08BC) {
        local_28b = D_00CB3920 + D_00CF08D0;
        local_20p = *(int *)&local_28b;
        local_18a = D_00CB3920;
        local_10o = *(int *)&local_18a;
        local_48j = (float)D_00CB1AC4 - D_00CF08C4;
        local_40i = *(int *)&local_48j;
        local_38f = local_48j + D_00CF08C4;
        local_30d = *(int *)&local_38f;
    } else {
        local_28b = D_00CB3920;
        local_20p = *(int *)&local_28b;
        local_18a = D_00CB3920 + D_00CF08D0;
        local_10o = *(int *)&local_18a;
        local_48j = (float)D_00CB1AC4;
        local_40i = *(int *)&local_48j;
        local_38f = local_48j + D_00CF08C4;
        local_30d = *(int *)&local_38f;
    }
    if (D_00CB1AC0 < D_00CF08C0) {
        local_24c = D_00CB3924 + D_00CF08D4;
        local_1Cc = D_00CB3924;
        local_14n = *(int *)&local_24c;
        local_Ck = *(int *)&local_1Cc;
        local_44g = (float)D_00CB1AC0 + D_00CF08CC;
        local_3Ci = local_44g + D_00CF08C4;
        local_34g = *(int *)&local_44g;
        local_2Ch = *(int *)&local_3Ci;
    } else {
        local_24c = D_00CB3924;
        local_1Cc = D_00CB3924 + D_00CF08D4;
        local_14n = *(int *)&local_24c;
        local_Ck = *(int *)&local_1Cc;
        local_44g = (float)D_00CB1AC0 - D_00CF08C4 + D_00CF08CC;
        local_3Ci = local_44g + D_00CF08C4;
        local_34g = *(int *)&local_44g;
        local_2Ch = *(int *)&local_3Ci;
    }
    D_00CB2020 ^= 1;
    local_4Cl = D_00CF0B40;
    local_8i = 0x3727c5ac;
    local_4i = 1;
    func_00639F5F((S_00639F5F_8 *)(int)&local_4Cl);
    D_00CF0B44 = 1;
}

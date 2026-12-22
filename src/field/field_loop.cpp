#include "game.h"

/* @draft 0x0063BA80 ff7 func_0063BA80 */
void func_0063BA80(int arg0)
{
    D_00CF123C = arg0;
}

/* @draft 0x0063BA8D ff7 func_0063BA8D */
int func_0063BA8D(void)
{
    return D_00CF123C;
}

/* @draft 0x0063BA97 ff7 func_0063BA97 */
void func_0063BA97(void)
{
    func_0060BA3F((P_00CB2210 *)&D_00CB2D20[0].f00);
}

/* @draft 0x0063BAA9 ff7 func_0063BAA9 */
void func_0063BAA9(void)
{
    D_00CB2C80 = 0;
    D_00CB2C8C = 0;
}

/* @draft 0x0063BAC0 ff7 func_0063BAC0 */
void func_0063BAC0(void)
{
    D_00CB2C90 = D_00CB2C80;
}

/* @draft 0x0063BAD1 ff7 func_0063BAD1 */
void func_0063BAD1(void)
{
    int local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    if (D_00CF0B18 == 502) {
        for (local_10i = 0; local_10i <= 8; local_10i++) {
            D_00CF10F8[local_10i] = 0;
        }
        for (local_10i = 0; local_10i < 3; local_10i++) {
            local_4i = D_00DB1FCD[local_10i];
            if (local_4i != 255) {
                local_Cd = D_00CB2048[local_4i];
                if (local_Cd != 255) {
                    local_8e = D_00CB1220[local_Cd];
                    if (local_8e != 255 && local_8e <= 8) {
                        D_00CF10F8[local_8e] = 1;
                    }
                }
            }
        }
    }
}

/* @draft 0x0063BB98 ff7 func_0063BB98 */
void func_0063BB98(void)
{
    int local_8a;
    int local_4i;

    func_0063BAC0();
    D_00CF1234 = 0;
    D_00CF1140 = 0;
    D_00CB2CE8 = 0;
    D_00CB1F20 = 0;
    D_00CF1230 = 0;
    if (D_00CB2434 == 2) {
        D_00CB0D68 = 1;
        if (D_00CB2D08 == 1) {
            D_00CB2D08 = 0;
            D_00CB2D14 = 0;
            D_00CB2D18 = 0;
            D_00CB2439 = 0;
        }
        func_0073FA6F();
        D_00CF15C8->f00 = 24;
        if (D_00CB2480 != 0x157c0) {
            D_00CF15C8->f04 = D_00CB2480;
        } else {
            D_00CF15C8->f04 = D_00CF0958;
        }
        D_00CF15C8->f08 = 4;
        func_00736F40(D_00CF15C8->f00, D_00CF15C8->f04, D_00CF15C8->f08, 0, 0, 0, 0, 0, 0);
    }
    if (D_00CB2434 != 13) {
        D_00CF1230 = 1;
        D_00CF11A0 = 0;
        D_00CB2484 = 1;
        D_00CB2488 = 16;
        D_00CB2486 = 256;
        D_00CB248A = 0;
        D_00CB248C = 0;
        D_00CB248E = 0;
    }
    if (!D_00CB2434 || (D_00CB2434 == 1 || (D_00CB2434 == 3 || (D_00CB2434 == 6 || (D_00CB2434 == 8 || (D_00CB2434 == 7 || (D_00CB2434 == 9 || (D_00CB2434 == 11 || (D_00CB2434 == 10 || (!D_00CB1088 || !D_00CB2210)))))))))) {
        D_00CB2C94 = 0;
        D_00CB2CA0 = 0;
        D_00CB2CA4 = 0;
        D_00CB2CB8 = 160;
        D_00CB2CBC = 120;
        func_0073FABA();
        D_00CB24DE = 0;
        D_00CB24E0 = 0;
        D_00CB24E2 = 0;
        D_00CB24E4 = 0;
        D_00CB24A4 = 0;
        D_00CB24A0 = 0;
        D_00CB24A8 = 0;
        D_00CB24AC = 0;
        D_00CB24B4 = 0;
        D_00CB24B0 = 0;
        D_00CB24B8 = 0;
        D_00CB24BC = 0;
        D_00CB24E6 = 1;
        D_00CB24E8 = 0xfff;
        D_00CB244E = D_00CF0B04->f0A;
        D_00CB108C = 1;
        func_0063BA97();
        func_0064365F();
        func_0064918B();
        func_00642D4C();
        D_00CB121C = 0;
        D_00CB1070 = 0;
        D_00CB2218 = 0;
        func_00649240();
        D_00CB2CDC = D_00CB2462;
        D_00CB2D20[D_00CB2CDC].f38 = D_00CB245C;
        if (!(D_00DB2347 & 0x80)) {
            D_00CB1F10 = 0;
        } else {
            D_00CB1F10 = 255;
        }
        D_00CB2D14 = 0;
        func_00633B9F();
        for (local_4i = 0; local_4i < 16; local_4i++) {
            D_00CB1078[local_4i] = 255;
        }
        func_00638390((S_006380E7_C *)((int)D_00CF0B04 + 344));
    } else {
        func_0063091A();
        func_00649240();
        D_00CB108C = 1;
        local_8a = *D_00CF0AE4;
        D_00CF0DF4 = (P_00CF0DF4 *)((int)D_00CF0AE4 + 4);
        D_00CF0DF8 = (s16 *)((int)D_00CF0AE4 + local_8a * 24 + 4);
        D_00CB245E = 2;
    }
    func_0063BAD1();
    func_00637DF8((S_00637DF8_8 *)&D_00CB3620[0].f00);
    D_00CB2CFC = 0;
    D_00CF11A8 = 0;
    D_00CF122C = 0;
}

/* @draft 0x0063BF6F ff7 func_0063BF6F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0063BF6F(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_006EAED5(0);
    if (D_00CB108C == 13) {
        func_00408056();
        switch (D_00CB2439) {
        case 15:
            func_006C1F42();
            break;
        case 16:
            func_006C1F4C();
            break;
        case 17:
            func_006C1F56(D_00CB243A);
            break;
        case 21:
            func_006C1FF3();
            break;
        case 22:
            func_006C1FFD(D_00CB243A);
            break;
        case 23:
            func_006C200E(D_00CB243A);
            break;
        case 24:
            func_006C1F8E();
        }
        if (D_00CB2439 != 25) {
            func_0061C4E7();
        }
        D_00CB245E = 2;
        D_00CB2434 = 13;
        D_00CB108C = 1;
    }
    func_0073ACD3();
    func_0063BA80(0);
    D_00CB2024 = D_00CB2024 & 1;
    func_0040B23B();
    D_00CB2438 = D_00CB2024;
    func_0063A2B6();
    local_18 = func_006494C7((int)&D_00CB2CA0, (int)&D_00CB2CA4);
    D_00CB24C0 = func_004186D3();
    if (D_00CF0B18 == 116 && D_00CB24C0 == 0x6e0) {
        func_00738215(2, 0, 0);
        D_00CB1088->f48 = 2;
        D_00CF0958 = 2;
    }
    if (D_00CB108C != 5) {
        func_0060BAC8();
    }
    D_00CB2CDC = D_00CB2462;
    func_006430CC();
    func_006439D2();
    func_00642E6B((S_00642E6B_8 *)D_00CB24C2);
    func_00642E6B((S_00642E6B_8 *)D_00CB24D0);
    func_00643D25();
    if (D_00CB2439 == 13) {
        D_00CB108C = 12;
        func_0063BA80(2);
    }
    if (D_00CB2439 == 25) {
        D_00CB2434 = 1;
        D_00CB108C = 16;
        func_0063BA80(2);
    }
    if (D_00CB2439 == 15 || (D_00CB2439 == 16 || (D_00CB2439 == 17 || (D_00CB2439 == 21 || (D_00CB2439 == 22 || (D_00CB2439 == 23 || D_00CB2439 == 24)))))) {
        D_00CB2434 = 1;
        D_00CB108C = 13;
    }
    if (D_00CB2439 == 6 || (D_00CB2439 == 7 || (D_00CB2439 == 9 || (D_00CB2439 == 14 || (D_00CB2439 == 8 || (D_00CB2439 == 18 || D_00CB2439 == 19)))))) {
        D_00CB2434 = 1;
        D_00CB108C = 5;
    }
    if (D_00CB2439 == 26) {
        D_00CB2434 = 1;
        D_00CB108C = 19;
        func_0063BA80(2);
        return 0;
    }
    if (local_18 & 0x10 && (!D_00CB246C && !D_00CB2CE8)) {
        D_00CB2434 = 1;
        D_00CB108C = 5;
        D_00CB2439 = 9;
        D_00CB243A = 0;
    }
    if (D_00CB2439 == 5) {
        D_00CB2434 = 1;
        D_00CB108C = 25;
        func_0063BA80(2);
        return 0;
    }
    if (D_00CB2439 == 2) {
        D_00CB243C = D_00CB2D20[D_00CB2CDC].f0C / 0x1000;
        D_00CB243E = D_00CB2D20[D_00CB2CDC].f10 / 0x1000;
        D_00CB245A = D_00CB2D20[D_00CB2CDC].f78;
        D_00CB2434 = 1;
        D_00CB108C = 23;
        func_0063BA80(2);
        local_4i->fA48 = 0;
    }
    if (D_00CB2439 == 12) {
        D_00CB249C = D_00CB2C80;
        D_00CB2C80 = D_00CB243A;
        D_00CB2434 = 1;
        switch (D_00CB252A[0]) {
        case 0:
            D_00CB108C = 6;
            strcpy((char *)&D_00CF11A8, "Event completes -- Highway");
            break;
        case 1:
            D_00CB108C = 7;
            strcpy((char *)&D_00CF11A8, "Event completes -- Chocobo");
            break;
        case 2:
            D_00CB108C = 8;
            strcpy((char *)&D_00CF11A8, "Event completes -- Snow Board");
            break;
        case 3:
            D_00CB108C = 9;
            strcpy((char *)&D_00CF11A8, "Event completes -- Condor War");
            break;
        case 4:
            D_00CB108C = 10;
            strcpy((char *)&D_00CF11A8, "Event completes -- Sub Marine");
            break;
        case 5:
            D_00CB108C = 11;
            strcpy((char *)&D_00CF11A8, "Event completes -- Jet");
            break;
        case 6:
            D_00CB108C = 14;
            strcpy((char *)&D_00CF11A8, "Event completes -- Snow Board 2");
        }
        func_0063BA80(2);
    }
    if (D_00CB108C == 1 && D_00CB2439 != 1) {
        func_00634236(local_18);
    }
    func_00637CA5((S_00637CA5_8 *)(D_00CB2CDC * 136 + (int)&D_00CB2D20[0].f00), (S_006380E7_C *)&D_00CB3620[0].f00);
    func_006361F4();
    func_00644B97();
    func_0064499C((S_00663133_8 *)&D_00CF0A88[0].f00);
    func_0064D50B((S_00663133_8 *)&D_00CF0A88[0].f00, (S_0064D50B_C *)((int)D_00CF0B04 + 56));
    func_0063B63B();
    if (D_00CB108C == 5) {
        if (D_00CB2484 && !D_00CF122C) {
            func_0063BA80(1);
        } else {
            func_006EAED5(1);
            if (!D_00CB2484 && !D_00CF122C) {
                D_00CB2484 = 13;
                D_00CB1F44 = 13;
                D_00CB2486 = 0;
                D_00CB1ED8 = 1;
                D_00CF122C = 1;
            } else if (!D_00CB2484) {
                func_0063BA80(1);
            }
        }
    }
    if (D_00CB2439 == 1) {
        func_006EAED5(1);
        if (D_00CF122C == 3) {
            D_00CF122C = 0;
            D_00CB2434 = 1;
            D_00CB249C = D_00CB2C80;
            D_00CB2C80 = D_00CB243A;
            if (D_00CB2C80 > 0 && D_00CB2C80 < 65) {
                D_00CB108C = 3;
                func_0063BA80(2);
                D_00CB2210 = 0;
                local_Cg = 0;
                local_10e = 0;
                local_14g = 0;
                local_8g = 0x3f800000;
                func_0066022C((int)&local_14g, local_4i);
                func_006600F6(local_4i);
                func_00641677();
                local_4i->fA48 = 0;
                func_006600F6(local_4i);
                return 0;
            }
            return 1;
        }
        if (D_00CB2434 == 13) {
            D_00CB2434 = 1;
            D_00CB249C = D_00CB2C80;
            D_00CB2C80 = D_00CB243A;
            if (D_00CB2C80 > 0 && D_00CB2C80 < 65) {
                D_00CB108C = 3;
                func_0063BA80(2);
                D_00CB2210 = 0;
                local_Cg = 0;
                local_10e = 0;
                local_14g = 0;
                local_8g = 0x3f800000;
                func_0066022C((int)&local_14g, local_4i);
                func_006600F6(local_4i);
                func_00641677();
                local_4i->fA48 = 0;
                func_006600F6(local_4i);
                return 0;
            }
            return 1;
        }
        if (D_00CB2484 != 3 && D_00CB2484) {
            D_00CB2434 = 1;
            D_00CB249C = D_00CB2C80;
            D_00CB2C80 = D_00CB243A;
            if (D_00CB2C80 > 0 && D_00CB2C80 < 65) {
                D_00CB108C = 3;
                func_0063BA80(2);
                D_00CB2210 = 0;
                local_Cg = 0;
                local_10e = 0;
                local_14g = 0;
                local_8g = 0x3f800000;
                func_0066022C((int)&local_14g, local_4i);
                func_006600F6(local_4i);
                func_00641677();
                local_4i->fA48 = 0;
                func_006600F6(local_4i);
                return 0;
            }
            return 1;
        }
        if (!D_00CB2484 && !D_00CF122C) {
            D_00CB2484 = 3;
            D_00CB1F44 = 3;
            D_00CB2486 = 0;
            D_00CB1ED8 = 1;
            D_00CF122C = 1;
        } else if (!D_00CB2484) {
            D_00CB2434 = 1;
            D_00CB249C = D_00CB2C80;
            D_00CB2C80 = D_00CB243A;
            if (D_00CB2C80 > 0 && D_00CB2C80 < 65) {
                D_00CB108C = 3;
                func_0063BA80(2);
                D_00CB2210 = 0;
                local_Cg = 0;
                local_10e = 0;
                local_14g = 0;
                local_8g = 0x3f800000;
                func_0066022C((int)&local_14g, local_4i);
                func_006600F6(local_4i);
                func_00641677();
                local_4i->fA48 = 0;
                func_006600F6(local_4i);
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

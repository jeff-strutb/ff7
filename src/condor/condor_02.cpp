#include "game.h"

/* @draft 0x005F7610 ff7 func_005F7610 */
void func_005F7610(void)
{
    u16 local_8a;
    u16 local_4i;

    D_00CB07C0 = 0;
    D_00CB07C4 = 0;
    D_00CB07C8 = 0;
    D_00CB07CC = 0;
    for (local_4i = 0; local_4i < 8; local_4i++) {
        for (local_8a = 0; local_8a < 15; local_8a++) {
            *(int *)((char *)D_00CB0580 + local_4i * 72 + local_8a * 4) = 0;
        }
        D_00CB0580[local_4i].f44 = 0;
    }
}

/* @draft 0x005F76BE ff7 func_005F76BE */
void func_005F76BE(void)
{
    int unused_4m;
}

/* @draft 0x005F76C6 ff7 func_005F76C6 */
void func_005F76C6(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    int *local_Cb;
    u8 local_8;
    S_005F76C6_m4 *local_4i;

    D_00C644E8 = 10;
    D_00C53C84 = 1;
    local_4i = (S_005F76C6_m4 *)&D_00DB1320;
    local_8 = local_4i->fC4D;
    D_00CB0488 = local_8 & 0xff;
    if (D_00CB0488 >= 7) {
        D_00CB0488 = 0;
    }
    D_00C6452C = local_4i->fC57;
    local_Cb = (int *)((int)local_4i + 0xb7c);
    D_00CADE90 = *local_Cb;
    D_00CADD48 = (P_00CADD48 *)D_00CB0578;
    D_00CADEBC = 0;
    func_005F41E3(arg0, arg1, 160, 120);
    func_005F7610();
    func_005F78E9();
    func_005FB36E(20);
}

/* @draft 0x005F7788 ff7 func_005F7788 */
void func_005F7788(void)
{
    int *local_8a;
    S_005F7788_m4 *local_4i;

    local_4i = (S_005F7788_m4 *)&D_00DB1320;
    local_4i->fC4E = D_00C52180;
    local_4i->fC53 = D_00CADE54;
    local_4i->fC4F = *(u8 *)&D_00CAE33C - D_00CADE54;
    if (D_00CADEBC == 4) {
        local_4i->fC50 = 1;
    } else {
        local_4i->fC50 = 0;
    }
    local_8a = (int *)((int)local_4i + 0xb7c);
    *local_8a = D_00CADE90;
}

/* @draft 0x005F7803 ff7 func_005F7803 */
void func_005F7803(s16 arg0)
{
    switch (arg0) {
    case 0:
        func_005F7D80();
        break;
    case 1:
        func_005FB2F1();
        func_005F78E9();
        if (D_00C53C84 == 1) {
            func_005FB36E(0);
        } else {
            func_005FB36E(20);
        }
        break;
    case 2:
        func_005FB2F1();
        if (D_00C53C84 == 1) {
            D_00C53C84 = 0;
        } else {
            D_00C53C84 = 1;
        }
        func_005F78E9();
        if (D_00C53C84 == 1) {
            func_005FB36E(20);
        } else {
            func_005FB36E(0);
        }
        func_00602723(12);
        break;
    case 3:
        func_005FB2F1();
        func_006048A0();
        func_005FB36E(0);
        func_005F78E9();
        func_005FB36E(0);
        break;
    default:
        func_005FB2F1();
    }
}

/* @draft 0x005F78E9 ff7 func_005F78E9 */
void func_005F78E9(void)
{
    s16 local_4i;

    if (D_00CADEBC == 3) {
        D_00C53C84 = 2;
    }
    D_00C644F8 = 0;
    D_00C66340 = D_00C644F8;
    D_00CADE78 = 0;
    D_00C53450 = 0;
    D_00C52028 = D_00C53450;
    D_00C52190 = D_00C52028;
    D_00C53C58 = 0;
    D_00CADEBC = 0;
    D_00CB0470 = 0;
    D_00CADFD0 = 0;
    D_00CB046C = 0;
    D_00CB0468 = 0;
    D_00C66964 = 2;
    D_00CADE70 = 0;
    D_00C52194 = D_00CADE70;
    D_00C66370 = D_00C52194;
    D_00C66974 = 0;
    D_00C66970 = D_00C66974;
    D_00C5218C = D_00C66970;
    D_00C52184 = 0;
    D_00CADEB8 = 0;
    D_00CB0478 = 0;
    D_00C52174 = 0xffff;
    D_00CADE6C = 0;
    D_00CAE33C = 0;
    D_00CADE54 = D_00CAE33C;
    D_00C52180 = D_00CADE54;
    D_00C644FC = 0;
    D_00C5219C = 0;
    D_00CAE35C = D_00C5219C;
    D_00C521A8 = 0;
    D_00C521AA = 0;
    D_00C521AC = 0;
    D_00C52A80 = 0;
    D_00C52A82 = 0;
    D_00C52A84 = 0;
    D_00C662E8 = 0;
    D_00C662EC = 0;
    D_00C662F0 = 0;
    D_00CADFC0 = 0;
    D_00CADFC4 = 0;
    D_00CADFC8 = 256;
    D_00CB0458 = 256;
    D_00CB045A = 0;
    D_00CB045C = 0;
    D_00C529D0 = D_00C66958 / D_00C644E8;
    D_00C529D4 = D_00C66958 / D_00C644E8;
    D_00C529D8 = D_00C66958 / D_00C644E8;
    D_00CADE68 = 10;
    D_00C66300 = 1;
    D_00C644A0 = 0;
    D_00C6449C = D_00C644A0;
    D_00C644AC = 96;
    D_00C53C90 = 4;
    D_00C662FC = 0;
    D_00CAE354 = 0;
    D_00CAE344 = 0xffff;
    D_00CAE384 = D_00CAE344;
    D_00C5202C = D_00CAE384;
    D_00C52150 = 0;
    D_00C644B0 = 0;
    D_00C52170 = 256;
    D_00C521A0 = 0;
    D_00CAE358 = 0;
    D_00CAE334 = 0;
    D_00CB0474 = D_00CAE334;
    D_00CAE34C = 0;
    D_00C66904 = D_00CAE34C;
    D_00CADE58 = 0;
    for (local_4i = 0; local_4i < 32; local_4i++) {
        D_00CADE98[local_4i] = 1;
    }
    func_005F2B60();
    func_006074E0();
    func_005F92AF();
    func_006067AE();
    if (D_00C53C84 == 1) {
        func_00602723(12);
    } else {
        func_00602723(1);
    }
}

/* @draft 0x005F7C45 ff7 func_005F7C45 */
void func_005F7C45(void)
{
    func_005FB3C6(0, 1);
    func_005FB3C6(0, 2);
    func_005FB3C6(0, 3);
    func_005FB3C6(0, 4);
    D_00C5202C = 0xffff;
    D_00CAE354 = 1;
    D_00C644A0 = 0;
    D_00C644AC = 0xffe0;
    func_00609D1C();
}

/* @draft 0x005F7CA3 ff7 func_005F7CA3 */
void func_005F7CA3(void)
{
    func_005F7C45();
    func_00602723(2);
    func_005FB36E(10);
    D_00C53C90 = 12;
}

/* @draft 0x005F7CCB ff7 func_005F7CCB */
void func_005F7CCB(void)
{
    func_005F7C45();
    func_00602723(7);
    if (D_00CB0488 == 6) {
        func_005FB36E(11);
    } else {
        func_005FB36E(12);
    }
    D_00C53C90 = 11;
}

/* @draft 0x005F7D0B ff7 func_005F7D0B */
void func_005F7D0B(void)
{
    if (D_00CB0478) {
        D_00CB0478 = 0;
        D_00CB07D0 = 1;
    } else {
        D_00CB07D0 = 0;
    }
    if (D_00C52174 != -1) {
        D_008F7B70 = D_00C52174;
        D_00C52174 = 0xffff;
    }
    D_00CADE78++;
    D_00C53450++;
    func_00609E73();
}

/* @draft 0x005F7D80 ff7 func_005F7D80 */
void func_005F7D80(void)
{
    func_005F7D0B();
    switch (D_00C53C90) {
    case 2:
    case 3:
    case 7:
    case 8:
    case 16:
        break;
    default:
        if (!(D_00C53C90 | D_00CAE354) && D_00C66300 <= 1) {
            D_00C52028++;
            if (D_00C52028 >= 0xe10) {
                D_00C52028 = 0;
                D_00C52190++;
            }
            func_00607697();
            func_00603681();
        }
        if (D_00C53C90 != 9 && !D_00C6449C) {
            if (D_00C53C84 != 1) {
                func_005FF2FA();
                func_006056E9();
            } else {
                func_005FF2AE();
            }
        }
    }
    if (!D_00C53C90 && (!D_00C6449C && D_00C53C84 != 1)) {
        if (!D_00CADE54 && !D_00CB0470) {
            D_00CB0470 = 1;
        }
        if (!D_00C52180 && (!D_00CB0470 && D_00CADE90 < 400)) {
            D_00CB0470 = 2;
        }
    }
    if (!D_00C53C90 && !D_00C6449C) {
        if (D_00CB0470 == 1) {
            func_005F7CA3();
        }
        if (D_00CB0470 == 2) {
            func_005F7CCB();
        }
    }
    func_005F81BA();
}

/* @draft 0x005F7F08 ff7 func_005F7F08 */
void func_005F7F08(void)
{
}

/* @draft 0x005F7F0D ff7 func_005F7F0D */
int func_005F7F0D(void)
{
    if (!D_00C66984) {
        func_005F8061(-40, 16);
        return 0;
    }
    func_00607C35(6, D_00CADE8C + 56, D_00CADE88 + 16);
    func_005F8061(-40, 16);
    func_00609111(11, 192, D_00C66358 * 16);
    func_00607C35(11, 64, 16);
    func_00609142(14, D_00C64498 + 2);
    func_00607C35(14, 56, 16);
    if (D_00C66984 == 1) {
        return 0;
    }
    func_00609111(12, 192, D_00C66360 * 16);
    func_00607C35(12, 64, 32);
    func_00609142(15, D_00C64498 + 2);
    func_00607C35(15, 56, 32);
    if (D_00C66984 == 2) {
        return 0;
    }
    func_00609111(13, 192, D_00C66368 * 16);
    func_00607C35(13, 64, 48);
    func_00609142(16, D_00C64498 + 2);
    func_00607C35(16, 56, 48);
    return 0;
}

/* @draft 0x005F8061 ff7 func_005F8061 */
void func_005F8061(s16 arg0, s16 arg1)
{
    u16 local_4i;

    local_4i = -D_00CAE388[D_00C5202C].f04;
    local_4i--;
    func_005FA0A2(arg0 + D_00C648BC->f00, arg1 + D_00C648BC->f02 + 2);
    func_005F9EC6(arg0 + D_00C648BC->f00 + 10, arg1 + D_00C648BC->f02 + 21, 2);
    func_00609142(22, local_4i & 1);
    func_00607C35(22, arg0, arg1 + 32);
    local_4i = local_4i >> 1;
    func_00609142(23, local_4i & 1);
    func_00607C35(23, arg0 + 16, arg1 + 32);
    local_4i = local_4i >> 1;
    func_00609142(24, local_4i & 1);
    func_00607C35(24, arg0 + 32, arg1 + 32);
    func_00609142(4, D_00C64498 + 2);
    func_00607C35(4, arg0, arg1);
}

/* WHAT IT DOES: Runs one frame of the fort battle's panels and pictures over the field.
 * HOW: Works out the place of the picture record D_00C66350 and moves two counters. What is drawn then
 *      depends on the state in D_00C53C90 and on D_00C66300. D_00C64498 becomes 0 when the chosen unit
 *      has a number below 20, and 1 when it has a higher one.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x005F81BA ff7 func_005F81BA */
void func_005F81BA(void)
{
    func_00609949();
    switch (D_00C644B0) {
    case 0:
    case 1:
        func_00609968();
        break;
    case 3:
        func_00609968();
    }
    func_006027DB();
    func_0060631A();
    if (!D_00C6695C) {
        D_00C5329C = 248;
    } else {
        D_00C5329C = 8;
    }
    D_00C66350 = D_00CAE370;
    D_00C66352 = D_00CAE372;
    if (D_00C66350 - D_00C521B0 < 40) {
        D_00C66350 = D_00C521B0 + 40;
    }
    if (D_00C66350 - D_00C521B0 > 200) {
        D_00C66350 = D_00C521B0 + 200;
    }
    if (D_00C66352 - D_00C521B4 >= 160) {
        D_00C66352 -= 112;
    }
    D_00C66350 = D_00C521B0 + 198;
    D_00C66352 = D_00C521B4 - 14;
    if (D_00CB046C >= 16) {
        D_00CB046C = -1;
    }
    D_00CB046C++;
    if (D_00CB0468) {
        D_00CB0468--;
        func_00607C35(10, 0xffff, 0xffe8);
    }
    switch (D_00C53C90) {
    case 11:
        if (D_00C644AC == 64) {
            func_005F876F(79);
        }
        func_005F8654(D_00C644AC);
        break;
    case 12:
        func_005F8654(D_00C644AC);
        break;
    case 4:
        if (D_00C53C84 != 1) {
            func_005F8654(D_00C644AC);
        }
    }
    if (D_00C53C90 == 9) {
        if (D_00C53450 & 0x20) {
            D_00C64C1E = D_00C521B0 + 136;
            D_00C64C20 = D_00C521B4 + 104;
            func_00607C35(44, 0xffff, 0);
        }
        func_005F8863();
        func_006077F5();
    } else {
        func_00609111(1, 32, 48);
        switch ((u32)D_00C66300) {
        case 0:
            break;
        case 1:
            if (!D_00CB0470 && (D_00C53C90 != 10 && D_00C53C90 != 14)) {
                if (D_00C5202C != -1) {
                    if (!D_00CAE388[D_00C5202C].f00 || D_00CAE388[D_00C5202C].f05) {
                        D_00C5202C = 0xffff;
                    } else if (!D_00C6449C) {
                        if (D_00C5202C >= 20) {
                            D_00C64498 = 1;
                        } else {
                            D_00C64498 = 0;
                        }
                        func_005F8061(-40, 16);
                        func_006063BE();
                    }
                } else if (D_00C53C90 == 5 || D_00C53C90 == 6) {
                    func_006063BE();
                } else {
                    if (!D_00CAE34C) {
                        D_00C64614 = (int)&D_00CAE370;
                        func_00607C35(5, 0xfffc, 0xffe0);
                    }
                    func_00607C35(1, 0xfffc, 0xffe0);
                }
            }
            break;
        case 2:
            if (!D_00CB0470) {
                if (D_00C5202C >= 20) {
                    D_00C64498 = 1;
                } else {
                    D_00C64498 = 0;
                }
                func_006063BE();
                func_005F7F0D();
            }
            break;
        case 3:
            if (D_00C53C90 != 15) {
                if (!D_00CAE34C) {
                    D_00C64614 = (int)&D_00C66918;
                    func_00607C35(5, 0xfffc, 0xffe0);
                }
                func_00609111(9, 144, D_00C66960 * 16);
                func_00607C35(9, 14, 0xffe0);
                func_00607C35(46, 0xfffc, 0xffe0);
            } else if (D_00C5202C != -1) {
                if (D_00C5202C >= 20) {
                    D_00C64498 = 1;
                } else {
                    D_00C64498 = 0;
                }
                func_005F8061(-40, 16);
                func_006063BE();
            }
        }
        func_005F8863();
        func_006077F5();
    }
    D_00CAE338 = 0;
    func_00604940();
}

/* @draft 0x005F8654 ff7 func_005F8654 */
void func_005F8654(s16 arg0)
{
    int local_4i;

    D_00C53C8C = arg0;
    D_00C647E6 = D_00C521B0 + 32;
    D_00C647E8 = D_00C521B4 + D_00C644AC + (-8);
    D_00C6480E = D_00C521B0 + 32;
    D_00C64810 = D_00C521B4 + D_00C644AC + 6;
    D_00C6480A = 256;
    D_00C647E2 = D_00C6480A;
    D_00C647E4 = 32;
    D_00C6480C = 16;
    if (D_008F7B70 < 0) {
    } else {
        func_00609111(17, 0, 136);
        local_4i = D_008F7B70 + 75;
        D_00C6453A[local_4i].f04 = D_00C521B0 + 32;
        D_00C6453A[local_4i].f06 = D_00C521B4 + D_00C644AC + 6;
        func_00607C35(local_4i, 0xffff, 0);
        func_00607C35(17, 0xffff, 0);
    }
}

/* @draft 0x005F876F ff7 func_005F876F */
void func_005F876F(s16 arg0)
{
    if (D_00C53450 >> 4 & 1) {
        func_00609111(21, 240, 168);
    } else {
        func_00609111(21, 240, 184);
    }
    if (D_00C53450 >> 4 & 1) {
        func_00609111(51, 224, 184);
    } else {
        func_00609111(51, 224, 168);
    }
    D_00C64886 = D_00C521B0 + 136;
    D_00C64888 = D_00C521B4 + arg0;
    func_00607C35(21, 0xffff, 0);
    D_00C64D36 = D_00C521B0 + 152;
    D_00C64D38 = D_00C521B4 + arg0;
    func_00607C35(51, 0xffff, 0);
}

/* @draft 0x005F8863 ff7 func_005F8863 */
void func_005F8863(void)
{
    s16 local_4i;

    if (D_00C53C84 != 1 && D_00C53C90 != 14) {
        if (D_00CAE35C >= 88 && (!D_00CB0470 && D_00CB046C & 8)) {
            if (!(D_00CB046C & 7)) {
                func_005FB3C6(222, 1);
            }
            D_00C649EE = D_00C521B0 + 12;
            D_00C649F0 = D_00C521B4 + 83;
            func_00607C35(30, 0xffff, 0);
        }
        D_00C64976 = D_00C521B0 + 12;
        D_00C64978 = D_00C521B4 + 80;
        func_00607C35(27, 0xffff, 0);
        D_00C6499E = D_00C521B0 + 16;
        D_00C649A0 = D_00C521B4 + 66;
        func_00607C35(28, 0xffff, 0);
        D_00C649C6 = D_00C521B0 + 16;
        D_00C649C8 = D_00C521B4 + 181;
        func_00607C35(29, 0xffff, 0);
        func_005F9D79(D_00C521B0 + 16, D_00C521B4 + 66, D_00C521B0 + 16, D_00C521B4 + 189);
        D_00C64A16 = D_00C521B0 + 12;
        D_00C64A3E = D_00C521B0 + 12;
        D_00C64A66 = D_00C521B0 + 12;
        D_00C64A8E = D_00C521B0 + 12;
        D_00C64AB6 = D_00C521B0 + 12;
        D_00C64ADE = D_00C521B0 + 12;
        local_4i = D_00CAE35C;
        if (local_4i >= 16) {
            func_00609111(31, 16, 32);
            func_005F9229(31, 163);
            func_00609111(36, 16, 16);
            func_005F9229(36, 179 - local_4i);
        } else {
            if (local_4i >= 2) {
                func_00609111(31, 16, 47);
                func_005F9229(31, 178);
            }
            func_00609111(36, 16, local_4i);
            func_005F9229(36, 163);
        }
        local_4i -= 16;
        if (local_4i >= 16) {
            func_005F9229(32, 179 - local_4i);
        }
        local_4i -= 16;
        if (local_4i >= 16) {
            func_005F9229(33, 179 - local_4i);
        }
        local_4i -= 16;
        if (local_4i >= 16) {
            func_005F9229(34, 179 - local_4i);
        }
        local_4i -= 16;
        if (local_4i >= 16) {
            func_005F9229(35, 179 - local_4i);
        }
        if (D_00C66964 >= 2) {
            func_00609142(53, 0);
        } else {
            func_00609142(53, 2);
        }
        if (D_00C66964 >= 3) {
            func_00609142(54, 0);
        } else {
            func_00609142(54, 2);
        }
        if (D_00C66964 >= 4) {
            func_00609142(55, 0);
        } else {
            func_00609142(55, 2);
        }
        func_005F925E(56, 272, 136);
        func_005F925E(52, 280, 176);
        func_005F925E(53, 280, 168);
        func_005F925E(54, 280, 160);
        func_005F925E(55, 280, 152);
        func_005F925E(57, 272, 184);
    }
    if (D_00C6449C) {
        if (!D_00CAE354) {
            D_00CAE354++;
            func_00609D1C();
        }
        if (D_00C53C90 != 17) {
            func_005F876F(63);
        }
        D_00C64836 = D_00C521B0 + 32;
        D_00C64838 = D_00C521B4 + D_00C644AC + (-24);
        func_005FA0A2(D_00C521B0 + 32, D_00C521B4 + D_00C644AC + (-21));
        func_00607C35(19, 0xffff, 0);
        func_005F8654(48);
        D_00C644A0++;
        if (D_00C644A0 >= 480) {
            D_00C6449C = 0;
            D_00CAE354 = 0;
            func_00609CF9();
            func_00609232(D_00CAE388[D_00C5202C].f06, D_00C5202C);
        }
    }
    if (D_00C53C90 == 7) {
        func_005F9EC6(D_00C521B0 + 136, D_00C521B4 + 21, 0);
        func_005F9EC6(D_00C521B0 + 136, D_00C521B4 + 33, 1);
        D_00C647E6 = D_00C521B0 + 104;
        D_00C647E8 = D_00C521B4 + 16;
        D_00C647E2 = 112;
        D_00C647E4 = 32;
        func_00609111(17, 0, 200);
        func_00607C35(17, 0xffff, 0);
        func_005FA0A2(D_00C521B0 + 64, D_00C521B4 + 141);
        D_00C64B56 = D_00C521B0 + 100 - D_00C66364 + 32;
        D_00C64B58 = D_00C521B4 + 159;
        func_005F9EC6(D_00C64B56, D_00C64B58, 2);
        D_00C64B7E = D_00C521B0 + 104 - D_00C66374 + 32;
        D_00C64B80 = D_00C521B4 + 172;
        func_005F9EC6(D_00C64B7E, D_00C64B80, 3);
        D_00C64BA6 = D_00C521B0 + 132;
        D_00C64BA8 = D_00C521B4 + 185;
        func_005F9EC6(D_00C64BA6, D_00C64BA8, 4);
        if (D_008F7B74 != -1) {
            D_00C6453A[D_008F7B74 + 130].f04 = D_00C521B0 + 166;
            D_00C6453A[D_008F7B74 + 130].f06 = D_00C521B4 + 170;
            func_00607C35(D_008F7B74 + 130, 0xffff, 0);
        }
        D_00C64B06 = D_00C521B0 + 64;
        D_00C64B08 = D_00C521B4 + 136;
        func_00607C35(37, 0xffff, 0);
        D_00C64B2E = D_00C521B0 + 64;
        D_00C64B30 = D_00C521B4 + 168;
        func_00607C35(38, 0xffff, 0);
        D_00C64C96 = D_00C521B0 + 160;
        D_00C64C98 = D_00C521B4 + 136;
        func_00607C35(47, 0xffff, 0);
        local_4i = D_00C53450 >> 3 & 3;
        if (local_4i == 3) {
            local_4i = 1;
        }
        func_00609111(58, 96, local_4i * 32 + 16);
        D_00C64E4E = D_00C521B0 + 144;
        D_00C64E50 = D_00C521B4 + 100;
        func_00607C35(58, 0xffff, 0);
    } else if (D_00C53C84 == 1) {
        if (D_00C53C90 == 10) {
            D_00C6463C = 0;
            func_00607C35(6, 0xffff, 0);
            D_00C6463C = (int)&D_00C66350;
            D_00C64CE6 = D_00C521B0 + 28;
            D_00C64CE8 = D_00C521B4 + 64;
            D_00C64CF4 = 0;
            func_00607C35(49, 0xffff, 0);
            D_00C64BCE = D_00C521B0 + 64;
            D_00C64BD0 = D_00C521B4 + 75;
            D_00C64BF6 = D_00C521B0 + 64;
            D_00C64BF8 = D_00C521B4 + 89;
            func_00607C35(42, 0xffff, 0);
            func_00607C35(43, 0xffff, 0);
            func_005F8654(48);
            D_00C644AC = D_00C53C8C;
        } else {
            if (D_00CB0C18 > 8) {
                func_005F876F(192);
            }
            if (!D_00C52194 || D_00C53C90 != 7) {
                if (D_00CB0C18 > 8) {
                    func_005F8654(176);
                } else {
                    D_00C53C8C = 176;
                }
                D_00C644AC = D_00C53C8C;
            }
        }
    }
}

/* @draft 0x005F9229 ff7 func_005F9229 */
void func_005F9229(s16 arg0, s16 arg1)
{
    D_00C6453A[arg0].f06 = D_00C521B4 + arg1;
    func_00607C35(arg0, 0xffff, 0);
}

/* @draft 0x005F925E ff7 func_005F925E */
void func_005F925E(s16 arg0, s16 arg1, s16 arg2)
{
    D_00C6453A[arg0].f04 = D_00C521B0 + arg1;
    D_00C6453A[arg0].f06 = D_00C521B4 + arg2;
    func_00607C35(arg0, 0xffff, 0);
}

/* @draft 0x005F92AF ff7 func_005F92AF */
void func_005F92AF(void)
{
    u8 local_28k[4];
    u8 local_24i[4];
    u8 local_20f[4];
    u8 local_1Cg[4];
    u8 local_18e[4];
    u8 local_14c[4];
    u8 local_10a[4];
    int local_Ci;
    int local_8h;
    int local_4i;

    local_28k[0] = 10;
    local_28k[1] = 6;
    local_28k[2] = 0;
    local_28k[3] = 0;
    local_24i[0] = 0;
    local_24i[1] = 2;
    local_24i[2] = 0;
    local_24i[3] = 4;
    local_20f[0] = 0;
    local_20f[1] = 6;
    local_20f[2] = 5;
    local_20f[3] = 0;
    local_1Cg[0] = 5;
    local_1Cg[1] = 2;
    local_1Cg[2] = 5;
    local_1Cg[3] = 4;
    local_18e[0] = 5;
    local_18e[1] = 6;
    local_18e[2] = 10;
    local_18e[3] = 6;
    local_14c[0] = 10;
    local_14c[1] = 6;
    local_14c[2] = 10;
    local_14c[3] = 6;
    local_10a[0] = 10;
    local_10a[1] = 0;
    local_10a[2] = 10;
    local_10a[3] = 2;
    D_00CAE370 = D_00C521B0 + 152;
    D_00CAE372 = D_00C521B4 + 96;
    func_00607B01(1, 32, 32, 0, 48, 6, 0, (int)&D_00CAE370, 2, 0x3e19999a);
    func_00607B01(2, 96, 16, 160, 0, 7, 0, (int)&D_00C66350, 1, 0x3f000000);
    func_00607B01(3, 96, 16, 0, 208, 0, 0, (int)&D_00C66350, 2, 0x3f000000);
    func_00607B01(4, 96, 48, 0, 0, 2, 1, (int)&D_00C66350, 1, 0x3f000000);
    func_00607B01(5, 32, 32, 64, 48, 6, 0, (int)&D_00CAE370, 2, 0x3dcccccd);
    func_00607B01(6, 16, 16, 208, 120, 0, 0, (int)&D_00C66350, 1, 0x3e19999a);
    func_00607B01(7, 16, 16, 0, 48, 6, 0, (int)&D_00C66918, 2, 0x3e19999a);
    func_00607B01(9, 48, 16, 160, 8, 0, 0, (int)&D_00C66918, 2, 0x3e99999a);
    func_00607B01(10, 16, 32, 32, 80, 6, 0, (int)&D_00C66918, 2, 0x3e99999a);
    func_00607B01(11, 48, 16, 0, 0, 7, 0, (int)&D_00C66350, 2, 0x3f000000);
    func_00607B01(12, 48, 16, 0, 0, 7, 0, (int)&D_00C66350, 2, 0x3f000000);
    func_00607B01(13, 48, 16, 0, 0, 7, 0, (int)&D_00C66350, 2, 0x3f000000);
    func_00607B01(14, 64, 16, 96, 0, 2, 1, (int)&D_00C66350, 1, 0x3f000000);
    func_00607B01(15, 64, 16, 96, 0, 2, 1, (int)&D_00C66350, 1, 0x3f000000);
    func_00607B01(16, 64, 16, 96, 0, 2, 1, (int)&D_00C66350, 1, 0x3f000000);
    func_00607B01(17, 256, 32, 0, 136, 2, 1, 0, 1, 0x3ecccccd);
    func_00607B01(18, 256, 16, 0, 224, 7, 0, 0, 2, 0x3e99999a);
    func_00607B01(19, 128, 32, 0, 112, 2, 1, 0, 1, 0x3f000000);
    func_00607B01(20, 96, 16, 160, 0, 7, 0, 0, 1, 0x3e99999a);
    func_00607B01(21, 16, 16, 240, 112, 5, 0, 0, 1, 0x3e4ccccd);
    func_00607B01(22, 16, 16, 128, 120, 0, 0, (int)&D_00C66350, 1, 0x3e99999a);
    func_00607B01(23, 16, 16, 144, 120, 0, 0, (int)&D_00C66350, 1, 0x3e99999a);
    func_00607B01(24, 16, 16, 160, 120, 0, 0, (int)&D_00C66350, 1, 0x3e99999a);
    func_00607B01(25, 16, 16, 176, 120, 0, 0, (int)&D_00C66350, 1, 0x3e99999a);
    func_00607B01(26, 16, 16, 192, 120, 0, 0, (int)&D_00C66350, 1, 0x3e99999a);
    func_00607B01(27, 16, 112, 0, 16, 0, 0, 0, 2, 0x3e4ccccd);
    func_00607B01(28, 32, 16, 32, 16, 0, 0, 0, 2, 0x3e800000);
    func_00607B01(29, 32, 16, 32, 32, 0, 0, 0, 2, 0x3e4ccccd);
    func_00607B01(30, 48, 16, 32, 0, 0, 0, 0, 2, 0x3e3851ec);
    func_00607B01(31, 16, 16, 16, 32, 0, 0, 0, 2, 0x3e99999a);
    func_00607B01(32, 16, 16, 16, 24, 0, 0, 0, 2, 0x3e99999a);
    func_00607B01(33, 16, 16, 16, 24, 0, 0, 0, 2, 0x3e99999a);
    func_00607B01(34, 16, 16, 16, 24, 0, 0, 0, 2, 0x3e99999a);
    func_00607B01(35, 16, 16, 16, 24, 0, 0, 0, 2, 0x3e99999a);
    func_00607B01(36, 16, 16, 16, 16, 0, 0, 0, 2, 0x3e99999a);
    func_00607B01(37, 96, 32, 0, 168, 2, 1, 0, 1, 0x3f000000);
    func_00607B01(38, 96, 32, 96, 168, 2, 1, 0, 1, 0x3f000000);
    func_00607B01(39, 32, 16, 96, 192, 0, 0, 0, 2, 0x3f000000);
    func_00607B01(40, 32, 16, 96, 208, 0, 0, 0, 2, 0x3f000000);
    func_00607B01(41, 32, 16, 96, 224, 0, 0, 0, 2, 0x3f000000);
    func_00607B01(42, 40, 16, 0, 224, 0, 0, 0, 5, 0x3e99999a);
    func_00607B01(43, 40, 16, 40, 224, 0, 0, 0, 5, 0x3e99999a);
    func_00607B01(44, 48, 16, 0, 128, 7, 0, 0, 2, 0x3e99999a);
    func_00607B01(45, 64, 32, 0, 144, 258, 1, 0, 2, 0x3e99999a);
    func_00607B01(46, 32, 32, 32, 80, 6, 0, (int)&D_00C66918, 2, 0x3e4ccccd);
    func_00607B01(47, 96, 64, 0, 48, 2, 1, 0, 1, 0x3f73b646);
    func_00607B01(48, 80, 32, 0, 192, 0, 0, 0, 2, 0x3f000000);
    func_00607B01(49, 96, 48, 96, 64, 2, 1, 0, 1, 0x3f000000);
    func_00607B01(50, 16, 16, 0, 224, 0, 0, 0, 1, 0x3f000000);
    func_00607B01(51, 16, 16, 224, 112, 5, 0, 0, 1, 0x3e4ccccd);
    func_00607B01(52, 16, 16, 240, 120, 0, 0, 0, 1, 0x3e4ccccd);
    func_00607B01(53, 16, 16, 240, 120, 0, 0, 0, 1, 0x3e4ccccd);
    func_00607B01(54, 16, 16, 240, 120, 0, 0, 0, 1, 0x3e4ccccd);
    func_00607B01(55, 16, 16, 240, 120, 0, 0, 0, 1, 0x3e4ccccd);
    func_00607B01(56, 48, 16, 208, 80, 0, 0, 0, 1, 0x3e4ccccd);
    func_00607B01(57, 48, 16, 208, 96, 0, 0, 0, 1, 0x3e4ccccd);
    func_00607B01(58, 32, 32, 96, 16, 6, 0, 0, 2, 0x3e4ccccd);
    for (local_Ci = 0; local_Ci < 16; local_Ci++) {
        func_00607B01(local_Ci + 59, 8, 8, local_Ci * 8 + 128, 16, 0, 0, 0, 6, 0x3e99999a);
    }
    for (local_Ci = 0; local_Ci < 14; local_Ci++) {
        local_4i = *(u8 *)((char *)local_28k + local_Ci * 2) * 16;
        local_8h = *(u8 *)((char *)local_28k + local_Ci * 2 + 1) * 16 * 16 / 8 / 2;
        func_00607B01(local_Ci + 130, 80, 32, local_4i, local_8h, 0, 0, 0, 8, 0x3e99999a);
    }
    for (local_Ci = 0; local_Ci < 24; local_Ci++) {
        func_00607B01(local_Ci + 95, 64, 16, local_Ci / 6 * 64, local_Ci % 6 * 16 + 32, 0, 0, 0, 6, 0x3e99999a);
    }
    for (local_Ci = 0; local_Ci < 10; local_Ci++) {
        func_00607B01(local_Ci + 145, 8, 16, local_Ci * 8 + 128, 0, 0, 0, 0, 6, 0x3e99999a);
    }
    for (local_Ci = 0; local_Ci < 14; local_Ci++) {
        func_00607B01(local_Ci + 155, 8, 7, local_Ci * 8 + 128, 25, 0, 0, 0, 6, 0x3e99999a);
    }
    for (local_Ci = 0; local_Ci < 19; local_Ci++) {
        if (local_Ci < 16) {
            func_00607B01(local_Ci + 75, 256, 16, 0, local_Ci * 16, 0, 0, 0, 5, 0x3e99999a);
        } else {
            switch (local_Ci) {
            case 16:
                func_00607B01(local_Ci + 75, 256, 16, 0, 16, 0, 0, 0, 7, 0x3e99999a);
                break;
            case 17:
                func_00607B01(local_Ci + 75, 256, 16, 0, 32, 0, 0, 0, 7, 0x3e99999a);
                break;
            case 18:
                func_00607B01(local_Ci + 75, 256, 16, 0, 128, 0, 0, 0, 7, 0x3e99999a);
            }
        }
    }
}

/* @draft 0x005F9D79 ff7 func_005F9D79 */
void func_005F9D79(int arg0, s16 arg1, int arg2, s16 arg3)
{
    if (D_00CB0774) {
        if (D_00CB0730) {
            D_00C6453A[D_00CB0730 + 59].f04 = arg0;
            D_00C6453A[D_00CB0730 + 59].f06 = arg1;
            func_00607C35(D_00CB0730 + 59, 0xffff, 0);
        }
        D_00C6453A[D_00CB0734 + 59].f04 = arg0 + 8;
        D_00C6453A[D_00CB0734 + 59].f06 = arg1;
        func_00607C35(D_00CB0734 + 59, 0xffff, 0);
    }
    if (D_00CB07BC) {
        if (D_00CB0778) {
            D_00C6453A[D_00CB0778 + 59].f04 = arg2;
            D_00C6453A[D_00CB0778 + 59].f06 = arg3;
            func_00607C35(D_00CB0778 + 59, 0xffff, 0);
        }
        D_00C6453A[D_00CB077C + 59].f04 = arg2 + 8;
        D_00C6453A[D_00CB077C + 59].f06 = arg3;
        func_00607C35(D_00CB077C + 59, 0xffff, 0);
    }
}

/* @draft 0x005F9EC6 ff7 func_005F9EC6 */
void func_005F9EC6(int arg0, int arg1, int arg2)
{
    int local_Cb;
    u16 local_8;
    int local_4i;

    local_Cb = 0;
    if (D_00CB0580[arg2].f44) {
        for (local_8 = 0; local_8 < D_00CB0580[arg2].f3C; local_8++) {
            local_4i = *(int *)((char *)D_00CB0580 + arg2 * 72 + local_8 * 4) || (local_8 == D_00CB0580[arg2].f3C - 1 || local_Cb);
            if (local_4i) {
                if (*(int *)((char *)D_00CB0580 + arg2 * 72 + local_8 * 4) < 16) {
                    D_00C6453A[*(int *)((char *)D_00CB0580 + arg2 * 72 + local_8 * 4) + 59].f04 = arg0 + local_8 * 8;
                    D_00C6453A[*(int *)((char *)D_00CB0580 + arg2 * 72 + local_8 * 4) + 59].f06 = arg1;
                    func_00607C35(*(int *)((char *)D_00CB0580 + arg2 * 72 + local_8 * 4) + 59, 0xffff, 0);
                    local_Cb = 1;
                } else {
                    D_00C6453A[*(int *)((char *)D_00CB0580 + arg2 * 72 + local_8 * 4) + 27].f04 = arg0 + local_8 * 8;
                    D_00C6453A[*(int *)((char *)D_00CB0580 + arg2 * 72 + local_8 * 4) + 27].f06 = arg1;
                    func_00607C35(*(int *)((char *)D_00CB0580 + arg2 * 72 + local_8 * 4) + 27, 0xffff, 0);
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws three pictures side by side.
 * HOW: Does nothing while D_00CB07CC is 0. Each picture starts where the one before it ends: the place is
 *      the sum of the widths so far, plus 8. The numbers of the pictures come from D_00CB07C0,
 *      D_00CB07C4 and D_00CB07C8.
 * Entry: x and y of the row.
 * Exit: nothing; the places in the three picture records are changed. */
/* @implements 0x005FA0A2 ff7 func_005FA0A2 */
void func_005FA0A2(int arg0, int arg1)
{
    if (D_00CB07CC) {
        D_00C6453A[D_00CB07C0 + 95].f04 = arg0 + 8;
        D_00C6453A[D_00CB07C0 + 95].f06 = arg1 + 4;
        func_00607C35(D_00CB07C0 + 95, 0xffff, 0);
        D_00C6453A[D_00CB07C4 + 145].f04 = arg0 + D_00C6453A[D_00CB07C0 + 95].f00 + 8;
        D_00C6453A[D_00CB07C4 + 145].f06 = arg1 + 4;
        func_00607C35(D_00CB07C4 + 145, 0xffff, 0);
        D_00C6453A[D_00CB07C8 + 145].f04 = arg0 + 8 + D_00C6453A[D_00CB07C0 + 95].f00 + D_00C6453A[D_00CB07C4 + 145].f00;
        D_00C6453A[D_00CB07C8 + 145].f06 = arg1 + 4;
        func_00607C35(D_00CB07C8 + 145, 0xffff, 0);
    }
}

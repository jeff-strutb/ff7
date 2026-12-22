#include "game.h"

/* @draft 0x00736F40 ff7 func_00736F40 */
int func_00736F40(u16 arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    switch (arg0) {
    case 16:
    case 20:
        local_4i = arg1;
        if (!local_4i) {
            func_0073DCAD();
            func_00738FEB();
        }
        if (local_4i <= 0 || local_4i > 98) {
            break;
        }
        D_00DCEC90 = func_00737863(local_4i);
        switch (D_00DCEC90) {
        case 0:
            func_00738FEB();
            func_0073DA7D(local_4i, 0);
            break;
        case 1:
            func_0073DCAD();
            func_00738215(local_4i, 0, 0);
        }
        local_8a = 1;
        break;
    case 21:
        func_006648F0("!!!!SADNESS!!!!  ACCESS.CPP::SOUND_SIDE_SWITCH");
        break;
    case 24:
    case 25:
        local_4i = arg1;
        if (!local_4i) {
            func_0073DCAD();
            func_00738FEB();
        }
        if (local_4i <= 0 || local_4i > 98) {
            break;
        }
        D_00DCEC90 = func_00737863(local_4i);
        switch (D_00DCEC90) {
        case 0:
            func_00738DAE(0, arg2);
            func_0073E6E5(local_4i, arg2);
            break;
        case 1:
            func_0073E6E5(0, arg2);
            func_00738DAE(local_4i, arg2 & 0xff);
        }
        local_8a = 1;
        break;
    case 155:
        func_0073DD13();
        func_00738F3B();
        local_8a = 1;
        break;
    case 154:
        func_0073DD5A();
        func_00738F93();
        local_8a = 1;
        break;
    case 192:
        func_0073E829(arg1);
        func_007390F7(arg1);
        local_8a = 1;
        break;
    case 193:
        func_0073E910(arg2, arg1);
        func_0073920C(arg2, arg1);
        local_8a = 1;
        break;
    case 194:
        func_0073EA21(arg1, arg2, arg3);
        func_007392FD(arg1 & 0xff, arg2 & 0xff, arg3 & 0xff);
        break;
    case 240:
        func_0073DCAD();
        func_00738FEB();
        local_8a = 1;
        break;
    case 208:
        func_0073937D(arg1);
        break;
    case 209:
        func_0073943A(arg1, arg2 & 0xff);
        break;
    case 210:
        func_0073946C(arg1 & 0xff, arg2, arg3);
        break;
    case 241:
        func_0073BD24();
        local_8a = 1;
        break;
    case 40:
        func_0073B320(arg1, arg2, 1);
        local_8a = 1;
        break;
    case 41:
        func_0073B320(arg1, arg2, 2);
        local_8a = 1;
        break;
    case 42:
        func_0073B320(arg1, arg2, 3);
        local_8a = 1;
        break;
    case 43:
        func_0073B320(arg1, arg2, 4);
        local_8a = 1;
        break;
    case 32:
    case 36:
        func_0073B7C6(arg1, arg2, 0, 0, 0);
        local_8a = 1;
        break;
    case 33:
    case 37:
        func_0073B7C6(arg1, arg2, arg3, 0, 0);
        local_8a = 1;
        break;
    case 34:
    case 38:
        func_0073B7C6(arg1, arg2, arg3, arg4, 0);
        local_8a = 1;
        break;
    case 35:
    case 39:
        func_0073B7C6(arg1, arg2, arg3, arg4, arg5);
        local_8a = 1;
        break;
    case 160:
        func_0073DE0B(arg1, 1);
        local_8a = 1;
        break;
    case 161:
        func_0073DE0B(arg1, 2);
        local_8a = 1;
        break;
    case 162:
        func_0073DE0B(arg1, 3);
        local_8a = 1;
        break;
    case 163:
        func_0073DE0B(arg1, 4);
        local_8a = 1;
        break;
    case 184:
        func_0073DDA3(arg1);
        local_8a = 1;
        break;
    case 164:
        func_0073DF9A(arg2, 1, arg1);
        local_8a = 1;
        break;
    case 165:
        func_0073DF9A(arg2, 2, arg1);
        local_8a = 1;
        break;
    case 166:
        func_0073DF9A(arg2, 3, arg1);
        local_8a = 1;
        break;
    case 167:
        func_0073DF9A(arg2, 4, arg1);
        local_8a = 1;
        break;
    case 185:
        func_0073DDD5(arg2, arg1);
        local_8a = 1;
        break;
    case 168:
        func_0073E159(arg1, 1);
        local_8a = 1;
        break;
    case 169:
        func_0073E159(arg1, 2);
        local_8a = 1;
        break;
    case 170:
        func_0073E159(arg1, 3);
        local_8a = 1;
        break;
    case 171:
        func_0073E159(arg1, 4);
        local_8a = 1;
        break;
    case 186:
        func_0073E0F1(arg1);
        local_8a = 1;
        break;
    case 172:
        func_0073E25E(arg2, 1, arg1);
        local_8a = 1;
        break;
    case 173:
        func_0073E25E(arg2, 2, arg1);
        local_8a = 1;
        break;
    case 174:
        func_0073E25E(arg2, 3, arg1);
        local_8a = 1;
        break;
    case 175:
        func_0073E25E(arg2, 4, arg1);
        local_8a = 1;
        break;
    case 187:
        func_0073E123(arg2, arg1);
        local_8a = 1;
        break;
    case 176:
        func_0073E3D5(arg1, 1);
        local_8a = 1;
        break;
    case 177:
        func_0073E3D5(arg1, 2);
        local_8a = 1;
        break;
    case 178:
        func_0073E3D5(arg1, 3);
        local_8a = 1;
        break;
    case 179:
        func_0073E3D5(arg1, 4);
        local_8a = 1;
        break;
    case 188:
        func_0073E36D(arg1);
        local_8a = 1;
        break;
    case 180:
        func_0073E4C9(arg2, 1, arg1);
        local_8a = 1;
        break;
    case 181:
        func_0073E4C9(arg2, 2, arg1);
        local_8a = 1;
        break;
    case 182:
        func_0073E4C9(arg2, 3, arg1);
        local_8a = 1;
        break;
    case 183:
        func_0073E4C9(arg2, 4, arg1);
        local_8a = 1;
        break;
    case 189:
        func_0073E39F(arg2, arg1);
        local_8a = 1;
        break;
    case 157:
        func_0073BA33();
        local_8a = 1;
        break;
    case 156:
        func_0073BB55();
        local_8a = 1;
        break;
    case 48:
        func_0073B9CA(arg1);
        local_8a = 1;
        break;
    case 153:
        func_0073BA33();
        func_0073DD13();
        func_00738F3B();
        local_8a = 1;
        break;
    case 152:
        func_0073BB55();
        func_0073DD5A();
        func_00738F93();
        local_8a = 1;
    }
    return local_8a;
}

/* @draft 0x00737863 ff7 func_00737863 */
int func_00737863(int arg0)
{
    switch (arg0) {
    case 1:
    case 2:
    case 7:
    case 81:
        if (D_00DD15CC) {
            return 0;
        }
        break;
    case 15:
    case 65:
    case 88:
    case 97:
        return 0;
    case 50:
    case 91:
    case 94:
        break;
    default:
        return 1;
    }
    return 1;
}

/* @draft 0x00737940 ff7 func_00737940 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00737940(S_00428FFC_mC *arg0, int arg1)
{
    int local_2F8d[32];
    int local_278j[32];
    u32 local_1F8a;
    int local_1F4o[32];
    u16 local_174e[4];
    int local_16Cg[11];
    int local_140b[16];
    int local_100a[64];

    D_00DD1588 = 1;
    func_006648F0("INITIALIZING MIDI...\n");
    func_007381D8(arg0);
    D_00DCFAE0 = 0;
    if (D_00DD15AC) {
        if (D_00DD1588) {
            func_006648F0(D_00958428);
        }
        return 1;
    }
    if (!func_0040A505((int)&D_00DD1590)) {
        if (D_00DD1588) {
            func_006648F0("no registry entry... selecting MIDI_MAPPER\n");
        }
        D_00DD1590 = -1;
    }
    if (func_0040A55E((int)&D_00DD15A8)) {
        D_00DCECA8 = D_00DD15A8 & 1;
    }
    func_00740231(midiOutGetDevCapsA(D_00DD1590, (int)local_174e, 52), "C:\\lib\\src\\sound\\midi1.cpp", 180);
    if (D_00DD1588) {
        sprintf((int)local_100a, (int)"selecting device %d:%s, mid=%d, pid=%d,\n", D_00DD1590, (int)local_16Cg, local_174e[0], local_174e[1]);
        func_006648F0((char *)(int)local_100a);
    }
    D_00DCECA0 = local_174e[0] == 125;
    if (local_174e[0] == 2) {
        strcpy((char *)(int)local_1F4o, (char *)arg0);
        local_1F8a = func_0073FE10(D_00DD1590);
        if (local_1F8a) {
            D_00DD15A0 = 1;
            D_00DD15A4 = local_1F8a;
            D_00DCEF84 = 0;
            if (local_1F8a >= 0x400000) {
                strcat((char *)(int)local_1F4o, "\\sf2\\ff7.sf2");
                strcpy(D_00DCEF88, (char *)(int)local_1F4o);
            } else if (local_1F8a >= 0x200000) {
                strcat((char *)(int)local_1F4o, "\\sf2\\ff7m.sf2");
                strcpy(D_00DCEF88, (char *)(int)local_1F4o);
            } else if (local_1F8a >= 0x80000) {
                strcat((char *)(int)local_1F4o, "\\sf2\\ff7s.sf2");
                strcpy(D_00DCEF88, (char *)(int)local_1F4o);
            } else {
                goto L_00737CC1;
            }
            if (func_0073FF88((int)local_1F4o) && D_00DD1588) {
                sprintf((int)local_278j, (int)"total sound memory: %d MB (%d bytes)\n", local_1F8a >> 20, local_1F8a);
                func_006648F0((char *)(int)local_278j);
                sprintf((int)local_278j, (int)"loading soundfont %s\n", (int)local_1F4o);
                func_006648F0((char *)(int)local_278j);
            }
        }
    }
L_00737CC1:
    if (&D_00DCED84) {
        strcpy(D_00DCEE84, (char *)&D_00DCED84);
    }
    D_00DCF730 = 0;
    if (func_0040A731((int)local_140b)) {
        if (!strcmp((char *)(int)local_140b, "GENERAL_MIDI")) {
            D_00DCF730 = 0;
        } else if (!strcmp((char *)(int)local_140b, "SOUNDFONT_MIDI")) {
            D_00DCF730 = 1;
        } else if (!strcmp((char *)(int)local_140b, "YAMAHA_XG")) {
            D_00DCF730 = 2;
        } else if (!strcmp((char *)(int)local_140b, "YAMAHA_GM")) {
            D_00DCF730 = 3;
        }
    }
    switch (D_00DCF730) {
    case 1:
        strcat(D_00DCEE84, "\\awe.lgp");
        break;
    case 0:
        if (!strcmp((char *)(int)local_16Cg, "YAMAHA SXG70 Driver")) {
            D_00DCF730 = 3;
            strcat(D_00DCEE84, "\\ygm.lgp");
        } else {
            strcat(D_00DCEE84, "\\midi.lgp");
            func_0073A25A();
        }
        break;
    case 3:
        strcat(D_00DCEE84, "\\ygm.lgp");
        break;
    case 2:
        strcat(D_00DCEE84, "\\xg.lgp");
    }
    switch (D_00DCF730) {
    case 0:
        func_006648F0("midi data type: GENERAL MIDI\n");
        break;
    case 1:
        func_006648F0("midi data type: AWE SOUNDFONT MIDI\n");
        break;
    case 2:
        func_006648F0("midi data type: YAMAHA XG MIDI\n");
        break;
    case 3:
        func_006648F0("midi data type: YAMAHA GM\n");
    }
    if (D_00DD1588) {
        sprintf((int)local_2F8d, (int)"using midi data file: %s\n", (int)D_00DCEE84);
        func_006648F0((char *)(int)local_2F8d);
    }
    if (!func_00674C31(D_00DCEE84, 11)) {
        sprintf((int)local_100a, (int)"Failed to load: %s\n", (int)D_00DCEE84);
        func_006648F0((char *)(int)local_100a);
        return 0;
    }
    InitializeCriticalSection((int)D_00DD1570);
    D_00DD15B0 = 127;
    D_00DCED70 = D_00DD15B0;
    D_00DCEC98 = 100;
    D_00DCEC9C = 64;
    D_00DD15BC = 0;
    D_00DCED74 = 0;
    D_00DD15B4 = 0;
    D_00DCFADC = 0;
    D_00DD149C = 6;
    D_00DD1568 = 0;
    if (func_0073A099()) {
        midiOutGetVolume(D_00DD1594, (int)&D_00DD14A4);
        if (!D_00DD14A4) {
            D_00DD14A4 = -1;
        }
        D_00DD158C = func_00740231(midiOutSetVolume(D_00DD1594, D_00DD14A4), "C:\\lib\\src\\sound\\midi1.cpp", 356);
        sprintf((int)local_100a, (int)"midiOutGetVolume returned: %x\n", D_00DD14A4);
        func_006648F0((char *)(int)local_100a);
        if (!D_00DD158C) {
            func_006648F0("Volume control unsupported\n");
        }
        D_00DD14A4 &= 0xffff;
        D_00DD15AC = 1;
        func_0073A1A1();
        D_00DD1594 = 0;
        D_00DCF728 = 0;
        if (D_00DD1588) {
            func_006648F0("MIDI INITIALIZED\n");
        }
    } else if (D_00DD1588) {
        func_006648F0("MIDI INIT FAILED - SADNESS :(\n");
    }
    return D_00DD15AC;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073811F ff7 func_0073811F */
void func_0073811F(void)
{
    if (!D_00DD15AC) {
        return;
    }
    func_00738FEB();
    func_006648F0("resetting MIDI driver volume");
    func_0073A099();
    D_00DD14A4 |= D_00DD14A4 << 16;
    func_00739FC8(D_00DD14A4);
    func_0073A1A1();
    func_006648F0(D_009586FC);
    if (D_00DCED78) {
        func_0065F610((int)D_00DCED78, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
        D_00DCED78 = 0;
    }
    if (D_00DD15A0) {
        func_0073FF2C();
    }
    DeleteCriticalSection((int)D_00DD1570);
    func_0067563D(11);
    D_00DD15AC = 0;
}

/* @draft 0x007381D8 ff7 func_007381D8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_007381D8(S_00428FFC_mC *arg0)
{
    if (arg0) {
        strcpy((char *)&D_00DCED84, (char *)arg0);
    } else {
        D_00DCED84 = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Plays a piece of music as MIDI.
 * HOW: Leaves at once if MIDI is off, or if the piece is already playing. Piece 1 is played as
 * 2. With sound fonts and at least 2 MB for them, the one for piece 81 is loaded, and the
 * usual one again for any other piece. The running music is stopped, the file is read and
 * started.
 * Entry: number of the piece, two values that are not used.
 * Exit: the piece plays, or a message says why not. */
/* @implements 0x00738215 ff7 func_00738215 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00738215(int arg0, int arg1, int arg2)
{
    int local_200l[32];
    int local_180g[32];
    int local_100e[32];
    int local_80l[32];

    if (!D_00DD15AC || D_00DCFADC) {
        return;
    }
    sprintf((int)local_80l, (int)"MIDI play: %d\n", arg0);
    func_006648F0((char *)(int)local_80l);
    if (arg0 == 1) {
        arg0 = 2;
    }
    if (D_00DCF72C == arg0 && D_00DCF728 == 1) {
        func_006648F0("song is already playing...\n");
    } else {
        if (D_00DD15A0 && D_00DD15A4 >= 0x200000) {
            if (arg0 == 81) {
                strcpy((char *)(int)local_100e, (char *)&D_00DCED84);
                strcat((char *)(int)local_100e, "\\sf2\\lb2.sf2");
                if (D_00DD1588) {
                    sprintf((int)local_180g, (int)"loading soundfont %s\n", (int)local_100e);
                    func_006648F0((char *)(int)local_180g);
                }
                if (func_0073FF88((int)local_100e)) {
                    D_00DCEF84 = 1;
                } else if (D_00DD1588) {
                    func_006648F0("error loading lb2.sf2");
                }
            } else if (D_00DCEF84) {
                if (D_00DD1588) {
                    sprintf((int)local_200l, (int)"loading soundfont %s\n", (int)D_00DCEF88);
                    func_006648F0((char *)(int)local_200l);
                }
                if (func_0073FF88((int)D_00DCEF88)) {
                    D_00DCEF84 = 0;
                }
            }
        }
        func_0073A0FD();
        func_0073A1A1();
        if (D_00DCED78) {
            func_0065F610((int)D_00DCED78, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
            D_00DCED78 = 0;
        }
        if (func_00738476(arg0)) {
            if (func_00738699()) {
                D_00DCF72C = arg0;
                func_006648F0("MIDI is playing SUCCESSFULLY!!!\n");
                return;
            } else {
                func_006648F0("MIDI ERROR - playback aborted\n");
                func_0065F610((int)D_00DCED78, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
                D_00DCED78 = 0;
            }
        } else {
            func_006648F0("ERROR reading MIDI data\n");
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00738476 ff7 func_00738476 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00738476(int arg0)
{
    int local_194;
    int local_190h;
    int local_18Ci;
    S_00428FFC_mC *local_188e;
    int local_184c;
    int local_180a[64];
    int local_80l[32];

    local_194 = 0;
    local_190h = D_009587E8;
    local_18Ci = D_009587EC;
    local_184c = func_00740290(arg0);
    if (!strcmp((char *)local_184c, "LB2") && (D_00DD15A0 && D_00DCEF84 == 1)) {
        local_184c = (int)&local_190h;
    }
    strcpy((char *)(int)local_180a, (char *)local_184c);
    strcat((char *)(int)local_180a, ".mid");
    if (D_00DD1588) {
        sprintf((int)local_80l, (int)"reading midi file: %s\n", (int)local_180a);
        func_006648F0((char *)(int)local_80l);
    }
    if (D_00DCED78) {
        func_0065F610((int)D_00DCED78, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
        D_00DCED78 = 0;
    }
    local_188e = func_006750F2((char *)(int)local_180a, 11);
    if (local_188e) {
        D_00DCED80 = func_00675A0A(local_188e, 11);
        if (D_00DCED80 > 0x14c00) {
            func_006648F0("MIDI LGP ERROR: file size exceeds maxmimum MIDI file size\n");
            D_00DCED80 = 0x14c00;
        }
        D_00DCED78 = func_0065F871(D_00DCED80, "C:\\lib\\src\\sound\\midi1.cpp", 581);
        if (D_00DCED78) {
            if (func_00675A5E(local_188e, 11, (int)D_00DCED78, D_00DCED80)) {
                local_194 = 1;
                D_00DCED7C = D_00DCED78;
            } else {
                func_0065F610((int)D_00DCED78, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
                D_00DCED78 = 0;
            }
        }
    }
    return local_194;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00738677 ff7 func_00738677 */
S_005F42BB_m4 *func_00738677(int arg0)
{
    S_005F42BB_m4 *local_4i;

    local_4i = D_00DCED7C;
    *(int *)&D_00DCED7C += arg0;
    return local_4i;
}

/* @draft 0x00738699 ff7 func_00738699 */
int func_00738699(void)
{
    int local_9Cl;
    int local_98g[32];
    int local_18g;
    int local_14e;
    int local_10c;
    S_00738699_mC *local_Ch;
    int local_8g;
    S_00738699_m4 *local_4i;

    D_00DCF734 = 0;
    D_00DCF738 = 0;
    D_00DCED7C = D_00DCED78;
    D_00DD1598 = 0;
    D_00DD159C = 0;
    D_00DCFAC4 = 0;
    D_00DCFAC8 = 0;
    D_00DCFAD0 = 0;
    D_00DCFAD4 = 0;
    local_Ch = (S_00738699_mC *)func_00738677(8);
    if (local_Ch->f00 != 0x6468544d) {
        return 0;
    }
    local_4i = (S_00738699_m4 *)func_00738677(6);
    D_00DCF008 = local_4i->f00 >> 8 | local_4i->f00 * 256 & 0xff00;
    D_00DCF00A = local_4i->f02 >> 8 | local_4i->f02 * 256 & 0xff00;
    D_00DCF00C = local_4i->f04 >> 8 | local_4i->f04 * 256 & 0xff00;
    for (local_8g = 0; local_8g < D_00DCF00A; local_8g++) {
        local_Ch = (S_00738699_mC *)func_00738677(8);
        if (local_Ch->f00 != 0x6b72544d) {
            D_00DCF00A = local_8g;
            break;
        }
        D_00DCF010[local_8g].f00 = local_Ch->f04 >> 24 | local_Ch->f04 >> 8 & 0xff00 | local_Ch->f04 * 256 & 0xff0000 | local_Ch->f04 << 24 & ~0xffffff;
        D_00DCF010[local_8g].f04 = (int)func_00738677(D_00DCF010[local_8g].f00);
        D_00DCF010[local_8g].f08 = D_00DCF010[local_8g].f04;
        D_00DCF010[local_8g].f10 = 0;
        D_00DCF010[local_8g].f18 = local_8g;
        D_00DCF010[local_8g].f14 = 0;
        D_00DCF010[local_8g].f0C = func_00738D56((S_00739574_m8 *)(local_8g * 28 + (int)&D_00DCF010[0].f00));
    }
    func_00738CB9();
    if (func_0073A099()) {
        sprintf((int)local_98g, (int)"current volume: %d\n", D_00DCED70);
        func_006648F0((char *)(int)local_98g);
        if (D_00DD158C && (local_9Cl = (u32)(D_00DCED70 * D_00DCEC98) / 100, local_9Cl = D_00DCECA8 ? D_00958208[local_9Cl] : (u32)(local_9Cl * 0xffff) / 127, local_9Cl |= local_9Cl << 16, !func_00739FC8(local_9Cl))) {
            func_0073A1A1();
            return 0;
        }
        local_18g = 8;
        local_14e = D_00DCF00C;
        if (!func_00740231(midiStreamProperty(D_00DD1594, (int)&local_18g, -0x7fffffff), "C:\\lib\\src\\sound\\midi1.cpp", 682)) {
            func_0073A1A1();
            return 0;
        }
        local_10c = 0;
        D_00DCFF28[local_10c].f00 = local_10c;
        if (func_0073A353(&D_00DD1594, (S_0073A487_C *)(local_10c * 0x448 + (int)D_00DCFAE8))) {
            local_10c++;
            D_00DD149C--;
        } else {
            D_00DD149C = 6;
            return 0;
        }
        D_00DCFF28[local_10c].f00 = local_10c;
        if (func_0073A3F1(&D_00DD1594, (S_0073A487_C *)(local_10c * 0x448 + (int)D_00DCFAE8))) {
            local_10c++;
            D_00DD149C--;
        } else {
            func_0073A549(local_10c);
            return 0;
        }
        for (local_8g = local_10c; local_8g < 6; local_8g++) {
            D_00DCFF28[local_8g].f00 = local_8g;
            if (func_0073950A((S_00738B90_m4 *)(local_8g * 0x448 + (int)D_00DCFAE8))) {
                if (func_00738B90((S_00738B90_m4 *)(local_8g * 0x448 + (int)D_00DCFAE8))) {
                    D_00DD149C--;
                } else {
                    func_00738FEB();
                    return 0;
                }
            } else {
                break;
            }
        }
        if (D_00DD15BC) {
            D_00DD15BC = 0;
            func_0073920C(127, D_00DD14A0);
        }
        D_00DCF728 = 1;
        if (!func_00740231(midiStreamRestart(D_00DD1594), "C:\\lib\\src\\sound\\midi1.cpp", 743)) {
            func_0073A549(local_10c);
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

/* @draft 0x00738B90 ff7 func_00738B90 */
int func_00738B90(S_00738B90_m4 *arg0)
{
    S_00738B90_m4 *local_8a;
    S_00738B90_m4 *local_4i;

    local_4i = arg0;
    local_4i->f00 = (int)arg0 + 64;
    local_4i->f04 = 0x400;
    local_4i->f08 = arg0->f444;
    local_4i->f10 = 0;
    local_4i->f0C = arg0;
    if (!midiOutPrepareHeader(D_00DD1594, (int)local_4i, 64)) {
        if (midiStreamOut(D_00DD1594, (int)local_4i, 64)) {
            midiOutUnprepareHeader(D_00DD1594, (int)local_4i, 64);
            local_8a = arg0;
            local_8a->f00 = (int)arg0 + 64;
            local_8a->f04 = 0x400;
            local_8a->f08 = arg0->f444;
            local_8a->f10 = 0;
            local_8a->f0C = arg0;
            if (!midiOutPrepareHeader(D_00DD1594, (int)local_8a, 64) && midiStreamOut(D_00DD1594, (int)local_8a, 64)) {
                midiOutUnprepareHeader(D_00DD1594, (int)local_8a, 64);
            }
        }
    } else {
        midiOutUnprepareHeader(D_00DD1594, (int)local_4i, 64);
        return 0;
    }
    return 1;
}

/* @draft 0x00738CB9 ff7 func_00738CB9 */
int func_00738CB9(void)
{
    int local_10i;
    u32 local_Cd;
    int local_8e;
    int local_4i;

    local_4i = 0;
    local_Cd = -1;
    local_10i = 0;
    for (local_8e = 0; local_8e < D_00DCF00A; local_8e++) {
        if (D_00DCF010[local_8e].f14) {
            continue;
        }
        if (D_00DCF010[local_8e].f0C < local_Cd) {
            local_4i = local_8e;
            D_00DCF738 = D_00DCF010[local_4i].f0C;
            D_00DCF73C = local_4i;
            local_10i = 1;
            local_Cd = D_00DCF010[local_8e].f0C;
        }
    }
    return local_10i;
}

/* @draft 0x00738D56 ff7 func_00738D56 */
int func_00738D56(S_00739574_m8 *arg0)
{
    u8 local_8a;
    int local_4i;

    local_4i = 0;
    do {
        local_8a = arg0->f08->f00;
        (*(int *)((char *)arg0 + 8))++;
        local_4i = local_4i * 128 | local_8a & 0x7f;
    } while (local_8a & 0x80);
    return local_4i;
}

/* WHAT IT DOES: Changes from the running music to another piece.
 * HOW: Piece 0 fades out or stops. Pieces 1 and 2 are the same music, and the one that is
 * running stays. The same piece again only gets its volume back. Otherwise the old piece is
 * faded down first and the new one waits, or the new one starts at a low volume and comes up.
 * Entry: number of the piece, time of the change.
 * Exit: the change is under way. */
/* @implements 0x00738DAE ff7 func_00738DAE */
void func_00738DAE(int arg0, int arg1)
{
    int local_80l[32];

    if (!D_00DD15AC || D_00DCFADC) {
        return;
    }
    sprintf((int)local_80l, (int)"MIDI cross fade: %d, time: %d\n", arg0, arg1);
    func_006648F0((char *)(int)local_80l);
    D_00DD15BC = 0;
    D_00DCED74 = 0;
    if (!arg0) {
        if (!D_00DD158C) {
            func_00738FEB();
            return;
        } else {
            D_00DCED74 = 1;
            func_0073920C(0, arg1);
        }
    } else {
        switch (arg0) {
        case 1:
            arg0 = D_00DCF72C == 2 ? 2 : 1;
            break;
        case 2:
            arg0 = D_00DCF72C != 1 ? 2 : 1;
        }
        if (!D_00DD158C) {
            func_00738215(arg0, 0, 0);
        } else if (D_00DCF72C == arg0 && D_00DCF728 == 1) {
            D_00DD14A0 = arg1;
            func_0073920C(127, D_00DD14A0);
        } else {
            if (func_00739073()) {
                D_00DD15BC = 1;
                D_00DD14A0 = arg1 / 2;
                D_00DCFAD8 = arg0;
                func_0073920C(15, D_00DD14A0);
            } else {
                D_00DD14A0 = arg1;
                D_00DCED70 = 15;
                func_0073920C(127, D_00DD14A0);
                func_00738215(arg0, 0, 0);
            }
        }
    }
}

/* @draft 0x00738F3B ff7 func_00738F3B */
void func_00738F3B(void)
{
    if (!D_00DD15AC || D_00DCFADC) {
        return;
    }
    func_006648F0("MIDI pause\n");
    if (D_00DD1594) {
        func_00740231(midiStreamPause(D_00DD1594), "C:\\lib\\src\\sound\\midi1.cpp", 924);
        D_00DCF728 = 2;
    }
}

/* @draft 0x00738F93 ff7 func_00738F93 */
void func_00738F93(void)
{
    if (!D_00DD15AC || D_00DCFADC) {
        return;
    }
    func_006648F0("MIDI resume\n");
    if (D_00DD1594) {
        func_00740231(midiStreamRestart(D_00DD1594), "C:\\lib\\src\\sound\\midi1.cpp", 938);
        D_00DCF728 = 1;
    }
}

/* @draft 0x00738FEB ff7 func_00738FEB */
void func_00738FEB(void)
{
    if (!D_00DD15AC || D_00DCFADC) {
        return;
    }
    func_006648F0("MIDI stop");
    D_00DD15BC = 0;
    func_0073A0FD();
    func_0073A1A1();
    if (D_00DCED78) {
        func_0065F610((int)D_00DCED78, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
        D_00DCED78 = 0;
    }
    func_006648F0(D_00958938);
    D_00DD15B0 = 127;
    D_00DCED70 = D_00DD15B0;
}

/* @draft 0x00739073 ff7 func_00739073 */
int func_00739073(void)
{
    switch (D_00DCF728) {
    case 1:
    case 3:
        return 1;
        break;
    default:
        return 0;
    }
}

/* @draft 0x0073909A ff7 func_0073909A */
void func_0073909A(u32 arg0)
{
    int local_80l[32];

    if (!D_00DD15AC) {
    } else {
        if (arg0 > 100) {
            arg0 = 100;
        }
        sprintf((int)local_80l, (int)"MIDI set master volume: %d\n", arg0);
        func_006648F0((char *)(int)local_80l);
        D_00DCEC98 = arg0;
        func_007390F7(D_00DCED70);
    }
}

/* @draft 0x007390F7 ff7 func_007390F7 */
void func_007390F7(u32 arg0)
{
    int local_84c[32];
    int local_4i;

    if (!D_00DD15AC || (!D_00DD158C || D_00DCFADC)) {
    } else {
        sprintf((int)local_84c, (int)"MIDI set volume: %d\n", arg0);
        func_006648F0((char *)(int)local_84c);
        if (arg0 > 127) {
            arg0 = 127;
        }
        D_00DD15B0 = arg0;
        D_00DCED70 = D_00DD15B0;
        local_4i = (u32)(D_00DCED70 * D_00DCEC98) / 100;
        sprintf((int)local_84c, (int)D_00958974, D_00DCEC98, arg0, local_4i);
        func_006648F0((char *)(int)local_84c);
        local_4i = D_00DCECA8 ? D_00958208[local_4i] : (u32)(local_4i * 0xffff) / 127;
        local_4i |= local_4i << 16;
        func_00739FC8(local_4i);
    }
}

/* WHAT IT DOES: Changes the music's volume over a time.
 * HOW: With no time the volume is set at once, or the music stopped if it is 0. Otherwise the
 * change for each second is worked out from the time, which is in 60ths of a second. A time
 * below 10 is too short to fade and sets the volume directly.
 * Entry: the new volume, 0 to 127, and the time.
 * Exit: the fade is under way. */
/* @implements 0x0073920C ff7 func_0073920C */
void func_0073920C(u32 arg0, int arg1)
{
    int local_80l[32];

    if (!D_00DD15AC || D_00DCFADC) {
        return;
    }
    if (!arg1) {
        if (!arg0) {
            func_00738FEB();
            return;
        } else {
            func_007390F7(arg0);
        }
    } else {
        if (arg0 > 127) {
            arg0 = 127;
        }
        sprintf((int)local_80l, (int)"MIDI set volume trans: %d->%d; step=%d\n", D_00DCED70, arg0, arg1);
        func_006648F0((char *)(int)local_80l);
        D_00DD15B0 = arg0;
        if (arg1 >= 10) {
            D_00DD15B8 = (int)((float)(D_00DD15B0 - D_00DCED70) / ((float)arg1 / 60.0));
        } else {
            func_007390F7(arg0);
            if (!arg0) {
                func_00738FEB();
            }
        }
        D_00DD1498 = timeGetTime();
        D_00DD15B4 = 1;
        func_00739E17();
    }
}

/* @draft 0x007392FD ff7 func_007392FD */
void func_007392FD(int arg0, u32 arg1, u32 arg2)
{
    int local_80l[32];

    if (!D_00DD15AC || D_00DCFADC) {
    } else {
        sprintf((int)local_80l, (int)"MIDI fade volume: %d->%d, step=%d\n", arg1, arg2, arg0);
        func_006648F0((char *)(int)local_80l);
        if (arg1 > 127) {
            arg1 = 127;
        }
        if (arg2 > 127) {
            arg2 = 127;
        }
        func_007390F7(arg1);
        func_0073920C(arg2, arg0);
    }
}

/* @draft 0x0073937D ff7 func_0073937D */
void func_0073937D(s8 arg0)
{
    double local_14g;
    int local_Cg;
    double local_8i;

    if (!D_00DD15AC || D_00DCFADC) {
        return;
    }
    local_8i = (float)arg0;
    local_14g = local_8i < 0.0 ? local_8i / -128.0 + 1.0 : 1.0 - 0.5 * local_8i / 127.0;
    local_Cg = (int)((float)D_00DCEC9C * local_14g);
    func_006648F0("MIDI set tempo");
    if (func_0073A02D(local_Cg)) {
        func_006648F0(D_009589E4);
    } else {
        func_006648F0(" - FAILED\n");
    }
}

/* @draft 0x0073943A ff7 func_0073943A */
void func_0073943A(u8 arg0, int arg1)
{
    if (!D_00DD15AC || D_00DCFADC) {
    } else {
        func_006648F0("MIDI set tempo trans - NOT IMPLEMENTED\n");
        func_0073937D(arg0);
    }
}

/* @draft 0x0073946C ff7 func_0073946C */
void func_0073946C(int arg0, u8 arg1, u8 arg2)
{
    if (!D_00DD15AC || D_00DCFADC) {
    } else {
        func_006648F0("MIDI fade tempo - NOT IMPLEMENTED\n");
        func_0073937D(arg2);
    }
}

/* @draft 0x0073949E ff7 func_0073949E */
void func_0073949E(void)
{
    func_006648F0("MIDI set pitch - NOT IMPLEMENTED\n");
}

/* @draft 0x007394B0 ff7 func_007394B0 */
void func_007394B0(void)
{
    func_006648F0("MIDI set pitch trans - NOT IMPLEMENTED\n");
}

/* @draft 0x007394C2 ff7 func_007394C2 */
void func_007394C2(void)
{
    func_006648F0("MIDI fade pitch - NOT IMPLEMENTED\n");
}

/* @draft 0x007394D4 ff7 func_007394D4 */
void func_007394D4(void)
{
    func_006648F0("MIDI set pan - NOT IMPLEMENTED\n");
}

/* @draft 0x007394E6 ff7 func_007394E6 */
void func_007394E6(void)
{
    func_006648F0("MIDI set pan trans - NOT IMPLEMENTED\n");
}

/* @draft 0x007394F8 ff7 func_007394F8 */
void func_007394F8(void)
{
    func_006648F0("MIDI fade pan - NOT IMPLEMENTED\n");
}

/* @draft 0x0073950A ff7 func_0073950A */
int func_0073950A(S_00738B90_m4 *arg0)
{
    int local_4i;

    local_4i = 0;
    arg0->f444 = 0;
    if (D_00DD159C) {
        return local_4i;
    }
    while (arg0->f444 < 824) {
        if (func_00739574(arg0)) {
            local_4i = 1;
        }
        if (!func_00738CB9()) {
            D_00DD159C = 1;
            break;
        }
    }
    return local_4i;
}

/* WHAT IT DOES: Reads the next event of a MIDI track into the output buffer.
 * HOW: Reads the event byte, or uses the last one again if the next byte is data. A long
 * message is copied up to its end mark and filled up to 4 bytes. Of the events about the file
 * itself, end of track, tempo and the marker texts are used: loopStart keeps the place of all
 * tracks, loopEnd goes back to it. Any other event is packed into one word. Last, the time to
 * the next event is read. The original has two switches with arms that do nothing: one for
 * event 2, and one for channel events whose values cannot be told from the code, so two of
 * them stand in.
 * Entry: the output buffer.
 * Exit: returns 1 if an event was written, else 0. */
/* @implements 0x00739574 ff7 func_00739574 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00739574(S_00738B90_m4 *arg0)
{
    int local_80i;
    u8 local_7Cm[64];
    int *local_3Ck;
    u32 local_38h;
    int local_34f;
    int local_30g;
    int local_2Cg;
    int local_28e;
    int local_24b;
    int unused_20m;
    u8 *local_1Cc;
    int local_18a;
    u8 local_14n[8];
    u8 local_Cj;
    S_00739574_m8 *local_8h;
    int *local_4i;

    local_18a = 0;
    local_8h = (S_00739574_m8 *)(D_00DCF73C * 28 + (int)&D_00DCF010[0].f00);
    if (local_8h->f14) {
        return 0;
    }
    local_Cj = local_8h->f08->f00;
    (*(int *)((char *)local_8h + 8))++;
    if (local_Cj < 128) {
        if (!local_8h->f10) {
            return 0;
        }
        local_Cj = local_8h->f10;
        (*(int *)((char *)local_8h + 8))--;
    }
    local_8h->f10 = local_Cj;
    local_4i = (int *)((int)arg0 + arg0->f444 + 64);
    if (local_Cj == 240) {
        *(int *)((char *)local_14n + 4) = func_00738D56(local_8h);
        *local_4i = local_8h->f0C - D_00DCF734;
        local_4i++;
        *local_4i = 0;
        local_4i++;
        local_3Ck = local_4i;
        *local_4i = *(int *)((char *)local_14n + 4) & 0xffffff | ~0x7fffffff;
        local_4i++;
        local_1Cc = (u8 *)local_4i;
        *local_1Cc = local_Cj;
        local_1Cc++;
        for (local_38h = 0; local_38h < *(int *)((char *)local_14n + 4); local_38h++) {
            if ((*local_1Cc++ = *(*(u8 **)&local_8h->f08)++) == 247) {
                break;
            }
        }
        local_34f = *(int *)((char *)local_14n + 4) + 1;
        while (local_34f % 4) {
            *local_1Cc = 0;
            local_1Cc++;
            local_34f++;
        }
        *local_3Ck = local_34f & 0xffffff | ~0x7fffffff;
        arg0->f444 = arg0->f444 + local_34f + 12;
        D_00DCF734 = local_8h->f0C;
        local_8h->f0C += func_00738D56(local_8h);
        return 1;
    }
    if (local_Cj == 255) {
        local_14n[0] = local_Cj;
        local_14n[1] = local_8h->f08->f00;
        (*(int *)((char *)local_8h + 8))++;
        *(int *)((char *)local_14n + 4) = func_00738D56(local_8h);
        local_Cj = local_14n[1];
        switch (local_Cj) {
        case 47:
            local_8h->f14 = 1;
            *(int *)((char *)local_8h + 8) += *(int *)((char *)local_14n + 4);
            return 0;
        case 81:
            D_00DCEC9C = local_8h->f08->f00 << 16 | local_8h->f08->f01 * 256 | local_8h->f08->f02;
            local_24b = D_00DCEC9C;
            local_24b |= 0x1000000;
            local_30g = 12;
            local_18a = 1;
            break;
        case 6:
            strncpy((int)local_7Cm, (int)local_8h->f08, *(int *)((char *)local_14n + 4));
            local_7Cm[*(int *)((char *)local_14n + 4)] = 0;
            if (!strncmp((int)local_7Cm, (int)"loopEnd", 7)) {
                D_00DCFAD4 = local_8h->f0C;
                func_00739B5B(arg0);
                return 0;
            }
            if (!strcmp((char *)(int)local_7Cm, "loopStart")) {
                D_00DCFAC4 = 1;
                D_00DCFAD0 = local_8h->f0C;
                *(int *)((char *)local_8h + 8) += *(int *)((char *)local_14n + 4);
                local_8h->f0C += func_00738D56(local_8h);
                for (local_80i = 0; local_80i < D_00DCF00A; local_80i++) {
                    memcpy((char *)(local_80i * 28 + (int)D_00DCF744), (char *)(local_80i * 28 + (int)&D_00DCF010[0].f00), 28);
                }
                return 0;
            }
            break;
        case 2:
            break;
        }
        *(int *)((char *)local_8h + 8) += *(int *)((char *)local_14n + 4);
    } else {
        local_14n[0] = local_Cj;
        local_8h->f10 = local_Cj;
        local_Cj &= 0xf0;
        local_14n[1] = local_8h->f08->f00;
        (*(int *)((char *)local_8h + 8))++;
        local_14n[2] = 0;
        if (local_Cj == 192) {
            local_24b = local_14n[0] | local_14n[1] * 256 | local_14n[2] << 16;
            local_30g = 12;
            local_18a = 1;
        } else if (local_Cj == 208) {
        } else {
            local_14n[2] = local_8h->f08->f00;
            (*(int *)((char *)local_8h + 8))++;
            /* All arms of this switch do nothing. These two values stand in for the real ones. */
            switch (local_Cj) {
            case 0x80:
            case 0x90:
                break;
            }
            local_24b = local_14n[0] | local_14n[1] * 256 | local_14n[2] << 16;
            local_30g = 12;
            local_18a = 1;
        }
    }
    if (local_18a) {
        local_2Cg = local_8h->f0C - D_00DCF734;
        local_28e = 0;
        memcpy((char *)((int)arg0 + arg0->f444 + 64), (char *)(int)&local_2Cg, local_30g);
        arg0->f444 += local_30g;
        D_00DCF734 = local_8h->f0C;
    }
    local_8h->f0C += func_00738D56(local_8h);
    return local_18a;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00739B5B ff7 func_00739B5B */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00739B5B(S_00738B90_m4 *arg0)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int unused_10m;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = 0;
    local_4i = D_00DCF73C * 28 + (int)&D_00DCF010[0].f00;
    local_1Cl = D_00DCFAD4 - D_00DCF734;
    local_18g = 0;
    D_00DCF734 = D_00DCFAD0;
    for (local_8g = 0; local_8g < D_00DCF00A; local_8g++) {
        *(Block28 *)((char *)D_00DCF010 + local_8g * 28) = *(Block28 *)((char *)D_00DCF744 + local_8g * 28);
    }
    local_20k = 12;
    local_14e = 176;
    local_14e |= 0x7b00;
    local_14e = local_14e;
    memcpy((char *)((int)arg0 + arg0->f444 + 64), (char *)(int)&local_1Cl, local_20k);
    arg0->f444 += local_20k;
    local_1Cl = 0;
    for (local_8g = 1; local_8g < 16; local_8g++) {
        local_14e = local_8g + 176;
        local_14e |= 0x7b00;
        local_14e = local_14e;
        memcpy((char *)((int)arg0 + arg0->f444 + 64), (char *)(int)&local_1Cl, local_20k);
        arg0->f444 += local_20k;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Answers the system when a MIDI stream opens, closes or is done with a buffer.
 * HOW: On closing, the stream's state is cleared. A finished buffer is given back, filled with
 * the next events and sent again. When the stream is to stop, the buffers are only counted
 * until all six are back. If sending fails, MIDI is switched off, and the lock is kept.
 * Entry: the stream, the message, three values that are not used.
 * Exit: the next of the six buffers is the current one. */
/* @implements 0x00739CAE ff7 func_00739CAE */
void __stdcall func_00739CAE(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    S_00738B90_m4 *local_4i;

    switch (arg1) {
    case 967:
        break;
    case 968:
        D_00DCF728 = 0;
        D_00DD1594 = 0;
        D_00DD1568 = 0;
        break;
    case 969:
        local_4i = (S_00738B90_m4 *)(D_00DD1598 * 0x448 + (int)D_00DCFAE8);
        midiOutUnprepareHeader(D_00DD1594, (int)local_4i, 64);
        D_00DD149C++;
        if (D_00DD159C) {
            D_00DD1598++;
            D_00DD1598 %= 6;
            if (D_00DD149C == 6) {
                D_00DCECA4 = 0;
                D_00DCF728 = 0;
            }
        } else {
            EnterCriticalSection((int)D_00DD1570);
            if (func_0073950A(local_4i)) {
                if (func_00738B90(local_4i)) {
                    D_00DD149C--;
                } else {
                    D_00DCFADC = 1;
                    D_00DD159C = 1;
                    func_006648F0("KABOOM!: MIDI is HOSED - unable to recover.\n");
                    break;
                }
            }
            D_00DD1598++;
            D_00DD1598 %= 6;
            LeaveCriticalSection((int)D_00DD1570);
        }
    }
}

/* @draft 0x00739E17 ff7 func_00739E17 */
void func_00739E17(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = timeGetTime();
    if (!D_00DD15AC || D_00DCFADC) {
        return;
    }
    if (D_00DD15B4) {
        local_4i = (local_Cb - D_00DD1498) * D_00DD15B8 / 1000;
        if (!local_4i) {
            local_4i = D_00DD15B8 > 0 ? 1 : -1;
        }
        D_00DCED70 += local_4i;
        if ((local_4i < 0 && D_00DCED70 < D_00DD15B0) || (local_4i > 0 && D_00DCED70 > D_00DD15B0)) {
            D_00DCED70 = D_00DD15B0;
        }
        local_8 = (u32)(D_00DCED70 * D_00DCEC98) / 100;
        local_8 = D_00DCECA8 ? D_00958208[local_8] : (u32)(local_8 * 0xffff) / 127;
        local_8 |= local_8 << 16;
        func_00739FC8(local_8);
        if (D_00DCED70 == D_00DD15B0) {
            D_00DD15B4 = 0;
            if (D_00DCED74) {
                func_0073A0FD();
                func_0073A1A1();
                D_00DCED74 = 0;
                D_00DD15B0 = 127;
                D_00DCED70 = D_00DD15B0;
                return;
            }
            if (D_00DD15BC) {
                func_0073A0FD();
                func_0073A1A1();
                if (D_00DCFAD8) {
                    func_00738215(D_00DCFAD8, 0, 0);
                    D_00DCFAD8 = 0;
                }
            }
            if (!D_00DD15B0) {
                func_00738FEB();
            }
        }
    }
    D_00DD1498 = local_Cb;
}

/* @draft 0x00739FC8 ff7 func_00739FC8 */
int func_00739FC8(int arg0)
{
    int local_4i;

    local_4i = 0;
    if (!D_00DD158C) {
        return 0;
    }
    EnterCriticalSection((int)D_00DD1570);
    if (D_00DD1594) {
        local_4i = func_00740231(midiOutSetVolume(D_00DD1594, arg0), "C:\\lib\\src\\sound\\midi1.cpp", 0x640);
    }
    LeaveCriticalSection((int)D_00DD1570);
    return local_4i;
}

/* @draft 0x0073A02D ff7 func_0073A02D */
int func_0073A02D(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    local_8 = 8;
    local_4i = arg0;
    EnterCriticalSection((int)D_00DD1570);
    if (D_00DD1594) {
        local_Cb = func_00740231(midiStreamProperty(D_00DD1594, (int)&local_8, -0x7ffffffe), "C:\\lib\\src\\sound\\midi1.cpp", 0x650);
    }
    LeaveCriticalSection((int)D_00DD1570);
    return local_Cb;
}

/* @draft 0x0073A099 ff7 func_0073A099 */
int func_0073A099(void)
{
    int local_4i;

    local_4i = 0;
    EnterCriticalSection((int)D_00DD1570);
    if (func_00740231(midiStreamOpen((int)&D_00DD1594, (int)&D_00DD1590, 1, (int)func_00739CAE, 0, 0x30000), "C:\\lib\\src\\sound\\midi1.cpp", 0x65c)) {
        local_4i = 1;
    }
    LeaveCriticalSection((int)D_00DD1570);
    return local_4i;
}

/* @draft 0x0073A0FD ff7 func_0073A0FD */
int func_0073A0FD(void)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    func_0073A238();
    func_0073A220();
    local_4i = D_00DCF728;
    if (!local_4i) {
        return 0;
    }
    EnterCriticalSection((int)D_00DD1570);
    if (D_00DD1594 && D_00DD149C < 6) {
        D_00DD159C = 1;
        D_00DCECA4 = 1;
        local_8a = func_00740231(midiStreamStop(D_00DD1594), "C:\\lib\\src\\sound\\midi1.cpp", 0x677);
        if (!local_8a) {
            D_00DCECA4 = 0;
        }
    }
    LeaveCriticalSection((int)D_00DD1570);
    func_0073A238();
    return local_8a;
}

/* @draft 0x0073A1A1 ff7 func_0073A1A1 */
int func_0073A1A1(void)
{
    int local_4i;

    func_0073A238();
    func_0073A220();
    EnterCriticalSection((int)D_00DD1570);
    if (D_00DD1594) {
        D_00DD159C = 1;
        D_00DD1568 = 1;
        local_4i = func_00740231(midiStreamClose(D_00DD1594), "C:\\lib\\src\\sound\\midi1.cpp", 0x68c);
        if (!local_4i) {
            D_00DD1568 = 0;
        }
    }
    LeaveCriticalSection((int)D_00DD1570);
    func_0073A220();
    return local_4i;
}

/* WHAT IT DOES: Waits until the MIDI stream is closed.
 * HOW: Looks at the stream's state again and again.
 * Entry: nothing.
 * Exit: returns when the state is 0. */
/* @implements 0x0073A220 ff7 func_0073A220 */
void func_0073A220(void)
{
    int state;

    while ((state = D_00DD1568) != 0) {
    }
}

/* WHAT IT DOES: Waits until all MIDI buffers are back.
 * HOW: Looks at the playing flag again and again.
 * Entry: nothing.
 * Exit: returns when the flag is 0. */
/* @implements 0x0073A238 ff7 func_0073A238 */
void func_0073A238(void)
{
    int state;

    while ((state = D_00DCECA4) != 0) {
    }
}

/* @draft 0x0073A250 ff7 func_0073A250 */
int func_0073A250(void)
{
    return D_00DD158C;
}

/* @draft 0x0073A25A ff7 func_0073A25A */
void func_0073A25A(void)
{
    int local_44j;
    int local_40i;
    int local_3C;
    int local_38d;
    int local_34b;
    int local_30p;
    int local_2Ca;
    int local_28l;
    int unused_24g[9];

    if (func_00740231(midiOutOpen((int)&local_44j, D_00DD1590, 0, 0, 0), "C:\\lib\\src\\sound\\midi1.cpp", 0x6ad)) {
        local_40i = (int)D_00958408;
        local_3C = 6;
        local_38d = 0;
        local_34b = 0;
        local_30p = 0;
        local_2Ca = 0;
        local_28l = 0;
        func_00740231(midiOutPrepareHeader(local_44j, (int)&local_40i, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6b7);
        func_00740231(midiOutLongMsg(local_44j, (int)&local_40i, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6b8);
        func_00740231(midiOutUnprepareHeader(local_44j, (int)&local_40i, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6b9);
        func_00740231(midiOutClose(local_44j), "C:\\lib\\src\\sound\\midi1.cpp", 0x6ba);
        local_44j = 0;
    }
}

/* @draft 0x0073A353 ff7 func_0073A353 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0073A353(int *arg0, S_0073A487_C *arg1)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int unused_8n;
    int local_4i;

    local_18 = 12;
    local_10e = 0;
    local_14g = 0;
    for (local_4i = 0; local_4i < 16; local_4i++) {
        local_Cg = local_4i + 176;
        local_Cg |= 0xb00;
        local_Cg |= (int)D_007F0000;
        local_Cg = local_Cg;
        memcpy((char *)(local_4i * local_18 + (int)D_00DD14A8), (char *)(int)&local_14g, local_18);
    }
    return func_0073A487(arg0, arg1, (int)D_00DD14A8, 192);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073A3F1 ff7 func_0073A3F1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0073A3F1(int *arg0, S_0073A487_C *arg1)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int unused_8n;
    int local_4i;

    local_18 = 12;
    local_10e = 0;
    local_14g = 0;
    for (local_4i = 0; local_4i < 16; local_4i++) {
        local_Cg = local_4i + 224;
        local_Cg |= 0x400000;
        local_Cg = local_Cg;
        memcpy((char *)(local_4i * local_18 + (int)D_00DCECB0), (char *)(int)&local_14g, local_18);
    }
    return func_0073A487(arg0, arg1, (int)D_00DCECB0, 192);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073A487 ff7 func_0073A487 */
int func_0073A487(int *arg0, S_0073A487_C *arg1, int arg2, int arg3)
{
    arg1->f00 = arg2;
    arg1->f04 = arg3;
    arg1->f08 = arg3;
    arg1->f10 = 0;
    arg1->f0C = 0;
    if (!func_00740231(midiOutPrepareHeader(*arg0, (int)arg1, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6f0)) {
        return 0;
    }
    if (!func_00740231(midiStreamOut(*arg0, (int)arg1, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6f6)) {
        OutputDebugStringA((int)"unpreparing header...\n");
        func_00740231(midiOutUnprepareHeader(*arg0, (int)arg1, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6f9);
        return 0;
    }
    return 1;
}

/* @draft 0x0073A549 ff7 func_0073A549 */
void func_0073A549(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < arg0; local_4i++) {
        func_00740231(midiOutUnprepareHeader((int)&D_00DD1594, arg0 * 0x448 + (int)D_00DCFAE8, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x705);
    }
    D_00DD149C = 6;
}

/* @draft 0x0073A5A7 ff7 func_0073A5A7 */
int func_0073A5A7(void)
{
    if (!D_00DD15AC) {
        return 0;
    }
    return (int)D_00DCEE84;
}

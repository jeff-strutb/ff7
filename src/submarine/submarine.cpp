#include "game.h"

/* @draft 0x007731E0 ff7 func_007731E0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_007731E0(S_0040AA70_m8 *arg0)
{
    int local_844n;
    int local_840n[11];
    int local_814c;
    int unused_810j[17];
    int local_7CCo[9];
    int local_7A8l;
    int unused_7A4h[7];
    int local_788o;
    int local_784l;
    int local_780l;
    int unused_77Co[8];
    int local_75C;
    int local_758a[11];
    int local_72Ce;
    int unused_728b[17];
    int local_6E4k[11];
    int local_6B8k;
    int unused_6B4l[17];
    int local_670o[11];
    int local_644p;
    int unused_640d[17];
    int local_5FCl[9];
    int local_5D8j;
    int unused_5D4n[7];
    int local_5B8j;
    int local_5B4g;
    int local_5B0h;
    int unused_5ACb[8];
    int local_58C;
    int local_588n[11];
    int local_55Cc;
    int unused_558g[17];
    int local_514a[29];
    int local_4A0[11];
    int local_474m;
    int unused_470i[17];
    int local_42Ca[29];
    int local_3B8k[11];
    int local_38Cb;
    int unused_388j[17];
    int local_344d[11];
    int local_318d;
    int unused_314p[17];
    int local_2D0j[9];
    int local_2ACn;
    int unused_2A8j[7];
    int local_28Cd;
    int local_288b;
    int local_284b;
    int unused_280n[8];
    int local_260c;
    int local_25Cc[9];
    int local_238p;
    int unused_234d[7];
    int local_218p;
    int local_214a;
    int local_210b;
    int unused_20Ci[8];
    int local_1ECm;
    int local_1E8i[29];
    int local_174n[64];
    int local_74k[9];
    int local_50k;
    int unused_4Cj[7];
    int local_30m;
    int local_2Cp;
    int local_28m;
    int unused_24g[8];
    int local_4i;

    func_006648F0("----- Submarine Mini Game BEGIN -----\n");
    func_0077571D();
    D_00E65D48 = D_00DB2221;
    func_0067C37E(0x42340000, 0x40400000, 0x47800000, 0, 0, 640.0f, 480.0f, arg0);
    func_00661426(1);
    func_00673C5A(0);
    strcpy((char *)(int)local_174n, (char *)func_00407873());
    strcat((char *)(int)local_174n, "sub.lgp");
    func_00674C31((char *)(int)local_174n, 17);
    func_00673D06(1, (S_00673C7E_8 *)(int)local_5FCl);
    local_5B8j = 1;
    local_5B4g = 17;
    local_5B0h = 0;
    local_5D8j = (int)D_00E65D8C;
    local_5FCl[0] |= 0x10;
    local_58C |= 0x20;
    func_00673D06(1, (S_00673C7E_8 *)(int)local_7CCo);
    local_788o = 1;
    local_784l = 17;
    local_780l = 0;
    local_7A8l = (int)D_00E65D90;
    local_7CCo[0] |= 0x10;
    local_75C |= 0x20;
    func_00673D06(4, (S_00673C7E_8 *)(int)local_74k);
    local_30m = 1;
    local_2Cp = 17;
    local_28m = 0;
    local_50k = (int)D_00E65D94;
    local_74k[0] |= 0x10;
    local_4i |= 0x20;
    func_00673D06(4, (S_00673C7E_8 *)(int)local_2D0j);
    local_28Cd = 1;
    local_288b = 17;
    local_284b = 0;
    local_2ACn = (int)D_00E65D98;
    local_2D0j[0] |= 0x10;
    local_260c |= 0x20;
    func_00673D06(1, (S_00673C7E_8 *)(int)local_514a);
    func_00673D06(1, (S_00673C7E_8 *)(int)local_25Cc);
    local_218p = 1;
    local_214a = 17;
    local_210b = 0;
    local_238p = (int)D_00E65D9C;
    local_1ECm |= 0x20;
    func_00673D06(0, (S_00673C7E_8 *)(int)local_1E8i);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_758a);
    local_72Ce |= 2;
    func_00673D06(4, (S_00673C7E_8 *)(int)local_588n);
    local_55Cc |= 2;
    func_00673D06(4, (S_00673C7E_8 *)(int)local_6E4k);
    local_6B8k |= 2;
    func_00673D06(4, (S_00673C7E_8 *)(int)local_670o);
    local_644p |= 2;
    func_00673D06(4, (S_00673C7E_8 *)(int)local_3B8k);
    local_38Cb |= 2;
    func_00673D06(0, (S_00673C7E_8 *)(int)local_4A0);
    local_474m |= 2;
    func_00673D06(0, (S_00673C7E_8 *)(int)local_840n);
    local_814c |= 2;
    func_00673C7E((S_00673C7E_8 *)(int)local_344d);
    local_318d |= 2;
    func_00673D06(0, (S_00673C7E_8 *)(int)local_42Ca);
    D_00E8AA34 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_5FCl, "hud.tim", arg0->f910);
    D_00E8AA3C = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_5FCl, "huda.tim", arg0->f910);
    D_00E8A108 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_5FCl, "hudb.tim", arg0->f910);
    D_00E8A754 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_5FCl, "hudc.tim", arg0->f910);
    D_00E8AB70 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_5FCl, "hudd.tim", arg0->f910);
    D_00E89854 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_2D0j, "hud.tim", arg0->f910);
    D_00E8A758 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_2D0j, "huda.tim", arg0->f910);
    D_00E8A748 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_2D0j, "hudb.tim", arg0->f910);
    D_00E8AA40 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_2D0j, "hudc.tim", arg0->f910);
    D_00E89850 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_2D0j, "hudd.tim", arg0->f910);
    D_00E8AA38 = func_00670A6F(1, 14, (S_00673C7E_8 *)(int)local_25Cc, "hud.tim", arg0->f910);
    D_00E8A15C = func_00670A6F(1, 14, (S_00673C7E_8 *)(int)local_25Cc, "huda.tim", arg0->f910);
    D_00E8AB6C = func_00670A6F(1, 14, (S_00673C7E_8 *)(int)local_25Cc, "hudb.tim", arg0->f910);
    D_00E8A5DC = func_00670A6F(1, 14, (S_00673C7E_8 *)(int)local_25Cc, "hudc.tim", arg0->f910);
    D_00E89FB8 = func_00670A6F(1, 14, (S_00673C7E_8 *)(int)local_25Cc, "hudd.tim", arg0->f910);
    D_00E89A3C = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7CCo, "text.tim", arg0->f910);
    D_00E89A40 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7CCo, "texta.tim", arg0->f910);
    D_00E8A74C = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7CCo, "textb.tim", arg0->f910);
    D_00E8A1F8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7CCo, "textc.tim", arg0->f910);
    D_00E8AB84 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7CCo, "textd.tim", arg0->f910);
    D_00E89858 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74k, "text.tim", arg0->f910);
    D_00E8A750 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74k, "texta.tim", arg0->f910);
    D_00E89B9C = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74k, "textb.tim", arg0->f910);
    D_00E8A160 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74k, "textc.tim", arg0->f910);
    D_00E8A104 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74k, "textd.tim", arg0->f910);
    D_00ECBC68 = func_00670A6F(1, 2, (S_00673C7E_8 *)(int)local_758a, 0, arg0->f910);
    D_00EDEC70 = func_00670A6F(1, 3, (S_00673C7E_8 *)(int)local_588n, 0, arg0->f910);
    D_00EDEC74 = func_00670A6F(1, 0, (S_00673C7E_8 *)(int)local_6E4k, 0, arg0->f910);
    D_00EDEC78 = func_00670A6F(1, 1, (S_00673C7E_8 *)(int)local_670o, 0, arg0->f910);
    D_00E8ACA8 = func_00670A6F(1, 10, (S_00673C7E_8 *)(int)local_514a, 0, arg0->f910);
    D_00E8A1FC = func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_1E8i, 0, arg0->f910);
    D_00ECBC50 = func_00670A6F(1, 2, (S_00673C7E_8 *)(int)local_3B8k, 0, arg0->f910);
    D_00EB1E64 = func_00670A6F(1, 2, (S_00673C7E_8 *)(int)local_4A0, 0, arg0->f910);
    D_00EB1E60 = func_00670A6F(1, 2, (S_00673C7E_8 *)(int)local_840n, 0, arg0->f910);
    D_00E65DA0 = func_00670A6F(1, 18, (S_00673C7E_8 *)(int)local_344d, 0, arg0->f910);
    D_00EB2E18 = func_00670A6F(1, 10, (S_00673C7E_8 *)(int)local_42Ca, 0, arg0->f910);
    func_0067563D(17);
    func_00789705();
    func_0073BEB3(1, 0);
    func_0073BEB3(405, 0);
    func_0073BEB3(466, 0);
    func_0073BEB3(553, 0);
    func_0073BEB3(554, 0);
    func_0073BEB3(560, 0);
    func_0073BEB3(568, 0);
    func_0073BEB3(579, 0);
    func_0066146A(0, 0x406e0000);
    D_00E65D4C = 0;
    D_00E65D54 = 0;
    D_0097246C = 1;
    func_00775548(D_00E65D48);
    if (!D_00E65D48) {
        func_00736F40(194, 0x3fc, 64, 1, 0, 0, 0, 0, 0);
        func_00736F40(16, 70, 0, 0, 0, 0, 0, 0, 0);
    } else {
        func_00736F40(16, 88, 0, 0, 0, 0, 0, 0, 0);
    }
    func_00775292();
    func_007752E1(D_00E65D48);
    func_0078FD76((S_0078FD76_8 *)D_00979BE4);
    func_007892D8();
    D_00E65D5C = 0;
    if (D_00979BC4 > 500) {
        D_00979BC4 = 500;
    }
    func_007958FF(D_00979BC4);
    func_00795051();
    func_00790700(D_00979BC4);
    func_0078F376();
    func_0078E310();
    func_00782D80();
    func_00783242();
    func_007883C6();
    D_009786E0 = 0;
    D_00972474 = timeGetTime() / 1000 * 60;
    D_00972490 = D_00979BB8;
    local_844n = 900;
    if (D_00E65D48) {
        local_844n = 0x4b0;
    }
    D_00972494 = local_844n;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00773C9D ff7 func_00773C9D */
void func_00773C9D(void)
{
    func_00670996(D_00E8AA34);
    D_00E8AA34 = 0;
    func_00670996(D_00E8AA3C);
    D_00E8AA3C = 0;
    func_00670996(D_00E8A108);
    D_00E8A108 = 0;
    func_00670996(D_00E8A754);
    D_00E8A754 = 0;
    func_00670996(D_00E8AB70);
    D_00E8AB70 = 0;
    func_00670996(D_00E89854);
    D_00E89854 = 0;
    func_00670996(D_00E8A758);
    D_00E8A758 = 0;
    func_00670996(D_00E8A748);
    D_00E8A748 = 0;
    func_00670996(D_00E8AA40);
    D_00E8AA40 = 0;
    func_00670996(D_00E89850);
    D_00E89850 = 0;
    func_00670996(D_00E8AA38);
    D_00E8AA38 = 0;
    func_00670996(D_00E8A15C);
    D_00E8A15C = 0;
    func_00670996(D_00E8AB6C);
    D_00E8AB6C = 0;
    func_00670996(D_00E8A5DC);
    D_00E8A5DC = 0;
    func_00670996(D_00E89FB8);
    D_00E89FB8 = 0;
    func_00670996(D_00E89A3C);
    D_00E89A3C = 0;
    func_00670996(D_00E89A40);
    D_00E89A40 = 0;
    func_00670996(D_00E8A74C);
    D_00E8A74C = 0;
    func_00670996(D_00E8A1F8);
    D_00E8A1F8 = 0;
    func_00670996(D_00E8AB84);
    D_00E8AB84 = 0;
    func_00670996(D_00E89858);
    D_00E89858 = 0;
    func_00670996(D_00E8A750);
    D_00E8A750 = 0;
    func_00670996(D_00E89B9C);
    D_00E89B9C = 0;
    func_00670996(D_00E8A160);
    D_00E8A160 = 0;
    func_00670996(D_00E8A104);
    D_00E8A104 = 0;
    func_00670996(D_00ECBC68);
    D_00ECBC68 = 0;
    func_00670996(D_00EDEC70);
    D_00EDEC70 = 0;
    func_00670996(D_00EDEC74);
    D_00EDEC74 = 0;
    func_00670996(D_00EDEC78);
    D_00EDEC78 = 0;
    func_00670996(D_00E8ACA8);
    D_00E8ACA8 = 0;
    func_00670996(D_00E8A1FC);
    D_00E8A1FC = 0;
    func_00670996(D_00ECBC50);
    D_00ECBC50 = 0;
    func_00670996(D_00EB1E64);
    D_00EB1E64 = 0;
    func_00670996(D_00EB1E60);
    D_00EB1E60 = 0;
    func_00670996(D_00E65DA0);
    D_00E65DA0 = 0;
    func_00670996(D_00EB2E18);
    D_00EB2E18 = 0;
    func_0073BF7B(1, 15);
    func_0073BF7B(405, 15);
    func_0073BF7B(466, 15);
    func_0073BF7B(553, 15);
    func_0073BF7B(554, 15);
    func_0073BF7B(560, 15);
    func_0073BF7B(568, 15);
    func_0073BF7B(579, 15);
    if (!D_00E65D48) {
        if (D_00E65D50 == 1) {
            D_00E65D4C = 1;
        } else {
            D_00E65D4C = 0;
        }
    } else if (D_00E65D50 == 1) {
        D_00E65D4C = 1;
    } else {
        D_00E65D4C = 0;
    }
    D_00DB2222 = D_00E65D4C & 0xff;
    D_00DB2223 = D_00E65D4C >> 8 & 0xff;
    D_00CB2434 = 10;
    D_00CB108C = 1;
    func_006648F0("----- Submarine Mini Game END -----\n");
}

/* WHAT IT DOES: Runs one frame of the submarine game.
 * HOW: Catches up with the clock step by step: the window size and the pause
 *      keys, the quit question, the player, the ground, the enemies, the
 *      torpedoes, the warnings, the timer and the test for the end of the stage,
 *      which plays its message for a while before the mode is left. Drawing is
 *      skipped in the steps that only catch up. Then the lists are sent to the
 *      screen, with the rate and the places as text where the test flags ask
 *      for them, and another set of callbacks is installed when the game is over.
 * Entry: the application's record. Exit: nothing. */
/* @implements 0x00774122 ff7 func_00774122 */
void func_00774122(S_00774122_8 *arg0)
{
    int local_134m[2];
    int local_12C;
    int local_128n;
    int local_124k;
    int local_120;
    int local_11Cp;
    int local_118i;
    int local_114j;
    int local_110k;
    int local_10Cn[50];
    int local_44c;
    int local_40e;
    int local_3Ch;
    int local_38a;
    int local_34b;
    int local_30c;
    u16 local_2Cc;
    int local_28p;
    int local_24a;
    int local_20a;
    int local_1Ca;
    int local_18o;
    int local_14o;
    int local_10l;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_18o = 0;
    local_14o = 1;
    local_8i = 0;
    local_Ck = 0;
    local_10l = 0;
    local_4i = 0x3f800000;
    func_0066022C((int)&local_10l, (S_0040AA70_m8 *)arg0);
    func_0066011A(1, 1, 1, (S_0040AA70_m8 *)arg0);
    local_1Ca = 0;
    func_00666863((S_0040AA70_m8 *)arg0);
    func_00666880((S_0040AA70_m8 *)arg0);
    if (!D_00972468) {
        D_00E65500 = 0;
        D_00E65928 = 1;
    } else {
        func_00782B91(arg0);
    }
    while (!D_00E65500) {
        func_0065FE40((int)D_00E65930);
        func_0041A18E(0);
        func_00661628(D_00978714, D_00978716);
        if (D_0097246C) {
            if (D_00E6590C == 2) {
                if (func_0041B19B(12)) {
                    D_00E65D84++;
                    if (D_00E65D84 > 60) {
                        D_00E65D84 = 60;
                    }
                    D_00E654F0 = arg0->f954 - D_00E65D84 * 8;
                    D_00E654F4 = arg0->f958 - D_00E65D84 * 6;
                    D_00E654EC = arg0->f954 / 2 - D_00E654F0 / 2;
                    D_00E654E8 = arg0->f958 / 2 - D_00E654F4 / 2;
                }
                if (func_0041B19B(13)) {
                    D_00E65D84--;
                    if (D_00E65D84 < 0) {
                        D_00E65D84 = 0;
                    }
                    D_00E654F0 = arg0->f954 - D_00E65D84 * 8;
                    D_00E654F4 = arg0->f958 - D_00E65D84 * 6;
                    D_00E654EC = arg0->f954 / 2 - D_00E654F0 / 2;
                    D_00E654E8 = arg0->f958 / 2 - D_00E654F4 / 2;
                }
            }
            if (func_0041B19B(60)) {
                if (!D_00E65D78) {
                    D_00E65D44 ^= 0x40;
                    D_00E65D78 = 1;
                }
            } else {
                D_00E65D78 = 0;
            }
            func_0066014A(D_00E654EC, D_00E654E8, D_00E654F0, D_00E654F4, (S_0040AA70_m8 *)arg0);
            if (!(D_00E65D54 & 2)) {
                local_20a = 0;
                if (!(D_00E65D54 & 1) && !D_00EB2E0C) {
                    local_20a = 1;
                }
                if (local_20a) {
                    D_00EB2E0C = 1;
                    func_00736F40(40, 64, 405, 0, 0, 0, 0, 0, 0);
                    D_00EB2E08 = 0;
                    D_00E8ACB4 = 16;
                }
            }
            if (!(D_00E65D54 & 2) && func_0041AAE4(0x800)) {
                local_28p = 4;
                local_2Cc = 153;
                local_24a = 0;
                D_00E65D54 ^= 1;
                local_24a = D_00E65D54 & 1;
                if (!local_24a) {
                    local_2Cc = 152;
                    local_28p = 0;
                }
                D_00E65D40 = 5;
                func_00736F40(local_2Cc, 0, 0, 0, 0, 0, 0, 0, 0);
                switch (local_2Cc) {
                case 153:
                    func_0073DD13();
                    func_0073F2AF(579);
                    break;
                case 152:
                    func_0073DD5A();
                    func_0073F2FC(579);
                }
                D_00E65D54 &= ~0xc;
            }
            if (D_00E65D48 && (D_00E65D54 & 1 && func_0041AAE4(256))) {
                local_34b = 0;
                local_30c = 5;
                D_00E65D54 ^= 4;
                D_00E65D54 &= ~0x8;
                func_007896D0(0);
                if (!(D_00E65D54 & 4)) {
                    local_34b = 1;
                    local_30c = 4;
                }
                switch (local_30c) {
                case 5:
                    D_00E65D40 = 2;
                    break;
                case 4:
                    D_00E65D40 = 5;
                }
            }
            if ((D_00E65D54 & 5) == 5 && func_0041AAE4(0x8000) | func_0041AAE4(0x2000) | func_0041AAE4(32)) {
                func_0073EF29(1, 64, 127, 0);
                if (func_0041AAE4(0x8000)) {
                    D_00E65D54 |= 8;
                } else {
                    if (func_0041AAE4(0x2000)) {
                        D_00E65D54 &= ~0x8;
                    } else {
                        if (func_0041AAE4(32)) {
                            if (D_00E65D54 & 8) {
                                D_00E65D50 = 5;
                                local_18o = 1;
                            } else {
                                D_00E65D54 &= ~0xc;
                                D_00E65D40 = 5;
                            }
                        }
                    }
                }
                func_007896D0(D_00E65D54 & 8);
            }
            if (!(D_00E65D54 & 1)) {
                D_00E65D40 &= ~0x2;
                D_00E65D40 &= ~0x4;
                D_00E65D40 &= ~0x1;
                func_0078E730();
            }
            func_0078E310();
            func_006614DC(D_00978738);
            if (D_00E65928) {
                func_0079032E();
            }
            D_00ECBC58 = D_009789F8 >> 12;
            D_00ECBC5A = D_009789FC >> 12;
            D_00ECBC5C = D_00978A00 >> 12;
            D_00ECBC60 = D_00978A0C;
            D_00ECBC62 = D_00978A0E;
            D_00ECBC64 = D_00978A10;
            if (D_00E65928) {
                func_00795CD0(D_00978AA0);
            }
            if (!(D_00E65D54 & 3)) {
                func_0078F376();
            }
            func_00663133((S_00663133_8 *)D_00E8ACE0);
            func_006631C7((S_00660E0B_8 *)D_00E8ACE0);
            if (!(D_00E65D54 & 1)) {
                func_00795AB3();
            }
            if (D_00E65928) {
                func_00796340();
                func_007907CE();
            }
            func_00782D80();
            func_00663133((S_00663133_8 *)D_00E8ACE0);
            func_006631C7((S_00660E0B_8 *)D_00E8ACE0);
            if (!(D_00E65D54 & 3)) {
                func_00783242();
            }
            func_007844A8();
            if (D_00E65928) {
                func_007851B0();
                func_007845AB();
            }
            if (D_00E65928) {
                if (!(D_00E65D54 & 2)) {
                    func_00784B7E();
                }
                if (!(D_00E65D54 & 3)) {
                    func_007930F7();
                }
                func_0079365D();
            }
            if (!(D_00E65D54 & 1)) {
                func_0078935E();
            }
            if (!(D_00E65D54 & 1)) {
                if (!(D_00E65D54 & 2)) {
                    func_00788E96();
                    func_007890DF();
                }
                func_007883C6();
            }
            if (D_00E65928 && !(D_00E65D54 & 2)) {
                func_00788B61();
            }
            if (!D_00E65D48) {
                if (D_00972480 == 16) {
                    func_00736F40(193, 30, 1, 0, 0, 0, 0, 0, 0);
                }
                if (D_00972480 == 17) {
                    func_00736F40(16, 88, 0, 0, 0, 0, 0, 0, 0);
                }
            }
            if (!(D_00E65D54 & 2) && D_00972480 > 17) {
                func_00736F40(193, 8, D_009786F0, 0, 0, 0, 0, 0, 0);
            }
            if (D_00972480 == 17) {
                D_009786E0 = 1;
            }
            if (D_00972488 >= 0 && D_00972488 < 240) {
                local_38a = D_00972488 / 16;
            }
            local_3Ch = timeGetTime() / 1000 * 60;
            D_00972478 = local_3Ch;
            local_3Ch -= D_00972474;
            if (D_00E65D54 & 1) {
                local_3Ch = 0;
            }
            if (D_00E65D44 & 0x10) {
                local_3Ch = 0;
            }
            D_0097247C = local_3Ch;
            D_00972488 += local_3Ch;
            D_0097248C = D_00972490 - D_00972488;
            D_00972480 = D_00972488 / 60;
            D_00972484 = D_00972488 / 0xe10;
            D_00972474 = D_00972478;
            if (!(D_00E65D54 & 2)) {
                local_40e = 0;
                if (!D_00E65D48) {
                    if (D_00978A08 <= 0) {
                        local_40e = 2;
                    }
                    if (D_00972488 > D_00972490) {
                        local_40e = 3;
                    }
                    if (!(D_0097B89C & 3)) {
                        local_40e = 1;
                    }
                    if (D_00E897AC + D_00E897B0 >= D_00E897A8) {
                        local_40e = 1;
                    }
                    if (D_00E897AC >= D_00E897A8) {
                        local_40e = 1;
                    }
                } else {
                    if (D_00978A08 <= 0) {
                        local_40e = 2;
                    }
                    if (D_00972488 > D_00972490) {
                        local_40e = 3;
                    }
                    if (D_00E897AC + D_00E897B0 >= D_00E897A8) {
                        local_40e = 1;
                    }
                }
                D_00E65D50 = local_40e;
                if (local_40e == 1) {
                    D_00E65D58 = D_0097248C;
                } else {
                    D_00E65D58 = 0;
                }
                switch (local_40e) {
                case 2:
                    D_00978710 = D_00978700 * 2 + D_00978710;
                    D_00978704 = -16;
                    D_00E65D40 = 272;
                    D_00E65D40 &= ~0x20;
                    D_00E65D40 &= ~0x8;
                    func_00775618();
                    D_009786E0 = 0;
                    func_00736F40(185, 300, 0, 0, 0, 0, 0, 0, 0);
                    func_00736F40(193, 300, 0, 0, 0, 0, 0, 0, 0);
                    D_00E65D54 |= 2;
                    break;
                case 3:
                    D_00E65D40 = 288;
                    D_00E65D40 &= ~0x8;
                    D_00E65D40 &= ~0x10;
                    func_00775618();
                    D_009786E0 = 0;
                    func_00736F40(185, 300, 0, 0, 0, 0, 0, 0, 0);
                    func_00736F40(193, 300, 0, 0, 0, 0, 0, 0, 0);
                    D_00E65D54 |= 2;
                    break;
                case 1:
                    D_00E65D40 = 8;
                    D_00E65D40 &= ~0x100;
                    D_00E65D40 &= ~0x20;
                    D_00E65D40 &= ~0x10;
                    func_00775618();
                    D_009786E0 = 0;
                    func_00736F40(185, 300, 0, 0, 0, 0, 0, 0, 0);
                    func_00736F40(193, 300, 0, 0, 0, 0, 0, 0, 0);
                    D_00E65D54 |= 2;
                }
            } else {
                D_00972494 -= D_0097247C;
                if (D_00972494 <= 0) {
                    D_0097246C = 0;
                }
                if (!D_00E65D48) {
                    if (D_00E65D50 == 3 && D_00972494 <= 450) {
                        D_00E65D40 = 16;
                        D_00E65D40 &= ~0x8;
                        D_00E65D40 &= ~0x20;
                    }
                } else {
                    if (D_00972494 <= 600) {
                        func_00789679();
                        D_00E65D40 |= 0x40;
                        D_00E65D40 &= ~0x10;
                        D_00E65D40 &= ~0x8;
                        D_00E65D40 &= ~0x20;
                    }
                    if (D_00972494 <= 450) {
                        func_00789485();
                        D_00E65D40 |= 0x80;
                        D_00E65D40 &= ~0x10;
                        D_00E65D40 &= ~0x8;
                        D_00E65D40 &= ~0x20;
                    }
                }
                if (D_00E65D48) {
                    local_44c = 0x4b0 - D_00972494;
                    local_44c = local_44c * 80 / 0x4b0;
                } else {
                    local_44c = 900 - D_00972494;
                    local_44c = local_44c * 80 / 900;
                }
            }
        } else {
            local_18o = 1;
        }
        if (!D_00972468) {
            D_00E65500 = 1;
            D_00E65928 = 1;
        } else {
            func_00782B91(arg0);
        }
        if (D_00E65928 && D_00972468) {
            D_00E65928 = 0;
        }
    }
    if (func_00660990(local_1Ca, (S_0040AA70_m8 *)arg0)) {
        func_00665164((S_0040AA70_m8 *)arg0);
        func_0066689D((S_0040AA70_m8 *)arg0);
        func_00798C95((S_0040AA70_m8 *)arg0);
        func_00785622((S_0040AA70_m8 *)arg0);
        func_00796318((S_0040AA70_m8 *)arg0);
        func_0079216B((S_0040AA70_m8 *)arg0);
        func_0079571B((S_0040AA70_m8 *)arg0);
        if (D_00E6590C == 2 && D_00E654F4 < 480) {
            func_0066014A(0, 0, 640, 480, (S_0040AA70_m8 *)arg0);
        }
        func_00785650();
        func_00788158((S_0040AA70_m8 *)arg0);
        func_006609BB((S_0040AA70_m8 *)arg0);
        D_00E65928 = 1;
    }
    if (!arg0->f20 && (arg0->f80 && 1)) {
        if (local_14o && !((Com17_1 *)arg0->f80)->m17((int)&local_110k)) {
            local_114j = 0;
            local_118i = 0;
            if (D_00E65D44 & 1) {
                sprintf((int)local_10Cn, (int)"fps: %.2f", *(double *)&arg0->f48);
                func_00408687(local_114j, 464, (int)local_10Cn, local_110k);
            }
            if (D_00E65D44 & 2) {
                sprintf((int)local_10Cn, (int)D_00972620, D_009789F8, D_009789FC, D_00978A00, D_00978A0C, D_00978A0E, D_00978A10, D_00978A24, D_00978A26, D_00978A28);
                func_00408687(local_114j, local_118i, (int)local_10Cn, local_110k);
                local_118i += 16;
                sprintf((int)local_10Cn, (int)D_00972658, D_00978A1C, D_00978A1E, D_00978A20, D_00978A14, D_00978A16, D_00978A18, (D_009789F8 >> 12) + 0x800 >> 6, (D_00978A00 >> 12) + 0x800 >> 6);
                func_00408687(local_114j, local_118i, (int)local_10Cn, local_110k);
                local_118i += 16;
                sprintf((int)local_10Cn, (int)"cam offset: %i", D_00978A6C);
                func_00408687(450, 464, (int)local_10Cn, local_110k);
            }
            if (D_00E65D44 & 4) {
                sprintf((int)local_10Cn, (int)D_009726A8, D_00978A44, D_00978A46, D_00978A48);
                func_00408687(local_114j, local_118i, (int)local_10Cn, local_110k);
            }
            ((Com26_1 *)arg0->f80)->m26(local_110k);
        }
        func_006847EB(arg0->f794);
    }
    if (local_18o) {
        func_00666807((S_00666807_8 *)(int)local_134m, (S_0040AA70_m8 *)arg0);
        local_124k = (int)func_00409026;
        local_12C = (int)func_00408EE6;
        local_128n = (int)func_00409007;
        local_120 = (int)func_00409D31;
        local_11Cp = (int)func_00409D79;
        func_006667B2((int)local_134m, (S_0040AA70_m8 *)arg0);
    }
}

/* @draft 0x00775292 ff7 func_00775292 */
void func_00775292(void)
{
    srand(rand());
    D_00E8ACD0 = D_00978750;
    D_00E8ACD4 = D_00978754;
    D_00E8ACD8 = D_00978758;
    func_00663133((S_00663133_8 *)D_00E8AD00);
    func_006631C7((S_00660E0B_8 *)D_00E8AD00);
}

/* @draft 0x007752E1 ff7 func_007752E1 */
void func_007752E1(u8 arg0)
{
    int local_8a;
    int local_4i;

    switch (arg0) {
    case 0:
        func_00798D01((s8 *)D_009885D0);
        func_00795770((s8 *)D_009885D0);
        func_007846B3((S_007846B3_8 *)D_0097A3B8, 0);
        func_00784A32((S_00784A32_8 *)D_0098962C);
        break;
    case 1:
        func_00798D01((s8 *)D_00985DC8);
        func_00795770((s8 *)D_00985DC8);
        func_007846B3((S_007846B3_8 *)D_0097A3B8, 1);
        func_00784A32((S_00784A32_8 *)D_00986E24);
        break;
    case 2:
        func_00798D01((s8 *)D_009835C0);
        func_00795770((s8 *)D_009835C0);
        func_007846B3((S_007846B3_8 *)D_0097A3B8, 2);
        func_00784A32((S_00784A32_8 *)D_0098461C);
        break;
    case 3:
        func_00798D01((s8 *)D_00980DB8);
        func_00795770((s8 *)D_00980DB8);
        func_007846B3((S_007846B3_8 *)D_0097A3B8, 3);
        func_00784A32((S_00784A32_8 *)D_00981E14);
        break;
    case 4:
        func_00798D01((s8 *)D_0097E5B0);
        func_00795770((s8 *)D_0097E5B0);
        func_007846B3((S_007846B3_8 *)D_0097A3B8, 4);
        func_00784A32((S_00784A32_8 *)D_0097F60C);
        break;
    case 5:
        func_00798D01((s8 *)D_0097BDA8);
        func_00795770((s8 *)D_0097BDA8);
        func_007846B3((S_007846B3_8 *)D_0097A3B8, 5);
        func_00784A32((S_00784A32_8 *)D_0097CE04);
    }
    local_4i = D_00979BC0;
    if (local_4i < 0 || local_4i > 15) {
        local_4i = 0;
    }
    local_4i *= 64;
    local_4i <<= 12;
    D_00979BC0 = local_4i;
    local_8a = D_00979BBC;
    if (local_8a < 0 || local_8a > 15) {
        local_8a = 0;
    }
    D_00979BBC = local_8a;
}

/* @draft 0x007754D4 ff7 func_007754D4 */
void func_007754D4(u8 arg0)
{
    int local_20h[2];
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (arg0 > 5) {
        D_00E65D48 = 5;
    } else {
        D_00E65D48 = arg0;
    }
    func_00666807((S_00666807_8 *)(int)local_20h, local_4i);
    local_10c = (int)func_00774122;
    local_18f = (int)func_007731E0;
    local_14d = (int)func_00773C9D;
    local_Ch = 0;
    local_8g = 0;
    func_006667B2((int)local_20h, local_4i);
}

/* @draft 0x00775548 ff7 func_00775548 */
void func_00775548(u8 arg0)
{
    func_00736F40(192, 1, 0, 0, 0, 0, 0, 0, 0);
    func_00736F40(160, 126, 0, 0, 0, 0, 0, 0, 0);
    func_00736F40(161, 1, 0, 0, 0, 0, 0, 0, 0);
    func_00736F40(162, 1, 0, 0, 0, 0, 0, 0, 0);
    func_00736F40(163, 126, 0, 0, 0, 0, 0, 0, 0);
    func_00736F40(41, 64, 568, 0, 0, 0, 0, 0, 0);
    func_00736F40(42, 64, 560, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x00775618 ff7 func_00775618 */
void func_00775618(void)
{
    int local_8a;
    int local_4i;

    local_4i = D_00978A3C;
    D_00E8AD20 = local_4i;
    local_8a = -512;
    D_00E8AD28 = local_8a;
    D_00E8AD30 = local_8a - local_4i;
    local_4i = D_00978A3E;
    D_00E8AD22 = local_4i;
    D_00E8AD2A = local_4i;
    D_00E8AD32 = 0x1000;
    local_4i = D_00978A40;
    D_00E8AD24 = local_4i;
    D_00E8AD2C = local_4i;
    D_00E8AD34 = 0;
    local_4i = D_00978A6C;
    D_00E8AD38 = local_4i;
    local_8a = 0x2800;
    D_00E8AD3C = local_8a;
    D_00E8AD40 = local_8a - local_4i;
    local_4i = D_00978738;
    D_00E8AD44 = local_4i;
    local_8a = 512;
    D_00E8AD48 = local_8a;
    D_00E8AD4C = local_8a - local_4i;
    D_00E8AD50 = 0;
    D_00E8AD54 = 16;
    D_00E8AD58 = 1;
}

#pragma pack(push, 1)

struct SubShortVec {
    s16 x, y, z, pad;
};

struct SubLongVec {
    int x, y, z, pad;
};

struct SubMatrix {
    s16 m[3][3];
    int t[3];
};

struct SubColor {
    u8 r, g, b, pad;
};

/* One enemy submarine, as it is while a stage runs. */
struct SubEnemy {
    /* 0x00 */ SubLongVec pos;
    /* 0x10 */ int hull;
    /* 0x14 */ SubShortVec heading;
    /* 0x1C */ SubShortVec rot;
    /* 0x24 */ SubShortVec targetRot;
    /* 0x2C */ int speed;
    /* 0x30 */ int targetSpeed;
    /* 0x34 */ int flags;
    /* 0x38 */ int alert;
    /* 0x3C */ int alertTimer;
    /* 0x40 */ int distance;
    /* 0x44 */ int unk44;
    /* 0x48 */ int unk48;
    /* 0x4C */ SubShortVec toPlayer;
    /* 0x54 */ int model;
    /* 0x58 */ int waypoint;
    /* 0x5C */ int waypointDistance;
    /* 0x60 */ int tubes[4];
};

/* Where a submarine starts in a stage, in cells of the map. */
struct SubStart {
    /* 0x00 */ SubLongVec cell;
    /* 0x10 */ int hull;
    /* 0x14 */ SubShortVec rot;
    /* 0x1C */ int speed;
    /* 0x20 */ int targetSpeed;
    /* 0x24 */ int flags;
    /* 0x28 */ int model;
    /* 0x2C */ int waypoint;
};

struct SubPlayerStart {
    /* 0x00 */ SubLongVec cell;
    /* 0x10 */ int hull;
    /* 0x14 */ SubShortVec rot;
    /* 0x1C */ int speed;
    /* 0x20 */ int unk20;
    /* 0x24 */ int model;
};

struct SubStage {
    /* 0x00 */ int timeLimit;
    /* 0x04 */ int unk04;
    /* 0x08 */ int floorCell;
    /* 0x0C */ int markerCount;
    /* 0x10 */ int unk10;
    /* 0x14 */ int unk14;
    /* 0x18 */ int playerTorpedoSpeed;
    /* 0x1C */ int unk1C;
    /* 0x20 */ int unk20;
    /* 0x24 */ int enemyTorpedoSpeed;
    /* 0x28 */ int unk28;
    /* 0x2C */ SubPlayerStart player;
    /* 0x54 */ SubStart enemies[12];
    /* 0x294 */ char unused[0x56C];
};

struct SubWaypoint {
    /* 0x00 */ SubLongVec cell;
    /* 0x10 */ int radius;
    /* 0x14 */ int speed;
    /* 0x18 */ int next;
    /* 0x1C */ int unk1C;
};

struct SubView {
    /* 0x00 */ SubLongVec rot;
    /* 0x10 */ int unk10;
    /* 0x14 */ int unk14;
    /* 0x18 */ int unk18;
    /* 0x1C */ int unk1C;
    /* 0x20 */ int unk20;
    /* 0x24 */ int unk24;
    /* 0x28 */ int unk28;
    /* 0x2C */ int unk2C;
    /* 0x30 */ int unk30;
    /* 0x34 */ int unk34;
};

/* The player's submarine. */
struct SubPlayer {
    /* 0x00 */ SubLongVec pos;
    /* 0x10 */ int hull;
    /* 0x14 */ SubShortVec rot;
    /* 0x1C */ SubShortVec right;
    /* 0x24 */ SubShortVec up;
    /* 0x2C */ SubShortVec direction;
    /* 0x34 */ SubShortVec steer;
    /* 0x3C */ SubShortVec turnRate;
    /* 0x44 */ SubShortVec cameraRot;
    /* 0x4C */ SubShortVec unk4C;
    /* 0x54 */ SubShortVec unk54;
    /* 0x5C */ SubShortVec unk5C;
    /* 0x64 */ SubShortVec unk64;
    /* 0x6C */ int view;
    /* 0x70 */ int unk70;
    /* 0x74 */ int cameraOffset;
    /* 0x78 */ SubLongVec unk78;
    /* 0x88 */ SubShortVec unk88;
    /* 0x90 */ int cell;
    /* 0x94 */ int unk94;
    /* 0x98 */ int unk98;
    /* 0x9C */ int warnings;
    /* 0xA0 */ int throttle;
    /* 0xA4 */ int speed;
    /* 0xA8 */ int model;
    /* 0xAC */ int tubes[4];
};

#pragma pack(pop)

/* WHAT IT DOES: Sets up the submarine game: the screen's size, the clock, the
 *      state words, and every table that a stage is played from.
 * HOW: Takes the screen from the display mode. Each table is built in a local
 *      and copied over its global, one part of the game to a block: vectors and
 *      matrices, the sonar marker, the enemies, then the map, the start values
 *      and the routes of six stages, the player with its steering tables and
 *      views, and the colors of the torpedo effects.
 *      A bug: the last copy takes its six colors from the wrong table, so the
 *      ones made for it are never used.
 * Entry: nothing. Exit: nothing; the globals of the game are set. */
/* @implements 0x0077571D ff7 func_0077571D */
#pragma intrinsic(memcpy)
void func_0077571D(void)
{
    S_0040AA70_m8 *app;

    app = func_00675C8B();
    D_00E65938 = app->f30 / 30.0 - 10000.0;
    D_00E65500 = 0;
    D_00E65928 = 1;
    D_00E6590C = func_00404D80();
    switch (D_00E6590C) {
    case 2:
        D_00E654F8 = 640;
        D_00E65908 = 480;
        D_00E654FC = 30;
        D_00E6591C = D_00E654F8 / 2;
        D_00E65918 = D_00E65908 / 2 + D_00E654FC;
        D_00E654EC = 0;
        D_00E654E8 = 0;
        D_00E654F0 = 640;
        D_00E654F4 = 480;
        break;
    case 1:
        D_00E654F8 = 320;
        D_00E65908 = 240;
        D_00E654FC = 15;
        D_00E6591C = D_00E654F8;
        D_00E65918 = D_00E65908 + D_00E654FC;
        D_00E654EC = 160;
        D_00E654E8 = 120;
        D_00E654F0 = 320;
        D_00E654F4 = 240;
        break;
    case 0:
        D_00E654F8 = 320;
        D_00E65908 = 240;
        D_00E654FC = 15;
        D_00E6591C = D_00E654F8 / 2;
        D_00E65918 = D_00E65908 / 2 + D_00E654FC;
        D_00E654EC = 0;
        D_00E654E8 = 0;
        D_00E654F0 = 320;
        D_00E654F4 = 240;
    }
    D_00E65D40 = 0;
    D_00E65D44 = 0;
    D_00E65D4C = 0;
    D_00E65D50 = 0;
    D_0097246C = 1;
    D_00E65D54 = 0;
    D_00972470 = 0;
    D_00972474 = 0;
    D_00972478 = 0;
    D_0097247C = 0;
    D_00972480 = 0;
    D_00972484 = 0;
    D_00972488 = 0;
    D_0097248C = 0;
    D_00972490 = 0x8ca0;
    D_00972494 = 900;
    D_00E65D58 = 0;
    D_0097B3F8 = 0xfff8;
    D_0097B3FC = 8;
    D_0097B400 = 0xfff8;
    D_0097B404 = 8;
    D_0097B40C = 896;
    D_0097B410 = 0x484;
    /* The compiler places these tables by their names, so the names of the
     * tables of one stage do not all follow one pattern. */
    {
        SubShortVec origin = {0, 0, 0};
        SubShortVec angles = {0, 0, 0};
        SubColor color = {255, 255, 255};
        func_0069A39A(sizeof(origin), (int)D_00F3EC80, (int)&origin);
        func_0069A39A(sizeof(angles), (int)D_00F3EC88, (int)&angles);
        func_0069A39A(sizeof(color), (int)D_0097B408, (int)&color);
    }
    {
        SubMatrix matrix = {{{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}}, {0, 0, 0}};
        SubMatrix zero = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0}};
        D_00978738 = 128;
        SubLongVec leftAxis = {-4096, 0, 0};
        SubLongVec negY = {0, -4096, 0};
        SubLongVec negZ = {0, 0, -4096};
        func_0069A39A(sizeof(matrix), (int)D_00978718, (int)&matrix);
        func_0069A39A(sizeof(zero), (int)D_00E8AD00, (int)&zero);
        func_0069A39A(sizeof(leftAxis), (int)&D_00978740, (int)&leftAxis);
        func_0069A39A(sizeof(negY), (int)&D_00978750, (int)&negY);
        func_0069A39A(sizeof(negZ), (int)&D_00978760, (int)&negZ);
    }
    D_00EB2E0C = 0;
    D_00978AB8 = 512;
    D_00978ABC = 512;
    D_00978AC0 = 16;
    D_00EB2E10 = 0;
    {
        SubShortVec points[6] = {
            {-16, 0, 16},
            {16, 0, 16},
            {-16, 0, -16},
            {16, 0, -16},
            {0, 32, 0},
            {0, -32, 0},
        };
        u8 faces[8][4] = {
            {5, 0, 1, 0},
            {4, 1, 0, 0},
            {5, 1, 3, 0},
            {4, 3, 1, 0},
            {5, 3, 2, 0},
            {4, 2, 3, 0},
            {5, 2, 0, 0},
            {4, 0, 2, 0},
        };
        u32 colors[8] = {
            0x000000FF, 0x00008080, 0x00008080, 0x000000FF,
            0x000000FF, 0x00008080, 0x00008080, 0x000000FF,
        };
        func_0069A39A(sizeof(points), (int)D_00978AC8, (int)points);
        func_0069A39A(sizeof(faces), (int)D_00978AF8, (int)faces);
        func_0069A39A(sizeof(colors), (int)&D_00978B18[0], (int)colors);
    }
    D_009786D8 = 0xa00;
    D_009786DC = 0xb50;
    D_00E897A8 = 0;
    D_00E897AC = 0;
    D_00E897B0 = 0;
    D_00E897B4 = 0;
    D_00E897B8 = 0;
    D_009786E0 = 1;
    {
        SubEnemy enemies[12] = {
            {{-8, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 4096, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 2, 0, 0, 0, 0, 0, 0},
            {{-6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 4608, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 5, 0, 0, 0, 0, 0},
            {{-4, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 2048, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 10, 0, 0, 0, 0, 0},
            {{-2, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 6144, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 14, 0, 0, 0, 0, 0},
            {{0, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 3072, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 0},
            {{2, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 4096, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 5, 0, 0, 0, 0, 0},
            {{4, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 8192, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 10, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 0, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 0, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 0, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 0, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
        };
        func_0069A39A(sizeof(enemies), (int)D_0097B868, (int)enemies);
    }
    D_009786E8 = 96;
    D_009786EC = 1;
    D_009786F0 = 1;
    D_00E8ACB0 = 0;
    D_00E8ACB4 = 0;
    D_00E8ACB8 = 0;
    D_00E8ACBC = 0;
    D_00E8ACC0 = 0;
    D_00E8ACC4 = 0;
    D_00E8ACC8 = 0;
    D_009786F8 = 0;
    D_009786FC = 0x400;
    D_009786FE = 1000;
    D_00978700 = 512;
    D_00978704 = -128;
    D_00978708 = 0x673;
    D_0097870A = 0;
    D_0097870C = 0x623;
    D_0097870E = 0;
    D_00978710 = 0;
    D_00978714 = 0;
    D_00978716 = 0;
    func_00798E50();
    func_00798F76();
    {
        char map0[0x1001];
        memcpy(map0, D_009726C0, sizeof(map0));
        SubStage mission0 = {
            36000, 8, 0, 200, 1, 640, 24576, 0, 640, 16384, 0,
            {{-27, 11, -28}, 16384, {0, 0, 0}, 12288, 0, 1},
            {
                {{-27, 8, -28}, 6000, {0, 0, 0}, 300, 14000, 1, 2, 0},
                {{-28, 10, -15}, 2000, {0, 0, 0}, 300, 10000, 1, 0, 2},
                {{-28, 4, 0}, 2000, {0, 0, 0}, 300, 6000, 1, 0, 16},
                {{0, 10, -4}, 2000, {0, -1024, 0}, 0, 10000, 1, 0, 29},
                {{20, 10, -2}, 2000, {0, 1536, 0}, 0, 4096, 1, 0, 35},
                {{-2, 10, 11}, 2000, {0, 0, 0}, 0, 6144, 0, 0, 40},
                {{-9, 13, 17}, 2000, {0, 0, 0}, 0, 3000, 1, 0, 47},
                {{-2, 12, 0}, 2000, {0, 1024, 0}, 4096, 10000, 0, 0, 58},
                {{12, 10, 3}, 2000, {0, -1024, 0}, 0, 2000, 1, 0, 62},
                {{25, 12, -9}, 2000, {0, 2048, 0}, 4096, 4096, 0, 3, 70},
                {{20, 5, 27}, 100, {0, 2048, 0}, 6192, 20000, 1, 0, 87},
                {{25, 12, -9}, 3000, {0, -1024, 0}, 4096, 10000, 0, 3, 98},
            },
        };
        SubWaypoint route0[128] = {
            {{-27, 10, -6}, 128, 21000, 1, 0},
            {{-24, 12, 9}, 128, 20000, 2, 0},
            {{-25, 8, 25}, 128, 14000, 3, 0},
            {{-15, 13, 27}, 128, 10000, 4, 0},
            {{-7, 8, 14}, 128, 10000, 5, 0},
            {{3, 6, 4}, 128, 10000, 6, 0},
            {{-2, 14, -18}, 128, 16000, 7, 0},
            {{23, 8, -19}, 128, 10000, 8, 0},
            {{27, 6, -13}, 128, 16432, 9, 0},
            {{15, 10, -6}, 128, 16432, 10, 0},
            {{23, 6, 16}, 128, 10000, 11, 0},
            {{19, 13, 27}, 128, 10000, 12, 0},
            {{-9, 10, 29}, 128, 10000, 13, 0},
            {{-7, 6, 14}, 128, 16000, 14, 0},
            {{3, 6, 4}, 128, 16000, 15, 0},
            {{-24, 10, -6}, 128, 6192, 2, 0},
            {{-25, 8, 25}, 128, 14000, 17, 0},
            {{-15, 13, 27}, 128, 10000, 18, 0},
            {{-7, 8, 14}, 128, 10000, 19, 0},
            {{3, 8, 4}, 128, 10000, 20, 0},
            {{-2, 14, -18}, 128, 16000, 21, 0},
            {{23, 7, -19}, 128, 10000, 22, 0},
            {{27, 8, -13}, 128, 16432, 23, 0},
            {{15, 10, -6}, 128, 16432, 24, 0},
            {{23, 8, 16}, 128, 10000, 25, 0},
            {{19, 8, 27}, 128, 10000, 26, 0},
            {{-9, 8, 29}, 128, 10000, 27, 0},
            {{-7, 12, 14}, 128, 16000, 28, 0},
            {{3, 8, 4}, 128, 10000, 100, 0},
            {{-26, 9, -3}, 128, 10000, 30, 0},
            {{-25, 9, 25}, 128, 10000, 31, 0},
            {{-17, 14, 28}, 128, 6192, 32, 0},
            {{19, 14, 28}, 128, 10000, 33, 0},
            {{22, 6, 8}, 128, 10000, 34, 0},
            {{0, 10, -4}, 128, 10000, 29, 0},
            {{25, 8, -10}, 128, 10000, 36, 0},
            {{24, 13, -20}, 128, 10000, 37, 0},
            {{-2, 7, -14}, 128, 10000, 38, 0},
            {{0, 13, -4}, 128, 10000, 39, 0},
            {{16, 14, -1}, 128, 6192, 35, 0},
            {{-9, 10, 26}, 192, 6192, 41, 0},
            {{-9, 10, 27}, 192, 10000, 42, 0},
            {{-23, 10, 27}, 128, 10000, 43, 0},
            {{-27, 8, 22}, 128, 6192, 44, 0},
            {{-27, 10, -4}, 256, 18000, 45, 0},
            {{0, 13, -4}, 256, 16432, 46, 0},
            {{-2, 13, 11}, 256, 16432, 41, 0},
            {{-9, 10, 27}, 192, 10000, 48, 0},
            {{-23, 10, 27}, 128, 10000, 49, 0},
            {{-27, 8, 22}, 128, 6192, 50, 0},
            {{-27, 10, -4}, 256, 18000, 51, 0},
            {{0, 10, -4}, 256, 16432, 52, 0},
            {{0, 10, -19}, 256, 16432, 53, 0},
            {{25, 10, -19}, 256, 16432, 54, 0},
            {{25, 10, -10}, 256, 16432, 55, 0},
            {{14, 10, 1}, 256, 16432, 56, 0},
            {{2, 10, 1}, 256, 16432, 47, 0},
            {{-2, 10, 11}, 256, 16432, 47, 0},
            {{13, 9, 3}, 128, 6000, 59, 0},
            {{7, 11, -1}, 256, 6192, 60, 0},
            {{-3, 9, -8}, 256, 6000, 61, 0},
            {{-2, 11, 0}, 256, 6000, 58, 0},
            {{2, 9, 3}, 128, 6000, 63, 0},
            {{-4, 11, 16}, 128, 16432, 64, 0},
            {{-9, 9, 20}, 128, 16432, 65, 0},
            {{-11, 11, 27}, 128, 6192, 66, 0},
            {{20, 11, 27}, 128, 6192, 67, 0},
            {{22, 11, 27}, 128, 16000, 68, 0},
            {{22, 11, 9}, 128, 16000, 69, 0},
            {{12, 10, 3}, 128, 16432, 62, 0},
            {{25, 12, 7}, 128, 10000, 71, 0},
            {{15, 13, -4}, 128, 10000, 72, 0},
            {{27, 12, -13}, 128, 6000, 73, 0},
            {{23, 11, -19}, 128, 10000, 74, 0},
            {{-2, 8, -18}, 128, 10000, 75, 0},
            {{-2, 12, 4}, 128, 16000, 76, 0},
            {{-4, 11, 14}, 128, 16432, 77, 0},
            {{-15, 10, 27}, 128, 16432, 78, 0},
            {{-25, 8, 27}, 128, 6192, 79, 0},
            {{-26, 6, 4}, 128, 10000, 80, 0},
            {{-26, 6, -4}, 128, 10000, 81, 0},
            {{-3, 13, -4}, 128, 16000, 82, 0},
            {{3, 8, 4}, 128, 10000, 16, 0},
            {{3, 12, 4}, 128, 16000, 84, 0},
            {{-7, 6, 14}, 128, 16432, 85, 0},
            {{-15, 13, 27}, 128, 16432, 86, 0},
            {{25, 6, 25}, 128, 10000, 70, 0},
            {{-16, 5, 14}, 256, 18000, 88, 0},
            {{18, 5, 4}, 256, 18000, 89, 0},
            {{-18, 5, -8}, 256, 18000, 90, 0},
            {{18, 5, -18}, 256, 18000, 91, 0},
            {{-18, 5, -18}, 256, 18000, 92, 0},
            {{18, 5, -5}, 256, 18000, 93, 0},
            {{-18, 5, 5}, 256, 18000, 94, 0},
            {{18, 5, 15}, 256, 18000, 95, 0},
            {{-18, 5, 18}, 256, 18000, 96, 0},
            {{18, 5, 18}, 256, 18000, 87, 0},
            {{18, 5, 18}, 128, 16000, 87, 0},
            {{20, 6, 27}, 128, 16000, 98, 0},
            {{20, 6, 27}, 128, 16000, 99, 0},
            {{-24, 6, -6}, 128, 6192, 101, 0},
            {{-28, 6, 0}, 128, 10000, 16, 0},
        };
        func_0069A39A(sizeof(map0), (int)D_009885D0, (int)map0);
        func_0069A39A(sizeof(mission0), (int)D_009895D8, (int)&mission0);
        func_0069A39A(sizeof(route0), (int)D_00989DD8, (int)route0);
    }
    {
        char grid1[0x1001];
        memcpy(grid1, D_009736C4, sizeof(grid1));
        SubStage stage1 = {
            36000, 8, 0, 200, 1, 640, 24576, 0, 640, 16384, 0,
            {{-27, 11, -28}, 16384, {0, 0, 0}, 12288, 0, 1},
            {
                {{-27, 8, -28}, 6000, {0, 0, 0}, 300, 14000, 1, 2, 0},
                {{-28, 10, -15}, 2000, {0, 0, 0}, 300, 11000, 1, 3, 2},
                {{-28, 4, 0}, 2000, {0, 0, 0}, 300, 7000, 1, 3, 16},
                {{0, 10, -4}, 2000, {0, -1024, 0}, 0, 12000, 1, 0, 29},
                {{20, 10, -2}, 2000, {0, 1536, 0}, 0, 4096, 1, 0, 35},
                {{-2, 10, 11}, 2000, {0, 0, 0}, 0, 6144, 0, 0, 40},
                {{-9, 13, 17}, 2000, {0, 0, 0}, 0, 3000, 1, 0, 47},
                {{-2, 12, 0}, 2000, {0, 1024, 0}, 4096, 16000, 0, 0, 58},
                {{12, 10, 3}, 2000, {0, -1024, 0}, 0, 2000, 1, 0, 62},
                {{25, 12, -9}, 2000, {0, 2048, 0}, 4096, 4096, 0, 3, 70},
                {{20, 5, 27}, 100, {0, 2048, 0}, 8192, 19000, 1, 3, 87},
                {{25, 12, -9}, 2000, {0, -1024, 0}, 4096, 16000, 0, 3, 98},
            },
        };
        SubWaypoint route1[128] = {
            {{-27, 10, -6}, 128, 19000, 1, 0},
            {{-24, 12, 9}, 128, 19000, 2, 0},
            {{-25, 8, 25}, 128, 16000, 3, 0},
            {{-15, 13, 27}, 128, 14000, 4, 0},
            {{-7, 8, 14}, 128, 16000, 5, 0},
            {{3, 6, 4}, 128, 14000, 6, 0},
            {{-2, 14, -18}, 128, 19000, 7, 0},
            {{23, 8, -19}, 128, 14000, 8, 0},
            {{27, 6, -13}, 128, 16432, 9, 0},
            {{15, 10, -6}, 128, 16432, 10, 0},
            {{23, 6, 16}, 128, 16000, 11, 0},
            {{19, 13, 27}, 128, 16000, 12, 0},
            {{-9, 10, 29}, 128, 14000, 13, 0},
            {{-7, 6, 14}, 128, 19000, 14, 0},
            {{3, 6, 4}, 128, 19000, 15, 0},
            {{-24, 10, -6}, 128, 8192, 2, 0},
            {{-25, 8, 25}, 128, 16000, 17, 0},
            {{-15, 13, 27}, 128, 14000, 18, 0},
            {{-7, 8, 14}, 128, 16000, 19, 0},
            {{3, 8, 4}, 128, 14000, 20, 0},
            {{-2, 14, -18}, 128, 19000, 21, 0},
            {{23, 7, -19}, 128, 14000, 22, 0},
            {{27, 8, -13}, 128, 16432, 23, 0},
            {{15, 10, -6}, 128, 16432, 24, 0},
            {{23, 8, 16}, 128, 16000, 25, 0},
            {{19, 8, 27}, 128, 16000, 26, 0},
            {{-9, 8, 29}, 128, 14000, 27, 0},
            {{-7, 12, 14}, 128, 19000, 28, 0},
            {{3, 8, 4}, 128, 16000, 100, 0},
            {{-26, 9, -3}, 128, 14000, 30, 0},
            {{-25, 9, 25}, 128, 14000, 31, 0},
            {{-17, 14, 28}, 128, 8192, 32, 0},
            {{19, 14, 28}, 128, 16000, 33, 0},
            {{22, 6, 8}, 128, 16000, 34, 0},
            {{0, 10, -4}, 128, 16000, 29, 0},
            {{25, 8, -10}, 128, 16000, 36, 0},
            {{24, 13, -20}, 128, 16000, 37, 0},
            {{-2, 7, -14}, 128, 14000, 38, 0},
            {{0, 13, -4}, 128, 14000, 39, 0},
            {{16, 13, -1}, 128, 8192, 35, 0},
            {{-9, 10, 26}, 192, 8192, 41, 0},
            {{-9, 10, 27}, 192, 16000, 42, 0},
            {{-23, 10, 27}, 128, 16000, 43, 0},
            {{-27, 8, 22}, 128, 8192, 44, 0},
            {{-27, 10, -4}, 256, 18000, 45, 0},
            {{0, 13, -4}, 256, 16432, 46, 0},
            {{-2, 13, 11}, 256, 16432, 41, 0},
            {{-9, 10, 27}, 192, 16000, 48, 0},
            {{-23, 10, 27}, 128, 16000, 49, 0},
            {{-27, 8, 22}, 128, 8192, 50, 0},
            {{-27, 10, -4}, 256, 18000, 51, 0},
            {{0, 10, -4}, 256, 16432, 52, 0},
            {{0, 10, -19}, 256, 16432, 53, 0},
            {{25, 10, -19}, 256, 16432, 54, 0},
            {{25, 10, -10}, 256, 16432, 55, 0},
            {{14, 10, 1}, 256, 16432, 56, 0},
            {{2, 10, 1}, 256, 16432, 47, 0},
            {{-2, 10, 11}, 256, 16432, 47, 0},
            {{13, 9, 3}, 128, 12288, 59, 0},
            {{7, 11, -1}, 256, 8192, 60, 0},
            {{-3, 9, -8}, 256, 12288, 61, 0},
            {{-2, 11, 0}, 256, 12288, 58, 0},
            {{2, 9, 3}, 128, 12288, 63, 0},
            {{-4, 11, 16}, 128, 16432, 64, 0},
            {{-9, 9, 20}, 128, 16432, 65, 0},
            {{-11, 11, 27}, 128, 8192, 66, 0},
            {{20, 11, 27}, 128, 8192, 67, 0},
            {{22, 11, 27}, 128, 19000, 68, 0},
            {{22, 11, 9}, 128, 19000, 69, 0},
            {{12, 10, 3}, 128, 16432, 62, 0},
            {{25, 12, 7}, 128, 16000, 71, 0},
            {{15, 13, -4}, 128, 14000, 72, 0},
            {{27, 12, -13}, 128, 12288, 73, 0},
            {{23, 11, -19}, 128, 14000, 74, 0},
            {{-2, 8, -18}, 128, 14000, 75, 0},
            {{-2, 12, 4}, 128, 19000, 76, 0},
            {{-4, 11, 14}, 128, 16432, 77, 0},
            {{-15, 10, 27}, 128, 16432, 78, 0},
            {{-25, 8, 27}, 128, 8192, 79, 0},
            {{-26, 6, 4}, 128, 16000, 80, 0},
            {{-26, 6, -4}, 128, 14000, 81, 0},
            {{-3, 13, -4}, 128, 19000, 82, 0},
            {{3, 8, 4}, 128, 16000, 16, 0},
            {{3, 12, 4}, 128, 19000, 84, 0},
            {{-7, 6, 14}, 128, 16432, 85, 0},
            {{-15, 13, 27}, 128, 16432, 86, 0},
            {{25, 6, 25}, 128, 16000, 70, 0},
            {{-16, 5, 14}, 256, 19000, 88, 0},
            {{18, 5, 4}, 256, 19000, 89, 0},
            {{-18, 5, -8}, 256, 19000, 90, 0},
            {{18, 5, -18}, 256, 19000, 91, 0},
            {{-18, 5, -18}, 256, 19000, 92, 0},
            {{18, 5, -5}, 256, 19000, 93, 0},
            {{-18, 5, 5}, 256, 19000, 94, 0},
            {{18, 5, 15}, 256, 19000, 95, 0},
            {{-18, 5, 18}, 256, 19000, 96, 0},
            {{18, 5, 18}, 256, 19000, 87, 0},
            {{18, 5, 18}, 128, 19000, 87, 0},
            {{20, 6, 27}, 128, 19000, 98, 0},
            {{20, 6, 27}, 128, 19000, 99, 0},
            {{-24, 6, -6}, 128, 8192, 101, 0},
            {{-28, 6, 0}, 128, 16000, 16, 0},
        };
        func_0069A39A(sizeof(grid1), (int)D_00985DC8, (int)grid1);
        func_0069A39A(sizeof(stage1), (int)D_00986DD0, (int)&stage1);
        func_0069A39A(sizeof(route1), (int)D_009875D0, (int)route1);
    }
    {
        char map2[0x1001];
        memcpy(map2, D_009746C8, sizeof(map2));
        SubStage setup2 = {
            36000, 8, 0, 200, 0, 640, 24576, 0, 640, 16384, 0,
            {{0, 11, -28}, 16384, {0, 0, 0}, 12288, 0, 1},
            {
                {{-22, 16, -15}, 2000, {0, 2048, 0}, 0, 8192, 1, 0, 0},
                {{21, 14, -18}, 2000, {0, -512, 0}, 0, 8192, 1, 0, 5},
                {{-28, 14, 22}, 2000, {0, 2048, 0}, 0, 12000, 1, 3, 36},
                {{0, 13, -26}, 3000, {0, 0, 0}, 0, 8192, 1, 0, 20},
                {{2, 12, 1}, 2000, {0, 2048, 0}, 0, 8192, 1, 0, 26},
                {{0, 14, -2}, 2000, {0, -1024, 0}, 0, 8192, 1, 0, 30},
                {{-9, 6, 22}, 2000, {2048, -1024, 0}, 0, 8192, 0, 0, 33},
                {{-28, 12, 22}, 6000, {0, 2048, 0}, 4096, 16000, 1, 2, 36},
                {{25, 12, 22}, 2000, {0, 2048, 0}, 4096, 4096, 0, 0, 44},
                {{0, 15, 20}, 3000, {0, 1024, 0}, 0, 4096, 1, 0, 44},
                {{-28, 12, 22}, 2000, {0, 2048, 0}, 4096, 16000, 1, 0, 49},
                {{27, 13, 18}, 3000, {0, 2048, 0}, 4096, 16000, 1, 3, 57},
            },
        };
        SubWaypoint path2[128] = {
            {{-20, 14, -27}, 128, 16000, 1, 0},
            {{-7, 12, -26}, 128, 8192, 2, 0},
            {{-8, 12, -16}, 128, 16000, 3, 0},
            {{-10, 12, -12}, 128, 8192, 4, 0},
            {{-22, 14, -15}, 128, 16000, 0, 0},
            {{16, 12, -27}, 128, 8192, 6, 0},
            {{0, 12, -27}, 128, 16000, 7, 0},
            {{-5, 10, -22}, 128, 16000, 20, 0},
            {{-10, 12, -12}, 128, 8192, 9, 0},
            {{2, 12, -9}, 128, 16000, 10, 0},
            {{22, 13, -8}, 128, 16000, 11, 0},
            {{21, 12, -18}, 128, 16000, 5, 0},
            {{-28, 6, 7}, 128, 16000, 37, 0},
            {{-8, 6, 4}, 128, 14000, 14, 0},
            {{-7, 8, 0}, 128, 16000, 15, 0},
            {{23, 8, -7}, 128, 14000, 16, 0},
            {{25, 14, 18}, 128, 16000, 17, 0},
            {{-10, 8, 20}, 128, 14000, 18, 0},
            {{-17, 10, 28}, 128, 14000, 19, 0},
            {{-28, 14, 22}, 128, 16000, 12, 0},
            {{-8, 12, -13}, 128, 12288, 21, 0},
            {{12, 13, -7}, 128, 12288, 22, 0},
            {{22, 13, -9}, 128, 12000, 23, 0},
            {{22, 13, -24}, 128, 12288, 5, 0},
            {{22, 14, -13}, 128, 12000, 25, 0},
            {{24, 14, -24}, 128, 8192, 11, 0},
            {{-6, 10, -6}, 128, 14000, 27, 0},
            {{-24, 14, -3}, 128, 16000, 28, 0},
            {{-26, 12, 6}, 128, 16000, 29, 0},
            {{2, 14, 1}, 128, 14000, 26, 0},
            {{-15, 14, 4}, 128, 8192, 31, 0},
            {{-15, 14, 16}, 128, 16000, 32, 0},
            {{-2, 14, 16}, 128, 16000, 33, 0},
            {{-2, 14, 4}, 128, 16000, 30, 0},
            {{1, 12, 18}, 128, 4096, 35, 0},
            {{-10, 12, 23}, 128, 8192, 26, 0},
            {{-28, 12, 7}, 128, 16000, 37, 0},
            {{-8, 10, 4}, 128, 14000, 38, 0},
            {{-7, 12, -2}, 128, 16000, 39, 0},
            {{24, 13, -7}, 128, 19000, 40, 0},
            {{25, 14, 18}, 128, 16000, 41, 0},
            {{-10, 12, 20}, 128, 14000, 42, 0},
            {{-17, 10, 28}, 128, 14000, 43, 0},
            {{-28, 14, 22}, 128, 16000, 36, 0},
            {{24, 15, 20}, 128, 8192, 45, 0},
            {{24, 15, 26}, 128, 4096, 46, 0},
            {{-9, 15, 28}, 128, 16000, 47, 0},
            {{-9, 15, 20}, 128, 4096, 44, 0},
            {{0, 12, 19}, 128, 4096, 46, 0},
            {{-28, 12, 22}, 128, 8192, 50, 0},
            {{-17, 11, 28}, 128, 8192, 51, 0},
            {{-10, 10, 20}, 128, 8192, 52, 0},
            {{25, 13, 18}, 128, 16000, 53, 0},
            {{24, 10, -7}, 128, 4096, 54, 0},
            {{-7, 11, 0}, 128, 16000, 55, 0},
            {{-8, 11, 4}, 128, 8192, 56, 0},
            {{-28, 10, 7}, 128, 8192, 49, 0},
            {{27, 13, 7}, 128, 12288, 58, 0},
            {{14, 13, 7}, 128, 8192, 59, 0},
            {{15, 13, 18}, 128, 12288, 60, 0},
            {{1, 13, 18}, 128, 8192, 61, 0},
            {{1, 13, 7}, 128, 12288, 62, 0},
            {{14, 13, 8}, 128, 8192, 63, 0},
            {{15, 13, 18}, 128, 12288, 64, 0},
            {{27, 13, 18}, 128, 8192, 57, 0},
        };
        func_0069A39A(sizeof(map2), (int)D_009835C0, (int)map2);
        func_0069A39A(sizeof(setup2), (int)D_009845C8, (int)&setup2);
        func_0069A39A(sizeof(path2), (int)D_00984DC8, (int)path2);
    }
    {
        char map3[0x1001];
        memcpy(map3, D_009756CC, sizeof(map3));
        SubStage mission3 = {
            36000, 8, 0, 256, 1, 640, 36000, 0, 640, 33000, 0,
            {{0, 9, 0}, 16384, {0, 0, 0}, 16500, 0, 1},
            {
                {{0, 4, 16}, 700, {0, 2048, 0}, 2000, 26000, 1, 2, 0},
                {{3, 4, 16}, 700, {0, 2048, 0}, 700, 26000, 1, 3, 8},
                {{-28, 4, 0}, 700, {0, 0, 0}, 700, 26000, 1, 0, 16},
                {{0, 4, 20}, 700, {0, -1024, 0}, 0, 26000, 1, 3, 0},
                {{3, 4, 27}, 700, {0, 1536, 0}, 0, 26000, 1, 3, 8},
                {{-2, 10, 11}, 700, {0, 0, 0}, 0, 26000, 1, 0, 16},
                {{-14, 13, -14}, 700, {0, 0, 0}, 0, 26000, 1, 3, 25},
                {{-15, 12, -21}, 700, {0, 0, 0}, 700, 26000, 1, 3, 25},
                {{12, 10, 3}, 3000, {0, -1024, 0}, 0, 2000, 0, 0, 0},
                {{25, 12, -9}, 3000, {0, 2048, 0}, 4096, 4096, 0, 0, 0},
                {{20, 5, 27}, 100, {0, 2048, 0}, 8192, 24000, 0, 0, 0},
                {{25, 12, -9}, 3000, {0, -1024, 0}, 4096, 16000, 0, 0, 0},
            },
        };
        SubWaypoint route3[128] = {
            {{0, 10, 0}, 320, 26000, 1, 0},
            {{-15, 4, -15}, 320, 26000, 2, 0},
            {{15, 4, -20}, 320, 26000, 3, 0},
            {{15, 12, -4}, 320, 26000, 4, 0},
            {{-15, 4, 8}, 320, 26000, 5, 0},
            {{0, 12, 20}, 320, 26000, 6, 0},
            {{20, 4, 14}, 320, 26000, 7, 0},
            {{0, 10, 0}, 320, 26000, 0, 0},
            {{0, 10, 0}, 320, 26000, 9, 0},
            {{0, 6, 20}, 320, 26000, 10, 0},
            {{20, 4, 14}, 320, 26000, 11, 0},
            {{-15, 8, 8}, 320, 26000, 12, 0},
            {{-15, 6, -15}, 320, 26000, 13, 0},
            {{15, 8, -4}, 320, 26000, 14, 0},
            {{15, 12, -20}, 320, 26000, 15, 0},
            {{2, 9, 0}, 320, 26000, 8, 0},
            {{-14, 6, 14}, 320, 26000, 17, 0},
            {{14, 9, 4}, 320, 26000, 18, 0},
            {{14, 7, -14}, 320, 26000, 19, 0},
            {{-14, 9, -14}, 320, 26000, 20, 0},
            {{14, 9, -5}, 320, 26000, 21, 0},
            {{-14, 6, 5}, 320, 26000, 22, 0},
            {{14, 8, 14}, 320, 26000, 23, 0},
            {{-14, 7, 14}, 320, 26000, 24, 0},
            {{14, 5, 14}, 320, 26000, 16, 0},
            {{-10, 8, 10}, 320, 26000, 26, 0},
            {{10, 10, 14}, 320, 26000, 27, 0},
            {{18, 9, 8}, 320, 26000, 28, 0},
            {{0, 10, 0}, 320, 26000, 29, 0},
            {{16, 8, -14}, 320, 26000, 30, 0},
            {{14, 9, -15}, 320, 26000, 31, 0},
            {{-14, 6, 12}, 320, 26000, 32, 0},
            {{0, 10, 15}, 320, 26000, 25, 0},
            {{14, 5, 14}, 320, 26000, 25, 0},
            {{14, 5, 14}, 320, 26000, 35, 0},
            {{14, 8, 14}, 320, 26000, 36, 0},
            {{-14, 6, 14}, 320, 26000, 37, 0},
            {{-14, 5, 5}, 320, 26000, 38, 0},
            {{-14, 10, -14}, 320, 26000, 39, 0},
            {{14, 4, -14}, 320, 26000, 40, 0},
            {{14, 10, 4}, 320, 26000, 41, 0},
            {{14, 10, -5}, 320, 26000, 42, 0},
            {{-10, 5, 10}, 320, 26000, 34, 0},
        };
        func_0069A39A(sizeof(map3), (int)D_00980DB8, (int)map3);
        func_0069A39A(sizeof(mission3), (int)D_00981DC0, (int)&mission3);
        func_0069A39A(sizeof(route3), (int)D_009825C0, (int)route3);
    }
    {
        char map4[0x1001];
        memcpy(map4, D_009766D0, sizeof(map4));
        SubStage settings4 = {
            36000, 8, 0, 400, 0, 624, 25600, 0, 576, 23776, 0,
            {{0, 8, -13}, 16384, {0, 0, 0}, 12288, 1, 1},
            {
                {{6, 12, 30}, 4100, {0, 1024, 0}, 0, 8192, 1, 2, 26},
                {{-3, 11, 26}, 3100, {0, 512, 0}, 0, 9830, 1, 3, 40},
                {{-8, 13, -16}, 2100, {0, 1024, 0}, 0, 8192, 1, 0, 2},
                {{-22, 13, -27}, 1900, {0, 1024, 0}, 0, 8192, 1, 0, 4},
                {{0, 10, -15}, 2400, {0, -1024, 0}, 0, 8192, 1, 0, 6},
                {{19, 12, -5}, 2600, {0, -1024, 0}, 0, 9830, 1, 0, 8},
                {{0, 8, 7}, 1800, {0, -1024, 0}, 0, 12288, 1, 0, 12},
                {{30, 13, 6}, 1900, {0, 0, 0}, 0, 6144, 1, 0, 21},
                {{20, 13, -26}, 2049, {0, -512, 0}, 0, 8192, 1, 0, 0},
                {{29, 12, 23}, 2049, {0, -1024, 0}, 0, 8192, 1, 0, 41},
                {{-20, 10, 9}, 2049, {0, 0, 0}, 4096, 8192, 1, 3, 45},
                {{0, 9, 19}, 3073, {0, 1024, 0}, 4096, 12288, 1, 0, 16},
            },
        };
        SubWaypoint route4[128] = {
            {{-6, 15, -23}, 128, 9830, 1, 0},
            {{-6, 12, -17}, 128, 6144, 2, 0},
            {{22, 15, -15}, 128, 8192, 3, 0},
            {{22, 12, -25}, 128, 6144, 0, 0},
            {{7, 14, -26}, 128, 9830, 5, 0},
            {{4, 12, -15}, 128, 9830, 6, 0},
            {{-25, 9, -16}, 128, 8192, 7, 0},
            {{-26, 13, -25}, 128, 9830, 4, 0},
            {{-4, 14, -5}, 128, 12288, 9, 0},
            {{-4, 8, -14}, 128, 9830, 10, 0},
            {{18, 9, -14}, 128, 9830, 11, 0},
            {{13, 15, -5}, 128, 6144, 8, 0},
            {{-16, 8, 7}, 192, 9830, 13, 0},
            {{16, 8, -21}, 192, 12288, 14, 0},
            {{-16, 8, -21}, 192, 9830, 15, 0},
            {{16, 8, 7}, 192, 12288, 12, 0},
            {{16, 9, 19}, 192, 12288, 17, 0},
            {{-16, 9, -9}, 192, 14000, 18, 0},
            {{16, 9, -9}, 192, 12288, 19, 0},
            {{-16, 9, 19}, 192, 14000, 16, 0},
            {{30, 13, 9}, 128, 6144, 21, 0},
            {{18, 14, 9}, 128, 6144, 22, 0},
            {{11, 13, 9}, 128, 14000, 23, 0},
            {{-3, 13, 9}, 128, 6144, 24, 0},
            {{-3, 13, 3}, 128, 8192, 25, 0},
            {{29, 13, 3}, 128, 6144, 20, 0},
            {{11, 15, 29}, 128, 12288, 27, 0},
            {{18, 14, 22}, 128, 12288, 28, 0},
            {{16, 15, 17}, 128, 9830, 29, 0},
            {{12, 16, 12}, 128, 9830, 30, 0},
            {{15, 15, 8}, 128, 9830, 31, 0},
            {{14, 16, 5}, 128, 9830, 32, 0},
            {{13, 14, 0}, 128, 9830, 33, 0},
            {{8, 13, -4}, 128, 12288, 34, 0},
            {{-5, 12, -5}, 128, 14000, 35, 0},
            {{-7, 10, 0}, 128, 12288, 36, 0},
            {{-3, 12, 11}, 128, 9830, 37, 0},
            {{-5, 13, 16}, 128, 16000, 38, 0},
            {{-3, 12, 22}, 128, 16000, 39, 0},
            {{-3, 11, 26}, 128, 12288, 40, 0},
            {{6, 13, 28}, 128, 12288, 26, 0},
            {{12, 11, 21}, 128, 8192, 42, 0},
            {{0, 10, 22}, 128, 9830, 43, 0},
            {{0, 10, 16}, 128, 8192, 44, 0},
            {{15, 11, 17}, 128, 9830, 41, 0},
            {{-19, 12, 13}, 128, 8192, 46, 0},
            {{-22, 12, 21}, 128, 6144, 47, 0},
            {{-17, 13, 23}, 128, 2457, 48, 0},
            {{-20, 14, 25}, 128, 2457, 49, 0},
            {{-22, 14, 26}, 128, 2457, 50, 0},
            {{-21, 15, 29}, 128, 2457, 51, 0},
            {{-18, 12, 29}, 128, 2457, 52, 0},
            {{-4, 12, 29}, 128, 4096, 53, 0},
            {{-1, 15, 19}, 128, 8192, 54, 0},
            {{-7, 15, -2}, 128, 9830, 55, 0},
            {{-17, 15, -2}, 128, 8192, 56, 0},
            {{-16, 14, 7}, 128, 9830, 45, 0},
        };
        func_0069A39A(sizeof(map4), (int)D_0097E5B0, (int)map4);
        func_0069A39A(sizeof(settings4), (int)D_0097F5B8, (int)&settings4);
        func_0069A39A(sizeof(route4), (int)D_0097FDB8, (int)route4);
    }
    {
        char map5[0x1001];
        memcpy(map5, D_009776D4, sizeof(map5));
        SubStage stage5 = {
            36000, 8, 0, 300, 1, 1024, 34816, 0, 1024, 34816, 0,
            {{0, 8, -12}, 16384, {0, 0, 0}, 17408, 0, 1},
            {
                {{-28, 12, 0}, 5000, {0, 2048, 0}, 8192, 16384, 1, 2, 12},
                {{-10, 14, 8}, 2100, {0, 1024, 0}, 8192, 20480, 1, 0, 0},
                {{12, 14, 10}, 2100, {0, 2048, 0}, 8192, 20480, 1, 0, 1},
                {{10, 12, -8}, 2100, {0, -1024, 0}, 12288, 20480, 1, 0, 3},
                {{-14, 14, -10}, 2100, {0, 0, 0}, 12288, 20480, 1, 0, 4},
                {{15, 8, -12}, 2305, {0, 0, 0}, 12288, 24576, 1, 0, 8},
                {{-15, 8, 18}, 2305, {0, 2048, 0}, 12288, 24576, 1, 0, 11},
                {{-18, 8, -8}, 2305, {0, 1024, 0}, 12288, 24576, 1, 0, 9},
                {{-28, 12, 8}, 3400, {0, 2048, 0}, 8192, 16384, 1, 3, 12},
                {{-28, 14, 30}, 3400, {0, 2048, 0}, 0, 6144, 1, 3, 39},
                {{-20, 10, 10}, 4096, {0, 0, 0}, 4096, 8192, 0, 0, 45},
                {{0, 9, 20}, 4096, {0, 1024, 0}, 4096, 12288, 0, 0, 16},
            },
        };
        SubWaypoint routes5[128] = {
            {{0, 14, 10}, 128, 24576, 1, 0},
            {{14, 14, 3}, 128, 20480, 2, 0},
            {{14, 14, -3}, 128, 20480, 3, 0},
            {{0, 14, -10}, 128, 24576, 4, 0},
            {{-14, 14, -3}, 128, 20480, 5, 0},
            {{-14, 14, 3}, 128, 20480, 0, 0},
            {{0, 10, 9}, 128, 24576, 11, 0},
            {{11, 8, 4}, 128, 20480, 6, 0},
            {{11, 8, -4}, 128, 24576, 7, 0},
            {{0, 10, -9}, 128, 24576, 8, 0},
            {{-11, 8, -4}, 128, 20480, 9, 0},
            {{-11, 8, 4}, 128, 24576, 10, 0},
            {{-28, 15, -29}, 128, 8192, 13, 0},
            {{-6, 15, -28}, 128, 8192, 14, 0},
            {{-6, 15, -26}, 64, 6144, 15, 0},
            {{24, 15, -25}, 128, 8192, 16, 0},
            {{27, 11, -23}, 128, 9830, 17, 0},
            {{27, 11, -20}, 128, 6144, 18, 0},
            {{27, 13, -17}, 128, 8192, 19, 0},
            {{24, 14, -17}, 128, 8192, 20, 0},
            {{0, 15, -17}, 128, 24576, 21, 0},
            {{-10, 15, -10}, 128, 20480, 22, 0},
            {{-17, 15, -9}, 128, 14000, 23, 0},
            {{-19, 15, -7}, 128, 16384, 24, 0},
            {{-28, 15, -8}, 128, 12288, 25, 0},
            {{-28, 15, -20}, 128, 8192, 26, 0},
            {{-17, 9, -21}, 128, 6144, 27, 0},
            {{-10, 10, -22}, 128, 9830, 28, 0},
            {{-9, 11, -24}, 128, 9830, 29, 0},
            {{0, 12, -24}, 128, 14000, 30, 0},
            {{25, 12, -24}, 128, 16384, 31, 0},
            {{27, 11, -22}, 128, 6144, 32, 0},
            {{26, 11, -19}, 128, 6144, 33, 0},
            {{22, 13, -17}, 128, 8192, 34, 0},
            {{0, 14, -17}, 128, 24576, 35, 0},
            {{-9, 15, -11}, 128, 16384, 36, 0},
            {{-17, 15, -9}, 128, 14000, 37, 0},
            {{-19, 15, -7}, 128, 12288, 38, 0},
            {{-28, 15, -8}, 128, 9830, 12, 0},
            {{-26, 14, 28}, 128, 8192, 40, 0},
            {{-25, 14, 24}, 128, 6144, 41, 0},
            {{-24, 14, 21}, 128, 12288, 42, 0},
            {{-24, 13, 19}, 128, 8192, 43, 0},
            {{-25, 13, 15}, 128, 9830, 44, 0},
            {{-25, 14, 13}, 128, 6144, 45, 0},
            {{-26, 14, 10}, 128, 12288, 46, 0},
            {{-26, 14, 7}, 128, 6144, 47, 0},
            {{-25, 15, -7}, 128, 16384, 48, 0},
            {{-18, 15, -7}, 128, 12288, 49, 0},
            {{-14, 12, 10}, 128, 24576, 50, 0},
            {{-2, 11, 18}, 128, 24576, 51, 0},
            {{5, 12, 21}, 128, 20480, 52, 0},
            {{10, 13, 21}, 128, 12288, 53, 0},
            {{10, 15, 28}, 128, 12288, 54, 0},
            {{7, 12, 29}, 128, 9830, 55, 0},
            {{-13, 15, 28}, 128, 8192, 56, 0},
            {{-21, 15, 28}, 128, 12288, 39, 0},
        };
        func_0069A39A(sizeof(map5), (int)D_0097BDA8, (int)map5);
        func_0069A39A(sizeof(stage5), (int)D_0097CDB0, (int)&stage5);
        func_0069A39A(sizeof(routes5), (int)D_0097D5B0, (int)routes5);
    }
    {
        int speeds[19] = {
            -32, -16, -12, -9, -6, -4, -3, -2, -1, 0,
            1, 2, 3, 4, 6, 9, 12, 16, 32,
        };
        s16 pitchGain[33] = {
            -64, -60, -56, -52, -48, -44, -40, -36, -32, -28, -24,
            -20, -16, -12, -8, -4, 0, 4, 8, 12, 16, 20,
            24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64,
        };
        s16 yawSpeed[33] = {
            -128, -120, -112, -104, -96, -88, -80, -72, -64, -56, -48,
            -40, -32, -24, -16, -8, 0, 8, 16, 24, 32, 40,
            48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128,
        };
        s16 rollTurn[33] = {
            -32, -30, -28, -26, -24, -22, -20, -18, -16, -14, -12,
            -10, -8, -6, -4, -2, 0, 2, 4, 6, 8, 10,
            12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        };
        s16 bankAngles[33] = {
            -128, -120, -112, -104, -96, -88, -80, -72, -64, -56, -48,
            -40, -32, -24, -16, -8, 0, 8, 16, 24, 32, 40,
            48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128,
        };
        SubView views[5] = {
            {{-341, 0, 0}, 256, 128, 1, 0, 16, 4, 512, 512, 16},
            {{-170, 0, 0}, 128, 144, 1, 0, 16, 4, 512, 512, 16},
            {{-910, 0, 0}, 128, 80, 0, 1, 16, 4, 512, 512, 16},
            {{-113, 0, 0}, 0, 144, 0, 0, 64, 48, 512, 512, 16},
            {{-967, 0, 0}, 2048, 128, 0, 1, 16, 4, 4096, 512, 16},
        };
        SubPlayer player = {
            {0, 11, -28},
            16384,
            {0, 0, 0},
            {4096, 0, 0},
            {0, 4096, 0},
            {0, 0, 4096},
            {0, 0, 0},
            {0, 0, 0},
            {-341, 0, 0},
            {0, 0, 0},
            {0, 0, 0},
            {-682, 0, 0},
            {0, 0, 0},
            0,
            0,
            256,
            {0, 0, 0},
            {0, 0, 0},
            0,
            1,
            0,
            0,
            9,
            0,
            1,
            0,
            0,
            0,
            0,
        };
        func_0069A39A(sizeof(speeds), (int)&D_00978770[0], (int)speeds);
        func_0069A39A(sizeof(pitchGain), (int)D_009787C0, (int)pitchGain);
        func_0069A39A(sizeof(yawSpeed), (int)D_00978808, (int)yawSpeed);
        func_0069A39A(sizeof(rollTurn), (int)D_00978850, (int)rollTurn);
        func_0069A39A(sizeof(bankAngles), (int)D_00978898, (int)bankAngles);
        func_0069A39A(sizeof(views), (int)&D_009788E0[0].f00, (int)views);
        func_0069A39A(sizeof(player), (int)&D_009789F8, (int)&player);
    }
    {
        u32 wakeColors[20] = {
            0x7FC0C0C0, 0x7F606060, 0x7F606060, 0x7F202020,
            0x7F808000, 0x7F404000, 0x7F404000, 0x7F202000,
            0x7F0000FF, 0x7F000080, 0x7F000080, 0x7F000020,
            0x7FFF0000, 0x7F800000, 0x7F800000, 0x7F200000,
            0x7F00A000, 0x7F005000, 0x7F005000, 0x7F002800,
        };
        u32 burstColors[6] = {
            0x7FC0C0C0, 0x7F606000, 0x7F404000, 0x7F202000, 0x7F101000, 0x7F000000,
        };
        D_00EB9088 = 0;
        D_00978BA0 = 16;
        D_00978BA4 = 4;
        D_00978BA8 = 16;
        func_0069A39A(sizeof(wakeColors), (int)D_00978B38, (int)wakeColors);
        func_0069A39A(sizeof(burstColors), (int)D_00978B88, (int)wakeColors);
    }
}
#pragma function(memcpy)

/* @draft 0x00782B91 ff7 func_00782B91 */
void func_00782B91(S_00774122_8 *arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    func_0065FE40((int)D_00E65920);
    func_0065FE70((int)D_00E65920, (int)D_00E65930, (int)local_10e);
    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
    if (D_00E65500) {
        if (local_8i[0] <= D_00E65938) {
            while (local_8i[0] < D_00E65938) {
                func_0065FE40((int)D_00E65920);
                func_0065FE70((int)D_00E65920, (int)D_00E65930, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00E65500 = 1;
            *(int *)&D_00E65910 = 0;
            D_00E65914 = 0;
        } else {
            D_00E65910 = local_8i[0] - D_00E65938;
            D_00E65500 = 0;
            arg0->f40 += 1.0;
        }
        D_00E65D88 = 0;
    } else if (local_8i[0] <= D_00E65938) {
        while (local_8i[0] < D_00E65938) {
            func_0065FE40((int)D_00E65920);
            func_0065FE70((int)D_00E65920, (int)D_00E65930, (int)local_10e);
            local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        }
        D_00E65500 = 1;
        *(int *)&D_00E65910 = 0;
        D_00E65914 = 0;
    } else if (!D_00E65D88) {
        D_00E65910 = local_8i[0] - D_00E65938;
        D_00E65500 = 0;
        D_00E65D88 = 1;
        arg0->f40 += 1.0;
    } else {
        D_00E65500 = 1;
        D_00E65D88 = 0;
        *(int *)&D_00E65910 = 0;
        D_00E65914 = 0;
    }
}

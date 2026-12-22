#include "game.h"

/* @draft 0x00401500 ff7 func_00401500 */
void func_00401500(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    func_0065FE40((int)D_00991B58);
    func_0065FE70((int)D_00991B58, (int)D_00991B70, (int)local_10e);
    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
    if (!D_00991B98) {
        if (local_8i[0] <= D_00991B50) {
            while (local_8i[0] < D_00991B50) {
                func_0065FE40((int)D_00991B58);
                func_0065FE70((int)D_00991B58, (int)D_00991B70, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00991B98 = 0;
            *(int *)&D_00991BA0 = 0;
            D_00991BA4 = 0;
        } else {
            D_00991BA0 = local_8i[0] - D_00991B50;
            D_00991B98 = 1;
        }
    } else {
        while (D_00991B50 - D_00991BA0 > local_8i[0]) {
            func_0065FE40((int)D_00991B58);
            func_0065FE70((int)D_00991B58, (int)D_00991B70, (int)local_10e);
            local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        }
        D_00991B98 = 0;
        *(int *)&D_00991BA0 = 0;
        D_00991BA4 = 0;
    }
}

/* @draft 0x0040164E ff7 func_0040164E */
void func_0040164E(S_0040AA70_m8 *arg0)
{
    func_006648F0(D_007B01C0);
    switch (func_00404D80()) {
    case 0:
        D_009909E0 = 320;
        D_009909E4 = 240;
        D_00991B88 = 0;
        D_00991B84 = 0;
        D_00991B60 = 1;
        D_00991B8C = 32;
        break;
    case 1:
        D_009909E0 = 320;
        D_009909E4 = 240;
        D_00991B88 = 160;
        D_00991B84 = 120;
        D_00991B60 = 1;
        D_00991B8C = 32;
        break;
    case 2:
        D_009909E0 = 640;
        D_009909E4 = 480;
        D_00991B88 = 0;
        D_00991B84 = 0;
        D_00991B60 = 2;
        D_00991B8C = 64;
    }
    D_00991B78 = D_00991B88;
    D_00991B7A = D_00991B84;
    D_00991B68 = D_009909E0 / 2 + D_00991B88;
    D_00991B6A = D_00991B84;
    D_00991B6C = 160;
    D_00991B7C = D_00991B6C;
    D_00991B6E = 240;
    D_00991B7E = D_00991B6E;
    D_00991B80 = 32;
    func_00401810();
    D_00991B90 = 0;
    D_00991B94 = 0;
    D_00991B50 = arg0->f30 / D_007B01B8;
    func_00661426(1);
    func_0066011A(0, 1, 0, arg0);
    D_009909E8 = 0;
    func_006648F0("Exitting FRAME_INITIALIZE SWIRL\n");
}

/* @draft 0x00401810 ff7 func_00401810 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00401810(void)
{
    u8 local_10i[4];
    S_00401810_mC *local_Cd;
    int local_8e;
    int local_4i;

    D_009909B8 = (S_00401810_mC *)D_009909F8;
    memset(D_009909F8, 0, 0x1158);
    D_009909F0 = D_009909E0 / 2 + D_00991B60 * 25;
    D_009909EC = D_009909E4 / 2 + D_00991B60 * 25;
    D_009909B8->f1134 = 0x1040;
    D_009909B8->f1138 = 0x1040;
    D_009909B8->f113C = 0x1000;
    D_009909B8->f1148 = 4;
    D_009909B8->f114C = 0;
    D_009909B8->f1154 = 128;
    for (local_8e = 0; local_8e < 9; local_8e++) {
        for (local_4i = 0; local_4i < 11; local_4i++) {
            *(s16 *)((char *)D_009909B8 + local_4i * 72 + local_8e * 8 + 0xc88) = local_4i * D_00991B8C - D_009909F0;
            *(s16 *)((char *)D_009909B8 + local_4i * 72 + local_8e * 8 + 0xc8a) = local_8e * D_00991B8C - D_009909EC;
            *(s16 *)((char *)D_009909B8 + local_4i * 72 + local_8e * 8 + 0xc8c) = 0;
        }
    }
    local_Cd = D_009909B8;
    for (local_8e = 0; local_8e < 8; local_8e++) {
        for (local_4i = 0; local_4i < 10; local_4i++) {
            *(int *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 4) = *(int *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 4) & 0xffffff | 0x9000000;
            *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) = 44;
            if (1) {
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) = *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) | 2;
                local_10i[3] = *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11);
            } else {
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) = *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) & ~0x2;
                local_10i[3] = *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11);
            }
            if (0) {
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) = *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) | 1;
                local_10i[2] = *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11);
            } else {
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) = *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11) & ~0x1;
                local_10i[2] = *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 11);
            }
            *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 8) = 128;
            *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 9) = 128;
            *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 10) = 128;
            if (local_4i < 5) {
                if (local_4i != 5) {
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 16) = local_4i * D_00991B80;
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 17) = local_8e * D_00991B80;
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 24) = local_4i * D_00991B80 + D_00991B80 + (-1);
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 25) = local_8e * D_00991B80;
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 32) = local_4i * D_00991B80;
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 33) = local_8e * D_00991B80 + D_00991B80 + (-1);
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 40) = local_4i * D_00991B80 + D_00991B80 + (-1);
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 41) = local_8e * D_00991B80 + D_00991B80 + (-1);
                } else {
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 16) = local_4i * D_00991B80;
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 17) = local_8e * D_00991B80;
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 24) = local_4i * D_00991B80 + D_00991B80 + (-2);
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 25) = local_8e * D_00991B80;
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 32) = local_4i * D_00991B80;
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 33) = local_8e * D_00991B80 + D_00991B80 + (-1);
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 40) = local_4i * D_00991B80 + D_00991B80 + (-2);
                    *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 41) = local_8e * D_00991B80 + D_00991B80 + (-1);
                }
            } else if (local_4i != 5) {
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 16) = (local_4i - 5) * D_00991B80;
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 17) = local_8e * D_00991B80;
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 24) = (local_4i - 5) * D_00991B80 + D_00991B80 + (-1);
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 25) = local_8e * D_00991B80;
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 32) = (local_4i - 5) * D_00991B80;
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 33) = local_8e * D_00991B80 + D_00991B80 + (-1);
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 40) = (local_4i - 5) * D_00991B80 + D_00991B80 + (-1);
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 41) = local_8e * D_00991B80 + D_00991B80 + (-1);
            } else {
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 16) = (local_4i - 5) * D_00991B80 + 1;
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 17) = local_8e * D_00991B80;
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 24) = (local_4i - 5) * D_00991B80 + D_00991B80 + (-1);
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 25) = local_8e * D_00991B80;
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 32) = (local_4i - 5) * D_00991B80 + 1;
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 33) = local_8e * D_00991B80 + D_00991B80 + (-1);
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 40) = (local_4i - 5) * D_00991B80 + D_00991B80 + (-1);
                *(u8 *)((char *)local_Cd + local_4i * 320 + local_8e * 40 + 41) = local_8e * D_00991B80 + D_00991B80 + (-1);
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0040213B ff7 func_0040213B */
void func_0040213B(void)
{
    func_006648F0("Entering FRAME_QUIT SWIRL\n");
    if (D_007B01A8 >= 0) {
        func_0041A014(D_007B01A8);
        D_007B01A8 = -1;
    }
    if (D_007B01AC >= 0) {
        func_0041A014(D_007B01AC);
        D_007B01AC = -1;
    }
    if (D_007B01B0 >= 0) {
        func_0041A014(D_007B01B0);
        D_007B01B0 = -1;
    }
    if (D_007B01B4 >= 0) {
        func_0041A014(D_007B01B4);
        D_007B01B4 = -1;
    }
    D_00CB108C = 2;
    func_006648F0("Exitting FRAME_QUIT SWIRL\n");
}

/* @draft 0x004021E9 ff7 func_004021E9 */
void func_004021E9(S_0040AA70_m8 *arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    func_0065FE40((int)D_00991B70);
    func_00666863(arg0);
    func_00666880(arg0);
    func_00665164(arg0);
    func_0066689D(arg0);
    if (!D_00991B90) {
        func_004023F8(arg0);
    }
    func_0041A0F1();
    if (func_00660990(0, arg0)) {
        if (D_00991B90 == 3) {
            func_006648F0("Swirl sound_effect1\n");
            func_00407F67(43);
            func_006648F0("End of Swirl sound_effect1\n");
        }
        if (D_00991B98) {
            func_0066BE22(0);
        } else {
            func_0066BE22(1);
        }
        func_004026D4(arg0, D_00991B94);
        if (D_00991B98) {
            func_00401500((int)arg0);
            D_00991B98 = 0;
            func_0066BE22(1);
            arg0->f40 += 1.0;
            func_0065FE40((int)D_00991B70);
            func_004026D4(arg0, D_00991B94);
        }
        if (!D_00991B94) {
            func_0041A105(0);
        }
        func_00660965(1, arg0);
        func_006668B4(arg0);
        func_00665191(arg0);
        func_0041A105(1);
        D_00991B90++;
        if (D_00991B90 == 3) {
            D_00991B94 = 1;
        }
        func_006609BB(arg0);
    }
    if (D_009909E8) {
        local_8e = 0;
        local_Cd = 0;
        local_10i = 0;
        local_4i = 0x3f800000;
        func_0066014A(D_00991B88, D_00991B84, D_009909E0, D_009909E4, arg0);
        func_0066022C((int)&local_10i, arg0);
        func_0066011A(1, 1, 1, arg0);
    }
}

/* @draft 0x004023F8 ff7 func_004023F8 */
void func_004023F8(S_0040AA70_m8 *arg0)
{
    S_004A9F41_m10 *local_4i;

    local_4i = func_0041A03C(arg0);
    if (local_4i) {
        local_4i->f00 = 0;
        local_4i->fC8 = 1;
        local_4i->fCC = 12;
        local_4i->fD0 = 0;
        local_4i->fDC = D_00991B78;
        local_4i->fE0 = D_00991B7A;
        local_4i->fE4 = D_00991B7C;
        local_4i->fE8 = D_00991B7E;
        local_4i->f10C = D_00991B60;
        local_4i->f110 = D_00991B60;
        D_007B01A8 = local_4i->f114;
    }
    local_4i = func_0041A03C(arg0);
    if (local_4i) {
        local_4i->f00 = 0;
        local_4i->fC8 = 0;
        local_4i->fCC = 12;
        local_4i->fD0 = 4;
        local_4i->fDC = D_00991B78;
        local_4i->fE0 = D_00991B7A;
        local_4i->fE4 = D_00991B7C;
        local_4i->fE8 = D_00991B7E;
        local_4i->f10C = D_00991B60;
        local_4i->f110 = D_00991B60;
        D_007B01B0 = local_4i->f114;
    }
    local_4i = func_0041A03C(arg0);
    if (local_4i) {
        local_4i->f00 = 0;
        local_4i->fC8 = 1;
        local_4i->fCC = 12;
        local_4i->fD0 = 0;
        local_4i->fDC = D_00991B68;
        local_4i->fE0 = D_00991B6A;
        local_4i->fE4 = D_00991B6C;
        local_4i->fE8 = D_00991B6E;
        local_4i->f10C = D_00991B60;
        local_4i->f110 = D_00991B60;
        D_007B01AC = local_4i->f114;
    }
    local_4i = func_0041A03C(arg0);
    if (local_4i) {
        local_4i->f00 = 0;
        local_4i->fC8 = 0;
        local_4i->fCC = 12;
        local_4i->fD0 = 4;
        local_4i->fDC = D_00991B68;
        local_4i->fE0 = D_00991B6A;
        local_4i->fE4 = D_00991B6C;
        local_4i->fE8 = D_00991B6E;
        local_4i->f10C = D_00991B60;
        local_4i->f110 = D_00991B60;
        D_007B01B4 = local_4i->f114;
    }
}

/* @draft 0x004026D4 ff7 func_004026D4 */
void func_004026D4(S_0040AA70_m8 *arg0, int arg1)
{
    int local_8Ck;
    int local_88i[16];
    float local_48g;
    float local_44h;
    float local_40f;
    float local_3C;
    float local_38f;
    int unused_34o;
    int local_30e[2];
    int local_28b;
    int local_24c;
    int local_20p;
    int local_1Cc;
    int local_18a;
    u8 local_14n[4];
    S_004026D4_m10 *local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_10o = (S_004026D4_m10 *)D_009909B8;
    if (arg1) {
        D_009909B8->f114C++;
    }
    if (D_009909B8->f114C > 46) {
        if (D_009909B8->f1154 >= 0) {
            D_009909B8->f1154 -= 4;
        } else {
            D_009909B8->f1154 = 0;
        }
        local_14n[3] = *(u8 *)((char *)local_10o + 11);
        local_14n[0] = D_009909B8->f1154;
        local_14n[1] = D_009909B8->f1154;
        local_14n[2] = D_009909B8->f1154;
        for (local_Ck = 0; local_Ck < 8; local_Ck++) {
            for (local_8i = 0; local_8i < 10; local_8i++) {
                *(int *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 8) = *(int *)local_14n;
            }
        }
        if (D_009909B8->f114C > 78) {
            local_28b = (int)func_00408EE6;
            local_20p = (int)func_00409026;
            local_24c = (int)func_00409007;
            local_18a = (int)func_00409D79;
            local_1Cc = (int)func_00409D31;
            func_006667B2((int)local_30e, arg0);
            D_009909E8 = 1;
        }
    }
    func_0066239E((P_00B3F1F0 *)((int)D_009909B8 + 0x112c), (S_00663133_8 *)D_009909C0);
    func_00662E50((S_005D2B8F_C *)D_009909C0, (P_00A97BB4 *)((int)D_009909B8 + 0x1134));
    if (arg1) {
        local_4i = D_009909B8->f1148;
        D_009909B8->f1130 -= (int)((float)D_009909B8->f114C * 0.75 + 5.0);
        D_009909B8->f1148 += (s16)(int)((float)D_009909B8->f114C * 0.1 + 8.0);
        D_009909B8->f1134 += local_4i;
        D_009909B8->f1138 += local_4i;
    }
    for (local_Ck = 0; local_Ck < 9; local_Ck++) {
        for (local_8i = 0; local_8i < 11; local_8i++) {
            func_00660F25((S_00663133_8 *)D_009909C0, (S_00660F25_C *)(int)local_88i);
            local_48g = (float)*(s16 *)((char *)D_009909B8 + local_8i * 72 + local_Ck * 8 + 0xc88);
            local_44h = (float)*(s16 *)((char *)D_009909B8 + local_8i * 72 + local_Ck * 8 + 0xc8a);
            local_40f = (float)*(s16 *)((char *)D_009909B8 + local_8i * 72 + local_Ck * 8 + 0xc8c);
            func_0066C9EE((int)local_88i, (int)&local_48g, (int)&local_3C);
            *(s16 *)((char *)D_009909B8 + local_8i * 36 + local_Ck * 4 + 0xfa0) = (s16)(int)local_3C + D_009909F0 + D_00991B88;
            *(s16 *)((char *)D_009909B8 + local_8i * 36 + local_Ck * 4 + 0xfa2) = (s16)(int)local_38f + D_009909EC + D_00991B84;
        }
    }
    local_8Ck = 0x100000;
    func_0066BF0E(local_8Ck, func_0041A0C1(D_007B01A8));
    func_0066BF0E(local_8Ck, func_0041A0C1(D_007B01AC));
    for (local_Ck = 0; local_Ck < 8; local_Ck++) {
        for (local_8i = 0; local_8i < 10; local_8i++) {
            *(s16 *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 12) = *(s16 *)((char *)D_009909B8 + local_8i * 36 + local_Ck * 4 + 0xfa0);
            *(s16 *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 14) = *(s16 *)((char *)D_009909B8 + local_8i * 36 + local_Ck * 4 + 0xfa2);
            *(s16 *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 20) = *(s16 *)((char *)D_009909B8 + (local_8i + 1) * 36 + local_Ck * 4 + 0xfa0);
            *(s16 *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 22) = *(s16 *)((char *)D_009909B8 + (local_8i + 1) * 36 + local_Ck * 4 + 0xfa2);
            *(s16 *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 28) = *(s16 *)((char *)D_009909B8 + local_8i * 36 + local_Ck * 4 + 0xfa4);
            *(s16 *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 30) = *(s16 *)((char *)D_009909B8 + local_8i * 36 + local_Ck * 4 + 0xfa6);
            *(s16 *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 36) = *(s16 *)((char *)D_009909B8 + (local_8i + 1) * 36 + local_Ck * 4 + 0xfa4);
            *(s16 *)((char *)local_10o + local_8i * 320 + local_Ck * 40 + 38) = *(s16 *)((char *)D_009909B8 + (local_8i + 1) * 36 + local_Ck * 4 + 0xfa6);
            if (func_0066BE2F()) {
                if (arg1) {
                    if (local_8i < 5) {
                        func_00402D92((S_00402D92_8 *)(local_8i * 320 + 4 + (int)local_10o + local_Ck * 40), func_0041A0C1(D_007B01A8));
                    } else {
                        func_00402D92((S_00402D92_8 *)(local_8i * 320 + 4 + (int)local_10o + local_Ck * 40), func_0041A0C1(D_007B01AC));
                    }
                } else if (local_8i < 5) {
                    func_00402D92((S_00402D92_8 *)(local_8i * 320 + 4 + (int)local_10o + local_Ck * 40), func_0041A0C1(D_007B01B0));
                } else {
                    func_00402D92((S_00402D92_8 *)(local_8i * 320 + 4 + (int)local_10o + local_Ck * 40), func_0041A0C1(D_007B01B4));
                }
            }
        }
    }
}

/* @draft 0x00402D92 ff7 func_00402D92 */
void func_00402D92(S_00402D92_8 *arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_20i;
    int local_1Cg[4];
    S_00428FFC_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_4i = 64;
    func_00666EF2(arg0->f16, arg0->f0E, arg1, (S_00666EF2_14 *)(int)local_1Cg);
    local_20i = local_Cf;
    func_00666E54(arg0->f04, arg0->f05, arg0->f06, local_4i, (S_00666E54_18 *)(int)&local_8f);
    func_006694A7(local_8f, (float)arg0->f08, (float)arg0->f0A, (float)arg0->f10, (float)arg0->f12, (float)arg0->f18, (float)arg0->f1A, (float)arg0->f20, (float)arg0->f22, arg0->f0C, arg0->f0D, arg0->f14, arg0->f15, arg0->f1C, arg0->f1D, arg0->f24, arg0->f25, (int)local_20i, 0, 0x3f800000, arg1);
}

/* @draft 0x00402EDD ff7 func_00402EDD */
void func_00402EDD(void)
{
}

/* @draft 0x00402EE2 ff7 func_00402EE2 */
void func_00402EE2(void)
{
}

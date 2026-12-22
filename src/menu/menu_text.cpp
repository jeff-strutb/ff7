#include "game.h"

/* @draft 0x006C3DE0 ff7 func_006C3DE0 */
void func_006C3DE0(u8 *arg0, s8 *arg1)
{
    int local_4i;

    local_4i = 0;
    while (arg1[local_4i]) {
        arg0[local_4i] = *(u8 *)((char *)arg1 + local_4i) - 32;
        local_4i++;
    }
    arg0[local_4i] = 255;
}

/* @draft 0x006C3E25 ff7 func_006C3E25 */
void func_006C3E25(void)
{
    *(Block300 *)((char *)D_00DB2B6C + 4) = *(Block300 *)((char *)D_00999C94 + 4);
}

/* @draft 0x006C3E3F ff7 func_006C3E3F */
void func_006C3E3F(void)
{
    *(Block300 *)((char *)D_00999C94 + 4) = *(Block300 *)((char *)D_00DB2B6C + 4);
    *(Block300 *)D_00DB2970 = *(Block300 *)((char *)D_00DB2B6C + 4);
}

/* @draft 0x006C3E6A ff7 func_006C3E6A */
int func_006C3E6A(int arg0)
{
    P_00999DCC *local_Cb;
    S_0070E8D0_m14 *local_8;
    int local_4i;

    switch (arg0) {
    case 1:
        for (local_4i = 0; local_4i < func_0041F6D6(); local_4i++) {
            local_8 = func_0041F565();
            if (local_8 && local_8->f04 & 0x80) {
                return local_8->f00;
            }
        }
        break;
    case 2:
        local_Cb = func_0041F748();
        if (func_0041AAE4((int)D_00800000)) {
            return 235;
        }
        if (func_0041AAE4(0x1000000)) {
            return 237;
        }
        if (local_Cb) {
            if (local_Cb->f08) {
                return 227;
            }
            if (local_Cb->f0C) {
                return 228;
            }
            if (local_Cb->f10) {
                return 229;
            }
            if (local_Cb->f14) {
                return 230;
            }
            if (local_Cb->f1C) {
                return 236;
            }
            if (local_Cb->f24) {
                return 238;
            }
            if (local_Cb->f28) {
                return 239;
            }
            if (local_Cb->f2C) {
                return 240;
            }
            if (local_Cb->f30) {
                return 241;
            }
            if (local_Cb->f34) {
                return 242;
            }
            if (local_Cb->f38) {
                return 243;
            }
            if (local_Cb->f3C) {
                return 244;
            }
        }
    }
    return 0;
}

/* @draft 0x006C3FEB ff7 func_006C3FEB */
void func_006C3FEB(void)
{
    func_006EAEF0((S_006EAEF0_8 *)&D_00DB2938, 0, 0, 2, 14, 0, 0, 2, 14, 0, 0, 0, 1, 0, 0);
    D_00DB2C9C = 0;
    D_00DB2CA0 = 0;
    func_006C3E25();
}

/* @draft 0x006C4032 ff7 func_006C4032 */
void func_006C4032(int *arg0)
{
    int local_5Cl;
    int local_58j;
    int local_54g;
    int local_50h;
    int local_4Ch;
    int local_48f;
    int local_44c;
    int local_40e;
    int local_3Ce;
    int local_38b[7];
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    s16 local_8i[2];
    s16 local_4i[2];

    local_1Cc = 50;
    local_14n = 50;
    if (D_00DB28F4 != 1) {
        for (local_Ck = 0; local_Ck < 2; local_Ck++) {
            func_006DDEE0((P_00DC5CF8 *)((int)D_0090CC78 + local_Ck * 8), 0.2f);
        }
        func_006EBCC3(200, 75, D_0090C6C2, 4, 0x3dcccccd);
        func_006EBCC3(400, 75, D_0090C6F4, 4, 0x3dcccccd);
        for (local_44c = 0; local_44c < 14; local_44c++) {
            func_006EBCC3(local_1Cc, local_44c * 24 + 124, (char *)((local_44c + 3) * 50 + (int)"0RESS"), 3, 0x3dcccccd);
        }
        for (local_40e = 0; local_40e < 2; local_40e++) {
            for (local_48f = 0; local_48f < 14; local_48f++) {
                local_18a = 0;
                while (*(int *)((char *)D_0090CB00 + local_40e * 168 + local_48f * 12 + 8) >> local_18a) {
                    local_18a++;
                }
                func_006C3DE0((u8 *)(int)local_38b, (s8 *)D_0090C728[*(int *)((char *)D_00DB2B6C + local_40e * 100 + local_18a * 4)]);
                if (local_40e == D_00DB2938 && (local_48f == D_00DB293C && D_00DB2C9C)) {
                    local_10o = func_006EB662((char *)(int)local_38b);
                    local_8i[0] = *(int *)((char *)D_0090CB00 + local_40e * 168 + local_48f * 12) - 4;
                    local_8i[1] = local_48f * 24 + 122;
                    local_4i[0] = local_10o + 6;
                    local_4i[1] = 26;
                    func_006ED2FB((S_006ED2FB_8 *)(int)local_8i, 0x3dcccccd);
                }
                func_006EBCC3(*(int *)((char *)D_0090CB00 + local_40e * 168 + local_48f * 12), local_48f * 24 + 124, (char *)(int)local_38b, 7, 0x3dcccccd);
            }
        }
        func_006E1578(D_00DB2938 * 200 + 155, D_00DB293C * 24 + 129, 0);
        switch (D_00DB2C9C) {
        case 0:
            if (D_00DB2CA0 & 0x80) {
                func_006EBCC3(26, 13, "0RESS", 7, 0x3dcccccd);
            } else {
                func_006EBCC3(26, 13, "0RESS", 7, 0x3dcccccd);
            }
            break;
        case 1:
        case 2:
            func_006EBCC3(26, 13, ".OW", 7, 0x3dcccccd);
        }
    } else {
        for (local_Ck = 0; local_Ck < 2; local_Ck++) {
            func_006E3FDD((P_00DC5CF8 *)((int)D_0090CC88 + local_Ck * 8), 0.2f);
        }
        func_006F0CEA(100, 38, D_0090C6C2, 4, 0x3dcccccd);
        func_006F0CEA(200, 38, D_0090C6F4, 4, 0x3dcccccd);
        for (local_50h = 0; local_50h < 14; local_50h++) {
            func_006F0CEA(local_1Cc >> 1, local_50h * 12 + 58, (char *)((local_50h + 3) * 50 + (int)"0RESS"), 3, 0x3dcccccd);
        }
        for (local_4Ch = 0; local_4Ch < 2; local_4Ch++) {
            for (local_54g = 0; local_54g < 14; local_54g++) {
                local_18a = 0;
                while (*(int *)((char *)D_0090CB00 + local_4Ch * 168 + local_54g * 12 + 8) >> local_18a) {
                    local_18a++;
                }
                func_006C3DE0((u8 *)(int)local_38b, (s8 *)D_0090C728[*(int *)((char *)D_00DB2B6C + local_4Ch * 100 + local_18a * 4)]);
                if (local_4Ch == D_00DB2938 && (local_54g == D_00DB293C && D_00DB2C9C)) {
                    local_10o = func_006F0718((char *)(int)local_38b);
                    local_8i[0] = (*(int *)((char *)D_0090CB00 + local_4Ch * 168 + local_54g * 12) >> 1) - 2;
                    local_8i[1] = local_54g * 12 + 57;
                    local_4i[0] = local_10o + 3;
                    local_4i[1] = 13;
                    func_006F23D3((S_006F23D3_8 *)(int)local_8i, 0x3dcccccd);
                }
                func_006F0CEA(*(int *)((char *)D_0090CB00 + local_4Ch * 168 + local_54g * 12) >> 1, local_54g * 12 + 58, (char *)(int)local_38b, 7, 0x3dcccccd);
            }
        }
        func_006E6F3D(D_00DB2938 * 100 + 77, D_00DB293C * 12 + 61, 0);
        switch (D_00DB2C9C) {
        case 0:
            if (D_00DB2CA0 & 0x80) {
                func_006F0CEA(13, 7, "0RESS", 7, 0x3dcccccd);
            } else {
                func_006F0CEA(13, 7, "0RESS", 7, 0x3dcccccd);
            }
            break;
        case 1:
        case 2:
            func_006F0CEA(13, 7, ".OW", 7, 0x3dcccccd);
        }
    }
    switch (D_00DB2C9C) {
    case 0:
        func_006EAF72((S_006EAF72_8 *)&D_00DB2938);
        if (func_0041AAE4(32)) {
            func_0073B9CA(1);
            D_00DB2C9C = D_00DB2938 ? 2 : 1;
            func_0041F5E8();
            func_0041A18E(0);
        } else {
            if (func_0041AAE4(32)) {
                func_0073B9CA(1);
                D_00DB2C9C = D_00DB2938 ? 2 : 1;
                func_0041F5E8();
                func_0041A18E(0);
            } else {
                if (func_0041AAE4(64)) {
                    if (1) {
                        *arg0 = 1;
                        func_0073B9CA(4);
                        func_006C3E3F();
                        func_0041A18E(0);
                    } else {
                        func_0073B9CA(3);
                    }
                }
            }
        }
        break;
    case 1:
    case 2:
        local_3Ce = func_006C3E6A(D_00DB2C9C);
        if (local_3Ce) {
            local_18a = 0;
            while (*(int *)((char *)D_0090CB00 + D_00DB2938 * 168 + D_00DB293C * 12 + 8) >> local_18a) {
                local_18a++;
            }
            local_18a--;
            for (local_5Cl = 0; local_5Cl < 14; local_5Cl++) {
                local_58j = 0;
                while (*(int *)((char *)D_0090CB00 + local_5Cl * 12 + 8) >> local_58j) {
                    local_58j++;
                }
                local_58j--;
                if (*(int *)((char *)D_00DB2B6C + local_58j * 4 + 4) == local_3Ce) {
                    *(int *)((char *)D_00DB2B6C + local_58j * 4 + 4) = *(int *)((char *)D_00DB2B6C + D_00DB2938 * 100 + local_18a * 4 + 4);
                }
                local_58j = 0;
                while (D_0090CBB0[local_5Cl].f00 >> local_58j) {
                    local_58j++;
                }
                local_58j--;
                if (D_00DB2BD4[local_58j] == local_3Ce) {
                    D_00DB2BD4[local_58j] = *(int *)((char *)D_00DB2B6C + D_00DB2938 * 100 + local_18a * 4 + 4);
                }
            }
            *(int *)((char *)D_00DB2B6C + D_00DB2938 * 100 + local_18a * 4 + 4) = local_3Ce;
            func_0041F5E8();
            func_0041A18E(0);
            D_00DB2C9C = 0;
            D_00DB2CA8 = 1;
            func_0073B9CA(2);
            D_00DB2CA0 = 0;
        }
    }
    D_00DB2CA0++;
}

/* @draft 0x006C480B ff7 func_006C480B */
void func_006C480B(void)
{
    *(Block300 *)((char *)D_00999C94 + 4) = *(Block300 *)D_00DB2970;
}

/* @draft 0x006C4825 ff7 func_006C4825 */
void func_006C4825(void)
{
    u8 local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    local_8a = D_00DB23FA >> 2 & 3;
    sprintf((int)D_00DC8AD0, (int)"%sff7input.cfg", (int)D_00991D48);
    local_4i = func_0067DB47(3, (S_00428FFC_mC *)D_00DC8AD0);
    if (local_4i) {
        func_0067DC95(1, (int)&local_8a, (S_0067DC95_10 *)local_4i);
        func_0067DC95(300, (int)&D_00999C94[0].f04, (S_0067DC95_10 *)local_4i);
        func_0067D601(local_4i);
    }
}

/* @draft 0x006C48AC ff7 func_006C48AC */
void func_006C48AC(void)
{
    u8 local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    sprintf((int)D_00DC8AD0, (int)"%sff7input.cfg", (int)D_00991D48);
    local_4i = func_0067DB47(0, (S_00428FFC_mC *)D_00DC8AD0);
    if (local_4i) {
        func_0067DB71(1, (int)&local_8a, (S_0067DB71_10 *)local_4i);
        if (local_8a == 1) {
            func_0067DB71(300, (int)&D_00999C94[0].f04, (S_0067DB71_10 *)local_4i);
            D_00DB2CA4 = 1;
        } else {
            func_0041A8DD();
        }
        func_0067D601(local_4i);
    } else {
        func_0041A8DD();
    }
    *(Block300 *)D_00DB2970 = *(Block300 *)((char *)D_00999C94 + 4);
}

/* @draft 0x006C495B ff7 func_006C495B */
void func_006C495B(void)
{
    D_00DB23FA &= 0xfff3;
    D_00DB23FA |= D_00DB2CA4 * 4;
}

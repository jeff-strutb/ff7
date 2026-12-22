#include "game.h"

/* @draft 0x006669D0 ff7 func_006669D0 */
void func_006669D0(int arg0)
{
    D_00D80CC0 = arg0;
}

/* @draft 0x006669DD ff7 func_006669DD */
void func_006669DD(int arg0)
{
    D_00D80CC4 = arg0;
}

/* @draft 0x006669EA ff7 func_006669EA */
void func_006669EA(int arg0)
{
    D_009029B8 = arg0;
}

/* @draft 0x006669F7 ff7 func_006669F7 */
void func_006669F7(float arg0, float arg1)
{
    D_00D80CC0 = 1;
    D_00D80CC4 = *(int *)&arg0;
    D_009029B8 = *(int *)&arg1;
}

/* @draft 0x00666A17 ff7 func_00666A17 */
void func_00666A17(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
{
    D_00D80CC0 = 1;
    D_00D80CD4 = 1;
    D_00D80CC4 = arg0;
    D_009029B8 = arg1;
    D_00D80CC8 = arg2;
    D_009029BC = arg3;
    D_00D80CCC = arg4;
    D_009029C0 = arg5;
    D_00D80CD0 = arg6;
    D_009029C4 = arg7;
}

/* @draft 0x00666A75 ff7 func_00666A75 */
S_005BA91C_m1C *func_00666A75(int arg0)
{
    S_005BA91C_m1C *local_4i;

    switch (arg0) {
    case 0:
        local_4i = (S_005BA91C_m1C *)&D_00D80B70;
        break;
    case 1:
        local_4i = (S_005BA91C_m1C *)&D_00D80B80;
        break;
    case 2:
        local_4i = (S_005BA91C_m1C *)&D_00D80B50;
        break;
    case 3:
        local_4i = (S_005BA91C_m1C *)&D_00D80B60;
    }
    return local_4i;
}

/* @draft 0x00666ACA ff7 func_00666ACA */
void func_00666ACA(int arg0, int arg1)
{
    switch (arg0) {
    case 0:
        *(Block16 *)arg1 = *(Block16 *)&D_00D80C78;
        break;
    case 1:
        *(Block16 *)arg1 = *(Block16 *)D_00D80C68;
        break;
    case 2:
        *(Block16 *)arg1 = *(Block16 *)D_00D80C98;
        break;
    case 3:
        *(Block16 *)arg1 = *(Block16 *)D_00D80C88;
        break;
    default:
        *(Block16 *)arg1 = *(Block16 *)&D_00D80C78;
    }
}

/* @draft 0x00666BBB ff7 func_00666BBB */
void func_00666BBB(int arg0, int arg1)
{
    switch (arg0) {
    case 0:
        *(Block16 *)&D_00D80C78 = *(Block16 *)arg1;
        break;
    case 1:
        *(Block16 *)D_00D80C68 = *(Block16 *)arg1;
        break;
    case 2:
        *(Block16 *)D_00D80C98 = *(Block16 *)arg1;
        break;
    case 3:
        *(Block16 *)D_00D80C88 = *(Block16 *)arg1;
        break;
    default:
        *(Block16 *)&D_00D80C78 = *(Block16 *)arg1;
    }
}

/* @draft 0x00666CAC ff7 func_00666CAC */
void func_00666CAC(int arg0)
{
    D_009029C8 = arg0;
}

/* @draft 0x00666CB9 ff7 func_00666CB9 */
void func_00666CB9(int arg0, int arg1, int arg2, int arg3)
{
    D_009029C8 = arg0;
    D_009029C9 = arg1;
    D_009029CA = arg2;
    D_009029CB = arg3;
}

/* @draft 0x00666CE0 ff7 func_00666CE0 */
void func_00666CE0(int arg0)
{
    D_009029CC = arg0;
}

/* @draft 0x00666CED ff7 func_00666CED */
void func_00666CED(int arg0)
{
    D_00D80CD8 = arg0;
}

/* @draft 0x00666CFA ff7 func_00666CFA */
void func_00666CFA(int arg0)
{
    D_00D80CDC = arg0;
}

/* @draft 0x00666D07 ff7 func_00666D07 */
S_00441CD3_m80 *func_00666D07(void)
{
    return (S_00441CD3_m80 *)D_00D7FB00;
}

/* @draft 0x00666D11 ff7 func_00666D11 */
void func_00666D11(void)
{
    func_006612A9(func_00660ACD(), (S_006612A9_C *)D_00D80BE0);
}

/* @draft 0x00666D29 ff7 func_00666D29 */
void func_00666D29(void)
{
    func_0067C95F((int)D_00D80BE0, (int)D_00D80B08);
}

/* @draft 0x00666D40 ff7 func_00666D40 */
void func_00666D40(void)
{
    func_006612A9(func_00660ACD(), (S_006612A9_C *)D_00D80BE0);
    func_0067C95F((int)D_00D80BE0, (int)D_00D80B08);
}

/* @draft 0x00666D6A ff7 func_00666D6A */
void func_00666D6A(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_4i;

    if (D_00D80CA8) {
        if (D_00D80CD8) {
            local_4i = (S_00428FFC_mC *)*(int *)((char *)D_00D80CA8 + 20);
        } else {
            local_4i = (S_00428FFC_mC *)*(int *)((char *)D_00D80CA8 + arg1 * 4);
        }
        if (local_4i) {
            switch (arg0) {
            case 9:
                *(int *)((char *)local_4i + 40) = (int)arg2;
                break;
            case 11:
                *(int *)((char *)local_4i + 44) = (int)arg2;
                break;
            case 13:
                local_4i->f30 = arg2;
                break;
            case 15:
                local_4i->f34 = arg2;
                break;
            case 25:
                *(int *)((char *)local_4i + 44) = (int)arg2;
                break;
            case 29:
                *(int *)((char *)local_4i + 44) = (int)arg2;
                break;
            case 31:
                *(int *)((char *)local_4i + 44) = (int)arg2;
            }
        }
    }
}

/* @draft 0x00666E54 ff7 func_00666E54 */
void func_00666E54(u8 arg0, u8 arg1, u8 arg2, int arg3, S_00666E54_18 *arg4)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = arg0;
    if (local_4i >= 128) {
        local_4i = 255;
    } else {
        local_4i *= 2;
    }
    local_8 = arg1;
    if (local_8 >= 128) {
        local_8 = 255;
    } else {
        local_8 *= 2;
    }
    local_Cb = arg2;
    if (local_Cb >= 128) {
        local_Cb = 255;
    } else {
        local_Cb *= 2;
    }
    arg4->f02 = local_4i;
    arg4->f01 = local_8;
    arg4->f00 = local_Cb;
    arg4->f03 = arg3;
}

/* WHAT IT DOES: works out where a texture page and a palette stand for a drawing list.
 * HOW: The kind of the page in f38 of the texture, 4 or 8 bits, says which bits of arg0 are the
 *      mode; the rest is the page. arg1 is split into column (times 16) and row. The row less fE0
 *      is the palette number, not below 0. When the list has no texture the palette number is
 *      written without having been set.
 * Entry: arg0 the page word, arg1 the palette word, arg2 the list or 0, arg3 the record to fill.
 * Exit: f00 and f04 the place of the palette, f08 the page, f0C the mode, f10 the palette number,
 *      0 without a list. */
/* @implements 0x00666EF2 ff7 func_00666EF2 */
void func_00666EF2(int arg0, int arg1, S_00428FFC_mC *arg2, S_00666EF2_14 *arg3)
{
    S_00428FFC_mC *local_10i;
    S_00428FFC_mC *local_Cd;
    int local_8e;
    int local_4i;

    if (arg2) {
        local_Cd = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)*(int *)((char *)arg2 + 12) + 20) + 132);
        if (local_Cd) {
            switch ((int)local_Cd->f38) {
            case 4:
                arg3->f0C = (arg0 & 0x60) >> 5;
                arg3->f08 = arg0 & ~0x60;
                break;
            case 8:
                arg3->f0C = (arg0 & 0x180) >> 7;
                arg3->f08 = arg0 & ~0x180;
            }
            local_4i = (arg1 & 0x3f) * 16;
            local_8e = arg1 >> 6;
            if (0) {
                /* left out by the compiler */
            }
            if (0) {
                /* left out by the compiler */
            }
            local_10i = (S_00428FFC_mC *)(local_8e - (int)local_Cd->fE0);
            if ((int)local_10i < 0) {
                local_10i = 0;
            }
            arg3->f00 = local_4i;
            arg3->f04 = local_8e;
        }
        arg3->f10 = local_10i;
    } else {
        arg3->f10 = 0;
    }
}

/* @draft 0x00666FCD ff7 func_00666FCD */
int func_00666FCD(P_00A9D7E0 *arg0)
{
    D_00D80C58 = (float)arg0->f00;
    D_00D80C5C = (float)arg0->f02;
    D_00D80C60 = (float)arg0->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C58, (int)&D_00D80C78);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C58, (int)D_00D80BC0);
    D_00D80BDC = (int)D_00D80BC8;
    return D_00D80BDC;
}

/* @draft 0x00667052 ff7 func_00667052 */
int func_00667052(S_00667052_8 *arg0)
{
    D_00D80C38 = (float)arg0->f00;
    D_00D80C3C = (float)arg0->f02;
    D_00D80C40 = (float)arg0->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C38, (int)D_00D80C68);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C38, (int)D_00D80BB0);
    D_00D80BDC = (int)D_00D80BB8;
    return D_00D80BDC;
}

/* @draft 0x006670D7 ff7 func_006670D7 */
int func_006670D7(S_006670D7_8 *arg0)
{
    D_00D80C28 = (float)arg0->f00;
    D_00D80C2C = (float)arg0->f02;
    D_00D80C30 = (float)arg0->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C28, (int)D_00D80C88);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C28, (int)D_00D80B90);
    D_00D80B04 = (int)D_00D80B98;
    return D_00D80B04;
}

/* @draft 0x0066715C ff7 func_0066715C */
int func_0066715C(P_00A9D7E0 *arg0, P_00A488B4 *arg1, P_00A488B4 *arg2)
{
    D_00D80C58 = (float)arg0->f00;
    D_00D80C5C = (float)arg0->f02;
    D_00D80C60 = (float)arg0->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C58, (int)&D_00D80C78);
    D_00D80C38 = (float)arg1->f00;
    D_00D80C3C = (float)arg1->f02;
    D_00D80C40 = (float)arg1->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C38, (int)D_00D80C68);
    D_00D80C48 = (float)arg2->f00;
    D_00D80C4C = (float)arg2->f02;
    D_00D80C50 = (float)arg2->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C48, (int)D_00D80C98);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C58, (int)D_00D80BC0);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C38, (int)D_00D80BB0);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C48, (int)D_00D80BA0);
    D_00D80BDC = (int)((D_00D80BC8 + D_00D80BB8 + D_00D80BA8) * 0.33333334f);
    return D_00D80BDC;
}

/* @draft 0x006672BF ff7 func_006672BF */
int func_006672BF(P_00A2AB88 *arg0, S_006672BF_C *arg1, S_006672BF_10 *arg2, S_006672BF_14 *arg3)
{
    D_00D80C58 = (float)arg0->f00;
    D_00D80C5C = (float)arg0->f02;
    D_00D80C60 = (float)arg0->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C58, (int)&D_00D80C78);
    D_00D80C38 = (float)arg1->f00;
    D_00D80C3C = (float)arg1->f02;
    D_00D80C40 = (float)arg1->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C38, (int)D_00D80C68);
    D_00D80C48 = (float)arg2->f00;
    D_00D80C4C = (float)arg2->f02;
    D_00D80C50 = (float)arg2->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C48, (int)D_00D80C98);
    D_00D80C28 = (float)arg3->f00;
    D_00D80C2C = (float)arg3->f02;
    D_00D80C30 = (float)arg3->f04;
    func_0066C8B0((int)D_00D80B08, (int)&D_00D80C28, (int)D_00D80C88);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C58, (int)D_00D80BC0);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C38, (int)D_00D80BB0);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C48, (int)D_00D80BA0);
    func_0066C9BD((int)D_00D80BE0, (int)&D_00D80C28, (int)D_00D80B90);
    D_00D80BDC = (int)((D_00D80BC8 + D_00D80BB8 + D_00D80BA8 + D_00D80B98) * 0.25);
    return D_00D80BDC;
}

/* @draft 0x0066748E ff7 func_0066748E */
void func_0066748E(P_00A9D7E0 *arg0)
{
    D_00D80BCC = arg0;
}

/* @draft 0x0066749B ff7 func_0066749B */
void func_0066749B(P_00A9D7E0 *arg0, P_00A488B4 *arg1, P_00A488B4 *arg2)
{
    D_00D80BCC = arg0;
    D_00D80BD0 = arg1;
    D_00D80BD4 = arg2;
}

/* @draft 0x006674BA ff7 func_006674BA */
void func_006674BA(void)
{
    func_00666FCD(D_00D80BCC);
}

/* @draft 0x006674CD ff7 func_006674CD */
void func_006674CD(void)
{
    func_0066715C(D_00D80BCC, D_00D80BD0, D_00D80BD4);
}

/* @draft 0x006674EE ff7 func_006674EE */
void func_006674EE(S_006670D7_8 *arg0)
{
    D_00D80BD8 = arg0;
}

/* @draft 0x006674FB ff7 func_006674FB */
void func_006674FB(void)
{
    func_006670D7(D_00D80BD8);
}

/* @draft 0x0066750E ff7 func_0066750E */
void func_0066750E(int *arg0)
{
    *arg0 = 0;
}

/* @draft 0x0066751C ff7 func_0066751C */
void func_0066751C(int *arg0)
{
    *arg0 = D_00D80BDC >> 2;
}

/* @draft 0x0066752E ff7 func_0066752E */
void func_0066752E(int *arg0)
{
    *arg0 = D_00D80BDC >> 2;
}

/* @draft 0x00667540 ff7 func_00667540 */
void func_00667540(int *arg0)
{
    *arg0 = 1;
}

/* @draft 0x0066754E ff7 func_0066754E */
void func_0066754E(int arg0)
{
    D_00D80C20 = arg0;
}

/* @draft 0x0066755B ff7 func_0066755B */
void func_0066755B(S_0066755B_8 *arg0)
{
    D_00D80B48 = arg0->f00;
    D_00D80B49 = arg0->f01;
    D_00D80B4A = arg0->f02;
}

/* @draft 0x00667582 ff7 func_00667582 */
void func_00667582(S_00667582_8 *arg0)
{
    arg0->f00 = D_00D80B48;
    arg0->f01 = D_00D80B49;
    arg0->f02 = D_00D80B4A;
}

/* @draft 0x006675A9 ff7 func_006675A9 */
void func_006675A9(void)
{
    func_0066BCF7((S_0066BCF7_8 *)&D_00D80B48, D_00D80C20, (P_00A76A28 *)&D_00D80B48);
}

/* @draft 0x006675C6 ff7 func_006675C6 */
void func_006675C6(void)
{
    func_0066189E((P_009E5084 *)D_00D80BCC, (P_00A21A58 *)&D_00D80CB0);
}

/* @draft 0x006675DE ff7 func_006675DE */
void func_006675DE(S_006675DE_8 *arg0)
{
    arg0->f00 = D_00D80CB0;
    arg0->f04 = D_00D80CB4;
    arg0->f08 = D_00D80CB8;
}

/* @draft 0x00667605 ff7 func_00667605 */
int func_00667605(P_00A9D7E0 *arg0, int arg1, int *arg2)
{
    int local_4i;

    local_4i = func_00666FCD(arg0) >> 2;
    *arg2 = 0;
    return local_4i;
}

/* @draft 0x0066762B ff7 func_0066762B */
int func_0066762B(S_00667052_8 *arg0, int arg1, int *arg2)
{
    int local_4i;

    local_4i = func_00667052(arg0) >> 2;
    *arg2 = 0;
    return local_4i;
}

/* @draft 0x00667651 ff7 func_00667651 */
int func_00667651(P_00A9D7E0 *arg0, P_00A488B4 *arg1, P_00A488B4 *arg2, int arg3, int *arg4)
{
    int local_4i;

    local_4i = func_0066715C(arg0, arg1, arg2) >> 2;
    *arg4 = 0;
    return local_4i;
}

/* @draft 0x0066767F ff7 func_0066767F */
P_00824EA0 *func_0066767F(P_00A2AB88 *arg0, S_006672BF_C *arg1, S_006672BF_10 *arg2, S_006672BF_14 *arg3, int arg4, int *arg5)
{
    P_00824EA0 *local_4i;

    local_4i = (P_00824EA0 *)(func_006672BF(arg0, arg1, arg2, arg3) >> 2);
    *arg5 = 0;
    return local_4i;
}

/* @draft 0x006676B1 ff7 func_006676B1 */
void func_006676B1(float arg0, float arg1, float arg2, int *arg3)
{
    if (arg2 > 0.0f) {
        *arg3 = (int)arg0 & 0xffff | (int)arg1 << 16;
    } else {
        *arg3 = 0;
    }
}

/* @draft 0x006676F5 ff7 func_006676F5 */
int func_006676F5(P_00A9D7E0 *arg0, P_00A488B4 *arg1, P_00A488B4 *arg2, int *arg3, int *arg4, int *arg5, int arg6, int *arg7)
{
    int local_4i;

    local_4i = func_0066715C(arg0, arg1, arg2) >> 2;
    func_0067B097((S_0067B097_8 *)&D_00D80C78, (S_0067B097_C *)&D_00D80B70);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B70, D_00D80B74, D_00D80B7C, (int)arg3);
    func_0067B097((S_0067B097_8 *)D_00D80C68, (S_0067B097_C *)&D_00D80B80);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B80, D_00D80B84, D_00D80B8C, (int)arg4);
    func_0067B097((S_0067B097_8 *)D_00D80C98, (S_0067B097_C *)&D_00D80B50);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B50, D_00D80B54, D_00D80B5C, (int)arg5);
    *arg7 = 0;
    return local_4i;
}

/* @draft 0x006677B9 ff7 func_006677B9 */
int func_006677B9(P_00A2AB88 *arg0, S_006672BF_C *arg1, S_006672BF_10 *arg2, S_006672BF_14 *arg3, int *arg4, int *arg5, int *arg6, int *arg7, int arg8, int *arg9)
{
    int local_4i;

    local_4i = func_006672BF(arg0, arg1, arg2, arg3) >> 2;
    func_0067B097((S_0067B097_8 *)&D_00D80C78, (S_0067B097_C *)&D_00D80B70);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B70, D_00D80B74, D_00D80B7C, (int)arg4);
    func_0067B097((S_0067B097_8 *)D_00D80C68, (S_0067B097_C *)&D_00D80B80);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B80, D_00D80B84, D_00D80B8C, (int)arg5);
    func_0067B097((S_0067B097_8 *)D_00D80C98, (S_0067B097_C *)&D_00D80B50);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B50, D_00D80B54, D_00D80B5C, (int)arg6);
    func_0067B097((S_0067B097_8 *)D_00D80C88, (S_0067B097_C *)&D_00D80B60);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B60, D_00D80B64, D_00D80B6C, (int)arg7);
    *arg9 = 0;
    return local_4i;
}

/* @draft 0x006678B3 ff7 func_006678B3 */
P_00824EA0 *func_006678B3(P_00A9D7E0 *arg0, P_00A488B4 *arg1, P_00A488B4 *arg2, int arg3, int *arg4)
{
    P_00824EA0 *local_4i;

    local_4i = (P_00824EA0 *)(func_0066715C(arg0, arg1, arg2) >> 2);
    *arg4 = 0;
    return local_4i;
}

/* @draft 0x006678E1 ff7 func_006678E1 */
int func_006678E1(P_00A9D7E0 *arg0, P_00A488B4 *arg1, P_00A488B4 *arg2, int *arg3, int *arg4, int *arg5, int arg6, int *arg7)
{
    int local_4i;

    local_4i = func_0066715C(arg0, arg1, arg2) >> 2;
    func_0067B097((S_0067B097_8 *)&D_00D80C78, (S_0067B097_C *)&D_00D80B70);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B70, D_00D80B74, D_00D80B7C, (int)arg3);
    func_0067B097((S_0067B097_8 *)D_00D80C68, (S_0067B097_C *)&D_00D80B80);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B80, D_00D80B84, D_00D80B8C, (int)arg4);
    func_0067B097((S_0067B097_8 *)D_00D80C98, (S_0067B097_C *)&D_00D80B50);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B50, D_00D80B54, D_00D80B5C, (int)arg5);
    *arg7 = 0;
    return local_4i;
}

/* @draft 0x006679A5 ff7 func_006679A5 */
int func_006679A5(P_00A2AB88 *arg0, S_006672BF_C *arg1, S_006672BF_10 *arg2, S_006672BF_14 *arg3, int arg4, int *arg5)
{
    int local_4i;

    local_4i = func_006672BF(arg0, arg1, arg2, arg3) >> 2;
    *arg5 = 0;
    return local_4i;
}

/* @draft 0x006679D7 ff7 func_006679D7 */
int func_006679D7(P_00A2AB88 *arg0, S_006672BF_C *arg1, S_006672BF_10 *arg2, S_006672BF_14 *arg3, int *arg4, int *arg5, int *arg6, int *arg7, int arg8, int *arg9)
{
    int local_4i;

    local_4i = func_006672BF(arg0, arg1, arg2, arg3) >> 2;
    func_0067B097((S_0067B097_8 *)&D_00D80C78, (S_0067B097_C *)&D_00D80B70);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B70, D_00D80B74, D_00D80B7C, (int)arg4);
    func_0067B097((S_0067B097_8 *)D_00D80C68, (S_0067B097_C *)&D_00D80B80);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B80, D_00D80B84, D_00D80B8C, (int)arg5);
    func_0067B097((S_0067B097_8 *)D_00D80C98, (S_0067B097_C *)&D_00D80B50);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B50, D_00D80B54, D_00D80B5C, (int)arg6);
    func_0067B097((S_0067B097_8 *)D_00D80C88, (S_0067B097_C *)&D_00D80B60);
    ((int (*)(int, int, int, int))func_006676B1)(D_00D80B60, D_00D80B64, D_00D80B6C, (int)arg7);
    *arg9 = 0;
    return local_4i;
}

/* @draft 0x00667AD1 ff7 func_00667AD1 */
void func_00667AD1(int arg0, S_00667AD1_C *arg1, S_00667AD1_10 *arg2, S_00428FFC_mC *arg3)
{
    S_00667AD1_m10 *local_10i;
    float local_Cd;
    S_00667AD1_m8 *local_8e;
    float local_4i;

    if (arg1->f0C > 0.0 && (arg2->f0C > 0.0 && func_0066E115(1, arg3))) {
        local_4i = 1.0f / arg1->f0C;
        local_8e = (S_00667AD1_m8 *)arg3->f70;
        local_8e->f00 = arg1->f00 * local_4i;
        local_8e->f04 = arg1->f04 * local_4i;
        local_8e->f08 = arg1->f08 * local_4i;
        local_8e->f0C = *(int *)&local_4i;
        local_8e->f10 = arg0;
        local_Cd = 1.0f / arg2->f0C;
        local_10i = (S_00667AD1_m10 *)((int)arg3->f70 + 32);
        local_10i->f00 = arg2->f00 * local_Cd;
        local_10i->f04 = arg2->f04 * local_Cd;
        local_10i->f08 = arg2->f08 * local_Cd;
        local_10i->f0C = *(int *)&local_Cd;
        local_10i->f10 = arg0;
    }
}

/* @draft 0x00667BCC ff7 func_00667BCC */
void func_00667BCC(int arg0, float arg1, float arg2, float arg3, float arg4, int arg5, int arg6, S_00428FFC_mC *arg7)
{
    S_00667BCC_m8 *local_8a;
    S_00667BCC_m4 *local_4i;

    if (func_0066E115(1, arg7)) {
        local_4i = (S_00667BCC_m4 *)arg7->f70;
        local_4i->f00 = *(int *)&arg1;
        local_4i->f04 = *(int *)&arg2;
        local_4i->f08 = arg5;
        local_4i->f0C = arg6;
        local_4i->f10 = arg0;
        local_8a = (S_00667BCC_m8 *)((int)arg7->f70 + 32);
        local_8a->f00 = *(int *)&arg3;
        local_8a->f04 = *(int *)&arg4;
        local_8a->f08 = arg5;
        local_8a->f0C = arg6;
        local_8a->f10 = arg0;
    }
}

/* @draft 0x00667C55 ff7 func_00667C55 */
void func_00667C55(int arg0, int arg1, S_00667C55_10 *arg2, S_00667C55_14 *arg3, S_00428FFC_mC *arg4)
{
    S_00667C55_m10 *local_10i;
    float local_Cd;
    S_00667C55_m8 *local_8e;
    float local_4i;

    if (arg2->f0C > 0.0 && (arg3->f0C > 0.0 && func_0066E115(1, arg4))) {
        local_4i = 1.0f / arg2->f0C;
        local_8e = (S_00667C55_m8 *)arg4->f70;
        local_8e->f00 = arg2->f00 * local_4i;
        local_8e->f04 = arg2->f04 * local_4i;
        local_8e->f08 = arg2->f08 * local_4i;
        local_8e->f0C = *(int *)&local_4i;
        local_8e->f10 = arg0;
        local_Cd = 1.0f / arg3->f0C;
        local_10i = (S_00667C55_m10 *)((int)arg4->f70 + 32);
        local_10i->f00 = arg3->f00 * local_Cd;
        local_10i->f04 = arg3->f04 * local_Cd;
        local_10i->f08 = arg3->f08 * local_Cd;
        local_10i->f0C = *(int *)&local_Cd;
        local_10i->f10 = arg1;
    }
}

/* @draft 0x00667D50 ff7 func_00667D50 */
void func_00667D50(int arg0, int arg1, float arg2, float arg3, float arg4, float arg5, int arg6, int arg7, S_00428FFC_mC *arg8)
{
    S_00667D50_m8 *local_8a;
    S_00667D50_m4 *local_4i;

    if (func_0066E115(1, arg8)) {
        local_4i = (S_00667D50_m4 *)arg8->f70;
        local_4i->f00 = *(int *)&arg2;
        local_4i->f04 = *(int *)&arg3;
        local_4i->f08 = arg6;
        local_4i->f0C = arg7;
        local_4i->f10 = arg0;
        local_8a = (S_00667D50_m8 *)((int)arg8->f70 + 32);
        local_8a->f00 = *(int *)&arg4;
        local_8a->f04 = *(int *)&arg5;
        local_8a->f08 = arg6;
        local_8a->f0C = arg7;
        local_8a->f10 = arg1;
    }
}

/* @draft 0x00667DD9 ff7 func_00667DD9 */
void func_00667DD9(int arg0, int arg1, int arg2, S_00667DD9_14 *arg3, S_00667DD9_18 *arg4, S_00667DD9_1C *arg5, S_00428FFC_mC *arg6)
{
    S_00667DD9_m20 *local_20k;
    float local_1Cl;
    S_00667DD9_m18 *local_18g;
    float local_14e;
    S_00667DD9_m10 *local_10c;
    float local_Ch;
    S_00667DD9_m8 *local_8g;
    float local_4i;

    if (arg3->f0C > 0.0 && (arg4->f0C > 0.0 && (arg5->f0C > 0.0 && func_0066E115(2, arg6)))) {
        local_4i = 1.0f / arg3->f0C;
        local_8g = (S_00667DD9_m8 *)arg6->f70;
        local_8g->f00 = arg3->f00 * local_4i;
        local_8g->f04 = arg3->f04 * local_4i;
        local_8g->f08 = arg3->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_Ch = 1.0f / arg4->f0C;
        local_10c = (S_00667DD9_m10 *)((int)arg6->f70 + 32);
        local_10c->f00 = arg4->f00 * local_Ch;
        local_10c->f04 = arg4->f04 * local_Ch;
        local_10c->f08 = arg4->f08 * local_Ch;
        local_10c->f0C = *(int *)&local_Ch;
        local_10c->f10 = arg1;
        local_14e = 1.0f / arg4->f0C;
        local_18g = (S_00667DD9_m18 *)((int)arg6->f70 + 64);
        local_18g->f00 = arg4->f00 * local_14e;
        local_18g->f04 = arg4->f04 * local_14e;
        local_18g->f08 = arg4->f08 * local_14e;
        local_18g->f0C = *(int *)&local_14e;
        local_18g->f10 = arg1;
        local_1Cl = 1.0f / arg5->f0C;
        local_20k = (S_00667DD9_m20 *)((int)arg6->f70 + 96);
        local_20k->f00 = arg5->f00 * local_1Cl;
        local_20k->f04 = arg5->f04 * local_1Cl;
        local_20k->f08 = arg5->f08 * local_1Cl;
        local_20k->f0C = *(int *)&local_1Cl;
        local_20k->f10 = arg2;
    }
}

/* @draft 0x00667F9B ff7 func_00667F9B */
void func_00667F9B(int arg0, int arg1, int arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, int arg9, int arg10, S_00428FFC_mC *arg11)
{
    S_00667F9B_m10 *local_10i;
    S_00667F9B_mC *local_Cd;
    S_00667F9B_m8 *local_8e;
    S_00667F9B_m4 *local_4i;

    if (func_0066E115(2, arg11)) {
        local_4i = (S_00667F9B_m4 *)arg11->f70;
        local_4i->f00 = *(int *)&arg3;
        local_4i->f04 = *(int *)&arg4;
        local_4i->f08 = arg9;
        local_4i->f0C = arg10;
        local_4i->f10 = arg0;
        local_8e = (S_00667F9B_m8 *)((int)arg11->f70 + 32);
        local_8e->f00 = *(int *)&arg5;
        local_8e->f04 = *(int *)&arg6;
        local_8e->f08 = arg9;
        local_8e->f0C = arg10;
        local_8e->f10 = arg1;
        local_Cd = (S_00667F9B_mC *)((int)arg11->f70 + 64);
        local_Cd->f00 = *(int *)&arg5;
        local_Cd->f04 = *(int *)&arg6;
        local_Cd->f08 = arg9;
        local_Cd->f0C = arg10;
        local_Cd->f10 = arg1;
        local_10i = (S_00667F9B_m10 *)((int)arg11->f70 + 96);
        local_10i->f00 = *(int *)&arg7;
        local_10i->f04 = *(int *)&arg8;
        local_10i->f08 = arg9;
        local_10i->f0C = arg10;
        local_10i->f10 = arg2;
    }
}

/* @draft 0x00668098 ff7 func_00668098 */
void func_00668098(int arg0, S_00668098_C *arg1, S_00668098_10 *arg2, S_00668098_14 *arg3, S_00428FFC_mC *arg4)
{
    S_00668098_m18 *local_18;
    float local_14g;
    S_00668098_m10 *local_10e;
    float local_Cg;
    S_00668098_m8 *local_8g;
    float local_4i;

    if (arg1->f0C > 0.0 && (arg2->f0C > 0.0 && (arg3->f0C > 0.0 && func_0066DC3B(1, arg4)))) {
        local_4i = 1.0f / arg1->f0C;
        local_8g = (S_00668098_m8 *)arg4->f70;
        local_8g->f00 = arg1->f00 * local_4i;
        local_8g->f04 = arg1->f04 * local_4i;
        local_8g->f08 = arg1->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_Cg = 1.0f / arg2->f0C;
        local_10e = (S_00668098_m10 *)((int)arg4->f70 + 32);
        local_10e->f00 = arg2->f00 * local_Cg;
        local_10e->f04 = arg2->f04 * local_Cg;
        local_10e->f08 = arg2->f08 * local_Cg;
        local_10e->f0C = *(int *)&local_Cg;
        local_10e->f10 = arg0;
        local_14g = 1.0f / arg3->f0C;
        local_18 = (S_00668098_m18 *)((int)arg4->f70 + 64);
        local_18->f00 = arg3->f00 * local_14g;
        local_18->f04 = arg3->f04 * local_14g;
        local_18->f08 = arg3->f08 * local_14g;
        local_18->f0C = *(int *)&local_14g;
        local_18->f10 = arg0;
    }
}

/* @draft 0x00668202 ff7 func_00668202 */
void func_00668202(int arg0, S_00668202_C *arg1, S_00668202_10 *arg2, S_00668202_14 *arg3, S_00668202_18 *arg4, S_00428FFC_mC *arg5)
{
    S_00668202_m20 *local_20k;
    float local_1Cl;
    S_00668202_m18 *local_18g;
    float local_14e;
    S_00668202_m10 *local_10c;
    float local_Ch;
    S_00668202_m8 *local_8g;
    float local_4i;

    if (arg1->f0C > 0.0 && (arg2->f0C > 0.0 && (arg3->f0C > 0.0 && (arg4->f0C > 0.0 && func_0066DC3B(1, arg5))))) {
        local_4i = 1.0f / arg1->f0C;
        local_8g = (S_00668202_m8 *)arg5->f70;
        local_8g->f00 = arg1->f00 * local_4i;
        local_8g->f04 = arg1->f04 * local_4i;
        local_8g->f08 = arg1->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_Ch = 1.0f / arg2->f0C;
        local_10c = (S_00668202_m10 *)((int)arg5->f70 + 32);
        local_10c->f00 = arg2->f00 * local_Ch;
        local_10c->f04 = arg2->f04 * local_Ch;
        local_10c->f08 = arg2->f08 * local_Ch;
        local_10c->f0C = *(int *)&local_Ch;
        local_10c->f10 = arg0;
        local_14e = 1.0f / arg3->f0C;
        local_18g = (S_00668202_m18 *)((int)arg5->f70 + 64);
        local_18g->f00 = arg3->f00 * local_14e;
        local_18g->f04 = arg3->f04 * local_14e;
        local_18g->f08 = arg3->f08 * local_14e;
        local_18g->f0C = *(int *)&local_14e;
        local_18g->f10 = arg0;
        local_1Cl = 1.0f / arg4->f0C;
        local_20k = (S_00668202_m20 *)((int)arg5->f70 + 96);
        local_20k->f00 = arg4->f00 * local_1Cl;
        local_20k->f04 = arg4->f04 * local_1Cl;
        local_20k->f08 = arg4->f08 * local_1Cl;
        local_20k->f0C = *(int *)&local_1Cl;
        local_20k->f10 = arg0;
    }
}

/* @draft 0x006683DB ff7 func_006683DB */
void func_006683DB(int arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, int arg7, int arg8, S_00428FFC_mC *arg9)
{
    S_006683DB_mC *local_Cb;
    S_006683DB_m8 *local_8;
    S_006683DB_m4 *local_4i;

    if (func_0066DC3B(1, arg9)) {
        local_4i = (S_006683DB_m4 *)arg9->f70;
        local_4i->f00 = *(int *)&arg1;
        local_4i->f04 = *(int *)&arg2;
        local_4i->f08 = arg7;
        local_4i->f0C = arg8;
        local_4i->f10 = arg0;
        local_8 = (S_006683DB_m8 *)((int)arg9->f70 + 32);
        local_8->f00 = *(int *)&arg3;
        local_8->f04 = *(int *)&arg4;
        local_8->f08 = arg7;
        local_8->f0C = arg8;
        local_8->f10 = arg0;
        local_Cb = (S_006683DB_mC *)((int)arg9->f70 + 64);
        local_Cb->f00 = *(int *)&arg5;
        local_Cb->f04 = *(int *)&arg6;
        local_Cb->f08 = arg7;
        local_Cb->f0C = arg8;
        local_Cb->f10 = arg0;
    }
}

/* @draft 0x006684A0 ff7 func_006684A0 */
void func_006684A0(int arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, int arg9, int arg10, S_00428FFC_mC *arg11)
{
    S_006684A0_m10 *local_10i;
    S_006684A0_mC *local_Cd;
    S_006684A0_m8 *local_8e;
    S_006684A0_m4 *local_4i;

    if (func_0066DC3B(1, arg11)) {
        local_4i = (S_006684A0_m4 *)arg11->f70;
        local_4i->f00 = *(int *)&arg1;
        local_4i->f04 = *(int *)&arg2;
        local_4i->f08 = arg9;
        local_4i->f0C = arg10;
        local_4i->f10 = arg0;
        local_8e = (S_006684A0_m8 *)((int)arg11->f70 + 32);
        local_8e->f00 = *(int *)&arg3;
        local_8e->f04 = *(int *)&arg4;
        local_8e->f08 = arg9;
        local_8e->f0C = arg10;
        local_8e->f10 = arg0;
        local_Cd = (S_006684A0_mC *)((int)arg11->f70 + 64);
        local_Cd->f00 = *(int *)&arg5;
        local_Cd->f04 = *(int *)&arg6;
        local_Cd->f08 = arg9;
        local_Cd->f0C = arg10;
        local_Cd->f10 = arg0;
        local_10i = (S_006684A0_m10 *)((int)arg11->f70 + 96);
        local_10i->f00 = *(int *)&arg7;
        local_10i->f04 = *(int *)&arg8;
        local_10i->f08 = arg9;
        local_10i->f0C = arg10;
        local_10i->f10 = arg0;
    }
}

/* @draft 0x0066859D ff7 func_0066859D */
void func_0066859D(int arg0, int arg1, int arg2, S_0066859D_14 *arg3, S_0066859D_18 *arg4, S_0066859D_1C *arg5, S_00428FFC_mC *arg6)
{
    S_0066859D_m18 *local_18;
    float local_14g;
    S_0066859D_m10 *local_10e;
    float local_Cg;
    S_0066859D_m8 *local_8g;
    float local_4i;

    if (arg3->f0C > 0.0 && (arg4->f0C > 0.0 && (arg5->f0C > 0.0 && func_0066DC3B(1, arg6)))) {
        local_4i = 1.0f / arg3->f0C;
        local_8g = (S_0066859D_m8 *)arg6->f70;
        local_8g->f00 = arg3->f00 * local_4i;
        local_8g->f04 = arg3->f04 * local_4i;
        local_8g->f08 = arg3->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_Cg = 1.0f / arg4->f0C;
        local_10e = (S_0066859D_m10 *)((int)arg6->f70 + 32);
        local_10e->f00 = arg4->f00 * local_Cg;
        local_10e->f04 = arg4->f04 * local_Cg;
        local_10e->f08 = arg4->f08 * local_Cg;
        local_10e->f0C = *(int *)&local_Cg;
        local_10e->f10 = arg1;
        local_14g = 1.0f / arg5->f0C;
        local_18 = (S_0066859D_m18 *)((int)arg6->f70 + 64);
        local_18->f00 = arg5->f00 * local_14g;
        local_18->f04 = arg5->f04 * local_14g;
        local_18->f08 = arg5->f08 * local_14g;
        local_18->f0C = *(int *)&local_14g;
        local_18->f10 = arg2;
    }
}

/* @draft 0x00668707 ff7 func_00668707 */
void func_00668707(int arg0, int arg1, int arg2, int arg3, S_00668707_18 *arg4, S_00668707_1C *arg5, S_00668707_20 *arg6, S_00668707_24 *arg7, S_00428FFC_mC *arg8)
{
    S_00668707_m20 *local_20k;
    float local_1Cl;
    S_00668707_m18 *local_18g;
    float local_14e;
    S_00668707_m10 *local_10c;
    float local_Ch;
    S_00668707_m8 *local_8g;
    float local_4i;

    if (arg4->f0C > 0.0 && (arg5->f0C > 0.0 && (arg6->f0C > 0.0 && (arg7->f0C > 0.0 && func_0066DC3B(1, arg8))))) {
        local_4i = 1.0f / arg4->f0C;
        local_8g = (S_00668707_m8 *)arg8->f70;
        local_8g->f00 = arg4->f00 * local_4i;
        local_8g->f04 = arg4->f04 * local_4i;
        local_8g->f08 = arg4->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_Ch = 1.0f / arg5->f0C;
        local_10c = (S_00668707_m10 *)((int)arg8->f70 + 32);
        local_10c->f00 = arg5->f00 * local_Ch;
        local_10c->f04 = arg5->f04 * local_Ch;
        local_10c->f08 = arg5->f08 * local_Ch;
        local_10c->f0C = *(int *)&local_Ch;
        local_10c->f10 = arg1;
        local_14e = 1.0f / arg6->f0C;
        local_18g = (S_00668707_m18 *)((int)arg8->f70 + 64);
        local_18g->f00 = arg6->f00 * local_14e;
        local_18g->f04 = arg6->f04 * local_14e;
        local_18g->f08 = arg6->f08 * local_14e;
        local_18g->f0C = *(int *)&local_14e;
        local_18g->f10 = arg2;
        local_1Cl = 1.0f / arg7->f0C;
        local_20k = (S_00668707_m20 *)((int)arg8->f70 + 96);
        local_20k->f00 = arg7->f00 * local_1Cl;
        local_20k->f04 = arg7->f04 * local_1Cl;
        local_20k->f08 = arg7->f08 * local_1Cl;
        local_20k->f0C = *(int *)&local_1Cl;
        local_20k->f10 = arg3;
    }
}

/* @draft 0x006688E0 ff7 func_006688E0 */
void func_006688E0(int arg0, int arg1, int arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, int arg9, int arg10, S_00428FFC_mC *arg11)
{
    S_006688E0_mC *local_Cb;
    S_006688E0_m8 *local_8;
    S_006688E0_m4 *local_4i;

    if (func_0066DC3B(1, arg11)) {
        local_4i = (S_006688E0_m4 *)arg11->f70;
        local_4i->f00 = *(int *)&arg3;
        local_4i->f04 = *(int *)&arg4;
        local_4i->f08 = arg9;
        local_4i->f0C = arg10;
        local_4i->f10 = arg0;
        local_8 = (S_006688E0_m8 *)((int)arg11->f70 + 32);
        local_8->f00 = *(int *)&arg5;
        local_8->f04 = *(int *)&arg6;
        local_8->f08 = arg9;
        local_8->f0C = arg10;
        local_8->f10 = arg1;
        local_Cb = (S_006688E0_mC *)((int)arg11->f70 + 64);
        local_Cb->f00 = *(int *)&arg7;
        local_Cb->f04 = *(int *)&arg8;
        local_Cb->f08 = arg9;
        local_Cb->f0C = arg10;
        local_Cb->f10 = arg2;
    }
}

/* @draft 0x006689A5 ff7 func_006689A5 */
void func_006689A5(int arg0, int arg1, int arg2, int arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9, float arg10, float arg11, int arg12, int arg13, S_00428FFC_mC *arg14)
{
    S_006689A5_m10 *local_10i;
    S_006689A5_mC *local_Cd;
    S_006689A5_m8 *local_8e;
    S_006689A5_m4 *local_4i;

    if (func_0066DC3B(1, arg14)) {
        local_4i = (S_006689A5_m4 *)arg14->f70;
        local_4i->f00 = *(int *)&arg4;
        local_4i->f04 = *(int *)&arg5;
        local_4i->f08 = arg12;
        local_4i->f0C = arg13;
        local_4i->f10 = arg0;
        local_8e = (S_006689A5_m8 *)((int)arg14->f70 + 32);
        local_8e->f00 = *(int *)&arg6;
        local_8e->f04 = *(int *)&arg7;
        local_8e->f08 = arg12;
        local_8e->f0C = arg13;
        local_8e->f10 = arg1;
        local_Cd = (S_006689A5_mC *)((int)arg14->f70 + 64);
        local_Cd->f00 = *(int *)&arg8;
        local_Cd->f04 = *(int *)&arg9;
        local_Cd->f08 = arg12;
        local_Cd->f0C = arg13;
        local_Cd->f10 = arg2;
        local_10i = (S_006689A5_m10 *)((int)arg14->f70 + 96);
        local_10i->f00 = *(int *)&arg10;
        local_10i->f04 = *(int *)&arg11;
        local_10i->f08 = arg12;
        local_10i->f0C = arg13;
        local_10i->f10 = arg3;
    }
}

/* @draft 0x00668AA2 ff7 func_00668AA2 */
void func_00668AA2(int arg0, int arg1, int arg2, int arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9, float arg10, float arg11, int arg12, int arg13, int arg14, int arg15, int arg16, int arg17, int arg18, int arg19, S_00428FFC_mC *arg20)
{
    S_00668AA2_m10 *local_10i;
    S_00668AA2_mC *local_Cd;
    S_00668AA2_m8 *local_8e;
    S_00668AA2_m4 *local_4i;

    if (func_0066DC3B(1, arg20)) {
        local_4i = (S_00668AA2_m4 *)arg20->f70;
        local_4i->f00 = *(int *)&arg4;
        local_4i->f04 = *(int *)&arg5;
        local_4i->f08 = arg12;
        local_4i->f0C = arg13;
        local_4i->f10 = arg0;
        local_8e = (S_00668AA2_m8 *)((int)arg20->f70 + 32);
        local_8e->f00 = *(int *)&arg6;
        local_8e->f04 = *(int *)&arg7;
        local_8e->f08 = arg14;
        local_8e->f0C = arg15;
        local_8e->f10 = arg1;
        local_Cd = (S_00668AA2_mC *)((int)arg20->f70 + 64);
        local_Cd->f00 = *(int *)&arg8;
        local_Cd->f04 = *(int *)&arg9;
        local_Cd->f08 = arg16;
        local_Cd->f0C = arg17;
        local_Cd->f10 = arg2;
        local_10i = (S_00668AA2_m10 *)((int)arg20->f70 + 96);
        local_10i->f00 = *(int *)&arg10;
        local_10i->f04 = *(int *)&arg11;
        local_10i->f08 = arg18;
        local_10i->f0C = arg19;
        local_10i->f10 = arg3;
    }
}

/* @draft 0x00668B9F ff7 func_00668B9F */
void func_00668B9F(int arg0, S_00428FFC_mC *arg1)
{
    S_00668B9F_m1C *local_1Ck;
    S_00668B9F_m18 *local_18f;
    S_00668B9F_m14 *local_14d;
    float local_10c;
    float local_Ch;
    float local_8g;
    float local_4i;

    if (D_00D80C84 > 0.0) {
        local_4i = 1.0f / D_00D80C84;
        if (func_0066DC3B(1, arg1)) {
            local_8g = D_00D80C78 * local_4i;
            local_Ch = D_00D80C7C * local_4i;
            local_10c = D_00D80C80 * local_4i;
            local_14d = (S_00668B9F_m14 *)arg1->f70;
            local_14d->f00 = *(int *)&local_8g;
            local_14d->f04 = *(int *)&local_Ch;
            local_14d->f08 = *(int *)&local_10c;
            local_14d->f0C = *(int *)&local_4i;
            local_14d->f10 = arg0;
            local_18f = (S_00668B9F_m18 *)((int)arg1->f70 + 32);
            local_18f->f00 = local_8g + 1.0f;
            local_18f->f04 = *(int *)&local_Ch;
            local_18f->f08 = *(int *)&local_10c;
            local_18f->f0C = *(int *)&local_4i;
            local_18f->f10 = arg0;
            local_1Ck = (S_00668B9F_m1C *)((int)arg1->f70 + 64);
            local_1Ck->f00 = *(int *)&local_8g;
            local_1Ck->f04 = local_Ch + 1.0f;
            local_1Ck->f08 = *(int *)&local_10c;
            local_1Ck->f0C = *(int *)&local_4i;
            local_1Ck->f10 = arg0;
        }
    }
}

/* @draft 0x00668CBA ff7 func_00668CBA */
void func_00668CBA(int arg0, int arg1, int arg2, int arg3, int arg4, S_00428FFC_mC *arg5)
{
    S_00668CBA_m14 *local_14i;
    S_00668CBA_m10 *local_10d;
    S_00668CBA_mC *local_Cf;
    float local_8f;
    float local_4i;

    if (func_0066DC3B(1, arg5)) {
        local_4i = (float)arg0;
        local_8f = (float)arg1;
        local_Cf = (S_00668CBA_mC *)arg5->f70;
        local_Cf->f00 = *(int *)&local_4i;
        local_Cf->f04 = *(int *)&local_8f;
        local_Cf->f08 = arg2;
        local_Cf->f0C = arg3;
        local_Cf->f10 = arg4;
        local_10d = (S_00668CBA_m10 *)((int)arg5->f70 + 32);
        local_10d->f00 = local_4i + 1.0f;
        local_10d->f04 = *(int *)&local_8f;
        local_10d->f08 = arg2;
        local_10d->f0C = arg3;
        local_10d->f10 = arg4;
        local_14i = (S_00668CBA_m14 *)((int)arg5->f70 + 64);
        local_14i->f00 = *(int *)&local_4i;
        local_14i->f04 = local_8f + 1.0f;
        local_14i->f08 = arg2;
        local_14i->f0C = arg3;
        local_14i->f10 = arg4;
    }
}

/* @draft 0x00668D97 ff7 func_00668D97 */
void func_00668D97(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, S_00428FFC_mC *arg7)
{
    S_00668D97_m20 *local_20k;
    S_00668D97_m1C *local_1Cl;
    S_00668D97_m18 *local_18g;
    S_00668D97_m14 *local_14e;
    float local_10c;
    float local_Ch;
    float local_8g;
    float local_4i;

    local_10c = (float)arg0;
    local_8g = (float)arg1;
    local_Ch = (float)(arg0 + arg2);
    local_4i = (float)(arg1 + arg3);
    if (func_0066DC3B(1, arg7)) {
        local_14e = (S_00668D97_m14 *)arg7->f70;
        local_14e->f00 = *(int *)&local_10c;
        local_14e->f04 = *(int *)&local_8g;
        local_14e->f08 = arg4;
        local_14e->f0C = arg5;
        local_14e->f10 = arg6;
        local_18g = (S_00668D97_m18 *)((int)arg7->f70 + 32);
        local_18g->f00 = *(int *)&local_Ch;
        local_18g->f04 = *(int *)&local_8g;
        local_18g->f08 = arg4;
        local_18g->f0C = arg5;
        local_18g->f10 = arg6;
        local_1Cl = (S_00668D97_m1C *)((int)arg7->f70 + 64);
        local_1Cl->f00 = *(int *)&local_10c;
        local_1Cl->f04 = *(int *)&local_4i;
        local_1Cl->f08 = arg4;
        local_1Cl->f0C = arg5;
        local_1Cl->f10 = arg6;
        local_20k = (S_00668D97_m20 *)((int)arg7->f70 + 96);
        local_20k->f00 = *(int *)&local_Ch;
        local_20k->f04 = *(int *)&local_4i;
        local_20k->f08 = arg4;
        local_20k->f0C = arg5;
        local_20k->f10 = arg6;
    }
}

/* @draft 0x00668EBE ff7 func_00668EBE */
void func_00668EBE(int arg0, S_00668EBE_C *arg1, S_00668EBE_10 *arg2, S_00668EBE_14 *arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, S_00428FFC_mC *arg11)
{
    S_00668EBE_m18 *local_18;
    float local_14g;
    S_00668EBE_m10 *local_10e;
    float local_Cg;
    S_00668EBE_m8 *local_8g;
    float local_4i;

    if (arg1->f0C > 0.0 && (arg2->f0C > 0.0 && (arg3->f0C > 0.0 && func_0066DC3B(1, arg11)))) {
        local_4i = 1.0f / arg1->f0C;
        local_8g = (S_00668EBE_m8 *)arg11->f70;
        local_8g->f00 = arg1->f00 * local_4i;
        local_8g->f04 = arg1->f04 * local_4i;
        local_8g->f08 = arg1->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_8g->f18 = (float)arg4 * arg11->f24;
        local_8g->f1C = (float)arg5 * arg11->f28;
        local_Cg = 1.0f / arg2->f0C;
        local_10e = (S_00668EBE_m10 *)((int)arg11->f70 + 32);
        local_10e->f00 = arg2->f00 * local_Cg;
        local_10e->f04 = arg2->f04 * local_Cg;
        local_10e->f08 = arg2->f08 * local_Cg;
        local_10e->f0C = *(int *)&local_Cg;
        local_10e->f10 = arg0;
        local_10e->f18 = (float)arg6 * arg11->f24;
        local_10e->f1C = (float)arg7 * arg11->f28;
        local_14g = 1.0f / arg3->f0C;
        local_18 = (S_00668EBE_m18 *)((int)arg11->f70 + 64);
        local_18->f00 = arg3->f00 * local_14g;
        local_18->f04 = arg3->f04 * local_14g;
        local_18->f08 = arg3->f08 * local_14g;
        local_18->f0C = *(int *)&local_14g;
        local_18->f10 = arg0;
        local_18->f18 = (float)arg8 * arg11->f24;
        local_18->f1C = (float)arg9 * arg11->f28;
        *arg11->f78 = arg10;
        arg11->f7C = (S_00428FFC_mC *)arg10;
    }
}

/* @draft 0x00669096 ff7 func_00669096 */
void func_00669096(S_00669096_8 *arg0, int arg1, int arg2, int arg3, int arg4, S_00669096_1C *arg5)
{
    S_00669096_m8 *local_8a;
    float local_4i;

    local_4i = 1.0f / arg0->f0C;
    local_8a = (S_00669096_m8 *)(arg5->f70 + arg4 * 32);
    local_8a->f00 = arg0->f00 * local_4i;
    local_8a->f04 = arg0->f04 * local_4i;
    local_8a->f08 = arg0->f08 * local_4i;
    local_8a->f0C = *(int *)&local_4i;
    local_8a->f10 = arg1;
    local_8a->f18 = arg2;
    local_8a->f1C = arg3;
}

/* @draft 0x0066910F ff7 func_0066910F */
void func_0066910F(int arg0, S_0066910F_C *arg1, S_0066910F_10 *arg2, S_0066910F_14 *arg3, S_0066910F_18 *arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11, int arg12, int arg13, S_00428FFC_mC *arg14)
{
    S_0066910F_m20 *local_20k;
    float local_1Cl;
    S_0066910F_m18 *local_18g;
    float local_14e;
    S_0066910F_m10 *local_10c;
    float local_Ch;
    S_0066910F_m8 *local_8g;
    float local_4i;

    if (arg1->f0C > 0.0 && (arg2->f0C > 0.0 && (arg3->f0C > 0.0 && (arg4->f0C > 0.0 && func_0066DC3B(1, arg14))))) {
        local_4i = 1.0f / arg1->f0C;
        local_8g = (S_0066910F_m8 *)arg14->f70;
        local_8g->f00 = arg1->f00 * local_4i;
        local_8g->f04 = arg1->f04 * local_4i;
        local_8g->f08 = arg1->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_8g->f18 = (float)arg5 * arg14->f24;
        local_8g->f1C = (float)arg6 * arg14->f28;
        local_Ch = 1.0f / arg2->f0C;
        local_10c = (S_0066910F_m10 *)((int)arg14->f70 + 32);
        local_10c->f00 = arg2->f00 * local_Ch;
        local_10c->f04 = arg2->f04 * local_Ch;
        local_10c->f08 = arg2->f08 * local_Ch;
        local_10c->f0C = *(int *)&local_Ch;
        local_10c->f10 = arg0;
        local_10c->f18 = (float)arg7 * arg14->f24;
        local_10c->f1C = (float)arg8 * arg14->f28;
        local_14e = 1.0f / arg3->f0C;
        local_18g = (S_0066910F_m18 *)((int)arg14->f70 + 64);
        local_18g->f00 = arg3->f00 * local_14e;
        local_18g->f04 = arg3->f04 * local_14e;
        local_18g->f08 = arg3->f08 * local_14e;
        local_18g->f0C = *(int *)&local_14e;
        local_18g->f10 = arg0;
        local_18g->f18 = (float)arg9 * arg14->f24;
        local_18g->f1C = (float)arg10 * arg14->f28;
        local_1Cl = 1.0f / arg4->f0C;
        local_20k = (S_0066910F_m20 *)((int)arg14->f70 + 96);
        local_20k->f00 = arg4->f00 * local_1Cl;
        local_20k->f04 = arg4->f04 * local_1Cl;
        local_20k->f08 = arg4->f08 * local_1Cl;
        local_20k->f0C = *(int *)&local_1Cl;
        local_20k->f10 = arg0;
        local_20k->f18 = (float)arg11 * arg14->f24;
        local_20k->f1C = (float)arg12 * arg14->f28;
        *arg14->f78 = arg13;
        arg14->f7C = (S_00428FFC_mC *)arg13;
    }
}

/* @draft 0x00669374 ff7 func_00669374 */
void func_00669374(int arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, int arg7, int arg8, int arg9, int arg10, int arg11, int arg12, int arg13, int arg14, int arg15, S_00428FFC_mC *arg16)
{
    S_00669374_mC *local_Cb;
    S_00669374_m8 *local_8;
    S_00669374_m4 *local_4i;

    if (func_0066DC3B(1, arg16)) {
        local_4i = (S_00669374_m4 *)arg16->f70;
        local_4i->f00 = *(int *)&arg1;
        local_4i->f04 = *(int *)&arg2;
        local_4i->f08 = arg14;
        local_4i->f0C = arg15;
        local_4i->f10 = arg0;
        local_4i->f18 = (float)arg7 * arg16->f24;
        local_4i->f1C = (float)arg8 * arg16->f28;
        local_8 = (S_00669374_m8 *)((int)arg16->f70 + 32);
        local_8->f00 = *(int *)&arg3;
        local_8->f04 = *(int *)&arg4;
        local_8->f08 = arg14;
        local_8->f0C = arg15;
        local_8->f10 = arg0;
        local_8->f18 = (float)arg9 * arg16->f24;
        local_8->f1C = (float)arg10 * arg16->f28;
        local_Cb = (S_00669374_mC *)((int)arg16->f70 + 64);
        local_Cb->f00 = *(int *)&arg5;
        local_Cb->f04 = *(int *)&arg6;
        local_Cb->f08 = arg14;
        local_Cb->f0C = arg15;
        local_Cb->f10 = arg0;
        local_Cb->f18 = (float)arg11 * arg16->f24;
        local_Cb->f1C = (float)arg12 * arg16->f28;
        *arg16->f78 = arg13;
        arg16->f7C = (S_00428FFC_mC *)arg13;
    }
}

/* @draft 0x006694A7 ff7 func_006694A7 */
void func_006694A7(int arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, int arg9, int arg10, int arg11, int arg12, int arg13, int arg14, int arg15, int arg16, int arg17, int arg18, int arg19, S_00428FFC_mC *arg20)
{
    S_006694A7_m10 *local_10i;
    S_006694A7_mC *local_Cd;
    S_006694A7_m8 *local_8e;
    S_006694A7_m4 *local_4i;

    if (func_0066DC3B(1, arg20)) {
        local_4i = (S_006694A7_m4 *)arg20->f70;
        local_4i->f00 = *(int *)&arg1;
        local_4i->f04 = *(int *)&arg2;
        local_4i->f08 = arg18;
        local_4i->f0C = arg19;
        local_4i->f10 = arg0;
        local_4i->f18 = (float)arg9 * arg20->f24;
        local_4i->f1C = (float)arg10 * arg20->f28;
        local_8e = (S_006694A7_m8 *)((int)arg20->f70 + 32);
        local_8e->f00 = *(int *)&arg3;
        local_8e->f04 = *(int *)&arg4;
        local_8e->f08 = arg18;
        local_8e->f0C = arg19;
        local_8e->f10 = arg0;
        local_8e->f18 = (float)arg11 * arg20->f24;
        local_8e->f1C = (float)arg12 * arg20->f28;
        local_Cd = (S_006694A7_mC *)((int)arg20->f70 + 64);
        local_Cd->f00 = *(int *)&arg5;
        local_Cd->f04 = *(int *)&arg6;
        local_Cd->f08 = arg18;
        local_Cd->f0C = arg19;
        local_Cd->f10 = arg0;
        local_Cd->f18 = (float)arg13 * arg20->f24;
        local_Cd->f1C = (float)arg14 * arg20->f28;
        local_10i = (S_006694A7_m10 *)((int)arg20->f70 + 96);
        local_10i->f00 = *(int *)&arg7;
        local_10i->f04 = *(int *)&arg8;
        local_10i->f08 = arg18;
        local_10i->f0C = arg19;
        local_10i->f10 = arg0;
        local_10i->f18 = (float)arg15 * arg20->f24;
        local_10i->f1C = (float)arg16 * arg20->f28;
        *arg20->f78 = arg17;
        arg20->f7C = (S_00428FFC_mC *)arg17;
    }
}

/* @draft 0x00669630 ff7 func_00669630 */
void func_00669630(int arg0, int arg1, int arg2, S_00669630_14 *arg3, S_00669630_18 *arg4, S_00669630_1C *arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11, int arg12, S_00428FFC_mC *arg13)
{
    S_00669630_m18 *local_18;
    float local_14g;
    S_00669630_m10 *local_10e;
    float local_Cg;
    S_00669630_m8 *local_8g;
    float local_4i;

    if (arg3->f0C > 0.0 && (arg4->f0C > 0.0 && (arg5->f0C > 0.0 && func_0066DC3B(1, arg13)))) {
        local_4i = 1.0f / arg3->f0C;
        local_8g = (S_00669630_m8 *)arg13->f70;
        local_8g->f00 = arg3->f00 * local_4i;
        local_8g->f04 = arg3->f04 * local_4i;
        local_8g->f08 = arg3->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_8g->f18 = (float)arg6 * arg13->f24;
        local_8g->f1C = (float)arg7 * arg13->f28;
        local_Cg = 1.0f / arg4->f0C;
        local_10e = (S_00669630_m10 *)((int)arg13->f70 + 32);
        local_10e->f00 = arg4->f00 * local_Cg;
        local_10e->f04 = arg4->f04 * local_Cg;
        local_10e->f08 = arg4->f08 * local_Cg;
        local_10e->f0C = *(int *)&local_Cg;
        local_10e->f10 = arg1;
        local_10e->f18 = (float)arg8 * arg13->f24;
        local_10e->f1C = (float)arg9 * arg13->f28;
        local_14g = 1.0f / arg5->f0C;
        local_18 = (S_00669630_m18 *)((int)arg13->f70 + 64);
        local_18->f00 = arg5->f00 * local_14g;
        local_18->f04 = arg5->f04 * local_14g;
        local_18->f08 = arg5->f08 * local_14g;
        local_18->f0C = *(int *)&local_14g;
        local_18->f10 = arg2;
        local_18->f18 = (float)arg10 * arg13->f24;
        local_18->f1C = (float)arg11 * arg13->f28;
        *arg13->f78 = arg12;
        arg13->f7C = (S_00428FFC_mC *)arg12;
    }
}

/* @draft 0x00669808 ff7 func_00669808 */
void func_00669808(int arg0, int arg1, int arg2, int arg3, S_00669808_18 *arg4, S_00669808_1C *arg5, S_00669808_20 *arg6, S_00669808_24 *arg7, int arg8, int arg9, int arg10, int arg11, int arg12, int arg13, int arg14, int arg15, int arg16, S_00428FFC_mC *arg17)
{
    S_00669808_m20 *local_20k;
    float local_1Cl;
    S_00669808_m18 *local_18g;
    float local_14e;
    S_00669808_m10 *local_10c;
    float local_Ch;
    S_00669808_m8 *local_8g;
    float local_4i;

    if (arg4->f0C > 0.0 && (arg5->f0C > 0.0 && (arg6->f0C > 0.0 && (arg7->f0C > 0.0 && func_0066DC3B(1, arg17))))) {
        local_4i = 1.0f / arg4->f0C;
        local_8g = (S_00669808_m8 *)arg17->f70;
        local_8g->f00 = arg4->f00 * local_4i;
        local_8g->f04 = arg4->f04 * local_4i;
        local_8g->f08 = arg4->f08 * local_4i;
        local_8g->f0C = *(int *)&local_4i;
        local_8g->f10 = arg0;
        local_8g->f18 = (float)arg8 * arg17->f24;
        local_8g->f1C = (float)arg9 * arg17->f28;
        local_Ch = 1.0f / arg5->f0C;
        local_10c = (S_00669808_m10 *)((int)arg17->f70 + 32);
        local_10c->f00 = arg5->f00 * local_Ch;
        local_10c->f04 = arg5->f04 * local_Ch;
        local_10c->f08 = arg5->f08 * local_Ch;
        local_10c->f0C = *(int *)&local_Ch;
        local_10c->f10 = arg1;
        local_10c->f18 = (float)arg10 * arg17->f24;
        local_10c->f1C = (float)arg11 * arg17->f28;
        local_14e = 1.0f / arg6->f0C;
        local_18g = (S_00669808_m18 *)((int)arg17->f70 + 64);
        local_18g->f00 = arg6->f00 * local_14e;
        local_18g->f04 = arg6->f04 * local_14e;
        local_18g->f08 = arg6->f08 * local_14e;
        local_18g->f0C = *(int *)&local_14e;
        local_18g->f10 = arg2;
        local_18g->f18 = (float)arg12 * arg17->f24;
        local_18g->f1C = (float)arg13 * arg17->f28;
        local_1Cl = 1.0f / arg7->f0C;
        local_20k = (S_00669808_m20 *)((int)arg17->f70 + 96);
        local_20k->f00 = arg7->f00 * local_1Cl;
        local_20k->f04 = arg7->f04 * local_1Cl;
        local_20k->f08 = arg7->f08 * local_1Cl;
        local_20k->f0C = *(int *)&local_1Cl;
        local_20k->f10 = arg3;
        local_20k->f18 = (float)arg14 * arg17->f24;
        local_20k->f1C = (float)arg15 * arg17->f28;
        *arg17->f78 = arg16;
        arg17->f7C = (S_00428FFC_mC *)arg16;
    }
}

/* @draft 0x00669A6D ff7 func_00669A6D */
void func_00669A6D(int arg0, int arg1, int arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, int arg9, int arg10, int arg11, int arg12, int arg13, int arg14, int arg15, int arg16, int arg17, S_00428FFC_mC *arg18)
{
    S_00669A6D_mC *local_Cb;
    S_00669A6D_m8 *local_8;
    S_00669A6D_m4 *local_4i;

    if (func_0066DC3B(1, arg18)) {
        local_4i = (S_00669A6D_m4 *)arg18->f70;
        local_4i->f00 = *(int *)&arg3;
        local_4i->f04 = *(int *)&arg4;
        local_4i->f08 = arg16;
        local_4i->f0C = arg17;
        local_4i->f10 = arg0;
        local_4i->f18 = (float)arg9 * arg18->f24;
        local_4i->f1C = (float)arg10 * arg18->f28;
        local_8 = (S_00669A6D_m8 *)((int)arg18->f70 + 32);
        local_8->f00 = *(int *)&arg5;
        local_8->f04 = *(int *)&arg6;
        local_8->f08 = arg16;
        local_8->f0C = arg17;
        local_8->f10 = arg1;
        local_8->f18 = (float)arg11 * arg18->f24;
        local_8->f1C = (float)arg12 * arg18->f28;
        local_Cb = (S_00669A6D_mC *)((int)arg18->f70 + 64);
        local_Cb->f00 = *(int *)&arg7;
        local_Cb->f04 = *(int *)&arg8;
        local_Cb->f08 = arg16;
        local_Cb->f0C = arg17;
        local_Cb->f10 = arg2;
        local_Cb->f18 = (float)arg13 * arg18->f24;
        local_Cb->f1C = (float)arg14 * arg18->f28;
        *arg18->f78 = arg15;
        arg18->f7C = (S_00428FFC_mC *)arg15;
    }
}

/* @draft 0x00669BA0 ff7 func_00669BA0 */
void func_00669BA0(int arg0, int arg1, int arg2, int arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9, float arg10, float arg11, int arg12, int arg13, int arg14, int arg15, int arg16, int arg17, int arg18, int arg19, int arg20, int arg21, int arg22, S_00428FFC_mC *arg23)
{
    S_00669BA0_m10 *local_10i;
    S_00669BA0_mC *local_Cd;
    S_00669BA0_m8 *local_8e;
    S_00669BA0_m4 *local_4i;

    if (func_0066DC3B(1, arg23)) {
        local_4i = (S_00669BA0_m4 *)arg23->f70;
        local_4i->f00 = *(int *)&arg4;
        local_4i->f04 = *(int *)&arg5;
        local_4i->f08 = arg21;
        local_4i->f0C = arg22;
        local_4i->f10 = arg0;
        local_4i->f18 = (float)arg12 * arg23->f24;
        local_4i->f1C = (float)arg13 * arg23->f28;
        local_8e = (S_00669BA0_m8 *)((int)arg23->f70 + 32);
        local_8e->f00 = *(int *)&arg6;
        local_8e->f04 = *(int *)&arg7;
        local_8e->f08 = arg21;
        local_8e->f0C = arg22;
        local_8e->f10 = arg1;
        local_8e->f18 = (float)arg14 * arg23->f24;
        local_8e->f1C = (float)arg15 * arg23->f28;
        local_Cd = (S_00669BA0_mC *)((int)arg23->f70 + 64);
        local_Cd->f00 = *(int *)&arg8;
        local_Cd->f04 = *(int *)&arg9;
        local_Cd->f08 = arg21;
        local_Cd->f0C = arg22;
        local_Cd->f10 = arg2;
        local_Cd->f18 = (float)arg16 * arg23->f24;
        local_Cd->f1C = (float)arg17 * arg23->f28;
        local_10i = (S_00669BA0_m10 *)((int)arg23->f70 + 96);
        local_10i->f00 = *(int *)&arg10;
        local_10i->f04 = *(int *)&arg11;
        local_10i->f08 = arg21;
        local_10i->f0C = arg22;
        local_10i->f10 = arg3;
        local_10i->f18 = (float)arg18 * arg23->f24;
        local_10i->f1C = (float)arg19 * arg23->f28;
        *arg23->f78 = arg20;
        arg23->f7C = (S_00428FFC_mC *)arg20;
    }
}

/* @draft 0x00669D29 ff7 func_00669D29 */
void func_00669D29(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, S_00428FFC_mC *arg10)
{
    S_00669D29_m30 *local_30k;
    S_00669D29_m2C *local_2Ck;
    S_00669D29_m28 *local_28i;
    S_00669D29_m24 *local_24g;
    float local_20d;
    float local_1Ch;
    float local_18c;
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    float local_4i;

    local_18c = (float)arg4 * arg10->f24;
    local_1Ch = (float)(arg4 + arg2) * arg10->f24;
    local_20d = (float)arg5 * arg10->f28;
    local_4i = (float)(arg5 + arg3) * arg10->f28;
    local_14p = (float)arg0;
    local_Cj = (float)arg1;
    local_10a = (float)(arg0 + arg2);
    local_8h = (float)(arg1 + arg3);
    if (func_0066DC3B(1, arg10)) {
        local_24g = (S_00669D29_m24 *)arg10->f70;
        local_24g->f00 = *(int *)&local_14p;
        local_24g->f04 = *(int *)&local_Cj;
        local_24g->f08 = arg6;
        local_24g->f0C = arg7;
        local_24g->f10 = arg8;
        local_24g->f18 = *(int *)&local_18c;
        local_24g->f1C = *(int *)&local_20d;
        local_28i = (S_00669D29_m28 *)((int)arg10->f70 + 32);
        local_28i->f00 = *(int *)&local_10a;
        local_28i->f04 = *(int *)&local_Cj;
        local_28i->f08 = arg6;
        local_28i->f0C = arg7;
        local_28i->f10 = arg8;
        local_28i->f18 = *(int *)&local_1Ch;
        local_28i->f1C = *(int *)&local_20d;
        local_2Ck = (S_00669D29_m2C *)((int)arg10->f70 + 64);
        local_2Ck->f00 = *(int *)&local_14p;
        local_2Ck->f04 = *(int *)&local_8h;
        local_2Ck->f08 = arg6;
        local_2Ck->f0C = arg7;
        local_2Ck->f10 = arg8;
        local_2Ck->f18 = *(int *)&local_18c;
        local_2Ck->f1C = *(int *)&local_4i;
        local_30k = (S_00669D29_m30 *)((int)arg10->f70 + 96);
        local_30k->f00 = *(int *)&local_10a;
        local_30k->f04 = *(int *)&local_8h;
        local_30k->f08 = arg6;
        local_30k->f0C = arg7;
        local_30k->f10 = arg8;
        local_30k->f18 = *(int *)&local_1Ch;
        local_30k->f1C = *(int *)&local_4i;
        *arg10->f78 = arg9;
        arg10->f7C = (S_00428FFC_mC *)arg9;
    }
}

/* @draft 0x00669EEE ff7 func_00669EEE */
void func_00669EEE(S_00669EEE_m64 *arg0)
{
    S_00669EEE_m98 *local_98h;
    S_00669EEE_m94 *local_94h;
    S_00669EEE_m90 *local_90i;
    S_00669EEE_m8C *local_8Cl;
    S_00669EEE_m88 *local_88f;
    S_00669EEE_m84 *local_84f;
    S_00669EEE_m80 *local_80h;
    S_00669EEE_m64 *local_7Ck;
    S_00669EEE_m64 *local_78d;
    S_00669EEE_m64 *local_74e;
    S_00669EEE_m64 *local_70f;
    S_00669EEE_m6C *local_6Ci;
    S_00669EEE_m68 *local_68;
    S_00669EEE_m64 *local_64c;
    S_00669EEE_m64 *local_60d;
    S_00669EEE_m5C *local_5Cg;
    S_00669EEE_m58 *local_58d;
    S_00669EEE_m64 *local_54a;
    int local_50a;
    int local_4C[1];
    int local_48b[1];
    int local_44;
    S_00428FFC_mC *local_40p;
    int local_3Cd[1];
    int local_38p;
    int local_34n;
    int local_30n[1];
    int local_2Cb;
    S_00666EF2_14 *local_28o;
    int local_24l[1];
    int local_20[5];
    S_00669EEE_m64 *local_Cl;
    S_00428FFC_mC *local_8i;
    int local_4i;

    local_28o = (S_00666EF2_14 *)(int)local_20;
    local_44 = 0;
    local_8i = 0;
    local_Cl = arg0;
    local_50a = local_Cl->f07;
    local_38p = local_50a >> 2;
    if (D_00D80CA8 && D_009029D0) {
        if (local_50a & 2) {
            switch (D_009029CC) {
            case 0:
                if (D_00D80CD8) {
                    local_8i = (S_00428FFC_mC *)*(int *)((char *)D_00D80CA8 + 20);
                } else {
                    local_8i = (S_00428FFC_mC *)*(int *)D_00D80CA8;
                }
                local_4i = D_009029C8;
                break;
            case 1:
                local_8i = (S_00428FFC_mC *)*(int *)((char *)D_00D80CA8 + 4);
                local_4i = 255;
                break;
            case 3:
                local_8i = (S_00428FFC_mC *)*(int *)((char *)D_00D80CA8 + 4);
                local_4i = 64;
            }
        } else {
            if (D_00D80CDC) {
                local_8i = (S_00428FFC_mC *)*(int *)((char *)D_00D80CA8 + 24);
            } else {
                local_8i = (S_00428FFC_mC *)*(int *)((char *)D_00D80CA8 + 16);
            }
            local_4i = 255;
        }
    }
    if (local_8i) {
        local_34n = D_00D80CC4;
        local_2Cb = D_009029B8;
        switch (local_38p) {
        case 16:
            local_54a = arg0;
            *(u8 *)((char *)local_24l + 2) = local_54a->f04;
            *(u8 *)((char *)local_24l + 1) = local_54a->f05;
            *(u8 *)local_24l = local_54a->f06;
            *(u8 *)((char *)local_24l + 3) = local_4i;
            if (!D_00D80CC0) {
                func_00667AD1(local_24l[0], (S_00667AD1_C *)&D_00D80C78, (S_00667AD1_10 *)D_00D80C68, (S_00428FFC_mC *)*(int *)local_8i);
            } else {
                func_00667BCC(local_24l[0], (float)local_54a->f08, (float)local_54a->f0A, (float)local_54a->f0C, (float)local_54a->f0E, local_34n, local_2Cb, (S_00428FFC_mC *)*(int *)local_8i);
            }
            break;
        case 20:
            local_58d = (S_00669EEE_m58 *)arg0;
            *(u8 *)((char *)local_3Cd + 2) = local_58d->f04;
            *(u8 *)((char *)local_3Cd + 1) = local_58d->f05;
            *(u8 *)local_3Cd = local_58d->f06;
            *(u8 *)((char *)local_3Cd + 3) = local_4i;
            *(u8 *)((char *)local_30n + 2) = local_58d->f0C;
            *(u8 *)((char *)local_30n + 1) = local_58d->f0D;
            *(u8 *)local_30n = local_58d->f0E;
            *(u8 *)((char *)local_30n + 3) = local_4i;
            if (!D_00D80CC0) {
                func_00667C55(local_3Cd[0], local_30n[0], (S_00667C55_10 *)&D_00D80C78, (S_00667C55_14 *)D_00D80C68, (S_00428FFC_mC *)*(int *)((char *)local_8i + 12));
            } else {
                func_00667D50(local_3Cd[0], local_30n[0], (float)local_58d->f08, (float)local_58d->f0A, (float)local_58d->f10, (float)local_58d->f12, local_34n, local_2Cb, (S_00428FFC_mC *)*(int *)((char *)local_8i + 12));
            }
            break;
        case 22:
            local_5Cg = (S_00669EEE_m5C *)arg0;
            *(u8 *)((char *)local_3Cd + 2) = local_5Cg->f04;
            *(u8 *)((char *)local_3Cd + 1) = local_5Cg->f05;
            *(u8 *)local_3Cd = local_5Cg->f06;
            *(u8 *)((char *)local_3Cd + 3) = local_4i;
            *(u8 *)((char *)local_30n + 2) = local_5Cg->f0C;
            *(u8 *)((char *)local_30n + 1) = local_5Cg->f0D;
            *(u8 *)local_30n = local_5Cg->f0E;
            *(u8 *)((char *)local_30n + 3) = local_4i;
            *(u8 *)((char *)local_4C + 2) = local_5Cg->f14;
            *(u8 *)((char *)local_4C + 1) = local_5Cg->f15;
            *(u8 *)local_4C = local_5Cg->f16;
            *(u8 *)((char *)local_4C + 3) = local_4i;
            if (!D_00D80CC0) {
                func_00667DD9(local_3Cd[0], local_30n[0], local_4C[0], (S_00667DD9_14 *)&D_00D80C78, (S_00667DD9_18 *)D_00D80C68, (S_00667DD9_1C *)D_00D80C98, (S_00428FFC_mC *)*(int *)((char *)local_8i + 12));
            } else {
                func_00667F9B(local_3Cd[0], local_30n[0], local_4C[0], (float)local_5Cg->f08, (float)local_5Cg->f0A, (float)local_5Cg->f10, (float)local_5Cg->f12, (float)local_5Cg->f18, (float)local_5Cg->f1A, local_34n, local_2Cb, (S_00428FFC_mC *)*(int *)((char *)local_8i + 12));
            }
            break;
        case 8:
            local_60d = arg0;
            *(u8 *)((char *)local_24l + 2) = local_60d->f04;
            *(u8 *)((char *)local_24l + 1) = local_60d->f05;
            *(u8 *)local_24l = local_60d->f06;
            *(u8 *)((char *)local_24l + 3) = local_4i;
            if (!D_00D80CC0) {
                func_00668098(local_24l[0], (S_00668098_C *)&D_00D80C78, (S_00668098_10 *)D_00D80C68, (S_00668098_14 *)D_00D80C98, (S_00428FFC_mC *)*(int *)((char *)local_8i + 24));
            } else {
                func_006683DB(local_24l[0], (float)local_60d->f08, (float)local_60d->f0A, (float)local_60d->f0C, (float)local_60d->f0E, (float)local_60d->f10, (float)local_60d->f12, local_34n, local_2Cb, (S_00428FFC_mC *)*(int *)((char *)local_8i + 24));
            }
            break;
        case 10:
            local_64c = arg0;
            *(u8 *)((char *)local_24l + 2) = local_64c->f04;
            *(u8 *)((char *)local_24l + 1) = local_64c->f05;
            *(u8 *)local_24l = local_64c->f06;
            *(u8 *)((char *)local_24l + 3) = local_4i;
            if (!D_00D80CC0) {
                func_00668202(local_24l[0], (S_00668202_C *)&D_00D80C78, (S_00668202_10 *)D_00D80C68, (S_00668202_14 *)D_00D80C98, (S_00668202_18 *)D_00D80C88, (S_00428FFC_mC *)*(int *)((char *)local_8i + 28));
            } else {
                func_006684A0(local_24l[0], (float)local_64c->f08, (float)local_64c->f0A, (float)local_64c->f0C, (float)local_64c->f0E, (float)local_64c->f10, (float)local_64c->f12, (float)local_64c->f14, (float)local_64c->f16, local_34n, local_2Cb, (S_00428FFC_mC *)*(int *)((char *)local_8i + 28));
            }
            break;
        case 12:
            local_68 = (S_00669EEE_m68 *)arg0;
            *(u8 *)((char *)local_3Cd + 2) = local_68->f04;
            *(u8 *)((char *)local_3Cd + 1) = local_68->f05;
            *(u8 *)local_3Cd = local_68->f06;
            *(u8 *)((char *)local_3Cd + 3) = local_4i;
            *(u8 *)((char *)local_30n + 2) = local_68->f0C;
            *(u8 *)((char *)local_30n + 1) = local_68->f0D;
            *(u8 *)local_30n = local_68->f0E;
            *(u8 *)((char *)local_30n + 3) = local_4i;
            *(u8 *)((char *)local_4C + 2) = local_68->f14;
            *(u8 *)((char *)local_4C + 1) = local_68->f15;
            *(u8 *)local_4C = local_68->f16;
            *(u8 *)((char *)local_4C + 3) = local_4i;
            if (!D_00D80CC0) {
                func_0066859D(local_3Cd[0], local_30n[0], local_4C[0], (S_0066859D_14 *)&D_00D80C78, (S_0066859D_18 *)D_00D80C68, (S_0066859D_1C *)D_00D80C98, local_8i->f20);
            } else {
                func_006688E0(local_3Cd[0], local_30n[0], local_4C[0], (float)local_68->f08, (float)local_68->f0A, (float)local_68->f10, (float)local_68->f12, (float)local_68->f18, (float)local_68->f1A, local_34n, local_2Cb, local_8i->f20);
            }
            break;
        case 14:
            local_6Ci = (S_00669EEE_m6C *)arg0;
            *(u8 *)((char *)local_3Cd + 2) = local_6Ci->f04;
            *(u8 *)((char *)local_3Cd + 1) = local_6Ci->f05;
            *(u8 *)local_3Cd = local_6Ci->f06;
            *(u8 *)((char *)local_3Cd + 3) = D_009029C8;
            *(u8 *)((char *)local_30n + 2) = local_6Ci->f0C;
            *(u8 *)((char *)local_30n + 1) = local_6Ci->f0D;
            *(u8 *)local_30n = local_6Ci->f0E;
            *(u8 *)((char *)local_30n + 3) = D_009029C9;
            *(u8 *)((char *)local_4C + 2) = local_6Ci->f14;
            *(u8 *)((char *)local_4C + 1) = local_6Ci->f15;
            *(u8 *)local_4C = local_6Ci->f16;
            *(u8 *)((char *)local_4C + 3) = D_009029CA;
            *(u8 *)((char *)local_48b + 2) = local_6Ci->f1C;
            *(u8 *)((char *)local_48b + 1) = local_6Ci->f1D;
            *(u8 *)local_48b = local_6Ci->f1E;
            *(u8 *)((char *)local_48b + 3) = D_009029CB;
            if (!D_00D80CC0) {
                func_00668707(local_3Cd[0], local_30n[0], local_4C[0], local_48b[0], (S_00668707_18 *)&D_00D80C78, (S_00668707_1C *)D_00D80C68, (S_00668707_20 *)D_00D80C98, (S_00668707_24 *)D_00D80C88, (S_00428FFC_mC *)*(int *)((char *)local_8i + 36));
            } else if (D_00D80CD4) {
                func_00668AA2(local_3Cd[0], local_30n[0], local_4C[0], local_48b[0], (float)local_6Ci->f08, (float)local_6Ci->f0A, (float)local_6Ci->f10, (float)local_6Ci->f12, (float)local_6Ci->f18, (float)local_6Ci->f1A, (float)local_6Ci->f20, (float)local_6Ci->f22, local_34n, local_2Cb, D_00D80CC8, D_009029BC, D_00D80CCC, D_009029C0, D_00D80CD0, D_009029C4, (S_00428FFC_mC *)*(int *)((char *)local_8i + 36));
                D_00D80CD4 = 0;
            } else {
                func_006689A5(local_3Cd[0], local_30n[0], local_4C[0], local_48b[0], (float)local_6Ci->f08, (float)local_6Ci->f0A, (float)local_6Ci->f10, (float)local_6Ci->f12, (float)local_6Ci->f18, (float)local_6Ci->f1A, (float)local_6Ci->f20, (float)local_6Ci->f22, local_34n, local_2Cb, (S_00428FFC_mC *)*(int *)((char *)local_8i + 36));
            }
            break;
        case 24:
            local_70f = arg0;
            *(u8 *)((char *)local_24l + 2) = local_70f->f04;
            *(u8 *)((char *)local_24l + 1) = local_70f->f05;
            *(u8 *)local_24l = local_70f->f06;
            *(u8 *)((char *)local_24l + 3) = local_4i;
            if (!D_00D80CC0) {
            } else {
                func_00668D97(local_70f->f08, local_70f->f0A, local_70f->f0C, local_70f->f0E, local_34n, local_2Cb, local_24l[0], (S_00428FFC_mC *)*(int *)((char *)local_8i + 28));
            }
            break;
        case 26:
            local_74e = arg0;
            *(u8 *)((char *)local_24l + 2) = local_74e->f04;
            *(u8 *)((char *)local_24l + 1) = local_74e->f05;
            *(u8 *)local_24l = local_74e->f06;
            *(u8 *)((char *)local_24l + 3) = local_4i;
            if (!D_00D80CC0) {
                func_00668B9F(local_24l[0], (S_00428FFC_mC *)*(int *)((char *)local_8i + 24));
            } else {
                func_00668CBA(local_74e->f08, local_74e->f0A, local_34n, local_2Cb, local_24l[0], (S_00428FFC_mC *)*(int *)((char *)local_8i + 24));
            }
            break;
        case 28:
            local_78d = arg0;
            *(u8 *)((char *)local_24l + 2) = local_78d->f04;
            *(u8 *)((char *)local_24l + 1) = local_78d->f05;
            *(u8 *)local_24l = local_78d->f06;
            *(u8 *)((char *)local_24l + 3) = local_4i;
            if (!D_00D80CC0) {
            } else {
                func_00668D97(local_78d->f08, local_78d->f0A, 8, 8, local_34n, local_2Cb, local_24l[0], (S_00428FFC_mC *)*(int *)((char *)local_8i + 28));
            }
            break;
        case 30:
            local_7Ck = arg0;
            *(u8 *)((char *)local_24l + 2) = local_7Ck->f04;
            *(u8 *)((char *)local_24l + 1) = local_7Ck->f05;
            *(u8 *)local_24l = local_7Ck->f06;
            *(u8 *)((char *)local_24l + 3) = local_4i;
            if (!D_00D80CC0) {
            } else {
                func_00668D97(local_7Ck->f08, local_7Ck->f0A, 16, 16, local_34n, local_2Cb, local_24l[0], (S_00428FFC_mC *)*(int *)((char *)local_8i + 28));
            }
            break;
        case 9:
            local_80h = (S_00669EEE_m80 *)arg0;
            func_00666EF2(local_80h->f16, local_80h->f0E, (S_00428FFC_mC *)*(int *)((char *)local_8i + 40), local_28o);
            local_40p = local_28o->f10;
            func_00666E54(local_80h->f04, local_80h->f05, local_80h->f06, local_4i, (S_00666E54_18 *)(int)local_24l);
            if (!D_00D80CC0) {
                func_00668EBE(local_24l[0], (S_00668EBE_C *)&D_00D80C78, (S_00668EBE_10 *)D_00D80C68, (S_00668EBE_14 *)D_00D80C98, local_80h->f0C, local_80h->f0D, local_80h->f14, local_80h->f15, local_80h->f1C, local_80h->f1D, (int)local_40p, (S_00428FFC_mC *)*(int *)((char *)local_8i + 40));
            } else {
                func_00669374(local_24l[0], (float)local_80h->f08, (float)local_80h->f0A, (float)local_80h->f10, (float)local_80h->f12, (float)local_80h->f18, (float)local_80h->f1A, local_80h->f0C, local_80h->f0D, local_80h->f14, local_80h->f15, local_80h->f1C, local_80h->f1D, (int)local_40p, local_34n, local_2Cb, (S_00428FFC_mC *)*(int *)((char *)local_8i + 40));
            }
            break;
        case 11:
            local_84f = (S_00669EEE_m84 *)arg0;
            func_00666EF2(local_84f->f16, local_84f->f0E, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44), local_28o);
            local_40p = local_28o->f10;
            func_00666E54(local_84f->f04, local_84f->f05, local_84f->f06, local_4i, (S_00666E54_18 *)(int)local_24l);
            if (!D_00D80CC0) {
                func_0066910F(local_24l[0], (S_0066910F_C *)&D_00D80C78, (S_0066910F_10 *)D_00D80C68, (S_0066910F_14 *)D_00D80C98, (S_0066910F_18 *)D_00D80C88, local_84f->f0C, local_84f->f0D, local_84f->f14, local_84f->f15, local_84f->f1C, local_84f->f1D, local_84f->f24, local_84f->f25, (int)local_40p, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44));
            } else {
                func_006694A7(local_24l[0], (float)local_84f->f08, (float)local_84f->f0A, (float)local_84f->f10, (float)local_84f->f12, (float)local_84f->f18, (float)local_84f->f1A, (float)local_84f->f20, (float)local_84f->f22, local_84f->f0C, local_84f->f0D, local_84f->f14, local_84f->f15, local_84f->f1C, local_84f->f1D, local_84f->f24, local_84f->f25, (int)local_40p, local_34n, local_2Cb, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44));
            }
            break;
        case 13:
            local_88f = (S_00669EEE_m88 *)arg0;
            func_00666EF2(local_88f->f1A, local_88f->f0E, local_8i->f30, local_28o);
            local_40p = local_28o->f10;
            func_00666E54(local_88f->f04, local_88f->f05, local_88f->f06, local_4i, (S_00666E54_18 *)(int)local_3Cd);
            func_00666E54(local_88f->f10, local_88f->f11, local_88f->f12, local_4i, (S_00666E54_18 *)(int)local_30n);
            func_00666E54(local_88f->f1C, local_88f->f1D, local_88f->f1E, local_4i, (S_00666E54_18 *)(int)local_4C);
            if (!D_00D80CC0) {
                func_00669630(local_3Cd[0], local_30n[0], local_4C[0], (S_00669630_14 *)&D_00D80C78, (S_00669630_18 *)D_00D80C68, (S_00669630_1C *)D_00D80C98, local_88f->f0C, local_88f->f0D, local_88f->f18, local_88f->f19, local_88f->f24, local_88f->f25, (int)local_40p, local_8i->f30);
            } else {
                func_00669A6D(local_3Cd[0], local_30n[0], local_4C[0], (float)local_88f->f08, (float)local_88f->f0A, (float)local_88f->f14, (float)local_88f->f16, (float)local_88f->f20, (float)local_88f->f22, local_88f->f0C, local_88f->f0D, local_88f->f18, local_88f->f19, local_88f->f24, local_88f->f25, (int)local_40p, local_34n, local_2Cb, local_8i->f30);
            }
            break;
        case 15:
            local_8Cl = (S_00669EEE_m8C *)arg0;
            func_00666EF2(local_8Cl->f1A, local_8Cl->f0E, local_8i->f34, local_28o);
            local_40p = local_28o->f10;
            func_00666E54(local_8Cl->f04, local_8Cl->f05, local_8Cl->f06, local_4i, (S_00666E54_18 *)(int)local_3Cd);
            func_00666E54(local_8Cl->f10, local_8Cl->f11, local_8Cl->f12, local_4i, (S_00666E54_18 *)(int)local_30n);
            func_00666E54(local_8Cl->f1C, local_8Cl->f1D, local_8Cl->f1E, local_4i, (S_00666E54_18 *)(int)local_4C);
            func_00666E54(local_8Cl->f28, local_8Cl->f29, local_8Cl->f2A, local_4i, (S_00666E54_18 *)(int)local_48b);
            if (!D_00D80CC0) {
                func_00669808(local_3Cd[0], local_30n[0], local_4C[0], local_48b[0], (S_00669808_18 *)&D_00D80C78, (S_00669808_1C *)D_00D80C68, (S_00669808_20 *)D_00D80C98, (S_00669808_24 *)D_00D80C88, local_8Cl->f0C, local_8Cl->f0D, local_8Cl->f18, local_8Cl->f19, local_8Cl->f24, local_8Cl->f25, local_8Cl->f30, local_8Cl->f31, (int)local_40p, local_8i->f34);
            } else {
                func_00669BA0(local_3Cd[0], local_30n[0], local_4C[0], local_48b[0], (float)local_8Cl->f08, (float)local_8Cl->f0A, (float)local_8Cl->f14, (float)local_8Cl->f16, (float)local_8Cl->f20, (float)local_8Cl->f22, (float)local_8Cl->f2C, (float)local_8Cl->f2E, local_8Cl->f0C, local_8Cl->f0D, local_8Cl->f18, local_8Cl->f19, local_8Cl->f24, local_8Cl->f25, local_8Cl->f30, local_8Cl->f31, (int)local_40p, local_34n, local_2Cb, local_8i->f34);
            }
            break;
        case 25:
            local_90i = (S_00669EEE_m90 *)arg0;
            func_00666EF2(D_00D80B00, local_90i->f0E, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44), local_28o);
            local_40p = local_28o->f10;
            func_00666E54(local_90i->f04, local_90i->f05, local_90i->f06, local_4i, (S_00666E54_18 *)(int)local_24l);
            if (!D_00D80CC0) {
            } else {
                func_00669D29(local_90i->f08, local_90i->f0A, local_90i->f10, local_90i->f12, local_90i->f0C, local_90i->f0D, local_34n, local_2Cb, local_24l[0], (int)local_40p, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44));
            }
            break;
        case 29:
            local_94h = (S_00669EEE_m94 *)arg0;
            func_00666EF2(D_00D80B00, local_94h->f0E, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44), local_28o);
            local_40p = local_28o->f10;
            func_00666E54(local_94h->f04, local_94h->f05, local_94h->f06, local_4i, (S_00666E54_18 *)(int)local_24l);
            if (!D_00D80CC0) {
            } else {
                func_00669D29(local_94h->f08, local_94h->f0A, 8, 8, local_94h->f0C, local_94h->f0D, local_34n, local_2Cb, local_24l[0], (int)local_40p, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44));
            }
            break;
        case 31:
            local_98h = (S_00669EEE_m98 *)arg0;
            func_00666EF2(D_00D80B00, local_98h->f0E, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44), local_28o);
            local_40p = local_28o->f10;
            func_00666E54(local_98h->f04, local_98h->f05, local_98h->f06, local_4i, (S_00666E54_18 *)(int)local_24l);
            if (!D_00D80CC0) {
            } else {
                func_00669D29(local_98h->f08, local_98h->f0A, 16, 16, local_98h->f0C, local_98h->f0D, local_34n, local_2Cb, local_24l[0], (int)local_40p, (S_00428FFC_mC *)*(int *)((char *)local_8i + 44));
            }
        }
    }
    D_00D80CC0 = 0;
    D_009029CC = 1;
    D_00D80CD8 = 0;
    D_00D80CDC = 0;
}

/* @draft 0x0066B7BB ff7 func_0066B7BB */
void func_0066B7BB(S_0066B7BB_8 *arg0)
{
    if (arg0) {
        func_00670996(arg0->f00);
        func_00670996(arg0->f0C);
        func_00670996(arg0->f18);
        func_00670996(arg0->f1C);
        func_00670996(arg0->f20);
        func_00670996(arg0->f24);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\psxgraph.cpp", 0x775);
    }
}

/* @draft 0x0066B835 ff7 func_0066B835 */
S_00428FFC_mC *func_0066B835(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    S_00673C7E_8 *local_80h;
    int local_7Cg;
    S_00428FFC_mC *local_78o;
    int local_74l[29];

    local_80h = (S_00673C7E_8 *)(int)local_74l;
    func_00673D06(arg0, local_80h);
    local_80h->f10 = (S_00428FFC_mC *)1;
    local_80h->f18 = arg1;
    local_80h->f2C = 2;
    local_78o = func_0065FA29(1, 56, "C:\\lib\\src\\graphics\\psxgraph.cpp", 0x788);
    if (local_78o) {
        local_7Cg = 18;
        *(int *)local_78o = (int)func_00670A6F(1, local_7Cg, local_80h, 0, arg2);
        local_7Cg = 19;
        *(int *)((char *)local_78o + 12) = (int)func_00670A6F(1, local_7Cg, local_80h, 0, arg2);
        local_7Cg = 0;
        *(int *)((char *)local_78o + 24) = (int)func_00670A6F(1, local_7Cg, local_80h, 0, arg2);
        local_7Cg = 8;
        *(int *)((char *)local_78o + 28) = (int)func_00670A6F(1, local_7Cg, local_80h, 0, arg2);
        local_7Cg = 2;
        local_78o->f20 = func_00670A6F(1, local_7Cg, local_80h, 0, arg2);
        local_7Cg = 10;
        *(int *)((char *)local_78o + 36) = (int)func_00670A6F(1, local_7Cg, local_80h, 0, arg2);
    }
    return local_78o;
}

/* @draft 0x0066B978 ff7 func_0066B978 */
void func_0066B978(void)
{
    int local_4i;

    if (D_00D80CA8) {
        for (local_4i = 0; local_4i < 5; local_4i++) {
            func_0066B7BB((S_0066B7BB_8 *)*(int *)((char *)D_00D80CA8 + local_4i * 4));
        }
        func_0066B7BB((S_0066B7BB_8 *)*(int *)((char *)D_00D80CA8 + 20));
        func_0066B7BB((S_0066B7BB_8 *)*(int *)((char *)D_00D80CA8 + 24));
        func_0065F610((int)D_00D80CA8, "C:\\lib\\src\\graphics\\psxgraph.cpp", 0x7b1);
        D_00D80CA8 = 0;
    }
}

/* @draft 0x0066B9FE ff7 func_0066B9FE */
int func_0066B9FE(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    int local_10i;
    S_00428FFC_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_4i = 0;
    if (D_00D80CA8) {
        func_0066B978();
    }
    D_00D80CA8 = func_0065FA29(1, 28, "C:\\lib\\src\\graphics\\psxgraph.cpp", 0x7c2);
    if (D_00D80CA8) {
        for (local_8e = 0; local_8e < 5; local_8e++) {
            switch (local_8e) {
            case 0:
                *(int *)((char *)D_00D80CA8 + local_8e * 4) = (int)func_0066B835(local_8e, arg0, arg1);
                break;
            case 1:
                *(int *)((char *)D_00D80CA8 + local_8e * 4) = (int)func_0066B835(local_8e, arg0, arg1);
                break;
            case 4:
                *(int *)((char *)D_00D80CA8 + local_8e * 4) = (int)func_0066B835(local_8e, arg0, arg1);
            }
        }
        *(int *)((char *)D_00D80CA8 + 20) = (int)func_0066B835(0, arg0, arg1);
        local_Cd = (S_00428FFC_mC *)*(int *)((char *)D_00D80CA8 + 20);
        if (local_Cd) {
            local_10i = 0x4000;
            func_0066BF0E(local_10i, (S_00428FFC_mC *)*(int *)((char *)local_Cd + 24));
            func_0066BF0E(local_10i, (S_00428FFC_mC *)*(int *)((char *)local_Cd + 28));
        }
        *(int *)((char *)D_00D80CA8 + 24) = (int)func_0066B835(4, arg0, arg1);
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0066BB63 ff7 func_0066BB63 */
void func_0066BB63(S_0066BB63_8 *arg0)
{
    S_0040AA70_m8 *local_4i;

    if (arg0) {
        local_4i = func_00675C8B();
        func_0066070A(14, 1, local_4i);
        func_0066E00A(arg0->f00, local_4i);
        func_0066E00A(arg0->f0C, local_4i);
        func_0066E00A(arg0->f18, local_4i);
        func_0066E00A(arg0->f1C, local_4i);
        func_0066E00A(arg0->f20, local_4i);
        func_0066E00A(arg0->f24, local_4i);
        func_0066070A(14, 0, local_4i);
    }
}

/* @draft 0x0066BC0E ff7 func_0066BC0E */
void func_0066BC0E(int arg0)
{
    S_0040AA70_m8 *local_4i;

    if (D_00D80CA8) {
        switch (arg0) {
        case 0:
            func_0066BB63((S_0066BB63_8 *)*(int *)((char *)D_00D80CA8 + 16));
            break;
        case 1:
            func_0066BB63((S_0066BB63_8 *)*(int *)D_00D80CA8);
            func_0066BB63((S_0066BB63_8 *)*(int *)((char *)D_00D80CA8 + 4));
            break;
        case 2:
            func_0066BB63((S_0066BB63_8 *)*(int *)((char *)D_00D80CA8 + 20));
            break;
        case 3:
            local_4i = func_00675C8B();
            func_0066070A(15, 0, local_4i);
            func_0066070A(16, 0, local_4i);
            func_0066BB63((S_0066BB63_8 *)*(int *)((char *)D_00D80CA8 + 24));
            func_0066070A(15, 1, local_4i);
            func_0066070A(16, 1, local_4i);
        }
    }
}

/* WHAT IT DOES: mixes a color with the far color.
 * HOW: Both colors are made floats, func_0068D79D mixes them by the share arg1 and the three
 *      results are stored with the first and the third exchanged.
 * Entry: arg0 the color, arg1 the share of the far color, 4096 for all of it. arg2 the place for
 *      the result.
 * Exit: the three bytes at arg2 are the mixed color. */
/* @implements 0x0066BCF7 ff7 func_0066BCF7 */
void func_0066BCF7(S_0066BCF7_8 *arg0, int arg1, P_00A76A28 *arg2)
{
    int local_30k;
    float local_2Ck;
    float local_28i;
    float local_24g;
    int local_20d;
    float local_1Ch;
    float local_18c;
    float local_14p;
    int local_10a;
    float local_Cj;
    u8 local_8h[4];
    u8 local_4i[4];

    if (arg1 >= 0x1000) {
        local_Cj = 1.0f;
    } else {
        local_Cj = (float)arg1 / 4096.0f;
    }
    local_1Ch = (float)arg0->f02;
    local_18c = (float)arg0->f01;
    local_14p = (float)arg0->f00;
    local_10a = 0x437f0000;
    local_30k = func_00660ADA();
    *(int *)local_4i = local_30k;
    local_2Ck = (float)local_4i[0];
    local_28i = (float)local_4i[1];
    local_24g = (float)local_4i[2];
    local_20d = 0x437f0000;
    ((int (*)(float, int, int, int, int))func_0068D79D)(1.0f - local_Cj, *(int *)&local_Cj, (int)&local_2Ck, (int)&local_1Ch, (int)local_8h);
    arg2->f00 = local_8h[2];
    arg2->f01 = local_8h[1];
    arg2->f02 = local_8h[0];
}

/* @draft 0x0066BDE1 ff7 func_0066BDE1 */
void func_0066BDE1(S_0066BCF7_8 *arg0, S_0066BCF7_8 *arg1, S_0066BCF7_8 *arg2, int arg3, P_00A76A28 *arg4, P_00A76A28 *arg5, P_00A76A28 *arg6)
{
    func_0066BCF7(arg0, arg3, arg4);
    func_0066BCF7(arg1, arg3, arg5);
    func_0066BCF7(arg2, arg3, arg6);
}

/* @draft 0x0066BE22 ff7 func_0066BE22 */
void func_0066BE22(int arg0)
{
    D_009029D0 = arg0;
}

/* @draft 0x0066BE2F ff7 func_0066BE2F */
int func_0066BE2F(void)
{
    return D_009029D0;
}

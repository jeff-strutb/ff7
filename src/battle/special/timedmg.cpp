#include "game.h"

/* The first word of a primitive: the address of the next one and the length in words. */
#pragma pack(push, 1)
struct PrimTag {
    u32 addr : 24;
    u32 len : 8;
};
#pragma pack(pop)

/* @draft 0x005894C0 ff7 func_005894C0 */
void func_005894C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BAA378) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A9F98;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/TIMEDMG", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BAA378, local_18e);
    }
}

/* @draft 0x00589550 ff7 func_00589550 */
void func_00589550(int arg0, int arg1)
{
    func_005894C0();
    switch (D_0099E20C) {
    case 0:
        D_00BA9F2C = 120;
        D_00BA9F28 = 60;
        D_00BA9C8C = 160;
        D_00BA9C94 = 120;
        D_00BA9C90 = 80;
        D_00BA9C98 = 60;
        D_00BAA370 = 1;
        break;
    case 1:
        D_00BA9F2C = 120;
        D_00BA9F28 = 60;
        D_00BA9C8C = 320;
        D_00BA9C94 = 240;
        D_00BA9C90 = 160;
        D_00BA9C98 = 120;
        D_00BAA370 = 1;
        break;
    case 2:
        D_00BA9F2C = 240;
        D_00BA9F28 = 120;
        D_00BA9C8C = 320;
        D_00BA9C94 = 240;
        D_00BA9C90 = 160;
        D_00BA9C98 = 120;
        D_00BAA370 = 0;
    }
    func_00589797(arg0, arg1);
}

/* @draft 0x00589669 ff7 func_00589669 */
void func_00589669(int arg0, int arg1)
{
    S_004A9F41_m10 *local_Cb;
    s16 local_8[2];
    s16 local_4i[2];

    local_8[0] = arg0 - D_00BA9F28;
    local_8[1] = arg1 - D_00BA9F28;
    local_4i[0] = D_00BA9F2C + 1;
    local_4i[1] = D_00BA9F2C + 1;
    if (D_008A9FC8 >= 0) {
        func_00429868(D_008A9FC8);
        D_008A9FC8 = -1;
    }
    if (D_0099F688) {
        local_Cb = func_0042989E();
        if (local_Cb) {
            if (!D_0099E240) {
                local_Cb->f108 = 0;
            }
            local_Cb->f00 = 0;
            local_Cb->fC8 = 1;
            local_Cb->fCC = 12;
            local_Cb->fD0 = 1;
            local_Cb->fD0 = 4;
            local_Cb->fDC = local_8[0];
            local_Cb->fE0 = local_8[1];
            local_Cb->fE4 = local_4i[0];
            local_Cb->fE8 = local_4i[1];
            local_Cb->f10C = 1;
            local_Cb->f110 = 1;
            D_008A9FC8 = local_Cb->f114;
        }
    }
}

/* @draft 0x00589797 ff7 func_00589797 */
void func_00589797(int arg0, int arg1)
{
    s16 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    D_00BA9CA0 = arg0;
    for (local_Cd = 0; local_Cd < 10; local_Cd++) {
        if (arg0 & 1 << local_Cd) {
            func_005D2D70(local_Cd, D_00BD2828[local_Cd].f2B, (P_00BADF18 *)(int)&local_8e);
            break;
        }
    }
    func_0058985D();
    local_10i = (s16 *)(func_005BEBC0((int)func_0058ABC9) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)&local_8e;
    local_10i = (s16 *)(func_005BEBC0((int)func_00589CA8) * 32 + (int)&D_00BECDC8[0].f00);
    *local_10i = local_Cd;
    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)&local_8e;
}

/* WHAT IT DOES: Builds the meshes of the effect: a disc of 16 by 16 quads and a row of 16 triangles.
 * HOW: The points stand on 17 circles of 16 points, with a brightness that falls with the
 *      square toward the rim. Each quad keeps pointers to its four points and takes its texture
 *      place from them. The triangles only get their length, code and colour.
 * Entry: nothing.
 * Exit: D_00BA3840, D_00BA3C88, D_00BA9CA8 and D_00BA9F30 are filled. */
/* @implements 0x0058985D ff7 func_0058985D */
void func_0058985D(void)
{
    int local_3Cn;
    int local_38h;
    int unused_34a;
    int local_30d;
    int unused_2Cb;
    int local_28c;
    int unused_24k[4];
    S_0058985D_m14 *local_14n;
    int local_10l;
    int unused_Cp[3];

    for (local_28c = 0; local_28c < 17; local_28c++) {
        local_3Cn = D_008A9FC4 * local_28c / 16;
        local_10l = (D_008A9FC4 - local_3Cn << 12) / D_008A9FC4;
        local_10l = local_10l * local_10l >> 12;
        for (local_30d = 0; local_30d < 16; local_30d++) {
            *(s16 *)((char *)D_00BA3840 + local_28c * 64 + local_30d * 4) = local_3Cn * func_00661FF8((local_30d << 12) / 16) >> 12;
            *(s16 *)((char *)D_00BA3840 + local_28c * 64 + local_30d * 4 + 2) = local_3Cn * func_00661FBD((local_30d << 12) / 16) >> 12;
            *(int *)((char *)D_00BA9F30 + local_28c * 64 + local_30d * 4) = local_10l;
        }
    }
    for (local_28c = 0; local_28c < 16; local_28c++) {
        for (local_30d = 0; local_30d < 16; local_30d++) {
            local_14n = (S_0058985D_m14 *)((int)&D_00BA3C88[0].f00 + local_28c * 0x600 + local_30d * 96);
            local_14n->f00 = (S_0058985D_m14_0 *)((int)&D_00BA3840[0].f00 + local_28c * 64 + local_30d * 4);
            local_14n->f04 = (S_0058985D_m14_4 *)((int)&D_00BA3840[0].f00 + local_28c * 64 + (local_30d + 1) % 16 * 4);
            local_14n->f08 = (S_0058985D_m14_8 *)((int)&D_00BA3840[0].f00 + (local_28c + 1) * 64 + local_30d * 4);
            local_14n->f0C = (S_0058985D_m14_C *)((int)&D_00BA3840[0].f00 + (local_28c + 1) * 64 + (local_30d + 1) % 16 * 4);
            for (local_38h = 0; local_38h < 1; local_38h++) {
                *(int *)((char *)local_14n + local_38h * 40 + 16) = *(int *)((char *)local_14n + local_38h * 40 + 16) & 0xffffff | 0x9000000;
                *(u8 *)((char *)local_14n + local_38h * 40 + 23) = 44;
                *(u8 *)((char *)local_14n + local_38h * 40 + 28) = (local_14n->f00->f00 + D_008A9FC4) * D_0099E858;
                *(u8 *)((char *)local_14n + local_38h * 40 + 29) = (local_14n->f00->f02 + D_008A9FC4) * D_0099E858;
                *(u8 *)((char *)local_14n + local_38h * 40 + 36) = (local_14n->f04->f00 + D_008A9FC4) * D_0099E858;
                *(u8 *)((char *)local_14n + local_38h * 40 + 37) = (local_14n->f04->f02 + D_008A9FC4) * D_0099E858;
                *(u8 *)((char *)local_14n + local_38h * 40 + 44) = (local_14n->f08->f00 + D_008A9FC4) * D_0099E858;
                *(u8 *)((char *)local_14n + local_38h * 40 + 45) = (local_14n->f08->f02 + D_008A9FC4) * D_0099E858;
                *(u8 *)((char *)local_14n + local_38h * 40 + 52) = (local_14n->f0C->f00 + D_008A9FC4) * D_0099E858;
                *(u8 *)((char *)local_14n + local_38h * 40 + 53) = (local_14n->f0C->f02 + D_008A9FC4) * D_0099E858;
                *(u8 *)((char *)local_14n + local_38h * 40 + 22) = 128;
                *(u8 *)((char *)local_14n + local_38h * 40 + 21) = 128;
                *(u8 *)((char *)local_14n + local_38h * 40 + 20) = 128;
                *(s16 *)((char *)local_14n + local_38h * 40 + 38) = 268;
            }
        }
    }
    for (local_28c = 0; local_28c < 1; local_28c++) {
        for (local_30d = 0; local_30d < 16; local_30d++) {
            ((PrimTag *)((char *)D_00BA9CA8 + local_28c * 320 + local_30d * 20))->len = 4;
            *(u8 *)((char *)D_00BA9CA8 + local_28c * 320 + local_30d * 20 + 7) = 32;
            *(u8 *)((char *)D_00BA9CA8 + local_28c * 320 + local_30d * 20 + 6) = 0;
            *(u8 *)((char *)D_00BA9CA8 + local_28c * 320 + local_30d * 20 + 5) = 0;
            *(u8 *)((char *)D_00BA9CA8 + local_28c * 320 + local_30d * 20 + 4) = 0;
        }
    }
}

/* @draft 0x00589CA8 ff7 func_00589CA8 */
void func_00589CA8(void)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    S_00589CA8_m10 *local_10a;
    int local_Cj;
    S_00589CA8_m8 *local_8h;
    int unused_4m;

    local_8h = (S_00589CA8_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (0) {
            local_24g = D_00BAA37C % 512;
            D_00BAA37C++;
            local_28i = 0;
            local_14p = 256;
            local_30k = 256;
            local_1Ch = 0;
            local_20d = 0;
            local_2Ck = 0;
            local_18c = -1;
            if (func_00429924(D_008A9FC8)) {
                func_00669D29(local_24g, local_28i, local_14p, local_30k, local_1Ch, local_20d, local_2Ck, 0x3f800000, local_18c, 0, func_00429924(D_008A9FC8));
            }
        }
        if (!local_8h->f02) {
            func_005BFBD5(0x400, 4);
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
        }
        if (local_8h->f02 == 4) {
            func_00589669(D_00BA9C88, D_00BA9C8A);
            local_10a = (S_00589CA8_m10 *)(func_005BEBC0((int)func_00589F1E) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10a + 4) = *(Block8 *)((char *)local_8h + 4);
            for (local_Cj = 0; local_Cj < 4; local_Cj++) {
                local_10a = (S_00589CA8_m10 *)(func_005BEBC0((int)func_0058A599) * 32 + (int)&D_00BECDC8[0].f00);
                local_10a->f00 = 0;
                local_10a->f0E = 0;
                local_10a->f0C = 0;
                local_10a->f10 = local_Cj * 0x800 / 4;
                *(Block8 *)((char *)local_10a + 4) = *(Block8 *)((char *)local_8h + 4);
            }
            local_10a = (S_00589CA8_m10 *)(func_005BEBC0((int)func_0058A932) * 32 + (int)&D_00BECDC8[0].f00);
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_8h + 4)), 385);
        }
        if (local_8h->f02 == 39) {
            func_005C00C8(local_8h->f00);
            local_8h->f00 = 0xffff;
            if (D_008A9FC8 >= 0) {
                func_00429868(D_008A9FC8);
                D_008A9FC8 = -1;
            }
        }
        local_8h->f02++;
    }
}

/* @draft 0x00589F1E ff7 func_00589F1E */
void func_00589F1E(void)
{
    int unused_1Cg[2];
    int local_14g;
    int local_10e;
    S_00589F1E_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_00589F1E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = local_Cg->f02;
    if (local_8g < 10) {
        local_4i = local_8g * 0x5dc / 10;
        local_14g = 0;
        local_10e = 0;
    } else {
        local_8g -= 10;
        if (local_8g < 5) {
            local_4i = 0x5dc;
            local_14g = 0;
            local_10e = 0;
        } else {
            local_8g -= 5;
            if (local_8g < 5) {
                local_4i = local_8g * -0x5dc / 5 + 0x5dc;
                local_14g = -local_Cg->f02 * 512;
                local_10e = local_8g * 512 / 5;
            } else {
                local_8g -= 5;
                if (local_8g < 15) {
                    local_4i = 0;
                    local_14g = -local_Cg->f02 * 512;
                    local_10e = 512;
                } else {
                    local_8g -= 15;
                    if (local_8g < 10) {
                        local_4i = 0;
                        local_14g = -local_Cg->f02 * 512;
                        local_10e = local_8g * -512 / 10 + 512;
                    } else {
                        local_Cg->f00 = 0xffff;
                        return;
                    }
                }
            }
        }
    }
    func_0058A36D(local_4i, local_14g, local_10e);
    func_0058A0A6(D_00BA9C88, D_00BA9C8A);
    if (!D_00DB2454) {
        local_Cg->f02++;
    }
}

/* @draft 0x0058A0A6 ff7 func_0058A0A6 */
void func_0058A0A6(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        for (local_8a = 0; local_8a < 16; local_8a++) {
            *(s16 *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + D_00BAA374 * 40 + 24) = *(s16 *)*(int *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96) + arg0;
            *(s16 *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + D_00BAA374 * 40 + 26) = *(s16 *)((char *)*(int *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96) + 2) + arg1;
            *(s16 *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + D_00BAA374 * 40 + 32) = *(s16 *)*(int *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + 4) + arg0;
            *(s16 *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + D_00BAA374 * 40 + 34) = *(s16 *)((char *)*(int *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + 4) + 2) + arg1;
            *(s16 *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + D_00BAA374 * 40 + 40) = *(s16 *)*(int *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + 8) + arg0;
            *(s16 *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + D_00BAA374 * 40 + 42) = *(s16 *)((char *)*(int *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + 8) + 2) + arg1;
            *(s16 *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + D_00BAA374 * 40 + 48) = *(s16 *)*(int *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + 12) + arg0;
            *(s16 *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + D_00BAA374 * 40 + 50) = *(s16 *)((char *)*(int *)((char *)D_00BA3C88 + local_4i * 1536 + local_8a * 96 + 12) + 2) + arg1;
            ((int (*)(int, int))func_006669F7)(0x3f733333, *(int *)&D_00BA3C80);
            func_00666D6A(11, 4, func_00429924(D_008A9FC8));
            func_00666D6A(11, 1, func_00429924(D_008A9FC8));
            func_00669EEE((S_00669EEE_m64 *)((int)&D_00BA3C88[0].f00 + local_4i * 0x600 + local_8a * 96 + D_00BAA374 * 40 + 16));
        }
    }
}

/* @draft 0x0058A36D ff7 func_0058A36D */
void func_0058A36D(int arg0, int arg1, int arg2)
{
    int local_38j;
    int local_34h;
    int unused_30c;
    int local_2Ci;
    int local_28g;
    int local_24d;
    int local_20e;
    int local_1Cf;
    int local_18p;
    P_009E5084 *local_14a;
    int unused_10j;
    int local_Cj;
    S_004A9F41_10 *local_8h;
    int local_4i;

    local_14a = (P_009E5084 *)func_00660AC0(0);
    local_8h = (S_004A9F41_10 *)((int)local_14a + 8);
    local_24d = (int)local_8h + 4;
    D_008A9FEA = func_006615D2() * 4;
    func_006615B1((int *)(int)&local_1Cf, (int *)(int)&local_2Ci);
    local_1Cf = D_00BA9C8C;
    local_2Ci = D_00BA9C94;
    func_00663133((S_00663133_8 *)D_008A9FD0);
    func_006631C7((S_00660E0B_8 *)D_008A9FD0);
    for (local_18p = 0; local_18p < 16; local_18p++) {
        local_34h = D_008A9FC4 * local_18p / 16;
        for (local_20e = 0; local_20e < 16; local_20e++) {
            local_14a->f00 = local_34h * func_00661FF8((local_20e << 12) / 16) >> 12;
            local_14a->f02 = local_34h * func_00661FBD((local_20e << 12) / 16) >> 12;
            local_14a->f04 = arg0 * *(int *)((char *)D_00BA9F30 + local_18p * 64 + local_20e * 4) >> 12;
            func_00662D3E(local_14a, local_8h, (P_00A21A58 *)(int)&local_4i, (int *)(int)&local_Cj);
            if (arg2) {
                local_8h->f00 -= local_1Cf;
                local_8h->f02 -= local_2Ci;
                local_28g = func_006631F6(local_8h->f00 * local_8h->f00 + local_8h->f02 * local_8h->f02);
                local_38j = (func_00661FF8(local_28g * 100 + arg1) * arg2 >> 12) + 0x1000;
                local_8h->f00 = (local_8h->f00 * local_38j >> 12) + local_1Cf;
                local_8h->f02 = (local_8h->f02 * local_38j >> 12) + local_2Ci;
            }
            *(s16 *)((char *)D_00BA3840 + local_18p * 64 + local_20e * 4) = local_8h->f00 - local_1Cf;
            *(s16 *)((char *)D_00BA3840 + local_18p * 64 + local_20e * 4 + 2) = local_8h->f02 - local_2Ci;
        }
    }
}

/* @draft 0x0058A599 ff7 func_0058A599 */
void func_0058A599(void)
{
    P_00A21A58 *local_34k;
    S_00660E0B_8 *local_30;
    S_00663133_8 *local_2Cl;
    int local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    S_0058A599_m18 *local_18c;
    P_009E5084 *local_14a;
    int local_10n;
    int local_Cj;
    S_004A9F41_10 *local_8h;
    int local_4i;

    local_18c = (S_0058A599_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A9FF0 = func_00688985(1, D_00BAA378);
    D_008A9FF4 = func_00688945(1, D_00BAA378);
    local_34k = func_00660AC0(0);
    local_14a = (P_009E5084 *)((int)local_34k + 8);
    local_2Cl = (S_00663133_8 *)((int)local_14a + 8);
    local_8h = (S_004A9F41_10 *)((int)local_2Cl + 30);
    local_30 = (S_00660E0B_8 *)((int)local_8h + 4);
    local_Cj = local_18c->f02;
    if (local_Cj < 10) {
        D_008A9FFA = local_Cj * 128 / 10;
        D_008A9FF9 = D_008A9FFA;
        D_008A9FF8 = D_008A9FF9;
        local_10n = local_Cj * 1000 / 10;
    } else {
        local_Cj -= 10;
        if (local_Cj < 25) {
            D_008A9FFA = 128;
            D_008A9FF9 = D_008A9FFA;
            D_008A9FF8 = D_008A9FF9;
            local_10n = 1000;
        } else {
            local_Cj -= 25;
            if (local_Cj < 10) {
                D_008A9FFA = local_Cj * -128 / 10 + 128;
                D_008A9FF9 = D_008A9FFA;
                D_008A9FF8 = D_008A9FF9;
                local_10n = local_Cj * 0xfa0 / 10 + 1000;
            } else {
                local_18c->f00 = 0xffff;
                return;
            }
        }
    }
    func_006615B1((int *)(int)&local_24d, (int *)(int)&local_28f);
    if (D_00BAA370 && D_00BF7628 == 2) {
        local_24d = D_00BA9C90 >> 1;
    } else {
        local_24d = D_00BA9C90;
    }
    local_28f = D_00BA9C98;
    func_00662598((P_009E5084 *)((int)local_18c + 12), (S_005D2B8F_C *)local_2Cl);
    local_2Cl->f12 = 0;
    local_2Cl->f16 = 0;
    local_2Cl->f1A = func_006615D2() * 5;
    for (local_20e = 0; local_20e < 16; local_20e++) {
        func_00663133(local_2Cl);
        func_006631C7((S_00660E0B_8 *)local_2Cl);
        local_14a->f00 = func_00661FF8((local_20e << 12) / 16) * local_10n >> 12;
        local_14a->f02 = func_00661FF8((local_20e << 14) / 16) * local_10n >> 15;
        local_14a->f04 = func_00661FBD((local_20e << 12) / 16) * local_10n >> 12;
        func_00662D3E(local_14a, local_8h, (P_00A21A58 *)(int)&local_1Ce, (int *)(int)&local_4i);
        local_30->f12 = local_8h->f00 - D_00BA9C8C + (D_00BA9C88 / 2 - local_24d) * 5;
        local_30->f16 = local_8h->f02 - D_00BA9C94 + (D_00BA9C8A / 2 - local_28f) * 5;
        local_30->f1A = local_2Cl->f1A;
        func_00663133((S_00663133_8 *)D_008AA008);
        func_006631C7(local_30);
        D_00BA9C9C = func_005D1F6B((S_005D1F6B_8 *)&D_008A9FF0, D_00BD27D8 + 0x4088, 0, D_00BA9C9C);
    }
    if (!D_00DB2454) {
        if (local_18c->f02 < 35) {
            local_18c->f0C += 16;
            local_18c->f0E += 192;
            local_18c->f10 += 64;
        }
        local_18c->f02++;
    }
}

/* @draft 0x0058A932 ff7 func_0058A932 */
void func_0058A932(void)
{
    S_00663133_8 *local_18;
    int local_14g;
    int local_10e;
    P_009E5084 *local_Cg;
    S_0058A932_m8 *local_8g;
    int local_4i;

    local_8g = (S_0058A932_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008AA028 = func_00688985(0, D_00BAA378);
    D_008AA02C = func_00688945(0, D_00BAA378);
    local_18 = (S_00663133_8 *)func_00660AC0(0);
    local_Cg = (P_009E5084 *)((int)local_18 + 30);
    local_4i = local_8g->f02;
    if (local_4i < 10) {
        D_008AA032 = local_4i * 128 / 10;
        D_008AA031 = D_008AA032;
        D_008AA030 = D_008AA031;
        D_008AA033 = 46;
    } else {
        local_4i -= 10;
        if (local_4i < 25) {
            *(int *)&D_008AA030 = 0x2c808080;
        } else {
            local_4i -= 25;
            if (local_4i < 10) {
                D_008AA032 = local_4i * -128 / 10 + 128;
                D_008AA031 = D_008AA032;
                D_008AA030 = D_008AA031;
                D_008AA033 = 46;
            } else {
                local_8g->f00 = 0xffff;
                return;
            }
        }
    }
    func_006615B1((int *)(int)&local_10e, (int *)(int)&local_14g);
    if (D_00BAA370 && D_00BF7628 == 2) {
        local_10e = D_00BA9C90 >> 1;
    } else {
        local_10e = D_00BA9C90;
    }
    local_14g = D_00BA9C98;
    local_Cg->f00 = 0;
    local_Cg->f02 = 0;
    local_Cg->f04 = local_8g->f02 * 256;
    func_00662598(local_Cg, (S_005D2B8F_C *)local_18);
    func_00662E50((S_005D2B8F_C *)local_18, (P_00A97BB4 *)D_008AA038);
    local_18->f12 = (D_00BA9C88 / 2 - local_10e) * 2;
    local_18->f16 = (D_00BA9C8A / 2 - local_14g) * 2;
    local_18->f1A = func_006615D2() * 2;
    func_00663133(local_18);
    func_006631C7((S_00660E0B_8 *)local_18);
    D_00BA9C9C = func_005D1F6B((S_005D1F6B_8 *)&D_008AA028, D_00BD27D8 + 0x4084, 0, D_00BA9C9C);
    local_Cg->f04 = local_Cg->f04 / 12;
    func_00662598(local_Cg, (S_005D2B8F_C *)local_18);
    func_00662E50((S_005D2B8F_C *)local_18, (P_00A97BB4 *)D_008AA048);
    func_00663133(local_18);
    D_00BA9C9C = func_005D1F6B((S_005D1F6B_8 *)&D_008AA028, D_00BD27D8 + 0x4084, 0, D_00BA9C9C);
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x0058ABC9 ff7 func_0058ABC9 */
void func_0058ABC9(void)
{
    S_0058ABC9_m4 *local_4i;

    local_4i = (S_0058ABC9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0058AC29((P_009E5084 *)((int)local_4i + 4), (S_004A9F41_10 *)&D_00BA9C88);
    local_4i->f02 ^= 1;
    if (D_00BF756C <= 1) {
        func_005BFBD5(0, 4);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0058AC29 ff7 func_0058AC29 */
void func_0058AC29(P_009E5084 *arg0, S_004A9F41_10 *arg1)
{
    int local_8a;
    int local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00662D3E(arg0, arg1, (P_00A21A58 *)(int)&local_4i, (int *)(int)&local_8a);
    D_00BA3C80 = func_00660AF4();
    D_00BA3C84 = func_00660AE7();
    if (arg1->f00 < *(int *)&D_0099C3FC + D_00BA9F28) {
        arg1->f00 = *(int *)&D_0099C3FC + D_00BA9F28;
    } else if (arg1->f00 > D_0099D7B8 - D_00BA9F28) {
        arg1->f00 = D_0099D7B8 - D_00BA9F28;
    }
    if (arg1->f02 < *(int *)&D_0099C400 + D_00BA9F28) {
        arg1->f02 = *(int *)&D_0099C400 + D_00BA9F28;
    } else if (arg1->f02 > D_0099E848 - D_00BA9F28) {
        arg1->f02 = D_0099E848 - D_00BA9F28;
    }
}

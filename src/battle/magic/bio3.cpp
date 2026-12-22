#include "game.h"

/* @draft 0x005A2DD0 ff7 func_005A2DD0 */
void func_005A2DD0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC71BC) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_008E3980;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/BIO3", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC71BC, local_18e);
    }
}

/* @draft 0x005A2E60 ff7 func_005A2E60 */
void func_005A2E60(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    func_005A2DD0();
    local_4i = func_00688905(0, D_00BC71BC);
    if (local_4i) {
        D_00BC71B8 = 0;
        func_006735AA((int)func_005A2EB4, local_4i->f04);
    }
    func_005A2F10(arg0, arg1);
}

/* @draft 0x005A2EB4 ff7 func_005A2EB4 */
void func_005A2EB4(int arg0, int arg1, S_005A2EB4_10 *arg2)
{
    S_005A2EB4_m8 *local_8a;
    int local_4i;

    local_4i = D_008DFB40[D_00BC71B8];
    local_8a = (S_005A2EB4_m8 *)(local_4i + arg0 * 8);
    arg2->f00 = (float)local_8a->f00;
    arg2->f04 = (float)local_8a->f02;
    arg2->f08 = (float)local_8a->f04;
}

/* @draft 0x005A2F10 ff7 func_005A2F10 */
void func_005A2F10(int arg0, int arg1)
{
    int unused_Cp[3];

    func_005BFCAE(arg0, arg1, 0, (int)func_005A2F4A);
    func_005BFF63(32, func_005C00A2(arg0), 90);
}

/* @draft 0x005A2F4A ff7 func_005A2F4A */
void func_005A2F4A(int arg0)
{
    S_005A2F4A_m4 *local_4i;

    local_4i = (S_005A2F4A_m4 *)(func_005BEBC0((int)func_005A2FAF) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
    local_4i->f10 = func_005BFF24(arg0);
}

/* @draft 0x005A2FAF ff7 func_005A2FAF */
void func_005A2FAF(void)
{
    S_005A2FAF_mC *local_Cb;
    int unused_8g;
    S_005A2FAF_m4 *local_4i;

    local_4i = (S_005A2FAF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_Cb = (S_005A2FAF_mC *)(func_005BEBC0((int)func_005A3CFA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 8) = *(Block8 *)((char *)local_4i + 8);
            local_Cb->f10 = local_4i->f10;
        }
        if (local_4i->f02 >= 0 && (local_4i->f02 < 8 && !(local_4i->f02 % 2))) {
            local_Cb = (S_005A2FAF_mC *)(func_005BEBC0((int)func_005A319C) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f00 = local_4i->f02 / 2;
            local_Cb->f08 = local_4i->f08 + rand() % 0x800 + (-0x400);
            local_Cb->f0A = local_4i->f0A + rand() % 0x800 + (-0x400);
            local_Cb->f0C = local_4i->f0C + rand() % 0x800 + (-0x400);
            local_Cb->f10 = local_4i->f10;
        }
        if (!local_4i->f02) {
            local_Cb = (S_005A2FAF_mC *)(func_005BEBC0((int)func_005A3EFC) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 8) = *(Block8 *)((char *)local_4i + 8);
            local_Cb->f10 = local_4i->f10;
        }
        if (local_4i->f02 == 30) {
            func_005C00C8(local_4i->f04);
        }
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* WHAT IT DOES: Draws one mesh of the bio3 effect with a surface that ripples.
 * HOW: As in bio2, with a larger swing, 10 frames to close, and the size multiplied by f10 of
 *      the slot and held to 0x7FFF. The second axis has a height of 0: the function is still
 *      called and its result multiplied by 0.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x005A319C ff7 func_005A319C */
void func_005A319C(void)
{
    S_005A319C_m1C *local_1Ck;
    int local_18f;
    S_005A319C_m14 *local_14d;
    int local_10c;
    int local_Ch;
    S_005A319C_m8 *local_8g;
    int local_4i;

    local_8g = (S_005A319C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E3A98 = (func_00661FF8((local_8g->f02 + local_8g->f00 * 3) * 273) * 512 >> 12) + 0x1200;
    D_008E3AA0 = (func_00661FF8((local_8g->f02 + local_8g->f00 * 3) * 409) * 512 >> 12) + 0x1200;
    local_4i = local_8g->f02;
    if (local_4i < 5) {
        D_008E3A98 = D_008E3A98 * local_8g->f02 / 5;
        D_008E3AA0 = D_008E3AA0 * local_8g->f02 / 5;
    } else {
        local_4i -= 5;
        if (local_4i < 20) {
        } else {
            local_4i -= 20;
            if (local_4i < 10) {
                D_008E3A98 = D_008E3A98 * (10 - local_4i) / 10;
                D_008E3AA0 = D_008E3AA0 * (10 - local_4i) / 10;
            } else {
                local_8g->f00 = 0xffff;
                return;
            }
        }
    }
    local_Ch = D_008E3A98 * local_8g->f10 >> 12;
    D_008E3A98 = local_Ch <= 0x7fff ? local_Ch : 0x7fff;
    local_Ch = D_008E3AA0 * local_8g->f10 >> 12;
    D_008E3AA0 = local_Ch <= 0x7fff ? local_Ch : 0x7fff;
    local_14d = (S_005A319C_m14 *)(D_008E3A58[local_8g->f00] + 4);
    local_1Ck = (S_005A319C_m1C *)(D_008E3A68[local_8g->f00] + 4);
    local_18f = *(int *)D_008E3A58[local_8g->f00] / 8;
    for (local_10c = 0; local_10c < local_18f; local_10c++) {
        local_14d[local_10c].f00 = local_1Ck[local_10c].f00 + (func_00661FF8(local_10c * 500 + local_8g->f02 * 300) * 50 >> 12);
        local_14d[local_10c].f02 = local_1Ck[local_10c].f02 + (func_00661FBD(0) * 0 >> 12);
    }
    func_005D2A15((P_009E5084 *)((int)local_8g + 8), 0, (S_005D2B8F_C *)&D_008E3A98);
    func_00663133((S_00663133_8 *)&D_008E3A98);
    func_006631C7((S_00660E0B_8 *)&D_008E3A98);
    D_008E3A48 = (int *)D_008E3A58[local_8g->f00];
    func_00666D40();
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(D_008E3A78[local_8g->f00], D_00BC71BC));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(D_008E3A88[local_8g->f00], D_00BC71BC));
    D_00BC71B4 = func_005A34EE((S_005A34EE_8 *)&D_008E3A48, D_00BD27D8 + 112, 12, (int)D_00BC71B4);
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x005A34EE ff7 func_005A34EE */
S_005A34EE_m34 *func_005A34EE(S_005A34EE_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_005A34EE_m48 *local_48j;
    int unused_44c;
    S_005A34EE_m40 *local_40i;
    int local_3Ci;
    S_005A34EE_m38 *local_38f;
    S_005A34EE_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_005A34EE_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_005A34EE_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_005A34EE_m40 *)func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = local_38f->f00 & 0x19f | arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_38f + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_38f + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f14);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch > 0) {
                local_40i->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_4Cl);
                local_40i->f0C = local_38f->f08;
                local_40i->f14 = local_38f->f0C;
                local_40i->f1C = *(s16 *)((char *)local_38f + 14);
                local_40i->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24c[0] = local_38f->f06 & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_40i + 4));
                        *(u8 *)((char *)local_40i + 7) = 36;
                    } else {
                        local_40i->f04 = local_24c[0];
                    }
                } else {
                    local_40i->f04 = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_40i + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40i);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48j = (S_005A34EE_m48 *)local_40i;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_48j->f00 = 0x9000000;
                local_48j->f0C = local_38f->f08;
                local_48j->f14 = local_38f->f0C;
                local_48j->f1C = *(s16 *)((char *)local_38f + 14);
                local_48j->f24 = local_38f->f10;
                local_48j->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24c[0] = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_48j + 4));
                        *(u8 *)((char *)local_48j + 7) = 44;
                    } else {
                        local_48j->f04 = local_24c[0];
                    }
                } else {
                    local_24c[0] = arg0->f0A & 0xff;
                    local_48j->f04 = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_48j + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48j);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28b = (S_005A34EE_m28 *)local_48j;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                local_28b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_4Cl);
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_28b + 4), (P_00A76A28 *)((int)local_28b + 12), (P_00A76A28 *)((int)local_28b + 20));
                } else {
                    local_28b->f04 = local_38f->f08;
                    local_28b->f0C = local_38f->f0C;
                    local_28b->f14 = local_38f->f10;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_28b + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_28b);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34 = (S_005A34EE_m34 *)local_28b;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_34->f00 = 0x8000000;
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_34 + 4), (P_00A76A28 *)((int)local_34 + 12), (P_00A76A28 *)((int)local_34 + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_38f + 20), arg0->f0A, (P_00A76A28 *)((int)local_34 + 28));
                } else {
                    local_34->f04 = local_38f->f08;
                    local_34->f0C = local_38f->f0C;
                    local_34->f14 = local_38f->f10;
                    local_34->f1C = *(int *)((char *)local_38f + 20);
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_34 + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_34);
            }
        }
        *(int *)&local_38f += 24;
    }
    return local_34;
}

/* @draft 0x005A3CFA ff7 func_005A3CFA */
void func_005A3CFA(void)
{
    int local_28k;
    int unused_24c;
    P_00A21A58 *local_20g;
    int unused_1Cb[2];
    S_005A3CFA_m14 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    P_00A97BB4 *local_4i;

    local_14b = (S_005A3CFA_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E3AB8 = func_00688905(0, D_00BC71BC);
    local_20g = func_00660AC0(0);
    local_4i = (P_00A97BB4 *)((int)local_20g + 30);
    local_Ci = (func_00661FF8(local_14b->f02 * 273) * 256 >> 13) + 0xe80;
    local_8h = local_14b->f02;
    if (local_8h < 10) {
        local_10 = (local_8h << 12) / 10;
    } else {
        local_8h -= 10;
        if (local_8h < 20) {
            local_10 = 0x1000;
        } else {
            local_8h -= 20;
            if (local_8h < 10) {
                local_10 = local_8h * -0x1000 / 10 + 0x1000;
            } else {
                local_14b->f00 = 0xffff;
                return;
            }
        }
    }
    local_Ci = (local_Ci * local_10 >> 12) * local_14b->f10 >> 12;
    if (local_Ci < 0x7fff) {
        local_28k = local_Ci;
    } else {
        local_28k = 0x7fff;
    }
    local_4i->f08 = local_28k;
    local_4i->f04 = local_28k;
    local_4i->f00 = local_28k;
    if (!D_00DB2454) {
        D_00BC71B8 = local_14b->f02 & 0xf;
        func_006735AA((int)func_005A2EB4, D_008E3AB8->f04);
    }
    D_008E3ADA = local_14b->f08;
    D_008E3ADE = local_14b->f0A;
    D_008E3AE2 = local_14b->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008E3AC8, (S_00660E0B_8 *)local_20g);
    func_00662E50((S_005D2B8F_C *)local_20g, local_4i);
    func_00663133((S_00663133_8 *)local_20g);
    func_006631C7((S_00660E0B_8 *)local_20g);
    D_00BC71B4 = (S_005A34EE_m34 *)func_005D1B14((S_005D1B14_8 *)&D_008E3AB8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BC71B4);
    if (!D_00DB2454) {
        local_14b->f02++;
    }
}

/* @draft 0x005A3EFC ff7 func_005A3EFC */
void func_005A3EFC(void)
{
    S_005A3EFC_mC *local_Cb;
    int local_8;
    S_005A3EFC_m4 *local_4i;

    local_4i = (S_005A3EFC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 1)) {
            local_Cb = (S_005A3EFC_mC *)(func_005BEBC0((int)func_005A404D) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f08 = local_4i->f08 + ((rand() % 0x7d0 - 1000) * local_4i->f10 >> 12);
            local_Cb->f0A = 0;
            local_Cb->f0C = local_4i->f0C + ((rand() % 0x7d0 - 1000) * local_4i->f10 >> 12);
            local_8 = (rand() % 0xa00 + 0x1000) * local_4i->f10 >> 12;
            local_Cb->f10 = local_8 < 0x8000 ? local_8 : 0x7fff;
            local_Cb->f12 = rand() % 140 + 10;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A404D ff7 func_005A404D */
void func_005A404D(void)
{
    S_005A404D_m8 *local_8a;
    int local_4i;

    local_8a = (S_005A404D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E3AF8 = func_00688985(1, D_00BC71BC);
    D_008E3AFC = func_00688945(1, D_00BC71BC);
    local_4i = local_8a->f02;
    if (local_4i < 10) {
        D_008E3B00 = 0x2c808080;
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            D_008E3B03 = 46;
            D_008E3B02 = local_4i * -128 / 10 + 128;
            D_008E3B01 = D_008E3B02;
            *(u8 *)&D_008E3B00 = D_008E3B01;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    D_008E3B04 = local_8a->f02 % 7;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), local_8a->f10, 0);
    D_00BC71B4 = (S_005A34EE_m34 *)func_005D1F6B((S_005D1F6B_8 *)&D_008E3AF8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BC71B4);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f0A -= local_8a->f12;
    }
}

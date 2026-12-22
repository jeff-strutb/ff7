#include "game.h"

/* @draft 0x005A5490 ff7 func_005A5490 */
void func_005A5490(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC71EC) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_008E7BF0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/BIO2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC71EC, local_18e);
    }
}

/* @draft 0x005A5520 ff7 func_005A5520 */
void func_005A5520(int arg0, int arg1)
{
    func_005A5490();
    func_005A553A(arg0, arg1);
}

/* @draft 0x005A553A ff7 func_005A553A */
void func_005A553A(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_005A5556);
}

/* @draft 0x005A5556 ff7 func_005A5556 */
void func_005A5556(int arg0, s16 arg1)
{
    S_005A5556_m4 *local_4i;

    local_4i = (S_005A5556_m4 *)(func_005BEBC0((int)func_005A55C1) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
    func_005BFF63(32, 64, 90);
}

/* @draft 0x005A55C1 ff7 func_005A55C1 */
void func_005A55C1(void)
{
    S_005A55C1_m18 *local_18i;
    int unused_14o[2];
    S_005A55C1_mC *local_Ch;
    int unused_8l[2];

    local_Ch = (S_005A55C1_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_Ch->f02 >= 0 && (local_Ch->f02 < 8 && !(local_Ch->f02 % 2))) {
            local_18i = (S_005A55C1_m18 *)(func_005BEBC0((int)func_005A5813) * 32 + (int)&D_00BECDC8[0].f00);
            local_18i->f00 = local_Ch->f02 / 2;
            local_18i->f08 = local_Ch->f08 + rand() % 0x640 + (-800);
            local_18i->f0A = local_Ch->f0A + rand() % 0x640 + (-800);
            local_18i->f0C = local_Ch->f0C + rand() % 0x640 + (-800);
        }
        if (local_Ch->f02 >= 0 && (local_Ch->f02 < 20 && !(local_Ch->f02 % 2))) {
            local_18i = (S_005A55C1_m18 *)(func_005BEBC0((int)func_005A62FE) * 32 + (int)&D_00BECDC8[0].f00);
            local_18i->f08 = local_Ch->f08 + rand() % 0x4b0 + (-600);
            local_18i->f0A = local_Ch->f0A + rand() % 0x4b0 + (-600);
            local_18i->f0C = local_Ch->f0C + rand() % 0x4b0 + (-600);
            local_18i->f10 = rand() % 0x1000 + 0x1000;
        }
        if (!local_Ch->f02) {
            local_18i = (S_005A55C1_m18 *)(func_005BEBC0((int)func_005A63C1) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18i + 8) = *(Block8 *)((char *)local_Ch + 8);
        }
        if (local_Ch->f02 == 20) {
            func_005C00C8(local_Ch->f04);
        }
        if (local_Ch->f02 == 20) {
            local_Ch->f00 = 0xffff;
        }
        local_Ch->f02++;
    }
}

/* WHAT IT DOES: Draws one mesh of the bio effect with a surface that ripples.
 * HOW: The size swings with a sine for each axis, grows in 5 frames, stays 20, and closes in 5.
 *      Each point is its rest place (D_008E7CD8) plus a sine by its number and the frame. The
 *      second axis has the same shape with a height of 0: the function is still called and its
 *      result multiplied by 0.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x005A5813 ff7 func_005A5813 */
void func_005A5813(void)
{
    S_005A5813_m18 *local_18;
    int local_14g;
    S_005A5813_m10 *local_10e;
    int local_Cg;
    S_005A5813_m8 *local_8g;
    int local_4i;

    local_8g = (S_005A5813_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E7D08 = (func_00661FF8((local_8g->f02 + local_8g->f00 * 3) * 273) * 80 >> 12) + 0x1000;
    D_008E7D10 = (func_00661FF8((local_8g->f02 + local_8g->f00 * 3) * 409) * 80 >> 12) + 0x1000;
    local_4i = local_8g->f02;
    if (local_4i < 5) {
        D_008E7D08 = D_008E7D08 * local_8g->f02 / 5;
        D_008E7D10 = D_008E7D10 * local_8g->f02 / 5;
    } else {
        local_4i -= 5;
        if (local_4i < 20) {
        } else {
            local_4i -= 20;
            if (local_4i < 5) {
                D_008E7D08 = D_008E7D08 * (5 - local_4i) / 5;
                D_008E7D10 = D_008E7D10 * (5 - local_4i) / 5;
            } else {
                local_8g->f00 = 0xffff;
                return;
            }
        }
    }
    local_10e = (S_005A5813_m10 *)(D_008E7CC8[local_8g->f00] + 4);
    local_18 = (S_005A5813_m18 *)(D_008E7CD8[local_8g->f00] + 4);
    local_14g = *(int *)D_008E7CC8[local_8g->f00] / 8;
    for (local_Cg = 0; local_Cg < local_14g; local_Cg++) {
        local_10e[local_Cg].f00 = local_18[local_Cg].f00 + (func_00661FF8(local_Cg * 500 + local_8g->f02 * 300) * 50 >> 12);
        local_10e[local_Cg].f02 = local_18[local_Cg].f02 + (func_00661FBD(0) * 0 >> 12);
    }
    func_005D2A15((P_009E5084 *)((int)local_8g + 8), 0, (S_005D2B8F_C *)&D_008E7D08);
    func_00663133((S_00663133_8 *)&D_008E7D08);
    func_006631C7((S_00660E0B_8 *)&D_008E7D08);
    D_008E7CB8 = (int *)D_008E7CC8[local_8g->f00];
    func_00666D40();
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(D_008E7CE8[local_8g->f00], D_00BC71EC));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(D_008E7CF8[local_8g->f00], D_00BC71EC));
    D_00BC71E8 = func_005A5AF2((S_005A5AF2_8 *)&D_008E7CB8, D_00BD27D8 + 112, 12, (int)D_00BC71E8);
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x005A5AF2 ff7 func_005A5AF2 */
S_005A5AF2_m34 *func_005A5AF2(S_005A5AF2_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_005A5AF2_m48 *local_48j;
    int unused_44c;
    S_005A5AF2_m40 *local_40i;
    int local_3Ci;
    S_005A5AF2_m38 *local_38f;
    S_005A5AF2_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_005A5AF2_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_005A5AF2_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_005A5AF2_m40 *)func_00666D07();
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
    local_48j = (S_005A5AF2_m48 *)local_40i;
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
    local_28b = (S_005A5AF2_m28 *)local_48j;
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
    local_34 = (S_005A5AF2_m34 *)local_28b;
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

/* @draft 0x005A62FE ff7 func_005A62FE */
void func_005A62FE(void)
{
    S_005A62FE_m4 *local_4i;

    local_4i = (S_005A62FE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E7D28 = func_00688985(0, D_00BC71EC);
    D_008E7D2C = func_00688945(0, D_00BC71EC);
    D_008E7D34 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), local_4i->f10, 0);
    D_00BC71E8 = (S_005A5AF2_m34 *)func_005D1F6B((S_005D1F6B_8 *)&D_008E7D28, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BC71E8);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 6) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A63C1 ff7 func_005A63C1 */
void func_005A63C1(void)
{
    S_005A63C1_m8 *local_8a;
    S_005A63C1_m4 *local_4i;

    local_4i = (S_005A63C1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 4)) {
            local_8a = (S_005A63C1_m8 *)(func_005BEBC0((int)func_005A64CA) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f08 = local_4i->f08 + rand() % 0x7d0 + (-1000);
            local_8a->f0A = 0;
            local_8a->f0C = local_4i->f0C + rand() % 0x7d0 + (-1000);
            local_8a->f10 = rand() % 0x500 + 0x1000;
            local_8a->f12 = rand() % 50 + 50;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A64CA ff7 func_005A64CA */
void func_005A64CA(void)
{
    S_005A64CA_m8 *local_8a;
    int local_4i;

    local_8a = (S_005A64CA_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E7D38 = func_00688985(1, D_00BC71EC);
    D_008E7D3C = func_00688945(1, D_00BC71EC);
    local_4i = local_8a->f02;
    if (local_4i < 10) {
        D_008E7D40 = 0x2c808080;
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            D_008E7D43 = 46;
            D_008E7D42 = local_4i * -128 / 10 + 128;
            D_008E7D41 = D_008E7D42;
            *(u8 *)&D_008E7D40 = D_008E7D41;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    D_008E7D44 = local_8a->f02 % 7;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), local_8a->f10, 0);
    D_00BC71E8 = (S_005A5AF2_m34 *)func_005D1F6B((S_005D1F6B_8 *)&D_008E7D38, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BC71E8);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f0A -= local_8a->f12;
    }
}

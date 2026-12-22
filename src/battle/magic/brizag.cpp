#include "game.h"

/* A colour with its code byte. The effects copy it as one record. */
#pragma pack(push, 1)
struct ColorCode {
    u8 r;
    u8 g;
    u8 b;
    u8 code;
};
#pragma pack(pop)

/* @draft 0x0057B5A0 ff7 func_0057B5A0 */
void func_0057B5A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA1EC0) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A5438;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/brizag", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA1EC0, local_18e);
    }
}

/* @draft 0x0057B630 ff7 func_0057B630 */
void func_0057B630(int arg0, int arg1)
{
    func_0057B5A0();
    func_0057B64A(arg0, arg1);
}

/* @draft 0x0057B64A ff7 func_0057B64A */
void func_0057B64A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_0057B682);
    D_00BA1EB0 = arg0;
}

/* @draft 0x0057B682 ff7 func_0057B682 */
void func_0057B682(void)
{
    S_0057B682_m14 *local_14i;
    int local_10d;
    int local_Cf;
    P_00A21A58 *local_8f;
    int local_4i;

    local_4i = 0;
    for (local_Cf = 0; local_4i < 10; local_4i++) {
        if (D_00BA1EB0 & 1 << local_4i) {
            local_Cf++;
            if (local_Cf == 1) {
                local_10d = local_4i;
            }
        }
    }
    local_14i = (S_0057B682_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = 0xffff;
    local_8f = func_00660AC0(0);
    local_8f->f00 = (int)D_008A3E10;
    local_8f->f14 = 10;
    local_8f->f18 = (P_00824EA0 *)12;
    if (local_Cf == 1) {
        local_14i = (S_0057B682_m14 *)(func_005BEBC0((int)func_0057BE3D) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(local_10d, D_00BD2828[local_10d].f2B, (P_00BADF18 *)((int)local_14i + 4));
        local_14i->f10 = D_00BD2828[local_10d].f12 + 256;
        if (local_14i->f10 > 0x66c) {
            local_14i->f10 = 0x66c;
        }
        local_14i->f1A = 0;
        local_14i->f18 = 0;
        func_0057B85C(local_8f);
        func_005BFF63(32, func_005C00A2(D_00BA1EB0), 121);
    } else {
        local_14i = (S_0057B682_m14 *)(func_005BEBC0((int)func_0057D80B) * 32 + (int)&D_00BECDC8[0].f00);
        func_005BFE39(D_00BA1EB0, (S_005BFE39_C *)((int)local_14i + 4));
        local_14i->f06 = 0xfb00;
        local_14i->f10 = 0x700;
        *(Block8 *)&D_00BA1EB8 = *(Block8 *)((char *)local_14i + 4);
        func_0057BB46(local_8f);
        func_005BFF63(41, func_005C00A2(D_00BA1EB0), 163);
    }
}

/* @draft 0x0057B85C ff7 func_0057B85C */
void func_0057B85C(P_00A21A58 *arg0)
{
    int local_8a;
    S_0057B8A8_m4 *local_4i;

    local_8a = arg0->f00 + 4;
    local_4i = (S_0057B8A8_m4 *)(local_8a + *(int *)arg0->f00);
    arg0->f24 = 0;
    local_4i++;
    local_4i = func_0057B8A8(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x0057B8A8 ff7 func_0057B8A8 */
S_0057B8A8_m4 *func_0057B8A8(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_2C;
    P_00824EA0 *local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    S_0057B8A8_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_0057B8A8_m4 *local_4i;

    local_2C = *arg2;
    local_1Ch = arg0->f24;
    local_28h = arg0->f18;
    local_4i = (S_0057B8A8_m4 *)((int)arg2 + 4);
    local_24f = (int)D_0049DA40 / arg0->f14;
    for (local_18b = 0; local_18b < local_2C; local_18b++) {
        local_14p = (S_0057B8A8_m14 *)(arg1 + local_4i->f00);
        local_8h = local_14p->f00;
        local_Cj = local_14p->f02;
        local_10a = local_14p->f04;
        local_14p = (S_0057B8A8_m14 *)(arg1 + local_4i->f02);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_0057B8A8_m14 *)(arg1 + local_4i->f04);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_8h /= 3;
        local_Cj /= 3;
        local_10a /= 3;
        D_00BA06B0[local_1Ch].f00 = local_8h;
        D_00BA06B0[local_1Ch].f02 = local_Cj;
        D_00BA06B0[local_1Ch].f04 = local_10a;
        local_Cj += 0x898;
        local_Cj = local_Cj * local_Cj / local_24f;
        D_00BA06B0[local_1Ch].f06 = local_Cj;
        D_00BA06B0[local_1Ch].f0E = 0;
        D_00BA06B0[local_1Ch].f0C = 0;
        D_00BA06B0[local_1Ch].f0A = 0;
        D_00BA06B0[local_1Ch].f08 = 0;
        local_20g = rand();
        if (local_20g & 0x800) {
            D_00BA06B0[local_1Ch].f10 = (local_20g & 7) * 12;
        } else {
            D_00BA06B0[local_1Ch].f10 = -((local_20g & 7) * 12);
        }
        D_00BA06B0[local_1Ch].f12 = 0;
        if (local_20g & 0x204080) {
            D_00BA06B0[local_1Ch].f14 = (local_20g >> 3 & 7) * 12;
        } else {
            D_00BA06B0[local_1Ch].f14 = -((local_20g >> 3 & 7) * 12);
        }
        D_00BA06B0[local_1Ch].f16 = -((local_Cj + (int)local_28h) * ((local_20g & 3) + 2));
        local_1Ch++;
        *(int *)&local_4i += 20;
    }
    arg0->f24 = local_1Ch;
    return local_4i;
}

/* @draft 0x0057BB46 ff7 func_0057BB46 */
void func_0057BB46(P_00A21A58 *arg0)
{
    int local_8a;
    S_0057BB92_m4 *local_4i;

    local_8a = arg0->f00 + 4;
    local_4i = (S_0057BB92_m4 *)(local_8a + *(int *)arg0->f00);
    arg0->f24 = 0;
    local_4i++;
    local_4i = func_0057BB92(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x0057BB92 ff7 func_0057BB92 */
S_0057BB92_m4 *func_0057BB92(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_20k;
    int local_1Cl;
    S_0057BB92_m18 *local_18g;
    int local_14e;
    S_0057BB92_m10 *local_10c;
    int local_Ch;
    S_0057BB92_m8 *local_8g;
    S_0057BB92_m4 *local_4i;

    local_20k = *arg2;
    local_14e = arg0->f24;
    local_4i = (S_0057BB92_m4 *)((int)arg2 + 4);
    for (local_Ch = 0; local_Ch < local_20k; local_Ch++) {
        local_8g = (S_0057BB92_m8 *)(arg1 + local_4i->f00);
        local_10c = (S_0057BB92_m10 *)(arg1 + local_4i->f02);
        local_18g = (S_0057BB92_m18 *)(arg1 + local_4i->f04);
        arg0->f78 = local_10c->f00 - local_18g->f00;
        arg0->f7C = local_10c->f02 - local_18g->f02;
        arg0->f80 = local_10c->f04 - local_18g->f04;
        arg0->f88 = local_8g->f00 - local_10c->f00;
        arg0->f8C = local_8g->f02 - local_10c->f02;
        arg0->f90 = local_8g->f04 - local_10c->f04;
        func_0066365F((P_00A97BB4 *)((int)arg0 + 120), (P_00A97BB4 *)((int)arg0 + 136), (P_00A21A58 *)((int)arg0 + 152));
        func_00663370((P_00A21A58 *)((int)arg0 + 152), (P_00A21A58 *)((int)arg0 + 152));
        D_00BA06B0[local_14e].f04 = 0;
        D_00BA06B0[local_14e].f02 = 0;
        D_00BA06B0[local_14e].f00 = 0;
        if (local_Ch < 128) {
            arg0->f98 = -arg0->f98;
            arg0->f9C = -arg0->f9C;
            arg0->fA0 = -arg0->fA0;
        }
        local_1Cl = rand() % 120 + 280;
        D_00BA06B0[local_14e].f08 = arg0->f98 * local_1Cl >> 12;
        D_00BA06B0[local_14e].f0A = arg0->f9C * local_1Cl >> 12;
        D_00BA06B0[local_14e].f0C = arg0->fA0 * local_1Cl >> 12;
        local_1Cl = rand() % 12 + 9;
        D_00BA06B0[local_14e].f10 = arg0->f98 * local_1Cl >> 12;
        D_00BA06B0[local_14e].f12 = arg0->f9C * local_1Cl >> 12;
        D_00BA06B0[local_14e].f14 = arg0->fA0 * local_1Cl >> 12;
        local_14e++;
        *(int *)&local_4i += 20;
    }
    arg0->f24 = local_14e;
    return local_4i;
}

/* @draft 0x0057BE3D ff7 func_0057BE3D */
void func_0057BE3D(void)
{
    int local_18;
    S_0057BE3D_m14 *local_14g;
    S_0057BE3D_m10 *local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14g = (S_0057BE3D_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_Cg = local_14g->f1A;
        if (local_14g->f02 == D_008A5F48[local_Cg] && local_Cg < 6) {
            local_4i = local_14g->f10;
            if (local_4i > 1000) {
                local_4i = 1000;
            }
            local_18 = (local_4i << 12) / 0x4e2;
            for (local_8g = 0; local_8g < 6; local_8g++) {
                if (local_Cg < 3) {
                    local_10e = (S_0057BE3D_m10 *)(func_005BEBC0((int)func_0057D606) * 32 + (int)&D_00BECDC8[0].f00);
                    local_10e->f14 = rand() % 0x7d0 + 0xfa0;
                    local_10e->f18 = D_008A5F58[local_Cg] + (local_10e->f14 & 3);
                    local_10e->f16 = local_10e->f14 / local_10e->f18;
                } else {
                    local_10e = (S_0057BE3D_m10 *)(func_005BEBC0((int)func_0057D43A) * 32 + (int)&D_00BECDC8[0].f00);
                    local_10e->f14 = rand() % 0x7d0 + 0xfa0;
                    local_10e->f16 = local_10e->f14 / (D_008A5F58[local_Cg] + (local_10e->f14 & 3));
                    local_10e->f18 = 24 - D_008A5F48[local_Cg];
                }
                *(Block8 *)((char *)local_10e + 4) = *(Block8 *)((char *)local_14g + 4);
                local_10e->f0C = D_008A5F28[local_8g] + D_008A5F68[local_Cg];
                local_10e->f0E = D_008A5F38[local_8g] + D_008A5F78[local_Cg];
                local_10e->f10 = local_18;
            }
            local_Cg++;
            local_14g->f1A = local_Cg;
        }
        if (local_14g->f02 == 24) {
            func_005BFAB7(1);
        } else if (local_14g->f02 == 26) {
            func_005BFBAC(4);
            if (local_14g->f18) {
                local_10e = (S_0057BE3D_m10 *)(func_005BEBC0((int)func_0057CC53) * 32 + (int)&D_00BECDC8[0].f00);
            } else {
                local_10e = (S_0057BE3D_m10 *)(func_005BEBC0((int)func_0057C14D) * 32 + (int)&D_00BECDC8[0].f00);
            }
            *(Block8 *)((char *)local_10e + 4) = *(Block8 *)((char *)local_14g + 4);
            local_10e->f10 = (local_14g->f10 << 12) / 1000;
            local_14g->f00 = 0xffff;
        }
        if (!local_14g->f18) {
            if (local_14g->f02 < 10) {
                D_00BF757A = 0;
                D_00BF7579 = D_00BF757A;
                D_00BF7578 = D_00BF7579;
                D_00BF757C = local_14g->f02 * 204;
            } else {
                D_00BF757C = 0x800;
            }
        }
        local_14g->f02++;
    }
}

/* @draft 0x0057C14D ff7 func_0057C14D */
void func_0057C14D(void)
{
    s16 local_4Cm[2];
    s16 local_48g;
    S_0057C14D_m44 *local_44h;
    S_0057C4B4_8 *local_40f;
    int local_3C;
    int local_38c[4];
    int local_28e[2];
    int local_20c[2];
    S_005D1B14_8 *local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    s16 local_4i;

    local_44h = (S_0057C14D_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662E1F(0, 0, 0);
    if (local_44h->f02 < 11) {
        local_4Cm[0] = 0;
        local_4Cm[1] = 0;
        local_48g = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_4Cm, (S_00663133_8 *)(int)local_38c);
        *(int *)((char *)local_28e + 2) = local_44h->f04;
        *(int *)((char *)local_28e + 6) = local_44h->f06;
        *(int *)((char *)local_20c + 2) = local_44h->f08;
        local_Cj = local_44h->f10;
        local_10n = local_Cj;
        local_14a = local_10n;
        func_00662E50((S_005D2B8F_C *)(int)local_38c, (P_00A97BB4 *)(int)&local_14a);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_38c, (S_00660E0B_8 *)(int)local_38c);
        func_00663133((S_00663133_8 *)(int)local_38c);
        func_006631C7((S_00660E0B_8 *)(int)local_38c);
        func_00666D40();
        if (local_44h->f02 < 8) {
            local_4i = 0x1000 - local_44h->f02 * 512;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0;
        }
        local_18p = (S_005D1B14_8 *)func_00660AC0(0);
        local_18p->f00 = func_00688905(1, D_00BA1EC0);
        local_18p->f04 = 136;
        local_18p->f08 = 0;
        local_18p->f0A = local_4i;
        local_18p->f0C = 32;
        local_18p->f0E = 0;
        D_00C10118 = func_005D1B14(local_18p, D_00BD27D8 + 112, 12, D_00C10118);
    } else {
        local_40f = (S_0057C4B4_8 *)func_00660AC0(0);
        local_40f->f00 = (int *)D_008A3E10;
        local_40f->f04 = D_00BD27D8 + 112;
        local_40f->f08 = 12;
        local_40f->f0C = (S_00669EEE_m64 *)func_00666D07();
        local_40f->f28 = 3;
        *(Block30 *)((char *)local_40f + 44) = *(Block30 *)D_00BEE1E0;
        local_40f->f70 = local_44h->f10;
        local_40f->f6C = local_40f->f70;
        local_40f->f68 = local_40f->f6C;
        *(Block8 *)((char *)local_40f + 168) = *(Block8 *)((char *)local_44h + 4);
        D_00C10118 = func_0057C44E(local_40f, local_44h->f02 - 5);
    }
    if (local_44h->f02 >= 23) {
        local_4i = 0x800 - (local_44h->f02 - 23) * 204;
        if (local_4i < 0) {
            local_4i = 0;
        }
    } else {
        local_4i = 0x800;
    }
    if (local_44h->f02 >= 33) {
        local_4i = 0;
        local_44h->f00 = 0xffff;
    }
    D_00BF757C = local_4i;
    if (D_00DB2454) {
    } else {
        if (local_44h->f02 == 15) {
            for (local_3C = 0; local_3C < 10; local_3C++) {
                if (D_00BA1EB0 & 1 << local_3C) {
                    func_005C00C8(local_3C);
                }
            }
        }
        local_44h->f02++;
    }
}

/* @draft 0x0057C44E ff7 func_0057C44E */
S_0044246C_m50 *func_0057C44E(S_0057C4B4_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f24 = 0;
    local_4i += 2;
    local_4i = func_0057C4B4(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x0057C4B4 ff7 func_0057C4B4 */
int *func_0057C4B4(S_0057C4B4_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_2C;
    int local_28h;
    int unused_24b;
    int local_20g;
    int local_1Ch;
    int local_18b;
    S_00669EEE_m64 *local_14p;
    int local_10a;
    S_0057C4B4_mC *local_Cj;
    int local_8h;
    int unused_4m;

    local_2C = *arg2;
    local_20g = arg0->f24;
    local_8h = 14 - arg0->f08;
    local_18b = arg0->f68;
    local_10a = arg0->f28;
    local_Cj = (S_0057C4B4_mC *)((int)arg2 + 4);
    local_14p = arg0->f0C;
    for (local_1Ch = 0; local_1Ch < local_2C; local_1Ch++, local_20g++, *(int *)&local_Cj += 20) {
        if (D_00BA06B0[local_20g].f0E >= local_10a + 7) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 208) = *(Block8 *)((char *)D_00BA06B0 + local_20g * 24);
        *(Block8 *)((char *)arg0 + 176) = *(Block8 *)((char *)arg1 + local_Cj->f00);
        arg0->fB0 -= arg0->fD0;
        arg0->fB2 -= arg0->fD2;
        arg0->fB4 -= arg0->fD4;
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_Cj->f02);
        arg0->fB8 -= arg0->fD0;
        arg0->fBA -= arg0->fD2;
        arg0->fBC -= arg0->fD4;
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_Cj->f04);
        arg0->fC0 -= arg0->fD0;
        arg0->fC2 -= arg0->fD2;
        arg0->fC4 -= arg0->fD4;
        arg0->f5C = (arg0->fD0 * local_18b >> 12) + arg0->fA8;
        arg0->f60 = (arg0->fD2 * local_18b >> 12) + arg0->fAA;
        arg0->f64 = (arg0->fD4 * local_18b >> 12) + arg0->fAC;
        if (D_00BA06B0[local_20g].f06 < arg3) {
            arg0->f60 += D_00BA06B0[local_20g].f12;
            if (!D_00DB2454) {
                D_00BA06B0[local_20g].f08 += D_00BA06B0[local_20g].f10;
                D_00BA06B0[local_20g].f0C += D_00BA06B0[local_20g].f14;
                D_00BA06B0[local_20g].f12 += D_00BA06B0[local_20g].f16;
                D_00BA06B0[local_20g].f0E++;
            }
        }
        func_0057C982((S_0057C982_8 *)(local_20g * 24 + (int)&D_00BA06B0[0].f08), (S_0057C982_C *)((int)arg0 + 74), (S_0057C982_10 *)((int)arg0 + 104));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 44), (char *)((int)arg0 + 74), (S_00660E0B_8 *)((int)arg0 + 74));
        func_00663133((S_00663133_8 *)((int)arg0 + 74));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 74));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 176), (P_00A488B4 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192));
        func_006674CD();
        local_14p->f00 = local_14p->f00 & 0xffffff | 0x6000000;
        local_14p->f07 = 48;
        if (D_00BA06B0[local_20g].f0E <= local_10a) {
            local_28h = 0;
        } else {
            local_28h = (D_00BA06B0[local_20g].f0E - local_10a) * 585;
        }
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_0066BDE1((S_0066BCF7_8 *)((int)local_Cj + 8), (S_0066BCF7_8 *)((int)local_Cj + 12), (S_0066BCF7_8 *)((int)local_Cj + 16), local_28h, (P_00A76A28 *)((int)local_14p + 4), (P_00A76A28 *)((int)local_14p + 12), (P_00A76A28 *)((int)local_14p + 20));
            local_14p->f07 = 50;
            func_00669EEE(local_14p);
        }
    }
    arg0->f24 = local_20g;
    arg0->f0C = local_14p;
    return (int *)local_Cj;
}

/* @draft 0x0057C982 ff7 func_0057C982 */
void func_0057C982(S_0057C982_8 *arg0, S_0057C982_C *arg1, S_0057C982_10 *arg2)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_4i = func_0057CBC8(arg0->f00);
    local_Ci = func_0057CBC8(arg0->f02);
    local_14b = func_0057CBC8(arg0->f04);
    local_8h = func_0057CB3A(arg0->f00);
    local_10 = -func_0057CB3A(arg0->f02);
    local_18e = func_0057CB3A(arg0->f04);
    local_1Cj = arg2->f00;
    local_20i = arg2->f04;
    local_24k = arg2->f08;
    arg1->f00 = (local_14b * local_Ci >> 12) * local_1Cj >> 12;
    arg1->f06 = ((local_18e * local_4i >> 12) - ((local_14b * local_10 >> 12) * local_8h >> 12)) * local_1Cj >> 12;
    arg1->f0C = ((local_18e * local_8h >> 12) + ((local_14b * local_10 >> 12) * local_4i >> 12)) * local_1Cj >> 12;
    arg1->f02 = (-local_18e * local_Ci >> 12) * local_20i >> 12;
    arg1->f08 = ((local_14b * local_4i >> 12) + ((local_18e * local_10 >> 12) * local_8h >> 12)) * local_20i >> 12;
    arg1->f0E = ((local_14b * local_8h >> 12) - ((local_18e * local_10 >> 12) * local_4i >> 12)) * local_20i >> 12;
    arg1->f04 = -local_10 * local_24k >> 12;
    arg1->f0A = (-local_Ci * local_8h >> 12) * local_24k >> 12;
    arg1->f10 = (local_Ci * local_4i >> 12) * local_24k >> 12;
}

/* @draft 0x0057CB3A ff7 func_0057CB3A */
int func_0057CB3A(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? (s16)(arg0 < 0x400 ? D_008A5720[arg0] : D_008A5720[0x800 - arg0]) : arg0 < 0xc00 ? -D_008A4720[arg0] : -D_008A5720[0x1000 - arg0];
}

/* @draft 0x0057CBC8 ff7 func_0057CBC8 */
int func_0057CBC8(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? arg0 < 0x400 ? D_008A5720[0x400 - arg0] : -D_008A4F20[arg0] : arg0 < 0xc00 ? -D_008A5720[0xc00 - arg0] : D_008A3F20[arg0];
}

/* @draft 0x0057CC53 ff7 func_0057CC53 */
void func_0057CC53(void)
{
    s16 local_4Cm[2];
    s16 local_48g;
    S_0057CC53_m44 *local_44h;
    S_0057CF48_8 *local_40f;
    int local_3C;
    int local_38c[4];
    int local_28e[2];
    int local_20c[2];
    S_005D1B14_8 *local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    s16 local_4i;

    local_44h = (S_0057CC53_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662E1F(0, 0, 0);
    if (local_44h->f02 < 2) {
        local_4Cm[0] = 0;
        local_4Cm[1] = 0;
        local_48g = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_4Cm, (S_00663133_8 *)(int)local_38c);
        *(int *)((char *)local_28e + 2) = local_44h->f04;
        *(int *)((char *)local_28e + 6) = local_44h->f06;
        *(int *)((char *)local_20c + 2) = local_44h->f08;
        local_Cj = local_44h->f10;
        local_10n = local_Cj;
        local_14a = local_10n;
        func_00662E50((S_005D2B8F_C *)(int)local_38c, (P_00A97BB4 *)(int)&local_14a);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_38c, (S_00660E0B_8 *)(int)local_38c);
        func_00663133((S_00663133_8 *)(int)local_38c);
        func_006631C7((S_00660E0B_8 *)(int)local_38c);
        if (local_44h->f02 < 2) {
            local_4i = 0x1000 - local_44h->f02 * 0x800;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0;
        }
        local_18p = (S_005D1B14_8 *)func_00660AC0(0);
        local_18p->f00 = func_00688905(1, D_00BA1EC0);
        local_18p->f04 = 136;
        local_18p->f08 = 0;
        local_18p->f0A = local_4i;
        local_18p->f0C = 32;
        local_18p->f0E = 0;
        D_00C10118 = func_005D1B14(local_18p, D_00BD27D8 + 112, 12, D_00C10118);
    } else {
        func_00666D40();
        local_40f = (S_0057CF48_8 *)func_00660AC0(0);
        local_40f->f00 = (int *)D_008A3E10;
        local_40f->f04 = D_00BD27D8 + 112;
        local_40f->f08 = 12;
        local_40f->f0C = (S_0044246C_m50 *)func_00666D07();
        *(Block30 *)((char *)local_40f + 44) = *(Block30 *)D_00BEE1E0;
        local_40f->f70 = local_44h->f10;
        local_40f->f6C = local_40f->f70;
        local_40f->f68 = local_40f->f6C;
        *(Block8 *)((char *)local_40f + 168) = *(Block8 *)((char *)local_44h + 4);
        D_00C10118 = func_0057CF48(local_40f, local_44h->f02 - 2);
    }
    if (local_44h->f02 >= 23) {
        local_4i = 0x800 - (local_44h->f02 - 23) * 204;
        if (local_4i < 0) {
            local_4i = 0;
        }
    } else {
        local_4i = 0x800;
    }
    if (local_44h->f02 >= 34) {
        local_4i = 0;
        local_44h->f00 = 0xffff;
    }
    D_00BF757C = local_4i;
    if (D_00DB2454) {
    } else {
        if (local_44h->f02 == 8) {
            for (local_3C = 0; local_3C < 10; local_3C++) {
                if (D_00BA1EB0 & 1 << local_3C) {
                    func_005C00C8(local_3C);
                }
            }
        }
        local_44h->f02++;
    }
}

/* @draft 0x0057CF48 ff7 func_0057CF48 */
S_0044246C_m50 *func_0057CF48(S_0057CF48_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f24 = 0;
    arg0->f5A = arg0->f68 << 12 >> 12;
    arg0->f52 = arg0->f5A;
    arg0->f4A = arg0->f52;
    arg0->f58 = 0;
    arg0->f56 = 0;
    arg0->f54 = 0;
    arg0->f50 = 0;
    arg0->f4E = 0;
    arg0->f4C = 0;
    arg0->f5C = arg0->fA8;
    arg0->f60 = arg0->fAA;
    arg0->f64 = arg0->fAC;
    func_00661945((S_005D2B8F_C *)((int)arg0 + 44), (char *)((int)arg0 + 74), (S_00660E0B_8 *)((int)arg0 + 74));
    func_00663133((S_00663133_8 *)((int)arg0 + 74));
    func_006631C7((S_00660E0B_8 *)((int)arg0 + 74));
    func_00666D40();
    local_4i += 2;
    local_4i = func_0057D083(arg0, local_8a, local_4i, arg1);
    return arg0->f0C;
}

/* @draft 0x0057D083 ff7 func_0057D083 */
int *func_0057D083(S_0057CF48_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    s16 local_18e;
    s16 local_14c;
    S_00669EEE_m64 *local_10a;
    s16 local_Ci;
    S_0057D083_m8 *local_8h;
    int local_4i;

    local_28k = *arg2;
    local_20f = arg0->f24;
    local_4i = 14 - arg0->f08;
    if (arg3 <= 6) {
        local_24i = 0;
    } else {
        local_24i = (arg3 - 6) * 512;
    }
    local_8h = (S_0057D083_m8 *)((int)arg2 + 4);
    local_10a = (S_00669EEE_m64 *)arg0->f0C;
    for (local_1Cg = 0; local_1Cg < local_28k; local_1Cg++, local_20f++, *(int *)&local_8h += 20) {
        *(Block8 *)((char *)arg0 + 176) = *(Block8 *)((char *)arg1 + local_8h->f00);
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_8h->f02);
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_8h->f04);
        *(int *)&local_Ci = D_00BA06B0[local_20f].f00;
        *(int *)&local_14c = D_00BA06B0[local_20f].f02;
        *(int *)&local_18e = D_00BA06B0[local_20f].f04;
        if (!D_00DB2454) {
            D_00BA06B0[local_20f].f00 += D_00BA06B0[local_20f].f08;
            D_00BA06B0[local_20f].f02 += D_00BA06B0[local_20f].f0A;
            D_00BA06B0[local_20f].f04 += D_00BA06B0[local_20f].f0C;
            D_00BA06B0[local_20f].f08 -= D_00BA06B0[local_20f].f10;
            D_00BA06B0[local_20f].f0A -= D_00BA06B0[local_20f].f12;
            D_00BA06B0[local_20f].f0C -= D_00BA06B0[local_20f].f14;
        }
        arg0->fB0 += local_Ci;
        arg0->fB2 += local_14c;
        arg0->fB4 += local_18e;
        arg0->fB8 += local_Ci;
        arg0->fBA += local_14c;
        arg0->fBC += local_18e;
        arg0->fC0 += local_Ci;
        arg0->fC2 += local_14c;
        arg0->fC4 += local_18e;
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 176), (P_00A488B4 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192));
        func_006674CD();
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_0066BDE1((S_0066BCF7_8 *)((int)local_8h + 8), (S_0066BCF7_8 *)((int)local_8h + 12), (S_0066BCF7_8 *)((int)local_8h + 16), local_24i, (P_00A76A28 *)((int)local_10a + 4), (P_00A76A28 *)((int)local_10a + 12), (P_00A76A28 *)((int)local_10a + 20));
            local_10a->f00 = local_10a->f00 & 0xffffff | 0x6000000;
            local_10a->f07 = 50;
            func_00669EEE(local_10a);
        }
    }
    arg0->f24 = local_20f;
    arg0->f0C = (S_0044246C_m50 *)local_10a;
    return (int *)local_8h;
}

/* @draft 0x0057D43A ff7 func_0057D43A */
void func_0057D43A(void)
{
    s16 local_70j[2];
    s16 local_6Cj;
    S_0057D43A_m68 *local_68h;
    s16 local_64e[2];
    s16 local_60f;
    int unused_5Cb[8];
    int local_3Ch[4];
    int local_2Ce[1];
    int local_28c[2];
    int unused_20[3];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_68h = (S_0057D43A_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_70j[0] = local_68h->f0C;
    local_70j[1] = local_68h->f0E;
    local_6Cj = 0;
    func_00662598((P_009E5084 *)(int)local_70j, (S_005D2B8F_C *)(int)local_3Ch);
    local_64e[0] = 0;
    local_64e[1] = -local_68h->f14;
    local_60f = 0;
    func_006616C7((S_005D2B8F_C *)(int)local_3Ch, (P_009E5084 *)(int)local_64e, (S_006616C7_10 *)(int)(char *)((char *)local_2Ce + 2));
    *(int *)((char *)local_2Ce + 2) += local_68h->f04;
    *(int *)((char *)local_28c + 2) += local_68h->f06;
    *(int *)((char *)local_28c + 6) += local_68h->f08;
    local_8h = local_68h->f10;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(0, D_00BA1EC0);
    local_14a->f04 = 8;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_68h->f02 >= local_68h->f18) {
        local_68h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_68h->f14 -= local_68h->f16;
        if (local_68h->f14 < 0) {
            local_68h->f14 = 0;
        }
        local_68h->f02++;
    }
}

/* @draft 0x0057D606 ff7 func_0057D606 */
void func_0057D606(void)
{
    s16 local_70j[2];
    s16 local_6Cj;
    S_0057D606_m68 *local_68h;
    s16 local_64e[2];
    s16 local_60f;
    int unused_5Cb[8];
    int local_3Ch[4];
    int local_2Ce[1];
    int local_28c[2];
    int unused_20[3];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_68h = (S_0057D606_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_70j[0] = local_68h->f0C;
    local_70j[1] = local_68h->f0E;
    local_6Cj = 0;
    func_00662598((P_009E5084 *)(int)local_70j, (S_005D2B8F_C *)(int)local_3Ch);
    local_64e[0] = 0;
    local_64e[1] = -local_68h->f14;
    local_60f = 0;
    func_006616C7((S_005D2B8F_C *)(int)local_3Ch, (P_009E5084 *)(int)local_64e, (S_006616C7_10 *)(int)(char *)((char *)local_2Ce + 2));
    *(int *)((char *)local_2Ce + 2) += local_68h->f04;
    *(int *)((char *)local_28c + 2) += local_68h->f06;
    *(int *)((char *)local_28c + 6) += local_68h->f08;
    local_8h = local_68h->f10;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(0, D_00BA1EC0);
    local_14a->f04 = 8;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    if (local_68h->f02 >= local_68h->f18) {
        local_14a->f0A -= (local_68h->f02 - local_68h->f18) * 21;
    }
    D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_68h->f02 >= local_68h->f18 + 6) {
        local_68h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_68h->f14 -= local_68h->f16;
        if (local_68h->f14 < 0) {
            local_68h->f14 = 0;
        }
        local_68h->f02++;
    }
}

/* @draft 0x0057D80B ff7 func_0057D80B */
void func_0057D80B(void)
{
    S_0057D80B_m10 *local_10i;
    S_0057D80B_mC *local_Cd;
    S_0057D80B_m8 *local_8e;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_10i = (S_0057D80B_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_10i->f02 < 4) {
            for (local_4i = 0; local_4i < 18; local_4i++) {
                if (local_10i->f02 == D_008A54E0[local_4i].f00) {
                    local_8e = (S_0057D80B_m8 *)(func_005BEBC0((int)func_0057DA03) * 32 + (int)&D_00BECDC8[0].f00);
                    local_8e->f04 = D_008A54E0[local_4i].f04;
                    local_8e->f08 = D_008A54E0[local_4i].f08;
                    local_8e->f0C = D_008A54E0[local_4i].f0C;
                    local_8e->f10 = D_008A54E0[local_4i].f10;
                    local_8e->f14 = D_008A54E0[local_4i].f14;
                    local_8e->f18 = D_008A54E0[local_4i].f18;
                    local_8e->f1C = D_008A54E0[local_4i].f1C;
                }
            }
        }
        if (local_10i->f02 == 20) {
            local_Cd = (S_0057D80B_mC *)(func_005BEBC0((int)func_0057BE3D) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
            local_Cd->f10 = local_10i->f10;
            local_Cd->f18 = 1;
            local_Cd->f1A = 0;
            func_005BFF63(40, func_005C00A2(D_00BA1EB0), 121);
        }
        if (local_10i->f02 < 10) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            D_00BF757C = local_10i->f02 * 204;
        } else {
            D_00BF757C = 0x800;
        }
        if (local_10i->f02 >= 50) {
            local_10i->f00 = 0xffff;
        }
        local_10i->f02++;
    }
}

/* WHAT IT DOES: Draws a ribbon wound round an axis.
 * HOW: Three points are turned about the axis again and again. Each turn gives two quads that
 *      share an edge, with colours that go up and down along the ribbon. The colours fade in
 *      over 6 frames and out from frame f14. The number of turns grows by f0C and stays between
 *      2 and f0E.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0057DA03 ff7 func_0057DA03 */
void func_0057DA03(void)
{
    S_0057DA03_m6C *local_6C;
    int unused_68[9];
    int local_44e;
    S_0057DA03_m40 *local_40g;
    int local_3Ch;
    int unused_38m[9];
    int local_14p;
    S_0057DA03_m10 *local_10a;
    int unused_Cb;
    S_0057DA03_m8 *local_8h;
    int local_4i;

    local_6C = (S_0057DA03_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = (S_0057DA03_m8 *)func_00660AC0(0);
    local_10a = (S_0057DA03_m10 *)func_00666D07();
    local_8h->f00 = 0;
    local_8h->f02 = local_6C->f06;
    local_8h->f04 = 0;
    func_0066239E((P_00B3F1F0 *)local_8h, (S_00663133_8 *)((int)local_8h + 16));
    local_8h->f22 = D_00BA1EB8;
    local_8h->f26 = local_6C->f04;
    local_8h->f2A = D_00BA1EBC;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)((int)local_8h + 16), (S_00660E0B_8 *)((int)local_8h + 16));
    local_8h->f08 = 0;
    local_8h->f0A = local_6C->f10;
    local_8h->f0C = 0;
    func_0066239E((P_00B3F1F0 *)((int)local_8h + 8), (S_00663133_8 *)((int)local_8h + 46));
    local_8h->f54 = local_6C->f18;
    local_8h->f56 = 0;
    local_8h->f58 = 0;
    local_8h->f64 = local_6C->f18 - local_6C->f1C - local_6C->f1C;
    local_8h->f66 = -local_6C->f1A;
    local_8h->f68 = 0;
    local_8h->f74 = local_6C->f18 - local_6C->f1C;
    local_8h->f76 = local_6C->f1A;
    local_8h->f78 = 0;
    local_8h->f7C = D_008A5460[local_6C->f1E];
    local_8h->f80 = D_008A5464[local_6C->f1E];
    local_8h->f84 = D_008A5468[local_6C->f1E];
    local_8h->f88 = D_008A546C[local_6C->f1E];
    if (local_6C->f02 >= local_6C->f14) {
        local_4i = 0x1000 / local_6C->f16 * (local_6C->f02 - local_6C->f14);
        func_00662E1F(0, 0, 0);
        func_0066BDE1((S_0066BCF7_8 *)((int)local_8h + 124), (S_0066BCF7_8 *)((int)local_8h + 128), (S_0066BCF7_8 *)((int)local_8h + 132), local_4i, (P_00A76A28 *)((int)local_8h + 124), (P_00A76A28 *)((int)local_8h + 128), (P_00A76A28 *)((int)local_8h + 132));
        func_0066BCF7((S_0066BCF7_8 *)((int)local_8h + 136), local_4i, (P_00A76A28 *)((int)local_8h + 136));
    } else if (local_6C->f02 < 6) {
        local_4i = 0x1000 - local_6C->f02 * 682;
        func_00662E1F(0, 0, 0);
        func_0066BDE1((S_0066BCF7_8 *)((int)local_8h + 124), (S_0066BCF7_8 *)((int)local_8h + 128), (S_0066BCF7_8 *)((int)local_8h + 132), local_4i, (P_00A76A28 *)((int)local_8h + 124), (P_00A76A28 *)((int)local_8h + 128), (P_00A76A28 *)((int)local_8h + 132));
        func_0066BCF7((S_0066BCF7_8 *)((int)local_8h + 136), local_4i, (P_00A76A28 *)((int)local_8h + 136));
    }
    *(ColorCode *)&local_8h->f8C = *(ColorCode *)&local_8h->f7C;
    *(ColorCode *)&local_8h->f90 = *(ColorCode *)&local_8h->f84;
    local_3Ch = local_6C->f0A;
    local_44e = local_3Ch / 2;
    func_006631C7((S_00660E0B_8 *)((int)local_8h + 16));
    for (local_14p = 0; local_14p < local_3Ch; local_14p++) {
        *(Block8 *)((char *)local_8h + 76) = *(Block8 *)((char *)local_8h + 84);
        func_00663133((S_00663133_8 *)((int)local_8h + 46));
        func_0066748E((P_00A9D7E0 *)((int)local_8h + 76));
        func_006675C6();
        local_40g = (S_0057DA03_m40 *)((int)local_10a + 36);
        *(Block8 *)((char *)local_8h + 92) = *(Block8 *)((char *)local_8h + 100);
        func_006675DE((S_006675DE_8 *)((int)local_8h + 164));
        func_0066748E((P_00A9D7E0 *)((int)local_8h + 92));
        func_006675C6();
        local_8h->f54 = local_8h->fA4;
        local_8h->f56 = local_8h->fA8;
        local_8h->f58 = local_8h->fAC;
        *(Block8 *)((char *)local_8h + 108) = *(Block8 *)((char *)local_8h + 116);
        func_006675DE((S_006675DE_8 *)((int)local_8h + 164));
        func_0066748E((P_00A9D7E0 *)((int)local_8h + 108));
        func_006675C6();
        local_8h->f64 = local_8h->fA4;
        local_8h->f66 = local_8h->fA8;
        local_8h->f68 = local_8h->fAC;
        func_006675DE((S_006675DE_8 *)((int)local_8h + 164));
        local_8h->f74 = local_8h->fA4;
        local_8h->f76 = local_8h->fA8;
        local_8h->f78 = local_8h->fAC;
        func_00663133((S_00663133_8 *)((int)local_8h + 16));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)local_8h + 76), (P_00A488B4 *)((int)local_8h + 84), (P_00A488B4 *)((int)local_8h + 116));
        func_006674CD();
        if (local_14p < local_44e) {
            local_4i = (local_14p + 1 << 12) / local_44e;
        } else {
            local_4i = (local_3Ch - local_14p << 12) / local_44e;
        }
        func_0066749B((P_00A9D7E0 *)((int)local_8h + 92), (P_00A488B4 *)((int)local_8h + 100), (P_00A488B4 *)((int)local_8h + 108));
        func_006674CD();
        local_10a->f18 = local_40g->f08;
        local_10a->f20 = local_40g->f10;
        local_10a->f00 = local_10a->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_10a + 7) = 56;
        local_40g->f00 = local_40g->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_40g + 7) = 56;
        func_0066752E((int *)((int)local_8h + 156));
        func_00662E1F(*(u8 *)((char *)local_8h + 128), *(u8 *)((char *)local_8h + 129), *(u8 *)((char *)local_8h + 130));
        func_0066755B((S_0066755B_8 *)((int)local_8h + 124));
        func_0066754E(local_4i);
        func_006675A9();
        local_10a->f04 = local_8h->f8C | 0x3a000000;
        local_10a->f14 = local_8h->f90;
        local_40g->f04 = local_8h->f90 | 0x3a000000;
        local_40g->f14 = local_8h->f8C;
        func_00667582((S_00667582_8 *)((int)local_8h + 140));
        func_00662E1F(*(u8 *)((char *)local_8h + 136), *(u8 *)((char *)local_8h + 137), *(u8 *)((char *)local_8h + 138));
        func_0066755B((S_0066755B_8 *)((int)local_8h + 132));
        func_006675A9();
        local_10a->f0C = local_8h->f8C;
        local_40g->f1C = local_8h->f8C;
        func_00667582((S_00667582_8 *)((int)local_8h + 144));
        local_10a->f1C = local_8h->f90;
        local_40g->f0C = local_8h->f90;
        func_00669EEE((S_00669EEE_m64 *)local_10a);
        func_00669EEE((S_00669EEE_m64 *)local_40g);
    }
    D_00C10118 = (S_0044246C_m50 *)local_10a;
    if (local_6C->f02 >= local_6C->f12) {
        local_6C->f00 = 0xffff;
    }
    if (D_00DB2454) {
        return;
    }
    if (local_6C->f0A >= local_6C->f0E) {
        local_6C->f06 += local_6C->f08;
    }
    local_6C->f0A += local_6C->f0C;
    local_6C->f0A = local_6C->f0A < 2 ? 2 : (s16)(local_6C->f0A > local_6C->f0E ? local_6C->f0E : local_6C->f0A);
    local_6C->f02++;
}

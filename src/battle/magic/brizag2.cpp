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

/* @draft 0x0049AFB0 ff7 func_0049AFB0 */
void func_0049AFB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AB7580) {
        local_E4o = 8;
        local_4i = (S_00428FFC_mC *)D_007F5690;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/brizag2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AB7580, local_18e);
    }
}

/* @draft 0x0049B040 ff7 func_0049B040 */
void func_0049B040(int arg0, int arg1)
{
    func_0049AFB0();
    func_0049B05A(arg0, arg1);
}

/* @draft 0x0049B05A ff7 func_0049B05A */
void func_0049B05A(int arg0, int arg1)
{
    D_00AA1180 = (int *)(func_005BEBC0((int)func_0049B09C) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_0049B0DD);
    D_00AB7574 = arg0;
    D_00AA3988 = 0;
}

/* @draft 0x0049B09C ff7 func_0049B09C */
void func_0049B09C(void)
{
    D_00AB7570 = (S_0044246C_m50 *)(!D_00BE3EF8 ? D_00AA6570 : D_00AAED70);
    if (D_00BF756C <= 1) {
        *D_00AA1180 = -1;
    }
}

/* @draft 0x0049B0DD ff7 func_0049B0DD */
void func_0049B0DD(void)
{
    S_0049B0DD_m4 *local_4i;

    local_4i = (S_0049B0DD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_0049B0DD_m4 *)(func_005BEBC0((int)func_0049B176) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00AB7574, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfa00;
    local_4i->f10 = 0x900;
    *(Block8 *)&D_00AB7578 = *(Block8 *)((char *)local_4i + 4);
    func_005BFF63(41, func_005C00A2(D_00AB7574), 163);
}

/* @draft 0x0049B176 ff7 func_0049B176 */
void func_0049B176(void)
{
    S_0049B176_m18 *local_18;
    S_0049B176_m14 *local_14g;
    S_0049B176_m10 *local_10e;
    P_00A21A58 *local_Cg;
    int local_8g;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_18 = (S_0049B176_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_18->f02 < 4) {
            for (local_8g = 0; local_8g < 18; local_8g++) {
                if (local_18->f02 == D_007F57B0[local_8g].f00) {
                    local_10e = (S_0049B176_m10 *)(func_005BEBC0((int)func_0049F07E) * 32 + (int)&D_00BECDC8[0].f00);
                    local_10e->f04 = D_007F57B0[local_8g].f04;
                    local_10e->f08 = D_007F57B0[local_8g].f08;
                    local_10e->f0C = D_007F57B0[local_8g].f0C;
                    local_10e->f10 = D_007F57B0[local_8g].f10;
                    local_10e->f14 = D_007F57B0[local_8g].f14;
                    local_10e->f18 = D_007F57B0[local_8g].f18;
                    local_10e->f1C = D_007F57B0[local_8g].f1C;
                }
            }
        }
        if (local_18->f02 == 20) {
            local_14g = (S_0049B176_m14 *)(func_005BEBC0((int)func_0049E663) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14g + 4) = *(Block8 *)((char *)local_18 + 4);
            local_14g->f10 = local_18->f10;
            local_14g->f1A = 0;
        }
        if (local_18->f02 == 18) {
            local_14g = (S_0049B176_m14 *)(func_005BEBC0((int)func_0049C654) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14g + 4) = *(Block8 *)((char *)local_18 + 4);
            local_14g->f06 = 0;
            local_14g->f10 = 0;
            local_14g->f12 = (local_18->f10 << 12) / 550 / 18;
            func_005BFF63(40, func_005C00A2(D_00AB7574), 479);
        }
        if (local_18->f02 == 28) {
            local_14g = (S_0049B176_m14 *)(func_005BEBC0((int)func_0049C2EC) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14g + 4) = *(Block8 *)((char *)local_18 + 4);
            local_Cg = func_00660AC0(0);
            local_Cg->f00 = (int)D_007F2E88;
            local_Cg->f2C = (S_0049B6C8_m4 *)D_00AA1188;
            local_Cg->fB0 = 0;
            local_Cg->fB2 = 900;
            local_Cg->fB4 = 0;
            func_0049B64A(local_Cg);
            local_Cg->f00 = (int)D_007F42B0;
            local_Cg->f2C = (S_0049B6C8_m4 *)D_00AA4770;
            local_Cg->fB0 = 0;
            local_Cg->fB2 = 300;
            local_Cg->fB4 = 0;
            func_0049B64A(local_Cg);
        }
        if (local_18->f02 == 52) {
            local_14g = (S_0049B176_m14 *)(func_005BEBC0((int)func_0049E2C6) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14g + 4) = *(Block8 *)((char *)local_18 + 4);
            local_14g->f06 -= 350;
            local_14g->f10 = (local_18->f10 << 12) / 0x44c;
            local_14g->f14 = 0xe890;
            local_14g->f16 = 0xbb8;
        }
        if (local_18->f02 == 54) {
            local_14g = (S_0049B176_m14 *)(func_005BEBC0((int)func_0049E4C8) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14g + 4) = *(Block8 *)((char *)local_18 + 4);
            local_14g->f06 = 0;
            local_14g->f10 = 0;
            local_14g->f12 = (local_18->f10 << 12) / 0x4b0 / 3;
        }
        if (local_18->f02 == 53) {
            local_14g = (S_0049B176_m14 *)(func_005BEBC0((int)func_0049EC7A) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14g + 4) = *(Block8 *)((char *)local_18 + 4);
            local_14g->f10 = local_18->f10;
        }
        if (local_18->f02 < 10) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = local_18->f02 * 204;
        } else if (local_18->f02 >= 60) {
            local_4i = 0x800 - (local_18->f02 - 60) * 204;
        } else {
            local_4i = 0x800;
        }
        if (local_18->f02 == 62) {
            for (local_8g = 0; local_8g < 10; local_8g++) {
                if (D_00AB7574 & 1 << local_8g) {
                    func_005C00C8(local_8g);
                }
            }
        }
        if (local_18->f02 >= 70) {
            local_4i = 0;
            local_18->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_18->f02++;
    }
}

/* @draft 0x0049B64A ff7 func_0049B64A */
void func_0049B64A(P_00A21A58 *arg0)
{
    int local_8a;
    S_0049B9B1_m8 *local_4i;

    local_8a = arg0->f00 + 4;
    local_4i = (S_0049B9B1_m8 *)(local_8a + *(int *)arg0->f00);
    local_4i = func_0049B6C8(arg0, local_8a, (int *)local_4i);
    local_4i = func_0049B9B1(arg0, local_8a, (int *)local_4i);
    local_4i = func_0049BCDA(arg0, local_8a, (int *)local_4i);
    local_4i = func_0049BFC3(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x0049B6C8 ff7 func_0049B6C8 */
S_0049B9B1_m8 *func_0049B6C8(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_30k;
    int local_2Ck;
    int unused_28b;
    int local_24g;
    int unused_20p;
    int local_1Ch;
    S_0049B6C8_m18 *local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    S_0049B9B1_m8 *local_8h;
    S_0049B6C8_m4 *local_4i;

    local_30k = *arg2 & 0xffff;
    local_8h = (S_0049B9B1_m8 *)((int)arg2 + 4);
    local_4i = arg0->f2C;
    for (local_1Ch = 0; local_1Ch < local_30k; local_1Ch++, local_8h += 2, local_4i++) {
        local_18c = (S_0049B6C8_m18 *)(arg1 + local_8h->f00);
        local_Cj = local_18c->f00;
        local_10a = local_18c->f02;
        local_14p = local_18c->f04;
        local_18c = (S_0049B6C8_m18 *)(arg1 + local_8h->f02);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_18c = (S_0049B6C8_m18 *)(arg1 + local_8h->f04);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_Cj /= 3;
        local_10a /= 3;
        local_14p /= 3;
        local_4i->f00 = local_Cj;
        local_4i->f02 = local_10a;
        local_4i->f04 = local_14p;
        local_4i->f0E = 0;
        local_4i->f0C = 0;
        local_4i->f0A = 0;
        local_4i->f08 = 0;
        local_24g = rand();
        local_4i->f10 = (local_24g & 7) * 16;
        local_4i->f14 = (local_24g >> 3 & 7) * 16;
        if (local_24g & 0x800) {
            local_4i->f10 *= -1;
        }
        if (local_24g & 0x204080) {
            local_4i->f14 *= -1;
        }
        local_4i->f1C = 0;
        local_4i->f1A = 0;
        local_4i->f18 = 0;
        arg0->f80 = local_Cj - arg0->fB0;
        arg0->f84 = local_10a - arg0->fB2;
        arg0->f88 = local_14p - arg0->fB4;
        local_2Ck = func_00663370((P_00A21A58 *)((int)arg0 + 128), (P_00A21A58 *)((int)arg0 + 128));
        local_2Ck >>= 12;
        local_2Ck = local_2Ck + rand() % 160 + 132;
        local_4i->f20 = local_2Ck * arg0->f80 >> 12;
        local_4i->f22 = local_2Ck * arg0->f84 >> 12;
        local_4i->f24 = local_2Ck * arg0->f88 >> 12;
        local_4i->f26 = rand() % 100 + 72;
    }
    arg0->f2C = local_4i;
    return local_8h;
}

/* @draft 0x0049B9B1 ff7 func_0049B9B1 */
S_0049B9B1_m8 *func_0049B9B1(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_30k;
    int local_2Ck;
    int unused_28b;
    int local_24g;
    int unused_20p;
    int local_1Ch;
    S_0049B9B1_m18 *local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    S_0049B9B1_m8 *local_8h;
    S_0049B6C8_m4 *local_4i;

    local_30k = *arg2 & 0xffff;
    local_8h = (S_0049B9B1_m8 *)((int)arg2 + 4);
    local_4i = arg0->f2C;
    for (local_1Ch = 0; local_1Ch < local_30k; local_1Ch++, *(int *)&local_8h += 20, local_4i++) {
        local_18c = (S_0049B9B1_m18 *)(arg1 + local_8h->f00);
        local_Cj = local_18c->f00;
        local_10a = local_18c->f02;
        local_14p = local_18c->f04;
        local_18c = (S_0049B9B1_m18 *)(arg1 + local_8h->f02);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_18c = (S_0049B9B1_m18 *)(arg1 + local_8h->f04);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_18c = (S_0049B9B1_m18 *)(arg1 + local_8h->f06);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_Cj /= 4;
        local_10a /= 4;
        local_14p /= 4;
        local_4i->f00 = local_Cj;
        local_4i->f02 = local_10a;
        local_4i->f04 = local_14p;
        local_4i->f0E = 0;
        local_4i->f0C = 0;
        local_4i->f0A = 0;
        local_4i->f08 = 0;
        local_24g = rand();
        local_4i->f10 = (local_24g & 7) * 16;
        local_4i->f14 = (local_24g >> 3 & 7) * 16;
        if (local_24g & 0x800) {
            local_4i->f10 *= -1;
        }
        if (local_24g & 0x204080) {
            local_4i->f14 *= -1;
        }
        local_4i->f1C = 0;
        local_4i->f1A = 0;
        local_4i->f18 = 0;
        arg0->f80 = local_Cj - arg0->fB0;
        arg0->f84 = local_10a - arg0->fB2;
        arg0->f88 = local_14p - arg0->fB4;
        local_2Ck = func_00663370((P_00A21A58 *)((int)arg0 + 128), (P_00A21A58 *)((int)arg0 + 128));
        local_2Ck >>= 12;
        local_2Ck = local_2Ck + rand() % 160 + 132;
        local_4i->f20 = local_2Ck * arg0->f80 >> 12;
        local_4i->f22 = local_2Ck * arg0->f84 >> 12;
        local_4i->f24 = local_2Ck * arg0->f88 >> 12;
        local_4i->f26 = rand() % 100 + 72;
    }
    arg0->f2C = local_4i;
    return local_8h;
}

/* @draft 0x0049BCDA ff7 func_0049BCDA */
S_0049B9B1_m8 *func_0049BCDA(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_30k;
    int local_2Ck;
    int unused_28b;
    int local_24g;
    int unused_20p;
    int local_1Ch;
    S_0049BCDA_m18 *local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    S_0049B9B1_m8 *local_8h;
    S_0049B6C8_m4 *local_4i;

    local_30k = *arg2 & 0xffff;
    local_8h = (S_0049B9B1_m8 *)((int)arg2 + 4);
    local_4i = arg0->f2C;
    for (local_1Ch = 0; local_1Ch < local_30k; local_1Ch++, *(int *)&local_8h += 20, local_4i++) {
        local_18c = (S_0049BCDA_m18 *)(arg1 + local_8h->f00);
        local_Cj = local_18c->f00;
        local_10a = local_18c->f02;
        local_14p = local_18c->f04;
        local_18c = (S_0049BCDA_m18 *)(arg1 + local_8h->f02);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_18c = (S_0049BCDA_m18 *)(arg1 + local_8h->f04);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_Cj /= 3;
        local_10a /= 3;
        local_14p /= 3;
        local_4i->f00 = local_Cj;
        local_4i->f02 = local_10a;
        local_4i->f04 = local_14p;
        local_4i->f0E = 0;
        local_4i->f0C = 0;
        local_4i->f0A = 0;
        local_4i->f08 = 0;
        local_24g = rand();
        local_4i->f10 = (local_24g & 7) * 16;
        local_4i->f14 = (local_24g >> 3 & 7) * 16;
        if (local_24g & 0x800) {
            local_4i->f10 *= -1;
        }
        if (local_24g & 0x204080) {
            local_4i->f14 *= -1;
        }
        local_4i->f1C = 0;
        local_4i->f1A = 0;
        local_4i->f18 = 0;
        arg0->f80 = local_Cj - arg0->fB0;
        arg0->f84 = local_10a - arg0->fB2;
        arg0->f88 = local_14p - arg0->fB4;
        local_2Ck = func_00663370((P_00A21A58 *)((int)arg0 + 128), (P_00A21A58 *)((int)arg0 + 128));
        local_2Ck >>= 12;
        local_2Ck = local_2Ck + rand() % 160 + 132;
        local_4i->f20 = local_2Ck * arg0->f80 >> 12;
        local_4i->f22 = local_2Ck * arg0->f84 >> 12;
        local_4i->f24 = local_2Ck * arg0->f88 >> 12;
        local_4i->f26 = rand() % 100 + 72;
    }
    arg0->f2C = local_4i;
    return local_8h;
}

/* @draft 0x0049BFC3 ff7 func_0049BFC3 */
S_0049B9B1_m8 *func_0049BFC3(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_30k;
    int local_2Ck;
    int unused_28b;
    int local_24g;
    int unused_20p;
    int local_1Ch;
    S_0049BFC3_m18 *local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    S_0049B9B1_m8 *local_8h;
    S_0049B6C8_m4 *local_4i;

    local_30k = *arg2 & 0xffff;
    local_8h = (S_0049B9B1_m8 *)((int)arg2 + 4);
    local_4i = arg0->f2C;
    for (local_1Ch = 0; local_1Ch < local_30k; local_1Ch++, local_8h += 3, local_4i++) {
        local_18c = (S_0049BFC3_m18 *)(arg1 + local_8h->f00);
        local_Cj = local_18c->f00;
        local_10a = local_18c->f02;
        local_14p = local_18c->f04;
        local_18c = (S_0049BFC3_m18 *)(arg1 + local_8h->f02);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_18c = (S_0049BFC3_m18 *)(arg1 + local_8h->f04);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_18c = (S_0049BFC3_m18 *)(arg1 + local_8h->f06);
        local_Cj += local_18c->f00;
        local_10a += local_18c->f02;
        local_14p += local_18c->f04;
        local_Cj /= 4;
        local_10a /= 4;
        local_14p /= 4;
        local_4i->f00 = local_Cj;
        local_4i->f02 = local_10a;
        local_4i->f04 = local_14p;
        local_4i->f0E = 0;
        local_4i->f0C = 0;
        local_4i->f0A = 0;
        local_4i->f08 = 0;
        local_24g = rand();
        local_4i->f10 = (local_24g & 7) * 16;
        local_4i->f14 = (local_24g >> 3 & 7) * 16;
        if (local_24g & 0x800) {
            local_4i->f10 *= -1;
        }
        if (local_24g & 0x204080) {
            local_4i->f14 *= -1;
        }
        local_4i->f1C = 0;
        local_4i->f1A = 0;
        local_4i->f18 = 0;
        arg0->f80 = local_Cj - arg0->fB0;
        arg0->f84 = local_10a - arg0->fB2;
        arg0->f88 = local_14p - arg0->fB4;
        local_2Ck = func_00663370((P_00A21A58 *)((int)arg0 + 128), (P_00A21A58 *)((int)arg0 + 128));
        local_2Ck >>= 12;
        local_2Ck = local_2Ck + rand() % 160 + 132;
        local_4i->f20 = local_2Ck * arg0->f80 >> 12;
        local_4i->f22 = local_2Ck * arg0->f84 >> 12;
        local_4i->f24 = local_2Ck * arg0->f88 >> 12;
        local_4i->f26 = rand() % 100 + 72;
    }
    arg0->f2C = local_4i;
    return local_8h;
}

/* @draft 0x0049C2EC ff7 func_0049C2EC */
void func_0049C2EC(void)
{
    int local_4Cm[8];
    S_0049C2EC_m2C *local_2Ck;
    s16 local_28i[2];
    s16 local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    int unused_10k;
    s16 local_Cj[2];
    s16 local_8h;
    u8 local_4i;

    local_2Ck = (S_0049C2EC_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch = D_00BE3808 - local_2Ck->f04;
    local_18c = 0;
    local_14p = D_00BE380C - local_2Ck->f08;
    local_20d = func_00663370((P_00A21A58 *)(int)&local_1Ch, (P_00A21A58 *)(int)&local_1Ch);
    local_20d = func_006631F6(local_20d) / 3 * 2;
    local_Cj[0] = 0;
    local_Cj[1] = -(local_2Ck->f02 * 4) - 20;
    local_8h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_Cj, (S_00663133_8 *)(int)local_4Cm);
    func_00661763((S_005D2B8F_C *)(int)local_4Cm, (P_00A21A58 *)(int)&local_1Ch, (S_00661763_10 *)(int)&local_1Ch);
    local_28i[0] = local_2Ck->f04 + (local_20d * local_1Ch >> 12);
    local_28i[1] = local_2Ck->f06 + 224 - local_2Ck->f02 * 18;
    local_24g = local_2Ck->f08 + (local_20d * local_14p >> 12);
    if (local_2Ck->f02 < 6) {
        local_4i = local_2Ck->f02 * 21;
    } else if (local_2Ck->f02 >= 10) {
        local_4i = 128 - (local_2Ck->f02 - 10) * 16;
    } else {
        local_4i = 128;
    }
    func_0049C47E((S_0049C47E_8 *)((int)local_2Ck + 4), (S_0049C47E_C *)(int)local_28i, local_4i);
    if (local_2Ck->f02 >= 18) {
        local_2Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_2Ck->f02++;
    }
}

/* @draft 0x0049C47E ff7 func_0049C47E */
void func_0049C47E(S_0049C47E_8 *arg0, S_0049C47E_C *arg1, u8 arg2)
{
    s16 local_2C[2];
    s16 local_28i;
    int local_24g;
    int local_20e;
    int local_1Ce;
    int local_18p;
    int unused_14j[3];
    int local_8h;
    int local_4i;

    local_20e = arg1->f00 - arg0->f00;
    local_1Ce = arg1->f02 - arg0->f02;
    local_18p = arg1->f04 - arg0->f04;
    local_24g = func_00663370((P_00A21A58 *)(int)&local_20e, (P_00A21A58 *)(int)&local_20e);
    local_24g = func_006631F6(local_24g);
    for (local_8h = 0; local_8h < 30; local_8h += 3) {
        local_4i = local_24g * D_007F5A94[local_8h] >> 12;
        local_2C[0] = arg0->f00 + (local_4i * local_20e >> 12);
        local_2C[1] = arg0->f02 + (local_4i * local_1Ce >> 12);
        local_28i = arg0->f04 + (local_4i * local_18p >> 12);
        D_007F59F8[D_007F5A90[local_8h]].f02 = arg2;
        D_007F59F8[D_007F5A90[local_8h]].f01 = arg2;
        D_007F59F8[D_007F5A90[local_8h]].f00 = arg2;
        local_4i = D_007F5A98[local_8h];
        func_005D2AB4((P_009E5084 *)(int)local_2C, local_4i, -(local_4i >> 4));
        if (D_007F5A90[local_8h] > 3) {
            D_007F59F8[D_007F5A90[local_8h]].f08 = (int)func_00688945(D_007F5B1C, D_00AB7580);
        } else {
            D_007F59F8[D_007F5A90[local_8h]].f08 = (int)func_00688945(D_007F5B18, D_00AB7580);
        }
        D_00AB7570 = func_005D2532((S_005D2532_8 *)(D_007F5A90[local_8h] * 20 + (int)D_007F59F0), D_00BD27D8 + 112, 12, D_00AB7570);
    }
}

/* @draft 0x0049C654 ff7 func_0049C654 */
void func_0049C654(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_0049C654_m24 *local_24g;
    S_0049D0CF_8 *local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int unused_8k;
    int local_4i;

    local_24g = (S_0049C654_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_Cj = local_24g->f10;
    local_10a = local_Cj;
    local_14p = local_10a;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_14p);
    local_20d = (S_0049D0CF_8 *)func_00660AC0(0);
    local_20d->f00 = (int *)D_007F42B0;
    local_20d->f04 = D_00BD27D8 + 112;
    local_20d->f08 = 12;
    local_20d->f0C = (S_0049D508_m14 *)func_00666D07();
    local_20d->f10 = 0;
    func_00662E1F(0, 0, 0);
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(0, D_00AB7580));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(1, D_00AB7580));
    if (local_24g->f02 < 36) {
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
        func_00663133((S_00663133_8 *)(int)local_44j);
        func_006631C7((S_00660E0B_8 *)(int)local_44j);
        func_00666D40();
        local_4i = 0;
        D_00AB7570 = func_0049C84E(local_20d, local_4i);
    } else {
        func_00666D40();
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)((int)local_20d + 52));
        local_20d->f2C = (S_0049D0CF_m8 *)D_00AA4770;
        D_00AB7570 = func_0049D02B(local_20d, 0);
    }
    if (local_24g->f02 >= 50) {
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_24g->f02 < 18) {
            local_24g->f10 += local_24g->f12;
        }
        local_24g->f02++;
    }
}

/* @draft 0x0049C84E ff7 func_0049C84E */
S_0044246C_m50 *func_0049C84E(S_0049D0CF_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f14 = *local_4i & ~0xffff;
    local_4i = func_0049C8F2(arg0, local_8a, local_4i, arg1);
    local_4i = func_0049CAB7(arg0, local_8a, local_4i, arg1);
    local_4i = func_0049CCD0(arg0, local_8a, local_4i, arg1);
    local_4i = func_0049CE4E(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x0049C8F2 ff7 func_0049C8F2 */
int *func_0049C8F2(S_0049D0CF_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20h;
    int unused_1Ce[2];
    int local_14d;
    S_0049C8F2_m10 *local_10c;
    S_0049C8F2_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20h = *arg2 & 0xffff;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_0049C8F2_mC *)((int)arg2 + 4);
    local_10c = (S_0049C8F2_m10 *)arg0->f0C;
    for (local_14d = 0; local_14d < local_20h; local_14d++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 200) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192), (P_00A488B4 *)((int)arg0 + 200));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x7000000;
        local_10c->f14 = local_Ch->f0C | arg0->f14;
        local_10c->f0C = local_Ch->f08;
        local_10c->f1C = local_Ch->f0E;
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18 > 0) {
            func_0066752E((int *)((int)arg0 + 32));
            local_4i = local_Ch->f06 & 0xff;
            arg0->f28 = local_4i << 16 | local_4i * 256 | local_4i;
            func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 40), arg3, (P_00A76A28 *)((int)local_10c + 4));
            local_10c->f07 = local_Ch->f06 >> 8 | 0x24;
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    return (int *)local_Ch;
}

/* @draft 0x0049CAB7 ff7 func_0049CAB7 */
int *func_0049CAB7(S_0049D0CF_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20h;
    int unused_1Ce[2];
    int local_14d;
    S_0049CAB7_m10 *local_10c;
    S_0049CAB7_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20h = *arg2 & 0xffff;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_0049CAB7_mC *)((int)arg2 + 4);
    local_10c = (S_0049CAB7_m10 *)arg0->f0C;
    for (local_14d = 0; local_14d < local_20h; local_14d++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 200) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        *(Block8 *)((char *)arg0 + 208) = *(Block8 *)((char *)arg1 + local_Ch->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192), (P_00A488B4 *)((int)arg0 + 200));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x9000000;
        local_10c->f14 = local_Ch->f0C | arg0->f14;
        local_10c->f0C = local_Ch->f08;
        local_10c->f1C = local_Ch->f0E;
        local_10c->f24 = local_Ch->f10;
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 208));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 32));
            local_4i = local_Ch->f12 & 0xff;
            arg0->f28 = local_4i << 16 | local_4i * 256 | local_4i;
            func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 40), arg3, (P_00A76A28 *)((int)local_10c + 4));
            local_10c->f07 = local_Ch->f12 >> 8 | 0x2c;
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f0C = (S_0049D508_m14 *)local_10c;
    return (int *)local_Ch;
}

/* @draft 0x0049CCD0 ff7 func_0049CCD0 */
int *func_0049CCD0(S_0049D0CF_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_18;
    int unused_14a;
    int local_10e;
    S_00669EEE_m64 *local_Cg;
    S_0049CCD0_m8 *local_8g;
    int local_4i;

    local_18 = *arg2;
    local_4i = 14 - arg0->f08;
    local_8g = (S_0049CCD0_m8 *)((int)arg2 + 4);
    local_Cg = (S_00669EEE_m64 *)arg0->f0C;
    for (local_10e = 0; local_10e < local_18; local_10e++, *(int *)&local_8g += 20) {
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_8g->f00);
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_8g->f02);
        *(Block8 *)((char *)arg0 + 200) = *(Block8 *)((char *)arg1 + local_8g->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192), (P_00A488B4 *)((int)arg0 + 200));
        func_006674CD();
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18 > 0) {
            func_0066752E((int *)((int)arg0 + 32));
            func_0066BDE1((S_0066BCF7_8 *)((int)local_8g + 8), (S_0066BCF7_8 *)((int)local_8g + 12), (S_0066BCF7_8 *)((int)local_8g + 16), arg3, (P_00A76A28 *)((int)local_Cg + 4), (P_00A76A28 *)((int)local_Cg + 12), (P_00A76A28 *)((int)local_Cg + 20));
            local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x6000000;
            local_Cg->f07 = local_8g->f08 >> 24 | 0x30;
            func_00669EEE(local_Cg);
        }
    }
    return (int *)local_8g;
}

/* @draft 0x0049CE4E ff7 func_0049CE4E */
int *func_0049CE4E(S_0049D0CF_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_18;
    int unused_14a;
    int local_10e;
    S_00669EEE_m64 *local_Cg;
    S_0049CE4E_m8 *local_8g;
    int local_4i;

    local_18 = *arg2 & 0xffff;
    local_4i = 14 - arg0->f08;
    local_8g = (S_0049CE4E_m8 *)((int)arg2 + 4);
    local_Cg = (S_00669EEE_m64 *)arg0->f0C;
    for (local_10e = 0; local_10e < local_18; local_10e++, local_8g += 2) {
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_8g->f00);
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_8g->f02);
        *(Block8 *)((char *)arg0 + 200) = *(Block8 *)((char *)arg1 + local_8g->f04);
        *(Block8 *)((char *)arg0 + 208) = *(Block8 *)((char *)arg1 + local_8g->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192), (P_00A488B4 *)((int)arg0 + 200));
        func_006674CD();
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 208));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 32));
            func_0066BDE1((S_0066BCF7_8 *)((int)local_8g + 8), (S_0066BCF7_8 *)((int)local_8g + 12), (S_0066BCF7_8 *)((int)local_8g + 16), arg3, (P_00A76A28 *)((int)local_Cg + 4), (P_00A76A28 *)((int)local_Cg + 12), (P_00A76A28 *)((int)local_Cg + 20));
            func_0066BCF7((S_0066BCF7_8 *)((int)local_8g + 20), arg3, (P_00A76A28 *)((int)local_Cg + 28));
            local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x8000000;
            local_Cg->f07 = local_8g->f08 >> 24 | 0x38;
            func_00669EEE(local_Cg);
        }
    }
    return (int *)local_8g;
}

/* @draft 0x0049D02B ff7 func_0049D02B */
S_0044246C_m50 *func_0049D02B(S_0049D0CF_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f14 = *local_4i & ~0xffff;
    local_4i = func_0049D0CF(arg0, local_8a, local_4i, arg1);
    local_4i = func_0049D508(arg0, local_8a, local_4i, arg1);
    local_4i = func_0049D9DC(arg0, local_8a, local_4i, arg1);
    local_4i = func_0049DE02(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x0049D0CF ff7 func_0049D0CF */
int *func_0049D0CF(S_0049D0CF_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_24k;
    int unused_20c[2];
    int local_18g;
    S_0049D508_m14 *local_14e;
    S_0049D0CF_m10 *local_10c;
    int local_Ch;
    S_0049D0CF_m8 *local_8g;
    int unused_4m;

    local_24k = *arg2 & 0xffff;
    local_Ch = 14 - arg0->f08;
    local_10c = (S_0049D0CF_m10 *)((int)arg2 + 4);
    local_8g = arg0->f2C;
    local_14e = arg0->f0C;
    for (local_18g = 0; local_18g < local_24k; local_18g++, local_10c++, local_8g++) {
        if (local_8g->f0E) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 216) = *(Block8 *)local_8g;
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_10c->f00);
        arg0->fB8 -= arg0->fD8;
        arg0->fBA -= arg0->fDA;
        arg0->fBC -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_10c->f02);
        arg0->fC0 -= arg0->fD8;
        arg0->fC2 -= arg0->fDA;
        arg0->fC4 -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 200) = *(Block8 *)((char *)arg1 + local_10c->f04);
        arg0->fC8 -= arg0->fD8;
        arg0->fCA -= arg0->fDA;
        arg0->fCC -= arg0->fDC;
        arg0->f64 = arg0->fD8 + local_8g->f18;
        arg0->f68 = arg0->fDA + local_8g->f1A;
        arg0->f6C = arg0->fDC + local_8g->f1C;
        if (!D_00DB2454) {
            local_8g->f08 += local_8g->f10;
            local_8g->f0C += local_8g->f14;
            local_8g->f18 += local_8g->f20;
            local_8g->f1A += local_8g->f22;
            local_8g->f1C += local_8g->f24;
            local_8g->f22 += local_8g->f26;
            local_8g->f26 += local_8g->f26 >> 4;
        }
        func_0066239E((P_00B3F1F0 *)((int)local_8g + 8), (S_00663133_8 *)((int)arg0 + 82));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 52), (char *)((int)arg0 + 82), (S_00660E0B_8 *)((int)arg0 + 82));
        func_00663133((S_00663133_8 *)((int)arg0 + 82));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 82));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192), (P_00A488B4 *)((int)arg0 + 200));
        func_006674CD();
        local_14e->f00 = local_14e->f00 & 0xffffff | 0x7000000;
        local_14e->f04 = 0x26686868;
        local_14e->f14 = local_10c->f0C | arg0->f14;
        local_14e->f0C = local_10c->f08;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            local_8g->f0E = 1;
            continue;
        }
        local_14e->f1C = local_10c->f0E;
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18) {
            func_0066752E((int *)((int)arg0 + 32));
            func_00669EEE((S_00669EEE_m64 *)local_14e);
        }
    }
    arg0->f2C = local_8g;
    return (int *)local_10c;
}

/* @draft 0x0049D508 ff7 func_0049D508 */
int *func_0049D508(S_0049D0CF_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_24k;
    int unused_20c[2];
    int local_18g;
    S_0049D508_m14 *local_14e;
    S_0049D508_m10 *local_10c;
    int local_Ch;
    S_0049D0CF_m8 *local_8g;
    int unused_4m;

    local_24k = *arg2;
    local_Ch = 14 - arg0->f08;
    local_10c = (S_0049D508_m10 *)((int)arg2 + 4);
    local_8g = arg0->f2C;
    local_14e = arg0->f0C;
    for (local_18g = 0; local_18g < local_24k; local_18g++, local_10c++, local_8g++) {
        if (local_8g->f0E) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 216) = *(Block8 *)local_8g;
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_10c->f00);
        arg0->fB8 -= arg0->fD8;
        arg0->fBA -= arg0->fDA;
        arg0->fBC -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_10c->f02);
        arg0->fC0 -= arg0->fD8;
        arg0->fC2 -= arg0->fDA;
        arg0->fC4 -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 200) = *(Block8 *)((char *)arg1 + local_10c->f04);
        arg0->fC8 -= arg0->fD8;
        arg0->fCA -= arg0->fDA;
        arg0->fCC -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 208) = *(Block8 *)((char *)arg1 + local_10c->f06);
        arg0->fD0 -= arg0->fD8;
        arg0->fD2 -= arg0->fDA;
        arg0->fD4 -= arg0->fDC;
        arg0->f64 = arg0->fD8 + local_8g->f18;
        arg0->f68 = arg0->fDA + local_8g->f1A;
        arg0->f6C = arg0->fDC + local_8g->f1C;
        if (!D_00DB2454) {
            local_8g->f08 += local_8g->f10;
            local_8g->f0C += local_8g->f14;
            local_8g->f18 += local_8g->f20;
            local_8g->f1A += local_8g->f22;
            local_8g->f1C += local_8g->f24;
            local_8g->f22 += local_8g->f26;
            local_8g->f26 += local_8g->f26 >> 4;
        }
        func_0066239E((P_00B3F1F0 *)((int)local_8g + 8), (S_00663133_8 *)((int)arg0 + 82));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 52), (char *)((int)arg0 + 82), (S_00660E0B_8 *)((int)arg0 + 82));
        func_00663133((S_00663133_8 *)((int)arg0 + 82));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 82));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192), (P_00A488B4 *)((int)arg0 + 200));
        func_006674CD();
        local_14e->f00 = local_14e->f00 & 0xffffff | 0x9000000;
        local_14e->f04 = 0x2e686868;
        local_14e->f14 = local_10c->f0C | arg0->f14;
        local_14e->f0C = local_10c->f08;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            local_8g->f0E = 1;
            continue;
        }
        local_14e->f1C = local_10c->f0E;
        local_14e->f24 = local_10c->f10;
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 208));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 32));
            func_00669EEE((S_00669EEE_m64 *)local_14e);
        }
    }
    arg0->f2C = local_8g;
    return (int *)local_10c;
}

/* @draft 0x0049D9DC ff7 func_0049D9DC */
int *func_0049D9DC(S_0049D0CF_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_1Ck;
    int unused_18b;
    int local_14d;
    S_0049D9DC_m10 *local_10c;
    S_0049D9DC_mC *local_Ch;
    int local_8g;
    S_0049D0CF_m8 *local_4i;

    local_1Ck = *arg2;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_0049D9DC_mC *)((int)arg2 + 4);
    local_4i = arg0->f2C;
    local_10c = (S_0049D9DC_m10 *)arg0->f0C;
    for (local_14d = 0; local_14d < local_1Ck; local_14d++, local_Ch++, local_4i++) {
        if (local_4i->f0E) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 216) = *(Block8 *)local_4i;
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        arg0->fB8 -= arg0->fD8;
        arg0->fBA -= arg0->fDA;
        arg0->fBC -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        arg0->fC0 -= arg0->fD8;
        arg0->fC2 -= arg0->fDA;
        arg0->fC4 -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 200) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        arg0->fC8 -= arg0->fD8;
        arg0->fCA -= arg0->fDA;
        arg0->fCC -= arg0->fDC;
        arg0->f64 = arg0->fD8 + local_4i->f18;
        arg0->f68 = arg0->fDA + local_4i->f1A;
        arg0->f6C = arg0->fDC + local_4i->f1C;
        if (!D_00DB2454) {
            local_4i->f08 += local_4i->f10;
            local_4i->f0C += local_4i->f14;
            local_4i->f18 += local_4i->f20;
            local_4i->f1A += local_4i->f22;
            local_4i->f1C += local_4i->f24;
            local_4i->f22 += local_4i->f26;
            local_4i->f26 += local_4i->f26 >> 4;
        }
        func_0066239E((P_00B3F1F0 *)((int)local_4i + 8), (S_00663133_8 *)((int)arg0 + 82));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 52), (char *)((int)arg0 + 82), (S_00660E0B_8 *)((int)arg0 + 82));
        func_00663133((S_00663133_8 *)((int)arg0 + 82));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 82));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192), (P_00A488B4 *)((int)arg0 + 200));
        func_006674CD();
        local_10c->f04 = local_Ch->f08;
        local_10c->f0C = local_Ch->f0C;
        local_10c->f14 = local_Ch->f10;
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x6000000;
        *(u8 *)((char *)local_10c + 7) = 50;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            local_4i->f0E = 1;
            continue;
        }
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18) {
            func_0066752E((int *)((int)arg0 + 32));
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f2C = local_4i;
    return (int *)local_Ch;
}

/* @draft 0x0049DE02 ff7 func_0049DE02 */
int *func_0049DE02(S_0049D0CF_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_1Ck;
    int unused_18b;
    int local_14d;
    S_0049DE02_m10 *local_10c;
    S_0049DE02_mC *local_Ch;
    int local_8g;
    S_0049D0CF_m8 *local_4i;

    local_1Ck = *arg2;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_0049DE02_mC *)((int)arg2 + 4);
    local_4i = arg0->f2C;
    local_10c = (S_0049DE02_m10 *)arg0->f0C;
    for (local_14d = 0; local_14d < local_1Ck; local_14d++, local_Ch++, local_4i++) {
        if (local_4i->f0E) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 216) = *(Block8 *)local_4i;
        *(Block8 *)((char *)arg0 + 184) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        arg0->fB8 -= arg0->fD8;
        arg0->fBA -= arg0->fDA;
        arg0->fBC -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 192) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        arg0->fC0 -= arg0->fD8;
        arg0->fC2 -= arg0->fDA;
        arg0->fC4 -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 200) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        arg0->fC8 -= arg0->fD8;
        arg0->fCA -= arg0->fDA;
        arg0->fCC -= arg0->fDC;
        *(Block8 *)((char *)arg0 + 208) = *(Block8 *)((char *)arg1 + local_Ch->f06);
        arg0->fD0 -= arg0->fD8;
        arg0->fD2 -= arg0->fDA;
        arg0->fD4 -= arg0->fDC;
        arg0->f64 = arg0->fD8 + local_4i->f18;
        arg0->f68 = arg0->fDA + local_4i->f1A;
        arg0->f6C = arg0->fDC + local_4i->f1C;
        if (!D_00DB2454) {
            local_4i->f08 += local_4i->f10;
            local_4i->f0C += local_4i->f14;
            local_4i->f18 += local_4i->f20;
            local_4i->f1A += local_4i->f22;
            local_4i->f1C += local_4i->f24;
            local_4i->f22 += local_4i->f26;
            local_4i->f26 += local_4i->f26 >> 4;
        }
        func_0066239E((P_00B3F1F0 *)((int)local_4i + 8), (S_00663133_8 *)((int)arg0 + 82));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 52), (char *)((int)arg0 + 82), (S_00660E0B_8 *)((int)arg0 + 82));
        func_00663133((S_00663133_8 *)((int)arg0 + 82));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 82));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 184), (P_00A488B4 *)((int)arg0 + 192), (P_00A488B4 *)((int)arg0 + 200));
        func_006674CD();
        local_10c->f04 = local_Ch->f08;
        local_10c->f0C = local_Ch->f0C;
        local_10c->f14 = local_Ch->f10;
        local_10c->f1C = local_Ch->f14;
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_10c + 7) = 58;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            local_4i->f0E = 1;
            continue;
        }
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 208));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 32));
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f2C = local_4i;
    return (int *)local_Ch;
}

/* @draft 0x0049E2C6 ff7 func_0049E2C6 */
void func_0049E2C6(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_0049E2C6_m24 *local_24g;
    S_0049D0CF_8 *local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int unused_8k;
    int local_4i;

    local_24g = (S_0049E2C6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06 + local_24g->f14;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_Cj = local_24g->f10;
    local_10a = local_Cj;
    local_14p = local_10a;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_14p);
    local_20d = (S_0049D0CF_8 *)func_00660AC0(0);
    local_20d->f00 = (int *)D_007F2E88;
    local_20d->f04 = D_00BD27D8 + 112;
    local_20d->f08 = 12;
    local_20d->f0C = (S_0049D508_m14 *)func_00666D07();
    local_20d->f10 = 0;
    func_00662E1F(0, 0, 0);
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(0, D_00AB7580));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(1, D_00AB7580));
    if (local_24g->f02 < 2) {
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
        func_00663133((S_00663133_8 *)(int)local_44j);
        func_006631C7((S_00660E0B_8 *)(int)local_44j);
        func_00666D40();
        local_4i = 0;
        D_00AB7570 = func_0049C84E(local_20d, local_4i);
    } else {
        func_00666D40();
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)((int)local_20d + 52));
        local_20d->f2C = (S_0049D0CF_m8 *)D_00AA1188;
        D_00AB7570 = func_0049D02B(local_20d, 0);
    }
    if (local_24g->f02 >= 16) {
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_24g->f02 < 2) {
            local_24g->f14 += local_24g->f16;
        }
        local_24g->f02++;
    }
}

/* @draft 0x0049E4C8 ff7 func_0049E4C8 */
void func_0049E4C8(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_0049E4C8_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_0049E4C8_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0xfc00;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_00662598((P_009E5084 *)(int)local_1Ch, (S_005D2B8F_C *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f10;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(7, D_00AB7580);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 4) {
        local_14p->f0A = (local_20g->f02 - 4) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00AB7570 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00AB7570);
    if (local_20g->f02 >= 12) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f10 += local_20g->f12;
        local_20g->f02++;
    }
}

/* @draft 0x0049E663 ff7 func_0049E663 */
void func_0049E663(void)
{
    int local_18;
    S_0049E663_m14 *local_14g;
    S_0049E663_m10 *local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14g = (S_0049E663_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_Cg = local_14g->f1A;
        if (local_14g->f02 == D_007F5B70[local_Cg] && local_Cg < 6) {
            local_4i = local_14g->f10;
            if (local_4i > 1000) {
                local_4i = 1000;
            }
            local_18 = (local_4i << 12) / 0x4e2;
            for (local_8g = 0; local_8g < 6; local_8g++) {
                if (local_Cg < 3) {
                    local_10e = (S_0049E663_m10 *)(func_005BEBC0((int)func_0049EA76) * 32 + (int)&D_00BECDC8[0].f00);
                    local_10e->f14 = rand() % 0x7d0 + 0xfa0;
                    local_10e->f18 = D_007F5B80[local_Cg] + (local_10e->f14 & 3);
                    local_10e->f16 = local_10e->f14 / local_10e->f18;
                } else {
                    local_10e = (S_0049E663_m10 *)(func_005BEBC0((int)func_0049E8AA) * 32 + (int)&D_00BECDC8[0].f00);
                    local_10e->f14 = rand() % 0x7d0 + 0xfa0;
                    local_10e->f16 = local_10e->f14 / (D_007F5B80[local_Cg] + (local_10e->f14 & 3));
                    local_10e->f18 = 24 - D_007F5B70[local_Cg];
                }
                *(Block8 *)((char *)local_10e + 4) = *(Block8 *)((char *)local_14g + 4);
                local_10e->f0C = D_007F5B50[local_8g] + D_007F5B90[local_Cg];
                local_10e->f0E = D_007F5B60[local_8g] + D_007F5BA0[local_Cg];
                local_10e->f10 = local_18;
            }
            local_Cg++;
            local_14g->f1A = local_Cg;
        }
        if (local_14g->f02 == 24) {
            func_005BFAB7(1);
        } else if (local_14g->f02 == 26) {
            func_005BFBAC(4);
            local_14g->f00 = 0xffff;
        }
        local_14g->f02++;
    }
}

/* @draft 0x0049E8AA ff7 func_0049E8AA */
void func_0049E8AA(void)
{
    s16 local_70j[2];
    s16 local_6Cj;
    S_0049E8AA_m68 *local_68h;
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

    local_68h = (S_0049E8AA_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14a->f00 = func_00688905(6, D_00AB7580);
    local_14a->f04 = 8;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    D_00AB7570 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00AB7570);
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

/* @draft 0x0049EA76 ff7 func_0049EA76 */
void func_0049EA76(void)
{
    s16 local_70j[2];
    s16 local_6Cj;
    S_0049EA76_m68 *local_68h;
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

    local_68h = (S_0049EA76_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14a->f04 = 8;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    if (local_68h->f02 >= local_68h->f18) {
        local_14a->f0A -= (local_68h->f02 - local_68h->f18) * 21;
    }
    local_14a->f00 = func_00688905(6, D_00AB7580);
    D_00AB7570 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00AB7570);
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

/* @draft 0x0049EC7A ff7 func_0049EC7A */
void func_0049EC7A(void)
{
    S_0049EC7A_m34 *local_34k;
    S_0049EC7A_m30 *local_30;
    int unused_2Cf;
    int local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_30 = (S_0049EC7A_m30 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_30->f02 >= 1 && local_30->f02 <= 9) {
            local_Cj = local_30->f10 >> 1;
            local_20e = local_Cj >> 1;
            local_24d = 0x2bc0;
            for (local_4i = 0; local_4i < 8; local_4i++) {
                local_34k = (S_0049EC7A_m34 *)(func_005BEBC0((int)func_0049EE57) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ce = rand() % 0x1000 - 0x800;
                local_18c = -(rand() % 0x800);
                local_14a = rand() % 0x1000 - 0x800;
                func_00663370((P_00A21A58 *)(int)&local_1Ce, (P_00A21A58 *)(int)&local_1Ce);
                local_8h = local_Cj + rand() % local_20e;
                local_34k->f04 = local_30->f04 + (local_8h * local_1Ce >> 12);
                local_34k->f06 = local_8h * local_18c >> 12;
                local_34k->f08 = local_30->f08 + (local_8h * local_14a >> 12);
                *(Block16 *)((char *)local_34k + 12) = *(Block16 *)&local_1Ce;
                local_28f = rand() % 0x1100 + 0xa00;
                local_34k->f1C = local_24d * local_28f >> 12;
                local_34k->f1E = rand() % 210 + 130;
            }
        }
        if (local_30->f02 >= 16) {
            local_30->f00 = 0xffff;
        }
        local_30->f02++;
    }
}

/* @draft 0x0049EE57 ff7 func_0049EE57 */
void func_0049EE57(void)
{
    S_0049EE57_m14 *local_14i;
    int local_10d;
    int unused_C;
    P_00A21A58 *local_8f;
    int local_4i;

    local_14i = (S_0049EE57_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8f = func_00660AC0(0);
    *(Block16 *)((char *)local_8f + 128) = *(Block16 *)((char *)local_14i + 12);
    local_4i = func_005D31B0((P_00A97BB4 *)D_007F5B08, (P_00A97BB4 *)((int)local_8f + 128), (P_00A21A58 *)((int)local_8f + 144));
    func_005D3261(local_4i, (S_005D3261_C *)((int)local_8f + 82), (S_005D3261_10 *)((int)local_8f + 144));
    local_8f->f64 = local_14i->f04;
    local_8f->f68 = local_14i->f06;
    local_8f->f6C = local_14i->f08;
    local_8f->f78 = local_14i->f1C;
    local_8f->f74 = local_8f->f78;
    local_8f->f70 = local_8f->f74;
    func_00662E50((S_005D2B8F_C *)((int)local_8f + 82), (P_00A97BB4 *)((int)local_8f + 112));
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)((int)local_8f + 82), (S_00660E0B_8 *)((int)local_8f + 82));
    func_00663133((S_00663133_8 *)((int)local_8f + 82));
    func_006631C7((S_00660E0B_8 *)((int)local_8f + 82));
    D_007F5B3C = local_14i->f02;
    D_007F5B30 = func_00688985(4, D_00AB7580);
    D_007F5B34 = func_00688945(4, D_00AB7580);
    D_00AB7570 = func_005D1F6B((S_005D1F6B_8 *)&D_007F5B30, D_00BD27D8 + 112, 12, D_00AB7570);
    if (local_14i->f02 >= 7) {
        local_14i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_10d = local_14i->f1E;
        local_14i->f04 += local_10d * local_8f->f80 >> 12;
        local_14i->f06 += local_10d * local_8f->f84 >> 12;
        local_14i->f08 += local_10d * local_8f->f88 >> 12;
        local_14i->f02++;
    }
}

/* WHAT IT DOES: Draws a ribbon wound round an axis, with the depth of each corner.
 * HOW: As in brizag: three points turned about the axis again and again, two quads for each
 *      turn, colours that go up and down along the ribbon. Here the depth of each corner is
 *      read back after the projection and handed to the drawing function.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0049F07E ff7 func_0049F07E */
void func_0049F07E(void)
{
    S_005BA91C_m1C *local_5Cl;
    S_005BA91C_m1C *local_58j;
    int local_54g;
    int local_50g;
    int local_4Ck;
    int local_48e;
    int local_44e;
    int local_40g;
    int local_3Cg;
    int local_38c;
    int local_34e;
    int local_30b;
    int local_2Cf;
    int local_28c;
    S_0049F07E_m24 *local_24p;
    int local_20a;
    S_0049F07E_m1C *local_1Cd;
    int local_18n;
    int local_14o;
    S_0049F07E_m10 *local_10o;
    int unused_Co;
    S_0049F07E_m8 *local_8i;
    int local_4i;

    local_24p = (S_0049F07E_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8i = (S_0049F07E_m8 *)func_00660AC0(0);
    local_10o = (S_0049F07E_m10 *)func_00666D07();
    local_8i->f00 = 0;
    local_8i->f02 = local_24p->f06;
    local_8i->f04 = 0;
    func_0066239E((P_00B3F1F0 *)local_8i, (S_00663133_8 *)((int)local_8i + 16));
    local_8i->f22 = D_00AB7578;
    local_8i->f26 = local_24p->f04;
    local_8i->f2A = D_00AB757C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)((int)local_8i + 16), (S_00660E0B_8 *)((int)local_8i + 16));
    local_8i->f08 = 0;
    local_8i->f0A = local_24p->f10;
    local_8i->f0C = 0;
    func_0066239E((P_00B3F1F0 *)((int)local_8i + 8), (S_00663133_8 *)((int)local_8i + 46));
    local_8i->f54 = local_24p->f18;
    local_8i->f56 = 0;
    local_8i->f58 = 0;
    local_8i->f64 = local_24p->f18 - local_24p->f1C - local_24p->f1C;
    local_8i->f66 = -local_24p->f1A;
    local_8i->f68 = 0;
    local_8i->f74 = local_24p->f18 - local_24p->f1C;
    local_8i->f76 = local_24p->f1A;
    local_8i->f78 = 0;
    local_8i->f7C = D_007F5730[local_24p->f1E];
    local_8i->f80 = D_007F5734[local_24p->f1E];
    local_8i->f84 = D_007F5738[local_24p->f1E];
    local_8i->f88 = D_007F573C[local_24p->f1E];
    if (local_24p->f02 >= local_24p->f14) {
        local_4i = 0x1000 / local_24p->f16 * (local_24p->f02 - local_24p->f14);
        func_00662E1F(0, 0, 0);
        func_0066BDE1((S_0066BCF7_8 *)((int)local_8i + 124), (S_0066BCF7_8 *)((int)local_8i + 128), (S_0066BCF7_8 *)((int)local_8i + 132), local_4i, (P_00A76A28 *)((int)local_8i + 124), (P_00A76A28 *)((int)local_8i + 128), (P_00A76A28 *)((int)local_8i + 132));
        func_0066BCF7((S_0066BCF7_8 *)((int)local_8i + 136), local_4i, (P_00A76A28 *)((int)local_8i + 136));
    } else if (local_24p->f02 < 6) {
        local_4i = 0x1000 - local_24p->f02 * 682;
        func_00662E1F(0, 0, 0);
        func_0066BDE1((S_0066BCF7_8 *)((int)local_8i + 124), (S_0066BCF7_8 *)((int)local_8i + 128), (S_0066BCF7_8 *)((int)local_8i + 132), local_4i, (P_00A76A28 *)((int)local_8i + 124), (P_00A76A28 *)((int)local_8i + 128), (P_00A76A28 *)((int)local_8i + 132));
        func_0066BCF7((S_0066BCF7_8 *)((int)local_8i + 136), local_4i, (P_00A76A28 *)((int)local_8i + 136));
    }
    *(ColorCode *)&local_8i->f8C = *(ColorCode *)&local_8i->f7C;
    *(ColorCode *)&local_8i->f90 = *(ColorCode *)&local_8i->f84;
    local_18n = local_24p->f0A;
    local_20a = local_18n / 2;
    func_006631C7((S_00660E0B_8 *)((int)local_8i + 16));
    for (local_14o = 0; local_14o < local_18n; local_14o++) {
        *(Block8 *)((char *)local_8i + 76) = *(Block8 *)((char *)local_8i + 84);
        func_00663133((S_00663133_8 *)((int)local_8i + 46));
        func_0066748E((P_00A9D7E0 *)((int)local_8i + 76));
        func_006675C6();
        local_1Cd = (S_0049F07E_m1C *)((int)local_10o + 36);
        *(Block8 *)((char *)local_8i + 92) = *(Block8 *)((char *)local_8i + 100);
        func_006675DE((S_006675DE_8 *)((int)local_8i + 164));
        func_0066748E((P_00A9D7E0 *)((int)local_8i + 92));
        func_006675C6();
        local_8i->f54 = local_8i->fA4;
        local_8i->f56 = local_8i->fA8;
        local_8i->f58 = local_8i->fAC;
        *(Block8 *)((char *)local_8i + 108) = *(Block8 *)((char *)local_8i + 116);
        func_006675DE((S_006675DE_8 *)((int)local_8i + 164));
        func_0066748E((P_00A9D7E0 *)((int)local_8i + 108));
        func_006675C6();
        local_8i->f64 = local_8i->fA4;
        local_8i->f66 = local_8i->fA8;
        local_8i->f68 = local_8i->fAC;
        func_006675DE((S_006675DE_8 *)((int)local_8i + 164));
        local_8i->f74 = local_8i->fA4;
        local_8i->f76 = local_8i->fA8;
        local_8i->f78 = local_8i->fAC;
        func_00663133((S_00663133_8 *)((int)local_8i + 16));
        func_00666D40();
        local_8i->f9C = func_006676F5((P_00A9D7E0 *)((int)local_8i + 76), (P_00A488B4 *)((int)local_8i + 84), (P_00A488B4 *)((int)local_8i + 116), (int *)((int)local_1Cd + 8), (int *)((int)local_1Cd + 16), (int *)((int)local_1Cd + 32), (int)local_8i + 152, (int *)((int)local_8i + 160));
        local_58j = func_00666A75(0);
        local_3Cg = local_58j->f08;
        local_4Ck = local_58j->f0C;
        local_58j = func_00666A75(1);
        local_40g = local_58j->f08;
        local_50g = local_58j->f0C;
        local_58j = func_00666A75(2);
        local_48e = local_58j->f08;
        local_28c = local_58j->f0C;
        if (local_14o < local_20a) {
            local_4i = (local_14o + 1 << 12) / local_20a;
        } else {
            local_4i = (local_18n - local_14o << 12) / local_20a;
        }
        local_8i->f9C = func_006676F5((P_00A9D7E0 *)((int)local_8i + 92), (P_00A488B4 *)((int)local_8i + 100), (P_00A488B4 *)((int)local_8i + 108), (int *)((int)local_10o + 8), (int *)((int)local_10o + 16), (int *)((int)local_1Cd + 24), (int)local_8i + 152, (int *)((int)local_8i + 160));
        local_5Cl = func_00666A75(0);
        local_2Cf = local_5Cl->f08;
        local_34e = local_5Cl->f0C;
        local_5Cl = func_00666A75(1);
        local_30b = local_5Cl->f08;
        local_38c = local_5Cl->f0C;
        local_5Cl = func_00666A75(2);
        local_44e = local_5Cl->f08;
        local_54g = local_5Cl->f0C;
        local_10o->f18 = local_1Cd->f08;
        local_10o->f20 = local_1Cd->f10;
        local_10o->f00 = local_10o->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_10o + 7) = 56;
        local_1Cd->f00 = local_1Cd->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_1Cd + 7) = 56;
        func_0066752E((int *)((int)local_8i + 156));
        func_00662E1F(*(u8 *)((char *)local_8i + 128), *(u8 *)((char *)local_8i + 129), *(u8 *)((char *)local_8i + 130));
        func_0066755B((S_0066755B_8 *)((int)local_8i + 124));
        func_0066754E(local_4i);
        func_006675A9();
        local_10o->f04 = local_8i->f8C | 0x3a000000;
        local_10o->f14 = local_8i->f90;
        local_1Cd->f04 = local_8i->f90 | 0x3a000000;
        local_1Cd->f14 = local_8i->f8C;
        func_00667582((S_00667582_8 *)((int)local_8i + 140));
        func_00662E1F(*(u8 *)((char *)local_8i + 136), *(u8 *)((char *)local_8i + 137), *(u8 *)((char *)local_8i + 138));
        func_0066755B((S_0066755B_8 *)((int)local_8i + 132));
        func_006675A9();
        local_10o->f0C = local_8i->f8C;
        local_1Cd->f1C = local_8i->f8C;
        func_00667582((S_00667582_8 *)((int)local_8i + 144));
        local_10o->f1C = local_8i->f90;
        local_1Cd->f0C = local_8i->f90;
        func_00666A17(local_2Cf, local_34e, local_30b, local_38c, local_3Cg, local_4Ck, local_40g, local_50g);
        func_00669EEE((S_00669EEE_m64 *)local_10o);
        func_00666A17(local_3Cg, local_4Ck, local_40g, local_50g, local_44e, local_54g, local_48e, local_28c);
        func_00669EEE((S_00669EEE_m64 *)local_1Cd);
    }
    D_00AB7570 = (S_0044246C_m50 *)local_10o;
    if (local_24p->f02 >= local_24p->f12) {
        local_24p->f00 = 0xffff;
    }
    if (D_00DB2454) {
        return;
    }
    if (local_24p->f0A >= local_24p->f0E) {
        local_24p->f06 += local_24p->f08;
    }
    local_24p->f0A += local_24p->f0C;
    local_24p->f0A = local_24p->f0A < 2 ? 2 : (s16)(local_24p->f0A > local_24p->f0E ? local_24p->f0E : local_24p->f0A);
    local_24p->f02++;
}

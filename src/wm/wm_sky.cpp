#include "game.h"

/* @draft 0x00749A20 ff7 func_00749A20 */
void func_00749A20(void)
{
    D_00E1D1A8 = 1;
    D_00E1D1AC = 0;
}

/* @draft 0x00749A39 ff7 func_00749A39 */
void func_00749A39(void)
{
    D_00E1D1A8 = 0;
}

/* @draft 0x00749A48 ff7 func_00749A48 */
void func_00749A48(void)
{
    D_00E1D1B0 = 1;
    func_00749A20();
}

/* @draft 0x00749A5C ff7 func_00749A5C */
void func_00749A5C(void)
{
    D_00E1D1B0 = 0;
    func_00749A39();
}

/* @draft 0x00749A70 ff7 func_00749A70 */
int func_00749A70(void)
{
    return D_00E1D1B0;
}

/* @draft 0x00749A7A ff7 func_00749A7A */
void func_00749A7A(void)
{
    D_00E1D16C = 0;
}

/* @draft 0x00749A89 ff7 func_00749A89 */
int func_00749A89(s16 arg0)
{
    if (D_00E1D16C & 1 << arg0 && !(D_00E1D16C & ~((1 << arg0 + 1) - 1))) {
        return 1;
    }
    if (1 << arg0 > D_00E1D16C) {
        if (D_00E1D16C == 1) {
            func_00746880();
        } else if (D_00E1D16C & 4) {
            func_0075EDED();
        }
        D_00E1D16C |= 1 << arg0;
        return 1;
    }
    return 0;
}

/* @draft 0x00749B1E ff7 func_00749B1E */
void func_00749B1E(s16 arg0)
{
    u32 local_4i;

    if (D_00E1D16C & ~((1 << arg0 + 1) - 1) || !(D_00E1D16C & 1 << arg0)) {
        func_00742B60(80);
    }
    D_00E1D16C &= ~(1 << arg0);
    if (arg0) {
        for (local_4i = 1 << arg0 - 1; local_4i && !(D_00E1D16C & local_4i); local_4i >>= 1) {
        }
        if (local_4i == 1) {
            func_00746944();
        }
    }
}

/* WHAT IT DOES: Starts the random numbers of the world map from a seed.
 * HOW: Makes 17 words from the top bits of a simple generator, fills up to 521 words with shifts and
 *      exclusive ors of earlier ones, copies them to D_00E1CB38 and mixes that three times.
 * Entry: the seed.
 * Exit: nothing; D_00E1B720 is 520, so the next number starts a new round. */
/* @implements 0x00749BC1 ff7 func_00749BC1 */
void func_00749BC1(int arg0)
{
    int local_830k;
    int local_82Cl;
    u32 local_828[521];
    u32 local_4i;

    local_4i = 0;
    for (local_82Cl = 0; local_82Cl <= 16; local_82Cl++) {
        for (local_830k = 0; local_830k < 32; local_830k++) {
            arg0 = arg0 * 0x5d588b65 + 1;
            local_4i = local_4i >> 1 | arg0 & ~0x7fffffff;
        }
        local_828[local_82Cl] = local_4i;
    }
    local_828[16] = local_828[16] << 23 ^ local_828[0] >> 9 ^ local_828[15];
    for (local_82Cl = 17; local_82Cl <= 520; local_82Cl++) {
        local_828[local_82Cl] = local_828[local_82Cl - 17] << 23 ^ local_828[local_82Cl - 16] >> 9 ^ local_828[local_82Cl - 1];
    }
    for (local_82Cl = 0; local_82Cl < 521; local_82Cl++) {
        D_00E1CB38[local_82Cl] = local_828[local_82Cl];
    }
    func_00749D33();
    func_00749D33();
    func_00749D33();
    D_00E1B720 = 520;
}

/* @draft 0x00749D33 ff7 func_00749D33 */
void func_00749D33(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 32; local_4i++) {
        D_00E1CB38[local_4i] ^= D_00E1CD21[local_4i];
    }
    for (local_4i = 32; local_4i < 521; local_4i++) {
        D_00E1CB38[local_4i] ^= D_00E1CB18[local_4i];
    }
}

/* @draft 0x00749DA8 ff7 func_00749DA8 */
int func_00749DA8(void)
{
    D_00E1B720++;
    if (D_00E1B720 >= 521) {
        func_00749D33();
        D_00E1B720 = 0;
    }
    return D_00E1CB38[D_00E1B720];
}

/* @draft 0x00749DE3 ff7 func_00749DE3 */
int func_00749DE3(S_00749DE3_8 *arg0, S_0074B259_m4 *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = arg0->f00 - arg1->f00 > 0 ? arg0->f00 - arg1->f00 : -(arg0->f00 - arg1->f00);
    if (local_4i >= 0x24000) {
        local_4i = 0x48000 - local_4i;
    }
    local_8 = arg0->f04 - arg1->f04 > 0 ? arg0->f04 - arg1->f04 : -(arg0->f04 - arg1->f04);
    local_Cb = arg0->f08 - arg1->f08 > 0 ? arg0->f08 - arg1->f08 : -(arg0->f08 - arg1->f08);
    if (local_Cb >= 0x1c000) {
        local_Cb = 0x38000 - local_Cb;
    }
    return local_4i + local_8 + local_Cb;
}

/* @draft 0x00749EC0 ff7 func_00749EC0 */
void func_00749EC0(P_009E5084 *arg0, s16 arg1)
{
    int local_3Cn;
    int local_38h;
    int local_34g;
    int unused_30o;
    int local_2Cf[8];
    int local_Ch;
    s16 local_8g[2];
    s16 local_4i;

    if (arg0) {
        local_34g = 0;
        local_38h = local_34g;
        local_3Cn = local_38h;
        local_4i = 0;
        local_8g[0] = local_4i;
        local_8g[1] = arg1;
        func_0066239E((P_00B3F1F0 *)(int)local_8g, (S_00663133_8 *)(int)local_2Cf);
        func_00663133((S_00663133_8 *)(int)local_2Cf);
        func_00663226((S_00660E0B_8 *)(int)local_2Cf, (S_00663226_C *)(int)&local_3Cn);
        func_006631C7((S_00660E0B_8 *)(int)local_2Cf);
        func_0066298C(arg0, (P_00A21A58 *)(int)&local_3Cn, (int *)(int)&local_Ch);
        arg0->f00 = local_3Cn;
        arg0->f02 = local_38h;
        arg0->f04 = local_34g;
    }
}

/* @draft 0x00749F69 ff7 func_00749F69 */
s16 func_00749F69(int arg0, int arg1)
{
    s16 local_8a;
    s16 local_4i;

    local_8a = 0;
    local_4i = 0;
    if (arg0 || arg1) {
        if (arg1 >= 0) {
            if (arg0 >= 0) {
                local_8a = arg0 >= arg1 ? 0x400 - D_00E28708[arg1 * 256 / arg0] : D_00E28708[arg0 * 256 / arg1];
            } else {
                local_8a = -arg0 <= arg1 ? -D_00E28708[-arg0 * 256 / arg1] : D_00E28708[arg1 * 256 / -arg0] - 0x400;
            }
        } else if (arg0 < 0) {
            local_8a = -arg0 >= -arg1 ? -D_00E28708[-arg1 * 256 / -arg0] - 0x400 : D_00E28708[-arg0 * 256 / -arg1] - 0x800;
        } else {
            local_8a = arg0 <= -arg1 ? 0x800 - D_00E28708[arg0 * 256 / -arg1] : D_00E28708[-arg1 * 256 / arg0] + 0x400;
        }
    }
    return local_8a;
}

/* @draft 0x0074A0EE ff7 func_0074A0EE */
s16 func_0074A0EE(S_0074A0EE_8 *arg0, S_0074B259_m4 *arg1)
{
    return func_00749F69(arg1->f00 - arg0->f00, arg1->f08 - arg0->f08);
}

/* @draft 0x0074A113 ff7 func_0074A113 */
void func_0074A113(void)
{
    int unused_8d;
    S_0074A113_m4 *local_4i;

    local_4i = (S_0074A113_m4 *)D_0095B220;
    local_4i->f0C = D_0095B218;
    local_4i->f04 = D_0095B218;
    local_4i->f0D = D_0095B219;
    local_4i->f05 = D_0095B219;
    local_4i->f0E = D_0095B21A;
    local_4i->f06 = D_0095B21A;
    local_4i->f1C = D_0095B21C;
    local_4i->f14 = D_0095B21C;
    local_4i->f1D = D_0095B21D;
    local_4i->f15 = D_0095B21D;
    local_4i->f1E = D_0095B21E;
    local_4i->f16 = D_0095B21E;
    local_4i->f28 = D_0095B218 << 16 | D_0095B219 * 256 | D_0095B21A;
    local_4i->f24 = local_4i->f28;
    local_4i->f30 = D_0095B21C << 16 | D_0095B21D * 256 | D_0095B21E;
    local_4i->f2C = local_4i->f30;
    local_4i->f24 |= ~0x7fffffff;
    local_4i->f28 |= ~0x7fffffff;
    local_4i->f2C |= ~0x7fffffff;
    local_4i->f30 |= ~0x7fffffff;
    local_4i->f20 = D_00DD7EE0;
    local_4i->f10 = D_00DD7EE0;
    local_4i->f22 = D_00DD7FC0 * 180;
    local_4i->f1A = local_4i->f22;
    D_00E1B71C = 0;
}

/* @draft 0x0074A2A5 ff7 func_0074A2A5 */
S_007447F3_m8 *func_0074A2A5(void)
{
    return (S_007447F3_m8 *)D_0095B220;
}

/* @draft 0x0074A2AF ff7 func_0074A2AF */
int func_0074A2AF(void)
{
    return 0;
}

/* @draft 0x0074A2B6 ff7 func_0074A2B6 */
int func_0074A2B6(void)
{
    return D_00E1B71C;
}

/* @draft 0x0074A2C0 ff7 func_0074A2C0 */
void func_0074A2C0(s16 arg0)
{
    int local_F0a;
    int local_ECe;
    int local_E8o;
    int unused_E4k;
    int local_E0p[8];
    int local_C0n;
    float local_BCa;
    s16 local_B8o[2];
    s16 local_B4l;
    int local_B0l[16];
    int local_70d;
    S_0074A2C0_m6C *local_6Cd;
    float local_68b;
    int local_64b[16];
    s16 local_24p[2];
    s16 local_20a;
    int local_1Cd;
    int local_18n;
    int local_14o;
    int local_10o;
    float local_Ck;
    int unused_8l;
    float local_4i;

    local_6Cd = (S_0074A2C0_m6C *)D_0095B220;
    local_B8o[0] = 0;
    local_B8o[1] = -D_00DD7FEC;
    local_B4l = 0xc000;
    func_00749EC0((P_009E5084 *)(int)local_B8o, -arg0);
    func_007434FA((int)local_B8o);
    local_14o = 0;
    local_18n = local_14o;
    local_1Cd = local_18n;
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_64b);
    func_0067C95F((int)local_64b, (int)local_B0l);
    func_0066C8B0((int)local_B0l, (int)&local_1Cd, (int)&local_10o);
    local_BCa = 1.0f / (local_4i * D_00DD7EE8);
    local_68b = local_Ck * local_BCa;
    local_C0n = (int)local_68b + 26;
    D_00E1B71C = local_C0n;
    local_24p[1] = 0;
    local_24p[0] = local_24p[1];
    local_20a = func_007434D9();
    func_0066239E((P_00B3F1F0 *)(int)local_24p, (S_00663133_8 *)(int)local_E0p);
    func_00663133((S_00663133_8 *)(int)local_E0p);
    local_F0a = D_00E1DA0C + 160;
    local_ECe = local_C0n;
    local_E8o = 0;
    func_00663226((S_00660E0B_8 *)(int)local_E0p, (S_00663226_C *)(int)&local_F0a);
    func_006631C7((S_00660E0B_8 *)(int)local_E0p);
    local_B4l = 0;
    local_B8o[0] = 0xff4c;
    local_B8o[1] = -local_C0n - 24;
    func_0066298C((P_009E5084 *)(int)local_B8o, (P_00A21A58 *)(int)&local_F0a, (int *)(int)&local_70d);
    local_6Cd->f08 = local_F0a * D_00DD7FC0;
    local_6Cd->f0A = local_ECe * D_00DD7FC0;
    local_B8o[0] = 180;
    local_B8o[1] = -local_C0n - 24;
    func_0066298C((P_009E5084 *)(int)local_B8o, (P_00A21A58 *)(int)&local_F0a, (int *)(int)&local_70d);
    local_6Cd->f10 = local_F0a * D_00DD7FC0;
    local_6Cd->f12 = local_ECe * D_00DD7FC0;
    local_B8o[0] = 0xff4c;
    local_B8o[1] = 0;
    func_0066298C((P_009E5084 *)(int)local_B8o, (P_00A21A58 *)(int)&local_F0a, (int *)(int)&local_70d);
    local_6Cd->f18 = local_F0a * D_00DD7FC0;
    local_6Cd->f1A = local_ECe * D_00DD7FC0;
    local_B8o[0] = 180;
    local_B8o[1] = 0;
    func_0066298C((P_009E5084 *)(int)local_B8o, (P_00A21A58 *)(int)&local_F0a, (int *)(int)&local_70d);
    local_6Cd->f20 = local_F0a * D_00DD7FC0;
    local_6Cd->f22 = local_ECe * D_00DD7FC0;
}

/* @draft 0x0074A593 ff7 func_0074A593 */
void func_0074A593(void)
{
    int local_8a;
    S_0074A593_m4 *local_4i;

    for (local_8a = 0; local_8a < 1; local_8a++) {
        for (local_4i = (S_0074A593_m4 *)(local_8a * 144 + (int)D_00E1B958); (u32)(int)local_4i < local_8a * 144 + (int)D_00E1B9E8; local_4i++) {
            local_4i->f06 = 64;
            local_4i->f05 = 64;
            local_4i->f04 = 64;
            local_4i->f2C = -0x7f808081;
            local_4i->f15 = 0;
            local_4i->f0D = 0;
            local_4i->f25 = 63;
            local_4i->f1D = 63;
            local_4i->f28 = D_00E1D9D4;
        }
        local_4i = (S_0074A593_m4 *)D_0095B258;
        local_4i->f28 = D_00E1D9D8;
    }
    D_00E1C0CC = 0;
}

/* @draft 0x0074A653 ff7 func_0074A653 */
void func_0074A653(S_0074A653_8 *arg0)
{
    S_0074A653_m20 *local_20k;
    S_0074A653_m1C *local_1Cl;
    S_0074A653_m18 *local_18g;
    S_0074A653_m14 *local_14e;
    float local_10c;
    float local_Ch;
    float local_8g;
    float local_4i;

    local_8g = (float)arg0->f0C * arg0->f28->f24;
    local_Ch = (float)arg0->f14 * arg0->f28->f24;
    local_10c = (float)arg0->f0D * arg0->f28->f28;
    local_4i = (float)arg0->f1D * arg0->f28->f28;
    arg0->f08 *= D_00DD7FC0;
    arg0->f0A *= D_00DD7FC0;
    arg0->f10 *= D_00DD7FC0;
    arg0->f12 *= D_00DD7FC0;
    arg0->f18 *= D_00DD7FC0;
    arg0->f1A *= D_00DD7FC0;
    arg0->f20 *= D_00DD7FC0;
    arg0->f22 *= D_00DD7FC0;
    if (func_0066DC3B(1, arg0->f28) && func_00742B29()) {
        local_14e = (S_0074A653_m14 *)arg0->f28->f70;
        local_14e->f00 = (float)arg0->f08;
        local_14e->f04 = (float)arg0->f0A;
        local_14e->f08 = 0x3f7fbe77;
        local_14e->f0C = 0x3f800000;
        local_14e->f10 = arg0->f2C;
        local_14e->f14 = -0x1000000;
        local_14e->f18 = *(int *)&local_8g;
        local_14e->f1C = *(int *)&local_10c;
        local_18g = (S_0074A653_m18 *)((int)arg0->f28->f70 + 32);
        local_18g->f00 = (float)arg0->f10;
        local_18g->f04 = (float)arg0->f12;
        local_18g->f08 = 0x3f7fbe77;
        local_18g->f0C = 0x3f800000;
        local_18g->f10 = arg0->f2C;
        local_18g->f14 = -0x1000000;
        local_18g->f18 = *(int *)&local_Ch;
        local_18g->f1C = *(int *)&local_10c;
        local_1Cl = (S_0074A653_m1C *)((int)arg0->f28->f70 + 64);
        local_1Cl->f00 = (float)arg0->f18;
        local_1Cl->f04 = (float)arg0->f1A;
        local_1Cl->f08 = 0x3f7fbe77;
        local_1Cl->f0C = 0x3f800000;
        local_1Cl->f10 = arg0->f2C;
        local_1Cl->f14 = -0x1000000;
        local_1Cl->f18 = *(int *)&local_8g;
        local_1Cl->f1C = *(int *)&local_4i;
        local_20k = (S_0074A653_m20 *)((int)arg0->f28->f70 + 96);
        local_20k->f00 = (float)arg0->f20;
        local_20k->f04 = (float)arg0->f22;
        local_20k->f08 = 0x3f7fbe77;
        local_20k->f0C = 0x3f800000;
        local_20k->f10 = arg0->f2C;
        local_20k->f14 = -0x1000000;
        local_20k->f18 = *(int *)&local_Ch;
        local_20k->f1C = *(int *)&local_4i;
    }
}

/* @draft 0x0074A958 ff7 func_0074A958 */
void func_0074A958(s16 arg0)
{
    S_0074A653_8 *local_16Cp;
    s16 local_168l;
    s16 local_164l;
    int unused_160h[2];
    s16 local_158m;
    s16 local_154n;
    int unused_150j[2];
    s16 local_148n;
    s16 local_144n;
    int unused_140k[2];
    s16 local_138k;
    s16 local_134k;
    int unused_130k[2];
    s16 local_128l;
    s16 local_124l;
    int unused_120l[2];
    s16 local_118l;
    s16 local_114m;
    int unused_110n[2];
    s16 local_108j;
    s16 local_104j;
    int unused_100n[2];
    s16 local_F8n;
    s16 local_F4n;
    int unused_F0h[2];
    int local_E8n;
    s16 local_E4n;
    int unused_E0g[2];
    s16 local_D8k;
    s16 local_D4k;
    int unused_D0g[2];
    int local_C8l;
    s16 local_C4;
    int unused_C0g[2];
    s16 local_B8;
    s16 local_B4m;
    int unused_B0f[2];
    int local_A8j[4];
    int local_98p[2];
    int unused_90h[2];
    int local_88p;
    int local_84a;
    int local_80b;
    int local_7Ce;
    s16 local_78a[4];
    s16 local_70o[2];
    int unused_6Cn;
    s16 local_68o[2];
    int unused_64k;
    s16 local_60o[2];
    int unused_5Cm;
    s16 local_58p[2];
    int unused_54j;
    s16 local_50p[2];
    int unused_4Cl;
    s16 local_48m[2];
    int unused_44i;
    s16 local_40n[2];
    int unused_3Cm;
    s16 local_38n[2];
    int unused_34h;
    s16 local_30o[2];
    int unused_2Cl;
    s16 local_28l[2];
    int unused_24;
    s16 local_20[2];
    int unused_1Ck;
    int local_18l;
    int local_14m;
    s16 local_10m[2];
    s16 local_Cl;
    int local_8i;
    S_0074A653_8 *local_4i;

    local_80b = func_00742B65();
    local_4i = (S_0074A653_8 *)D_00E1B958;
    local_18l = func_00742D82();
    if (local_18l) {
        local_88p = func_007436AD();
        if (!local_88p) {
            local_88p = 1;
        }
        local_7Ce = func_0074A2B6() - 44 - (local_88p >> 8);
        if (arg0 - D_00E1D18C > 0x800) {
            arg0 -= 0x1000;
        } else if (D_00E1D18C - arg0 > 0x800) {
            arg0 += 0x1000;
        }
        local_8i = (arg0 - D_00E1D18C) * local_88p / 0x2710;
        D_00E1A508 -= local_8i;
        if (D_00E1A508 < 0) {
            D_00E1A508 += 256;
        } else if (D_00E1A508 > 255) {
            D_00E1A508 -= 256;
        }
        D_00E1D18C += local_8i * 0x2710 / local_88p;
        D_00E1D18C &= 0xfff;
        local_70o[0] = 0xff60;
        local_78a[0] = local_70o[0];
        local_60o[0] = D_00E1A508 - 352;
        local_68o[0] = local_60o[0];
        local_50p[0] = D_00E1A508 - 96;
        local_58p[0] = local_50p[0];
        local_40n[0] = 160;
        local_48m[0] = local_40n[0];
        local_48m[1] = local_7Ce - 64;
        local_58p[1] = local_48m[1];
        local_68o[1] = local_58p[1];
        local_78a[1] = local_68o[1];
        local_40n[1] = local_7Ce;
        local_50p[1] = local_40n[1];
        local_60o[1] = local_50p[1];
        local_70o[1] = local_60o[1];
        local_30o[0] = (-arg0 << 20 >> 20) * (local_88p - 500) / 0x2710 - 72;
        local_38n[0] = local_30o[0];
        local_20[0] = local_38n[0] + 144;
        local_28l[0] = local_20[0];
        local_28l[1] = local_7Ce - 112;
        local_38n[1] = local_28l[1];
        local_20[1] = local_7Ce - 48;
        local_30o[1] = local_20[1];
        local_10m[1] = 0;
        local_10m[0] = local_10m[1];
        local_Cl = func_007434D9();
        func_0066239E((P_00B3F1F0 *)(int)local_10m, (S_00663133_8 *)(int)local_A8j);
        func_00663133((S_00663133_8 *)(int)local_A8j);
        *(int *)((char *)local_98p + 2) = D_00E1DA0C + 160;
        *(int *)((char *)local_98p + 6) = 40;
        func_006631C7((S_00660E0B_8 *)(int)local_A8j);
        for (local_84a = 0; local_84a < 12; local_84a++) {
            func_0066298C((P_009E5084 *)((int)local_78a + local_84a * 8), (P_00A21A58 *)((int)&local_168l + local_84a * 16), (int *)(int)&local_14m);
        }
        if (D_00E1A508 < 192) {
            local_4i->f08 = local_168l;
            local_4i->f18 = local_158m;
            local_4i->f10 = local_128l;
            local_4i->f20 = local_118l;
            local_4i->f0A = local_164l;
            local_4i->f1A = local_154n;
            local_4i->f12 = local_124l;
            local_4i->f22 = local_114m;
            local_4i->f1C = 192 - D_00E1A508;
            local_4i->f0C = local_4i->f1C;
            local_4i->f24 = 255;
            local_4i->f14 = 255;
            func_0074A653(local_4i);
        } else {
            local_4i->f08 = local_168l;
            local_4i->f18 = local_158m;
            local_4i->f10 = local_148n;
            local_4i->f20 = local_138k;
            local_4i->f0A = local_164l;
            local_4i->f1A = local_154n;
            local_4i->f12 = local_144n;
            local_4i->f22 = local_134k;
            local_4i->f1C = 255 - D_00E1A508 + 192;
            local_4i->f0C = local_4i->f1C;
            local_4i->f24 = 255;
            local_4i->f14 = 255;
            func_0074A653(local_4i);
            local_4i++;
            local_4i->f08 = local_148n;
            local_4i->f18 = local_138k;
            local_4i->f10 = local_128l;
            local_4i->f20 = local_118l;
            local_4i->f0A = local_144n;
            local_4i->f1A = local_134k;
            local_4i->f12 = local_124l;
            local_4i->f22 = local_114m;
            local_4i->f1C = 0;
            local_4i->f0C = 0;
            local_4i->f24 = 255;
            local_4i->f14 = 255;
            func_0074A653(local_4i);
        }
        local_4i++;
        local_4i->f08 = local_128l;
        local_4i->f18 = local_118l;
        local_4i->f10 = local_108j;
        local_4i->f20 = local_F8n;
        local_4i->f0A = local_124l;
        local_4i->f1A = local_114m;
        local_4i->f12 = local_104j;
        local_4i->f22 = local_F4n;
        local_4i->f1C = 0;
        local_4i->f0C = 0;
        local_4i->f24 = 255 - D_00E1A508;
        local_4i->f14 = local_4i->f24;
        func_0074A653(local_4i);
        if (D_00E1C0CC && (local_C8l > D_00E1DA0C && local_E8n < D_00E1DA10 + 320)) {
            local_16Cp = (S_0074A653_8 *)D_0095B258;
            local_16Cp->f08 = local_E8n;
            local_16Cp->f0A = local_E4n;
            local_16Cp->f18 = local_D8k;
            local_16Cp->f1A = local_D4k;
            local_16Cp->f10 = local_C8l;
            local_16Cp->f12 = local_C4;
            local_16Cp->f20 = local_B8;
            local_16Cp->f22 = local_B4m;
            func_0074A653(local_16Cp);
        }
    }
}

/* @draft 0x0074AFC2 ff7 func_0074AFC2 */
void func_0074AFC2(int arg0)
{
    D_00E1C0CC = arg0;
}

/* @draft 0x0074AFCF ff7 func_0074AFCF */
void func_0074AFCF(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        D_00E1A2CC[local_4i].f0F = 0;
        D_00E1A2CC[local_4i].f00 = 0;
    }
    D_00E1D17C = 0;
    func_0074B01D();
}

/* @draft 0x0074B01D ff7 func_0074B01D */
void func_0074B01D(void)
{
    if (func_007434F0() == 2) {
        func_00662DEE(32, 32, 48);
    } else {
        func_00662DEE(64, 64, 64);
    }
    func_00662E1F(0, 0, 0);
    func_00754CDD(func_007434F0() == 2);
}

/* @draft 0x0074B06E ff7 func_0074B06E */
void func_0074B06E(int arg0, int arg1)
{
    if (arg0 >= 0 && arg0 < 16) {
        D_00E1D17C = (S_0074B259_m4 *)(arg0 * 36 + (int)D_00E1A2C8);
        if (arg1 != -1) {
            D_00E1D17C->f13 = arg1;
        }
    }
}

/* @draft 0x0074B0A1 ff7 func_0074B0A1 */
void func_0074B0A1(int arg0, int arg1)
{
    if (D_00E1D17C && (arg0 >= 0 && (arg0 < 36 && (arg1 >= 0 && arg1 < 28)))) {
        D_00E1D17C->f00 &= 0x1fff;
        D_00E1D17C->f08 &= 0x1fff;
        D_00E1D17C->f00 |= arg0 << 13;
        D_00E1D17C->f08 |= arg1 << 13;
    }
}

/* @draft 0x0074B124 ff7 func_0074B124 */
void func_0074B124(int arg0, int arg1)
{
    if (D_00E1D17C) {
        D_00E1D17C->f00 &= ~0x1fff;
        D_00E1D17C->f08 &= ~0x1fff;
        D_00E1D17C->f00 |= arg0 & 0x1fff;
        D_00E1D17C->f08 |= arg1 & 0x1fff;
    }
}

/* @draft 0x0074B194 ff7 func_0074B194 */
void func_0074B194(int arg0, int arg1, int arg2)
{
    if (D_00E1D17C) {
        D_00E1D17C->f10 = arg0;
        D_00E1D17C->f11 = arg1;
        D_00E1D17C->f12 = arg2;
    }
}

/* @draft 0x0074B1C5 ff7 func_0074B1C5 */
void func_0074B1C5(int arg0)
{
    if (D_00E1D17C) {
        D_00E1D17C->f1C = arg0;
    }
}

/* @draft 0x0074B1DE ff7 func_0074B1DE */
void func_0074B1DE(int arg0)
{
    if (D_00E1D17C) {
        D_00E1D17C->f20 = arg0;
    }
}

/* @draft 0x0074B1F7 ff7 func_0074B1F7 */
void func_0074B1F7(int arg0, int arg1, int arg2)
{
    if (D_00E1D17C) {
        D_00E1D17C->f14 = arg0;
        D_00E1D17C->f15 = arg1;
        D_00E1D17C->f16 = arg2;
    }
}

/* @draft 0x0074B228 ff7 func_0074B228 */
void func_0074B228(int arg0, int arg1, int arg2)
{
    if (D_00E1D17C) {
        D_00E1D17C->f18 = arg0;
        D_00E1D17C->f19 = arg1;
        D_00E1D17C->f1A = arg2;
    }
}

/* WHAT IT DOES: Sets the light and the background colours near special places of the world map.
 * HOW: Goes through 16 records. Within the reach of one, the light and the two background colours are mixed
 *      from the usual colour and the colour of the record, by the distance. Colour parts stop at 255.
 *      When no record is near, the usual light is set again.
 * Entry: the place to compare with.
 * Exit: nothing. */
/* @implements 0x0074B259 ff7 func_0074B259 */
void func_0074B259(S_00749DE3_8 *arg0)
{
    u8 local_54i[4];
    s16 local_50j;
    s16 local_4Cj[2];
    int unused_48b;
    s16 local_44e;
    int unused_40p[4];
    int local_30d;
    int local_2Ch;
    int local_28e;
    int local_24b;
    u32 local_20c;
    int local_1Cc;
    int local_18a;
    S_0074B259_m14 *local_14n;
    u32 local_10o;
    u32 local_Ck;
    u8 local_8i[4];
    S_0074B259_m4 *local_4i;

    local_1Cc = 0;
    local_24b = 0;
    local_28e = func_00742B65();
    local_14n = (S_0074B259_m14 *)D_0095B220;
    for (local_2Ch = 0; local_2Ch < 16; local_2Ch++) {
        local_4i = (S_0074B259_m4 *)(local_2Ch * 36 + (int)D_00E1A2C8);
        if (local_4i->f13) {
            local_18a = func_00749DE3(arg0, local_4i) - local_4i->f20 * 0x400;
            if (local_18a < 0) {
                local_18a = 0;
                local_24b = 1;
            }
            local_30d = local_4i->f1C * 0x400;
            if (local_18a < local_30d) {
                local_1Cc = 1;
                local_50j = local_18a * D_0095B2C8 / local_30d + (local_30d - local_18a) * local_4i->f10 * 7 / local_30d;
                local_4Cj[1] = local_18a * D_0095B2CE / local_30d + (local_30d - local_18a) * local_4i->f11 * 7 / local_30d;
                local_44e = local_18a * D_0095B2D4 / local_30d + (local_30d - local_18a) * local_4i->f12 * 7 / local_30d;
                func_00754FC0((S_00754FC0_8 *)(int)&local_50j);
                func_00754CDD(2);
                local_10o = (local_18a * D_0095B218 + (local_30d - local_18a) * local_4i->f14) / local_30d;
                if (local_10o > 255) {
                    local_10o = 255;
                }
                local_54i[2] = local_10o;
                local_14n->f0C = local_54i[2];
                local_14n->f04 = local_54i[2];
                local_20c = (local_18a * D_0095B219 + (local_30d - local_18a) * local_4i->f15) / local_30d;
                if (local_20c > 255) {
                    local_20c = 255;
                }
                local_54i[1] = local_20c;
                local_14n->f0D = local_54i[1];
                local_14n->f05 = local_54i[1];
                local_Ck = (local_18a * D_0095B21A + (local_30d - local_18a) * local_4i->f16) / local_30d;
                if (local_Ck > 255) {
                    local_Ck = 255;
                }
                local_54i[0] = local_Ck;
                local_14n->f0E = local_54i[0];
                local_14n->f06 = local_54i[0];
                local_10o = (local_18a * D_0095B21C + (local_30d - local_18a) * local_4i->f18) / local_30d;
                if (local_10o > 255) {
                    local_10o = 255;
                }
                local_8i[2] = local_10o;
                local_14n->f1C = local_8i[2];
                local_14n->f14 = local_8i[2];
                local_20c = (local_18a * D_0095B21D + (local_30d - local_18a) * local_4i->f19) / local_30d;
                if (local_20c > 255) {
                    local_20c = 255;
                }
                local_8i[1] = local_20c;
                local_14n->f1D = local_8i[1];
                local_14n->f15 = local_8i[1];
                local_Ck = (local_18a * D_0095B21E + (local_30d - local_18a) * local_4i->f1A) / local_30d;
                if (local_Ck > 255) {
                    local_Ck = 255;
                }
                local_8i[0] = local_Ck;
                local_14n->f1E = local_8i[0];
                local_14n->f16 = local_8i[0];
                local_8i[3] = 128;
                local_54i[3] = local_8i[3];
                local_14n->f28 = *(int *)local_54i;
                local_14n->f24 = *(int *)local_54i;
                local_14n->f30 = *(int *)local_8i;
                local_14n->f2C = *(int *)local_8i;
            }
        }
    }
    if (!local_1Cc) {
        func_00754CDD(3);
        func_0074A113();
    }
}

/* @draft 0x0074B5DF ff7 func_0074B5DF */
int func_0074B5DF(S_00749DE3_8 *arg0)
{
    return D_00E1D17C ? func_00749DE3(arg0, D_00E1D17C) : 0;
}

/* @draft 0x0074B611 ff7 func_0074B611 */
s16 func_0074B611(S_0074A0EE_8 *arg0)
{
    return D_00E1D17C ? func_0074A0EE(arg0, D_00E1D17C) : 0;
}

/* @draft 0x0074B647 ff7 func_0074B647 */
void func_0074B647(void)
{
    D_00E1B710 = 0;
    D_00E1B70C = D_00E1B710;
    D_00E1B708[0] = D_00E1B70C;
    D_00E1CD58 = 0;
    D_00E1CD54 = D_00E1CD58;
    D_00E1CD50[0] = D_00E1CD54;
    D_00E1D198[0] = 255;
    D_00E1D1A0 = 0;
    D_00E1D19C = D_00E1D1A0;
    D_00E1B768[0] = 255;
    D_00E1B770 = 128;
    D_00E1B76C = D_00E1B770;
}

/* @draft 0x0074B6CC ff7 func_0074B6CC */
void func_0074B6CC(void)
{
    S_0074B6CC_m44 *local_44i;
    S_0074B6CC_m40 *local_40k;
    S_0074B6CC_m3C *local_3Ck;
    S_0074B6CC_m28 *local_38h;
    S_0074B6CC_m34 *local_34f;
    S_0074B6CC_m30 *local_30g;
    S_0074B6CC_m2C *local_2Cg;
    S_0074B6CC_m28 *local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    int local_14n;
    int local_10o;
    int local_Ck[1];
    int local_8i;
    int local_4i;

    local_10o = func_00742B65();
    local_8i = D_00E1DA0C;
    local_4i = D_00E1DA10;
    for (local_14n = 0; local_14n < 3; local_14n++) {
        *(u8 *)local_Ck = D_00E1D198[local_14n];
        *(u8 *)((char *)local_Ck + 1) = local_Ck[0];
        *(u8 *)((char *)local_Ck + 2) = *(u8 *)((char *)local_Ck + 1);
        *(u8 *)((char *)local_Ck + 3) = D_00E1D198[local_14n];
        if (D_00E1B708[local_14n]) {
            D_00E1D198[local_14n] += local_14n ? D_00E1B708[local_14n] : D_00E1B708[local_14n] * (D_00E1D198[local_14n] + 128) >> 8;
            if (D_00E1D198[local_14n] <= 0) {
                D_00E1D198[local_14n] = 0;
                D_00E1B708[local_14n] = 0;
            } else if (D_00E1D198[local_14n] >= D_00E1B768[local_14n]) {
                D_00E1D198[local_14n] = D_00E1B768[local_14n];
                D_00E1B708[local_14n] = 0;
            }
        }
        if (D_00E1D198[local_14n]) {
            if (local_14n) {
                if (func_0066DC3B(1, (S_00428FFC_mC *)D_00E1D9DC[local_14n]) && func_00742B29()) {
                    local_18a = (float)D_00E1BCC0[local_14n].f00 * 0.00390625f;
                    local_1Cc = (float)D_00E1BCC0[local_14n].f01 * 0.00390625f;
                    local_20c = (float)D_00DD7EE0 * 0.00390625f;
                    local_24b = (float)(u32)D_00DD7DD0 * 0.00390625f;
                    *(u8 *)((char *)local_Ck + 3) = 128;
                    local_28e = (S_0074B6CC_m28 *)*(int *)((char *)D_00E1D9DC[local_14n] + 112);
                    local_28e->f00 = (float)local_8i;
                    local_28e->f04 = (float)local_4i;
                    local_28e->f08 = 0;
                    local_28e->f0C = 0x3f800000;
                    local_28e->f10 = local_Ck[0];
                    local_28e->f14 = -0x1000000;
                    local_28e->f18 = *(int *)&local_18a;
                    local_28e->f1C = *(int *)&local_1Cc;
                    local_2Cg = (S_0074B6CC_m2C *)(*(int *)((char *)D_00E1D9DC[local_14n] + 112) + 32);
                    local_2Cg->f00 = (float)local_8i;
                    local_2Cg->f04 = (float)(u32)D_00DD7DD0 + (float)local_4i;
                    local_2Cg->f08 = 0;
                    local_2Cg->f0C = 0x3f800000;
                    local_2Cg->f10 = local_Ck[0];
                    local_2Cg->f14 = -0x1000000;
                    local_2Cg->f18 = *(int *)&local_18a;
                    local_2Cg->f1C = local_1Cc + local_24b;
                    local_30g = (S_0074B6CC_m30 *)(*(int *)((char *)D_00E1D9DC[local_14n] + 112) + 64);
                    local_30g->f00 = (float)D_00DD7EE0 + (float)local_8i;
                    local_30g->f04 = (float)local_4i;
                    local_30g->f08 = 0;
                    local_30g->f0C = 0x3f800000;
                    local_30g->f10 = local_Ck[0];
                    local_30g->f14 = -0x1000000;
                    local_30g->f18 = local_18a + local_20c;
                    local_30g->f1C = *(int *)&local_1Cc;
                    local_34f = (S_0074B6CC_m34 *)(*(int *)((char *)D_00E1D9DC[local_14n] + 112) + 96);
                    local_34f->f00 = (float)D_00DD7EE0 + (float)local_8i;
                    local_34f->f04 = (float)(u32)D_00DD7DD0 + (float)local_4i;
                    local_34f->f08 = 0;
                    local_34f->f0C = 0x3f800000;
                    local_34f->f10 = local_Ck[0];
                    local_34f->f14 = -0x1000000;
                    local_34f->f18 = local_18a + local_20c;
                    local_34f->f1C = local_1Cc + local_24b;
                }
            } else {
                if (func_0066DC3B(1, (S_00428FFC_mC *)D_00E1D9DC[0]) && func_00742B29()) {
                    if (D_00E1D1A8) {
                        *(u8 *)local_Ck = D_00E1D198[local_14n];
                        *(u8 *)((char *)local_Ck + 1) = local_Ck[0];
                        *(u8 *)((char *)local_Ck + 2) = *(u8 *)((char *)local_Ck + 1);
                        *(u8 *)((char *)local_Ck + 3) = 255;
                        if (!D_00E1D1AC) {
                            D_00E1D1AC = 1;
                        } else {
                            D_00E1D1AC = 0;
                            D_00E1D1A8 = 0;
                        }
                    } else {
                        *(u8 *)local_Ck = 0;
                        *(u8 *)((char *)local_Ck + 1) = local_Ck[0];
                        *(u8 *)((char *)local_Ck + 2) = *(u8 *)((char *)local_Ck + 1);
                    }
                    local_38h = (S_0074B6CC_m28 *)*(int *)((char *)D_00E1D9DC[0] + 112);
                    local_38h->f00 = (float)local_8i;
                    local_38h->f04 = (float)local_4i;
                    local_38h->f08 = 0;
                    local_38h->f0C = 0x3f800000;
                    local_38h->f10 = local_Ck[0];
                    local_38h->f14 = -0x1000000;
                    local_3Ck = (S_0074B6CC_m3C *)(*(int *)((char *)D_00E1D9DC[0] + 112) + 32);
                    local_3Ck->f00 = (float)local_8i;
                    local_3Ck->f04 = (float)(u32)D_00DD7DD0 + (float)local_4i;
                    local_3Ck->f08 = 0;
                    local_3Ck->f0C = 0x3f800000;
                    local_3Ck->f10 = local_Ck[0];
                    local_3Ck->f14 = -0x1000000;
                    local_40k = (S_0074B6CC_m40 *)(*(int *)((char *)D_00E1D9DC[0] + 112) + 64);
                    local_40k->f00 = (float)D_00DD7EE0 + (float)local_8i;
                    local_40k->f04 = (float)local_4i;
                    local_40k->f08 = 0;
                    local_40k->f0C = 0x3f800000;
                    local_40k->f10 = local_Ck[0];
                    local_40k->f14 = -0x1000000;
                    local_44i = (S_0074B6CC_m44 *)(*(int *)((char *)D_00E1D9DC[0] + 112) + 96);
                    local_44i->f00 = (float)D_00DD7EE0 + (float)local_8i;
                    local_44i->f04 = (float)(u32)D_00DD7DD0 + (float)local_4i;
                    local_44i->f08 = 0;
                    local_44i->f0C = 0x3f800000;
                    local_44i->f10 = local_Ck[0];
                    local_44i->f14 = -0x1000000;
                }
            }
        }
        if (D_00E1CD50[local_14n]) {
            D_00E1CD50[local_14n]--;
            if (!D_00E1CD50[local_14n]) {
                func_0074BD9F(local_14n);
            }
        }
    }
    D_00E1BCC2 = func_00661FF8(func_0040AC44() * 16 & 0xfff) >> 3;
    D_00E1BCC3 = D_00E1CD54 * 8;
    D_00E1BCC4 = func_00661FBD(func_0040AC44() * 16 & 0xfff) >> 4;
    D_00E1BCC5 = D_00E1CD58 * 4;
}

/* @draft 0x0074BD22 ff7 func_0074BD22 */
void func_0074BD22(int arg0, int arg1)
{
    int unused_4m;

    if (D_00E1D198[0] > 0) {
        D_00E1B708[0] = -arg0;
    } else {
        D_00E1B708[0] = 0;
    }
}

/* @draft 0x0074BD49 ff7 func_0074BD49 */
void func_0074BD49(int arg0, int arg1)
{
    int unused_4m;

    if (D_00E1D198[0] < D_00E1B768[0]) {
        D_00E1B708[0] = arg0;
    } else {
        D_00E1B708[0] = 0;
    }
}

/* @draft 0x0074BD73 ff7 func_0074BD73 */
void func_0074BD73(int arg0)
{
    D_00E1B708[arg0] = D_00E1D198[arg0] < D_00E1B768[arg0] ? 16 : 0;
}

/* @draft 0x0074BD9F ff7 func_0074BD9F */
void func_0074BD9F(int arg0)
{
    D_00E1B708[arg0] = D_00E1D198[arg0] > 0 ? -16 : 0;
}

/* @draft 0x0074BDC2 ff7 func_0074BDC2 */
void func_0074BDC2(int arg0)
{
    func_0074BD73(arg0);
    D_00E1CD50[arg0] = 100;
}

/* @draft 0x0074BDE1 ff7 func_0074BDE1 */
int func_0074BDE1(void)
{
    return !D_00E1B708[0];
}

/* @draft 0x0074BDF2 ff7 func_0074BDF2 */
void func_0074BDF2(void)
{
    u32 local_18;
    int local_14g;
    S_0074BDF2_m10 *local_10e;
    s16 local_Cg[2];
    s16 local_8g[2];
    s16 *local_4i;

    local_Cg[0] = 0;
    local_Cg[1] = 480;
    local_8g[0] = 256;
    local_8g[1] = 1;
    local_4i = (s16 *)D_00E1C938;
    local_18 = (int)D_00E1C938;
    for (local_10e = (S_0074BDF2_m10 *)D_00E1C138; (int)local_10e < local_18; local_10e++) {
        local_10e->f00 = *local_4i * 0x400 & 0x7c00;
        local_10e->f02 = *local_4i * 32 & 0x7c00;
        local_10e->f04 = *local_4i & 0x7c00;
        local_4i++;
    }
    for (local_14g = 0; local_14g < 256; local_14g++) {
        D_00E1BCC8[local_14g] = func_00749DA8() * 4;
    }
}

/* @draft 0x0074BEB1 ff7 func_0074BEB1 */
void func_0074BEB1(int arg0)
{
    int *local_60i;
    int local_5Cm;
    s16 local_58[2];
    s16 local_54g[2];
    s16 local_50h[2];
    s16 local_4Ch[2];
    s16 local_48f[4];
    int local_40g[2];
    u32 local_38c;
    int local_34e;
    int local_30e;
    int local_2Ce;
    s16 *local_28c;
    int local_24p;
    int local_20p;
    int local_1Cd;
    int unused_18j;
    int local_14o;
    P_009E5084 *local_10o;
    int local_Ck;
    s16 local_8i[2];
    s16 local_4i[2];

    local_8i[0] = 0;
    local_8i[1] = arg0 + 480;
    local_4i[0] = 256;
    local_4i[1] = 1;
    local_48f[0] = D_0095B328[arg0] * 32;
    local_50h[0] = local_48f[0];
    local_58[0] = local_50h[0];
    local_4Ch[1] = 0;
    local_4Ch[0] = local_4Ch[1];
    local_50h[1] = local_4Ch[0];
    local_54g[1] = local_50h[1];
    local_54g[0] = local_54g[1];
    local_58[1] = local_54g[0];
    *(int *)((char *)local_48f + 2) = 0;
    *(int *)((char *)local_48f + 6) = 0;
    *(int *)((char *)local_40g + 2) = D_0095B2E8[arg0] * 32;
    func_00663133((S_00663133_8 *)(int)local_58);
    func_006631C7((S_00660E0B_8 *)(int)local_58);
    local_28c = (s16 *)D_00E1C938;
    local_60i = &D_00E1BCC8[0];
    local_38c = (int)D_00E1C938;
    local_2Ce = 0;
    for (local_10o = (P_009E5084 *)D_00E1C138; (int)local_10o < local_38c; *(int *)&local_10o += 8) {
        func_0066298C(local_10o, (P_00A21A58 *)(int)&local_24p, (int *)(int)&local_14o);
        local_Ck = *local_60i;
        local_60i++;
        local_24p += local_Ck;
        local_20p += local_Ck;
        local_1Cd += local_Ck;
        *local_28c = local_24p >> 10 & 0x1f | local_20p >> 5 & 0x3e0 | local_1Cd & 0x7c00;
        local_28c++;
    }
    local_5Cm = 187;
    local_34e = local_5Cm;
    local_30e = 255;
    for (local_2Ce = 0; local_2Ce < 256; local_2Ce++) {
        *(u8 *)((char *)D_00E1CD60 + local_2Ce * 4 + 2) = local_34e;
        *(u8 *)((char *)D_00E1CD60 + local_2Ce * 4 + 1) = local_5Cm;
        *(u8 *)((char *)D_00E1CD60 + local_2Ce * 4) = local_30e;
        *(u8 *)((char *)D_00E1CD60 + local_2Ce * 4 + 3) = 255;
        if (local_2Ce < 128) {
            local_34e -= 2;
            if (local_34e < 0) {
                local_34e = 0;
            }
        } else {
            local_30e -= 2;
            if (local_30e < 0) {
                local_30e = 0;
            }
        }
        local_5Cm--;
        if (local_5Cm < 0) {
            local_5Cm = 0;
        }
    }
    for (local_2Ce = 0; local_2Ce < 256; local_2Ce++) {
        D_00E1A528[local_2Ce].f08 = (float)*(u8 *)((char *)D_00E1CD60 + local_2Ce * 4 + 2);
        D_00E1A528[local_2Ce].f04 = (float)*(u8 *)((char *)D_00E1CD60 + local_2Ce * 4 + 1);
        D_00E1A528[local_2Ce].f00 = (float)*(u8 *)((char *)D_00E1CD60 + local_2Ce * 4);
        D_00E1A528[local_2Ce].f0C = 0x437f0000;
    }
}

/* @draft 0x0074C147 ff7 func_0074C147 */
void func_0074C147(void)
{
    int local_Cb;
    int local_8;
    S_0074C147_m4 *local_4i;

    for (local_Cb = 0; local_Cb < 12; local_Cb++) {
        local_4i = (S_0074C147_m4 *)(local_Cb * 48 + (int)D_00E1BA78);
        local_4i->f2C = -0x7f7f7f80;
        local_4i->f0E = local_Cb < 4 ? 7 - local_Cb : local_Cb >= 8 ? 12 - local_Cb - 1 : 3;
        local_4i->f1C = (local_Cb < 4 ? 7 - local_Cb : local_Cb >= 8 ? 12 - local_Cb - 1 : 3) * 16;
        local_4i->f0C = local_4i->f1C;
        local_4i->f15 = 0;
        local_4i->f0D = 0;
        local_4i->f24 = local_4i->f0C + 15;
        local_4i->f14 = local_4i->f24;
        local_4i->f25 = local_4i->f0D + 15;
        local_4i->f1D = local_4i->f25;
        local_4i->f28 = D_00E1D9FC;
    }
    D_00E1D1A4 = 0;
    D_00E1B6F4 = D_00E1D1A4;
    D_00E1C120 = 0;
    D_00E1B528 = D_00E1C120;
    D_00E1B6FC = D_00E1B528;
    for (local_8 = 0; local_8 < 6; local_8++) {
        D_00E1B730[local_8].f00 = 0;
    }
}

/* @draft 0x0074C2CD ff7 func_0074C2CD */
void func_0074C2CD(void)
{
    if (!D_00E1B528) {
        func_0074C2EA();
        D_00E1B528 = 1;
    }
}

/* @draft 0x0074C2EA ff7 func_0074C2EA */
void func_0074C2EA(void)
{
    int local_14i[2];
    int local_Cd;
    int unused_8h;
    S_0074C2EA_m4 *local_4i;

    func_00758948((int)local_14i);
    if (local_Cd < 0x23a98) {
        for (local_4i = (S_0074C2EA_m4 *)D_00E1B568; (u32)(int)local_4i < (int)&D_00E1B6E8[0]; local_4i++) {
            local_4i->f00 = 0x2008;
            local_4i->f02 = 0x6338;
            local_4i->f06 = 0;
            local_4i->f04 = 0;
        }
    } else {
        for (local_4i = (S_0074C2EA_m4 *)D_00E1B568; (u32)(int)local_4i < (int)&D_00E1B6E8[0]; local_4i++) {
            local_4i->f00 = 0x1d4c;
            local_4i->f02 = 0x11f8;
            local_4i->f06 = 0;
            local_4i->f04 = 0;
        }
    }
    D_00E1C0C8 = 0x400;
    D_00E1B774 = (P_00E1B774 *)D_00E1B568;
}

/* @draft 0x0074C39E ff7 func_0074C39E */
int func_0074C39E(void)
{
    return D_00E1C120;
}

/* @draft 0x0074C3A8 ff7 func_0074C3A8 */
void func_0074C3A8(S_007480BC_m4 *arg0)
{
    s16 local_20h;
    int local_1Cj[2];
    s16 local_14e;
    int local_10[2];
    int local_8g;
    int unused_4m;

    if (func_0074C45B()) {
        local_10[0] = D_00E1B774->f00 + 0x34000;
        local_8g = D_00E1B774->f02 + 0x20000;
        func_007462F4((S_007480BC_mEC *)(int)local_10, (S_007462F4_C *)(int)local_1Cj, (s16 *)(int)&local_14e, (s16 *)(int)&local_20h);
        if (local_14e == arg0->f10 && local_20h == arg0->f12) {
            D_00E1B6FC = func_00742DC7(arg0, (int)local_1Cj, (S_00742DC7_m14 *)&D_00E1B730[0].f00, (s16 *)((int)D_00E1B774 + 6), 0, 0, 100);
            if (!D_00E1B6FC) {
                D_00E1B774->f06 = 0;
            }
        }
    }
}

/* @draft 0x0074C45B ff7 func_0074C45B */
int func_0074C45B(void)
{
    int local_10g[2];
    int local_8;
    int unused_4m;

    func_00758948((int)local_10g);
    return D_00E1B528 && (local_10g[0] >= 0x30000 && (local_10g[0] < 0x40000 && (local_8 >= 0x1c000 && local_8 < 0x2c000)));
}

/* @draft 0x0074C4B1 ff7 func_0074C4B1 */
void func_0074C4B1(void)
{
    int local_20h;
    int local_1Ci;
    int local_18d;
    int local_14c[2];
    int local_Ch;
    int unused_8n;
    int local_4i;

    func_00758948((int)local_14c);
    if (func_0074C45B()) {
        if (!D_00E1B6FC) {
            D_00E1B774->f00 = D_00E1B774->f00 * 63 + 0x2710 >> 6;
            D_00E1B774->f02 = D_00E1B774->f02 * 63 + 0x3a98 >> 6;
            D_00E1C0C8 = D_00E1B774->f04 + 0x800;
        }
        D_00E1B6FC = 0;
        if (local_14c[0] - D_00E1B774->f00 - 0x34000 > 0) {
            local_20h = local_14c[0] - D_00E1B774->f00 - 0x34000;
        } else {
            local_20h = -(local_14c[0] - D_00E1B774->f00 - 0x34000);
        }
        local_1Ci = local_20h + (local_Ch - D_00E1B774->f02 - 0x20000 > 0 ? local_Ch - D_00E1B774->f02 - 0x20000 : -(local_Ch - D_00E1B774->f02 - 0x20000));
        if (local_1Ci > 200 || (!func_00757919(7) && !func_007579F4())) {
            func_0074C67F();
        } else {
            func_0075A26C(7);
            D_00E1B528 = 0;
        }
        func_0074CADC();
    }
    local_18d = func_007582E6() & 0x1f;
    local_4i = func_007578E5();
    if (local_4i != D_00E1B714) {
        local_18d = D_00E1B6F8;
    }
    D_00E1B714 = local_4i;
    if (local_18d == 7 && !D_00E1B6F8) {
        D_00E1C120 = local_14c[0] > 0x36000;
    }
    D_00E1B6F8 = local_18d;
}

/* @draft 0x0074C67F ff7 func_0074C67F */
void func_0074C67F(void)
{
    int local_44i;
    int local_40k;
    int local_3Ck;
    int local_38h;
    int local_34f;
    int local_30g;
    s16 local_2Cg;
    s16 local_28e;
    int local_24b[2];
    int local_1Cf;
    int unused_18l;
    s16 local_14a;
    s16 local_10n;
    s16 local_Cj[2];
    s16 local_8h;
    P_00E1B774 *local_4i;

    local_Cj[1] = 0;
    local_Cj[0] = local_Cj[1];
    local_8h = 100;
    func_00749EC0((P_009E5084 *)(int)local_Cj, D_00E1C0C8);
    local_4i = (P_00E1B774 *)((int)D_00E1B774 + 8);
    if ((u32)(int)local_4i >= (int)&D_00E1B6E8[0]) {
        local_4i = (P_00E1B774 *)D_00E1B568;
    }
    local_4i->f00 = D_00E1B774->f00 + local_Cj[0];
    local_4i->f02 = D_00E1B774->f02 + local_8h;
    local_4i->f04 = D_00E1C0C8;
    if ((func_00757919(7) || func_007579F4()) && func_007582E6() == 7) {
        local_14a = 0;
        func_00758948((int)local_24b);
        local_24b[0] -= 0x34000;
        local_1Cf -= 0x20000;
        if (local_4i->f00 - local_24b[0] > 0) {
            local_30g = local_4i->f00 - local_24b[0];
        } else {
            local_30g = -(local_4i->f00 - local_24b[0]);
        }
        if (local_4i->f02 - local_1Cf > 0) {
            local_34f = local_4i->f02 - local_1Cf;
        } else {
            local_34f = -(local_4i->f02 - local_1Cf);
        }
        local_10n = local_30g + local_34f;
        if (local_10n > 300) {
            local_38h = 0x493e0 / local_10n;
        } else {
            local_38h = 0;
        }
        local_2Cg = local_38h;
        local_Cj[1] = 0;
        local_Cj[0] = local_Cj[1];
        local_8h = 100;
        func_00749EC0((P_009E5084 *)(int)local_Cj, D_00E1C0C8 + local_2Cg);
        if (D_00E1B774->f00 + local_Cj[0] - local_24b[0] > 0) {
            local_3Ck = D_00E1B774->f00 + local_Cj[0] - local_24b[0];
        } else {
            local_3Ck = -(D_00E1B774->f00 + local_Cj[0] - local_24b[0]);
        }
        if (D_00E1B774->f02 + local_8h - local_1Cf > 0) {
            local_40k = D_00E1B774->f02 + local_8h - local_1Cf;
        } else {
            local_40k = -(D_00E1B774->f02 + local_8h - local_1Cf);
        }
        local_28e = local_3Ck + local_40k;
        if (local_28e < local_10n) {
            local_4i->f00 = D_00E1B774->f00 + local_Cj[0];
            local_4i->f02 = D_00E1B774->f02 + local_8h;
            local_4i->f04 = D_00E1C0C8 + local_2Cg;
        }
        local_Cj[1] = 0;
        local_Cj[0] = local_Cj[1];
        local_8h = 100;
        func_00749EC0((P_009E5084 *)(int)local_Cj, D_00E1C0C8 - local_2Cg);
        if (D_00E1B774->f00 + local_Cj[0] - local_24b[0] > 0) {
            local_44i = D_00E1B774->f00 + local_Cj[0] - local_24b[0];
        } else {
            local_44i = -(D_00E1B774->f00 + local_Cj[0] - local_24b[0]);
        }
        local_28e = local_44i + (D_00E1B774->f02 + local_8h - local_1Cf > 0 ? D_00E1B774->f02 + local_8h - local_1Cf : -(D_00E1B774->f02 + local_8h - local_1Cf));
        if (local_28e < local_10n) {
            local_4i->f00 = D_00E1B774->f00 + local_Cj[0];
            local_4i->f02 = D_00E1B774->f02 + local_8h;
            local_4i->f04 = D_00E1C0C8 - local_2Cg;
        }
        D_00E1C0C8 = local_4i->f04;
    } else if (D_00E1B6F4-- <= 0) {
        D_00E1B6F4 = func_00749DA8() + 64 >> 2;
        D_00E1D1A4 = func_00749DA8() - 128 >> 2;
    }
    D_00E1B774 = local_4i;
    D_00E1C0C8 += D_00E1D1A4;
    if (D_00E1C0C8 < 0) {
        D_00E1C0C8 += 0x1000;
    } else if (D_00E1C0C8 >= 0x1000) {
        D_00E1C0C8 -= 0x1000;
    }
}

/* @draft 0x0074CADC ff7 func_0074CADC */
void func_0074CADC(void)
{
    int local_20h;
    int local_1Ci;
    S_007536F4_18 *local_18d;
    S_0074CADC_m14 *local_14c;
    int local_10a[2];
    int local_8g;
    int unused_4m;

    local_1Ci = func_00742B65();
    func_007465EB((int)local_10a);
    local_14c = (S_0074CADC_m14 *)((int)D_00E1B774 - 8);
    if ((u32)(int)local_14c < (int)D_00E1B568) {
        local_14c = (S_0074CADC_m14 *)D_00E1B6E0;
    }
    for (local_18d = (S_007536F4_18 *)D_00E1BA78; (u32)(int)local_18d < (int)&D_00E1BCB8; local_18d++) {
        local_14c += 4;
        if ((u32)(int)local_14c >= (int)&D_00E1B6E8[0]) {
            local_14c -= 48;
        }
        if (func_00749526((local_14c->f00 >> 13) + 26, (local_14c->f02 >> 13) + 16)) {
            local_20h = local_14c->f00 + 0x34000 - local_10a[0];
            if (local_20h < -0x7530 || local_20h > 0x7530) {
                continue;
            }
            local_18d->f1E = local_20h;
            local_20h = local_14c->f02 + 0x20000 - local_8g;
            if (local_20h < -0x7530 || local_20h > 0x7530) {
                continue;
            }
            local_18d->f26 = local_20h;
            func_007536F4(300, 300, local_14c->f06 - func_0075914A(local_18d->f1E, local_18d->f26) * 4, local_14c->f04 + 0x800, local_18d, 0);
        }
    }
}

/* @draft 0x0074CC47 ff7 func_0074CC47 */
void func_0074CC47(void)
{
    D_00E1B760 = 0;
    D_00E1D178 = D_00E1B760;
    D_00E1CD4C = 0;
    D_00E1D164 = 0;
    D_00E276F8 = 0;
    D_00E1B52C = 0;
    D_00E1D170 = D_00E1B52C;
    D_00E1A518 = 0;
    D_00E1A514 = D_00E1A518;
    D_00E1A510[0] = (int)D_00E1A514;
    D_00E1D190 = 0;
}

/* @draft 0x0074CCBE ff7 func_0074CCBE */
void func_0074CCBE(S_007480BC_m4 *arg0)
{
    int local_Cb;
    S_00756FCD_m4 *local_8;
    int local_4i;

    if (D_00E1CD4C && (arg0 && (D_00E1D168 == arg0->f10 && D_00E1D174 == arg0->f12))) {
        func_0074D0F7(arg0);
        if (func_00742DC7(arg0, (int)&D_00E1A520, 0, (s16 *)(int)&local_4i, (int *)(int)&local_8, 0, 0) && (!(local_8->f0B & 0x40) && ((local_8->f03 & 0xe0) != 224 && 0x321b6f83 >> (local_8->f03 & 0x1f) & 1))) {
            D_00E1D178++;
            if ((u32)(int)D_00E1D178 < (int)D_00E1B958) {
                local_Cb = 0;
                switch (D_00E1CD4C) {
                case 1:
                    if (arg0->f08[local_8->f00].f00 > 0x1ff6 && arg0->f08[local_8->f01].f00 > 0x1ff6) {
                        local_Cb = 1;
                    } else if (arg0->f08[local_8->f01].f00 > 0x1ff6 && arg0->f08[local_8->f02].f00 > 0x1ff6) {
                        local_Cb = 2;
                    } else if (arg0->f08[local_8->f02].f00 > 0x1ff6 && arg0->f08[local_8->f00].f00 > 0x1ff6) {
                        local_Cb = 4;
                    }
                    break;
                case 2:
                    if (arg0->f08[local_8->f00].f04 > 0x1ff6 && arg0->f08[local_8->f01].f04 > 0x1ff6) {
                        local_Cb = 1;
                    } else if (arg0->f08[local_8->f01].f04 > 0x1ff6 && arg0->f08[local_8->f02].f04 > 0x1ff6) {
                        local_Cb = 2;
                    } else if (arg0->f08[local_8->f02].f04 > 0x1ff6 && arg0->f08[local_8->f00].f04 > 0x1ff6) {
                        local_Cb = 4;
                    }
                    break;
                case 3:
                    if (arg0->f08[local_8->f00].f00 < 10 && arg0->f08[local_8->f01].f00 < 10) {
                        local_Cb = 1;
                    } else if (arg0->f08[local_8->f01].f00 < 10 && arg0->f08[local_8->f02].f00 < 10) {
                        local_Cb = 2;
                    } else if (arg0->f08[local_8->f02].f00 < 10 && arg0->f08[local_8->f00].f00 < 10) {
                        local_Cb = 4;
                    }
                    break;
                case 4:
                    if (arg0->f08[local_8->f00].f04 < 10 && arg0->f08[local_8->f01].f04 < 10) {
                        local_Cb = 1;
                    } else if (arg0->f08[local_8->f01].f04 < 10 && arg0->f08[local_8->f02].f04 < 10) {
                        local_Cb = 2;
                    } else if (arg0->f08[local_8->f02].f04 < 10 && arg0->f08[local_8->f00].f04 < 10) {
                        local_Cb = 4;
                    }
                }
                if (!local_Cb) {
                    func_00742B60(72);
                }
                D_00E1D178->f00 = arg0;
                D_00E1D178->f04 = local_8;
                D_00E1D178->f08 = local_Cb;
                D_00E1CD4C = 0;
            } else {
                func_00742B60(73);
            }
        } else {
            D_00E1CD4C = -1;
        }
    }
}

/* @draft 0x0074D0F7 ff7 func_0074D0F7 */
void func_0074D0F7(S_007480BC_m4 *arg0)
{
    S_00756FCD_m4 *local_8a;
    int *local_4i;

    if (arg0) {
        for (local_4i = (int *)D_00E1C0D0; (u32)(int)local_4i < (int)D_00E1D164 && *local_4i != (int)arg0; local_4i++) {
        }
        if ((u32)(int)local_4i >= (int)D_00E1D164) {
            if ((u32)(int)D_00E1D164 >= (int)&D_00E1C120) {
                func_00742B60(71);
            }
            *D_00E1D164 = (int)arg0;
            D_00E1D164++;
            for (local_8a = arg0->f04; (u32)(int)local_8a < (int)arg0->f04 + arg0->f14 * 12; local_8a++) {
                local_8a->f0B &= 0xbf;
            }
        }
    }
}

/* @draft 0x0074D1AB ff7 func_0074D1AB */
void func_0074D1AB(S_007480BC_m4 *arg0, S_00756FCD_m4 *arg1)
{
    int local_10g[2];
    int local_8;
    int unused_4m;

    if (!D_00E1D170 || (D_00E1D170 == 2 || D_00E1D170 == 3)) {
        D_00E1D178 = (P_00E1D178 *)D_00E1B778;
        D_00E1D178->f00 = arg0;
        D_00E1D178->f04 = arg1;
        D_00E1D178->f08 = 0;
        D_00E1B760 = 0;
        D_00E1CD4C = 0;
        D_00E1D164 = (int *)D_00E1C0D0;
        func_0074D0F7(arg0);
        if (arg1) {
            arg1->f0B |= 0x40;
        }
        D_00E276F8 = 0;
        D_00E1D170 = 1;
        func_00758948((int)local_10g);
        D_00E1C124 = local_10g[0] >= 0x36000 && (local_10g[0] < 0x40000 && (local_8 >= 0x1c000 && local_8 < 0x26000));
    }
}

/* WHAT IT DOES: Chooses a triangle of the list at D_00E1B778 and puts the current model at its middle.
 * HOW: Works only while D_00E1D170 is 2. The model gives the slot that keeps the choice. Step 1 takes the
 *      last triangle, step 2 the third or the last if that comes first, and step 3 the second in the
 *      same way.
 * Entry: the step, 1 to 3.
 * Exit: nothing. */
/* @implements 0x0074D29A ff7 func_0074D29A */
void func_0074D29A(int arg0)
{
    int local_18g;
    int local_14p;
    int local_10m[4];

    if (D_00E1D170 == 2) {
        local_14p = func_007578BB();
        local_18g = local_14p == 41 ? 1 : local_14p == 42 ? 2 : 0;
        switch (arg0) {
        case 1:
            D_00E1A510[local_18g] = (int)D_00E1B760;
            D_00E1C128[local_18g] = 5;
            func_0074D412((P_00E1D178 *)D_00E1A510[local_18g], (S_0074D412_C *)(int)local_10m);
            func_0075839F((S_007583B7_C *)(int)local_10m);
            break;
        case 2:
            D_00E1A510[local_18g] = (int)((P_00E1D178 *)D_00E1B778 + 2 < D_00E1B760 ? (P_00E1D178 *)D_00E1B778 + 2 : D_00E1B760);
            D_00E1C128[local_18g] = 7;
            func_0074D412((P_00E1D178 *)D_00E1A510[local_18g], (S_0074D412_C *)(int)local_10m);
            func_0075839F((S_007583B7_C *)(int)local_10m);
            break;
        case 3:
            D_00E1A510[local_18g] = (int)((u32)(int)D_00E1B760 > (int)D_00E1B778 ? D_00E1B778 : (char *)D_00E1B760);
            func_007581F7(4);
            func_0074D412((P_00E1D178 *)D_00E1A510[local_18g], (S_0074D412_C *)(int)local_10m);
            func_0075839F((S_007583B7_C *)(int)local_10m);
            D_00E1C128[local_18g] = 7;
        }
        D_00E1B52C = arg0;
    }
}

/* @draft 0x0074D412 ff7 func_0074D412 */
void func_0074D412(P_00E1D178 *arg0, S_0074D412_C *arg1)
{
    S_0075525D_8 *local_8a;
    S_00756FCD_m4 *local_4i;

    if (arg1) {
        local_4i = arg0->f04;
        local_8a = arg0->f00->f08;
        arg1->f00 = (local_8a[local_4i->f00].f00 + local_8a[local_4i->f01].f00 + local_8a[local_4i->f02].f00) / 3 + (arg0->f00->f10 << 13);
        arg1->f04 = 0;
        arg1->f08 = (local_8a[local_4i->f00].f04 + local_8a[local_4i->f01].f04 + local_8a[local_4i->f02].f04) / 3 + (arg0->f00->f12 << 13);
    }
}

/* @draft 0x0074D4DE ff7 func_0074D4DE */
void func_0074D4DE(int arg0)
{
    func_007581F7(D_00E1B52C == 3 ? 4 : arg0 == 1 ? 41 : arg0 - 2 ? 38 : 42);
    switch (D_00E1B52C) {
    case 3:
        func_0075776A();
        D_00E1B52C = 0;
        break;
    case 1:
        if (func_007576D1()) {
            func_0075787B();
            func_0075C953();
        } else {
            func_0075A1C4(func_007578BB(), 5);
        }
        break;
    case 2:
        func_007577BD();
        func_0075776A();
    }
}

/* @draft 0x0074D58B ff7 func_0074D58B */
void func_0074D58B(void)
{
    func_0074D646();
    if (D_00E1D190) {
        if (D_00E1D170 == 3) {
            D_00E1D190 = 0;
            D_00E1D170 = 0;
            func_007435F8(1, 5);
        } else if (D_00E1D170 == 2) {
            func_00743497(1);
            func_00743CEB(0x1770);
            func_00743CF8(0x5dc);
            func_0075A26C(8);
            D_00E1D190 = 0;
        }
    }
    if (D_00E1B52C == 3 && ((D_00E1D170 == 2 || D_00E1D170 == 3) && (!D_00E1C128[0] && !D_00E1C12C))) {
        func_0074D29A(3);
    }
    func_0074E769();
}

/* @draft 0x0074D646 ff7 func_0074D646 */
void func_0074D646(void)
{
    func_0074D650();
}

/* @draft 0x0074D650 ff7 func_0074D650 */
void func_0074D650(void)
{
    S_00756FCD_m4 *local_Cb;
    int local_8;
    int local_4i;

    local_8 = 1;
    if (D_00E1D178 && (!D_00E1CD4C && (!D_00E276F8 || D_00E1C124))) {
        local_Cb = D_00E1D178->f04;
        D_00E276F8 = local_Cb;
        switch (D_00E1D178->f08 & 7) {
        case 0:
            local_4i = func_0074E4C5(D_00E1D178);
            D_00E1D178->f08 |= local_4i;
            switch (local_4i) {
            case 1:
                local_8 = func_0074D9EE(local_Cb->f00, local_Cb->f01);
                break;
            case 2:
                local_8 = func_0074D9EE(local_Cb->f01, local_Cb->f02);
                break;
            case 4:
                local_8 = func_0074D9EE(local_Cb->f02, local_Cb->f00);
            }
            break;
        case 6:
            D_00E1D178->f08 = 7;
            local_8 = func_0074D9EE(local_Cb->f00, local_Cb->f01);
            break;
        case 5:
            D_00E1D178->f08 = 7;
            local_8 = func_0074D9EE(local_Cb->f01, local_Cb->f02);
            break;
        case 3:
            D_00E1D178->f08 = 7;
            local_8 = func_0074D9EE(local_Cb->f02, local_Cb->f00);
            break;
        case 4:
            if (func_0074DE86(local_Cb->f00, local_Cb->f01, local_Cb->f02)) {
                D_00E1D178->f08 = 5;
                local_8 = func_0074D9EE(local_Cb->f00, local_Cb->f01);
            } else {
                D_00E1D178->f08 = 6;
                local_8 = func_0074D9EE(local_Cb->f01, local_Cb->f02);
            }
            break;
        case 1:
            if (func_0074DE86(local_Cb->f01, local_Cb->f02, local_Cb->f00)) {
                D_00E1D178->f08 = 3;
                local_8 = func_0074D9EE(local_Cb->f01, local_Cb->f02);
            } else {
                D_00E1D178->f08 = 5;
                local_8 = func_0074D9EE(local_Cb->f02, local_Cb->f00);
            }
            break;
        case 2:
            if (func_0074DE86(local_Cb->f02, local_Cb->f00, local_Cb->f01)) {
                D_00E1D178->f08 = 6;
                local_8 = func_0074D9EE(local_Cb->f02, local_Cb->f00);
            } else {
                D_00E1D178->f08 = 3;
                local_8 = func_0074D9EE(local_Cb->f00, local_Cb->f01);
            }
            break;
        case 7:
            D_00E1D178--;
            if ((u32)(int)D_00E1D178 < (int)D_00E1B778) {
                local_8 = 4;
            }
        }
    } else if (D_00E1CD4C < 0) {
        D_00E1CD4C = 0;
        D_00E1D178--;
        if ((u32)(int)D_00E1D178 < (int)D_00E1B778) {
            local_8 = 4;
        }
    } else {
        D_00E1CD4C = 0;
        if (D_00E1D178) {
            local_8 = 3;
        }
    }
    if (local_8 == 3 || local_8 == 4) {
        D_00E1B760 = D_00E1D178;
        D_00E1D178 = 0;
        if ((u32)(int)D_00E1B760 >= (int)D_00E1B958) {
            D_00E1B760--;
        }
        D_00E1D170 = (local_8 != 3) + 2;
    }
}

/* @draft 0x0074D9EE ff7 func_0074D9EE */
int func_0074D9EE(u8 arg0, u8 arg1)
{
    s16 local_1Ck;
    s16 local_18f;
    s16 local_14d;
    s16 local_10c;
    int local_Ch;
    int local_8g;
    S_00756FCD_m4 *local_4i;

    local_Ch = 0;
    for (local_4i = D_00E1D178->f00->f04; (u32)(int)local_4i < (int)D_00E1D178->f00->f04 + D_00E1D178->f00->f14 * 12 && !local_Ch; local_4i++) {
        if ((int)local_4i != (int)D_00E1D178->f04) {
            if ((arg0 == local_4i->f00 && arg1 == local_4i->f01) || (arg0 == local_4i->f01 && arg1 == local_4i->f00)) {
                local_Ch = 1;
            } else if ((arg0 == local_4i->f01 && arg1 == local_4i->f02) || (arg0 == local_4i->f02 && arg1 == local_4i->f01)) {
                local_Ch = 2;
            } else if ((arg0 == local_4i->f02 && arg1 == local_4i->f00) || (arg0 == local_4i->f00 && arg1 == local_4i->f02)) {
                local_Ch = 4;
            }
        }
    }
    local_4i--;
    if (local_Ch) {
        if (!(local_4i->f0B & 0x40) && ((local_4i->f03 & 0xe0) != 224 && 0x321b6f83 >> (local_4i->f03 & 0x1f) & 1)) {
            local_4i->f0B |= 0x40;
            D_00E1D178++;
            if ((u32)(int)D_00E1D178 < (int)D_00E1B958) {
                D_00E1D178->f00 = (S_007480BC_m4 *)*(int *)((char *)D_00E1D178 - 12);
                D_00E1D178->f04 = local_4i;
                D_00E1D178->f08 = local_Ch;
                local_8g = 0;
            } else {
                local_8g = 3;
            }
        } else {
            local_8g = 1;
        }
    } else if ((u32)(int)D_00E1D178 < (int)D_00E1B94C) {
        local_14d = D_00E1D178->f00->f08[arg0].f00;
        local_1Ck = D_00E1D178->f00->f08[arg0].f04;
        local_18f = D_00E1D178->f00->f08[arg1].f00;
        local_10c = D_00E1D178->f00->f08[arg1].f04;
        D_00E1D168 = D_00E1D178->f00->f10;
        D_00E1D174 = D_00E1D178->f00->f12;
        D_00E1A522 = 0;
        local_8g = 2;
        if (local_14d < 10 && local_18f < 10) {
            D_00E1D168--;
            if (D_00E1D168 < 0) {
                D_00E1D168 = 35;
            }
            D_00E1A520 = 0x1ff6;
            D_00E1A524 = local_1Ck + local_10c >> 1;
            D_00E1CD4C = 1;
        } else if (local_1Ck < 10 && local_10c < 10) {
            D_00E1D174--;
            if (D_00E1D174 < 0) {
                D_00E1D174 = 27;
            }
            D_00E1A520 = local_14d + local_18f >> 1;
            D_00E1A524 = 0x1ff6;
            D_00E1CD4C = 2;
        } else if (local_14d > 0x1ff6 && local_18f > 0x1ff6) {
            D_00E1D168++;
            if (D_00E1D168 >= 36) {
                D_00E1D168 = 0;
            }
            D_00E1A520 = 10;
            D_00E1A524 = local_1Ck + local_10c >> 1;
            D_00E1CD4C = 3;
        } else if (local_1Ck > 0x1ff6 && local_10c > 0x1ff6) {
            D_00E1D174++;
            if (D_00E1D174 >= 28) {
                D_00E1D174 = 0;
            }
            D_00E1A520 = local_14d + local_18f >> 1;
            D_00E1A524 = 10;
            D_00E1CD4C = 4;
        } else {
            local_8g = 1;
        }
    } else {
        local_8g = 3;
    }
    return local_8g;
}

/* @draft 0x0074DE86 ff7 func_0074DE86 */
int func_0074DE86(u8 arg0, u8 arg1, u8 arg2)
{
    int local_30k;
    int local_2Ck;
    int local_28f;
    int local_24g;
    int local_20e;
    int local_1Ce;
    int local_18p;
    S_0075525D_8 *local_14a;
    int local_10o[2];
    int local_8h;
    int unused_4m;

    local_14a = D_00E1D178->f00->f08;
    if (D_00E1C124) {
        local_10o[0] = 0x3a681;
        local_8h = 0x2195f;
        if (local_10o[0] - (local_14a[arg0].f00 + local_14a[arg1].f00 >> 1) - (D_00E1D178->f00->f10 << 13) > 0) {
            local_18p = local_10o[0] - (local_14a[arg0].f00 + local_14a[arg1].f00 >> 1) - (D_00E1D178->f00->f10 << 13);
        } else {
            local_18p = -(local_10o[0] - (local_14a[arg0].f00 + local_14a[arg1].f00 >> 1) - (D_00E1D178->f00->f10 << 13));
        }
        if (local_8h - (local_14a[arg0].f04 + local_14a[arg1].f04 >> 1) - (D_00E1D178->f00->f12 << 13) > 0) {
            local_1Ce = local_8h - (local_14a[arg0].f04 + local_14a[arg1].f04 >> 1) - (D_00E1D178->f00->f12 << 13);
        } else {
            local_1Ce = -(local_8h - (local_14a[arg0].f04 + local_14a[arg1].f04 >> 1) - (D_00E1D178->f00->f12 << 13));
        }
        if (local_10o[0] - (local_14a[arg1].f00 + local_14a[arg2].f00 >> 1) - (D_00E1D178->f00->f10 << 13) > 0) {
            local_20e = local_10o[0] - (local_14a[arg1].f00 + local_14a[arg2].f00 >> 1) - (D_00E1D178->f00->f10 << 13);
        } else {
            local_20e = -(local_10o[0] - (local_14a[arg1].f00 + local_14a[arg2].f00 >> 1) - (D_00E1D178->f00->f10 << 13));
        }
        if (local_8h - (local_14a[arg1].f04 + local_14a[arg2].f04 >> 1) - (D_00E1D178->f00->f12 << 13) > 0) {
            local_24g = local_8h - (local_14a[arg1].f04 + local_14a[arg2].f04 >> 1) - (D_00E1D178->f00->f12 << 13);
        } else {
            local_24g = -(local_8h - (local_14a[arg1].f04 + local_14a[arg2].f04 >> 1) - (D_00E1D178->f00->f12 << 13));
        }
        return local_18p + local_1Ce < local_20e + local_24g;
    }
    func_00758948((int)local_10o);
    if (local_10o[0] - (local_14a[arg0].f00 + local_14a[arg1].f00 >> 1) - (D_00E1D178->f00->f10 << 13) > 0) {
        local_28f = local_10o[0] - (local_14a[arg0].f00 + local_14a[arg1].f00 >> 1) - (D_00E1D178->f00->f10 << 13);
    } else {
        local_28f = -(local_10o[0] - (local_14a[arg0].f00 + local_14a[arg1].f00 >> 1) - (D_00E1D178->f00->f10 << 13));
    }
    if (local_8h - (local_14a[arg0].f04 + local_14a[arg1].f04 >> 1) - (D_00E1D178->f00->f12 << 13) > 0) {
        local_2Ck = local_8h - (local_14a[arg0].f04 + local_14a[arg1].f04 >> 1) - (D_00E1D178->f00->f12 << 13);
    } else {
        local_2Ck = -(local_8h - (local_14a[arg0].f04 + local_14a[arg1].f04 >> 1) - (D_00E1D178->f00->f12 << 13));
    }
    if (local_10o[0] - (local_14a[arg1].f00 + local_14a[arg2].f00 >> 1) - (D_00E1D178->f00->f10 << 13) > 0) {
        local_30k = local_10o[0] - (local_14a[arg1].f00 + local_14a[arg2].f00 >> 1) - (D_00E1D178->f00->f10 << 13);
    } else {
        local_30k = -(local_10o[0] - (local_14a[arg1].f00 + local_14a[arg2].f00 >> 1) - (D_00E1D178->f00->f10 << 13));
    }
    return local_28f + local_2Ck > local_30k + (local_8h - (local_14a[arg1].f04 + local_14a[arg2].f04 >> 1) - (D_00E1D178->f00->f12 << 13) > 0 ? local_8h - (local_14a[arg1].f04 + local_14a[arg2].f04 >> 1) - (D_00E1D178->f00->f12 << 13) : -(local_8h - (local_14a[arg1].f04 + local_14a[arg2].f04 >> 1) - (D_00E1D178->f00->f12 << 13)));
}

/* @draft 0x0074E4C5 ff7 func_0074E4C5 */
int func_0074E4C5(P_00E1D178 *arg0)
{
    int local_48j[2];
    int local_40h;
    int unused_3Cf;
    int local_38e;
    int local_34g;
    int local_30d[2];
    int local_28e;
    int unused_24n;
    S_0075525D_8 *local_20c;
    S_00756FCD_m4 *local_1Cc;
    int local_18a;
    int local_14n[2];
    int local_Cj;
    int unused_8k;
    int local_4i;

    local_1Cc = arg0->f04;
    local_20c = arg0->f00->f08;
    local_18a = 1;
    local_34g = func_00743458();
    local_48j[0] = (local_20c[local_1Cc->f00].f00 + local_20c[local_1Cc->f01].f00 + local_20c[local_1Cc->f02].f00) / 3;
    local_40h = (local_20c[local_1Cc->f00].f04 + local_20c[local_1Cc->f01].f04 + local_20c[local_1Cc->f02].f04) / 3;
    if (D_00E1C124) {
        local_30d[0] = local_48j[0] + (arg0->f00->f10 << 13);
        local_28e = local_40h + (arg0->f00->f12 << 13);
        local_14n[0] = 0x3a681;
        local_Cj = 0x2195f;
        local_34g = func_0074A0EE((S_0074A0EE_8 *)(int)local_30d, (S_0074B259_m4 *)(int)local_14n);
    } else {
        local_34g = func_00743458();
    }
    local_14n[0] = local_20c[local_1Cc->f00].f00 + local_20c[local_1Cc->f01].f00 >> 1;
    local_Cj = local_20c[local_1Cc->f00].f04 + local_20c[local_1Cc->f01].f04 >> 1;
    local_38e = func_0074A0EE((S_0074A0EE_8 *)(int)local_48j, (S_0074B259_m4 *)(int)local_14n) - local_34g & 0xfff;
    if (local_38e >= 0x800) {
        local_38e = 0x1000 - local_38e;
    }
    local_14n[0] = local_20c[local_1Cc->f01].f00 + local_20c[local_1Cc->f02].f00 >> 1;
    local_Cj = local_20c[local_1Cc->f01].f04 + local_20c[local_1Cc->f02].f04 >> 1;
    local_4i = func_0074A0EE((S_0074A0EE_8 *)(int)local_48j, (S_0074B259_m4 *)(int)local_14n) - local_34g & 0xfff;
    if (local_4i >= 0x800) {
        local_4i = 0x1000 - local_4i;
    }
    if (local_38e > local_4i) {
        local_38e = local_4i;
        local_18a = 2;
    }
    local_14n[0] = local_20c[local_1Cc->f02].f00 + local_20c[local_1Cc->f00].f00 >> 1;
    local_Cj = local_20c[local_1Cc->f02].f04 + local_20c[local_1Cc->f00].f04 >> 1;
    local_4i = func_0074A0EE((S_0074A0EE_8 *)(int)local_48j, (S_0074B259_m4 *)(int)local_14n) - local_34g & 0xfff;
    if (local_4i >= 0x800) {
        local_4i = 0x1000 - local_4i;
    }
    if (local_38e > local_4i) {
        local_18a = 4;
    }
    return local_18a;
}

/* @draft 0x0074E769 ff7 func_0074E769 */
void func_0074E769(void)
{
    int local_50i;
    int local_4Cm;
    int local_48g;
    int local_44h;
    int local_40f;
    int local_3C;
    int local_38c;
    int local_34e;
    int local_30e[2];
    int local_28b;
    int unused_24m;
    s16 local_20p[2];
    s16 local_1Cd;
    int local_18n;
    int local_14o[2];
    int local_Ck;
    int unused_8l;
    int local_4i;

    for (local_18n = 0; local_18n < 3; local_18n++) {
        if (D_00E1C128[local_18n]) {
            if (D_00E1B52C == 3) {
                local_34e = 4;
            } else {
                if (local_18n == 1) {
                    local_38c = 41;
                } else {
                    local_38c = local_18n - 2 ? 38 : 42;
                }
                local_34e = local_38c;
            }
            func_007581F7(local_34e);
            func_00758913((int)local_14o);
            if (D_00E1C128[local_18n] & 4) {
                if (!local_14o[0] && !local_Ck) {
                    func_0074D412((P_00E1D178 *)D_00E1A510[local_18n], (S_0074D412_C *)(int)local_14o);
                    func_0075839F((S_007583B7_C *)(int)local_14o);
                } else {
                    D_00E1C128[local_18n] += 4;
                }
            } else if (D_00E1C128[local_18n] & 8) {
                if (D_00E1C128[local_18n] & 1) {
                    D_00E1C128[local_18n] &= ~0x1;
                    D_00E1A510[local_18n] += ((D_00E1C128[local_18n] & 2) - 1) * 12;
                    func_0074D412((P_00E1D178 *)D_00E1A510[local_18n], (S_0074D412_C *)(local_18n * 16 + (int)&D_00E1B538[0].f00));
                    if (D_00E1A510[local_18n] > (int)D_00E1B778 && D_00E1A510[local_18n] < (int)D_00E1B760) {
                        func_0074D412((P_00E1D178 *)(D_00E1A510[local_18n] + (D_00E1C128[local_18n] & 2) * 12 + (-12)), (S_0074D412_C *)(int)local_30e);
                        D_00E1B538[local_18n].f00 = local_30e[0] + D_00E1B538[local_18n].f00 >> 1;
                        D_00E1B538[local_18n].f08 = local_28b + D_00E1B538[local_18n].f08 >> 1;
                    }
                    *(int *)((char *)D_00E1D180 + local_18n * 4) = func_0074A0EE((S_0074A0EE_8 *)(int)local_14o, (S_0074B259_m4 *)(local_18n * 16 + (int)&D_00E1B538[0].f00));
                    D_00E1B6E8[local_18n] = 0x7fff;
                }
                local_20p[1] = 0;
                local_20p[0] = local_20p[1];
                local_1Cd = 120;
                func_00757CC9(D_00E1D180[local_18n].f00);
                func_00749EC0((P_009E5084 *)(int)local_20p, D_00E1D180[local_18n].f00);
                func_00759037(local_20p[0], local_1Cd);
                if (local_14o[0] - D_00E1B538[local_18n].f00 > 0) {
                    local_3C = local_14o[0] - D_00E1B538[local_18n].f00;
                } else {
                    local_3C = -(local_14o[0] - D_00E1B538[local_18n].f00);
                }
                if (local_Ck - D_00E1B538[local_18n].f08 > 0) {
                    local_40f = local_Ck - D_00E1B538[local_18n].f08;
                } else {
                    local_40f = -(local_Ck - D_00E1B538[local_18n].f08);
                }
                local_4i = local_3C + local_40f;
                if (local_4i > D_00E1B6E8[local_18n]) {
                    if (D_00E1C128[local_18n] & 2) {
                        if (D_00E1A510[local_18n] >= (int)D_00E1B760) {
                            local_44h = 0;
                        } else {
                            local_44h = D_00E1C128[local_18n] | 1;
                        }
                        local_48g = local_44h;
                    } else {
                        if (D_00E1A510[local_18n] <= (int)D_00E1B778 + local_18n * 12 + (local_18n > 0) * 12) {
                            local_4Cm = 0;
                        } else {
                            local_4Cm = D_00E1C128[local_18n] | 1;
                        }
                        local_48g = local_4Cm;
                    }
                    D_00E1C128[local_18n] = local_48g;
                }
                D_00E1B6E8[local_18n] = local_4i;
                if (D_00E1C124) {
                    if (local_14o[0] - 0x3a681 > 0) {
                        local_50i = local_14o[0] - 0x3a681;
                    } else {
                        local_50i = -(local_14o[0] - 0x3a681);
                    }
                    if (local_50i + (local_Ck - 0x2195f > 0 ? local_Ck - 0x2195f : -(local_Ck - 0x2195f)) < 0x7d0) {
                        D_00E1C128[local_18n] = 0;
                    }
                }
                if (!D_00E1C128[local_18n]) {
                    func_0074D4DE(local_18n);
                    if (D_00E1B52C == 2 && (local_18n == 2 || (local_18n == 1 && !func_007581F7(42)))) {
                        func_00743497(0);
                        func_007435F8(1, 5);
                    }
                }
            }
        }
    }
}

/* @draft 0x0074EBE4 ff7 func_0074EBE4 */
void func_0074EBE4(int arg0)
{
    D_00E1B52C = arg0;
}

/* @draft 0x0074EBF1 ff7 func_0074EBF1 */
int func_0074EBF1(void)
{
    return D_00E1D170 == 2 ? 1 : D_00E1D170 == 3 ? -1 : 0;
}

/* @draft 0x0074EC1E ff7 func_0074EC1E */
int func_0074EC1E(void)
{
    return D_00E1C128[0] || (D_00E1C12C || D_00E1C130);
}

/* @draft 0x0074EC54 ff7 func_0074EC54 */
void func_0074EC54(void)
{
    D_00E1D190 = 1;
    if (D_00E1D170 != 1) {
        D_00E1D170 = 0;
    }
}

/* @draft 0x0074EC76 ff7 func_0074EC76 */
void func_0074EC76(int arg0)
{
    D_00E1B530 = arg0;
    D_00E1D160 = 0;
    D_00E1BCB8 = D_00E1D160;
    D_00E1B700 = D_00E1BCB8;
    D_00E1A50C = D_00E1B700;
    D_00E1CD44 = D_00E1A50C;
}

/* @draft 0x0074ECC4 ff7 func_0074ECC4 */
int func_0074ECC4(int arg0, int arg1)
{
    int local_1Ck[2];
    int local_14g;
    int unused_10o;
    s16 local_Cg[2];
    s16 local_8g;
    s16 local_4i;

    local_4i = func_00743458();
    if (D_00E1A50C == D_00E1B700) {
        D_00E1D160 = func_00758066() + local_4i;
        func_0074BDC2(1);
        func_0074BDC2(2);
    } else if (D_00E1A50C < D_00E1B700) {
        func_00757D33(D_00E1D160 - local_4i);
    }
    D_00E1A50C -= arg0 || D_00E1A50C < D_00E1B700;
    if (D_00E1A50C <= 0) {
        D_00E1BCB8 = func_00749DA8() + 128;
        D_00E1A50C = D_00E1BCB8;
        D_00E1B700 = (func_00749DA8() >> 3) + 64;
        D_00E1CD44 = ((func_00749DA8() & 2) - 1) * 16;
    }
    if (D_00E1A50C >= D_00E1B700 && arg1) {
        if (!func_007581F7(D_00E1B530 + 21)) {
            func_00757263();
            func_00757B2B(D_00E1B530 + 21);
        }
        D_00E1B530 = (D_00E1B530 + 1) % 3;
        local_Cg[1] = 0;
        local_Cg[0] = local_Cg[1];
        local_8g = 300;
        func_00749EC0((P_009E5084 *)(int)local_Cg, -local_4i);
        func_00758948((int)local_1Ck);
        local_1Ck[0] += local_Cg[0];
        local_14g += local_8g;
        func_0075839F((S_007583B7_C *)(int)local_1Ck);
        func_00757D5C(-local_4i);
        func_00757863();
    }
    return D_00E1A50C < D_00E1B700 ? D_00E1CD44 : 0;
}

/* @draft 0x0074EEBD ff7 func_0074EEBD */
int func_0074EEBD(void)
{
    return D_00E1B530;
}

/* @draft 0x0074EEC9 ff7 func_0074EEC9 */
void func_0074EEC9(u32 arg0)
{
    D_0095B36E = arg0 & 0xff;
    D_0095B382 = arg0 >> 8 & 0xff;
    D_0095B396 = arg0 >> 16 & 0xff;
    D_00E1CD48 = arg0 >> 24 & 0xff;
    D_00E1B728 = 0;
    D_00E1B724 = D_00E1B728;
}

/* @draft 0x0074EF28 ff7 func_0074EF28 */
int func_0074EF28(void)
{
    return D_0095B36E | D_0095B382 * 256 | D_0095B396 << 16 | D_00E1CD48 << 24;
}

/* @draft 0x0074EF57 ff7 func_0074EF57 */
void func_0074EF57(s16 arg0, s16 arg1)
{
    int local_80i;
    int local_7Cm;
    int local_78i;
    int local_74g;
    s16 local_70h[2];
    s16 local_6Ck[2];
    S_0074EF57_m68 *local_68e;
    int local_64f[2];
    int local_5Ci;
    int unused_58o;
    int local_54d[8];
    s8 *local_34e;
    s16 local_30b[2];
    s16 local_2Cf;
    int local_28c;
    int local_24p;
    int local_20a;
    int unused_1Cn;
    int local_18n;
    int local_14o;
    s16 local_10o[2];
    s16 local_Ck;
    int local_8i;
    S_0074EF57_m4 *local_4i;

    local_4i = func_0074F303(arg0, arg1);
    if (local_4i && local_4i->f06) {
        local_14o = D_00E1CD48 * 64 & 0xfff;
        D_00E1CD48++;
        local_10o[0] = 0;
        local_10o[1] = local_4i->f04;
        local_Ck = local_4i->f06 * func_00661FF8(local_14o) >> 17;
        func_0066239E((P_00B3F1F0 *)(int)local_10o, (S_00663133_8 *)(int)local_54d);
        func_00663133((S_00663133_8 *)(int)local_54d);
        local_20a = 0;
        local_28c = local_20a;
        local_24p = 0x4e20;
        func_00663226((S_00660E0B_8 *)(int)local_54d, (S_00663226_C *)(int)&local_28c);
        func_006631C7((S_00660E0B_8 *)(int)local_54d);
        for (local_34e = (s8 *)((int)local_4i + 8); (u32)(int)local_34e < (int)local_4i + 20 && *local_34e >= 0; local_34e++) {
            local_68e = (S_0074EF57_m68 *)(*local_34e * 12 + (int)&D_00E29920[0].f00);
            local_30b[0] = 0;
            local_30b[1] = (s16)(int)local_68e->f04 - 0x4e20;
            local_2Cf = 0;
            func_0066298C((P_009E5084 *)(int)local_30b, (P_00A21A58 *)(int)&local_28c, (int *)(int)&local_8i);
            local_68e->f00 = (float)local_28c + local_68e->f00;
            local_68e->f04 = (float)local_24p;
            local_68e->f08 = (float)local_20a + local_68e->f08;
        }
        func_00758948((int)&local_28c);
        func_007462F4((S_007480BC_mEC *)(int)&local_28c, (S_007462F4_C *)(int)local_30b, 0, 0);
        if (func_0074661C()) {
            local_70h[0] = 0;
            local_70h[1] = 0;
            local_6Ck[0] = 40;
            local_6Ck[1] = 0;
            func_00749EC0((P_009E5084 *)(int)local_70h, ((int (*)(int, int))func_00749F69)(local_4i->f00 - local_30b[0], local_4i->f02 - local_2Cf));
            D_00E1B724 = local_70h[0];
            D_00E1B728 = local_6Ck[0];
        } else {
            if (local_30b[0] - local_4i->f00 > 0) {
                local_74g = local_30b[0] - local_4i->f00;
            } else {
                local_74g = -(local_30b[0] - local_4i->f00);
            }
            if (local_2Cf - local_4i->f02 > 0) {
                local_78i = local_2Cf - local_4i->f02;
            } else {
                local_78i = -(local_2Cf - local_4i->f02);
            }
            if (0xdac - local_74g - local_78i < 0) {
                local_7Cm = 0;
            } else {
                if (local_30b[0] - local_4i->f00 > 0) {
                    local_80i = local_30b[0] - local_4i->f00;
                } else {
                    local_80i = -(local_30b[0] - local_4i->f00);
                }
                local_7Cm = 0xdac - local_80i - (local_2Cf - local_4i->f02 > 0 ? local_2Cf - local_4i->f02 : -(local_2Cf - local_4i->f02));
            }
            local_18n = local_4i->f06 * local_7Cm >> 12;
            local_10o[0] = 0;
            local_10o[1] = local_4i->f04;
            local_Ck = local_18n * func_00661FBD(local_14o) >> 16;
            func_0066239E((P_00B3F1F0 *)(int)local_10o, (S_00663133_8 *)(int)local_54d);
            func_00663133((S_00663133_8 *)(int)local_54d);
            local_30b[0] = 0;
            local_30b[1] = local_24p - 0x4e20;
            local_2Cf = 0;
            func_0066298C((P_009E5084 *)(int)local_30b, (P_00A21A58 *)(int)local_64f, (int *)(int)&local_8i);
            D_00E1B724 = local_64f[0] >> 4;
            D_00E1B728 = local_5Ci >> 4;
        }
    } else {
        D_00E1B728 = 0;
        D_00E1B724 = D_00E1B728;
    }
}

/* @draft 0x0074F303 ff7 func_0074F303 */
S_0074EF57_m4 *func_0074F303(s16 arg0, s16 arg1)
{
    return (S_0074EF57_m4 *)(arg0 == 5 && arg1 == 18 ? D_0095B368 : arg0 == 4 && arg1 == 17 ? D_0095B37C : arg0 == 4 && arg1 == 14 ? D_0095B390 : 0);
}

/* @draft 0x0074F374 ff7 func_0074F374 */
void func_0074F374(int *arg0, int *arg1)
{
    if (arg0) {
        *arg0 += D_00E1B724;
    }
    if (arg1) {
        *arg1 += D_00E1B728;
    }
}

/* @draft 0x0074F3A5 ff7 func_0074F3A5 */
void func_0074F3A5(void)
{
    s16 local_1Cl;
    s16 local_18e;
    int local_14a[4];
    S_0074EF57_m4 *local_4i;

    if (func_007582E6() == 14 && func_0070E879() & 0xf000) {
        func_00758948((int)local_14a);
        func_007462F4((S_007480BC_mEC *)(int)local_14a, 0, (s16 *)(int)&local_18e, (s16 *)(int)&local_1Cl);
        local_4i = func_0074F303(local_18e, local_1Cl);
        if (local_4i && local_4i->f06 < 100) {
            local_4i->f06 += 10;
        }
        func_0075487C(203);
    }
    for (local_4i = (S_0074EF57_m4 *)D_0095B368; (u32)(int)local_4i < (int)D_0095B3A4; *(int *)&local_4i += 20) {
        local_4i->f06 -= local_4i->f06 > 0;
        if (local_4i->f06 == 1) {
            func_0075487C(-203);
        }
    }
}

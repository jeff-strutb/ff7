#include "game.h"

/* @draft 0x0075DEF0 ff7 func_0075DEF0 */
void func_0075DEF0(void)
{
    D_00E2BE88 = 0;
    D_00E2BE80 = D_00E2BE88;
    D_00E2BE84 = D_00DD7FC0 * 8;
}

/* @draft 0x0075DF18 ff7 func_0075DF18 */
void func_0075DF18(s16 arg0)
{
    S_0075DF18_m84 *local_84h;
    S_0075DF18_m80 *local_80j;
    S_0075DF18_m7C *local_7Cm;
    s16 local_78f[2];
    s16 local_74h[2];
    s16 local_70h[2];
    int unused_6Cd;
    int local_68f[8];
    int local_48f;
    int local_44c;
    int local_40e;
    int local_3Ch;
    int local_38a[2];
    int local_30b;
    int unused_2C;
    s16 local_28p[2];
    s16 local_24p[2];
    int local_20a;
    int local_1Ca;
    int local_18n;
    int local_14o;
    int local_10l;
    int unused_Co;
    s16 local_8i[2];
    s16 local_4i;

    if (D_00E2BE80 < 2) {
        D_00E2BE84 = D_00E2BE80 == 1 && !func_007434F0() ? D_00DD7FC0 * 24 : D_00DD7FC0 * 8;
        local_3Ch = D_00DD7FC0 * 316 - D_00E2BE84 * 11;
        local_44c = D_00DD7FC0 * 220 - D_00E2BE84 * 8;
        local_40e = func_00742B65();
        local_1Ca = func_007578E5();
        for (local_48f = 0; local_48f < 6; local_48f++) {
            if (local_48f ? D_0095F5C8[local_48f] != local_1Ca && func_007581F7(D_0095F5C8[local_48f]) : (func_00757863(), 1)) {
                func_00758913((int)local_38a);
                local_28p[0] = local_3Ch + (D_00E2BE84 * local_38a[0] >> 15) - D_00DD7FC0 * 4 + D_00E1DA0C;
                local_28p[1] = local_44c + (D_00E2BE84 * local_30b >> 15) - D_00DD7FC0 * 4 + D_00E1DA10;
                local_24p[1] = (((u32)(func_0040AC44() + local_48f * 4) >> (local_48f != 0) & 0x10) << (D_00E2BE84 > D_00DD7FC0 * 8)) + 4;
                func_0075E8AA((float)local_28p[0], (float)local_28p[1], (float)local_24p[1], D_0095F5B0[local_48f], D_00E1D9CC);
            }
        }
        if (func_0074344E() == 2 || func_0074344E() == 3) {
            func_00758948((int)local_38a);
            local_78f[0] = local_3Ch + (D_00E2BE84 * local_38a[0] >> 15) + D_00E1DA0C;
            local_78f[1] = local_44c + (D_00E2BE84 * local_30b >> 15) + D_00E1DA10;
            local_8i[1] = 0;
            local_8i[0] = local_8i[1];
            local_4i = arg0;
            func_0066239E((P_00B3F1F0 *)(int)local_8i, (S_00663133_8 *)(int)local_68f);
            local_10l = 0;
            local_14o = local_10l;
            local_18n = local_14o;
            func_00663226((S_00660E0B_8 *)(int)local_68f, (S_00663226_C *)(int)&local_18n);
            func_00663133((S_00663133_8 *)(int)local_68f);
            func_006631C7((S_00660E0B_8 *)(int)local_68f);
            local_48f = D_00E2BE84 == D_00DD7FC0 * 8 ? D_00DD7FC0 * -8 : D_00DD7FC0 * -16;
            local_8i[0] = local_48f >> 1;
            local_8i[1] = local_48f;
            func_0066298C((P_009E5084 *)(int)local_8i, (P_00A21A58 *)(int)&local_18n, (int *)(int)&local_20a);
            local_74h[0] = local_78f[0] + local_18n;
            local_74h[1] = local_78f[1] + local_14o;
            local_8i[0] = -local_8i[0];
            func_0066298C((P_009E5084 *)(int)local_8i, (P_00A21A58 *)(int)&local_18n, (int *)(int)&local_20a);
            local_70h[0] = local_78f[0] + local_18n;
            local_70h[1] = local_78f[1] + local_14o;
            if (func_0066DC3B(1, D_00E1D9C8) && func_00742B29()) {
                local_7Cm = (S_0075DF18_m7C *)D_00E1D9C8->f70;
                local_7Cm->f00 = (float)local_78f[0];
                local_7Cm->f04 = (float)local_78f[1];
                local_7Cm->f08 = 0x3c23d70a;
                local_7Cm->f0C = 0x3f800000;
                local_7Cm->f10 = -0x7f9fa000;
                local_7Cm->f14 = -0x1000000;
                local_80j = (S_0075DF18_m80 *)((int)D_00E1D9C8->f70 + 32);
                local_80j->f00 = (float)local_74h[0];
                local_80j->f04 = (float)local_74h[1];
                local_80j->f08 = 0x3c23d70a;
                local_80j->f0C = 0x3f800000;
                local_80j->f10 = -0x7feff000;
                local_80j->f14 = -0x1000000;
                local_84h = (S_0075DF18_m84 *)((int)D_00E1D9C8->f70 + 64);
                local_84h->f00 = (float)local_70h[0];
                local_84h->f04 = (float)local_70h[1];
                local_84h->f08 = 0x3c23d70a;
                local_84h->f0C = 0x3f800000;
                local_84h->f10 = -0x7feff000;
                local_84h->f14 = -0x1000000;
            }
        }
        if (D_00E2BE84 == D_00DD7FC0 * 8) {
            func_0075E6E0((float)(local_3Ch + D_00E1DA0C), (float)(local_44c + D_00E1DA10), (float)(D_00DD7FC0 * 72), (float)(D_00DD7FC0 * 56));
        } else {
            func_0075E516((float)(local_3Ch + D_00E1DA0C), (float)(local_44c + D_00E1DA10), (float)(D_00E2BE84 * 9), (float)(D_00E2BE84 * 7));
        }
    }
}

/* @draft 0x0075E4CF ff7 func_0075E4CF */
void func_0075E4CF(s16 arg0)
{
    D_00E2BE80 = arg0;
    if (func_007578E5() != 3) {
        D_00E2BE88 = D_00E2BE80;
    }
}

/* @draft 0x0075E4F3 ff7 func_0075E4F3 */
s16 func_0075E4F3(void)
{
    return D_00E2BE80;
}

/* @draft 0x0075E4FE ff7 func_0075E4FE */
void func_0075E4FE(void)
{
    if (D_00E2BE80 == 1) {
        D_00E2BE80 = D_00E2BE88;
    }
}

/* @draft 0x0075E516 ff7 func_0075E516 */
void func_0075E516(float arg0, float arg1, float arg2, float arg3)
{
    S_0075E516_m24 *local_24k;
    S_0075E516_m20 *local_20i;
    S_0075E516_m1C *local_1Cj;
    S_0075E516_m18 *local_18e;
    float local_14b;
    float local_10;
    int local_Ci;
    float local_8h;
    float local_4i;

    if (func_0066DC3B(1, D_00E1D9C4) && func_00742B29()) {
        local_Ci = 0x3a83126f;
        local_4i = 0.00390625f;
        local_8h = 0.00390625f;
        local_10 = 0.8359375f;
        local_14b = 0.6484375f;
        local_18e = (S_0075E516_m18 *)D_00E1D9C4->f70;
        local_18e->f00 = *(int *)&arg0;
        local_18e->f04 = *(int *)&arg1;
        local_18e->f08 = local_Ci;
        local_18e->f0C = 0x3f800000;
        local_18e->f10 = -0x7f000001;
        local_18e->f14 = -0x1000000;
        local_18e->f18 = *(int *)&local_4i;
        local_18e->f1C = *(int *)&local_8h;
        local_1Cj = (S_0075E516_m1C *)((int)D_00E1D9C4->f70 + 32);
        local_1Cj->f00 = *(int *)&arg0;
        local_1Cj->f04 = arg1 + arg3;
        local_1Cj->f08 = local_Ci;
        local_1Cj->f0C = 0x3f800000;
        local_1Cj->f10 = -0x7f000001;
        local_1Cj->f14 = -0x1000000;
        local_1Cj->f18 = *(int *)&local_4i;
        local_1Cj->f1C = local_8h + local_14b;
        local_20i = (S_0075E516_m20 *)((int)D_00E1D9C4->f70 + 64);
        local_20i->f00 = arg0 + arg2;
        local_20i->f04 = *(int *)&arg1;
        local_20i->f08 = local_Ci;
        local_20i->f0C = 0x3f800000;
        local_20i->f10 = -0x7f000001;
        local_20i->f14 = -0x1000000;
        local_20i->f18 = local_4i + local_10;
        local_20i->f1C = *(int *)&local_8h;
        local_24k = (S_0075E516_m24 *)((int)D_00E1D9C4->f70 + 96);
        local_24k->f00 = arg0 + arg2;
        local_24k->f04 = arg1 + arg3;
        local_24k->f08 = local_Ci;
        local_24k->f0C = 0x3f800000;
        local_24k->f10 = -0x7f000001;
        local_24k->f14 = -0x1000000;
        local_24k->f18 = local_4i + local_10;
        local_24k->f1C = local_8h + local_14b;
    }
}

/* @draft 0x0075E6E0 ff7 func_0075E6E0 */
void func_0075E6E0(float arg0, float arg1, float arg2, float arg3)
{
    S_0075E6E0_m24 *local_24k;
    S_0075E6E0_m20 *local_20i;
    S_0075E6E0_m1C *local_1Cj;
    S_0075E6E0_m18 *local_18e;
    float local_14b;
    float local_10;
    int local_Ci;
    float local_8h;
    float local_4i;

    if (func_0066DC3B(1, D_00E1D9C0) && func_00742B29()) {
        local_Ci = 0x3a83126f;
        local_4i = 0.0078125f;
        local_8h = 0.015625f;
        local_10 = 0.546875f;
        local_14b = 0.84375f;
        local_18e = (S_0075E6E0_m18 *)D_00E1D9C0->f70;
        local_18e->f00 = *(int *)&arg0;
        local_18e->f04 = *(int *)&arg1;
        local_18e->f08 = local_Ci;
        local_18e->f0C = 0x3f800000;
        local_18e->f10 = -0x7f000001;
        local_18e->f14 = -0x1000000;
        local_18e->f18 = *(int *)&local_4i;
        local_18e->f1C = *(int *)&local_8h;
        local_1Cj = (S_0075E6E0_m1C *)((int)D_00E1D9C0->f70 + 32);
        local_1Cj->f00 = *(int *)&arg0;
        local_1Cj->f04 = arg1 + arg3;
        local_1Cj->f08 = local_Ci;
        local_1Cj->f0C = 0x3f800000;
        local_1Cj->f10 = -0x7f000001;
        local_1Cj->f14 = -0x1000000;
        local_1Cj->f18 = *(int *)&local_4i;
        local_1Cj->f1C = local_8h + local_14b;
        local_20i = (S_0075E6E0_m20 *)((int)D_00E1D9C0->f70 + 64);
        local_20i->f00 = arg0 + arg2;
        local_20i->f04 = *(int *)&arg1;
        local_20i->f08 = local_Ci;
        local_20i->f0C = 0x3f800000;
        local_20i->f10 = -0x7f000001;
        local_20i->f14 = -0x1000000;
        local_20i->f18 = local_4i + local_10;
        local_20i->f1C = *(int *)&local_8h;
        local_24k = (S_0075E6E0_m24 *)((int)D_00E1D9C0->f70 + 96);
        local_24k->f00 = arg0 + arg2;
        local_24k->f04 = arg1 + arg3;
        local_24k->f08 = local_Ci;
        local_24k->f0C = 0x3f800000;
        local_24k->f10 = -0x7f000001;
        local_24k->f14 = -0x1000000;
        local_24k->f18 = local_4i + local_10;
        local_24k->f1C = local_8h + local_14b;
    }
}

/* @draft 0x0075E8AA ff7 func_0075E8AA */
void func_0075E8AA(float arg0, float arg1, float arg2, int arg3, S_00428FFC_mC *arg4)
{
    S_0075E8AA_m28 *local_28k;
    S_0075E8AA_m24 *local_24i;
    S_0075E8AA_m20 *local_20f;
    S_0075E8AA_m1C *local_1Cg;
    float local_18e;
    float local_14c;
    int local_10a;
    float local_Ci;
    float local_8h;
    float local_4i;

    if (func_0066DC3B(1, arg4) && func_00742B29()) {
        local_10a = 0;
        local_8h = (float)D_00DD7FC0 * 8.0f;
        local_Ci = (float)D_00DD7FC0 * 8.0f;
        local_4i = 0.03125f;
        arg2 /= 64.0f;
        local_14c = 0.0625f;
        local_18e = 0.125f;
        local_1Cg = (S_0075E8AA_m1C *)arg4->f70;
        local_1Cg->f00 = *(int *)&arg0;
        local_1Cg->f04 = *(int *)&arg1;
        local_1Cg->f08 = local_10a;
        local_1Cg->f0C = 0x3f800000;
        local_1Cg->f10 = arg3;
        local_1Cg->f14 = -0x1000000;
        local_1Cg->f18 = *(int *)&local_4i;
        local_1Cg->f1C = *(int *)&arg2;
        local_20f = (S_0075E8AA_m20 *)((int)arg4->f70 + 32);
        local_20f->f00 = *(int *)&arg0;
        local_20f->f04 = arg1 + local_Ci;
        local_20f->f08 = local_10a;
        local_20f->f0C = 0x3f800000;
        local_20f->f10 = arg3;
        local_20f->f14 = -0x1000000;
        local_20f->f18 = *(int *)&local_4i;
        local_20f->f1C = arg2 + local_18e;
        local_24i = (S_0075E8AA_m24 *)((int)arg4->f70 + 64);
        local_24i->f00 = arg0 + local_8h;
        local_24i->f04 = *(int *)&arg1;
        local_24i->f08 = local_10a;
        local_24i->f0C = 0x3f800000;
        local_24i->f10 = arg3;
        local_24i->f14 = -0x1000000;
        local_24i->f18 = local_4i + local_14c;
        local_24i->f1C = *(int *)&arg2;
        local_28k = (S_0075E8AA_m28 *)((int)arg4->f70 + 96);
        local_28k->f00 = arg0 + local_8h;
        local_28k->f04 = arg1 + local_Ci;
        local_28k->f08 = local_10a;
        local_28k->f0C = 0x3f800000;
        local_28k->f10 = arg3;
        local_28k->f14 = -0x1000000;
        local_28k->f18 = local_4i + local_14c;
        local_28k->f1C = arg2 + local_18e;
    }
}

/* @flags /Od /Ob1 /Oi */
#include "game.h"

/* The single precision forms, as the C library header gives them. The brackets round the whole
 * result are the header's too: they make the compiler keep the result in single precision. */
inline float sinf(float x) { return ((float)sin((double)x)); }
inline float cosf(float x) { return ((float)cos((double)x)); }
inline float atan2f(float y, float x) { return ((float)atan2((double)y, (double)x)); }
inline float sqrtf(float x) { return ((float)sqrt((double)x)); }

/* @draft 0x00720330 ff7 func_00720330 */
int func_00720330(void)
{
    return 1;
}

/* @draft 0x0072033A ff7 func_0072033A */
int func_0072033A(S_0072033A_8 *arg0)
{
    D_00DC9C80 = arg0->f01;
    ((Object *)D_00917950->f04)->func_00726C07(D_00DC9C80, arg0->f02, arg0->f03);
    D_00DC9C68++;
    return 1;
}

/* @draft 0x0072038D ff7 func_0072038D */
int func_0072038D(S_0072038D_8 *arg0)
{
    if (D_00DC9C74 >= 3) {
        return 1;
    }
    D_00DC9C74++;
    D_00DC9C7C[D_00DC9C74] = D_00DC9C68 + 1;
    D_00DC9C6C[D_00DC9C74] = arg0->f01;
    D_00DC9C68++;
    return 0;
}

/* @draft 0x007203F5 ff7 func_007203F5 */
int func_007203F5(void)
{
    if (D_00DC9C74 <= 0) {
        return 1;
    }
    if (D_00DC9C6C[D_00DC9C74]) {
        D_00DC9C6C[D_00DC9C74]--;
        D_00DC9C68 = D_00DC9C7C[D_00DC9C74];
    } else {
        D_00DC9C68++;
        D_00DC9C74--;
    }
    return 0;
}

/* @draft 0x00720478 ff7 func_00720478 */
int func_00720478(S_00720478_8 *arg0)
{
    D_00DC9C68 = arg0->f01;
    return 0;
}

/* @draft 0x0072048E ff7 func_0072048E */
int func_0072048E(S_0072048E_8 *arg0)
{
    D_00DC9C54[arg0->f01] = 1;
    D_00DC9C64[arg0->f01] = 0;
    D_00DC9C5C[arg0->f01] = arg0->f02;
    D_00DC9C68++;
    return 0;
}

/* @draft 0x007204D9 ff7 func_007204D9 */
int func_007204D9(void)
{
    return 1;
}

/* @draft 0x007204E3 ff7 func_007204E3 */
int func_007204E3(S_007204E3_8 *arg0)
{
    D_00917950->f154 = arg0->f01;
    return 1;
}

/* @draft 0x00720502 ff7 func_00720502 */
int func_00720502(S_00720502_8 *arg0)
{
    D_00917950->f17C = -(float)arg0->f01 * 512.0f;
    D_00917950->f184 = 0x45800000;
    D_00917950->f15A = 1;
    D_00DC9C68++;
    return 0;
}

/* @draft 0x0072055E ff7 func_0072055E */
int func_0072055E(S_0072055E_8 *arg0)
{
    u16 local_4i;

    local_4i = D_00917950->f140;
    if (arg0->f02) {
        local_4i = ~local_4i;
    }
    if (local_4i & D_00947AC0[arg0->f01]) {
        D_00DC9C68++;
        return 0;
    }
    return 1;
}

/* @draft 0x007205CD ff7 func_007205CD */
int func_007205CD(u8 *arg0)
{
    if (D_00DC9C48) {
        D_00DC9C68 = arg0[D_00DC9C48];
    } else {
        D_00DC9C68++;
    }
    return 0;
}

/* @draft 0x00720609 ff7 func_00720609 */
int func_00720609(S_00720609_8 *arg0)
{
    D_00DC9C54[arg0->f01] = 0;
    D_00DC9C68++;
    return 0;
}

/* @draft 0x00720631 ff7 func_00720631 */
int func_00720631(S_00720631_8 *arg0)
{
    D_00DC9C70 = arg0->f01;
    D_00DC9C68++;
    return 0;
}

/* @draft 0x00720656 ff7 func_00720656 */
int func_00720656(void)
{
    D_00DC9C68++;
    return 0;
}

/* @draft 0x0072066D ff7 func_0072066D */
void func_0072066D(void)
{
    S_00720E1D_m8 *local_4i;

    local_4i = D_00917950->f04;
    local_4i->f5C = 0;
    D_00DC9C58 = 0;
    D_00DC9C60 = 127;
}

/* @draft 0x0072069C ff7 func_0072069C */
void func_0072069C(int arg0)
{
    D_00DC9C64[arg0] = 1;
}

/* WHAT IT DOES: Moves the rider and builds the matrix of his model.
 * HOW: The state in f154 picks the function that is called; bit 0x8000 tells it whether the state is new.
 *      When drawing is on the matrix is the turn of the board times the turn of the rider, with the place in its
 *      last row.
 * Entry: arg0 = the place; arg1 = the work area; arg2 = 1 to move the rider; arg3 = 1 to call func_00720A00
 *      as well
 * Exit: nothing */
/* @implements 0x007206AB ff7 func_007206AB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_007206AB(S_007206AB_8 *arg0, P_00A21A58 *arg1, int arg2, int arg3)
{
    float local_D8b;
    S_007206AB_mD4 *local_D4p;
    float local_D0o;
    float local_CCp;
    int local_C8i[16];
    int local_88n[16];
    int local_48m[16];
    int local_8h;
    int local_4i;

    D_00DC9C4C = (P_00DC9C4C *)(D_00917950->f08 * 24 + (int)D_00947A00);
    if (arg2) {
        if (D_00917950->f154 & 0x8000) {
            local_8h = 0;
        } else {
            func_00720984();
            D_00917950->f154 |= 0x8000;
            local_8h = 1;
            D_00917950->f156 = 0;
        }
        local_4i = D_00947AD0[D_00917950->f154 & 0xff];
        ((int (*)(int, int, int))local_4i)((int)D_00917950 + 328, local_8h, (int)arg1);
        D_00917950->f156++;
        func_00722A64((S_00722A64_8 *)((int)D_00917950 + 328));
    }
    if (D_00917950->f270 == 1) {
        func_0065F32B((S_0065F32B_8 *)((int)D_00917950 + 432), (S_0065F32B_C *)(int)local_48m);
        local_D8b = D_00917950->f1D0;
        local_D4p = (S_007206AB_mD4 *)(int)local_88n;
        local_D0o = sinf(local_D8b);
        local_CCp = cosf(local_D8b);
        local_D4p->f00 = *(int *)&local_CCp;
        local_D4p->f04 = 0;
        local_D4p->f08 = *(int *)&local_D0o;
        local_D4p->f0C = 0;
        local_D4p->f10 = 0;
        local_D4p->f14 = 0x3f800000;
        local_D4p->f18 = 0;
        local_D4p->f1C = 0;
        local_D4p->f20 = -local_D0o;
        local_D4p->f24 = 0;
        local_D4p->f28 = *(int *)&local_CCp;
        local_D4p->f2C = 0;
        local_D4p->f30 = 0;
        local_D4p->f34 = 0;
        local_D4p->f38 = 0;
        local_D4p->f3C = 0x3f800000;
        func_0066BFDE((int)local_48m, (int)local_88n, (int)local_C8i);
        func_0066BFDE((int)local_C8i, (int)D_00947A48, (int)D_00917950 + 508);
        D_00917950->f22C = arg0->f00;
        D_00917950->f230 = arg0->f04;
        D_00917950->f234 = arg0->f08;
        ((Object *)D_00917950->f04)->func_0072706E((int)D_00917950 + 508);
        if (arg3) {
            func_00720A00((int)arg1);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00720984 ff7 func_00720984 */
void func_00720984(void)
{
    S_00720E1D_m8 *local_8a;
    int local_4i;

    D_00DC9C68 = 0;
    D_00DC9C74 = 0;
    D_00DC9C48 = 0;
    D_00DC9C70 = 0;
    local_8a = D_00917950->f04;
    local_8a->f5C = 0;
    D_00917950->f148 = 0;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00DC9C54[local_4i] = 0;
        D_00DC9C64[local_4i] = 0;
    }
}

/* WHAT IT DOES: Puts a flat thing on the ground below the rider while he is high above it.
 * HOW: It shows from the height that D_00947B50 gives for his state until he is down again. The matrix is
 *      the slope of the ground times the turn of the rider. It is thing 272 when D_00DC9C44 is 1 and 173
 *      otherwise.
 * Entry: arg0 = the work area
 * Exit: one entry is added to D_00DC9CF0 while it shows */
/* @implements 0x00720A00 ff7 func_00720A00 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00720A00(int arg0)
{
    float local_ECd;
    S_00720A00_mE8 *local_E8b;
    float local_E4o;
    float local_E0p;
    S_00720A00_mDC *local_DCp;
    S_00720A00_mD8 *local_D8n;
    int local_D4k[2];
    int local_CCp;
    int local_C8i[16];
    int local_88a[16];
    int local_48o[12];
    int local_18a;
    float local_14n;
    int local_10o;
    int unused_Co;
    s16 local_8i;
    s16 local_4i;

    local_4i = (int)(D_00917950->f160 - D_00917950->f170) >> 12;
    if (D_00DC9C8C) {
        if (local_4i <= 0) {
            D_00DC9C8C = 0;
        }
    } else {
        local_8i = D_00947B50[*(s8 *)((char *)D_00917950 + 340)];
        if (local_8i && local_8i < local_4i) {
            D_00DC9C8C = 1;
        }
    }
    if (D_00DC9C8C) {
        func_0066BF60((S_005EF440_m4 *)(int)local_48o);
        func_0071996E((S_0071996E_8 *)(int)local_D4k);
        func_0065F32B((S_0065F32B_8 *)((int)D_00917950 + 420), (S_0065F32B_C *)(int)local_C8i);
        local_ECd = -D_00917950->f1D0;
        local_E8b = (S_00720A00_mE8 *)(int)local_88a;
        local_E4o = sinf(local_ECd);
        local_E0p = cosf(local_ECd);
        local_E8b->f00 = *(int *)&local_E0p;
        local_E8b->f04 = 0;
        local_E8b->f08 = *(int *)&local_E4o;
        local_E8b->f0C = 0;
        local_E8b->f10 = 0;
        local_E8b->f14 = 0x3f800000;
        local_E8b->f18 = 0;
        local_E8b->f1C = 0;
        local_E8b->f20 = -local_E4o;
        local_E8b->f24 = 0;
        local_E8b->f28 = *(int *)&local_E0p;
        local_E8b->f2C = 0;
        local_E8b->f30 = 0;
        local_E8b->f34 = 0;
        local_E8b->f38 = 0;
        local_E8b->f3C = 0x3f800000;
        func_0066BFDE((int)local_C8i, (int)local_88a, (int)local_48o);
        local_18a = local_D4k[0];
        local_14n = D_00917950->f160 * 0.00024414062f - (float)D_00917950->f88;
        local_10o = local_CCp;
        if (D_00DC9C44 == 1) {
            local_D8n = (S_00720A00_mD8 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            memcpy((char *)local_D8n, (char *)(int)local_48o, 64);
            local_D8n->f40 = 0;
            local_D8n->f42 = 272;
            local_D8n->f44 = 3;
            local_D8n->f48 = 2;
        } else {
            local_DCp = (S_00720A00_mDC *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            memcpy((char *)local_DCp, (char *)(int)local_48o, 64);
            local_DCp->f40 = 0;
            local_DCp->f42 = 173;
            local_DCp->f44 = 3;
            local_DCp->f48 = 2;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00720D1E ff7 func_00720D1E */
void func_00720D1E(int arg0, int arg1)
{
    if (arg1) {
        D_00917950->f1F8 = 0;
        D_00917950->f1F4 = 0;
        D_00917950->f1F0 = 0;
    }
    func_00720D5D();
}

/* @draft 0x00720D5D ff7 func_00720D5D */
void func_00720D5D(void)
{
    float local_8a;
    u8 *local_4i;

    if (!(D_00917950->f154 & 0x8000)) {
        func_00720984();
    }
    func_00720E1D();
    *(int *)&local_8a = D_00917950->f04->f5C;
    if (local_8a == 0.0f) {
        while (1) {
            local_4i = (u8 *)(D_00DC9C4C->f00 + (D_00917950->f154 & 0xff) * 64 * 4 + D_00DC9C68 * 4);
            if (*local_4i >= 14) {
                break;
            }
            if (((int (*)(int))D_00947A88[*local_4i])((int)local_4i)) {
                break;
            }
        }
    }
    ((Object *)D_00917950->f04)->func_00726CAF(1.0f);
}

/* @draft 0x00720E1D ff7 func_00720E1D */
void func_00720E1D(void)
{
    S_00720E1D_m8 *local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (D_00DC9C54[local_4i] && D_00DC9C64[local_4i]) {
            D_00DC9C68 = D_00DC9C5C[local_4i];
            D_00DC9C64[local_4i] = 0;
            D_00DC9C54[local_4i] = 0;
            local_8a = D_00917950->f04;
            local_8a->f5C = 0;
            break;
        }
    }
}

/* @draft 0x00720E9B ff7 func_00720E9B */
void func_00720E9B(S_00721D32_8 *arg0)
{
    arg0->f6C = 0.0f;
    arg0->f80 = 0;
    D_00DC9C48 = arg0->f14 < 256;
    func_00720D5D();
    if (D_00917950->f144 & 0x40 && arg0->f12 < 8) {
        arg0->f0C = func_007215A7(arg0);
    } else if (D_00917950->f140 & 0x8000) {
        if (arg0->f14 > 32) {
            arg0->f0C = 17;
        } else {
            arg0->f88 -= 0.049087387f;
        }
    } else if (D_00917950->f140 & 0x2000) {
        if (arg0->f14 > 32) {
            arg0->f0C = 18;
        } else {
            arg0->f88 += 0.049087387f;
        }
    } else if (D_00917950->f140 & 0x4080 && arg0->f14 > 256) {
        arg0->f0C = 22;
    } else if (arg0->f14 < 256 && D_00917950->f140 & 0x1000) {
        arg0->f0C = 2;
    }
    func_00722394(arg0);
}

/* @draft 0x00721002 ff7 func_00721002 */
void func_00721002(S_00721D32_8 *arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    if (arg1) {
        arg0->f10 = 0;
        arg0->f0A = 0;
        arg0->f80 = 0;
        ((Object *)D_00917950->f04)->func_00726B3E(D_00DC9C4C->f04);
    }
    local_4i = D_00917950->f140 & 0x8000 ? D_00917950->f140 & 0xc ? 128 : 32 : 0;
    local_8a = D_00917950->f140 & 0xc ? 2 : 1;
    if (!local_4i) {
        local_8a *= 2;
    }
    if (arg0->f10 < local_4i) {
        arg0->f10 += local_8a;
        if (arg0->f10 > local_4i) {
            arg0->f10 = local_4i;
        }
    } else if (arg0->f10 > local_4i) {
        arg0->f10 -= local_8a;
        if (arg0->f10 < 0) {
            arg0->f10 = 0;
        }
    }
    local_4i = arg0->f10;
    if (local_4i > 32) {
        arg0->f6C = (float)(-(local_4i - 32) * 8) * 0.0015339808f;
        local_4i = 32;
    } else {
        arg0->f6C = 0.0f;
    }
    ((Object *)D_00917950->f04)->func_00726EBB(-1, D_00DC9C4C->f0C, (float)(local_4i * 128) / 4096.0f);
    if (arg0->f10 > 32) {
        arg0->f0A += arg0->f10 >> 5;
    } else if (arg0->f0A) {
        arg0->f0A--;
    }
    func_00721643(arg0, -arg0->f10, arg2);
    func_00722394(arg0);
    if (func_007217FF(arg0)) {
        arg0->f0C = 23;
    } else if (D_00917950->f144 & 0x40 && arg0->f12 < 8) {
        arg0->f0C = func_007215A7(arg0);
    } else if (!arg0->f10) {
        arg0->f0C = D_00917950->f140 & 0x2000 ? 18 : 1;
    } else if (D_00917950->f140 & 0x4080 && arg0->f14 > 256) {
        arg0->f0C = 22;
    } else if (arg0->f14 < 256 && D_00917950->f140 & 0x1000) {
        arg0->f0C = 2;
    }
}

/* @draft 0x007212D7 ff7 func_007212D7 */
void func_007212D7(S_00721D32_8 *arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    if (arg1) {
        arg0->f10 = 0;
        arg0->f0A = 0;
        arg0->f80 = 0;
        ((Object *)D_00917950->f04)->func_00726B3E(D_00DC9C4C->f04);
    }
    local_4i = D_00917950->f140 & 0x2000 ? D_00917950->f140 & 0xc ? 128 : 32 : 0;
    local_8a = D_00917950->f140 & 0xc ? 2 : 1;
    if (!local_4i) {
        local_8a *= 2;
    }
    if (arg0->f10 < local_4i) {
        arg0->f10 += local_8a;
        if (arg0->f10 > local_4i) {
            arg0->f10 = local_4i;
        }
    } else if (arg0->f10 > local_4i) {
        arg0->f10 -= local_8a;
        if (arg0->f10 < 0) {
            arg0->f10 = 0;
        }
    }
    local_4i = arg0->f10;
    if (local_4i > 32) {
        arg0->f6C = (float)(local_4i * 8 + (-256)) * 0.0015339808f;
        local_4i = 32;
    } else {
        arg0->f6C = 0.0f;
    }
    ((Object *)D_00917950->f04)->func_00726EBB(-1, D_00DC9C4C->f10, (float)(local_4i * 128) / 4096.0f);
    if (arg0->f10 > 32) {
        arg0->f0A += arg0->f10 >> 5;
    } else if (arg0->f0A) {
        arg0->f0A--;
    }
    func_00721643(arg0, arg0->f10, arg2);
    func_00722394(arg0);
    if (func_007217FF(arg0)) {
        arg0->f0C = 24;
    } else if (D_00917950->f144 & 0x40 && arg0->f12 < 8) {
        arg0->f0C = func_007215A7(arg0);
    } else if (!arg0->f10) {
        arg0->f0C = D_00917950->f140 & 0x8000 ? 17 : 1;
    } else if (D_00917950->f140 & 0x4080 && arg0->f14 > 256) {
        arg0->f0C = 22;
    } else if (arg0->f14 < 256 && D_00917950->f140 & 0x1000) {
        arg0->f0C = 2;
    }
}

/* @draft 0x007215A7 ff7 func_007215A7 */
int func_007215A7(S_00721D32_8 *arg0)
{
    if (arg0->f14 > 0x400) {
        if (D_00917950->f13A & 8) {
            return 6;
        }
        if (D_00917950->f13C->f0C[D_00917950->fEA] & 1) {
            return 6;
        }
    }
    if (D_00917950->f140 & 0x8000) {
        return 5;
    }
    if (D_00917950->f140 & 0x2000) {
        return 4;
    }
    return 3;
}

/* WHAT IT DOES: Turns the way the rider goes to one side.
 * HOW: The turn gets smaller with his speed and, when f12 is above 8, with f12; above 24 there is none. The
 *      speed left gets smaller with the turn.
 * Entry: arg0 = the rider; arg1 = the turn; arg2 = not used
 * Exit: f30 and f38 of the rider hold the new speed */
/* @implements 0x00721643 ff7 func_00721643 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00721643(S_00721D32_8 *arg0, int arg1, int arg2)
{
    int local_14i;
    float local_10e;
    float local_Ch[2];
    float local_4i;

    if (arg0->f12 > 24) {
        return;
    }
    local_14i = arg0->f14 * arg0->f14 >> 15;
    arg1 = arg1 * (384 - local_14i) / 384;
    if (arg0->f12 > 8) {
        arg1 = arg1 * (24 - arg0->f12) >> 4;
    }
    local_10e = (float)(arg1 >> 2) * 0.0015339808f;
    ((int (*)(int, int, int))func_00721722)(*(int *)&local_10e, (int)arg0 + 48, (int)local_Ch);
    local_14i = 0x4000 - (local_14i * abs(arg1) >> 4) >> 2;
    arg0->f30 = (float)local_14i * local_Ch[0] / 4096.0f;
    arg0->f38 = (float)local_14i * local_4i / 4096.0f;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Turns a vector about the upright axis.
 * HOW: Writes the matrix of the turn and multiplies the vector by it.
 * Entry: arg0 = the angle; arg1 = the vector; arg2 = where the result goes
 * Exit: nothing */
/* @implements 0x00721722 ff7 func_00721722 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00721722(float arg0, int arg1, int arg2)
{
    S_00721722_m4C *local_4Ck;
    float local_48d;
    float local_44p;
    int local_40m[16];

    local_4Ck = (S_00721722_m4C *)(int)local_40m;
    local_48d = sinf(arg0);
    local_44p = cosf(arg0);
    local_4Ck->f00 = *(int *)&local_44p;
    local_4Ck->f04 = 0;
    local_4Ck->f08 = *(int *)&local_48d;
    local_4Ck->f0C = 0;
    local_4Ck->f10 = 0;
    local_4Ck->f14 = 0x3f800000;
    local_4Ck->f18 = 0;
    local_4Ck->f1C = 0;
    local_4Ck->f20 = -local_48d;
    local_4Ck->f24 = 0;
    local_4Ck->f28 = *(int *)&local_44p;
    local_4Ck->f2C = 0;
    local_4Ck->f30 = 0;
    local_4Ck->f34 = 0;
    local_4Ck->f38 = 0;
    local_4Ck->f3C = 0x3f800000;
    func_0066C9EE((int)local_40m, arg1, arg2);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007217FF ff7 func_007217FF */
int func_007217FF(S_00721D32_8 *arg0)
{
    if (arg0->f12) {
        return 0;
    }
    return 140 - (arg0->f14 * arg0->f14 >> 16) < arg0->f10;
}

/* @draft 0x0072183E ff7 func_0072183E */
void func_0072183E(S_00721D32_8 *arg0)
{
    arg0->f6C = 0.0f;
    func_00720D5D();
    func_00722394(arg0);
}

/* @draft 0x0072185E ff7 func_0072185E */
void func_0072185E(S_00721D32_8 *arg0)
{
    arg0->f6C = 0.0f;
    func_00720D5D();
    func_00722394(arg0);
}

/* @draft 0x0072187E ff7 func_0072187E */
void func_0072187E(S_0072187E_8 *arg0, int arg1)
{
    float local_8a;
    s16 local_4i;

    if (arg1) {
        if (!D_00DC9C44) {
            local_8a = 0.33333334f;
        } else {
            local_8a = 0.5f;
        }
        arg0->f04 = arg0->f0C - 8 ? 24 : -24;
        arg0->f6C = 0;
        arg0->f30 *= local_8a;
        arg0->f38 *= local_8a;
        arg0->f80 = 0;
        D_00917950->f7A++;
    }
    local_4i = D_00917950->f140 & 0x8000 ? -((rand() & 0xf) + 4) : D_00917950->f140 & 0x2000 ? (rand() & 0xf) + 4 : 0;
    local_4i += arg0->f04;
    func_007219E8((float)local_4i * 0.0015339808f, (int)arg0 + 48);
    if (arg0->f04) {
        arg0->f04 += arg0->f04 > 0 ? -2 : 2;
    }
    func_00720D5D();
    func_00722394((S_00721D32_8 *)arg0);
}

/* WHAT IT DOES: Turns a vector about the upright axis, in place.
 * HOW: Writes the matrix of the turn, multiplies the vector by it and copies the result back.
 * Entry: arg0 = the angle; arg1 = the vector
 * Exit: nothing */
/* @implements 0x007219E8 ff7 func_007219E8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_007219E8(float arg0, int arg1)
{
    S_007219E8_m58 *local_58;
    float local_54e;
    float local_50c;
    int local_4C[16];
    int local_Ch;
    int local_8g;
    int local_4i;

    local_58 = (S_007219E8_m58 *)(int)local_4C;
    local_54e = sinf(arg0);
    local_50c = cosf(arg0);
    local_58->f00 = *(int *)&local_50c;
    local_58->f04 = 0;
    local_58->f08 = *(int *)&local_54e;
    local_58->f0C = 0;
    local_58->f10 = 0;
    local_58->f14 = 0x3f800000;
    local_58->f18 = 0;
    local_58->f1C = 0;
    local_58->f20 = -local_54e;
    local_58->f24 = 0;
    local_58->f28 = *(int *)&local_50c;
    local_58->f2C = 0;
    local_58->f30 = 0;
    local_58->f34 = 0;
    local_58->f38 = 0;
    local_58->f3C = 0x3f800000;
    func_0066C9EE((int)local_4C, arg1, (int)&local_Ch);
    *(Block12 *)arg1 = *(Block12 *)&local_Ch;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Runs state 2 of the rider: turns him to either side while a key is held.
 * HOW: While D_00DC9C70 counts down, a push of 12288 is added in the direction he looks. The turn is up to
 *      32 of 4096 steps of a circle and gets smaller with his speed; keys 0x8000 and 0x2000 choose the side.
 * Entry: arg0 = the rider; arg1 = 1 when the state is new
 * Exit: the direction and the speed are turned; D_00DC9C48 is 0 only when f14 is below 256 and key 0x1000
 *      is held */
/* @implements 0x00721AD9 ff7 func_00721AD9 */
void func_00721AD9(S_00721AD9_8 *arg0, int arg1)
{
    float local_8c;
    float local_4h;

    if (arg1) {
        arg0->f80 = 1;
    }
    if (D_00DC9C70) {
        float local_14f[3] = {0.0f, 0.0f, -12288.0f};

        func_007219E8(arg0->f88, (int)local_14f);
        arg0->f30 += local_14f[0];
        arg0->f38 += local_14f[2];
        D_00DC9C70--;
    }
    local_4h = (float)(32 - (arg0->f14 >> 4)) * 0.0015339808f;
    local_8c = D_00917950->f140 & 0x8000 ? -local_4h : D_00917950->f140 & 0x2000 ? local_4h : 0.0f;
    if (local_8c != 0.0f) {
        arg0->f88 += local_8c;
        func_007219E8(local_8c, (int)arg0 + 48);
    }
    D_00DC9C48 = arg0->f14 >= 256 || !(D_00917950->f140 & 0x1000);
    func_00720D5D();
    if ((arg0->f0C & 0xff) != 2) {
        arg0->f80 = 0;
    }
}

/* @draft 0x00721C61 ff7 func_00721C61 */
void func_00721C61(S_00721C61_8 *arg0, int arg1)
{
    if (arg1) {
        D_00DC9C48 = D_00DC9C50;
        arg0->f30 = 0;
        arg0->f38 = 0;
        arg0->f00 |= 1;
    }
    func_00720D5D();
    if (D_00DC9C70) {
        arg0->f88 = ((float (*)(float, int, int))func_0072284A)((float)D_00917950->fF0 * 0.0015339808f, *(int *)((char *)arg0 + 136), 0x3cc90fdb);
    }
}

/* @draft 0x00721CE6 ff7 func_00721CE6 */
void func_00721CE6(S_00721CE6_8 *arg0, int arg1)
{
    if (arg1) {
        arg0->f38 = 0;
        arg0->f30 = 0;
        arg0->f00 |= 1;
    }
    D_00DC9C48 = D_00917950->f140 & 0x1000 ? 1 : 0;
    func_00720D5D();
}

/* @draft 0x00721D32 ff7 func_00721D32 */
void func_00721D32(S_00721D32_8 *arg0, int arg1)
{
    float local_Cb;
    int local_8;
    int local_4i;

    if (arg1) {
        arg0->f04 = 0;
        arg0->f10 = 0;
        arg0->f80 = 4;
    }
    local_4i = arg0->f10;
    local_8 = D_00917950->f140 & 0x4080 && !arg0->f04 ? 32 : 0;
    if (local_8 > local_4i) {
        local_4i += 2;
    } else if (local_8 < local_4i) {
        local_4i -= 2;
        if (local_4i < 0) {
            local_4i = 0;
        }
    }
    arg0->f10 = local_4i;
    ((Object *)D_00917950->f04)->func_00726EBB(D_00DC9C4C->f08, D_00DC9C4C->f14, (float)-func_00661FF8(local_4i * 32 + 0x800) / 4096.0f);
    if (!arg0->f12) {
        local_Cb = 0.03125f;
        arg0->f30 -= arg0->f30 * local_Cb;
        arg0->f38 -= arg0->f38 * local_Cb;
        func_00722394(arg0);
    }
    if (!arg0->f10) {
        arg0->f0C = 1;
        arg0->f80 = 0;
    }
}

/* @draft 0x00721E8E ff7 func_00721E8E */
void func_00721E8E(S_00721D32_8 *arg0, int arg1, int arg2)
{
    if (arg1) {
        arg0->f04 = 0xff80;
        arg0->f06 = 0;
        arg0->f08 = 64;
        arg0->f6C = 0.0f;
        arg0->f80 = 0;
        D_00917950->f7A++;
    }
    func_00721643(arg0, -arg0->f10, arg2);
    func_00721F8C(arg0, arg2);
}

/* @draft 0x00721F0D ff7 func_00721F0D */
void func_00721F0D(S_00721D32_8 *arg0, int arg1, int arg2)
{
    if (arg1) {
        arg0->f04 = 128;
        arg0->f06 = 0;
        arg0->f08 = 64;
        arg0->f6C = 0.0f;
        arg0->f80 = 0;
        D_00917950->f7A++;
    }
    func_00721643(arg0, -arg0->f10, arg2);
    func_00721F8C(arg0, arg2);
}

/* @draft 0x00721F8C ff7 func_00721F8C */
void func_00721F8C(S_00721D32_8 *arg0, int arg1)
{
    if (arg0->f14 < 512) {
        arg0->f08 = 0;
    }
    if (arg0->f08) {
        if (arg0->f04 != arg0->f06) {
            arg0->f06 += arg0->f04 >> 3;
        }
        arg0->f08--;
    } else if (arg0->f06) {
        arg0->f06 -= arg0->f04 >> 1;
    } else {
        D_00DC9C65 = 1;
    }
    arg0->f88 = (float)arg0->f06 * 0.0015339808f + arg0->f88;
    func_00720D5D();
}

/* @draft 0x00722050 ff7 func_00722050 */
void func_00722050(S_00721D32_8 *arg0, int arg1)
{
    float local_4i;

    if (arg1) {
        local_4i = 0.5f;
        if ((arg0->f0C & 0xff) == 12) {
            arg0->f30 = -arg0->f30;
            arg0->f38 = -arg0->f38;
        }
        arg0->f30 *= local_4i;
        arg0->f38 *= local_4i;
        arg0->f6C = 0.0f;
        arg0->f80 = 0;
        D_00917950->f7A += 2;
        D_00DC9C50 = arg0->f14 > 0x500 ? D_00917950->f0C % 3 + 1 : 0;
    }
    if (D_00DC9C70) {
        func_00722193(arg0);
    }
    func_00720D5D();
    func_00722394(arg0);
}

/* @draft 0x0072214A ff7 func_0072214A */
void func_0072214A(S_00721D32_8 *arg0, int arg1)
{
    if (arg1) {
        arg0->f6C = 0.0f;
        D_00917950->f7A++;
    }
    func_00722193(arg0);
    func_00720D5D();
    func_00722394(arg0);
}

/* @draft 0x00722193 ff7 func_00722193 */
void func_00722193(S_00721D32_8 *arg0)
{
    float local_4i;

    local_4i = 0.03125f;
    if (arg0->f12 > 4) {
    } else {
        arg0->f30 -= arg0->f30 * local_4i;
        arg0->f38 -= arg0->f38 * local_4i;
        if (arg0->f14 < 384) {
            arg0->f80 = 3;
        }
        if ((!D_00DC9C48 && arg0->f14 < 256) || arg0->f0E > 240) {
            arg0->f80 = 0;
            D_00DC9C48 = 1;
        }
    }
}

/* @draft 0x00722235 ff7 func_00722235 */
void func_00722235(S_00722235_8 *arg0)
{
    func_00720D5D();
    if (D_00DC9C70 && D_00917950->f140 & 0x1000) {
        arg0->f0C = 2;
    }
}

/* @draft 0x00722269 ff7 func_00722269 */
void func_00722269(int *arg0)
{
    func_00720D5D();
    *arg0 |= 1;
}

/* @draft 0x00722280 ff7 func_00722280 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00722280(S_00722280_8 *arg0, int arg1)
{
    int local_8a;
    float local_4i;

    if (D_00DC9C44 == 1) {
    } else {
        if (arg1) {
            arg0->f06 = 0;
        }
        if (!D_00DC9C48) {
            local_4i = 0.0625f;
            arg0->f30 -= arg0->f30 * local_4i;
            arg0->f38 -= arg0->f38 * local_4i;
            if (arg0->f06 < 64) {
                arg0->f06 += 8;
            }
            arg0->f88 -= (float)arg0->f06 * 0.0015339808f;
            local_8a = (int)(arg0->f88 * 651.8986f);
            if ((abs(local_8a - D_00917950->fF2) + 0x800 & 0xfff) < 64) {
                D_00DC9C48 = 1;
                arg0->f38 = 0.0f;
                arg0->f30 = 0.0f;
                arg0->f00 |= 1;
            }
        }
        func_00720D5D();
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Turns the rider to the way he goes.
 * HOW: Only when his speed is 128 or more. func_0072284A gets the new angle, the old one and a step of 2 pi
 *      / 256.
 * Entry: arg0 = the rider
 * Exit: f88 holds the new angle */
/* @implements 0x00722394 ff7 func_00722394 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00722394(S_00721D32_8 *arg0)
{
    float local_Cb;
    float local_8;
    float local_4i;

    if (arg0->f14 >= 128) {
        local_4i = arg0->f30;
        local_8 = arg0->f38;
        local_Cb = atan2f(local_4i, local_8);
        arg0->f88 = ((float (*)(float, int, int))func_0072284A)(local_Cb + 3.1415927f, *(int *)((char *)arg0 + 136), 0x3cc90fdb);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Adds the push to the speed of the rider and moves him.
 * HOW: While f12 is 0 a push against the speed counts in full; one along with it counts less the faster he
 *      goes. Otherwise the speed gets smaller by a part that f12 gives. The length of the speed is worked out at
 *      the end.
 * Entry: arg0 = the rider; arg1 = not used
 * Exit: place, speed, direction and f14, the length of the speed over 256, are set */
/* @implements 0x007223FD ff7 func_007223FD */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_007223FD(S_007223FD_8 *arg0, int arg1)
{
    int local_5Cm;
    int local_58;
    int local_54h;
    int local_50h;
    int local_4Ch;
    int local_48f;
    int local_44f;
    int local_40;
    float local_3Ch;
    float local_38d;
    float local_34b;
    float local_30b;
    int local_2Cf;
    float local_28p;
    u8 local_24p;
    float local_20a;
    float local_1Ca;
    float local_18n;
    float local_14o;
    u8 local_10l;
    float local_Ck;
    float local_8i;
    float local_4i;

    if (!(arg0->f00 & 1)) {
        if (arg0->f12 < 1) {
            local_40 = 1 << arg0->f80;
            local_Ck = 1.0f / (float)local_40;
            local_14o = arg0->f74 * local_Ck;
            local_18n = arg0->f30;
            local_44f = arg0->f14;
            local_8i = 1.0f - (float)local_44f / 2048.0f;
            if (local_14o >= 0.0f) {
                local_48f = 1;
            } else {
                local_48f = 0;
            }
            local_24p = local_48f;
            if (local_18n >= 0.0f) {
                local_4Ch = 1;
            } else {
                local_4Ch = 0;
            }
            local_10l = local_4Ch;
            if (local_24p != local_10l) {
                local_18n = local_14o;
            } else {
                local_18n = local_8i * local_14o;
            }
            local_1Ca = arg0->f7C * local_Ck;
            local_20a = arg0->f38;
            if (local_1Ca >= 0.0f) {
                local_50h = 1;
            } else {
                local_50h = 0;
            }
            local_24p = local_50h;
            if (local_20a >= 0.0f) {
                local_54h = 1;
            } else {
                local_54h = 0;
            }
            local_10l = local_54h;
            if (local_24p != local_10l) {
                local_20a = local_1Ca;
            } else {
                local_20a = local_8i * local_1Ca;
            }
            if (!D_00DC9C44 && D_00917950->f82) {
                local_18n *= 2.0f;
                local_20a *= 2.0f;
            }
            arg0->f30 += local_18n;
            arg0->f38 += local_20a;
            if (((arg0->f0C & 0xff) < 3 || (arg0->f0C & 0xff) > 6) && D_00917950->f13A & 8) {
                local_58 = arg0->f14 * 0x800 / 0x800;
                arg0->f34 = (float)local_58;
                arg0->f3C = 0;
            }
        } else {
            local_2Cf = 16 - (arg0->f12 >> 2);
            if (local_2Cf < 6) {
                local_2Cf = 6;
            }
            local_5Cm = 1 << local_2Cf;
            local_28p = 1.0f / (float)local_5Cm;
            arg0->f30 -= arg0->f30 * local_28p;
            arg0->f38 -= arg0->f38 * local_28p;
        }
        local_3Ch = arg0->f30 * arg0->f30 + arg0->f38 * arg0->f38;
        local_4i = 1.0f / sqrtf(local_3Ch);
        arg0->f40 = arg0->f30 * local_4i;
        arg0->f44 = 0;
        arg0->f48 = arg0->f38 * local_4i;
        arg0->f24 += arg0->f30;
        arg0->f2C += arg0->f38;
    }
    local_30b = 0.00390625f;
    local_34b = arg0->f30 * local_30b;
    local_38d = arg0->f38 * local_30b;
    arg0->f14 = (int)sqrtf(local_34b * local_34b + local_38d * local_38d);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00722746 ff7 func_00722746 */
void func_00722746(S_00722746_8 *arg0)
{
    arg0->f34 += arg0->f3C;
    arg0->f28 += arg0->f34;
    if (!D_00DC9C44 && (D_00917950->f13C->f0C[D_00917950->fEA] & 0x20 && !arg0->f12)) {
        arg0->f28 = arg0->f18;
    }
    if (arg0->f28 > arg0->f18) {
        arg0->f28 = arg0->f18;
        arg0->f3C = arg0->f34;
        arg0->f34 = 0.0f;
        arg0->f12 = 0;
        D_00DC9C64[0] = 1;
        if (arg0->f3C > 4096.0f) {
            arg0->f3C -= 4096.0f;
        } else {
            arg0->f3C = 4096.0f;
        }
    } else {
        arg0->f12++;
        arg0->f3C = 4096.0f;
    }
}

/* @draft 0x0072284A ff7 func_0072284A */
float func_0072284A(float arg0, float arg1, float arg2)
{
    float local_4i;

    local_4i = ((float (*)(int))func_007228F1)(*(int *)&arg0) - ((float (*)(int))func_007228F1)(*(int *)&arg1);
    if (local_4i < 0.0f) {
        local_4i += 6.2831855f;
    }
    if (local_4i < 3.1415927f) {
        if (local_4i > arg2) {
            local_4i = arg2;
        }
    } else {
        local_4i = -(6.2831855f - local_4i);
        arg2 = -arg2;
        if (local_4i < arg2) {
            local_4i = arg2;
        }
    }
    return func_007228F1(arg1 + local_4i);
}

/* @draft 0x007228F1 ff7 func_007228F1 */
float func_007228F1(float arg0)
{
    while (arg0 > 6.2831855f) {
        arg0 -= 6.2831855f;
    }
    while (arg0 < 0.0f) {
        arg0 += 6.2831855f;
    }
    return arg0;
}

/* @draft 0x00722935 ff7 func_00722935 */
void func_00722935(S_00722935_8 *arg0, int arg1)
{
    u16 local_8a;
    int local_4i;

    local_4i = (arg0->f0C & 0xff) * 9;
    if (arg0->f14 > 512) {
        local_4i++;
    }
    if (arg0->f14 > 0x500) {
        local_4i++;
    }
    if (arg1 > 512) {
        local_4i += 3;
    }
    if (arg1 > 0x400) {
        local_4i += 3;
    }
    local_8a = D_00947B98[local_4i];
    switch (local_8a) {
    case 255:
        break;
    case 254:
        func_0071FD41(3, 309, 0);
        arg0->f30 -= arg0->f30 / 4.0f;
        arg0->f38 -= arg0->f38 / 4.0f;
        break;
    case 8:
        if (D_00917950->fEE % 12 > 6) {
            local_8a++;
        }
    default:
        func_0071FD41(3, 239, 0);
        arg0->f0C = local_8a;
    }
}

/* @draft 0x00722A64 ff7 func_00722A64 */
void func_00722A64(S_00722A64_8 *arg0)
{
    s16 local_8a;
    s16 local_4i;

    if (arg0->f12 > 8) {
        local_4i = 0;
    } else {
        local_4i = D_00947CB8[arg0->f0C];
        if (local_4i == 237 && D_00917950->f13A & 4) {
            local_4i = 261;
        }
    }
    if (local_4i != D_00DC9C58) {
        D_00DC9C58 = local_4i;
        switch (local_4i) {
        case 0:
            D_00DC9C60 = 0;
            D_00917950->f278->f00 = 164;
            D_00917950->f278->f04 = 1;
            D_00917950->f278->f08 = 0;
            break;
        default:
            D_00917950->f278->f00 = 40;
            D_00917950->f278->f04 = 64;
            D_00917950->f278->f08 = local_4i;
        }
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, D_00917950->f278->f08, 0, 0, 0, 0, 0, 0);
    }
    if (local_4i) {
        local_8a = arg0->f14 >> 3;
        if (local_8a >= 128) {
            local_8a = 127;
        }
        if (local_8a != D_00DC9C60) {
            D_00917950->f278->f00 = 160;
            D_00DC9C60 = local_8a;
            D_00917950->f278->f04 = D_00DC9C60;
            func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}

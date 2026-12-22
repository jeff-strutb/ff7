#include "game.h"

/* The model file: its length, then its data at +4 (D_007DC254). */
extern int D_007DC250[];

/* @draft 0x0045BFA0 ff7 func_0045BFA0 */
void func_0045BFA0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A326BC) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_007E2198;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit2/satan", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A326BC, local_18e);
    }
}

/* @draft 0x0045C030 ff7 func_0045C030 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0045C030(int arg0, int arg1)
{
    memcpy(D_007D96C0, D_007DF608, 0x2b90);
    D_00A326A8 = 0;
    D_007E21D8[0].f00 = 0;
    D_007E2210 = 1;
    D_007E2248 = 5;
    D_007E2280 = 7;
    D_007E22B8 = 9;
    D_007E22F0 = -1;
    D_007E2328 = -1;
    D_007E2360 = -1;
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_0045BFA0();
    func_0045C15A(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0045C0C5 ff7 func_0045C0C5 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0045C0C5(int arg0, int arg1)
{
    memcpy(D_007D96C0, D_007DF608, 0x2b90);
    D_00A326A8 = 0;
    D_007E21D8[0].f00 = 0;
    D_007E2210 = 1;
    D_007E2248 = 5;
    D_007E2280 = 7;
    D_007E22B8 = 9;
    D_007E22F0 = -1;
    D_007E2328 = -1;
    D_007E2360 = -1;
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_0045BFA0();
    func_0046155E(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0045C15A ff7 func_0045C15A */
void func_0045C15A(int arg0, int arg1)
{
    S_0045C15A_m4 *local_4i;

    D_00BF8110 = (int *)(func_005BED02((int)func_00461545) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i = (S_0045C15A_m4 *)(func_005BEBC0((int)func_00461511) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f14 = 64;
    func_005BEBC0((int)func_0045C1D3);
    D_00A31BE0 = arg0;
    D_00A32590 = arg1;
    D_00A326A8 = 0;
    D_00BEC99C = 1;
}

/* WHAT IT DOES: Sets up the model of the effect and draws its first pose.
 * HOW: Copies the screen rectangle for the screen mode, starts the task that follows, and
 *      places that task in the middle of the units in D_00A31BE0, turned to the side the actor
 *      looks from. It saves the places and states of the ten units, works out the difference
 *      between the two point tables of the model, and draws the first of them.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0045C1D3 ff7 func_0045C1D3 */
void func_0045C1D3(void)
{
    S_0045C1D3_m14 *local_14i;
    P_00A21A58 *local_10d;
    int local_Cf;
    s16 local_8f[2];
    s16 local_4i;

    if (D_0099E20C != 2) {
        D_007E2430 = D_0099C3FC;
        D_007E2432 = D_0099C400;
        D_007E2434 = 96;
        D_007E2436 = 128;
    } else {
        D_007E2430 = D_0099C3FC;
        D_007E2432 = D_0099C400;
        D_007E2434 = 192;
        D_007E2436 = 256;
    }
    local_14i = (S_0045C1D3_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = 0xffff;
    local_14i = (S_0045C1D3_m14 *)(func_005BED02((int)func_0045E33E) * 32 + (int)&D_00BEDA50[0].f00);
    func_005BFE39(D_00A31BE0, (S_005BFE39_C *)((int)local_14i + 4));
    local_14i->f06 = 0;
    local_14i->f14 = 0;
    local_14i->f16 = 362;
    local_Cf = D_00BD2828[D_00A32590].f160;
    if (local_Cf >= 0x400 && local_Cf < 0xc00) {
        D_00A32594 = 0;
    } else {
        D_00A32594 = 1;
    }
    local_8f[0] = 0;
    local_8f[1] = D_00A32594 * 0x800;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8f, (S_00663133_8 *)D_00A32608);
    D_00A3261A = local_14i->f04;
    D_00A3261E = 0;
    D_00A32622 = local_14i->f08;
    func_0045DFE7((S_0045DFE7_8 *)&D_007E2430);
    for (local_Cf = 0; local_Cf < 10; local_Cf++) {
        *(Block8 *)((char *)D_00A32658 + local_Cf * 8) = *(Block8 *)((char *)D_00BD2828 + local_Cf * 6892 + 358);
        D_00A326B0[local_Cf] = D_00BD2828[local_Cf].f25;
    }
    local_10d = func_00660AC0(0);
    local_10d->f00 = (int)D_007D96C0;
    func_0045C9D7(local_10d);
    func_0045E2B3((S_0045E2B3_8 *)D_007D96C4, (S_0045E2B3_C *)D_007DC254, (S_0045E2B3_10 *)D_00A31BE8);
    func_0045DFA6();
    func_0045DF24();
    local_10d->f04 = (int)&D_007DC250[1];
    func_0045C407(local_10d);
    func_0045CE5A((int)D_007E23B0, (int)D_00A32608, D_00A32590);
}

/* WHAT IT DOES: Draws a model file: its two kinds of faces, one after the other.
 * HOW: The faces stand after the points: their offset is the length word of the point table,
 *      plus 4. Each kind is drawn by its own function, which returns where the next one starts.
 * Entry: the drawing record: f00 the point table, f04 the second table.
 * Exit: nothing; f2C of the record is cleared. */
/* @implements 0x0045C407 ff7 func_0045C407 */
void func_0045C407(P_00A21A58 *arg0)
{
    P_00824EA0 *local_8a;
    S_0045C702_m4 *local_4i;

    local_8a = (P_00824EA0 *)arg0->f04;
    local_4i = (S_0045C702_m4 *)(4 + arg0->f00 + *(int *)arg0->f00);
    arg0->f2C = 0;
    local_4i = func_0045C465(arg0, local_8a, (int *)local_4i);
    local_4i = func_0045C702(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x0045C465 ff7 func_0045C465 */
S_0045C702_m4 *func_0045C465(P_00A21A58 *arg0, P_00824EA0 *arg1, int *arg2)
{
    int local_2C;
    int unused_28;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    S_0045C465_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_0045C702_m4 *local_4i;

    local_2C = *arg2 & 0xffff;
    local_1Ch = (int)arg0->f2C;
    local_4i = (S_0045C702_m4 *)((int)arg2 + 4);
    local_24f = 0x4d85c;
    for (local_18b = 0; local_18b < local_2C; local_18b++) {
        local_14p = (S_0045C465_m14 *)((int)arg1 + local_4i->f00);
        local_8h = local_14p->f00;
        local_Cj = local_14p->f02;
        local_10a = local_14p->f04;
        local_14p = (S_0045C465_m14 *)((int)arg1 + local_4i->f02);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_0045C465_m14 *)((int)arg1 + local_4i->f04);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_8h /= 3;
        local_Cj /= 3;
        local_10a /= 3;
        D_00A2E7A8[local_1Ch].f00 = local_8h;
        D_00A2E7A8[local_1Ch].f02 = local_Cj;
        D_00A2E7A8[local_1Ch].f04 = local_10a;
        local_Cj += 0x8ce;
        local_Cj = local_Cj * local_Cj / local_24f;
        D_00A2E7A8[local_1Ch].f06 = local_Cj;
        local_Cj >>= 1;
        D_00A2E7A8[local_1Ch].f0E = 0;
        D_00A2E7A8[local_1Ch].f0C = 0;
        D_00A2E7A8[local_1Ch].f0A = 0;
        D_00A2E7A8[local_1Ch].f08 = 0;
        local_20g = rand();
        if (local_20g & 0x800) {
            D_00A2E7A8[local_1Ch].f10 = (local_20g & 7) * 12;
        } else {
            D_00A2E7A8[local_1Ch].f10 = -((local_20g & 7) * 12);
        }
        D_00A2E7A8[local_1Ch].f12 = 0;
        if (local_20g & 0x204080) {
            D_00A2E7A8[local_1Ch].f14 = (local_20g >> 3 & 7) * 12;
        } else {
            D_00A2E7A8[local_1Ch].f14 = -((local_20g >> 3 & 7) * 12);
        }
        D_00A2E7A8[local_1Ch].f16 = -((local_Cj + 28) * ((local_20g & 7) + 2));
        local_1Ch++;
        local_4i += 2;
    }
    arg0->f2C = (S_0049B6C8_m4 *)local_1Ch;
    return local_4i;
}

/* @draft 0x0045C702 ff7 func_0045C702 */
S_0045C702_m4 *func_0045C702(P_00A21A58 *arg0, P_00824EA0 *arg1, int *arg2)
{
    int local_2C;
    int unused_28;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    S_0045C702_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_0045C702_m4 *local_4i;

    local_2C = *arg2;
    local_1Ch = (int)arg0->f2C;
    local_4i = (S_0045C702_m4 *)((int)arg2 + 4);
    local_24f = 0x4d85c;
    for (local_18b = 0; local_18b < local_2C; local_18b++) {
        local_14p = (S_0045C702_m14 *)((int)arg1 + local_4i->f00);
        local_8h = local_14p->f00;
        local_Cj = local_14p->f02;
        local_10a = local_14p->f04;
        local_14p = (S_0045C702_m14 *)((int)arg1 + local_4i->f02);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_0045C702_m14 *)((int)arg1 + local_4i->f04);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_0045C702_m14 *)((int)arg1 + local_4i->f06);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_8h /= 4;
        local_Cj /= 4;
        local_10a /= 4;
        D_00A2E7A8[local_1Ch].f00 = local_8h;
        D_00A2E7A8[local_1Ch].f02 = local_Cj;
        D_00A2E7A8[local_1Ch].f04 = local_10a;
        local_Cj += 0x8ce;
        local_Cj = local_Cj * local_Cj / local_24f;
        D_00A2E7A8[local_1Ch].f06 = local_Cj;
        local_Cj >>= 1;
        D_00A2E7A8[local_1Ch].f0E = 0;
        D_00A2E7A8[local_1Ch].f0C = 0;
        D_00A2E7A8[local_1Ch].f0A = 0;
        D_00A2E7A8[local_1Ch].f08 = 0;
        local_20g = rand();
        if (local_20g & 0x800) {
            D_00A2E7A8[local_1Ch].f10 = (local_20g & 7) * 12;
        } else {
            D_00A2E7A8[local_1Ch].f10 = -((local_20g & 7) * 12);
        }
        D_00A2E7A8[local_1Ch].f12 = 0;
        if (local_20g & 0x204080) {
            D_00A2E7A8[local_1Ch].f14 = (local_20g >> 3 & 7) * 12;
        } else {
            D_00A2E7A8[local_1Ch].f14 = -((local_20g >> 3 & 7) * 12);
        }
        D_00A2E7A8[local_1Ch].f16 = -((local_Cj + 28) * ((local_20g & 7) + 2));
        local_1Ch++;
        *(int *)&local_4i += 20;
    }
    arg0->f2C = (S_0049B6C8_m4 *)local_1Ch;
    return local_4i;
}

/* @draft 0x0045C9D7 ff7 func_0045C9D7 */
void func_0045C9D7(P_00A21A58 *arg0)
{
    int local_14i;
    int unused_10;
    int local_Cf;
    int local_8f;
    S_0045CC62_m4 *local_4i;

    D_00A2B1C0 = 0;
    for (local_8f = 0; local_8f < 14; local_8f++) {
        for (local_Cf = 0; local_Cf < 9; local_Cf++) {
            *(int *)((char *)D_00A2AFC8 + local_8f * 36 + local_Cf * 4) = 1;
        }
    }
    for (local_8f = 0; local_8f < 0x412; local_8f++) {
        D_00A2B1C8[local_8f].f00 = 1;
    }
    local_14i = arg0->f00 + 4;
    local_4i = (S_0045CC62_m4 *)(local_14i + *(int *)arg0->f00);
    local_4i = func_0045CAA6((S_0045CAA6_8 *)arg0, local_14i, (int *)local_4i);
    local_4i = func_0045CC62((S_0045CC62_8 *)arg0, local_14i, (int *)local_4i);
}

/* @draft 0x0045CAA6 ff7 func_0045CAA6 */
S_0045CC62_m4 *func_0045CAA6(S_0045CAA6_8 *arg0, int arg1, int *arg2)
{
    int local_1Ck;
    int unused_18a[2];
    int local_10e;
    int local_Cg;
    int local_8g;
    S_0045CC62_m4 *local_4i;

    local_1Ck = *arg2 & 0xffff;
    local_4i = (S_0045CC62_m4 *)((int)arg2 + 4);
    for (local_10e = 0; local_10e < local_1Ck; local_10e++, local_4i += 2) {
        *(Block8 *)((char *)arg0 + 108) = *(Block8 *)((char *)arg1 + local_4i->f00);
        *(Block8 *)((char *)arg0 + 116) = *(Block8 *)((char *)arg1 + local_4i->f02);
        *(Block8 *)((char *)arg0 + 124) = *(Block8 *)((char *)arg1 + local_4i->f04);
        local_8g = arg0->f6C + arg0->f74 + arg0->f7C;
        local_8g /= 3;
        local_Cg = arg0->f70 + arg0->f78 + arg0->f80;
        local_Cg /= 3;
        local_8g += 0x888;
        local_Cg += 0xe70;
        local_8g /= 512;
        local_Cg /= 512;
        if (*(int *)((char *)D_00A2AFC8 + local_Cg * 36 + local_8g * 4) != 1) {
            D_00A2B1C8[D_00A2B1C0].f00 = *(int *)((char *)D_00A2AFC8 + local_Cg * 36 + local_8g * 4);
        }
        *(int *)((char *)D_00A2AFC8 + local_Cg * 36 + local_8g * 4) = D_00A2B1C0 * 12 + (int)&D_00A2B1C8[0].f00;
        D_00A2B1C8[D_00A2B1C0].f04 = (int)local_4i;
        D_00A2B1C8[D_00A2B1C0].f08 = 0;
        D_00A2B1C0++;
    }
    return local_4i;
}

/* @draft 0x0045CC62 ff7 func_0045CC62 */
S_0045CC62_m4 *func_0045CC62(S_0045CC62_8 *arg0, int arg1, int *arg2)
{
    int local_1Ck;
    int unused_18a[2];
    int local_10e;
    int local_Cg;
    int local_8g;
    S_0045CC62_m4 *local_4i;

    local_1Ck = *arg2 & 0xffff;
    local_4i = (S_0045CC62_m4 *)((int)arg2 + 4);
    for (local_10e = 0; local_10e < local_1Ck; local_10e++, *(int *)&local_4i += 20) {
        *(Block8 *)((char *)arg0 + 108) = *(Block8 *)((char *)arg1 + local_4i->f00);
        *(Block8 *)((char *)arg0 + 116) = *(Block8 *)((char *)arg1 + local_4i->f02);
        *(Block8 *)((char *)arg0 + 124) = *(Block8 *)((char *)arg1 + local_4i->f04);
        *(Block8 *)((char *)arg0 + 132) = *(Block8 *)((char *)arg1 + local_4i->f06);
        local_8g = arg0->f6C + arg0->f74 + arg0->f7C + arg0->f84;
        local_8g /= 4;
        local_Cg = arg0->f70 + arg0->f78 + arg0->f80 + arg0->f88;
        local_Cg /= 4;
        local_8g += 0x888;
        local_Cg += 0xe70;
        local_8g /= 512;
        local_Cg /= 512;
        if (*(int *)((char *)D_00A2AFC8 + local_Cg * 36 + local_8g * 4) != 1) {
            D_00A2B1C8[D_00A2B1C0].f00 = *(int *)((char *)D_00A2AFC8 + local_Cg * 36 + local_8g * 4);
        }
        *(int *)((char *)D_00A2AFC8 + local_Cg * 36 + local_8g * 4) = D_00A2B1C0 * 12 + (int)&D_00A2B1C8[0].f00;
        D_00A2B1C8[D_00A2B1C0].f04 = (int)local_4i;
        D_00A2B1C8[D_00A2B1C0].f08 = 1;
        D_00A2B1C0++;
    }
    return local_4i;
}

/* @draft 0x0045CE5A ff7 func_0045CE5A */
void func_0045CE5A(int arg0, int arg1, int arg2)
{
    S_0045CE5A_m4 *local_4i;

    local_4i = (S_0045CE5A_m4 *)(func_005BED02((int)func_0045CE9A) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x0045CE9A ff7 func_0045CE9A */
void func_0045CE9A(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_0045CE9A_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_0045CE9A_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_0045CE9A_mC *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00A326A8 & 0x80) {
        local_Ci->f00 = 0xffff;
    } else {
        local_18e = (P_009E5084 *)func_00660AC0(0);
        local_20f = (S_0045CE9A_m20 *)((int)local_18e + 8);
        local_8h = (P_00A21A58 *)((int)local_20f + 8);
        if (!D_00DB2454) {
            if (!local_Ci->f02) {
                D_00A3262A = 0;
                D_00A2E77A = 0;
                D_00A32634 = 0xffff;
                D_00A2E784 = 0xffff;
                local_Ci->f02 = 1;
            }
            while (!D_00A3262A || !D_00A2E77A) {
                local_12C = *local_Ci->f0C;
                local_Ci->f0C++;
                if (local_12C & 0x40) {
                    D_00A325A0 = (P_00A325A0 *)&D_00A32628;
                    D_00A32600 = (P_00A32600 *)&D_00A2E778;
                } else {
                    D_00A325A0 = (P_00A325A0 *)&D_00A2E778;
                    D_00A32600 = (P_00A32600 *)&D_00A32628;
                }
                D_00A325A0->f00 = local_12C & ~0xc0;
                switch ((u32)D_00A325A0->f00) {
                case 0:
                    D_00A325A0->f02 = func_0045DDFE((int *)((int)local_Ci + 12));
                    break;
                case 1:
                    D_00A325A0->f10 = *local_Ci->f0C;
                    local_Ci->f0C++;
                    D_00A325A0->f12 = *local_Ci->f0C;
                    local_Ci->f0C++;
                    D_00A325A0->f14 = *local_Ci->f0C;
                    local_Ci->f0C++;
                    break;
                case 2:
                    D_00A325A0->f02 = func_0045DDFE((int *)((int)local_Ci + 12));
                    D_00A325A0->f20 = (*local_Ci->f0C - D_00A325A0->f10) / D_00A325A0->f02;
                    local_Ci->f0C++;
                    D_00A325A0->f22 = (*local_Ci->f0C - D_00A325A0->f12) / D_00A325A0->f02;
                    local_Ci->f0C++;
                    D_00A325A0->f24 = (*local_Ci->f0C - D_00A325A0->f14) / D_00A325A0->f02;
                    local_Ci->f0C++;
                    break;
                case 3:
                    local_18e->f00 = D_00A32600->f10 - D_00A325A0->f10;
                    local_18e->f02 = D_00A32600->f12 - D_00A325A0->f12;
                    local_18e->f04 = D_00A32600->f14 - D_00A325A0->f14;
                    D_00A325A0->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                    *(Block8 *)((char *)D_00A325A0 + 24) = *(Block8 *)((char *)D_00A325A0 + 16);
                    D_00A325A0->f02 = func_0045DDFE((int *)((int)local_Ci + 12));
                    local_18e->f00 = *local_Ci->f0C;
                    local_Ci->f0C++;
                    local_18e->f02 = *local_Ci->f0C;
                    local_Ci->f0C++;
                    local_18e->f04 = *local_Ci->f0C;
                    local_Ci->f0C++;
                    D_00A325A0->f20 = (local_18e->f00 - D_00A325A0->f10) / D_00A325A0->f02;
                    D_00A325A0->f22 = (local_18e->f02 - D_00A325A0->f12) / D_00A325A0->f02;
                    D_00A325A0->f24 = (local_18e->f04 - D_00A325A0->f14) / D_00A325A0->f02;
                    switch (D_00A32600->f00) {
                    case 2:
                        local_20f->f00 = D_00A32600->f10 + D_00A32600->f20 * D_00A325A0->f02;
                        local_20f->f02 = D_00A32600->f12 + D_00A32600->f22 * D_00A325A0->f02;
                        local_20f->f04 = D_00A32600->f14 + D_00A32600->f24 * D_00A325A0->f02;
                        break;
                    default:
                        local_20f->f00 = D_00A32600->f10;
                        local_20f->f02 = D_00A32600->f12;
                        local_20f->f04 = D_00A32600->f14;
                    }
                    local_18e->f00 -= local_20f->f00;
                    local_18e->f02 -= local_20f->f02;
                    local_18e->f04 -= local_20f->f04;
                    D_00A325A0->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00A325A0->f04) / D_00A325A0->f02;
                    break;
                case 4:
                    D_00A325A0->f02 = func_0045DDFE((int *)((int)local_Ci + 12));
                    local_18e->f00 = *local_Ci->f0C - D_00A325A0->f10;
                    local_Ci->f0C++;
                    local_18e->f02 = *local_Ci->f0C - D_00A325A0->f12;
                    local_Ci->f0C++;
                    local_18e->f04 = *local_Ci->f0C - D_00A325A0->f14;
                    local_Ci->f0C++;
                    D_00A325A0->f18 = (local_18e->f00 - D_00A325A0->f20 * D_00A325A0->f02) * 2 / (D_00A325A0->f02 * D_00A325A0->f02);
                    D_00A325A0->f1A = (local_18e->f02 - D_00A325A0->f22 * D_00A325A0->f02) * 2 / (D_00A325A0->f02 * D_00A325A0->f02);
                    D_00A325A0->f1C = (local_18e->f04 - D_00A325A0->f24 * D_00A325A0->f02) * 2 / (D_00A325A0->f02 * D_00A325A0->f02);
                    break;
                case 5:
                    D_00A325A0->f02 = func_0045DDFE((int *)((int)local_Ci + 12));
                    D_00A325A0->f28 = *local_Ci->f0C;
                    local_Ci->f0C++;
                    D_00A325A0->f04 = 0;
                    D_00A325A0->f08 = 0x1000 / D_00A325A0->f02;
                    D_00A325A0->f18 = D_00A325A0->f10;
                    D_00A325A0->f1A = D_00A325A0->f12;
                    D_00A325A0->f1C = D_00A325A0->f14;
                    D_00A325A0->f20 = *local_Ci->f0C - D_00A325A0->f10;
                    local_Ci->f0C++;
                    D_00A325A0->f22 = *local_Ci->f0C - D_00A325A0->f12;
                    local_Ci->f0C++;
                    D_00A325A0->f24 = *local_Ci->f0C - D_00A325A0->f14;
                    local_Ci->f0C++;
                    break;
                case 6:
                    if (!(D_00A325A0->f0C = *local_Ci->f0C++)) {
                        D_00A325A0->f0C = local_Ci->f14;
                    }
                    D_00A325A0->f0E = *local_Ci->f0C;
                    local_Ci->f0C++;
                    break;
                case 7:
                    D_00A325A0->f0C = 0xffff;
                    break;
                case 9:
                    D_00A325A0->f02 = func_0045DDFE((int *)((int)local_Ci + 12));
                    break;
                case 8:
                    D_00BF762C = *local_Ci->f0C;
                    local_Ci->f0C++;
                    break;
                default:
                    local_Ci->f00 = 0xffff;
                    return;
                }
            }
            D_00A325A0 = (P_00A325A0 *)&D_00A32628;
            D_00A32600 = (P_00A32600 *)&D_00A2E778;
            for (local_14c = 0; local_14c < 2; local_14c++) {
                switch ((u32)D_00A325A0->f00) {
                case 0:
                    break;
                case 4:
                    D_00A325A0->f20 += D_00A325A0->f18;
                    D_00A325A0->f22 += D_00A325A0->f1A;
                    D_00A325A0->f24 += D_00A325A0->f1C;
                case 2:
                    D_00A325A0->f10 += D_00A325A0->f20;
                    D_00A325A0->f12 += D_00A325A0->f22;
                    D_00A325A0->f14 += D_00A325A0->f24;
                    break;
                case 3:
                    D_00A325A0->f18 += D_00A325A0->f20;
                    D_00A325A0->f1A += D_00A325A0->f22;
                    D_00A325A0->f1C += D_00A325A0->f24;
                    D_00A325A0->f04 += D_00A325A0->f08;
                    local_8h->f00 = D_00A32600->f10 - D_00A325A0->f18;
                    local_8h->f04 = D_00A32600->f12 - D_00A325A0->f1A;
                    local_8h->f08 = D_00A32600->f14 - D_00A325A0->f1C;
                    func_00663433(local_8h, local_18e);
                    D_00A325A0->f10 = D_00A32600->f10 - (local_18e->f00 * D_00A325A0->f04 >> 12);
                    D_00A325A0->f12 = D_00A32600->f12 - (local_18e->f02 * D_00A325A0->f04 >> 12);
                    D_00A325A0->f14 = D_00A32600->f14 - (local_18e->f04 * D_00A325A0->f04 >> 12);
                    break;
                case 5:
                    D_00A325A0->f04 += D_00A325A0->f08;
                    local_4i = D_00A325A0->f04;
                    local_4i = func_0045DE38(local_4i, D_00A325A0->f28);
                    D_00A325A0->f10 = D_00A325A0->f18 + (D_00A325A0->f20 * local_4i >> 12);
                    D_00A325A0->f12 = D_00A325A0->f1A + (D_00A325A0->f22 * local_4i >> 12);
                    D_00A325A0->f14 = D_00A325A0->f1C + (D_00A325A0->f24 * local_4i >> 12);
                }
                D_00A325A0->f02--;
                D_00A325A0 = (P_00A325A0 *)&D_00A2E778;
                D_00A32600 = (P_00A32600 *)&D_00A32628;
            }
        }
        if (local_Ci->f10) {
            if (D_00A32628 != 9) {
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
                if (D_00A32634 == -1) {
                    func_0066298C((P_009E5084 *)&D_00A32638, local_8h, (int *)(int)&local_10a);
                    D_00BE3808 = local_8h->f00;
                    D_00BE380A = local_8h->f04;
                    D_00BE380C = local_8h->f08;
                } else {
                    func_0066189E((P_009E5084 *)&D_00A32638, local_8h);
                    if (D_00A32636 != -1) {
                        func_005D2D70(D_00A32634, D_00A32636, (P_00BADF18 *)local_18e);
                    } else {
                        local_18e->f00 = D_00BD2828[D_00A32634].f166;
                        local_18e->f02 = D_00BD2828[D_00A32634].f168;
                        local_18e->f04 = D_00BD2828[D_00A32634].f16A;
                    }
                    D_00BE3808 = local_8h->f00 + local_18e->f00;
                    D_00BE380A = local_8h->f04 + local_18e->f02;
                    D_00BE380C = local_8h->f08 + local_18e->f04;
                    func_00663133(local_Ci->f10);
                    func_006631C7((S_00660E0B_8 *)local_Ci->f10);
                }
            }
            if (D_00A2E778 != 9) {
                if (D_00A2E784 == -1) {
                    func_0066298C((P_009E5084 *)&D_00A2E788, local_8h, (int *)(int)&local_10a);
                    D_00BEC850 = local_8h->f00;
                    D_00BEC852 = local_8h->f04;
                    D_00BEC854 = local_8h->f08;
                } else {
                    func_0066189E((P_009E5084 *)&D_00A2E788, local_8h);
                    if (D_00A2E786 != -1) {
                        func_005D2D70(D_00A2E784, D_00A2E786, (P_00BADF18 *)local_18e);
                    } else {
                        local_18e->f00 = D_00BD2828[D_00A2E784].f166;
                        local_18e->f02 = D_00BD2828[D_00A2E784].f168;
                        local_18e->f04 = D_00BD2828[D_00A2E784].f16A;
                    }
                    D_00BEC850 = local_8h->f00 + local_18e->f00;
                    D_00BEC852 = local_8h->f04 + local_18e->f02;
                    D_00BEC854 = local_8h->f08 + local_18e->f04;
                }
            }
        } else {
            if (D_00A32628 != 9) {
                *(int *)&D_00BE3808 = D_00A32638;
                *(int *)&D_00BE380C = D_00A3263C;
            }
            if (D_00A2E778 != 9) {
                *(int *)&D_00BEC850 = D_00A2E788;
                *(int *)&D_00BEC854 = D_00A2E78C;
            }
        }
    }
}

/* @draft 0x0045DDFE ff7 func_0045DDFE */
s16 func_0045DDFE(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00A2E29E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x0045DE38 ff7 func_0045DE38 */
int func_0045DE38(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg0;
    if (arg1 > 0) {
        local_8 = arg1 >> 8;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        local_8 = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    } else {
        return arg0;
    }
    local_8 = (arg1 & 0xff) + 1;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x0045DF24 ff7 func_0045DF24 */
void func_0045DF24(void)
{
    int unused_Cj;
    int local_8;
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        D_00A31880[local_4i].f08 = 0;
        D_00A31880[local_4i].f04 = 0;
        D_00A31880[local_4i].f00 = 0;
        for (local_8 = 0; local_8 < 8; local_8++) {
            *(int *)((char *)D_00A31880 + local_4i * 44 + local_8 * 4 + 12) = 0;
        }
    }
}

/* @draft 0x0045DFA6 ff7 func_0045DFA6 */
void func_0045DFA6(void)
{
    int unused_Ch[2];
    int local_4i;

    D_00A2E2B4 = 0;
    for (local_4i = 0; local_4i < 8; local_4i++) {
        D_00A2E2B8[local_4i].f00 = 0;
    }
}

/* @draft 0x0045DFE7 ff7 func_0045DFE7 */
void func_0045DFE7(S_0045DFE7_8 *arg0)
{
    S_00428FFC_mC *local_4Cm;
    S_004A9F41_m10 *local_48g;
    int local_44h[4];
    int local_34f[2];
    int local_2Cj[2];
    int local_24d;
    int local_20e;
    s16 local_1Cf[2];
    s16 local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    int local_4i;

    local_20e = 23;
    local_24d = 28;
    local_4i = 5;
    if (D_00A32594) {
        local_1Cf[0] = 0x400;
        local_1Cf[1] = 0x800;
        local_18p = 0;
        *(int *)((char *)local_34f + 2) = D_00A3261A / local_20e;
        *(int *)((char *)local_34f + 6) = -(D_00A32622 / local_24d) - local_4i;
    } else {
        local_1Cf[0] = 0x400;
        local_1Cf[1] = 0;
        local_18p = 0;
        *(int *)((char *)local_34f + 2) = -(D_00A3261A / local_20e);
        *(int *)((char *)local_34f + 6) = D_00A32622 / local_24d - local_4i;
    }
    *(int *)((char *)local_2Cj + 2) = 512;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cf, (S_00663133_8 *)(int)local_44h);
    local_14a = 0x1000 / local_20e;
    local_Cj = 0x1000 / local_24d;
    local_10n = 1;
    func_00662E50((S_005D2B8F_C *)(int)local_44h, (P_00A97BB4 *)(int)&local_14a);
    func_00663133((S_00663133_8 *)(int)local_44h);
    func_006631C7((S_00660E0B_8 *)(int)local_44h);
    if (D_0099F688 && *(int *)D_0099F688) {
        local_4Cm = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_48g = func_0042989E();
        if (local_48g) {
            local_48g->f00 = 1;
            local_48g->f04 = func_005E37AE(1, local_4Cm);
            func_006612A9((S_00663133_8 *)(int)local_44h, (S_006612A9_C *)((int)local_48g + 136));
            local_48g->fC8 = 0;
            local_48g->fCC = 12;
            local_48g->fD0 = 1;
            local_48g->fD0 = 4;
            local_48g->fDC = arg0->f00;
            local_48g->fE0 = arg0->f02;
            local_48g->fE4 = arg0->f04;
            local_48g->fE8 = arg0->f06;
            local_48g->f10C = 1;
            local_48g->f110 = 1;
            D_007E23A8 = local_48g->f114;
        }
        local_48g = func_0042989E();
        if (local_48g) {
            local_48g->f00 = 1;
            local_48g->f04 = func_005E37AE(1, local_4Cm);
            func_006612A9((S_00663133_8 *)(int)local_44h, (S_006612A9_C *)((int)local_48g + 136));
            local_48g->fC8 = 0;
            local_48g->fCC = 4;
            local_48g->fD0 = 1;
            local_48g->fD0 = 4;
            local_48g->fDC = arg0->f00;
            local_48g->fE0 = arg0->f02;
            local_48g->fE4 = arg0->f04;
            local_48g->fE8 = arg0->f06;
            local_48g->f10C = 1;
            local_48g->f110 = 1;
            D_007E23AC = local_48g->f114;
        }
    }
}

/* @draft 0x0045E2B3 ff7 func_0045E2B3 */
void func_0045E2B3(S_0045E2B3_8 *arg0, S_0045E2B3_C *arg1, S_0045E2B3_10 *arg2)
{
    int local_4i;

    for (local_4i = 0; local_4i < 309; local_4i++) {
        arg2[local_4i].f00 = arg1[local_4i].f00 - arg0[local_4i].f00;
        arg2[local_4i].f02 = arg1[local_4i].f02 - arg0[local_4i].f02;
        arg2[local_4i].f04 = arg1[local_4i].f04 - arg0[local_4i].f04;
    }
}

/* @draft 0x0045E33E ff7 func_0045E33E */
void func_0045E33E(void)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    S_0045E33E_m10 *local_10a;
    S_0045E33E_mC *local_Cj;
    int local_8h;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        if (0) {
            local_24g = D_00A326C0 % 512;
            D_00A326C0++;
            local_28i = 0;
            local_14p = 256;
            local_30k = 256;
            local_1Ch = 0;
            local_20d = 0;
            local_2Ck = 0;
            local_18c = -1;
            if (func_00429924(D_007E23A8)) {
                func_00669D29(local_24g, local_28i, local_14p, local_30k, local_1Ch, local_20d, local_2Ck, 0x3f800000, local_18c, 0, func_00429924(D_007E23A8));
            }
        }
        local_10a = (S_0045E33E_m10 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
        switch (local_10a->f14) {
        case 0:
            if (local_10a->f02 < 15) {
                break;
            }
            local_10a->f14 = 1;
        case 1:
            local_Cj = (S_0045E33E_mC *)(func_005BED02((int)func_0045E70C) * 32 + (int)&D_00BEDA50[0].f00);
            *(Block8 *)((char *)local_Cj + 4) = *(Block8 *)((char *)local_10a + 4);
            local_Cj->f16 = 0;
            local_Cj->f14 = 0;
            local_10a->f14 = 2;
        }
        if (D_00A326A8 & 0x10000000) {
            D_00A326A8 &= ~0x10000000;
            local_10a->f16 = local_10a->f02;
        }
        if (local_10a->f02 < 16) {
            local_4i = 0;
        } else if (local_10a->f02 >= 16 && local_10a->f02 < 32) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = (local_10a->f02 - 16) * 128;
        } else if (local_10a->f02 >= local_10a->f16) {
            local_4i = 0x800 - (local_10a->f02 - local_10a->f16) * 256;
        } else {
            local_4i = 0x800;
        }
        if (local_10a->f02 == 41) {
            for (local_8h = 0; local_8h < 10; local_8h++) {
                if (D_00A31BE0 & 1 << local_8h) {
                    func_005C00C8(local_8h);
                }
            }
        }
        if (local_10a->f02 == 97 && !(D_00A326A8 & 0x20000000)) {
            for (local_8h = 0; local_8h < 10; local_8h++) {
                if (D_00A31BE0 & 1 << local_8h) {
                    func_005C00C8(local_8h);
                }
            }
        }
        if (local_10a->f02 >= local_10a->f16 + 8) {
            if (!(D_00A326A8 & 0x20000000)) {
                for (local_8h = 0; local_8h < 10; local_8h++) {
                    D_00BD2828[local_8h].f168 = D_00A3265A[local_8h].f00;
                    if (!(D_00A326B0[local_8h] & 0x10)) {
                        D_00BD2828[local_8h].f25 &= 0xef;
                    }
                }
            }
            local_4i = 0;
            local_10a->f00 = 0xffff;
            D_00A326A8 |= ~0x7fffff3f;
            D_00BEC99C = 0;
            if (D_007E23A8 >= 0) {
                func_00429868(D_007E23A8);
                D_007E23A8 = -1;
            }
            if (D_007E23AC >= 0) {
                func_00429868(D_007E23AC);
                D_007E23AC = -1;
            }
        }
        D_00BF757C = local_4i;
        local_10a->f02++;
    }
}

/* @draft 0x0045E70C ff7 func_0045E70C */
void func_0045E70C(void)
{
    int local_5Cm[8];
    S_0045E70C_m3C *local_3Ck;
    S_0045E70C_m38 *local_38h;
    int local_34f;
    int unused_30a;
    int local_2Cg;
    S_00460F36_8 *local_28e;
    int unused_24n;
    int local_20c;
    int unused_1Co[2];
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Ck = (S_0045E70C_m3C *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_28e = (S_00460F36_8 *)func_00660AC0(0);
    switch (local_3Ck->f14) {
    case 0:
        local_14a = local_3Ck->f16 * 219;
        local_34f = (local_3Ck->f16 + 1) * 219;
        local_2Cg = local_3Ck->f16 * 256;
        if (D_00DB2454) {
            break;
        }
        if (!local_3Ck->f16) {
            func_005BFF63(32, func_005C00A2(D_00A31BE0), 332);
        }
        if (local_3Ck->f16 < 16) {
            break;
        }
        local_3Ck->f14 = 1;
        local_3Ck->f16 = 0;
    case 1:
        local_34f = 0xdb6;
        local_14a = local_34f;
        local_2Cg = 0x1000;
        if (D_00DB2454) {
            break;
        }
        if (local_3Ck->f16 == 4) {
            local_38h = (S_0045E70C_m38 *)(func_005BEBC0((int)func_0046098D) * 32 + (int)&D_00BECDC8[0].f00);
            local_38h->f0C = 0;
            local_38h->f0E = 0xe49;
            func_005BFF63(32, func_005C00A2(D_00A31BE0), 393);
        }
        if (local_3Ck->f16 == 21) {
            D_00A326A8 |= 0x40000040;
            local_3Ck->f16++;
        }
        if (local_3Ck->f16 < 32) {
            break;
        }
        if (D_00A326A8 & 0x20000000) {
            local_3Ck->f14 = 4;
        } else {
            local_3Ck->f14 = 2;
        }
        local_3Ck->f16 = 0;
        break;
    case 2:
        local_34f = 0xdb6;
        local_14a = local_34f;
        local_2Cg = 0x1000;
        if (D_00DB2454) {
            break;
        }
        if (local_3Ck->f16 == 1) {
            func_005BFF63(32, func_005C00A2(D_00A31BE0), 331);
        }
        local_20c = local_3Ck->f16 * 256;
        func_00460CFA((int)D_007DF60C);
        func_0045ED5F((S_0045ED5F_8 *)D_007D96C4, (S_0045ED5F_C *)D_00A31BE8, 309, local_20c);
        if (local_3Ck->f16 < 16) {
            break;
        }
        local_3Ck->f14 = 3;
        local_3Ck->f16 = 0;
    case 3:
        local_34f = 0xdb6;
        local_14a = local_34f;
        local_2Cg = 0x1000;
        if (D_00DB2454) {
            break;
        }
        if (!local_3Ck->f16) {
            func_005BFF63(32, func_005C00A2(D_00A31BE0), 421);
        }
        if (local_3Ck->f16 == 6) {
            local_38h = (S_0045E70C_m38 *)(func_005BEBC0((int)func_0045FECC) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (local_3Ck->f16 < 70) {
            break;
        }
        local_3Ck->f14 = 4;
        local_3Ck->f16 = 0;
        break;
    case 4:
        local_14a = 0xdb6;
        local_34f = 0xdb6 - (local_3Ck->f16 + 1) * 109;
        if (local_34f < 0) {
            local_34f = 0;
        }
        if (D_00DB2454) {
            break;
        }
        if (local_3Ck->f16 == 1) {
            func_005BFF63(32, func_005C00A2(D_00A31BE0), 338);
        }
        if (local_3Ck->f16 <= 32) {
            break;
        }
        local_3Ck->f14 = 5;
        local_3Ck->f16 = 0;
        break;
    case 5:
        local_2Cg = 0;
        local_34f = local_2Cg;
        local_14a = local_34f;
        if (D_00DB2454) {
            break;
        }
        if (local_3Ck->f16 < 2) {
            break;
        }
        local_3Ck->f14 = 6;
        local_3Ck->f16 = 0;
    case 6:
        local_2Cg = 0;
        local_34f = local_2Cg;
        local_14a = local_34f;
        local_3Ck->f00 = 0xffff;
        D_00A326A8 |= 0x10000000;
    }
    *(Block30 *)local_5Cm = *(Block30 *)D_00A32608;
    local_8h = 0x1000;
    local_10n = local_8h;
    local_Cj = local_14a;
    func_00662E50((S_005D2B8F_C *)(int)local_5Cm, (P_00A97BB4 *)(int)&local_10n);
    local_28e->f00 = (int *)D_007D96C0;
    local_28e->f04 = D_00BD27D8 + 112;
    local_28e->f08 = 12;
    local_28e->f0C = D_00C10118;
    if (local_3Ck->f14 < 4) {
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cm, (S_00660E0B_8 *)(int)local_5Cm);
        func_00663133((S_00663133_8 *)(int)local_5Cm);
        func_006631C7((S_00660E0B_8 *)(int)local_5Cm);
        func_00666D40();
        local_28e->f10 = 2;
        local_28e->f28 = -0x7f7f7f80;
        func_00666D6A(9, 4, func_00429924(D_007E23AC));
        func_00666D6A(9, 1, func_00429924(D_007E23AC));
        func_00666D6A(11, 4, func_00429924(D_007E23A8));
        func_00666D6A(11, 1, func_00429924(D_007E23A8));
        D_00C10118 = func_0045EE08(local_28e, local_2Cg);
    } else {
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cm, (S_00660E0B_8 *)((int)local_28e + 48));
        func_00662E1F(0, 0, 0);
        func_00666D6A(9, 4, func_00429924(D_007E23AC));
        func_00666D6A(9, 1, func_00429924(D_007E23AC));
        func_00666D6A(11, 4, func_00429924(D_007E23A8));
        func_00666D6A(11, 1, func_00429924(D_007E23A8));
        D_00C10118 = func_0045F3A1(local_28e, local_3Ck->f16 + 4);
    }
    func_00460D44(local_28e, local_34f);
    if (D_00DB2454) {
    } else {
        local_3Ck->f02++;
        local_3Ck->f16++;
    }
}

/* @draft 0x0045ED5F ff7 func_0045ED5F */
void func_0045ED5F(S_0045ED5F_8 *arg0, S_0045ED5F_C *arg1, int arg2, int arg3)
{
    int local_4i;

    for (local_4i = 0; local_4i < arg2; local_4i++) {
        arg0[local_4i].f00 += arg1[local_4i].f00 * arg3 >> 12;
        arg0[local_4i].f02 += arg1[local_4i].f02 * arg3 >> 12;
        arg0[local_4i].f04 += arg1[local_4i].f04 * arg3 >> 12;
    }
}

/* @draft 0x0045EE08 ff7 func_0045EE08 */
S_0044246C_m50 *func_0045EE08(S_00460F36_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f14 = *local_4i & ~0xffff;
    local_4i = func_0045EE76(arg0, local_8a, local_4i, arg1);
    local_4i = func_0045F0D7(arg0, local_8a, local_4i, arg1);
    return arg0->f0C;
}

/* @draft 0x0045EE76 ff7 func_0045EE76 */
int *func_0045EE76(S_00460F36_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20k;
    int unused_1Cf;
    int local_18g;
    int local_14e;
    S_0045EE76_m10 *local_10c;
    S_0045EE76_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20k = *arg2 & 0xffff;
    local_18g = arg0->f10;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_0045EE76_mC *)((int)arg2 + 4);
    local_10c = (S_0045EE76_m10 *)func_00666D07();
    for (local_14e = 0; local_14e < local_20k; local_14e++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 108) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 116) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 124) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 108), (P_00A488B4 *)((int)arg0 + 116), (P_00A488B4 *)((int)arg0 + 124));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x7000000;
        *(int *)((char *)local_10c + 20) = local_Ch->f0C | arg0->f14;
        *(int *)((char *)local_10c + 12) = local_Ch->f08;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            continue;
        }
        *(s16 *)((char *)local_10c + 28) = local_Ch->f0E;
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18 > 0 || local_18g & 1) {
            func_0066752E((int *)((int)arg0 + 32));
            local_4i = local_Ch->f06 & 0xff;
            if (local_18g & 2) {
                func_00662E1F(local_4i, local_4i, local_4i);
            } else {
                arg0->f28 = local_4i << 16 | local_4i * 256 | local_4i;
            }
            func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 40), arg3, (P_00A76A28 *)((int)local_10c + 4));
            local_10c->f07 = 36;
            if (D_0099E20C != 2) {
                local_10c->f0C >>= 1;
                local_10c->f0D >>= 1;
                local_10c->f14 >>= 1;
                local_10c->f15 >>= 1;
                local_10c->f1C >>= 1;
                local_10c->f1D >>= 1;
            }
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f0C = (S_0044246C_m50 *)local_10c;
    return (int *)local_Ch;
}

/* @draft 0x0045F0D7 ff7 func_0045F0D7 */
int *func_0045F0D7(S_00460F36_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20k;
    int unused_1Cf;
    int local_18g;
    int local_14e;
    S_0045F0D7_m10 *local_10c;
    S_0045F0D7_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20k = *arg2;
    local_18g = arg0->f10;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_0045F0D7_mC *)((int)arg2 + 4);
    local_10c = (S_0045F0D7_m10 *)func_00666D07();
    for (local_14e = 0; local_14e < local_20k; local_14e++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 108) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 116) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 124) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        *(Block8 *)((char *)arg0 + 132) = *(Block8 *)((char *)arg1 + local_Ch->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 108), (P_00A488B4 *)((int)arg0 + 116), (P_00A488B4 *)((int)arg0 + 124));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x9000000;
        *(int *)((char *)local_10c + 20) = local_Ch->f0C | arg0->f14;
        *(int *)((char *)local_10c + 12) = local_Ch->f08;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            continue;
        }
        *(s16 *)((char *)local_10c + 28) = local_Ch->f0E;
        *(s16 *)((char *)local_10c + 36) = local_Ch->f10;
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18 > 0 || local_18g & 1) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 132));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 32));
            if (arg0->f20 > 0) {
                local_4i = local_Ch->f12 & 0xff;
                if (local_18g & 2) {
                    func_00662E1F(local_4i, local_4i, local_4i);
                } else {
                    arg0->f28 = local_4i << 16 | local_4i * 256 | local_4i;
                }
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 40), arg3, (P_00A76A28 *)((int)local_10c + 4));
                local_10c->f07 = 44;
                if (D_0099E20C != 2) {
                    local_10c->f0C >>= 1;
                    local_10c->f0D >>= 1;
                    local_10c->f14 >>= 1;
                    local_10c->f15 >>= 1;
                    local_10c->f1C >>= 1;
                    local_10c->f1D >>= 1;
                    local_10c->f24 >>= 1;
                    local_10c->f25 >>= 1;
                }
                func_00669EEE((S_00669EEE_m64 *)local_10c);
            }
        }
    }
    arg0->f0C = (S_0044246C_m50 *)local_10c;
    return (int *)local_Ch;
}

/* @draft 0x0045F3A1 ff7 func_0045F3A1 */
S_0044246C_m50 *func_0045F3A1(S_00460F36_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f14 = *local_4i & ~0xffff;
    arg0->f2C = 0;
    local_4i = func_0045F419(arg0, local_8a, local_4i, arg1);
    local_4i = func_0045F917(arg0, local_8a, local_4i, arg1);
    return arg0->f0C;
}

/* @draft 0x0045F419 ff7 func_0045F419 */
int *func_0045F419(S_00460F36_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_0045F419_m14 *local_14b;
    int local_10;
    S_0045F419_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_24k = *arg2 & 0xffff;
    local_1Cj = arg0->f2C;
    local_8h = 14 - arg0->f08;
    local_Ci = (S_0045F419_mC *)((int)arg2 + 4);
    local_14b = (S_0045F419_m14 *)func_00666D07();
    for (local_18e = 0; local_18e < local_24k; local_18e++, local_1Cj++, local_Ci++) {
        if (D_00A2E7A8[local_1Cj].f0E >= 12) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 140) = *(Block8 *)((char *)D_00A2E7A8 + local_1Cj * 24);
        *(Block8 *)((char *)arg0 + 108) = *(Block8 *)((char *)arg1 + local_Ci->f00);
        arg0->f6C -= arg0->f8C;
        arg0->f6E -= arg0->f8E;
        arg0->f70 -= arg0->f90;
        *(Block8 *)((char *)arg0 + 116) = *(Block8 *)((char *)arg1 + local_Ci->f02);
        arg0->f74 -= arg0->f8C;
        arg0->f76 -= arg0->f8E;
        arg0->f78 -= arg0->f90;
        *(Block8 *)((char *)arg0 + 124) = *(Block8 *)((char *)arg1 + local_Ci->f04);
        arg0->f7C -= arg0->f8C;
        arg0->f7E -= arg0->f8E;
        arg0->f80 -= arg0->f90;
        arg0->f60 = arg0->f8C;
        arg0->f64 = arg0->f8E + D_00A2E7A8[local_1Cj].f12;
        arg0->f68 = arg0->f90;
        if (D_00A2E7A8[local_1Cj].f06 < arg3 && !D_00DB2454) {
            D_00A2E7A8[local_1Cj].f08 += D_00A2E7A8[local_1Cj].f10;
            D_00A2E7A8[local_1Cj].f0C += D_00A2E7A8[local_1Cj].f14;
            D_00A2E7A8[local_1Cj].f12 += D_00A2E7A8[local_1Cj].f16;
            D_00A2E7A8[local_1Cj].f0E++;
        }
        func_0066239E((P_00B3F1F0 *)(local_1Cj * 24 + (int)&D_00A2E7A8[0].f08), (S_00663133_8 *)((int)arg0 + 78));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 48), (char *)((int)arg0 + 78), (S_00660E0B_8 *)((int)arg0 + 78));
        func_00663133((S_00663133_8 *)((int)arg0 + 78));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 78));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 108), (P_00A488B4 *)((int)arg0 + 116), (P_00A488B4 *)((int)arg0 + 124));
        func_006674CD();
        local_14b->f00 = local_14b->f00 & 0xffffff | 0x7000000;
        *(int *)((char *)local_14b + 20) = local_Ci->f0C | arg0->f14;
        *(int *)((char *)local_14b + 12) = local_Ci->f08;
        if (D_00A2E7A8[local_1Cj].f0E <= 4) {
            local_20i = 0;
            local_10 = 36;
        } else {
            local_20i = (D_00A2E7A8[local_1Cj].f0E - 4) * 512;
            local_10 = 38;
        }
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            D_00A2E7A8[local_1Cj].f0E = 12;
            continue;
        }
        *(s16 *)((char *)local_14b + 28) = local_Ci->f0E;
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18) {
            func_0066752E((int *)((int)arg0 + 32));
            local_4i = local_Ci->f06 & 0xff;
            arg0->f28 = local_4i << 16 | local_4i * 256 | local_4i;
            func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 40), local_20i, (P_00A76A28 *)((int)local_14b + 4));
            local_14b->f07 = local_10;
            if (D_0099E20C != 2) {
                local_14b->f0C >>= 1;
                local_14b->f0D >>= 1;
                local_14b->f14 >>= 1;
                local_14b->f15 >>= 1;
                local_14b->f1C >>= 1;
                local_14b->f1D >>= 1;
            }
            func_00669EEE((S_00669EEE_m64 *)local_14b);
        }
    }
    arg0->f2C = local_1Cj;
    arg0->f0C = (S_0044246C_m50 *)local_14b;
    return (int *)local_Ci;
}

/* @draft 0x0045F917 ff7 func_0045F917 */
int *func_0045F917(S_00460F36_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_0045F917_m14 *local_14b;
    int local_10;
    S_0045F917_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_24k = *arg2;
    local_1Cj = arg0->f2C;
    local_8h = 14 - arg0->f08;
    local_Ci = (S_0045F917_mC *)((int)arg2 + 4);
    local_14b = (S_0045F917_m14 *)func_00666D07();
    for (local_18e = 0; local_18e < local_24k; local_18e++, local_1Cj++, local_Ci++) {
        if (D_00A2E7A8[local_1Cj].f0E >= 12) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 140) = *(Block8 *)((char *)D_00A2E7A8 + local_1Cj * 24);
        *(Block8 *)((char *)arg0 + 108) = *(Block8 *)((char *)arg1 + local_Ci->f00);
        arg0->f6C -= arg0->f8C;
        arg0->f6E -= arg0->f8E;
        arg0->f70 -= arg0->f90;
        *(Block8 *)((char *)arg0 + 116) = *(Block8 *)((char *)arg1 + local_Ci->f02);
        arg0->f74 -= arg0->f8C;
        arg0->f76 -= arg0->f8E;
        arg0->f78 -= arg0->f90;
        *(Block8 *)((char *)arg0 + 124) = *(Block8 *)((char *)arg1 + local_Ci->f04);
        arg0->f7C -= arg0->f8C;
        arg0->f7E -= arg0->f8E;
        arg0->f80 -= arg0->f90;
        *(Block8 *)((char *)arg0 + 132) = *(Block8 *)((char *)arg1 + local_Ci->f06);
        arg0->f84 -= arg0->f8C;
        arg0->f86 -= arg0->f8E;
        arg0->f88 -= arg0->f90;
        arg0->f60 = arg0->f8C;
        arg0->f64 = arg0->f8E + D_00A2E7A8[local_1Cj].f12;
        arg0->f68 = arg0->f90;
        if (D_00A2E7A8[local_1Cj].f06 < arg3 && !D_00DB2454) {
            D_00A2E7A8[local_1Cj].f08 += D_00A2E7A8[local_1Cj].f10;
            D_00A2E7A8[local_1Cj].f0C += D_00A2E7A8[local_1Cj].f14;
            D_00A2E7A8[local_1Cj].f12 += D_00A2E7A8[local_1Cj].f16;
            D_00A2E7A8[local_1Cj].f0E++;
        }
        func_0066239E((P_00B3F1F0 *)(local_1Cj * 24 + (int)&D_00A2E7A8[0].f08), (S_00663133_8 *)((int)arg0 + 78));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 48), (char *)((int)arg0 + 78), (S_00660E0B_8 *)((int)arg0 + 78));
        func_00663133((S_00663133_8 *)((int)arg0 + 78));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 78));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 108), (P_00A488B4 *)((int)arg0 + 116), (P_00A488B4 *)((int)arg0 + 124));
        func_006674CD();
        local_14b->f00 = local_14b->f00 & 0xffffff | 0x9000000;
        *(int *)((char *)local_14b + 20) = local_Ci->f0C | arg0->f14;
        *(int *)((char *)local_14b + 12) = local_Ci->f08;
        if (D_00A2E7A8[local_1Cj].f0E <= 4) {
            local_20i = 0;
            local_10 = 44;
        } else {
            local_20i = (D_00A2E7A8[local_1Cj].f0E - 4) * 512;
            local_10 = 46;
        }
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            D_00A2E7A8[local_1Cj].f0E = 12;
            continue;
        }
        *(s16 *)((char *)local_14b + 28) = local_Ci->f0E;
        *(s16 *)((char *)local_14b + 36) = local_Ci->f10;
        func_00667540((int *)((int)arg0 + 24));
        if (arg0->f18) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 132));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 32));
            local_4i = local_Ci->f12 & 0xff;
            arg0->f28 = local_4i << 16 | local_4i * 256 | local_4i;
            func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 40), local_20i, (P_00A76A28 *)((int)local_14b + 4));
            local_14b->f07 = local_10;
            if (D_0099E20C != 2) {
                local_14b->f0C >>= 1;
                local_14b->f0D >>= 1;
                local_14b->f14 >>= 1;
                local_14b->f15 >>= 1;
                local_14b->f1C >>= 1;
                local_14b->f1D >>= 1;
                local_14b->f24 >>= 1;
                local_14b->f25 >>= 1;
            }
            func_00669EEE((S_00669EEE_m64 *)local_14b);
        }
    }
    arg0->f2C = local_1Cj;
    arg0->f0C = (S_0044246C_m50 *)local_14b;
    return (int *)local_Ci;
}

/* @draft 0x0045FECC ff7 func_0045FECC */
void func_0045FECC(void)
{
    S_0045FECC_m2C *local_2Ck;
    S_0045FECC_m28 *local_28f;
    int local_24d[5];
    int local_10c;
    int local_Ch;
    s16 local_8g[2];
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_2Ck = (S_0045FECC_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_2Ck->f02 >= 0 && local_2Ck->f02 < 10) {
            local_10c = D_00A2E2B4;
            for (local_Ch = 0; local_Ch < 8; local_Ch++) {
                if (D_007E21D8[local_Ch].f00 != local_2Ck->f02) {
                    continue;
                }
                D_007E21D8[local_Ch].f00 = -1;
                local_28f = (S_0045FECC_m28 *)(func_005BEBC0((int)func_00460273) * 32 + (int)&D_00BECDC8[0].f00);
                local_28f->f0C = 0x1b85;
                local_28f->f0E = local_Ch;
                local_28f->f14 = 0;
                local_28f->f16 = local_10c;
                D_00A2E2B8[local_10c].f00 |= 0x4000000;
                func_006617FF((S_005D2B8F_C *)D_00A32608, (P_009E5084 *)(local_Ch * 56 + (int)D_007E21DC), (P_00BADF18 *)(int)local_8g);
                D_00A2E2B8[local_10c].f04 = local_8g[0] + D_00A3261A;
                D_00A2E2B8[local_10c].f06 = local_8g[1] + D_00A3261E;
                D_00A2E2B8[local_10c].f08 = local_4i + D_00A32622;
                func_006617FF((S_005D2B8F_C *)D_00A32608, (P_009E5084 *)(local_Ch * 56 + (int)D_007E21E4), (P_00BADF18 *)(int)local_8g);
                D_00A2E2B8[local_10c].f34 = local_8g[0] + D_00A3261A;
                D_00A2E2B8[local_10c].f36 = local_8g[1] + D_00A3261E;
                D_00A2E2B8[local_10c].f38 = local_4i + D_00A32622;
                func_00663370((P_00A21A58 *)(local_Ch * 56 + (int)D_007E21F4), (P_00A21A58 *)(int)local_24d);
                func_00661763((S_005D2B8F_C *)D_00A32608, (P_00A21A58 *)(int)local_24d, (S_00661763_10 *)(local_10c * 152 + (int)D_00A2E2CC));
                D_00A2E2B8[local_10c].f4C = D_007E21D8[local_Ch].f2C;
                D_00A2E2B8[local_10c].f58 = D_007E21D8[local_Ch].f30;
                D_00A2E2B8[local_10c].f64 = 0x4b0;
                func_00661763((S_005D2B8F_C *)D_00A32608, (P_00A21A58 *)D_007E2398, (S_00661763_10 *)(local_10c * 152 + (int)D_00A2E320));
                *(Block8 *)((char *)D_00A319E0 + local_10c * 64) = *(Block8 *)((char *)D_00A2E2B8 + local_10c * 152 + 4);
                func_004601C8((int *)(local_10c * 44 + (int)&D_00A31880[0].f00), (P_009E5084 *)(local_10c * 64 + (int)D_00A319E0));
                local_10c++;
            }
            D_00A2E2B4 = local_10c;
        }
        if (local_2Ck->f02 >= 12) {
            local_2Ck->f00 = 0xffff;
        }
        local_2Ck->f02++;
    }
}

/* @draft 0x004601C8 ff7 func_004601C8 */
void func_004601C8(int *arg0, P_009E5084 *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = *arg0;
    local_8 = arg0[1];
    local_Cb = arg0[2];
    arg0[local_4i + 3] = (int)arg1;
    local_4i++;
    local_Cb++;
    if (local_Cb >= 8) {
        local_Cb = 8;
    }
    if (local_4i >= 8) {
        local_4i = 0;
    }
    if (local_4i == local_8) {
        local_8++;
        local_Cb--;
        if (local_Cb < 0) {
            local_Cb = 0;
        }
        if (local_8 >= 8) {
            local_8 = 0;
        }
    }
    *arg0 = local_4i;
    arg0[1] = local_8;
    arg0[2] = local_Cb;
}

/* @draft 0x00460273 ff7 func_00460273 */
void func_00460273(void)
{
    int local_80i[4];
    int local_70j[2];
    int local_68g[2];
    S_00460273_m60 *local_60g;
    int *local_5Ck;
    int local_58e;
    int local_54f;
    int local_50f;
    int unused_4Cb;
    int local_48d;
    int local_44d;
    int local_40b;
    S_004606D0_8 *local_3Cf;
    s16 local_38[2];
    s16 local_34p;
    int unused_30k[6];
    S_005D1B14_8 *local_18n;
    int local_14o;
    int local_10o;
    int local_Ck;
    int unused_8l;
    u8 local_4i;

    D_007E2420 = func_00688985(0, D_00A326BC);
    D_007E2424 = func_00688945(0, D_00A326BC);
    local_60g = (S_00460273_m60 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cf = (S_004606D0_8 *)(local_60g->f16 * 152 + (int)&D_00A2E2B8[0].f00);
    local_5Ck = (int *)(local_60g->f16 * 44 + (int)&D_00A31880[0].f00);
    if (!D_00DB2454) {
        func_004606D0(local_3Cf);
        *(Block8 *)((char *)D_00A319E0 + local_60g->f16 * 64 + *local_5Ck * 8) = *(Block8 *)((char *)local_3Cf + 4);
        func_004601C8(local_5Ck, (P_009E5084 *)((int)D_00A319E0 + local_60g->f16 * 64 + *local_5Ck * 8));
    }
    switch (local_60g->f14) {
    case 0:
        if (local_3Cf->f00 < 0) {
            func_006617FF((S_005D2B8F_C *)D_00A32608, (P_009E5084 *)(local_60g->f0E * 56 + (int)D_007E21EC), (P_00BADF18 *)(int)local_38);
            local_38[0] += D_00A3261A;
            local_38[1] += D_00A3261E;
            local_34p += D_00A32622;
            local_58e = local_38[0] - local_3Cf->f04;
            local_54f = 0;
            local_50f = local_34p - local_3Cf->f08;
            func_00663370((P_00A21A58 *)(int)&local_58e, (P_00A21A58 *)(int)&local_58e);
            local_48d = 0x4b0;
            local_3Cf->f34 = local_3Cf->f04 + (local_48d * local_58e >> 12);
            local_3Cf->f36 = local_3Cf->f06;
            local_3Cf->f38 = local_3Cf->f08 + (local_48d * local_50f >> 12);
            local_3Cf->f4C = D_007E21D8[local_60g->f0E].f34;
            local_3Cf->f00 |= 0x40000000;
            local_60g->f14 = 1;
        }
        break;
    case 1:
        local_3Cf->f36 -= 5;
    }
    *(Block30 *)local_80i = *(Block30 *)D_00A32608;
    func_00661BF4((S_005D2B8F_C *)((int)local_3Cf + 120), (S_00660E0B_8 *)(int)local_80i);
    *(int *)((char *)local_70j + 2) = local_3Cf->f04;
    *(int *)((char *)local_70j + 6) = local_3Cf->f06;
    *(int *)((char *)local_68g + 2) = local_3Cf->f08;
    local_Ck = local_60g->f0C;
    local_10o = local_Ck;
    local_14o = local_10o;
    func_00662E50((S_005D2B8F_C *)(int)local_80i, (P_00A97BB4 *)(int)&local_14o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_80i, (S_00660E0B_8 *)(int)local_80i);
    func_00663133((S_00663133_8 *)(int)local_80i);
    func_006631C7((S_00660E0B_8 *)(int)local_80i);
    local_18n = (S_005D1B14_8 *)func_00660AC0(0);
    local_18n->f00 = func_00688905(2, D_00A326BC);
    local_18n->f04 = 136;
    local_18n->f08 = 0;
    local_18n->f0C = 0;
    local_18n->f0E = 0;
    if (local_60g->f02 >= 43) {
        local_40b = local_60g->f02 - 43;
        local_18n->f0A = local_40b * 341;
        local_4i = 64 - local_40b * 5;
    } else {
        local_18n->f0A = 0;
        local_4i = 64;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_18n, D_00BD27D8 + 112, 12, D_00C10118);
    D_007E242A = local_4i;
    D_007E2429 = D_007E242A;
    D_007E2428 = D_007E2429;
    local_44d = 0x1f40;
    local_40b = local_5Ck[1];
    for (local_48d = 0; local_48d < local_5Ck[2]; local_40b++, local_48d++) {
        if (local_40b >= 8) {
            local_40b = 0;
        }
        D_007E242C = local_48d * 2;
        func_005D2AB4((P_009E5084 *)local_5Ck[local_40b + 3], local_44d, -(local_44d >> 4));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007E2420, D_00BD27D8 + 112, 12, D_00C10118);
    }
    if (local_60g->f02 >= 55) {
        local_60g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_60g->f02++;
    }
}

/* @draft 0x004606D0 ff7 func_004606D0 */
void func_004606D0(S_004606D0_8 *arg0)
{
    int local_6C[8];
    int local_4Ck;
    int local_48e;
    int local_44c;
    int unused_40n;
    int local_3Cf;
    int local_38p;
    int local_34n;
    int local_30l[8];
    int local_10m[4];

    arg0->f3C = arg0->f34 - arg0->f04;
    arg0->f40 = arg0->f36 - arg0->f06;
    arg0->f44 = arg0->f38 - arg0->f08;
    local_3Cf = func_00663370((P_00A21A58 *)((int)arg0 + 60), (P_00A21A58 *)((int)arg0 + 60));
    local_3Cf = func_006631F6(local_3Cf);
    if (local_3Cf <= arg0->f64) {
        if (!(arg0->f00 & 0x40000000)) {
            arg0->f00 |= ~0x7fffffff;
        }
    } else {
        arg0->f00 &= 0x3fffffff;
    }
    arg0->f60 = local_3Cf;
    if (arg0->f00 & 0x8000000 && local_3Cf > arg0->f58) {
        local_3Cf = arg0->f58;
    }
    local_3Cf = arg0->f58;
    arg0->f5C = local_3Cf;
    local_34n = func_005D31B0((P_00A97BB4 *)((int)arg0 + 20), (P_00A97BB4 *)((int)arg0 + 60), (P_00A21A58 *)(int)&local_4Ck);
    arg0->f54 = local_34n;
    if (arg0->f00 & 0x4000000 && arg0->f4C < local_34n) {
        local_34n = arg0->f4C;
    }
    arg0->f50 = local_34n;
    func_005D3261(local_34n, (S_005D3261_C *)(int)local_6C, (S_005D3261_10 *)(int)&local_4Ck);
    func_00661763((S_005D2B8F_C *)(int)local_6C, (P_00A21A58 *)((int)arg0 + 20), (S_00661763_10 *)((int)arg0 + 20));
    *(Block8 *)((char *)arg0 + 12) = *(Block8 *)((char *)arg0 + 4);
    arg0->f04 += local_3Cf * arg0->f14 >> 12;
    arg0->f06 += local_3Cf * arg0->f18 >> 12;
    arg0->f08 += local_3Cf * arg0->f1C >> 12;
    if (arg0->f00 & 0x10000000) {
        local_38p = func_005D31B0((P_00A97BB4 *)((int)arg0 + 104), (P_00A97BB4 *)((int)arg0 + 20), (P_00A21A58 *)(int)&local_4Ck);
        func_005D3261(local_38p, (S_005D3261_C *)((int)arg0 + 120), (S_005D3261_10 *)(int)&local_4Ck);
    } else {
        local_4Ck = arg0->f14;
        local_48e = 0;
        local_44c = arg0->f1C;
        func_00663370((P_00A21A58 *)(int)&local_4Ck, (P_00A21A58 *)(int)&local_4Ck);
        local_38p = func_005D31B0((P_00A97BB4 *)((int)arg0 + 104), (P_00A97BB4 *)(int)&local_4Ck, (P_00A21A58 *)(int)local_10m);
        func_005D3261(local_38p, (S_005D3261_C *)(int)local_6C, (S_005D3261_10 *)(int)local_10m);
        local_38p = func_005D31B0((P_00A97BB4 *)(int)&local_4Ck, (P_00A97BB4 *)((int)arg0 + 20), (P_00A21A58 *)(int)local_10m);
        func_005D3261(local_38p, (S_005D3261_C *)(int)local_30l, (S_005D3261_10 *)(int)local_10m);
        func_00661AF5((S_005D2B8F_C *)(int)local_30l, (S_005D2B8F_C *)(int)local_6C, (S_00663133_8 *)((int)arg0 + 120));
    }
}

/* @draft 0x0046098D ff7 func_0046098D */
void func_0046098D(void)
{
    int local_74i[4];
    int local_64j[2];
    int local_5Cm[2];
    int local_54g;
    S_0046098D_m50 *local_50h;
    int local_4Ck;
    int local_48e;
    int local_44f;
    int local_40g;
    int local_3Cg;
    int local_38d;
    int local_34e;
    int unused_30n;
    s16 local_2Cf[2];
    s16 local_28c;
    int local_24p;
    int local_20a;
    int local_1Cd;
    int local_18n;
    S_005D1B14_8 *local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_50h = (S_0046098D_m50 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2Cf[0] = 0;
    local_2Cf[1] = 0;
    local_28c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_2Cf, (S_00663133_8 *)(int)local_74i);
    local_4Ck = -870;
    local_48e = -0x55a;
    local_44f = -970;
    local_24p = 870;
    local_20a = -0x55a;
    local_1Cd = -970;
    local_8i = local_50h->f0C;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_74i, (P_00A97BB4 *)(int)&local_10o);
    func_00661763((S_005D2B8F_C *)D_00A32608, (P_00A21A58 *)(int)&local_4Ck, (S_00661763_10 *)(int)&local_4Ck);
    func_00661763((S_005D2B8F_C *)D_00A32608, (P_00A21A58 *)(int)&local_24p, (S_00661763_10 *)(int)&local_24p);
    local_4Ck += D_00A3261A;
    local_48e += D_00A3261E;
    local_44f += D_00A32622;
    local_24p += D_00A3261A;
    local_20a += D_00A3261E;
    local_1Cd += D_00A32622;
    func_00661763((S_005D2B8F_C *)D_00BEE1E0, (P_00A21A58 *)(int)&local_4Ck, (S_00661763_10 *)(int)&local_4Ck);
    func_00661763((S_005D2B8F_C *)D_00BEE1E0, (P_00A21A58 *)(int)&local_24p, (S_00661763_10 *)(int)&local_24p);
    local_4Ck += D_00BEE1F2;
    local_48e += D_00BEE1F6;
    local_44f += D_00BEE1FA;
    local_24p += D_00BEE1F2;
    local_20a += D_00BEE1F6;
    local_1Cd += D_00BEE1FA;
    local_54g = -(local_50h->f0C >> 3);
    func_00663370((P_00A21A58 *)(int)&local_4Ck, (P_00A21A58 *)(int)&local_3Cg);
    local_4Ck += local_54g * local_3Cg >> 12;
    local_48e += local_54g * local_38d >> 12;
    local_44f += local_54g * local_34e >> 12;
    func_00663370((P_00A21A58 *)(int)&local_24p, (P_00A21A58 *)(int)&local_3Cg);
    local_24p += local_54g * local_3Cg >> 12;
    local_20a += local_54g * local_38d >> 12;
    local_1Cd += local_54g * local_34e >> 12;
    func_00663133((S_00663133_8 *)(int)local_74i);
    local_14o = (S_005D1B14_8 *)func_00660AC0(0);
    local_14o->f00 = func_00688905(1, D_00A326BC);
    local_14o->f04 = 136;
    local_14o->f08 = 0;
    local_14o->f0A = 0;
    local_14o->f0C = 0;
    local_14o->f0E = 0;
    func_00662E1F(0, 0, 0);
    *(int *)((char *)local_64j + 2) = local_4Ck;
    *(int *)((char *)local_64j + 6) = local_48e;
    *(int *)((char *)local_5Cm + 2) = local_44f;
    *(int *)((char *)local_5Cm + 6) = local_40g;
    func_006631C7((S_00660E0B_8 *)(int)local_74i);
    D_00C10118 = func_005D1B14(local_14o, D_00BD27D8 + 112, 12, D_00C10118);
    *(int *)((char *)local_64j + 2) = local_24p;
    *(int *)((char *)local_64j + 6) = local_20a;
    *(int *)((char *)local_5Cm + 2) = local_1Cd;
    *(int *)((char *)local_5Cm + 6) = local_18n;
    func_006631C7((S_00660E0B_8 *)(int)local_74i);
    D_00C10118 = func_005D1B14(local_14o, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_50h->f02 >= 12) {
        local_50h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_50h->f02 < 4) {
            local_50h->f0C += local_50h->f0E;
        } else {
            local_50h->f0C >>= 1;
        }
        local_50h->f02++;
    }
}

/* @draft 0x00460CFA ff7 func_00460CFA */
void func_00460CFA(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = (int)D_007D96C4;
    for (local_4i = 0; local_4i < 309; local_4i++) {
        ((Block8 *)local_8a)[local_4i] = ((Block8 *)arg0)[local_4i];
    }
}

/* @draft 0x00460D44 ff7 func_00460D44 */
void func_00460D44(S_00460F36_8 *arg0, int arg1)
{
    int local_20k;
    int unused_1Cf;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    S_00460F36_C *local_8g;
    int local_4i;

    arg0->f00 = (int *)D_007D96C0;
    arg0->f10 = D_00A32594;
    if (D_00A32594) {
        local_18g = D_00A3261A - 0x888;
        local_4i = D_00A3261A + 0x888;
        local_20k = D_00A32622 - 0xd58;
        local_Ch = D_00A32622 + 0xe70;
    } else {
        local_18g = D_00A3261A - 0x888;
        local_4i = D_00A3261A + 0x888;
        local_20k = D_00A32622 - 0xe70;
        local_Ch = D_00A32622 + 0xd58;
    }
    for (local_10c = 0; local_10c < 10; local_10c++) {
        local_8g = (S_00460F36_C *)(local_10c * 0x1aec + (int)&D_00BD2828[0].f166);
        if (local_8g->f00 >= local_18g && (local_8g->f00 <= local_4i && (local_8g->f04 >= local_20k && local_8g->f04 <= local_Ch))) {
            func_00460F36(arg0, local_8g);
            if (arg0->fD4) {
                arg0->f96 = D_00A3265A[local_10c].f00;
                local_14e = func_005D34BC((S_005D34BC_8 *)((int)arg0 + 148), (S_005D34BC_C *)((int)arg0 + 156), (S_005D34BC_10 *)((int)arg0 + 164));
                local_14e = local_14e * arg1 >> 12;
                D_00BD2828[local_10c].f168 = D_00A3265A[local_10c].f00 - local_14e;
                if (local_14e) {
                    D_00BD2828[local_10c].f25 |= 0x10;
                } else if (!(D_00A326B0[local_10c] & 0x10)) {
                    D_00BD2828[local_10c].f25 &= 0xef;
                }
            }
        }
    }
}

/* @draft 0x00460F36 ff7 func_00460F36 */
void func_00460F36(S_00460F36_8 *arg0, S_00460F36_C *arg1)
{
    int local_38j;
    int local_34h;
    int local_30i;
    int local_2Ci;
    int local_28g;
    int local_24d;
    int local_20e;
    int local_1Cf;
    S_00460F36_m18 *local_18p;
    int local_14a;
    int local_10n;
    S_00460F36_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_38j = (int)arg0->f00 + 4;
    local_1Cf = arg1->f00 - D_00A3261A;
    local_20e = 1;
    local_24d = arg1->f04 - D_00A32622;
    if (arg0->f10) {
        local_1Cf *= -1;
        local_24d *= -1;
    }
    arg0->f94 = local_1Cf;
    arg0->f96 = arg1->f02;
    arg0->f98 = local_24d;
    local_1Cf += 0x888;
    local_24d += 0xe70;
    local_1Cf /= 512;
    local_24d /= 512;
    local_4i = local_1Cf - 1;
    local_8h = local_1Cf + 2;
    local_10n = local_24d - 1;
    local_14a = local_24d + 2;
    local_4i = local_4i < 0 ? 0 : local_4i > 8 ? 8 : local_4i;
    local_8h = local_8h < 0 ? 0 : local_8h > 8 ? 8 : local_8h;
    local_10n = local_10n < 0 ? 0 : local_10n > 13 ? 13 : local_10n;
    local_14a = local_14a < 0 ? 0 : local_14a > 13 ? 13 : local_14a;
    arg0->fD8 = 0;
    arg0->fD4 = 0;
    for (local_28g = local_10n; local_28g < local_14a; local_28g++) {
        for (local_2Ci = local_4i; local_2Ci < local_8h; local_2Ci++) {
            if (*(int *)((char *)D_00A2AFC8 + local_28g * 36 + local_2Ci * 4) == 1) {
                continue;
            }
            arg0->fD8++;
            local_Cj = (S_00460F36_mC *)*(int *)((char *)D_00A2AFC8 + local_28g * 36 + local_2Ci * 4);
            for (;;) {
                local_18p = local_Cj->f04;
                *(Block8 *)((char *)arg0 + 108) = *(Block8 *)((char *)local_38j + local_18p->f00);
                *(Block8 *)((char *)arg0 + 116) = *(Block8 *)((char *)local_38j + local_18p->f02);
                *(Block8 *)((char *)arg0 + 124) = *(Block8 *)((char *)local_38j + local_18p->f04);
                *(Block8 *)((char *)arg0 + 132) = *(Block8 *)((char *)local_38j + local_18p->f06);
                local_30i = func_004613EE((S_004613EE_8 *)((int)arg0 + 148), (S_004613EE_C *)((int)arg0 + 108), (S_004613EE_10 *)((int)arg0 + 116), (S_004613EE_14 *)((int)arg0 + 124));
                local_34h = arg0->f6E + arg0->f76 + arg0->f7E;
                if (local_Cj->f08) {
                    if (!local_30i) {
                        local_30i = func_004613EE((S_004613EE_8 *)((int)arg0 + 148), (S_004613EE_C *)((int)arg0 + 116), (S_004613EE_10 *)((int)arg0 + 132), (S_004613EE_14 *)((int)arg0 + 124));
                    }
                    local_34h += arg0->f86;
                    local_34h /= 4;
                } else {
                    local_34h /= 3;
                }
                if (local_30i == 1 && local_34h < local_20e) {
                    arg0->fB4 = arg0->f74 - arg0->f7C;
                    arg0->fB8 = arg0->f76 - arg0->f7E;
                    arg0->fBC = arg0->f78 - arg0->f80;
                    arg0->fC4 = arg0->f6C - arg0->f74;
                    arg0->fC8 = arg0->f6E - arg0->f76;
                    arg0->fCC = arg0->f70 - arg0->f78;
                    func_0066365F((P_00A97BB4 *)((int)arg0 + 180), (P_00A97BB4 *)((int)arg0 + 196), (P_00A21A58 *)((int)arg0 + 164));
                    if (arg0->fA8 <= 0) {
                        func_00663370((P_00A21A58 *)((int)arg0 + 164), (P_00A21A58 *)((int)arg0 + 164));
                        local_20e = local_34h;
                        *(Block8 *)((char *)arg0 + 156) = *(Block8 *)((char *)arg0 + 108);
                        arg0->fD4++;
                    }
                }
                if ((int)local_Cj->f00 == 1) {
                    break;
                }
                local_Cj = local_Cj->f00;
            }
        }
    }
}

/* @draft 0x004613EE ff7 func_004613EE */
int func_004613EE(S_004613EE_8 *arg0, S_004613EE_C *arg1, S_004613EE_10 *arg2, S_004613EE_14 *arg3)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = (arg0->f00 - arg1->f00) * -(arg2->f04 - arg1->f04) + (arg0->f04 - arg1->f04) * (arg2->f00 - arg1->f00);
    local_8 = (arg0->f00 - arg2->f00) * -(arg3->f04 - arg2->f04) + (arg0->f04 - arg2->f04) * (arg3->f00 - arg2->f00);
    local_Cb = (arg0->f00 - arg3->f00) * -(arg1->f04 - arg3->f04) + (arg0->f04 - arg3->f04) * (arg1->f00 - arg3->f00);
    if (!local_4i) {
        local_4i = -1;
    }
    if (!local_8) {
        local_8 = -1;
    }
    if (!local_Cb) {
        local_Cb = -1;
    }
    local_4i = local_4i & local_8 & local_Cb;
    return local_4i < 0;
}

/* @draft 0x00461511 ff7 func_00461511 */
void func_00461511(void)
{
    S_00461511_m4 *local_4i;

    local_4i = (S_00461511_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00A326A8 & local_4i->f14) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00461545 ff7 func_00461545 */
void func_00461545(void)
{
    if (D_00A326A8 < 0) {
        *D_00BF8110 = -1;
    }
}

/* @draft 0x0046155E ff7 func_0046155E */
void func_0046155E(int arg0, int arg1)
{
    S_0046155E_m4 *local_4i;

    local_4i = (S_0046155E_m4 *)(func_005BEBC0((int)func_00461511) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f14 = 128;
    D_00A326A8 &= ~0x40000000;
    if (arg0 == 1 << arg1) {
        D_00A326A8 |= 0x20000000;
    }
    D_00A31BE0 = arg0;
    D_00A32590 = arg1;
}

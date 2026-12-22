#include "game.h"

/* @draft 0x004615D0 ff7 func_004615D0 */
void func_004615D0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A32FD8) {
        local_E4o = 8;
        local_4i = (S_00428FFC_mC *)D_007E3000;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit2/night", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A32FD8, local_18e);
    }
}

/* @draft 0x00461660 ff7 func_00461660 */
int func_00461660(int arg0, int arg1)
{
    func_004615D0();
    func_0046167C(arg0, arg1);
    return 0;
}

/* @draft 0x0046167C ff7 func_0046167C */
void func_0046167C(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    D_00A32F10 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00A326C8 = local_4i;
            }
        }
    }
    D_00A32F14 = arg1;
    func_005BEBC0((int)func_00461717);
}

/* @draft 0x00461717 ff7 func_00461717 */
void func_00461717(void)
{
    S_00461717_mC *local_Cb;
    P_00A21A58 *local_8;
    int local_4i;

    local_Cb = (S_00461717_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f00 = 0xffff;
    local_Cb = (S_00461717_mC *)(func_005BEBC0((int)func_00461D3F) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00A326C8, D_00BD2828[D_00A326C8].f2B, (P_00BADF18 *)((int)local_Cb + 4));
    local_4i = D_00BD2828[D_00A326C8].f12 + 432;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_Cb->f18 = local_4i;
    local_8 = func_00660AC0(0);
    local_8->f00 = (int)D_007E2490;
    func_004617D9((S_00461831_8 *)local_8);
}

/* @draft 0x004617D9 ff7 func_004617D9 */
int func_004617D9(S_00461831_8 *arg0)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    local_4i++;
    local_4i = func_00461831(arg0, local_8a, local_4i);
    return arg0->f0C;
}

/* @draft 0x00461831 ff7 func_00461831 */
int *func_00461831(S_00461831_8 *arg0, int arg1, int *arg2)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    S_00461831_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_00461831_m4 *local_4i;

    arg0->f98 = 0;
    arg0->f9C = 0;
    arg0->fA0 = -0x1000;
    local_2C = *arg2;
    local_1Ch = 0;
    local_24f = 0;
    local_4i = (S_00461831_m4 *)((int)arg2 + 4);
    for (local_18b = 0; local_18b < local_2C; local_18b++, local_4i++) {
        local_14p = (S_00461831_m14 *)(arg1 + local_4i->f00);
        local_8h = local_14p->f00;
        local_Cj = local_14p->f02;
        local_10a = local_14p->f04;
        local_14p = (S_00461831_m14 *)(arg1 + local_4i->f02);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_00461831_m14 *)(arg1 + local_4i->f04);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_00461831_m14 *)(arg1 + local_4i->f06);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_4i->f10 = 0;
        local_4i->f0E = 0;
        local_4i->f0C = 0;
        local_4i->f08 = 0;
        local_8h /= 4;
        local_Cj /= 4;
        local_10a /= 4;
        arg0->fA8 = local_8h;
        arg0->fAC = 0;
        arg0->fB0 = local_10a;
        func_00663370((P_00A21A58 *)((int)arg0 + 168), (P_00A21A58 *)((int)arg0 + 168));
        local_20g = func_005D31B0((P_00A97BB4 *)((int)arg0 + 152), (P_00A97BB4 *)((int)arg0 + 168), (P_00A21A58 *)((int)arg0 + 184));
        if (arg0->fBC > 0) {
            local_20g = 0x1000 - local_20g;
        }
        if (local_Cj < -555) {
            *(s16 *)((char *)D_00A32F18 + local_1Ch * 4) = local_20g;
            *(u8 *)((char *)D_00A32F18 + local_1Ch * 4 + 2) = local_18b;
            *(u8 *)((char *)D_00A32F18 + local_1Ch * 4 + 3) = 1;
            local_1Ch++;
        } else {
            *(s16 *)((char *)D_00A32F78 + local_24f * 4) = local_20g;
            *(u8 *)((char *)D_00A32F78 + local_24f * 4 + 2) = local_18b;
            *(u8 *)((char *)D_00A32F78 + local_24f * 4 + 3) = 0;
            local_24f++;
        }
    }
    local_20g = local_2C / 2;
    for (local_18b = 0; local_18b < local_20g - 1; local_18b++) {
        for (local_1Ch = local_18b + 1; local_1Ch < local_20g; local_1Ch++) {
            if (*(s16 *)((char *)D_00A32F18 + local_18b * 4) > *(s16 *)((char *)D_00A32F18 + local_1Ch * 4)) {
                local_24f = D_00A32F18[local_18b];
                D_00A32F18[local_18b] = D_00A32F18[local_1Ch];
                D_00A32F18[local_1Ch] = local_24f;
            }
            if (*(s16 *)((char *)D_00A32F78 + local_18b * 4) > *(s16 *)((char *)D_00A32F78 + local_1Ch * 4)) {
                local_24f = D_00A32F78[local_18b];
                D_00A32F78[local_18b] = D_00A32F78[local_1Ch];
                D_00A32F78[local_1Ch] = local_24f;
            }
        }
    }
    local_1Ch = 255;
    local_28h = 256 % local_20g;
    local_4i = (S_00461831_m4 *)((int)arg2 + 4);
    for (local_18b = 0; local_18b < local_20g; local_18b++) {
        local_8h = *(u8 *)((char *)D_00A32F18 + local_18b * 4 + 2);
        local_Cj = *(u8 *)((char *)D_00A32F78 + local_18b * 4 + 2);
        if (local_18b < local_20g - local_28h) {
            local_24f = local_1Ch - 256 / local_20g;
        } else {
            local_24f = local_1Ch - 256 / local_20g - 1;
            if (local_24f < 0) {
                local_24f = 0;
            }
        }
        local_4i[local_8h].f0E = local_24f;
        local_4i[local_8h].f08 = local_24f;
        local_4i[local_8h].f10 = local_1Ch;
        local_4i[local_8h].f0C = local_1Ch;
        local_4i[local_8h].f0D = 192;
        local_4i[local_8h].f09 = 192;
        local_4i[local_8h].f11 = 128;
        local_4i[local_8h].f0F = 128;
        local_4i[local_Cj].f0E = local_1Ch;
        local_4i[local_Cj].f08 = local_1Ch;
        local_4i[local_Cj].f10 = local_24f;
        local_4i[local_Cj].f0C = local_24f;
        local_4i[local_Cj].f0D = 192;
        local_4i[local_Cj].f09 = 192;
        local_4i[local_Cj].f11 = 255;
        local_4i[local_Cj].f0F = 255;
        local_1Ch = local_24f;
    }
    return (int *)local_4i;
}

/* @draft 0x00461D3F ff7 func_00461D3F */
void func_00461D3F(void)
{
    S_00461D3F_m1C *local_1Ck;
    S_00461D3F_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_00461D3F_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 >= 13 && local_1Ck->f02 < 21) {
            if (local_1Ck->f02 == 13) {
                func_005BFAB7(1);
            }
            if (local_1Ck->f02 == 15) {
                func_005BFBAC(2);
            }
        }
        if (local_1Ck->f02 == 21) {
            local_18f = (S_00461D3F_m18 *)(func_005BEBC0((int)func_004632FE) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f06 = 0;
            local_18f->f0C = 0;
            local_18f->f0E = 288;
            local_18f->f10 = (local_1Ck->f18 << 12) / 655;
            local_18f->f12 = (local_18f->f10 >> 1) / 22;
            local_18f->f14 = 0;
            local_18f->f16 = local_18f->f10 / 3 * 2 / 22;
        }
        if (local_1Ck->f02 >= 36 && local_1Ck->f02 <= 56) {
            local_10c = local_1Ck->f18 / 3 * 2;
            local_Ch = local_10c;
            if (local_10c > 0x4f2) {
                local_10c = 0x4f2;
            }
            local_10c = (local_10c << 12) / 256;
            for (local_8g = 0; local_8g < 2; local_8g++) {
                local_18f = (S_00461D3F_m18 *)(func_005BEBC0((int)func_0046321E) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f04 += rand() % (local_Ch * 2) - local_Ch;
                local_18f->f06 += rand() % (local_Ch * 2) - local_Ch;
                local_18f->f08 += rand() % (local_Ch * 2) - local_Ch;
                local_14d = rand() % 0x900 + 0x600;
                local_18f->f18 = local_10c * local_14d >> 12;
                local_18f->f1A = rand() % 3 * 64;
            }
        }
        if (local_1Ck->f02 >= 50 && (local_1Ck->f02 <= 64 && local_1Ck->f02 & 1)) {
            local_18f = (S_00461D3F_m18 *)(func_005BEBC0((int)func_00462A77) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f0C = rand() % 0x1000;
            local_18f->f0E = rand() % 170 + 128;
            if (local_18f->f0C & 1) {
                local_18f->f0E = -local_18f->f0E;
            }
            local_18f->f10 = rand() % 0x400 - 512;
            local_18f->f14 = (local_1Ck->f02 * 700 & 0xfff) + rand() % 500;
            local_10c = (local_1Ck->f18 << 12) / 0x546;
            local_14d = rand() % 0x600 + 0xb00;
            local_18f->f18 = local_10c * local_14d >> 12;
            local_18f->f1A = local_10c >> 4;
            local_18f->f1C = rand() % 9 + 17;
        }
        if (local_1Ck->f02 == 60) {
            local_Ch = local_1Ck->f18 + (local_1Ck->f18 >> 1);
            for (local_8g = 0; local_8g < 4; local_8g++) {
                local_18f = (S_00461D3F_m18 *)(func_005BEBC0((int)func_004623CF) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f06 = 0xff94;
                local_18f->f0A = rand() % 8 + local_8g;
                local_18f->f0C = rand() % 0x1000;
                local_18f->f0E = rand() % 120 + 70;
                if (local_18f->f0C & 1) {
                    local_18f->f0E = -local_18f->f0E;
                }
                local_18f->f10 = local_Ch + rand() % 200;
                local_18f->f18 = 0x1851;
                local_18f->f1A = -(rand() % 50 + 28);
                local_18f->f1C = local_8g;
                local_18f->f1E = 0;
                D_00A326D0[local_8g].f08 = 0;
                D_00A326D0[local_8g].f04 = 0;
                D_00A326D0[local_8g].f00 = 0;
                D_00A326D0[local_8g].f0C = 8;
                D_00A326D0[local_8g].f10 = -1;
            }
        }
        if (local_1Ck->f02 == 50) {
            func_005BFF63(40, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 362);
        } else if (local_1Ck->f02 == 60) {
            func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 379);
        } else if (local_1Ck->f02 == 85) {
            func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 0);
        }
        if (local_1Ck->f02 < 6) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = local_1Ck->f02 * 341;
        } else if (local_1Ck->f02 >= 77) {
            local_4i = 0x800 - (local_1Ck->f02 - 77) * 256;
        } else {
            local_4i = 0x800;
        }
        if (local_1Ck->f02 == 65) {
            func_005C00C8(D_00A326C8);
        }
        if (local_1Ck->f02 >= 85) {
            local_4i = 0;
            local_1Ck->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_1Ck->f02++;
    }
}

/* WHAT IT DOES: Flies one piece of the effect round a centre that rises, and draws it with its
 * trail.
 * HOW: The task waits for its delay (f0A) first. The place is put into a ring of eight, and two
 *      of the last places give the direction that the piece is turned to. The brightness goes
 *      up for 4 frames and down from frame 20. The trail is one picture for each place in the
 *      ring. The slot is freed at frame 28.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x004623CF ff7 func_004623CF */
void func_004623CF(void)
{
    int local_A0b[4];
    int local_90i[2];
    int local_88i[2];
    S_004623CF_m80 *local_80g;
    s16 local_7Cj[2];
    s16 local_78g;
    int *local_74h;
    int local_70e;
    int local_6Ci;
    int local_68f;
    int unused_64o;
    S_004623CF_m60 *local_60c;
    int local_5Cg;
    int local_58d;
    int local_54a;
    s16 local_50b[2];
    s16 local_4C;
    int local_48o[8];
    int local_28p;
    int local_24a;
    int local_20a;
    int unused_1Cm;
    S_005D1B14_8 *local_18o;
    int local_14o;
    int local_10l;
    int local_Ck;
    int unused_8l;
    u8 local_4i;

    local_80g = (S_004623CF_m80 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74h = (int *)(local_80g->f1C * 104 + (int)&D_00A326D0[0].f00);
    local_60c = (S_004623CF_m60 *)(local_80g->f1C * 160 + (int)D_00A32A10);
    if (local_80g->f1E < local_80g->f0A) {
        if (!D_00DB2454) {
            local_80g->f1E++;
        }
    } else {
        local_50b[0] = 0;
        local_50b[1] = local_80g->f0C;
        local_4C = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_50b, (S_00663133_8 *)(int)local_A0b);
        local_7Cj[0] = 0;
        local_7Cj[1] = 0;
        local_78g = -local_80g->f10;
        func_006617FF((S_005D2B8F_C *)(int)local_A0b, (P_009E5084 *)(int)local_7Cj, (P_00BADF18 *)(int)local_7Cj);
        local_7Cj[0] += local_80g->f04;
        local_7Cj[1] += local_80g->f06;
        local_78g += local_80g->f08;
        if (!D_00DB2454) {
            *(Block8 *)((char *)local_60c + *local_74h * 8) = *(Block8 *)local_7Cj;
            func_004629AA(local_74h, (P_009E5084 *)(*local_74h * 8 + (int)local_60c));
        }
        if (!local_80g->f02) {
            if (!D_00DB2454) {
                local_80g->f02++;
                local_80g->f0C += local_80g->f0E;
            }
        } else {
            local_54a = local_74h[4];
            local_58d = local_74h[5];
            local_70e = local_60c[local_54a].f00 - local_60c[local_58d].f00;
            local_6Ci = 0;
            local_68f = local_60c[local_54a].f04 - local_60c[local_58d].f04;
            func_00663370((P_00A21A58 *)(int)&local_70e, (P_00A21A58 *)(int)&local_70e);
            local_5Cg = func_005D31B0((P_00A97BB4 *)D_007E30A0, (P_00A97BB4 *)(int)&local_70e, (P_00A21A58 *)(int)&local_28p);
            func_005D3261(local_5Cg, (S_005D3261_C *)(int)local_A0b, (S_005D3261_10 *)(int)&local_28p);
            local_28p = local_60c[local_54a].f00 - local_60c[local_58d].f00;
            local_24a = local_60c[local_54a].f02 - local_60c[local_58d].f02;
            local_20a = local_60c[local_54a].f04 - local_60c[local_58d].f04;
            func_00663370((P_00A21A58 *)(int)&local_28p, (P_00A21A58 *)(int)&local_28p);
            local_5Cg = func_005D31B0((P_00A97BB4 *)(int)&local_70e, (P_00A97BB4 *)(int)&local_28p, (P_00A21A58 *)(int)&local_28p);
            func_005D3261(local_5Cg, (S_005D3261_C *)(int)local_48o, (S_005D3261_10 *)(int)&local_28p);
            func_00661BF4((S_005D2B8F_C *)(int)local_48o, (S_00660E0B_8 *)(int)local_A0b);
            *(int *)((char *)local_90i + 2) = local_60c[local_54a].f00;
            *(int *)((char *)local_90i + 6) = local_60c[local_54a].f02;
            *(int *)((char *)local_88i + 2) = local_60c[local_54a].f04;
            local_Ck = local_80g->f18;
            local_10l = local_Ck;
            local_14o = local_10l;
            func_00662E50((S_005D2B8F_C *)(int)local_A0b, (P_00A97BB4 *)(int)&local_14o);
            func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_A0b, (S_00660E0B_8 *)(int)local_A0b);
            func_00663133((S_00663133_8 *)(int)local_A0b);
            func_006631C7((S_00660E0B_8 *)(int)local_A0b);
            local_18o = (S_005D1B14_8 *)func_00660AC0(0);
            local_18o->f00 = func_00688905(2, D_00A32FD8);
            local_18o->f04 = 136;
            local_18o->f08 = 0;
            local_18o->f0A = 0;
            local_18o->f0C = 0;
            local_18o->f0E = 0;
            if (local_80g->f02 < 4) {
                local_18o->f0A = 0x1000 - local_80g->f02 * 512;
                local_4i = local_80g->f02 * 14;
            } else if (local_80g->f02 >= 20) {
                local_54a = local_80g->f02 - 20;
                local_18o->f0A = local_54a * 512;
                local_4i = 112 - local_54a * 14;
            } else {
                local_18o->f0A = 0;
                local_4i = 112;
            }
            func_00662E1F(0, 0, 0);
            D_00C10118 = func_005D1B14(local_18o, D_00BD27D8 + 112, 12, D_00C10118);
            D_007E30BA = local_4i;
            D_007E30B9 = D_007E30BA;
            D_007E30B8 = D_007E30B9;
            local_58d = 0x1c20;
            D_007E30B0 = func_00688985(1, D_00A32FD8);
            D_007E30B4 = func_00688945(1, D_00A32FD8);
            local_54a = local_74h[1];
            for (local_5Cg = 0; local_5Cg < local_74h[2]; local_54a++, local_5Cg++) {
                if (local_54a >= 8) {
                    local_54a = 0;
                }
                D_007E30BC = local_5Cg * 2;
                func_005D2AB4((P_009E5084 *)local_74h[local_54a + 6], local_58d, -(local_58d >> 4));
                D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007E30B0, D_00BD27D8 + 112, 12, D_00C10118);
            }
            if (local_80g->f02 >= 28) {
                local_80g->f00 = 0xffff;
            }
            if (D_00DB2454) {
                return;
            }
            local_80g->f0C += local_80g->f0E;
            local_80g->f0E += local_80g->f0E >> 6;
            local_80g->f06 += local_80g->f1A;
            if (local_80g->f02 < 12) {
                local_80g->f1A += local_80g->f1A >> 4;
            } else {
                local_80g->f1A += local_80g->f1A / 12;
            }
            local_80g->f02++;
        }
    }
}

/* @draft 0x004629AA ff7 func_004629AA */
void func_004629AA(int *arg0, P_009E5084 *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    arg0[5] = arg0[4];
    arg0[4] = *arg0;
    local_4i = arg0[4];
    local_8e = arg0[1];
    local_Cd = arg0[2];
    local_10i = arg0[3];
    arg0[local_4i + 6] = (int)arg1;
    local_4i++;
    local_Cd++;
    if (local_4i >= local_10i) {
        local_4i = 0;
    }
    if (local_Cd >= local_10i) {
        local_Cd = local_10i;
    }
    if (local_4i == local_8e) {
        local_8e++;
        local_Cd--;
        if (local_8e >= local_10i) {
            local_8e = 0;
        }
    }
    *arg0 = local_4i;
    arg0[1] = local_8e;
    arg0[2] = local_Cd;
    arg0[3] = local_10i;
}

/* @draft 0x00462A77 ff7 func_00462A77 */
void func_00462A77(void)
{
    int local_6C[4];
    int local_5Cj[2];
    int local_54h[2];
    S_00462A77_m4C *local_4Ch;
    int unused_48p;
    S_00462A77_m44 *local_44c;
    int local_40e;
    int local_3Ce;
    s16 local_38b[2];
    s16 local_34p;
    int local_30a[8];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_4Ch = (S_00462A77_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_38b[0] = 0;
    local_38b[1] = local_4Ch->f0C;
    local_34p = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_38b, (S_00663133_8 *)(int)local_6C);
    *(int *)((char *)local_5Cj + 2) = local_4Ch->f04;
    *(int *)((char *)local_5Cj + 6) = local_4Ch->f06;
    *(int *)((char *)local_54h + 2) = local_4Ch->f08;
    local_38b[0] = local_4Ch->f10;
    local_38b[1] = 0;
    local_34p = local_4Ch->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_38b, (S_00663133_8 *)(int)local_30a);
    func_00661BF4((S_005D2B8F_C *)(int)local_30a, (S_00660E0B_8 *)(int)local_6C);
    local_8h = local_4Ch->f18;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_6C, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_6C, (S_00660E0B_8 *)(int)local_6C);
    func_00663133((S_00663133_8 *)(int)local_6C);
    func_006631C7((S_00660E0B_8 *)(int)local_6C);
    func_00666D40();
    local_44c = (S_00462A77_m44 *)func_00660AC0(0);
    local_44c->f00 = (int *)D_007E2AA8;
    local_44c->f04 = D_00BD27D8 + 112;
    local_44c->f08 = 12;
    local_44c->f0C = func_00666D07();
    local_3Ce = local_4Ch->f1C / 3;
    if (local_4Ch->f02 < local_3Ce) {
        local_44c->fD8 = 128;
        local_44c->fD9 = 8;
        local_44c->fDA = 16;
        local_44c->fDC = 96;
        local_44c->fDD = 8;
        local_44c->fDE = 128;
        local_40e = 0x1000 / local_3Ce * local_4Ch->f02;
    } else if (local_4Ch->f02 < local_3Ce * 2) {
        local_44c->fD8 = 96;
        local_44c->fD9 = 8;
        local_44c->fDA = 128;
        local_44c->fDC = 16;
        local_44c->fDD = 8;
        local_44c->fDE = 128;
        local_40e = 0x1000 / local_3Ce * (local_4Ch->f02 - local_3Ce);
    } else if (local_4Ch->f02 < 9) {
        local_44c->fD8 = 16;
        local_44c->fD9 = 8;
        local_44c->fDA = 128;
        local_44c->fDC = 16;
        local_44c->fDD = 8;
        local_44c->fDE = 128;
        local_40e = 0;
    } else {
        local_44c->fD8 = 16;
        local_44c->fD9 = 8;
        local_44c->fDA = 128;
        local_44c->fDC = 0;
        local_44c->fDD = 0;
        local_44c->fDE = 0;
        local_40e = (local_4Ch->f02 - 9) * 512;
    }
    D_00C10118 = func_00462DB5(local_44c, local_40e);
    if (local_4Ch->f02 >= local_4Ch->f1C) {
        local_4Ch->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4Ch->f0C += local_4Ch->f0E;
        local_4Ch->f18 += local_4Ch->f1A;
        local_4Ch->f1A += local_4Ch->f1A >> 4;
        local_4Ch->f02++;
    }
}

/* @draft 0x00462DB5 ff7 func_00462DB5 */
S_0044246C_m50 *func_00462DB5(S_00462A77_m44 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    local_4i += 3;
    local_4i = func_00462E11(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x00462E11 ff7 func_00462E11 */
int *func_00462E11(S_00462A77_m44 *arg0, int arg1, int *arg2, int arg3)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    S_00462E11_mC *local_Ch;
    S_00462E11_m8 *local_8g;
    int local_4i;

    local_1Ck = *arg2;
    local_4i = 14 - arg0->f08;
    local_8g = (S_00462E11_m8 *)((int)arg2 + 4);
    local_Ch = (S_00462E11_mC *)arg0->f0C;
    for (local_10c = 0; local_10c < local_1Ck; local_10c++, local_8g++) {
        *(Block8 *)((char *)arg0 + 96) = *(Block8 *)((char *)arg1 + local_8g->f00);
        *(Block8 *)((char *)arg0 + 104) = *(Block8 *)((char *)arg1 + local_8g->f02);
        *(Block8 *)((char *)arg0 + 112) = *(Block8 *)((char *)arg1 + local_8g->f04);
        *(Block8 *)((char *)arg0 + 120) = *(Block8 *)((char *)arg1 + local_8g->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 96), (P_00A488B4 *)((int)arg0 + 104), (P_00A488B4 *)((int)arg0 + 112));
        func_006674CD();
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 120));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            local_14d = local_8g->f08 & 0xff;
            if (local_14d) {
                local_18f = 0x1000 - local_14d * 32;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 216), local_18f, (P_00A76A28 *)((int)arg0 + 208));
                func_00662E1F(arg0->fDC, arg0->fDD, arg0->fDE);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 208), arg3, (P_00A76A28 *)((int)local_Ch + 4));
            } else {
                local_Ch->f04 = 0;
            }
            local_14d = local_8g->f0C & 0xff;
            if (local_14d) {
                local_18f = 0x1000 - local_14d * 32;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 216), local_18f, (P_00A76A28 *)((int)arg0 + 208));
                func_00662E1F(arg0->fDC, arg0->fDD, arg0->fDE);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 208), arg3, (P_00A76A28 *)((int)local_Ch + 12));
            } else {
                local_Ch->f0C = 0;
            }
            local_14d = local_8g->f10 & 0xff;
            if (local_14d) {
                local_18f = 0x1000 - local_14d * 32;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 216), local_18f, (P_00A76A28 *)((int)arg0 + 208));
                func_00662E1F(arg0->fDC, arg0->fDD, arg0->fDE);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 208), arg3, (P_00A76A28 *)((int)local_Ch + 20));
            } else {
                local_Ch->f14 = 0;
            }
            local_14d = local_8g->f14 & 0xff;
            if (local_14d) {
                local_18f = 0x1000 - local_14d * 32;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 216), local_18f, (P_00A76A28 *)((int)arg0 + 208));
                func_00662E1F(arg0->fDC, arg0->fDD, arg0->fDE);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 208), arg3, (P_00A76A28 *)((int)local_Ch + 28));
            } else {
                local_Ch->f1C = 0;
            }
            local_Ch->f00 = local_Ch->f00 & 0xffffff | 0x8000000;
            *(u8 *)((char *)local_Ch + 7) = 58;
            func_00669EEE((S_00669EEE_m64 *)local_Ch);
        }
    }
    arg0->f0C = (S_00441CD3_m80 *)local_Ch;
    return (int *)local_8g;
}

/* @draft 0x0046321E ff7 func_0046321E */
void func_0046321E(void)
{
    S_0046321E_m4 *local_4i;

    local_4i = (S_0046321E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E30CC = local_4i->f02 | 0x8000;
    D_007E30CE = local_4i->f1A;
    D_007E30C0 = func_00688985(0, D_00A32FD8);
    D_007E30C4 = func_00688945(0, D_00A32FD8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, -(local_4i->f18 >> 4));
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007E30C0, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 8) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x004632FE ff7 func_004632FE */
void func_004632FE(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004632FE_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_004632FE_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004632FE_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f0C;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f10;
    local_10a = local_8h;
    local_Cj = local_20g->f14;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_004632FE_m14 *)func_00660AC0(0);
    local_14p->f00 = (int *)D_007E2490;
    func_00666D40();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(4, D_00A32FD8));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(5, D_00A32FD8));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(6, D_00A32FD8));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(7, D_00A32FD8));
    D_00C10118 = func_004635AC(local_14p, D_00BD27D8 + 112, 12, (int)D_00C10118);
    local_14p->f04 = 40;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 24) {
        local_14p->f0A -= (local_20g->f02 - 24) * 10;
    }
    D_00C10118 = func_004635AC(local_14p, D_00BD27D8 + 112, 12, (int)D_00C10118);
    if (local_20g->f02 >= 36) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E >> 6;
        local_20g->f10 += local_20g->f12;
        if (local_20g->f02 < 22) {
            local_20g->f14 += local_20g->f16;
        }
        if (!local_20g->f02) {
            func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_20g + 4)), 539);
        }
        local_20g->f02++;
    }
}

/* @draft 0x004635AC ff7 func_004635AC */
S_0044246C_m50 *func_004635AC(S_004632FE_m14 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_004635AC_m48 *local_48j;
    int unused_44c;
    S_004635AC_m40 *local_40i;
    int local_3Ci;
    S_004635AC_m38 *local_38f;
    S_004635AC_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_004635AC_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_004635AC_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_004635AC_m40 *)func_00666D07();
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
    local_48j = (S_004635AC_m48 *)local_40i;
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
    local_28b = (S_004635AC_m28 *)local_48j;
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
    local_34 = (S_004635AC_m34 *)local_28b;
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
    return (S_0044246C_m50 *)local_34;
}

#include "game.h"

/* @draft 0x00569610 ff7 func_00569610 */
void func_00569610(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6F6A0) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089EEE8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/lv4jibak", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6F6A0, local_18e);
    }
}

/* @draft 0x005696A0 ff7 func_005696A0 */
void func_005696A0(int arg0, int arg1)
{
    func_00569610();
    func_005696BA(arg0, arg1);
}

/* @draft 0x005696BA ff7 func_005696BA */
void func_005696BA(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFCAE(arg0, arg1, 1, (int)func_00569722);
    D_00B6D5B6 = 0;
    D_00B6D5A8 = 0;
    func_005BFF63(32, func_005C00A2(arg0), 278);
}

/* @draft 0x00569722 ff7 func_00569722 */
void func_00569722(int arg0, int arg1)
{
    S_00569722_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    S_00569722_m14 *local_14e;
    int local_10c;
    int local_Ch;
    S_00569722_m8 *local_8g;
    int local_4i;

    local_20k = (S_00569722_m20 *)(func_005BEBC0((int)func_00569C1B) * 32 + (int)&D_00BECDC8[0].f00);
    local_14e = (S_00569722_m14 *)func_00660AC0(0);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_20k + 4));
    local_4i = D_00BD2828[arg0].f12 + 224;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_20k->f0C = local_4i;
    local_20k->f0E = (local_4i << 12) / 300;
    local_20k->f10 = D_00B6D5A8;
    local_20k->f12 = 0;
    local_20k->f14 = 0;
    local_20k->f16 = arg0;
    local_8g = (S_00569722_m8 *)(D_00B6D5A8 * 0x57c + (int)D_00B6D5B8);
    D_00B6D5A8++;
    if (!D_00B6D5B6) {
        func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)&D_00B6D5B0);
        D_00B6D5B2 = 0;
        D_00B6D5B6 = 1;
    }
    local_18g = rand();
    local_8g->f14 = local_20k->f04 - D_00B6D5B0;
    local_8g->f18 = 0;
    local_8g->f1C = local_20k->f08 - D_00B6D5B4;
    if (local_18g & 1) {
        local_8g->f24 = -local_8g->f1C;
        local_8g->f2C = local_8g->f14;
    } else {
        local_8g->f24 = local_8g->f1C;
        local_8g->f2C = -local_8g->f14;
    }
    local_8g->f28 = 0;
    local_1Cl = func_00663370((P_00A21A58 *)((int)local_8g + 20), (P_00A21A58 *)((int)local_8g + 20));
    func_00663370((P_00A21A58 *)((int)local_8g + 36), (P_00A21A58 *)((int)local_8g + 36));
    local_1Cl = func_006631F6(local_1Cl);
    local_14e->f60 = local_18g % 140 + 200;
    local_Ch = local_4i / 3;
    local_14e->f64 = local_Ch + local_18g % local_Ch;
    local_14e->f78 = 0x1000 / (local_18g % 12 + 16);
    local_14e->f68 = local_14e->f78;
    *(Block8 *)((char *)local_14e + 16) = *(Block8 *)&D_00B6D5B0;
    *(Block8 *)((char *)local_14e + 24) = *(Block8 *)((char *)local_20k + 4);
    local_14e->fCC = local_8g->f14 * local_14e->f60 >> 12;
    local_14e->fD0 = 0;
    local_14e->fD4 = local_8g->f1C * local_14e->f60 >> 12;
    *(Block16 *)((char *)local_14e + 220) = *(Block16 *)((char *)local_8g + 36);
    local_10c = local_1Cl / local_14e->f60 + 1;
    if (local_10c > 32) {
        local_10c = 32;
    }
    local_8g->f04 = local_10c;
    local_10c++;
    *(Block8 *)((char *)local_8g + 60) = *(Block8 *)((char *)local_14e + 16);
    for (local_Ch = 1; local_Ch < local_10c; local_Ch++) {
        local_14e->f10 += local_14e->fCC;
        local_14e->f14 += local_14e->fD4;
        local_1Cl = func_00661FF8(local_14e->f68) * local_14e->f64 >> 12;
        local_14e->f20 = local_14e->f10 + (local_14e->fDC * local_1Cl >> 12);
        local_14e->f22 = 0;
        local_14e->f24 = local_14e->f14 + (local_14e->fE4 * local_1Cl >> 12);
        *(Block8 *)((char *)local_8g + local_Ch * 28 + 60) = *(Block8 *)((char *)local_14e + 32);
        local_14e->fBC = local_14e->f20 - *(s16 *)((char *)local_8g + (local_Ch - 1) * 28 + 60);
        local_14e->fC0 = 0;
        local_14e->fC4 = local_14e->f24 - *(s16 *)((char *)local_8g + (local_Ch - 1) * 28 + 64);
        func_00663370((P_00A21A58 *)((int)local_14e + 188), (P_00A21A58 *)((int)local_14e + 188));
        *(int *)((char *)local_8g + local_Ch * 28 + 84) = func_005D31B0((P_00A97BB4 *)D_0089EF10, (P_00A97BB4 *)((int)local_14e + 188), (P_00A21A58 *)((int)local_14e + 236));
        *(Block16 *)((char *)local_8g + local_Ch * 28 + 68) = *(Block16 *)((char *)local_14e + 236);
        local_14e->f68 += local_14e->f78;
    }
    *(Block16 *)((char *)local_8g + 68) = *(Block16 *)((char *)local_8g + 96);
    local_8g->f54 = local_8g->f70;
}

/* @draft 0x00569C1B ff7 func_00569C1B */
void func_00569C1B(void)
{
    S_00569C1B_m28 *local_28k;
    S_00569C1B_m24 *local_24i;
    int local_20f;
    int local_1Cg;
    P_00A21A58 *local_18e;
    int local_14c;
    int local_10a;
    S_0056A308_C *local_Ci;
    int unused_8k;
    int local_4i;

    local_28k = (S_00569C1B_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ci = (S_0056A308_C *)(local_28k->f10 * 0x57c + (int)D_00B6D5B8);
    local_18e = func_00660AC0(0);
    switch (local_28k->f14) {
    case 0:
        local_Ci->f08 = 0;
        local_4i = local_28k->f02 * 0x60606;
        if (local_28k->f02 >= 7) {
            local_28k->f14 = 1;
        }
        break;
    case 1:
        local_Ci->f08 = 0;
        local_4i = 0x303030;
        if (local_28k->f02 >= 11) {
            local_28k->f14 = 2;
        }
        break;
    case 2:
        local_Ci->f08 = local_28k->f02 - 11;
        local_4i = 0x303030;
        if (local_Ci->f04 == local_Ci->f08) {
            local_28k->f14 = 3;
            local_28k->f12 = local_28k->f02 + 4;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_28k + 4)), 250);
        }
        break;
    case 3:
        if (!D_00DB2454) {
            local_14c = local_28k->f0C;
            local_1Cg = local_14c * 2;
            for (local_10a = 0; local_10a < 2; local_10a++) {
                local_24i = (S_00569C1B_m24 *)(func_005BEBC0((int)func_00569F4A) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_24i + 4) = *(Block8 *)((char *)local_28k + 4);
                local_24i->f04 += rand() % local_1Cg - local_14c;
                local_24i->f06 += rand() % local_1Cg - local_14c;
                local_24i->f08 += rand() % local_1Cg - local_14c;
                local_20f = rand() % 0x1000 + 0x800;
                local_24i->f0C = local_28k->f0E * local_20f >> 12;
            }
        }
        if (local_28k->f02 >= local_28k->f12) {
            local_28k->f14 = 4;
            local_28k->f12 += 5;
        }
        break;
    case 4:
        if (local_28k->f02 >= local_28k->f12) {
            local_28k->f14 = 5;
        }
        break;
    case 5:
        if (!D_00DB2454) {
            func_005C00C8(local_28k->f16);
            local_28k->f14 = 6;
            local_28k->f12 += 8;
        }
        break;
    case 6:
        if (local_28k->f02 >= local_28k->f12) {
            local_28k->f00 = 0xffff;
        }
    }
    if (local_Ci->f04 != local_Ci->f08) {
        func_0056A308((S_0056A554_8 *)local_18e, local_Ci, local_4i);
        if (local_28k->f14 == 2) {
            func_0056A019((S_0056A019_8 *)local_18e, local_Ci);
        }
    }
    if (D_00DB2454) {
    } else {
        local_28k->f02++;
    }
}

/* @draft 0x00569F4A ff7 func_00569F4A */
void func_00569F4A(void)
{
    S_00569F4A_m4 *local_4i;

    local_4i = (S_00569F4A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EF3C = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0C, -(local_4i->f0C >> 3));
    D_0089EF30 = func_00688985(1, D_00B6F6A0);
    D_0089EF34 = func_00688945(1, D_00B6F6A0);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EF30, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 11) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x0056A019 ff7 func_0056A019 */
void func_0056A019(S_0056A019_8 *arg0, S_0056A308_C *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_0056A019_m4 *local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_4i = (S_0056A019_m4 *)func_00666D07();
    local_10i = arg1->f08;
    for (local_8e = 0; local_8e < 40; local_8e++) {
        arg0->fBC = rand() % 0x1000 - 0x800;
        arg0->fC0 = -(rand() % 0x800);
        arg0->fC4 = rand() % 0x1000 - 0x800;
        arg0->fCC = -arg0->fC0 - arg0->fC4;
        arg0->fD0 = arg0->fBC - arg0->fC4;
        arg0->fD4 = arg0->fBC + arg0->fC0;
        func_00663370((P_00A21A58 *)((int)arg0 + 188), (P_00A21A58 *)((int)arg0 + 188));
        func_00663370((P_00A21A58 *)((int)arg0 + 204), (P_00A21A58 *)((int)arg0 + 204));
        local_Cd = rand() % 180 + 400;
        *(Block8 *)((char *)arg0 + 16) = *(Block8 *)((char *)arg1 + local_10i * 28 + 60);
        arg0->f10 += arg0->fBC * local_Cd >> 12;
        arg0->f12 += arg0->fC0 * local_Cd >> 12;
        arg0->f14 += arg0->fC4 * local_Cd >> 12;
        local_Cd >>= 3;
        *(Block8 *)((char *)arg0 + 24) = *(Block8 *)((char *)arg1 + local_10i * 28 + 60);
        arg0->f18 += arg0->fCC * local_Cd >> 12;
        arg0->f1A += arg0->fD0 * local_Cd >> 12;
        arg0->f1C += arg0->fD4 * local_Cd >> 12;
        arg0->f08 = func_006678B3((P_00A9D7E0 *)((int)arg0 + 16), (P_00A488B4 *)((int)arg0 + 24), (P_00A488B4 *)((int)arg1 + local_10i * 28 + 60), (int)arg0 + 4, (int *)((int)arg0 + 12));
        local_4i->f04 = 0x2030a;
        local_4i->f0C = arg0->fBC & 0x1f1f3f;
        local_4i->f14 = 0xe0e24;
        local_4i->f00 = local_4i->f00 & 0xffffff | 0x6000000;
        *(u8 *)((char *)local_4i + 7) = 50;
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    D_00C10118 = (S_0044246C_m50 *)local_4i;
}

/* @draft 0x0056A308 ff7 func_0056A308 */
void func_0056A308(S_0056A554_8 *arg0, S_0056A308_C *arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    func_0056A554(arg0, (S_0056A554_C *)((int)arg1 + arg1->f08 * 28 + 60), 26);
    for (local_4i = arg1->f08; local_4i < arg1->f04; local_4i++) {
        local_8 = local_4i + 1;
        for (local_Cb = 0; local_Cb < 4; local_Cb++) {
            *(int *)((char *)arg0 + local_Cb * 4 + 80) = *(int *)((char *)arg0 + local_Cb * 4 + 64);
            *(int *)((char *)arg0 + local_Cb * 4 + 284) = *(int *)((char *)arg0 + local_Cb * 4 + 252);
            *(int *)((char *)arg0 + local_Cb * 4 + 300) = *(int *)((char *)arg0 + local_Cb * 4 + 268);
        }
        arg0->f60 = arg0->f08;
        func_0056A554(arg0, (S_0056A554_C *)((int)arg1 + local_8 * 28 + 60), 26);
        func_0056A40C(arg0, (int)arg1 + local_8 * 28 + 60, arg2);
    }
}

/* @draft 0x0056A40C ff7 func_0056A40C */
void func_0056A40C(S_0056A554_8 *arg0, int arg1, int arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_0056A40C_m4 *local_4i;

    local_10i = arg0->f60 + arg0->f08 >> 1 >> 2;
    if (local_10i < 0) {
    } else {
        local_4i = (S_0056A40C_m4 *)func_00666D07();
        for (local_8e = 0; local_8e < 4; local_8e++) {
            local_Cd = local_8e + 1 & 3;
            local_4i->f08 = *(int *)((char *)arg0 + local_8e * 4 + 64);
            local_4i->f0C = *(int *)((char *)arg0 + local_Cd * 4 + 64);
            local_4i->f10 = *(int *)((char *)arg0 + local_8e * 4 + 80);
            local_4i->f14 = *(int *)((char *)arg0 + local_Cd * 4 + 80);
            local_4i->f04 = arg2;
            local_4i->f00 = local_4i->f00 & 0xffffff | 0x5000000;
            *(u8 *)((char *)local_4i + 7) = 42;
            func_00666A17(*(int *)((char *)arg0 + local_8e * 4 + 252), *(int *)((char *)arg0 + local_8e * 4 + 268), *(int *)((char *)arg0 + local_Cd * 4 + 252), *(int *)((char *)arg0 + local_Cd * 4 + 268), *(int *)((char *)arg0 + local_8e * 4 + 284), *(int *)((char *)arg0 + local_8e * 4 + 300), *(int *)((char *)arg0 + local_Cd * 4 + 284), *(int *)((char *)arg0 + local_Cd * 4 + 300));
            func_00669EEE((S_00669EEE_m64 *)local_4i);
        }
    }
}

/* @draft 0x0056A554 ff7 func_0056A554 */
void func_0056A554(S_0056A554_8 *arg0, S_0056A554_C *arg1, int arg2)
{
    int local_10i;
    int local_Cd;
    S_005BA91C_m1C *local_8e;
    int unused_4m;

    func_005D3261(arg1->f18, (S_005D3261_C *)((int)arg0 + 128), (S_005D3261_10 *)((int)arg1 + 8));
    arg0->f92 = arg1->f00;
    arg0->f96 = arg1->f02;
    arg0->f9A = arg1->f04;
    arg0->f10 = 0;
    arg0->f12 = -arg2;
    arg0->f14 = 0;
    arg0->f18 = arg2;
    arg0->f1A = 0;
    arg0->f1C = 0;
    arg0->f20 = 0;
    arg0->f22 = arg2;
    arg0->f24 = 0;
    arg0->f28 = -arg2;
    arg0->f2A = 0;
    arg0->f2C = 0;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)((int)arg0 + 128), (S_00660E0B_8 *)((int)arg0 + 158));
    func_00663133((S_00663133_8 *)((int)arg0 + 158));
    func_006631C7((S_00660E0B_8 *)((int)arg0 + 158));
    func_00666D40();
    arg0->f08 = func_006679D7((P_00A2AB88 *)((int)arg0 + 16), (S_006672BF_C *)((int)arg0 + 24), (S_006672BF_10 *)((int)arg0 + 32), (S_006672BF_14 *)((int)arg0 + 40), (int *)((int)arg0 + 64), (int *)((int)arg0 + 68), (int *)((int)arg0 + 72), (int *)((int)arg0 + 76), (int)&local_Cd, (int *)(int)&local_10i);
    local_8e = func_00666A75(0);
    arg0->fFC = local_8e->f08;
    arg0->f10C = local_8e->f0C;
    local_8e = func_00666A75(1);
    arg0->f100 = local_8e->f08;
    arg0->f110 = local_8e->f0C;
    local_8e = func_00666A75(2);
    arg0->f104 = local_8e->f08;
    arg0->f114 = local_8e->f0C;
    local_8e = func_00666A75(3);
    arg0->f108 = local_8e->f08;
    arg0->f118 = local_8e->f0C;
}

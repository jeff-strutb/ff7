#include "game.h"

/* @draft 0x00568CA0 ff7 func_00568CA0 */
void func_00568CA0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6D5A0) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089EE88;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/mytyg", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6D5A0, local_18e);
    }
}

/* @draft 0x00568D30 ff7 func_00568D30 */
void func_00568D30(int arg0, int arg1)
{
    func_00568CA0();
    func_00568D4A(arg0, arg1);
}

/* @draft 0x00568D4A ff7 func_00568D4A */
void func_00568D4A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFCAE(arg0, arg1, 3, (int)func_00568D9F);
    func_005BFF63(32, func_005C00A2(arg0), 368);
}

/* @draft 0x00568D9F ff7 func_00568D9F */
void func_00568D9F(int arg0)
{
    S_00568D9F_m8 *local_8a;
    int local_4i;

    local_8a = (S_00568D9F_m8 *)(func_005BEBC0((int)func_00568E3D) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_4i = D_00BD2828[arg0].f12 + 224;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_8a->f18 = local_4i;
    local_8a->f1A = D_00BD2828[arg0].f160;
    local_8a->f1C = arg0;
}

/* @draft 0x00568E3D ff7 func_00568E3D */
void func_00568E3D(void)
{
    S_00568E3D_m1C *local_1Ck;
    S_00568E3D_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_1Ck = (S_00568E3D_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_1Ck->f02 >= 1 && (local_1Ck->f02 <= 44 && local_1Ck->f02 & 1)) {
            local_8g = local_1Ck->f18;
            local_Ch = local_8g * 2;
            local_10c = (local_8g << 12) / 350;
            for (local_4i = 0; local_4i < 3; local_4i++) {
                local_18f = (S_00568E3D_m18 *)(func_005BEBC0((int)func_0056953C) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f04 += rand() % local_Ch - local_8g;
                local_18f->f06 = -(rand() % local_8g);
                local_18f->f08 += rand() % local_Ch - local_8g;
                local_14d = rand();
                local_18f->f0E = local_14d % 90 + 50;
                local_18f->f18 = local_14d % 0x1000 + 0x800;
                local_18f->f18 = local_18f->f18 * local_10c >> 12;
            }
        }
        if (local_1Ck->f02 >= 2 && (local_1Ck->f02 <= 18 && !(local_1Ck->f02 % 6))) {
            local_18f = (S_00568E3D_m18 *)(func_005BEBC0((int)func_00569353) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f0C = 0;
            local_18f->f0E = rand() % 48 + 100;
            local_18f->f10 = local_18f->f0E * local_1Ck->f02;
            local_18f->f12 = rand() % 48 + 20;
            local_18f->f14 = 0;
            local_18f->f16 = -(rand() % 32 + 70);
            local_18f->f18 = 0;
            local_18f->f1A = (local_1Ck->f18 << 12) / 750 / 3;
        }
        if (local_1Ck->f02 == 26) {
            local_18f = (S_00568E3D_m18 *)(func_005BEBC0((int)func_0056916E) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f0C = local_1Ck->f1A;
            local_18f->f10 = local_1Ck->f18;
            local_18f->f18 = 0;
            local_18f->f1A = (local_1Ck->f18 << 12) / 700 / 10;
        }
        if (local_1Ck->f02 == 48) {
            func_005C00C8(local_1Ck->f1C);
        }
        if (local_1Ck->f02 >= 55) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x0056916E ff7 func_0056916E */
void func_0056916E(void)
{
    s16 local_48j[2];
    s16 local_44g;
    S_0056916E_m40 *local_40i;
    s16 local_3Ci[2];
    s16 local_38f;
    int local_34[4];
    int local_24e[1];
    int local_20c[2];
    int unused_18l;
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_40i = (S_0056916E_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_48j[0] = 0;
    local_48j[1] = local_40i->f0C;
    local_44g = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_48j, (S_00663133_8 *)(int)local_34);
    local_3Ci[0] = 0;
    local_3Ci[1] = 0;
    local_38f = -local_40i->f10;
    func_006616C7((S_005D2B8F_C *)(int)local_34, (P_009E5084 *)(int)local_3Ci, (S_006616C7_10 *)(int)(char *)((char *)local_24e + 2));
    *(int *)((char *)local_24e + 2) += local_40i->f04;
    *(int *)((char *)local_20c + 2) += local_40i->f06;
    *(int *)((char *)local_20c + 6) += local_40i->f08;
    local_8h = local_40i->f18;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34, (S_00660E0B_8 *)(int)local_34);
    func_00663133((S_00663133_8 *)(int)local_34);
    func_006631C7((S_00660E0B_8 *)(int)local_34);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(0, D_00B6D5A0);
    local_14a->f04 = 8;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    if (local_40i->f02 >= 8) {
        local_14a->f0A -= (local_40i->f02 - 8) * 16;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_40i->f02 >= 16) {
        local_40i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_40i->f18 += local_40i->f1A;
        local_40i->f02++;
    }
}

/* @draft 0x00569353 ff7 func_00569353 */
void func_00569353(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_00569353_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_00569353_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = local_38e->f0C;
    local_40k[1] = local_38e->f10;
    local_3Ck = local_38e->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f18;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(1, D_00B6D5A0);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_38e->f02 >= 2) {
        local_14p->f0A = (local_38e->f02 - 2) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 10) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f0C += local_38e->f0E;
        local_38e->f10 += local_38e->f12;
        local_38e->f14 += local_38e->f16;
        local_38e->f18 += local_38e->f1A;
        local_38e->f02++;
    }
}

/* @draft 0x0056953C ff7 func_0056953C */
void func_0056953C(void)
{
    S_0056953C_m4 *local_4i;

    local_4i = (S_0056953C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EEB4 = local_4i->f02 * 32;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, -(local_4i->f18 >> 4));
    D_0089EEC0 = func_00428470(1, D_0099F688);
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_0089EEB0, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= local_4i->f0E;
        local_4i->f02++;
    }
}

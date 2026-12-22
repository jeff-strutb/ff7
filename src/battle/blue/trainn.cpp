#include "game.h"

/* @draft 0x00574330 ff7 func_00574330 */
void func_00574330(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B99924) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A1E80;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("BLUE/TRAINN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B99924, local_18e);
    }
}

/* @draft 0x005743C0 ff7 func_005743C0 */
void func_005743C0(int arg0, int arg1)
{
    func_005743D5(arg0, arg1);
}

/* @draft 0x005743D5 ff7 func_005743D5 */
void func_005743D5(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_00574330();
    func_005BEBC0((int)func_0057442E);
    D_00B99920 = arg0;
    func_005BFF63(32, func_005C00A2(arg0), 160);
}

/* @draft 0x0057442E ff7 func_0057442E */
void func_0057442E(void)
{
    S_0057442E_m10 *local_10i;
    S_0057442E_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_0057442E_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i->f00 = 0xffff;
    local_10i = (S_0057442E_m10 *)(func_005BEBC0((int)func_0057458C) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B99920, (S_005BFE39_C *)((int)local_10i + 4));
    local_10i->f06 = 0xfc80;
    local_4i = 0x6c0;
    local_8e = local_4i << 12;
    local_10i->f0C = 0;
    local_10i->f0E = 0xffd8;
    local_10i->f10 = 0;
    local_10i->f12 = 8;
    local_10i->f14 = 0;
    local_10i->f16 = 0xffd8;
    local_10i->f18 = 0;
    local_10i->f1A = local_8e / 750 / 18;
    local_Cd = (S_0057442E_mC *)(func_005BEBC0((int)func_00574871) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_4i = 720;
    local_8e = local_4i << 12;
    local_Cd->f0C = 0;
    local_Cd->f0E = 40;
    local_Cd->f10 = 0;
    local_Cd->f12 = 0xfff8;
    local_Cd->f14 = 0;
    local_Cd->f16 = 40;
    local_Cd->f18 = 0;
    local_Cd->f1A = local_8e / 750 / 18;
}

/* @draft 0x0057458C ff7 func_0057458C */
void func_0057458C(void)
{
    s16 local_48j[2];
    s16 local_44g;
    S_0057458C_m40 *local_40i;
    int local_3Ci;
    int local_38c[4];
    int local_28e[2];
    int local_20b[2];
    S_005D1B14_8 *local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    s16 local_4i;

    local_40i = (S_0057458C_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_48j[0] = local_40i->f0C;
    local_48j[1] = local_40i->f10;
    local_44g = local_40i->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_48j, (S_00663133_8 *)(int)local_38c);
    *(int *)((char *)local_28e + 2) = local_40i->f04;
    *(int *)((char *)local_28e + 6) = local_40i->f06;
    *(int *)((char *)local_20b + 2) = local_40i->f08;
    local_Cj = local_40i->f18;
    local_10n = local_Cj;
    local_14a = local_10n;
    func_00662E50((S_005D2B8F_C *)(int)local_38c, (P_00A97BB4 *)(int)&local_14a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_38c, (S_00660E0B_8 *)(int)local_38c);
    func_00663133((S_00663133_8 *)(int)local_38c);
    func_006631C7((S_00660E0B_8 *)(int)local_38c);
    local_18c = (S_005D1B14_8 *)D_00B99910;
    local_18c->f00 = func_00688905(0, D_00B99924);
    local_18c->f04 = 8;
    local_18c->f08 = 0;
    local_18c->f0A = 128;
    local_18c->f0C = 32;
    local_18c->f0E = 0;
    if (local_40i->f02 >= 44) {
        local_18c->f0A -= (local_40i->f02 - 44) * 10;
        if (local_18c->f0A < 0) {
            local_18c->f0A = 0;
        }
    }
    D_00C10118 = func_005D1B14(local_18c, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_40i->f02 < 8) {
        D_00BF7579 = 48;
        D_00BF7578 = D_00BF7579;
        D_00BF757A = 0;
        local_4i = local_40i->f02 * 384;
    } else if (local_40i->f02 >= 52) {
        local_4i = 0xc00 - (local_40i->f02 - 52) * 384;
        if (local_4i < 0) {
            local_4i = 0;
        }
    } else {
        local_4i = 0xc00;
    }
    if (local_40i->f02 >= 60) {
        local_4i = 0;
        D_00BF7579 = local_4i;
        D_00BF7578 = D_00BF7579;
        local_40i->f00 = 0xffff;
    }
    D_00BF757C = local_4i;
    if (D_00DB2454) {
    } else {
        if (local_40i->f02 == 49) {
            for (local_3Ci = 0; local_3Ci < 10; local_3Ci++) {
                if (D_00B99920 & 1 << local_3Ci) {
                    func_005C00C8(local_3Ci);
                }
            }
        }
        local_40i->f0C += local_40i->f0E;
        local_40i->f10 += local_40i->f12;
        local_40i->f14 += local_40i->f16;
        if (local_40i->f02 < 18) {
            local_40i->f18 += local_40i->f1A;
        }
        local_40i->f02++;
    }
}

/* @draft 0x00574871 ff7 func_00574871 */
void func_00574871(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_00574871_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_00574871_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14p = (S_005D1B14_8 *)D_00B99910;
    local_14p->f00 = func_00688905(0, D_00B99924);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_38e->f02 >= 44) {
        local_14p->f0A -= (local_38e->f02 - 44) * 10;
        if (local_14p->f0A < 0) {
            local_14p->f0A = 0;
        }
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 60) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f0C += local_38e->f0E;
        local_38e->f10 += local_38e->f12;
        local_38e->f14 += local_38e->f16;
        if (local_38e->f02 < 18) {
            local_38e->f18 += local_38e->f1A;
        }
        local_38e->f02++;
    }
}

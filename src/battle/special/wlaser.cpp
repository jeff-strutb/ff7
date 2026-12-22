#include "game.h"

/* @draft 0x00538FB0 ff7 func_00538FB0 */
void func_00538FB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B56724) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_00899188;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/WLASER", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B56724, local_18e);
    }
}

/* @draft 0x00539040 ff7 func_00539040 */
void func_00539040(int arg0, int arg1)
{
    func_00539055(arg0, arg1);
}

/* @draft 0x00539055 ff7 func_00539055 */
void func_00539055(int arg0, int arg1)
{
    func_00538FB0();
    func_005BFCAE(arg0, arg1, 4, (int)func_00539087);
    func_00430CA2(58, arg1, 0);
}

/* @draft 0x00539087 ff7 func_00539087 */
void func_00539087(int arg0, s16 arg1)
{
    S_00539087_m4 *local_4i;

    local_4i = (S_00539087_m4 *)(func_005BEBC0((int)func_005390E4) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x005390E4 ff7 func_005390E4 */
void func_005390E4(void)
{
    int unused_48c[13];
    S_005390E4_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    int unused_8n;
    S_005390E4_m4 *local_4i;

    local_4i = (S_005390E4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            for (local_Cg = 6; local_Cg < 8; local_Cg++) {
                local_14g = (S_005390E4_m14 *)(func_005BEBC0((int)func_00539500) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_4i->f1E, *(s8 *)((char *)D_00BD2828 + local_4i->f1E * 6892 + local_Cg + 43), (P_00BADF18 *)((int)local_14g + 4));
                local_14g->f0C = local_4i->f0C;
                local_14g->f0E = local_4i->f0E;
                local_14g->f10 = local_4i->f10;
            }
        }
        if (local_4i->f02 >= 4 && local_4i->f02 < 8) {
            local_14g = (S_005390E4_m14 *)(func_005BED02((int)func_005393F2) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f0C + rand() % 800 + (-400);
            local_14g->f06 = local_4i->f0E + rand() % 800 + (-400);
            local_14g->f08 = local_4i->f10 + rand() % 800 + (-400);
            local_14g->f16 = 0;
        }
        if (local_4i->f02 >= 8 && local_4i->f02 < 16) {
            local_14g = (S_005390E4_m14 *)(func_005BED02((int)func_005393F2) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14g->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
            local_14g->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14g->f16 = 1;
            local_14g = (S_005390E4_m14 *)(func_005BED02((int)func_005393F2) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14g->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
            local_14g->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14g->f16 = 2;
        }
        if (local_4i->f02 == 10) {
            func_005C00C8(local_4i->f1C);
            func_00430CA2(250, local_4i->f1C, 0);
        }
        local_4i->f02++;
        if (local_4i->f02 == 35) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005393F2 ff7 func_005393F2 */
void func_005393F2(void)
{
    S_005393F2_m4 *local_4i;

    local_4i = (S_005393F2_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008991D8 = func_00688985(D_008991E8[local_4i->f16], D_00B56724);
    if (local_4i->f16 != 1) {
        D_008991DC = func_00688945(D_008991E8[local_4i->f16], D_00B56724);
    } else {
        D_008991DC = func_00428470(3, D_0099F688);
    }
    D_008991E4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008991D8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_008991D8) {
        local_4i->f02++;
        if (local_4i->f02 == D_008991D8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00539500 ff7 func_00539500 */
void func_00539500(void)
{
    int local_80j[4];
    int local_70[2];
    int local_68h[2];
    s16 local_60e[2];
    s16 local_5Cf;
    S_00539500_m58 *local_58d;
    int local_54a[8];
    int local_34c[8];
    s16 local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_58d = (S_00539500_m58 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008991F8 = func_00688985(0, D_00B56724);
    D_008991FC = func_00688945(0, D_00B56724);
    local_60e[0] = local_58d->f0C - local_58d->f04;
    local_60e[1] = local_58d->f0E - local_58d->f06;
    local_5Cf = local_58d->f10 - local_58d->f08;
    local_14a = func_006631F6(local_60e[0] * local_60e[0] + local_60e[1] * local_60e[1] + local_5Cf * local_5Cf);
    func_005D2B8F((P_00A76A1C *)(int)local_60e, (S_005D2B8F_C *)(int)local_54a);
    func_0066239E((P_00B3F1F0 *)D_00899208, (S_00663133_8 *)(int)local_80j);
    func_00661AF5((S_005D2B8F_C *)(int)local_54a, (S_005D2B8F_C *)(int)local_80j, (S_00663133_8 *)(int)local_80j);
    local_10n = (local_14a << 12) / 0x7d0;
    local_8h = 0x4000;
    local_Cj = local_8h;
    func_00662E50((S_005D2B8F_C *)(int)local_80j, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_70 + 2) = local_58d->f04;
    *(int *)((char *)local_70 + 6) = local_58d->f06;
    *(int *)((char *)local_68h + 2) = local_58d->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_80j, (S_00660E0B_8 *)(int)local_34c);
    func_00663133((S_00663133_8 *)(int)local_34c);
    func_006631C7((S_00660E0B_8 *)(int)local_34c);
    D_00899204 = local_58d->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008991F8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else if (D_008991F8) {
        local_58d->f02++;
        if (local_58d->f02 == D_008991F8->f00->f04) {
            local_58d->f00 = 0xffff;
        }
    }
}

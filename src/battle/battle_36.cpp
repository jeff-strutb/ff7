#include "game.h"

/* @draft 0x005D2EB0 ff7 func_005D2EB0 */
void func_005D2EB0(s16 arg0, S_005D2EB0_C *arg1)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int unused_14o;
    s16 local_10c[2];
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_4i = 0;
    local_18g = 0;
    local_1Cl = local_18g;
    local_20k = local_1Cl;
    for (local_8g = 0; local_8g < 10; local_8g++) {
        if (arg0 & 1 << local_8g) {
            local_4i++;
            func_005D2D70(local_8g, D_00BD2828[local_8g].f2B, (P_00BADF18 *)(int)local_10c);
            local_20k += local_10c[0];
            local_1Cl += local_10c[1];
            local_18g += local_Ch;
        }
    }
    arg1->f00 = local_20k / local_4i;
    arg1->f02 = local_1Cl / local_4i;
    arg1->f04 = local_18g / local_4i;
}

/* @draft 0x005D2F8C ff7 func_005D2F8C */
void func_005D2F8C(s16 arg0, s16 arg1, P_00BADF18 *arg2)
{
    s16 local_30i[2];
    s16 local_2Cg;
    int local_28c[8];
    s16 local_8f[2];
    s16 local_4i;

    local_4i = 0;
    local_8f[0] = local_4i;
    local_8f[1] = arg0 + (rand() % arg1 * 2 - arg1);
    local_30i[1] = 0;
    local_30i[0] = rand() % 800 - 400;
    local_2Cg = rand() % 800 - 400;
    func_0066239E((P_00B3F1F0 *)(int)local_30i, (S_00663133_8 *)(int)local_28c);
    func_006617FF((S_005D2B8F_C *)(int)local_28c, (P_009E5084 *)(int)local_8f, arg2);
}

/* @draft 0x005D301C ff7 func_005D301C */
void func_005D301C(P_009E5084 *arg0, P_009E5084 *arg1, s16 arg2, int arg3)
{
    int local_68j[9];
    int local_44g;
    int local_40i;
    int local_3Ci;
    int unused_38;
    int local_34e[4];
    int local_24b[1];
    int local_20c[2];
    int unused_18k[2];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C(arg0, (P_00A21A58 *)(int)(char *)((char *)local_24b + 2), (int *)(int)local_68j);
    if (arg3) {
        func_00663370((P_00A21A58 *)(int)(char *)((char *)local_24b + 2), (P_00A21A58 *)(int)&local_44g);
        *(int *)((char *)local_24b + 2) += local_44g * arg3 >> 12;
        *(int *)((char *)local_20c + 2) += local_40i * arg3 >> 12;
        *(int *)((char *)local_20c + 6) += local_3Ci * arg3 >> 12;
    }
    func_00662598(arg1, (S_005D2B8F_C *)(int)local_34e);
    local_8h = arg2;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34e, (P_00A97BB4 *)(int)&local_10n);
    func_00663133((S_00663133_8 *)(int)local_34e);
    func_006631C7((S_00660E0B_8 *)(int)local_34e);
}

/* @draft 0x005D30EB ff7 func_005D30EB */
void func_005D30EB(P_009E5084 *arg0, P_009E5084 *arg1, P_00A97BB4 *arg2, int arg3)
{
    int local_58j[9];
    int local_34i;
    int local_30g;
    int local_2Ch;
    int unused_28m;
    int local_24p[4];
    int local_14n[1];
    int local_10l[2];
    int unused_8l[2];

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C(arg0, (P_00A21A58 *)(int)(char *)((char *)local_14n + 2), (int *)(int)local_58j);
    if (arg3) {
        func_00663370((P_00A21A58 *)(int)(char *)((char *)local_14n + 2), (P_00A21A58 *)(int)&local_34i);
        *(int *)((char *)local_14n + 2) += local_34i * arg3 >> 12;
        *(int *)((char *)local_10l + 2) += local_30g * arg3 >> 12;
        *(int *)((char *)local_10l + 6) += local_2Ch * arg3 >> 12;
    }
    func_00662598(arg1, (S_005D2B8F_C *)(int)local_24p);
    func_00662E50((S_005D2B8F_C *)(int)local_24p, arg2);
    func_00663133((S_00663133_8 *)(int)local_24p);
    func_006631C7((S_00660E0B_8 *)(int)local_24p);
}

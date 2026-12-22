#include "game.h"

/* @draft 0x005C6710 ff7 func_005C6710 */
void func_005C6710(S_005C6710_8 *arg0, S_005C6710_C *arg1)
{
    arg0->f00 = arg1->f00;
    arg0->f06 = arg1->f06;
    arg0->f0C = arg1->f0C;
    arg0->f02 = arg1->f02;
    arg0->f08 = arg1->f08;
    arg0->f0E = arg1->f0E;
    arg0->f04 = arg1->f04;
    arg0->f0A = arg1->f0A;
    arg0->f10 = arg1->f10;
    arg0->f12 = arg1->f12;
    arg0->f16 = arg1->f16;
    arg0->f1A = arg1->f1A;
}

/* @draft 0x005C67B5 ff7 func_005C67B5 */
void func_005C67B5(S_00663133_8 *arg0, P_009E5084 *arg1, P_00B3F1F0 *arg2)
{
    int local_4i;

    func_0066239E(arg2, arg0);
    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)D_00BF7CD0);
    func_0066298C(arg1, (P_00A21A58 *)((int)arg0 + 18), (int *)(int)&local_4i);
    arg0->f12 = -arg0->f12;
    arg0->f16 = -arg0->f16;
    arg0->f1A = -arg0->f1A;
}

/* @draft 0x005C6827 ff7 func_005C6827 */
void func_005C6827(S_00663133_8 *arg0, P_009E5084 *arg1, S_005C6827_10 *arg2, P_00A97BB4 *arg3)
{
    s16 local_44i;
    s16 local_40k;
    int local_3Ck;
    int unused_38b;
    s16 local_34f;
    s16 local_30g;
    s16 local_2Cg;
    int unused_28n;
    s16 local_24b;
    s16 local_20c;
    s16 local_1Cc;
    int unused_18k;
    int local_14n;
    int local_10o;
    int local_Ck;
    int unused_8l;
    int local_4i;

    local_14n = arg2->f00 - arg1->f00;
    local_10o = arg2->f02 - arg1->f02;
    local_Ck = arg2->f04 - arg1->f04;
    func_00663370((P_00A21A58 *)(int)&local_14n, (P_00A21A58 *)(int)&local_44i);
    if (local_3Ck == arg3->f08) {
        local_3Ck++;
    }
    func_0066365F((P_00A97BB4 *)(int)&local_44i, arg3, (P_00A21A58 *)(int)&local_14n);
    func_00663370((P_00A21A58 *)(int)&local_14n, (P_00A21A58 *)(int)&local_24b);
    func_0066365F((P_00A97BB4 *)(int)&local_44i, (P_00A97BB4 *)(int)&local_24b, (P_00A21A58 *)(int)&local_14n);
    func_00663370((P_00A21A58 *)(int)&local_14n, (P_00A21A58 *)(int)&local_34f);
    arg0->f00 = local_24b;
    arg0->f02 = local_20c;
    arg0->f04 = local_1Cc;
    arg0->f06 = local_34f;
    arg0->f08 = local_30g;
    arg0->f0A = local_2Cg;
    arg0->f0C = local_44i;
    arg0->f0E = local_40k;
    arg0->f10 = local_3Ck;
    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)D_00BF7CD0);
    func_0066298C(arg1, (P_00A21A58 *)((int)arg0 + 18), (int *)(int)&local_4i);
    arg0->f12 = -arg0->f12;
    arg0->f16 = -arg0->f16;
    arg0->f1A = -arg0->f1A;
}

/* @draft 0x005C6990 ff7 func_005C6990 */
void func_005C6990(S_00663133_8 *arg0, P_009E5084 *arg1, S_005C6990_10 *arg2, P_00A97BB4 *arg3)
{
    s16 local_44i;
    s16 local_40k;
    int local_3Ck;
    int unused_38b;
    s16 local_34f;
    s16 local_30g;
    s16 local_2Cg;
    int unused_28n;
    s16 local_24b;
    s16 local_20c;
    s16 local_1Cc;
    int unused_18k;
    int local_14n;
    int local_10o;
    int local_Ck;
    int unused_8l;
    int local_4i;

    local_14n = arg2->f00 - arg1->f00;
    local_10o = arg2->f02 - arg1->f02;
    local_Ck = arg2->f04 - arg1->f04;
    func_00663370((P_00A21A58 *)(int)&local_14n, (P_00A21A58 *)(int)&local_44i);
    if (local_3Ck == arg3->f08) {
        local_3Ck++;
    }
    func_0066365F((P_00A97BB4 *)(int)&local_44i, arg3, (P_00A21A58 *)(int)&local_14n);
    func_00663370((P_00A21A58 *)(int)&local_14n, (P_00A21A58 *)(int)&local_24b);
    func_0066365F((P_00A97BB4 *)(int)&local_44i, (P_00A97BB4 *)(int)&local_24b, (P_00A21A58 *)(int)&local_14n);
    func_00663370((P_00A21A58 *)(int)&local_14n, (P_00A21A58 *)(int)&local_34f);
    arg0->f00 = local_24b;
    arg0->f02 = local_20c;
    arg0->f04 = local_1Cc;
    arg0->f06 = local_34f;
    arg0->f08 = local_30g;
    arg0->f0A = local_2Cg;
    arg0->f0C = local_44i;
    arg0->f0E = local_40k;
    arg0->f10 = local_3Ck;
    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)D_00BF7CD0);
    func_0066298C(arg1, (P_00A21A58 *)((int)arg0 + 18), (int *)(int)&local_4i);
}

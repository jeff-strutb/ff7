#include "game.h"

/* @draft 0x005D2D70 ff7 func_005D2D70 */
void func_005D2D70(int arg0, int arg1, P_00BADF18 *arg2)
{
    arg2->f00 = (int)*(float *)((char *)D_00BD2828 + arg0 * 6892 + arg1 * 12 + 0xbac);
    arg2->f02 = (int)*(float *)((char *)D_00BD2828 + arg0 * 6892 + arg1 * 12 + 0xbb0);
    arg2->f04 = (int)*(float *)((char *)D_00BD2828 + arg0 * 6892 + arg1 * 12 + 0xbb4);
}

/* @draft 0x005D2DDA ff7 func_005D2DDA */
void func_005D2DDA(S_005D2DDA_8 *arg0, P_00BADF18 *arg1)
{
    int local_20m[8];

    arg1->f00 = arg0->f12 - D_00BEE1F2;
    arg1->f02 = arg0->f16 - D_00BEE1F6;
    arg1->f04 = arg0->f1A - D_00BEE1FA;
    func_00663251((int)D_00BEE1E0, (S_00663133_8 *)(int)local_20m);
    func_006617FF((S_005D2B8F_C *)(int)local_20m, (P_009E5084 *)arg1, arg1);
}

/* @draft 0x005D2E41 ff7 func_005D2E41 */
void func_005D2E41(S_005D2E41_8 *arg0, P_00BADF18 *arg1)
{
    int local_20m[8];

    arg1->f00 = arg0->f12 - D_00BEE1F2;
    arg1->f02 = arg0->f16 - D_00BEE1F6;
    arg1->f04 = arg0->f1A - D_00BEE1FA;
    func_00663251((int)D_00BEE1E0, (S_00663133_8 *)(int)local_20m);
    func_006617FF((S_005D2B8F_C *)(int)local_20m, (P_009E5084 *)arg1, arg1);
}

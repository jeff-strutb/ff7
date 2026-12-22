/* @flags /Od /Ob1 */
#include "game.h"

/* @draft 0x005EE760 ff7 func_005EE760 */
void func_005EE760(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    D_00C4E790 = 0;
    D_00C4E9D0 = 0;
    D_00C4E79C = 0;
    local_4i = Entry_00C30DF4(10);
    if (local_4i >= D_00C30DEC) {
        local_8f = 0;
    } else {
        local_8f = D_00C30DE8 + local_4i;
    }
    D_00C4E798 = local_8f;
    local_Cf = Entry_00C30DF4(16);
    if (local_Cf >= D_00C30DEC) {
        local_10d = 0;
    } else {
        local_10d = D_00C30DE8 + local_Cf;
    }
    D_00C4D608 = local_10d;
    local_14i = Entry_00C30DF4(1);
    D_00C4E794 = (P_00C4E794 *)(local_14i >= D_00C30DEC ? 0 : D_00C30DE8 + local_14i);
}

/* @draft 0x005EE83F ff7 func_005EE83F */
S_005EE83F_mC *func_005EE83F(int arg0)
{
    S_005EE83F_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = func_005EE932();
    local_4i = D_00C4E794[arg0].f00;
    local_8 = D_00C4E794[arg0].f02;
    local_Cb->f16 = D_00C4E794[arg0].f04;
    local_Cb->f14 = D_00C4E794[arg0].f0C;
    local_Cb->f1A = D_00C4E794[arg0].f08;
    local_Cb->f18 = D_00C4E794[arg0].f10;
    local_Cb->f02 = 0;
    local_Cb->f04 = local_4i;
    local_Cb->f06 = local_8;
    local_Cb->f08 = 0;
    local_Cb->f00 = local_4i + local_8;
    local_Cb->f0C = func_005EE95C(local_4i);
    local_Cb->f10 = func_005EE989(local_8);
    return local_Cb;
}

/* @draft 0x005EE932 ff7 func_005EE932 */
S_005EE83F_mC *func_005EE932(void)
{
    S_005EE83F_mC *local_4i;

    local_4i = (S_005EE83F_mC *)(D_00C4E79C * 32 + (int)D_00C4D610);
    D_00C4E79C++;
    return local_4i;
}

/* @draft 0x005EE95C ff7 func_005EE95C */
int func_005EE95C(int arg0)
{
    int local_4i;

    local_4i = D_00C4E798 + D_00C4E790 * 36;
    D_00C4E790 += arg0;
    return local_4i;
}

/* @draft 0x005EE989 ff7 func_005EE989 */
int func_005EE989(int arg0)
{
    int local_4i;

    local_4i = D_00C4D608 + D_00C4E9D0 * 40;
    D_00C4E9D0 += arg0;
    return local_4i;
}

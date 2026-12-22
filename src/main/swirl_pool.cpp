#include "game.h"

/* @draft 0x0041A000 ff7 func_0041A000 */
void func_0041A000(void)
{
    func_0068283B(4, (S_0068280E_8 *)D_009997E0);
}

/* @draft 0x0041A014 ff7 func_0041A014 */
void func_0041A014(int arg0)
{
    if (arg0 >= 0 && arg0 < 4) {
        func_0068280E((S_0068280E_8 *)(arg0 * 292 + (int)D_009997E0));
    }
}

/* @draft 0x0041A03C ff7 func_0041A03C */
S_004A9F41_m10 *func_0041A03C(S_0040AA70_m8 *arg0)
{
    S_004A9F41_m10 *local_8a;
    S_0068287F_m8 *local_4i;

    local_8a = 0;
    local_4i = func_0068287F(4, (S_0068287F_m8 *)D_009997E0);
    if (local_4i) {
        local_8a = (S_004A9F41_m10 *)((int)local_4i + 12);
        func_00682410(local_8a);
        if (!D_0099E240) {
            local_8a->f108 = 0;
        }
        local_8a->fD8 = arg0->f910;
        local_8a->fD4 = 0;
        local_8a->f114 = local_4i->f04;
    }
    return local_8a;
}

/* @draft 0x0041A0C1 ff7 func_0041A0C1 */
S_00428FFC_mC *func_0041A0C1(int arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0 >= 0 && arg0 < 4) {
        local_4i = (S_00428FFC_mC *)D_009997E8[arg0].f00;
    }
    return local_4i;
}

/* @draft 0x0041A0F1 ff7 func_0041A0F1 */
void func_0041A0F1(void)
{
    func_006828F3(4, (S_0068280E_8 *)D_009997E0);
}

/* @draft 0x0041A105 ff7 func_0041A105 */
void func_0041A105(int arg0)
{
    func_006829A1(arg0, 4, (S_006829A1_m8 *)D_009997E0);
}

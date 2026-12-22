#include "game.h"

/* @draft 0x00437220 ff7 func_00437220 */
int func_00437220(void)
{
    int local_4i;

    local_4i = 1;
    if ((D_00BEE4AC == 4 || D_00BEE4AC == 5) && (!(D_00BE44B8 & 1) && !D_00BEC99C)) {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x0043726C ff7 func_0043726C */
void func_0043726C(int arg0, int arg1)
{
    func_005CACE0(arg0, arg1);
}

/* @draft 0x00437283 ff7 func_00437283 */
void func_00437283(void)
{
    if (!(D_00BE44B8 & 2)) {
        D_009A0128 = 1;
    }
}

/* @draft 0x004372A1 ff7 func_004372A1 */
int func_004372A1(int arg0, int arg1)
{
    if (arg1 != -1) {
        D_00BD2828[arg0].f2B = arg1;
    }
    return D_00BD2828[arg0].f2B;
}

/* @draft 0x004372CE ff7 func_004372CE */
void func_004372CE(void)
{
}

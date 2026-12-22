#include "game.h"

/* @draft 0x005D41B0 ff7 func_005D41B0 */
int func_005D41B0(int arg0, int arg1)
{
    int local_4i;

    local_4i = func_005BEBC0((int)func_005D42A1);
    D_00BECDC8[local_4i].f04 = 30;
    local_4i = func_005BED02((int)func_005BD8DD);
    D_00BEDA50[local_4i].f06 = arg1;
    D_00BEDA50[local_4i].f04 = 16;
    D_00BEDA50[local_4i].f02 = 256;
    D_00BEE7A0 = 14;
    func_00430C84(41);
    if (!arg1) {
        D_00BD4352 = D_00BD4352 | 2;
        D_00BD5E3E = D_00BD5E3E | 2;
    }
    if (arg1 == 1) {
        D_00BD2828[0].f3E = D_00BD2828[0].f3E | 2;
        D_00BD5E3E = D_00BD5E3E | 2;
    }
    if (arg1 == 2) {
        D_00BD2828[0].f3E = D_00BD2828[0].f3E | 2;
        D_00BD4352 = D_00BD4352 | 2;
    }
    return 0;
}

/* @draft 0x005D42A1 ff7 func_005D42A1 */
void func_005D42A1(void)
{
    if (!D_00BECDC8[D_00BE3A68].f04) {
        D_00BECDC8[D_00BE3A68].f00 = 0xffff;
    }
    D_00BECDC8[D_00BE3A68].f04--;
}

#include "game.h"

/* @draft 0x00404D80 ff7 func_00404D80 */
int func_00404D80(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_14g = 2;
    local_Cg = RegOpenKeyExA(-0x7ffffffe, (int)D_007AC338, 0, 0x20019, (int)&local_10e);
    if (!local_Cg) {
        local_4i = 256;
        local_Cg = RegQueryValueExA(local_10e, (int)D_007AC378, 0, (int)&local_8g, (int)&local_18, (int)&local_4i);
        if (!local_Cg) {
            local_14g = local_18;
        }
        RegCloseKey(local_10e);
    }
    return local_14g;
}

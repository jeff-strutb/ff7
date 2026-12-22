#include "game.h"

/* @draft 0x005DEFF0 ff7 func_005DEFF0 */
S_005D96CB_m8 *func_005DEFF0(int arg0)
{
    int local_8a;
    S_005D96CB_m8 *local_4i;

    local_4i = 0;
    if (arg0 < 256) {
        local_4i = (S_005D96CB_m8 *)(arg0 * 28 + (int)D_00DAAC78);
    } else {
        for (local_8a = 0; local_8a < 32; local_8a++) {
            if (D_0099AAF4[local_8a] == arg0) {
                local_4i = (S_005D96CB_m8 *)(local_8a * 28 + (int)D_0099A774);
                break;
            }
        }
    }
    return local_4i;
}

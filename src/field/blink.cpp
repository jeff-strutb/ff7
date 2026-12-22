#include "game.h"

/* @draft 0x00649620 ff7 func_00649620 */
int func_00649620(S_00649620_8 *arg0, S_00649620_C *arg1)
{
    int local_20k;
    S_00649620_m1C *local_1Cl;
    int local_18g;
    S_00649620_m14 *local_14e;
    S_00649620_m10 *local_10c;
    int local_Ch;
    int local_8g;
    S_00649620_m4 *local_4i;

    local_Ch = arg1->f03;
    local_4i = arg0->f178;
    if (local_4i && (local_10c = local_4i->fB4) != 0) {
        local_20k = 0;
        local_1Cl = local_4i->fB4->f14;
        if (arg0->f20 >= 33) {
            return 1;
        }
        while (local_20k < local_10c->f10 && _strcmpi(local_1Cl->f00, (int)"head")) {
            local_20k++;
            local_1Cl++;
        }
        if (local_20k == local_10c->f10) {
            return 0;
        }
        local_14e = local_1Cl->f18->f04->f04;
        func_0069E076(local_14e);
        local_8g = arg1->f00;
        local_18g = 0;
        while (local_18g < local_14e->f10 && !local_14e->f34[local_18g].f14) {
            local_18g++;
        }
        if (local_18g == local_14e->f10) {
            return 0;
        }
        switch (local_8g) {
        case 1:
            func_0069E0C2(local_18g, (int)local_14e->f34 + local_18g * 100, local_14e);
            break;
        case 2:
            local_14e->f38 = 1;
            if (arg0->f184) {
                func_0069E0C2(local_18g, arg0->f184, local_14e);
            } else {
                func_0069E0C2(local_18g, (int)local_14e->f34 + local_18g * 100, local_14e);
                return 0;
            }
            break;
        default:
            local_14e->f38 = 0;
            return 0;
        }
        local_8g = arg1->f01;
        local_18g++;
        if (local_18g == local_14e->f10) {
            return 0;
        }
        switch (local_8g) {
        case 1:
            func_0069E0C2(local_18g, (int)local_14e->f34 + local_18g * 100, local_14e);
            break;
        case 2:
            local_14e->f38 = 1;
            if (*(int *)((char *)arg0 + local_8g * 4 + 388)) {
                func_0069E0C2(local_18g, arg0->f18C, local_14e);
            } else {
                func_0069E0C2(local_18g, (int)local_14e->f34 + local_18g * 100, local_14e);
                return 0;
            }
            break;
        default:
            local_14e->f38 = 0;
            return 0;
        }
        return 1;
    }
    return 0;
}

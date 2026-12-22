#include "game.h"

/* @draft 0x0041CE80 ff7 func_0041CE80 */
void func_0041CE80(u8 *arg0, u8 *arg1)
{
    u32 local_20k;
    u8 *local_1Cl;
    int local_18g;
    u32 local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    u8 *local_4i;

    local_Ch = 0;
    local_14e = (int)arg0 + *(int *)arg0 + 3;
    arg0 += 4;
    local_1Cl = arg1;
    while (1) {
        if (!local_Ch) {
            local_Ch = 8;
            if ((int)arg0 >= local_14e) {
                break;
            }
            local_8g = *arg0;
            arg0++;
        }
        if (local_8g & 1) {
            if ((int)arg0 >= local_14e) {
                break;
            }
            *arg1 = *arg0;
            arg1++;
            arg0++;
        } else {
            if ((int)arg0 >= local_14e) {
                break;
            }
            local_18g = *arg0;
            arg0++;
            local_10c = *arg0;
            arg0++;
            local_18g |= (local_10c & 0xf0) * 16;
            local_20k = (int)arg1 + (local_10c & 0xf) + 3;
            local_4i = (u8 *)((int)arg1 - ((int)arg1 - (int)local_1Cl - (local_18g - 0xfee) & 0xfff));
            while ((u32)(int)local_4i < (int)local_1Cl) {
                *arg1 = 0;
                arg1++;
                local_4i++;
            }
            while ((int)arg1 < local_20k) {
                *arg1 = *local_4i;
                arg1++;
                local_4i++;
            }
        }
        local_8g >>= 1;
        local_Ch--;
    }
}

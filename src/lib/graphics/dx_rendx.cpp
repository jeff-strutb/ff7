#include "game.h"

/* @draft 0x006A2050 ff7 func_006A2050 */
void func_006A2050(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    int local_1Ck;
    int local_18f;
    S_00428FFC_mC *local_14d;
    S_00428FFC_mC *local_10c;
    S_00428FFC_mC *local_Ch;
    int *local_8g;
    int *local_4i;

    local_8g = arg1->f2E0;
    local_10c = arg0->f34;
    local_14d = (S_00428FFC_mC *)*(int *)((char *)local_10c + 20);
    if (local_14d && *(int *)((char *)local_14d + 8)) {
        local_18f = ((Com24_0 *)*(int *)((char *)local_14d + 8))->m24();
        if (local_18f == -0x7789fe3e) {
            *(int *)((char *)local_10c + 20) = (int)func_00687155(local_14d);
        }
    }
    ((Com23_2 *)local_8g)->m23(1, (int)local_14d->f7C);
    ((Com23_2 *)local_8g)->m23(9, *(int *)((char *)local_10c + 36));
    local_4i = (int *)*arg0->f50;
    if (*(int *)((char *)arg0 + 4)) {
        local_4i[8] &= ~0x4;
    } else {
        local_4i[8] |= 4;
    }
    local_Ch = arg0->f54;
    do {
        local_1Ck = ((Com30_7 *)local_8g)->m30(local_4i[2], local_4i[3], (int)local_Ch, local_4i[5], local_4i[6], local_4i[7], local_4i[8]);
        switch (local_1Ck) {
        case 0:
            break;
        case -0x7789fde4:
            func_006A00DC(1, (int)arg1);
            break;
        default:
            func_006646C9(local_1Ck, "C:\\lib\\src\\graphics\\dx_rendx.cpp", 236);
            local_1Ck = 0;
        }
    } while (local_1Ck);
}

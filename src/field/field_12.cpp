#include "game.h"

/* @draft 0x0064F330 ff7 func_0064F330 */
int func_0064F330(S_00428FFC_mC *arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_00428FFC_mC *local_14i;
    int local_10d;
    S_00428FFC_mC *local_Cf;
    int local_8f;
    S_00428FFC_mC *local_4i;

    if (arg0) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)arg0 + 20);
        for (local_8f = 0; local_8f < *(int *)((char *)arg0 + 16); local_8f++) {
            if (*(int *)((char *)local_4i + 16) > 0 && (local_Cf = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24)) != 0) {
                for (local_10d = 0; local_10d < *(int *)((char *)local_4i + 16); local_10d++) {
                    if (*(int *)((char *)local_Cf + 4)) {
                        local_14i = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_Cf + 4) + 4);
                        func_0064F3ED(arg1, arg2, arg3, local_14i);
                    }
                    *(int *)&local_Cf += 8;
                }
            }
            *(int *)&local_4i += 28;
        }
    }
    return 1;
}

/* @draft 0x0064F3ED ff7 func_0064F3ED */
void func_0064F3ED(s16 arg0, s16 arg1, s16 arg2, S_00428FFC_mC *arg3)
{
    int local_24k;
    S_0069F135_m28 *local_20i;
    S_0064F840_C *local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    S_0068DC65_m8 *local_Ci;
    S_0040AA70_m8 *local_8h;
    int local_4i;

    local_10 = arg0 << 16;
    local_4i = arg1 * 256;
    local_14b = arg2;
    if (arg3) {
        local_8h = func_00675C8B();
        for (local_18e = 0; local_18e < *(int *)((char *)arg3 + 16); local_18e++) {
            local_Ci = func_0066FB56(local_18e, arg3, local_8h);
            if (local_Ci) {
                local_20i = local_Ci->f08;
                local_1Cj = local_Ci->f18;
                if (local_20i && local_1Cj) {
                    for (local_24k = 0; local_24k < local_Ci->f04; local_24k++) {
                        func_0064F4F0(local_10, local_4i, local_14b, (int *)((int)local_1Cj + 20), (int *)((int)local_20i + 16));
                        local_20i++;
                        local_1Cj++;
                    }
                }
                func_0066FB04(local_18e, arg3, local_8h);
            }
        }
    }
}

/* @draft 0x0064F4F0 ff7 func_0064F4F0 */
void func_0064F4F0(int arg0, int arg1, int arg2, int *arg3, int *arg4)
{
    int local_8a;
    int local_4i;

    local_4i = *arg3;
    local_8a = (local_4i & 0xff0000) + arg0;
    if (local_8a > 0xffffff) {
        local_4i |= 0xff0000;
    } else if (local_8a < 0) {
        local_4i &= ~0xff0000;
    } else {
        local_4i = local_4i & ~0xff0000 | local_8a & 0xff0000;
    }
    local_8a = (local_4i & 0xff00) + arg1;
    if (local_8a > 0xffff) {
        local_4i |= 0xff00;
    } else if (local_8a < 0) {
        local_4i &= ~0xff00;
    } else {
        local_4i = local_4i & ~0xff00 | local_8a & 0xff00;
    }
    local_8a = (local_4i & 0xff) + arg2;
    if (local_8a > 255) {
        local_4i |= 0xff;
    } else if (local_8a < 0) {
        local_4i &= ~0xff;
    } else {
        local_4i = local_4i & ~0xff | local_8a & 0xff;
    }
    *arg4 = local_4i;
}

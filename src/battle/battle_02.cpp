#include "game.h"

/* @draft 0x00431BF0 ff7 func_00431BF0 */
void func_00431BF0(int arg0)
{
    int local_4i;

    local_4i = 1;
    if (arg0) {
        local_4i |= 2;
    }
    D_0099F808 = local_4i;
}

/* @draft 0x00431C16 ff7 func_00431C16 */
int func_00431C16(void)
{
    int unused_Cj;
    int local_8;
    int local_4i;

    local_4i = 0;
    switch (D_0099F80C) {
    case 0:
        D_0099F808 = 0;
        D_0099C77C |= 2;
        for (local_8 = 0; local_8 < 3; local_8++) {
            func_004350A9(0, local_8, 4, 0);
        }
        D_0099F80C = 1;
    case 1:
        func_00436EDA();
        if (D_0099E218) {
            D_0099E218 = 0;
            D_0099F810++;
            if (D_0099F810 >= 4) {
                D_0099F810 = 0;
                D_0099F80C = 2;
            }
        }
        D_0099E230 = 1;
        break;
    case 2:
        D_0091065C = 28;
        func_006C6CB9(-1, -1, 28);
        D_0099F80C = 3;
    case 3:
        switch (D_0099F814) {
        case 0:
            if (D_0099F808) {
                D_0099F814 = 0;
                D_0099F80C = 4;
                break;
            }
            D_0099F814 = 1;
        case 1:
            func_00436EDA();
            if (D_0099E218) {
                D_0099E218 = 0;
                D_0099F814 = 0;
            }
            D_0099E230 = 1;
        }
        break;
    case 4:
        if (D_0099F808 & 2) {
            func_006DA50E();
            local_4i = 1;
        }
        D_0099F80C = 0;
        D_0099C748 = 1;
    }
    return local_4i;
}

/* @draft 0x00431DB9 ff7 func_00431DB9 */
int func_00431DB9(void)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    switch (D_0099F818) {
    case 0:
        D_0099F808 = 0;
        D_0099C77C |= 2;
        for (local_8a = 0; local_8a < 3; local_8a++) {
            func_004350A9(0, local_8a, 4, 0);
        }
        D_0099F818 = 1;
    case 1:
        func_00436EDA();
        if (D_0099E218) {
            D_0099E218 = 0;
            D_0099F81C++;
            if (D_0099F81C > 3) {
                D_0099F81C = 0;
                D_0099F818 = 2;
            }
        }
        break;
    case 2:
        D_0091065C = 9;
        func_006C6CB9(-1, -1, 9);
        D_0099F818 = 3;
    case 3:
        switch (D_0099F820) {
        case 0:
            if (D_0099F808) {
                D_0099F820 = 0;
                D_0099F818 = 4;
                break;
            }
            D_0099F820 = 1;
        case 1:
            func_00436EDA();
            if (D_0099E218) {
                D_0099E218 = 0;
                D_0099F820 = 0;
            }
        }
        if (D_0099F818 != 4) {
            break;
        }
    case 4:
        D_0099C77C &= 0xfffd;
        for (local_8a = 0; local_8a < 3; local_8a++) {
            func_004350A9(0, local_8a, 6, 0);
        }
        if (D_0099F808 & 2) {
            local_4i = 1;
        }
        D_0099F818 = 0;
        D_0099D09C = 1;
        break;
    default:
        D_0099F818 = 0;
        D_0099D09C = 1;
    }
    return local_4i;
}

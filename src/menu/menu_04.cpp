#include "game.h"

/* @draft 0x006F97D0 ff7 func_006F97D0 */
void func_006F97D0(void)
{
    int unused_20g[8];

    func_006EAEF0((S_006EAEF0_8 *)D_00DBB9B8, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)D_00DBB9F0, 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0, 0);
    D_00911BE0 = 0;
}

/* @draft 0x006F9836 ff7 func_006F9836 */
void func_006F9836(void)
{
    int unused_30a[4];
    int local_20p;
    int unused_1Cj[7];

    func_006BFA66(D_00DB27F8);
    switch (D_00911BE0) {
    case 0:
        func_006E1578(0, D_00911BF2 + D_00DBB9BC * 64 + 32, 0);
    }
    func_006EBCC3(16, 11, D_00911BF8, 7, 0);
    for (local_20p = 0; local_20p < 2; local_20p++) {
        func_006DDEE0((P_00DC5CF8 *)((int)D_00911BE8 + local_20p * 8), 0.0f);
    }
    func_006EAF72((S_006EAF72_8 *)(D_00911BE0 * 56 + (int)D_00DBB9B8));
    switch (D_00911BE0) {
    case 0:
        func_0041AAE4(32);
    }
    if (func_006EB5B1(64)) {
        func_006BF9D2(5, 0);
        func_006BCCAE(0);
    }
}

/* @draft 0x006F9919 ff7 func_006F9919 */
void func_006F9919(void)
{
}

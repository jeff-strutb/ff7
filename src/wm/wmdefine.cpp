#include "game.h"

/* @draft 0x00750D00 ff7 func_00750D00 */
void func_00750D00(void)
{
    D_00E1EBE8 = func_0065F871(0xe7801, "C:\\FF7\\src\\wm\\wmdefine.cpp", 31);
    if (D_00E1EBE8) {
        D_00E1EBC8 = D_00E1EBE8;
        D_00E1EBCC = (S_005F42BB_m4 *)((int)D_00E1EBE8 + 0x79000);
        D_00E1EBD0 = D_00E1EBE8;
        D_00E1EBD4 = (S_005F42BB_m4 *)((int)D_00E1EBE8 + 0x23800);
        D_00E1EBD8 = (S_005F42BB_m4 *)((int)D_00E1EBE8 + 0x33600);
        D_00E1EBDC = (S_005F42BB_m4 *)((int)D_00E1EBE8 + 0x38c00);
        D_00E1EBE0 = (S_005F42BB_m4 *)((int)D_00E1EBE8 + 0x3f000);
        D_00E1EBE4 = (int)D_00E1EBE8 + 0xa6800;
    }
}

/* @draft 0x00750DA3 ff7 func_00750DA3 */
void func_00750DA3(void)
{
    if (D_00E1EBE8) {
        func_0065F610((int)D_00E1EBE8, "C:\\FF7\\src\\wm\\wmdefine.cpp", 52);
        D_00E1EBE8 = 0;
        D_00E1EBE0 = 0;
        D_00E1EBD8 = D_00E1EBE0;
        D_00E1EBD4 = D_00E1EBD8;
        D_00E1EBCC = D_00E1EBD4;
        D_00E1EBC8 = D_00E1EBCC;
        D_00E1EBDC = 0;
        D_00E1EBD0 = D_00E1EBDC;
        D_00E1EBE4 = 0;
    }
}

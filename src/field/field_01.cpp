#include "game.h"

/* @draft 0x00645FC0 ff7 func_00645FC0 */
void func_00645FC0(void)
{
    D_00CF15C8 = (P_00CF15C8 *)D_00CF15E8;
}

/* @draft 0x00645FCF ff7 func_00645FCF */
void func_00645FCF(void)
{
    D_00CF2854 = (P_00CF2854 *)D_00CF1610;
}

/* @draft 0x00645FDE ff7 func_00645FDE */
void func_00645FDE(void)
{
}

/* @draft 0x00645FE3 ff7 func_00645FE3 */
void func_00645FE3(void)
{
}

/* @draft 0x00645FE8 ff7 func_00645FE8 */
void func_00645FE8(void)
{
    if (D_00CF0908 && !D_00CF1228) {
        D_00CF15C8->f00 = 240;
        func_00736F40(D_00CF15C8->f00, 0, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* @draft 0x0064602B ff7 func_0064602B */
void func_0064602B(u16 arg0)
{
    if (D_00CF0908) {
        D_00CF15C8->f00 = 32;
        D_00CF15C8->f04 = 64;
        D_00CF15C8->f08 = arg0;
        func_00736F40(D_00CF15C8->f00, D_00CF15C8->f04, D_00CF15C8->f08, 0, 0, 0, 0, 0, 0);
    }
}

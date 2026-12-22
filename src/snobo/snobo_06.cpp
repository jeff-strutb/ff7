#include "game.h"

/* @draft 0x0072B530 ff7 func_0072B530 */
void func_0072B530(void)
{
    if (D_00DC9C44 == 1) {
        D_00DCC2F8 = (int)func_0073690A;
        D_00DCC2FC = (int)func_007368C4;
        D_00DCC2F4 = (int)func_0073686F;
        func_0073682A();
    } else {
        D_00DCC2F8 = (int)func_00731669;
        D_00DCC2FC = (int)func_0073161A;
        D_00DCC2F4 = (int)func_007315C5;
        func_00731580();
    }
}

/* @draft 0x0072B586 ff7 func_0072B586 */
void func_0072B586(S_0071C720_m4 *arg0)
{
    ((int (*)(int))D_00DCC2F8)((int)arg0);
}

/* @draft 0x0072B598 ff7 func_0072B598 */
void func_0072B598(void)
{
    ((int (*)())D_00DCC2FC)();
}

/* @draft 0x0072B5A3 ff7 func_0072B5A3 */
void func_0072B5A3(s16 arg0)
{
    ((int (*)(s16))D_00DCC2F4)(arg0);
}

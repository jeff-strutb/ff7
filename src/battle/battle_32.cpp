#include "game.h"

/* @draft 0x005D1880 ff7 func_005D1880 */
u8 func_005D1880(void)
{
    return func_005C8B11();
}

/* @draft 0x005D188A ff7 func_005D188A */
u16 func_005D188A(void)
{
    return func_005C8B62();
}

/* @draft 0x005D1894 ff7 func_005D1894 */
int func_005D1894(void)
{
    return func_005D188A() * 99 / 0xffff + 1;
}

/* @draft 0x005D18B1 ff7 func_005D18B1 */
int func_005D18B1(int arg0)
{
    return arg0 * (func_005D1880() + 0xf01) >> 12;
}

/* @draft 0x005D18D0 ff7 func_005D18D0 */
int func_005D18D0(u16 arg0)
{
    int local_4i;

    local_4i = 0;
    while (arg0) {
        if (arg0 & 1) {
            local_4i++;
        }
        arg0 >>= 1;
    }
    return local_4i;
}

/* @draft 0x005D1914 ff7 func_005D1914 */
u16 func_005D1914(u16 arg0)
{
    int local_8a;
    u16 local_4i;

    local_4i = 0;
    local_8a = func_005D18D0(arg0);
    if (local_8a) {
        local_8a = func_005D1880() % local_8a;
        for (local_4i = 1; local_4i; local_4i <<= 1) {
            if (arg0 & local_4i && (--local_8a) < 0) {
                break;
            }
        }
    }
    return local_4i;
}

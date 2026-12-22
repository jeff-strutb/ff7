#include "game.h"

/* @draft 0x00718A80 ff7 func_00718A80 */
void func_00718A80(u8 *arg0, u8 *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < D_00DC9214; local_4i++) {
        *arg0 = *arg1;
        if (*arg1 == 255) {
            break;
        }
        arg0++;
        arg1++;
    }
}

/* @draft 0x00718AD3 ff7 func_00718AD3 */
void func_00718AD3(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00DB1325[local_4i] = D_00DB1818[local_4i];
    }
    func_00718C7D(16);
    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_8a = D_00DB1818[local_4i];
        if (local_8a != 255) {
            func_00718A80((u8 *)D_00DB1328, (u8 *)(local_8a * 132 + (int)&D_00DB1374[0].f10));
            D_00DB1324 = D_00DB1374[local_8a].f01;
            D_00DB1338 = D_00DABA81[local_4i].f0F;
            D_00DB133A = D_00DABA81[local_4i].f11;
            D_00DB133C = D_00DABA81[local_4i].f13;
            D_00DB133E = D_00DABA81[local_4i].f15;
            break;
        }
    }
    for (local_4i = 0; local_4i < 12; local_4i++) {
        if (local_4i > 2 && local_4i < 6) {
            D_00DB136B[local_4i] = D_00910698[local_4i];
        } else if (local_4i > 5 && local_4i < 9) {
            D_00DB1365[local_4i] = D_00910698[local_4i];
        } else {
            D_00DB1368[local_4i] = D_00910698[local_4i];
        }
    }
    D_00DB1340 = D_00DB1E9C;
    D_00DB1344 = D_00DB1EA0;
    func_00718C7D(24);
    func_00718A80((u8 *)D_00DB1348, &D_00DB222C[0]);
}

/* @draft 0x00718C7D ff7 func_00718C7D */
void func_00718C7D(int arg0)
{
    D_00DC9214 = arg0;
}

/* @draft 0x00718C8A ff7 func_00718C8A */
u16 func_00718C8A(u16 arg0, u8 *arg1)
{
    u16 local_Cb;
    u16 local_8;
    u16 local_4i;

    local_4i = 0xffff;
    for (local_8 = 0; local_8 < arg0; local_8++) {
        local_4i ^= arg1[local_8] * 256;
        for (local_Cb = 0; local_Cb < 8; local_Cb++) {
            if (local_4i & 0x8000) {
                local_4i = local_4i * 2 ^ 0x1021;
            } else {
                local_4i <<= 1;
            }
        }
    }
    return ~local_4i & 0xffff;
}

/* @draft 0x00718D4D ff7 func_00718D4D */
s16 func_00718D4D(void)
{
    return 0;
}

/* @draft 0x00718D55 ff7 func_00718D55 */
int func_00718D55(int arg0)
{
    return arg0 * 84 + (int)D_00DC8D28;
}

/* @draft 0x00718D65 ff7 func_00718D65 */
s16 func_00718D65(void)
{
    return 0;
}

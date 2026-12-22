#include "game.h"

/* @draft 0x005C8650 ff7 func_005C8650 */
void func_005C8650(int arg0, int arg1, int arg2)
{
    u8 local_40i[52];
    int local_Cd;
    u8 *local_8e;
    int local_4i;

    local_8e = 0;
    local_4i = -1;
    D_0099C3C4 |= 1 << arg1;
    if (arg0 >= 4) {
        local_8e = func_005C8837((u16 *)D_0099B3AC, D_00999E44[arg0 - 4].f00, arg1);
    } else if (arg0 < 3) {
        local_4i = D_00999EA4[arg0].f00;
        if (local_4i != -1 && D_008F4E38[local_4i] != 255) {
            local_4i = D_008F4E38[local_4i];
        }
        local_8e = func_005C8837((u16 *)D_0098EADC, local_4i, arg1);
    }
    if (local_8e) {
        for (local_Cd = 0; local_Cd < 10; local_Cd++) {
            *(u8 *)((char *)local_40i + local_Cd * 5) = D_0099C78C[local_Cd].f13;
            *(u8 *)((char *)local_40i + local_Cd * 5 + 1) = D_0099C78C[local_Cd].f10;
            *(u8 *)((char *)local_40i + local_Cd * 5 + 2) = D_0099C78C[local_Cd].f11;
        }
        func_005D94C0(arg0, arg2, 0);
        func_005D7F54(arg0, local_8e, local_4i);
        for (local_Cd = 0; local_Cd < 10; local_Cd++) {
            if (*(u8 *)((char *)local_40i + local_Cd * 5) != D_0099C78C[local_Cd].f13) {
                func_00436D85(local_Cd, 4, D_0099C78C[local_Cd].f13, 16);
            }
            if (*(u8 *)((char *)local_40i + local_Cd * 5 + 2) != D_0099C78C[local_Cd].f11) {
                func_004370F5(local_Cd, *(u8 *)((char *)local_40i + local_Cd * 5 + 2), D_0099C78C[local_Cd].f11, 0);
            }
        }
    }
}

/* @draft 0x005C8837 ff7 func_005C8837 */
u8 *func_005C8837(u16 *arg0, int arg1, int arg2)
{
    u16 *local_8a;
    u8 *local_4i;

    local_4i = 0;
    if (arg1 != -1) {
        arg1 = arg0[arg1];
        if (arg1 != 0xffff) {
            *(int *)&arg0 += arg1 / 2 * 2;
            arg1 = arg0[arg2];
            if (arg1 != 0xffff) {
                local_8a = arg0;
                local_4i = (u8 *)((int)local_8a + arg1);
            }
        }
    }
    return local_4i;
}

/* @draft 0x005C88A1 ff7 func_005C88A1 */
void func_005C88A1(void)
{
    u8 *local_8a;
    int local_4i;

    local_8a = 0;
    func_005D94C0(-1, 0, 0);
    for (local_4i = 0; local_4i < 8; local_4i++) {
        if (D_0099C3C4 & 1 << local_4i) {
            D_0099C3C4 &= ~(1 << local_4i);
            local_8a = func_005C8837((u16 *)D_0099B1AC, D_0099C778 % 4, local_4i);
            if (local_8a) {
                func_005D7F54(3, local_8a, -1);
            }
        }
    }
}

/* @draft 0x005C8952 ff7 func_005C8952 */
void func_005C8952(int arg0, int arg1, int arg2)
{
    u8 local_8a;
    int local_4i;

    local_4i = 0;
    if (arg1 >= 4 && !(D_0099A1C0[arg1].f29 & 0x20)) {
        D_0099A1C0[arg1].f29 |= 0x20;
        if (arg0 < 3) {
            D_0099A468[arg0].f07++;
        }
    }
    if (!(D_0099C78C[arg1].f04 & 0x2000)) {
        local_8a = D_0099B1A3[0];
        D_0099C78C[arg1].f04 |= 0x2000;
        if (arg0 >= 4) {
            func_005C8C6A(arg1, 0);
        }
        D_0099C78C[arg1].f1A = arg0 == arg1 ? 0 : 1 << arg0;
        func_005C8650(arg1, 3, 0);
        if (D_0099B1A3[0] != local_8a || arg2) {
            if (!(D_0099C78C[arg1].f04 & 0x1000)) {
                D_0099C75E = 1 << arg1;
                func_005D960C(arg1, 37, 0);
            }
            local_4i = 1;
        }
    }
    if (D_0099C78C[arg1].f04 & 0x1000) {
        local_4i = 1;
    }
    if (local_4i && !arg2) {
        func_004370A1(arg1);
    }
}

/* @draft 0x005C8AD5 ff7 func_005C8AD5 */
void func_005C8AD5(int arg0, int arg1)
{
    D_008F4E38[arg0] = arg1;
}

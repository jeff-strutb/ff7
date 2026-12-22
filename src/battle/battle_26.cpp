#include "game.h"

/* @draft 0x005CA7D0 ff7 func_005CA7D0 */
void func_005CA7D0(void)
{
    int local_14i;
    S_005C7C1E_m4 *local_10d;
    int local_Cf;
    u16 local_8f;
    int local_4i;

    local_Cf = D_0098E4BC->f208;
    local_4i = 49;
    local_8f = 0;
    if (D_0098E4BC->f20C != -1) {
        local_10d = (S_005C7C1E_m4 *)(D_0098E4BC->f20C * 184 + (int)D_0099A54C);
        if (func_005C7C1E(local_10d, 128, 1, 0) != 0xffff && !(D_0099A1C0[local_Cf].f29 & 1)) {
            local_14i = D_0098E4BC->f04 + 40 - D_0098E4BC->f254;
            if (D_0099A1C0[D_0098E4BC->f00].f0D == 4 && local_14i < 100) {
                local_14i = 100;
            }
            local_14i = local_14i * 512 / 100;
            local_8f = func_005C7C1E(local_10d, 128, 0, local_14i);
            if (local_8f == 0xffff) {
                local_4i = 48;
            } else {
                func_004350A9(0, D_0098E4BC->f00, 3, local_8f);
                D_0099A1C0[local_Cf].f29 |= 1;
                local_4i = 47;
            }
        }
    }
    func_005C7CC9(D_0098E4BC->f00, local_4i, 1, (u16 *)(int)&local_8f);
}

/* @draft 0x005CA940 ff7 func_005CA940 */
void func_005CA940(int arg0)
{
    if (arg0 & 1) {
        D_0098E4BC->f90 |= 0x80;
    }
    if (arg0 & 2) {
        D_0098E4BC->f90 |= 0x40;
    }
    if (arg0 & 8) {
        D_0098E4BC->f90 |= 4;
    }
    if (arg0 & 0x10) {
        D_0098E4BC->f90 |= 0x800;
    }
    if (arg0 & 0xe0) {
        D_0098E4BC->fE8 = (arg0 >> 5) * 10;
    }
}

/* @draft 0x005CA9F6 ff7 func_005CA9F6 */
void func_005CA9F6(int arg0)
{
    int local_10i;
    int local_Cd;
    u8 *local_8e;
    int local_4i;

    local_Cd = 0;
    local_4i = 0;
    local_8e = (u8 *)(arg0 * 0x440 + (int)D_00DABB88);
    switch (D_0098E4BC->f0C) {
    case 2:
    case 21:
        local_4i = 56;
        break;
    case 3:
    case 22:
        local_Cd = 56;
        local_4i = 16;
        break;
    case 13:
        local_Cd = 72;
        local_4i = 24;
    }
    if (local_4i) {
        for (local_10i = 0; local_10i < local_4i; local_10i++) {
            if (*(u8 *)((char *)local_8e + (local_10i + local_Cd) * 8) == D_0098E4BC->f10) {
                D_0098E4BC->f14 = local_10i + local_Cd;
                break;
            }
        }
    }
}

/* @draft 0x005CAAEC ff7 func_005CAAEC */
void func_005CAAEC(int arg0)
{
    func_005C7D5A(D_0098E4BC->f00, arg0, D_0098E4BC->f28, D_0098E4BC->f24, D_0098E4BC->f98, 0, 0);
}

/* @draft 0x005CAB2A ff7 func_005CAB2A */
int func_005CAB2A(void)
{
    return (u8)(D_0098E4BC->f208 < 3 ? D_007AD5B0[D_0098E4BC->fCC] : D_0099C78C[D_0098E4BC->f208].f11);
}

/* @draft 0x005CAB77 ff7 func_005CAB77 */
void func_005CAB77(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        if (*(u8 *)((char *)D_0098E4BC + local_4i + 208) == 255) {
            *(u8 *)((char *)D_0098E4BC + local_4i + 208) = arg0;
            break;
        }
    }
}

/* @draft 0x005CABC5 ff7 func_005CABC5 */
void func_005CABC5(void)
{
    S_005CABC5_m8 *local_8a;
    u16 local_4i;

    if (D_0098E4BC->f208 >= 4 && !(D_0099A1C0[D_0098E4BC->f208].f29 & 0x10)) {
        local_8a = (S_005CABC5_m8 *)(D_00999E44[D_0098E4BC->f208 - 4].f00 * 184 + (int)D_0099A54C);
        local_4i = local_8a->fA0;
        if (local_4i != 0xffff) {
            if (D_00999EA4[D_0098E4BC->f208].f04 < 17) {
                D_00999EA4[D_0098E4BC->f208].f04 = 7;
            }
            func_004350A9(0, D_0098E4BC->f00, 3, local_4i);
            func_005C7CC9(D_0098E4BC->f00, 86, 1, (u16 *)(int)&local_4i);
            D_0099A1C0[D_0098E4BC->f208].f29 |= 0x10;
        }
    }
}

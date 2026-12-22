#include "game.h"

/* @draft 0x005D0FC0 ff7 func_005D0FC0 */
void func_005D0FC0(int arg0, int arg1)
{
    int local_1F60j[51];
    int local_1E94i;
    int local_1E90i[2];
    int local_1E88g[20];
    int local_1E38l[48];
    int local_1D78k[96];
    int local_1BF8d[138];
    int local_19D0i[224];
    int local_1650[16];
    int local_1610g[256];
    int local_1210[128];
    int local_1010o[1024];
    int *local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    switch (D_00BF806C) {
    case 0:
        local_4i = arg0 / 4;
        local_Cj = func_005D1419(local_4i);
        func_005DFD78((int *)(int)local_1F60j);
        func_00414E90((S_00428FFC_mC *)D_008F5038, local_Cj << 13, 0x2000, (int *)&D_00992A5C, 0);
        func_005DFDC1((int *)(int)local_1F60j);
        D_00BF8068 = local_4i - D_0098F3DC[local_Cj];
        D_00BF806C = 1;
    case 1:
        if (arg1) {
            ((int (*)())arg1)();
            if (D_0099E218) {
                D_0099E218 = 0;
                D_00BF806C = 2;
            }
            break;
        }
        D_00BF806C = 2;
    case 2:
        local_10n = (int *)D_00992A5C;
        D_00BF8068 = local_10n[D_00BF8068];
        local_8h = func_0041D270((u8 *)((int)local_10n + D_00BF8068 * 4), (u8 *)(int)local_1E90i);
        func_0065F610((int)D_00992A5C, "C:\\FF7\\src\\Battle\\yama\\inits.cpp", 154);
        D_00992A5C = 0;
        D_00BF8068 = arg0 % 4;
        func_005C7F70((int *)&D_00999DF8[0], (int *)(int)local_1E90i, 8);
        func_005C7F70((int *)&D_00999E00, (int *)((int)local_1E88g + D_00BF8068 * 20), 20);
        func_005C7F70((int *)&D_00999E14[0].f00, (int *)((int)local_1E38l + D_00BF8068 * 48), 48);
        func_005C7F70((int *)&D_00999E44[0].f00, (int *)((int)local_1D78k + D_00BF8068 * 96), 96);
        func_005C7F70((int *)D_0099A54C, (int *)(int)local_1BF8d, 552);
        func_005C7F70((int *)D_0099A774, (int *)(int)local_19D0i, 896);
        func_005C7F70((int *)&D_0099AAF4[0], (int *)(int)local_1650, 64);
        func_005C7F70((int *)D_0099AB34, (int *)(int)local_1610g, 0x400);
        func_005C7F70((int *)D_0099B1AC, (int *)(int)local_1210, 512);
        func_005C7F70((int *)D_0099B3AC, (int *)(int)local_1010o, 0x1000);
        if (D_00999F56 & 4 && (D_00999E10 & 0x10 && !D_00999E12)) {
            D_00999E12 = 1;
        }
        D_0099C3D0 = D_007AD5E0[D_00999E12];
        if (D_00999F56 & 0x40) {
            D_00999E10 |= 4;
            D_00999E00 = 37;
            D_00999E13 = (func_005C8B11() & 3) + 96;
            D_00999E04 = 1;
            for (local_1E94i = 0; local_1E94i < 3; local_1E94i++) {
                D_0099A570[local_1E94i].f80 *= 2;
                D_0099A570[local_1E94i].f00 = func_005D145B(D_0099A570[local_1E94i].f00);
                D_0099A570[local_1E94i].f02 = func_005D145B(D_0099A570[local_1E94i].f02);
            }
        } else if (D_00999F56 & 8) {
            D_00999E10 &= 0xfffb;
        }
        if (!(D_00999E10 & 4)) {
            D_00999F56 |= 8;
        }
        D_0099C3BA = D_00999E04;
        if (D_0099C3D0 == 1 || D_0099C3D0 == 3) {
            D_0099C3BA = 1;
        }
        D_0099C3BE = D_0099C3BA;
        D_00BF806C = 0;
        D_0099A080 = 1;
        break;
    default:
        D_00BF806C = 0;
        D_0099A080 = 1;
    }
}

/* @draft 0x005D1419 ff7 func_005D1419 */
int func_005D1419(int arg0)
{
    u32 local_8a;
    int local_4i;

    for (local_8a = 1; local_8a < 64; local_8a++) {
        if (arg0 < D_0098F3DC[local_8a]) {
            break;
        }
    }
    local_4i = local_8a - 1;
    return local_4i;
}

/* @draft 0x005D145B ff7 func_005D145B */
int func_005D145B(int arg0)
{
    arg0 = arg0 * 125 / 100;
    if (arg0 > 255) {
        arg0 = 255;
    }
    return arg0;
}

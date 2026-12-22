#include "game.h"

/* @draft 0x00431FB0 ff7 func_00431FB0 */
void func_00431FB0(void)
{
    D_0099F82C = 0;
    D_0099F830 = 0;
    D_0099F8B8 = 0;
    D_0099F828 = 0;
    D_0099F834 = 0;
}

/* @draft 0x00431FE7 ff7 func_00431FE7 */
int func_00431FE7(int arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0 < 0) {
        local_4i = D_0099F8B8;
    } else {
        D_0099F8B8 = arg0;
        D_0099F830 = 0;
    }
    return local_4i;
}

/* @draft 0x0043201C ff7 func_0043201C */
void func_0043201C(void)
{
    int local_20k;
    int local_1Cl;
    S_0043201C_m18 *local_18g;
    S_0043201C_m14 *local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = D_00999C84;
    func_0043512D(0);
    D_0099A1B8 |= 1;
    if (!func_00432426()) {
        D_0099A1B8 &= 0xfffe;
        if (D_0099C3BA && D_0099C3BA == D_0099C3BE) {
            if ((local_4i & 0xc) == 12) {
                D_0099C3B6++;
            }
            D_0099C3B8++;
            D_0099C3BC += D_0099C3AE;
            if (D_0099C3BC > 0x2000) {
                D_0099C3BC -= 0x2000;
                if (D_0099C3B8 < D_0099C3B6 * 2 && (D_0099C3D8 < 0x4000 || (D_0099C3D0 == 1 || D_0099C3D0 == 3))) {
                    D_0099C3BA--;
                }
                D_0099C3B8 = 0;
                D_0099C3B6 = 0;
            }
        }
        func_004354AF();
        for (local_8g = 0; local_8g < 10; local_8g++) {
            if (1 << local_8g & ((D_00999F46 | 0x3f0) & (D_00999F54 | 7))) {
                local_14e = (S_0043201C_m14 *)(local_8g * 68 + (int)&D_0099A1C0[0].f00);
                local_10c = local_14e->f04;
                local_Ch = local_14e->f02;
                if (local_10c != 0xffff) {
                    if (local_14e->f08 & 1) {
                        local_Ch *= 4;
                    }
                    if (D_0099C3D2 & 1 << local_8g) {
                        local_Ch = 0;
                    }
                    local_10c += local_Ch;
                    if (local_10c > 0xffff) {
                        local_10c = 0xffff;
                    }
                    local_14e->f04 = local_10c;
                    if (local_10c == 0xffff) {
                        if (local_8g >= 3 || D_0099C78C[local_8g].f04 & 0x10) {
                            func_00432A12(local_8g, -1, 0, 0);
                        } else if (D_0099C3CC & 1 << local_8g) {
                            func_00432A12(local_8g, func_0043737B(local_8g), 0, 0);
                        } else {
                            func_00437390(local_8g);
                            D_0099C3B4 |= 1 << local_8g;
                        }
                        local_14e->f08 &= 0xfffe;
                        D_0099F8B8 |= 2;
                    }
                }
            }
        }
    }
    func_00435560();
    for (local_8g = 0; local_8g < 3; local_8g++) {
        local_18g = (S_0043201C_m18 *)(local_8g * 0x440 + (int)D_00DABA80);
        local_20k = local_18g->f1A >> 8;
        local_1Cl = D_0099A468[local_8g].f0A;
        if (D_0099C77C & 8) {
            local_1Cl = D_0099F82C * 255 / D_0099C780;
            if (local_1Cl > 255) {
                local_1Cl = 255;
            }
        }
        if (local_20k < local_1Cl) {
            local_20k += 4;
            if (local_20k > local_1Cl) {
                local_20k = local_1Cl;
            }
            if (local_20k == 255) {
                func_0043753E(local_8g);
                func_004350A9(1, local_8g, 1, 0);
            }
            local_18g->f1A = local_20k * 256;
        }
    }
    for (local_8g = 0; local_8g < 3; local_8g++) {
        D_00DABA81[local_8g].f17 = D_0099A1C0[local_8g].f04;
    }
    func_0043311C();
}

/* @draft 0x00432426 ff7 func_00432426 */
int func_00432426(void)
{
    int local_4i;

    local_4i = 0;
    if (D_0099F8B8 == 3) {
        D_0099F830 += D_0099C3AE;
    }
    if (D_0099C3B2 == 2) {
        switch (D_0091065C) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 24:
        case 26:
        case 27:
            local_4i = 1;
        }
    }
    local_4i |= func_00437220();
    local_4i |= D_0099C77C & 3 ? 1 : 0;
    if (D_0099F830 > 0x4000) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x004324FA ff7 func_004324FA */
void func_004324FA(S_004324FA_m4 *arg0)
{
    int local_Cb;
    int local_8;
    S_004324FA_m4 *local_4i;

    local_4i = arg0;
    local_Cb = local_4i->f00;
    for (local_8 = 0; local_8 < 64; local_8++) {
        if (D_0099AF3C[local_8].f00 == 255) {
            local_4i->f01 = D_0099B1A3[local_Cb];
            *(Block8 *)((char *)D_0099AF3C + local_8 * 8) = *(Block8 *)local_4i;
            D_0099B1A3[local_Cb]++;
            D_0099C3E6 = local_Cb;
            if (local_4i->f00 >= 2) {
                D_0099C78C[local_4i->f02].f04 &= ~0x20;
                if ((local_4i->f03 & 0x3f) == 19) {
                    D_0099C78C[local_4i->f02].f04 |= 0x20;
                }
            }
            break;
        }
    }
}

/* @draft 0x004325F7 ff7 func_004325F7 */
void func_004325F7(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    u8 local_8a[4];
    s16 local_4i[2];

    local_8a[0] = arg1;
    local_8a[2] = arg0;
    local_8a[3] = arg2;
    local_4i[0] = arg3;
    local_4i[1] = arg4;
    func_004324FA((S_004324FA_m4 *)(int)local_8a);
}

/* @draft 0x0043262F ff7 func_0043262F */
void func_0043262F(void)
{
    S_0043262F_m34 *local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    S_0043262F_m24 *local_24d;
    int local_20e;
    int local_1Ce;
    S_0043262F_m18 *local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = 0;
    local_4i = (D_00999C84 & 0xc) == 12;
    D_0099F82C++;
    D_0099C3D8 = func_005C8B62();
    func_0043512D(1);
    for (local_8h = 0; local_8h < 3; local_8h++) {
        local_10n = 1 << local_8h;
        if (D_0099C768 & local_10n && !D_0099A1C0[local_8h].f02) {
            local_Cj |= local_10n;
        }
    }
    if (!D_0099C772 && local_4i) {
        if (!(D_00999F56 & 8) && (local_Cj != D_0099C768 && D_00999F6C < 2)) {
            if (D_0099C3BE != D_0099C3BA && !D_0099C3BA) {
                D_0099C772 |= 4;
                for (local_14a = 0; local_14a < 3; local_14a++) {
                    D_0099C78C[local_14a].f16 = 13;
                }
            }
            D_0099C3BE = D_0099C3BA;
        } else {
            if (func_0066BE2F()) {
                func_006CD3DC(54);
            }
        }
    }
    if (D_0099C3C8) {
        if (func_0066BE2F()) {
            func_006CD3DC(D_0099C3C6);
        }
        if (D_0099E85C) {
            D_0099C3C8--;
        }
    }
    while (D_0099F834 != D_0099F828) {
        func_004324FA((S_004324FA_m4 *)((int)D_0099F838 + D_0099F834 * 8));
        D_0099F834 = D_0099F834 + 1 & 0xf;
    }
    for (local_8h = 0; local_8h < 3; local_8h++) {
        local_20e = local_8h * 68 + (int)&D_0099A1C0[0].f00;
        local_18c = (S_0043262F_m18 *)(local_8h * 0x440 + (int)D_00DABA80);
        local_24d = (S_0043262F_m24 *)(local_8h * 104 + (int)&D_0099C78C[0].f00);
        local_28f = local_18c->f10 * 4 < local_18c->f12;
        local_1Ce = local_24d->f16;
        if (D_00999EA4[local_8h].f0C & 1) {
            local_1Ce = 2;
        } else if (!D_0099C772 && !local_1Ce) {
            local_2Cl = D_00999EA4[local_8h].f0C;
            if (local_28f || local_2Cl & 0xe20008c) {
                local_1Ce = 1;
            }
            if (local_4i && !(local_Cj & 1 << local_8h)) {
                local_1Ce = 13;
            }
        }
        local_24d->f10 = local_1Ce;
    }
    for (local_8h = 0; local_8h < 10; local_8h++) {
        local_34k = (S_0043262F_m34 *)(local_8h * 68 + (int)&D_0099A1C0[0].f00);
        local_30 = 255;
        if (D_00999EA4[local_8h].f0C & 0x200000) {
            local_30 = local_34k->f12;
            if (local_30 != 255) {
                local_30 -= func_004351C0(local_8h);
            }
            if (local_30 < 0) {
                local_30 = 0;
            }
        }
        D_00999EA4[local_8h].f02 = local_30;
        local_30 = 255;
        if (D_00999EA4[local_8h].f0C & 0x2000) {
            local_30 = local_34k->f13 - func_004351C0(local_8h);
            if (local_30 < 0) {
                local_30 = 0;
            }
        }
        D_00999EA4[local_8h].f03 = local_30;
    }
    for (local_8h = 0; local_8h < 3; local_8h++) {
        D_00999EA4[local_8h].f01 = D_0099C78C[local_8h].f10;
    }
}

/* @draft 0x00432A12 ff7 func_00432A12 */
void func_00432A12(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    int local_8a;
    S_00432A12_m4 *local_4i;

    if (D_0099F834 != (D_0099F828 + 1 & 0xf)) {
        local_4i = (S_00432A12_m4 *)((int)D_0099F838 + D_0099F828 * 8);
        local_4i->f00 = (arg1 != 20) + 5;
        local_4i->f02 = arg0;
        local_4i->f03 = arg1;
        local_4i->f04 = arg2;
        local_4i->f06 = arg3;
        switch (arg1) {
        case 4:
        case 8:
        case 23:
            func_00433030(arg0, arg2);
        }
        local_8a = func_00432B66(arg0);
        func_004373F1(local_8a);
        D_0099C3B4 &= ~(1 << arg0);
        D_0099C3CA |= 1 << arg0;
        D_0099F828 = D_0099F828 + 1 & 0xf;
    }
}

/* @draft 0x00432B10 ff7 func_00432B10 */
void func_00432B10(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_0099A1C0[local_4i].f3C = D_0099C78C[local_4i].f2C;
        D_0099A1C0[local_4i].f3E = D_0099C78C[local_4i].f28;
    }
}

/* @draft 0x00432B66 ff7 func_00432B66 */
int func_00432B66(int arg0)
{
    int local_4i;

    if (arg0 >= 4 && D_0099C3D2 & 1 << arg0) {
        for (local_4i = 0; local_4i < 3; local_4i++) {
            if (D_0099A468[local_4i].f06 == arg0) {
                arg0 = local_4i;
                break;
            }
        }
    }
    return arg0;
}

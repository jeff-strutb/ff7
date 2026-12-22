#include "game.h"

/* @draft 0x00430D40 ff7 func_00430D40 */
void func_00430D40(void)
{
    S_005C7542_C *local_38j;
    int local_34h;
    u8 *local_30i;
    int local_2Ci;
    u16 local_28g;
    S_005C7C1E_m4 *local_24d;
    int local_20e;
    S_00430D40_m1C *local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    switch (D_0099F7EC) {
    case 0:
        D_0099F7E8 = 0;
        D_0099F7DC = 0;
        D_0099F7CC = D_0099C772;
        D_0099F7D0 = 0;
        D_0099F7D8 = D_00DB23C6;
        D_0099F7D4 = 0;
        D_0099F7E0 = 0;
        for (local_4i = 0; local_4i < 10; local_4i++) {
            if (D_0099C78C[local_4i].f08 != -1) {
                func_005C8650(local_4i, 6, 6);
            }
        }
        if (D_0099C77C & 4) {
            local_Cj = D_00BF7CF4;
            for (local_4i = 0; local_4i < 6; local_4i++) {
                *(int *)((char *)D_00BF7CF8 + local_Cj * 24 + local_4i * 4) = D_0099C78C[local_4i + 4].f2C;
            }
        }
        if (D_0099C3DA) {
            local_14a = func_005C7FF0(D_0099C3DA);
            local_10n = 0;
            for (local_4i = 0; local_4i < 4; local_4i++) {
                if (D_0099C78C[local_4i].f08 != -1) {
                    D_0099F7D4 += D_0099C78C[local_4i].f2C;
                    D_0099F7E0 += D_0099C78C[local_4i].f28;
                    local_10n++;
                }
            }
            D_0099F7D4 /= local_14a;
            D_0099F7E0 /= local_14a;
            if (!local_10n) {
                D_0099C3DA = 0;
            }
        }
        if (D_00999F56 & 0x40) {
            D_0099F7CC |= 0x40;
        }
        if (D_00999F56 & 0x80) {
            D_0099F7CC |= 0x80;
        }
        if (D_0099F7CC & 0x40) {
            D_0099F7CC &= ~0x20;
        }
        if (D_0099F7CC & 0x20) {
            D_0099F7CC &= ~0x4;
        }
        if (D_0099F7CC & 2) {
            D_0099F7CC &= ~0x8;
            if (D_0099C3D4 & 0xf) {
                D_0099F7CC &= ~0x2;
                D_0099F7CC |= 8;
            }
        }
        func_005C6F0C();
        for (local_4i = 0; local_4i < 10; local_4i++) {
            func_004350A9(0, local_4i, 4, 0);
        }
        for (local_4i = 0; local_4i < 3; local_4i++) {
            D_00999EA4[local_4i].f08 &= 0x1831;
            D_00999EA4[local_4i].f0C = D_00999EA4[local_4i].f08;
        }
        if (!(D_0099F7CC & 8)) {
            if (D_0099F7CC & 2) {
                if (!(D_0099F7CC & 0x40)) {
                    D_0099F7E8 = 30;
                    func_005C7D09(8);
                    D_0099A1B4 = 1;
                }
            } else if (D_0099F7CC & 4) {
                if (!(D_0099F7CC & 0x40)) {
                    D_0099F7E8 = 8;
                    for (local_4i = 0; local_4i < 3; local_4i++) {
                        D_0099C78C[local_4i].f16 = 14;
                    }
                }
            } else if (D_00999E10 & 8 && !(D_00999F56 & 0x100)) {
                for (local_4i = 0; local_4i < 3; local_4i++) {
                    D_0099C78C[local_4i].f16 = 12;
                }
                D_0099F7E8 = 49;
                D_0099A070 = 1;
            }
        }
        D_0099F7E4 = D_0099A070 | D_0099A1B4;
        D_0099F7EC = 1;
    case 1:
        func_00436EDA();
        if (D_0099E218) {
            D_0099E218 = 0;
            D_0099F7F0++;
            if (D_0099F7F0 >= D_0099F7E8) {
                D_0099F7F0 = 0;
                D_0099F7EC = 2;
            }
        }
        D_0099C724 = 1;
        break;
    case 2:
        switch (D_0099F7F4) {
        case 0:
            if (D_0099A070 | D_0099A1B4) {
                D_0099F7F4 = 1;
            } else {
                D_0099F7EC = 3;
                break;
            }
        case 1:
            func_00436EDA();
            if (D_0099E218) {
                D_0099E218 = 0;
                D_0099F7F4 = 0;
            }
            D_0099C724 = 1;
        }
        if (D_0099C724) {
            break;
        }
    case 3:
        if (!(D_0099C77C & 8)) {
            func_00436D85(0, 0, 0, 0);
        }
        if (D_0099F7CC & 2) {
            D_00DAAB72 |= 1;
        } else if (D_0099F7CC & 0xc) {
            D_00DAAB72 |= 8;
        }
        for (local_4i = 0; local_4i < 6; local_4i++) {
            if (D_0099C78C[local_4i + 4].f08 != -1 && !(D_0099C3D4 & 1 << local_4i + 4)) {
                break;
            }
        }
        if (local_4i == 6) {
            D_00DAAB72 |= 8;
        }
        D_0099F7EC = 4;
    case 4:
        func_00436EDA();
        if (D_0099E218) {
            D_0099E218 = 0;
            func_00433082(10);
            for (local_18p = 0; local_18p < 3; local_18p++) {
                func_00433082(local_18p);
            }
            D_0099F7F8++;
            if (D_0099F7F8 >= 16) {
                D_0099F7F8 = 0;
                D_0099F7EC = 5;
            }
        }
        D_0099C724 = 1;
        break;
    case 5:
        func_006CD3DC(-1);
        for (local_4i = 0; local_4i < 320; local_4i++) {
            local_1Cf = (S_00430D40_m1C *)(local_4i * 6 + (int)&D_0099DA04[0].f00);
            D_00DB181C[local_4i] = 0xffff;
            if (local_1Cf->f00 != 0xffff) {
                D_00DB181C[local_4i] = local_1Cf->f00 & 0x1ff | local_1Cf->f02 * 512 & 0xfe00;
            }
        }
        if (!(D_0099F7CC & 0xde) && !(D_0099C77C & 0x20)) {
            D_0099F7D0 = 4;
            for (local_4i = 0; local_4i < 6; local_4i++) {
                local_20e = D_00999E44[local_4i].f00;
                if (local_20e != -1) {
                    local_24d = (S_005C7C1E_m4 *)(local_20e * 184 + (int)D_0099A54C);
                    if (D_0099C78C[local_4i + 4].f00 & 0x4001 && !(D_0099C3D4 & 1 << local_4i + 4)) {
                        D_0098F970 += D_0099C78C[local_4i + 4].f5C;
                        D_0098F978 += D_0099C78C[local_4i + 4].f58;
                        D_0098F974 += local_24d->f9E;
                        if (!(D_0099A1C0[local_4i + 4].f29 & 0x11)) {
                            local_28g = func_005C7C1E(local_24d, 0, 0, 256);
                            if (local_28g != 0xffff) {
                                for (local_8h = 0; local_8h < D_0099F7DC; local_8h++) {
                                    if (D_0098F9A0[local_8h].f00 == local_28g) {
                                        D_0098F9A0[local_8h].f02++;
                                        break;
                                    }
                                }
                                if (local_8h == D_0099F7DC) {
                                    D_0098F9A0[local_8h].f00 = local_28g;
                                    D_0098F9A0[local_8h].f02 = 1;
                                    D_0099F7DC++;
                                }
                            }
                        }
                    }
                }
            }
            if (D_00DAE0C0) {
                D_0098F978 = D_0098F978 * D_00DAE0C0 >> 4;
            }
            func_006C2333();
            for (local_4i = 0; local_4i < 3; local_4i++) {
                for (local_8h = 0; local_8h < 9; local_8h++) {
                    if (D_00DB1818[local_4i] == D_00DB1374[local_8h].f00) {
                        local_34h = 0;
                        local_38j = (S_005C7542_C *)(local_8h * 132 + (int)&D_00DB1374[0].f00);
                        local_30i = (u8 *)(local_4i * 0x440 + (int)D_00DABA80);
                        D_0099F7D8 &= ~(1 << D_00DB1374[local_8h].f00);
                        if (!(D_0099C78C[local_4i].f00 & 0x4001)) {
                            func_0043726C(local_4i, D_0098F974);
                            local_34h = D_0098F970;
                            if (*local_30i) {
                                local_34h = (u32)(local_34h * *local_30i) >> 4;
                            }
                        }
                        func_005C71D0(local_38j, local_34h, local_4i);
                        D_0098F97C[local_4i].f0A = func_005C7000(local_38j, D_0099A468[local_4i].f07, D_0099A468[local_4i].f04);
                        local_2Ci = D_0099A468[local_4i].f24 ^ D_0099A468[local_4i].f28;
                        if (local_2Ci) {
                            func_005C6D25(local_38j, local_2Ci);
                        }
                    }
                }
            }
            func_005C6DEB(D_0099F7D8);
        }
        func_005C6AD0(D_0099F7D4, D_0099F7E0);
        func_00430C20();
        D_00CB1ED8 = D_0099F7D0;
        if (D_00CB1ED8 == 4) {
            func_006BF87C();
        }
        D_0099F7EC = 0;
        D_0099C3F4 = 1;
    }
}

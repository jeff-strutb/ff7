#include "game.h"

/* @draft 0x006FBE40 ff7 func_006FBE40 */
void func_006FBE40(void)
{
    D_00DBBC88 = 0;
    D_00DBBDD0 = D_00DBBC88;
    D_00DBBA8C = D_00DB2870;
    func_006EAEF0((S_006EAEF0_8 *)D_00DBBBA8, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)D_00DBBBE0, 0, 0, 1, 8, 0, 0, 1, 16, 0, 0, 0, 0, 0, 1);
    if (D_00DB28F4 != 1) {
        D_00DBBA88 = (P_00DBBA88 *)D_00912188;
    } else {
        D_00DBBA88 = (P_00DBBA88 *)D_009121B0;
    }
}

/* @draft 0x006FBED6 ff7 func_006FBED6 */
void func_006FBED6(int arg0)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    u8 *local_8h;
    S_006FBED6_m4 *local_4i;

    if (D_00DB28F4 != 1) {
        func_006BFA66(D_00DB27F8);
        local_20i = D_0090AFE8[D_00DB1818[D_00DBBA8C]];
        local_4i = (S_006FBED6_m4 *)&D_00DB1374[0].f00;
        if (D_00DBBC88 == 1) {
            func_006F02EA(316, 171, 324, 303);
            if (D_00DBBDD4 > 8) {
                D_00DBBA78 = 8;
                D_00DBBA7A = D_00DBBDD4;
                D_00DBBA7C = D_00DBBBF4;
                D_00DBBA7E = 618;
                D_00DBBA80 = 171;
                D_00DBBA82 = 17;
                D_00DBBA84 = 303;
                func_006ED430((S_006ED430_8 *)&D_00DBBA78, 0x3e4ccccd);
            }
            local_10 = D_00DBBDD4 > 8 ? 8 : D_00DBBDD4;
            if (D_00DBBC10) {
                local_10++;
            }
            for (local_14b = 0; local_14b < local_10; local_14b++) {
                switch (D_00DBBBAC) {
                case 0:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + local_14b + D_00DBBBF4) + 128;
                    break;
                case 1:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + local_14b + D_00DBBBF4) + 256;
                    break;
                case 2:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + local_14b + D_00DBBBF4) + 288;
                }
                func_006EBCC3(427, local_14b * 36 + D_00DBBC04 * 9 + 193, (char *)func_006BCCDB(local_18e), 7, 0x3e4ccccd);
            }
            func_006F0502();
        }
        switch (D_00DBBC88) {
        case 0:
            func_006E1578(207, D_00DBBBAC * 36 + 17, 0x3dced917);
            if (D_00DBBBAC != 2) {
                func_006EBCC3(27, D_00DBBA88->f12 + 21, D_00912134, 5, 0x3dced917);
                func_006EBCC3(27, D_00DBBA88->f12 + 64, D_00912140, 5, 0x3dced917);
                switch (D_00DBBBAC) {
                case 0:
                    local_18e = D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1C;
                    func_006FD7CF(153, D_00DBBA88->f12 + 21, (u8 *)(local_18e * 44 + (int)&D_00DAFD18[0].f1C));
                    local_1Cj = D_00DAFD18[local_18e].f06;
                    break;
                case 1:
                    local_18e = D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1D;
                    func_006FD7CF(153, D_00DBBA88->f12 + 21, (u8 *)(local_18e * 36 + (int)&D_00DAE2CA[0].f07));
                    local_1Cj = D_00DAE2CA[local_18e].f0F;
                }
                switch (local_1Cj) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    local_1Cj = 4;
                }
                func_006EBCC3(243 - func_006EB662((char *)((local_1Cj + 19) * 12 + (int)D_00912068)) / 2, D_00DBBA88->f12 + 64, (char *)((local_1Cj + 19) * 12 + (int)D_00912068), 7, 0x3e4ccccd);
            }
            break;
        case 1:
            if (arg0 & 2) {
                func_006E1578(207, D_00DBBBAC * 36 + 17, 0x3dced917);
            }
            func_006E1578(385, D_00DBBBE4 * 36 + 197, 0x3dced917);
            if (D_00DBBBAC != 2) {
                func_006EBCC3(27, D_00DBBA88->f12 + 21, D_00912134, 5, 0x3dced917);
                func_006EBCC3(27, D_00DBBA88->f12 + 64, D_00912140, 5, 0x3dced917);
                switch (D_00DBBBAC) {
                case 0:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                    func_006FD7CF(153, D_00DBBA88->f12 + 21, (u8 *)(local_18e * 44 + (int)&D_00DAFD18[0].f1C));
                    local_1Cj = D_00DAFD18[local_18e].f06;
                    break;
                case 1:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                    func_006FD7CF(153, D_00DBBA88->f12 + 21, (u8 *)(local_18e * 36 + (int)&D_00DAE2CA[0].f07));
                    local_1Cj = D_00DAE2CA[local_18e].f0F;
                }
                switch (local_1Cj) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    local_1Cj = 4;
                }
                func_006EBCC3(243 - func_006EB662((char *)((local_1Cj + 19) * 12 + (int)D_00912068)) / 2, D_00DBBA88->f12 + 64, (char *)((local_1Cj + 19) * 12 + (int)D_00912068), 7, 0x3e4ccccd);
            }
        }
        for (local_14b = 0; local_14b < 3; local_14b++) {
            func_006EBCC3(250, local_14b * 34 + 13, (char *)(local_14b * 12 + (int)D_00912068), 5, 0x3e4ccccd);
        }
        func_006FDA51(53, D_00DBBA88->f1A + 26);
        func_006BC462(110, 17, D_00DBBA8C, 0x3e4ccccd);
        func_006DCE1B(17, 9, D_00DBBA8C, 0x3e4ccccd);
        func_006EBCC3(303, 13, (char *)func_006BCCDB(local_4i[local_20i].f1C + 128), 7, 0x3e4ccccd);
        func_006EBCC3(303, 47, (char *)func_006BCCDB(local_4i[local_20i].f1D + 256), 7, 0x3e4ccccd);
        if (local_4i[local_20i].f1E != 255) {
            func_006EBCC3(303, 81, (char *)func_006BCCDB(local_4i[local_20i].f1E + 288), 7, 0x3e4ccccd);
        }
        if (D_00DBBC88 == 1) {
            switch (D_00DBBBAC) {
            case 0:
                func_006EBCC3(24, D_00DBBA88->f0A + 13, (char *)func_004195AC(4, *(u8 *)((char *)D_00DBBC90 + D_00DBBBF4 + D_00DBBBE4) + 128, 0), 7, 0x3e4ccccd);
                break;
            case 1:
                func_006EBCC3(24, D_00DBBA88->f0A + 13, (char *)func_004195AC(4, *(u8 *)((char *)D_00DBBC90 + D_00DBBBF4 + D_00DBBBE4) + 256, 0), 7, 0x3e4ccccd);
                break;
            case 2:
                func_006EBCC3(24, D_00DBBA88->f0A + 13, (char *)func_004195AC(4, *(u8 *)((char *)D_00DBBC90 + D_00DBBBF4 + D_00DBBBE4) + 288, 0), 7, 0x3e4ccccd);
            }
        } else {
            switch (D_00DBBBAC) {
            case 0:
                func_006EBCC3(24, D_00DBBA88->f0A + 13, (char *)func_004195AC(4, D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1C + 128, 0), 7, 0x3e4ccccd);
                break;
            case 1:
                func_006EBCC3(24, D_00DBBA88->f0A + 13, (char *)func_004195AC(4, D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1D + 256, 0), 7, 0x3e4ccccd);
                break;
            case 2:
                if (D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1E != 255) {
                    func_006EBCC3(24, D_00DBBA88->f0A + 13, (char *)func_004195AC(4, D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1E + 288, 0), 7, 0x3e4ccccd);
                }
            }
        }
        for (local_Ci = 0; local_Ci < 2; local_Ci++) {
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DBBA88 + local_Ci * 8), 0.3f);
        }
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DBBA88 + 16), 0.4f);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DBBA88 + 24), 0.5f);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DBBA88 + 32), 0.6f);
    } else {
        func_006BFEC7(D_00DB27F8);
        local_20i = D_0090AFE8[D_00DB1818[D_00DBBA8C]];
        local_4i = (S_006FBED6_m4 *)&D_00DB1374[0].f00;
        if (D_00DBBC88 == 1) {
            func_006F3B5E(158, 86, 162, 152);
            if (D_00DBBDD4 > 8) {
                D_00DBBA78 = 8;
                D_00DBBA7A = D_00DBBDD4;
                D_00DBBA7C = D_00DBBBF4;
                D_00DBBA7E = 309;
                D_00DBBA80 = 86;
                D_00DBBA82 = 9;
                D_00DBBA84 = 152;
                func_006F2547((S_006F2547_8 *)&D_00DBBA78, 0x3e4ccccd);
            }
            func_006EB650(9);
            local_10 = D_00DBBDD4 > 8 ? 8 : D_00DBBDD4;
            if (D_00DBBC10) {
                local_10++;
            }
            for (local_14b = 0; local_14b < local_10; local_14b++) {
                switch (D_00DBBBAC) {
                case 0:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + local_14b + D_00DBBBF4) + 128;
                    break;
                case 1:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + local_14b + D_00DBBBF4) + 256;
                    break;
                case 2:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + local_14b + D_00DBBBF4) + 288;
                }
                func_006F0CEA(214, local_14b * 18 + D_00DBBC04 * 5 + 97, (char *)func_006BCCDB(local_18e), 7, 0x3e4ccccd);
            }
            func_006F3CA6();
        }
        switch (D_00DBBC88) {
        case 0:
            func_006E6F3D(104, D_00DBBBAC * 18 + 9, 0x3dced917);
            if (D_00DBBBAC != 2) {
                func_006F0CEA(14, D_00DBBA88->f12 + 11, D_00912134, 5, 0x3dced917);
                func_006F0CEA(14, D_00DBBA88->f12 + 32, D_00912140, 5, 0x3dced917);
                switch (D_00DBBBAC) {
                case 0:
                    local_18e = D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1C;
                    func_006FD910(77, D_00DBBA88->f12 + 11, (u8 *)(local_18e * 44 + (int)&D_00DAFD18[0].f1C));
                    local_1Cj = D_00DAFD18[local_18e].f06;
                    break;
                case 1:
                    local_18e = D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1D;
                    func_006FD910(77, D_00DBBA88->f12 + 11, (u8 *)(local_18e * 36 + (int)&D_00DAE2CA[0].f07));
                    local_1Cj = D_00DAE2CA[local_18e].f0F;
                }
                switch (local_1Cj) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    local_1Cj = 4;
                }
                func_006F0CEA(122 - func_006F0718((char *)((local_1Cj + 19) * 12 + (int)D_00912068)) / 2, D_00DBBA88->f12 + 32, (char *)((local_1Cj + 19) * 12 + (int)D_00912068), 7, 0x3e4ccccd);
            }
            break;
        case 1:
            if (arg0 & 2) {
                func_006E6F3D(104, D_00DBBBAC * 18 + 9, 0x3dced917);
            }
            func_006E6F3D(193, D_00DBBBE4 * 18 + 99, 0x3dced917);
            if (D_00DBBBAC != 2) {
                func_006F0CEA(14, D_00DBBA88->f12 + 11, D_00912134, 5, 0x3dced917);
                func_006F0CEA(14, D_00DBBA88->f12 + 32, D_00912140, 5, 0x3dced917);
                switch (D_00DBBBAC) {
                case 0:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                    func_006FD910(77, D_00DBBA88->f12 + 11, (u8 *)(local_18e * 44 + (int)&D_00DAFD18[0].f1C));
                    local_1Cj = D_00DAFD18[local_18e].f06;
                    break;
                case 1:
                    local_18e = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                    func_006FD910(77, D_00DBBA88->f12 + 11, (u8 *)(local_18e * 36 + (int)&D_00DAE2CA[0].f07));
                    local_1Cj = D_00DAE2CA[local_18e].f0F;
                }
                switch (local_1Cj) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    local_1Cj = 4;
                }
                func_006F0CEA(122 - func_006EB662((char *)((local_1Cj + 19) * 12 + (int)D_00912068)) / 2, D_00DBBA88->f12 + 32, (char *)((local_1Cj + 19) * 12 + (int)D_00912068), 7, 0x3e4ccccd);
            }
        }
        func_006EB650(8);
        for (local_14b = 0; local_14b < 3; local_14b++) {
            func_006F0CEA(125, local_14b * 17 + 7, (char *)(local_14b * 12 + (int)D_00912068), 5, 0x3e4ccccd);
        }
        func_006FE018(27, D_00DBBA88->f1A + 13);
        func_006BC888(55, 9, D_00DBBA8C, 0x3e4ccccd);
        func_006E308E(9, 5, D_00DBBA8C, 0x3e4ccccd);
        func_006EB650(10);
        func_006F0CEA(152, 7, (char *)func_006BCCDB(local_4i[local_20i].f1C + 128), 7, 0x3e4ccccd);
        func_006F0CEA(152, 24, (char *)func_006BCCDB(local_4i[local_20i].f1D + 256), 7, 0x3e4ccccd);
        if (local_4i[local_20i].f1E != 255) {
            func_006F0CEA(152, 41, (char *)func_006BCCDB(local_4i[local_20i].f1E + 288), 7, 0x3e4ccccd);
        }
        if (D_00DBBC88 == 1) {
            switch (D_00DBBBAC) {
            case 0:
                func_006F0CEA(12, D_00DBBA88->f0A + 7, (char *)func_004195AC(4, *(u8 *)((char *)D_00DBBC90 + D_00DBBBF4 + D_00DBBBE4) + 128, 0), 7, 0x3e4ccccd);
                break;
            case 1:
                func_006F0CEA(12, D_00DBBA88->f0A + 7, (char *)func_004195AC(4, *(u8 *)((char *)D_00DBBC90 + D_00DBBBF4 + D_00DBBBE4) + 256, 0), 7, 0x3e4ccccd);
                break;
            case 2:
                func_006F0CEA(12, D_00DBBA88->f0A + 7, (char *)func_004195AC(4, *(u8 *)((char *)D_00DBBC90 + D_00DBBBF4 + D_00DBBBE4) + 288, 0), 7, 0x3e4ccccd);
            }
        } else {
            switch (D_00DBBBAC) {
            case 0:
                func_006F0CEA(12, D_00DBBA88->f0A + 7, (char *)func_004195AC(4, D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1C + 128, 0), 7, 0x3e4ccccd);
                break;
            case 1:
                func_006F0CEA(12, D_00DBBA88->f0A + 7, (char *)func_004195AC(4, D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1D + 256, 0), 7, 0x3e4ccccd);
                break;
            case 2:
                if (D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1E != 255) {
                    func_006F0CEA(12, D_00DBBA88->f0A + 7, (char *)func_004195AC(4, D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBBA8C]]].f1E + 288, 0), 7, 0x3e4ccccd);
                }
            }
        }
        for (local_Ci = 0; local_Ci < 2; local_Ci++) {
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DBBA88 + local_Ci * 8), 0.3f);
        }
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DBBA88 + 16), 0.4f);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DBBA88 + 24), 0.5f);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DBBA88 + 32), 0.6f);
    }
    if (!func_006BF9C8()) {
        func_006EAF72((S_006EAF72_8 *)(D_00DBBC88 * 56 + (int)D_00DBBBA8));
        switch (D_00DBBC88) {
        case 0:
            if (func_006EB5B1(4)) {
                do {
                    D_00DBBA8C--;
                    if (D_00DBBA8C < 0) {
                        D_00DBBA8C = 2;
                    }
                } while (D_00DB1818[D_00DBBA8C] == 255);
            } else {
                if (func_006EB5B1(8)) {
                    do {
                        D_00DBBA8C++;
                        if (D_00DBBA8C > 2) {
                            D_00DBBA8C = 0;
                        }
                    } while (D_00DB1818[D_00DBBA8C] == 255);
                }
            }
            if (func_006EB5B1(64)) {
                if (D_00DBBDD0 && (D_00DC31A8 || D_00DB2878)) {
                    func_0073B9CA(1);
                    func_006BF9D2(4, 3);
                    func_006BCCAE(3);
                    D_00DB2870 = D_00DBBA8C;
                } else {
                    func_0073B9CA(4);
                    func_006BF9D2(5, 0);
                    func_006BCCAE(0);
                }
            } else {
                if (func_006EB5B1(32)) {
                    func_006FE5AD(D_00DBBBAC);
                    if (!D_00DBBDD4 || D_00DB2133 & 1) {
                        func_0073B9CA(3);
                    } else {
                        func_0073B9CA(1);
                        D_00DBBC88 = 1;
                        local_10 = D_00DBBDD4 > 8 ? 8 : D_00DBBDD4;
                        func_006EAEF0((S_006EAEF0_8 *)D_00DBBBE0, 0, 0, 1, local_10, 0, 0, 1, D_00DBBDD4, 0, 0, 0, 0, 0, 1);
                    }
                } else {
                    if (func_006EB5B1(128) && (D_00DC31A8 || D_00DB2878)) {
                        func_0073B9CA(1);
                        func_006BF9D2(4, 3);
                        func_006BCCAE(3);
                        D_00DB2870 = D_00DBBA8C;
                    } else {
                        if (func_006EB5B1(16) && (!(D_00DB2133 & 1) && D_00DBBBAC == 2)) {
                            func_0073B9CA(4);
                            if (local_4i[local_20i].f1E != 255) {
                                func_006C21BA(local_4i[local_20i].f1E + 288 | 0x200);
                            }
                            local_4i[local_20i].f1E = 255;
                            func_006BB61B(D_00DBBA8C);
                            func_005CB23C(D_00DBBA8C);
                            func_005CB097();
                        }
                    }
                }
            }
            break;
        case 1:
            if (func_006EB5B1(32)) {
                func_0073B9CA(447);
                D_00DBBC88 = 0;
                local_18e = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                switch (D_00DBBBAC) {
                case 0:
                    local_8h = (u8 *)(local_18e * 44 + (int)&D_00DAFD18[0].f1C);
                    local_24k = local_4i[local_20i].f1C;
                    local_4i[local_20i].f1C = local_18e;
                    local_24k += 128;
                    local_18e += 128;
                    D_00DBBDD0 = 1;
                    for (local_Ci = 0; local_Ci < 8; local_Ci++) {
                        if (!local_8h[local_Ci] && *(int *)((char *)local_4i + local_20i * 132 + local_Ci * 4 + 64) != -1) {
                            func_006C2333();
                            func_006C233F(*(int *)((char *)local_4i + local_20i * 132 + local_Ci * 4 + 64));
                            func_006C2333();
                            *(int *)((char *)local_4i + local_20i * 132 + local_Ci * 4 + 64) = -1;
                        }
                    }
                    func_006C21BA(local_24k | 0x200);
                    break;
                case 1:
                    local_24k = local_4i[local_20i].f1D;
                    local_4i[local_20i].f1D = local_18e;
                    local_24k += 256;
                    local_18e += 256;
                    D_00DBBDD0 = 1;
                    local_8h = func_006C1AA2(D_00DBBA8C);
                    for (local_Ci = 0; local_Ci < 8; local_Ci++) {
                        if (!local_8h[local_Ci] && *(int *)((char *)local_4i + local_20i * 132 + local_Ci * 4 + 96) != -1) {
                            func_006C2333();
                            func_006C233F(*(int *)((char *)local_4i + local_20i * 132 + local_Ci * 4 + 96));
                            func_006C2333();
                            *(int *)((char *)local_4i + local_20i * 132 + local_Ci * 4 + 96) = -1;
                        }
                    }
                    func_006C21BA(local_24k | 0x200);
                    break;
                case 2:
                    local_24k = local_4i[local_20i].f1E;
                    local_4i[local_20i].f1E = local_18e;
                    if (local_24k != 255) {
                        local_24k += 288;
                        func_006C21BA(local_24k | 0x200);
                    }
                    local_18e += 288;
                }
                func_006C201F(local_18e | 0x200);
                func_006BB61B(D_00DBBA8C);
                func_005CB23C(D_00DBBA8C);
                func_005CB097();
            } else {
                if (func_006EB5B1(64)) {
                    D_00DBBC88 = 0;
                }
            }
        }
    }
}

/* @draft 0x006FD7CF ff7 func_006FD7CF */
void func_006FD7CF(int arg0, int arg1, u8 *arg2)
{
    int local_Cb;
    s16 local_8[2];
    s16 local_4i[2];

    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        if (arg2[local_Cb]) {
            if (arg2[local_Cb] > 4) {
                func_006EDDBB(arg0 + local_Cb * 28, arg1, 128, 48, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            } else {
                func_006EDDBB(arg0 + local_Cb * 28, arg1, 112, 32, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            }
        }
    }
    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        if (arg2[local_Cb] && (arg2[local_Cb] == 3 || arg2[local_Cb] == 7)) {
            func_006EDDBB(arg0 + local_Cb * 28 + (-12), arg1, 112, 48, 16, 16, 1, 0, 0, 0x3e4ccccd);
        }
    }
    local_8[0] = arg0 - 3;
    local_8[1] = arg1;
    local_4i[0] = 226;
    local_4i[1] = 24;
    func_006ECBCC((S_006ECBCC_8 *)(int)local_8, 0.201f);
}

/* @draft 0x006FD910 ff7 func_006FD910 */
void func_006FD910(int arg0, int arg1, u8 *arg2)
{
    int local_Cb;
    s16 local_8[2];
    s16 local_4i[2];

    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        if (arg2[local_Cb]) {
            if (arg2[local_Cb] > 4) {
                func_006F2F00(arg0 + local_Cb * 14, arg1, 128, 48, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            } else {
                func_006F2F00(arg0 + local_Cb * 14, arg1, 112, 32, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            }
        }
    }
    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        if (arg2[local_Cb] && (arg2[local_Cb] == 3 || arg2[local_Cb] == 7)) {
            func_006F2F00(arg0 + local_Cb * 14 + (-7), arg1, 112, 48, 16, 16, 1, 0, 0, 0x3e4ccccd);
        }
    }
    local_8[0] = arg0 - 2;
    local_8[1] = arg1;
    local_4i[0] = 113;
    local_4i[1] = 12;
    func_006F1C5F((S_006F1C5F_8 *)(int)local_8, 0.201f);
}

/* @draft 0x006FDA51 ff7 func_006FDA51 */
void func_006FDA51(int arg0, int arg1)
{
    int local_48i;
    int local_44j;
    int local_40h;
    int local_3Cl;
    int local_38e;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int local_28e;
    int local_24b;
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_48i = D_00DB1818[D_00DBBA8C];
    for (local_24b = 0; local_24b < 7; local_24b++) {
        func_006EBCC3(arg0, arg1 + local_24b * 26 + (-6), (char *)((local_24b + 10) * 12 + (int)D_00912068), 5, 0x3e4ccccd);
    }
    for (local_24b = 0; local_24b < 7; local_24b++) {
        func_006EBDCC(arg0 + 194, arg1 + local_24b * 26, 218, 5, 0x3e4ccccd);
    }
    local_18a = D_00DAFD18[D_00DB1374[D_0090AFE8[local_48i]].f1C].f04;
    local_10o = local_18a;
    local_8i = D_00DAFD18[D_00DB1374[D_0090AFE8[local_48i]].f1C].f08;
    local_40h = local_8i;
    local_Ck = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_48i]].f1D].f00;
    local_30d = local_Ck;
    local_14n = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_48i]].f1D].f02;
    local_20c = local_14n;
    local_34g = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_48i]].f1D].f01;
    local_1Cc = local_34g;
    local_38e = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_48i]].f1D].f03;
    local_28e = local_38e;
    local_2Ch = 0;
    local_44j = local_2Ch;
    func_006EF8F4(arg0 + 147, arg1, local_18a, 3, 7, 0x3e4ccccd);
    func_006EF8F4(arg0 + 147, arg1 + 26, local_8i, 3, 7, 0x3e4ccccd);
    func_006EF8F4(arg0 + 147, arg1 + 52, local_Ck, 3, 7, 0x3e4ccccd);
    func_006EF8F4(arg0 + 147, arg1 + 78, local_14n, 3, 7, 0x3e4ccccd);
    func_006EF8F4(arg0 + 147, arg1 + 104, local_44j, 3, 7, 0x3e4ccccd);
    func_006EF8F4(arg0 + 147, arg1 + 130, local_34g, 3, 7, 0x3e4ccccd);
    func_006EF8F4(arg0 + 147, arg1 + 156, local_38e, 3, 7, 0x3e4ccccd);
    if (D_00DBBC88) {
        if (D_00DBBBAC != 2) {
            switch (D_00DBBBAC) {
            case 0:
                local_3Cl = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                local_10o = D_00DAFD18[local_3Cl].f04;
                local_40h = D_00DAFD18[local_3Cl].f08;
                break;
            case 1:
                local_3Cl = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                local_30d = D_00DAE2CA[local_3Cl].f00;
                local_20c = D_00DAE2CA[local_3Cl].f02;
                local_1Cc = D_00DAE2CA[local_3Cl].f01;
                local_28e = D_00DAE2CA[local_3Cl].f03;
            }
        }
        if (local_10o > local_18a) {
            local_4i = 6;
        } else if (local_10o < local_18a) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EF8F4(arg0 + 217, arg1, local_10o, 3, local_4i, 0x3e4ccccd);
        if (local_40h > local_8i) {
            local_4i = 6;
        } else if (local_40h < local_8i) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EF8F4(arg0 + 217, arg1 + 26, local_40h, 3, local_4i, 0x3e4ccccd);
        if (local_30d > local_Ck) {
            local_4i = 6;
        } else if (local_30d < local_Ck) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EF8F4(arg0 + 217, arg1 + 52, local_30d, 3, local_4i, 0x3e4ccccd);
        if (local_20c > local_14n) {
            local_4i = 6;
        } else if (local_20c < local_14n) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EF8F4(arg0 + 217, arg1 + 78, local_20c, 3, local_4i, 0x3e4ccccd);
        if (local_2Ch > local_44j) {
            local_4i = 6;
        } else if (local_2Ch < local_44j) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EF8F4(arg0 + 217, arg1 + 104, local_2Ch, 3, local_4i, 0x3e4ccccd);
        if (local_1Cc > local_34g) {
            local_4i = 6;
        } else if (local_1Cc < local_34g) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EF8F4(arg0 + 217, arg1 + 130, local_1Cc, 3, local_4i, 0x3e4ccccd);
        if (local_28e > local_38e) {
            local_4i = 6;
        } else if (local_28e < local_38e) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EF8F4(arg0 + 217, arg1 + 156, local_28e, 3, local_4i, 0x3e4ccccd);
    }
}

/* @draft 0x006FE018 ff7 func_006FE018 */
void func_006FE018(int arg0, int arg1)
{
    int local_48i;
    int local_44j;
    int local_40h;
    int local_3Cl;
    int local_38e;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int local_28e;
    int local_24b;
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_48i = D_00DB1818[D_00DBBA8C];
    for (local_24b = 0; local_24b < 7; local_24b++) {
        func_006F0CEA(arg0, arg1 + local_24b * 13 + (-3), (char *)((local_24b + 10) * 12 + (int)D_00912068), 5, 0x3e4ccccd);
    }
    for (local_24b = 0; local_24b < 7; local_24b++) {
        func_006F0DF3(arg0 + 98, arg1 + local_24b * 13, 218, 5, 0x3e4ccccd);
    }
    local_18a = D_00DAFD18[D_00DB1374[D_0090AFE8[local_48i]].f1C].f04;
    local_10o = local_18a;
    local_8i = D_00DAFD18[D_00DB1374[D_0090AFE8[local_48i]].f1C].f08;
    local_40h = local_8i;
    local_Ck = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_48i]].f1D].f00;
    local_30d = local_Ck;
    local_14n = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_48i]].f1D].f02;
    local_20c = local_14n;
    local_34g = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_48i]].f1D].f01;
    local_1Cc = local_34g;
    local_38e = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_48i]].f1D].f03;
    local_28e = local_38e;
    local_2Ch = 0;
    local_44j = local_2Ch;
    func_006F3116(arg0 + 74, arg1, local_18a, 3, 7, 0x3e4ccccd);
    func_006F3116(arg0 + 74, arg1 + 13, local_8i, 3, 7, 0x3e4ccccd);
    func_006F3116(arg0 + 74, arg1 + 26, local_Ck, 3, 7, 0x3e4ccccd);
    func_006F3116(arg0 + 74, arg1 + 39, local_14n, 3, 7, 0x3e4ccccd);
    func_006F3116(arg0 + 74, arg1 + 52, local_44j, 3, 7, 0x3e4ccccd);
    func_006F3116(arg0 + 74, arg1 + 65, local_34g, 3, 7, 0x3e4ccccd);
    func_006F3116(arg0 + 74, arg1 + 78, local_38e, 3, 7, 0x3e4ccccd);
    if (D_00DBBC88) {
        if (D_00DBBBAC != 2) {
            switch (D_00DBBBAC) {
            case 0:
                local_3Cl = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                local_10o = D_00DAFD18[local_3Cl].f04;
                local_40h = D_00DAFD18[local_3Cl].f08;
                break;
            case 1:
                local_3Cl = *(u8 *)((char *)D_00DBBC90 + D_00DBBBE4 + D_00DBBBF4);
                local_30d = D_00DAE2CA[local_3Cl].f00;
                local_20c = D_00DAE2CA[local_3Cl].f02;
                local_1Cc = D_00DAE2CA[local_3Cl].f01;
                local_28e = D_00DAE2CA[local_3Cl].f03;
            }
        }
        if (local_10o > local_18a) {
            local_4i = 6;
        } else if (local_10o < local_18a) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F3116(arg0 + 109, arg1, local_10o, 3, local_4i, 0x3e4ccccd);
        if (local_40h > local_8i) {
            local_4i = 6;
        } else if (local_40h < local_8i) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F3116(arg0 + 109, arg1 + 13, local_40h, 3, local_4i, 0x3e4ccccd);
        if (local_30d > local_Ck) {
            local_4i = 6;
        } else if (local_30d < local_Ck) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F3116(arg0 + 109, arg1 + 26, local_30d, 3, local_4i, 0x3e4ccccd);
        if (local_20c > local_14n) {
            local_4i = 6;
        } else if (local_20c < local_14n) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F3116(arg0 + 109, arg1 + 39, local_20c, 3, local_4i, 0x3e4ccccd);
        if (local_2Ch > local_44j) {
            local_4i = 6;
        } else if (local_2Ch < local_44j) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F3116(arg0 + 109, arg1 + 52, local_2Ch, 3, local_4i, 0x3e4ccccd);
        if (local_1Cc > local_34g) {
            local_4i = 6;
        } else if (local_1Cc < local_34g) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F3116(arg0 + 109, arg1 + 65, local_1Cc, 3, local_4i, 0x3e4ccccd);
        if (local_28e > local_38e) {
            local_4i = 6;
        } else if (local_28e < local_38e) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F3116(arg0 + 109, arg1 + 78, local_28e, 3, local_4i, 0x3e4ccccd);
    }
}

/* @draft 0x006FE5AD ff7 func_006FE5AD */
void func_006FE5AD(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    switch (arg0) {
    case 0:
        local_8 = 0;
        for (local_4i = local_8; local_8 < 320; local_8++) {
            if (D_00DB181C[local_8] == 0xffff) {
                continue;
            }
            local_Cb = D_00DB181C[local_8] & 0x1ff;
            if (local_Cb >= 128 && local_Cb < 256) {
                local_Cb -= 128;
                if (D_00DAFD18[local_Cb].f0E & 1 << D_00DB1818[D_00DBBA8C]) {
                    D_00DBBC90[local_4i] = local_Cb;
                    local_4i++;
                }
            }
        }
        break;
    case 1:
        local_8 = 0;
        for (local_4i = local_8; local_8 < 320; local_8++) {
            if (D_00DB181C[local_8] == 0xffff) {
                continue;
            }
            local_Cb = D_00DB181C[local_8] & 0x1ff;
            if (local_Cb >= 256 && local_Cb < 288) {
                local_Cb -= 256;
                if (D_00DAE2CA[local_Cb].f10 & 1 << D_00DB1818[D_00DBBA8C]) {
                    D_00DBBC90[local_4i] = local_Cb;
                    local_4i++;
                }
            }
        }
        break;
    case 2:
        local_8 = 0;
        for (local_4i = local_8; local_8 < 320; local_8++) {
            if (D_00DB181C[local_8] == 0xffff) {
                continue;
            }
            local_Cb = D_00DB181C[local_8] & 0x1ff;
            if (local_Cb >= 288 && local_Cb < 352) {
                local_Cb -= 288;
                if (D_00DAE0D4[local_Cb].f00 & 1 << D_00DB1818[D_00DBBA8C]) {
                    D_00DBBC90[local_4i] = local_Cb;
                    local_4i++;
                }
            }
        }
    }
    for (D_00DBBDD4 = local_4i; local_4i < 48; local_4i++) {
        D_00DBBC90[local_4i] = 255;
    }
}

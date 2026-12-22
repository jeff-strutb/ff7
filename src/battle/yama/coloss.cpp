#include "game.h"

/* @draft 0x00431800 ff7 func_00431800 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00431800(void)
{
    int local_E8b;
    int local_E4p;
    u8 *local_E0n;
    int local_DCo[50];
    u16 local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_4i = 0xffff;
    switch (D_0099F804) {
    case 0:
        D_0099F800 = 0;
        for (local_8h = 0; local_8h < 4; local_8h++) {
            if (D_00999E08[local_8h] != 0xffff) {
                D_0099F800 |= 1 << local_8h;
            }
        }
        if (!D_0099F800) {
            D_0099C410 = 1;
            return local_4i;
        }
        D_0099F804 = 1;
    case 1:
        func_00436EDA();
        if (D_0099E218) {
            D_0099E218 = 0;
            D_0099F804 = 2;
        }
        D_0099C408 = 1;
        break;
    case 2:
        sprintf((int)local_DCo, (int)"%s/CO.BIN", (int)func_005DFD61());
        func_00414E90((S_00428FFC_mC *)(int)local_DCo, 0, 0, (int *)&D_00992A5C, 0);
        D_00992A58 = func_0065F871(0x10000, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 87);
        func_00419DC0((P_009997D8 *)D_00992A5C);
        while (local_14b = func_00419DCD(), local_14b != 0xffff) {
            local_E0n = (u8 *)((int)D_00992A58 + (local_14b << 15));
            local_10 = func_00419E67(local_E0n);
            if (!local_14b && local_10 > 0) {
                if (D_00DB4EAC) {
                    func_0065F610((int)D_00DB4EAC, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 105);
                }
                D_00DB4EAC = func_0065F871(local_10 * 4, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 107);
                if (D_00DB4EAC) {
                    memcpy((char *)D_00DB4EAC, (char *)D_00992A58, local_10);
                }
            }
        }
        func_0065F610((int)D_00992A5C, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 115);
        D_00992A5C = 0;
        func_0065F610((int)D_00992A58, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 118);
        D_00992A58 = 0;
        D_0099F7FC = func_005C7FB1(func_005C8025(D_0099F800));
        for (local_8h = 0; local_8h < 3; local_8h++) {
            local_E4p = D_00DB1818[local_8h];
            for (local_Ci = 0; local_Ci < 9; local_Ci++) {
                if (D_00DB1374[local_Ci].f00 == local_E4p) {
                    D_00DB1374[local_Ci].f2C = D_0099C78C[local_8h].f2C;
                    D_00DB1374[local_Ci].f30 = D_0099C78C[local_8h].f28;
                    break;
                }
            }
        }
        D_00999F58++;
        if (D_00999F58 < 8) {
            D_0099F804 = 3;
        } else {
            D_0099F804 = 0;
            D_0099C410 = 1;
            break;
        }
    case 3:
        local_E8b = func_00431C16();
        if (D_0099C748) {
            D_0099C748 = 0;
            D_0099F804 = 0;
            D_0099C410 = 1;
            if (local_E8b) {
                local_4i = D_00999E08[D_0099F7FC];
            } else {
                D_0099C772 |= 4;
            }
        }
        if (D_0099E230) {
            D_0099E230 = 0;
            D_0099C408 = 1;
        }
        break;
    default:
        D_0099F804 = 0;
        D_0099C410 = 1;
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

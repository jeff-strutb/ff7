#include "game.h"

/* @draft 0x005E2980 ff7 func_005E2980 */
void func_005E2980(S_00428FFC_mC *arg0)
{
    int local_4i;

    if (arg0 && *(int *)((char *)arg0 + 20)) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg0 + 16); local_4i++) {
            func_0069058E((S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)arg0 + 20) + local_4i * 4));
        }
        arg0->f10 = 0.0f;
        func_0065F610(*(int *)((char *)arg0 + 20), "C:\\FF7\\src\\battle\\battle3d\\limitbrk.cpp", 45);
        arg0->f14 = 0.0f;
    }
}

/* @draft 0x005E29F5 ff7 func_005E29F5 */
void func_005E29F5(int arg0, S_005DFD30_8 *arg1, S_00428FFC_mC *arg2, int arg3)
{
    int local_2BCg;
    u16 *local_2B8e;
    S_00428FFC_mC *local_2B4e;
    int local_2B0c;
    u16 *local_2AC;
    S_00428FFC_mC *local_2A8c;
    S_00428FFC_mC *local_2A4a;
    int local_2A0a;
    int local_29C;
    int local_298g;
    int local_294e;
    S_00428FFC_mC *local_290f;
    int local_28Ci;
    int local_288c;
    int *local_284c;
    int local_280d;
    int local_27Cd;
    int *local_278a;
    int local_274b;
    int local_270b[50];
    int local_1A8i;
    int local_1A4k;
    S_005F42BB_m4 *local_1A0k;
    int local_19Ca[50];
    int local_D4c;
    S_005F42BB_m4 *local_D0e;
    int local_CCh[51];

    local_27Cd = 0;
    func_005DFD78((int *)(int)local_CCh);
    sprintf((int)local_270b, (int)"LIMIT/%s", arg3);
    local_1A0k = func_0067DF89((int *)(int)&local_1A8i, (char *)(int)local_270b);
    if (local_1A0k) {
        local_290f = (S_00428FFC_mC *)*(int *)((char *)arg2 + 4);
        local_D0e = local_1A0k;
        local_278a = (int *)local_D0e;
        local_288c = *local_278a;
        local_278a++;
        local_284c = local_278a;
        if (local_288c < 16) {
            sprintf((int)local_19Ca, (int)"ERROR: %s TOTAL LIMIT DATA %d < 16 \n", (int)local_270b, local_288c);
            func_006648F0((char *)(int)local_19Ca);
        } else {
            local_298g = 8;
            local_2A0a = 8;
            local_29C = 8;
            if (*(int *)((char *)arg2 + 20)) {
                func_005E2980(arg2);
            }
            *(int *)((char *)arg2 + 16) = local_298g + local_2A0a;
            *(int *)((char *)arg2 + 20) = (int)func_0065FA29(*(int *)((char *)arg2 + 16), 4, "C:\\FF7\\src\\battle\\battle3d\\limitbrk.cpp", 118);
            if (*(int *)((char *)arg2 + 20)) {
                if (arg1->f28) {
                    local_2A4a = func_005E816F(0, (S_00428FFC_mC *)*(int *)((char *)arg2 + 16), (S_00428FFC_mC *)(int)local_270b);
                }
                for (local_294e = 0; local_294e < local_298g; local_294e++) {
                    local_28Ci = local_284c[local_294e];
                    if (local_294e + 1 < local_288c) {
                        local_274b = local_284c[local_294e + 1];
                    } else {
                        local_274b = local_1A8i;
                    }
                    local_D4c = local_274b - local_28Ci;
                    local_2AC = (u16 *)((int)local_D0e + local_28Ci);
                    local_2B0c = *(int *)((char *)local_290f + 16) + 1;
                    local_280d = local_294e;
                    local_2A8c = func_005E7FDA((int *)(int)&local_1A4k, arg1->f08, (S_00428FFC_mC *)local_2B0c, local_D4c, local_2AC, local_27Cd, local_280d, (S_00428FFC_mC *)(int)local_270b);
                    if (local_2A8c) {
                        *(int *)((char *)*(int *)((char *)arg2 + 20) + local_280d * 4) = (int)local_2A8c;
                        if (arg1->f28) {
                            func_005E8206(local_1A4k, local_2B0c, local_D4c, local_2AC, (S_0067DC95_10 *)local_2A4a);
                        }
                    }
                }
                for (local_294e = local_29C; local_294e < local_2A0a + local_29C; local_294e++) {
                    local_28Ci = local_284c[local_294e];
                    if (local_294e + 1 < local_288c) {
                        local_274b = local_284c[local_294e + 1];
                    } else {
                        local_274b = local_1A8i;
                    }
                    local_D4c = local_274b - local_28Ci;
                    local_2B8e = (u16 *)((int)local_D0e + local_28Ci);
                    local_2BCg = 1;
                    local_280d = local_294e;
                    local_2B4e = func_005E7FDA((int *)(int)&local_1A4k, arg1->f08, (S_00428FFC_mC *)local_2BCg, local_D4c, local_2B8e, local_27Cd, local_280d, (S_00428FFC_mC *)(int)local_270b);
                    if (local_2B4e) {
                        *(int *)((char *)*(int *)((char *)arg2 + 20) + local_294e * 4) = (int)local_2B4e;
                        if (arg1->f28) {
                            func_005E8206(local_1A4k, local_2BCg, local_D4c, local_2B8e, (S_0067DC95_10 *)local_2A4a);
                        }
                    }
                }
                if (arg1->f28) {
                    func_005E81F5(local_2A4a);
                }
            }
        }
        func_0065F610((int)local_1A0k, "C:\\FF7\\src\\battle\\battle3d\\limitbrk.cpp", 215);
    }
    func_005DFDC1((int *)(int)local_CCh);
}

#include "game.h"

/* @draft 0x00540470 ff7 func_00540470 */
void func_00540470(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5C2DC) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089A000;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KINZAN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5C2DC, local_18e);
    }
}

/* @draft 0x00540500 ff7 func_00540500 */
void func_00540500(int arg0, int arg1)
{
    func_00540515(arg0, arg1);
}

/* @draft 0x00540515 ff7 func_00540515 */
void func_00540515(int arg0, int arg1)
{
    func_00540470();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054054A);
    func_00430CA2(286, arg1, 64);
}

/* @draft 0x0054054A ff7 func_0054054A */
void func_0054054A(int arg0, int arg1)
{
    S_0054054A_m4 *local_4i;

    local_4i = (S_0054054A_m4 *)(func_005BEBC0((int)func_005405BE) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)&D_00B5C2D0);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f18 = arg0;
}

/* @draft 0x005405BE ff7 func_005405BE */
void func_005405BE(void)
{
    s16 local_1Ck;
    S_005405BE_m18 *local_18f;
    int unused_14p;
    s16 local_10c;
    S_005405BE_mC *local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_Ch = (S_005405BE_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ck = D_00B5C2E0 * (local_Ch->f02 % 2 + 3) >> 2;
    D_00BEC990 = func_005BD3A6(local_1Ck, local_1Ck, local_1Ck >> 1);
    if (D_00DB2454) {
    } else {
        if (local_Ch->f02 < 16) {
            D_00B5C2E0 += 4;
        }
        if (local_Ch->f02 > 54) {
            D_00B5C2E0 -= 4;
        }
        if (local_Ch->f02 < 38) {
            for (local_10c = 0; local_10c < 3; local_10c++) {
                local_18f = (S_005405BE_m18 *)(func_005BEBC0((int)func_005407D3) * 32 + (int)&D_00BECDC8[0].f00);
                local_18f->f04 = D_00B5C2D0;
                local_18f->f06 = D_00B5C2D2;
                local_18f->f08 = D_00B5C2D4;
                local_4i = rand() % 0x1000;
                local_8g = rand() % 200;
                local_18f->f0C = func_00661FF8(local_4i) * local_8g >> 12;
                local_18f->f10 = func_00661FBD(local_4i) * local_8g >> 12;
                local_18f->f0E = -200 - rand() % 200;
                local_18f->f16 = rand() % 4;
                local_18f->f14 = rand() % 0x1000;
            }
        }
        if (local_Ch->f02 == 60) {
            func_005C00C8(local_Ch->f18);
        }
        local_Ch->f02++;
        if (local_Ch->f02 == 70) {
            local_Ch->f00 = 0xffff;
        }
    }
}

/* @draft 0x005407D3 ff7 func_005407D3 */
void func_005407D3(void)
{
    s16 local_58j[2];
    s16 local_54g;
    int local_50h[8];
    s16 local_30g;
    s16 local_2Cg;
    s16 local_28e[2];
    s16 local_24c;
    s16 local_20p;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_005407D3_m4 *local_4i;

    local_4i = (S_005407D3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 22 ? 8 : 30 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x1000;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_0089A034 = local_4i->f16;
    D_0089A032 = local_30g * 16;
    D_0089A031 = D_0089A032;
    D_0089A030 = D_0089A031;
    if (local_30g == 8) {
        D_0089A033 = 44;
        D_0089A028 = func_00688985(1, D_00B5C2DC);
        D_0089A02C = func_00688945(1, D_00B5C2DC);
    } else {
        D_0089A033 = 46;
        D_0089A028 = func_00688985(0, D_00B5C2DC);
        D_0089A02C = func_00688945(0, D_00B5C2DC);
    }
    D_00B5C2D8 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A028, D_00BD27D8 + 112, 12, D_00B5C2D8);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (local_4i->f06 > 0) {
            local_4i->f06 = 0;
            local_4i->f0E *= -1;
        }
        local_4i->f0E += 20;
        local_4i->f14 += 512;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

#include "game.h"

/* @draft 0x004AE1B0 ff7 func_004AE1B0 */
void func_004AE1B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0EA4) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007FC520;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT2/MATSURI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0EA4, local_18e);
        func_0073F54D(D_007FC518);
    }
}

/* @draft 0x004AE251 ff7 func_004AE251 */
int func_004AE251(int arg0, int arg1)
{
    func_004AE1B0();
    D_00AE0E9C = 0;
    D_00AE0E9A = D_00AE0E9C;
    D_00AE0E98 = D_00AE0E9A;
    D_00AE0E94 = D_00AE0E98;
    D_00AE0E92 = D_00AE0E94;
    D_00AE0E90 = D_00AE0E92;
    D_00AE0E88 = 0;
    D_00AE0EA0 = D_00AE0E88;
    func_004AE2CF(arg0, arg1);
    return 0;
}

/* @draft 0x004AE2CF ff7 func_004AE2CF */
void func_004AE2CF(int arg0, int arg1)
{
    S_004AE2CF_m4 *local_4i;

    D_00AE0E84 = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)D_00AE0E78);
    local_4i = (S_004AE2CF_m4 *)(func_005BEBC0((int)func_004AE342) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
    D_00BF7579 = 0;
    D_00BF757A = D_00BF7579;
    D_00BF7578 = 64;
    func_005BFBD5(0x1000, 10);
}

/* @draft 0x004AE342 ff7 func_004AE342 */
void func_004AE342(void)
{
    int local_1Ck;
    int unused_18b;
    S_004FAA1C_m14 *local_14d;
    int unused_10m;
    s16 local_Ch;
    S_004AE342_m8 *local_8g;
    s16 local_4i;

    local_8g = (S_004AE342_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (D_00AE0EA0 < 10 && local_8g->f02 == D_007FC548[D_00AE0EA0]) {
            D_00AE0E70 = local_8g->f1E;
            D_00AE0E74 = D_00BF7518[D_00AE0EA0];
            D_00AE0E90 = D_00BD2828[D_00AE0E74].f166;
            D_00AE0E92 = D_00BD2828[D_00AE0E74].f168;
            D_00AE0E94 = D_00BD2828[D_00AE0E74].f16A;
            local_4i = rand() % 0x1000;
            local_Ch = D_00BD2828[D_00AE0E74].f12 + 0x5dc;
            D_00AE0E90 += func_00661FF8(local_4i) * local_Ch >> 12;
            D_00AE0E98 = D_00AE0E90;
            D_00AE0E9A = 0;
            D_00AE0E94 += func_00661FBD(local_4i) * local_Ch >> 12;
            D_00AE0E9C = D_00AE0E94;
            D_00BD2828[local_8g->f1E].f166 = D_00AE0E98;
            D_00BD2828[local_8g->f1E].f168 = D_00AE0E9A;
            D_00BD2828[local_8g->f1E].f16A = D_00AE0E9C;
            D_00BD2828[local_8g->f1E].f15E = 0;
            D_00BD2828[local_8g->f1E].f160 = local_4i;
            D_00BD2828[local_8g->f1E].f162 = 0;
            D_00AE0E88 = D_007FC560[D_00AE0EA0] - D_007FC548[D_00AE0EA0];
            func_005BF2F8(D_00AE0E70, D_00BD2828[D_00AE0E70].f31, 200, 0x208020, 4, D_007FC54A[D_00AE0EA0] - D_007FC548[D_00AE0EA0]);
        }
        if (D_00AE0E88 > 0) {
            D_00AE0E88--;
            if (!D_00AE0E88) {
                local_14d = func_005BFA10(10);
                local_14d->f00 = D_00AE0E74;
                local_14d->f10 = D_00AE0EA0;
                local_1Ck = func_005BEBC0((int)func_004AE6DE) * 32 + (int)&D_00BECDC8[0].f00;
                func_005D2D70(D_00AE0E74, D_00BD2828[D_00AE0E74].f2B, (P_00BADF18 *)(local_1Ck + 4));
                func_0073F5C4(func_005C0035((P_009E5084 *)&D_00AE0E98), 0);
                D_00AE0EA0++;
            }
        }
        local_8g->f02++;
        if (local_8g->f02 == 130) {
            func_005BFBD5(0, 10);
            local_8g->f00 = 0xffff;
            func_0073BF7B(345, 15);
            func_0073BF7B(322, 15);
        }
    }
}

/* @draft 0x004AE6DE ff7 func_004AE6DE */
void func_004AE6DE(void)
{
    S_004AE6DE_m4 *local_4i;

    local_4i = (S_004AE6DE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC538 = func_00688985(0, D_00AE0EA4);
    D_007FC53C = func_00688945(0, D_00AE0EA4);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007FC544 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC538, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_007FC538) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007FC538->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

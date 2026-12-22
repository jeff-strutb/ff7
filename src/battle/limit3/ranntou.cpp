#include "game.h"

/* @draft 0x004AEAD0 ff7 func_004AEAD0 */
void func_004AEAD0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0EC0) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007FC5E8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/RANNTOU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0EC0, local_18e);
    }
}

/* @draft 0x004AEB60 ff7 func_004AEB60 */
int func_004AEB60(int arg0, int arg1)
{
    func_004AEAD0();
    func_004AEB7C(arg0, arg1);
    return 0;
}

/* @draft 0x004AEB7C ff7 func_004AEB7C */
void func_004AEB7C(int arg0, int arg1)
{
    S_004AEB7C_m4 *local_4i;

    D_00AE0EBC = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00AE0EB0);
    local_4i = (S_004AEB7C_m4 *)(func_005BEBC0((int)func_004AEBC6) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
}

/* @draft 0x004AEBC6 ff7 func_004AEBC6 */
void func_004AEBC6(void)
{
    s16 local_30k;
    s16 local_2Ck[2];
    s16 local_28i;
    S_004AEBC6_m24 *local_24g;
    int unused_20p;
    S_004FAA1C_m14 *local_1Ch;
    s16 local_18c;
    s16 local_14p;
    S_004AEBC6_m10 *local_10a;
    s16 local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    local_10a = (S_004AEBC6_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (D_00AE0EC4 < 8 && local_10a->f02 == D_007FC610[D_00AE0EC4]) {
            local_30k = D_00BF7518[D_00AE0EC4];
            local_2Ck[0] = D_00BD2828[local_30k].f166;
            local_2Ck[1] = D_00BD2828[local_30k].f168;
            local_28i = D_00BD2828[local_30k].f16A;
            local_Cj = rand() % 0x1000;
            local_14p = D_00BD2828[local_30k].f12 + 0x5dc;
            local_2Ck[0] += func_00661FF8(local_Cj) * local_14p >> 12;
            local_8h[0] = local_2Ck[0];
            local_8h[1] = 0;
            local_28i += func_00661FBD(local_Cj) * local_14p >> 12;
            local_4i = local_28i;
            D_00BD2828[local_10a->f1E].f166 = local_8h[0];
            D_00BD2828[local_10a->f1E].f168 = local_8h[1];
            D_00BD2828[local_10a->f1E].f16A = local_4i;
            D_00BD2828[local_10a->f1E].f15E = 0;
            D_00BD2828[local_10a->f1E].f160 = local_Cj;
            D_00BD2828[local_10a->f1E].f162 = 0;
            local_1Ch = func_005BFA10(10);
            local_1Ch->f00 = local_30k;
            local_1Ch->f10 = D_00AE0EC4;
            func_00430CA2(346, local_30k, 0);
            D_00AE0EC4++;
        }
        if (local_10a->f02 >= 31 && local_10a->f02 < 71) {
            for (local_18c = 0; local_18c < 2; local_18c++) {
                local_24g = (S_004AEBC6_m24 *)(func_005BEBC0((int)func_004AF038) * 32 + (int)&D_00BECDC8[0].f00);
                local_24g->f04 = D_00BD2828[local_10a->f1E].f166;
                local_24g->f06 = D_00BD2828[local_10a->f1E].f168;
                local_24g->f08 = D_00BD2828[local_10a->f1E].f16A;
                local_Cj = rand() % 0x1000;
                local_24g->f0C = func_00661FF8(local_Cj) * 200 >> 12;
                local_24g->f0E = -rand() % 100;
                local_24g->f10 = func_00661FBD(local_Cj) * 200 >> 12;
            }
            for (local_18c = 0; local_18c < 2; local_18c++) {
                local_24g = (S_004AEBC6_m24 *)(func_005BEBC0((int)func_004AF038) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cj = rand() % 0x1000;
                local_14p = rand() % 0xfa0;
                local_24g->f04 = D_00AE0EB0 + (func_00661FF8(local_Cj) * local_14p >> 12);
                local_24g->f06 = 0;
                local_24g->f08 = D_00AE0EB4 + (func_00661FBD(local_Cj) * local_14p >> 12);
                local_Cj = rand() % 0x1000;
                local_24g->f0C = func_00661FF8(local_Cj) * 100 >> 12;
                local_24g->f0E = -rand() % 100;
                local_24g->f10 = func_00661FBD(local_Cj) * 100 >> 12;
            }
        }
        local_10a->f02++;
        if (local_10a->f02 == 80) {
            local_10a->f00 = 0xffff;
        }
    }
}

/* @draft 0x004AF038 ff7 func_004AF038 */
void func_004AF038(void)
{
    S_004AF038_m4 *local_4i;

    local_4i = (S_004AF038_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC600 = func_00688985(0, D_00AE0EC0);
    D_007FC604 = func_00688945(0, D_00AE0EC0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x4000, 0);
    D_007FC60C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC600, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_007FC600) {
            local_4i->f02++;
            if (local_4i->f02 >= D_007FC600->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

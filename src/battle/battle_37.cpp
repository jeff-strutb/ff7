#include "game.h"

/* @draft 0x005D31B0 ff7 func_005D31B0 */
int func_005D31B0(P_00A97BB4 *arg0, P_00A97BB4 *arg1, P_00A21A58 *arg2)
{
    int local_1Cl;
    int local_18e;
    int unused_14k[4];
    int local_4i;

    local_4i = arg0->f00 * arg1->f00 + arg0->f04 * arg1->f04 + arg0->f08 * arg1->f08 >> 12;
    func_0066365F(arg0, arg1, arg2);
    local_1Cl = arg2->f00 * arg2->f00 + arg2->f04 * arg2->f04 + arg2->f08 * arg2->f08 >> 12;
    local_1Cl = func_00663208(local_1Cl);
    local_18e = func_00662033(local_1Cl, local_4i);
    func_00663370(arg2, arg2);
    return local_18e;
}

/* @draft 0x005D3261 ff7 func_005D3261 */
void func_005D3261(int arg0, S_005D3261_C *arg1, S_005D3261_10 *arg2)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_10 = func_00661FF8(arg0);
    local_Ci = func_00661FBD(arg0);
    local_24k = 0x1000 - local_Ci;
    local_1Cj = arg2->f00;
    local_4i = arg2->f04;
    local_14b = arg2->f08;
    local_20i = local_1Cj * local_1Cj >> 12;
    local_8h = local_4i * local_4i >> 12;
    local_18e = local_14b * local_14b >> 12;
    arg1->f00 = local_20i + ((0x1000 - local_20i) * local_Ci >> 12);
    arg1->f02 = ((local_1Cj * local_4i >> 12) * local_24k >> 12) - (local_14b * local_10 >> 12);
    arg1->f04 = ((local_1Cj * local_14b >> 12) * local_24k >> 12) + (local_4i * local_10 >> 12);
    arg1->f06 = ((local_1Cj * local_4i >> 12) * local_24k >> 12) + (local_14b * local_10 >> 12);
    arg1->f08 = local_8h + ((0x1000 - local_8h) * local_Ci >> 12);
    arg1->f0A = ((local_4i * local_14b >> 12) * local_24k >> 12) - (local_1Cj * local_10 >> 12);
    arg1->f0C = ((local_1Cj * local_14b >> 12) * local_24k >> 12) - (local_4i * local_10 >> 12);
    arg1->f0E = ((local_4i * local_14b >> 12) * local_24k >> 12) + (local_1Cj * local_10 >> 12);
    arg1->f10 = local_18e + ((0x1000 - local_18e) * local_Ci >> 12);
}

/* @draft 0x005D33FD ff7 func_005D33FD */
void func_005D33FD(S_005D33FD_8 *arg0, S_005D33FD_C *arg1, S_005D33FD_10 *arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    local_14i = arg0->f00 - arg1->f00;
    local_10d = arg0->f02 - arg1->f02;
    local_Cf = arg0->f04 - arg1->f04;
    local_4i = arg2->f00 * local_14i + arg2->f04 * local_10d + arg2->f08 * local_Cf >> 12;
    arg0->f00 -= local_4i * arg2->f00 >> 12;
    arg0->f02 -= local_4i * arg2->f04 >> 12;
    arg0->f04 -= local_4i * arg2->f08 >> 12;
}

/* @draft 0x005D34BC ff7 func_005D34BC */
s16 func_005D34BC(S_005D34BC_8 *arg0, S_005D34BC_C *arg1, S_005D34BC_10 *arg2)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int unused_14o;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_20k = 0;
    local_1Cl = -0x1000;
    local_18g = 0;
    local_4i = arg0->f00 * arg2->f00 + arg0->f02 * arg2->f04 + arg0->f04 * arg2->f08;
    local_8g = arg1->f00 * arg2->f00 + arg1->f02 * arg2->f04 + arg1->f04 * arg2->f08;
    local_Ch = local_20k * arg2->f00 + local_1Cl * arg2->f04 + local_18g * arg2->f08 >> 12;
    local_10c = (local_8g - local_4i) / local_Ch;
    return local_10c;
}

/* @draft 0x005D3571 ff7 func_005D3571 */
void func_005D3571(void)
{
    D_00C10118 = (S_0044246C_m50 *)(!D_00BE3EF8 ? D_00BF8118 : D_00C04118);
    if (D_00BF756C <= 1) {
        *D_00BF8110 = -1;
    }
}

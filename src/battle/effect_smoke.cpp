#include "game.h"

/* @draft 0x005BE400 ff7 func_005BE400 */
void func_005BE400(int arg0)
{
    S_005BE400_m4 *local_4i;

    local_4i = (S_005BE400_m4 *)(func_005BED02((int)func_005BE452) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i->f00 = arg0;
    local_4i->f10 = D_00BD2828[arg0].f06;
    local_4i->f0E = local_4i->f10;
}

/* @draft 0x005BE452 ff7 func_005BE452 */
void func_005BE452(void)
{
    int local_10i;
    S_005BE452_mC *local_Cd;
    int local_8e;
    S_005BE452_m4 *local_4i;

    local_4i = (S_005BE452_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_8e = local_4i->f00;
    local_10i = *(s8 *)((char *)D_00BD2828 + local_8e * 6892 + (local_4i->f02 & 1) + 54);
    if (local_10i != -1) {
        local_Cd = (S_005BE452_mC *)(func_005BED02((int)func_005BE519) * 32 + (int)&D_00BEDA50[0].f00);
        func_005D2D70(local_8e, local_10i, (P_00BADF18 *)((int)local_Cd + 4));
        local_Cd->f06 = 0;
        local_Cd->f0E = local_4i->f0E;
        local_Cd->f10 = local_4i->f10;
    }
    local_4i->f02++;
    if (local_4i->f02 == 4) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005BE519 ff7 func_005BE519 */
void func_005BE519(void)
{
    int local_8;
    S_005BE519_m4 *local_4i;

    local_4i = (S_005BE519_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    Matrix local_28g = {0, 0, 0,  0, 0, 0,  0, 0, 0x1000};
    D_008F42A8 = func_00428470(1, D_0099F688);
    D_008F429C = local_4i->f02 * 32;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)&local_28g + 18), (int *)(int)&local_8);
    *(int *)((char *)&local_28g + 26) -= local_4i->f10 >> 4;
    *(s16 *)&local_28g = local_4i->f0E + (local_4i->f0E * local_4i->f02 >> 3);
    *(s16 *)((char *)&local_28g + 8) = local_4i->f10 + (local_4i->f10 * local_4i->f02 >> 3);
    func_00663133((S_00663133_8 *)(int)&local_28g);
    func_006631C7((S_00660E0B_8 *)(int)&local_28g);
    func_005D2532((S_005D2532_8 *)D_008F4298, D_00BD27D8 + 112, 12, 0);
    if (!D_00DB2454 && local_4i->f02++ >= 7) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005BE686 ff7 func_005BE686 */
void func_005BE686(int arg0, s16 arg1, s16 arg2)
{
    S_005BE686_m4 *local_4i;

    local_4i = (S_005BE686_m4 *)(func_005BED02((int)func_005BE6D0) * 32 + (int)&D_00BEDA50[0].f00);
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)arg0;
    local_4i->f0E = arg1;
    local_4i->f10 = arg2;
}

/* @draft 0x005BE6D0 ff7 func_005BE6D0 */
void func_005BE6D0(void)
{
    int unused_8d;
    S_005BE6D0_m4 *local_4i;

    local_4i = (S_005BE6D0_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_008F4270 = func_00428470(1, D_0099F688);
    D_008F4264 = local_4i->f02 * 32;
    D_008F4278 = local_4i->f0E;
    D_008F4280 = local_4i->f10;
    func_005D2A15((P_009E5084 *)((int)local_4i + 4), -local_4i->f0E >> 4, (S_005D2B8F_C *)&D_008F4278);
    func_00663133((S_00663133_8 *)&D_008F4278);
    func_006631C7((S_00660E0B_8 *)&D_008F4278);
    func_005D2532((S_005D2532_8 *)D_008F4260, D_00BD27D8 + 112, 12, 0);
    if (!D_00DB2454 && local_4i->f02++ >= 7) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005BE7B4 ff7 func_005BE7B4 */
void func_005BE7B4(s16 arg0, int arg1, s16 arg2, s16 arg3, s16 arg4)
{
    S_005BE7B4_m4 *local_4i;

    local_4i = (S_005BE7B4_m4 *)(func_005BED02((int)func_005BE814) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i->f12 = arg0;
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)arg1;
    local_4i->f0C = arg2;
    local_4i->f0E = arg3;
    local_4i->f10 = arg4;
}

/* @draft 0x005BE814 ff7 func_005BE814 */
void func_005BE814(void)
{
    S_005BE814_m10 *local_10i;
    S_005D2B8F_C *local_Cd;
    P_00BADF18 *local_8e;
    S_005BE814_m4 *local_4i;

    local_4i = (S_005BE814_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00DB2454) {
    } else if (!local_4i->f0C--) {
        local_8e = (P_00BADF18 *)func_00660AC0(0);
        local_Cd = (S_005D2B8F_C *)((int)local_8e + 8);
        local_10i = (S_005BE814_m10 *)(func_005BED02((int)func_005BE6D0) * 32 + (int)&D_00BEDA50[0].f00);
        func_00662598((P_009E5084 *)(local_4i->f12 * 0x1aec + (int)&D_00BD2828[0].f15E), local_Cd);
        func_006617FF(local_Cd, (P_009E5084 *)((int)local_4i + 4), local_8e);
        local_10i->f04 = D_00BD2828[local_4i->f12].f166 + local_8e->f00;
        local_10i->f06 = D_00BD2828[local_4i->f12].f168 + local_8e->f02;
        local_10i->f08 = D_00BD2828[local_4i->f12].f16A + local_8e->f04;
        local_10i->f0E = local_4i->f0E;
        local_10i->f10 = local_4i->f10;
        local_4i->f00 = 0xffff;
    }
}

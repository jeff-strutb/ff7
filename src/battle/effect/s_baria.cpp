#include "game.h"

/* @draft 0x00438BF0 ff7 func_00438BF0 */
void func_00438BF0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009A019C) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_007B9248;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = (S_00428FFC_mC *)1;
        local_8g->f08 = func_005DFEA7("EFFECT/S_BARIA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009A019C, local_18e);
    }
}

/* @draft 0x00438C80 ff7 func_00438C80 */
void func_00438C80(int arg0)
{
    func_00438BF0();
    D_007B928C = 136;
    func_00438CA2(arg0, 0);
}

/* @draft 0x00438CA2 ff7 func_00438CA2 */
void func_00438CA2(int arg0, int arg1)
{
    S_00438CA2_m10 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = 0;
    local_8e = 1;
    local_4i = 2;
    local_10i = (S_00438CA2_m10 *)(func_005BED02((int)func_00438D03) * 32 + (int)&D_00BEDA50[0].f00);
    local_10i->f08 = arg0;
    local_10i->f04 = func_00688905(*(int *)((char *)&local_Cd + arg1 * 4), D_009A019C);
}

/* @draft 0x00438D03 ff7 func_00438D03 */
void func_00438D03(void)
{
    int local_4Cm[4];
    int local_3Ck[2];
    int local_34i[2];
    s16 local_2Ci;
    int local_28g;
    S_00438D03_m24 *local_24d;
    s16 local_20e[2];
    s16 local_1Cf;
    S_00438D03_m18 *local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24d = (S_00438D03_m24 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_18p = (S_00438D03_m18 *)(local_24d->f08 * 0x1aec + (int)&D_00BD2828[0].f00);
    func_00662598((P_009E5084 *)((int)local_18p + 350), (S_005D2B8F_C *)(int)local_4Cm);
    local_8h = local_18p->f06;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_4Cm, (P_00A97BB4 *)(int)&local_10n);
    func_005D2D70(local_24d->f08, local_18p->f2B, (P_00BADF18 *)(int)local_20e);
    local_20e[0] -= func_00661FF8(local_18p->f160) * (local_18p->f12 + 100) >> 12;
    local_1Cf -= func_00661FBD(local_18p->f160) * (local_18p->f12 + 100) >> 12;
    *(int *)((char *)local_3Ck + 2) = local_20e[0] * local_18p->f06 >> 12;
    *(int *)((char *)local_3Ck + 6) = local_20e[1] * local_18p->f06 >> 12;
    *(int *)((char *)local_34i + 2) = local_1Cf * local_18p->f06 >> 12;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Cm, (S_00660E0B_8 *)(int)local_4Cm);
    func_00663133((S_00663133_8 *)(int)local_4Cm);
    func_006631C7((S_00660E0B_8 *)(int)local_4Cm);
    local_14a = local_24d->f02;
    if (local_14a < 4) {
        local_28g = (local_14a << 12) / 4;
        local_2Ci = 0x1000 - local_28g;
    } else {
        local_14a -= 4;
        if (local_14a < 8) {
            local_2Ci = 0;
        } else {
            local_14a -= 8;
            if (local_14a < 4) {
                local_28g = (local_14a << 12) / 4;
                local_2Ci = local_28g;
            } else {
                local_24d->f00 = 0xffff;
                return;
            }
        }
    }
    if (!D_00DB2454) {
        local_24d->f02++;
    }
    func_00438F00(local_24d->f04, local_2Ci);
}

/* @draft 0x00438F00 ff7 func_00438F00 */
void func_00438F00(int arg0, s16 arg1)
{
    D_007B9288 = arg0;
    D_007B9292 = arg1;
    func_00662E1F(0, 0, 0);
    func_00661F59();
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007B9288, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00661F07();
    func_00661F59();
    D_007B928C |= 1;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007B9288, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00661F07();
    func_00661F59();
    D_007B928C |= 2;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007B9288, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00661F07();
    D_007B928C &= ~0x1;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007B9288, D_00BD27D8 + 112, 12, D_00BEC990);
    D_007B928C &= ~0x2;
}

/* @draft 0x00439010 ff7 func_00439010 */
void func_00439010(int arg0)
{
    func_00438BF0();
    D_007B928C = 168;
    func_00438CA2(arg0, 1);
}

/* @draft 0x00439032 ff7 func_00439032 */
void func_00439032(int arg0)
{
    func_00438BF0();
    D_007B928C = 136;
    func_00438CA2(arg0, 2);
}

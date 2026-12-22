#include "game.h"

/* @draft 0x005396E0 ff7 func_005396E0 */
void func_005396E0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5672C) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_00899280;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/HAKAI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5672C, local_18e);
    }
}

/* @draft 0x00539770 ff7 func_00539770 */
void func_00539770(int arg0, int arg1)
{
    func_005396E0();
    func_0053978A(arg0, arg1);
}

/* @draft 0x0053978A ff7 func_0053978A */
void func_0053978A(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_005397BA);
    func_00430CA2(390, arg1, 0);
}

/* @draft 0x005397BA ff7 func_005397BA */
void func_005397BA(s16 arg0, s16 arg1)
{
    S_005397BA_m4 *local_4i;

    local_4i = (S_005397BA_m4 *)(func_005BEBC0((int)func_005397F3) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x005397F3 ff7 func_005397F3 */
void func_005397F3(void)
{
    s16 local_Cb;
    S_005397F3_m8 *local_8;
    S_005397F3_m4 *local_4i;

    local_4i = (S_005397F3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = local_4i->f02 % 2 * 32 + 32;
    D_00BEC990 = func_005BD3A6(0, 0, local_Cb);
    if (D_00DB2454) {
        return;
    }
    if (local_4i->f02 < 22) {
        local_8 = (S_005397F3_m8 *)(func_005BEBC0((int)func_00539989) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(local_4i->f1C, rand() % D_00BD2828[local_4i->f1C].f10, (P_00BADF18 *)((int)local_8 + 4));
        local_8->f04 += rand() % 400 - 200;
        local_8->f06 += rand() % 400 - 200;
        local_8->f08 += rand() % 400 - 200;
        local_8->f18 = rand() % 0x1000 + 0x1800;
        local_8->f16 = rand() % 2;
    }
    local_4i->f02++;
    if (local_4i->f02 == 30) {
        func_005C00C8(local_4i->f1C);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00539989 ff7 func_00539989 */
void func_00539989(void)
{
    int local_Cb;
    int local_8;
    S_00539989_m4 *local_4i;

    local_4i = (S_00539989_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 0;
    local_8 = 1;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, 0);
    D_008992A8 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B5672C);
    D_008992AC = func_00688945(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B5672C);
    D_008992B4 = local_4i->f02;
    D_00B56728 = func_005D1F6B((S_005D1F6B_8 *)&D_008992A8, D_00BD27D8 + 112, 12, D_00B56728);
    if (D_008992A8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008992A8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

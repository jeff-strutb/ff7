#include "game.h"

/* @draft 0x0078E310 ff7 func_0078E310 */
void func_0078E310(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    S_0078E310_m4 *local_4i;

    local_4i = (S_0078E310_m4 *)func_00660AC0(0);
    local_4i->f00 = -D_00978A3C - D_00978A34;
    if (!D_00978A90) {
        local_4i->f00 -= D_00978A44;
    }
    local_4i->f02 = -D_00978A46 - D_00978A3E - D_00978A36;
    local_4i->f04 = -D_00978A48 - D_00978A40 - D_00978A38;
    func_0078E434(local_4i, (S_005D2B8F_C *)D_00E8ACE0);
    local_14i = D_009789F8 >> 12;
    local_10d = D_009789FC >> 12;
    local_Cf = D_00978A00 >> 12;
    func_00663133((S_00663133_8 *)D_00E8ACE0);
    func_00661763((S_005D2B8F_C *)D_00E8ACE0, (P_00A21A58 *)(int)&local_14i, (S_00661763_10 *)((int)local_4i + 8));
    D_00E8ACF2 = -local_4i->f08;
    D_00E8ACF6 = -local_4i->f0C;
    D_00E8ACFA = -local_4i->f10 + D_00978A6C;
    func_006631C7((S_00660E0B_8 *)D_00E8ACE0);
}

/* @draft 0x0078E434 ff7 func_0078E434 */
void func_0078E434(S_0078E310_m4 *arg0, S_005D2B8F_C *arg1)
{
    s16 local_58i;
    int local_54j;
    s16 local_50g;
    int local_4Cj;
    s16 local_48h;
    int local_44e;
    int local_40g;
    int local_3C;
    int local_38c;
    int unused_34n;
    int local_30e;
    int local_2Ce;
    int local_28c;
    int unused_24l;
    int local_20p;
    int local_1Cd;
    int local_18n;
    int unused_14i;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    *(int *)&local_48h = func_00661FBD(arg0->f00 + 0x1000 & 0xfff);
    local_44e = func_00661FF8(arg0->f00 + 0x1000 & 0xfff);
    arg1->f00 = 0x1000;
    arg1->f02 = 0;
    arg1->f04 = 0;
    arg1->f06 = 0;
    arg1->f08 = local_48h;
    arg1->f0A = -local_44e;
    arg1->f0C = 0;
    arg1->f0E = local_44e;
    arg1->f10 = local_48h;
    *(int *)&local_50g = func_00661FBD(arg0->f02 + 0x1000 & 0xfff);
    local_4Cj = func_00661FF8(arg0->f02 + 0x1000 & 0xfff);
    local_40g = local_50g;
    local_3C = 0;
    local_38c = (s16)-local_4Cj;
    local_20p = 0;
    local_1Cd = 0x1000;
    local_18n = 0;
    local_30e = *(s16 *)&local_4Cj;
    local_2Ce = 0;
    local_28c = local_50g;
    func_00661763(arg1, (P_00A21A58 *)(int)&local_40g, (S_00661763_10 *)(int)&local_10o);
    local_40g = local_10o;
    local_3C = local_Ck;
    local_38c = local_8i;
    func_00661763(arg1, (P_00A21A58 *)(int)&local_20p, (S_00661763_10 *)(int)&local_10o);
    local_20p = local_10o;
    local_1Cd = local_Ck;
    local_18n = local_8i;
    func_00661763(arg1, (P_00A21A58 *)(int)&local_30e, (S_00661763_10 *)(int)&local_10o);
    local_30e = local_10o;
    local_2Ce = local_Ck;
    local_28c = local_8i;
    *(int *)&local_58i = func_00661FBD(arg0->f04 + 0x1000 & 0xfff);
    local_54j = func_00661FF8(arg0->f04 + 0x1000 & 0xfff);
    arg1->f00 = local_58i;
    arg1->f02 = -local_54j;
    arg1->f04 = 0;
    arg1->f06 = local_54j;
    arg1->f08 = local_58i;
    arg1->f0A = 0;
    arg1->f0C = 0;
    arg1->f0E = 0;
    arg1->f10 = 0x1000;
    func_00661763(arg1, (P_00A21A58 *)(int)&local_40g, (S_00661763_10 *)(int)&local_10o);
    local_40g = local_10o;
    local_3C = local_Ck;
    local_38c = local_8i;
    func_00661763(arg1, (P_00A21A58 *)(int)&local_20p, (S_00661763_10 *)(int)&local_10o);
    local_20p = local_10o;
    local_1Cd = local_Ck;
    local_18n = local_8i;
    func_00661763(arg1, (P_00A21A58 *)(int)&local_30e, (S_00661763_10 *)(int)&local_10o);
    local_30e = local_10o;
    local_2Ce = local_Ck;
    local_28c = local_8i;
    arg1->f00 = local_40g;
    arg1->f06 = local_3C;
    arg1->f0C = local_38c;
    arg1->f02 = local_20p;
    arg1->f08 = local_1Cd;
    arg1->f0E = local_18n;
    arg1->f04 = local_30e;
    arg1->f0A = local_2Ce;
    arg1->f10 = local_28c;
}

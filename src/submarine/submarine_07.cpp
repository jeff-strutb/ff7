#include "game.h"

/* @draft 0x00795CD0 ff7 func_00795CD0 */
void func_00795CD0(S_00795CD0_8 *arg0)
{
    s16 local_170l[2];
    s16 local_16Cp[2];
    s16 local_168l[2];
    s16 local_164m[2];
    s16 local_160n;
    int unused_15Cl[3];
    S_00795CD0_m150 *local_150k;
    float local_14Cn;
    S_00795CD0_m148 *local_148;
    float local_144l;
    S_00795CD0_m140 *local_140l;
    float local_13Co;
    int local_138l;
    int local_134i;
    int local_130i;
    int local_12Cm;
    S_00663133_8 *local_128j;
    int local_124j[16];
    int *local_E4n;
    int local_E0k;
    S_00795CD0_mDC *local_DCn;
    int local_D8k[8];
    int local_B8l;
    int *local_B4m;
    float local_B0m;
    float local_ACp;
    float local_A8j;
    float local_A4j;
    float local_A0j;
    float local_9Cd;
    float local_98a;
    float local_94a;
    float local_90a;
    float local_8Ca;
    float local_88n;
    float local_84;
    int local_80p;
    int local_7Cc[16];
    float local_3Cd;
    float local_38m;
    float local_34n;
    float local_30n;
    float local_2Ca;
    float local_28o;
    float local_24o;
    float local_20o;
    float local_1Co;
    int local_18l;
    int local_14;
    int local_10m;
    int unused_Cp;
    u8 local_8i[4];
    int local_4i;

    local_DCn = arg0->f00;
    local_E4n = arg0->f04;
    local_B4m = arg0->f08;
    local_4i = arg0->f0C;
    local_8i[3] = 255;
    local_160n = 0x1000;
    local_168l[0] = local_160n;
    local_170l[0] = local_168l[0];
    local_164m[1] = 0;
    local_164m[0] = local_164m[1];
    local_168l[1] = local_164m[0];
    local_16Cp[1] = local_168l[1];
    local_16Cp[0] = local_16Cp[1];
    local_170l[1] = local_16Cp[0];
    func_0066206B(D_00ECBC60, (S_005D2B8F_C *)(int)local_170l);
    func_0066228D(D_00ECBC64, (S_005D2B8F_C *)(int)local_170l);
    func_0066217C(D_00ECBC62, (S_005D2B8F_C *)(int)local_170l);
    func_00663133((S_00663133_8 *)D_00E8ACE0);
    func_00661AF5((S_005D2B8F_C *)D_00E8ACE0, (S_005D2B8F_C *)(int)local_170l, (S_00663133_8 *)(int)local_D8k);
    func_006631C7((S_00660E0B_8 *)D_00E8ACE0);
    func_0066298C((P_009E5084 *)&D_00ECBC58, (P_00A21A58 *)(int)&local_18l, (int *)(int)&local_B8l);
    func_00663133((S_00663133_8 *)(int)local_D8k);
    local_128j = func_00660ACD();
    local_128j->f12 = local_18l;
    local_128j->f16 = local_14;
    local_128j->f1A = local_10m;
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_7Cc);
    func_0067C95F((int)local_7Cc, (int)local_124j);
    for (local_E0k = 0; local_E0k < local_4i; local_E0k++) {
        local_134i = local_E4n[local_E0k];
        local_138l = local_134i & 0xff;
        local_12Cm = (u8)(local_134i >> 8);
        local_130i = (u8)(local_134i >> 16);
        local_80p = 0;
        local_3Cd = (float)local_DCn[local_138l].f00;
        local_38m = (float)local_DCn[local_138l].f02;
        local_34n = (float)local_DCn[local_138l].f04;
        local_30n = (float)local_DCn[local_12Cm].f00;
        local_2Ca = (float)local_DCn[local_12Cm].f02;
        local_28o = (float)local_DCn[local_12Cm].f04;
        local_24o = (float)local_DCn[local_130i].f00;
        local_20o = (float)local_DCn[local_130i].f02;
        local_1Co = (float)local_DCn[local_130i].f04;
        func_0066C8B0((int)local_124j, (int)&local_3Cd, (int)&local_B0m);
        if (local_A4j > 0.0) {
            func_0066C8B0((int)local_124j, (int)&local_30n, (int)&local_A0j);
            if (local_94a > 0.0) {
                func_0066C8B0((int)local_124j, (int)&local_24o, (int)&local_90a);
                if (local_84 > 0.0) {
                    local_80p = func_0066DC3B(1, D_00ECBC50);
                    if (local_80p) {
                        local_8i[2] = (u32)(*local_B4m << 24) >> 24;
                        local_8i[1] = (u32)(*local_B4m << 16) >> 24;
                        local_8i[0] = (u32)(*local_B4m * 256) >> 24;
                        local_B4m++;
                        local_13Co = 1.0f / local_A4j;
                        local_140l = (S_00795CD0_m140 *)D_00ECBC50->f70;
                        local_140l->f00 = local_B0m * local_13Co;
                        local_140l->f04 = local_ACp * local_13Co;
                        local_140l->f08 = local_A8j * local_13Co;
                        local_140l->f0C = *(int *)&local_13Co;
                        local_140l->f10 = *(int *)local_8i;
                        local_8i[2] = (u32)(*local_B4m << 24) >> 24;
                        local_8i[1] = (u32)(*local_B4m << 16) >> 24;
                        local_8i[0] = (u32)(*local_B4m * 256) >> 24;
                        local_B4m++;
                        local_144l = 1.0f / local_94a;
                        local_148 = (S_00795CD0_m148 *)((int)D_00ECBC50->f70 + 32);
                        local_148->f00 = local_A0j * local_144l;
                        local_148->f04 = local_9Cd * local_144l;
                        local_148->f08 = local_98a * local_144l;
                        local_148->f0C = *(int *)&local_144l;
                        local_148->f10 = *(int *)local_8i;
                        local_8i[2] = (u32)(*local_B4m << 24) >> 24;
                        local_8i[1] = (u32)(*local_B4m << 16) >> 24;
                        local_8i[0] = (u32)(*local_B4m * 256) >> 24;
                        local_B4m++;
                        local_14Cn = 1.0f / local_84;
                        local_150k = (S_00795CD0_m150 *)((int)D_00ECBC50->f70 + 64);
                        local_150k->f00 = local_90a * local_14Cn;
                        local_150k->f04 = local_8Ca * local_14Cn;
                        local_150k->f08 = local_88n * local_14Cn;
                        local_150k->f0C = *(int *)&local_14Cn;
                        local_150k->f10 = *(int *)local_8i;
                    }
                }
            }
        }
        if (!local_80p) {
            local_B4m += 3;
        }
    }
}

/* @draft 0x00796318 ff7 func_00796318 */
void func_00796318(S_0040AA70_m8 *arg0)
{
    func_00660965(0, arg0);
    func_0066E00A(D_00ECBC50, arg0);
}

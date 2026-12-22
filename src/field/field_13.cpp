#include "game.h"

#pragma pack(push, 1)
/* the stored colour lists of one model */
typedef struct LitModel {
    int unk0000;                      /* 0x0000 */
    S_00428FFC_mC *colours[25][300]; /* 0x0004 */
} LitModel;
#pragma pack(pop)

/* @draft 0x0064F5F0 ff7 func_0064F5F0 */
int func_0064F5F0(S_0063922B_m4 *arg0, S_0064F840_14 *arg1, int arg2, int arg3, int arg4, int arg5)
{
    S_00428FFC_mC *local_18;
    int local_14g;
    S_00428FFC_mC *local_10e;
    int local_Cg;
    S_00428FFC_mC *local_8g;
    S_00428FFC_mC *local_4i;

    local_4i = arg0->fB4;
    D_00D76E0C = 1;
    if (local_4i) {
        local_8g = (S_00428FFC_mC *)*(int *)((char *)local_4i + 20);
        for (local_Cg = 0; local_Cg < *(int *)((char *)local_4i + 16); local_Cg++) {
            if (*(int *)((char *)local_8g + 16) > 0 && (local_10e = (S_00428FFC_mC *)*(int *)((char *)local_8g + 24)) != 0) {
                for (local_14g = 0; local_14g < *(int *)((char *)local_8g + 16); local_14g++) {
                    if (*(int *)((char *)local_10e + 4)) {
                        local_18 = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_10e + 4) + 4);
                        func_0064F6C4(local_18, arg1, arg3, arg4, arg5);
                    }
                    *(int *)&local_10e += 8;
                }
            }
            *(int *)&local_8g += 28;
        }
    }
    return 1;
}

/* WHAT IT DOES: Gives every polygon group of a field model its lit colours, new or from the store.
 * HOW: Goes through the groups of the model's parts and counts them in D_00D767E8. With a store in place the colour
 *      list is taken from it, else func_0064F840 makes the list and it is put into the store.
 * Entry: the model, the light, two numbers that choose the store's row, nonzero to use the store.
 * Exit: nothing; the groups' colour lists, the store D_00CF2860 and D_00D767E8 are changed. */
/* @implements 0x0064F6C4 ff7 func_0064F6C4 */
void func_0064F6C4(S_00428FFC_mC *arg0, S_0064F840_14 *arg1, int arg2, int arg3, int arg4)
{
    int local_18;
    S_0069F135_m28 *local_14g;
    S_0064F840_C *local_10e;
    int local_Cg;
    S_0068DC65_m8 *local_8g;
    S_0040AA70_m8 *local_4i;

    if (D_00D76E0C) {
        D_00D767E8 = 0;
        D_00D76E0C = 0;
    }
    if (arg0) {
        local_4i = func_00675C8B();
        for (local_Cg = 0; local_Cg < *(int *)((char *)arg0 + 16); local_Cg++) {
            local_8g = func_0066FB56(local_Cg, arg0, local_4i);
            if (local_8g) {
                local_14g = local_8g->f08;
                local_10e = local_8g->f18;
                if (local_14g && local_10e) {
                    for (local_18 = 0; local_18 < local_8g->f04; local_18++) {
                        if (arg4) {
                            local_14g->f10 = ((LitModel *)D_00CF2860)[arg2].colours[arg3][D_00D767E8];
                        } else {
                            func_0064F840(local_14g, local_10e, *(int *)((char *)arg0->f40 + 20), arg1, (int)local_14g + 16);
                            ((LitModel *)D_00CF2860)[arg2].colours[arg3][D_00D767E8] = local_14g->f10;
                        }
                        local_14g++;
                        local_10e++;
                        D_00D767E8++;
                    }
                }
                func_0066FB04(local_Cg, arg0, local_4i);
            }
        }
    }
}

/* @draft 0x0064F840 ff7 func_0064F840 */
void func_0064F840(S_0069F135_m28 *arg0, S_0064F840_C *arg1, int arg2, S_0064F840_14 *arg3, int arg4)
{
    int local_C8a[4];
    S_00428FFC_mC *local_B8c;
    s16 local_B4p[2];
    s16 local_B0a;
    int local_ACa[16];
    int local_6Ci[16];
    int local_2Cg;
    int local_28e;
    int local_24b;
    int unused_20m;
    int local_1Cc;
    float local_18a;
    float local_14n;
    float local_10o;
    s16 local_Ck;
    int local_8i;
    int local_4i;

    local_Ck = arg3->f06;
    local_B4p[0] = (int)arg0->f00;
    local_B4p[1] = (int)arg0->f04;
    local_B0a = (int)arg0->f08;
    local_Ck++;
    if (!local_Ck) {
        local_Ck = 1;
    }
    func_006616C7((S_005D2B8F_C *)&D_00CF0A88[0].f00, (P_009E5084 *)(int)local_B4p, (S_006616C7_10 *)(int)&local_2Cg);
    local_2Cg += D_00CF0A9A[0];
    local_28e += D_00CF0A9E;
    local_24b += D_00CF0AA2;
    local_18a = (float)(arg3->f00 - local_2Cg);
    local_14n = (float)(arg3->f02 - local_28e);
    local_10o = (float)(arg3->f04 - local_24b);
    local_4i = func_006631F6((int)(local_18a * local_18a + local_14n * local_14n + local_10o * local_10o)) + 2;
    local_18a = (float)((int)local_18a << 12) / (float)local_4i;
    local_14n = (float)((int)local_14n << 12) / (float)local_4i;
    local_10o = (float)((int)local_10o << 12) / (float)local_4i;
    local_1Cc = ((local_Ck - local_4i < 0 ? 0 : local_Ck - local_4i) << 12) / local_Ck;
    local_18a = (float)((int)((float)local_1Cc * local_18a) >> 12);
    local_14n = (float)((int)((float)local_1Cc * local_14n) >> 12);
    local_10o = (float)((int)((float)local_1Cc * local_10o) >> 12);
    D_00D76DA0 = 0;
    D_00D76DA4 = arg3->f0C;
    D_00D76DA8 = *(int *)&local_18a;
    D_00D76DAC = *(int *)&local_14n;
    D_00D76DB0 = *(int *)&local_10o;
    func_0069A610(arg3->f0C, (S_0069A610_C *)D_00D76DB4);
    func_0069A79F((S_0069A79F_8 *)D_00D76DB4);
    local_18a = 0.0f;
    local_14n = 0.0f;
    local_10o = 0.0f;
    local_8i = 0;
    D_00D76DC4 = 0;
    D_00D76DC8 = local_8i;
    D_00D76DCC = *(int *)&local_18a;
    D_00D76DD0 = *(int *)&local_14n;
    D_00D76DD4 = *(int *)&local_10o;
    func_0069A610(local_8i, (S_0069A610_C *)D_00D76DD8);
    func_0069A79F((S_0069A79F_8 *)D_00D76DD8);
    D_00D76DE8 = 0;
    D_00D76DEC = local_8i;
    D_00D76DF0 = *(int *)&local_18a;
    D_00D76DF4 = *(int *)&local_14n;
    D_00D76DF8 = *(int *)&local_10o;
    func_0069A610(local_8i, (S_0069A610_C *)D_00D76DFC);
    func_0069A79F((S_0069A79F_8 *)D_00D76DFC);
    D_00D767F0 = 9;
    D_00D767F4 = 3;
    D_00D767F8 = (int)&D_00D76DA0;
    D_00D767FC = (int)&D_00D76DC4;
    D_00D76800 = (int)&D_00D76DE8;
    D_00D76824 = arg3->f08;
    func_0069A610(arg3->f08, (S_0069A610_C *)D_00D76804);
    func_0069A7EA((S_0069A7EA_8 *)D_00D76804, (S_0069A7EA_C *)D_00D76814);
    func_0069AC6E((S_0069AF9A_18 *)&D_00D767F0);
    D_00D76928 = 0;
    func_0066BF60((S_005EF440_m4 *)D_00D7692C);
    D_00D76970 = -0x1000000;
    func_006612A9((S_00663133_8 *)&D_00CF0A88[0].f00, (S_006612A9_C *)(int)local_ACa);
    func_0067B960((S_0067B960_8 *)(int)local_ACa, (S_0067CD44_C *)(int)local_6Ci);
    func_0069AD1F((S_005EF440_m4 *)(int)local_6Ci, (int)&D_00D767F0);
    local_B8c = arg1->f14;
    func_0069A610((int)local_B8c, (S_0069A610_C *)(int)local_C8a);
    func_0069A79F((S_0069A79F_8 *)(int)local_C8a);
    func_0068C5A5((int)local_B8c, (int)local_C8a, (int)D_00D768E8, arg1->f00, (int)arg1 + 4, (int)arg1 + 20, (int)arg0 + 16);
}

/* @draft 0x0064FC6E ff7 func_0064FC6E */
int func_0064FC6E(S_0063922B_m4 *arg0, S_0064F840_14 *arg1, S_0064E410_10 *arg2, int arg3, S_0064FC6E_18 *arg4)
{
    s16 local_3Cn;
    int local_38g;
    s16 local_34i;
    s16 local_30f;
    s16 local_2Cj;
    s16 local_28[2];
    s16 local_24e;
    int local_20b;
    int local_1Cf;
    int local_18p;
    int unused_14k;
    s16 local_10n;
    s16 local_Cj;
    s16 local_8h;
    s16 local_4i;

    local_38g = 0;
    local_30f = arg4->f00;
    local_10n = arg4->f02;
    local_4i = arg4->f04;
    local_Cj = arg4->f06;
    local_2Cj = arg4->f08;
    local_34i = arg4->f0A;
    local_8h = arg4->f0C;
    while ((local_3Cn = local_38g * local_8h) <= 288) {
        local_28[0] = (D_00CF1FB0[local_3Cn & 0xff].f02 >> local_10n) * local_30f;
        local_28[1] = (-D_00CF1FB0[local_3Cn & 0xff].f00 >> local_4i) * local_30f;
        local_24e = ((D_00CF1FB0[(u8)(local_3Cn >> local_2Cj)].f00 >> local_Cj) + local_34i) * local_30f;
        func_006616C7((S_005D2B8F_C *)&D_00CF0A88[0].f00, (P_009E5084 *)(int)local_28, (S_006616C7_10 *)(int)&local_20b);
        arg1->f00 = local_20b + D_00CF0A9A[0];
        arg1->f02 = local_1Cf + D_00CF0A9E;
        arg1->f04 = local_18p + D_00CF0AA2;
        func_0064F5F0(arg0, arg1, (int)arg2, arg3, local_38g, 0);
        local_38g++;
    }
    return 1;
}

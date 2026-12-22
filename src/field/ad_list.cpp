#include "game.h"

/* @draft 0x006460A0 ff7 func_006460A0 */
int func_006460A0(void)
{
    if (D_00CF16C0) {
        func_0065F610((int)D_00CF16C0, D_008FDF44, 83);
    }
    D_00CF16C0 = (P_00CF16C0 *)func_0065F871(0x3f0a8, "C:\\FF7\\field\\src\\ad_list.cpp", 86);
    if (!D_00CF16C0) {
        return 0;
    }
    func_00646120();
    return 1;
}

/* @draft 0x006460F3 ff7 func_006460F3 */
void func_006460F3(void)
{
    if (D_00CF16C0) {
        func_0065F610((int)D_00CF16C0, "C:\\FF7\\field\\src\\ad_list.cpp", 100);
        D_00CF16C0 = 0;
    }
}

/* @draft 0x00646120 ff7 func_00646120 */
void func_00646120(void)
{
    int local_4i;

    if (D_00CF16C0) {
        for (local_4i = 0; local_4i < 42; local_4i++) {
            D_00CF16C0[local_4i].f00 = 0;
        }
    }
}

/* @draft 0x00646161 ff7 func_00646161 */
void func_00646161(float arg0, float arg1, int arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5, int arg6)
{
    *(float *)((char *)D_00CF16C0 + arg6 * 6148 + D_00CF16C0[arg6].f00 * 24 + 4) = (float)D_00CF08B4 + arg0;
    *(float *)((char *)D_00CF16C0 + arg6 * 6148 + D_00CF16C0[arg6].f00 * 24 + 8) = (float)D_00CF08B8 + arg1;
    *(int *)((char *)D_00CF16C0 + arg6 * 6148 + D_00CF16C0[arg6].f00 * 24 + 12) = arg2;
    *(int *)((char *)D_00CF16C0 + arg6 * 6148 + D_00CF16C0[arg6].f00 * 24 + 16) = (int)arg3;
    *(int *)((char *)D_00CF16C0 + arg6 * 6148 + D_00CF16C0[arg6].f00 * 24 + 20) = (int)arg4;
    *(int *)((char *)D_00CF16C0 + arg6 * 6148 + D_00CF16C0[arg6].f00 * 24 + 24) = (int)arg5;
    D_00CF16C0[arg6].f00++;
}

/* @draft 0x006462A2 ff7 func_006462A2 */
void func_006462A2(void)
{
    S_006462A2_m30 *local_30k;
    S_006462A2_m2C *local_2Ck;
    S_006462A2_m28 *local_28i;
    S_00428FFC_mC *local_24g;
    S_006462A2_m20 *local_20d;
    S_006462A2_m1C *local_1Ch;
    S_006462A2_m18 *local_18c;
    S_00428FFC_mC *local_14p;
    int local_10a;
    int local_Cj;
    float local_8h;
    float local_4i;

    for (local_Cj = 0; local_Cj < 42; local_Cj++) {
        if (D_00CF16C0[local_Cj].f00 > 0) {
            if (!*(u16 *)((char *)D_00CF1320[local_Cj] + 24)) {
                local_4i = 0.0625f;
                local_8h = D_00CF08CC;
            } else {
                local_4i = 0.125f;
                local_8h = D_00CF08CC * 2.0f;
            }
            if (func_0066DC3B(D_00CF16C0[local_Cj].f00, (S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_Cj] + 8))) {
                if (*(u16 *)((char *)D_00CF1320[local_Cj] + 26) != 2) {
                    for (local_10a = 0; local_10a < D_00CF16C0[local_Cj].f00; local_10a++) {
                        *(u8 *)*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 120) = *(u8 *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 24);
                        *(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 124) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 24);
                        local_14p = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112);
                        *(int *)local_14p = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 4);
                        *(int *)((char *)local_14p + 4) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 8);
                        *(int *)((char *)local_14p + 8) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 12);
                        local_14p->f0C = 1.0f;
                        *(int *)((char *)local_14p + 16) = D_008FCA60;
                        local_14p->f14 = -1.7014118e+38f;
                        *(int *)((char *)local_14p + 24) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 16);
                        *(int *)((char *)local_14p + 28) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 20);
                        local_18c = (S_006462A2_m18 *)(*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112) + 32);
                        local_18c->f00 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 4);
                        local_18c->f04 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 8) + local_8h;
                        local_18c->f08 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 12);
                        local_18c->f0C = 0x3f800000;
                        local_18c->f10 = D_008FCA60;
                        local_18c->f14 = -0x1000000;
                        local_18c->f18 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 16);
                        local_18c->f1C = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 20) + local_4i;
                        local_1Ch = (S_006462A2_m1C *)(*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112) + 64);
                        local_1Ch->f00 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 4) + local_8h;
                        local_1Ch->f04 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 8);
                        local_1Ch->f08 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 12);
                        local_1Ch->f0C = 0x3f800000;
                        local_1Ch->f10 = D_008FCA60;
                        local_1Ch->f14 = -0x1000000;
                        local_1Ch->f18 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 16) + local_4i;
                        local_1Ch->f1C = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 20);
                        local_20d = (S_006462A2_m20 *)(*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112) + 96);
                        local_20d->f00 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 4) + local_8h;
                        local_20d->f04 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 8) + local_8h;
                        local_20d->f08 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 12);
                        local_20d->f0C = 0x3f800000;
                        local_20d->f10 = D_008FCA60;
                        local_20d->f14 = -0x1000000;
                        local_20d->f18 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 16) + local_4i;
                        local_20d->f1C = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 20) + local_4i;
                        *(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112) += *(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 64);
                        (*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 120))++;
                    }
                } else {
                    for (local_10a = 0; local_10a < D_00CF16C0[local_Cj].f00; local_10a++) {
                        local_24g = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112);
                        *(int *)local_24g = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 4);
                        *(int *)((char *)local_24g + 4) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 8);
                        *(int *)((char *)local_24g + 8) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 12);
                        local_24g->f0C = 1.0f;
                        *(int *)((char *)local_24g + 16) = D_008FCA60;
                        local_24g->f14 = -1.7014118e+38f;
                        *(int *)((char *)local_24g + 24) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 16);
                        *(int *)((char *)local_24g + 28) = *(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 20);
                        local_28i = (S_006462A2_m28 *)(*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112) + 32);
                        local_28i->f00 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 4);
                        local_28i->f04 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 8) + local_8h;
                        local_28i->f08 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 12);
                        local_28i->f0C = 0x3f800000;
                        local_28i->f10 = D_008FCA60;
                        local_28i->f14 = -0x1000000;
                        local_28i->f18 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 16);
                        local_28i->f1C = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 20) + local_4i;
                        local_2Ck = (S_006462A2_m2C *)(*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112) + 64);
                        local_2Ck->f00 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 4) + local_8h;
                        local_2Ck->f04 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 8);
                        local_2Ck->f08 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 12);
                        local_2Ck->f0C = 0x3f800000;
                        local_2Ck->f10 = D_008FCA60;
                        local_2Ck->f14 = -0x1000000;
                        local_2Ck->f18 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 16) + local_4i;
                        local_2Ck->f1C = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 20);
                        local_30k = (S_006462A2_m30 *)(*(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112) + 96);
                        local_30k->f00 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 4) + local_8h;
                        local_30k->f04 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 8) + local_8h;
                        local_30k->f08 = (S_00428FFC_mC *)*(int *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 12);
                        local_30k->f0C = 0x3f800000;
                        local_30k->f10 = D_008FCA60;
                        local_30k->f14 = -0x1000000;
                        local_30k->f18 = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 16) + local_4i;
                        local_30k->f1C = *(float *)((char *)D_00CF16C0 + local_Cj * 6148 + local_10a * 24 + 20) + local_4i;
                        *(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 112) += *(int *)((char *)*(int *)((char *)D_00CF1320[local_Cj] + 8) + 64);
                    }
                }
            }
            *(int *)((char *)D_00CF1320[local_Cj] + 20) = 1;
        }
    }
}

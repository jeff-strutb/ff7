#include "game.h"

/* @draft 0x00652140 ff7 func_00652140 */
void func_00652140(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00D772C4[local_4i].f04 = 0xffff;
        D_00D772C4[local_4i].f06 = 0;
    }
    D_00D771E8 = 0;
    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00D77040[local_4i] = local_4i + 1;
    }
}

/* @draft 0x006521BA ff7 func_006521BA */
s16 func_006521BA(S_006521BA_8 *arg0, s16 arg1)
{
    s16 local_8a;
    s16 local_4i;

    if (D_00D771E4 < 99) {
        D_00D771E4++;
        local_8a = func_00652365();
        *(Block220 *)((char *)D_00D771F0 + local_8a * 220) = *(Block220 *)arg0;
        local_4i = arg0->f2C;
        D_00D772C4[local_8a].f04 = local_8a;
        D_00D772C4[local_8a].f06 = 1;
        if (!arg1) {
            D_00D772C4[local_8a].f00 = (int)((Object *)D_00D7EABC)->func_006598CE(local_4i, D_00D7EABC, arg0->f00, arg0->f04, arg0->f08, arg0->f18, arg0->f1A, arg0->f1C);
        } else {
            D_00D772C4[local_8a].f00 = (int)((Object *)D_00D7EABC)->func_006598CE(local_4i, (S_006592CD_8 *)D_00D772C4[arg1].f00, arg0->f00, arg0->f04, arg0->f08, arg0->f18, arg0->f1A, arg0->f1C);
        }
    } else {
        local_8a = 0xffff;
    }
    return local_8a;
}

/* @draft 0x00652306 ff7 func_00652306 */
void func_00652306(S_006523B4_m20 *arg0)
{
    if (arg0->fD8 != -1) {
        D_00D771E4--;
        ((Object *)arg0->fD4)->func_0065933B();
        func_00652391(arg0->fD8);
        arg0->fD8 = 0xffff;
        arg0->fDA = 0;
    }
}

/* @draft 0x00652365 ff7 func_00652365 */
s16 func_00652365(void)
{
    s16 local_4i;

    local_4i = D_00D771E8;
    D_00D771E8 = D_00D77040[D_00D771E8];
    return local_4i;
}

/* @draft 0x00652391 ff7 func_00652391 */
void func_00652391(s16 arg0)
{
    D_00D77040[arg0] = D_00D771E8;
    D_00D771E8 = arg0;
}

/* @draft 0x006523B4 ff7 func_006523B4 */
void func_006523B4(void)
{
    S_006523B4_m20 *local_20k;
    s8 local_1Cl;
    s8 local_18g;
    S_006523B4_m14 *local_14e;
    int local_10c;
    S_00663133_8 *local_Ch;
    s16 local_8g;
    S_006523B4_m4 *local_4i;

    for (local_10c = 0; local_10c < 100; local_10c++) {
        local_20k = (S_006523B4_m20 *)(local_10c * 220 + (int)D_00D771F0);
        local_4i = (S_006523B4_m4 *)((int)local_20k + 40);
        local_8g = 0;
        if (local_20k->fDA) {
            local_1Cl = 2;
            local_18g = 0;
            switch (local_4i->f00) {
            case 1:
                local_14e = (S_006523B4_m14 *)(local_4i->f50 * 424 + (int)&D_00D7C9B8[0].f40);
                if (!local_4i->f0C) {
                    local_4i->f0C = 1;
                    local_4i->f10 = 0;
                    local_4i->f28 = 0;
                    local_4i->f2C = 0;
                }
                ((Object *)D_00D7EAB0)->func_00657ABB(D_00D76FE8 + local_4i->f28 + (local_14e->f20 >> 8), local_14e->f18 >> 8, local_20k, (S_00657ABB_14 *)((int)local_20k + 24));
                local_4i->f10++;
                local_4i->f28 -= 40;
                local_4i->f2C += rand() % 20;
                local_20k->f04 -= local_4i->f2C;
                if (local_4i->f10 > 10) {
                    func_00652306(local_20k);
                }
                break;
            case 2:
                if (!local_4i->f0C) {
                    local_4i->f0C = 1;
                    local_4i->f10 = 0;
                    local_4i->f28 = 0;
                    local_4i->f2C = 0;
                    local_4i->f30 = 0;
                }
                local_4i->f30++;
                local_4i->f30 %= 3;
                local_4i->f34 = local_4i->f30 + 170;
                ((Object *)local_20k->fD4)->func_0065939A(local_4i->f34);
                local_4i->f10++;
                if (local_4i->f10 > 2) {
                    func_00652306(local_20k);
                }
                break;
            case 3:
                if (!local_4i->f0C) {
                    local_4i->f0C = 1;
                    local_4i->f10 = 0;
                    local_4i->f28 = 0;
                    local_4i->f2C = 0;
                    local_4i->f30 = 0;
                }
                local_4i->f30++;
                local_4i->f30 %= 3;
                local_4i->f34 = local_4i->f30 + 178;
                ((Object *)local_20k->fD4)->func_0065939A(local_4i->f34);
                local_4i->f10++;
                if (local_4i->f10 > 1) {
                    func_00652306(local_20k);
                }
                break;
            case 4:
                if (!local_4i->f0C) {
                    local_4i->f0C = 1;
                    local_4i->f10 = 0;
                    local_4i->f28 = 0;
                    local_4i->f2C = -30;
                    local_4i->f30 = 0;
                }
                local_4i->f30++;
                local_20k->f1A += 256;
                local_20k->f04 += local_4i->f2C;
                local_4i->f2C++;
                local_4i->f10++;
                if (local_4i->f10 > 60) {
                    func_00652306(local_20k);
                }
            }
            local_Ch = local_20k->fD4;
            if (local_1Cl == 2) {
                func_0066239E((P_00B3F1F0 *)((int)local_20k + 24), local_Ch);
            }
            local_Ch->f12 = local_20k->f00;
            local_Ch->f16 = local_20k->f04;
            local_Ch->f1A = local_20k->f08;
            if (!local_18g) {
                ((Object *)local_20k->fD4)->func_006594E3(0);
            }
        }
    }
}

/* @draft 0x00652794 ff7 func_00652794 */
S_0065456D_m70 *func_00652794(int arg0, int arg1, int arg2, s16 arg3, s16 arg4)
{
    s16 local_4i;

    D_00D77108 = arg0;
    D_00D7710C = arg1;
    D_00D77110 = arg2;
    D_00D77130 = arg3;
    D_00D7713C = 1;
    D_00D77134 = arg4;
    D_00D771B0 = 0;
    local_4i = func_006521BA((S_006521BA_8 *)&D_00D77108, 0);
    if (local_4i >= 0) {
        return (S_0065456D_m70 *)(local_4i * 220 + (int)D_00D771F0);
    }
    return 0;
}

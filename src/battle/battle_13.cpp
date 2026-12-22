#include "game.h"

/* @draft 0x005BF2B0 ff7 func_005BF2B0 */
int func_005BF2B0(int arg0, int arg1)
{
    int local_4i;

    local_4i = (arg0 & 0xff0000) / arg1 & 0xff0000 | (arg0 & 0xff00) / arg1 & 0xff00 | (u8)((arg0 & 0xff) / arg1);
    return local_4i;
}

/* @draft 0x005BF2F8 ff7 func_005BF2F8 */
void func_005BF2F8(int arg0, int arg1, int arg2, u32 arg3, int arg4, s16 arg5)
{
    S_005BF2F8_m4 *local_4i;

    local_4i = (S_005BF2F8_m4 *)(func_005BED02((int)func_005BF38F) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i->f00 = arg3 >> 24;
    local_4i->f04 = arg0;
    local_4i->f08 = arg1;
    local_4i->f18 = -arg2;
    local_4i->f0C = 0;
    local_4i->f10 = arg3 & 0xffffff | 0x3a000000;
    local_4i->f14 = func_005BF2B0(arg3, arg4);
    local_4i->f1A = arg5;
    D_00BF7668 = (S_005BF766_m10 *)D_00D7FB00;
}

/* @draft 0x005BF38F ff7 func_005BF38F */
void func_005BF38F(void)
{
    int local_38g[8];
    S_005BF38F_m18 *local_18f;
    S_005BF38F_m14 *local_14d;
    S_005BF38F_m10 *local_10c;
    int local_Ch;
    S_005BF38F_m8 *local_8g;
    S_005BF38F_m4 *local_4i;

    local_8g = (S_005BF38F_m8 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_14d = (S_005BF38F_m14 *)func_00660AC0(0);
    local_4i = (S_005BF38F_m4 *)((int)local_14d + 30);
    local_10c = (S_005BF38F_m10 *)((int)local_4i + 16);
    if (D_00DB2454) {
    } else {
        func_00429328(local_8g->f04, local_8g->f08, (S_00663133_8 *)(int)local_38g);
        func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(int)local_38g, (S_00663133_8 *)local_14d);
        func_00663133((S_00663133_8 *)local_14d);
        func_006631C7((S_00660E0B_8 *)local_14d);
        local_10c->f00 = local_14d->f12;
        local_10c->f02 = local_14d->f16;
        local_10c->f04 = local_14d->f1A;
        local_10c->f08 = 0;
        local_10c->f0A = 0;
        local_10c->f0C = local_8g->f18;
        func_0066298C((P_009E5084 *)((int)local_10c + 8), (P_00A21A58 *)local_4i, (int *)(int)&local_Ch);
        local_10c->f08 = local_4i->f00;
        local_10c->f0A = local_4i->f04;
        local_10c->f0C = local_4i->f08;
        if (!local_8g->f00 && local_8g->f02 >= 2) {
            local_18f = (S_005BF38F_m18 *)(func_005BED02((int)func_005BF766) * 32 + (int)&D_00BEDA50[0].f00);
            local_18f->f04 = (local_10c->f00 - D_00BF7670[D_00BF7690].f00) / 4 + D_00BF7670[D_00BF7690].f00;
            local_18f->f06 = (local_10c->f02 - D_00BF7670[D_00BF7690].f02) / 4 + D_00BF7670[D_00BF7690].f02;
            local_18f->f08 = (local_10c->f04 - D_00BF7670[D_00BF7690].f04) / 4 + D_00BF7670[D_00BF7690].f04;
            local_18f->f0C = (local_10c->f08 - D_00BF7670[D_00BF7690].f08) / 4 + D_00BF7670[D_00BF7690].f08;
            local_18f->f0E = (local_10c->f0A - D_00BF7670[D_00BF7690].f0A) / 4 + D_00BF7670[D_00BF7690].f0A;
            local_18f->f10 = (local_10c->f0C - D_00BF7670[D_00BF7690].f0C) / 4 + D_00BF7670[D_00BF7690].f0C;
            local_18f->f14 = local_8g->f10;
            local_18f->f18 = local_8g->f14;
            local_18f->f1C = 0;
            if (local_8g->f0C) {
                local_8g->f0C->f1C = local_18f;
            }
            local_8g->f0C = local_18f;
        }
        local_18f = (S_005BF38F_m18 *)(func_005BED02((int)func_005BF766) * 32 + (int)&D_00BEDA50[0].f00);
        *(Block8 *)((char *)local_18f + 4) = *(Block8 *)local_10c;
        *(Block8 *)((char *)local_18f + 12) = *(Block8 *)((char *)local_10c + 8);
        *(Block8 *)((char *)D_00BF7670 + D_00BF7690 * 16) = *(Block8 *)local_10c;
        *(Block8 *)((char *)D_00BF7670 + D_00BF7690 * 16 + 8) = *(Block8 *)((char *)local_10c + 8);
        local_18f->f14 = local_8g->f10;
        local_18f->f18 = local_8g->f14;
        local_18f->f1C = 0;
        if (local_8g->f0C) {
            local_8g->f0C->f1C = local_18f;
        }
        local_8g->f0C = local_18f;
        local_8g->f02++;
        if (local_8g->f02 >= local_8g->f1A) {
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x005BF766 ff7 func_005BF766 */
void func_005BF766(void)
{
    S_005BF766_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    P_00A21A58 *local_14e;
    S_005BF766_m10 *local_10c;
    int local_Ch;
    S_005BF766_m8 *local_8g;
    int local_4i;

    local_8g = (S_005BF766_m8 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_14e = func_00660AC0(0);
    local_20k = local_8g->f1C;
    if (local_20k) {
        local_10c = D_00BF7668;
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        local_1Cl = func_006677B9((P_00A2AB88 *)((int)local_8g + 4), (S_006672BF_C *)((int)local_8g + 12), (S_006672BF_10 *)((int)local_20k + 4), (S_006672BF_14 *)((int)local_20k + 12), (int *)((int)local_10c + 8), (int *)((int)local_10c + 16), (int *)((int)local_10c + 24), (int *)((int)local_10c + 32), (int)&local_4i, (int *)(int)&local_Ch);
        if (!(local_Ch & 0x60000)) {
            local_10c->f00 = 0x8000000;
            local_10c->f0C = local_8g->f14;
            local_10c->f04 = local_10c->f0C;
            local_10c->f1C = local_20k->f14;
            local_10c->f14 = local_10c->f1C;
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    if (!D_00DB2454) {
        if (!(local_8g->f14 & 0xffffff)) {
            local_8g->f00 = 0xffff;
        }
        local_18g = local_8g->f14 & 0xffffff;
        local_18g -= local_8g->f18;
        if (local_18g < 0) {
            local_18g = 0;
        }
        local_8g->f14 = local_18g | 0x3a000000;
        local_8g->f04 += local_8g->f0C - local_8g->f04 >> 3;
        local_8g->f06 += local_8g->f0E - local_8g->f06 >> 3;
        local_8g->f08 += local_8g->f10 - local_8g->f08 >> 3;
    }
}

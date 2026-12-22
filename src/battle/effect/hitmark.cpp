#include "game.h"

/* @draft 0x00438580 ff7 func_00438580 */
void func_00438580(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009A0198) {
        local_E4o = 8;
        local_4i = (S_00428FFC_mC *)D_007B8AE0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = (S_00428FFC_mC *)1;
        local_8g->f08 = func_005DFEA7("EFFECT/HITMARK", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009A0198, local_18e);
    }
}

/* @draft 0x00438610 ff7 func_00438610 */
void func_00438610(int arg0, int arg1, int arg2, int arg3)
{
    S_00438610_m4 *local_4i;

    local_4i = (S_00438610_m4 *)(func_005BED02((int)func_0043867E) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i->f00 = arg1 & 0xff00;
    local_4i->f0C = D_007B9098[arg1 & 0xff];
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)arg0;
    local_4i->f12 = arg2;
    local_4i->f18 = arg3;
}

/* @draft 0x0043867E ff7 func_0043867E */
void func_0043867E(void)
{
    int unused_1Cg;
    S_0043867E_m18 *local_18f;
    S_004387DE_10 *local_14d;
    s8 local_10c;
    s8 local_Ch;
    S_0043867E_m18 *local_8g;
    int local_4i;

    local_14d = (S_004387DE_10 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_18f = local_14d->f0C;
    local_4i = 0;
    while ((local_Ch = *(u8 *)(*(char * *)&local_18f)++) != -1) {
        if (local_18f->f00 != -2) {
            if (local_Ch == local_14d->f02) {
                func_004387DE(local_18f, (int)local_14d + 4, local_14d);
            } else if (local_Ch > local_14d->f02) {
                local_4i = 1;
            }
            *(int *)&local_18f += 5;
        } else {
            local_8g = (S_0043867E_m18 *)D_007B8CD0[local_18f->f01];
            *(int *)&local_18f += 2;
            while ((local_10c = *(u8 *)(*(char * *)&local_8g)++) != -1) {
                if (local_Ch + local_10c == local_14d->f02) {
                    func_004387DE(local_8g, (int)local_14d + 4, local_14d);
                } else if (local_Ch + local_10c > local_14d->f02) {
                    local_4i = 1;
                }
                *(int *)&local_8g += 5;
            }
        }
    }
    if (!local_4i) {
        local_14d->f00 = 0xffff;
    }
    local_14d->f02++;
}

/* @draft 0x004387DE ff7 func_004387DE */
void func_004387DE(S_0043867E_m18 *arg0, int arg1, S_004387DE_10 *arg2)
{
    S_004387DE_m8 *local_8a;
    int local_4i;

    local_8a = (S_004387DE_m8 *)(func_005BED02((int)func_00438926) * 32 + (int)&D_00BEDA50[0].f00);
    *(Block8 *)((char *)local_8a + 4) = *(Block8 *)arg1;
    local_8a->f00 = arg0->f00 - 1 | arg2->f00;
    (*(int *)&arg0)++;
    if (arg2->f00 & 0x100) {
        local_8a->f14 = -(arg0->f00 * 8) * arg2->f12 >> 12;
        (*(int *)&arg0)++;
    } else {
        local_8a->f14 = arg0->f00 * 8 * arg2->f12 >> 12;
        (*(int *)&arg0)++;
    }
    local_8a->f16 = arg0->f00 * 8 * arg2->f12 >> 12;
    (*(int *)&arg0)++;
    local_8a->f18 = arg2->f18;
    local_4i = arg0->f00 * 256 * arg2->f12 >> 12;
    (*(int *)&arg0)++;
    local_8a->f12 = local_4i <= 0x7fff ? local_4i : 0x7fff;
    local_8a->f1A = arg0->f00 * 64;
    (*(int *)&arg0)++;
}

/* @draft 0x00438926 ff7 func_00438926 */
void func_00438926(void)
{
    P_00A21A58 *local_10i;
    int local_Cd;
    S_00663133_8 *local_8e;
    S_00438926_m4 *local_4i;

    local_4i = (S_00438926_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_10i = func_00660AC0(0);
    local_10i->f08 = 0x2c808080;
    local_10i->f0C = local_4i->f02 | 0x8000;
    local_10i->f0E = local_4i->f1A;
    D_007B91C8 = local_4i->f12;
    D_007B91C0 = D_007B91C8;
    D_007B91B8 = D_007B91C0;
    local_Cd = local_4i->f00 & 0xff;
    if (local_Cd != 8) {
        local_10i->f00 = (int)func_00688985(D_007B8B80[local_Cd], D_009A0198);
        local_10i->f04 = (int)func_00428470(3, D_0099F688);
        local_8e = (S_00663133_8 *)&D_007B91B8;
    } else {
        local_10i->f00 = (int)func_00688985(D_007B8B94, D_009A0198);
        local_10i->f04 = (int)func_00428470(3, D_0099F688);
        local_8e = (S_00663133_8 *)((int)local_10i + 16);
        *(Block30 *)local_8e = *(Block30 *)&D_007B91B8;
        func_0066228D(512, (S_005D2B8F_C *)local_8e);
    }
    if (local_4i->f00 & 0x100) {
        local_8e->f00 = -local_8e->f00;
        local_8e->f02 = -local_8e->f02;
        local_8e->f04 = -local_8e->f04;
    }
    func_005D2A15((P_009E5084 *)((int)local_4i + 4), local_4i->f18, (S_005D2B8F_C *)local_8e);
    local_8e->f12 += local_4i->f14;
    local_8e->f16 += local_4i->f16;
    func_00663133(local_8e);
    func_006631C7((S_00660E0B_8 *)local_8e);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)local_10i, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && local_10i->f00) {
        local_4i->f02++;
        if (local_4i->f02 >= *(int *)((char *)*(int *)local_10i->f00 + 4)) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00438B54 ff7 func_00438B54 */
void func_00438B54(int arg0, int arg1, int arg2)
{
    int local_8i[2];

    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8i);
    func_00438610((int)local_8i, arg1, arg2, -D_00BD2828[arg0].f12);
}

/* @draft 0x00438BA6 ff7 func_00438BA6 */
void func_00438BA6(int arg0, int arg1)
{
    func_00438580();
    func_00438B54(arg0, arg1, 0x1000);
}

/* @draft 0x00438BC5 ff7 func_00438BC5 */
void func_00438BC5(int arg0, int arg1, int arg2)
{
    func_00438580();
    func_00438610(arg0, arg1, 0x1000, arg2);
}

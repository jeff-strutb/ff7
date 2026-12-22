#include "game.h"

/* @draft 0x0045AD60 ff7 func_0045AD60 */
void func_0045AD60(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A2AFA8) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007D95A0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/DAICHI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A2AFA8, local_18e);
    }
}

/* @draft 0x0045ADF0 ff7 func_0045ADF0 */
int func_0045ADF0(int arg0, int arg1)
{
    func_0045AD60();
    D_00A2AFAC = 0;
    func_0045AE16(arg0, arg1);
    return 0;
}

/* @draft 0x0045AE16 ff7 func_0045AE16 */
void func_0045AE16(int arg0, int arg1)
{
    D_00A2AB8C = func_00666D07();
    func_005BFCAE(arg0, arg1, 0, (int)func_0045AE58);
    func_005BFF63(32, func_005C00A2(arg0), 475);
}

/* @draft 0x0045AE58 ff7 func_0045AE58 */
void func_0045AE58(int arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_0045AEA9) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
}

/* @draft 0x0045AEA9 ff7 func_0045AEA9 */
void func_0045AEA9(void)
{
    S_0045AEA9_m8 *local_8a;
    S_0045AEA9_m4 *local_4i;

    local_4i = (S_0045AEA9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            D_00A2AFB0 = 0;
        }
        if (!local_4i->f02) {
            local_8a = (S_0045AEA9_m8 *)(func_005BEBC0((int)func_0045B03F) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
            local_8a->f04 = D_00A2AFAC * 172 + (int)D_00A2ABA0;
            D_00A2AFAC++;
            local_8a->f10 = 0xbb8;
            local_8a->f12 = 0xffad;
            local_8a->f14 = D_00A2AFB0;
        }
        if (!local_4i->f02) {
            local_8a = (S_0045AEA9_m8 *)(func_005BEBC0((int)func_0045B03F) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
            local_8a->f04 = D_00A2AFAC * 172 + (int)D_00A2ABA0;
            D_00A2AFAC++;
            local_8a->f10 = 0xf448;
            local_8a->f12 = 83;
            local_8a->f14 = D_00A2AFB0;
            D_00A2AFB0 ^= 0x800;
        }
        if (local_4i->f02 == 15) {
            func_005C00C8(local_4i->f00);
        }
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* WHAT IT DOES: Moves a point round a circle, starts dust at it, and draws its tail.
 * HOW: Two steps are done for each frame. The first 30 widen the circle, the next 60 let the
 *      point go down, then the slot is freed. Each step puts the place into the ring of 21
 *      behind f04. One dust task starts for each frame, up to 300 units away. The tail is drawn
 *      from the ring.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0045B03F ff7 func_0045B03F */
void func_0045B03F(void)
{
    S_0045B03F_m1C *local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    S_0045B03F_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_0045B03F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A2AB98 & 1)) {
        D_00A2AB98 |= 1;
        D_00A2AB90 = (P_00A2AB90 *)func_00660AC0(0);
    }
    if (!local_Ch->f02) {
        local_Ch->f04->f04 = local_Ch->f10 * func_00661FBD(local_Ch->f14) >> 12;
        local_Ch->f04->f06 = 0;
        local_Ch->f04->f08 = -local_Ch->f10 * func_00661FF8(local_Ch->f14) >> 12;
        local_Ch->f04->f02 = 0;
        local_Ch->f04->f00 = 1;
    }
    if (!D_00DB2454) {
        for (local_10c = 0; local_10c < 2; local_10c++) {
            local_Ch->f14 += 0x1f400 / local_Ch->f10;
            local_4i = local_Ch->f02;
            if (local_4i < 30) {
                local_18f = (local_4i << 12) / 30;
                local_Ch->f10 += local_Ch->f12;
                local_14d = 0 * local_4i >> 12;
                if (local_Ch->f04->f02 < 20) {
                    local_Ch->f04->f02++;
                }
                local_8g = local_18f;
            } else {
                local_4i -= 30;
                if (local_4i < 60) {
                    local_18f = (local_4i << 12) / 60;
                    local_14d = local_18f * -0x7d0 >> 12;
                    if (local_4i > 40 && local_Ch->f04->f02 > 0) {
                        local_Ch->f04->f02--;
                    }
                    local_8g = (local_Ch->f04->f02 << 12) / 20;
                } else {
                    local_Ch->f00 = 0xffff;
                    return;
                }
            }
            D_00A2AB90->f00 = local_Ch->f08 + (local_Ch->f10 * func_00661FBD(local_Ch->f14) >> 12);
            *(s16 *)((char *)local_Ch->f04 + 4 + local_Ch->f04->f00 * 8) = D_00A2AB90->f00;
            D_00A2AB90->f02 = local_14d;
            *(s16 *)((char *)local_Ch->f04 + 6 + local_Ch->f04->f00 * 8) = local_14d;
            D_00A2AB90->f04 = local_Ch->f0C - (local_Ch->f10 * func_00661FF8(local_Ch->f14) >> 12);
            *(s16 *)((char *)local_Ch->f04 + 8 + local_Ch->f04->f00 * 8) = D_00A2AB90->f04;
            local_Ch->f04->f00 = (local_Ch->f04->f00 + 1) % 21;
            local_Ch->f02++;
        }
        for (local_10c = 0; local_10c < 1; local_10c++) {
            local_1Ck = (S_0045B03F_m1C *)(func_005BEBC0((int)func_0045B3F7) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f08 = D_00A2AB90->f00 + rand() % 600 + (-300);
            local_1Ck->f0A = D_00A2AB90->f02 + rand() % 600 + (-300);
            local_1Ck->f0C = D_00A2AB90->f04 + rand() % 600 + (-300);
        }
    }
    func_0045B4C8(local_Ch->f04, local_8g);
}

/* @draft 0x0045B3F7 ff7 func_0045B3F7 */
void func_0045B3F7(void)
{
    S_0045B3F7_m4 *local_4i;

    local_4i = (S_0045B3F7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D95C8 = func_00688985(0, D_00A2AFA8);
    D_007D95CC = func_00688945(0, D_00A2AFA8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0x1000, 0);
    D_007D95D4 = local_4i->f02;
    D_00A2AB8C = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_007D95C8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A2AB8C);
    if (!D_00DB2454 && D_007D95C8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007D95C8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0045B4C8 ff7 func_0045B4C8 */
void func_0045B4C8(S_0045B4C8_8 *arg0, int arg1)
{
    P_00824EA0 *local_14i;
    S_0045B4C8_m10 *local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    if (!(D_00A2AB9C & 1)) {
        D_00A2AB9C |= 1;
        D_00A2AB88 = (P_00A2AB88 *)func_00660AC0(0);
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    D_00A2AB88->f2C = arg1 * 128 >> 12;
    D_00A2AB88->f2C = D_00A2AB88->f2C << 16 | 0x2e000000 | D_00A2AB88->f2C * 256 | D_00A2AB88->f2C;
    func_00666D40();
    local_10d = (S_0045B4C8_m10 *)func_00666D07();
    local_Cf = (arg0->f00 + 21 - arg0->f02 - 1) % 21;
    for (local_8f = 0; local_8f < arg0->f02; local_8f++) {
        local_4i = (local_Cf + 1) % 21;
        D_00A2AB88->f00 = *(s16 *)((char *)arg0 + local_Cf * 8 + 4);
        D_00A2AB88->f02 = *(s16 *)((char *)arg0 + local_Cf * 8 + 6) - 100;
        D_00A2AB88->f04 = *(s16 *)((char *)arg0 + local_Cf * 8 + 8);
        D_00A2AB88->f08 = *(s16 *)((char *)arg0 + local_Cf * 8 + 4);
        D_00A2AB88->f0A = *(s16 *)((char *)arg0 + local_Cf * 8 + 6) + 100;
        D_00A2AB88->f0C = *(s16 *)((char *)arg0 + local_Cf * 8 + 8);
        D_00A2AB88->f10 = *(s16 *)((char *)arg0 + local_4i * 8 + 4);
        D_00A2AB88->f12 = *(s16 *)((char *)arg0 + local_4i * 8 + 6) - 100;
        D_00A2AB88->f14 = *(s16 *)((char *)arg0 + local_4i * 8 + 8);
        D_00A2AB88->f18 = *(s16 *)((char *)arg0 + local_4i * 8 + 4);
        D_00A2AB88->f1A = *(s16 *)((char *)arg0 + local_4i * 8 + 6) + 100;
        D_00A2AB88->f1C = *(s16 *)((char *)arg0 + local_4i * 8 + 8);
        D_00A2AB88->f20 = func_0066767F(D_00A2AB88, (S_006672BF_C *)((int)D_00A2AB88 + 8), (S_006672BF_10 *)((int)D_00A2AB88 + 16), (S_006672BF_14 *)((int)D_00A2AB88 + 24), (int)D_00A2AB88 + 36, (int *)((int)D_00A2AB88 + 40));
        if (!(D_00A2AB88->f28 & 0x60000)) {
            local_10d->f00 = 0x9000000;
            local_10d->f04 = D_00A2AB88->f2C;
            if (!local_8f) {
                local_10d->f0C = 0x3f40;
                local_10d->f14 = 0x3f7f;
                local_10d->f1C = 64;
                local_10d->f24 = 127;
            } else if (local_8f == arg0->f02 - 1) {
                local_10d->f0C = 64;
                local_10d->f14 = 127;
                local_10d->f1C = 0x3f40;
                local_10d->f24 = 0x3f7f;
            } else {
                local_10d->f0C = 0;
                local_10d->f14 = 63;
                local_10d->f1C = 0x3f00;
                local_10d->f24 = 0x3f3f;
            }
            local_10d->f0E = 0x7848;
            local_10d->f16 = 45;
            local_14i = func_00688945(1, D_00A2AFA8);
            if (local_14i) {
                func_00666D6A(11, 1, (S_00428FFC_mC *)local_14i);
            }
            func_00669EEE((S_00669EEE_m64 *)local_10d);
        }
        local_Cf = local_4i;
    }
}

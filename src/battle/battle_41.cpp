#include "game.h"

/* @draft 0x005D4300 ff7 func_005D4300 */
void func_005D4300(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D434F);
    func_005BFF63(32, func_005C00A2(arg0), 6);
}

/* @draft 0x005D434F ff7 func_005D434F */
void func_005D434F(s16 arg0)
{
    S_005D434F_m4 *local_4i;

    local_4i = (S_005D434F_m4 *)(func_005BEBC0((int)func_005D439F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f0D = 0;
    local_4i->f0E = 0x7807;
    local_4i->f16 = 58;
}

/* @draft 0x005D439F ff7 func_005D439F */
void func_005D439F(void)
{
    S_005D439F_m10 *local_10i;
    int local_Cd;
    int unused_8h;
    S_005D439F_m4 *local_4i;

    local_4i = (S_005D439F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        for (local_Cd = 0; local_Cd < 2; local_Cd++) {
            local_4i->f14 = (local_4i->f14 + (rand() & 3) + 1) % D_00BD2828[local_4i->f12].f10;
            local_10i = (S_005D439F_m10 *)(func_005BEBC0((int)func_005D453A) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_4i->f12, local_4i->f14, (P_00BADF18 *)((int)local_10i + 4));
            local_10i->f04 += rand() % 500 - 250;
            local_10i->f06 += rand() % 500 - 250;
            local_10i->f08 += rand() % 500 - 250;
            local_10i->f0D = local_4i->f0D;
            local_10i->f0E = local_4i->f0E;
            local_10i->f10 = (rand() & 0xfff) + 0x1000;
            local_10i->f16 = local_4i->f16;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            func_005C00C8(local_4i->f12);
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D453A ff7 func_005D453A */
void func_005D453A(void)
{
    S_005D453A_m8 *local_8a;
    S_005D453A_m4 *local_4i;

    local_8a = (S_005D453A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = (S_005D453A_m4 *)func_00660AC0(0);
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f10, -500);
    local_4i->f02 = 0xfff0;
    local_4i->f00 = 0xfff0;
    local_4i->f04 = D_008F5078[local_8a->f02];
    local_4i->f05 = local_8a->f0D;
    local_4i->f06 = 31;
    local_4i->f07 = 31;
    local_4i->f0C = local_8a->f16;
    local_4i->f0E = local_8a->f0E;
    local_4i->f08 = 0x2e808080;
    local_4i->f10 = func_00428470(1, D_0099F688);
    func_005D2532((S_005D2532_8 *)local_4i, D_00BD27D8 + 112, 12, 0);
    if (!D_00DB2454) {
        local_8a->f02++;
        if (local_8a->f02 >= (local_8a->f0D != 128) + 8) {
            local_8a->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D4659 ff7 func_005D4659 */
void func_005D4659(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D46A8);
    func_005BFF63(32, func_005C00A2(arg0), 8);
}

/* @draft 0x005D46A8 ff7 func_005D46A8 */
void func_005D46A8(s16 arg0)
{
    S_005D46A8_m4 *local_4i;

    local_4i = (S_005D46A8_m4 *)(func_005BEBC0((int)func_005D439F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f0D = 64;
    local_4i->f0E = 0x7947;
    local_4i->f16 = 58;
}

/* @draft 0x005D46F8 ff7 func_005D46F8 */
void func_005D46F8(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D4747);
    func_005BFF63(32, func_005C00A2(arg0), 69);
}

/* @draft 0x005D4747 ff7 func_005D4747 */
void func_005D4747(s16 arg0)
{
    S_005D4747_m4 *local_4i;

    local_4i = (S_005D4747_m4 *)(func_005BEBC0((int)func_005D4787) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f16 = 58;
}

/* @draft 0x005D4787 ff7 func_005D4787 */
void func_005D4787(void)
{
    S_005D4787_m10 *local_10i;
    int local_Cd;
    int unused_8h;
    S_005D4787_m4 *local_4i;

    local_4i = (S_005D4787_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        for (local_Cd = 0; local_Cd < 2; local_Cd++) {
            local_10i = (S_005D4787_m10 *)(func_005BEBC0((int)func_005D453A) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f14 = (local_4i->f14 + (rand() & 3) + 1) % D_00BD2828[local_4i->f12].f10;
            func_005D2D70(local_4i->f12, local_4i->f14, (P_00BADF18 *)((int)local_10i + 4));
            local_10i->f04 += rand() % 500 - 250;
            local_10i->f06 += rand() % 500 - 250;
            local_10i->f08 += rand() % 500 - 250;
            local_10i->f0D = rand() % 3 * 32;
            local_10i->f0E = D_008F5088[rand() % 5];
            local_10i->f10 = (rand() & 0xfff) + 0x1000;
            local_10i->f16 = local_4i->f16;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            func_005C00C8(local_4i->f12);
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D4939 ff7 func_005D4939 */
void func_005D4939(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D4988);
    func_005BFF63(32, func_005C00A2(arg0), 92);
}

/* @draft 0x005D4988 ff7 func_005D4988 */
void func_005D4988(s16 arg0)
{
    S_005D4988_m4 *local_4i;

    local_4i = (S_005D4988_m4 *)(func_005BEBC0((int)func_005D49C8) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f16 = 58;
}

/* @draft 0x005D49C8 ff7 func_005D49C8 */
void func_005D49C8(void)
{
    S_005D49C8_m10 *local_10i;
    int local_Cd;
    int unused_8h;
    S_005D49C8_m4 *local_4i;

    local_4i = (S_005D49C8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        for (local_Cd = 0; local_Cd < 2; local_Cd++) {
            local_10i = (S_005D49C8_m10 *)(func_005BEBC0((int)func_005D453A) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f14 = (local_4i->f14 + (rand() & 3) + 1) % D_00BD2828[local_4i->f12].f10;
            func_005D2D70(local_4i->f12, local_4i->f14, (P_00BADF18 *)((int)local_10i + 4));
            local_10i->f04 += (rand() & 0x1f4) - 250;
            local_10i->f06 += (rand() & 0x1f4) - 250;
            local_10i->f08 += (rand() & 0x1f4) - 250;
            local_10i->f0D = (rand() & 1) * 96 + 32;
            local_10i->f0E = 0x7887;
            local_10i->f10 = (rand() & 0xfff) + 0x1000;
            local_10i->f16 = local_4i->f16;
        }
        if (local_4i->f02++ >= 15) {
            func_005C00C8(local_4i->f12);
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D4B59 ff7 func_005D4B59 */
void func_005D4B59(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D4BA8);
    func_005BFF63(32, func_005C00A2(arg0), 91);
}

/* @draft 0x005D4BA8 ff7 func_005D4BA8 */
void func_005D4BA8(s16 arg0)
{
    S_005D4BA8_m4 *local_4i;

    local_4i = (S_005D4BA8_m4 *)(func_005BEBC0((int)func_005D439F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f0D = 96;
    local_4i->f0E = 0x7887;
    local_4i->f16 = 58;
}

/* @draft 0x005D4BF8 ff7 func_005D4BF8 */
void func_005D4BF8(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D4C47);
    func_005BFF63(32, func_005C00A2(arg0), 31);
}

/* @draft 0x005D4C47 ff7 func_005D4C47 */
void func_005D4C47(s16 arg0)
{
    S_005D4C47_m4 *local_4i;

    local_4i = (S_005D4C47_m4 *)(func_005BEBC0((int)func_005D439F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f0D = 0;
    local_4i->f0E = 0x7a47;
    local_4i->f16 = 58;
}

/* @draft 0x005D4C97 ff7 func_005D4C97 */
void func_005D4C97(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D4CE6);
    func_005BFF63(32, func_005C00A2(arg0), 31);
}

/* @draft 0x005D4CE6 ff7 func_005D4CE6 */
void func_005D4CE6(s16 arg0)
{
    S_005D4CE6_m4 *local_4i;

    local_4i = (S_005D4CE6_m4 *)(func_005BEBC0((int)func_005D439F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f0D = 32;
    local_4i->f0E = 0x7907;
    local_4i->f16 = 58;
}

/* @draft 0x005D4D36 ff7 func_005D4D36 */
void func_005D4D36(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D4D88);
    func_005BFF63(32, func_005C00A2(arg0), 382);
}

/* @draft 0x005D4D88 ff7 func_005D4D88 */
void func_005D4D88(s16 arg0)
{
    S_005D4D88_m4 *local_4i;

    local_4i = (S_005D4D88_m4 *)(func_005BEBC0((int)func_005D439F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f0D = 32;
    local_4i->f0E = 0x78c7;
    local_4i->f16 = 58;
}

/* @draft 0x005D4DD8 ff7 func_005D4DD8 */
void func_005D4DD8(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_005D4E10);
    func_005BFF63(32, func_005C00A2(arg0), 358);
}

/* @draft 0x005D4E10 ff7 func_005D4E10 */
void func_005D4E10(s16 arg0)
{
    S_005D4E10_m4 *local_4i;

    local_4i = (S_005D4E10_m4 *)(func_005BEBC0((int)func_005D439F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f0D = 0;
    local_4i->f0E = 0x7a07;
    local_4i->f16 = 58;
}

/* @draft 0x005D4E60 ff7 func_005D4E60 */
void func_005D4E60(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D4EAF);
    func_005BFF63(32, func_005C00A2(arg0), 7);
}

/* @draft 0x005D4EAF ff7 func_005D4EAF */
void func_005D4EAF(s16 arg0)
{
    S_005D4EAF_m4 *local_4i;

    local_4i = (S_005D4EAF_m4 *)(func_005BEBC0((int)func_005D439F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f0D = 32;
    local_4i->f0E = 0x7847;
    local_4i->f16 = 58;
}

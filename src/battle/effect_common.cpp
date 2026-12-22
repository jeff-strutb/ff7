#include "game.h"

/* @draft 0x005BE960 ff7 func_005BE960 */
void func_005BE960(int arg0, s16 arg1, s16 arg2)
{
    S_005BE960_m4 *local_4i;

    local_4i = (S_005BE960_m4 *)(func_005BEBC0((int)func_005BE9AC) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0;
    local_4i->f08 = arg0;
    local_4i->f06 = arg2;
    local_4i->f04 = arg1;
}

/* @draft 0x005BE9AC ff7 func_005BE9AC */
void func_005BE9AC(void)
{
    S_004FAA1C_m14 *local_Cb;
    S_005BE9AC_m8 *local_8;
    int unused_4m;

    local_8 = (S_005BE9AC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8->f02 >= local_8->f04 && !((local_8->f02 - local_8->f04) % local_8->f06)) {
            while (!(local_8->f08 & 1 << local_8->f00)) {
                local_8->f00++;
            }
            local_Cb = func_005BFA10(4);
            local_Cb->f00 = local_8->f00;
            local_8->f08 &= ~(1 << local_8->f00);
            if (!local_8->f08) {
                local_8->f00 = 0xffff;
            }
        }
        local_8->f02++;
    }
}

/* @draft 0x005BEA97 ff7 func_005BEA97 */
void func_005BEA97(s16 arg0, s16 arg1)
{
    S_005BEA97_m4 *local_4i;

    local_4i = (S_005BEA97_m4 *)(func_005BEBC0((int)func_005BEAD8) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0;
    local_4i->f06 = arg1;
    local_4i->f04 = arg0;
}

/* @draft 0x005BEAD8 ff7 func_005BEAD8 */
void func_005BEAD8(void)
{
    int local_10i;
    S_004FAA1C_m14 *local_Cd;
    S_005BEAD8_m8 *local_8e;
    int unused_4m;

    local_8e = (S_005BEAD8_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8e->f02 >= local_8e->f04 && !((local_8e->f02 - local_8e->f04) % local_8e->f06)) {
            local_10i = D_00BF7518[local_8e->f00];
            if (local_10i != 255) {
                local_Cd = func_005BFA10(10);
                local_Cd->f00 = local_10i;
                local_Cd->f10 = local_8e->f00;
                local_8e->f00++;
                if (D_00BF7518[local_8e->f00] == 255) {
                    local_8e->f00 = 0xffff;
                }
            } else {
                local_8e->f00 = 0xffff;
            }
        }
        local_8e->f02++;
    }
}

/* @draft 0x005BEBC0 ff7 func_005BEBC0 */
s16 func_005BEBC0(int arg0)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        if (!D_00BE3F08[local_4i] && D_00BE3A68 <= local_4i) {
            D_00BE3F08[local_4i] = arg0;
            D_00BECDC8[local_4i].f00 = D_00BE3A68;
            D_00BF756C++;
            return local_4i;
        }
    }
    func_006636E0();
    func_006636DB(1);
    func_006636E5();
    func_006636EA(97, 1);
    return -1;
}

/* @draft 0x005BEC61 ff7 func_005BEC61 */
s16 func_005BEC61(int arg0)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 10; local_4i++) {
        if (!D_00BD2770[local_4i] && D_00BF7570 <= local_4i) {
            D_00BD2770[local_4i] = arg0;
            D_00BE4520[local_4i].f00 = D_00BF7570;
            D_00BEE798++;
            return local_4i;
        }
    }
    func_006636E0();
    func_006636DB(1);
    func_006636E5();
    func_006636EA(97, 2);
    return -1;
}

/* @draft 0x005BED02 ff7 func_005BED02 */
s16 func_005BED02(int arg0)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 60; local_4i++) {
        if (!D_00BEC860[local_4i] && D_00BE44A4 <= local_4i) {
            D_00BEC860[local_4i] = arg0;
            D_00BEDA50[local_4i].f00 = D_00BE44A4;
            D_00BD2798++;
            return local_4i;
        }
    }
    func_006636E0();
    func_006636DB(1);
    func_006636E5();
    func_006636EA(97, 4);
    return -1;
}

/* @draft 0x005BEDA3 ff7 func_005BEDA3 */
s16 func_005BEDA3(int arg0)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (!D_00BE3A28[local_4i]) {
            D_00BE3A28[local_4i] = arg0;
            D_00BEE4B8[local_4i].f00 = D_00BD2768;
            D_00BEE748++;
            return local_4i;
        }
    }
    func_006636E0();
    func_006636DB(1);
    func_006636E5();
    func_006636EA(97, 3);
    return -1;
}

/* @draft 0x005BEE36 ff7 func_005BEE36 */
void func_005BEE36(void)
{
    int local_4i;

    D_00BD2798 = 0;
    D_00BEE798 = D_00BD2798;
    D_00BF756C = D_00BEE798;
    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00BE3F08[local_4i] = 0;
        D_00BECDC8[local_4i].f02 = 0;
        D_00BECDC8[local_4i].f00 = 0;
    }
    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_00BD2770[local_4i] = 0;
        D_00BE4520[local_4i].f02 = 0;
        D_00BE4520[local_4i].f00 = 0;
    }
    for (local_4i = 0; local_4i < 60; local_4i++) {
        D_00BEC860[local_4i] = 0;
        D_00BEDA50[local_4i].f02 = 0;
        D_00BEDA50[local_4i].f00 = 0;
    }
    func_005BEF38();
}

/* @draft 0x005BEF38 ff7 func_005BEF38 */
void func_005BEF38(void)
{
    int local_4i;

    D_00BEE748 = 0;
    for (local_4i = 0; local_4i < 16; local_4i++) {
        D_00BE3A28[local_4i] = 0;
        D_00BEE4B8[local_4i].f00 = 0;
        D_00BEE4B8[local_4i].f02 = 0;
    }
}

/* @draft 0x005BEF8F ff7 func_005BEF8F */
void func_005BEF8F(void)
{
    for (D_00BE3A68 = 0; D_00BE3A68 < 100; D_00BE3A68++) {
        if (D_00BE3F08[D_00BE3A68] && D_0099E85C) {
            ((int (*)())D_00BE3F08[D_00BE3A68])();
            if (D_00BECDC8[D_00BE3A68].f00 == -1) {
                D_00BECDC8[D_00BE3A68].f00 = 0;
                D_00BECDC8[D_00BE3A68].f02 = 0;
                D_00BE3F08[D_00BE3A68] = 0;
                D_00BF756C--;
            }
        } else if (D_00BE3F08[D_00BE3A68] == (int)func_0042779A) {
            ((int (*)())D_00BE3F08[D_00BE3A68])();
        }
    }
    D_00BE3A68 = 0;
}

/* @draft 0x005BF077 ff7 func_005BF077 */
void func_005BF077(void)
{
    for (D_00BF7570 = 0; D_00BF7570 < 10; D_00BF7570++) {
        if (D_00BD2770[D_00BF7570]) {
            ((int (*)())D_00BD2770[D_00BF7570])();
            if (D_00BE4520[D_00BF7570].f00 == -1) {
                D_00BE4520[D_00BF7570].f00 = 0;
                D_00BE4520[D_00BF7570].f02 = 0;
                D_00BD2770[D_00BF7570] = 0;
                D_00BEE798--;
            }
        }
    }
    D_00BF7570 = 0;
}

/* @draft 0x005BF132 ff7 func_005BF132 */
void func_005BF132(void)
{
    for (D_00BE44A4 = 0; D_00BE44A4 < 60; D_00BE44A4++) {
        if (D_00BEC860[D_00BE44A4]) {
            ((int (*)())D_00BEC860[D_00BE44A4])();
            if (D_00BEDA50[D_00BE44A4].f00 == -1) {
                D_00BEDA50[D_00BE44A4].f00 = 0;
                D_00BEDA50[D_00BE44A4].f02 = 0;
                D_00BEC860[D_00BE44A4] = 0;
                D_00BD2798--;
            }
        }
    }
    D_00BE44A4 = 0;
}

/* @draft 0x005BF1ED ff7 func_005BF1ED */
void func_005BF1ED(void)
{
    for (D_00BD2768 = 0; D_00BD2768 < 16; D_00BD2768++) {
        if (D_00BE3A28[D_00BD2768]) {
            ((int (*)())D_00BE3A28[D_00BD2768])();
            if (D_00BEE4B8[D_00BD2768].f00 == -1) {
                D_00BEE4B8[D_00BD2768].f00 = 0;
                D_00BEE4B8[D_00BD2768].f02 = 0;
                D_00BE3A28[D_00BD2768] = 0;
                D_00BEE748--;
            }
        }
    }
    D_00BD2768 = 0;
}

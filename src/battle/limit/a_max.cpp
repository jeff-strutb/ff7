#include "game.h"

/* @draft 0x00465EE0 ff7 func_00465EE0 */
void func_00465EE0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A330E4) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_007E33A0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/A_MAX", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A330E4, local_18e);
    }
}

/* @draft 0x00465F70 ff7 func_00465F70 */
int func_00465F70(int arg0, int arg1)
{
    func_00465EE0();
    D_00A330C0 = (S_0044246C_m50 *)D_00D7FB00;
    func_00465F96(arg0, arg1);
    return 0;
}

/* @draft 0x00465F96 ff7 func_00465F96 */
void func_00465F96(int arg0, int arg1)
{
    s16 *local_4i;

    D_00A330C4 = arg0;
    D_00A330CC = arg1;
    local_4i = (s16 *)(func_005BEBC0((int)func_00465FD3) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = 0;
}

/* @draft 0x00465FD3 ff7 func_00465FD3 */
void func_00465FD3(void)
{
    S_004FAA1C_m14 *local_Cb;
    S_00465FD3_m8 *local_8;
    int unused_4m;

    local_8 = (S_00465FD3_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8->f02 == 8) {
            func_005BFF63(40, func_005C0035((P_009E5084 *)(D_00A330CC * 0x1aec + (int)&D_00BD2828[0].f166)), 273);
        }
        if (local_8->f02 == D_007E34C0[local_8->f00]) {
            D_00A330F0 = D_00BF7518[local_8->f00];
            if (D_00A330F0 != 255) {
                func_005BEBC0((int)func_00466777);
                func_00466119(D_00A330F0);
                local_Cb = func_005BFA10(10);
                local_Cb->f00 = D_00A330F0;
                local_Cb->f10 = local_8->f00;
                local_8->f00++;
                func_005BFF63(41, func_005C0035((P_009E5084 *)(D_00A330F0 * 0x1aec + (int)&D_00BD2828[0].f166)), 15);
            } else {
                func_005BFF63(40, 64, 0);
                local_8->f00 = 0xffff;
            }
        }
        local_8->f02++;
    }
}

/* @draft 0x00466119 ff7 func_00466119 */
void func_00466119(int arg0)
{
    int local_14i;
    int local_10d;
    S_00466119_mC *local_Cf;
    int local_8f;
    int local_4i;

    if (!(D_00A330BC & 1)) {
        D_00A330BC |= 1;
        D_00A330D0 = (P_00BADF18 *)func_00660AC0(0);
    }
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, D_00A330D0);
    local_4i = D_00BD2828[arg0].f12;
    D_00A330D0->f00 += rand() % (local_4i / 2 * 2) - local_4i / 2;
    D_00A330D0->f02 += rand() % (local_4i / 2 * 2) - local_4i / 2;
    D_00A330D0->f04 += rand() % (local_4i / 2 * 2) - local_4i / 2;
    local_Cf = (S_00466119_mC *)(func_005BEBC0((int)func_00466419) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cf + 4) = *(Block8 *)D_00A330D0;
    local_Cf->f18 = -local_4i;
    local_Cf = (S_00466119_mC *)(func_005BEBC0((int)func_0046649D) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cf + 4) = *(Block8 *)D_00A330D0;
    local_Cf->f18 = -local_4i;
    for (local_8f = 0; local_8f < 15; local_8f++) {
        local_Cf = (S_00466119_mC *)(func_005BEBC0((int)func_00466574) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_Cf + 4) = *(Block8 *)D_00A330D0;
        local_Cf->f14 = 255;
        local_Cf->f15 = rand() & 0xff;
        local_Cf->f16 = 0;
        local_Cf->f17 = 98;
        D_00A330D0->f08 = rand() & 0xfff;
        D_00A330D0->f0A = D_00BD2828[D_00A330CC].f160 - 0x400;
        if (0) {
            local_10d = 0x400;
        } else {
            local_10d = rand() % 256 + 768;
        }
        D_00A330D0->f0C = local_10d;
        func_00662598((P_009E5084 *)((int)D_00A330D0 + 8), (S_005D2B8F_C *)((int)D_00A330D0 + 16));
        if (0) {
            local_14i = 500;
        } else {
            local_14i = rand() % 200 + 300;
        }
        D_00A330D0->f08 = local_14i;
        D_00A330D0->f0A = 0;
        D_00A330D0->f0C = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00A330D0 + 16), (P_009E5084 *)((int)D_00A330D0 + 8), (P_00BADF18 *)((int)local_Cf + 12));
    }
}

/* @draft 0x00466419 ff7 func_00466419 */
void func_00466419(void)
{
    S_00466419_m4 *local_4i;

    local_4i = (S_00466419_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E33F0 = func_00688905(0, D_00A330E4);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x800, local_4i->f18);
    D_00A330C0 = func_005D1B14((S_005D1B14_8 *)&D_007E33F0, D_00BD27D8 + 112, 12, D_00A330C0);
    if (!D_00DB2454) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0046649D ff7 func_0046649D */
void func_0046649D(void)
{
    S_0046649D_m4 *local_4i;

    local_4i = (S_0046649D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3400 = func_00688985(3, D_00A330E4);
    D_007E3404 = func_00688945(3, D_00A330E4);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, local_4i->f18);
    D_007E340C = local_4i->f02;
    D_00A330C0 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3400, D_00BD27D8 + 112, 12, D_00A330C0);
    if (!D_00DB2454 && D_007E3400) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007E3400->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00466574 ff7 func_00466574 */
void func_00466574(void)
{
    S_00466574_m8 *local_8a;
    S_00466574_m4 *local_4i;

    local_4i = (S_00466574_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A330E0 & 1)) {
        D_00A330E0 |= 1;
        D_00A330C8 = func_00660AC0(0);
    }
    local_8a = (S_00466574_m8 *)func_00666D07();
    local_8a->f00 = local_8a->f00 & 0xffffff | 0x3000000;
    local_8a->f07 = 96;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    D_00A330C8->f00 = func_00662D3E((P_009E5084 *)((int)local_4i + 4), (S_004A9F41_10 *)((int)local_8a + 8), (P_00A21A58 *)((int)D_00A330C8 + 4), (int *)((int)D_00A330C8 + 8));
    if (!(D_00A330C8->f08 & 0x60000)) {
        local_8a->f00 = 0x3000000;
        func_00662E1F(0, 0, 0);
        func_0066BCF7((S_0066BCF7_8 *)((int)local_4i + 20), (local_4i->f02 << 12) / 5, (P_00A76A28 *)((int)local_8a + 4));
        local_8a->f0C = 0x20002;
        func_006669F7(func_00660AE7(), func_00660AF4());
        func_00669EEE((S_00669EEE_m64 *)local_8a);
    }
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 5) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f0C = local_4i->f0C * 0xe00 >> 12;
            local_4i->f0E = (local_4i->f0E * 0xe00 >> 12) + 10;
            local_4i->f10 = local_4i->f10 * 0xe00 >> 12;
        }
    }
}

/* @draft 0x00466777 ff7 func_00466777 */
void func_00466777(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A330D4 & 1)) {
        D_00A330D4 |= 1;
        D_00A330B8 = func_00660AC0(0);
    }
    D_007E34A0 = func_00688905(2, D_00A330E4);
    D_007E34B0 = func_00688905(1, D_00A330E4);
    func_00429328(D_00A330CC, -1, (S_00663133_8 *)(D_00A330CC * 64 + (int)D_00BD24E0));
    func_00661945((S_005D2B8F_C *)(D_00A330CC * 64 + (int)D_00BD24E0), D_007E3460, (S_00660E0B_8 *)D_00A330B8);
    func_00663133((S_00663133_8 *)D_00A330B8);
    func_006631C7((S_00660E0B_8 *)D_00A330B8);
    D_00A330C0 = func_005D1B14((S_005D1B14_8 *)&D_007E34A0, D_00BD27D8 + 112, 12, D_00A330C0);
    func_00429328(D_00A330CC, -1, (S_00663133_8 *)(D_00A330CC * 64 + (int)D_00BD24E0));
    func_00661945((S_005D2B8F_C *)(D_00A330CC * 64 + (int)D_00BD24E0), D_007E3480, (S_00660E0B_8 *)D_00A330B8);
    func_00663133((S_00663133_8 *)D_00A330B8);
    func_006631C7((S_00660E0B_8 *)D_00A330B8);
    D_00A330C0 = func_005D1B14((S_005D1B14_8 *)&D_007E34B0, D_00BD27D8 + 112, 12, D_00A330C0);
    *local_4i = 0xffff;
}

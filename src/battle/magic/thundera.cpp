#include "game.h"

/* @draft 0x005B84E0 ff7 func_005B84E0 */
void func_005B84E0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD2464) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_008F3D60;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/THUNDERA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD2464, local_18e);
    }
}

/* @draft 0x005B8570 ff7 func_005B8570 */
void func_005B8570(int arg0, int arg1)
{
    func_005B84E0();
    func_005B858A(arg0, arg1);
}

/* @draft 0x005B858A ff7 func_005B858A */
void func_005B858A(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 2, (int)func_005B85BF);
    func_005BFF63(32, func_005C00A2(arg0), 12);
}

/* @draft 0x005B85BF ff7 func_005B85BF */
void func_005B85BF(int arg0)
{
    S_005B85BF_m4 *local_4i;

    local_4i = (S_005B85BF_m4 *)(func_005BEBC0((int)func_005B862A) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f14 = -D_00BD2828[arg0].f12;
    local_4i->f0C = arg0;
}

/* @draft 0x005B862A ff7 func_005B862A */
void func_005B862A(void)
{
    S_005B862A_m8 *local_8a;
    S_005B862A_m4 *local_4i;

    local_4i = (S_005B862A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        if (local_4i->f02 == 1) {
            local_8a = (S_005B862A_m8 *)(func_005BEBC0((int)func_005B8A2D) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
            local_8a->f06 = 0;
            local_8a->f14 = local_4i->f14;
            func_005C00C8(local_4i->f0C);
        }
        if (local_4i->f02 >= 0 && (local_4i->f02 <= 20 && !(local_4i->f02 & 1))) {
            local_8a = (S_005B862A_m8 *)(func_005BEBC0((int)func_005B888C) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04 + rand() % 0x7d0 + (-1000);
            local_8a->f06 = 0;
            local_8a->f08 = local_4i->f08 + rand() % 0x7d0 + (-1000);
            local_8a->f0E = 0x1000;
            local_8a->f10 = 0x800;
        }
        if (local_4i->f02 == 8) {
            local_8a = (S_005B862A_m8 *)(func_005BEBC0((int)func_005B8B32) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
            local_8a->f14 = local_4i->f14;
        }
        if (local_4i->f02 >= 0 && local_4i->f02 <= 15) {
            local_8a = (S_005B862A_m8 *)(func_005BEBC0((int)func_005B8BFA) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04 + rand() % 1000 + (-500);
            local_8a->f06 = local_4i->f06 + rand() % 1000 + (-500);
            local_8a->f08 = local_4i->f08 + rand() % 1000 + (-500);
            local_8a->f12 = rand() & 7;
            local_8a->f14 = local_4i->f14;
        }
        if (local_4i->f02++ == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B888C ff7 func_005B888C */
void func_005B888C(void)
{
    s16 local_2C;
    s16 local_28i[2];
    s16 local_24g[2];
    s16 local_20e[2];
    s16 local_1Ce[2];
    s16 local_18p[4];
    int local_10n[2];
    S_005B888C_m8 *local_8h;
    S_005D1B14_8 *local_4i;

    local_8h = (S_005B888C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_2C = 128 - local_8h->f02 * 16;
    local_1Ce[1] = local_8h->f0E;
    local_28i[0] = local_1Ce[1];
    local_20e[1] = -local_8h->f0E;
    local_18p[0] = 0;
    local_1Ce[0] = local_18p[0];
    local_20e[0] = local_1Ce[0];
    local_24g[1] = local_20e[0];
    local_24g[0] = local_24g[1];
    local_28i[1] = local_24g[0];
    *(int *)((char *)local_18p + 2) = local_8h->f04;
    *(int *)((char *)local_18p + 6) = local_8h->f06;
    *(int *)((char *)local_10n + 2) = local_8h->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_28i, (S_00660E0B_8 *)(int)local_28i);
    func_00663133((S_00663133_8 *)(int)local_28i);
    func_006631C7((S_00660E0B_8 *)(int)local_28i);
    local_4i->f04 = 8;
    local_4i->f08 = 0;
    local_4i->f0A = local_2C;
    local_4i->f0C = 32;
    local_4i->f0E = 0;
    local_4i->f00 = func_00688905(4, D_00BD2464);
    D_00BD245C = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00BD245C);
    if (!D_00DB2454) {
        local_8h->f0E += local_8h->f10;
        local_8h->f10 -= local_8h->f10 >> 2;
        if (local_8h->f02++ == 7) {
            local_8h->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B8A2D ff7 func_005B8A2D */
void func_005B8A2D(void)
{
    S_005D1F6B_8 *local_8a;
    S_005B8A2D_m4 *local_4i;

    local_4i = (S_005B8A2D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = (S_005D1F6B_8 *)func_00660AC0(0);
    local_8a->f00 = func_00688985(0, D_00BD2464);
    local_8a->f04 = func_00688945(0, D_00BD2464);
    local_8a->f0C = 0;
    local_8a->f0A = 255 - local_4i->f02 * 64;
    local_8a->f09 = local_8a->f0A;
    local_8a->f08 = local_8a->f09;
    local_8a->f0B = 44;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, local_4i->f14);
    D_00BD245C = func_005D1F6B(local_8a, D_00BD27D8 + 112, 12, D_00BD245C);
    if (!D_00DB2454 && local_4i->f02++ == 3) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005B8B32 ff7 func_005B8B32 */
void func_005B8B32(void)
{
    S_005B8B32_m4 *local_4i;

    local_4i = (S_005B8B32_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3DC8 = func_00688985(3, D_00BD2464);
    D_008F3DCC = func_00688945(3, D_00BD2464);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, local_4i->f14);
    D_008F3DD4 = local_4i->f02 >> 1;
    D_00BD245C = func_005D1F6B((S_005D1F6B_8 *)&D_008F3DC8, D_00BD27D8 + 112, 12, D_00BD245C);
    if (!D_00DB2454 && local_4i->f02++ == 15) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005B8BFA ff7 func_005B8BFA */
void func_005B8BFA(void)
{
    P_00A21A58 *local_Cb;
    int local_8;
    S_005B8BFA_m4 *local_4i;

    local_4i = (S_005B8BFA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)D_008F3DEA, (int *)(int)&local_8);
    D_008F3DF2 += local_4i->f14;
    if (local_4i->f12 & 1) {
        D_008F3DD8 = 0xe000;
    } else {
        D_008F3DD8 = 0x2000;
    }
    if (local_4i->f12 & 2) {
        D_008F3DE0 = 0xe000;
    } else {
        D_008F3DE0 = 0x2000;
    }
    func_00663133((S_00663133_8 *)&D_008F3DD8);
    func_006631C7((S_00660E0B_8 *)&D_008F3DD8);
    if (local_4i->f12 & 4) {
        local_Cb->f00 = (int)func_00688985(1, D_00BD2464);
        local_Cb->f04 = (int)func_00688945(1, D_00BD2464);
    } else {
        local_Cb->f00 = (int)func_00688985(2, D_00BD2464);
        local_Cb->f04 = (int)func_00688945(2, D_00BD2464);
    }
    local_Cb->f08 = 0x2c808080;
    local_Cb->f0C = local_4i->f02;
    D_00BD245C = func_005D1F6B((S_005D1F6B_8 *)local_Cb, D_00BD27D8 + 112, 12, D_00BD245C);
    if (!D_00DB2454 && local_4i->f02++ == 7) {
        local_4i->f00 = 0xffff;
    }
}

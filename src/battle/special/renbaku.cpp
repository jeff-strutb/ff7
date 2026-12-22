#include "game.h"

/* @draft 0x0052FD80 ff7 func_0052FD80 */
void func_0052FD80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B50B70) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_00896F70;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/renbaku", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B50B70, local_18e);
    }
}

/* @draft 0x0052FE10 ff7 func_0052FE10 */
void func_0052FE10(int arg0, int arg1)
{
    func_0052FD80();
    func_0052FE2A(arg0, arg1);
}

/* @draft 0x0052FE2A ff7 func_0052FE2A */
void func_0052FE2A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_0052FE6C);
    D_00B50B30 = arg0;
    D_00B50170 = 0;
}

/* @draft 0x0052FE6C ff7 func_0052FE6C */
void func_0052FE6C(void)
{
    int unused_4C[8];
    S_0052FE6C_m2C *local_2Cl;
    int unused_28p[3];
    int local_1Ch;
    int local_18c[1];
    int local_14a;
    int unused_10i[3];
    int local_4i;

    local_2Cl = (S_0052FE6C_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2Cl->f00 = 0xffff;
    local_2Cl = (S_0052FE6C_m2C *)(func_005BEBC0((int)func_00530041) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B50B30, (S_005BFE39_C *)((int)local_2Cl + 4));
    local_2Cl->f0E = rand() % 60 + 200;
    local_2Cl->f0C = local_2Cl->f0E;
    local_2Cl->f10 = 864;
    local_2Cl->f12 = local_2Cl->f10 * 2;
    local_2Cl->f14 = 0x170a;
    local_1Ch = 0xea0;
    D_00B50B40 = local_2Cl->f04 - D_00BE3808;
    D_00B50B44 = 0;
    D_00B50B48 = local_2Cl->f08 - D_00BE380C;
    func_00663370((P_00A21A58 *)&D_00B50B40, (P_00A21A58 *)&D_00B50B40);
    *(s16 *)local_18c = local_2Cl->f04 - (local_1Ch * D_00B50B40 >> 12);
    *(s16 *)((char *)local_18c + 2) = local_2Cl->f06;
    *(s16 *)&local_14a = local_2Cl->f08 - (local_1Ch * D_00B50B48 >> 12);
    local_4i = local_1Ch * 2 / 30;
    local_2Cl->f18 = local_4i;
    D_00B50B50 = -D_00B50B48;
    D_00B50B54 = 0;
    D_00B50B58 = D_00B50B40;
    D_00B50B60 = local_4i * D_00B50B40 >> 12;
    D_00B50B64 = 0;
    D_00B50B68 = local_4i * D_00B50B48 >> 12;
    *(int *)&D_00B50B38 = local_18c[0];
    *(int *)&D_00B50B3C = local_14a;
    *(Block8 *)((char *)local_2Cl + 4) = *(Block8 *)&D_00B50B38;
    *(Block8 *)&D_00B50168 = *(Block8 *)((char *)local_2Cl + 4);
}

/* @draft 0x00530041 ff7 func_00530041 */
void func_00530041(void)
{
    int unused_40d[8];
    S_00530041_m20 *local_20i;
    S_00530041_m1C *local_1Cj;
    int local_18e;
    int local_14c;
    int local_10a;
    int unused_Cb[2];
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_20i = (S_00530041_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_20i->f02 > 1 && local_20i->f02 < 35) {
            local_14c = D_00B50170;
            local_1Cj = (S_00530041_m1C *)(func_005BEBC0((int)func_00530317) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cj->f18 = local_14c;
            for (local_10a = 0; local_10a < 4; local_10a++) {
                local_18e = rand() % 0x1000 + 0x800;
                D_00B50178[local_14c].f00 = local_20i->f04 + rand() % local_20i->f12 - local_20i->f10;
                D_00B50178[local_14c].f02 = local_20i->f06 + rand() % local_20i->f12 - local_20i->f10;
                D_00B50178[local_14c].f04 = local_20i->f08 + rand() % local_20i->f12 - local_20i->f10;
                D_00B50178[local_14c].f06 = local_20i->f14 * local_18e >> 12;
                local_14c++;
                if (local_14c >= 311) {
                    local_14c = 0;
                }
            }
            D_00B50170 = local_14c;
            if (!(local_20i->f02 & 3)) {
                func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_20i + 4)), 124);
            }
        }
        if (local_20i->f02 == 37) {
            for (local_10a = 0; local_10a < 10; local_10a++) {
                if (D_00B50B30 & 1 << local_10a) {
                    func_005C00C8(local_10a);
                }
            }
        }
        if (local_20i->f02 >= 43) {
            local_4i = 0;
            local_20i->f00 = 0xffff;
        }
        D_00B50B38 += D_00B50B60;
        D_00B50B3A = 0;
        D_00B50B3C += D_00B50B68;
        local_10a = func_00661FF8(local_20i->f0C);
        local_20i->f0C += local_20i->f0E;
        local_14c = local_20i->f18 * 8;
        local_18e = local_14c * local_10a >> 12;
        local_20i->f04 = (local_18e * D_00B50B50 >> 12) + D_00B50B38;
        local_20i->f08 = (local_18e * D_00B50B58 >> 12) + D_00B50B3C;
        *(Block8 *)&D_00B50168 = *(Block8 *)((char *)local_20i + 4);
        local_20i->f02++;
    }
}

/* @draft 0x00530317 ff7 func_00530317 */
void func_00530317(void)
{
    S_00530317_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int unused_10m;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_20k = (S_00530317_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00896FAC = local_20k->f02;
    local_8g = local_20k->f18;
    D_00896FA0 = func_00688985(0, D_00B50B70);
    D_00896FA4 = func_00688945(0, D_00B50B70);
    if (D_00896FA0) {
        D_00896FA0->f20 = func_00688945(0, D_00B50B70);
        *(int *)((char *)D_00896FA0 + 36) = (int)func_00688945(1, D_00B50B70);
    }
    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (!D_00DB2454) {
            local_1Cl = D_00B50168 - D_00B50178[local_8g].f00;
            local_18g = D_00B5016A - D_00B50178[local_8g].f02;
            local_14e = D_00B5016C - D_00B50178[local_8g].f04;
            local_Ch = func_00663370((P_00A21A58 *)(int)&local_1Cl, (P_00A21A58 *)(int)&local_1Cl);
            local_Ch = func_006631F6(local_Ch) >> 5;
            D_00B50178[local_8g].f00 += local_Ch * local_1Cl >> 12;
            D_00B50178[local_8g].f02 += local_Ch * local_18g >> 12;
            D_00B50178[local_8g].f04 += local_Ch * local_14e >> 12;
        }
        func_005D2AB4((P_009E5084 *)((int)&D_00B50178[0].f00 + local_8g * 8), D_00B50178[local_8g].f06, -(D_00B50178[local_8g].f06 >> 3));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00896FA0, D_00BD27D8 + 112, 12, D_00C10118);
        local_8g++;
        if (local_8g >= 311) {
            local_8g = 0;
        }
    }
    if (local_20k->f02 >= 7) {
        local_20k->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20k->f02++;
    }
}

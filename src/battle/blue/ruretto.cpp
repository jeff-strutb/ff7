#include "game.h"

/* A point on the screen. The effects copy it as one record. */
#pragma pack(push, 1)
struct ScreenXY {
    s16 x;
    s16 y;
};
#pragma pack(pop)

/* @draft 0x00565E30 ff7 func_00565E30 */
void func_00565E30(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B66694) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089EC18;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/ruretto", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B66694, local_18e);
    }
}

/* @draft 0x00565EC0 ff7 func_00565EC0 */
int func_00565EC0(int arg0, int arg1)
{
    D_00B6665C = 0;
    func_00565E30();
    func_00565F0C(arg0, arg1);
    return 0;
}

/* @draft 0x00565EE6 ff7 func_00565EE6 */
int func_00565EE6(int arg0, int arg1)
{
    D_00B6665C = 1;
    func_00565E30();
    func_00565F0C(arg0, arg1);
    return 0;
}

/* @draft 0x00565F0C ff7 func_00565F0C */
void func_00565F0C(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00B6668C = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B6664C = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_00565F77);
}

/* @draft 0x00565F77 ff7 func_00565F77 */
void func_00565F77(void)
{
    S_00565F77_m10 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_00565F77_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i->f00 = 0xffff;
    if (D_00B6665C) {
        local_10i = (S_00565F77_m10 *)(func_005BEBC0((int)func_005661F7) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(D_00B6664C, D_00BD2828[D_00B6664C].f35, (P_00BADF18 *)((int)local_10i + 4));
        local_10i->f0C = D_00BD2828[D_00B6664C].f160;
        local_Cd = D_00999F44 & ~D_00999F52;
        D_00B66688 = local_Cd;
        local_4i = 0;
        for (local_8e = 0; local_4i < 10; local_4i++) {
            if (local_Cd & 1 << local_4i) {
                D_00B66660[local_8e] = local_4i;
                local_8e++;
            }
        }
        D_00B66654 = local_8e;
        D_00B66650 = rand() % local_8e;
        D_00B66658 = 0;
        D_00B66648 = D_0089EC40[D_00B66658];
        D_00B66690 = 0;
    } else {
        local_10i = (S_00565F77_m10 *)(func_005BEBC0((int)func_00566110) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(D_00B6664C, D_00BD2828[D_00B6664C].f35, (P_00BADF18 *)((int)local_10i + 4));
        local_10i->f0C = D_00BD2828[D_00B6664C].f160;
    }
}

/* @draft 0x00566110 ff7 func_00566110 */
void func_00566110(void)
{
    S_00566110_m8 *local_8a;
    S_004FAA1C_m14 *local_4i;

    local_8a = (S_00566110_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02 == 1) {
        local_4i = func_005BFA10(1);
        *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
        local_4i->f10 = local_8a->f0C;
    } else if (local_8a->f02 == 17) {
        func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_8a + 4)), 420);
    } else if (local_8a->f02 == 32) {
        func_005BFA10(2);
    }
    if (local_8a->f02 >= 50) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_8a->f02 == 36) {
            func_005C00C8(D_00B6664C);
        }
        local_8a->f02++;
    }
}

/* WHAT IT DOES: Moves the marker of the roulette from target to target and draws it.
 * HOW: The marker steps through the list D_00B66660 with waits that are read from D_0089EC40,
 *      until after 48 steps it stops on the chosen target. The four corners of the quad start
 *      as one projected point and are then moved apart. The quad is drawn twice, the second
 *      time with other texture places. After the stop the next task is started at 10 and the
 *      slot is freed at 45.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x005661F7 ff7 func_005661F7 */
void func_005661F7(void)
{
    S_005661F7_m1C *local_1Ck;
    S_005661F7_m18 *local_18g;
    int unused_14o[2];
    S_005661F7_mC *local_Cg;
    int local_8g;
    S_005661F7_m4 *local_4i;

    local_1Ck = (S_005661F7_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cg = (S_005661F7_mC *)func_00660AC0(0);
    if (!D_00B66690 && !D_00DB2454) {
        D_00B66648--;
        if (D_00B66648 <= 0) {
            D_00B66650++;
            if (D_00B66650 >= D_00B66654) {
                D_00B66650 = 0;
            }
            D_00B66658++;
            if (D_00B66658 >= 48) {
                if (D_00B6664C == D_00B66660[D_00B66650]) {
                    D_00B66690++;
                }
                D_00B66648 = D_0089ECFC;
            } else {
                D_00B66648 = D_0089EC40[D_00B66658];
            }
            local_8g = D_00B66660[D_00B66650];
            func_005D2D70(local_8g, D_00BD2828[local_8g].f2B, (P_00BADF18 *)((int)local_Cg + 48));
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_Cg + 48)), 483);
        }
    }
    local_8g = D_00B66660[D_00B66650];
    func_005D2D70(local_8g, D_00BD2828[local_8g].f2B, (P_00BADF18 *)((int)local_Cg + 48));
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    func_00662D3E((P_009E5084 *)((int)local_Cg + 48), (S_004A9F41_10 *)((int)local_Cg + 174), (P_00A21A58 *)((int)local_Cg + 4), (int *)((int)local_Cg + 12));
    *(ScreenXY *)&local_Cg->fBA = *(ScreenXY *)&local_Cg->fAE;
    *(ScreenXY *)&local_Cg->fB6 = *(ScreenXY *)&local_Cg->fBA;
    *(ScreenXY *)&local_Cg->fB2 = *(ScreenXY *)&local_Cg->fB6;
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(0, D_00B66694));
    local_4i = (S_005661F7_m4 *)func_00666D07();
    if (local_8g < 4) {
        *(s16 *)((char *)local_Cg + 174) += D_0099E858 * -24;
        *(s16 *)((char *)local_Cg + 182) += D_0099E858 * -24;
        local_4i->f0C = 0x78480030;
        local_4i->f14 = (int)D_004D0000;
        local_4i->f1C = 0x2030;
        local_4i->f24 = 0x2000;
    } else {
        *(s16 *)((char *)local_Cg + 178) += D_0099E858 * 24;
        *(s16 *)((char *)local_Cg + 186) += D_0099E858 * 24;
        local_4i->f0C = 0x78480000;
        local_4i->f14 = (int)D_004D0030;
        local_4i->f1C = 0x2000;
        local_4i->f24 = 0x2030;
    }
    *(s16 *)((char *)local_Cg + 184) += D_0099E858 * 16;
    *(s16 *)((char *)local_Cg + 188) += D_0099E858 * 16;
    local_4i->f08 = local_Cg->fAE;
    local_4i->f10 = local_Cg->fB2;
    local_4i->f18 = local_Cg->fB6;
    local_4i->f20 = local_Cg->fBA;
    local_4i->f04 = (int)D_00808080;
    local_4i->f00 = local_4i->f00 & 0xffffff | 0x9000000;
    *(u8 *)((char *)local_4i + 7) = 44;
    func_006669F7(0.2f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)local_4i);
    func_00666D6A(11, 0, (S_00428FFC_mC *)func_00688945(1, D_00B66694));
    *(u8 *)((char *)local_4i + 21) = 33;
    *(u8 *)((char *)local_4i + 13) = 33;
    *(u8 *)((char *)local_4i + 37) = 64;
    *(u8 *)((char *)local_4i + 29) = 64;
    *(u8 *)((char *)local_4i + 7) = 46;
    func_006669F7(0.2f, 1.0f);
    func_00666CE0(0);
    func_00666CB9(128, 128, 128, 128);
    func_00669EEE((S_00669EEE_m64 *)local_4i);
    D_00BEC990 = (S_0044246C_m50 *)local_4i;
    if (D_00B66690) {
        if (D_00B66690 == 10) {
            local_18g = (S_005661F7_m18 *)(func_005BEBC0((int)func_00566110) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18g + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18g->f0C = local_1Ck->f0C;
        }
        if (D_00B66690 >= 45) {
            local_1Ck->f00 = 0xffff;
        }
        D_00B66690++;
    }
    if (D_00DB2454) {
        return;
    }
    local_1Ck->f02++;
}

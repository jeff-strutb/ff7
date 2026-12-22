#include "game.h"

/* @draft 0x00530560 ff7 func_00530560 */
void func_00530560(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B51964) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_00896FE8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/zenbaku", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B51964, local_18e);
    }
}

/* @draft 0x005305F0 ff7 func_005305F0 */
void func_005305F0(int arg0, int arg1)
{
    func_00530560();
    func_0053060A(arg0, arg1);
}

/* @draft 0x0053060A ff7 func_0053060A */
void func_0053060A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_0053064C);
    D_00B51960 = arg0;
    D_00B50B78 = 0;
}

/* @draft 0x0053064C ff7 func_0053064C */
void func_0053064C(void)
{
    S_0053064C_m4 *local_4i;

    local_4i = (S_0053064C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_0053064C_m4 *)(func_005BEBC0((int)func_0053070A) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B51960, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfac0;
    local_4i->f0C = 0x9a0;
    local_4i->f0E = local_4i->f0C * 2;
    local_4i->f10 = -(local_4i->f06 >> 1);
    local_4i->f12 = local_4i->f10 * 2 + local_4i->f10;
    local_4i->f10 += local_4i->f10;
    local_4i->f14 = 896;
}

/* @draft 0x0053070A ff7 func_0053070A */
void func_0053070A(void)
{
    S_0053070A_m1C *local_1Ck;
    S_0053070A_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_0053070A_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 > 1 && local_1Ck->f02 < 37) {
            local_Ch = D_00B50B78;
            local_18f = (S_0053070A_m18 *)(func_005BEBC0((int)func_00530A6C) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f18 = local_Ch;
            local_4i = (local_1Ck->f14 << 12) / 180;
            local_14d = (rand() & 1) + 1;
            for (local_8g = 0; local_8g < local_14d; local_8g++) {
                local_10c = rand() % 0x1400 + 0x800;
                D_00B50B80[local_Ch].f00 = local_1Ck->f04 + rand() % local_1Ck->f0E - local_1Ck->f0C;
                D_00B50B80[local_Ch].f02 = local_1Ck->f06 - rand() % local_1Ck->f12 + local_1Ck->f10;
                D_00B50B80[local_Ch].f04 = local_1Ck->f08 + rand() % local_1Ck->f0E - local_1Ck->f0C;
                D_00B50B80[local_Ch].f06 = local_4i * local_10c >> 12;
                local_Ch++;
                if (local_Ch >= 444) {
                    local_Ch = 0;
                }
            }
            local_18f = (S_0053070A_m18 *)(func_005BEBC0((int)func_00530B86) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f18 = local_Ch;
            local_4i = (local_1Ck->f14 << 12) / 200;
            local_14d = (rand() & 1) + 1;
            for (local_8g = 0; local_8g < local_14d; local_8g++) {
                local_10c = rand() % 0x1100 + 0x700;
                D_00B50B80[local_Ch].f00 = local_1Ck->f04 + rand() % local_1Ck->f0E - local_1Ck->f0C;
                D_00B50B80[local_Ch].f02 = local_1Ck->f06 - rand() % local_1Ck->f12 + local_1Ck->f10;
                D_00B50B80[local_Ch].f04 = local_1Ck->f08 + rand() % local_1Ck->f0E - local_1Ck->f0C;
                D_00B50B80[local_Ch].f06 = local_4i * local_10c >> 12;
                local_Ch++;
                if (local_Ch >= 444) {
                    local_Ch = 0;
                }
            }
            D_00B50B78 = local_Ch;
            if (!(local_1Ck->f02 & 1)) {
                func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 124);
            }
        }
        if (local_1Ck->f02 == 44) {
            for (local_8g = 0; local_8g < 10; local_8g++) {
                if (D_00B51960 & 1 << local_8g) {
                    func_005C00C8(local_8g);
                }
            }
        }
        if (local_1Ck->f02 >= 52) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x00530A6C ff7 func_00530A6C */
void func_00530A6C(void)
{
    S_00530A6C_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00530A6C_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089701C = local_Cb->f02;
    local_8 = local_Cb->f18;
    D_00897010 = func_00688985(0, D_00B51964);
    D_00897014 = func_00688945(0, D_00B51964);
    for (local_4i = 0; local_4i < 1; local_4i++) {
        func_005D2AB4((P_009E5084 *)((int)&D_00B50B80[0].f00 + local_8 * 8), D_00B50B80[local_8].f06, -(D_00B50B80[local_8].f06 >> 4));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00897010, D_00BD27D8 + 112, 12, D_00C10118);
        local_8++;
        if (local_8 >= 444) {
            local_8 = 0;
        }
    }
    if (local_Cb->f02 >= 15) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f02++;
    }
}

/* @draft 0x00530B86 ff7 func_00530B86 */
void func_00530B86(void)
{
    S_00530B86_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00530B86_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089702C = local_Cb->f02;
    local_8 = local_Cb->f18;
    D_00897020 = func_00688985(1, D_00B51964);
    D_00897024 = func_00688945(1, D_00B51964);
    for (local_4i = 0; local_4i < 1; local_4i++) {
        func_005D2AB4((P_009E5084 *)((int)&D_00B50B80[0].f00 + local_8 * 8), D_00B50B80[local_8].f06, -(D_00B50B80[local_8].f06 >> 4));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00897020, D_00BD27D8 + 112, 12, D_00C10118);
        local_8++;
        if (local_8 >= 444) {
            local_8 = 0;
        }
    }
    if (local_Cb->f02 >= 7) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f02++;
    }
}

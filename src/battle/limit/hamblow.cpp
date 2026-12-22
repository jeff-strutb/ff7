#include "game.h"

/* @draft 0x00467400 ff7 func_00467400 */
void func_00467400(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A33564) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_007E35C0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/HAMBLOW", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A33564, local_18e);
    }
}

/* @draft 0x00467490 ff7 func_00467490 */
int func_00467490(int arg0, int arg1)
{
    func_00467400();
    func_004674AC(arg0, arg1);
    return 0;
}

/* @draft 0x004674AC ff7 func_004674AC */
void func_004674AC(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_004674C8);
}

/* @draft 0x004674C8 ff7 func_004674C8 */
void func_004674C8(int arg0, int arg1)
{
    int local_4i;

    D_00A33500 = arg0;
    D_00A33548 = arg1;
    local_4i = func_005BEBC0((int)func_004674FD) * 32 + (int)&D_00BECDC8[0].f00;
}

/* @draft 0x004674FD ff7 func_004674FD */
void func_004674FD(void)
{
    S_004674FD_m10 *local_10i;
    S_004674FD_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_004674FD_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A33534 & 1)) {
        D_00A33534 |= 1;
        D_00A3355C = (P_00BADF18 *)func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00A33510, (S_00660E0B_8 *)D_00A334E0);
    if (D_00DB2454) {
    } else {
        if (local_Cd->f02 == 15) {
            func_00662598((P_009E5084 *)(D_00A33548 * 0x1aec + (int)&D_00BD2828[0].f15E), (S_005D2B8F_C *)D_00A33510);
            func_005D2D70(D_00A33548, D_00BD2828[D_00A33548].f2B, D_00A3355C);
            D_00A33522 = D_00A3355C->f00;
            D_00A33526 = 0;
            D_00A3352A = D_00A3355C->f04;
            local_10i = (S_004674FD_m10 *)(func_005BEBC0((int)func_004678F7) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f04 = 0;
            local_10i->f06 = 0xfe0c;
            local_10i->f08 = 0xfe0c;
            local_10i->f10 = 0;
            local_10i->f0E = 0;
            local_10i->f0C = 0;
            func_005BFF63(32, func_005C0035((P_009E5084 *)D_00A3355C), 355);
        }
        if (local_Cd->f02 == 15) {
            local_10i = (S_004674FD_m10 *)(func_005BEBC0((int)func_00467E44) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (local_Cd->f02 == 15) {
            local_10i = (S_004674FD_m10 *)(func_005BEBC0((int)func_00467B18) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = 0;
        }
        if (local_Cd->f02 == 15) {
            if (D_00BEE1D0 & 1 << D_00A33500) {
                func_005D2D70(D_00A33500, D_00BD2828[D_00A33500].f2B, (P_00BADF18 *)(int)local_8e);
                *(Block8 *)D_00A33550 = *(Block8 *)((char *)D_00BD2828 + D_00A33500 * 6892 + 358);
                local_10i = (S_004674FD_m10 *)(func_005BEBC0((int)func_00468186) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)D_00BD2828 + D_00A33500 * 6892 + 358);
                local_10i->f0C = func_00661FF8(D_00BD2828[D_00A33548].f160) * -500 >> 12;
                local_10i->f0E = 0xfe0c;
                local_10i->f10 = func_00661FBD(D_00BD2828[D_00A33548].f160) * -500 >> 12;
                local_10i->f14 = func_00661FF8(D_00BD2828[D_00A33500].f160) * (local_8e[0] - D_00BD2828[D_00A33500].f166) >> 12;
                local_10i->f16 = local_8e[1] - D_00BD2828[D_00A33500].f168;
                local_10i->f18 = func_00661FBD(D_00BD2828[D_00A33500].f160) * (local_4i - D_00BD2828[D_00A33500].f16A) >> 12;
                local_10i->f1C = D_00BD2828[D_00A33500].f06;
                D_00A33558 = D_00BD2828[D_00A33500].f25;
                D_00BD2828[D_00A33500].f25 |= 0x10;
            } else {
                func_005C00C8(D_00A33500);
            }
        }
        if (local_Cd->f02 == 60) {
            local_Cd->f00 = 0xffff;
        }
        local_Cd->f02++;
    }
}

/* @draft 0x004678F7 ff7 func_004678F7 */
void func_004678F7(void)
{
    int local_10i;
    S_004678F7_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004678F7_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A33540 & 1)) {
        D_00A33540 |= 1;
        D_00A33530 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007E3600 = func_00688905(0, D_00A33564);
    local_8e = local_Cd->f02;
    if (local_8e < 0) {
    } else {
        local_8e = local_8e;
        if (local_8e < 0) {
        } else {
            local_8e = local_8e;
            if (local_8e < 15) {
                local_10i = (local_8e << 12) / 15;
                D_007E360A = local_10i;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    local_8e = local_Cd->f02;
    if (local_8e < 15) {
        local_10i = (local_8e << 12) / 15;
        local_4i = local_10i * 512 >> 12;
    } else {
        local_8e -= 15;
        if (local_8e < 0) {
        } else {
            local_8e = local_8e;
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cd + 12), (S_005D2B8F_C *)((int)D_00A33530 + 16));
    D_00A33530->f22 = local_Cd->f04;
    D_00A33530->f26 = local_Cd->f06;
    D_00A33530->f2A = local_Cd->f08;
    D_00A33530->f08 = local_4i;
    D_00A33530->f04 = local_4i;
    D_00A33530->f00 = local_4i;
    func_00662E50((S_005D2B8F_C *)((int)D_00A33530 + 16), D_00A33530);
    func_00661945((S_005D2B8F_C *)D_00A334E0, (char *)((int)D_00A33530 + 16), (S_00660E0B_8 *)((int)D_00A33530 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A33530 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A33530 + 16));
    func_00662E1F(0, 0, 0);
    D_00A3353C = func_005D1B14((S_005D1B14_8 *)&D_007E3600, D_00BD27D8 + 112, 12, D_00A3353C);
    if (!D_00DB2454) {
        local_Cd->f02++;
        local_Cd->f10 += 32;
    }
}

/* @draft 0x00467B18 ff7 func_00467B18 */
void func_00467B18(void)
{
    S_00467B18_m8 *local_8a;
    S_00467B18_m4 *local_4i;

    local_4i = (S_00467B18_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 3)) {
            local_8a = (S_00467B18_m8 *)(func_005BEBC0((int)func_00467BFB) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = 0;
            local_8a->f06 = 0xfe0c;
            local_8a->f08 = local_4i->f00 * -300 - 500;
            local_8a->f10 = 0;
            local_8a->f0E = 0;
            local_8a->f0C = 0;
            local_8a->f1C = 512;
            local_4i->f00++;
            if (local_4i->f00 >= 3) {
                local_4i->f00 = 0xffff;
            }
        }
        local_4i->f02++;
    }
}

/* @draft 0x00467BFB ff7 func_00467BFB */
void func_00467BFB(void)
{
    int local_14i;
    int local_10d;
    S_00467BFB_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = (S_00467BFB_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A33508 & 1)) {
        D_00A33508 |= 1;
        D_00A33504 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007E3610 = func_00688905(1, D_00A33564);
    local_8f = local_Cf->f02;
    if (local_8f < 0) {
    } else {
        local_8f = local_8f;
        if (local_8f < 0) {
        } else {
            local_8f = local_8f;
            if (local_8f < 10) {
                local_14i = (local_8f << 12) / 10;
                D_007E361A = local_14i;
            } else {
                local_Cf->f00 = 0xffff;
                return;
            }
        }
    }
    local_8f = local_Cf->f02;
    if (local_8f < 10) {
        local_14i = (local_8f << 12) / 10;
        for (local_10d = 0; local_10d < 2; local_10d++) {
            local_14i = func_00661FF8(local_14i / 4);
        }
        local_4i = local_Cf->f1C * local_14i >> 12;
    } else {
        local_8f -= 10;
        if (local_8f < 0) {
        } else {
            local_8f = local_8f;
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cf + 12), (S_005D2B8F_C *)((int)D_00A33504 + 16));
    D_00A33504->f22 = local_Cf->f04;
    D_00A33504->f26 = local_Cf->f06;
    D_00A33504->f2A = local_Cf->f08;
    D_00A33504->f08 = local_4i;
    D_00A33504->f04 = local_4i;
    D_00A33504->f00 = local_4i;
    func_00662E50((S_005D2B8F_C *)((int)D_00A33504 + 16), D_00A33504);
    func_00661945((S_005D2B8F_C *)D_00A334E0, (char *)((int)D_00A33504 + 16), (S_00660E0B_8 *)((int)D_00A33504 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A33504 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A33504 + 16));
    func_00662E1F(0, 0, 0);
    D_00A3353C = func_005D1B14((S_005D1B14_8 *)&D_007E3610, D_00BD27D8 + 112, 12, D_00A3353C);
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}

/* @draft 0x00467E44 ff7 func_00467E44 */
void func_00467E44(void)
{
    int local_14i;
    S_00467E44_m10 *local_10d;
    int local_Cf;
    S_00467E44_m8 *local_8f;
    int local_4i;

    local_8f = (S_00467E44_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_Cf = (local_8f->f02 * 512 & 0xff) + 512;
    while (local_Cf >= 256) {
        local_10d = (S_00467E44_m10 *)(func_005BEBC0((int)func_00467F85) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = rand() & 0xfff;
        local_10d->f04 = func_00661FF8(local_4i) * 100 >> 12;
        local_10d->f06 = (func_00661FBD(local_4i) * 100 >> 12) - 500;
        local_10d->f08 = 0xfe0c;
        if (0) {
            local_14i = -448;
        } else {
            local_14i = rand() % 128 - 576;
        }
        local_10d->f0C = local_14i;
        local_10d->f0E = 0;
        local_10d->f10 = local_4i;
        local_10d->f1C = 0x2000;
        local_Cf -= 256;
    }
    local_8f->f02++;
    if (local_8f->f02 >= 5) {
        local_8f->f00 = 0xffff;
    }
}

/* @draft 0x00467F85 ff7 func_00467F85 */
void func_00467F85(void)
{
    S_00467F85_m4 *local_4i;

    local_4i = (S_00467F85_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A33544 & 1)) {
        D_00A33544 |= 1;
        D_00A334D8 = (P_009E5084 *)func_00660AC0(0);
    }
    D_007E3620 = func_00688985(2, D_00A33564);
    D_007E3624 = func_00688945(2, D_00A33564);
    D_00A334D8->f00 = local_4i->f0C;
    D_00A334D8->f02 = 0;
    D_00A334D8->f04 = 0;
    func_00662598(D_00A334D8, (S_005D2B8F_C *)((int)D_00A334D8 + 24));
    func_0066228D(local_4i->f10, (S_005D2B8F_C *)((int)D_00A334D8 + 24));
    D_00A334D8->f2A = local_4i->f04;
    D_00A334D8->f2E = local_4i->f06;
    D_00A334D8->f32 = local_4i->f08;
    D_00A334D8->f10 = local_4i->f1C;
    D_00A334D8->f0C = D_00A334D8->f10;
    D_00A334D8->f08 = D_00A334D8->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00A334D8 + 24), (P_00A97BB4 *)((int)D_00A334D8 + 8));
    func_00661945((S_005D2B8F_C *)D_00A334E0, (char *)((int)D_00A334D8 + 24), (S_00660E0B_8 *)((int)D_00A334D8 + 24));
    func_00663133((S_00663133_8 *)((int)D_00A334D8 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A334D8 + 24));
    D_007E362C = local_4i->f02;
    D_00A3353C = func_005D1F6B((S_005D1F6B_8 *)&D_007E3620, D_00BD27D8 + 112, 12, D_00A3353C);
    if (!D_00DB2454 && D_007E3620) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007E3620->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* WHAT IT DOES: Throws the target away, turns and shrinks it, and puts it back at the end.
 * HOW: For 20 frames the place moves by its speed, 30 more is added to the speed down each
 *      frame, the unit turns by 512 of 4096, and its size goes to 0. The turn is made about the
 *      point f14 to f18. At frame 20 the saved place, size and state are restored. A flat model
 *      is drawn on the ground under the unit.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x00468186 ff7 func_00468186 */
void func_00468186(void)
{
    int unused_8d;
    S_00468186_m4 *local_4i;

    local_4i = (S_00468186_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A33538 & 1)) {
        D_00A33538 |= 1;
        D_00A33560 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_0099F688) {
        D_007E3630 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_007E3630 = 0;
    }
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 20) {
            D_00BD2828[D_00A33500].f06 = local_4i->f1C;
            *(Block8 *)((char *)D_00BD2828 + D_00A33500 * 6892 + 358) = *(Block8 *)D_00A33550;
            D_00BD2828[D_00A33500].f162 = 0;
            D_00BD2828[D_00A33500].f25 = D_00A33558;
            func_0042E189(D_00A33500);
            local_4i->f00 = 0xffff;
            return;
        }
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += 30;
        D_00BD2828[D_00A33500].f162 += 512;
    }
    D_00A33560->f00 = local_4i->f14;
    D_00A33560->f02 = local_4i->f16;
    D_00A33560->f04 = local_4i->f18;
    func_00662598((P_009E5084 *)(D_00A33500 * 0x1aec + (int)&D_00BD2828[0].f15E), (S_005D2B8F_C *)((int)D_00A33560 + 8));
    func_006617FF((S_005D2B8F_C *)((int)D_00A33560 + 8), (P_009E5084 *)D_00A33560, D_00A33560);
    D_00BD2828[D_00A33500].f166 = local_4i->f04 - D_00A33560->f00 + local_4i->f14;
    D_00BD2828[D_00A33500].f168 = local_4i->f06 - D_00A33560->f02 + local_4i->f16;
    D_00BD2828[D_00A33500].f16A = local_4i->f08 - D_00A33560->f04 + local_4i->f18;
    D_00BD2828[D_00A33500].f06 = local_4i->f1C + (0 - local_4i->f1C) * local_4i->f02 / 20;
    D_00A33568 = D_00BD2828[D_00A33500].f08 * D_00BD2828[D_00A33500].f06 >> 12;
    D_00A33578 = D_00BD2828[D_00A33500].f0A * D_00BD2828[D_00A33500].f06 >> 12;
    D_00A3357A = local_4i->f04;
    D_00A3357E = 0;
    D_00A33582 = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00A33568, (S_00660E0B_8 *)((int)D_00A33560 + 8));
    func_00663133((S_00663133_8 *)((int)D_00A33560 + 8));
    func_006631C7((S_00660E0B_8 *)((int)D_00A33560 + 8));
    D_00A3353C = func_005D1B14((S_005D1B14_8 *)&D_007E3630, D_00BD27D8 + 0x4078, 0, D_00A3353C);
}

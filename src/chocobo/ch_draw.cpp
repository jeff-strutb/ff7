#include "game.h"

/* @draft 0x0076FE40 ff7 func_0076FE40 */
void func_0076FE40(S_0040AA70_m8 *arg0)
{
    func_00675C7E(arg0);
}

/* @draft 0x0076FE51 ff7 func_0076FE51 */
void func_0076FE51(void)
{
    func_00675C8B();
}

/* @draft 0x0076FE5B ff7 func_0076FE5B */
void func_0076FE5B(S_0040AA70_m8 *arg0)
{
    func_00675D18(arg0);
}

/* @draft 0x0076FE6C ff7 func_0076FE6C */
void func_0076FE6C(void)
{
    func_00675CD0();
}

/* @draft 0x0076FE76 ff7 func_0076FE76 */
void func_0076FE76(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    func_0065FE40((int)D_00E2D018);
    func_0065FE70((int)D_00E2D018, (int)&D_00E2D020, (int)local_10e);
    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
    if (!D_00E2D0B0) {
        if (local_8i[0] <= D_00E2D0A8) {
            while (local_8i[0] < D_00E2D0A8) {
                func_0065FE40((int)D_00E2D018);
                func_0065FE70((int)D_00E2D018, (int)&D_00E2D020, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00E2D0B0 = 0;
            *(int *)&D_00E654C8 = 0;
            D_00E654CC = 0;
        } else {
            D_00E654C8 = local_8i[0] - D_00E2D0A8;
            D_00E2D0B0 = 1;
        }
    } else {
        while (D_00E2D0A8 - D_00E654C8 > local_8i[0]) {
            func_0065FE40((int)D_00E2D018);
            func_0065FE70((int)D_00E2D018, (int)&D_00E2D020, (int)local_10e);
            local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        }
        D_00E2D0B0 = 0;
        *(int *)&D_00E654C8 = 0;
        D_00E654CC = 0;
    }
}

/* @draft 0x0076FFC4 ff7 func_0076FFC4 */
void func_0076FFC4(S_0040AA70_m8 *arg0)
{
    int local_4i;

    D_00E653B8 = 0;
    if (!D_00E2D0BC) {
        func_00763F86((int)arg0);
    } else {
        if (!D_00E2D0B0) {
            func_00763F86((int)arg0);
            D_00E2D0B0 = 0;
        } else {
            func_0076FE76((int)arg0);
            D_00E2D0B0 = 0;
            func_0077144E(arg0);
            for (local_4i = 0; local_4i < D_00E62FD4; local_4i++) {
                D_00E62FD0[local_4i].f20 = 0;
            }
            func_00763FA0();
            arg0->f40 += 1.0;
            D_00E2D020 = 0;
            func_00763E0B(arg0);
            if (D_00E2D0B8) {
                return;
            }
            func_00763F86((int)arg0);
        }
        func_0076FE76((int)arg0);
    }
    func_0077144E(arg0);
    for (local_4i = 0; local_4i < D_00E62FD4; local_4i++) {
        D_00E62FD0[local_4i].f20 = 0;
    }
    func_00763FA0();
    D_00E2D020 = 0;
}

/* @draft 0x00770109 ff7 func_00770109 */
void func_00770109(S_00770109_8 *arg0)
{
    int local_4i;

    if (arg0->f9B0) {
        srand(arg0->f9B0);
    } else {
        time((int)&local_4i);
        srand(local_4i);
    }
}

/* @draft 0x00770149 ff7 func_00770149 */
void func_00770149(void)
{
    func_00676571();
}

/* @draft 0x00770153 ff7 func_00770153 */
void func_00770153(int arg0, int arg1)
{
    func_00763E6F(arg0, arg1);
}

/* @draft 0x00770168 ff7 func_00770168 */
void func_00770168(S_00770168_8 *arg0, int arg1, int arg2, int arg3)
{
    if (arg0) {
        arg0->f3C = arg1;
        arg0->f40 = arg2;
        arg0->f44 = arg3;
    }
}

/* @draft 0x0077018E ff7 func_0077018E */
int func_0077018E(S_0040AA70_m8 *arg0, int arg1)
{
    func_0067C291((int)&arg1, arg0);
    return 1;
}

/* @draft 0x007701A8 ff7 func_007701A8 */
int func_007701A8(S_0040AA70_m8 *arg0, S_006945BB_m4 *arg1, int arg2)
{
    S_00673C7E_8 *local_84g;
    int local_80;
    int local_7Ce;
    S_0069412E_m4 *local_78l;
    int local_74l[29];

    if (!arg1) {
        return 0;
    }
    local_78l = arg1->f20;
    if (!local_78l) {
        local_84g = (S_00673C7E_8 *)(int)local_74l;
        func_00673C7E(local_84g);
        func_00673D79(arg2, local_84g);
        local_7Ce = 0;
        local_80 = arg1->f10;
        local_78l = func_00694FC7(local_80, local_7Ce, arg1, local_84g, arg0);
        if (local_78l) {
            arg1->f20 = local_78l;
        }
    }
    return 1;
}

/* @draft 0x00770242 ff7 func_00770242 */
S_00428FFC_mC *func_00770242(int arg0, int arg1, S_00673C7E_8 *arg2, S_0040AA70_m8 *arg3)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_8a = 0;
    if (!D_00963834) {
        local_4i = func_00691BF5(local_8a, arg0);
    } else {
        local_4i = (S_00428FFC_mC *)func_006915E1((int)arg2 + 64, local_8a, arg0);
    }
    if (local_4i) {
        func_00692002(arg1, (int)local_4i, (int)arg2, (int)arg3);
        func_0069250D(1, local_4i);
    }
    return local_4i;
}

/* @draft 0x007702BA ff7 func_007702BA */
S_0069412E_m4 *func_007702BA(int arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2, S_006908CE_m8 *arg3)
{
    S_0069412E_m4 *local_4i;

    local_4i = func_0069412E(arg0, 0, arg1, arg2);
    if (local_4i) {
        func_00770482(0, arg3, local_4i);
        local_4i->f28 = 0;
    }
    return local_4i;
}

/* @draft 0x00770300 ff7 func_00770300 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_006908CE_m8 *func_00770300(S_00673C7E_8 *arg0, S_00428FFC_mC *arg1)
{
    int local_408;
    int local_404h[64];
    int local_304g[64];
    int local_204c[64];
    int local_104c[64];
    S_006908CE_m8 *local_4i;

    local_4i = 0;
    _splitpath((int)arg1, (int)&local_408, (int)local_304g, (int)local_404h, (int)local_204c);
    strcpy((char *)(int)local_204c, ".a");
    strcpy((char *)(int)local_104c, (char *)(int)&local_408);
    strcat((char *)(int)local_104c, (char *)(int)local_304g);
    strcat((char *)(int)local_104c, (char *)(int)local_404h);
    strcat((char *)(int)local_104c, (char *)(int)local_204c);
    if (func_00690C4C(arg1, (S_00428FFC_mC *)(int)local_104c)) {
        if (!D_00963834) {
            local_4i = func_00690A46((S_00428FFC_mC *)(int)local_104c);
        } else {
            local_4i = func_006908CE((S_0067D642_8 *)((int)arg0 + 64), (S_00428FFC_mC *)(int)local_104c);
        }
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00770482 ff7 func_00770482 */
void func_00770482(int arg0, S_006908CE_m8 *arg1, S_0069412E_m4 *arg2)
{
    func_0069456D(1, arg1, arg2);
}

/* @draft 0x00770499 ff7 func_00770499 */
S_0069412E_m4 *func_00770499(int arg0, S_006908CE_m8 *arg1, S_00673C7E_8 *arg2, S_0040AA70_m8 *arg3, int arg4, int arg5)
{
    S_00428FFC_mC *local_8a;
    S_0069412E_m4 *local_4i;

    local_4i = 0;
    local_8a = func_00770242(arg4, arg5, arg2, arg3);
    if (local_8a) {
        local_4i = func_007702BA(arg0, local_8a, arg3, arg1);
    }
    return local_4i;
}

/* @draft 0x007704E9 ff7 func_007704E9 */
int func_007704E9(S_00765360_m208 *arg0, int arg1)
{
    if (!arg0) {
        return 0;
    }
    if (arg1 >= arg0->f12) {
        return 0;
    }
    func_00770482(0, (S_006908CE_m8 *)arg0->f38[arg1], arg0->f34);
    arg0->f32 = arg1;
    arg0->f30 = arg1;
    arg0->f14 = arg0->f34->f08;
    return 1;
}

/* @draft 0x00770552 ff7 func_00770552 */
void func_00770552(S_00770552_8 *arg0)
{
    func_006719FA(D_00E2D06C + arg0->f14 * D_00E2D068, D_00E2D070 + arg0->f16 * D_00E2D068 + D_00E2D074, arg0->f28 * D_00E2D068, arg0->f2C * D_00E2D068, arg0->f08, arg0->f0A, arg0->f28, arg0->f2C, arg0->f30, arg0->f24, 0x3f800000, (S_00428FFC_mC *)D_00E63F78[arg0->f00].f00);
    D_00E63F78[arg0->f00].f14 = 1;
    D_00E63F78[arg0->f00].f0C = 1;
}

/* @draft 0x00770619 ff7 func_00770619 */
void func_00770619(S_00770619_8 *arg0)
{
    S_00770619_m10 *local_10i;
    S_00770619_mC *local_Cd;
    S_00770619_m8 *local_8e;
    S_00770A4F_m14 *local_4i;

    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00E63F78[arg0->f00].f00)) {
        *(u8 *)*(int *)((char *)D_00E63F78[arg0->f00].f00 + 120) = arg0->f30;
        *(int *)((char *)D_00E63F78[arg0->f00].f00 + 124) = arg0->f30;
        local_4i = (S_00770A4F_m14 *)*(int *)((char *)D_00E63F78[arg0->f00].f00 + 112);
        local_4i->f00 = (float)(D_00E2D06C + arg0->f14 * D_00E2D068);
        local_4i->f04 = (float)(D_00E2D070 + arg0->f16 * D_00E2D068 + D_00E2D074);
        local_4i->f08 = arg0->f24;
        local_4i->f0C = 0x3f800000;
        local_4i->f10 = -0x7f000001;
        local_4i->f14 = -0x1000000;
        local_4i->f18 = *(int *)((char *)arg0 + 12);
        local_4i->f1C = *(int *)((char *)arg0 + 16);
        local_8e = (S_00770619_m8 *)(*(int *)((char *)D_00E63F78[arg0->f00].f00 + 112) + 32);
        local_8e->f00 = (float)(D_00E2D06C + arg0->f14 * D_00E2D068);
        local_8e->f04 = (float)(D_00E2D070 + arg0->f16 * D_00E2D068 + arg0->f2C * D_00E2D068 + D_00E2D074);
        local_8e->f08 = arg0->f24;
        local_8e->f0C = 0x3f800000;
        local_8e->f10 = -0x7f000001;
        local_8e->f14 = -0x1000000;
        local_8e->f18 = *(int *)((char *)arg0 + 12);
        local_8e->f1C = arg0->f10 + arg0->f38;
        local_Cd = (S_00770619_mC *)(*(int *)((char *)D_00E63F78[arg0->f00].f00 + 112) + 64);
        local_Cd->f00 = (float)(D_00E2D06C + arg0->f14 * D_00E2D068 + arg0->f28 * D_00E2D068);
        local_Cd->f04 = (float)(D_00E2D070 + arg0->f16 * D_00E2D068 + D_00E2D074);
        local_Cd->f08 = arg0->f24;
        local_Cd->f0C = 0x3f800000;
        local_Cd->f10 = -0x7f000001;
        local_Cd->f14 = -0x1000000;
        local_Cd->f18 = arg0->f0C + arg0->f34;
        local_Cd->f1C = *(int *)((char *)arg0 + 16);
        local_10i = (S_00770619_m10 *)(*(int *)((char *)D_00E63F78[arg0->f00].f00 + 112) + 96);
        local_10i->f00 = (float)(D_00E2D06C + arg0->f14 * D_00E2D068 + arg0->f28 * D_00E2D068);
        local_10i->f04 = (float)(D_00E2D070 + arg0->f16 * D_00E2D068 + arg0->f2C * D_00E2D068 + D_00E2D074);
        local_10i->f08 = arg0->f24;
        local_10i->f0C = 0x3f800000;
        local_10i->f10 = -0x7f000001;
        local_10i->f14 = -0x1000000;
        local_10i->f18 = arg0->f0C + arg0->f34;
        local_10i->f1C = arg0->f10 + arg0->f38;
        D_00E63F78[arg0->f00].f14 = 1;
    }
    D_00E63F78[arg0->f00].f0C = 0;
}

/* @draft 0x00770980 ff7 func_00770980 */
void func_00770980(S_00770980_8 *arg0)
{
    int local_4i;

    local_4i = arg0->f04 << 16 | ~0x7fffffff | arg0->f05 * 256 | arg0->f06;
    func_006716A4(D_00E2D06C + arg0->f14 * D_00E2D068, D_00E2D070 + arg0->f16 * D_00E2D068 + D_00E2D074, arg0->f28 * D_00E2D068, arg0->f2C * D_00E2D068, local_4i, 0, arg0->f24, (S_00428FFC_mC *)D_00E63F78[arg0->f00].f00);
    D_00E63F78[arg0->f00].f14 = 1;
    D_00E63F78[arg0->f00].f0C = 1;
}

/* @draft 0x00770A4F ff7 func_00770A4F */
void func_00770A4F(S_00770A4F_8 *arg0)
{
    S_00770A4F_m20 *local_20k;
    S_00770A4F_m1C *local_1Cl;
    S_00770A4F_m18 *local_18g;
    S_00770A4F_m14 *local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00E63F78[arg0->f00].f00)) {
        local_8g = arg0->f04 * 2;
        if (local_8g > 255) {
            local_8g = 255;
        }
        local_10c = arg0->f05 * 2;
        if (local_10c > 255) {
            local_10c = 255;
        }
        local_4i = arg0->f06 * 2;
        if (local_4i > 255) {
            local_4i = 255;
        }
        local_Ch = local_8g << 16 | ~0x7fffffff | local_10c * 256 | local_4i;
        *(u8 *)*(int *)((char *)D_00E63F78[arg0->f00].f00 + 120) = arg0->f30;
        *(int *)((char *)D_00E63F78[arg0->f00].f00 + 124) = arg0->f30;
        local_14e = (S_00770A4F_m14 *)*(int *)((char *)D_00E63F78[arg0->f00].f00 + 112);
        local_14e->f00 = (float)(D_00E2D06C + arg0->f14 * D_00E2D068);
        local_14e->f04 = (float)(D_00E2D070 + arg0->f16 * D_00E2D068) + (float)D_00E2D074;
        local_14e->f08 = arg0->f24;
        local_14e->f0C = 0x3f800000;
        local_14e->f10 = local_Ch;
        local_14e->f14 = -0x1000000;
        local_14e->f18 = *(int *)((char *)arg0 + 12);
        local_14e->f1C = *(int *)((char *)arg0 + 16);
        local_18g = (S_00770A4F_m18 *)(*(int *)((char *)D_00E63F78[arg0->f00].f00 + 112) + 32);
        local_18g->f00 = (float)(D_00E2D06C + arg0->f1C * D_00E2D068);
        local_18g->f04 = (float)(D_00E2D070 + arg0->f1E * D_00E2D068) + (float)D_00E2D074;
        local_18g->f08 = arg0->f24;
        local_18g->f0C = 0x3f800000;
        local_18g->f10 = local_Ch;
        local_18g->f14 = -0x1000000;
        local_18g->f18 = *(int *)((char *)arg0 + 12);
        local_18g->f1C = arg0->f10 + arg0->f38;
        local_1Cl = (S_00770A4F_m1C *)(*(int *)((char *)D_00E63F78[arg0->f00].f00 + 112) + 64);
        local_1Cl->f00 = (float)(D_00E2D06C + arg0->f18 * D_00E2D068);
        local_1Cl->f04 = (float)(D_00E2D070 + arg0->f1A * D_00E2D068) + (float)D_00E2D074;
        local_1Cl->f08 = arg0->f24;
        local_1Cl->f0C = 0x3f800000;
        local_1Cl->f10 = local_Ch;
        local_1Cl->f14 = -0x1000000;
        local_1Cl->f18 = arg0->f0C + arg0->f34;
        local_1Cl->f1C = *(int *)((char *)arg0 + 16);
        local_20k = (S_00770A4F_m20 *)(*(int *)((char *)D_00E63F78[arg0->f00].f00 + 112) + 96);
        local_20k->f00 = (float)(D_00E2D06C + arg0->f20 * D_00E2D068);
        local_20k->f04 = (float)(D_00E2D070 + arg0->f22 * D_00E2D068) + (float)D_00E2D074;
        local_20k->f08 = arg0->f24;
        local_20k->f0C = 0x3f800000;
        local_20k->f10 = local_Ch;
        local_20k->f14 = -0x1000000;
        local_20k->f18 = arg0->f0C + arg0->f34;
        local_20k->f1C = arg0->f10 + arg0->f38;
        D_00E63F78[arg0->f00].f14 = 1;
        D_00E63F78[arg0->f00].f0C = 0;
    }
}

/* @draft 0x00770DE5 ff7 func_00770DE5 */
void func_00770DE5(S_00770DE5_8 *arg0)
{
    int local_10i;
    u8 local_Cd[4];
    int local_8e;
    int local_4i;

    local_8e = arg0->f04 * 2;
    if (local_8e > 255) {
        local_8e = 255;
    }
    local_10i = arg0->f05 * 2;
    if (local_10i > 255) {
        local_10i = 255;
    }
    local_4i = arg0->f06 * 2;
    if (local_4i > 255) {
        local_4i = 255;
    }
    if (local_8e == 255 && (local_10i == 255 && local_4i == 255)) {
        return;
    }
    if (arg0->f18 - arg0->f14 != arg0->f28 - 2) {
        return;
    }
    if (func_0066DC3B(1, D_00E643D8)) {
        local_Cd[0] = 64;
        local_Cd[1] = 64;
        local_Cd[2] = 64;
        local_Cd[3] = 128;
        func_006716A4(D_00E2D06C + (arg0->f14 + 2) * D_00E2D068, D_00E2D070 + (arg0->f16 + 2) * D_00E2D068 + D_00E2D074, (arg0->f28 - 7) * D_00E2D068, (arg0->f2C - 7) * D_00E2D068, *(int *)local_Cd, 0, 0x3b83126f, D_00E643D8);
        D_00E643EC = 1;
    }
}

/* @draft 0x00770F39 ff7 func_00770F39 */
void func_00770F39(S_00770F39_8 *arg0)
{
    S_00770F39_m20 *local_20i;
    S_00770F39_m1C *local_1Cg;
    S_00770F39_m18 *local_18c;
    S_00770F39_m14 *local_14n;
    int unused_10g[4];

    if (func_0066DC3B(1, arg0->f48)) {
        *arg0->f48->f78 = arg0->f40;
        arg0->f48->f7C = (S_00428FFC_mC *)arg0->f40;
        local_14n = (S_00770F39_m14 *)arg0->f48->f70;
        local_14n->f00 = (float)(D_00E2D06C + arg0->f04 * D_00E2D068);
        local_14n->f04 = (float)arg0->f06 * (float)D_00E2D068 + (float)D_00E2D070 + (float)D_00E2D074;
        local_14n->f08 = *(int *)((char *)arg0 + 52);
        local_14n->f0C = 0x3f800000;
        local_14n->f10 = -0x5f000001;
        local_14n->f14 = -0x1000000;
        local_14n->f18 = arg0->f14;
        local_14n->f1C = arg0->f18;
        local_18c = (S_00770F39_m18 *)((int)arg0->f48->f70 + 32);
        local_18c->f00 = (float)(D_00E2D06C + arg0->f0C * D_00E2D068);
        local_18c->f04 = (float)arg0->f0E * (float)D_00E2D068 + (float)D_00E2D070 + (float)D_00E2D074;
        local_18c->f08 = *(int *)((char *)arg0 + 52);
        local_18c->f0C = 0x3f800000;
        local_18c->f10 = -0x5f000001;
        local_18c->f14 = -0x1000000;
        local_18c->f18 = arg0->f24;
        local_18c->f1C = arg0->f28;
        local_1Cg = (S_00770F39_m1C *)((int)arg0->f48->f70 + 64);
        local_1Cg->f00 = (float)(D_00E2D06C + arg0->f08 * D_00E2D068);
        local_1Cg->f04 = (float)arg0->f0A * (float)D_00E2D068 + (float)D_00E2D070 + (float)D_00E2D074;
        local_1Cg->f08 = *(int *)((char *)arg0 + 52);
        local_1Cg->f0C = 0x3f800000;
        local_1Cg->f10 = -0x5f000001;
        local_1Cg->f14 = -0x1000000;
        local_1Cg->f18 = arg0->f1C;
        local_1Cg->f1C = arg0->f20;
        local_20i = (S_00770F39_m20 *)((int)arg0->f48->f70 + 96);
        local_20i->f00 = (float)(D_00E2D06C + arg0->f10 * D_00E2D068);
        local_20i->f04 = (float)arg0->f12 * (float)D_00E2D068 + (float)D_00E2D070 + (float)D_00E2D074;
        local_20i->f08 = *(int *)((char *)arg0 + 52);
        local_20i->f0C = 0x3f800000;
        local_20i->f10 = -0x5f000001;
        local_20i->f14 = -0x1000000;
        local_20i->f18 = arg0->f2C;
        local_20i->f1C = arg0->f30;
        arg0->f50 = 1;
    }
}

/* @draft 0x007711EE ff7 func_007711EE */
void func_007711EE(S_007711EE_8 *arg0)
{
    u16 local_14i;
    int local_10d;
    S_007711EE_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_8f = arg0->f04 * 2;
    if (local_8f > 255) {
        local_8f = 255;
    }
    local_10d = arg0->f05 * 2;
    if (local_10d > 255) {
        local_10d = 255;
    }
    local_4i = arg0->f06 * 2;
    if (local_4i > 255) {
        local_4i = 255;
    }
    local_Cf = func_006719FA(D_00E2D06C + arg0->f14 * D_00E2D068, D_00E2D070 + arg0->f16 * D_00E2D068 + D_00E2D074, arg0->f28 * D_00E2D068, arg0->f2C * D_00E2D068, arg0->f08, arg0->f0A, arg0->f28, arg0->f2C, arg0->f30, arg0->f24, 0x3f800000, (S_00428FFC_mC *)D_00E63F78[arg0->f00].f00);
    for (local_14i = 0; local_14i < 4; local_14i++) {
        *(u8 *)((char *)local_Cf + local_14i * 4 + 94) = local_8f;
        *(u8 *)((char *)local_Cf + local_14i * 4 + 93) = local_10d;
        *(u8 *)((char *)local_Cf + local_14i * 4 + 92) = local_4i;
        *(u8 *)((char *)local_Cf + local_14i * 4 + 95) = 255;
    }
    D_00E63F78[arg0->f00].f14 = 1;
    D_00E63F78[arg0->f00].f0C = 1;
}

/* @draft 0x0077137E ff7 func_0077137E */
void func_0077137E(S_0077137E_8 *arg0)
{
    u8 local_4i[4];

    local_4i[0] = 0;
    local_4i[1] = 0;
    local_4i[2] = 0;
    if (arg0->f04 > 255) {
        arg0->f04 = 255;
    }
    local_4i[3] = arg0->f04;
    func_006716A4(D_00E2D06C + arg0->f14 * D_00E2D068, D_00E2D070 + arg0->f16 * D_00E2D068 + D_00E2D074, arg0->f28 * D_00E2D068, arg0->f2C * D_00E2D068, *(int *)local_4i, 0, arg0->f24, (S_00428FFC_mC *)D_00E63F78[arg0->f00].f00);
    D_00E63F78[arg0->f00].f14 = 1;
    D_00E63F78[arg0->f00].f0C = 1;
}

/* @draft 0x0077144E ff7 func_0077144E */
void func_0077144E(S_0040AA70_m8 *arg0)
{
    func_00767754();
    func_00766309();
    func_00765F83();
    func_00666863(arg0);
    func_00666880(arg0);
}

/* @draft 0x0077147A ff7 func_0077147A */
void func_0077147A(void)
{
    u16 local_18i;
    int local_14e[2];
    int local_Ch[2];
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0065FE40((int)local_14e);
    if (D_00E2D0B0) {
    } else {
        func_00660990(0, local_4i);
        func_00660965(0, local_4i);
        func_0066070A(2, 0, local_4i);
        for (local_18i = 0; local_18i < 40; local_18i++) {
            if (D_00E63F78[local_18i].f10 && (D_00E63F78[local_18i].f14 && !D_00E63F78[local_18i].f18)) {
                if (D_00E63F78[local_18i].f0C) {
                    func_0066093A(D_00E63F78[local_18i].f00, local_4i);
                } else {
                    func_0066E00A((S_00428FFC_mC *)D_00E63F78[local_18i].f00, local_4i);
                }
            }
        }
        func_006F3DE1(local_4i);
        if (D_00E631D0) {
            func_0066E00A(D_00E631BC, local_4i);
        }
        if (D_00E63224) {
            func_0066E00A(D_00E63210, local_4i);
        }
        if (D_00E631EC) {
            func_0066E00A(D_00E631D8, local_4i);
        }
        func_00765FF1(local_4i);
        func_0066070A(2, 1, local_4i);
        for (local_18i = 0; local_18i < D_00E62FD4; local_18i++) {
            if (D_00E62FD0[local_18i].f20 && !D_00E62FD0[local_18i].f1C) {
                func_0068376A(D_00E62FD0[local_18i].f34->f20, D_00E62FD0[local_18i].f34->f34, (S_0068376A_10 *)((int)D_00E62FD0[local_18i].f34 + 56), D_00E62FD0[local_18i].f34->fB4, D_00E62FD0[local_18i].f34->fB8);
            }
        }
        func_00660965(1, local_4i);
        func_0066070A(2, 0, local_4i);
        if (D_00E63240) {
            func_0066E00A(D_00E6322C, local_4i);
        }
        if (D_00E63208) {
            func_0066E00A(D_00E631F4, local_4i);
        }
        if (D_00E2D050 && D_00E643EC) {
            func_0066093A((int)D_00E643D8, local_4i);
        }
        func_0076607C(local_4i);
        for (local_18i = 0; local_18i < 40; local_18i++) {
            if (D_00E63F78[local_18i].f10 && (D_00E63F78[local_18i].f14 && D_00E63F78[local_18i].f18)) {
                if (D_00E63F78[local_18i].f0C) {
                    func_0066093A(D_00E63F78[local_18i].f00, local_4i);
                } else {
                    func_0066E00A((S_00428FFC_mC *)D_00E63F78[local_18i].f00, local_4i);
                }
            }
        }
        func_0066070A(2, 1, local_4i);
        for (local_18i = 0; local_18i < D_00E62FD4; local_18i++) {
            if (D_00E62FD0[local_18i].f20 && D_00E62FD0[local_18i].f1C) {
                func_0068376A(D_00E62FD0[local_18i].f34->f20, D_00E62FD0[local_18i].f34->f34, (S_0068376A_10 *)((int)D_00E62FD0[local_18i].f34 + 56), D_00E62FD0[local_18i].f34->fB4, D_00E62FD0[local_18i].f34->fB8);
            }
        }
        func_006609BB(local_4i);
        func_0065FE40((int)local_Ch);
        if (local_4i->f794) {
            func_0065FE70((int)local_Ch, (int)local_14e, (int)local_4i->f794 + 160);
        }
    }
}

/* @draft 0x00771992 ff7 func_00771992 */
void func_00771992(S_00765360_m208 *arg0)
{
    int unused_194l[84];
    float local_44;
    int unused_40f[16];

    if (arg0->f28) {
        arg0->f20 = 1;
        func_007704E9(arg0, arg0->f30);
        arg0->f34->f00 = 1;
        arg0->f34->f24 = 1;
        arg0->f34->f18 = 1;
        if (arg0->f18 >= (int)arg0->f14) {
            arg0->f34->f20 = (int)arg0->f14 - 1;
        } else {
            arg0->f34->f20 = arg0->f18;
        }
        local_44 = (float)arg0->f0A * 360.0f / 250.0f;
        arg0->f34->f48 = 0;
        if (!arg0->f24) {
            arg0->f34->f4C = -local_44;
        } else {
            arg0->f34->f4C = -local_44 + 180.0f;
        }
        arg0->f34->f50 = -0x3ccc0000;
        arg0->f34->f3C = (float)arg0->f00;
        if (arg0->f2C) {
            arg0->f34->f40 = (float)arg0->f02;
        } else {
            arg0->f34->f40 = (float)(arg0->f02 - 10);
        }
        arg0->f34->f44 = (float)arg0->f04;
        arg0->f20 = 1;
    }
}

/* @draft 0x00771B14 ff7 func_00771B14 */
void func_00771B14(S_005D2B8F_C *arg0, S_00660CBB_C *arg1)
{
    func_00660CBB(arg0, arg1);
}

/* @draft 0x00771B29 ff7 func_00771B29 */
void func_00771B29(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg1;
    local_8 = arg2;
    local_4i = arg3;
    func_0066C8B0(arg0, (int)&local_Cb, arg4);
}

/* @draft 0x00771B59 ff7 func_00771B59 */
void func_00771B59(S_0040AA70_m8 *arg0)
{
    *(Block64 *)D_00E65448 = *(Block64 *)D_00E64400;
    func_0067C291((int)D_00E65448, arg0);
}

/* @draft 0x00771B84 ff7 func_00771B84 */
void func_00771B84(int arg0, int arg1, int arg2, S_00771D00_10 *arg3, int arg4, int arg5, int arg6, S_00428FFC_mC *arg7)
{
    S_00771B84_m48 *local_48i;
    float local_44j;
    S_00771B84_m40 *local_40h;
    float local_3Cl;
    S_00771B84_m38 *local_38e;
    float local_34g;
    float local_30d;
    float local_2Ch;
    float local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    float local_14n;
    float local_10o;
    float local_Ck;
    float local_8i;
    float local_4i;

    func_0066C8B0(arg6, (int)arg3, (int)&local_20c);
    if (local_14n > 0.0) {
        func_0066C8B0(arg6, arg4, (int)&local_10o);
        if (local_4i > 0.0) {
            func_0066C8B0(arg6, arg5, (int)&local_30d);
            if (local_24b > 0.0 && func_0066DC3B(1, arg7)) {
                local_34g = 1.0f / local_14n;
                local_38e = (S_00771B84_m38 *)arg7->f70;
                local_38e->f00 = local_20c * local_34g;
                local_38e->f04 = local_1Cc * local_34g;
                local_38e->f08 = local_18a * local_34g;
                local_38e->f0C = *(int *)&local_34g;
                local_38e->f10 = arg0;
                local_3Cl = 1.0f / local_4i;
                local_40h = (S_00771B84_m40 *)((int)arg7->f70 + 32);
                local_40h->f00 = local_10o * local_3Cl;
                local_40h->f04 = local_Ck * local_3Cl;
                local_40h->f08 = local_8i * local_3Cl;
                local_40h->f0C = *(int *)&local_3Cl;
                local_40h->f10 = arg1;
                local_44j = 1.0f / local_24b;
                local_48i = (S_00771B84_m48 *)((int)arg7->f70 + 64);
                local_48i->f00 = local_30d * local_44j;
                local_48i->f04 = local_2Ch * local_44j;
                local_48i->f08 = local_28e * local_44j;
                local_48i->f0C = *(int *)&local_44j;
                local_48i->f10 = arg2;
            }
        }
    }
}

/* @draft 0x00771D00 ff7 func_00771D00 */
void func_00771D00(int arg0, S_00428FFC_mC *arg1, S_00771D00_10 *arg2)
{
    func_00771B84(arg2->f24, arg2->f28, arg2->f2C, arg2, (int)arg2 + 12, (int)arg2 + 24, arg0, arg1);
}

/* @draft 0x00771D3C ff7 func_00771D3C */
void func_00771D3C(int arg0, S_00428FFC_mC *arg1, S_00771D3C_10 *arg2, S_00771D3C_14 *arg3, S_00771D3C_18 *arg4, int arg5, int arg6, int arg7)
{
    float local_34k;
    float local_30;
    float local_2Cl;
    float local_28f;
    float local_24d;
    float local_20e;
    int local_1Ce[1];
    float local_18c;
    float local_14a;
    float local_10n;
    int local_Cj[1];
    int local_8h[1];
    u8 local_4i;

    local_Cj[0] = arg5 | ~0xffffff;
    local_4i = local_Cj[0];
    *(u8 *)local_Cj = *(u8 *)((char *)local_Cj + 2);
    *(u8 *)((char *)local_Cj + 2) = local_4i;
    local_8h[0] = arg6 | ~0xffffff;
    local_4i = local_8h[0];
    *(u8 *)local_8h = *(u8 *)((char *)local_8h + 2);
    *(u8 *)((char *)local_8h + 2) = local_4i;
    local_1Ce[0] = arg7 | ~0xffffff;
    local_4i = local_1Ce[0];
    *(u8 *)local_1Ce = *(u8 *)((char *)local_1Ce + 2);
    *(u8 *)((char *)local_1Ce + 2) = local_4i;
    local_34k = (float)arg2->f00;
    local_30 = (float)arg2->f02;
    local_2Cl = (float)arg2->f04;
    local_18c = (float)arg3->f00;
    local_14a = (float)arg3->f02;
    local_10n = (float)arg3->f04;
    local_28f = (float)arg4->f00;
    local_24d = (float)arg4->f02;
    local_20e = (float)arg4->f04;
    func_00771B84(local_Cj[0], local_8h[0], local_1Ce[0], (S_00771D00_10 *)(int)&local_34k, (int)&local_18c, (int)&local_28f, arg0, arg1);
}

/* @draft 0x00771E54 ff7 func_00771E54 */
void func_00771E54(int arg0, int arg1, int arg2, int arg3, S_00772045_10 *arg4, int arg5, int arg6, int arg7, int arg8, S_00428FFC_mC *arg9)
{
    S_00771E54_m60 *local_60i;
    float local_5Cm;
    S_00771E54_m58 *local_58j;
    float local_54g;
    S_00771E54_m50 *local_50h;
    float local_4Ck;
    S_00771E54_m48 *local_48e;
    float local_44f;
    float local_40g;
    float local_3Cg;
    float local_38d;
    float local_34e;
    float local_30b;
    float local_2Cf;
    float local_28c;
    float local_24p;
    float local_20a;
    float local_1Cd;
    float local_18n;
    float local_14o;
    float local_10o;
    float local_Ck;
    float local_8i;
    float local_4i;

    func_0066C8B0(arg8, (int)arg4, (int)&local_20a);
    if (local_14o > 0.0) {
        func_0066C8B0(arg8, arg5, (int)&local_10o);
        if (local_4i > 0.0) {
            func_0066C8B0(arg8, arg6, (int)&local_40g);
            if (local_34e > 0.0) {
                func_0066C8B0(arg8, arg7, (int)&local_30b);
                if (local_24p > 0.0 && func_0066DC3B(1, arg9)) {
                    local_44f = 1.0f / local_14o;
                    local_48e = (S_00771E54_m48 *)arg9->f70;
                    local_48e->f00 = local_20a * local_44f;
                    local_48e->f04 = local_1Cd * local_44f;
                    local_48e->f08 = local_18n * local_44f;
                    local_48e->f0C = *(int *)&local_44f;
                    local_48e->f10 = arg0;
                    local_4Ck = 1.0f / local_4i;
                    local_50h = (S_00771E54_m50 *)((int)arg9->f70 + 32);
                    local_50h->f00 = local_10o * local_4Ck;
                    local_50h->f04 = local_Ck * local_4Ck;
                    local_50h->f08 = local_8i * local_4Ck;
                    local_50h->f0C = *(int *)&local_4Ck;
                    local_50h->f10 = arg1;
                    local_54g = 1.0f / local_34e;
                    local_58j = (S_00771E54_m58 *)((int)arg9->f70 + 64);
                    local_58j->f00 = local_40g * local_54g;
                    local_58j->f04 = local_3Cg * local_54g;
                    local_58j->f08 = local_38d * local_54g;
                    local_58j->f0C = *(int *)&local_54g;
                    local_58j->f10 = arg2;
                    local_5Cm = 1.0f / local_24p;
                    local_60i = (S_00771E54_m60 *)((int)arg9->f70 + 96);
                    local_60i->f00 = local_30b * local_5Cm;
                    local_60i->f04 = local_2Cf * local_5Cm;
                    local_60i->f08 = local_28c * local_5Cm;
                    local_60i->f0C = *(int *)&local_5Cm;
                    local_60i->f10 = arg3;
                }
            }
        }
    }
}

/* @draft 0x00772045 ff7 func_00772045 */
void func_00772045(int arg0, S_00428FFC_mC *arg1, S_00772045_10 *arg2)
{
    func_00771E54(arg2->f30, arg2->f34, arg2->f38, arg2->f3C, arg2, (int)arg2 + 12, (int)arg2 + 24, (int)arg2 + 36, arg0, arg1);
}

/* @draft 0x0077208F ff7 func_0077208F */
void func_0077208F(int arg0, S_00428FFC_mC *arg1, S_0077208F_10 *arg2, S_0077208F_14 *arg3, S_0077208F_18 *arg4, S_0077208F_1C *arg5, int arg6, int arg7, int arg8, int arg9)
{
    float local_44i;
    float local_40k;
    float local_3Ck;
    float local_38h;
    float local_34f;
    float local_30g;
    int local_2Cg[1];
    float local_28e;
    float local_24b;
    float local_20c;
    int local_1Cc[1];
    int local_18a[1];
    int local_14n[1];
    u8 local_10o;
    float local_Ck;
    float local_8i;
    float local_4i;

    local_18a[0] = arg6 | ~0xffffff;
    local_10o = local_18a[0];
    *(u8 *)local_18a = *(u8 *)((char *)local_18a + 2);
    *(u8 *)((char *)local_18a + 2) = local_10o;
    local_14n[0] = arg7 | ~0xffffff;
    local_10o = local_14n[0];
    *(u8 *)local_14n = *(u8 *)((char *)local_14n + 2);
    *(u8 *)((char *)local_14n + 2) = local_10o;
    local_2Cg[0] = arg8 | ~0xffffff;
    local_10o = local_2Cg[0];
    *(u8 *)local_2Cg = *(u8 *)((char *)local_2Cg + 2);
    *(u8 *)((char *)local_2Cg + 2) = local_10o;
    local_1Cc[0] = arg9 | ~0xffffff;
    local_10o = local_1Cc[0];
    *(u8 *)local_1Cc = *(u8 *)((char *)local_1Cc + 2);
    *(u8 *)((char *)local_1Cc + 2) = local_10o;
    local_44i = (float)arg2->f00;
    local_40k = (float)arg2->f02;
    local_3Ck = (float)arg2->f04;
    local_28e = (float)arg3->f00;
    local_24b = (float)arg3->f02;
    local_20c = (float)arg3->f04;
    local_38h = (float)arg4->f00;
    local_34f = (float)arg4->f02;
    local_30g = (float)arg4->f04;
    local_Ck = (float)arg5->f00;
    local_8i = (float)arg5->f02;
    local_4i = (float)arg5->f04;
    func_00771E54(local_18a[0], local_14n[0], local_2Cg[0], local_1Cc[0], (S_00772045_10 *)(int)&local_44i, (int)&local_28e, (int)&local_38h, (int)&local_Ck, arg0, arg1);
}

/* @draft 0x007721FB ff7 func_007721FB */
void func_007721FB(S_007721FB_8 *arg0, int arg1, S_00428FFC_mC *arg2)
{
    S_007721FB_m64 *local_64i;
    float local_60j;
    S_007721FB_m5C *local_5Cm;
    float local_58;
    S_007721FB_m54 *local_54h;
    float local_50h;
    S_007721FB_m4C *local_4Ch;
    float local_48f;
    float local_44f;
    float local_40;
    float local_3Ch;
    float local_38d;
    float local_34b;
    float local_30b;
    float local_2Cf;
    float local_28p;
    float local_24p;
    float local_20a;
    float local_1Ca;
    float local_18n;
    float local_14o;
    float local_10l;
    float local_Ck;
    float local_8i;
    int local_4i;

    local_4i = -1;
    func_0066C8B0(arg1, (int)arg0, (int)&local_24p);
    if (local_18n > 0.0) {
        func_0066C8B0(arg1, (int)arg0 + 12, (int)&local_14o);
        if (local_8i > 0.0) {
            func_0066C8B0(arg1, (int)arg0 + 24, (int)&local_44f);
            if (local_38d > 0.0) {
                func_0066C8B0(arg1, (int)arg0 + 36, (int)&local_34b);
                if (local_28p > 0.0 && func_0066DC3B(1, arg2)) {
                    local_48f = 1.0f / local_18n;
                    local_4Ch = (S_007721FB_m4C *)arg2->f70;
                    local_4Ch->f00 = local_24p * local_48f;
                    local_4Ch->f04 = local_20a * local_48f;
                    local_4Ch->f08 = local_1Ca * local_48f;
                    local_4Ch->f0C = *(int *)&local_48f;
                    local_4Ch->f10 = local_4i;
                    local_4Ch->f18 = arg0->f30;
                    local_4Ch->f1C = arg0->f34;
                    local_50h = 1.0f / local_8i;
                    local_54h = (S_007721FB_m54 *)((int)arg2->f70 + 32);
                    local_54h->f00 = local_14o * local_50h;
                    local_54h->f04 = local_10l * local_50h;
                    local_54h->f08 = local_Ck * local_50h;
                    local_54h->f0C = *(int *)&local_50h;
                    local_54h->f10 = local_4i;
                    local_54h->f18 = arg0->f38;
                    local_54h->f1C = arg0->f3C;
                    local_58 = 1.0f / local_38d;
                    local_5Cm = (S_007721FB_m5C *)((int)arg2->f70 + 64);
                    local_5Cm->f00 = local_44f * local_58;
                    local_5Cm->f04 = local_40 * local_58;
                    local_5Cm->f08 = local_3Ch * local_58;
                    local_5Cm->f0C = *(int *)&local_58;
                    local_5Cm->f10 = local_4i;
                    local_5Cm->f18 = arg0->f40;
                    local_5Cm->f1C = arg0->f44;
                    local_60j = 1.0f / local_28p;
                    local_64i = (S_007721FB_m64 *)((int)arg2->f70 + 96);
                    local_64i->f00 = local_34b * local_60j;
                    local_64i->f04 = local_30b * local_60j;
                    local_64i->f08 = local_2Cf * local_60j;
                    local_64i->f0C = *(int *)&local_60j;
                    local_64i->f10 = local_4i;
                    local_64i->f18 = arg0->f48;
                    local_64i->f1C = arg0->f4C;
                }
            }
        }
    }
}

/* @draft 0x0077245C ff7 func_0077245C */
float func_0077245C(S_0077245C_8 *arg0, int arg1)
{
    float local_20h;
    float local_1Ci;
    float local_18d;
    int local_14c[2];
    float local_Ch;
    float local_8g;
    float local_4i;

    local_20h = (float)arg0->f00;
    local_1Ci = (float)arg0->f02;
    local_18d = (float)arg0->f04;
    func_0066C8B0(arg1, (int)&local_20h, (int)local_14c);
    if (local_8g > 0.0) {
        local_4i = 1.0f / local_8g;
        return local_Ch * local_4i;
    }
    return 0.999f;
}

/* @draft 0x007724D3 ff7 func_007724D3 */
void func_007724D3(int arg0, S_00428FFC_mC *arg1, S_007724D3_10 *arg2, S_007724D3_14 *arg3, S_007724D3_18 *arg4, S_007724D3_1C *arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11, int arg12, int arg13)
{
    float local_50i;
    float local_4Cm;
    float local_48g;
    float local_44h;
    float local_40i;
    float local_3Ci;
    float local_38f;
    float local_34;
    float local_30e;
    float local_2Ch;
    float local_28b;
    float local_24c;
    int local_20p;
    int local_1Cd;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_50i = (float)arg2->f00;
    local_4Cm = (float)arg2->f02;
    local_48g = (float)arg2->f04;
    local_44h = (float)arg3->f00;
    local_40i = (float)arg3->f02;
    local_3Ci = (float)arg3->f04;
    local_38f = (float)arg4->f00;
    local_34 = (float)arg4->f02;
    local_30e = (float)arg4->f04;
    local_2Ch = (float)arg5->f00;
    local_28b = (float)arg5->f02;
    local_24c = (float)arg5->f04;
    local_20p = arg6;
    local_1Cd = arg7;
    local_18a = arg8;
    local_14n = arg9;
    local_10o = arg10;
    local_Ck = arg11;
    local_8i = arg12;
    local_4i = arg13;
    func_007721FB((S_007721FB_8 *)(int)&local_50i, arg0, arg1);
}

/* @draft 0x007725E0 ff7 func_007725E0 */
void func_007725E0(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    func_00761A2E();
    func_00761CAD(arg0, arg1);
    func_00768507();
    func_0076B97E(0, 0, 0);
    func_00761C16();
}

/* @draft 0x00772612 ff7 func_00772612 */
void func_00772612(void)
{
    int local_70i;
    int local_6C;
    int local_68g;
    int local_64h;
    int local_60e[6];
    int local_48f[6];
    S_00765360_m208 *local_30d;
    int unused_2Cb;
    S_00765360_m208 *local_28e;
    int local_24b;
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    S_00772612_mC *local_Ck;
    int local_8i;
    s16 local_4i;

    local_1Cc = 0;
    local_18a = 400;
    local_14n = 488;
    local_10o = 0;
    local_8i = 0;
    while (!local_8i) {
        switch (D_00E2CD28) {
        case 0:
            if (!D_00DB20CC) {
                func_0076C525();
                D_00E2CD28 = 1;
            } else {
                D_00E2CD28 = 2;
            }
            local_8i = 0;
            D_00E654E4 = 0;
            break;
        case 1:
            local_8i = 1;
            func_0076C602();
            break;
        case 2:
            local_8i = 0;
            func_00773059();
            D_00E62C0C = 0;
            D_00E626D4 = 255;
            D_00E62BBC = -16;
            for (local_24b = 0; local_24b < 6; local_24b++) {
                if (D_00E62710 && !D_00E62740[local_24b].f92) {
                    continue;
                }
                D_00E62740[local_24b].f68 *= 2;
                D_00E62740[local_24b].f6C *= 2;
            }
            D_00E62C4C->f00 = 16;
            D_00E62C4C->f04 = 8;
            func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, 0, 0, 0, 0, 0, 0, 0);
            D_00E654D4 = 0;
            D_00E654D0 = D_00E654D4;
            D_00E62600 = 0;
            D_00E2CD28 = 3;
            D_00E654E4 = 0;
            break;
        case 3:
            local_8i = 1;
            if (D_00E626C8 > 0xbb8) {
                D_00E62BBC = 16;
                if (!D_00E654E4) {
                    D_00E62C4C->f00 = 193;
                    D_00E62C4C->f04 = 60;
                    D_00E62C4C->f08 = 0;
                    func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, 0, 0, 0, 0, 0, 0);
                    D_00E654E4 = 1;
                }
            }
            D_00E626EC = 0;
            func_00767A60();
            D_00E654D8 = (P_00E654D8 *)((int)D_00E62BE4 + D_00E62740[D_00E62C0C].f00 * 24);
            if (D_00E2CD34 == 1 && (D_00E62740[D_00E62C0C].f00 > 53 && D_00E62740[D_00E62C0C].f00 < 155)) {
                D_00E654D8->f17 = 1;
            }
            if (D_00E654D8->f17 & 1) {
                func_007663B6();
            }
            if (D_00E654D8->f17 & 2) {
                D_00E2CEF4 = D_00E654D8->f14;
                D_00E2CEF5 = D_00E654D8->f15;
                D_00E2CEF6 = D_00E654D8->f16;
                func_00770980((S_00770980_8 *)&D_00E2CEF0);
            }
            func_00769818();
            func_00766441();
            func_00772EAF();
            for (local_24b = 0; local_24b < 6; local_24b++) {
                if (D_00E62608[local_24b]) {
                    local_Ck = (S_00772612_mC *)(local_24b * 164 + (int)&D_00E62740[0].f00);
                    *(int *)&local_4i = local_Ck->f80;
                    local_20c = local_Ck->f72 >> 8;
                    local_28e = (S_00765360_m208 *)((int)D_00E62FD0 + local_Ck->f92 * 60);
                    local_30d = (S_00765360_m208 *)((int)D_00E62FD0 + local_Ck->f90 * 60);
                    local_28e->f32 = local_28e->f30;
                    local_28e->f30 = local_4i;
                    local_28e->f18 = local_20c;
                    local_30d->f32 = local_30d->f32;
                    local_30d->f30 = local_4i;
                    local_30d->f18 = local_20c;
                    func_00771992(local_28e);
                    func_00771992(local_30d);
                }
            }
            D_00E62BC0++;
            if (D_00E62BC0 == 60) {
                D_00E626E0 = -1;
                for (local_24b = 0; local_24b < 6; local_24b++) {
                    if (D_00E62740[local_24b].fA0) {
                        D_00E62740[local_24b].f48 = 60;
                    } else {
                        D_00E62740[local_24b].f48 = 10;
                    }
                }
            }
            D_00E626E8 = D_00E62C08;
            if (D_00E62C08 & 0x800 && D_00E62620) {
                D_00E62BBC = 16;
                D_00E62C4C->f00 = 193;
                D_00E62C4C->f04 = 60;
                D_00E62C4C->f08 = 0;
                func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, 0, 0, 0, 0, 0, 0);
            }
            func_007642F9();
            if (D_00E626E8 != D_00E62C08 && (D_00E62710 && D_00E62C08 & 0x100)) {
                D_00E62740[0].f60 = !D_00E62740[0].f60;
            }
            if (D_00E654DC) {
                if (D_00E62C08 & 8) {
                    D_00E654DC = !D_00E654DC;
                    D_00E654E0++;
                }
            } else if (D_00E62C08 & 2) {
                D_00E654DC = !D_00E654DC;
                D_00E654E0++;
            }
            if (D_00E62710 && D_00E654E0 > 10) {
                D_00E62740[0].f68 += D_00E62740[0].f6C / 150;
                if (D_00E62740[0].f68 > D_00E62740[0].f6C) {
                    D_00E62740[0].f68 = D_00E62740[0].f6C;
                }
                D_00E654E0 = 0;
            }
            if (D_00E626D4 > 255 && D_00E62BBC > 0) {
                D_00E62BBC = 0;
                D_00E2CD28 = 4;
            }
            if (D_00E2CD28 == 3) {
                D_00E62740[0].f94--;
                D_00E62600++;
                func_00764460();
                func_0076F61A();
            }
            func_0077147A();
            break;
        case 4:
            local_68g = 0;
            local_6C = 0;
            local_8i = 0;
            for (local_24b = 0; local_24b < 6; local_24b++) {
                if (D_00E62740[local_24b].f70 > local_68g) {
                    local_68g = D_00E62740[local_24b].f70;
                }
            }
            local_68g++;
            for (local_24b = 0; local_24b < 6; local_24b++) {
                if (!D_00E62740[local_24b].f70) {
                    local_48f[local_6C] = local_24b;
                    local_60e[local_6C] = D_00E62740[local_24b].f00;
                    local_6C++;
                }
            }
            for (local_24b = 0; local_24b < local_6C; local_24b++) {
                for (local_70i = 0; local_70i < local_6C - 1; local_70i++) {
                    if (local_60e[local_70i] < local_60e[local_24b]) {
                        local_64h = local_60e[local_70i];
                        local_60e[local_70i] = local_60e[local_24b];
                        local_60e[local_24b] = local_64h;
                        local_64h = local_48f[local_70i];
                        local_48f[local_70i] = local_48f[local_24b];
                        local_48f[local_24b] = local_64h;
                    }
                }
            }
            for (local_24b = 0; local_24b < local_6C; local_24b++) {
                D_00E62740[local_48f[local_24b]].f70 = local_68g;
                local_68g++;
            }
            D_00E62C4C->f00 = 228;
            D_00E62C4C->f04 = 64;
            func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, 0, 0, 0, 0, 0, 0, 0);
            if (!D_00DB20CC) {
                func_0076EBEC();
                D_00E2CD28 = 5;
            } else {
                D_00E2CD28 = 6;
            }
            break;
        case 5:
            func_0076EE0D();
            local_8i = 1;
            break;
        case 6:
            D_00DB20DD = D_00E62740[0].f70 - 1;
            D_00E2D0B8 = 1;
            local_8i = 1;
        }
    }
}

/* @draft 0x00772EAF ff7 func_00772EAF */
void func_00772EAF(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = D_00E62714->f00;
    local_Cb = (D_00E6270C + local_4i) % local_4i;
    local_8 = (D_00E625D0 + local_4i) % local_4i;
    if (local_Cb > local_8) {
        func_00772F19(0, local_8);
        func_00772F19(local_Cb, local_4i);
    } else {
        func_00772F19(local_Cb, local_8);
    }
}

/* @draft 0x00772F19 ff7 func_00772F19 */
void func_00772F19(int arg0, int arg1)
{
    int local_1Ck;
    S_00772F19_m18 *local_18g;
    S_00772F19_m14 *local_14e;
    int unused_10l[2];
    int local_8g;
    int local_4i;

    for (local_8g = arg0; local_8g < arg1; local_8g++) {
        local_1Ck = D_00E62BE4[local_8g].f11;
        if (local_1Ck) {
            local_14e = (S_00772F19_m14 *)((int)D_00E62714->f40 + (local_1Ck - 1) * 16);
            local_4i = local_14e->f0F;
            local_18g = (S_00772F19_m18 *)((int)D_00E62FD0 + local_4i * 60);
            local_18g->f00 = local_14e->f00;
            local_18g->f02 = local_14e->f02;
            local_18g->f04 = local_14e->f04;
            local_18g->f09 = local_14e->f0C;
            local_18g->f0A = local_14e->f0D;
            local_18g->f0B = local_14e->f0E;
            local_18g->f18 = local_14e->f0A;
            func_00771992((S_00765360_m208 *)local_18g);
            local_14e->f0A += local_14e->f08;
            if (local_14e->f0A >= local_18g->f14) {
                if (local_14e->f06 & 2) {
                    local_14e->f0A = 0;
                } else {
                    local_14e->f0A = local_18g->f14;
                }
            }
            if (local_14e->f0A < 0) {
                local_14e->f0A = 0;
            }
        }
    }
}

/* @draft 0x00773059 ff7 func_00773059 */
void func_00773059(void)
{
    S_00773059_m10 *local_10i;
    S_00773059_mC *local_Cd;
    int local_8e;
    S_00773059_m4 *local_4i;

    for (local_8e = 0; local_8e < 6; local_8e++) {
        local_4i = (S_00773059_m4 *)(local_8e * 164 + (int)&D_00E62740[0].f00);
        local_Cd = (S_00773059_mC *)((int)D_00E62FD0 + local_4i->f92 * 60);
        local_10i = (S_00773059_m10 *)((int)D_00E62FD0 + local_4i->f90 * 60);
        local_Cd->f09 = 192;
        local_10i->f09 = 192;
        local_Cd->f0A = 0;
        local_10i->f0A = 0;
        local_Cd->f0B = 128;
        local_10i->f0B = 128;
    }
}

#include "game.h"

/* WHAT IT DOES: Works out the two planes that bound the view on the left and on the right.
 * HOW: Takes the four corners of the screen, 160 by 120 at depth 256, a quarter of each, and gets a
 *      normal from the two left corners and one from the two right corners. Each plane's constant
 *      makes a corner of its own side give 0. The value of a corner of the other side is kept as the
 *      sign for inside, and the length of each normal is kept too.
 * Entry: none.
 * Exit: nothing; the globals D_00C4E9D8 to D_00C4EA0C are set. */
/* @implements 0x005EE9C0 ff7 func_005EE9C0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005EE9C0(void)
{
    int local_80i;
    int local_7Cl;
    int local_78i;
    int local_74j;
    int local_70;
    int local_6Cj;
    int local_68h;
    int local_64h;
    int local_60e;
    int local_5Ch;
    int local_58f;
    int local_54f;
    int local_50c;
    int local_4Cf;
    int local_48d;
    int local_44d;
    int local_40b;
    int local_3Ce;
    int local_38b;
    int unused_34l;
    int local_30p;
    int local_2Cc;
    int local_28a;
    int unused_24k;
    int local_20n;
    int local_1Ca;
    int local_18o;
    int unused_14i;
    int local_10l;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_60e = -160;
    local_5Ch = 120;
    local_58f = 256;
    memset((char *)(int)&local_54f, 0, 4);
    local_80i = 160;
    local_7Cl = 120;
    local_78i = 256;
    memset((char *)(int)&local_74j, 0, 4);
    local_50c = -160;
    local_4Cf = -120;
    local_48d = 256;
    memset((char *)(int)&local_44d, 0, 4);
    local_70 = 160;
    local_6Cj = -120;
    local_68h = 256;
    memset((char *)(int)&local_64h, 0, 4);
    local_20n = local_50c >> 2;
    local_1Ca = local_4Cf >> 2;
    local_18o = local_48d >> 2;
    local_10l = local_60e >> 2;
    local_Ck = local_5Ch >> 2;
    local_8i = local_58f >> 2;
    local_40b = local_70 >> 2;
    local_3Ce = local_6Cj >> 2;
    local_38b = local_68h >> 2;
    local_30p = local_80i >> 2;
    local_2Cc = local_7Cl >> 2;
    local_28a = local_78i >> 2;
    func_006635F2((P_00A21A58 *)(int)&local_20n, (P_00A21A58 *)(int)&local_10l, (S_00660C64_8 *)&D_00C4E9E0);
    func_006635F2((P_00A21A58 *)(int)&local_40b, (P_00A21A58 *)(int)&local_30p, (S_00660C64_8 *)&D_00C4E9F0);
    D_00C4E9D8 = -(D_00C4E9E0 * (local_50c >> 2)) - D_00C4E9E4 * (local_4Cf >> 2) - D_00C4E9E8 * (local_48d >> 2);
    D_00C4E9DC = -(D_00C4E9F0 * (local_70 >> 2)) - D_00C4E9F4 * (local_6Cj >> 2) - D_00C4E9F8 * (local_68h >> 2);
    D_00C4EA00 = D_00C4E9E0 * (local_70 >> 2) + D_00C4E9E4 * (local_6Cj >> 2) + D_00C4E9E8 * (local_68h >> 2) + D_00C4E9D8;
    D_00C4EA04 = D_00C4E9F0 * (local_50c >> 2) + D_00C4E9F4 * (local_4Cf >> 2) + D_00C4E9F8 * (local_48d >> 2) + D_00C4E9DC;
    D_00C4EA08 = func_006631F6(D_00C4E9E0 * D_00C4E9E0 + D_00C4E9E4 * D_00C4E9E4 + D_00C4E9E8 * D_00C4E9E8);
    D_00C4EA0C = func_006631F6(D_00C4E9F0 * D_00C4E9F0 + D_00C4E9F4 * D_00C4E9F4 + D_00C4E9F8 * D_00C4E9F8);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether a point with 32-bit coordinates lies between the two side planes.
 * HOW: Puts the point into both plane equations and compares the signs with the inside signs.
 * Entry: the point.
 * Exit: 1 when it is strictly inside both planes, else 0. */
/* @implements 0x005EEC25 ff7 func_005EEC25 */
int func_005EEC25(S_005EEC25_8 *arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_8e = 0;
    local_Cd = local_8e;
    local_10i = D_00C4E9E0 * (arg0->f00 >> 2) + D_00C4E9E4 * (arg0->f04 >> 2) + D_00C4E9E8 * (arg0->f08 >> 2) + D_00C4E9D8;
    local_4i = D_00C4E9F0 * (arg0->f00 >> 2) + D_00C4E9F4 * (arg0->f04 >> 2) + D_00C4E9F8 * (arg0->f08 >> 2) + D_00C4E9DC;
    if (local_10i > 0 && D_00C4EA00 > 0) {
        local_8e = 1;
    }
    if (local_10i < 0 && D_00C4EA00 < 0) {
        local_8e = 1;
    }
    if (local_4i > 0 && D_00C4EA04 > 0) {
        local_Cd = 1;
    }
    if (local_4i < 0 && D_00C4EA04 < 0) {
        local_Cd = 1;
    }
    return local_8e & local_Cd;
}

/* WHAT IT DOES: Tells whether a point with 16-bit coordinates lies between the two side planes.
 * HOW: The same test as func_005EEC25, on the other kind of point.
 * Entry: the point.
 * Exit: 1 when it is strictly inside both planes, else 0. */
/* @implements 0x005EED1E ff7 func_005EED1E */
int func_005EED1E(S_005EED1E_8 *arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_8e = 0;
    local_Cd = local_8e;
    local_10i = D_00C4E9E0 * (arg0->f00 >> 2) + D_00C4E9E4 * (arg0->f02 >> 2) + D_00C4E9E8 * (arg0->f04 >> 2) + D_00C4E9D8;
    local_4i = D_00C4E9F0 * (arg0->f00 >> 2) + D_00C4E9F4 * (arg0->f02 >> 2) + D_00C4E9F8 * (arg0->f04 >> 2) + D_00C4E9DC;
    if (local_10i > 0 && D_00C4EA00 > 0) {
        local_8e = 1;
    }
    if (local_10i < 0 && D_00C4EA00 < 0) {
        local_8e = 1;
    }
    if (local_4i > 0 && D_00C4EA04 > 0) {
        local_Cd = 1;
    }
    if (local_4i < 0 && D_00C4EA04 < 0) {
        local_Cd = 1;
    }
    return local_8e & local_Cd;
}

/* WHAT IT DOES: Gives the value of a point in the equation of the left plane.
 * HOW: A quarter of each coordinate times the plane's normal, plus its constant.
 * Entry: x, y and z.
 * Exit: the value; 0 means on the plane. */
/* @implements 0x005EEE1D ff7 func_005EEE1D */
int func_005EEE1D(int arg0, int arg1, int arg2)
{
    return D_00C4E9E0 * (arg0 >> 2) + D_00C4E9E4 * (arg1 >> 2) + D_00C4E9E8 * (arg2 >> 2) + D_00C4E9D8;
}

/* WHAT IT DOES: Gives the value of a point in the equation of the right plane.
 * HOW: A quarter of each coordinate times the plane's normal, plus its constant.
 * Entry: x, y and z.
 * Exit: the value; 0 means on the plane. */
/* @implements 0x005EEE5A ff7 func_005EEE5A */
int func_005EEE5A(int arg0, int arg1, int arg2)
{
    return D_00C4E9F0 * (arg0 >> 2) + D_00C4E9F4 * (arg1 >> 2) + D_00C4E9F8 * (arg2 >> 2) + D_00C4E9DC;
}

/* WHAT IT DOES: Tells whether a point lies between the two side planes, with a margin.
 * HOW: For each plane the point passes when it is inside or on it. If not, it passes when its value,
 *      divided by the length of the plane's normal, is below the margin.
 * Entry: the point, and the margin.
 * Exit: 1 when both planes pass, else 0. */
/* @implements 0x005EEE97 ff7 func_005EEE97 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_005EEE97(S_005EEE97_8 *arg0, s16 arg1)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_14i = 0;
    local_Cf = 0;
    local_10d = D_00C4E9E0 * (arg0->f00 >> 2) + D_00C4E9E4 * (arg0->f04 >> 2) + D_00C4E9E8 * (arg0->f08 >> 2) + D_00C4E9D8;
    if (D_00C4EA00 > 0 && local_10d >= 0) {
        local_14i = 1;
    }
    if (D_00C4EA00 < 0 && local_10d <= 0) {
        local_14i = 1;
    }
    if (!local_14i) {
        local_4i = abs(local_10d) / D_00C4EA08;
        if (local_4i < arg1) {
            local_14i = 1;
        }
    }
    local_8f = D_00C4E9F0 * (arg0->f00 >> 2) + D_00C4E9F4 * (arg0->f04 >> 2) + D_00C4E9F8 * (arg0->f08 >> 2) + D_00C4E9DC;
    if (D_00C4EA04 > 0 && local_8f >= 0) {
        local_Cf = 1;
    }
    if (D_00C4EA04 < 0 && local_8f <= 0) {
        local_Cf = 1;
    }
    if (!local_Cf) {
        local_4i = abs(local_8f) / D_00C4EA0C;
        if (local_4i < arg1) {
            local_Cf = 1;
        }
    }
    return local_14i & local_Cf;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether a point lies on the inner side of the left plane, with a margin.
 * HOW: It passes when it is inside or on the plane, or when its value, divided by the length of the
 *      plane's normal, is below the margin.
 * Entry: x, y and z of the point, and the margin.
 * Exit: 1 when it passes, else 0. */
/* @implements 0x005EEFE1 ff7 func_005EEFE1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_005EEFE1(int arg0, int arg1, int arg2, s16 arg3)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    local_4i = D_00C4E9E0 * (arg0 >> 2) + D_00C4E9E4 * (arg1 >> 2) + D_00C4E9E8 * (arg2 >> 2) + D_00C4E9D8;
    if (D_00C4EA00 > 0 && local_4i >= 0) {
        local_Cb = 1;
    }
    if (D_00C4EA00 < 0 && local_4i <= 0) {
        local_Cb = 1;
    }
    if (!local_Cb) {
        local_8 = abs(local_4i) / D_00C4EA08;
        if (local_8 < arg3) {
            local_Cb = 1;
        }
    }
    return local_Cb;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether a point lies on the inner side of the right plane, with a margin.
 * HOW: It passes when it is inside or on the plane, or when its value, divided by the length of the
 *      plane's normal, is below the margin.
 * Entry: x, y and z of the point, and the margin.
 * Exit: 1 when it passes, else 0. */
/* @implements 0x005EF084 ff7 func_005EF084 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_005EF084(int arg0, int arg1, int arg2, s16 arg3)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    local_4i = D_00C4E9F0 * (arg0 >> 2) + D_00C4E9F4 * (arg1 >> 2) + D_00C4E9F8 * (arg2 >> 2) + D_00C4E9DC;
    if (D_00C4EA04 > 0 && local_4i >= 0) {
        local_Cb = 1;
    }
    if (D_00C4EA04 < 0 && local_4i <= 0) {
        local_Cb = 1;
    }
    if (!local_Cb) {
        local_8 = abs(local_4i) / D_00C4EA0C;
        if (local_8 < arg3) {
            local_Cb = 1;
        }
    }
    return local_Cb;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

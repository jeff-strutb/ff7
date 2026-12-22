#include "game.h"

/* @draft 0x005FAAE0 ff7 func_005FAAE0 */
void func_005FAAE0(void)
{
    D_00CB0980 = 0;
    D_00CB0984 = 0;
    D_00CB0988 = 0;
    D_00CB098C = 0;
    D_00CB0994 = 0;
    D_00CB0998 = 0;
    D_00CB099C = 0;
    D_00CB09A0 = 0;
    D_00CB09A4 = 0;
    D_00CB09A8 = 0;
    D_00CB09AC = 0;
    D_00CB09B0 = 0;
    D_00CB09B4 = 0;
    D_00CB09B8 = 0;
}

/* @draft 0x005FAB71 ff7 func_005FAB71 */
void func_005FAB71(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 14; local_4i++) {
        local_8a = func_005FABBF(local_4i);
        func_0041A75F(0, local_8a, D_008FB480[local_4i].f00);
    }
}

/* @draft 0x005FABBF ff7 func_005FABBF */
int func_005FABBF(int arg0)
{
    switch (arg0) {
    case 0:
        return 0x8000;
        break;
    case 1:
        return 0x4000;
        break;
    case 2:
        return 0x2000;
        break;
    case 3:
        return 0x1000;
        break;
    case 4:
        return 0x800;
        break;
    case 5:
        return 256;
        break;
    case 6:
        return 128;
        break;
    case 7:
        return 64;
        break;
    case 8:
        return 32;
        break;
    case 9:
        return 16;
        break;
    case 10:
        return 8;
        break;
    case 11:
        return 2;
        break;
    case 12:
        return 4;
        break;
    case 13:
        return 1;
        break;
    default:
        return 200;
    }
}

/* @draft 0x005FAC7C ff7 func_005FAC7C */
int func_005FAC7C(void)
{
    return D_00CB0998;
}

/* @draft 0x005FAC86 ff7 func_005FAC86 */
int func_005FAC86(void)
{
    return D_00CB0998;
}

/* @draft 0x005FAC90 ff7 func_005FAC90 */
int func_005FAC90(void)
{
    return D_00CB0994;
}

/* @draft 0x005FAC9A ff7 func_005FAC9A */
int func_005FAC9A(void)
{
    return D_00CB099C;
}

/* @draft 0x005FACA4 ff7 func_005FACA4 */
int func_005FACA4(void)
{
    return D_00CB09A0;
}

/* @draft 0x005FACAE ff7 func_005FACAE */
void func_005FACAE(void)
{
    func_005FAD26(38);
}

/* @draft 0x005FACBD ff7 func_005FACBD */
void func_005FACBD(void)
{
    func_005FAD26(40);
}

/* @draft 0x005FACCC ff7 func_005FACCC */
void func_005FACCC(void)
{
    func_005FAD26(37);
}

/* @draft 0x005FACDB ff7 func_005FACDB */
void func_005FACDB(void)
{
    func_005FAD26(39);
}

/* @draft 0x005FACEA ff7 func_005FACEA */
int func_005FACEA(void)
{
    return D_00CB09B8;
}

/* @draft 0x005FACF4 ff7 func_005FACF4 */
int func_005FACF4(void)
{
    return D_00CB09B4;
}

/* @draft 0x005FACFE ff7 func_005FACFE */
int func_005FACFE(void)
{
    return D_00CB09A8;
}

/* @draft 0x005FAD08 ff7 func_005FAD08 */
int func_005FAD08(void)
{
    return D_00CB09A4;
}

/* @draft 0x005FAD12 ff7 func_005FAD12 */
int func_005FAD12(void)
{
    return D_00CB09B0;
}

/* @draft 0x005FAD1C ff7 func_005FAD1C */
int func_005FAD1C(void)
{
    return D_00CB09AC;
}

/* @draft 0x005FAD26 ff7 func_005FAD26 */
int func_005FAD26(int arg0)
{
    if (func_0041AAD7(arg0)) {
        return 1;
    }
    return 0;
}

/* @draft 0x005FAD44 ff7 func_005FAD44 */
void func_005FAD44(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0041A18E(local_4i);
    if (func_005FAD26(0x1000)) {
        D_00CB0984 = 1;
    }
    if (func_005FAD26(0x4000)) {
        D_00CB0988 = 1;
    }
    if (func_005FAD26(0x8000)) {
        D_00CB0980 = 1;
    }
    if (func_005FAD26(0x2000)) {
        D_00CB098C = 1;
    }
    if (func_005FAF2B(128)) {
        D_00CB0994 = 1;
    }
    if (func_005FAF2B(32)) {
        D_00CB0998 = 1;
    }
    if (func_005FAF2B(16)) {
        D_00CB099C = 1;
    }
    if (func_005FAF2B(256)) {
        D_00CB09B8 = 1;
    }
    if (func_005FAD26(8)) {
        D_00CB09A4 = 1;
    }
    if (func_005FAF2B(2)) {
        D_00CB09A8 = 1;
    }
    if (func_005FAD26(4)) {
        D_00CB09AC = 1;
    }
    if (func_005FAF2B(1)) {
        D_00CB09B0 = 1;
    }
    if (func_005FAD26(64)) {
        D_00CB09A0 = 1;
    }
    if (func_005FAF2B(0x800)) {
        D_00CB09B4 = 1;
    }
    if (D_00CB0958) {
        if (func_0041B128(223)) {
            D_00CB0998 = 1;
        }
        if (func_0041B128(224)) {
            D_00CB09A0 = 1;
        }
        if (D_00C53C84 == 1 || D_00C53C84 == 2) {
            if (D_00CB097C) {
                func_005FB10A();
            } else {
                func_005FB17A();
            }
        }
    }
}

/* @draft 0x005FAF2B ff7 func_005FAF2B */
int func_005FAF2B(int arg0)
{
    if (func_0041AAE4(arg0)) {
        return 1;
    }
    return 0;
}

/* @draft 0x005FAF49 ff7 func_005FAF49 */
void func_005FAF49(S_005FAF49_8 *arg0)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    arg0->f00 = local_4i->f840;
    arg0->f04 = local_4i->f844;
}

/* @draft 0x005FAF76 ff7 func_005FAF76 */
void func_005FAF76(int arg0, int arg1)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_4i->f840 = arg0;
    local_4i->f844 = arg1;
}

/* @draft 0x005FAF9E ff7 func_005FAF9E */
void func_005FAF9E(int arg0, int arg1)
{
    D_00CB0974 = D_00CB0964;
    D_00CB0978 = D_00CB0968;
    func_005FAF76(arg0, arg1);
    D_00CB0964 = arg0;
    D_00CB0968 = arg1;
}

/* @draft 0x005FAFDB ff7 func_005FAFDB */
void func_005FAFDB(S_005FAF49_8 *arg0)
{
    int unused_8l[2];

    func_005FAF49(arg0);
    if (arg0->f00 < 0) {
        arg0->f00 = 0;
    }
    if (arg0->f00 > 496) {
        arg0->f00 = 496;
    }
    if (arg0->f04 < -256) {
        arg0->f04 = -256;
    }
    if (arg0->f04 > 240) {
        arg0->f04 = 240;
    }
}

/* @draft 0x005FB042 ff7 func_005FB042 */
void func_005FB042(void)
{
    D_00CB0958 = 0;
    D_00CB095C = 0;
    D_00CB0960 = 0;
    D_00CB0964 = 0;
    D_00CB0968 = 0;
    D_00CB096C = 0;
    D_00CB0970 = 0;
    D_00CB0974 = 0;
    D_00CB0978 = 0;
    D_00CB097C = 1;
}

/* @draft 0x005FB0AB ff7 func_005FB0AB */
void func_005FB0AB(void)
{
    D_00CB095C = 0;
    D_00CB0960 = 0;
    D_00CB0964 = 0;
    D_00CB0968 = 0;
    D_00CB096C = 0;
    D_00CB0970 = 0;
    D_00CB0974 = 0;
    D_00CB0978 = 0;
    D_00CB097C = 1;
}

/* @draft 0x005FB10A ff7 func_005FB10A */
void func_005FB10A(void)
{
    int local_8a;
    int local_4i;

    func_005FAF76(128, 128);
    func_005FAF49((S_005FAF49_8 *)(int)&local_8a);
    D_00CB095C = local_8a;
    D_00CB0960 = local_4i;
    D_00CB097C = 0;
    D_00CB0974 = D_00CB095C;
    D_00CB0964 = D_00CB0974;
    D_00CB0978 = D_00CB0960;
    D_00CB0968 = D_00CB0978;
}

/* @draft 0x005FB17A ff7 func_005FB17A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005FB17A(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    D_00CB096C = 1;
    D_00CB0970 = 1;
    func_005FAFDB((S_005FAF49_8 *)(int)&local_Cb);
    if (local_Cb != D_00CB0964) {
        D_00CB096C = abs(local_Cb - D_00CB0964) / 2;
        if (D_00CB096C > 0) {
            if (local_Cb < D_00CB0964) {
                D_00CB0980 = 1;
            } else {
                D_00CB098C = 1;
            }
        }
        local_4i = 1;
    }
    if (local_8 != D_00CB0968) {
        D_00CB0970 = abs(local_8 - D_00CB0968) / 2;
        if (D_00CB0970 > 0) {
            if (local_8 < D_00CB0968) {
                D_00CB0984 = 1;
            } else {
                D_00CB0988 = 1;
            }
        }
        local_4i = 1;
    }
    if (local_4i) {
        func_005FAF76(128, 128);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

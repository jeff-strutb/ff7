#include "game.h"

/* @draft 0x0041A120 ff7 func_0041A120 */
void func_0041A120(S_0040AA70_m8 *arg0)
{
    D_00999C90 ^= D_00999C90;
    D_00999C84 ^= D_00999C84;
    D_00999C80 = arg0;
    func_0041EE10(D_00999C80);
    func_0041A798();
    D_00999DC8 = timeGetTime();
    D_00999DD0 = D_00999DC8;
    D_00999DE0 = 0;
}

/* @draft 0x0041A184 ff7 func_0041A184 */
void func_0041A184(void)
{
    func_0041EE7E();
}

/* @draft 0x0041A18E ff7 func_0041A18E */
void func_0041A18E(S_0040AA70_m8 *arg0)
{
    int local_8a;
    int local_4i;

    D_00999C8C = func_0041F0A9();
    D_00999C7C = func_0041F4CE();
    D_00999DCC = func_0041F748();
    if (arg0) {
        D_00999C80 = arg0;
    } else if (!D_00999C80) {
        return;
    }
    if (D_00999C8C) {
        D_00999C80->f840 += D_00999C8C->f00;
        if (D_00999C80->f840 < 0) {
            D_00999C80->f840 = 0;
        }
        if (D_00999C80->f840 >= (int)D_00999C80->f954) {
            D_00999C80->f840 = (int)D_00999C80->f954 - 1;
        }
        D_00999C80->f844 += D_00999C8C->f04;
        if (D_00999C80->f844 < 0) {
            D_00999C80->f844 = 0;
        }
        if (D_00999C80->f844 >= (int)D_00999C80->f958) {
            D_00999C80->f844 = (int)D_00999C80->f958 - 1;
        }
        D_00999C70 = D_00999C80->f840;
        D_00999C74 = D_00999C80->f844;
    }
    D_00999DD8 = D_00999C84;
    D_00999C84 ^= D_00999C84;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        for (local_8a = 0; local_8a < 25; local_8a++) {
            if ((u32)*(int *)((char *)D_00999C94 + local_4i * 100 + local_8a * 4 + 4) < 222) {
                if (D_00999C7C && D_00999C7C[*(int *)((char *)D_00999C94 + local_4i * 100 + local_8a * 4 + 4)] & 0x80) {
                    D_00999C84 |= 1 << local_8a;
                }
            } else {
                if (D_00999C8C) {
                    switch (*(int *)((char *)D_00999C94 + local_4i * 100 + local_8a * 4 + 4)) {
                    case 223:
                        if (D_00999C8C->f0C & 0x80) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 224:
                        if (D_00999C8C->f0D & 0x80) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 225:
                        if (D_00999C8C->f0E & 0x80) {
                            D_00999C84 |= 1 << local_8a;
                        }
                    }
                }
                if (D_00999DCC) {
                    switch (*(int *)((char *)D_00999C94 + local_4i * 100 + local_8a * 4 + 4)) {
                    case 227:
                        if (D_00999DCC->f08) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 228:
                        if (D_00999DCC->f0C) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 229:
                        if (D_00999DCC->f10) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 230:
                        if (D_00999DCC->f14) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 235:
                        if (D_00999DCC->f18) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 236:
                        if (D_00999DCC->f1C) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 237:
                        if (D_00999DCC->f20) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 238:
                        if (D_00999DCC->f24) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 239:
                        if (D_00999DCC->f28) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 240:
                        if (D_00999DCC->f2C) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 241:
                        if (D_00999DCC->f30) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 242:
                        if (D_00999DCC->f34) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 243:
                        if (D_00999DCC->f38) {
                            D_00999C84 |= 1 << local_8a;
                        }
                        break;
                    case 244:
                        if (D_00999DCC->f3C) {
                            D_00999C84 |= 1 << local_8a;
                        }
                    }
                }
            }
        }
    }
    D_00999C90 = (D_00999C84 & D_00999DD8 ^ ~0x0) & D_00999C84;
    if (D_00999C94[0].f00) {
        D_00999DC8 = timeGetTime();
        D_00999DE0 += D_00999DC8 - D_00999DD0;
        D_00999DD0 = D_00999DC8;
        func_0041B078();
    }
}

/* @draft 0x0041A75F ff7 func_0041A75F */
void func_0041A75F(int arg0, u32 arg1, int arg2)
{
    int local_4i;

    local_4i = 1;
    while (arg1 >> local_4i) {
        local_4i++;
    }
    *(int *)((char *)D_00999C94 + arg0 * 100 + local_4i * 4) = arg2;
}

/* @draft 0x0041A798 ff7 func_0041A798 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0041A798(void)
{
    memset((char *)&D_00999C94[0].f04, 0, 300);
    func_0041A8DD();
    func_0041A9CF();
    func_0041A75F(0, 0x10000, 1);
    func_0041A75F(1, 0x10000, 236);
    func_0041A75F(0, 0x200000, 28);
    func_0041A75F(0, 0x20000, 200);
    func_0041A75F(0, 0x40000, 208);
    func_0041A75F(0, 0x80000, 203);
    func_0041A75F(0, 0x100000, 205);
    func_0041A75F(1, 0x20000, 227);
    func_0041A75F(1, 0x40000, 228);
    func_0041A75F(1, 0x80000, 229);
    func_0041A75F(1, 0x100000, 230);
    func_0041A75F(0, 0x400000, 223);
    func_0041A75F(1, 0x400000, 224);
    func_0041A75F(0, (int)D_00800000, 235);
    func_0041A75F(0, 0x1000000, 237);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0041A8DD ff7 func_0041A8DD */
void func_0041A8DD(void)
{
    func_0041A75F(0, 32, 156);
    func_0041A75F(0, 64, 82);
    func_0041A75F(0, 16, 78);
    func_0041A75F(0, 256, 74);
    func_0041A75F(0, 128, 83);
    func_0041A75F(0, 0x1000, 72);
    func_0041A75F(0, 0x2000, 77);
    func_0041A75F(0, 0x4000, 80);
    func_0041A75F(0, 0x8000, 75);
    func_0041A75F(0, 1, 71);
    func_0041A75F(0, 4, 73);
    func_0041A75F(0, 2, 79);
    func_0041A75F(0, 8, 81);
    func_0041A75F(0, 256, 74);
    func_0041A75F(0, 0x800, 76);
}

/* @draft 0x0041A9CF ff7 func_0041A9CF */
void func_0041A9CF(void)
{
    func_0041A75F(1, 1, 241);
    func_0041A75F(1, 2, 242);
    func_0041A75F(1, 4, 239);
    func_0041A75F(1, 8, 240);
    func_0041A75F(1, 16, 238);
    func_0041A75F(1, 32, 237);
    func_0041A75F(1, 64, 236);
    func_0041A75F(1, 128, 235);
    func_0041A75F(1, 256, 243);
    func_0041A75F(1, 0x800, 244);
    func_0041A75F(1, 0x1000, 227);
    func_0041A75F(1, 0x2000, 230);
    func_0041A75F(1, 0x4000, 228);
    func_0041A75F(1, 0x8000, 229);
}

/* @draft 0x0041AAD7 ff7 func_0041AAD7 */
int func_0041AAD7(int arg0)
{
    return D_00999C84 & arg0;
}

/* @draft 0x0041AAE4 ff7 func_0041AAE4 */
int func_0041AAE4(int arg0)
{
    return D_00999C90 & arg0;
}

/* @draft 0x0041AAF1 ff7 func_0041AAF1 */
int func_0041AAF1(void)
{
    P_00999DCC *local_Cb;
    S_0070E8D0_m14 *local_8;
    int local_4i;

    for (local_4i = 0; local_4i < func_0041F6D6(); local_4i++) {
        local_8 = func_0041F565();
        if (local_8 && local_8->f04 & 0x80) {
            return local_8->f00;
        }
    }
    if (D_00999C88 & 0x10) {
        return 223;
    }
    if (D_00999C88 & 0x20) {
        return 224;
    }
    if (D_00999C88 & 0x40) {
        return 225;
    }
    if (func_0041AAE4(0x20000)) {
        return 227;
    }
    if (func_0041AAE4(0x40000)) {
        return 228;
    }
    if (func_0041AAE4(0x80000)) {
        return 229;
    }
    if (func_0041AAE4(0x100000)) {
        return 230;
    }
    if (func_0041AAE4((int)D_00800000)) {
        return 235;
    }
    if (func_0041AAE4(0x1000000)) {
        return 237;
    }
    local_Cb = func_0041F748();
    if (local_Cb) {
        if (local_Cb->f1C) {
            return 236;
        }
        if (local_Cb->f24) {
            return 238;
        }
        if (local_Cb->f28) {
            return 239;
        }
        if (local_Cb->f2C) {
            return 240;
        }
        if (local_Cb->f30) {
            return 241;
        }
        if (local_Cb->f34) {
            return 242;
        }
        if (local_Cb->f38) {
            return 243;
        }
        if (local_Cb->f3C) {
            return 244;
        }
    }
    return 0;
}

/* @draft 0x0041ACBB ff7 func_0041ACBB */
int func_0041ACBB(void)
{
    S_0041ACBB_m14 *local_14i;
    int local_10d;
    u32 local_Cf;
    int local_8f;
    int local_4i;

    local_10d = 15;
    local_4i = 200;
    D_00999C88 ^= D_00999C88;
    D_00999DD4 ^= D_00999DD4;
    if (!D_00999C94[0].f00) {
        D_00999DEC = 0;
        D_00999DF0 = 0;
    }
    for (local_8f = 0; local_8f < func_0041F29A(); local_8f++) {
        local_14i = func_0041F133();
        if (local_14i) {
            switch (local_14i->f00) {
            case 0:
                D_00999DEC += local_14i->f04;
                break;
            case 4:
                D_00999DF0 += local_14i->f04;
                break;
            case 12:
                if (local_14i->f04 & 0x80) {
                    D_00999C88 |= 0x10;
                }
                break;
            case 13:
                if (local_14i->f04 & 0x80) {
                    D_00999C88 |= 0x20;
                }
                break;
            case 14:
                if (local_14i->f04 & 0x80) {
                    D_00999C88 |= 0x40;
                }
            }
        }
    }
    if (D_00999DEC < -local_10d) {
        D_00999C88 |= 8;
        if (D_00999C94[0].f00) {
            if (D_00999DEC < -local_4i) {
                D_00999DEC = -local_4i;
            }
            local_Cf = D_00999C94[0].f00 - D_00999C94[0].f00 * (-D_00999DEC / local_4i);
            if (D_00999DE0 >= local_Cf) {
                D_00999DD4 |= 8;
            }
        }
        D_00999DEC = 0;
    }
    if (D_00999DEC > local_10d) {
        D_00999C88 |= 4;
        if (D_00999C94[0].f00) {
            if (D_00999DEC > local_4i) {
                D_00999DEC = local_4i;
            }
            local_Cf = D_00999C94[0].f00 - D_00999C94[0].f00 * (D_00999DEC / local_4i);
            if (D_00999DE0 >= local_Cf) {
                D_00999DD4 |= 4;
            }
        }
        D_00999DEC = 0;
    }
    if (D_00999DF0 < -local_10d) {
        D_00999C88 |= 1;
        if (D_00999C94[0].f00) {
            if (D_00999DF0 < -local_4i) {
                D_00999DF0 = -local_4i;
            }
            local_Cf = D_00999C94[0].f00 - D_00999C94[0].f00 * (-D_00999DF0 / local_4i);
            if (D_00999DE0 >= local_Cf) {
                D_00999DD4 |= 1;
            }
        }
        D_00999DF0 = 0;
    }
    if (D_00999DF0 > local_10d) {
        D_00999C88 |= 2;
        if (D_00999C94[0].f00) {
            if (D_00999DF0 > local_4i) {
                D_00999DF0 = local_4i;
            }
            local_Cf = D_00999C94[0].f00 - D_00999C94[0].f00 * (D_00999DF0 / local_4i);
            if (D_00999DE0 >= local_Cf) {
                D_00999DD4 |= 2;
            }
        }
        D_00999DF0 = 0;
    }
    return D_00999C88;
}

/* @draft 0x0041AFFF ff7 func_0041AFFF */
int func_0041AFFF(void)
{
    return D_00999C88;
}

/* @draft 0x0041B009 ff7 func_0041B009 */
int func_0041B009(int arg0)
{
    if (!D_00999C94[0].f00) {
        return func_0041AAD7(arg0);
    }
    if (func_0041AAD7(arg0)) {
        return D_00999DDC;
    }
    return 0;
}

/* @draft 0x0041B03E ff7 func_0041B03E */
int func_0041B03E(void)
{
    return D_00999DD4;
}

/* @draft 0x0041B048 ff7 func_0041B048 */
void func_0041B048(int arg0, int arg1)
{
    D_00999C78 = arg0;
    D_00999C94[0].f00 = arg1;
}

/* @draft 0x0041B05E ff7 func_0041B05E */
void func_0041B05E(int *arg0, int *arg1)
{
    *arg0 = D_00999C78;
    *arg1 = D_00999C94[0].f00;
}

/* @draft 0x0041B078 ff7 func_0041B078 */
void func_0041B078(void)
{
    D_00999DDC = 0;
    if (D_00999C90) {
        D_00999DE4 = 0;
        D_00999DC4 = D_00999C78;
        D_00999DDC = 1;
        D_00999DE0 = 0;
    } else if (D_00999C84 && D_00999DE0 >= D_00999DC4) {
        D_00999DC4 = D_00999C94[0].f00;
        D_00999DE4 = 1;
        D_00999DDC = 1;
        D_00999DE0 = 0;
    }
}

/* @draft 0x0041B0FB ff7 func_0041B0FB */
void func_0041B0FB(void)
{
    D_00999DE0 = 0;
    D_00999C78 = 0;
    D_00999C94[0].f00 = D_00999C78;
    D_00999DE4 = 0;
}

/* @draft 0x0041B128 ff7 func_0041B128 */
int func_0041B128(int arg0)
{
    if (D_00999C8C) {
        switch (arg0) {
        case 223:
            return D_00999C8C->f0C & 0x80;
        case 224:
            return D_00999C8C->f0D & 0x80;
        case 225:
            return D_00999C8C->f0E & 0x80;
        }
        return 0;
    }
    return 0;
}

/* @draft 0x0041B19B ff7 func_0041B19B */
int func_0041B19B(u32 arg0)
{
    if (arg0 > 255) {
        return 0;
    }
    if (D_00999C7C) {
        return D_00999C7C[arg0] & 0x80;
    }
    return 0;
}

/* @draft 0x0041B1CD ff7 func_0041B1CD */
int func_0041B1CD(void)
{
    return (int)&D_00999C70;
}

/* @draft 0x0041B1D7 ff7 func_0041B1D7 */
void func_0041B1D7(int arg0, int arg1)
{
    if (arg0 < 0 || arg1 < 0) {
    } else if (D_00999C80) {
        if ((int)D_00999C80->f954 >= arg0) {
            D_00999C70 = arg0;
            D_00999C80->f840 = D_00999C70;
        }
        if ((int)D_00999C80->f958 >= arg1) {
            D_00999C74 = arg1;
            D_00999C80->f844 = D_00999C74;
        }
    }
}

/* @draft 0x0041B248 ff7 func_0041B248 */
void func_0041B248(void)
{
    D_00999DE0 = 0;
    D_00999DE4 = 0;
}

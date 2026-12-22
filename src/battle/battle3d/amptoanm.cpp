#include "game.h"

/* @draft 0x005E75F0 ff7 func_005E75F0 */
int func_005E75F0(S_005E75F0_8 *arg0, S_00428FFC_mC *arg1, int arg2, S_005E75F0_mC *arg3)
{
    float local_30k;
    u16 local_2Ck;
    int local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    S_00428FFC_mC *local_10a;
    S_005E75F0_mC *local_Cj;
    float local_8h;
    float local_4i;

    local_28i = arg2;
    local_10a = arg1;
    local_Cj = arg3;
    local_2Ck = local_Cj->f02;
    local_14p = local_Cj->f04;
    *(int *)&local_Cj += 5;
    if (!local_28i) {
        arg0->f08 = func_005E7BB0(local_Cj, (int *)(int)&local_28i, 16);
        arg0->f0A = func_005E7BB0(local_Cj, (int *)(int)&local_28i, 16);
        arg0->f0C = func_005E7BB0(local_Cj, (int *)(int)&local_28i, 16);
        local_30k = (float)arg0->f08 / 1.0f;
        local_4i = (float)arg0->f0A / 1.0f;
        local_8h = (float)arg0->f0C / 1.0f;
        arg0->f1C = *(int *)&local_30k;
        arg0->f20 = *(int *)&local_4i;
        arg0->f24 = *(int *)&local_8h;
        for (local_24g = 0; local_24g < (int)local_10a; local_24g++) {
            arg0[local_24g].f00 = func_005E7BB0(local_Cj, (int *)(int)&local_28i, 12 - local_14p) << local_14p;
            arg0[local_24g].f02 = func_005E7BB0(local_Cj, (int *)(int)&local_28i, 12 - local_14p) << local_14p;
            arg0[local_24g].f04 = func_005E7BB0(local_Cj, (int *)(int)&local_28i, 12 - local_14p) << local_14p;
            if (arg0[local_24g].f00 < 0) {
                local_18c = arg0[local_24g].f00 + 0x1000;
            } else {
                local_18c = arg0[local_24g].f00;
            }
            if (arg0[local_24g].f02 < 0) {
                local_1Ch = arg0[local_24g].f02 + 0x1000;
            } else {
                local_1Ch = arg0[local_24g].f02;
            }
            if (arg0[local_24g].f04 < 0) {
                local_20d = arg0[local_24g].f04 + 0x1000;
            } else {
                local_20d = arg0[local_24g].f04;
            }
            arg0[local_24g].f10 = local_18c;
            arg0[local_24g].f14 = local_1Ch;
            arg0[local_24g].f18 = local_20d;
        }
    } else {
        arg0->f08 += func_005E7AEB((u8 *)local_Cj, (int *)(int)&local_28i);
        arg0->f0A += func_005E7AEB((u8 *)local_Cj, (int *)(int)&local_28i);
        arg0->f0C += func_005E7AEB((u8 *)local_Cj, (int *)(int)&local_28i);
        local_30k = (float)arg0->f08 / 1.0f;
        local_4i = (float)arg0->f0A / 1.0f;
        local_8h = (float)arg0->f0C / 1.0f;
        arg0->f1C = *(int *)&local_30k;
        arg0->f20 = *(int *)&local_4i;
        arg0->f24 = *(int *)&local_8h;
        for (local_24g = 0; local_24g < (int)local_10a; local_24g++) {
            arg0[local_24g].f00 += func_005E7C54(local_Cj, (int *)(int)&local_28i, local_14p);
            arg0[local_24g].f02 += func_005E7C54(local_Cj, (int *)(int)&local_28i, local_14p);
            arg0[local_24g].f04 += func_005E7C54(local_Cj, (int *)(int)&local_28i, local_14p);
            if (arg0[local_24g].f00 < 0) {
                local_18c = arg0[local_24g].f00 + 0x1000;
            } else {
                local_18c = arg0[local_24g].f00;
            }
            if (arg0[local_24g].f02 < 0) {
                local_1Ch = arg0[local_24g].f02 + 0x1000;
            } else {
                local_1Ch = arg0[local_24g].f02;
            }
            if (arg0[local_24g].f04 < 0) {
                local_20d = arg0[local_24g].f04 + 0x1000;
            } else {
                local_20d = arg0[local_24g].f04;
            }
            arg0[local_24g].f10 = local_18c;
            arg0[local_24g].f14 = local_1Ch;
            arg0[local_24g].f18 = local_20d;
        }
    }
    if ((u16)((local_28i + 7) / 8) >= local_2Ck) {
        return 0;
    }
    return local_28i;
}

/* @draft 0x005E7AEB ff7 func_005E7AEB */
s16 func_005E7AEB(u8 *arg0, int *arg1)
{
    int local_14i;
    int local_10d;
    s16 local_Cf;
    int local_8f;
    int local_4i;

    local_4i = *arg1 / 8;
    local_8f = *arg1 & 7;
    local_10d = 7 - local_8f;
    local_14i = arg0[local_4i] * 256 | arg0[local_4i + 1];
    if (!(local_14i & 1 << local_10d + 8)) {
        local_Cf = (s16)(local_14i << local_8f + 1) >> 9;
        *arg1 += 8;
        return local_Cf;
    }
    local_14i = local_14i * 256 | arg0[local_4i + 2];
    local_Cf = (u32)(local_14i << local_8f + 1) >> 8;
    *arg1 += 17;
    return local_Cf;
}

/* @draft 0x005E7BB0 ff7 func_005E7BB0 */
int func_005E7BB0(S_005E75F0_mC *arg0, int *arg1, int arg2)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    for (local_8a = 0; local_8a < arg2; local_8a++) {
        local_4i *= 2;
        if (*(u8 *)((char *)arg0 + *arg1 / 8) & 1 << 7 - (*arg1 & 7)) {
            local_4i++;
        }
        (*arg1)++;
    }
    local_4i <<= 32 - arg2;
    local_4i >>= 32 - arg2;
    return local_4i;
}

/* WHAT IT DOES: Reads one packed value from a bit stream and scales it.
 * HOW: Reads one bit; a clear bit means the value is 0. Otherwise three bits give the form: 0 is minus one,
 *      1 to 6 are values of that many bits moved away from zero by a power of two, 7 is a value of 12 bits
 *      less the shift. Every form is shifted left by the shift.
 * Entry: the bit stream, its state, the shift. Exit: the value, 16 bits. */
/* @implements 0x005E7C54 ff7 func_005E7C54 */
s16 func_005E7C54(S_005E75F0_mC *arg0, int *arg1, int arg2)
{
    int local_8a;
    int local_4i;

    if (!func_005E7BB0(arg0, arg1, 1)) {
        return 0;
    }
    local_8a = func_005E7BB0(arg0, arg1, 3) & 7;
    switch ((u32)local_8a) {
    case 0:
        return -1 << arg2;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        local_4i = func_005E7BB0(arg0, arg1, local_8a);
        if (local_4i >= 0) {
            local_4i += 1 << local_8a - 1;
        } else {
            local_4i -= 1 << local_8a - 1;
        }
        return local_4i << arg2;
        break;
    case 7:
        local_4i = func_005E7BB0(arg0, arg1, 12 - arg2);
        return local_4i << arg2;
        break;
    default:
        return 0;
    }
}

/* @draft 0x005E7D54 ff7 func_005E7D54 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_005E7D54(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_005E75F0_mC *arg3)
{
    float local_814c;
    float local_810d;
    float local_80Cg;
    int local_808a;
    float local_804b;
    float local_800b;
    float local_7FCe;
    float local_7F8c;
    int local_7F4c;
    float local_7F0a;
    int local_7ECi;
    int local_7E8e;
    int local_7E4c[1];
    int local_7E0c[4];
    int local_7D0d;
    int local_7CCd;
    int local_7C8a;
    int local_7C4b;
    float local_7C0;
    int local_7BCb;
    int unused_7B8d[490];
    float local_10l;
    S_00428FFC_mC *local_Ck;
    int local_8i;
    S_00428FFC_mC *local_4i;

    local_7E4c[0] = 0;
    *(u8 *)local_7E4c = 1;
    *(u8 *)((char *)local_7E4c + 1) = 0;
    *(u8 *)((char *)local_7E4c + 2) = 2;
    local_10l = 4096.0f;
    memset((char *)(int)local_7E0c, 0, 0x7d0);
    local_Ck = arg2;
    local_4i = func_00690603(local_Ck, (S_00428FFC_mC *)((int)arg1 - 1), local_7E4c[0]);
    if (local_4i) {
        local_7E8e = 0;
        local_8i = 0;
        arg2 = 0;
        do {
            local_8i = func_005E75F0((S_005E75F0_8 *)(int)local_7E0c, arg1, local_8i, arg3);
            local_7F4c = local_7C4b;
            if (arg0) {
                local_7F0a = -local_7C0;
            } else {
                local_7F0a = local_7C0;
            }
            local_7ECi = local_7BCb;
            local_804b = (float)local_7D0d;
            local_800b = local_804b / local_10l * 360.0f;
            local_804b = (float)local_7CCd;
            local_7FCe = local_804b / local_10l * 360.0f;
            local_804b = (float)local_7C8a;
            local_7F8c = local_804b / local_10l * 360.0f;
            func_00690720(6, local_7E8e, (S_00690720_10 *)(int)&local_800b, local_4i);
            for (local_808a = 0; local_808a < (int)arg1 - 1; local_808a++) {
                local_804b = (float)*(int *)((char *)&local_7D0d + (local_808a + 1) * 40);
                local_814c = local_804b / local_10l * 360.0f;
                local_804b = (float)*(int *)((char *)&local_7CCd + (local_808a + 1) * 40);
                local_810d = local_804b / local_10l * 360.0f;
                local_804b = (float)*(int *)((char *)&local_7C8a + (local_808a + 1) * 40);
                local_80Cg = local_804b / local_10l * 360.0f;
                func_0069080D(0, local_7E8e, local_808a, (S_0069080D_14 *)(int)&local_814c, local_4i);
                func_0069080D(1, local_7E8e, local_808a, (S_0069080D_14 *)(int)&local_814c, local_4i);
                func_0069080D(2, local_7E8e, local_808a, (S_0069080D_14 *)(int)&local_814c, local_4i);
            }
            (*(int *)&arg2)++;
            local_7E8e++;
        } while (local_8i);
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005E7FDA ff7 func_005E7FDA */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_005E7FDA(int *arg0, int arg1, S_00428FFC_mC *arg2, int arg3, u16 *arg4, int arg5, int arg6, S_00428FFC_mC *arg7)
{
    int local_7F0e[4];
    int local_7E0h[500];
    int local_10e;
    int local_Cg;
    S_00428FFC_mC *local_8g;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    local_10e = *arg4;
    memset((char *)(int)local_7E0h, 0, 0x7d0);
    local_Cg = 0;
    local_8g = 0;
    do {
        local_Cg = func_005E75F0((S_005E75F0_8 *)(int)local_7E0h, arg2, local_Cg, (S_005E75F0_mC *)arg4);
        (*(int *)&local_8g)++;
    } while (local_Cg);
    *arg0 = (int)local_8g;
    if (arg5) {
        func_005E8446(arg2, local_8g, arg3, arg4, arg6, arg7);
        func_0067D5E6(0, (int *)(int)local_7F0e);
        local_4i = func_005E837D(arg1, arg6, (S_0067D642_8 *)(int)local_7F0e, arg7);
    } else {
        local_4i = func_005E7D54(arg1, arg2, local_8g, (S_005E75F0_mC *)arg4);
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005E80C2 ff7 func_005E80C2 */
void func_005E80C2(void)
{
    int local_1Ck;
    S_00428FFC_mC *local_18f;
    int local_14d;
    S_00428FFC_mC *local_10c;
    int local_Ch;
    int local_8g;
    S_005F42BB_m4 *local_4i;

    local_10c = (S_00428FFC_mC *)"KNIGHT07.AMP";
    local_14d = 42;
    local_4i = func_0067DF89((int *)(int)&local_Ch, (char *)local_10c);
    if (local_4i) {
        local_18f = func_005E7FDA((int *)(int)&local_8g, 0, (S_00428FFC_mC *)local_14d, local_Ch, (u16 *)local_4i, 0, 0, local_10c);
        if (local_18f) {
            local_1Ck = func_00673C50();
            func_00673C5A(1);
            func_00690A6E(local_18f, "KNIGHT12/ANM/IDLE.A");
            func_00673C5A(local_1Ck);
            func_0069058E(local_18f);
        }
        func_0065F610((int)local_4i, "C:\\FF7\\src\\battle\\battle3d\\amptoanm.cpp", 509);
    }
}

/* @draft 0x005E816F ff7 func_005E816F */
S_00428FFC_mC *func_005E816F(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_D0o;
    S_00428FFC_mC *local_CCk;
    int local_C8d[50];

    func_005E81DA(arg0, arg2, (int)local_C8d);
    local_D0o = func_0067DB47(3, (S_00428FFC_mC *)(int)local_C8d);
    if (local_D0o) {
        local_CCk = arg1;
        func_0067DC95(4, (int)&local_CCk, (S_0067DC95_10 *)local_D0o);
    }
    return local_D0o;
}

/* @draft 0x005E81DA ff7 func_005E81DA */
void func_005E81DA(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    func_0067E26A(65, arg0, arg1, arg2);
}

/* @draft 0x005E81F5 ff7 func_005E81F5 */
void func_005E81F5(S_00428FFC_mC *arg0)
{
    func_0067D601(arg0);
}

/* @draft 0x005E8206 ff7 func_005E8206 */
void func_005E8206(int arg0, int arg1, int arg2, u16 *arg3, S_0067DC95_10 *arg4)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (arg4) {
        local_Cb = arg1;
        local_8 = arg0;
        local_4i = arg2;
        func_0067DC95(12, (int)&local_Cb, arg4);
        func_0067DC95(arg2, (int)arg3, arg4);
    }
}

/* @draft 0x005E824E ff7 func_005E824E */
void func_005E824E(int arg0, int arg1, int *arg2, S_0067D642_8 *arg3, S_00428FFC_mC *arg4)
{
    int local_E4b;
    S_00428FFC_mC *local_E0p;
    S_00428FFC_mC *local_DCa;
    S_00428FFC_mC *local_D8l;
    int local_D4j;
    S_00428FFC_mC *local_D0i;
    S_00428FFC_mC *local_CCj;
    int local_C8d[50];

    func_005E81DA(arg1, arg4, (int)local_C8d);
    local_D0i = func_0067DF6E(arg3, (int *)(int)&local_D4j, (S_00428FFC_mC *)(int)local_C8d);
    if (local_D0i) {
        local_E0p = local_D0i;
        local_CCj = local_E0p;
        *(int *)&local_E0p += 4;
        for (local_E4b = 0; local_E4b < *(int *)local_CCj; local_E4b++) {
            local_DCa = local_E0p;
            *(int *)&local_E0p += 12;
            local_D8l = local_E0p;
            arg2[local_E4b] = (int)func_005E7D54(arg0, (S_00428FFC_mC *)*(int *)local_DCa, (S_00428FFC_mC *)*(int *)((char *)local_DCa + 4), (S_005E75F0_mC *)local_D8l);
            *(int *)&local_E0p += *(int *)((char *)local_DCa + 8);
        }
        func_0065F610((int)local_D0i, "C:\\FF7\\src\\battle\\battle3d\\amptoanm.cpp", 595);
    }
}

/* @draft 0x005E837D ff7 func_005E837D */
S_00428FFC_mC *func_005E837D(int arg0, int arg1, S_0067D642_8 *arg2, S_00428FFC_mC *arg3)
{
    S_00428FFC_mC *local_DCb;
    S_00428FFC_mC *local_D8n;
    int local_D4l;
    S_00428FFC_mC *local_D0h;
    S_00428FFC_mC *local_CCj;
    int local_C8d[50];

    func_005E81DA(arg1, arg3, (int)local_C8d);
    local_D0h = 0;
    local_CCj = func_0067DF6E(arg2, (int *)(int)&local_D4l, (S_00428FFC_mC *)(int)local_C8d);
    if (local_CCj) {
        local_DCb = local_CCj;
        local_D8n = local_CCj;
        *(int *)&local_D8n += 12;
        local_D0h = func_005E7D54(arg0, (S_00428FFC_mC *)*(int *)local_DCb, (S_00428FFC_mC *)*(int *)((char *)local_DCb + 4), (S_005E75F0_mC *)local_D8n);
        func_0065F610((int)local_CCj, "C:\\FF7\\src\\battle\\battle3d\\amptoanm.cpp", 624);
    }
    return local_D0h;
}

/* @draft 0x005E8446 ff7 func_005E8446 */
void func_005E8446(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, int arg2, u16 *arg3, int arg4, S_00428FFC_mC *arg5)
{
    S_00428FFC_mC *local_CCp;
    int local_C8d[50];

    func_005E81DA(arg4, arg5, (int)local_C8d);
    local_CCp = func_0067DB47(3, (S_00428FFC_mC *)(int)local_C8d);
    if (local_CCp) {
        func_005E8206((int)arg1, (int)arg0, arg2, arg3, (S_0067DC95_10 *)local_CCp);
        func_0067D601(local_CCp);
    }
}

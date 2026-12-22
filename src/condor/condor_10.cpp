#include "game.h"

/* @draft 0x006069C0 ff7 func_006069C0 */
void func_006069C0(S_00607093_8 *arg0)
{
    u8 local_4i;

    local_4i = D_00CADE98[arg0->f06];
    arg0->f21 = local_4i;
    local_4i++;
    if (local_4i >= 100) {
        local_4i = 1;
    }
    D_00CADE98[arg0->f06] = local_4i;
}

/* @draft 0x00606A0F ff7 func_00606A0F */
void func_00606A0F(int arg0, int arg1)
{
}

/* @draft 0x00606A14 ff7 func_00606A14 */
void func_00606A14(int arg0)
{
    D_00C66370++;
}

/* @draft 0x00606A26 ff7 func_00606A26 */
void func_00606A26(S_00607093_8 *arg0)
{
    int local_4i;

    local_4i = D_00C66958 / D_00C644E8;
    arg0->f68 = local_4i;
    arg0->f6C = local_4i;
    arg0->f70 = local_4i;
    arg0->f54 = D_00C66958;
}

/* @draft 0x00606A6B ff7 func_00606A6B */
void func_00606A6B(S_00607093_8 *arg0)
{
    S_00606A6B_m4 *local_4i;

    local_4i = (S_00606A6B_m4 *)(arg0->f0A * 76 + (int)D_00C53C98);
    arg0->f60 = local_4i->f48;
    arg0->f64 = local_4i->f4A;
    arg0->f54 = D_00C66958;
}

/* @draft 0x00606AB1 ff7 func_00606AB1 */
void func_00606AB1(S_00607093_8 *arg0)
{
    u16 *local_10i;
    u16 local_Cd;
    s16 local_8e[2];
    int unused_4m;

    arg0->f3A = 0;
    arg0->f3B = 0;
    arg0->f58 = 0;
    arg0->f5A = 0;
    arg0->f5C = 0;
    if (arg0->f06 <= 15) {
        arg0->f5A = 256;
        arg0->f26 = 0;
        arg0->f28 = 0;
        arg0->f24 = 0;
        arg0->f34 = func_005FC5F4((S_005FC5F4_8 *)((int)arg0 + 88));
    } else {
        local_10i = (u16 *)((int)D_00C51DA0 + 4);
        local_10i = (u16 *)((int)D_00C51DA0 + (*local_10i & 0xffff));
        local_10i = (u16 *)((arg0->f24 >> 8) * 2 + (int)local_10i);
        local_10i = (u16 *)((int)D_00C51DA0 + (*local_10i & 0xffff));
        local_10i = (u16 *)((arg0->f24 & 0xff) * 2 + (int)local_10i);
        local_Cd = *local_10i & 0xffff;
        if ((local_Cd & 0xff) != 255) {
            arg0->f24++;
            arg0->f26 = (local_Cd & 0xff) * 16;
            local_8e[0] = arg0->f26;
            arg0->f28 = 0x400 - (local_Cd >> 8 & 0xff) * 16;
            local_8e[1] = arg0->f28;
            func_005FC49B(arg0->f48, arg0->f4A, local_8e[0], local_8e[1]);
            arg0->f58 = D_00C6697C;
            arg0->f5A = D_00C66980;
            arg0->f34 = func_005FC5F4((S_005FC5F4_8 *)((int)arg0 + 88));
        } else {
            arg0->f04 = arg0->f04 & 0xfe;
            arg0->f34 = 0x800;
        }
    }
    arg0->f38 = 0;
    arg0->f36 = 0;
}

/* @draft 0x00606CAC ff7 func_00606CAC */
u16 func_00606CAC(S_00607093_8 *arg0)
{
    s16 *local_Cb;
    s16 local_8;
    u16 local_4i;

    local_4i = arg0->f30 + arg0->f32;
    local_Cb = (s16 *)(local_4i + (int)D_00C51DA0);
    local_4i = *local_Cb;
    if (local_4i == 0xffff) {
        arg0->f2C = 255;
        func_00606A14((int)arg0);
        return 0;
    }
    if (local_4i == 0xfffe) {
        arg0->f32 = 0;
        local_4i = arg0->f30;
        local_Cb = (s16 *)(local_4i + (int)D_00C51DA0);
        local_4i = *local_Cb;
    }
    local_8 = local_4i & 0xff;
    if (local_4i & 0x80) {
        local_8 &= 0x7f;
        local_8 = 0;
    }
    arg0->f2B = local_8;
    arg0->f2C = local_4i >> 8;
    if (!(local_4i & 0x80)) {
        func_00606A14((int)arg0);
    }
    arg0->f32 += 2;
    return local_4i;
}

/* WHAT IT DOES: Starts an animation of a unit from its beginning.
 * HOW: Clears the animation counters, takes the script number from the loaded data, 8 to a unit kind,
 *      and runs the first step unless the number is 255.
 * Entry: the unit.
 * Exit: the result of the first step, or 0 when there is no script. */
/* @implements 0x00606DDB ff7 func_00606DDB */
u16 func_00606DDB(S_00607093_8 *arg0)
{
    u16 *local_8a;
    u16 local_4i;

    arg0->f2B = 0;
    arg0->f32 = 0;
    arg0->f2C = 0;
    arg0->f2D = 0;
    arg0->f2E = 0;
    arg0->f2F = 0;
    local_8a = (u16 *)((int)D_00C51DA0 + 6);
    local_8a = (u16 *)((*local_8a & 0xffff) + arg0->f06 * 16 + arg0->f2A * 2 + (int)D_00C51DA0);
    local_4i = *local_8a;
    arg0->f30 = local_4i;
    if ((local_4i & 0xff) == 255) {
        return 0;
    }
    local_4i = func_00606CAC(arg0);
    return local_4i;
}

/* @draft 0x00606E90 ff7 func_00606E90 */
s16 func_00606E90(s16 arg0, S_00606E90_C *arg1)
{
    u16 *local_88g;
    s16 local_84b;
    int local_80b[30];
    S_00606E90_m8 *local_8f;
    S_00607093_8 *local_4i;

    local_88g = (u16 *)D_00C51DA0;
    local_8f = (S_00606E90_m8 *)((int)D_00C51DA0 + (*local_88g & 0xffff));
    *(int *)&local_8f += arg0 * 32;
    local_4i = (S_00607093_8 *)(int)local_80b;
    local_4i->f48 = arg1->f00;
    local_4i->f4A = 0x400 - arg1->f02;
    local_4i->f4C = D_00C66958;
    local_4i->f50 = arg1->f00 - 256;
    local_4i->f52 = 0x400 - arg1->f02 - 512;
    local_4i->f54 = D_00C66958;
    local_4i->f22 = local_8f->f0D;
    local_4i->f23 = local_8f->f0E;
    func_00602EED(local_4i, 0, 39);
    if (D_00CAE348) {
        return 1;
    }
    local_84b = func_0060A5F2(local_4i);
    if (local_84b == -1) {
        return 1;
    }
    return 0;
}

/* @draft 0x00606FA2 ff7 func_00606FA2 */
s16 func_00606FA2(s16 arg0, S_00606FA2_C *arg1)
{
    u16 *local_88g;
    s16 local_84b;
    int local_80b[30];
    S_00606FA2_m8 *local_8f;
    S_00607093_8 *local_4i;

    local_88g = (u16 *)D_00C51DA0;
    local_8f = (S_00606FA2_m8 *)((int)D_00C51DA0 + (*local_88g & 0xffff));
    *(int *)&local_8f += arg0 * 32;
    local_4i = (S_00607093_8 *)(int)local_80b;
    local_4i->f48 = arg1->f00;
    local_4i->f4A = 0x400 - arg1->f02;
    local_4i->f4C = D_00C66958;
    local_4i->f50 = arg1->f00 - 256;
    local_4i->f52 = 0x400 - arg1->f02 - 512;
    local_4i->f54 = D_00C66958;
    local_4i->f22 = local_8f->f0D;
    local_4i->f23 = local_8f->f0E;
    local_84b = func_0060A5F2(local_4i);
    if (local_84b == -1) {
        return 1;
    }
    return 0;
}

/* @draft 0x00607093 ff7 func_00607093 */
s16 func_00607093(S_00607093_8 *arg0, P_00CADD48 *arg1, int arg2, S_00607093_14 *arg3)
{
    u16 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_00607093_m4 *local_4i;

    local_10i = (u16 *)D_00C51DA0;
    local_4i = (S_00607093_m4 *)((int)D_00C51DA0 + (*local_10i & 0xffff));
    *(int *)&local_4i += arg1->f00 * 32;
    local_8e = arg2 & 0x7f;
    arg0->f48 = arg3->f00;
    arg0->f4A = 0x400 - arg3->f02;
    arg0->f4C = D_00C66958;
    arg0->f50 = arg3->f00 - 256;
    arg0->f52 = 0x400 - arg3->f02 - 512;
    arg0->f54 = D_00C66958;
    arg0->f22 = local_4i->f0D;
    arg0->f23 = local_4i->f0E;
    arg0->f60 = 0;
    arg0->f62 = 0;
    arg0->f64 = 0;
    if (local_8e < 40 || arg2 & 0x80) {
        func_00602EED(arg0, 0, 39);
        if (D_00CAE348) {
            return 1;
        }
        local_Cd = func_0060A5F2(arg0);
        arg0->f0A = local_Cd;
        if (local_Cd == -1) {
            return 1;
        }
        func_00606A6B(arg0);
    }
    func_00606A26(arg0);
    arg0->f00 = 1;
    arg0->f02 = 0;
    arg0->f03 = 0;
    arg0->f04 = 0;
    arg0->f05 = 0;
    arg0->f08 = local_8e;
    arg0->f06 = arg1->f00;
    arg0->f0C = arg1->f04;
    arg0->f0E = local_4i->f00;
    arg0->f10 = local_4i->f02;
    arg0->f11 = local_4i->f02;
    arg0->f12 = local_4i->f05;
    arg0->f13 = local_4i->f06;
    arg0->f14 = local_4i->f07 * 16;
    arg0->f16 = local_4i->f0A;
    arg0->f17 = local_4i->f0B;
    arg0->f18 = local_4i->f0C + local_8e + 1;
    arg0->f20 = arg1->f06;
    arg0->f1E = 0;
    arg0->f21 = D_00CADE98[arg0->f06];
    arg0->f1C = 0;
    arg0->f1A = local_4i->f0C;
    arg0->f24 = arg1->f03 * 256;
    arg0->f38 = rand() & 0x3ff;
    arg0->f2A = 0;
    func_00606DDB(arg0);
    arg0->f2C += local_8e & 7;
    arg0->f3C = local_4i->f0F;
    arg0->f3D = local_4i->f10;
    arg0->f3E = local_4i->f10;
    arg0->f40 = 255;
    arg0->f41 = 255;
    arg0->f43 = arg0->f06;
    func_00606AB1(arg0);
    if (arg0->f26 == arg0->f48 && arg0->f28 == arg0->f4A) {
        func_00606AB1(arg0);
    }
    if (((int)arg0 - (int)&D_00CAE388[0].f00) / 120 >= 20) {
        arg0->f0E = 0;
    }
    return 0;
}

/* @draft 0x006073EC ff7 func_006073EC */
s16 func_006073EC(S_00607093_8 *arg0, S_006073EC_C *arg1, int arg2)
{
    s16 local_8i[4];

    D_00CADD48->f00 = arg1->f00;
    D_00CADD48->f01 = arg1->f01;
    D_00CADD48->f02 = arg1->f02;
    D_00CADD48->f03 = arg1->f03;
    D_00CADD48->f04 = arg1->f04;
    D_00CADD48->f06 = arg1->f06;
    local_8i[0] = D_00CADD48->f01 * 16;
    local_8i[1] = D_00CADD48->f02 * 16;
    return func_00607093(arg0, D_00CADD48, arg2, (S_00607093_14 *)(int)local_8i);
}

/* @draft 0x00607487 ff7 func_00607487 */
s16 func_00607487(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    u16 *local_4i;

    local_4i = (u16 *)(arg0 * 120 + (int)&D_00CAE388[0].f00);
    for (local_Cb = arg0; local_Cb < arg1; local_Cb++) {
        if (!*local_4i) {
            return local_Cb;
        }
        local_4i += 60;
    }
    local_8 = 0xffff;
    return local_8;
}

/* @draft 0x006074E0 ff7 func_006074E0 */
void func_006074E0(void)
{
    u16 *local_10i;
    S_006073EC_C *local_Cd;
    S_006075EE_C *local_8e;
    S_00607093_8 *local_4i;

    if (!D_00C53C84) {
        local_10i = (u16 *)((int)D_00C51DA0 + 8);
        local_Cd = (S_006073EC_C *)((int)D_00C51DA0 + (*local_10i & 0xffff));
        local_4i = (S_00607093_8 *)&D_00CAE388[0].f00;
        while (local_Cd->f00 != 255) {
            if (!func_006073EC(local_4i, local_Cd, D_00C52180)) {
                func_006069C0(local_4i);
                D_00C52180++;
                *(int *)&local_4i += 120;
            }
            local_Cd++;
        }
    }
    if (D_00C53C84 == 2) {
        local_4i = (S_00607093_8 *)&D_00CAE388[0].f00;
        local_8e = (S_006075EE_C *)D_00C532A8;
        while (local_8e->f00 != -1) {
            if (!func_006075EE(local_4i, local_8e, D_00C52180)) {
                func_006069C0(local_4i);
                D_00C52180++;
                *(int *)&local_4i += 120;
            }
            local_8e++;
        }
    }
    func_0060916C();
}

/* @draft 0x006075EE ff7 func_006075EE */
s16 func_006075EE(S_00607093_8 *arg0, S_006075EE_C *arg1, int arg2)
{
    s16 local_Cd;
    s16 local_8i[4];

    D_00CADD48->f00 = arg1->f04;
    D_00CADD48->f01 = 0;
    D_00CADD48->f02 = 0;
    D_00CADD48->f03 = 0;
    D_00CADD48->f04 = 0;
    D_00CADD48->f06 = 0;
    local_8i[0] = arg1->f00;
    local_8i[1] = arg1->f02;
    local_Cd = func_00607093(arg0, D_00CADD48, arg2, (S_00607093_14 *)(int)local_8i);
    if (arg0->f00) {
        arg0->f34 = arg1->f06;
        arg0->f36 = arg0->f34;
    }
    return local_Cd;
}

/* @draft 0x00607697 ff7 func_00607697 */
void func_00607697(void)
{
    u16 *local_14i;
    u16 local_10d;
    int local_Cf;
    S_006073EC_C *local_8f;
    S_00607093_8 *local_4i;

    if (D_00C53C84 != 1) {
        local_14i = (u16 *)((int)D_00C51DA0 + D_00CB0488 * 2 + 10);
        local_8f = (S_006073EC_C *)((int)D_00C51DA0 + (*local_14i & 0xffff));
        *(int *)&local_8f += D_00CAE33C * 8;
        if (local_8f->f00 != 255 && D_00CADE54 < 20) {
            D_00C53C58 += D_00C66964;
            local_Cf = D_00C53C58;
            if (local_Cf) {
                local_Cf /= 60;
            }
            D_00C6635C = local_Cf;
            D_00C644F8 = local_8f->f04;
            if (local_8f->f04 <= local_Cf) {
                local_10d = func_00607487(20, 40);
                if (local_10d != 0xffff) {
                    local_4i = (S_00607093_8 *)(local_10d * 120 + (int)&D_00CAE388[0].f00);
                    if (!func_006073EC(local_4i, local_8f, local_10d)) {
                        D_00CADE54++;
                        func_0060916C();
                        func_006069C0(local_4i);
                        D_00CAE33C++;
                    }
                }
            }
        }
    }
}

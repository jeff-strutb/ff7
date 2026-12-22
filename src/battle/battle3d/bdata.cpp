#include "game.h"

/* @draft 0x005DFD30 ff7 func_005DFD30 */
void func_005DFD30(S_005DFD30_8 *arg0)
{
    func_0065FBC2(68, (int)arg0);
    arg0->f04 = 0;
    arg0->f08 = 1;
    arg0->f0C = 1;
}

/* @draft 0x005DFD61 ff7 func_005DFD61 */
s8 *func_005DFD61(void)
{
    return D_008F5290;
}

/* @draft 0x005DFD6B ff7 func_005DFD6B */
void func_005DFD6B(s8 *arg0)
{
    D_008F5290 = arg0;
}

/* @draft 0x005DFD78 ff7 func_005DFD78 */
void func_005DFD78(int *arg0)
{
    s8 *local_4i;

    func_0065FBC2(204, (int)arg0);
    local_4i = func_005DFD61();
    if (local_4i && *local_4i) {
        *arg0 = func_0068E7FC(local_4i, (u8 *)((int)arg0 + 4));
    }
}

/* @draft 0x005DFDC1 ff7 func_005DFDC1 */
void func_005DFDC1(int *arg0)
{
    if (*arg0) {
        func_0068E7FC((s8 *)((int)arg0 + 4), 0);
    }
}

/* @draft 0x005DFDDF ff7 func_005DFDDF */
int func_005DFDDF(int arg0, int arg1)
{
    if (arg0) {
        sprintf(arg1, (int)D_008F529C, (int)func_005DFD61(), arg0);
    } else {
        sprintf(arg1, (int)"%s", (int)func_005DFD61());
    }
    return arg1;
}

/* @draft 0x005DFE21 ff7 func_005DFE21 */
s8 *func_005DFE21(void)
{
    return D_008F5294;
}

/* @draft 0x005DFE2B ff7 func_005DFE2B */
void func_005DFE2B(char *arg0)
{
    D_008F5294 = (s8 *)arg0;
}

/* @draft 0x005DFE38 ff7 func_005DFE38 */
void func_005DFE38(S_0067D642_8 *arg0, int *arg1)
{
    s8 *local_4i;

    func_0065FBC2(204, (int)arg1);
    local_4i = func_005DFE21();
    if (local_4i && *local_4i) {
        *arg1 = func_0068E8DD(arg0, local_4i, (u8 *)((int)arg1 + 4));
    }
}

/* @draft 0x005DFE85 ff7 func_005DFE85 */
void func_005DFE85(S_0067D642_8 *arg0, int *arg1)
{
    if (*arg1) {
        func_0068E8DD(arg0, (s8 *)((int)arg1 + 4), 0);
    }
}

/* @draft 0x005DFEA7 ff7 func_005DFEA7 */
S_00428FFC_mC *func_005DFEA7(char *arg0, S_00428FFC_mC *arg1)
{
    if (arg0) {
        sprintf((int)arg1, (int)D_008F52A8, (int)func_005DFE21(), (int)arg0);
    } else {
        sprintf((int)arg1, (int)"%s", (int)func_005DFE21());
    }
    return arg1;
}

/* @draft 0x005DFEE9 ff7 func_005DFEE9 */
int func_005DFEE9(void)
{
    return D_008F5298;
}

/* @draft 0x005DFEF3 ff7 func_005DFEF3 */
void func_005DFEF3(int arg0)
{
    D_008F5298 = arg0;
}

/* @draft 0x005DFF00 ff7 func_005DFF00 */
void func_005DFF00(int arg0, S_005DFF00_C *arg1)
{
    u8 local_8a[4];
    S_0040AA70_m8 *local_4i;

    *(int *)local_8a = arg1->f10;
    local_4i = func_00675C8B();
    if (local_4i->fA78 & 1) {
        if (arg0 == 2) {
            local_8a[3] = 255;
            local_8a[2] = 0;
            local_8a[1] = 0;
            local_8a[0] = 0;
        } else {
            local_8a[3] = 96;
            local_8a[2] = 0;
            local_8a[1] = 0;
            local_8a[0] = 0;
        }
    } else {
        local_8a[3] = 96;
        local_8a[2] = 0;
        local_8a[1] = 0;
        local_8a[0] = 0;
    }
    arg1->f10 = *(int *)local_8a;
}

/* @draft 0x005DFF6E ff7 func_005DFF6E */
S_00428FFC_mC *func_005DFF6E(int arg0, int arg1, int arg2, int arg3, S_00695761_mD0 *arg4)
{
    int local_1A0g;
    S_00428FFC_mC *local_19Cm;
    S_00673C7E_8 *local_198g;
    int local_194i[50];
    int local_CCp[17];
    int local_88p;
    S_00428FFC_mC *local_84;
    int local_80p;
    S_005F42BB_m4 *local_7Ca;
    int local_78j[29];
    S_005DFD30_8 *local_4i;

    local_4i = (S_005DFD30_8 *)(int)local_CCp;
    func_005DFD30(local_4i);
    local_4i->f40 = arg0;
    func_005DFDDF(arg3, (int)local_194i);
    local_80p = 0;
    local_1A0g = 0;
    local_198g = (S_00673C7E_8 *)(int)local_78j;
    func_00673C7E(local_198g);
    func_00673D79(arg2, local_198g);
    local_198g->f00 |= 0x2000000;
    if (arg1) {
        local_198g->f14 = (S_00428FFC_mC *)1;
    }
    local_19Cm = 0;
    local_7Ca = func_0067DF89((int *)(int)&local_88p, (char *)(int)local_194i);
    if (local_7Ca) {
        local_84 = func_005E43A8(2, (int)arg4);
        if (local_84) {
            *(int *)((char *)local_84 + 4) = (int)local_194i;
            local_19Cm = func_005E7515(local_4i, (int *)local_7Ca, arg4, local_198g, local_84, (S_00428FFC_mC *)(int)local_194i);
            func_005E4378(local_84);
        }
        func_0065F610((int)local_7Ca, "C:\\FF7\\src\\battle\\battle3d\\bdata.cpp", 229);
    }
    return local_19Cm;
}

/* @draft 0x005E00C4 ff7 func_005E00C4 */
S_00428FFC_mC *func_005E00C4(int arg0, int arg1, char *arg2, S_00695761_mD0 *arg3)
{
    return func_005DFF6E(0, arg0, arg1, (int)arg2, arg3);
}

/* @draft 0x005E00E3 ff7 func_005E00E3 */
S_00428FFC_mC *func_005E00E3(int arg0)
{
    int local_14i;
    int local_10d;
    S_00428FFC_mC *local_Cf;
    S_0040AA70_m8 *local_8f;
    int local_4i;

    local_4i = (int)"KAGE.DAT";
    local_10d = 0;
    local_8f = func_00675C8B();
    if (local_8f->fA60 == 1) {
        local_10d = 1;
    }
    local_Cf = func_005DFF6E(local_10d, arg0, 0, local_4i, 0);
    if (local_Cf) {
        func_0067339F((int)func_005DFF00, (S_00428FFC_mC *)*(int *)((char *)local_Cf + 4));
        if (local_10d) {
            local_14i = 0x4000;
            func_0066BE9E(local_14i, local_Cf);
        }
    }
    return local_Cf;
}

#include "game.h"

/* @draft 0x005F45A0 ff7 func_005F45A0 */
void func_005F45A0(int arg0, int arg1)
{
    D_00C51FE0 = arg0;
    D_00C51FE4 = arg1;
    if (arg1 == 2) {
        func_005F4689(0, 20, 640, 440);
        D_00C51FF8 = 2;
        D_00C52008 = 220.0f;
        D_00C51FFC = 0;
        D_00C52000 = 0;
        D_00C52004 = 20;
    } else {
        D_00C51FF8 = 1;
        D_00C52008 = 220.0f;
        D_00C52004 = 10;
        if (!arg1) {
            func_005F4689(0, 10, 320, 220);
            D_00C51FFC = 0;
            D_00C52000 = 0;
        } else {
            func_005F4689(160, 130, 320, 220);
            D_00C51FFC = 160;
            D_00C52000 = 120;
        }
    }
}

/* @draft 0x005F4689 ff7 func_005F4689 */
void func_005F4689(int arg0, int arg1, int arg2, int arg3)
{
    D_00C51FE8 = arg0;
    D_00C51FF0 = arg2;
    D_00C51FEC = arg1;
    D_00C51FF4 = arg3;
}

/* @draft 0x005F46B0 ff7 func_005F46B0 */
void func_005F46B0(S_005F46B0_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_00673D8D(arg0->f0C, arg1);
        func_0065F610((int)arg0, "C:\\FF7\\condor\\cd_app.cpp", 119);
    }
}

/* @draft 0x005F46E1 ff7 func_005F46E1 */
S_00428FFC_mC *func_005F46E1(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 16, "C:\\FF7\\condor\\cd_app.cpp", 127);
    if (local_4i) {
        local_4i->f00 = 1e-45f;
        local_4i->f04 = 1e-45f;
        local_4i->f08 = 6e-45f;
    }
    return local_4i;
}

/* @draft 0x005F4725 ff7 func_005F4725 */
void func_005F4725(S_0040AA70_m8 *arg0)
{
    int local_100m;
    S_00673C7E_8 *local_FCn;
    int local_F8j;
    int local_F4e[32];
    int local_74l[29];

    local_F8j = 0;
    local_FCn = (S_00673C7E_8 *)(int)local_74l;
    D_00CB0490 = arg0->f30 / 60.0;
    D_008F7A48 = 1;
    D_008F7A40 = 1;
    if (1) {
        arg0->f9A0 = 0x42c80000;
        arg0->f9A4 = 32000.0f;
        arg0->f984 = 1;
        ((int (*)(double))func_0066146A)(D_00C52008);
        func_00682A60((int *)(int)&local_100m);
        local_100m = 0x4051;
        func_00682A6E((int *)(int)&local_100m);
        local_F8j = 1;
        D_00C52010 = 0;
        func_00673C71(0x100000);
        func_00660965(0, arg0);
        func_005FA5D0(arg0);
        GetCurrentDirectoryA(256, (int)local_F4e);
        func_005FB270();
        func_005FB4DF();
        func_0073DDA3(127);
        func_005FB042();
        func_005FA665(arg0);
        func_0066014A(D_00C51FE8, D_00C51FEC, D_00C51FF0, D_00C51FF4, arg0);
        func_00673C7E(local_FCn);
        local_FCn->f00 |= 0x2000000;
        func_00673D79(4, local_FCn);
        func_005FA1F0(local_FCn, arg0);
        func_00673D06(4, local_FCn);
        func_005F76C6(arg0, local_FCn);
    }
}

/* @draft 0x005F48E1 ff7 func_005F48E1 */
void func_005F48E1(S_0040AA70_m8 *arg0)
{
    int local_1Ck[2];
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    D_00CB2434 = 9;
    D_00CB108C = 1;
    local_Cg = (int)func_00409026;
    local_8g = (int)func_00409D31;
    local_4i = (int)func_00409D79;
    local_14g = (int)func_00408EE6;
    local_10e = (int)func_00409007;
    func_006667B2((int)local_1Ck, arg0);
}

/* @draft 0x005F4930 ff7 func_005F4930 */
void func_005F4930(S_0040AA70_m8 *arg0)
{
    func_005F7788();
    func_005F3E24();
    func_005F5BB0();
    func_005FB526();
    func_005FA43F(arg0);
    D_00CB0948 = 0;
    D_00CB094C = 0;
    D_00C52010 = 1;
}

/* @draft 0x005F4973 ff7 func_005F4973 */
void func_005F4973(int arg0, int arg1, int arg2, int arg3)
{
    SetBkColor(arg3, 0xff0000);
    SetTextColor(arg3, 0xffff);
    TextOutA(arg3, arg0, arg1, arg2, lstrlenA(arg2));
}

/* @draft 0x005F49B7 ff7 func_005F49B7 */
void func_005F49B7(S_0040AA70_m8 *arg0)
{
    int local_8a;
    int local_4i;

    func_0065FE40((int)D_00CB04E0);
    local_4i = 1;
    func_0066011A(0, 1, 1, arg0);
    local_8a = func_005FD8C8((S_00663133_8 *)&D_00C53C60[0].f00, (int)D_00C52130);
    func_005F7803(local_8a);
    if (D_00CADEBC >= 4) {
        func_005F48E1(arg0);
    } else {
        func_005F4FB2(arg0);
    }
}

/* @draft 0x005F4A2C ff7 func_005F4A2C */
void func_005F4A2C(void)
{
}

/* @draft 0x005F4A31 ff7 func_005F4A31 */
void func_005F4A31(int arg0, int arg1)
{
    int local_4i;

    switch (arg0) {
    case 256:
        local_4i = arg1;
        switch (local_4i) {
        case 16:
            break;
        case 122:
            if (D_008F7A44) {
                D_008F7A44 = 0;
            } else {
                D_008F7A44 = 1;
            }
            break;
        case 123:
            if (D_00CB0958) {
                D_00CB0958 = 0;
            } else {
                D_00CB0958 = 1;
                func_005FB0AB();
            }
        }
    }
}

/* @draft 0x005F4AB3 ff7 func_005F4AB3 */
void func_005F4AB3(int arg0, int arg1)
{
    S_00428FFC_mC *local_Cb;
    int local_8;
    S_0040AA70_m8 *local_4i;

    func_0065FD91(0);
    local_4i = func_00676571();
    if (local_4i) {
        local_4i->f95C = 16;
        local_4i->f964 = 1;
        local_4i->f968 = 1;
        local_4i->f96C = 0;
        local_4i->f988 = 1;
        if (local_4i->f988) {
            local_4i->f994 = 1;
        }
        local_4i->f948 = 0;
        local_4i->f974 = 1;
        local_4i->f9A0 = 0x42c80000;
        local_4i->f9A4 = 32000.0f;
        local_4i->f984 = 1;
        ((int (*)(double))func_0066146A)(D_00C52008);
        func_00682A60((int *)(int)&local_8);
        local_8 = 0x4051;
        func_00682A6E((int *)(int)&local_8);
        local_Cb = (S_00428FFC_mC *)"APP.CFG";
        func_00699D60(local_Cb, local_4i);
        func_00675C7E(local_4i);
    }
}

/* @draft 0x005F4BCA ff7 func_005F4BCA */
void func_005F4BCA(int arg0)
{
    int unused_D4n[53];
}

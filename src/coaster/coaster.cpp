#include "game.h"

/* @draft 0x005E89E0 ff7 func_005E89E0 */
void func_005E89E0(int arg0, int arg1, int arg2, S_005E89E0_14 *arg3)
{
    int local_4i;

    ((Com17_1 *)arg3->f80)->m17((int)&local_4i);
    SetBkColor(local_4i, 0);
    SetTextColor(local_4i, 0xffff);
    TextOutA(local_4i, arg0, arg1, arg2, lstrlenA(arg2));
    ((Com26_1 *)arg3->f80)->m26(local_4i);
}

/* @draft 0x005E8A5C ff7 func_005E8A5C */
void func_005E8A5C(S_0040AA70_m8 *arg0)
{
    int local_80d[16];
    int local_40m[16];

    arg0->f99C = 45.0f;
    arg0->f9A0 = 0x41200000;
    arg0->f9A4 = 14300.0f;
    arg0->f9A8 = 0.0f;
    func_005E8B4E(arg0);
    arg0->f9AC = (float)D_008F7480 * 40.0f;
    func_0066BF60((S_005EF440_m4 *)(int)local_80d);
    func_0067C291((int)local_80d, arg0);
    func_0066BF60((S_005EF440_m4 *)(int)local_40m);
    func_0067C30C((int)local_40m, arg0);
    func_0067C37E(*(int *)((char *)arg0 + 0x99c), arg0->f9A0, *(int *)((char *)arg0 + 0x9a4), *(int *)((char *)arg0 + 0x9a8), *(int *)((char *)arg0 + 0x9ac), (float)(int)arg0->f850, (float)(int)arg0->f854, arg0);
}

/* @draft 0x005E8B4E ff7 func_005E8B4E */
void func_005E8B4E(S_0040AA70_m8 *arg0)
{
    int local_4i;

    local_4i = func_00404D80();
    switch (local_4i) {
    case 0:
        func_0066014A(0, 0, 320, 240, arg0);
        D_008F7480 = 1;
        D_008F747C = D_008F7480;
        break;
    case 1:
        func_0066014A(160, 120, 320, 240, arg0);
        D_008F7480 = 1;
        D_008F747C = D_008F7480;
        break;
    case 2:
        func_0066014A(0, 0, 640, 480, arg0);
        D_008F7480 = 2;
        D_008F747C = D_008F7480;
        break;
    default:
        func_0066014A(0, 0, 320, 240, arg0);
        D_008F7480 = 1;
        D_008F747C = D_008F7480;
    }
    D_00C30E34 = (int)arg0->f848;
    D_00C30E38 = (int)arg0->f84C;
    D_00C30DA8 = D_008F747C * 32;
}

/* @draft 0x005E8C73 ff7 func_005E8C73 */
void func_005E8C73(int arg0, int arg1, int arg2, int arg3)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_Cf = arg0;
    local_10d = arg1;
    local_14i = arg2;
    local_8f = arg3;
    func_0066022C((int)&local_14i, local_4i);
    func_006600F6(local_4i);
}

/* @draft 0x005E8CB9 ff7 func_005E8CB9 */
void func_005E8CB9(S_0040AA70_m8 *arg0)
{
    int local_4i;

    func_00661426(0);
    func_005E8A5C(arg0);
    for (local_4i = 0; local_4i < 22; local_4i++) {
        func_0066070A(local_4i, 0, arg0);
    }
    func_0066070A(15, 1, arg0);
    func_0066070A(16, 1, arg0);
    func_0066070A(9, 1, arg0);
    func_0066070A(3, 1, arg0);
    func_005E9850();
}

/* @draft 0x005E8D48 ff7 func_005E8D48 */
void func_005E8D48(S_0040AA70_m8 *arg0)
{
    func_006600F6(arg0);
    func_0066006C(arg0);
    func_006600F6(arg0);
    func_005EA7B7();
}

/* @draft 0x005E8D76 ff7 func_005E8D76 */
void func_005E8D76(void)
{
}

/* @draft 0x005E8D7B ff7 func_005E8D7B */
void func_005E8D7B(S_0040AA70_m8 *arg0)
{
    int local_1Ck[2];
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    D_00DB2026 = D_00C30DFC & 0xff;
    D_00DB2027 = D_00C30DFC >> 8 & 0xff;
    D_00CB2434 = 11;
    D_00CB108C = 1;
    local_Cg = (int)func_00409026;
    local_8g = (int)func_00409D31;
    local_4i = (int)func_00409D79;
    local_14g = (int)func_00408EE6;
    local_10e = (int)func_00409007;
    func_006667B2((int)local_1Ck, arg0);
}

/* @draft 0x005E8DEE ff7 func_005E8DEE */
void func_005E8DEE(S_0040AA70_m8 *arg0)
{
    func_005E8C73(0, 0, 0, 0x3f800000);
    if (D_00C30E0C * 4 > D_00C30F44 - 16 || D_00C30E24 == 1) {
        func_005E97FB();
        func_005E8D7B(arg0);
    } else {
        func_005E8F0B(arg0);
        func_0041A18E(arg0);
        if (func_00660990(0, arg0)) {
            func_00666863(arg0);
            func_00666880(arg0);
            func_0066689D(arg0);
            while (D_00C30D9C + 1.0f < D_00C30D98) {
                D_008F74A8 = 0;
                func_005E8FC1((int)arg0);
                D_00C30D9C += 1.0f;
            }
            D_008F74A8 = 1;
            func_005E8FC1((int)arg0);
            D_00C30D9C += 1.0f;
            func_006609BB(arg0);
        }
        func_005E8D76();
    }
}

/* @draft 0x005E8F0B ff7 func_005E8F0B */
void func_005E8F0B(S_0040AA70_m8 *arg0)
{
    float local_1Cl;
    double local_18d;
    int local_10c[2];
    int local_8f;
    int local_4i;

    if (D_008F740C) {
        func_0065FE40((int)&D_00C30D90);
        D_00C30D98 = 0.0f;
        D_00C30D9C = 0.0f;
        D_008F740C = 0;
    } else {
        func_0065FE40((int)&local_8f);
        func_0065FE70((int)&local_8f, (int)&D_00C30D90, (int)local_10c);
        local_18d = func_0065FEFD((S_0065FEFD_8 *)(int)local_10c) / arg0->f30;
        local_1Cl = local_18d * 60.0;
        if (local_1Cl >= 32.0f) {
            local_1Cl = 32.0f;
        }
        D_00C30D98 += local_1Cl;
        D_00C30D90 = local_8f;
        D_00C30D94 = local_4i;
    }
}

/* @draft 0x005E8FC1 ff7 func_005E8FC1 */
void func_005E8FC1(int arg0)
{
    func_005EE0C0();
    if (!D_00C30E10) {
        func_005E9F23((S_006613F9_8 *)D_00C30F50);
        func_005EA8E3();
        func_005EDBC9(D_00C30E18);
        func_005E9EA3();
        func_005E9DEE();
        func_005EA56D(D_00C30E1C, 5, 40, 0);
        func_005EDCF2();
        func_005EB53F();
        func_005EA740();
        if (D_00C30E18 < 0x4000) {
            D_00C30E2C = 0;
        } else {
            D_00C30E2C = 127;
        }
    } else {
        func_005EA77A();
        D_00C30E2C = 0;
        D_00C30E30 = 0;
    }
    func_005E9772();
    if (D_00C30E14) {
        func_005EA79E();
    }
}

/* @draft 0x005E9078 ff7 func_005E9078 */
void func_005E9078(void)
{
}

/* @draft 0x005E907D ff7 func_005E907D */
void func_005E907D(int arg0, int arg1)
{
    u8 local_8a;
    int local_4i;

    switch (arg0) {
    case 256:
        local_4i = arg1;
        switch (local_4i) {
    default:
        break;
    };
        break;
    case 258:
        local_8a = arg1;
    }
}

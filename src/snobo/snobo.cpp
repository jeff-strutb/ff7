#include "game.h"

/* @draft 0x00718DD0 ff7 func_00718DD0 */
void func_00718DD0(int arg0)
{
    if (D_00CB108C == 8) {
        D_00DC9C44 = 1;
    } else {
        D_00DC9C44 = 0;
    }
    func_00661426(0);
    D_00DC9218 = func_007192AF(arg0);
}

/* @draft 0x00718E12 ff7 func_00718E12 */
void func_00718E12(S_0040AA70_m8 *arg0)
{
    func_006600F6(arg0);
    func_0066006C(arg0);
    func_006600F6(arg0);
    func_007197AA();
}

/* @draft 0x00718E40 ff7 func_00718E40 */
void func_00718E40(S_0040AA70_m8 *arg0)
{
    int local_1Ck[2];
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    D_00CB2434 = 11;
    D_00CB108C = 1;
    local_Cg = (int)func_00409026;
    local_8g = (int)func_00409D31;
    local_4i = (int)func_00409D79;
    local_14g = (int)func_00408EE6;
    local_10e = (int)func_00409007;
    func_006667B2((int)local_1Ck, arg0);
}

/* @draft 0x00718E8F ff7 func_00718E8F */
void func_00718E8F(S_0040AA70_m8 *arg0)
{
    if (D_00DC9218) {
        func_00718FCF(0x3f800000, 0x3f800000, 0x3f800000, 0);
        func_0041A18E(arg0);
        if (func_00660990(0, arg0)) {
            func_00666863(arg0);
            func_00666880(arg0);
            func_00718F40(arg0);
            func_00718F94(arg0, 1);
            if (func_007199DC(arg0)) {
                func_00718E40(arg0);
            }
            func_006609BB(arg0);
        }
    } else {
        func_00718E40(arg0);
    }
}

/* @draft 0x00718F40 ff7 func_00718F40 */
void func_00718F40(S_0040AA70_m8 *arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 22; local_4i++) {
        func_0066070A(local_4i, 0, arg0);
    }
    func_0066070A(15, 1, arg0);
    func_0066070A(16, 1, arg0);
}

/* @draft 0x00718F94 ff7 func_00718F94 */
void func_00718F94(S_0040AA70_m8 *arg0, int arg1)
{
    func_0066070A(3, arg1, arg0);
    func_0066070A(2, arg1, arg0);
    func_0066070A(9, arg1, arg0);
}

/* @draft 0x00718FCF ff7 func_00718FCF */
void func_00718FCF(int arg0, int arg1, int arg2, int arg3)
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

/* @draft 0x00719015 ff7 func_00719015 */
void func_00719015(void)
{
}

/* @draft 0x0071901A ff7 func_0071901A */
void func_0071901A(void)
{
}

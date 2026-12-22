#include "game.h"

/* @draft 0x0064FDE0 ff7 func_0064FDE0 */
void func_0064FDE0(void)
{
    S_00428FFC_mC *local_4i;

    D_00D76F14 = 0;
    local_4i = func_00407720();
    func_0068E7FC((s8 *)local_4i, (u8 *)D_00D76E10);
    func_0065023D();
}

/* @draft 0x0064FE10 ff7 func_0064FE10 */
void func_0064FE10(S_0040AA70_m8 *arg0)
{
    func_006600F6(arg0);
    func_0066006C(arg0);
    func_006600F6(arg0);
    func_006505A5();
    func_0068E7FC((s8 *)D_00D76E10, 0);
}

/* @draft 0x0064FE4D ff7 func_0064FE4D */
void func_0064FE4D(S_0040AA70_m8 *arg0)
{
    int local_1Ck[2];
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    D_00CB2434 = 6;
    D_00CB108C = 1;
    local_Cg = (int)func_00409026;
    local_8g = (int)func_00409D31;
    local_4i = (int)func_00409D79;
    local_14g = (int)func_00408EE6;
    local_10e = (int)func_00409007;
    func_006667B2((int)local_1Ck, arg0);
}

/* @draft 0x0064FE9C ff7 func_0064FE9C */
void func_0064FE9C(int arg0, int arg1, int arg2, int arg3)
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

/* @draft 0x0064FEE2 ff7 func_0064FEE2 */
void func_0064FEE2(S_0040AA70_m8 *arg0)
{
    if (!D_00D76FE4) {
        func_0064FE4D(arg0);
    } else {
        D_00D76F14++;
        func_0064FE9C(0, 0, 0, 0x3f800000);
        func_0041A18E(arg0);
        func_00651CE4();
        func_00650A06(arg0);
        D_00D77038 = 0;
        D_00D77034 = D_00D77038;
        D_00D77030 = D_00D77034;
        if (D_00D77010) {
            func_0064FE4D(arg0);
        }
    }
}

/* @draft 0x0064FF77 ff7 func_0064FF77 */
void func_0064FF77(void)
{
}

/* @draft 0x0064FF7C ff7 func_0064FF7C */
void func_0064FF7C(void)
{
}

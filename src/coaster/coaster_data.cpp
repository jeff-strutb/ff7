#include "game.h"

/* @draft 0x005E90C0 ff7 func_005E90C0 */
void func_005E90C0(void)
{
    func_005E90CF();
    func_005E90E8();
}

/* @draft 0x005E90CF ff7 func_005E90CF */
void func_005E90CF(void)
{
    D_00C30DE8 = 0;
    D_00C30DF8 = 0;
}

/* @draft 0x005E90E8 ff7 func_005E90E8 */
void func_005E90E8(void)
{
    atexit((void (__cdecl *)())(int)func_005E90FA);
}

/* @draft 0x005E90FA ff7 func_005E90FA */
void func_005E90FA(void)
{
    ((Object *)&D_00C30DE8)->func_005EE6A0();
}

/* @draft 0x005E9109 ff7 func_005E9109 */
void func_005E9109(void)
{
    func_005E9113();
}

/* @draft 0x005E9113 ff7 func_005E9113 */
void func_005E9113(void)
{
    D_00C30DA8 = D_008F747C * 32;
}

/* @draft 0x005E9125 ff7 func_005E9125 */
void func_005E9125(void)
{
    int local_4i;

    D_00C30E08 = 0;
    D_00C30E10 = 0;
    func_005E9289();
    D_00C30E08 = 153;
    func_005ED860();
    func_005EF130();
    func_005EE760();
    func_005EA830();
    func_005EAAE0();
    func_005EE9C0();
    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00C4E7A0[local_4i] = (int)func_005EE83F(local_4i);
    }
    D_00C30E0C = 0;
    D_00C30E28 = 0;
    D_00C30E18 = 0x2710;
    D_00C30DFC = 0;
    D_00C30E00 = 0x28aa;
    D_00C30E04 = 0x37dc;
    D_00C30E14 = 0;
    D_00C30E24 = 0;
    D_00C30E1C = 0;
    D_00C30DE0 = 0;
    D_00C30DD8 = 0;
    D_00C30DDA = 0;
    D_00C30DDC = 0;
    D_00C30DA0 = 0;
    D_008F7410 = 127;
    D_008F7414 = 127;
    D_00C30E2C = 0;
    D_00C30E30 = 0;
    D_00C30DD4 = 0;
}

/* @draft 0x005E9248 ff7 func_005E9248 */
void func_005E9248(void)
{
    int local_4i;

    for (local_4i = 22; local_4i >= 0; local_4i--) {
        func_0073BF7B(D_008F7420[local_4i], 15);
    }
    ((Object *)&D_00C30DE8)->func_005EE63C();
}

/* @draft 0x005E9289 ff7 func_005E9289 */
void func_005E9289(void)
{
    S_0040AA70_m8 *local_8a;
    int local_4i;

    local_8a = func_00675C8B();
    func_0068E7FC((s8 *)func_00407791(), 0);
    func_00674C31("coaster.lgp", 9);
    ((Object *)&D_00C30DE8)->func_005EE590("xbinadr.bin", "xbin.bin");
    for (local_4i = 22; local_4i >= 0; local_4i--) {
        func_0073BEB3(D_008F7420[local_4i], 0);
    }
}

/* @draft 0x005E92FD ff7 func_005E92FD */
void func_005E92FD(void)
{
    func_00738215(55, 0, 127);
    D_008F7418->f00 = 162;
    D_008F7418->f04 = 0;
    func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
    D_008F7418->f00 = 42;
    D_008F7418->f04 = 64;
    D_008F7418->f08 = 375;
    func_00736F40(D_008F7418->f00, D_008F7418->f04, D_008F7418->f08, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x005E93A6 ff7 func_005E93A6 */
void func_005E93A6(void)
{
    D_008F7418->f00 = 193;
    D_008F7418->f04 = 240;
    D_008F7418->f08 = 0;
    func_00736F40(D_008F7418->f00, D_008F7418->f04, D_008F7418->f08, 0, 0, 0, 0, 0, 0);
    D_008F7418->f00 = 185;
    D_008F7418->f04 = 240;
    D_008F7418->f08 = 0;
    func_00736F40(D_008F7418->f00, D_008F7418->f04, D_008F7418->f08, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x005E9455 ff7 func_005E9455 */
void func_005E9455(s16 arg0)
{
    D_00C30DA0++;
    D_00C30DA0 = D_00C30DA0 % 2;
    if (!D_00C30DA0) {
        D_008F7418->f00 = 176;
        D_008F7418->f04 = 0;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
        D_008F7418->f00 = 40;
        D_008F7418->f04 = 64;
        D_008F7418->f08 = arg0;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, D_008F7418->f08, 0, 0, 0, 0, 0, 0);
        D_008F7418->f00 = 160;
        D_008F7418->f04 = 127;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
    }
    if (D_00C30DA0 == 1) {
        D_008F7418->f00 = 177;
        D_008F7418->f04 = 0;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
        D_008F7418->f00 = 41;
        D_008F7418->f04 = 64;
        D_008F7418->f08 = arg0;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, D_008F7418->f08, 0, 0, 0, 0, 0, 0);
        D_008F7418->f00 = 161;
        D_008F7418->f04 = 127;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* @draft 0x005E964A ff7 func_005E964A */
void func_005E964A(s16 arg0)
{
    if (!D_00C30E20 && arg0 > 0) {
        D_008F7418->f00 = 43;
        D_008F7418->f04 = 64;
        D_008F7418->f08 = 555;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, D_008F7418->f08, 0, 0, 0, 0, 0, 0);
    }
    if (arg0 > 0) {
        D_00C30E30 = arg0;
        D_008F7418->f00 = 179;
        D_008F7418->f04 = arg0;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
        D_00C30E20 = arg0;
    } else {
        D_008F7418->f00 = 43;
        D_008F7418->f04 = 64;
        D_008F7418->f08 = 0;
        func_00736F40(D_008F7418->f00, D_008F7418->f04, D_008F7418->f08, 0, 0, 0, 0, 0, 0);
        D_00C30E20 = 0;
    }
}

/* @draft 0x005E9772 ff7 func_005E9772 */
void func_005E9772(void)
{
    D_008F7418->f00 = 162;
    D_008F7418->f04 = D_00C30E2C;
    func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
    D_008F7418->f00 = 163;
    D_008F7418->f04 = D_00C30E30;
    func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x005E97FB ff7 func_005E97FB */
void func_005E97FB(void)
{
    func_00738FEB();
    D_008F7418->f00 = 184;
    D_008F7418->f04 = 0;
    func_00736F40(D_008F7418->f00, D_008F7418->f04, 0, 0, 0, 0, 0, 0, 0);
}

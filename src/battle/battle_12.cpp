#include "game.h"

/* @draft 0x00437D20 ff7 func_00437D20 */
void func_00437D20(int arg0)
{
    int local_18;
    int local_14g;
    S_00437D20_m10 *local_10e;
    int local_Cg;
    S_006EBCC3_10 *local_8g;
    int local_4i;

    func_005C8BB2(rand());
    local_4i = 0;
    for (local_Cg = 0; local_Cg < 3; local_Cg++) {
        func_006BB61B(local_Cg);
        func_005CB23C(local_Cg);
    }
    func_005CB097();
    local_8g = func_00419401(126);
    D_0099E234 = *(s8 *)local_8g;
    D_0099C720 = *(s8 *)((char *)local_8g + 1);
    func_00436E24();
    func_00436A8B();
    func_005D1640();
    for (local_Cg = 0; local_Cg < 64; local_Cg++) {
        D_0099AF3C[local_Cg].f00 = 255;
    }
    for (local_Cg = 0; local_Cg < 10; local_Cg++) {
        D_0099B13C[local_Cg].f00 = 255;
    }
    for (local_Cg = 0; local_Cg < 2; local_Cg++) {
        D_0099B18D[local_Cg].f01 = 255;
    }
    func_0043503B();
    D_0099D0A4 = -1;
    func_006CD3DC(D_0099D0A4);
    for (local_Cg = 0; local_Cg < 10; local_Cg++) {
        D_0099C78C[local_Cg].f08 = 255;
        D_0099C78C[local_Cg].f13 = 16;
    }
    func_00432F90();
    func_005CF5C0();
    func_005D1490();
    func_005D0FC0(arg0, 0);
    D_0099A080 = 0;
    func_005D0600();
    func_0043853C(D_00DB23F8);
    D_0099C3B2 = (D_00DB23FA & 0xc0) >> 6;
    for (local_Cg = 0; local_Cg < 10; local_Cg++) {
        local_10e = (S_00437D20_m10 *)(local_Cg * 104 + (int)&D_0099C78C[0].f00);
        func_00433932(local_Cg);
        if (local_10e->f08 != -1) {
            D_0099C75A |= 1 << local_Cg;
        }
    }
    D_0099C778 = arg0;
    D_0099C754 = D_00999E12;
    func_005D0C10();
    func_00432BD0();
    func_005CFD80();
    func_005D0B4F();
    func_005C88A1();
    func_00432BD0();
    func_00438365();
    func_00432B10();
    D_0099A1B8 |= 1;
    for (local_Cg = 0; local_Cg < 3; local_Cg++) {
        func_005C8C6A(local_Cg, 1);
    }
    if (D_0099C77C & 8) {
        func_0043853C(128);
        D_0099C3B2 = 0;
        for (local_Cg = 0; local_Cg < 3; local_Cg++) {
            func_005D0007(local_Cg);
        }
    } else {
        func_00436AF4();
    }
    if (D_0099C77C & 4) {
        if (!(D_0098E4B8 & 4)) {
            D_0098E4B8 |= 4;
            D_00BF7CF0[0] = -1;
        }
        D_00BF7CF4 = D_0099C780;
        local_18 = D_00BF7CF4;
        local_14g = 1 << local_18 * 6;
        for (local_Cg = 0; local_Cg < 6; local_Cg++) {
            if (D_00BF7CF0[0] & local_14g) {
                D_00BF7CF0[0] &= ~local_14g;
            } else if (D_0099C78C[local_Cg + 4].f08 != -1) {
                D_0099C78C[local_Cg + 4].f2C = *(int *)((char *)D_00BF7CF8 + local_18 * 24 + local_Cg * 4);
                if (!D_0099C78C[local_Cg + 4].f2C) {
                    D_0099C78C[local_Cg + 4].f00 |= 1;
                    D_0099C78C[local_Cg + 4].f44 |= 1;
                    D_0099C78C[local_Cg + 4].f04 &= ~0x18;
                }
            }
            local_14g *= 2;
        }
        func_00432BD0();
    }
    D_0099E214 = 1;
}

/* @draft 0x00438145 ff7 func_00438145 */
void func_00438145(int arg0)
{
    S_00438145_mC *local_Cb;
    int local_8;
    int local_4i;

    switch (D_009A0194) {
    case 0:
        local_4i = 4;
        if (D_00999F58) {
            local_4i = 0;
            func_004350A9(0, 0, 15, 0);
            func_004350A9(0, 0, 14, 0);
        }
        for (local_8 = 0; local_8 < 64; local_8++) {
            if (D_0099AF3C[local_8].f02 >= local_4i) {
                D_0099AF3C[local_8].f02 = 255;
            }
        }
        for (local_8 = 0; local_8 < 3; local_8++) {
            D_0099A468[local_8].f06 = 0;
        }
        if (D_00999F58) {
            func_005CFB65();
        }
        D_009A0194 = 1;
    case 1:
        func_005D0FC0(arg0, (int)func_00436EDA);
        if (D_0099A080) {
            D_0099A080 = 0;
            D_009A0194 = 2;
        } else {
            break;
        }
    case 2:
        func_005D0600();
        D_0099C75A = 0;
        for (local_8 = 0; local_8 < 10; local_8++) {
            local_Cb = (S_00438145_mC *)(local_8 * 104 + (int)&D_0099C78C[0].f00);
            func_00433932(local_8);
            if (local_Cb->f08 != -1) {
                D_0099C75A |= 1 << local_8;
            }
        }
        D_0099C778 = arg0;
        D_0099C754 = D_00999E12;
        func_005D0C10();
        func_00432BD0();
        func_005D0B4F();
        func_00432BD0();
        for (local_8 = 4; local_8 < 10; local_8++) {
            D_0099A1C0[local_8].f04 = (func_005C8B4C(64) + 128) * 256;
            func_005C7D20(local_8);
        }
        D_009A0194 = 0;
        D_0099E214 = 1;
        break;
    default:
        D_009A0194 = 0;
        D_0099E214 = 1;
    }
}

/* @draft 0x00438365 ff7 func_00438365 */
void func_00438365(void)
{
    int local_38h;
    int local_34;
    int local_30c;
    int local_2Ca;
    int local_28m[10];

    local_30c = 0;
    local_2Ca = D_00999F46;
    for (local_34 = 0; local_34 < 10; local_34++) {
        local_38h = 0;
        D_0099A1C0[local_34].f04 = 0;
        if (local_2Ca & 1 << local_34) {
            local_38h = func_005D188A() >> 1;
            if (local_30c < local_38h) {
                local_30c = local_38h;
            }
        }
        local_28m[local_34] = local_38h;
    }
    for (local_34 = 0; local_34 < 10; local_34++) {
        if (local_2Ca & 1 << local_34) {
            switch (D_0099C3D0) {
            case 0:
            case 5:
                local_28m[local_34] += 0xe000 - local_30c;
                break;
            case 2:
            case 4:
                if (local_34 < 4) {
                    local_28m[local_34] = 0;
                } else {
                    local_28m[local_34] += 0xf000 - local_30c;
                }
                break;
            default:
                if (local_34 < 4) {
                    local_28m[local_34] = 0xfffe;
                } else {
                    local_28m[local_34] >>= 3;
                }
            }
            if (D_0099C77C & 8) {
                if (local_34 < 3) {
                    local_28m[local_34] = 0xfffe;
                } else {
                    local_28m[local_34] = 0;
                }
            }
            D_0099A1C0[local_34].f04 = local_28m[local_34];
        }
    }
    for (local_34 = 0; local_34 < 3; local_34++) {
        D_00DABA81[local_34].f17 = D_0099A1C0[local_34].f04;
    }
}

/* @draft 0x0043853C ff7 func_0043853C */
void func_0043853C(int arg0)
{
    int local_4i;

    local_4i = 120;
    local_4i += arg0 * 8 * 60 / 256;
    D_0099C3AE = 0x10000 / (local_4i * 2);
}

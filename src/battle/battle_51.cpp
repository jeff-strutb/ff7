#include "game.h"

/* @draft 0x005DDB20 ff7 func_005DDB20 */
void func_005DDB20(void)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    S_005DDB20_m18 *local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_2C = D_0098E4BC->f00 * 68 + (int)&D_0099A1C0[0].f00;
    local_24f = D_0098E4BC->f208 * 68 + (int)&D_0099A1C0[0].f00;
    local_18b = (S_005DDB20_m18 *)(D_0098E4BC->f00 * 104 + (int)&D_0099C78C[0].f00);
    local_Cj = D_0098E4BC->f208 * 104 + (int)&D_0099C78C[0].f00;
    func_005DE2C6();
    local_4i = -1;
    if (D_0098E4BC->f234 & 1) {
        local_4i = 255;
    }
    if (D_0098E4BC->f230 & 0x63) {
        local_4i = 255;
    }
    if (D_0098E4BC->f228 & 0x2404445) {
        if (D_0098E4BC->f228 & 4) {
            D_0098E4BC->f23C |= 4;
        }
        if (D_0098E4BC->f228 & 0x40) {
            D_0098E4BC->f23C |= 0x40;
        }
        if (D_0098E4BC->f228 & 0x400000) {
            D_0098E4BC->f23C |= 0x400000;
        }
        local_4i = 255;
    }
    if (D_0098E4BC->f218 & 0x20) {
        local_4i = 255;
    }
    local_10a = func_005C7E23(D_0098E4BC->f00, local_18b->f14, 5);
    local_28h = D_0098E4BC->f260 + local_10a / 4;
    local_20g = func_005DE261(D_0098E4BC->f00);
    local_1Ch = func_005DE261(D_0098E4BC->f208);
    if (local_4i == -1) {
        local_4i = local_28h + local_20g - local_1Ch;
        local_4i = func_005DE4F2(local_4i);
    }
    if (local_4i <= 0) {
        local_4i = 1;
    }
    local_8h = func_005C8B4C(100);
    if (local_8h < D_0099C78C[D_0098E4BC->f00].f15 / 4) {
        local_4i = 255;
    } else if (D_0098E4BC->f00 >= 4 && (D_0098E4BC->f208 < 3 && local_8h < D_0099C78C[D_0098E4BC->f208].f15 / 4)) {
        local_4i = 0;
    }
    local_14p = func_005D1894();
    if (local_14p < local_4i) {
        func_005DE4AB();
    } else {
        D_0098E4BC->f218 |= 1;
    }
}

/* @draft 0x005DDDCE ff7 func_005DDDCE */
void func_005DDDCE(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = D_0098E4BC->f260;
    local_8e = D_0098E4BC->f04 - D_0099C78C[D_0098E4BC->f208].f09 / 2;
    local_Cd = func_005C8B4C(100);
    local_10i = func_005C8B4C(100) + 1;
    if (local_4i >= 255) {
    } else if (D_0098E4BC->f230 & 0x63) {
    } else if (!(D_0098E4BC->f6C & 0x200) && D_0098E4BC->f228 & 0x40000) {
    } else if (!D_0098E4BC->f80 && D_0098E4BC->f228 & 0x2004445) {
    } else {
        local_4i = func_005DE4F2(local_4i);
        if (local_Cd < D_0099C78C[D_0098E4BC->f208].f4D || local_10i >= local_4i + local_8e) {
            D_0098E4BC->f218 |= 1;
        }
    }
}

/* @draft 0x005DDEFE ff7 func_005DDEFE */
void func_005DDEFE(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_10i = D_0098E4BC->f00 * 68 + (int)&D_0099A1C0[0].f00;
    local_8e = D_0098E4BC->f208 * 68 + (int)&D_0099A1C0[0].f00;
    if (D_0098E4BC->f218 & 1) {
    } else {
        if (D_0098E4BC->fC8 & 0x40000000) {
            local_4i = 255;
        } else {
            local_4i = (D_0098E4BC->f04 + D_0099C78C[D_0098E4BC->f00].f15 - D_0099C78C[D_0098E4BC->f208].f09) / 4;
            if (D_0098E4BC->f00 < 3) {
                local_4i += D_0099A504[D_0098E4BC->f00].f05;
            }
        }
        local_Cd = func_005D1894();
        if (local_Cd <= local_4i) {
            D_0098E4BC->f220 |= 2;
        }
    }
}

/* @draft 0x005DDFFA ff7 func_005DDFFA */
void func_005DDFFA(void)
{
    if (D_0098E4BC->f3C && D_0098E4BC->f254 % D_0098E4BC->f3C) {
        D_0098E4BC->f218 |= 1;
    }
}

/* @draft 0x005DE040 ff7 func_005DE040 */
void func_005DE040(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    s16 local_8f[2];
    int local_4i;

    local_4i = 0;
    local_10d = D_0098E4BC->f208;
    for (local_Cf = 0; local_Cf < 3; local_Cf++) {
        if (D_0099A468[local_Cf].f06 == local_10d) {
            break;
        }
    }
    if (local_Cf == 3 && (local_10d >= 4 && (D_0098E4BC->f00 < 3 && (!D_0099A468[D_0098E4BC->f00].f06 && (!(D_0098E4BC->f228 & 0x400000) && (D_0099A1C0[local_10d].f02 && !(D_0098E4BC->f230 & 0x20))))))) {
        local_14i = D_0098E4BC->f04 + 50 - D_0098E4BC->f254;
        if (local_14i < 0) {
            local_14i = 0;
        }
        if (D_0098E4BC->fB8 > 1) {
            local_14i = local_14i * 4 / 5;
        }
        if (D_0098E4BC->fAC) {
            local_14i >>= 1;
        }
        if (D_0098E4BC->f230 & 2) {
            local_14i = 255;
        }
        if (D_0099A1C0[D_0098E4BC->f00].f0D == 5 && local_14i < 100) {
            local_14i = 100;
        }
        if (func_005C8B4C(100) < local_14i) {
            local_4i = 1;
        }
    }
    if (local_4i) {
        local_8f[0] = local_10d;
        local_8f[1] = 0xffff;
        if (D_0099A1C0[local_10d].f0F != 255) {
            local_8f[1] = D_0099A1C0[local_10d].f0F;
        }
        D_0099A468[D_0098E4BC->f00].f06 = local_10d;
        func_005C7CC9(D_0098E4BC->f00, 90, 1, (u16 *)(int)local_8f);
        D_0098E4BC->fE4 = -1;
    } else {
        D_0098E4BC->f218 |= 1;
    }
}

/* @draft 0x005DE25C ff7 func_005DE25C */
void func_005DE25C(void)
{
}

/* @draft 0x005DE261 ff7 func_005DE261 */
int func_005DE261(int arg0)
{
    int local_4i;

    if (arg0 < 4) {
        local_4i = D_0099C78C[arg0].f14 / 4 + D_0099C78C[arg0].f0F;
    } else {
        local_4i = D_0099C78C[arg0].f0F;
    }
    local_4i = func_005C7E23(arg0, local_4i, 4);
    return local_4i;
}

/* @draft 0x005DE2C6 ff7 func_005DE2C6 */
void func_005DE2C6(void)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = 0;
    local_10a = 0;
    local_20f = 0;
    local_8h = 1 << D_0098E4BC->f00;
    local_18e = 1 << D_0098E4BC->f208;
    local_14c = 0;
    if (D_0099C78C[D_0098E4BC->f00].f04 & 0x80) {
        local_14c |= local_8h;
    }
    if (D_0099C78C[D_0098E4BC->f208].f04 & 0x80) {
        local_14c |= local_18e;
    }
    local_4i = local_14c;
    for (local_1Cg = 0; local_1Cg < 3; local_1Cg++) {
        local_24i = D_00999F5A[local_1Cg];
        if (local_24i & local_8h) {
            local_Ci = local_1Cg;
        }
        if (local_24i & local_18e) {
            local_10a = local_1Cg;
        }
    }
    if (local_Ci == 1) {
        local_28k = 0;
        switch (local_10a) {
        case 0:
            local_28k = 1;
        case 2:
            if (local_14c & local_8h) {
                local_28k ^= 1;
            }
            if (local_28k) {
                local_14c ^= local_8h;
            }
        }
    }
    if (local_8h & local_14c) {
        local_20f ^= 1;
    }
    if (local_18e & local_14c) {
        local_20f ^= 1;
    }
    if (local_Ci != local_10a && !local_20f) {
        D_0098E4BC->f234 |= 1;
        local_14c ^= local_18e;
    }
    local_14c ^= local_4i;
    if (local_14c & local_8h) {
        D_0099C78C[D_0098E4BC->f00].f04 ^= 0x80;
    }
    if (local_14c & local_18e) {
        D_0098E4BC->f234 |= 2;
    }
}

/* @draft 0x005DE4AB ff7 func_005DE4AB */
void func_005DE4AB(void)
{
    if (D_0098E4BC->f234 & 2) {
        D_0099C78C[D_0098E4BC->f208].f04 ^= 0x80;
    }
}

/* @draft 0x005DE4F2 ff7 func_005DE4F2 */
int func_005DE4F2(int arg0)
{
    if (arg0 < 255 && D_0098E4BC->fC8 & 0x20) {
        arg0 -= arg0 * 3 / 10;
    }
    return arg0;
}

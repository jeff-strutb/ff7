#include "game.h"

/* @draft 0x005DE530 ff7 func_005DE530 */
void func_005DE530(void)
{
    D_0098E4BC->f218 |= 2;
}

/* @draft 0x005DE54F ff7 func_005DE54F */
void func_005DE54F(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    if (!(D_0098E4BC->f6C & 0x2000)) {
        D_0098E4BC->f220 |= 2;
    }
    local_10d = D_0098E4BC->f4C;
    local_4i = D_0098E4BC->f04;
    local_14i = local_4i * local_10d / 32 * ((local_4i + local_10d) / 32) + local_10d;
    local_Cf = local_14i * (512 - D_0098E4BC->f210) * D_0098E4BC->f48 / 0x2000;
    if (D_0098E4BC->f220 & 2) {
        local_Cf *= 2;
    }
    if (D_0098E4BC->fC8 & (int)D_00800000) {
        local_Cf *= 3;
        local_Cf >>= 1;
    }
    local_8f = 0;
    if (D_0099C78C[D_0098E4BC->f208].f04 & 0x40) {
        local_8f = 1;
    }
    if (D_0098E4BC->f50 & 0x20 || D_0098E4BC->f28 == 32) {
        if (D_0099C78C[D_0098E4BC->f00].f04 & 0x40) {
            local_8f = 1;
        }
    } else {
        local_8f = 0;
    }
    if (local_8f) {
        local_Cf /= 2;
    }
    if (D_0099C78C[D_0098E4BC->f208].f04 & 0x20) {
        local_Cf /= 2;
    }
    if (D_0098E4BC->f234 & 1) {
        local_Cf = local_Cf * D_0099C78C[D_0098E4BC->f208].f12 >> 3;
    }
    if (D_0098E4BC->fC8 & 0x800) {
        local_Cf >>= 2;
    }
    local_Cf = func_005DE8C8(local_Cf);
    local_Cf = func_005DE864(local_Cf, 0);
    local_Cf = func_005DE79C(local_Cf);
    if (D_0098E4BC->fC8 & 0x1000) {
        local_Cf = 0;
    }
    local_Cf = func_005DE8F8(local_Cf);
    D_0098E4BC->f214 = local_Cf;
}

/* @draft 0x005DE79C ff7 func_005DE79C */
int func_005DE79C(int arg0)
{
    if (D_0098E4BC->f6C & 4) {
        if (D_0098E4BC->f228 & 0x20000) {
            D_0098E4BC->f218 |= 0x8000;
        }
    } else if (D_0098E4BC->f228 & 0x10000) {
        D_0098E4BC->f218 |= 0x4000;
    }
    if (D_0098E4BC->f218 & 0xc000) {
        arg0 /= 2;
    }
    if (D_0098E4BC->fE8) {
        arg0 += arg0 * D_0098E4BC->fE8 / 100;
    }
    return arg0;
}

/* @draft 0x005DE864 ff7 func_005DE864 */
int func_005DE864(int arg0, int arg1)
{
    if (!arg1 && (D_0098E4BC->fB8 < 2 || D_0098E4BC->f50 & 0x80)) {
        arg1 = 1;
    }
    if (D_0098E4BC->fAC) {
        arg0 >>= 1;
    } else if (!arg1) {
        arg0 = arg0 * 2 / 3;
    }
    return arg0;
}

/* @draft 0x005DE8C8 ff7 func_005DE8C8 */
int func_005DE8C8(int arg0)
{
    if (D_0098E4BC->f228 & 0x10) {
        arg0 -= arg0 * 3 / 10;
    }
    return arg0;
}

/* @draft 0x005DE8F8 ff7 func_005DE8F8 */
int func_005DE8F8(int arg0)
{
    arg0 = arg0 * (func_005C8B11() + 0xf01) >> 12;
    if (!arg0) {
        arg0 = 1;
    }
    return arg0;
}

/* @draft 0x005DE928 ff7 func_005DE928 */
void func_005DE928(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = (D_0098E4BC->f50 & 0xc) == 4;
    local_Cb = (D_0098E4BC->f4C + D_0098E4BC->f04) * 6;
    local_8 = local_Cb * (512 - D_0098E4BC->f210) * D_0098E4BC->f48 / 0x2000;
    local_8 = func_005DE8C8(local_8);
    local_8 = func_005DE864(local_8, local_4i);
    local_8 = func_005DE79C(local_8);
    local_8 = func_005DE8F8(local_8);
    D_0098E4BC->f214 = local_8;
}

/* @draft 0x005DE9DD ff7 func_005DE9DD */
void func_005DE9DD(void)
{
    int local_4i;

    if (D_0098E4BC->f6C & 1) {
        local_4i = D_0099C78C[D_0098E4BC->f208].f2C;
    } else {
        local_4i = D_0099C78C[D_0098E4BC->f208].f28;
    }
    local_4i = local_4i * D_0098E4BC->f48 / 32;
    if (D_0098E4BC->fAC) {
        local_4i >>= 1;
    }
    D_0098E4BC->f214 = local_4i;
}

/* @draft 0x005DEA67 ff7 func_005DEA67 */
void func_005DEA67(void)
{
    int local_4i;

    if (D_0098E4BC->f6C & 1) {
        local_4i = D_0099C78C[D_0098E4BC->f208].f30;
    } else {
        local_4i = D_0099C78C[D_0098E4BC->f208].f2A;
    }
    local_4i = local_4i * D_0098E4BC->f48 / 32;
    if (D_0098E4BC->fAC) {
        local_4i >>= 1;
    }
    D_0098E4BC->f214 = local_4i;
}

/* @draft 0x005DEAF1 ff7 func_005DEAF1 */
void func_005DEAF1(void)
{
    int local_4i;

    local_4i = (D_0098E4BC->f4C + D_0098E4BC->f04) * 6 + D_0098E4BC->f48 * 22;
    local_4i = func_005DE864(local_4i, 0);
    local_4i = func_005DE79C(local_4i);
    D_0098E4BC->f214 = func_005DE8F8(local_4i);
}

/* @draft 0x005DEB55 ff7 func_005DEB55 */
void func_005DEB55(void)
{
    int local_4i;

    local_4i = D_0098E4BC->f48 * 20;
    D_0098E4BC->f214 = local_4i;
}

/* @draft 0x005DEB7A ff7 func_005DEB7A */
void func_005DEB7A(void)
{
    int local_4i;

    local_4i = D_0098E4BC->f48 * (512 - D_0098E4BC->f210) / 32;
    D_0098E4BC->f214 = func_005DE8F8(local_4i);
}

/* @draft 0x005DEBC2 ff7 func_005DEBC2 */
void func_005DEBC2(void)
{
    if (D_0098E4BC->f230 & 0x40) {
        D_0098E4BC->f230 = 1;
    } else {
        D_0098E4BC->f230 = 128;
    }
}

/* @draft 0x005DEBFA ff7 func_005DEBFA */
void func_005DEBFA(void)
{
    D_0098E4BC->f4C = D_0098E4BC->fD8 * 2;
    func_005DE54F();
}

/* @draft 0x005DEC1A ff7 func_005DEC1A */
void func_005DEC1A(void)
{
    int local_8a;
    int local_4i;

    local_4i = func_005C7FF0(D_0098E4BC->f18);
    local_8a = 0;
    if (local_4i) {
        local_8a = (D_0098E4BC->f48 + local_4i + (-1)) / local_4i;
    }
    D_0098E4BC->f214 = local_8a;
}

/* @draft 0x005DEC6B ff7 func_005DEC6B */
void func_005DEC6B(void)
{
    D_0098E4BC->f214 = D_0099A1C0[D_0098E4BC->f00].f3C;
}

/* @draft 0x005DEC8E ff7 func_005DEC8E */
void func_005DEC8E(void)
{
    D_0098E4BC->f214 = D_0099C78C[D_0098E4BC->f00].f30 - D_0099A1C0[D_0098E4BC->f00].f3C;
}

/* @draft 0x005DECC5 ff7 func_005DECC5 */
void func_005DECC5(void)
{
}

/* @draft 0x005DECCA ff7 func_005DECCA */
void func_005DECCA(void)
{
}

/* @draft 0x005DECCF ff7 func_005DECCF */
void func_005DECCF(void)
{
}

/* @draft 0x005DECD4 ff7 func_005DECD4 */
void func_005DECD4(void)
{
}

/* @draft 0x005DECD9 ff7 func_005DECD9 */
void func_005DECD9(void)
{
}

/* @draft 0x005DECDE ff7 func_005DECDE */
void func_005DECDE(void)
{
}

/* @draft 0x005DECE3 ff7 func_005DECE3 */
void func_005DECE3(void)
{
    int local_3Cn;
    int local_38h;
    int local_34g;
    int local_30e[8];
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = D_0098E4BC->f04 / 10;
    if (local_4i < 2) {
        local_4i = 2;
    }
    if (local_4i > 6) {
        local_4i = 6;
    }
    for (local_10c = 0; local_10c < 4; local_10c++) {
        D_00999F60[local_10c] = 255;
    }
    local_Ch = 0;
    for (local_10c = 0; local_10c < local_4i; local_10c++) {
        local_34g = func_005C8B4C(6);
        local_30e[local_10c] = local_34g;
        local_Ch = local_Ch + local_34g + 1;
        if (local_10c & 1) {
            D_00999F60[local_10c / 2] = local_34g * 16 | D_00999F60[local_10c / 2] & 0xf;
        } else {
            D_00999F60[local_10c / 2] = local_34g | 0xf0;
        }
        func_005C8AF0();
    }
    local_8g = 0;
    for (local_10c = 0; local_10c < 6; local_10c++) {
        local_38h = 0;
        for (local_3Cn = 0; local_3Cn < local_4i; local_3Cn++) {
            if (local_30e[local_3Cn] == local_10c) {
                local_38h++;
            }
        }
        if (local_8g < local_38h) {
            local_8g = local_38h;
        }
    }
    local_Ch *= local_8g * 100;
    D_0098E4BC->f214 = local_Ch;
}

/* @draft 0x005DEE5F ff7 func_005DEE5F */
void func_005DEE5F(void)
{
    int local_4i;

    local_4i = D_00DB1EDE + D_00DB1EDF * 256;
    D_0098E4BC->f214 = local_4i;
}

/* @draft 0x005DEE8D ff7 func_005DEE8D */
void func_005DEE8D(void)
{
    D_0098E4BC->f214 = D_0099C78C[D_0098E4BC->f208].f2C - 1;
}

/* WHAT IT DOES: Turns the play time into the number hours times 100 plus minutes and keeps it as the
 *      damage.
 * HOW: Divides the seconds by 60 and splits the minutes. Nothing in the source calls it by name.
 * Entry: nothing. Exit: nothing; the damage of the attack context is set. */
/* @implements 0x005DEEB4 ff7 func_005DEEB4 */
void func_005DEEB4(void)
{
    int local_4i;

    local_4i = D_00DB1EA0 / 60;
    D_0098E4BC->f214 = local_4i / 60 * 100 + local_4i % 60;
}

/* @draft 0x005DEEF8 ff7 func_005DEEF8 */
void func_005DEEF8(void)
{
    S_005DEF4D_m10 *local_8a;
    int local_4i;

    local_4i = 0;
    if (D_0098E4BC->f208 < 3) {
        local_8a = (S_005DEF4D_m10 *)D_0099A468[D_0098E4BC->f208].f00;
        local_4i = local_8a->f24;
    }
    D_0098E4BC->f214 = local_4i * 10;
}

/* @draft 0x005DEF4D ff7 func_005DEF4D */
void func_005DEF4D(void)
{
    S_005DEF4D_m10 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = 0;
    if (D_0098E4BC->f208 < 3) {
        local_10i = (S_005DEF4D_m10 *)D_0099A468[D_0098E4BC->f208].f00;
        for (local_8e = 0; local_8e < 8; local_8e++) {
            local_Cd = *(int *)((char *)local_10i + local_8e * 4 + 64);
            if (local_Cd != -1) {
                local_4i++;
            }
            local_Cd = *(int *)((char *)local_10i + local_8e * 4 + 96);
            if (local_Cd != -1) {
                local_4i++;
            }
        }
    }
    D_0098E4BC->f214 = local_4i * 0x457;
}

/* @flags /Od /Ob1 */
#include "game.h"

/* @draft 0x0070E3C0 ff7 func_0070E3C0 */
void func_0070E3C0(void)
{
    D_00DB1318 = 0;
}

/* @draft 0x0070E3CF ff7 func_0070E3CF */
void func_0070E3CF(S_006EBCC3_10 *arg0)
{
    D_00DC31B0 = arg0;
    D_00DC31A4 = 20;
}

/* @draft 0x0070E3E6 ff7 func_0070E3E6 */
int func_0070E3E6(void)
{
    int local_4i;

    func_0041A18E(0);
    local_4i = D_00999C90;
    D_00999C84 = 0;
    D_00999C90 = D_00999C84;
    return local_4i;
}

/* @draft 0x0070E419 ff7 func_0070E419 */
void func_0070E419(void)
{
    if (!func_006BAB30()) {
        D_00DC31DC = 0;
    }
}

/* The first set of buttons, read when D_00DB1318 is set and kept in two globals. When it is clear,
 * the value is not set. */
inline int PadReadFirst(void)
{
    int buttons;

    if (!D_00DB1318) {
    } else {
        buttons = func_0070E4A9();
        D_00999C90 = buttons;
        D_00999C84 = D_00999C90;
    }
    return buttons;
}

/* The second set of buttons, from two bytes with every bit turned over. 0 when the first byte of the
 * record is 255 or the second is not 65. */
inline int PadReadSecond(void)
{
    return D_00DC3182 != 255 && D_00DC3183 == 65 ? ~(D_00DC3185 | D_00DC3184 * 256) : 0;
}

/* WHAT IT DOES: Reads the input for the menu and puts two sets of buttons together in one value.
 * HOW: Two inline functions, one for each half. When D_00DB1318 is clear the lower half is not set and
 *      holds what was on the stack. The one caller known does not use the value.
 * Entry: nothing. Exit: the second set in the upper half, the first in the lower; D_00999C90 and
 *      D_00999C84 hold the first. */
/* @implements 0x0070E42E ff7 func_0070E42E */
int func_0070E42E(void)
{
    int unused_4m;

    return PadReadFirst() | PadReadSecond() << 16;
}

/* @draft 0x0070E4A9 ff7 func_0070E4A9 */
int func_0070E4A9(void)
{
    int local_4i;

    local_4i = 0;
    if (D_00DC31A4) {
        D_00DC31A4--;
    } else {
        if (!func_006BF9C8() || func_006BF9C8() == 1) {
            local_4i = func_0070E4EE();
        }
    }
    return local_4i;
}

/* @draft 0x0070E4EE ff7 func_0070E4EE */
int func_0070E4EE(void)
{
    int local_8a;
    u8 local_4i;

    local_8a = 0;
    if (D_00DC31DC) {
        func_0070E419();
    } else {
        local_4i = D_00DC31B0->f00;
        (*(int *)&D_00DC31B0)++;
        switch (local_4i) {
        case 0:
            D_00DC31A4 = D_00DC31B0->f00;
            (*(int *)&D_00DC31B0)++;
            D_00DC31A4 += D_00DC31B0->f00 * 256;
            (*(int *)&D_00DC31B0)++;
            break;
        case 2:
            local_8a = 0x1000;
            D_00DC31A4 = 20;
            break;
        case 3:
            local_8a = 0x4000;
            D_00DC31A4 = 20;
            break;
        case 4:
            local_8a = 0x8000;
            D_00DC31A4 = 20;
            break;
        case 5:
            local_8a = 0x2000;
            D_00DC31A4 = 20;
            break;
        case 8:
            local_8a = 128;
            D_00DC31A4 = 20;
            break;
        case 9:
            local_8a = 32;
            D_00DC31A4 = 20;
            break;
        case 6:
            local_8a = 16;
            D_00DC31A4 = 20;
            break;
        case 7:
            local_8a = 64;
            D_00DC31A4 = 20;
            break;
        case 10:
            local_8a = 8;
            D_00DC31A4 = 20;
            break;
        case 11:
            local_8a = 2;
            D_00DC31A4 = 20;
            break;
        case 12:
            local_8a = 4;
            D_00DC31A4 = 20;
            break;
        case 13:
            local_8a = 1;
            D_00DC31A4 = 20;
            break;
        case 16:
            D_00DC31B0 = func_0070E7D3(D_00DC31B0);
            D_00DC31A4 = 80;
            break;
        case 18:
            D_00DC31E0 = D_00DC31B0->f00;
            (*(int *)&D_00DC31B0)++;
            D_00DC31E0 += D_00DC31B0->f00 * 256;
            (*(int *)&D_00DC31B0)++;
            D_00DC31E4 = D_00DC31B0->f00;
            (*(int *)&D_00DC31B0)++;
            D_00DC31E4 += D_00DC31B0->f00 * 256;
            (*(int *)&D_00DC31B0)++;
            D_00DC31A4 = 60;
            break;
        case 17:
            func_006BAB8B(0, 0, 0);
            D_00DB1318 = 0;
            D_00DC31A4 = 0;
        }
    }
    return local_8a;
}

/* @draft 0x0070E7D3 ff7 func_0070E7D3 */
S_006EBCC3_10 *func_0070E7D3(S_006EBCC3_10 *arg0)
{
    int local_4i;

    D_00DC31DC = 1;
    func_006BAB8B(1, D_00DC31E0, D_00DC31E4);
    func_006BAB3C((char *)arg0, 7);
    for (local_4i = 0; local_4i < 256; local_4i++) {
        switch (arg0->f00) {
        case 250:
        case 251:
        case 252:
        case 253:
        case 254:
            (*(int *)&arg0)++;
            (*(int *)&arg0)++;
            break;
        default:
            (*(int *)&arg0)++;
        }
        if (arg0->f00 == 255) {
            (*(int *)&arg0)++;
            break;
        }
    }
    return arg0;
}

/* @draft 0x0070E879 ff7 func_0070E879 */
int func_0070E879(void)
{
    return D_00999C84;
}

/* @draft 0x0070E883 ff7 func_0070E883 */
void func_0070E883(void)
{
}

/* @draft 0x0070E888 ff7 func_0070E888 */
void func_0070E888(void)
{
    func_0070E42E();
    D_00DB52F4 = D_00999C90;
    D_00DB52F8 = D_00999C84;
}

/* @draft 0x0070E8A8 ff7 func_0070E8A8 */
void func_0070E8A8(void)
{
    D_00999C90 = 0;
}

/* @draft 0x0070E8B7 ff7 func_0070E8B7 */
void func_0070E8B7(void)
{
    D_00999C84 = 0;
}

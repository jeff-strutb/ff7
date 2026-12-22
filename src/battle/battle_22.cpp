#include "game.h"

/* @draft 0x005C80F0 ff7 func_005C80F0 */
int func_005C80F0(int arg0)
{
    D_00BF7DDC = 0;
    D_00BF7DE0 = 0;
    D_00BF7DD8 = arg0;
    return 0;
}

/* @draft 0x005C8113 ff7 func_005C8113 */
int func_005C8113(int arg0)
{
    u32 local_20k;
    int local_1Cl;
    u32 local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0;
    if (arg0) {
        D_00BF7DE0 |= 7;
    }
    for (local_8g = 0; local_8g < 3; local_8g++) {
        local_1Cl = D_00DB1818[local_8g];
        if (local_1Cl == 255) {
            D_00BF7DE0 |= 1 << local_8g;
            continue;
        }
        for (local_Ch = 0; local_Ch < 9; local_Ch++) {
            if (D_00DB1374[local_Ch].f00 == local_1Cl) {
                local_14e = D_00BF7D10[local_8g].f00;
                for (local_10c = 1; local_18g = *(int *)((char *)D_00BF7D10 + local_8g * 48 + local_10c * 4), local_10c < 11; local_10c++) {
                    if (D_00BF7CF0[local_8g] < local_18g) {
                        break;
                    }
                    local_14e = local_18g;
                }
                if (local_10c == 11) {
                    D_00BF7CF0[local_8g] = D_00BF7D00[local_8g];
                }
                if (D_00BF7DDC) {
                    if (D_00BF7D00[local_8g] > D_00BF7CF0[local_8g]) {
                        if (D_00BF7CF0[local_8g] < local_18g) {
                            local_20k = D_00BF7DD0[local_8g];
                            local_20k += local_18g - local_14e;
                            D_00BF7CF0[local_8g] += local_20k >> 8;
                            D_00BF7DD0[local_8g] = local_20k;
                        }
                        if (D_00BF7CF0[local_8g] >= local_18g) {
                            D_00BF7CF0[local_8g] = local_18g;
                            D_00BF7DD0[local_8g] = 0;
                        }
                    } else {
                        D_00BF7DE0 |= 1 << local_8g;
                        D_00BF7CF0[local_8g] = D_00BF7D00[local_8g];
                    }
                }
                if (D_00BF7DE0 & 1 << local_8g || D_00BF7DD4[local_8g] + local_10c + (-1) >= 99) {
                    D_0098F97C[local_8g].f09 = D_00DB1374[local_Ch].f01;
                    D_0098F97C[local_8g].f04 = D_00DB1374[local_Ch].f3C;
                    D_0098F97C[local_8g].f00 = D_00DB1374[local_Ch].f80;
                    D_0098F97C[local_8g].f08 = D_00DB1374[local_Ch].f21;
                } else {
                    D_0098F97C[local_8g].f09 = D_00BF7DD4[local_8g] + local_10c + (-1);
                    D_0098F97C[local_8g].f04 = D_00BF7CF0[local_8g];
                    D_0098F97C[local_8g].f00 = local_18g - D_00BF7CF0[local_8g];
                    D_0098F97C[local_8g].f08 = 0;
                    if (local_18g - local_14e) {
                        D_0098F97C[local_8g].f08 = (D_00BF7CF0[local_8g] - local_14e) * 61 / (local_18g - local_14e);
                    }
                }
                break;
            }
        }
        if (D_00BF7DD8 & 1 << local_8g) {
            D_0098F97C[local_8g].f09 = 0;
        }
    }
    D_00BF7DDC++;
    return D_00BF7DE0 != 7;
}

/* @draft 0x005C845D ff7 func_005C845D */
void func_005C845D(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    s16 local_8f;
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (D_0098F9A0[local_4i].f04 && (local_8f = D_0098F9A0[local_4i].f00) != -1) {
            local_14i = -1;
            local_Cf = D_0098F9A0[local_4i].f02;
            if (local_8f < 384) {
                for (local_10d = 0; local_10d < 320; local_10d++) {
                    if ((D_00DB181C[local_10d] & 0x1ff) == local_8f) {
                        local_Cf += D_00DB181C[local_10d] >> 9;
                        if (local_Cf > 99) {
                            local_Cf = 99;
                        }
                        D_00DB181C[local_10d] = local_8f | local_Cf * 512;
                        break;
                    }
                    if (D_00DB181C[local_10d] == 0xffff && local_14i == -1) {
                        local_14i = local_10d;
                    }
                }
                if (local_10d == 320 && local_14i != -1) {
                    D_00DB181C[local_14i] = local_8f | local_Cf * 512;
                }
            } else {
                for (local_10d = 0; local_10d < 256; local_10d++) {
                    if (D_00DB1A9C[local_10d] == -1 && (D_00DB1A9C[local_10d] = local_8f - 384, (--local_Cf) == 0)) {
                        break;
                    }
                }
            }
        }
    }
}

#pragma pack(push, 1)
/* One of the nine records at D_0098E4CA, seen as a table of three to a row. */
struct FormationSlots {
    /* 0x00 */ u8 unk00[2];
    /* 0x02 */ u8 slots[18][3];
};
#pragma pack(pop)

/* WHAT IT DOES: Reads one byte of a table of three to a row in one of the nine records at D_0098E4CA.
 * HOW: The position is split into row and column. The byte is stored with 128 added, which is taken off
 *      again.
 * Entry: index of the record, position in the table. Exit: the value, or 127 when the index is not 0 to 8. */
/* @implements 0x005C85F4 ff7 func_005C85F4 */
int func_005C85F4(int arg0, int arg1)
{
    int local_4i;

    local_4i = 127;
    if (arg0 >= 0 && arg0 < 9) {
        local_4i = ((FormationSlots *)D_0098E4CA)[arg0].slots[arg1 / 3][arg1 % 3] - 128;
    }
    return local_4i;
}

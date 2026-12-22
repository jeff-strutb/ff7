#include "game.h"

/* @draft 0x005DF3D0 ff7 func_005DF3D0 */
void func_005DF3D0(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    for (local_8 = 0; local_8 < 7; local_8++) {
        if (D_00999F60[0] == D_008F5278[local_8].f00 && (D_00999F61 == D_008F5278[local_8].f01 && D_00999F62 == D_008F5278[local_8].f02)) {
            break;
        }
    }
    if (local_8) {
        D_0098E4BC->f2C = local_8 + 104;
    } else {
        local_Cb = 4;
        for (local_8 = 0; local_8 < 4; local_8++) {
            local_Cb += func_005C8B4C(10);
            func_005C8AF0();
        }
        local_Cb += D_0098E4BC->f04 / 21;
        local_Cb /= 2;
        local_Cb -= 4;
        if (local_Cb < 0) {
            local_Cb = 0;
        }
        if (local_Cb > 15) {
            local_Cb = 15;
        }
        D_0098E4BC->f2C = local_Cb + 56;
        D_0098E4BC->f28 = 3;
    }
    D_0098E4BC->f50 = 255;
    D_0098E4BC->f98 = D_0098E4BC->f2C;
    local_4i = D_0098E4BC->f20;
    func_005CA777();
    D_0098E4BC->f20 = local_4i;
    D_0098E4BC->f38 = 0;
}

/* WHAT IT DOES: Gives the acting unit the combined values of the whole party.
 * HOW: Adds up eight attributes, HP and MP of the party slots in use. The attributes are averaged, raised
 *      by a percentage from a table and cut off at 255. The totals are cut off at the maximum values of the
 *      unit. An action is queued for every other member.
 * Entry: nothing. Exit: nothing; the record of the acting unit is changed. */
/* @implements 0x005DF547 ff7 func_005DF547 */
void func_005DF547(void)
{
    int local_44i;
    int local_40k;
    int local_3Ck;
    int local_38h;
    int local_34f;
    int local_30g;
    int local_2Cg;
    int local_28e;
    int local_24b;
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_40k = 0;
    local_44i = D_0098E4BC->f00;
    local_Ck = 0;
    local_38h = 0;
    local_3Ck = 0;
    local_8i = 0;
    local_4i = D_0099A468[local_44i].f16;
    local_34f = D_0099A468[local_44i].f14;
    for (local_30g = 0; local_30g < 8; local_30g++) {
        *(int *)((char *)&local_2Cg + local_30g * 4) = 0;
    }
    for (local_30g = 0; local_30g < 3; local_30g++) {
        if (D_0099C78C[local_30g].f08 != -1) {
            local_2Cg += D_0099C78C[local_30g].f0D;
            local_28e += D_0099C78C[local_30g].f0E;
            local_24b += D_0099C78C[local_30g].f20;
            local_20c += D_0099C78C[local_30g].f22;
            local_1Cc += D_0099C78C[local_30g].f0F;
            local_18a += D_0099C78C[local_30g].f4D;
            local_14n += D_0099C78C[local_30g].f14;
            local_10o += D_0099C78C[local_30g].f15;
            local_Ck += D_0099C78C[local_30g].f2C;
            local_38h += D_0099C78C[local_30g].f28;
            local_3Ck += D_0099C78C[local_30g].f30;
            local_8i += D_0099C78C[local_30g].f2A;
            if (local_44i != local_30g) {
                func_004350A9(2, local_30g, 19, 1 << local_30g);
            }
            D_0099C3DA |= 1 << local_30g;
            local_40k++;
        }
    }
    for (local_30g = 0; local_30g < 8; local_30g++) {
        *(int *)((char *)&local_2Cg + local_30g * 4) /= local_40k;
        *(int *)((char *)&local_2Cg + local_30g * 4) += *(int *)((char *)&local_2Cg + local_30g * 4) * D_007AD6B8[local_30g] / 100;
        if (*(int *)((char *)&local_2Cg + local_30g * 4) > 255) {
            *(int *)((char *)&local_2Cg + local_30g * 4) = 255;
        }
    }
    if (local_Ck > local_4i) {
        local_Ck = local_4i;
    }
    if (local_3Ck > local_4i) {
        local_3Ck = local_4i;
    }
    if (local_38h > local_34f) {
        local_38h = local_34f;
    }
    if (local_8i > local_34f) {
        local_8i = local_34f;
    }
    D_0099C78C[local_44i].f0D = local_2Cg;
    D_0099C78C[local_44i].f0E = local_28e;
    D_0099C78C[local_44i].f20 = local_24b;
    D_0099C78C[local_44i].f22 = local_20c;
    D_0099C78C[local_44i].f0F = local_1Cc;
    D_0099C78C[local_44i].f4D = local_18a;
    D_0099C78C[local_44i].f14 = local_14n;
    D_0099C78C[local_44i].f15 = local_10o;
    D_0099C78C[local_44i].f2C = local_Ck;
    D_0099C78C[local_44i].f28 = local_38h;
    D_0099C78C[local_44i].f30 = local_3Ck;
    D_0099C78C[local_44i].f2A = local_8i;
    func_004350A9(2, local_44i, 24, 1);
    D_0099A468[local_44i].f05 = 255;
}

/* @draft 0x005DF8CA ff7 func_005DF8CA */
void func_005DF8CA(void)
{
    int local_4i;

    local_4i = D_0098E4BC->f00;
    D_0099C78C[local_4i].f04 |= 0x10;
    D_0099C78C[local_4i].f00 &= ~0x800840;
    D_0099A1C0[local_4i].f29 |= 8;
    func_004325F7(local_4i, 0, -1, 0, 0);
    D_0099C757 = D_0098E4BC->fC0;
    switch (D_0098E4BC->fC0) {
    case 0:
        func_005C7E55(local_4i, 20, 16);
        func_005C7E55(local_4i, 50, 32);
        D_0099C78C[local_4i].f30 = D_0099C78C[local_4i].f30 * 13 / 10;
        break;
    case 1:
        func_005C7E55(local_4i, 50, 4);
        func_005C7E55(local_4i, -70, 8);
        func_005C7E55(local_4i, -20, 32);
        D_0099C78C[local_4i].f30 *= 2;
        break;
    case 2:
        func_005C7E55(local_4i, 50, 4);
        func_005C7E55(local_4i, 50, 16);
        break;
    case 3:
        func_005C7E55(local_4i, 100, 4);
        func_005C7E55(local_4i, 100, 8);
    }
    if (D_0099C78C[local_4i].f30 > D_0099A468[local_4i].f16) {
        D_0099C78C[local_4i].f30 = D_0099A468[local_4i].f16;
    }
    D_0099C78C[local_4i].f2C = D_0099C78C[local_4i].f30;
    func_00433932(local_4i);
    func_004350A9(2, local_4i, 24, 1);
}

/* @draft 0x005DFACC ff7 func_005DFACC */
void func_005DFACC(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = D_0098E4BC->fC8;
    if (func_005C7D37(D_0098E4BC->f00)) {
        local_Cb |= 2;
    }
    local_8 = func_005C7FF0(local_Cb & 0x400029a);
    local_4i = local_8;
    local_8 = func_005C7FF0(local_Cb & 0x202000);
    local_4i += local_8 * 2;
    D_0098E4BC->f214 *= local_4i + 1;
}

/* @draft 0x005DFB5E ff7 func_005DFB5E */
void func_005DFB5E(void)
{
    int local_4i;

    local_4i = 1;
    if (func_005C7D37(D_0098E4BC->f00)) {
        local_4i *= 2;
    }
    if (D_0098E4BC->fC8 & 0x200000) {
        local_4i *= 4;
    }
    D_0098E4BC->f214 *= local_4i;
}

/* @draft 0x005DFBC2 ff7 func_005DFBC2 */
void func_005DFBC2(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    S_005DEF4D_m10 *local_14e;
    int local_10c;
    u32 local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0;
    local_14e = (S_005DEF4D_m10 *)D_0099A468[D_0098E4BC->f00].f00;
    for (local_8g = 0; local_8g < 8; local_8g++) {
        local_Ch = *(int *)((char *)local_14e + local_8g * 4 + 64);
        if (local_Ch != -1) {
            local_20k = local_Ch & 0xff;
            local_1Cl = local_Ch >> 8;
            local_18g = 0;
            for (local_10c = 0; local_10c < 4; local_10c++) {
                if (*(u16 *)((char *)D_00DAF546 + local_20k * 20 + local_10c * 2 + 2) != 0xffff) {
                    local_18g = *(u16 *)((char *)D_00DAF546 + local_20k * 20 + local_10c * 2 + 2) * 100;
                }
            }
            if (local_1Cl > local_18g) {
                local_1Cl = local_18g;
            }
            local_4i += local_1Cl;
        }
    }
    D_0098E4BC->f48 = local_4i / 0x2710 * D_0098E4BC->fC4 / 16 + 1;
}

/* @draft 0x005DFCCB ff7 func_005DFCCB */
void func_005DFCCB(void)
{
    int local_8a;
    int local_4i;

    local_8a = 1;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_0099C78C[local_4i].f00 & 1) {
            local_8a++;
        }
    }
    D_0098E4BC->f214 *= local_8a;
}

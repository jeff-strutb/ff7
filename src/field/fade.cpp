#include "game.h"

/* @draft 0x0063AA10 ff7 func_0063AA10 */
void func_0063AA10(int arg0)
{
    if (arg0 == 1) {
        D_00CF1188 = arg0;
    } else {
        D_00CF1188 = 0;
    }
}

/* @draft 0x0063AA2F ff7 func_0063AA2F */
void func_0063AA2F(int arg0, int arg1, int arg2, int arg3)
{
    D_00CF118C = arg0;
    D_00CF1190 = arg1;
    D_00CF1194 = arg2;
    D_00CF1198 = arg3;
}

/* @draft 0x0063AA56 ff7 func_0063AA56 */
void func_0063AA56(S_0040AA70_m8 *arg0)
{
    int local_74d[28];
    int local_4i;

    func_00673D06(0, (S_00673C7E_8 *)(int)local_74d);
    local_4i |= 0x4000;
    D_00CF1170[0] = (int)func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_74d, 0, arg0->f910);
    D_00CF117C[0] = 0;
    func_00673D06(1, (S_00673C7E_8 *)(int)local_74d);
    D_00CF1174 = func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_74d, 0, arg0->f910);
    D_00CF1180 = 0;
    func_00673D06(2, (S_00673C7E_8 *)(int)local_74d);
    D_00CF1178 = func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_74d, 0, arg0->f910);
    D_00CF1184 = 0;
    func_0063AA2F(D_00CF0890, D_00CF0894, D_00CF0898, D_00CF089C);
}

/* @draft 0x0063AB37 ff7 func_0063AB37 */
void func_0063AB37(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00CF1170[local_4i]) {
            func_00670996((S_00428FFC_mC *)D_00CF1170[local_4i]);
            D_00CF1170[local_4i] = 0;
        }
    }
}

/* @draft 0x0063AB87 ff7 func_0063AB87 */
void func_0063AB87(S_0040AA70_m8 *arg0)
{
    if (D_00CF117C[D_00CF1188]) {
        D_00CF117C[D_00CF1188] = 0;
        func_0066093A(D_00CF1170[D_00CF1188], arg0);
    }
}

/* @draft 0x0063ABC5 ff7 func_0063ABC5 */
void func_0063ABC5(u8 arg0)
{
    int local_4i[1];

    D_00CF1164 = 0;
    D_00CF116C = 0;
    D_00CF1168 = 0;
    *(u8 *)local_4i = 0;
    *(u8 *)((char *)local_4i + 1) = 0;
    *(u8 *)((char *)local_4i + 2) = 0;
    *(u8 *)((char *)local_4i + 3) = arg0;
    D_00CF1160 = local_4i[0];
    func_006EAEBF(1, arg0);
    func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, local_4i[0], 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
    D_00CF117C[D_00CF1188] = 1;
}

/* @draft 0x0063AC56 ff7 func_0063AC56 */
void func_0063AC56(s16 arg0, s16 arg1, s16 arg2)
{
    u8 local_8i[8];

    if (arg0 == 256 && (arg1 == 256 && arg2 == 256)) {
        D_00CF11A0 = 0;
    }
    if (D_00CF1230) {
        local_8i[0] = 0;
        local_8i[1] = 0;
        local_8i[2] = 0;
        local_8i[3] = D_008FCA68[D_00CB2486];
        D_00CF1160 = *(int *)local_8i;
        func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_8i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
        D_00CF117C[0] = 1;
    } else if (!D_00CF11A0) {
        D_00CF1164 = arg0;
        D_00CF116C = arg1;
        D_00CF1168 = arg2;
        if (!D_00CF1188) {
            local_8i[0] = arg2;
            local_8i[1] = arg1;
            local_8i[2] = arg0;
            local_8i[3] = D_00CB2486 > 255 ? 255 : D_00CB2486;
            func_006EAEBF(1, D_00CB2486);
            D_00CF1160 = *(int *)local_8i;
            func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_8i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
            D_00CF117C[D_00CF1188] = 1;
        } else {
            local_8i[0] = D_00CB2486 * arg2 / 256;
            local_8i[1] = D_00CB2486 * arg1 / 256;
            local_8i[2] = D_00CB2486 * arg0 / 256;
            local_8i[3] = 128;
            D_00CF1160 = *(int *)local_8i;
            func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_8i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
            D_00CF117C[D_00CF1188] = 1;
        }
    } else {
        if (D_00CF1188 != 1) {
            arg2 = 256 - arg2;
            arg1 = 256 - arg1;
            arg0 = 256 - arg0;
            local_8i[0] = (256 - D_00CB2486 + 16) * arg2 / 256;
            local_8i[1] = (256 - D_00CB2486 + 16) * arg1 / 256;
            local_8i[2] = (256 - D_00CB2486 / 2) * arg0 / 256;
            if (D_00CF0888) {
                return;
            }
            D_008FCA60 = local_8i[2] << 16 | ~0x7fffffff | local_8i[1] * 256 | local_8i[0];
        } else {
            D_00CF1164 = arg0;
            D_00CF116C = arg1;
            D_00CF1168 = arg2;
            local_8i[0] = D_00CB2486 * arg2 / 256;
            local_8i[1] = D_00CB2486 * arg1 / 256;
            local_8i[2] = D_00CB2486 * arg0 / 256;
            func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_8i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
            D_00CF117C[D_00CF1188] = 1;
        }
        D_00CF1160 = *(int *)local_8i;
    }
}

/* @draft 0x0063B04F ff7 func_0063B04F */
void func_0063B04F(u8 arg0, u8 arg1, u8 arg2)
{
    u8 local_8i[8];

    if (!D_00CF11A4) {
        D_00CF1164 = arg0;
        D_00CF116C = arg1;
        D_00CF1168 = arg2;
        if (!D_00CF1188) {
            func_006EAEBF(1, D_00CB2486);
            local_8i[0] = arg2;
            local_8i[1] = arg1;
            local_8i[2] = arg0;
            local_8i[3] = D_00CB2486;
            func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_8i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
            D_00CF117C[D_00CF1188] = 1;
        } else {
            local_8i[0] = arg2;
            local_8i[1] = arg1;
            local_8i[2] = arg0;
            local_8i[3] = 128;
            func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_8i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
            D_00CF117C[D_00CF1188] = 1;
        }
        D_00CF1160 = *(int *)local_8i;
    } else {
        local_8i[0] = arg2;
        local_8i[1] = arg1;
        local_8i[2] = arg0;
        local_8i[3] = 128;
        if (D_00CF1188 != 1) {
            if (D_00CF0888) {
                return;
            }
            D_008FCA60 = 256 - local_8i[2] << 16 | ~0x7fffffff | (256 - local_8i[1]) * 256 | 256 - local_8i[0];
        } else {
            D_00CF1164 = arg0;
            D_00CF116C = arg1;
            D_00CF1168 = arg2;
            func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_8i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
            D_00CF117C[D_00CF1188] = 1;
        }
        D_00CF1160 = *(int *)local_8i;
    }
}

/* @draft 0x0063B254 ff7 func_0063B254 */
void func_0063B254(void)
{
    D_00CB2470 = 0;
    D_00CB2486 -= D_00CB2488;
    if (D_00CB2486 <= 0 || D_00CB2CE8 == 1) {
        D_00CB2484 = 0;
        D_00CB2486 = 0;
    }
}

/* @draft 0x0063B29C ff7 func_0063B29C */
void func_0063B29C(void)
{
    D_00CB2470 = 0;
    D_00CB2486 += D_00CB2488;
    if (D_00CB2486 >= 256) {
        D_00CB2486 = 255;
    }
}

/* @draft 0x0063B2D3 ff7 func_0063B2D3 */
s16 func_0063B2D3(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    s16 local_4i;

    local_4i = arg1 - arg0;
    arg0 += local_4i * arg2 / arg3;
    return arg0;
}

/* @draft 0x0063B30A ff7 func_0063B30A */
void func_0063B30A(void)
{
    u8 local_4i[4];

    D_00CB2470 = 0;
    D_00CB2486++;
    if (D_00CB2486 >= D_00CB2488) {
        D_00CB2490 = D_00CB2496;
        D_00CB2492 = D_00CB2498;
        D_00CB2494 = D_00CB249A;
        D_00CB2486 = D_00CB2488;
    }
    D_00CB248A = func_0063B2D3(D_00CB2490, D_00CB2496, D_00CB2486, D_00CB2488);
    D_00CB248C = func_0063B2D3(D_00CB2492, D_00CB2498, D_00CB2486, D_00CB2488);
    D_00CB248E = func_0063B2D3(D_00CB2494, D_00CB249A, D_00CB2486, D_00CB2488);
    local_4i[0] = D_00CB248E;
    local_4i[1] = D_00CB248C;
    local_4i[2] = D_00CB248A;
    local_4i[3] = 255;
    D_00CF1164 = D_00CB248A;
    D_00CF116C = D_00CB248C;
    D_00CF1168 = D_00CB248E;
    func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_4i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
    D_00CF117C[D_00CF1188] = 1;
}

/* WHAT IT DOES: Moves the field's colour fade on by one step.
 * HOW: Each of the three colours goes from its start to its goal by the step count. In one mode a rectangle over the
 *      screen gets the first colour as its transparency, in the other D_008FCA60 gets the inverse colour.
 * Entry: nothing. Exit: nothing; D_00CB2486 to D_00CB2494 hold the state of the fade. */
/* @implements 0x0063B482 ff7 func_0063B482 */
void func_0063B482(void)
{
    u8 local_4i[4];

    D_00CB2470 = 0;
    D_00CB2486++;
    if (D_00CB2486 >= D_00CB2488) {
        D_00CB2490 = D_00CB2496;
        D_00CB2492 = D_00CB2498;
        D_00CB2494 = D_00CB249A;
        D_00CB2486 = D_00CB2488;
    }
    D_00CB248A = func_0063B2D3(D_00CB2490, D_00CB2496, D_00CB2486, D_00CB2488);
    D_00CB248C = func_0063B2D3(D_00CB2492, D_00CB2498, D_00CB2486, D_00CB2488);
    D_00CB248E = func_0063B2D3(D_00CB2494, D_00CB249A, D_00CB2486, D_00CB2488);
    local_4i[0] = D_00CB248E;
    local_4i[1] = D_00CB248C;
    local_4i[2] = D_00CB248A;
    local_4i[3] = 255;
    if (D_00CF0888) {
        local_4i[0] = 0;
        local_4i[1] = 0;
        local_4i[2] = 0;
        local_4i[3] = D_00CB248A;
        func_006716A4(D_00CF118C, D_00CF1190, D_00CF1194, D_00CF1198, *(int *)local_4i, 0, 0x358637bd, (S_00428FFC_mC *)D_00CF1170[D_00CF1188]);
        D_00CF117C[D_00CF1188] = 1;
    } else {
        D_008FCA60 = 255 - local_4i[2] << 16 | ~0xffffff | (255 - local_4i[1]) * 256 | 255 - local_4i[0];
    }
}

/* @draft 0x0063B63B ff7 func_0063B63B */
void func_0063B63B(void)
{
    switch (D_00CB2484) {
    case 0:
        D_00CF1230 = 0;
        if (D_00CB2439 == 1 && D_008FCA60 == -0x1000000) {
            D_00CF122C = 3;
            break;
        }
        D_00CF11A0 = 0;
        D_00CF11A4 = 0;
        D_008FCA60 = -0x7f000001;
        D_00CF1162 = 255;
        D_00CB2470 = 0;
        D_00CB2490 = 0;
        D_00CB2492 = 0;
        D_00CB2494 = 0;
        func_006EAEBF(0, 0);
        break;
    case 1:
        func_0063AA10(2);
        func_0063B254();
        func_0063AC56(256 - D_00CB248A, 256 - D_00CB248C, 256 - D_00CB248E);
        break;
    case 2:
        D_00CF1230 = 0;
        func_0063AA10(2);
        func_0063B29C();
        func_0063AC56(256 - D_00CB248A, 256 - D_00CB248C, 256 - D_00CB248E);
        break;
    case 7:
        D_00CF1230 = 0;
        func_0063AA10(2);
        func_0063B254();
        func_0063B04F(256 - D_00CB248A, 256 - D_00CB248C, 256 - D_00CB248E);
        break;
    case 8:
        D_00CF1230 = 0;
        func_0063AA10(2);
        func_0063B29C();
        func_0063B04F(256 - D_00CB248A, 256 - D_00CB248C, 256 - D_00CB248E);
        break;
    case 3:
        D_00CF1230 = 0;
        D_00CB2486++;
        if (D_00CB2486 == 34) {
            D_00CB2484 = 0;
            D_00CB1ED8 = 0;
        } else {
            func_0063AA10(2);
            func_0063ABC5(D_00CB2486 * 255 / 34);
        }
        break;
    case 13:
        D_00CF1230 = 0;
        D_00CB2486++;
        if (D_00CB2486 == 18) {
            D_00CB2484 = 0;
            D_00CB1ED8 = 0;
        } else {
            func_0063AA10(2);
            func_0063ABC5(D_00CB2486 * 255 / 18);
        }
        break;
    case 4:
        D_00CF1230 = 0;
        D_00CB2470 = 1;
        break;
    case 5:
        D_00CF1230 = 0;
        func_0063AA10(1);
        func_0063B254();
        func_0063AC56(D_00CB248A, D_00CB248C, D_00CB248E);
        break;
    case 6:
        D_00CF1230 = 0;
        D_00CB2470 = 0;
        func_0063AA10(1);
        func_0063B29C();
        func_0063AC56(D_00CB248A, D_00CB248C, D_00CB248E);
        break;
    case 9:
        D_00CF1230 = 0;
        func_0063AA10(1);
        func_0063B254();
        ((int (*)(s16, s16, s16))func_0063B04F)(D_00CB248A, D_00CB248C, D_00CB248E);
        break;
    case 10:
        D_00CF1230 = 0;
        D_00CB2470 = 0;
        func_0063AA10(1);
        func_0063B29C();
        ((int (*)(s16, s16, s16))func_0063B04F)(D_00CB248A, D_00CB248C, D_00CB248E);
        break;
    case 11:
        D_00CF1230 = 0;
        func_0063AA10(1);
        func_0063B30A();
        break;
    case 12:
        D_00CF1230 = 0;
        func_0063AA10(2);
        func_0063B482();
    }
}

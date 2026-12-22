#include "game.h"

#pragma pack(push, 1)
/* The script interpreter's working record at D_00C309E0, seen by operand. */
struct OperandState {
    /* 0x00 */ int unk00[10];
    /* 0x28 */ u16 mask[2];
    /* 0x2C */ int value[2][10];
    /* 0x7C */ u8 stack[1];
};
#pragma pack(pop)

/* @draft 0x005D7C60 ff7 func_005D7C60 */
void func_005D7C60(int arg0, int arg1, int arg2, int arg3)
{
    u8 local_10i;
    int *local_Cd;
    s16 *local_8e;
    u8 *local_4i;

    arg2 = func_005D7D62(arg0, arg2, (int *)(int)&local_Cd);
    switch (arg1) {
    case 0:
        local_4i = (u8 *)local_Cd;
        *(int *)&local_4i += arg2 >> 3;
        local_10i = 1 << (arg2 & 7);
        *local_4i &= ~local_10i;
        if (arg3) {
            *local_4i |= local_10i;
        }
        break;
    case 1:
        local_4i = (u8 *)local_Cd;
        *(int *)&local_4i += arg2 / 8;
        *local_4i = arg3;
        break;
    case 2:
        local_8e = (s16 *)local_Cd;
        *(int *)&local_8e += arg2 / 16 * 2;
        *local_8e = arg3;
        break;
    case 3:
        *(int *)&local_Cd += arg2 / 32 * 4;
        *local_Cd = arg3;
    }
}

/* @draft 0x005D7D62 ff7 func_005D7D62 */
int func_005D7D62(int arg0, int arg1, int *arg2)
{
    int local_4i;

    local_4i = arg1;
    if (local_4i < 0x2000) {
        *arg2 = arg0 * 128 + (int)&D_0099CB9C[0].f00;
    } else if (local_4i < 0x4000) {
        *arg2 = (int)&D_0099C750;
        local_4i -= 0x2000;
    } else {
        *arg2 = arg0 * 104 + (int)&D_0099C78C[0].f00;
        local_4i -= 0x4000;
    }
    return local_4i;
}

/* @draft 0x005D7DCC ff7 func_005D7DCC */
int func_005D7DCC(int arg0, int arg1, int arg2)
{
    int *local_10i;
    int local_Cd;
    u16 *local_8e;
    u8 *local_4i;

    arg2 = func_005D7D62(arg0, arg2, (int *)(int)&local_10i);
    switch (arg1) {
    case 0:
        local_4i = (u8 *)local_10i;
        local_Cd = local_4i[(arg2 >> 3)] & 1 << (arg2 & 7) ? 1 : 0;
        break;
    case 1:
        local_4i = (u8 *)local_10i;
        local_Cd = local_4i[(arg2 >> 3)];
        break;
    case 2:
        local_8e = (u16 *)local_10i;
        local_Cd = local_8e[(arg2 >> 4)];
        break;
    case 3:
        local_Cd = local_10i[(arg2 >> 5)];
    }
    return local_Cd;
}

/* WHAT IT DOES: Spreads the value of a script operand of kind 2 over all ten units.
 * HOW: Takes the value of the first unit in the mask of the operand, 0 if the mask is empty, writes it for
 *      all ten and sets the whole mask.
 * Entry: which operand, 0 or 1. Exit: 1 when the operand was of that kind, otherwise 0. */
/* @implements 0x005D7E86 ff7 func_005D7E86 */
int func_005D7E86(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    if (*(int *)((char *)D_00C309E0 + arg0 * 4 + 24) == 2) {
        local_Cb = 0;
        for (local_8 = 0; local_8 < 10; local_8++) {
            if (1 << local_8 & *(u16 *)((char *)D_00C309E0 + arg0 * 2 + 40)) {
                local_Cb = ((OperandState *)D_00C309E0)->value[arg0][local_8];
                break;
            }
        }
        *(s16 *)((char *)D_00C309E0 + arg0 * 2 + 40) = 0x3ff;
        for (local_8 = 0; local_8 < 10; local_8++) {
            ((OperandState *)D_00C309E0)->value[arg0][local_8] = local_Cb;
        }
        local_4i = 1;
    }
    return local_4i;
}

/* WHAT IT DOES: Runs a battle AI script to its end.
 * HOW: A stack machine. The high half of each opcode selects a group: loads, constants, arithmetic,
 *      compares, logic, jumps, bit masks, actions, and a group that skips a text and takes its values off
 *      the stack. Operands go into one of two places, each with a value for every one of the ten units and
 *      a mask.
 * Entry: the unit that runs it, the script, the slot for a result or a value below 0. Exit: nothing; the
 *      shared script record is changed. */
/* @implements 0x005D7F54 ff7 func_005D7F54 */
void func_005D7F54(int arg0, u8 *arg1, int arg2)
{
    int local_1B4e;
    int local_1B0g;
    int local_1ACj[17];
    int local_168j;
    int unused_164j[64];
    int local_64h;
    int local_60h;
    u8 local_5Ch;
    int local_58e;
    int local_54f;
    int local_50f;
    int local_4Cf;
    u32 local_48c;
    int local_44d;
    u16 local_40e;
    int local_3Ce;
    u32 local_38b;
    u16 local_34c;
    int local_30p;
    int local_2Cc;
    int local_28a;
    int local_24a;
    int local_20n;
    int local_1Ca;
    int local_18o;
    int local_14o;
    int local_10l;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_4i = 0;
    D_00C309E4 = arg1;
    D_00C309E0 = (P_00C309E0 *)D_0098E4BC;
    D_00C309E0->f00 = arg0;
    D_00C309E0->f04 = 0;
    D_00C309E0->f08 = 512;
    while (!local_4i) {
        D_00C309E0->f0C = D_00C309E4[D_00C309E0->f04];
        D_00C309E0->f04++;
        D_00C309E0->f10 = D_00C309E0->f0C & 0xf;
        D_00C309E0->f14 = D_00C309E0->f0C >> 4;
        switch ((u32)D_00C309E0->f14) {
        case 0:
            local_8i = func_005D8DD3();
            if (local_8i >= 0x4000) {
                for (local_Ck = 0; local_Ck < 10; local_Ck++) {
                    *(int *)((char *)D_00C309E0 + local_Ck * 4 + 44) = func_005D7DCC(local_Ck, D_00C309E0->f0C, local_8i);
                }
                D_00C309E0->f28 = 0x3ff;
                func_005D8E3F(D_00C309E0->f10 + 32);
            } else {
                D_00C309E0->f2C = func_005D7DCC(D_00C309E0->f00, D_00C309E0->f0C, local_8i);
                func_005D8E3F(D_00C309E0->f0C);
            }
            break;
        case 1:
            D_00C309E0->f2C = func_005D8DD3();
            func_005D8E3F(D_00C309E0->f0C);
            break;
        case 3:
            D_00C309E0->f24 = 0;
            D_00C309E0->f1C = 0;
            D_00C309E0->f2A = 0x3ff;
            if (D_00C309E0->f10 != 7) {
                func_005D9009(1);
            }
            func_005D9009(0);
            for (local_14o = 0; local_14o < 10; local_14o++) {
                if (D_00C309E0->f28 & D_00C309E0->f2A & 1 << local_14o) {
                    *(int *)((char *)D_00C309E0 + local_14o * 4 + 44) = func_005D928D(local_14o, local_14o);
                }
            }
            local_10l = D_00C309E0->f20 > D_00C309E0->f24 ? D_00C309E0->f20 : D_00C309E0->f24;
            if (D_00C309E0->f18 || D_00C309E0->f1C) {
                local_10l |= 0x20;
                D_00C309E0->f28 &= D_00C309E0->f2A;
            }
            func_005D8E3F(local_10l);
            break;
        case 4:
            local_18o = 0;
            func_005D9009(1);
            func_005D9009(0);
            for (local_1Ca = 0; local_1Ca < 10; local_1Ca++) {
                if (D_00C309E0->f28 & D_00C309E0->f2A & 1 << local_1Ca && func_005D935F(local_1Ca, local_1Ca)) {
                    local_18o |= 1 << local_1Ca;
                }
            }
            if (!D_00C309E0->f18 && !D_00C309E0->f1C) {
                D_00C309E0->f2C = local_18o != 0;
                func_005D8E3F(0);
            } else {
                D_00C309E0->f2C = local_18o;
                func_005D8E3F(2);
            }
            break;
        case 5:
            switch (D_00C309E0->f10) {
            case 0:
                func_005D9009(1);
                func_005D9009(0);
                D_00C309E0->f2C = func_005D9433(1) & func_005D9433(0);
                func_005D8E3F(0);
                break;
            case 1:
                func_005D9009(1);
                func_005D9009(0);
                D_00C309E0->f2C = func_005D9433(1) | func_005D9433(0);
                func_005D8E3F(0);
                break;
            case 2:
                func_005D9009(0);
                D_00C309E0->f2C = !func_005D9433(0);
                func_005D8E3F(0);
            }
            break;
        case 6:
            local_20n = 0;
            D_00C309E0->f2C = 0;
            switch (D_00C309E0->f10) {
            case 2:
                D_00C309E0->f2C |= D_00C309E4[D_00C309E0->f04 + 2] << 16;
                local_20n++;
            case 1:
                D_00C309E0->f2C |= D_00C309E4[D_00C309E0->f04 + 1] * 256;
                local_20n++;
            case 0:
                D_00C309E0->f2C |= D_00C309E4[D_00C309E0->f04];
                D_00C309E0->f04 = D_00C309E0->f04 + local_20n + 1;
                func_005D8E3F(D_008F51D8[local_20n]);
            }
            break;
        case 7:
            switch ((u32)D_00C309E0->f10) {
            case 0:
                local_24a = func_005D8DD3();
                func_005D9009(0);
                func_005D7E86(0);
                if (!D_00C309E0->f2C) {
                    D_00C309E0->f04 = local_24a;
                }
                break;
            case 1:
                local_28a = func_005D8DD3();
                func_005D9009(1);
                func_005D7E86(1);
                func_005D925B(0);
                func_005D7E86(0);
                if (D_00C309E0->f2C != D_00C309E0->f54) {
                    D_00C309E0->f04 = local_28a;
                }
                break;
            case 2:
                D_00C309E0->f04 = func_005D8DD3();
                break;
            case 3:
                local_4i = 1;
                break;
            case 4:
                func_005D9009(0);
                break;
            case 5:
                func_005D9009(0);
                if (arg2 >= 0) {
                    func_005C8AD5(arg2, D_00C309E0->f2C);
                }
            }
            break;
        case 8:
            switch ((u32)D_00C309E0->f10) {
            case 0:
                func_005D925B(0);
                if (D_00C309E0->f18 != 1) {
                    local_2Cc = func_005D9009(0);
                    func_005D9009(1);
                    D_00C309E0->f28 &= D_00C309E0->f54;
                    func_005D8E3F(local_2Cc);
                }
                break;
            case 2:
                func_005D9009(0);
                D_00C309E0->f2C = func_005D1914(D_00C309E0->f2C);
                func_005D8E3F(2);
                break;
            case 1:
                D_00C309E0->f2C = func_005D188A();
                func_005D8E3F(2);
                break;
            case 3:
                local_30p = 1;
                func_005D9009(0);
                if (func_005D7E86(0)) {
                    local_30p = D_00C309E0->f20;
                } else {
                    D_00C309E0->f2C = func_005D18D0(D_00C309E0->f2C & 0x3ff);
                }
                func_005D8E3F(local_30p);
                break;
            case 4:
                local_38b = 0;
                local_34c = 0;
                func_005D9009(0);
                for (local_3Ce = 0; local_3Ce < 10; local_3Ce++) {
                    if (D_00C309E0->f28 & 1 << local_3Ce) {
                        if (*(int *)((char *)D_00C309E0 + local_3Ce * 4 + 44) == local_38b) {
                            local_34c |= 1 << local_3Ce;
                        } else if (*(int *)((char *)D_00C309E0 + local_3Ce * 4 + 44) > local_38b) {
                            local_38b = *(int *)((char *)D_00C309E0 + local_3Ce * 4 + 44);
                            local_34c = 1 << local_3Ce;
                        }
                    }
                }
                D_00C309E0->f2C = local_34c;
                func_005D8E3F(2);
                break;
            case 5:
                local_48c = 0xffffff;
                local_40e = 0;
                func_005D9009(0);
                for (local_44d = 0; local_44d < 10; local_44d++) {
                    if (D_00C309E0->f28 & 1 << local_44d) {
                        if (*(int *)((char *)D_00C309E0 + local_44d * 4 + 44) == local_48c) {
                            local_40e |= 1 << local_44d;
                        } else if (*(int *)((char *)D_00C309E0 + local_44d * 4 + 44) < local_48c) {
                            local_48c = *(int *)((char *)D_00C309E0 + local_44d * 4 + 44);
                            local_40e = 1 << local_44d;
                        }
                    }
                }
                D_00C309E0->f2C = local_40e;
                func_005D8E3F(2);
                break;
            case 6:
                func_005D9009(0);
                D_00C309E0->f2C = func_005D96CB(D_00C309E0->f2C);
                func_005D8E3F(2);
                break;
            case 7:
                func_005D9009(0);
                D_00C309E0->f2C = 1 << D_00C309E0->f2C;
                func_005D8E3F(2);
            }
            break;
        case 9:
            switch ((u32)D_00C309E0->f10) {
            case 0:
                func_005D9009(0);
                func_005D7E86(0);
                func_005D9009(1);
                local_4Cf = D_00C309E0->f24;
                if (D_00C309E0->f54 >= 0x4000) {
                    local_50f = D_00C309E0->f54;
                    func_005D9009(1);
                    local_58e = func_005D7DCC(D_00C309E0->f00, D_00C309E0->f24, D_00C309E0->f54);
                    for (local_54f = 0; local_54f < 10; local_54f++) {
                        if (1 << local_54f & local_58e) {
                            func_005D7C60(local_54f, local_4Cf, local_50f, D_00C309E0->f2C);
                        }
                    }
                } else {
                    func_005D7C60(D_00C309E0->f00, local_4Cf, D_00C309E0->f54, D_00C309E0->f2C);
                }
                break;
            case 1:
                func_005D9009(0);
                break;
            case 2:
                func_005D9009(1);
                func_005D9009(0);
                func_005D960C(func_005C7FB1(D_0099C75C), D_00C309E0->f2C, D_00C309E0->f54);
                break;
            case 3:
                func_005D960C(D_00C309E0->f00, 33, func_0041D17A((S_006EBCC3_10 *)((int)D_00C309E4 + D_00C309E0->f04), (u16 *)D_0099C784) + 256);
                while ((local_5Ch = D_00C309E4[D_00C309E0->f04++]) != 255) {
                    if (local_5Ch >= 234 && local_5Ch < 242) {
                        D_00C309E0->f04 += 2;
                    }
                }
                break;
            case 4:
                func_005D9009(1);
                func_005D9009(0);
                for (local_64h = 0; local_64h < 10; local_64h++) {
                    if (D_00C309E0->f54 & 1 << local_64h) {
                        for (local_60h = 0; local_60h < 10; local_60h++) {
                            if (D_00C309E0->f2C & 1 << local_60h) {
                                func_005D9745(local_60h, local_64h);
                            }
                        }
                        break;
                    }
                }
                break;
            case 5:
                func_005D9009(1);
                func_005D9009(0);
                func_005D9709(D_00C309E0->f2C, D_00C309E0->f54);
                break;
            case 6:
                func_005D9009(1);
                func_005D9009(0);
                func_00433763(D_00C309E0->f2C, D_00C309E0->f54, 0);
            }
            break;
        case 10:
            switch (D_00C309E0->f10) {
            case 0:
                local_168j = D_00C309E4[D_00C309E0->f04];
                D_00C309E0->f04++;
                local_1B0g = (int)D_00C309E4 + D_00C309E0->f04;
                while (D_00C309E4[D_00C309E0->f04++]) {
                }
                for (local_1B4e = 0; local_1B4e < local_168j; local_1B4e++) {
                    func_005D9009(0);
                    func_005D7E86(0);
                    local_1ACj[local_1B4e] = D_00C309E0->f2C;
                }
                break;
            case 1:
                func_005D9009(1);
                func_005D9009(0);
            }
        }
    }
}

/* @draft 0x005D8DD3 ff7 func_005D8DD3 */
u16 func_005D8DD3(void)
{
    s16 local_4i;

    local_4i = D_00C309E4[D_00C309E0->f04];
    D_00C309E0->f04++;
    local_4i |= D_00C309E4[D_00C309E0->f04] * 256;
    D_00C309E0->f04++;
    return local_4i;
}

/* @draft 0x005D8E3F ff7 func_005D8E3F */
void func_005D8E3F(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = arg0 >> 4;
    local_4i = arg0 & 0xf;
    switch (local_8) {
    case 0:
        func_005D8F37(local_4i, D_00C309E0->f2C);
        break;
    case 1:
        func_005D8F37(2, D_00C309E0->f2C);
        break;
    case 2:
        for (local_Cb = 10; local_Cb > 0; local_Cb--) {
            if (1 << local_Cb - 1 & D_00C309E0->f28) {
                func_005D8F37(local_4i, *(int *)((char *)D_00C309E0 + local_Cb * 4 + 40));
            }
        }
        func_005D8F37(2, D_00C309E0->f28);
    }
    D_00C309E0->f08--;
    *(u8 *)((char *)D_00C309E0 + D_00C309E0->f08 + 124) = arg0;
}

/* WHAT IT DOES: Pushes a value of one, two or three bytes on the stack of the battle script.
 * HOW: The cases fall through. Each byte goes on the stack low byte first and the value is shifted down.
 * Entry: the type, which gives the size, and the value. Exit: nothing; the stack pointer is moved. */
/* @implements 0x005D8F37 ff7 func_005D8F37 */
void func_005D8F37(int arg0, int arg1)
{
    switch ((u32)arg0) {
    case 3:
        ((OperandState *)D_00C309E0)->stack[--D_00C309E0->f08] = arg1 & 0xff;
        arg1 = (u32)arg1 >> 8;
    case 2:
        ((OperandState *)D_00C309E0)->stack[--D_00C309E0->f08] = arg1 & 0xff;
        arg1 = (u32)arg1 >> 8;
    case 0:
    case 1:
        ((OperandState *)D_00C309E0)->stack[--D_00C309E0->f08] = arg1 & 0xff;
    }
}

/* WHAT IT DOES: Pops one operand of the battle script into operand place 0 or 1.
 * HOW: The type byte holds the kind and the size. Kind 0 is one value for all ten units, kind 1 is an
 *      address, kind 2 is a mask followed by a value for each unit in it.
 * Entry: which operand place. Exit: the type byte. */
/* @implements 0x005D9009 ff7 func_005D9009 */
int func_005D9009(int arg0)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_8f = *(u8 *)((char *)D_00C309E0 + D_00C309E0->f08 + 124);
    D_00C309E0->f08++;
    local_10d = local_8f >> 4;
    local_Cf = local_8f & 0xf;
    *(int *)((char *)D_00C309E0 + arg0 * 4 + 24) = local_10d;
    *(int *)((char *)D_00C309E0 + arg0 * 4 + 32) = local_Cf;
    switch (local_10d) {
    case 0:
        *(s16 *)((char *)D_00C309E0 + arg0 * 2 + 40) = 0x3ff;
        local_4i = func_005D9178(local_Cf);
        for (local_14i = 0; local_14i < 10; local_14i++) {
            ((OperandState *)D_00C309E0)->value[arg0][local_14i] = local_4i;
        }
        break;
    case 1:
        *(int *)((char *)D_00C309E0 + arg0 * 40 + 44) = func_005D9178(2);
        break;
    case 2:
        *(s16 *)((char *)D_00C309E0 + arg0 * 2 + 40) = func_005D9178(2);
        for (local_14i = 0; local_14i < 10; local_14i++) {
            if (1 << local_14i & *(u16 *)((char *)D_00C309E0 + arg0 * 2 + 40)) {
                ((OperandState *)D_00C309E0)->value[arg0][local_14i] = func_005D9178(local_Cf);
            }
        }
    }
    return local_8f;
}

/* @draft 0x005D9178 ff7 func_005D9178 */
int func_005D9178(int arg0)
{
    int local_4i;

    local_4i = 0;
    switch (arg0) {
    case 3:
        local_4i |= *(u8 *)((char *)D_00C309E0 + D_00C309E0->f08 + 124);
        D_00C309E0->f08++;
    case 2:
        local_4i *= 256;
        local_4i |= *(u8 *)((char *)D_00C309E0 + D_00C309E0->f08 + 124);
        D_00C309E0->f08++;
    case 0:
    case 1:
        local_4i *= 256;
        local_4i |= *(u8 *)((char *)D_00C309E0 + D_00C309E0->f08 + 124);
        D_00C309E0->f08++;
    }
    return local_4i;
}

/* @draft 0x005D925B ff7 func_005D925B */
int func_005D925B(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = D_00C309E0->f08;
    local_4i = func_005D9009(arg0);
    D_00C309E0->f08 = local_8a;
    return local_4i;
}

/* @draft 0x005D928D ff7 func_005D928D */
int func_005D928D(int arg0, int arg1)
{
    int local_Cb;
    u32 local_8;
    int local_4i;

    local_4i = 0;
    local_8 = *(int *)((char *)D_00C309E0 + arg0 * 4 + 44);
    local_Cb = *(int *)((char *)D_00C309E0 + arg1 * 4 + 84);
    switch (D_00C309E0->f0C) {
    case 48:
        local_4i = local_8 + local_Cb;
        break;
    case 49:
        local_4i = local_8 - local_Cb;
        break;
    case 50:
        local_4i = local_8 * local_Cb;
        break;
    case 51:
        local_4i = local_8 / local_Cb;
        break;
    case 52:
        local_4i = local_8 % local_Cb;
        break;
    case 53:
        local_4i = local_8 & local_Cb;
        break;
    case 54:
        local_4i = local_8 | local_Cb;
        break;
    case 55:
        local_4i = ~local_8;
    }
    return local_4i;
}

/* @draft 0x005D935F ff7 func_005D935F */
int func_005D935F(int arg0, int arg1)
{
    u32 local_Cb;
    u32 local_8;
    int local_4i;

    local_4i = 0;
    local_8 = *(int *)((char *)D_00C309E0 + arg0 * 4 + 44);
    local_Cb = *(int *)((char *)D_00C309E0 + arg1 * 4 + 84);
    switch (D_00C309E0->f0C) {
    case 64:
        if (local_8 == local_Cb) {
            local_4i = 1;
        }
        break;
    case 65:
        if (local_8 != local_Cb) {
            local_4i = 1;
        }
        break;
    case 66:
        if (local_8 >= local_Cb) {
            local_4i = 1;
        }
        break;
    case 67:
        if (local_8 <= local_Cb) {
            local_4i = 1;
        }
        break;
    case 68:
        if (local_8 > local_Cb) {
            local_4i = 1;
        }
        break;
    case 69:
        if (local_8 < local_Cb) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* WHAT IT DOES: Says whether an operand of the battle script is true for any unit.
 * HOW: Collects a bit for each unit that is in the mask and has a value other than 0.
 * Entry: which operand place, 0 or 1. Exit: 1 or 0. */
/* @implements 0x005D9433 ff7 func_005D9433 */
int func_005D9433(int arg0)
{
    int local_8a;
    u16 local_4i;

    local_4i = 0;
    for (local_8a = 0; local_8a < 10; local_8a++) {
        if (*(u16 *)((char *)D_00C309E0 + arg0 * 2 + 40) & 1 << local_8a && ((OperandState *)D_00C309E0)->value[arg0][local_8a]) {
            local_4i |= 1 << local_8a;
        }
    }
    return local_4i ? 1 : 0;
}

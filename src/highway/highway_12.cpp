/* @flags /Od /Ob1 */
#include "game.h"

/* @draft 0x0065D6F0 ff7 Object::func_0065D6F0 */
void Object::func_0065D6F0(void)
{
    int unused_90p;
    int local_8Ck;
    int local_88i;
    int local_84i;
    int local_80g;
    int local_7Cj;
    int local_78g;
    int local_74h;
    u8 *local_70h;
    int local_6Ch;
    int local_68e;
    int local_64f;
    int local_60f;
    int local_5Cf;
    int local_58c;
    int local_54d;
    int local_50d;
    int local_4Cg;
    int local_48a;
    int local_44a;
    int local_40c;
    int local_3Cf;
    int local_38;
    int local_34p;
    int local_30a;
    int local_2Cd;
    int local_28a;
    int local_24n;
    int local_20n;
    int local_1C;
    u8 *local_18o;
    int local_14;
    int local_10l;
    int local_Cl;
    int local_8i;
    int local_4i;

    if (!D_00D76FDC) {
        local_14 = Entry_00D76F64(4);
        if (local_14 >= D_00D76F5C) {
            local_18o = 0;
        } else {
            local_18o = (u8 *)(D_00D76F58 + local_14);
        }
        ((S_0065D6F0_m94 *)this)->f2C = local_18o;
        local_1C = Entry_00D76F64(5);
        if (local_1C >= D_00D76F5C) {
            local_20n = 0;
        } else {
            local_20n = D_00D76F58 + local_1C;
        }
        ((S_0065D6F0_m94 *)this)->f00 = local_20n;
        local_24n = Entry_00D76F64(6);
        if (local_24n >= D_00D76F5C) {
            local_28a = 0;
        } else {
            local_28a = D_00D76F58 + local_24n;
        }
        ((S_0065D6F0_m94 *)this)->f04 = local_28a;
        local_2Cd = Entry_00D76F64(7);
        if (local_2Cd >= D_00D76F5C) {
            local_30a = 0;
        } else {
            local_30a = D_00D76F58 + local_2Cd;
        }
        ((S_0065D6F0_m94 *)this)->f08 = local_30a;
        local_34p = Entry_00D76F64(8);
        if (local_34p >= D_00D76F5C) {
            local_38 = 0;
        } else {
            local_38 = D_00D76F58 + local_34p;
        }
        ((S_0065D6F0_m94 *)this)->f0C = local_38;
        local_3Cf = Entry_00D76F64(9);
        if (local_3Cf >= D_00D76F5C) {
            local_40c = 0;
        } else {
            local_40c = D_00D76F58 + local_3Cf;
        }
        ((S_0065D6F0_m94 *)this)->f10 = local_40c;
        local_44a = Entry_00D76F64(10);
        if (local_44a >= D_00D76F5C) {
            local_48a = 0;
        } else {
            local_48a = D_00D76F58 + local_44a;
        }
        ((S_0065D6F0_m94 *)this)->f14 = local_48a;
        local_4Cg = Entry_00D76F64(11);
        if (local_4Cg >= D_00D76F5C) {
            local_50d = 0;
        } else {
            local_50d = D_00D76F58 + local_4Cg;
        }
        ((S_0065D6F0_m94 *)this)->f18 = local_50d;
        local_54d = Entry_00D76F64(12);
        if (local_54d >= D_00D76F5C) {
            local_58c = 0;
        } else {
            local_58c = D_00D76F58 + local_54d;
        }
        ((S_0065D6F0_m94 *)this)->f1C = local_58c;
        local_5Cf = Entry_00D76F64(13);
        if (local_5Cf >= D_00D76F5C) {
            local_60f = 0;
        } else {
            local_60f = D_00D76F58 + local_5Cf;
        }
        ((S_0065D6F0_m94 *)this)->f20 = local_60f;
        local_64f = Entry_00D76F64(14);
        if (local_64f >= D_00D76F5C) {
            local_68e = 0;
        } else {
            local_68e = D_00D76F58 + local_64f;
        }
        ((S_0065D6F0_m94 *)this)->f24 = local_68e;
    } else {
        local_6Ch = Entry_00D76F64(18);
        if (local_6Ch >= D_00D76F5C) {
            local_70h = 0;
        } else {
            local_70h = (u8 *)(D_00D76F58 + local_6Ch);
        }
        ((S_0065D6F0_m94 *)this)->f2C = local_70h;
        local_74h = Entry_00D76F64(19);
        if (local_74h >= D_00D76F5C) {
            local_78g = 0;
        } else {
            local_78g = D_00D76F58 + local_74h;
        }
        ((S_0065D6F0_m94 *)this)->f00 = local_78g;
        local_7Cj = Entry_00D76F64(20);
        if (local_7Cj >= D_00D76F5C) {
            local_80g = 0;
        } else {
            local_80g = D_00D76F58 + local_7Cj;
        }
        ((S_0065D6F0_m94 *)this)->f04 = local_80g;
        local_84i = Entry_00D76F64(21);
        if (local_84i >= D_00D76F5C) {
            local_88i = 0;
        } else {
            local_88i = D_00D76F58 + local_84i;
        }
        ((S_0065D6F0_m94 *)this)->f08 = local_88i;
        local_8Ck = Entry_00D76F64(22);
        ((S_0065D6F0_m94 *)this)->f0C = local_8Ck >= D_00D76F5C ? 0 : D_00D76F58 + local_8Ck;
        ((S_0065D6F0_m94 *)this)->f10 = ((Object *)&D_00D76F58)->func_0065DFF0(23);
        ((S_0065D6F0_m94 *)this)->f14 = ((Object *)&D_00D76F58)->func_0065DFF0(24);
        ((S_0065D6F0_m94 *)this)->f18 = ((Object *)&D_00D76F58)->func_0065DFF0(25);
        ((S_0065D6F0_m94 *)this)->f1C = ((Object *)&D_00D76F58)->func_0065DFF0(26);
        ((S_0065D6F0_m94 *)this)->f20 = ((Object *)&D_00D76F58)->func_0065DFF0(27);
        ((S_0065D6F0_m94 *)this)->f24 = ((Object *)&D_00D76F58)->func_0065DFF0(28);
    }
    ((S_0065D6F0_m94 *)this)->f434 = *((S_0065D6F0_m94 *)this)->f2C;
    local_8i = ((S_0065D6F0_m94 *)this)->f434 + 1;
    for (local_Cl = 0; local_Cl < ((S_0065D6F0_m94 *)this)->f434; local_Cl++) {
        local_10l = ((Object *)&D_00D76F58)->func_0065DFF0(D_00D76FDC ? 18 : 4);
        *(int *)((char *)this + local_Cl * 4 + 52) = local_10l + ((S_0065D6F0_m94 *)this)->f2C[local_8i] + ((S_0065D6F0_m94 *)this)->f2C[local_8i + 1] * 256;
        local_8i += 2;
    }
    for (local_4i = 0; local_4i < 10; local_4i++) {
        *(s16 *)((char *)this + local_4i * 2 + 0x440) = 0;
        *(u8 *)((char *)this + local_4i + 0x435) = 1;
    }
}

/* @draft 0x0065DC9C ff7 Object::func_0065DC9C */
u8 Object::func_0065DC9C(u8 arg0, u8 arg1, u8 *arg2, u8 *arg3, int arg4)
{
    u8 *local_4i;

    local_4i = (u8 *)(((int *)this)[arg0 + 13] + arg1 * 3);
    *arg2 = *local_4i;
    local_4i++;
    *arg3 = *local_4i;
    local_4i++;
    return 0;
}

/* @draft 0x0065DCF3 ff7 Object::func_0065DCF3 */
void Object::func_0065DCF3(u8 arg0, u8 *arg1, s16 *arg2, s16 *arg3, s16 *arg4, s16 *arg5)
{
    int local_Cb;
    int local_8;
    u8 local_4i;

    if (*(u8 *)((char *)this + arg0 + 0x435)) {
        ((S_0065DCF3_m10 *)this)->f28 = (S_0065DCF3_m10_28 *)(*(int *)((char *)this + arg0 * 4) + *(s16 *)((char *)this + arg0 * 2 + 0x440) * 12);
        (*(s16 *)((char *)this + arg0 * 2 + 0x440))++;
        *(s16 *)((char *)this + arg0 * 2 + 0x454) = ((S_0065DCF3_m10 *)this)->f28->f00;
        *(s16 *)((char *)this + arg0 * 2 + 0x468) = ((S_0065DCF3_m10 *)this)->f28->f02;
        *(s16 *)((char *)this + arg0 * 2 + 0x47c) = ((S_0065DCF3_m10 *)this)->f28->f04;
        *(s16 *)((char *)this + arg0 * 2 + 0x490) = ((S_0065DCF3_m10 *)this)->f28->f06;
        *(s16 *)((char *)this + arg0 * 2 + 0x4a4) = ((S_0065DCF3_m10 *)this)->f28->f08;
        *(s16 *)((char *)this + arg0 * 2 + 0x4b8) = ((S_0065DCF3_m10 *)this)->f28->f0A;
        *(u8 *)((char *)this + arg0 + 0x4d6) = ((S_0065DCF3_m10 *)this)->f2C[((S_0065DCF3_m10 *)this)->f28->f00 + 1];
        *(u8 *)((char *)this + arg0 + 0x4cc) = 0;
        *(u8 *)((char *)this + arg0 + 0x435) = 0;
    }
    this->func_0065DC9C(*(u8 *)((char *)this + arg0 * 2 + 0x454), *(u8 *)((char *)this + arg0 + 0x4cc), (u8 *)(int)&local_4i, (u8 *)(int)&local_8, (int)&local_Cb);
    (*(u8 *)((char *)this + arg0 + 0x4cc))++;
    if (*(u8 *)((char *)this + arg0 + 0x4cc) == *(u8 *)((char *)this + arg0 + 0x4d6)) {
        *(u8 *)((char *)this + arg0 + 0x4cc) = 0;
        (*(s16 *)((char *)this + arg0 * 2 + 0x468))--;
        if (!*(s16 *)((char *)this + arg0 * 2 + 0x468)) {
            *(u8 *)((char *)this + arg0 + 0x435) = 1;
        }
    }
    *arg1 = local_4i;
    *arg2 = *(s16 *)((char *)this + arg0 * 2 + 0x47c);
    *arg3 = *(s16 *)((char *)this + arg0 * 2 + 0x490);
    *arg4 = *(s16 *)((char *)this + arg0 * 2 + 0x4a4);
    *arg5 = *(s16 *)((char *)this + arg0 * 2 + 0x4b8);
}

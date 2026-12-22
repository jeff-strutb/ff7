/* @flags /Od /Ob1 */
#include "game.h"

/* A block of sequences: how many there are and how long each one is. */
struct Tracks {
    u8 count;
    u8 length[1];
};

/* WHAT IT DOES: Finds the tables of the ten lines beside the road and puts the lines at their start.
 * HOW: The first eleven words are blocks 4 to 14 of the game file, or 18 to 28 when D_00D76FDC is set. The
 *      first of them says how many sequences there are; their starts are read two bytes at a time.
 * Entry: this = the lines
 * Exit: every line is ready to read its first entry */
/* @implements 0x0065D6F0 ff7 Object::func_0065D6F0 */
void Object::func_0065D6F0(void)
{
    int local_10l;
    int local_Cl;
    int local_8i;
    int local_4i;

    if (!D_00D76FDC) {
        ((S_0065D6F0_m94 *)this)->f2C = (u8 *)Block_00D76F64(4);
        ((S_0065D6F0_m94 *)this)->f00 = Block_00D76F64(5);
        ((S_0065D6F0_m94 *)this)->f04 = Block_00D76F64(6);
        ((S_0065D6F0_m94 *)this)->f08 = Block_00D76F64(7);
        ((S_0065D6F0_m94 *)this)->f0C = Block_00D76F64(8);
        ((S_0065D6F0_m94 *)this)->f10 = Block_00D76F64(9);
        ((S_0065D6F0_m94 *)this)->f14 = Block_00D76F64(10);
        ((S_0065D6F0_m94 *)this)->f18 = Block_00D76F64(11);
        ((S_0065D6F0_m94 *)this)->f1C = Block_00D76F64(12);
        ((S_0065D6F0_m94 *)this)->f20 = Block_00D76F64(13);
        ((S_0065D6F0_m94 *)this)->f24 = Block_00D76F64(14);
    } else {
        ((S_0065D6F0_m94 *)this)->f2C = (u8 *)Block_00D76F64(18);
        ((S_0065D6F0_m94 *)this)->f00 = Block_00D76F64(19);
        ((S_0065D6F0_m94 *)this)->f04 = Block_00D76F64(20);
        ((S_0065D6F0_m94 *)this)->f08 = Block_00D76F64(21);
        ((S_0065D6F0_m94 *)this)->f0C = Block_00D76F64(22);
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

/* WHAT IT DOES: Goes one step on in one of the lines beside the road.
 * HOW: When the line is ready for it the next entry of 12 bytes is read. The step inside the sequence goes
 *      up by one, and after the last step the number of repeats goes down by one; at none left the line becomes
 *      ready again.
 * Entry: this = the lines; arg0 = the line; arg1 to arg5 = where the results go
 * Exit: arg1 = the object to put down, 0 for none; arg2 to arg5 = the values of the entry */
/* @implements 0x0065DCF3 ff7 Object::func_0065DCF3 */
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
        *(u8 *)((char *)this + arg0 + 0x4d6) = ((Tracks *)((S_0065DCF3_m10 *)this)->f2C)->length[((S_0065DCF3_m10 *)this)->f28->f00];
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

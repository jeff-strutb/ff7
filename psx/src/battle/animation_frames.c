/* Reading a packed movement: the first picture in full, the others as steps, all in as few bits as they need. */
#include "battle_actions.h"

/* A packed movement. */
typedef struct {
    s16 pictures;                       /* 0x0 */
    u16 size;                           /* 0x2  how many bytes the steps take */
    u8 droppedBits;                     /* 0x4  how many low bits of each angle are left out */
    u8 bits[1];                         /* 0x5 */
} PackedMovement;

/*
 * @routine battle 800D3548 ReadRootStep
 * WHAT IT DOES: Reads a step of the model's place.
 * HOW: One bit says how long the step is: 7 bits, or 16. The bits need not begin at a byte.
 * Entry: the bits, the place in them. Exit: the step; the place moves on.
 */
s16 ReadRootStep(u8 *bits, s32 *place)
{
    s32 at;
    s32 bit;
    s32 value;
    s32 mask;

    at = *place;
    bits += at / 8;
    bit = at & 7;
    value = bits[0] << 8 | bits[1];
    mask = 1 << (15 - bit);
    if (!(value & mask)) {
        *place = at + 8;
        return (s16)(value << (bit + 1)) >> 9;
    }
    value = value << 8 | bits[2];
    *place = at + 17;
    return (value << (bit + 1)) >> 8;
}

/*
 * @routine battle 800D35D8 ReadSignedBits
 * WHAT IT DOES: Reads a number with a sign from some bits.
 * HOW: Bit by bit, the highest first; two shifts at the end spread the sign.
 * Entry: the bits, the place in them, how many to read. Exit: the number; the place moves on.
 */
s32 ReadSignedBits(u8 *bits, s32 *place, s32 count)
{
    s32 value;
    s32 i;

    value = 0;
    for (i = 0; i < count; i++) {
        value *= 2;
        if (bits[*place / 8] & 1 << (7 - (*place & 7))) {
            value++;
        }
        (*place)++;
    }
    value <<= 32 - count;
    value >>= 32 - count;
    return value;
}

/*
 * @routine battle 800D3658 ReadAngleStep
 * WHAT IT DOES: Reads a step of an angle.
 * HOW: One bit says if there is a step. Three bits give its length: 0 is a step of -1; 1 to 6 are the number of bits
 *      that follow, without the highest one of the value, which is known; 7 is a value in full.
 * Entry: the bits, the place in them, how many low bits are left out. Exit: the step; the place moves on.
 */
s16 ReadAngleStep(u8 *bits, s32 *place, s32 dropped)
{
    s32 length;
    s32 value;

    if (ReadSignedBits(bits, place, 1) == 0) {
        return 0;
    }
    length = ReadSignedBits(bits, place, 3) & 7;
    switch (length) {
    case 0:
        return -1 << dropped;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        value = ReadSignedBits(bits, place, length);
        if (value >= 0) {
            value += 1 << (length - 1);
        } else {
            value -= 1 << (length - 1);
        }
        return value << dropped;
    case 7:
        return ReadSignedBits(bits, place, 12 - dropped) << dropped;
    }
}

/*
 * @routine battle 800D376C ReadAnimationFrame
 * WHAT IT DOES: Puts the next picture of a movement into the parts of a model.
 * HOW: The first picture has the place in 16 bits each and the angles without their low bits; each later one adds
 *      steps to what the parts hold.
 * Entry: the parts, the place in the bits or 0 for the first picture, the number of parts, the movement.
 * Exit: the place of the next picture, 0 when that was the last one.
 */
s32 ReadAnimationFrame(Node *parts, s32 place, s16 count, u8 *movement)
{
    s32 i;
    u16 size;
    s32 dropped;

    size = ((PackedMovement *)movement)->size;
    dropped = ((PackedMovement *)movement)->droppedBits;
    movement = ((PackedMovement *)movement)->bits;
    if (place == 0) {
        parts->place.vx = ReadSignedBits(movement, &place, 16);
        parts->place.vy = ReadSignedBits(movement, &place, 16);
        parts->place.vz = ReadSignedBits(movement, &place, 16);
        for (i = 0; i < count; i++) {
            parts[i].turn.vx = ReadSignedBits(movement, &place, 12 - dropped) << dropped;
            parts[i].turn.vy = ReadSignedBits(movement, &place, 12 - dropped) << dropped;
            parts[i].turn.vz = ReadSignedBits(movement, &place, 12 - dropped) << dropped;
        }
    } else {
        parts->place.vx += ReadRootStep(movement, &place);
        parts->place.vy += ReadRootStep(movement, &place);
        parts->place.vz += ReadRootStep(movement, &place);
        for (i = 0; i < count; i++) {
            parts[i].turn.vx += ReadAngleStep(movement, &place, dropped);
            parts[i].turn.vy += ReadAngleStep(movement, &place, dropped);
            parts[i].turn.vz += ReadAngleStep(movement, &place, dropped);
        }
    }
    if ((u16)((place + 7) / 8) >= size) {
        return 0;
    }
    return place;
}

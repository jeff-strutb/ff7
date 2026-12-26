/* The same code as mini/submar/enemy_steering.c, with the addresses of submar (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
extern s16 arctangents[];
extern s32 GetTorpedoAngle(s32 height, s32 length);
#define DIVIDE_UNCHECKED(result, a, b) \
    __asm__ volatile("div %0,%1" : : "r"(a), "r"(b)); \
    __asm__ volatile("nop"); \
    __asm__ volatile("mflo %0" : "=r"(result))
extern u16 sub_root_table[];
extern u16 sub_inverse_root_table[];
extern s32 MakeTorpedoUnitVector(VECTOR *way);
#define gte_ldlzc(v) __asm__ volatile("mtc2 %0,$30" : : "r"(v))
#define gte_getlzc(v) __asm__ volatile("mfc2 %0,$31;nop" : "=r"(v))
#define gte_getmac3(x, y, z) __asm__ volatile("mfc2 %0,$25;mfc2 %1,$26;mfc2 %2,$27" : "=r"(x), "=r"(y), "=r"(z))
#define gte_sqr0() __asm__ volatile("nop;nop;cop2 0x0A00428")
#define gte_gpf0_b() __asm__ volatile("cop2 0x190003D")
#define SCALE_SQUARE(sum, bits, shift) \
    bits = (bits >> 1) * 2; \
    shift = (31 - bits) / 2; \
    if (bits == 32) { \
        sum = 0; \
    } \
    if (bits < 24) { \
        sum >>= 24 - bits; \
    } else { \
        sum <<= bits - 24; \
    }
#define gte_ldir3v(x, y, z) \
    __asm__ volatile("mtc2 %0,$9" : : "r"(x)); \
    __asm__ volatile("mtc2 %0,$10" : : "r"(y)); \
    __asm__ volatile("mtc2 %0,$11" : : "r"(z))

/*
 * @routine submar 800A9914 GetTorpedoAngle
 * WHAT IT DOES: Gives the angle of a slope.
 * HOW: A table of 1024 values covers an eighth of the circle; the rest follows by turning the slope over.
 * Entry: the height and the length. Exit: the angle, 4096 to a full turn, from -2048 to 2048.
 */
s32 GetTorpedoAngle(s32 height, s32 length)
{
    s32 up;
    s32 along;
    s32 angle;
    s32 swapped;

    up = height;
    if (height < 0) {
        up = -height;
    }
    along = length;
    if (length < 0) {
        along = -length;
    }
    if (along == 0) {
        if (up == 0) {
            return 0;
        }
        angle = 1024;
    } else {
        swapped = 0;
        if (up >= along) {
            swapped = along;
            along = up;
            up = swapped;
            swapped = 1;
        }
        if (up <= 0x1FFFFF) {
            up <<= 10;
        } else {
            along >>= 10;
        }
        DIVIDE_UNCHECKED(angle, up, along);
        angle &= 0x3FF;
        angle = arctangents[angle];
        if (swapped == 1) {
            angle = 1024 - angle;
        }
    }
    if (length < 0) {
        angle = 2048 - angle;
    }
    if (height < 0) {
        angle = -angle;
    }
    return angle;
}

/*
 * @routine submar 800A99D4 MakeTorpedoUnitVector
 * WHAT IT DOES: Makes a direction 4096 long.
 * HOW: The sum of the squares is brought to eight bits, and two tables give its root and the inverse of the root.
 * Entry: the direction, up to 0x7FFF each way. Exit: the direction; its length before is returned.
 */
s32 MakeTorpedoUnitVector(VECTOR *way)
{
    s32 x, y, z;
    s32 sum, second, third;
    s32 bits;
    s32 shift;
    s32 inverse;
    s32 newX, newY;

    x = way->vx;
    y = way->vy;
    z = way->vz;
    gte_ldir3v(x, y, z);
    gte_sqr0();
    gte_getmac3(sum, second, third);
    sum += second;
    sum += third;
    gte_ldlzc(sum);
    gte_ldir3v(x, y, z);
    gte_getlzc(bits);
    SCALE_SQUARE(sum, bits, shift);
    inverse = sub_inverse_root_table[sum - 64];
    gte_lddp(inverse);
    sum = sub_root_table[sum - 64];
    gte_gpf0_b();
    sum = sum << shift >> 12;
    gte_getmac3(newX, newY, bits);
    newX >>= shift;
    newY >>= shift;
    bits >>= shift;
    way->vx = newX;
    way->vy = newY;
    way->vz = bits;
    return sum;
}

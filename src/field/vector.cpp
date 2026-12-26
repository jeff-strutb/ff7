#include "game.h"

/* WHAT IT DOES: Does nothing.
 * HOW: Gives 1 back.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x006498B0 ff7 FieldVectorStubFirst */
int FieldVectorStubFirst(void)
{
    return 1;
}

/* WHAT IT DOES: Does nothing.
 * HOW: Gives 1 back.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x006498BA ff7 FieldVectorStubSecond */
int FieldVectorStubSecond(void)
{
    return 1;
}

/* WHAT IT DOES: Does nothing.
 * HOW: Gives 0 back.
 * Entry: nothing.
 * Exit: always 0. */
/* @implements 0x006498C4 ff7 FieldVectorStubThird */
int FieldVectorStubThird(void)
{
    return 0;
}

/* WHAT IT DOES: Works out a square root in numbers of 1/4096.
 * HOW: Turns the number into a float, takes the root and turns it back.
 * Entry: a number, 4096 for 1.
 * Exit: its square root, 4096 for 1. */
/* @implements 0x006498CB ff7 FixedSquareRoot */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FixedSquareRoot(int fixedValue)
{
    float value;

    value = (float)fixedValue / 4096.0f;
    return (int)(sqrt(value) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Works out the cross product of two vectors.
 * HOW: Whole numbers, without any scaling. The result must not be one of the two vectors.
 * Entry: first vector, second vector, where the result goes.
 * Exit: nothing; the result is set. */
/* @implements 0x006498EF ff7 FieldCrossProduct */
void FieldCrossProduct(EffectScratchWork *first, EffectScratchWork *second, EffectScratchWork *result)
{
    result->x = first->y * second->z - first->z * second->y;
    result->y = first->z * second->x - first->x * second->z;
    result->z = first->x * second->y - first->y * second->x;
}

/* WHAT IT DOES: Brings a vector to the length 4096.
 * HOW: Hands both addresses on to PsxVectorNormal.
 * Entry: the vector, where the result goes.
 * Exit: nothing; the result is set. */
/* @implements 0x00649955 ff7 NormaliseFieldVector */
void NormaliseFieldVector(EffectScratchWork *vector, EffectScratchWork *result)
{
    PsxVectorNormal(vector, result);
}

/* WHAT IT DOES: Takes a PlayStation texture page value apart.
 * HOW: Bits 7 and 8 are the colour mode, bits 0 to 4 the place across in steps of 64, bit 4 and
 *      bit 11 the place down, bits 5 and 6 the blend mode. Bit 4 goes into both places.
 * Entry: the value, where the four parts go.
 * Exit: nothing; the four parts are set. */
/* @implements 0x0064996A ff7 DecodeTexturePage */
void DecodeTexturePage(u16 pageValue, int *colourMode, s16 *pageX, s16 *pageY, int *blendMode)
{
    *colourMode = pageValue >> 7 & 3;
    *pageX = pageValue * 64 & 0x7c0;
    *pageY = (pageValue * 16 & 0x100) + (pageValue >> 2 & 0x200);
    *blendMode = pageValue >> 5 & 3;
}

/* WHAT IT DOES: Takes the row out of a PlayStation palette value.
 * HOW: The upper ten bits are the line in the picture memory; the palettes start at line 480.
 * Entry: the value, where the row goes.
 * Exit: nothing; the row is set, from 0. */
/* @implements 0x006499DA ff7 GetPaletteRow */
void GetPaletteRow(u16 paletteValue, s16 *row)
{
    *row = (paletteValue >> 6) - 480;
}

/* WHAT IT DOES: Puts two bytes together to a 16-bit value.
 * HOW: The second byte becomes the upper one.
 * Entry: where the value goes, lower byte, upper byte.
 * Exit: nothing; the value is set. */
/* @implements 0x006499F5 ff7 PackTwoBytes */
void PackTwoBytes(s16 *result, u8 lowByte, u8 highByte)
{
    *result = lowByte + highByte * 256;
}

/* WHAT IT DOES: Works out the difference of two corners of the walkmesh.
 * HOW: Takes the second from the first, for each of the three coordinates.
 * Entry: where the difference goes, first corner, second corner.
 * Exit: nothing; the difference is set. */
/* @implements 0x00649A16 ff7 SubtractFieldVertices */
void SubtractFieldVertices(FieldVector *difference, PsxShortVector *first, PsxShortVector *second)
{
    difference->x = first->x - second->x;
    difference->y = first->y - second->y;
    difference->z = first->z - second->z;
}

/* WHAT IT DOES: Works out the height of the ground at a place on a triangle of the walkmesh.
 * HOW: The cross product of the two edges gives the normal of the triangle; the height is where
 *      the plane through the corner has the wanted place. For a triangle that stands upright
 *      the number is given back without the division. The first edge is overwritten with the
 *      corner.
 * Entry: two edges of the triangle, the place on the ground, one corner of the triangle.
 * Exit: the height; the first edge is lost. */
/* @implements 0x00649A5A ff7 GetHeightOnTriangle */
int GetHeightOnTriangle(FieldVector *firstEdge, FieldVector *secondEdge, GroundPoint *place, PsxShortVector *corner)
{
    int planeX;
    int planeY;
    int normalZ;
    int theUnused;
    int total;

    planeX = -firstEdge->y * secondEdge->z + secondEdge->y * firstEdge->z;
    planeY = -firstEdge->z * secondEdge->x + firstEdge->x * secondEdge->z;
    normalZ = -firstEdge->x * secondEdge->y + secondEdge->x * firstEdge->y;
    firstEdge->x = corner->x;
    firstEdge->y = corner->y;
    firstEdge->z = corner->z;
    total = planeX * firstEdge->x + planeY * firstEdge->y + normalZ * firstEdge->z - planeX * place->x - planeY * place->y;
    if (normalZ) {
        return total / normalZ;
    }
    return total;
}

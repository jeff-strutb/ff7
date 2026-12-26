/* The same code as magic/m_brizag/sine_matrix.c, with the addresses of m_queig (tools/clone.py). */
#include "ff7.h"
extern s16 quake3_quarter_sine[];
extern s16 quake3_sine_less_half[];
extern s32 GetQuake3Sine(s32 angle);
extern s16 quake3_sine_less_quarter[];
extern s16 quake3_sine_less_three_quarters[];
extern s32 GetQuake3Cosine(s32 angle);
s32 GetQuake3Sine(s32 angle);
s32 GetQuake3Cosine(s32 angle);

/*
 * @routine m_queig 801B0DBC GetQuake3Sine
 * WHAT IT DOES: The sine of an angle.
 * HOW: The table holds the first quarter. The other three are read backwards, below 0, or both.
 * Entry: the angle. Exit: the sine.
 */
s32 GetQuake3Sine(s32 angle)
{
    s32 sine;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            return quake3_quarter_sine[angle];
        }
        return quake3_quarter_sine[0x800 - angle];
    }
    if (angle < 0xC00) {
        sine = quake3_sine_less_half[angle];
    } else {
        sine = quake3_quarter_sine[0x1000 - angle];
    }
    return -sine;
}

/*
 * @routine m_queig 801B0E60 GetQuake3Cosine
 * WHAT IT DOES: The cosine of an angle.
 * HOW: The same table a quarter of a turn on.
 * Entry: the angle. Exit: the cosine.
 */
s32 GetQuake3Cosine(s32 angle)
{
    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            return quake3_quarter_sine[0x400 - angle];
        }
        return -quake3_sine_less_quarter[angle];
    }
    if (angle >= 0xC00) {
        return quake3_sine_less_three_quarters[angle];
    }
    return -quake3_quarter_sine[0xC00 - angle];
}

/*
 * @routine m_queig 801B0EFC BuildQuake3PieceMatrix
 * WHAT IT DOES: Makes the matrix of a turn round all three axes together with a size.
 * HOW: Every term is written out. The nine numbers are worked out first and stored at the end. The turn about y goes the other way round.
 * Entry: the turn, the matrix, the size along each axis. Exit: the matrix's turn; its place is left alone.
 */
void BuildQuake3PieceMatrix(SVECTOR *turn, MATRIX *matrix, VECTOR *scale)
{
    s32 cosX, cosY, cosZ;
    s32 sinX, sinY, sinZ;
    s32 m00, m10, m20;
    s32 m01, m11, m21;
    s32 m02, m12, m22;

    cosX = GetQuake3Cosine(turn->vx);
    cosY = GetQuake3Cosine(turn->vy);
    cosZ = GetQuake3Cosine(turn->vz);
    sinX = GetQuake3Sine(turn->vx);
    sinY = -GetQuake3Sine(turn->vy);
    sinZ = GetQuake3Sine(turn->vz);
    m00 = (cosZ * cosY >> 12) * scale->vx;
    m10 = ((sinZ * cosX >> 12) - ((cosZ * sinY >> 12) * sinX >> 12)) * scale->vx;
    m20 = ((sinZ * sinX >> 12) + ((cosZ * sinY >> 12) * cosX >> 12)) * scale->vx;
    m01 = (-sinZ * cosY >> 12) * scale->vy;
    m11 = ((cosZ * cosX >> 12) + ((sinZ * sinY >> 12) * sinX >> 12)) * scale->vy;
    m21 = ((cosZ * sinX >> 12) - ((sinZ * sinY >> 12) * cosX >> 12)) * scale->vy;
    m02 = -sinY * scale->vz;
    m12 = (-cosY * sinX >> 12) * scale->vz;
    m22 = (cosY * cosX >> 12) * scale->vz;
    matrix->m[0][0] = m00 >> 12;
    matrix->m[1][0] = m10 >> 12;
    matrix->m[2][0] = m20 >> 12;
    matrix->m[0][1] = m01 >> 12;
    matrix->m[1][1] = m11 >> 12;
    matrix->m[2][1] = m21 >> 12;
    matrix->m[0][2] = m02 >> 12;
    matrix->m[1][2] = m12 >> 12;
    matrix->m[2][2] = m22 >> 12;
}

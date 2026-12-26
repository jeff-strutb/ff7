/* Who may stop the loading of the world map, its random numbers, and distances and angles on it. */
#include "world_models.h"
#include "gte.h"
#include "world_gte.h"

#define POOL 521

extern s32 world_drive_users;
extern s32 world_random_index;
extern u8 world_random_pool[POOL];
extern u16 world_angle_table[257];

void CancelWorldBlockLoad(void);
void CancelWorldModelLoad(void);
void ReportWorldError(s32);
void AllowWorldBlockLoad(void);
void RotMatrix(SVECTOR *, MATRIX *);
void SetRotMatrix(MATRIX *);
void TransMatrix(MATRIX *, VECTOR *);
void SetTransMatrix(MATRIX *);

/*
 * @routine world 800ADC70 ResetWorldLoader
 * WHAT IT DOES: Says that nobody holds the disc drive on the world map.
 * HOW: Clears the bits in world_drive_users.
 * Entry: nothing. Exit: nothing.
 */
void ResetWorldLoader(void)
{
    world_drive_users = 0;
}

/*
 * @routine world 800ADC80 ClaimWorldLoader
 * WHAT IT DOES: Asks for the disc drive for one of its users.
 * HOW: Each user is a bit; a higher one takes the drive from the lower ones and has them stop: user 0 the
 *      loading of the map, user 2 through CancelWorldModelLoad.
 * Entry: the user. Exit: 1 when he has it, 0 when a higher one does.
 */
s32 ClaimWorldLoader(s16 user)
{
    if ((world_drive_users >> user) & 1 && !(world_drive_users & (-1 << (user + 1)))) {
        return 1;
    }
    if (world_drive_users < 1 << user) {
        if (world_drive_users == 1) {
            CancelWorldBlockLoad();
        } else if (world_drive_users & 4) {
            CancelWorldModelLoad();
        }
        world_drive_users |= 1 << user;
        return 1;
    }
    return 0;
}

/*
 * @routine world 800ADD4C ReleaseWorldLoader
 * WHAT IT DOES: Gives the disc drive back.
 * HOW: Error 80 when the user does not have it. When the next one below is user 0, the map's loading goes on.
 * Entry: the user. Exit: nothing.
 */
void ReleaseWorldLoader(s16 user)
{
    u32 bit;

    if (world_drive_users & (-1 << (user + 1)) || !((world_drive_users >> user) & 1)) {
        ReportWorldError(80);
    }
    world_drive_users &= ~(1 << user);
    if (user) {
        for (bit = 1 << (user - 1); bit && !(world_drive_users & bit); bit >>= 1) {
        }
        if (bit == 1) {
            AllowWorldBlockLoad();
        }
    }
}

/*
 * @routine world 800ADE30 MixWorldRandom
 * WHAT IT DOES: Makes the next 521 random numbers of the world map.
 * HOW: Each byte is mixed with the one 32 before it, in a ring of 521.
 * Entry: nothing. Exit: the pool holds new numbers.
 */
void MixWorldRandom(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        world_random_pool[i] ^= world_random_pool[i + POOL - 32];
    }
    for (i = 32; i < POOL; i++) {
        world_random_pool[i] ^= world_random_pool[i - 32];
    }
}

/*
 * @routine world 800ADEA8 SeedWorldRandom
 * WHAT IT DOES: Starts the random numbers of the world map from a seed.
 * HOW: Makes 17 words from the top bits of a simple generator, fills up to 521 words with shifts and
 *      exclusive ors of earlier ones, keeps the low byte of each and mixes the pool three times.
 * Entry: the seed. Exit: the next number starts a new round.
 */
void SeedWorldRandom(s32 seed)
{
    u32 words[POOL];
    u32 word;
    s32 i, j;

    word = 0;
    for (i = 0; i < 17; i++) {
        for (j = 0; j < 32; j++) {
            seed = seed * 0x5D588B65 + 1;
            word = (word >> 1) | (seed & 0x80000000);
        }
        words[i] = word;
    }
    words[16] = (words[16] << 23) ^ (words[0] >> 9) ^ words[15];
    for (i = 17; i < POOL; i++) {
        words[i] = (words[i - 17] << 23) ^ (words[i - 16] >> 9) ^ words[i - 1];
    }
    for (i = 0; i < POOL; i++) {
        world_random_pool[i] = words[i];
    }
    MixWorldRandom();
    MixWorldRandom();
    MixWorldRandom();
    world_random_index = POOL - 1;
}

/*
 * @routine world 800ADFC0 GetWorldRandom
 * WHAT IT DOES: Gives the next random number of the world map.
 * HOW: Goes through the pool and makes a new one at its end.
 * Entry: nothing. Exit: 0 to 255.
 */
s32 GetWorldRandom(void)
{
    world_random_index++;
    if (world_random_index >= POOL) {
        MixWorldRandom();
        world_random_index = 0;
    }
    return world_random_pool[world_random_index];
}

/*
 * @routine world 800AE024 GetWorldDistance
 * WHAT IT DOES: Gives how far two places on the world map are apart.
 * HOW: Adds the differences in the three directions, the shorter way round the map's ring.
 * Entry: the two places. Exit: the sum.
 */
s32 GetWorldDistance(VECTOR *a, VECTOR *b)
{
    s32 x, y, z;

    x = ABS(a->vx - b->vx);
    if (x >= 0x24000) {
        x = MAP_WIDTH - x;
    }
    y = ABS(a->vy - b->vy);
    z = ABS(a->vz - b->vz);
    if (z >= 0x1C000) {
        z = MAP_DEPTH - z;
    }
    return x + y + z;
}

/*
 * @routine world 800AE0BC RotateWorldOffset
 * WHAT IT DOES: Turns a vector about the upright axis.
 * HOW: Has the library make a matrix of the angle and the geometry processor use it.
 * Entry: the vector, the angle. Exit: the vector is turned in its place.
 */
void RotateWorldOffset(SVECTOR *vector, s16 angle)
{
    MATRIX matrix;
    SVECTOR turn;
    VECTOR result;

    if (vector) {
        result.vx = result.vy = result.vz = 0;
        turn.vx = turn.vz = 0;
        turn.vy = angle;
        RotMatrix(&turn, &matrix);
        SetRotMatrix(&matrix);
        TransMatrix(&matrix, &result);
        SetTransMatrix(&matrix);
        gte_LoadV0(vector);
        gte_rt();
        gte_StoreVector(&result);
        vector->vx = result.vx;
        vector->vy = result.vy;
        vector->vz = result.vz;
    }
}

/*
 * @routine world 800AE180 GetWorldAngle
 * WHAT IT DOES: Gives the direction of a step on the world map.
 * HOW: A table holds the angles up to an eighth of a circle, by 256 times the quotient of the shorter part and
 *      the longer one. The signs and which part is longer choose one of eight ways to use it.
 * Entry: the step in x and z. Exit: the angle, a full circle is 0x1000; 0 for no step.
 */
s16 GetWorldAngle(s32 x, s32 z)
{
    s16 angle;

    angle = 0;
    if (x || z) {
        if (z >= 0) {
            if (x >= 0) {
                angle = x >= z ? 0x400 - world_angle_table[z * 256 / x] : world_angle_table[x * 256 / z];
            } else {
                angle = -x <= z ? -world_angle_table[-x * 256 / z] : world_angle_table[z * 256 / -x] - 0x400;
            }
        } else if (x < 0) {
            angle = -x >= -z ? -world_angle_table[-z * 256 / -x] - 0x400 : world_angle_table[-x * 256 / -z] - 0x800;
        } else {
            angle = x <= -z ? 0x800 - world_angle_table[x * 256 / -z] : world_angle_table[-z * 256 / x] + 0x400;
        }
    }
    return angle;
}

/*
 * @routine world 800AE47C GetAngleToWorldPoint
 * WHAT IT DOES: Gives the direction from one place on the world map to another.
 * HOW: Takes the difference; the map's ring is not looked at.
 * Entry: the place it is seen from, the other place. Exit: the angle.
 */
s16 GetAngleToWorldPoint(VECTOR *from, VECTOR *to)
{
    return GetWorldAngle(to->vx - from->vx, to->vz - from->vz);
}

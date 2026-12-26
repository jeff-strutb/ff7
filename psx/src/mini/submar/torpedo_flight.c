/* The flight of the torpedoes: how they steer, what they hit, and the points of their trails. */
#include "ff7.h"
#include "gte.h"
#include "player_and_torpedoes.h"
#include "submar_gte_more.h"

/* What the steering keeps in fast RAM: the way to the target, and the direction to the side of it. */
typedef struct {
    VECTOR way;
    VECTOR side;
} SteeringWork;

#define CROSS_WITH(direction) \
    { \
        VECTOR *axis = &(direction); \
        gte_ldir1_at(axis, 0); \
        gte_ldir2_at(axis, 4); \
        gte_ldir3_at(axis, 8); \
    } \
    gte_op12(); \
    gte_stlvnl_m(work->side)

extern s32 GetTorpedoAngle(s32 height, s32 length);
extern s32 MakeTorpedoUnitVector(VECTOR *way);
extern void GetTorpedoAxes(SVECTOR *angles, SubAxes *axes);
extern void SteerTorpedo(Torpedo *torpedo);
extern void MeasureTorpedoToPlayer(Torpedo *torpedo);

/*
 * @routine submar 800A96C8 AimTorpedoes
 * WHAT IT DOES: Works out the angles at which each torpedo heads for its target, and how far that is.
 * HOW: As for the enemies: the direction to the target and the direction up give the direction to the side; when the
 *      two lie in one line, one of the other axes takes the place of up. All 32 places are gone through.
 * Entry: the torpedoes. Exit: their wanted angles and the distance to the target.
 */
void AimTorpedoes(void)
{
    SteeringWork *work;
    Torpedo *torpedo;
    s32 x, y, z;
    /* The original's source keeps these four in the registers that Sony's macros use: the compiler had others free. */
    register s32 sum __asm__("$12");
    register s32 second __asm__("$13");
    register s32 bits __asm__("$14");
    register s32 shift __asm__("$13");

    work = (SteeringWork *)0x1F800000;
    torpedo = torpedoes;
    do {
        work->way.vx = (torpedo->target.vx - torpedo->pos.vx) >> 12;
        work->way.vy = (torpedo->target.vy - torpedo->pos.vy) >> 12;
        work->way.vz = (torpedo->target.vz - torpedo->pos.vz) >> 12;
        torpedo->targetDistance = MakeTorpedoUnitVector(&work->way);
        x = work->way.vx;
        y = work->way.vy;
        gte_ldR11R12(x);
        gte_ldR22R23(y);
        z = work->way.vz;
        gte_ldR33(z);
        CROSS_WITH(sub_up_direction);
        if (MakeTorpedoUnitVector(&work->side) == 0) {
            CROSS_WITH(sub_back_axis);
            if (MakeTorpedoUnitVector(&work->side) == 0) {
                CROSS_WITH(sub_left_axis);
                MakeTorpedoUnitVector(&work->side);
            }
        }
        gte_ldir1_m(work->way.vx);
        gte_ldir2_0();
        gte_ldir3_m(work->way.vz);
        gte_sqr0();
        gte_getmac1(sum);
        gte_getmac3rd(second);
        gte_nop();
        sum += second;
        gte_ldlzc(sum);
        gte_nop();
        gte_nop();
        gte_getlzc(bits);
        bits = (bits >> 1) * 2;
        shift = (31 - bits) / 2;
        if (bits == 32) {
            sum = 0;
        }
        if (bits < 24) {
            sum >>= 24 - bits;
        } else {
            bits -= 24;
            sum <<= bits;
        }
        torpedo->targetRot.vx = -GetTorpedoAngle(work->way.vy, sub_root_table[sum - 64] << shift >> 12);
        torpedo->targetRot.vy = -GetTorpedoAngle(work->side.vz, work->side.vx);
        torpedo->targetRot.vz = 0;
        torpedo++;
    } while (torpedo < TORPEDOES_END);
}

/*
 * @routine submar 800A9AD4 GetTorpedoAxes
 * WHAT IT DOES: Works out the three axes of a torpedo from its angles.
 * HOW: As for the player's submarine: z through x, and the result through y.
 * Entry: the angles, 4096 to a full turn. Exit: the axes, 4096 long.
 */
void GetTorpedoAxes(SVECTOR *angles, SubAxes *axes)
{
    {
        u32 pair;
        s32 cosine;
        s32 sine;

        pair = SINE_COSINE(angles->vx);
        gte_ldR13R21_0();
        cosine = pair >> 16;
        sine = pair & 0xFFFF;
        gte_ldR11R12(4096);
        pair = (-sine << 16) | cosine;
        gte_ldR22R23(pair);
        pair = sine << 16;
        gte_ldR31R32(pair);
        gte_ldR33(cosine);
    }
    {
        u32 pair;
        s32 cosine;
        s32 sine;

        pair = SINE_COSINE(angles->vz);
        gte_ldVZ0_0();
        cosine = pair >> 16;
        sine = pair & 0xFFFF;
        pair = cosine | (sine << 16);
        gte_ldVXY0(pair);
        gte_rtv0();
        sine = -sine;
        cosine <<= 16;
        sine &= 0xFFFF;
        pair = cosine | sine;
        gte_ldVXY1(pair);
        gte_ldVZ1_0();
        gte_ldVXY2_0();
        gte_ldVZ2(4096);
    }
    gte_getcolumn();
    gte_rtv1_b();
    gte_packcolumn();
    gte_ldcolumn0();
    gte_getcolumn();
    gte_rtv2_b();
    gte_packcolumn();
    gte_ldcolumn1();
    gte_getcolumn();
    gte_packcolumn();
    gte_ldcolumn2();
    {
        u32 pair;
        s32 cosine;
        s32 sine;
        s32 one;

        pair = SINE_COSINE(angles->vy);
        sine = pair & 0xFFFF;
        cosine = pair >> 16;
        one = 4096;
        gte_ldR11R12(cosine);
        gte_ldR13R21(sine);
        gte_ldR22R23(one);
        sine = -sine & 0xFFFF;
        gte_ldR31R32(sine);
        gte_ldR33(cosine);
    }
    gte_rtv0();
    gte_getcolumn();
    gte_rtv1_b();
    gte_stcolumnsv_at(axes, 0);
    gte_getcolumn();
    gte_rtv2_b();
    gte_stcolumnsv_at(axes, 8);
    gte_getcolumn();
    gte_stcolumnsv_at(axes, 16);
}

/* A sixteenth of what is left to turn, but not nothing while something is left. */
#define PART_OF_TURN(step, change) \
    if (change > 0) { \
        step = change / 16; \
        if (step == 0) { \
            step = change / 8; \
        } \
        if (step == 0) { \
            step = change / 4; \
        } \
        if (step == 0) { \
            step = change / 2; \
        } \
        if (step == 0) { \
            step = change; \
        } \
    } else if (change < 0) { \
        step = change / 16; \
        if (step == 0) { \
            step = change / 8; \
        } \
        if (step == 0) { \
            step = change / 4; \
        } \
        if (step == 0) { \
            step = change / 2; \
        } \
        if (step == 0) { \
            step = change; \
        } \
    }

/*
 * @routine submar 800A9CB0 SteerTorpedo
 * WHAT IT DOES: Turns a torpedo toward its target and brings it to speed.
 * HOW: Tilt and heading go on by a sixteenth of what is left, or by the first of an eighth, a quarter and a half that
 *      is not 0. It rolls by a sixteenth of a turn with each frame. The share of its direction in the wanted one
 *      tells whether the target still lies ahead.
 * Entry: the torpedo. Exit: its angles, axes, directions, cell and speed.
 */
void SteerTorpedo(Torpedo *torpedo)
{
    s32 step;
    s32 wanted, angle, change;

    step = 0;
    wanted = (torpedo->targetRot.vx + 0x1000) & 0xFFF;
    angle = (torpedo->rot.vx + 0x1000) & 0xFFF;
    change = wanted - angle;
    if (change > 0x800) {
        change -= 0x1000;
    }
    if (change < -0x800) {
        change += 0x1000;
    }
    PART_OF_TURN(step, change);
    angle += step;
    if (angle > 0x800) {
        angle -= 0x1000;
    }
    if (angle < -0x800) {
        angle += 0x1000;
    }
    torpedo->rot.vx = angle;
    wanted = (torpedo->targetRot.vy + 0x1000) & 0xFFF;
    angle = (torpedo->rot.vy + 0x1000) & 0xFFF;
    change = wanted - angle;
    if (change > 0x800) {
        change -= 0x1000;
    } else if (change < -0x800) {
        change += 0x1000;
    }
    PART_OF_TURN(step, change);
    angle += step;
    if (angle > 0x800) {
        angle -= 0x1000;
    }
    if (angle < -0x800) {
        angle += 0x1000;
    }
    torpedo->rot.vy = angle;
    torpedo->rot.vz = (torpedo->rot.vz + 0x100) & 0xFFF;
    GetTorpedoAxes(&torpedo->rot, (SubAxes *)&torpedo->right);
    {
        SineCosine *heading;
        SineCosine *pitch;
        s16 headingSine, headingCosine;
        s16 pitchSine, pitchCosine;

        pitch = &sin_cos_rows[TURN_INDEX(torpedo->targetRot.vx)];
        heading = &sin_cos_rows[TURN_INDEX(torpedo->targetRot.vy)];
        pitchSine = pitch->sin;
        pitchCosine = pitch->cos;
        headingSine = heading->sin;
        headingCosine = heading->cos;
        torpedo->targetDirection.vx = pitchCosine * headingSine >> 12;
        torpedo->targetDirection.vy = -pitchSine;
        torpedo->targetDirection.vz = pitchCosine * headingCosine >> 12;
    }
    {
        s32 across, ahead;
        s32 share;

        across = (u16)torpedo->direction.vx | (torpedo->direction.vy << 16);
        ahead = (u16)torpedo->direction.vz;
        gte_ldL11L21(across, ahead);
        gte_ldv0(&torpedo->targetDirection);
        gte_llv0();
        gte_nop();
        gte_getmac1(share);
        gte_nop();
        torpedo->targetShare = share;
    }
    {
        s32 column, row;

        column = ((torpedo->pos.vx >> 12) + 0x800) / 64;
        row = (0x800 - (torpedo->pos.vz >> 12)) / 64;
        torpedo->cell = column + row * SEA_ROW;
    }
    {
        s32 speed, more;

        speed = torpedo->speed;
        more = torpedo->topSpeed - speed;
        if (more > 4) {
            speed += more / 4;
        } else if (more > 0) {
            speed++;
        } else if (more < 0) {
            speed--;
        }
        torpedo->speed = speed;
    }
}

/*
 * @routine submar 800A9FD0 MeasureTorpedoToPlayer
 * WHAT IT DOES: Works out how far a torpedo is from the player and in which direction.
 * HOW: As for the enemies: the sum of the squares is brought to eight bits, two tables give its root and the inverse
 *      of the root, and the direction is multiplied with the player's.
 * Entry: the torpedo. Exit: its fields about the player.
 */
void MeasureTorpedoToPlayer(Torpedo *torpedo)
{
    s32 sum;
    s32 bits;
    s32 shift;
    s32 inverse;

    {
        s32 x, y, z;
        s32 second, third;

        x = torpedo->pos.vx - player_sub.pos.vx;
        x >>= 12;
        y = torpedo->pos.vy - player_sub.pos.vy;
        y >>= 12;
        z = torpedo->pos.vz - player_sub.pos.vz;
        z >>= 12;
        gte_ldir3v(x, y, z);
        gte_sqr0();
        torpedo->toPlayer.vx = x;
        torpedo->toPlayer.vy = y;
        torpedo->toPlayer.vz = z;
        gte_getmac1(sum);
        gte_getmac2(second);
        gte_getmac3rd(third);
        sum += second;
        sum += third;
        gte_ldlzc(sum);
        gte_ldir3v(x, y, z);
        gte_getlzc(bits);
    }
    bits = bits >> 1 << 1;
    shift = (31 - bits) / 2;
    if (bits == 32) {
        sum = 0;
    }
    if (bits < 24) {
        sum >>= 24 - bits;
    } else {
        sum <<= bits - 24;
    }
    inverse = sub_inverse_root_table[sum - 64];
    gte_lddp(inverse);
    sum = sub_root_table[sum - 64];
    gte_gpf0_b();
    sum = sum << shift >> 12;
    torpedo->playerDistance = sum;
    {
        s32 toX, toY, toZ;
        s32 pair;
        s32 share;

        gte_getmac1(toX);
        gte_getmac2(toY);
        gte_getmac3rd(toZ);
        toX >>= shift;
        toY >>= shift;
        toZ >>= shift;
        pair = (toX & 0xFFFF) | (toY << 16);
        gte_ldL11L12(pair);
        pair = (toZ & 0xFFFF) | (-toX << 16);
        gte_ldL13L21(pair);
        pair = (-toY & 0xFFFF) | (-toZ << 16);
        gte_ldL22L23(pair);
        gte_ldv0(&player_sub.direction);
        gte_llv0();
        gte_ldv1(&player_sub.right);
        gte_getmac1(share);
        gte_llv1_b();
        torpedo->playerAheadShare = share;
        gte_getmac1(share);
        gte_nop();
        torpedo->playerSideShare = share;
    }
}

/* Puts the torpedo's place into the oldest point of its trail and makes that the newest. */
#define ADD_TRAIL_POINT(torpedo) \
    { \
        SVECTOR *point; \
        s32 across, ahead; \
        \
        point = (torpedo)->trailPoints[4]; \
        across = (torpedo)->pos.vx; \
        ahead = (torpedo)->pos.vy; \
        point->vx = across >> 12; \
        across = (torpedo)->pos.vz; \
        point->vy = ahead >> 12; \
        point->vz = across >> 12; \
        (torpedo)->trailPoints[4] = (torpedo)->trailPoints[3]; \
        (torpedo)->trailPoints[3] = (torpedo)->trailPoints[2]; \
        (torpedo)->trailPoints[2] = (torpedo)->trailPoints[1]; \
        (torpedo)->trailPoints[1] = (torpedo)->trailPoints[0]; \
        (torpedo)->trailPoints[0] = point; \
    }

/*
 * @routine submar 800AA180 AddTorpedoTrailPoint
 * WHAT IT DOES: Adds the place of a torpedo to its trail.
 * HOW: The oldest of the five points takes it and becomes the newest. The flight does the same in place, so nothing
 *      is known to call this.
 * Entry: the torpedo. Exit: its trail.
 */
void AddTorpedoTrailPoint(Torpedo *torpedo)
{
    ADD_TRAIL_POINT(torpedo);
}

/*
 * @routine submar 800AA1D0 UpdateTorpedoes
 * WHAT IT DOES: Moves the torpedoes on by a frame and settles what they hit.
 * HOW: One that has a target steers toward it, and both kinds that run go along their direction. Out of the sea a
 *      torpedo is gone. A mine less than 64 below it blows up with it, and so does the ground. One that is near
 *      enough to its target costs that 256 of its hull, and shakes the picture when the target is the player. When
 *      the target no longer lies ahead or has sunk, the torpedo goes straight on for 32 frames at most. An explosion
 *      lasts 12 frames.
 * Entry: the torpedoes. Exit: the same, the enemies, the player, the mines; the camera's matrix is set again.
 */
void UpdateTorpedoes(void)
{
    Torpedo *torpedo;
    s32 x, y, z;
    s32 below;

    AimTorpedoes();
    torpedo = torpedoes;
    do {
        if (torpedo->state & TORPEDO_HOMES) {
            SteerTorpedo(torpedo);
        }
        x = torpedo->pos.vx;
        y = torpedo->pos.vy;
        z = torpedo->pos.vz;
        if (torpedo->state & TORPEDO_RUNS) {
            x += torpedo->direction.vx * torpedo->speed >> 12;
            y += torpedo->direction.vy * torpedo->speed >> 12;
            z += torpedo->direction.vz * torpedo->speed >> 12;
        }
        if (x < -0x800000 || x > 0x800000 || z < -0x800000 || z > 0x800000 || y < 0 || y > 0x400000) {
            torpedo->state = TORPEDO_FREE;
            torpedo->life = 0;
            torpedo->targetSub = NULL;
        } else {
            torpedo->pos.vx = x;
            torpedo->pos.vy = y;
            torpedo->pos.vz = z;
        }
        if (torpedo->state & TORPEDO_RUNS) {
            torpedo->trailTime--;
            if (torpedo->trailTime <= 0) {
                ADD_TRAIL_POINT(torpedo);
                torpedo->trailTime = torpedo_trail_time;
            }
        }
        if (torpedo->state & TORPEDO_RUNS) {
            MeasureTorpedoToPlayer(torpedo);
        }
        if (torpedo->state & TORPEDO_RUNS) {
            if ((sea_cells[torpedo->cell].flags & CELL_MINE) && !(sea_cells[torpedo->cell].flags & CELL_HIT)) {
                below = (torpedo->pos.vy >> 12) - sea_cells[torpedo->cell].target;
                if (below > -64 && below < 0) {
                    torpedo->state = TORPEDO_IN_GROUND;
                    torpedo->life = EXPLOSION_TIME;
                    torpedo->targetSub = NULL;
                    sea_cells[torpedo->cell].flags |= CELL_HIT | 0x80;
                    SOUND_THREE(43, 64, 553);
                    RunSoundCommand();
                }
            }
            below = sea_cells[torpedo->cell].ground - (torpedo->pos.vy >> 12);
            if (below < 0) {
                torpedo->state = TORPEDO_IN_GROUND;
                torpedo->life = EXPLOSION_TIME;
                torpedo->targetSub = NULL;
            }
        }
        switch (torpedo->state) {
        case TORPEDO_HOMES:
            if (torpedo->life > 0) {
                if (torpedo->targetDistance < torpedo->hitDistance) {
                    if (torpedo->targetSub != NULL) {
                        SOUND_THREE(43, 64, 554);
                        RunSoundCommand();
                        if (torpedo->targetSub == (EnemySub *)&player_sub) {
                            SHAKE_PICTURE(1);
                        }
                        torpedo->targetSub->hull -= 0x100;
                        torpedo->targetSub = NULL;
                    }
                    torpedo->state = TORPEDO_HIT;
                    torpedo->life = EXPLOSION_TIME;
                } else if (torpedo->targetShare < 0x800 ||
                    (torpedo->targetSub != NULL && torpedo->targetSub->hull <= 0)) {
                    torpedo->state = TORPEDO_ASTRAY;
                    torpedo->targetSub = NULL;
                    if (torpedo->life >= 32) {
                        torpedo->life = 32;
                    }
                    if (torpedo < ENEMY_TORPEDOES) {
                        torpedoes_missed++;
                    }
                } else {
                    torpedo->target.vx = torpedo->targetSub->pos.vx;
                    torpedo->target.vy = torpedo->targetSub->pos.vy;
                    torpedo->target.vz = torpedo->targetSub->pos.vz;
                }
                torpedo->life--;
            } else {
                torpedo->state = TORPEDO_SPENT;
                torpedo->targetSub = NULL;
                torpedo->life = EXPLOSION_TIME;
                if (torpedo < ENEMY_TORPEDOES) {
                    torpedoes_missed++;
                }
            }
            break;
        case TORPEDO_ASTRAY:
            if (torpedo->life > 0) {
                if (torpedo->targetDistance < torpedo->hitDistance) {
                    torpedo->state = TORPEDO_SPENT;
                    torpedo->life = EXPLOSION_TIME;
                }
                torpedo->life--;
            } else {
                torpedo->state = TORPEDO_SPENT;
                torpedo->life = EXPLOSION_TIME;
            }
            break;
        case TORPEDO_IN_GROUND:
        case TORPEDO_SPENT:
        case TORPEDO_HIT:
            torpedo->life--;
            if (torpedo->life <= 0) {
                torpedo->state = TORPEDO_FREE;
                torpedo->life = 0;
                torpedo->targetSub = NULL;
            }
            break;
        }
        torpedo++;
    } while (torpedo < TORPEDOES_END);
    gte_SetRotMatrix(&sub_camera_matrix);
    gte_SetTransMatrix(&sub_camera_matrix);
}

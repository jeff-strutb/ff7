/* What the enemy submarines do: where they head, how they move, sink, notice the player and shoot. */
#include "ff7.h"
#include "gte.h"
#include "submar.h"
#include "submar_gte.h"

/* A division without the compiler's tests for 0 and overflow. The original had it as a macro in assembly: every other division of the game's C has
 * the tests, and no compiler leaves a slot between the two steps. */
#define DIVIDE_UNCHECKED(result, a, b) \
    __asm__ volatile("div %0,%1" : : "r"(a), "r"(b)); \
    __asm__ volatile("nop"); \
    __asm__ volatile("mflo %0" : "=r"(result))

/* What the steering keeps in fast RAM: the way to the point ahead, and the direction to the side of it. */
typedef struct {
    VECTOR way;
    VECTOR side;
} SteeringWork;

#define ENEMIES_END (&enemy_subs[ENEMY_SUBS])
#define WORD_OF(member) (*(s32 *)&(member))

#define gte_ldir1_at(p, n) __asm__ volatile("lwc2 $9,%1(%0)" : : "r"(p), "i"(n))
#define gte_ldir2_at(p, n) __asm__ volatile("lwc2 $10,%1(%0)" : : "r"(p), "i"(n))
#define gte_ldir3_at(p, n) __asm__ volatile("lwc2 $11,%1(%0)" : : "r"(p), "i"(n))

/* A direction from values, an instruction to a statement. */
#define gte_ldir3v(x, y, z) \
    __asm__ volatile("mtc2 %0,$9" : : "r"(x)); \
    __asm__ volatile("mtc2 %0,$10" : : "r"(y)); \
    __asm__ volatile("mtc2 %0,$11" : : "r"(z))

#define CROSS_WITH(direction) \
    { \
        VECTOR *axis = &(direction); \
        gte_ldir1_at(axis, 0); \
        gte_ldir2_at(axis, 4); \
        gte_ldir3_at(axis, 8); \
    } \
    gte_op12(); \
    gte_stlvnl_m(work->side)

/*
 * @routine submar 800A32C8 AimEnemySubs
 * WHAT IT DOES: Works out the angles at which each enemy heads for the next point of its route.
 * HOW: The direction to the point and the direction up give the direction to the side; when the two lie in one
 *      line, one of the other axes takes the place of up. The pitch follows from the way's height and its flat
 *      length, the heading from the side. The roll is always 0.
 * Entry: the enemies. Exit: their wanted angles.
 */
void AimEnemySubs(void)
{
    SteeringWork *work;
    EnemySub *enemy;
    s32 x, y, z;
    /* The original's source keeps these four in the registers that Sony's macros use: the compiler had others free. */
    register s32 sum __asm__("$12");
    register s32 second __asm__("$13");
    register s32 bits __asm__("$14");
    register s32 shift __asm__("$13");

    work = (SteeringWork *)0x1F800000;
    enemy = enemy_subs;
    do {
        if (enemy->flags & (ENEMY_MOVES | ENEMY_STOPPED)) {
            work->way.vx = (enemy->waypoint->pos.vx - enemy->pos.vx) >> 12;
            work->way.vy = (enemy->waypoint->pos.vy - enemy->pos.vy) >> 12;
            work->way.vz = (enemy->waypoint->pos.vz - enemy->pos.vz) >> 12;
            MakeEnemySubUnitVector(&work->way);
            x = work->way.vx;
            y = work->way.vy;
            gte_ldR11R12(x);
            gte_ldR22R23(y);
            z = work->way.vz;
            gte_ldR33(z);
            CROSS_WITH(sub_up_direction);
            if (MakeEnemySubUnitVector(&work->side) == 0) {
                CROSS_WITH(sub_back_axis);
                if (MakeEnemySubUnitVector(&work->side) == 0) {
                    CROSS_WITH(sub_left_axis);
                    MakeEnemySubUnitVector(&work->side);
                }
            }
            gte_ldir1_m(work->way.vx);
            gte_ldir2_0();
            gte_ldir3_m(work->way.vz);
            gte_sqr0();
            gte_getmac1(sum);
            __asm__ volatile("mfc2 %0,$27" : "=r"(second));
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
            enemy->targetRot.vx = -GetEnemySubAngle(work->way.vy, sub_root_table[sum - 64] << shift >> 12);
            enemy->targetRot.vy = -GetEnemySubAngle(work->side.vz, work->side.vx);
            enemy->targetRot.vz = 0;
        }
        enemy++;
    } while (enemy < ENEMIES_END);
}

/*
 * @routine submar 800A3534 GetEnemySubAngle
 * WHAT IT DOES: Gives the angle of a slope.
 * HOW: A table of 1024 values covers an eighth of the circle; the rest follows by turning the slope over.
 * Entry: the height and the length. Exit: the angle, 4096 to a full turn, from -2048 to 2048.
 */
s32 GetEnemySubAngle(s32 height, s32 length)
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
 * @routine submar 800A35F4 MakeEnemySubUnitVector
 * WHAT IT DOES: Makes a direction 4096 long.
 * HOW: The sum of the squares is brought to eight bits, and two tables give its root and the inverse of the root.
 * Entry: the direction, up to 0x7FFF each way. Exit: the direction; its length before is returned.
 */
s32 MakeEnemySubUnitVector(VECTOR *way)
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

/*
 * @routine submar 800A36F4 UpdateEnemySubs
 * WHAT IT DOES: Moves the enemies on by a frame, and lets them sink, notice the player and shoot.
 * HOW: Each turns by a small step toward its wanted angles and goes along its heading, unless that leads out of the
 *      sea. One without hull sinks until it lies on the ground. The direction to the player tells whether the player
 *      looks at it and whether it looks at him. A point of the route that is near enough makes way for the next. An
 *      enemy that is alarmed, looks at the player and has a loaded tube puts a torpedo into a free place of the
 *      upper sixteen. The ring of the sonar raises the alarm by a level, and a timer lowers it. Last the tubes load.
 * Entry: the player, the enemies, the sonar. Exit: the enemies, the torpedoes, the counts of the sinking and sunk.
 */
void UpdateEnemySubs(void)
{
    EnemySub *enemy;
    s32 bits;
    s32 share;
    s32 i;

    enemy = enemy_subs;
    do {
        if (enemy->flags & (ENEMY_MOVES | ENEMY_STOPPED)) {
            {
                s32 wanted, angle, change;

                wanted = enemy->targetRot.vx + 0x1000;
                wanted &= 0xFFF;
                angle = enemy->rot.vx + 0x1000;
                angle &= 0xFFF;
                change = wanted - angle;
                if (change > 0x800) {
                    change -= 0x1000;
                }
                if (change < -0x800) {
                    change += 0x1000;
                }
                if (change > 0) {
                    change = 4;
                } else if (change < 0) {
                    change = -4;
                }
                angle += change;
                if (angle > 0x800) {
                    angle -= 0x1000;
                }
                if (angle < -0x800) {
                    angle += 0x1000;
                }
                enemy->rot.vx = angle;
            }
            {
                s32 wanted, angle, change;

                wanted = enemy->targetRot.vy + 0x1000;
                wanted &= 0xFFF;
                angle = enemy->rot.vy + 0x1000;
                angle &= 0xFFF;
                change = wanted - angle;
                if (change > 0x800) {
                    change -= 0x1000;
                }
                if (change < -0x800) {
                    change += 0x1000;
                }
                if (change > 0) {
                    change = 8;
                } else if (change < 0) {
                    change = -8;
                }
                angle += change;
                if (angle > 0x800) {
                    angle -= 0x1000;
                }
                if (angle < -0x800) {
                    angle += 0x1000;
                }
                enemy->rot.vy = angle;
            }
            {
                SineCosine *heading;
                SineCosine *pitch;
                s16 headingSine, headingCosine;
                s16 pitchSine, pitchCosine;

                pitch = &sin_cos_rows[(enemy->rot.vx + 0x1000) & 0xFFF];
                heading = &sin_cos_rows[(enemy->rot.vy + 0x1000) & 0xFFF];
                pitchSine = pitch->sin;
                pitchCosine = pitch->cos;
                headingSine = heading->sin;
                headingCosine = heading->cos;
                enemy->heading.vx = pitchCosine * headingSine >> 12;
                enemy->heading.vy = -pitchSine;
                enemy->heading.vz = pitchCosine * headingCosine >> 12;
            }
        }
        if (enemy->flags & ENEMY_MOVES) {
            s32 x, y, z;
            s32 speed, change;

            speed = enemy->speed;
            x = enemy->pos.vx + (enemy->heading.vx * speed >> 12);
            z = enemy->pos.vz + (enemy->heading.vz * speed >> 12);
            y = enemy->pos.vy + (enemy->heading.vy * speed >> 12);
            if (x < -0x800000 || x > 0x800000 || y < 0 || y > 0x400000 || z < -0x800000 || z > 0x800000) {
                enemy->flags = (enemy->flags & ~ENEMY_MOVES) | ENEMY_STOPPED;
                continue;
            }
            enemy->pos.vx = x;
            enemy->pos.vy = y;
            enemy->pos.vz = z;
            x >>= 12;
            z >>= 12;
            x = (x + 0x800) / 64;
            if (x < 0) {
                x = 0;
            }
            if (x > SEA_ROW - 1) {
                x = SEA_ROW - 1;
            }
            z = (0x800 - z) / 64;
            if (z < 0) {
                z = 0;
            }
            if (z > SEA_ROW - 1) {
                z = SEA_ROW - 1;
            }
            enemy->cell = z * SEA_ROW + x;
            change = enemy->targetSpeed - speed;
            if (change < -8 || change > 8) {
                change /= 8;
            } else if (change > 0) {
                change = 1;
            } else if (change < 0) {
                change = -1;
            }
            speed += change;
            enemy->speed = speed;
        } else if (enemy->flags & ENEMY_SINKS) {
            s32 index;
            s32 ground;

            index = (0x800 - (enemy->pos.vz >> 12)) / 64 * SEA_ROW + ((enemy->pos.vx >> 12) + 0x800) / 64;
            ground = sea_cells[index].ground << 12;
            if (enemy->pos.vy < ground) {
                enemy->pos.vy += 0x800;
                if (enemy->rot.vx > -768) {
                    enemy->rot.vx -= 4;
                }
                if (enemy->rot.vz > -768) {
                    enemy->rot.vz -= 4;
                    enemy->pos.vx += enemy->heading.vx / 4;
                    enemy->pos.vz += enemy->heading.vz / 4;
                }
            } else {
                enemy->flags = 0;
                enemy_subs_sunk[0]++;
                enemy_subs_sinking[0]--;
            }
        }
        if (enemy->flags & ENEMY_MOVES) {
            s32 x, y, z;
            s32 sum, second, third;
            s32 shift;

            x = enemy->waypoint->pos.vx - enemy->pos.vx;
            x >>= 12;
            y = enemy->waypoint->pos.vy - enemy->pos.vy;
            y >>= 12;
            z = enemy->waypoint->pos.vz - enemy->pos.vz;
            z >>= 12;
            gte_ldir3v(x, y, z);
            gte_sqr0();
            gte_getmac3(sum, second, third);
            sum += second;
            sum += third;
            gte_ldlzc(sum);
            gte_nop();
            gte_nop();
            gte_getlzc(bits);
            SCALE_SQUARE(sum, bits, shift);
            sum = sub_root_table[sum - 64] << shift >> 12;
            enemy->waypointDistance = sum;
        }
        if (enemy->flags & (ENEMY_MOVES | ENEMY_STOPPED)) {
            s32 x, y, z;
            s32 sum, second, third;
            s32 shift;
            s32 inverse;
            s32 toX, toY, toZ;
            s32 pair;

            x = enemy->pos.vx - player_sub.pos.vx;
            x >>= 12;
            y = enemy->pos.vy - player_sub.pos.vy;
            y >>= 12;
            z = enemy->pos.vz - player_sub.pos.vz;
            z >>= 12;
            gte_ldir3v(x, y, z);
            gte_sqr0();
            enemy->toPlayer.vx = x;
            enemy->toPlayer.vy = y;
            enemy->toPlayer.vz = z;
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
            enemy->distance = sum << shift >> 12;
            gte_getmac3(toX, toY, toZ);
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
            gte_ldv2(&enemy->heading);
            gte_getmac1(share);
            gte_nop();
            gte_llv1_b();
            if (share < enemy_ahead_limit) {
                enemy->flags &= ~ENEMY_IN_FRONT;
            } else {
                enemy->flags |= ENEMY_IN_FRONT;
            }
            enemy->aheadShare = share;
            gte_getmac1(share);
            gte_nop();
            gte_llv2_b();
            enemy->sideShare = share;
            gte_getmac2(share);
            if (share < enemy_sight_limit) {
                enemy->flags &= ~ENEMY_SEES;
            } else {
                enemy->flags |= ENEMY_SEES;
            }
        }
        i = 0;                       /* set again before each use */
        if (enemy->flags & (ENEMY_MOVES | ENEMY_STOPPED)) {
            if (enemy->hull <= 0) {
                enemy->flags = ENEMY_SINKS;
                enemy->alert = 0;
                enemy->alertTimer = 0;
                enemy->hull = 0;
                enemy_subs_sinking[0]++;
            } else {
                if (enemy->waypointDistance < enemy->waypoint->radius) {
                    enemy->waypoint = enemy->waypoint->next;
                    enemy->targetSpeed = enemy->waypoint->speed;
                }
                if ((enemy->flags & ENEMY_SEES) && enemies_may_shoot != 0 && enemy->alert != 0) {
                    s32 tube;

                    for (tube = 0; tube < 4; tube++) {
                        if (enemy->tubes[tube] == 0x20000) {
                            for (i = FIRST_ENEMY_TORPEDO; i < TORPEDOES; i++) {
                                if (torpedoes[i].state == 1) {
                                    if (enemy->distance < 512) {
                                        s32 placeXY, placeZ;

                                        torpedoes[i].pos.vx = enemy->pos.vx;
                                        torpedoes[i].pos.vy = enemy->pos.vy;
                                        torpedoes[i].pos.vz = enemy->pos.vz;
                                        torpedoes[i].trail[0].vx = enemy->pos.vx >> 12;
                                        torpedoes[i].trail[0].vy = enemy->pos.vy >> 12;
                                        torpedoes[i].trail[0].vz = enemy->pos.vz >> 12;
                                        torpedoes[i].target.vx = player_sub.pos.vx;
                                        torpedoes[i].target.vy = player_sub.pos.vy;
                                        torpedoes[i].target.vz = player_sub.pos.vz;
                                        torpedoes[i].rot.vx = enemy->rot.vx;
                                        torpedoes[i].rot.vy = enemy->rot.vy;
                                        torpedoes[i].rot.vz = enemy->rot.vz;
                                        torpedoes[i].speed = sub_stage.enemyTorpedoSpeed / 2;
                                        torpedoes[i].life = sub_stage.enemyTorpedoLife;
                                        torpedoes[i].state = 2;
                                        torpedoes[i].targetSub = &player_sub;
                                        torpedoes[i].trailTime = torpedo_trail_time;
                                        torpedoes[i].trailPoints[0] = &torpedoes[i].trail[0];
                                        torpedoes[i].trailPoints[1] = &torpedoes[i].trail[1];
                                        torpedoes[i].trailPoints[2] = &torpedoes[i].trail[2];
                                        torpedoes[i].trailPoints[3] = &torpedoes[i].trail[3];
                                        torpedoes[i].trailPoints[4] = &torpedoes[i].trail[4];
                                        placeXY = WORD_OF(torpedoes[i].trail[0].vx);
                                        placeZ = WORD_OF(torpedoes[i].trail[0].vz);
                                        WORD_OF(torpedoes[i].trail[1].vx) = placeXY;
                                        WORD_OF(torpedoes[i].trail[1].vz) = placeZ;
                                        WORD_OF(torpedoes[i].trail[2].vx) = placeXY;
                                        WORD_OF(torpedoes[i].trail[2].vz) = placeZ;
                                        WORD_OF(torpedoes[i].trail[3].vx) = placeXY;
                                        WORD_OF(torpedoes[i].trail[3].vz) = placeZ;
                                        WORD_OF(torpedoes[i].trail[4].vx) = placeXY;
                                        WORD_OF(torpedoes[i].trail[4].vz) = placeZ;
                                        enemy->tubes[tube] = 0;
                                    }
                                    break;
                                }
                            }
                            break;
                        }
                    }
                }
                if (enemy->distance <= sonar_range) {
                    enemy->flags |= ENEMY_IN_RANGE;
                    if (sonar_ring_active != 0) {
                        s32 gap;

                        gap = sonar_ring_radius - enemy->distance;
                        if (gap >= 0 && gap <= sonar_ring_width) {
                            switch (enemy->alert) {
                            case 0:
                                enemy->alert = ALERT_FOUND;
                                enemy->alertTimer = 60;
                                break;
                            case ALERT_FOUND:
                                break;
                            case ALERT_LOW:
                                enemy->alert = ALERT_HIGH;
                                enemy->alertTimer = 45;
                                break;
                            case ALERT_HIGH:
                                enemy->alert = ALERT_HIGH;
                                enemy->alertTimer = 45;
                                break;
                            case ALERT_LOCKED:
                                enemy->alertTimer = 45;
                                break;
                            }
                        } else {
                            switch (enemy->alert) {
                            case 0:
                                break;
                            case ALERT_FOUND:
                                enemy->alert = ALERT_LOW;
                                enemy->alertTimer = 45;
                                break;
                            case ALERT_LOW:
                            case ALERT_HIGH:
                            case ALERT_LOCKED:
                                break;
                            }
                        }
                    }
                } else {
                    enemy->flags &= ~ENEMY_IN_RANGE;
                    enemy->alert = 0;
                    enemy->alertTimer = 0;
                }
                enemy->alertTimer--;
                if (enemy->alertTimer < 0) {
                    switch (enemy->alert) {
                    case ALERT_LOCKED:
                        enemy->alert = ALERT_HIGH;
                        enemy->alertTimer = 45;
                        break;
                    case ALERT_HIGH:
                        enemy->alert = ALERT_LOW;
                        enemy->alertTimer = 45;
                        break;
                    case ALERT_FOUND:
                    case ALERT_LOW:
                        enemy->alert = 0;
                    case 0:
                    default:
                        enemy->alertTimer = 0;
                    }
                }
                for (i = 0; i < 4; i++) {
                    u32 load;

                    load = enemy->tubes[i];
                    if (load & 0x10000) {
                        load &= 0xFFFF;
                        load--;
                        if (load <= 0) {
                            load = 0x20000;
                        } else {
                            load = (load & 0xFFFF) | 0x10000;
                        }
                    } else if (!(load & 0x20000)) {
                        load = 0x10060;
                    }
                    enemy->tubes[i] = load;
                }
            }
        }
    } while (++enemy < ENEMIES_END);
}

/*
 * @routine submar 800A435C LockEnemySub
 * WHAT IT DOES: Locks on to the nearest enemy the player looks at.
 * HOW: An enemy already locked on to stays the one while it is in range and in front. When it left the range its
 *      alarm ends; when it is no longer in front the alarm goes back to low. Then the nearest one with a high alarm
 *      takes its place.
 * Entry: the enemies. Exit: their alarms.
 */
void LockEnemySub(void)
{
    EnemySub *enemy;
    EnemySub *best;
    s32 nearest;

    enemy = enemy_subs;
    do {
        if (enemy->alert & ALERT_LOCKED) {
            if (!(enemy->flags & ENEMY_IN_RANGE)) {
                enemy->alert = 0;
                enemy->alertTimer = 0;
                break;
            }
            if (!(enemy->flags & ENEMY_IN_FRONT)) {
                enemy->alert = ALERT_LOW;
                enemy->alertTimer = 45;
                break;
            }
            return;
        }
        enemy++;
    } while (enemy < ENEMIES_END);
    nearest = 0x7FFFFFFF;
    best = NULL;
    enemy = enemy_subs;
    do {
        if ((enemy->flags & ENEMY_IN_FRONT) && (enemy->flags & ENEMY_IN_RANGE) && (enemy->alert & ALERT_HIGH) &&
            nearest > enemy->distance) {
            nearest = enemy->distance;
            best = enemy;
        }
        enemy++;
    } while (enemy < ENEMIES_END);
    if (best != NULL) {
        best->alert = ALERT_LOCKED;
        best->alertTimer = 45;
    }
}

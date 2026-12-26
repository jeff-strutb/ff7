/* The torpedoes at the start of a stage, and the player's shot. */
#include "ff7.h"
#include "player_and_torpedoes.h"

#define TUBES 4
#define TUBE_LOADED 0x20000

#define SET_VECTOR(type, v, x, y, z) \
    { \
        type *vector; \
        \
        vector = &(v); \
        vector->vx = x; \
        vector->vy = y; \
        vector->vz = z; \
    }

/*
 * @routine submar 800AAFF0 ResetTorpedoes
 * WHAT IT DOES: Empties all places for torpedoes.
 * HOW: Every field is set, and the first sixteen get the speed of the player's torpedoes, the rest that of the
 *      enemies'.
 * Entry: the stage's values. Exit: the torpedoes; the count of those that missed is 0.
 */
void ResetTorpedoes(void)
{
    u32 i;

    for (i = 0; i < TORPEDOES; i++) {
        SET_VECTOR(VECTOR, torpedoes[i].pos, 0, 0, 0);
        SET_VECTOR(VECTOR, torpedoes[i].target, 0, 0, 0);
        SET_VECTOR(SVECTOR, torpedoes[i].rot, 0, 0, 0);
        SET_VECTOR(SVECTOR, torpedoes[i].direction, 0, 0, 4096);
        SET_VECTOR(SVECTOR, torpedoes[i].targetRot, 0, 0, 0);
        SET_VECTOR(SVECTOR, torpedoes[i].targetDirection, 0, 0, 4096);
        torpedoes[i].hitDistance = 32;
        torpedoes[i].targetDistance = 0;
        torpedoes[i].targetShare = 4096;
        torpedoes[i].speed = 0;
        torpedoes[i].life = 0;
        torpedoes[i].state = TORPEDO_FREE;
        torpedoes[i].cell = 0;
        torpedoes[i].targetSub = NULL;
    }
    for (i = 0; i < FIRST_ENEMY_TORPEDO; i++) {
        torpedoes[i].topSpeed = sub_stage.torpedoSpeed;
    }
    for (i = FIRST_ENEMY_TORPEDO; i < TORPEDOES; i++) {
        torpedoes[i].topSpeed = sub_stage.enemyTorpedoSpeed;
    }
    torpedoes_missed = 0;
}

/*
 * @routine submar 800AB118 FirePlayerTorpedo
 * WHAT IT DOES: Fires a torpedo at the enemy the player has locked on to.
 * HOW: It takes a loaded tube, a free place among the first sixteen and an enemy that is locked; without one of the
 *      three nothing happens. The torpedo starts beside the submarine, to the left from the odd tubes, no slower
 *      than half its own speed, and all points of its trail lie at the start.
 * Entry: the player, the enemies. Exit: the torpedo; the tube is empty.
 */
void FirePlayerTorpedo(void)
{
    s32 i;
    s32 tube;
    EnemySub *enemy;
    s32 x, y, z;
    s32 speed;
    s32 placeXY, placeZ;

    i = 0;
    do {
        if (player_sub.tubes[i] == TUBE_LOADED) {
            break;
        }
        i++;
    } while (i < TUBES);
    if (i >= TUBES) {
        return;
    }
    tube = i;
    i = 0;
    do {
        if (torpedoes[i].state == TORPEDO_FREE) {
            break;
        }
        i++;
    } while (i < FIRST_ENEMY_TORPEDO);
    if (i >= FIRST_ENEMY_TORPEDO) {
        return;
    }
    enemy = enemy_subs;
    do {
        if (enemy->alert & ALERT_LOCKED) {
            x = player_sub.right.vx * torpedo_start_side;
            y = player_sub.right.vy * torpedo_start_side;
            z = player_sub.right.vz * torpedo_start_side;
            if (tube & 1) {
                x = -x;
                y = -y;
                z = -z;
            }
            x += player_sub.up.vx * torpedo_start_up;
            y += player_sub.up.vy * torpedo_start_up;
            z += player_sub.up.vz * torpedo_start_up;
            x += player_sub.pos.vx;
            y += player_sub.pos.vy;
            z += player_sub.pos.vz;
            torpedoes[i].pos.vx = x;
            torpedoes[i].pos.vy = y;
            torpedoes[i].pos.vz = z;
            torpedoes[i].trail[0].vx = x >> 12;
            torpedoes[i].trail[0].vy = y >> 12;
            torpedoes[i].trail[0].vz = z >> 12;
            torpedoes[i].target.vx = enemy->pos.vx;
            torpedoes[i].target.vy = enemy->pos.vy;
            torpedoes[i].target.vz = enemy->pos.vz;
            torpedoes[i].rot.vx = player_sub.rot.vx;
            torpedoes[i].rot.vy = player_sub.rot.vy;
            torpedoes[i].rot.vz = player_sub.rot.vz;
            speed = player_sub.speed;
            if (speed <= sub_stage.torpedoSpeed / 2) {
                speed = sub_stage.torpedoSpeed / 2;
            }
            torpedoes[i].speed = speed;
            torpedoes[i].life = sub_stage.torpedoLife;
            torpedoes[i].state = TORPEDO_HOMES;
            torpedoes[i].targetSub = enemy;
            player_sub.tubes[tube] = 0;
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
            SOUND_THREE(43, 64, 466);
            RunSoundCommand();
            break;
        }
        enemy++;
    } while (enemy < &enemy_subs[ENEMY_SUBS]);
}

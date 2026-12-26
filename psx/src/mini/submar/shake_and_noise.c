/* The shaking of the picture, and the noise of the torpedoes and the enemies near the player. */
#include "ff7.h"
#include "player_and_torpedoes.h"

#define NOISE_RANGE 256

/*
 * @routine submar 800A7060 ShakeSubPicture
 * WHAT IT DOES: Works out how far the picture is moved by the shaking.
 * HOW: Two angles run on at speeds of their own, and the sine of each times the strength gives one direction. The
 *      strength dies down with each frame. A shake that starts takes its first angles from the record.
 * Entry: the record sub_picture_shake. Exit: its x and y.
 */
void ShakeSubPicture(void)
{
    s32 x, y;

    if (sub_picture_shake.starts) {
        if (sub_picture_shake.strength == 0) {
            sub_picture_shake.angleX = sub_picture_shake.firstAngleX;
            sub_picture_shake.angleY = sub_picture_shake.firstAngleY;
        }
        sub_picture_shake.strength = sub_picture_shake.step;
        sub_picture_shake.starts = 0;
    } else {
        sub_picture_shake.angleX = (sub_picture_shake.angleX + sub_picture_shake.turnX) & 0xFFF;
        sub_picture_shake.angleY = (sub_picture_shake.angleY + sub_picture_shake.turnY) & 0xFFF;
    }
    x = sin_cos_rows[sub_picture_shake.angleX].sin;
    x = sub_picture_shake.strength * x / 4096;
    x >>= 8;
    sub_picture_shake.x = x;
    y = sin_cos_rows[sub_picture_shake.angleY].sin;
    y = sub_picture_shake.strength * y / 4096;
    y >>= 8;
    sub_picture_shake.y = y;
    sub_picture_shake.strength += sub_picture_shake.change;
    if (sub_picture_shake.strength < 0) {
        sub_picture_shake.strength = 0;
    }
}

/*
 * @routine submar 800A71B4 PlayTorpedoNoise
 * WHAT IT DOES: Sets the noise of the torpedoes that run near the player, and two of the warnings.
 * HOW: Each running torpedo nearer than 256 adds its nearness to two sums: squared for how loud the noise is, and
 *      times the cosine of its direction, to the left or the right, for where it is heard. The mean of both goes to
 *      the sound driver. Any enemy torpedo that runs gives a warning, and one that follows from behind another.
 * Entry: the torpedoes. Exit: the commands 166 and 174; the player's warnings.
 */
void PlayTorpedoNoise(void)
{
    s32 count;
    s32 loudness;
    s32 side;
    s32 i;
    Torpedo *torpedo;
    s32 nearness;
    s32 share;

    torpedo = torpedoes;
    count = 0;
    loudness = 0;
    side = 0;
    i = 0;
    do {
        if (torpedo->state & TORPEDO_RUNS) {
            if (torpedo >= ENEMY_TORPEDOES) {
                player_sub.warnings |= WARN_TORPEDO;
            }
            nearness = torpedo->playerDistance;
            nearness = NOISE_RANGE - nearness;
            if (nearness >= 0) {
                count++;
                share = torpedo->playerAheadShare;
                if (share < -0x800 && (torpedo->state & TORPEDO_HOMES)) {
                    player_sub.warnings |= WARN_TORPEDO_BEHIND;
                }
                if (share < 0) {
                    share = -share;
                }
                share /= 4;
                share &= 0xFFF;
                share = *(s32 *)&sin_cos_rows[share];
                share >>= 17;          /* half the cosine */
                if (torpedo->playerSideShare < 0) {
                    share = -share;
                }
                side += share * nearness;
                loudness += nearness * nearness;
            }
        }
        torpedo++;
    } while (++i < TORPEDOES);
    if (count != 0) {
        side /= 256;
        loudness /= 256;
        side /= count;
        loudness /= count;
        side /= 32;
        loudness /= 2;
        if (side < -64) {
            side = -64;
        }
        if (side > 63) {
            side = 63;
        }
        if (loudness > 127) {
            loudness = 127;
        }
        if (loudness == 0) {
            loudness = 1;
        }
        side += 64;
        SOUND_THREE(166, 4, loudness);
        RunSoundCommand();
        SOUND_THREE(174, 4, side);
        RunSoundCommand();
    } else {
        SOUND_THREE(166, 8, 1);
        RunSoundCommand();
        SOUND_THREE(174, 2, 64);
        RunSoundCommand();
    }
}

/*
 * @routine submar 800A7468 PlayEnemySubNoise
 * WHAT IT DOES: Sets the noise of the enemies that are near the player, and two of the warnings.
 * HOW: As for the torpedoes. When none is near, the noise stays at its least. An enemy whose alarm is on gives a
 *      warning, and one that sees the player from behind another.
 * Entry: the enemies. Exit: the commands 165 and 173; the player's warnings.
 */
void PlayEnemySubNoise(void)
{
    EnemySub *enemy;
    s32 count;
    s32 loudness;
    s32 side;
    s32 nearness;
    s32 share;

    enemy = enemy_subs;
    count = 0;
    loudness = 0;
    side = 0;
    do {
        if (enemy->flags & (ENEMY_MOVES | ENEMY_STOPPED)) {
            if (enemy->alert & 0xF00) {
                player_sub.warnings |= WARN_ENEMY;
            }
            nearness = enemy->distance;
            nearness = NOISE_RANGE - nearness;
            if (nearness >= 0) {
                count++;
                share = enemy->aheadShare;
                if (share < -0x800 && (enemy->flags & ENEMY_SEES)) {
                    player_sub.warnings |= WARN_ENEMY_BEHIND;
                }
                if (share < 0) {
                    share = -share;
                }
                share /= 4;
                share &= 0xFFF;
                share = *(s32 *)&sin_cos_rows[share];
                share >>= 17;          /* half the cosine */
                if (enemy->sideShare < 0) {
                    share = -share;
                }
                side += share * nearness;
                loudness += nearness * nearness;
            }
        }
        enemy++;
    } while (enemy < &enemy_subs[ENEMY_SUBS]);
    if (count != 0) {
        side /= 256;
        loudness /= 256;
        side /= count;
        loudness /= count;
        side /= 32;
        loudness /= 2;
        if (side < -64) {
            side = -64;
        }
        if (side > 63) {
            side = 63;
        }
    }
    side += 64;
    loudness += 24;
    if (loudness > 127) {
        loudness = 127;
    }
    SOUND_THREE(165, 4, loudness);
    RunSoundCommand();
    SOUND_THREE(173, 4, side);
    RunSoundCommand();
}

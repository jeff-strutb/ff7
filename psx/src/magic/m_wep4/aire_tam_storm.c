/* Aire Tam Storm of Emerald Weapon: how it starts and what comes when. */
/* @build old late */
#include "aire_tam.h"

#define ROCK_KINDS 3
#define ROCKS_A_FRAME 10
#define PILLARS 6
#define LAST_FRAME 160

extern u8 cinematicEffectActive;

extern s32 aire_tam_textures[];
extern s32 aire_tam_rock_model_sizes[];
extern s32 aire_tam_rock_sizes[];

extern void EffectTexturesLoad(s32 *textures, s32 slot, s32 x, s32 y);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetSoundPan(SVECTOR *place);

extern void AireTamPacketBufferTask(void);
extern void RunAireTamThrownTarget(void);
extern void DrawAireTamRock(void);
extern void DrawAireTamBlast(void);
extern void DrawAireTamGreenLight(void);
extern void DrawAireTamBlueLight(void);
extern void DrawAireTamWhiteLight(void);
extern void RunAireTamMinusSparks(void);
extern void RunAireTamPlusSparks(void);
extern void RunAireTamSmoke(void);
extern void PrepareAireTam(void);

/*
 * @routine m_wep4 801B2A4C RunAireTam
 * WHAT IT DOES: Runs Aire Tam Storm: smoke and sparks, the light, the blast, the thrown targets and the sounds.
 * HOW: On the first frame the smoke and the sparks on both sides of the attacker start. On frame 92 three rows of strips of light, white, blue and
 *      green, are laid side by side across 6000, 5600 and 5200 units at the attacker, each strip with a random width. On frame 126 the blast starts:
 *      one pillar at each target and the rest of six around the attacker. For the targets it takes the places of the first actors of the battle, not
 *      of those in the list. From frame 128 to 132 ten rocks a frame fly up, and on frame 128 the targets are thrown into the air. The screen goes
 *      white on frame 124 and comes back from frame 125. On frame 160 the mark that an effect has the camera is taken away and the task ends. It
 *      halts while the battle is paused.
 * Entry: nothing; the running task counts the frames, target is the next list of particles. Exit: the place of the attacker.
 */
void RunAireTam(void)
{
    SVECTOR row;
    MovingEffectTask *rock;
    MovingEffectTask *storm;
    MovingEffectTask *part;
    s32 random;
    s32 other;                  /* how many pillars are left to start, then the scale of a rock */
    s32 chosen;                 /* a speed, a size, then the kind of a rock */
    s32 amount;                 /* a width, then a random share, then a distance */
    s32 whole;                  /* the width that is covered, a full size, a range, then a target */
    s32 i;

    GetActorBonePosition(aire_tam_user, battleModels[aire_tam_user].centerPart, &aire_tam_user_place);
    if (!battle_paused) {
        storm = &effect_tasks[current_effect_task];
        if (storm->frame == 0) {
            part = &effect_tasks[StartEffectTask(RunAireTamSmoke)];
            part->target = storm->target;
            storm->target++;
            part = &effect_tasks[StartEffectTask(RunAireTamPlusSparks)];
            part->target = storm->target;
            storm->target++;
            part = &effect_tasks[StartEffectTask(RunAireTamMinusSparks)];
            part->target = storm->target;
            storm->target++;
        }
        if (storm->frame == 92) {
            row.vx = aire_tam_user_place.vx - 3000;
            row.vy = aire_tam_user_place.vy + 200;
            row.vz = aire_tam_user_place.vz + 200;
            for (whole = 0; whole < 6000;) {
                part = &effect_tasks[StartEffectTask(DrawAireTamWhiteLight)];
                amount = (rand() % 500 + 400) & ~1;
                if (whole + amount > 6000) {
                    amount = 6000 - whole + 2;
                }
                whole += amount;
                part->valueC = amount;
                part->place.vx = row.vx + (amount >> 1);
                part->place.vy = row.vy;
                part->place.vz = row.vz;
                row.vx += amount;
                part->valueD = rand() % 8 + 20;
                part->stepD = part->valueC / (30 - part->valueD);
            }
            row.vx = aire_tam_user_place.vx - 2800;
            row.vy = aire_tam_user_place.vy + 300;
            row.vz = aire_tam_user_place.vz + 300;
            for (whole = 0; whole < 5600;) {
                part = &effect_tasks[StartEffectTask(DrawAireTamBlueLight)];
                amount = (rand() % 300 + 200) & ~1;
                if (whole + amount > 5600) {
                    amount = 5600 - whole + 2;
                }
                whole += amount;
                part->valueC = amount;
                part->place.vx = row.vx + (amount >> 1);
                part->place.vy = row.vy;
                part->place.vz = row.vz;
                row.vx += amount;
                part->valueD = rand() % 6 + 18;
                part->stepD = part->valueC / (26 - part->valueD);
            }
            row.vx = aire_tam_user_place.vx - 2600;
            row.vy = aire_tam_user_place.vy + 300;
            row.vz = aire_tam_user_place.vz + 100;
            for (whole = 0; whole < 5200;) {
                part = &effect_tasks[StartEffectTask(DrawAireTamGreenLight)];
                amount = (rand() % 220 + 180) & ~1;
                if (whole + amount > 5200) {
                    amount = 5200 - whole + 2;
                }
                whole += amount;
                part->valueC = amount;
                part->place.vx = row.vx + (amount >> 1);
                part->place.vy = row.vy;
                part->place.vz = row.vz;
                row.vx += amount;
                part->valueD = rand() % 6 + 18;
                part->stepD = part->valueC / (26 - part->valueD);
                chosen = rand() % 160 + 60;
                if (aire_tam_user_place.vx > row.vx) {
                    part->stepC = chosen;
                } else {
                    part->stepC = -chosen;
                }
            }
        }
        if (storm->frame == 126) {
            whole = 10778;
            for (i = 0; i < aire_tam_target_count; i++) {
                part = &effect_tasks[StartEffectTask(DrawAireTamBlast)];
                GetActorBonePosition(i, battleModels[i].centerPart, &part->place);
                amount = actor_bodies[i].bodyRadius * 3;
                part->place.vx += rand() % (amount * 2) - amount;
                part->place.vy = 0;
                part->place.vz += rand() % (amount * 2) - amount;
                part->step.vx = rand() % 0x1000;
                amount = rand() % 20 + 10;
                if (part->step.vx & 1) {
                    part->step.vy = amount;
                } else {
                    part->step.vy = -amount;
                }
                amount = rand() % 0x600 + 0xC00;
                chosen = whole * amount >> 12;
                part->valueC = chosen;
                part->valueD = 0;
                part->stepD = chosen / 2;
                part->target = rand() % 6;
            }
            other = PILLARS - i;
            for (i = 0; i < other; i++) {
                part = &effect_tasks[StartEffectTask(DrawAireTamBlast)];
                part->place = aire_tam_user_place;
                part->place.vx += rand() % 5500 - 2750;
                part->place.vy = 0;
                part->place.vz += rand() % 3000 - 1500;
                part->step.vx = rand() % 0x1000;
                amount = rand() % 20 + 10;
                if (part->step.vx & 1) {
                    part->step.vy = amount;
                } else {
                    part->step.vy = -amount;
                }
                amount = rand() % 0x600 + 0xC00;
                chosen = whole * amount >> 12;
                part->valueC = chosen;
                part->valueD = 0;
                part->stepD = chosen / 2;
                part->target = rand() % 6;
            }
        }
        if (storm->frame >= 128 && storm->frame <= 132) {
            whole = 3000;
            amount = whole * 2;
            for (i = 0; i < ROCKS_A_FRAME; i++) {
                chosen = rand() % ROCK_KINDS;
                rock = &effect_tasks[StartEffectTask(DrawAireTamRock)];
                rock->place = aire_tam_user_place;
                rock->place.vx += rand() % amount - whole;
                rock->place.vy = -(rand() % (whole >> 2) + 450);
                rock->place.vz += rand() % amount - whole;
                rock->step.vy = -(rand() % 350 + 190);
                rock->step.pad = rand() % 32 + 18;
                rock->place.pad = rock->step.vx = rock->step.vz = rand() % 0x1000;
                rock->stepC = rand() % 180 + 96;
                rock->stepD = rand() % 200 + 78;
                other = (aire_tam_rock_sizes[chosen] << 12) / aire_tam_rock_model_sizes[chosen];
                random = rand() % 0xC00 + 0x500;
                rock->valueC = other * random >> 12;
                rock->valueD = chosen;
                rock->target = rand() % 10 + 12;
                rock->otherActor = rock->target - 6;
            }
        }
        if (storm->frame == 128) {
            for (i = 0; i < aire_tam_target_count; i++) {
                whole = aire_tam_target_list[i];
                rock = &effect_tasks[StartEffectTask(RunAireTamThrownTarget)];
                rock->target = whole;
            }
        }
        if (storm->frame == 124) {
            FadeScreenToWhite(1);
        }
        if (storm->frame == 125) {
            FadeScreenFromWhite(4);
        }
        if (storm->frame == 1) {
            PlayEffectSound(32, GetSoundPan(&aire_tam_user_place), 396);
        }
        if (storm->frame == 92) {
            PlayEffectSound(32, GetSoundPan(&aire_tam_user_place), 304);
        }
        if (storm->frame == 126) {
            PlayEffectSound(32, GetSoundPan(&aire_tam_centre), 374);
        }
        if (storm->frame >= LAST_FRAME) {
            storm->state = -1;
            cinematicEffectActive = 0;
        }
        storm->frame++;
    }
}

/*
 * @routine m_wep4 801B39A8 StartAireTamTasks
 * WHAT IT DOES: Starts the tasks of Aire Tam Storm.
 * HOW: Starts the task that changes the buffers for drawing commands and the one that prepares the attack, loads the textures, writes the targets
 *      into a list and marks that an effect has the camera.
 * Entry: the mask of the targets, the actor that attacks. Exit: targets and attacker are kept.
 */
void StartAireTamTasks(s32 targets, s32 user)
{
    s32 i;

    aire_tam_packet_task = &effect_tasks[StartEffectTask(AireTamPacketBufferTask)];
    EffectTexturesLoad(aire_tam_textures, 0, 0, 0);
    StartEffectTask(PrepareAireTam);
    aire_tam_targets = targets;
    aire_tam_target_count = 0;
    for (i = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            aire_tam_target_list[aire_tam_target_count] = i;
            aire_tam_target_count++;
        }
    }
    aire_tam_user = user;
    cinematicEffectActive = 1;
}

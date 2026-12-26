/* Shadow Flare: the orbs that gather at the target and fly off, the dark stage, and the start of the attack. */
#include "shadow_flare.h"

#define ORB_DISTANCE 0x1450             /* how far from the target the orbs come from and go to */
#define GATHERING_ORBS 18
#define ORB_ANGLES 62

/*
 * @routine m_sflea 801B0F7C RunShadowFlareOrbs
 * WHAT IT DOES: Runs the orbs of the attack, its flash, its sounds and the hit.
 * HOW: One orb in each of the first 18 frames flies to the target, by a table of angles. Sparks appear round the target in frames 25 to 36.
 *      From frame 46 on eight orbs in each frame fly off, four by the table and four at random. The target is told of the hit in frame 65.
 * Entry: the running task: the target's place, its size, and in step.vx the next line of the table. Exit: the flash's level.
 */
void RunShadowFlareOrbs(void)
{
    MovingEffectTask *task;
    MovingEffectTask *orb;
    MovingEffectTask *spark;
    EffectMessage *message;
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    s32 range;
    s32 half;
    s32 i;
    s16 level;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->step.vx < GATHERING_ORBS) {
            orb = NEW_TASK(DrawShadowFlareOrb);
            turn.vx = shadow_flare_orb_angles[task->step.vx];
            turn.vy = shadow_flare_orb_second_angles[task->step.vx];
            turn.vz = 0;
            RotMatrix(&turn, &matrix);
            place.vx = ORB_DISTANCE;
            place.vy = 0;
            place.vz = 0;
            ApplyMatrixSV(&matrix, &place, &place);
            place.vx += task->place.vx;
            place.vy += task->place.vy;
            place.vz += task->place.vz;
            orb->place = place;
            orb->step.vx = (task->place.vx - place.vx) / 8;
            orb->step.vy = (task->place.vy - place.vy) / 8;
            orb->step.vz = (task->place.vz - place.vz) / 8;
            orb->valueC = -(task->valueC >> 2);
            orb->valueD = 0;
            task->step.vx++;
        }
        if (task->frame > 24 && task->frame < 37) {
            range = 2600;
            half = range >> 1;
            for (i = 0; i < 2; i++) {
                spark = NEW_TASK(DrawShadowFlareFlicker);
                spark->place.vx = task->place.vx + rand() % range - half;
                spark->place.vy = task->place.vy + rand() % range - half;
                spark->place.vz = task->place.vz + rand() % range - half;
            }
        }
        if (task->step.vx < ORB_ANGLES && task->frame > 45) {
            for (i = 0; i < 4; i++) {
                half = task->step.vx - GATHERING_ORBS;
                orb = NEW_TASK(DrawShadowFlareOrb);
                turn.vx = shadow_flare_orb_angles[half];
                turn.vy = shadow_flare_orb_second_angles[half];
                turn.vz = 0;
                RotMatrix(&turn, &matrix);
                place.vx = ORB_DISTANCE;
                place.vy = 0;
                place.vz = 0;
                ApplyMatrixSV(&matrix, &place, &place);
                place.vx += task->place.vx;
                place.vy += task->place.vy;
                place.vz += task->place.vz;
                orb->place = task->place;
                orb->step.vx = (place.vx - task->place.vx) / 21;
                orb->step.vy = (place.vy - task->place.vy) / 21;
                orb->step.vz = (place.vz - task->place.vz) / 21;
                orb->valueC = 0;
                orb->stepC = rand() % 0x1C00 + 0x400;
                orb->valueD = 1;
                task->step.vx++;
            }
            for (i = 0; i < 4; i++) {
                orb = NEW_TASK(DrawShadowFlareOrb);
                range = rand() % 0x1000;
                half = rand() % 0x1000;
                turn.vx = range;
                turn.vy = half;
                turn.vz = 0;
                RotMatrix(&turn, &matrix);
                place.vx = ORB_DISTANCE;
                place.vy = 0;
                place.vz = 0;
                ApplyMatrixSV(&matrix, &place, &place);
                place.vx += task->place.vx;
                place.vy += task->place.vy;
                place.vz += task->place.vz;
                orb->place = task->place;
                orb->step.vx = (place.vx - task->place.vx) / 21;
                orb->step.vy = (place.vy - task->place.vy) / 21;
                orb->step.vz = (place.vz - task->place.vz) / 21;
                orb->valueC = 0;
                orb->stepC = rand() % 0x1C00 + 0x400;
                orb->valueD = 1;
            }
        }
        if (task->frame == 24) {
            PlayEffectSound(32, GetSoundPan(&task->place), 373);
        } else if (task->frame == 45) {
            PlayEffectSound(32, GetSoundPan(&task->place), 374);
        }
        if (task->frame < 10) {
            shadow_flare_flash.red = shadow_flare_flash.green = shadow_flare_flash.blue = 255;
            shadow_flare_flash.shown = 1;
            level = task->frame * 409;
        } else if (task->frame > 70) {
            level = 0x1000 - (task->frame - 71) * 682;
            if (level < 0) {
                level = 0;
            }
        } else {
            level = 0x1000;
        }
        if (task->frame == 65) {
            if (barrier_targets >> shadow_flare_target & 1) {
                message = NewEffectMessage(6);
            } else {
                message = NewEffectMessage(9);
            }
            message->target = shadow_flare_target;
        }
        if (task->frame >= 77) {
            shadow_flare_flash.shown = 0;
            task->state = -1;
        }
        shadow_flare_flash.level = level;
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B17C8 SetUpShadowFlare
 * WHAT IT DOES: Starts the orbs and the blast at the target, with the sound.
 * HOW: The blast's size is the target's radius and 512, at most 1900, and its place that far above the ground.
 * Entry: the running task, which ends. Exit: nothing.
 */
void SetUpShadowFlare(void)
{
    MovingEffectTask *task;
    MovingEffectTask *blast;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    task = NEW_TASK(RunShadowFlareOrbs);
    GetActorBonePosition(shadow_flare_target, battleModels[shadow_flare_target].centerPart, &task->place);
    task->step.vx = 0;
    task->valueC = battleModels[shadow_flare_target].bodyRadius + 512;
    if (task->valueC > 1900) {
        task->valueC = 1900;
    }
    task->place.vy = -task->valueC;
    blast = NEW_TASK(StartShadowFlareBlast);
    blast->place = task->place;
    blast->valueC = task->valueC << 1;
    PlayEffectSound(32, GetSoundPan(&task->place), 372);
}

/*
 * @routine m_sflea 801B1938 RunShadowFlareScene
 * WHAT IT DOES: Runs the stage of the attack: all actors and the stage go dark, and come back at the end.
 * HOW: Keeps the actors' fade colours, sets them to black, fades in 8 frames and back from frame 85 on. While the flash runs its colour stands
 *      behind the actors in place of the stage.
 * Entry: the running task. Exit: nothing.
 */
void RunShadowFlareScene(void)
{
    MovingEffectTask *task;
    CVECTOR colour;
    s32 shade;
    s32 i;
    s16 level;

    if (shadow_flare_flash.shown) {
        SetFarColor(shadow_flare_flash.red, shadow_flare_flash.green, shadow_flare_flash.blue);
        colour.r = colour.g = colour.b = 0;
        DpqColor(&colour, shadow_flare_flash.level, &colour);
        shadow_flare_flash.shown = 1;
        FillShadowFlareBackground(colour.r, colour.g, colour.b);
        stage_hide_flags |= 7;
    } else {
        stage_hide_flags &= 0xF8;
    }
    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (!task->frame) {
            for (i = 0; i < ACTORS; i++) {
                shadow_flare_saved_colours[i].transparency = battleModels[i].transparency;
                shadow_flare_saved_colours[i].pulseTimer = battleModels[i].pulseTimer;
                shadow_flare_saved_colours[i].red = battleModels[i].red;
                shadow_flare_saved_colours[i].green = battleModels[i].green;
                shadow_flare_saved_colours[i].blue = battleModels[i].blue;
                battleModels[i].displayFlags |= ACTOR_FADED;
                battleModels[i].transparency = 0;
                battleModels[i].red = battleModels[i].green = battleModels[i].blue = 0;
            }
        }
        if (task->frame < 8) {
            shade = task->frame * 512;
            for (i = 0; i < ACTORS; i++) {
                battleModels[i].transparency = shade;
            }
        } else if (task->frame >= 85) {
            shade = 0x1000 - (task->frame - 85) * 512;
            if (shade < 0) {
                shade = 0;
            }
            for (i = 0; i < ACTORS; i++) {
                battleModels[i].transparency = shade;
            }
        }
        if (task->frame < 8) {
            level = task->frame * 512;
            if (level > 0x1000) {
                level = 0x1000;
            }
        } else if (task->frame >= 85) {
            level = 0x1000 - (task->frame - 85) * 512;
            if (level < 0) {
                level = 0;
            }
        } else {
            level = 0x1000;
        }
        if (task->frame == 8) {
            StartEffectTask(SetUpShadowFlare);
        }
        if (task->frame >= 93) {
            for (i = 0; i < ACTORS; i++) {
                battleModels[i].displayFlags &= ~ACTOR_FADED;
                battleModels[i].transparency = shadow_flare_saved_colours[i].transparency;
                battleModels[i].pulseTimer = shadow_flare_saved_colours[i].pulseTimer;
                battleModels[i].red = shadow_flare_saved_colours[i].red;
                battleModels[i].green = shadow_flare_saved_colours[i].green;
                battleModels[i].blue = shadow_flare_saved_colours[i].blue;
            }
            level = 0;
            task->state = -1;
        }
        STAGE_FADE->level = level;
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B1D3C BeginShadowFlare
 * WHAT IT DOES: Starts Shadow Flare on the first of the targets.
 * HOW: Starts the task that changes the packet buffers, loads the textures, finds the lowest target and starts the stage's task.
 * Entry: a bit for each target. Exit: nothing.
 */
void BeginShadowFlare(s32 targets)
{
    s32 i;
    s32 found;

    shadow_flare_buffer_task = NEW_TASK(ShadowFlarePacketBufferTask);
    EffectTexturesLoad(shadow_flare_textures, 0, 0, 0);
    for (i = 0, found = 0; i < ACTORS; i++) {
        if (targets >> i & 1) {
            found++;
            if (found == 1) {
                shadow_flare_target = i;
            }
        }
    }
    StartEffectTask(RunShadowFlareScene);
    STAGE_FADE->red = STAGE_FADE->green = STAGE_FADE->blue = 0;
    shadow_flare_flash.shown = 0;
}

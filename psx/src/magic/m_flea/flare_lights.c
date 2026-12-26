/* The spell Flare: the lights that gather at the target and fly off, the start of the blast, the dark stage and the start of the spell. */
#include "flare.h"

#define LIGHT_DISTANCE 0x1450           /* how far from the target the lights come from and go to */
#define GATHERING_LIGHTS 18
#define LIGHT_ANGLES 62

extern u8 flare_textures[];
extern s16 flare_flicker_pictures[];
extern TintedSpriteRequest flare_flicker_request;
extern TintedSpriteRequest flare_light_request;
extern s16 flare_light_pitches[];
extern s16 flare_light_directions[];
extern MovingEffectTask *flare_packet_task;
extern s32 flare_target;

extern void FlarePacketBufferTask(void);
extern void DrawFlareShell(void);
extern void DrawFlareGroundFire(void);
extern void DrawFlareGroundFireSlow(void);
extern void DrawFlareBall(void);
extern void DrawFlareRing(void);

/*
 * @routine m_flea 801B0880 DrawFlareFlicker
 * WHAT IT DOES: Draws a spark near the target.
 * HOW: A sprite whose pictures go by a table of twelve.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawFlareFlicker(void)
{
    LightTask *task;

    task = THIS_TASK(LightTask);
    PlaceScaledBillboard(&task->place, 0x1800, 0);
    flare_flicker_request.frame = flare_flicker_pictures[task->frame];
    DRAW_SPRITE(&flare_flicker_request, flare_packet_pointer);
    if (task->frame >= 11) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_flea 801B094C DrawFlareLight
 * WHAT IT DOES: Draws one light and moves it on.
 * HOW: One that comes to the target gets smaller and goes through eight pictures. One that leaves it keeps its size, goes through them backwards at
 *      half the speed and fades from frame 8 on.
 * Entry: nothing; the running task has the place, the step, the size and which of the two it is. Exit: the packet pointer moves on.
 */
void DrawFlareLight(void)
{
    LightTask *task;
    s16 size;
    s16 last;
    s16 shade;

    task = THIS_TASK(LightTask);
    if (task->leaves) {
        size = task->size;
        flare_light_request.frame = 7 - (task->frame >> 1);
        last = 14;
        shade = MIDDLE_BRIGHTNESS;
        if (task->frame >= 8) {
            shade -= (task->frame - 8) * 21;
        }
        flare_light_request.colour.r = flare_light_request.colour.g = flare_light_request.colour.b = shade;
    } else {
        size = 0x2000 - task->frame * 512;
        flare_light_request.frame = task->frame;
        last = 7;
    }
    PlaceScaledBillboard(&task->place, size, task->nearer);
    DRAW_SPRITE(&flare_light_request, flare_packet_pointer);
    if (task->frame >= last) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
    }
}

/*
 * @routine m_flea 801B0ACC RunFlareBlast
 * WHAT IT DOES: Starts all parts of the blast after 44 frames.
 * HOW: Each grows so that it has the size of the target, by the width of its model, after 16 or 24 frames. The shells and the ball stand half that
 *      size above the ground.
 * Entry: nothing; the running task has the place and the size, and ends. Exit: nothing.
 */
void RunFlareBlast(void)
{
    FlareTask *task;
    BlastTask *wave;
    BlastTask *part;

    if (!battle_paused) {
        task = THIS_TASK(FlareTask);
        if (task->frame == 44) {
            wave = NEW_TASK(BlastTask, DrawFlareRing);
            wave->place = task->place;
            wave->place.vy = 0;
            wave->size = 0;
            wave->growth = (task->size << 12) / 288 / 24;
            part = NEW_TASK(BlastTask, DrawFlareGroundFire);
            part->place = wave->place;
            part->angle = 0;
            part->firstAngle = 0;
            part->spin = -128;
            part->size = 0;
            part->growth = (task->size << 12) / 1075 / 16;
            part = NEW_TASK(BlastTask, DrawFlareGroundFireSlow);
            part->place = wave->place;
            part->angle = 0;
            part->firstAngle = 0;
            part->spin = -64;
            part->size = 0;
            part->growth = (task->size << 12) / 1475 / 16;
            part = NEW_TASK(BlastTask, DrawFlareShell);
            part->place = wave->place;
            part->place.vy = -(task->size >> 1);
            part->angle = 0;
            part->firstAngle = 0;
            part->spin = -128;
            part->size = 0;
            part->growth = (task->size << 12) / 750 / 24;
            part = NEW_TASK(BlastTask, DrawFlareShell);
            part->place = wave->place;
            part->place.vy = -(task->size >> 1);
            part->angle = 0;
            part->firstAngle = 0x200;
            part->spin = -64;
            part->size = 0;
            part->growth = (task->size << 12) / 800 / 24;
            part = NEW_TASK(BlastTask, DrawFlareBall);
            part->place = wave->place;
            part->place.vy = -(task->size >> 1);
            part->picture = 0;
            part->spin = task->size >> 3;
            part->size = 0;
            part->growth = (task->size << 12) / 384 / 24;
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_flea 801B0E34 RunFlareLights
 * WHAT IT DOES: Runs the lights of Flare, its sounds, the dark stage and the hit.
 * HOW: One light in each of the first 18 frames flies to the target, by a table of angles. Sparks appear round the target in frames 25 to 36. From
 *      frame 46 on four lights in each frame fly off, by the rest of the table. The stage fades to a dark red over the first 10 frames and comes back
 *      from frame 64 on. The target is hit in frame 58; frame 70 ends it.
 * Entry: nothing; the running task has the target's place, its size and the next line of the table. Exit: the stage's colour and fade are set.
 */
void RunFlareLights(void)
{
    FlareTask *task;
    LightTask *light;
    LightTask *spark;
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    s32 range;
    s32 half;
    s32 i;
    s16 level;

    if (!battle_paused) {
        task = THIS_TASK(FlareTask);
        if (task->light < GATHERING_LIGHTS) {
            light = NEW_TASK(LightTask, DrawFlareLight);
            turn.vx = flare_light_pitches[task->light];
            turn.vy = flare_light_directions[task->light];
            turn.vz = 0;
            RotMatrix(&turn, &matrix);
            place.vx = LIGHT_DISTANCE;
            place.vy = 0;
            place.vz = 0;
            ApplyMatrixSV(&matrix, &place, &place);
            place.vx += task->place.vx;
            place.vy += task->place.vy;
            place.vz += task->place.vz;
            light->place = place;
            light->step.vx = (task->place.vx - place.vx) / 8;
            light->step.vy = (task->place.vy - place.vy) / 8;
            light->step.vz = (task->place.vz - place.vz) / 8;
            light->nearer = -(task->size >> 2);
            light->leaves = 0;
            task->light++;
        }
        if (task->frame > 24 && task->frame < 37) {
            range = 2600;
            half = range >> 1;
            for (i = 0; i < 2; i++) {
                spark = NEW_TASK(LightTask, DrawFlareFlicker);
                spark->place.vx = task->place.vx + rand() % range - half;
                spark->place.vy = task->place.vy + rand() % range - half;
                spark->place.vz = task->place.vz + rand() % range - half;
            }
        }
        if (task->light < LIGHT_ANGLES && task->frame > 45) {
            for (i = 0; i < 4; i++) {
                half = task->light - GATHERING_LIGHTS;
                light = NEW_TASK(LightTask, DrawFlareLight);
                turn.vx = flare_light_pitches[half];
                turn.vy = flare_light_directions[half];
                turn.vz = 0;
                RotMatrix(&turn, &matrix);
                place.vx = LIGHT_DISTANCE;
                place.vy = 0;
                place.vz = 0;
                ApplyMatrixSV(&matrix, &place, &place);
                place.vx += task->place.vx;
                place.vy += task->place.vy;
                place.vz += task->place.vz;
                light->place = task->place;
                light->step.vx = (place.vx - task->place.vx) / 21;
                light->step.vy = (place.vy - task->place.vy) / 21;
                light->step.vz = (place.vz - task->place.vz) / 21;
                light->nearer = 0;
                light->size = rand() % 0x1C00 + 0x400;
                light->leaves = 1;
                task->light++;
            }
        }
        if (task->frame == 24) {
            PlayEffectSound(32, GetSoundPan(&task->place), 373);
        } else if (task->frame == 45) {
            PlayEffectSound(32, GetSoundPan(&task->place), 374);
        }
        if (task->frame < 10) {
            STAGE_FADE->red = 32;
            STAGE_FADE->green = STAGE_FADE->blue = 0;
            level = task->frame * 358;
        } else if (task->frame >= 64) {
            level = DARK_STAGE - (task->frame - 64) * 597;
            if (level < 0) {
                level = 0;
            }
        } else {
            level = DARK_STAGE;
        }
        if (task->frame == 58) {
            ShowTargetHit(flare_target);
        }
        if (task->frame >= 70) {
            level = 0;
            STAGE_FADE->red = 0;
            task->state = -1;
        }
        STAGE_FADE->level = level;
        task->frame++;
    }
}

/*
 * @routine m_flea 801B147C PlaceFlare
 * WHAT IT DOES: Starts the lights and the blast at the target, one frame after the spell itself.
 * HOW: The size is the target's radius and 512, at most 1900, and the place that far above the ground. The blast gets twice the size.
 * Entry: nothing; the running task ends. Exit: nothing.
 */
void PlaceFlare(void)
{
    FlareTask *task;
    FlareTask *blast;

    task = THIS_TASK(FlareTask);
    task->state = -1;
    task = NEW_TASK(FlareTask, RunFlareLights);
    GetActorBonePosition(flare_target, battleModels[flare_target].centerPart, &task->place);
    task->light = 0;
    task->size = battleModels[flare_target].bodyRadius + 512;
    if (task->size > LARGEST_TARGET) {
        task->size = LARGEST_TARGET;
    }
    task->place.vy = -task->size;
    blast = NEW_TASK(FlareTask, RunFlareBlast);
    blast->place = task->place;
    blast->size = task->size << 1;
}

/*
 * @routine m_flea 801B15CC StartFlareOnTarget
 * WHAT IT DOES: Starts the spell Flare on the first of the targets.
 * HOW: Starts the task that changes the packet buffers, loads the textures, finds the lowest target, starts the task that sets everything up and
 *      plays the sound.
 * Entry: a bit for each target. Exit: the target is kept for the hit.
 */
void StartFlareOnTarget(s32 targets)
{
    s32 i;
    s32 found;

    flare_packet_task = NEW_TASK(MovingEffectTask, FlarePacketBufferTask);
    EffectTexturesLoad(flare_textures, 0, 0, 0);
    for (i = 0, found = 0; i < ACTORS; i++) {
        if (targets >> i & 1) {
            found++;
            if (found == 1) {
                flare_target = i;
            }
        }
    }
    StartEffectTask(PlaceFlare);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 372);
}

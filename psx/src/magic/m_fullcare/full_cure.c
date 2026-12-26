/* The spell FullCure: waves spread on the ground round the target, lights rise, more lights fall and spin inwards, and a pillar of light whose
 * colours run stands over it all. */
#include "../m_raise/spell_calls.h"

#define LIGHTS 200
#define LIGHTS_PER_FRAME 3
#define PALETTE_COLOURS 16
#define WAVE_FRAMES 15
#define FRAME_WAVES 5
#define FRAME_RISING 10
#define FRAME_FALLING 15
#define FRAME_PILLAR 25
#define FRAME_HIT 35
#define FRAME_END 75

/* One light. */
typedef struct {
    s16 state;                  /* 00: -1 ends the light */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR turn;               /* 0C: a rising light has its speed in vy */
    s16 size;                   /* 14 */
    s16 radius;                 /* 16: how far a falling light is from its place */
    s16 fallSpeed;              /* 18 */
    s16 unk1A;                  /* 1A */
} CureLight;

/* Working memory for a falling light, in the fast RAM. */
typedef struct {
    SVECTOR point;              /* 00 */
    MATRIX matrix;              /* 08 */
} CureLightWork;

typedef struct { u8 bytes[0x10000]; } CurePacketBuffer;

#define SET_GREY(request, shade) (request).colour.r = (request).colour.g = (request).colour.b = (shade)

extern u8 full_cure_textures[];
extern u16 full_cure_pillar_colours[PALETTE_COLOURS];
extern ModelDrawRequest full_cure_wave_request;
extern MATRIX full_cure_wave_matrix;
extern MATRIX *full_cure_wave_view;
extern SpriteRectRequest full_cure_rising_light_request;
extern SpriteRectRequest full_cure_falling_light_request;
extern CureLightWork *full_cure_light_work;
extern ModelDrawRequest full_cure_pillar_request;
extern MATRIX full_cure_pillar_matrix;
extern RECT full_cure_pillar_palette_area;
extern s32 full_cure_paused_frames;
extern MATRIX *full_cure_pillar_view;
extern CurePacketBuffer full_cure_packet_buffers[2];
extern void *full_cure_packets;
extern u16 full_cure_pillar_palettes[PALETTE_COLOURS][PALETTE_COLOURS];
extern CureLight full_cure_lights[LIGHTS];
extern void (*full_cure_light_routines[LIGHTS])(CureLight *light);
extern s16 effect_task_count;

extern void ImageQueueLoad(RECT *area, u16 *colours);
extern void ParticlesClear(void);
extern void StartFullCureOnTarget(s32 target);

/*
 * @routine m_fullcare 801B0044 TakeFullCureLight
 * WHAT IT DOES: Takes a free light and gives it its routine.
 * HOW: Goes through the list from its start.
 * Entry: the routine that draws and moves it. Exit: the light, or 0 when all are in use.
 */
CureLight *TakeFullCureLight(void (*run)(CureLight *light))
{
    s32 i;

    for (i = 0; i < LIGHTS; i++) {
        if (!full_cure_light_routines[i]) {
            full_cure_light_routines[i] = run;
            full_cure_lights[i].state = 0;
            full_cure_lights[i].frame = 0;
            return &full_cure_lights[i];
        }
    }
    return 0;
}

/*
 * @routine m_fullcare 801B00BC RunFullCureLights
 * WHAT IT DOES: Draws and moves all lights.
 * HOW: A light whose state has become -1 is free again. The task ends when no light is left and no other task runs.
 * Entry: nothing. Exit: nothing.
 */
void RunFullCureLights(void)
{
    MovingEffectTask *task;
    s32 count;
    s32 i;

    task = &effect_tasks[current_effect_task];
    count = 0;
    for (i = 0; i < LIGHTS; i++) {
        if (full_cure_light_routines[i]) {
            full_cure_light_routines[i](&full_cure_lights[i]);
            if (full_cure_lights[i].state == -1) {
                full_cure_light_routines[i] = 0;
            } else {
                count++;
            }
        }
    }
    if (!count && effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_fullcare 801B01B4 DrawFullCureWave
 * WHAT IT DOES: Draws one wave that spreads on the ground.
 * HOW: A model that grows and fades for 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawFullCureWave(void)
{
    MovingEffectTask *task;
    s32 part;

    task = &effect_tasks[current_effect_task];
    if (task->frame < WAVE_FRAMES) {
        part = (task->frame << 12) / WAVE_FRAMES;
        full_cure_wave_matrix.m[0][0] = full_cure_wave_matrix.m[1][2] = full_cure_wave_matrix.m[2][1] = (part * 0x780 >> 12) + 0x80;
        full_cure_wave_request.fade = part;
    } else {
        task->state = -1;
        return;
    }
    full_cure_wave_matrix.t[0] = task->place.vx;
    full_cure_wave_matrix.t[1] = 0;
    full_cure_wave_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &full_cure_wave_matrix, full_cure_wave_view);
    SetRotMatrix(full_cure_wave_view);
    SetTransMatrix(full_cure_wave_view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&full_cure_wave_request, full_cure_packets);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_fullcare 801B0324 StartFullCureWaves
 * WHAT IT DOES: Sends out the waves.
 * HOW: One every fifth frame, for 30 frames.
 * Entry: nothing; the running task holds the place. Exit: nothing.
 */
void StartFullCureWaves(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame % 5 == 0) {
            made = &effect_tasks[StartEffectTask(DrawFullCureWave)];
            made->place = task->place;
        }
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fullcare 801B0410 DrawFullCureRisingLight
 * WHAT IT DOES: Draws one rising light and moves it on.
 * HOW: A sprite that faces the camera. It is bright for 10 frames and gets dark in 5. It rises more slowly from frame to frame.
 * Entry: the light. Exit: the packet pointer moves on.
 */
void DrawFullCureRisingLight(CureLight *light)
{
    s32 frame;
    s32 part;

    frame = light->frame;
    if (frame < 10) {
        SET_GREY(full_cure_rising_light_request, 128);
    } else {
        frame -= 10;
        if (frame < 5) {
            part = (frame << 12) / 5;
            SET_GREY(full_cure_rising_light_request, (part * -128 >> 12) + 128);
        } else {
            light->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&light->place, light->size, 0);
    DRAW_SPRITE_RECT(&full_cure_rising_light_request, full_cure_packets);
    if (!battle_paused) {
        light->frame++;
        light->place.vy += light->turn.vy;
        light->turn.vy = light->turn.vy * 0xF80 >> 12;
    }
}

/*
 * @routine m_fullcare 801B0528 StartFullCureRisingLights
 * WHAT IT DOES: Lets lights rise from the ground.
 * HOW: Three in each of 20 frames, at random points up to 1000 from the place, with a random speed and size.
 * Entry: nothing; the running task holds the place. Exit: nothing.
 */
void StartFullCureRisingLights(void)
{
    MovingEffectTask *task;
    CureLight *light;
    s32 distance;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < LIGHTS_PER_FRAME; i++) {
            light = TakeFullCureLight(DrawFullCureRisingLight);
            distance = rand() % 1000;
            angle = rand() & 0xFFF;
            light->place.vx = task->place.vx + (distance * rsin(angle) >> 12);
            light->place.vy = 0;
            light->place.vz = task->place.vz + (distance * rcos(angle) >> 12);
            light->turn.vy = -(rand() % 200 + 200);
            light->size = rand() % 0x400 + 0x400;
        }
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fullcare 801B06C8 DrawFullCureFallingLight
 * WHAT IT DOES: Draws one falling light and moves it on.
 * HOW: The light turns about its place at a given distance, and the place falls. It gets bright in 5 frames, stays so for 25 and gets dark in 5.
 * Entry: the light. Exit: the packet pointer moves on.
 */
void DrawFullCureFallingLight(CureLight *light)
{
    s32 frame;
    s32 part;

    frame = light->frame;
    if (frame < 5) {
        part = (frame << 12) / 5;
        SET_GREY(full_cure_falling_light_request, part * 128 >> 12);
    } else {
        frame -= 5;
        if (frame < 25) {
            SET_GREY(full_cure_falling_light_request, 128);
        } else {
            frame -= 25;
            if (frame < 5) {
                part = (frame << 12) / 5;
                SET_GREY(full_cure_falling_light_request, (part * -128 >> 12) + 128);
            } else {
                light->state = -1;
                return;
            }
        }
    }
    RotMatrixYXZ(&light->turn, &full_cure_light_work->matrix);
    full_cure_light_work->point.vx = light->radius;
    full_cure_light_work->point.vy = full_cure_light_work->point.vz = 0;
    ApplyMatrixSV(&full_cure_light_work->matrix, &full_cure_light_work->point, &full_cure_light_work->point);
    full_cure_light_work->point.vx += light->place.vx;
    full_cure_light_work->point.vy += light->place.vy;
    full_cure_light_work->point.vz += light->place.vz;
    PlaceScaledBillboard(&full_cure_light_work->point, light->size, 0);
    DRAW_SPRITE_RECT(&full_cure_falling_light_request, full_cure_packets);
    if (!battle_paused) {
        light->frame++;
        light->place.vy += light->fallSpeed;
        light->turn.vx += 18;
        light->turn.vy += 69;
        light->turn.vz += 120;
    }
}

/*
 * @routine m_fullcare 801B089C StartFullCureFallingLights
 * WHAT IT DOES: Lets lights fall from above.
 * HOW: Three in each of 20 frames, 3000 above random points 500 to 3000 from the place, with a random turn, size, distance and speed.
 * Entry: nothing; the running task holds the place. Exit: nothing.
 */
void StartFullCureFallingLights(void)
{
    MovingEffectTask *task;
    CureLight *light;
    s32 distance;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < LIGHTS_PER_FRAME; i++) {
            light = TakeFullCureLight(DrawFullCureFallingLight);
            distance = rand() % 2500 + 500;
            angle = rand() & 0xFFF;
            light->place.vx = task->place.vx + (distance * rsin(angle) >> 12);
            light->place.vy = -3000;
            light->place.vz = task->place.vz + (distance * rcos(angle) >> 12);
            light->turn.vx = rand() & 0xFFF;
            light->turn.vy = rand() & 0xFFF;
            light->turn.vz = rand() & 0xFFF;
            light->size = rand() % 0x400 + 0x400;
            light->radius = rand() % 190 + 10;
            light->fallSpeed = rand() % 50 + 35;
        }
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fullcare 801B0AB4 DrawFullCurePillar
 * WHAT IT DOES: Draws the pillar of light.
 * HOW: A model that comes out of black in 10 frames, gets thin over 40 and fades in the last 20 of them. Its palette is replaced by the next of
 *      the 16 shifted ones in every frame, also while the battle is paused.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawFullCurePillar(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        part = (frame << 12) / 10;
        full_cure_pillar_matrix.m[0][0] = full_cure_pillar_matrix.m[2][2] = 0x1000;
        full_cure_pillar_request.fade = 0x1000 - part;
    } else {
        frame -= 10;
        if (frame < 40) {
            part = (frame << 12) / 40;
            full_cure_pillar_matrix.m[0][0] = full_cure_pillar_matrix.m[2][2] = (part * -0x1000 >> 12) + 0x1000;
            if (frame < 20) {
                full_cure_pillar_request.fade = 0;
            } else {
                part = (frame - 20 << 12) / 20;
                full_cure_pillar_request.fade = part;
            }
        } else {
            task->state = -1;
            return;
        }
    }
    full_cure_pillar_matrix.t[0] = task->place.vx;
    full_cure_pillar_matrix.t[1] = 0;
    full_cure_pillar_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &full_cure_pillar_matrix, full_cure_pillar_view);
    SetRotMatrix(full_cure_pillar_view);
    SetTransMatrix(full_cure_pillar_view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&full_cure_pillar_request, full_cure_packets);
    if (!battle_paused) {
        task->frame++;
        ImageQueueLoad(&full_cure_pillar_palette_area, full_cure_pillar_palettes[task->frame & 0xF]);
    } else {
        ImageQueueLoad(&full_cure_pillar_palette_area, full_cure_pillar_palettes[full_cure_paused_frames & 0xF]);
        full_cure_paused_frames++;
    }
}

/*
 * @routine m_fullcare 801B0D04 RunFullCure
 * WHAT IT DOES: Runs FullCure at one target frame by frame.
 * HOW: Frame 0 darkens the stage, 5 starts the waves, 10 the rising lights, 15 the falling ones and 25 the pillar. Frame 35 tells the battle of
 *      the cure, 75 brings the stage's light back and ends it.
 * Entry: nothing; the running task holds the place, and the target's number as its state. Exit: nothing.
 */
void RunFullCure(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            stage_colour_red = 0;
            stage_colour_green = 0;
            stage_colour_blue = 0;
            FadeStageBrightness(0x800, 5);
        }
        if (task->frame == FRAME_WAVES) {
            made = &effect_tasks[StartEffectTask(StartFullCureWaves)];
            made->place = task->place;
        }
        if (task->frame == FRAME_RISING) {
            made = &effect_tasks[StartEffectTask(StartFullCureRisingLights)];
            made->place = task->place;
        }
        if (task->frame == FRAME_FALLING) {
            made = &effect_tasks[StartEffectTask(StartFullCureFallingLights)];
            made->place = task->place;
        }
        if (task->frame == FRAME_PILLAR) {
            made = &effect_tasks[StartEffectTask(DrawFullCurePillar)];
            made->place = task->place;
        }
        if (task->frame == FRAME_HIT) {
            ShowTargetHit(task->state);
        }
        if (task->frame == FRAME_END) {
            FadeStageBrightness(0, 5);
        }
        if (task->frame == FRAME_END) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_fullcare 801B0F78 SwitchFullCurePacketBuffer
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than three effects' tasks are
 *      left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void SwitchFullCurePacketBuffer(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    full_cure_packets = &full_cure_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 3) {
        task->state = -1;
    }
}

/*
 * @routine m_fullcare 801B0FD8 MakeFullCurePillarPalettes
 * WHAT IT DOES: Makes the 16 palettes of the pillar.
 * HOW: Each has the same colours as the one before, shifted by one place.
 * Entry: nothing. Exit: nothing.
 */
void MakeFullCurePillarPalettes(void)
{
    u16 *colours;
    s32 i;
    s32 j;

    colours = full_cure_pillar_colours;
    for (i = 0; i < PALETTE_COLOURS; i++) {
        for (j = 0; j < PALETTE_COLOURS; j++) {
            full_cure_pillar_palettes[i][j] = colours[(j + i) & 0xF];
        }
    }
}

/*
 * @routine m_fullcare 801B1034 StartFullCureOnTargets
 * WHAT IT DOES: Starts the whole effect.
 * HOW: The textures, the pillar's palettes, the buffer for drawing commands, the lights, the cure at all targets at once, and the sound.
 * Entry: the targets as bits, the caster. Exit: nothing.
 */
void StartFullCureOnTargets(s32 targets, s32 caster)
{
    EffectTexturesLoad(full_cure_textures, 0, 0, 0);
    MakeFullCurePillarPalettes();
    StartEffectTask(SwitchFullCurePacketBuffer);
    ParticlesClear();
    StartEffectTask(RunFullCureLights);
    ForEachTarget(targets, caster, 0, StartFullCureOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 510);
}

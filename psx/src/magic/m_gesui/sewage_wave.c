/* The enemy attack that sends a wave of sewage at the targets: a net of water that covers the ground and rises where the wave is, and splashes. */
#include "../m_gas/attack_calls.h"
#include "gte.h"

#define COLUMNS 16
#define ROWS 16
#define ROWS_BEHIND 4                   /* rows drawn before the first one */
#define CELL 1000                       /* side of a cell of the net */
#define TILE_SHIFT 6                    /* its side in the texture is 64 */
#define WATER_LOW 200                   /* the still water lies this much above the ground */
#define FULL_LIGHT 128
#define ANGLES 0x1000

extern u8 sewage_wave_textures[];
extern s16 sewage_wave_direction;
extern TintedSpriteRequest sewage_wave_splash_sprite;
extern SpriteSequence *sewage_wave_splash_animations[];
extern s16 sewage_wave_light;
extern s16 sewage_wave_speed;
extern POLY_FT4 *sewage_wave_packets;
extern s16 sewage_wave_sines[];
extern s16 sewage_wave_targets;

extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);

extern void SewageWavePacketBufferTask(void);

/*
 * @routine m_gesui 801B00AC DrawSewageWaveSplash
 * WHAT IT DOES: Draws one splash at a target.
 * HOW: One of two animated sprites that faces the camera, one picture for each frame. The second one is larger.
 * Entry: nothing; the running task holds the place and, in stepD, which sprite. Exit: the packet pointer moves on.
 */
void DrawSewageWaveSplash(void)
{
    MovingEffectTask *splash;

    splash = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&splash->place, splash->stepD == 0 ? 0x1800 : 0x2800, 0);
    sewage_wave_splash_sprite.frame = splash->frame;
    sewage_wave_splash_sprite.animation = sewage_wave_splash_animations[splash->stepD];
    DRAW_SPRITE(&sewage_wave_splash_sprite, sewage_wave_packets);
    if (!battle_paused) {
        splash->frame++;
        if (splash->frame == sewage_wave_splash_animations[splash->stepD]->frames) {
            splash->state = -1;
        }
    }
}

/*
 * @routine m_gesui 801B01AC SewageWaveMirrorTexture
 * WHAT IT DOES: Mirrors the two ends of a cell's side in the texture.
 * HOW: Each end is taken from 256; 0 and 255 stand for the texture's two edges.
 * Entry: the coordinates of the near and the far end. Exit: both are changed.
 */
void SewageWaveMirrorTexture(u8 *near, u8 *far)
{
    if (*near == 0) {
        *near = 255;
    } else {
        *near = 256 - *near;
    }
    if (*far == 255) {
        *far = 0;
    } else {
        *far = 256 - *far;
    }
}

/*
 * @routine m_gesui 801B01FC SewageWaveHeight
 * WHAT IT DOES: Gives the height of the water at one corner of the net.
 * HOW: Half of a sine wave, 2500 high, highest in the middle column and lower to both sides along a sine. Outside the half wave the water is flat.
 *      Both come from the table of sines.
 * Entry: the angle on the wave, the column. Exit: the height, below 0 upwards.
 */
s16 SewageWaveHeight(s16 angle, s16 column)
{
    s16 height;

    if (angle < 0 || angle > 0x800) {
        angle = 0;
    }
    height = -sewage_wave_sines[angle] * 2500 >> 12;
    height = sewage_wave_sines[column * 96 + 256] * height >> 12;
    return height;
}

/*
 * @routine m_gesui 801B0290 DrawSewageWater
 * WHAT IT DOES: Draws the water and moves the wave on.
 * HOW: A net of 16 columns and 20 rows of textured quads. The net moves with the wave and starts anew every 1000 units, so its rows and their texture
 *      stay on the ground. Each second half of eight cells is mirrored. The water comes in over 4 frames and fades from frame 43 on; the wave gets a
 *      little slower in each frame. It ends after 50 frames.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawSewageWater(void)
{
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    s32 depth;
    u16 palette;
    u16 page;
    MovingEffectTask *water;
    POLY_FT4 *quad;
    s16 distance;
    s16 row;
    s16 column;
    s16 line;

    water = &effect_tasks[current_effect_task];
    distance = water->frame * sewage_wave_speed - CELL;
    page = GetTPage(0, 1, 768, 0);
    palette = GetClut(128, 480);
    quad = sewage_wave_packets;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    for (row = -ROWS_BEHIND; row < ROWS; row++) {
        for (column = 0; column < COLUMNS; column++) {
            line = row - distance / CELL;
            a.vx = (column - COLUMNS / 2) * CELL;
            a.vz = (distance + (line - ROWS / 2) * CELL) * sewage_wave_direction;
            b.vx = (column - COLUMNS / 2) * CELL + CELL;
            b.vz = (distance + (line - ROWS / 2) * CELL) * sewage_wave_direction;
            c.vx = (column - COLUMNS / 2) * CELL;
            c.vz = (distance + (line - ROWS / 2) * CELL + CELL) * sewage_wave_direction;
            d.vx = (column - COLUMNS / 2) * CELL + CELL;
            d.vz = (distance + (line - ROWS / 2) * CELL + CELL) * sewage_wave_direction;
            a.vy = SewageWaveHeight(water->frame * 160 - line * 400, column) - WATER_LOW;
            c.vy = SewageWaveHeight(water->frame * 160 - (line + 1) * 400, column) - WATER_LOW;
            b.vy = SewageWaveHeight(water->frame * 160 - line * 400, column + 1) - WATER_LOW;
            d.vy = SewageWaveHeight(water->frame * 160 - (line + 1) * 400, column + 1) - WATER_LOW;
            gte_ldv3(&a, &b, &c);
            gte_rtpt();
            gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
            gte_ldv0(&d);
            gte_rtps();
            gte_stsxy(&quad->x3);
            gte_avsz4();
            gte_stotz(&depth);
            if (depth > 0) {
                quad->tag = 0x9000000;
                setColour0(quad, sewage_wave_light * 0x10101 + (sewage_wave_light != FULL_LIGHT ? 0x2E000000 : 0x2C000000));
                quad->u0 = column << TILE_SHIFT;
                quad->v0 = line << TILE_SHIFT;
                quad->u1 = (column + 1) << TILE_SHIFT;
                quad->v1 = line << TILE_SHIFT;
                quad->u2 = column << TILE_SHIFT;
                quad->v2 = (line + 1) << TILE_SHIFT;
                quad->u3 = (column + 1) << TILE_SHIFT;
                quad->v3 = (line + 1) << TILE_SHIFT;
                if (!quad->u1) {
                    quad->u1 = quad->u3 = 255;
                }
                if (!quad->v2) {
                    quad->v2 = quad->v3 = 255;
                }
                if ((column & 7) >= 4) {
                    SewageWaveMirrorTexture(&quad->u0, &quad->u1);
                    SewageWaveMirrorTexture(&quad->u2, &quad->u3);
                }
                if ((line & 7) >= 4) {
                    SewageWaveMirrorTexture(&quad->v0, &quad->v2);
                    SewageWaveMirrorTexture(&quad->v1, &quad->v3);
                }
                quad->tpage = page;
                quad->clut = palette;
                addPrim(&battle_frame->depths[depth >> 2], quad);
                quad++;
            }
        }
    }
    sewage_wave_packets = quad;
    if (!battle_paused) {
        sewage_wave_speed -= 3;
        if (water->frame < 4) {
            sewage_wave_light += 32;
        }
        if (water->frame > 42) {
            sewage_wave_light -= 16;
        }
        water->frame++;
        if (water->frame == 50) {
            water->state = -1;
        }
    }
}

/*
 * @routine m_gesui 801B07EC RunSewageWave
 * WHAT IT DOES: Runs the wave of sewage.
 * HOW: Frame 0 darkens the stage and starts the water, frame 20 brings the light back. Frames 37 to 43 start two splashes at each target. The targets
 *      are hit in frame 40. The task ends after 60 frames. It stands still while the battle is paused.
 * Entry: nothing; the running task counts the frames, the targets are in a global. Exit: nothing.
 */
void RunSewageWave(void)
{
    MovingEffectTask *task;
    MovingEffectTask *splash;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
            FadeStageBrightness(STAGE_DARK, 4);
        }
        if (task->frame == 20) {
            FadeStageBrightness(0, 8);
        }
        if (task->frame == 0) {
            StartEffectTask(DrawSewageWater);
        }
        if (task->frame > 36 && task->frame < 44) {
            for (i = 0; i < ACTORS; i++) {
                if (sewage_wave_targets >> i & 1) {
                    splash = &effect_tasks[StartEffectTask(DrawSewageWaveSplash)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &splash->place);
                    splash->place.vx += rand() % 600 - 300;
                    splash->place.vy += rand() % 600 - 300;
                    splash->place.vz += rand() % 600 - 300;
                    splash->stepD = 1;
                    splash = &effect_tasks[StartEffectTask(DrawSewageWaveSplash)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &splash->place);
                    splash->place.vx += rand() % 1400 - 700;
                    splash->place.vy += rand() % 1400 - 700;
                    splash->place.vz += rand() % 1400 - 700;
                    splash->stepD = 0;
                }
            }
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (sewage_wave_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gesui 801B0BE8 StartSewageWave
 * WHAT IT DOES: Starts the attack with the wave of sewage.
 * HOW: Sends the textures to video RAM, makes the table of sines, starts the task that runs the wave and lets the wave run the other way when the
 *      attacker stands behind the targets. The sound plays, then the task for the packet buffers starts.
 * Entry: targets as bits, attacker. Exit: the targets are kept in a global.
 */
void StartSewageWave(s32 targets, s32 attacker)
{
    MovingEffectTask *task;
    s16 i;

    EffectTexturesLoad(sewage_wave_textures, 0, 0, 0);
    sewage_wave_targets = targets;
    for (i = 0; i < ANGLES; i++) {
        sewage_wave_sines[i] = rsin(i);
    }
    task = &effect_tasks[StartEffectTask(RunSewageWave)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetTargetsCentre(targets, &task->step);
    if (task->place.vz > task->step.vz) {
        sewage_wave_direction *= -1;
    }
    PlayBattleSoundAtActor(306, attacker, SOUND_IN_THE_MIDDLE);
    StartEffectTask(SewageWavePacketBufferTask);
}

/*
 * @routine m_gesui 801B0D44 StartSewageWaveOther
 * WHAT IT DOES: Starts the attack with the wave of sewage, as the program's second entry.
 * HOW: As the first one, but the wave runs the other way when the attacker stands before the targets, and the task for the packet buffers starts
 *      first.
 * Entry: targets as bits, attacker. Exit: the targets are kept in a global.
 */
void StartSewageWaveOther(s32 targets, s32 attacker)
{
    MovingEffectTask *task;
    s16 i;

    StartEffectTask(SewageWavePacketBufferTask);
    EffectTexturesLoad(sewage_wave_textures, 0, 0, 0);
    sewage_wave_targets = targets;
    for (i = 0; i < ANGLES; i++) {
        sewage_wave_sines[i] = rsin(i);
    }
    task = &effect_tasks[StartEffectTask(RunSewageWave)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetTargetsCentre(targets, &task->step);
    if (task->place.vz < task->step.vz) {
        sewage_wave_direction *= -1;
    }
    PlayBattleSoundAtActor(306, attacker, SOUND_IN_THE_MIDDLE);
}

/* The same code as magic/m_gesui/sewage_wave.c, with the addresses of m_otsunami (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
typedef struct {
    u8 unk00[4];                /* 00 */
    u8 frames;                  /* 04: how many it has */
    u8 unk05[3];                /* 05 */
} SpriteAnimation;
typedef struct {
    SpriteAnimation *animation;              /* 00 */
    u32 colour;                 /* 04: and the kind of the packets */
    s16 frame;                  /* 08: 0x8000 takes the palette given here */
    s16 palette;                /* 0A */
} SpriteFrameRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
#undef battleModels
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 attachPart8;             /* 033: body parts an effect may hang on */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[8];
    u8 requestFlags;            /* 03E */
    u8 unk03F[0x121];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} AttackActor;
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} SpriteSequence;
typedef struct {
    SpriteSequence *animation;  /* 00 */
    u8 red, green, blue;        /* 04 */
    u8 code;                    /* 07: the kind of the packets */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
extern AttackActor battleModels[];
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 size, s32 nearer);
#include "gte.h"
extern TintedSpriteRequest big_wave_splash_request;
extern SpriteSequence *big_wave_splash_animations[];
extern POLY_FT4 *big_wave_packet_pointer;
extern s16 big_wave_sines[];
#define setColour0(p, c) (*(u32 *)&(p)->r0 = (c))
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX battle_camera_matrix;
#define COLUMNS 16
#define ROWS 16
#define ROWS_BEHIND 4                   /* rows drawn before the first one */
#define CELL 1000                       /* side of a cell of the net */
#define TILE_SHIFT 6                    /* its side in the texture is 64 */
#define WATER_LOW 200                   /* the still water lies this much above the ground */
#define FULL_LIGHT 128
extern s16 big_wave_direction;
extern s16 big_wave_light;
extern s16 big_wave_speed;
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);
void MirrorBigWaveTexture(u8 *near, u8 *far);
s16 GetBigWaveHeight(s16 angle, s16 column);
extern s32 rand(void);
extern s32 StartEffectTask(void (*task)(void));
#define ACTORS 10
#define STAGE_DARK 0x1000
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern s32 StartDrawTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void FadeStageBrightness(s32 level, s32 frames);
extern void ShowTargetHit(s32 target);
extern s16 big_wave_targets;
void DrawBigWaveSplash(void);
void DrawBigWaveWater(void);

/*
 * @routine m_otsunami 801B008C DrawBigWaveSplash
 * WHAT IT DOES: Draws one splash at a target.
 * HOW: One of two animated sprites that faces the camera, one picture for each frame. The second one is larger.
 * Entry: nothing; the running task holds the place and, in stepD, which sprite. Exit: the packet pointer moves on.
 */
void DrawBigWaveSplash(void)
{
    MovingEffectTask *splash;

    splash = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&splash->place, splash->stepD == 0 ? 0x1800 : 0x2800, 0);
    big_wave_splash_request.frame = splash->frame;
    big_wave_splash_request.animation = big_wave_splash_animations[splash->stepD];
    DRAW_SPRITE(&big_wave_splash_request, big_wave_packet_pointer);
    if (!battle_paused) {
        splash->frame++;
        if (splash->frame == big_wave_splash_animations[splash->stepD]->frames) {
            splash->state = -1;
        }
    }
}

/*
 * @routine m_otsunami 801B018C MirrorBigWaveTexture
 * WHAT IT DOES: Mirrors the two ends of a cell's side in the texture.
 * HOW: Each end is taken from 256; 0 and 255 stand for the texture's two edges.
 * Entry: the coordinates of the near and the far end. Exit: both are changed.
 */
void MirrorBigWaveTexture(u8 *near, u8 *far)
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
 * @routine m_otsunami 801B01DC GetBigWaveHeight
 * WHAT IT DOES: Gives the height of the water at one corner of the net.
 * HOW: Half of a sine wave, 2500 high, highest in the middle column and lower to both sides along a sine. Outside the half wave the water is flat.
 *      Both come from the table of sines.
 * Entry: the angle on the wave, the column. Exit: the height, below 0 upwards.
 */
s16 GetBigWaveHeight(s16 angle, s16 column)
{
    s16 height;

    if (angle < 0 || angle > 0x800) {
        angle = 0;
    }
    height = -big_wave_sines[angle] * 2500 >> 12;
    height = big_wave_sines[column * 96 + 256] * height >> 12;
    return height;
}

/*
 * @routine m_otsunami 801B0270 DrawBigWaveWater
 * WHAT IT DOES: Draws the water and moves the wave on.
 * HOW: A net of 16 columns and 20 rows of textured quads. The net moves with the wave and starts anew every 1000 units, so its rows and their texture
 *      stay on the ground. Each second half of eight cells is mirrored. The water comes in over 4 frames and fades from frame 43 on; the wave gets a
 *      little slower in each frame. It ends after 50 frames.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBigWaveWater(void)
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
    distance = water->frame * big_wave_speed - CELL;
    page = GetTPage(0, 1, 768, 0);
    palette = GetClut(128, 480);
    quad = big_wave_packet_pointer;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    for (row = -ROWS_BEHIND; row < ROWS; row++) {
        for (column = 0; column < COLUMNS; column++) {
            line = row - distance / CELL;
            a.vx = (column - COLUMNS / 2) * CELL;
            a.vz = (distance + (line - ROWS / 2) * CELL) * big_wave_direction;
            b.vx = (column - COLUMNS / 2) * CELL + CELL;
            b.vz = (distance + (line - ROWS / 2) * CELL) * big_wave_direction;
            c.vx = (column - COLUMNS / 2) * CELL;
            c.vz = (distance + (line - ROWS / 2) * CELL + CELL) * big_wave_direction;
            d.vx = (column - COLUMNS / 2) * CELL + CELL;
            d.vz = (distance + (line - ROWS / 2) * CELL + CELL) * big_wave_direction;
            a.vy = GetBigWaveHeight(water->frame * 160 - line * 400, column) - WATER_LOW;
            c.vy = GetBigWaveHeight(water->frame * 160 - (line + 1) * 400, column) - WATER_LOW;
            b.vy = GetBigWaveHeight(water->frame * 160 - line * 400, column + 1) - WATER_LOW;
            d.vy = GetBigWaveHeight(water->frame * 160 - (line + 1) * 400, column + 1) - WATER_LOW;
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
                setColour0(quad, big_wave_light * 0x10101 + (big_wave_light != FULL_LIGHT ? 0x2E000000 : 0x2C000000));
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
                    MirrorBigWaveTexture(&quad->u0, &quad->u1);
                    MirrorBigWaveTexture(&quad->u2, &quad->u3);
                }
                if ((line & 7) >= 4) {
                    MirrorBigWaveTexture(&quad->v0, &quad->v2);
                    MirrorBigWaveTexture(&quad->v1, &quad->v3);
                }
                quad->tpage = page;
                quad->clut = palette;
                addPrim(&battle_frame->depths[depth >> 2], quad);
                quad++;
            }
        }
    }
    big_wave_packet_pointer = quad;
    if (!battle_paused) {
        big_wave_speed -= 3;
        if (water->frame < 4) {
            big_wave_light += 32;
        }
        if (water->frame > 42) {
            big_wave_light -= 16;
        }
        water->frame++;
        if (water->frame == 50) {
            water->state = -1;
        }
    }
}

/*
 * @routine m_otsunami 801B07CC RunBigWave
 * WHAT IT DOES: Runs the great wave of water.
 * HOW: Frame 0 darkens the stage and starts the water, frame 20 brings the light back. Frames 37 to 43 start two splashes at each target. The targets
 *      are hit in frame 40. The task ends after 60 frames. It stands still while the battle is paused.
 * Entry: nothing; the running task counts the frames, the targets are in a global. Exit: nothing.
 */
void RunBigWave(void)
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
            StartEffectTask(DrawBigWaveWater);
        }
        if (task->frame > 36 && task->frame < 44) {
            for (i = 0; i < ACTORS; i++) {
                if (big_wave_targets >> i & 1) {
                    splash = &effect_tasks[StartEffectTask(DrawBigWaveSplash)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &splash->place);
                    splash->place.vx += rand() % 600 - 300;
                    splash->place.vy += rand() % 600 - 300;
                    splash->place.vz += rand() % 600 - 300;
                    splash->stepD = 1;
                    splash = &effect_tasks[StartEffectTask(DrawBigWaveSplash)];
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
                if (big_wave_targets >> i & 1) {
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

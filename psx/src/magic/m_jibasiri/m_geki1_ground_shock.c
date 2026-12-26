/* The same code as magic/m_geki1/ground_shock.c, with the addresses of m_jibasiri (tools/clone.py). */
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
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern void *battle_packet_pointer;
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
extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 size, s32 nearer);
extern TintedSpriteRequest jibasiri_explosion_request;
extern SpriteSequence *jibasiri_explosion_animations[];
extern s16 current_effect_task;
extern MovingEffectTask effect_tasks[];
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern TintedSpriteRequest jibasiri_stone_request;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern SVECTOR jibasiri_burst_turn;
extern ModelDrawRequest jibasiri_burst_request;
extern void *jibasiri_packet_pointer;
extern SVECTOR jibasiri_attacker_place;
extern s32 rand(void);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void DrawJibasiriDust(void);
void DrawJibasiriStone(void);
void DrawJibasiriBurst(void);
extern s32 StartEffectTask(void (*task)(void));
extern s32 StartDrawTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
void RunJibasiri(void);

/*
 * @routine m_jibasiri 801B008C DrawJibasiriExplosion
 * WHAT IT DOES: Draws one explosion.
 * HOW: One of two animated sprites that faces the camera, one picture for each frame.
 * Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void DrawJibasiriExplosion(void)
{
    MovingEffectTask *explosion;

    explosion = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&explosion->place, 0x2000, 0);
    jibasiri_explosion_request.animation = jibasiri_explosion_animations[explosion->stepC];
    jibasiri_explosion_request.frame = explosion->frame;
    DRAW_SPRITE(&jibasiri_explosion_request, battle_packet_pointer);
    if (!battle_paused) {
        explosion->frame++;
        if (explosion->frame == jibasiri_explosion_animations[explosion->stepC]->frames) {
            explosion->state = -1;
        }
    }
}

/*
 * @routine m_jibasiri 801B0394 DrawJibasiriStone
 * WHAT IT DOES: Draws one glowing piece that is thrown up and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
 *      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 15 frames.
 * Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawJibasiriStone(void)
{
    MATRIX turned;
    MATRIX size;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *piece;
    s16 light;
    s16 i;

    piece = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    light = piece->frame < 7 ? 8 : 15 - piece->frame;
    turn.vx = turn.vy = 0;
    turn.vz = piece->valueC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&piece->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = piece->stepC < 4 ? 0x1400 : 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    jibasiri_stone_request.frame = piece->stepC;
    jibasiri_stone_request.code = light == 8 ? 0x2C : 0x2E;
    jibasiri_stone_request.red = jibasiri_stone_request.green = jibasiri_stone_request.blue = light << 4;
    DRAW_SPRITE(&jibasiri_stone_request, battle_packet_pointer);
    if (!battle_paused) {
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        if (piece->place.vy > 0) {
            piece->place.vy = 0;
            piece->step.vy *= -1;
        }
        piece->step.vy += 20;
        piece->valueC += 0x200;
        piece->frame++;
        if (piece->frame == 15) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_jibasiri 801B05C4 DrawJibasiriBurst
 * WHAT IT DOES: Draws one flare of the wave.
 * HOW: A model that points away from the attacker. The later in the wave, the larger it is. It gets darker for 4 frames and ends.
 * Entry: nothing; the running task holds the place in step and its number in the wave in stepC. Exit: the packet pointer moves on.
 */
void DrawJibasiriBurst(void)
{
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    SVECTOR way;
    VECTOR scale;
    MovingEffectTask *flare;

    flare = &effect_tasks[current_effect_task];
    way.vx = flare->step.vx - jibasiri_attacker_place.vx;
    way.vy = 0;
    way.vz = flare->step.vz - jibasiri_attacker_place.vz;
    BuildDirectionMatrix(&way, &direction);
    RotMatrixYXZ(&jibasiri_burst_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = flare->stepC * 0x180 + 0xE00;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = flare->step.vx;
    matrix.t[1] = 0;
    matrix.t[2] = flare->step.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    jibasiri_burst_request.fade = 96 - flare->frame * 24;
    DRAW_MODEL(&jibasiri_burst_request, jibasiri_packet_pointer);
    if (!battle_paused) {
        flare->frame++;
        if (flare->frame == 4) {
            flare->state = -1;
        }
    }
}

/*
 * @routine m_jibasiri 801B0748 MoveJibasiriShock
 * WHAT IT DOES: Moves the wave over the ground to the target.
 * HOW: Each frame leaves a flare at the wave's place, moves the place on, and starts one glowing piece and one burst of dust there. It ends after 12
 *      frames.
 * Entry: nothing; the running task holds the place and the step. Exit: nothing.
 */
void MoveJibasiriShock(void)
{
    MovingEffectTask *wave;
    MovingEffectTask *started;
    s16 angle;

    wave = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        started = &effect_tasks[StartEffectTask(DrawJibasiriBurst)];
        started->step.vx = wave->place.vx;
        started->step.vz = wave->place.vz;
        started->step.vy = 0;
        started->stepC = wave->frame;
        wave->place.vx += wave->step.vx;
        wave->place.vz += wave->step.vz;
        started = &effect_tasks[StartEffectTask(DrawJibasiriStone)];
        started->place.vx = wave->place.vx;
        started->place.vz = wave->place.vz;
        started->place.vy = 0;
        angle = rand() % 0x1000;
        started->step.vx = rcos(angle) * 100 >> 12;
        started->step.vz = rsin(angle) * 100 >> 12;
        started->step.vy = -rand() % 200 - 100;
        started->stepC = rand() % 16 + 4;
        started = &effect_tasks[StartEffectTask(DrawJibasiriDust)];
        started->place.vx = wave->place.vx + rand() % 600 - 300;
        started->place.vz = wave->place.vz + rand() % 600 - 300;
        started->place.vy = 0;
        wave->frame++;
        if (wave->frame == 12) {
            wave->state = -1;
        }
    }
}

/*
 * @routine m_jibasiri 801B0FD0 StartJibasiriOnTarget
 * WHAT IT DOES: Starts the attack at one target.
 * HOW: Starts the task that runs it, with the middle of the target. The attacker's middle, where the wave starts, goes into a global.
 * Entry: target, attacker. Exit: nothing.
 */
void StartJibasiriOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunJibasiri)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &jibasiri_attacker_place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

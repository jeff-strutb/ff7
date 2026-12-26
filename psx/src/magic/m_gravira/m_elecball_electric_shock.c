/* The same code as magic/m_elecball/electric_shock.c, with the addresses of m_gravira (tools/clone.py). */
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
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
#undef battleModels
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} FigurePart;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[4];
    s16 homeTurn;               /* 018 */
    u8 unk01A[0xB];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    FigurePart parts[50];       /* 174 */
} JointedFigure;
extern JointedFigure battleModels[];
#define BOLT_FRAMES 8
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04: the one that starts the attack has all targets here */
    s16 attacker;               /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10: for a ring of sparks its turn */
    s16 nearer;                 /* 18: how much nearer to the camera it is drawn */
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} ShockTask;
#define SHOCK_TASKS ((ShockTask *)effect_tasks)
void DrawDemi2Trail(void);
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
extern BattleFrame *battle_frame;
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
#define DRAW_TEXTURE_PART(request, packets) \
    packets = DrawEffectSprite(request, battle_frame->depths, 12, packets)
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    CVECTOR colour;             /* 08: and the kind of the packet */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} SpriteRectRequest;
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);
#define RING_SPARKS 16
extern SpriteRectRequest demi_2_ring_request;
extern void *demi_2_packet_pointer;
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
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
extern TintedSpriteRequest demi_2_electricity_request;
extern s32 StartEffectTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern void ShowTargetHit(s32 target);
extern s32 GetSoundPan(SVECTOR *place);
extern s32 StartDrawTask(void (*task)(void));
void MoveDemi2Flight(void);
void DrawDemi2Ball(void);
void DrawDemi2Ring(void);
void DrawDemi2Electricity(void);

/*
 * @routine m_gravira 801B0108 MoveDemi2Flight
 * WHAT IT DOES: Moves the ball to the target.
 * HOW: It is not drawn itself; it leaves one ball of the trail at each place it comes to. It ends after 8 frames, at the target.
 * Entry: nothing; the running task holds the place and the step. Exit: one task more a frame.
 */
void MoveDemi2Flight(void)
{
    ShockTask *bolt;
    ShockTask *spark;

    bolt = &SHOCK_TASKS[current_effect_task];
    if (!battle_paused) {
        bolt->place.vx += bolt->step.vx;
        bolt->place.vy += bolt->step.vy;
        bolt->place.vz += bolt->step.vz;
        spark = &SHOCK_TASKS[StartEffectTask(DrawDemi2Trail)];
        spark->place = bolt->place;
        bolt->frame++;
        if (bolt->frame >= BOLT_FRAMES) {
            bolt->state = -1;
        }
    }
}

/*
 * @routine m_gravira 801B033C DrawDemi2Ring
 * WHAT IT DOES: Draws a ring of 16 sparks that turns round the target.
 * HOW: The sparks lie on a circle of 500 units that turns about all three axes. The ring gets brighter for 5 frames, keeps its light for 15 and
 *      goes dark in 5.
 * Entry: nothing; the running task holds the place and, where others have their step, the turn. Exit: the packet pointer moves on.
 */
void DrawDemi2Ring(void)
{
    ShockTask *ring;
    SVECTOR place;
    SVECTOR unused;             /* never used; the original keeps room for it */
    MATRIX matrix;
    s32 time;
    s32 i;

    ring = &SHOCK_TASKS[current_effect_task];
    time = ring->frame;
    if (time < 5) {
        demi_2_ring_request.colour.r = demi_2_ring_request.colour.g = demi_2_ring_request.colour.b = time * 128 / 5;
    } else {
        time -= 5;
        if (time < 15) {
            demi_2_ring_request.colour.r = demi_2_ring_request.colour.g = demi_2_ring_request.colour.b = 128;
        } else {
            time -= 15;
            if (time < 5) {
                demi_2_ring_request.colour.r = demi_2_ring_request.colour.g = demi_2_ring_request.colour.b = time * -128 / 5 + 128;
            } else {
                ring->state = -1;
                return;
            }
        }
    }
    for (i = 0; i < RING_SPARKS; i++) {
        place.vx = rsin(i * 0x1000 / RING_SPARKS) * 500 >> 12;
        place.vy = rcos(i * 0x1000 / RING_SPARKS) * 500 >> 12;
        place.vz = 0;
        RotMatrixYXZ(&ring->step, &matrix);
        ApplyMatrixSV(&matrix, &place, &place);
        place.vx += ring->place.vx;
        place.vy += ring->place.vy;
        place.vz += ring->place.vz;
        PlaceScaledBillboard(&place, 0x600, ring->nearer);
        DRAW_TEXTURE_PART(&demi_2_ring_request, demi_2_packet_pointer);
    }
    if (!battle_paused) {
        ring->step.vx += 80;
        ring->step.vy += 64;
        ring->step.vz += 80;
        ring->frame++;
    }
}

/*
 * @routine m_gravira 801B0558 DrawDemi2Electricity
 * WHAT IT DOES: Draws the electricity that crackles on the target.
 * HOW: An animated sprite of 12 pictures that starts again. It gets brighter for 5 frames, keeps its light for 35 and goes dark in 5.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawDemi2Electricity(void)
{
    ShockTask *crackle;
    s32 time;

    crackle = &SHOCK_TASKS[current_effect_task];
    time = crackle->frame;
    if (time < 5) {
        demi_2_electricity_request.colour.r = demi_2_electricity_request.colour.g = demi_2_electricity_request.colour.b = time * 128 / 5;
    } else {
        time -= 5;
        if (time < 35) {
            demi_2_electricity_request.colour.r = demi_2_electricity_request.colour.g = demi_2_electricity_request.colour.b = 128;
        } else {
            time -= 35;
            if (time < 5) {
                demi_2_electricity_request.colour.r = demi_2_electricity_request.colour.g = demi_2_electricity_request.colour.b = time * -128 / 5 + 128;
            } else {
                crackle->state = -1;
                return;
            }
        }
    }
    demi_2_electricity_request.frame = crackle->frame % 12;
    PlaceScaledBillboard(&crackle->place, 0x2000, crackle->nearer);
    DRAW_SPRITE(&demi_2_electricity_request, demi_2_packet_pointer);
    if (!battle_paused) {
        crackle->frame++;
    }
}

/*
 * @routine m_gravira 801B06D4 RunDemi2
 * WHAT IT DOES: Runs the attack on one target frame by frame.
 * HOW: Frame 0 sends the ball from the attacker with a sound. At frame 8 it arrives: the ball that closes, two rings of sparks, one of them turned a
 *      quarter, the crackle and a second sound start, the battle is told of the hit, and the task ends.
 * Entry: nothing; the running task holds the target and the attacker. Exit: nothing.
 */
void RunDemi2(void)
{
    ShockTask *task;
    ShockTask *started;
    SVECTOR middle;
    SVECTOR unused;             /* never used; the original keeps room for it */

    task = &SHOCK_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &SHOCK_TASKS[StartEffectTask(MoveDemi2Flight)];
            GetActorBonePosition(task->attacker, battleModels[task->attacker].centerPart, &started->place);
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &middle);
            started->step.vx = (middle.vx - started->place.vx) / BOLT_FRAMES;
            started->step.vy = (middle.vy - started->place.vy) / BOLT_FRAMES;
            started->step.vz = (middle.vz - started->place.vz) / BOLT_FRAMES;
            PlayEffectSound(32, GetSoundPan(&started->place), 80);
        }
        if (task->frame == BOLT_FRAMES) {
            started = &SHOCK_TASKS[StartEffectTask(DrawDemi2Ball)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
            started->nearer = -battleModels[task->target].bodyRadius;
            PlayEffectSound(32, GetSoundPan(&started->place), 75);
        }
        if (task->frame == BOLT_FRAMES) {
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &middle);
            started = &SHOCK_TASKS[StartEffectTask(DrawDemi2Ring)];
            started->place = middle;
            started->nearer = -battleModels[task->target].bodyRadius;
            started->step.vx = started->step.vy = started->step.vz = 0;
            started = &SHOCK_TASKS[StartEffectTask(DrawDemi2Ring)];
            started->place = middle;
            started->nearer = -battleModels[task->target].bodyRadius;
            started->step.vx = 0;
            started->step.vy = 0x400;
            started->step.vz = 0;
        }
        if (task->frame == BOLT_FRAMES) {
            started = &SHOCK_TASKS[StartEffectTask(DrawDemi2Electricity)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
            started->nearer = -battleModels[task->target].bodyRadius;
        }
        if (task->frame == BOLT_FRAMES) {
            ShowTargetHit(task->target);
        }
        if (task->frame >= BOLT_FRAMES) {
            task->state = -1;
        }
        task->frame++;
    }
}

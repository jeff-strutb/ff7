/* The same code as magic/m_carel/heal_sparkles.c, with the addresses of m_spade2 (tools/clone.py). */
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
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
#undef battleModels
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C;                   /* 0C */
    u8 textureRow;              /* 0D */
    s16 palette;                /* 0E */
    s16 size;                   /* 10 */
    s16 target;                 /* 12 */
    s16 part;                   /* 14: the body part the last sparkle was put on */
    s16 texturePage;            /* 16 */
    u8 unk18[8];                /* 18 */
} HealSparkleTask;
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    u8 unk012[0xB8A];
} HealedActor;
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    u32 colour;                 /* 08: and the kind of the packet */
    s16 texturePage;            /* 0C */
    s16 palette;                /* 0E */
} SpriteRectRequest;
#define FAST_SPRITE ((SpriteRectRequest *)0x1F800000)
#define RUNNING_SPARKLE ((HealSparkleTask *)&effect_tasks[current_effect_task])
extern HealedActor battleModels[];
extern u8 heal_sparkle_columns[];
extern void *spade_heal_packet_pointer;
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);
extern s32 rand(void);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void ShowTargetHit(s32 target);
#define SPARKLES_A_FRAME 2
#define THROW_FRAMES 30
#define START_SPARKLE(run) ((HealSparkleTask *)&effect_tasks[StartEffectTask(run)])
void DrawHealSparkle(void);
#define SPARKLE_TEXTURE_PAGE 58
void ThrowHealSparkles(void);

/*
 * @routine m_spade2 801B0F9C DrawHealSparkle
 * WHAT IT DOES: Draws one sparkle of the healing effects.
 * HOW: The sprite faces the camera and is put together in the fast RAM. A table gives the column of the texture for each frame. A sparkle lives 9
 *      frames, one of row 128 only 8.
 * Entry: nothing; the running task has the place, the size, and the row, the palette and the page of the texture. Exit: the packet pointer.
 */
void DrawHealSparkle(void)
{
    HealSparkleTask *sparkle;
    u8 row;

    sparkle = RUNNING_SPARKLE;
    PlaceScaledBillboard(&sparkle->place, sparkle->size, -500);
    FAST_SPRITE->left = FAST_SPRITE->top = -16;
    FAST_SPRITE->u = heal_sparkle_columns[sparkle->frame];
    row = sparkle->textureRow;
    FAST_SPRITE->width = 31;
    FAST_SPRITE->height = 31;
    FAST_SPRITE->v = row;
    FAST_SPRITE->texturePage = sparkle->texturePage;
    FAST_SPRITE->palette = sparkle->palette;
    FAST_SPRITE->colour = 0x2E808080;
    spade_heal_packet_pointer = DrawEffectSprite(FAST_SPRITE, battle_frame->depths, 12, spade_heal_packet_pointer);
    if (!battle_paused) {
        sparkle->frame++;
        if (sparkle->frame >= (sparkle->textureRow == 128 ? 8 : 9)) {
            sparkle->state = -1;
        }
    }
}

/*
 * @routine m_spade2 801B10D8 ThrowHealSparkles
 * WHAT IT DOES: Throws the sparkles of the healing effects around a target for 30 frames.
 * HOW: Makes two sparkles in each frame, each at another body part, moved by up to 250 to any side and with a random size. At the end the battle is
 *      told that the target is hit.
 * Entry: nothing; the running task has the target and what the sparkles look like. Exit: new sparkle tasks.
 */
void ThrowHealSparkles(void)
{
    HealSparkleTask *shower;
    HealSparkleTask *sparkle;
    s32 i;

    shower = RUNNING_SPARKLE;
    if (!battle_paused) {
        for (i = 0; i < SPARKLES_A_FRAME; i++) {
            shower->part = (shower->part + (rand() & 3) + 1) % battleModels[shower->target].partCount;
            sparkle = START_SPARKLE(DrawHealSparkle);
            GetActorBonePosition(shower->target, shower->part, &sparkle->place);
            sparkle->place.vx += rand() % 500 - 250;
            sparkle->place.vy += rand() % 500 - 250;
            sparkle->place.vz += rand() % 500 - 250;
            sparkle->textureRow = shower->textureRow;
            sparkle->palette = shower->palette;
            sparkle->size = (rand() & 0xFFF) + 0x1000;
            sparkle->texturePage = shower->texturePage;
        }
        shower->frame++;
        if (shower->frame >= THROW_FRAMES) {
            ShowTargetHit(shower->target);
            shower->state = -1;
        }
    }
}

/*
 * @routine m_spade2 801B131C StartCure2Sparkles
 * WHAT IT DOES: Starts the sparkles of Cure2 on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
 * Entry: the target. Exit: nothing.
 */
void StartCure2Sparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowHealSparkles);
    shower->target = target;
    shower->part = 0;
    shower->textureRow = 64;
    shower->palette = 0x7947;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

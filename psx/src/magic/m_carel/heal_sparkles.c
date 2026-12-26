/* The sparkles of the healing magic and items: Cure, Cure2, Cure3, Poisona, Regen, the potions, the Ethers and the Phoenix Down. The effects differ
 * in the row and the palette of the picture and in the sound; a palette is given as the drawing command wants it. */

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define SPARKLES_A_FRAME 2
#define THROW_FRAMES 30
#define POISONA_FRAMES 15
#define MANY_TARGETS 5
#define TARGET_PAUSE 10                 /* frames between two targets when there are many */
#define SPARKLE_TEXTURE_PAGE 58

/* A sparkle, or the shower that throws them at one target. */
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

/* Everything that shows one actor in the battle, with the field used here. */
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    u8 unk012[0xB8A];
} HealedActor;

/* A part of a texture that is drawn at a place in the battle. */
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
#define START_SPARKLE(run) ((HealSparkleTask *)&effect_tasks[StartEffectTask(run)])

extern HealedActor battleModels[];

extern u8 heal_sparkle_columns[];
extern s16 cure3_sparkle_palettes[];
extern void *heal_sparkle_packet_pointer;

extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
extern s32 CountTargets(s32 targets);
extern s32 GetTargetsSoundPan(s32 targets);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

extern void HealSparklePacketBufferTask(void);

/* Starts an effect of this kind: the task of its packet buffer, the shower at each target, and the sound from the side of the targets. */
#define START_FOR_TARGETS(targets, action, start, sound) \
    StartEffectTask(HealSparklePacketBufferTask); \
    ForEachTarget(targets, action, CountTargets(targets) < MANY_TARGETS ? 0 : TARGET_PAUSE, start); \
    PlayEffectSound(32, GetTargetsSoundPan(targets), sound)

/*
 * @routine m_carel 801B0020 DrawHealSparkle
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
    heal_sparkle_packet_pointer = DrawEffectSprite(FAST_SPRITE, battle_frame->depths, 12, heal_sparkle_packet_pointer);
    if (!battle_paused) {
        sparkle->frame++;
        if (sparkle->frame >= (sparkle->textureRow == 128 ? 8 : 9)) {
            sparkle->state = -1;
        }
    }
}

/*
 * @routine m_carel 801B015C ThrowHealSparkles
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
 * @routine m_carel 801B03A0 ThrowCure3Sparkles
 * WHAT IT DOES: Throws the coloured sparkles of Cure3 around a target for 30 frames.
 * HOW: Makes two sparkles in each frame, each at another body part, moved by up to 250 to any side, with a random size, one of three rows and one of
 *      five palettes. At the end the battle is told that the target is hit.
 * Entry: nothing; the running task has the target. Exit: new sparkle tasks.
 */
void ThrowCure3Sparkles(void)
{
    HealSparkleTask *shower;
    HealSparkleTask *sparkle;
    s32 i;

    shower = RUNNING_SPARKLE;
    if (!battle_paused) {
        for (i = 0; i < SPARKLES_A_FRAME; i++) {
            sparkle = START_SPARKLE(DrawHealSparkle);
            shower->part = (shower->part + (rand() & 3) + 1) % battleModels[shower->target].partCount;
            GetActorBonePosition(shower->target, shower->part, &sparkle->place);
            sparkle->place.vx += rand() % 500 - 250;
            sparkle->place.vy += rand() % 500 - 250;
            sparkle->place.vz += rand() % 500 - 250;
            sparkle->textureRow = rand() % 3 * 32;
            sparkle->palette = cure3_sparkle_palettes[rand() % 5];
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
 * @routine m_carel 801B0648 ThrowPoisonaSparkles
 * WHAT IT DOES: Throws the sparkles of Poisona around a target for 16 frames.
 * HOW: Makes two sparkles in each frame, each at another body part, with a random size and one of two pictures. The places are moved with a mask of
 *      500 instead of a remainder, so only some distances come up. At the end the battle is told that the target is hit.
 * Entry: nothing; the running task has the target. Exit: new sparkle tasks.
 */
void ThrowPoisonaSparkles(void)
{
    HealSparkleTask *shower;
    HealSparkleTask *sparkle;
    s32 i;

    shower = RUNNING_SPARKLE;
    if (!battle_paused) {
        for (i = 0; i < SPARKLES_A_FRAME; i++) {
            sparkle = START_SPARKLE(DrawHealSparkle);
            shower->part = (shower->part + (rand() & 3) + 1) % battleModels[shower->target].partCount;
            GetActorBonePosition(shower->target, shower->part, &sparkle->place);
            sparkle->place.vx += (rand() & 500) - 250;
            sparkle->place.vy += (rand() & 500) - 250;
            sparkle->place.vz += (rand() & 500) - 250;
            sparkle->textureRow = (rand() & 1) * 96 + 32;
            sparkle->palette = 0x7887;
            sparkle->size = (rand() & 0xFFF) + 0x1000;
            sparkle->texturePage = shower->texturePage;
        }
        if (shower->frame++ >= POISONA_FRAMES) {
            ShowTargetHit(shower->target);
            shower->state = -1;
        }
    }
}

/*
 * @routine m_carel 801B0874 StartCureSparkles
 * WHAT IT DOES: Starts the sparkles of Cure on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
 * Entry: the target. Exit: nothing.
 */
void StartCureSparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowHealSparkles);
    shower->target = target;
    shower->part = 0;
    shower->textureRow = 0;
    shower->palette = 0x7807;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B08D4 StartCureEffect
 * WHAT IT DOES: Starts the effect of Cure.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 6 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartCureEffect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartCureSparkles, 6);
}

/*
 * @routine m_carel 801B0954 StartCure2Sparkles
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

/*
 * @routine m_carel 801B09B8 StartCure2Effect
 * WHAT IT DOES: Starts the effect of Cure2.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 8 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartCure2Effect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartCure2Sparkles, 8);
}

/*
 * @routine m_carel 801B0A38 StartCure3Sparkles
 * WHAT IT DOES: Starts the sparkles of Cure3 on one target.
 * HOW: Makes a task. Row and palette are picked later, for each sparkle anew.
 * Entry: the target. Exit: nothing.
 */
void StartCure3Sparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowCure3Sparkles);
    shower->target = target;
    shower->part = 0;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B0A8C StartCure3Effect
 * WHAT IT DOES: Starts the effect of Cure3.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 69 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartCure3Effect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartCure3Sparkles, 69);
}

/*
 * @routine m_carel 801B0B0C StartPoisonaSparkles
 * WHAT IT DOES: Starts the sparkles of Poisona on one target.
 * HOW: Makes a task. The row is picked later, for each sparkle anew.
 * Entry: the target. Exit: nothing.
 */
void StartPoisonaSparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowPoisonaSparkles);
    shower->target = target;
    shower->part = 0;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B0B60 StartPoisonaEffect
 * WHAT IT DOES: Starts the effect of Poisona.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 92 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartPoisonaEffect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartPoisonaSparkles, 92);
}

/*
 * @routine m_carel 801B0BE0 StartRegenSparkles
 * WHAT IT DOES: Starts the sparkles of Regen on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
 * Entry: the target. Exit: nothing.
 */
void StartRegenSparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowHealSparkles);
    shower->target = target;
    shower->part = 0;
    shower->textureRow = 96;
    shower->palette = 0x7887;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B0C44 StartEtherEffect
 * WHAT IT DOES: Starts the effect of Regen.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 91 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartEtherEffect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartRegenSparkles, 91);
}

/*
 * @routine m_carel 801B0CC4 StartEtherSparkles
 * WHAT IT DOES: Starts the sparkles of an Ether on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
 * Entry: the target. Exit: nothing.
 */
void StartEtherSparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowHealSparkles);
    shower->target = target;
    shower->part = 0;
    shower->textureRow = 0;
    shower->palette = 0x7A47;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B0D24 StartTurboEtherEffect
 * WHAT IT DOES: Starts the effect of an Ether.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 31 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartTurboEtherEffect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartEtherSparkles, 31);
}

/*
 * @routine m_carel 801B0DA4 StartTurboEtherSparkles
 * WHAT IT DOES: Starts the sparkles of a Turbo Ether on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
 * Entry: the target. Exit: nothing.
 */
void StartTurboEtherSparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowHealSparkles);
    shower->target = target;
    shower->part = 0;
    shower->textureRow = 32;
    shower->palette = 0x7907;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B0E08 StartPhoenixDownEffect
 * WHAT IT DOES: Starts the effect of a Turbo Ether.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 31 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartPhoenixDownEffect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartTurboEtherSparkles, 31);
}

/*
 * @routine m_carel 801B0E88 StartPhoenixDownSparkles
 * WHAT IT DOES: Starts the sparkles of a Phoenix Down on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
 * Entry: the target. Exit: nothing.
 */
void StartPhoenixDownSparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowHealSparkles);
    shower->target = target;
    shower->part = 0;
    shower->textureRow = 32;
    shower->palette = 0x78C7;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B0EEC StartEnemySparkleEffect
 * WHAT IT DOES: Starts the effect of a Phoenix Down.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 382 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartEnemySparkleEffect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartPhoenixDownSparkles, 382);
}

/*
 * @routine m_carel 801B0F6C StartEnemySparkles
 * WHAT IT DOES: Starts the sparkles that the program's first entry starts, on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
 * Entry: the target. Exit: nothing.
 */
void StartEnemySparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowHealSparkles);
    shower->target = target;
    shower->part = 0;
    shower->textureRow = 0;
    shower->palette = 0x7A07;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B0FCC StartEnemySparklesOnAll
 * WHAT IT DOES: Starts a sparkle effect that the program's first entry leads to; which action it belongs to is not known.
 * HOW: Starts the sparkles on every target at once and plays sound 358 from the side of the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartEnemySparklesOnAll(s32 targets, s32 actor)
{
    StartEffectTask(HealSparklePacketBufferTask);
    ForEachTarget(targets, actor, 0, StartEnemySparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 358);
}

/*
 * @routine m_carel 801B1038 StartHiPotionSparkles
 * WHAT IT DOES: Starts the sparkles of a Hi-Potion on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
 * Entry: the target. Exit: nothing.
 */
void StartHiPotionSparkles(s16 target)
{
    HealSparkleTask *shower;

    shower = START_SPARKLE(ThrowHealSparkles);
    shower->target = target;
    shower->part = 0;
    shower->textureRow = 32;
    shower->palette = 0x7847;
    shower->texturePage = SPARKLE_TEXTURE_PAGE;
}

/*
 * @routine m_carel 801B109C StartHiPotionEffect
 * WHAT IT DOES: Starts the effect of a Hi-Potion.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 7 from the side of
 *      the targets.
 * Entry: the mask of the targets, the acting actor. Exit: nothing.
 */
void StartHiPotionEffect(s32 targets, s32 actor)
{
    START_FOR_TARGETS(targets, actor, StartHiPotionSparkles, 7);
}

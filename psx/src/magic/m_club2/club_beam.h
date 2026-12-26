/* The club beam, an attack with a card: lightning and rays from the card over the attacker to the target. What its files share. */
#ifndef CLUB_BEAM_H
#define CLUB_BEAM_H

#include "../m_hado/attack_effects.h"

#define FAST_RAM 0x1F800000

#define STONE_KINDS 6

/* The task of a stone. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: a stone keeps in pad how many frames it flies */
    SVECTOR step;               /* 0C: a stone keeps in pad which model it has */
    s16 turnX;                  /* 14 */
    s16 turnStepX;              /* 16 */
    s16 turnZ;                  /* 18 */
    s16 turnStepZ;              /* 1A */
    s16 size;                   /* 1C */
    s16 sizeStep;               /* 1E */
} StoneTask;

/* The task of the burst of a stone. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[8];
    s16 turn;                   /* 14 */
    s16 turnStep;               /* 16 */
    u8 unk18[4];
    s16 width;                  /* 1C */
    s16 height;                 /* 1E */
} BurstTask;

/* The task of what turns over the attacker, the source of the beam. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[8];
    s16 turnA;                  /* 14 */
    s16 turnStepA;              /* 16 */
    s16 turnB;                  /* 18 */
    s16 turnStepB;              /* 1A */
    s16 size;                   /* 1C */
    s16 unk1E;                  /* 1E */
} SourceTask;

/* The task of a ray. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR from;               /* 04 */
    SVECTOR to;                 /* 0C */
    u8 unk14[0xC];
} RayTask;

/* Any of the tasks that the beam starts. */
typedef union {
    MovingEffectTask explosion;
    SourceTask source;
    RayTask ray;
    StoneTask stone;
} BeamTask;

extern s32 club_beam_burst_model[];
extern s32 club_beam_lightning_model[];
extern s32 club_beam_ball_model[];
extern s32 *club_beam_stone_models[STONE_KINDS];
extern s32 *club_beam_glow_models[10];
extern VECTOR club_beam_ray_axis;
extern VECTOR club_beam_facing_axis;
extern TintedSpriteRequest club_beam_ray_request;
extern TintedSpriteRequest club_beam_thin_ray_request;
extern SpriteFrameRequest club_beam_explosion_request;
extern void *club_beam_packet_pointer;
extern s32 club_beam_target;
extern s32 club_beam_attacker;
extern SVECTOR club_beam_source;
extern MATRIX club_beam_ray_matrix;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern void DrawClubBeamStone(void);
extern void DrawClubBeamRay(void);
extern void DrawClubBeamThinRay(void);
extern void DrawClubBeamExplosion(void);
extern void DrawClubBeamBall(void);
extern void DrawClubBeamGlow(void);
extern void DrawClubBeamLightning(void);

#endif

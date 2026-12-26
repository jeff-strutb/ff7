/* What the sources of Emerald Beam share: the tails behind its shots, the actor's record as far as it needs it, and its globals. */
#ifndef EMERALD_BEAM_H
#define EMERALD_BEAM_H

#include "../effect.h"

#define ACTORS 10
#define SHOTS 8                         /* tails that can be at work at one time */
#define TAIL_POINTS 10                  /* room in one tail */

#define DRAW_BOTH_SIDES 0x20            /* ModelDrawRequest.flags */

/* The last places of a shot, kept in a ring. */
typedef struct {
    s32 head;                   /* 00: where the next place goes */
    s32 first;                  /* 04: the oldest place */
    s32 count;                  /* 08 */
    s32 size;                   /* 0C: how many places the ring has */
    s32 last;                   /* 10: the newest place, -1 for none */
    s32 beforeLast;             /* 14 */
    SVECTOR *places[TAIL_POINTS]; /* 18 */
} ShotTail;

/* The task of one line of light around the eye. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    VECTOR direction;           /* 04 */
    s16 width;                  /* 14 */
    s16 widthStep;              /* 16 */
    s16 length;                 /* 18 */
    s16 lengthStep;             /* 1A */
    s32 unk1C;                  /* 1C */
} BeamLineTask;

/* What ActorState leaves out. It starts 0x10 bytes into an actor's record; the numbers count from the record's start. */
typedef struct {
    u8 unk010[2];
    s16 bodyRadius;             /* 012 */
    u8 unk014[0x20];
    u8 eyePart;                 /* 034: the part the beam comes from */
    u8 unk035[0xB77];           /* 035: and the head of the next record */
} BeamActor;

extern MATRIX battle_camera_matrix;
extern BeamActor actor_bodies[];

extern void *emerald_beam_packets;
extern s32 emerald_beam_targets;
extern s32 emerald_beam_user;
extern SVECTOR emerald_beam_target_center;
extern SVECTOR emerald_beam_eye;
extern SVECTOR emerald_ball_center;
extern VECTOR emerald_beam_direction;
extern ShotTail emerald_shot_tails[SHOTS];
extern SVECTOR emerald_shot_places[SHOTS][TAIL_POINTS];

extern s32 VectorNormal(VECTOR *v, VECTOR *unit);

extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetSoundPan(SVECTOR *place);
extern void ShowTargetHit(s32 target);

extern s32 AngleBetweenVectors(VECTOR *a, VECTOR *b, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *matrix, VECTOR *axis);
extern void DrawEmeraldBeamFlash(void);
extern void DrawEmeraldBeamBall(void);
extern void DrawEmeraldBeamBubble(void);
extern void RunEmeraldBeamShot(void);
extern void StartEmeraldBeamLines(void);

#endif

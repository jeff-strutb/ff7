/* What the attacks of enemies and the smaller effects use of the battle beyond effect_more.h: the drawing tasks, the numbers of an actor's parts,
 * and more of the battle's and the library's routines. */
#ifndef ATTACK_CALLS_H
#define ATTACK_CALLS_H

/* effect_more.h gives this routine five arguments. It takes as many sounds as its kind needs. */
#define PlayEffectSound playSoundAsInEffectMoreHeader
#include "../effect_more.h"
#undef PlayEffectSound

#define ACTORS 10

/* The codes of a textured face, plain and half clear. */
#define FACE_SOLID 0x2C
#define FACE_HALF_CLEAR 0x2E

/* The numbers of an actor's parts, as they lie in its record: the centre first, then the places it attacks from. */
typedef struct {
    u8 parts[0xB9C];
} ActorPartNumbers;

/* The battle's globals. */
extern u8 singleTargetActor;
extern ActorPartNumbers actor_part_numbers[];
extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];

extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);
extern s32 ratan2(s32 y, s32 x);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern s32 StartDrawTask(void (*task)(void));
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void StartHitMarkScaled(s32 actor, s32 mark, s32 size);
extern void ForEachTarget(s32 targets, s32 attacker, s32 pause, void (*start)());
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetTargetsSoundPan(s32 targets);

#endif

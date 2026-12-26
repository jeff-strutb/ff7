/* What the programs that show a thrown weapon share: more of an actor's record, how a thrown weapon keeps its height in the task, and the battle's
 * routines they call. */
#ifndef WEAPON_THROW_H
#define WEAPON_THROW_H

#include "../effect.h"

#define ACTORS 10
#define END_FRAME 30                    /* a throw and its weapon end here */
#define FADE_FULL 0x1000

/* A thrown weapon is a MovingEffectTask. The spare words of its two vectors hold the height above the straight way. */
#define BOW(weapon) ((weapon)->place.pad)               /* the angle on the sine wave of its height; later also a height */
#define BOW_STEP(weapon) ((weapon)->step.pad)           /* added in each frame */

/* ActorState with the turn the actor stands in. */
typedef struct {
    u8 unk000[0x160];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorBody;

#define ACTOR_BODIES ((ActorBody *)battleModels)

extern MATRIX battle_camera_matrix;

extern s32 SquareRoot0(s32 n);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *result);
extern MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);

extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetSoundPan(SVECTOR *place);
extern void ShowTargetHit(s32 target);

#endif

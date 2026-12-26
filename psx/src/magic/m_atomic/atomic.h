/* The enemy attack Atomic Ray and what its files share. */
#ifndef ATOMIC_H
#define ATOMIC_H

#include "../m_altema/battle_calls.h"

/* In the pieces of this attack step is a turn, valueC an angle, valueD a size and stepC the number of a picture. */

extern MATRIX atomic_beam_direction;
extern MovingEffectTask *atomic_ball_task;
extern void *atomic_packet;

extern void DrawAtomicHit(void);
extern void DrawAtomicBeam(void);
extern void DrawAtomicSpark(void);
extern void DrawAtomicLight(void);
extern void DrawAtomicDome(void);
extern void DrawAtomicLightning(void);
extern void DrawAtomicSmokeRing(void);
extern void DrawAtomicBall(void);
extern void DrawAtomicGround(void);

#endif

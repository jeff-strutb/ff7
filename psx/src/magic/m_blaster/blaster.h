/* What the parts of the Blaster attack share: the packets it writes and the way it points. */
#ifndef BLASTER_H
#define BLASTER_H

#include "../m_hado/attack_effects.h"

/* The part of the attacker's body the shot leaves from. */
#define MUZZLE_PART(actor) (battleModels[actor].attachPart9)

/* The colour of the stage while it is dark. */
#define STAGE_COLOUR (*(CVECTOR *)&stage_colour_red)

/* The way the shot goes, as a matrix, and where it begins. */
extern MATRIX blaster_way_matrix;
extern void *blaster_next_packet;

extern void SwitchBlasterPacketBuffer(void);
extern void DrawBlasterExplosion(void);
extern void DrawBlasterRing(void);
extern void DrawBlasterCharge(void);
extern void DrawBlasterFlash(void);
extern void DrawBlasterTrailRing(void);
extern void DrawBlasterBeam(void);
extern void DrawBlasterShot(void);
extern void DrawBlasterFireball(void);
extern void DrawBlasterMuzzleFlash(void);

#endif

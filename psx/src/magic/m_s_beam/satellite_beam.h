/* Satellite Beam: what its parts share. */
#ifndef SATELLITE_BEAM_H
#define SATELLITE_BEAM_H

#include "../m_gas/attack_calls.h"

/* Working memory in the fast RAM. Each routine lays its own things out there. */
#define FAST_RAM 0x1F800000

/* The list drawn after the one behind all else. */
#define ORDER_AFTER_BEHIND (&battle_frame->behind + 1)

/* A shot that hits nobody lands this far from the targets' middle at most, along each axis. */
#define STRAY_RANGE 3000

/* The globals of the effect. */
extern SVECTOR satellite_targets_middle;
extern s32 satellite_targets;
extern void *satellite_packet_pointer;
extern s32 satellite_column_lean;

extern VECTOR *VectorNormal(VECTOR *v, VECTOR *unit);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern s32 ReadGeomScreen(void);

extern void ChangeTexturePage(u32 *order, s32 texturePage);
extern void OrthonormalizeFromSecondColumn(MATRIX *matrix);
extern s32 CountTargets(s32 targets);

extern void RunSatelliteBeamAiming(void);
extern void StartSatelliteBeamStrays(void);
extern void StartSatelliteBeamImpact();

#endif

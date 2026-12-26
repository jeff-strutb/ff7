/* The globals and routines the parts of Odin's lance share. */
#ifndef LANCE_H
#define LANCE_H

#include "odin.h"

#define PUFFS 500

/* A puff of the program's own list, or a drop of the rain. */
typedef struct {
    s16 state;                  /* 00: -1 ends it; for a puff of the whirl the frame of the whirl it began in */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
} LancePuff;

typedef void (*LancePuffRoutine)(LancePuff *puff);

/* Working memory for something with a size of its own, in the fast RAM. */
typedef struct {
    MATRIX matrix;              /* 00 */
    VECTOR scale;               /* 20 */
    s32 depth;                  /* 30 */
    s32 cue;                    /* 34 */
    s32 flag;                   /* 38 */
} RayWork;

extern u8 odin_lance_textures[];
extern s32 odin_lance_left_sky_mesh[];
extern s32 odin_lance_right_sky_mesh[];
extern SVECTOR odin_lance_left_sky_shape[];
extern SVECTOR odin_lance_right_sky_shape[];
extern SpriteAnimation odin_lance_puff_animation;
extern SpriteAnimation odin_lance_smoke_animation;
extern SVECTOR odin_lance_summon_turn;
extern MATRIX odin_lance_summon_matrix;
extern MATRIX odin_lance_view_matrix;
extern s32 odin_lance_target;
extern SVECTOR odin_lance_left_sky_ways[];
extern SVECTOR odin_lance_right_sky_ways[];
extern SVECTOR odin_lance_trail_edges[2][2];
extern s32 odin_lance_ray_tilt;
extern s32 odin_lance_sky_opening;
extern LancePuffRoutine odin_lance_puff_routines[PUFFS];

extern void PrepareOdinLanceSkyShifts(s32 *mesh, SVECTOR *shape, SVECTOR *ways);
extern void MoveOdinLanceSky(s32 *mesh, SVECTOR *shape, SVECTOR *ways, s32 done);
extern void *DrawOdinLanceDarkeningMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern s32 ReadOdinLanceCameraFrames(s16 **script);
extern s32 EaseOdinLanceMove(s32 done, s32 curve);
extern void StartOdinLanceCamera(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void ClearOdinLancePuffs(void);
extern LancePuff *TakeOdinLancePuff(LancePuffRoutine routine);
extern void RunOdinLancePuffs(void);
extern MATRIX *PlaceOdinLanceBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void RunOdinLanceRain(void);
extern void StartOdinLanceShake(s32 height, s32 framesIn, s32 framesFull, s32 framesOut);
extern void RunOdinLanceWhirl(void);
extern void StartOdinLanceVapour(void);
extern void StartOdinLanceDust(void);
extern void DrawOdinLanceSky(void);
extern void DrawOdinLanceWind(void);
extern void DrawOdinLanceRing(void);
extern void DrawOdinLanceFlash(void);
extern void DrawOdinLanceCentreModel(void);
extern void DrawOdinLanceSkyRay(void);
extern void DrawOdinLanceFallRay(void);
extern void DrawOdinLanceImpactSmoke(void);
extern void FlashOdinLanceLightning(void);
extern void LightOdinLanceStage(void);
extern void StartOdinLanceZoom(s32 from, s32 to, s32 frames);
extern void MoveOdinLance(void);
extern void MoveOdinLanceRider(void);

#endif

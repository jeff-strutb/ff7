/* The limit break Landscaper: what its sources share. */
#ifndef LANDSCAPER_H
#define LANDSCAPER_H

#include "../m_raise/spell_calls.h"

#define PIECES 112                      /* loose triangles of the broken ground */

/* The mesh of the ground: the size of its points in bytes, the points and the faces. */
typedef struct {
    s16 size;                   /* 00 */
    s16 unk02;                  /* 02 */
    SVECTOR points[1];          /* 04: as many as the size says */
} GroundMesh;

/* What one picture of the battle is drawn with, in its full size. There are two. */
typedef struct {
    DRAWENV draw;               /* 0000 */
    u8 unk005C[0x4098];         /* 005C */
} PictureFrame;

extern void *landscaper_packets;
extern s16 landscaper_targets;
extern s16 landscaper_actor_points[ACTORS];
extern VECTOR landscaper_stage_center;
extern SVECTOR landscaper_center;
extern SVECTOR landscaper_actor_places[ACTORS];
extern SVECTOR landscaper_piece_offsets[PIECES];
extern SVECTOR landscaper_piece_speeds[PIECES];

extern void *DrawLandscaperPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *places, MATRIX *view, MATRIX *own);
extern void *DrawLandscaperGround(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void RandomPointOnSphere(s32 distance, s16 spread, SVECTOR *point);
extern void LandscaperPacketBufferTask(void);
extern void CopyStageForLandscaper(SVECTOR *place, RECT *area);
extern void UpdateLandscaperRock(void);

#endif

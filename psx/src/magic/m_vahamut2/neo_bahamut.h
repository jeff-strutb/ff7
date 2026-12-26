/* What the parts of the summon Neo Bahamut share: records of its effects, and the globals and routines of the program. */
#ifndef NEO_BAHAMUT_H
#define NEO_BAHAMUT_H

#include "../m_vahamut/bahamut.h"

#define FIRST_ENEMY 4                   /* its place among the actors */
#define SKY_LEVEL -20000                /* where things come from that fall down on the ground */

/* stage_hide_flags: parts of the stage that are not drawn. */
#define HIDE_STAGE 0x07
#define HIDE_RAIN 0x08

/* ActorState.displayFlags of an actor by its number, read from the table itself. */
#define DISPLAY_FLAGS(actor) battleModels[actor].unk016[0xF]
#define NO_SHADOW 0x10

/* An archive begins with the count of its parts and their places in words. */
#define ARCHIVE_PART(archive, n) ((archive) + (archive)[n])

/* Working memory in the fast RAM: for a model with a size, for something that only turns. */
typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
} ScaledWork;

typedef struct {
    SVECTOR turn;               /* 00: also a step along that turn */
    MATRIX matrix;              /* 08 */
} TurnedWork;

/* For a streak of light that lies flat on the screen. */
typedef struct {
    VECTOR scale;               /* 00: its length is vx */
    MATRIX matrix;              /* 10 */
    DVECTOR screen;             /* 30: where it begins on the screen */
    s32 depth;                  /* 34 */
    s32 cue;                    /* 38 */
    s32 flag;                   /* 3C */
    s32 centerX, centerY;       /* 40: the middle of the screen */
} StreakWork;

/* The task of a stone that tumbles. Its turn is held in bytes. */
typedef struct {
    s16 kind;                   /* 00: which of the three models; -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    union {
        struct {
            u8 x, y, z, pad;
        } part;
        u32 all;
    } turn;                     /* 14 */
    s16 size;                   /* 18 */
    s16 fade;                   /* 1A: how dark it is from the beginning */
    s32 unk1C;                  /* 1C */
} TumblingStone;

extern s32 neo_bahamut_textures[];
extern s32 *stone_models[3];
extern SVECTOR neo_bahamut_turn;
extern MATRIX neo_bahamut_space;
extern SVECTOR neo_bahamut_mouth;
extern SVECTOR *neo_bahamut_flight_work;
extern MATRIX neo_bahamut_view;
extern MATRIX breath_space;
extern s32 neo_bahamut_targets;

extern s32 RotTransPers(SVECTOR *place, DVECTOR *screen, s32 *cue, s32 *flag);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern s32 ReadGeomScreen(void);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern void DpqColor(CVECTOR *colour, s32 part, CVECTOR *result);
extern void AddPrims(u32 *order, u32 *first, u32 *last);
extern void ClearOTagR(u32 *order, s32 count);

extern void MagicNothing(s32 unused);
extern void ChangeTexturePage(u32 *order, s32 mode);
extern void OrthonormalizeFromSecondColumn(MATRIX *matrix);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void ForEachTarget(s32 targets, s32 value, s32 pause, void (*routine)(s32 unit, s32 value));

extern MATRIX *PlaceNeoBahamutBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void *DrawNeoBahamutBlockPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *matrices);
extern s32 EaseNeoBahamutValue(s32 done, s32 curve);
extern void CameraScriptStart(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void StartNeoBahamutShake(s32 height, s32 framesIn, s32 framesFull, s32 framesOut);
extern void PrepareNeoBahamutGroundPictures(void);
extern void RunNeoBahamutGroundBlock(void);
extern void StartNeoBahamutLightning(void);
extern void StartNeoBahamutDust(void);
extern void StartNeoBahamutCrumblingStones(void);
extern void RunNeoBahamutFirstClouds(void);
extern void RunNeoBahamutPartingClouds(void);
extern void RunNeoBahamutSkyMask(void);
extern void StartNeoBahamutLightLines(void);
extern void RunNeoBahamutCloudSea(void);
extern void RunNeoBahamutSky(void);
extern void StartNeoBahamutGatheringLights(void);
extern void RunNeoBahamutBreathGlow(void);
extern POLY_G3 *ProjectNeoBahamutRay(void);
extern void StartNeoBahamutBlueRays(void);
extern void RunNeoBahamutBreath(void);
extern void StartNeoBahamutBlownStones(void);
extern void RunNeoBahamutFlash(void);
extern s32 SlantNeoBahamutFall(s32 height);
extern void StartNeoBahamutFallingStones(void);
extern void StartNeoBahamutTargetRide(s32 unit, s32 value);
extern void StartNeoBahamutYellowRays(void);
extern void ToggleNeoBahamutTargetShadows(void);
extern void MoveNeoBahamut(void);
extern void RunNeoBahamutSummon(void);

#endif

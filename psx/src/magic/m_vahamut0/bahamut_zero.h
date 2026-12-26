/* What the parts of the summon Bahamut ZERO share: records of its effects, and the globals and routines of the program. */
#ifndef BAHAMUT_ZERO_H
#define BAHAMUT_ZERO_H

#include "../m_vahamut/bahamut.h"

#define FIRST_ENEMY 4                   /* its place among the actors */
#define HEAD_PART 6                     /* the part of the summon the breath comes from */
#define LARGEST_SCALE 0x7FFF

/* stage_hide_flags: parts of the stage that are not drawn. */
#define HIDE_STAGE 0x07
#define HIDE_RAIN 0x08

/* ActorModel.displayFlags */
#define SHOW_HALTED 0x02

/* A part of an actor's body. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} ActorPart;

/* ActorState of effect.h with more of its fields. */
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 unk02B[0x115];
    ActorPart whole;            /* 140 */
    ActorPart parts[50];        /* 174 */
} ActorModel;

#define ACTORS ((ActorModel *)battleModels)

/* ActorModel.displayFlags of an actor by its number, read from the table itself. */
#define DISPLAY_FLAGS(actor) battleModels[actor].unk016[0xF]

/* An archive begins with the count of its parts and their places in words. */
#define ARCHIVE_PART(archive, n) ((archive) + (archive)[n])

/* Working memory in the fast RAM: for a model with a size, for something that only turns, for a model that also needs a direction. */
typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
} ScaledWork;

typedef struct {
    SVECTOR turn;               /* 00: also a step along that turn */
    MATRIX matrix;              /* 08 */
} TurnedWork;

/* A sprite of the blast. The battle does not count these as tasks; the program runs up to 500 of them itself. */
typedef struct Spark {
    s16 state;                  /* 00: -1 ends it */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: of a ray vx is its speed and vz how far it is */
    SVECTOR turn;               /* 0C */
    s16 unk14[4];               /* 14 */
    s16 size;                   /* 1C */
    s16 unk1E;                  /* 1E */
} Spark;

typedef void (*SparkRoutine)(Spark *spark);

#define SPARKS 500

extern s32 bahamut_zero_archive[];
extern s32 bahamut_zero_sky_archive[];
extern SVECTOR bahamut_zero_turn;
extern MATRIX bahamut_zero_space;
extern s16 bahamut_zero_camera_script[];
extern MATRIX bahamut_zero_view;
extern s32 bahamut_zero_targets;
extern Spark *sparks;
extern SparkRoutine spark_routines[SPARKS];

extern s32 SquareRoot0(s32 n);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern s32 ratan2(s32 y, s32 x);
extern void DpqColor(CVECTOR *colour, s32 part, CVECTOR *result);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s16 *sa, s16 *sb, s16 *sc, s16 *sd, s32 *cue, s32 *flag);

extern void ImageQueueLoad(RECT *area, void *picture);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void ChangeTexturePage(u32 *order, s32 mode);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern MATRIX *PlaceBahamutZeroSprite(SVECTOR *place, s16 size, s32 nearer);
extern s32 EaseBahamutZeroProgress(s32 done, s32 curve);
extern void GetBahamutZeroScenePlace(s32 actor, s32 part, MATRIX *space, SVECTOR *place);
extern void StartBahamutZeroCameraScript(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void *DrawBahamutZeroMovingMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, u8 *ways, s32 part);
extern void ClearBahamutZeroSparks(void);
extern Spark *AddBahamutZeroSpark(SparkRoutine routine);
extern void RunBahamutZeroSparksTask(void);
extern void DrawBahamutZeroEarthTask(void);
extern void DrawBahamutZeroStarsTask(void);
extern void DrawBahamutZeroNebulaeTask(void);
extern void StartBahamutZeroSunTask(void);
extern void StartBahamutZeroGatherRaysTask(void);
extern void DrawBahamutZeroGatherGlowTask(void);
extern void StartBahamutZeroBreathRingsTask(void);
extern void DrawBahamutZeroBreathBallTask(void);
extern void StartBahamutZeroBreathStreaksTask(void);
extern void DrawBahamutZeroBreathTask(void);
extern void DrawBahamutZeroFirstImpactTask(void);
extern void DrawBahamutZeroSecondImpactTask(void);
extern void BlackenBahamutZeroViewTask(void);
extern void DrawBahamutZeroSkyTask(void);
extern void DrawBahamutZeroSkyGlintTask(void);
extern void DrawBahamutZeroSkyGlowTask(void);
extern void DrawBahamutZeroBlastTask(void);
extern void DrawBahamutZeroBlastGlowTask(void);
extern void DrawBahamutZeroBlastShellTask(void);
extern void StartBahamutZeroBlastRingsTask(void);
extern void StartBahamutZeroBlastLinesTask(void);
extern void StartBahamutZeroBombsTask(void);
extern void DrawBahamutZeroStrikeTask(void);
extern void RollBahamutZeroView(s32 frame);
extern void LeadBahamutZeroSummon(void);
extern void MoveBahamutZeroTask(void);

#endif

/* What the parts of Tifa's limit breaks share: the trails her hands and feet leave, the sparks, the working memory in the fast RAM, the
   program's globals and its routines. */
#ifndef TIFA_H
#define TIFA_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect.h"
#undef battleModels
#include "gte.h"

#define TRAILS 8
#define TRAIL_POINTS 48
#define SPARKS 100
#define CIRCLE_POINTS 8                 /* corners of the disc a spark is drawn as */
#define RING_POINTS 32
#define FOLLOWERS 10                    /* actors, and so the most that can stand at one place */

/* Body parts of Tifa. */
#define PART_BODY 1
#define PART_ONE_FOOT 16
#define PART_OTHER_FOOT 23
#define PART_HAND 32

/* ActorState.displayFlags */
#define SHOW_NO_TURN_MARK 0x01
#define SHOW_NO_SHADOW 0x10

/* ModelDrawWork.options */
#define DRAW_BOTH_SIDES 1
#define DRAW_FAR_COLOUR_FROM_FACE 2

/* A body part of an actor, or the actor itself: where it is and how it is turned. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} BodyPart;

/* Everything that shows one actor, with the fields these effects use. */
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012 */
    u8 unk014[4];
    s16 homeFacing;             /* 018 */
    u8 unk01A[0xB];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[9];
    u8 heldPart;                /* 035: the part it is held by */
    u8 unk036[0x10A];
    BodyPart root;              /* 140 */
    BodyPart parts[50];         /* 174 */
} FighterState;

#define FIGHTERS battleModels

/* The last points of one line of a trail. They go round in a list. */
typedef struct {
    s32 head;                   /* 00: where the next point goes */
    s32 first;                  /* 04: the oldest one */
    s32 count;                  /* 08 */
    s32 capacity;               /* 0C */
    s32 last;                   /* 10 */
    s32 beforeLast;             /* 14 */
    SVECTOR *points[TRAIL_POINTS];           /* 18 */
} TrailRing;

typedef struct {
    s16 inUse;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX, stepY, stepZ;    /* 0C */
    u8 unk12[2];                /* 12 */
    s16 colour;                 /* 14: added to the colour all sparks have */
    s16 size;                   /* 16 */
} Spark;

/* What the drawing routines of this program's own meshes work with. */
typedef struct {
    u8 *points;                 /* 00 */
    s32 *model;                 /* 04 */
    u32 *order;                 /* 08 */
    s32 shift;                  /* 0C: taken from 14 to make a depth coarser */
    void *packet;               /* 10 */
    s32 options;                /* 14 */
    u32 texturePage;            /* 18: in the upper half */
    s32 facing;                 /* 1C */
    s32 unk20;                  /* 20 */
    s32 depth;                  /* 24 */
    s32 unk28;                  /* 28 */
    s32 flag;                   /* 2C */
    u32 colour;                 /* 30 */
    u8 unk34[0x18];             /* 34 */
    SVECTOR corner;             /* 4C */
} ModelDrawWork;

/* What a trail is measured and drawn with. */
typedef struct {
    u8 unk00[0x24];             /* 00 */
    s32 depth;                  /* 24 */
    s32 lastDepth;              /* 28 */
    u8 unk2C[8];                /* 2C */
    SVECTOR offset;             /* 34: from a body part */
    SVECTOR point;              /* 3C */
    SVECTOR foot;               /* 44 */
    SVECTOR middle;             /* 4C: what the foot goes round */
    u8 unk54[0x20];             /* 54 */
    u32 screen[3];              /* 74: one side, the other side, the middle */
    u8 unk80[0x14];             /* 80 */
    u32 lastScreen[3];          /* 94 */
    u8 unkA0[0x14];             /* A0 */
    u32 edgeFarColour;          /* B4 */
    u32 edgeColour;             /* B8 */
    u32 edgeBlended;            /* BC */
    u32 lastEdgeBlended;        /* C0 */
    u32 middleFarColour;        /* C4 */
    u32 middleColour;           /* C8 */
    u32 middleBlended;          /* CC */
    u32 lastMiddleBlended;      /* D0 */
} TrailWork;

/* What discs and rings are drawn with. */
typedef struct {
    u8 unk00[0x24];             /* 00 */
    s32 depth;                  /* 24 */
    u8 unk28[0xC];              /* 28 */
    SVECTOR origin;             /* 34 */
    u8 unk3C[0x78];             /* 3C */
    u32 middle;                 /* B4: points on the screen from here on */
    u32 outer;                  /* B8 */
    u32 lastOuter;              /* BC */
    u8 unkC0[8];                /* C0 */
    u32 inner;                  /* C8 */
    u32 lastInner;              /* CC */
} DiscWork;

/* What the sparks work with: the two colours of a disc and the way a new spark goes. */
typedef struct {
    u8 unk00[0xC4];             /* 00 */
    u32 colour;                 /* C4 */
    u32 edgeColour;             /* C8 */
    u8 unkCC[0x50];             /* CC */
    VECTOR way;                 /* 11C */
} SparkWork;

/* A message to the battle. */
typedef struct {
    u8 unk00[0xC];              /* 00 */
    u8 *data;                   /* 0C */
    s16 value;                  /* 10 */
} EffectMessage;

/* How the stage is faded behind an effect. */
typedef struct {
    u8 red, green, blue;        /* 00: the colour it goes to */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: how far, 0x1000 is all */
} StageFade;

/* How far the battle's camera is moved at this moment. */
typedef struct {
    s16 y;                      /* 00: up or down */
} CameraShake;

#define FAST_RAM 0x1F800000
#define REQUEST ((ModelDrawRequest *)FAST_RAM)

/* A place, copied as a whole. */
#define COPY_PLACE(to, from) (*(SVECTOR *)(to) = *(SVECTOR *)(from))

#define SET_REQUEST(shape, kind, amount, page) \
    REQUEST->model = (shape); \
    REQUEST->flags = (kind); \
    REQUEST->textureScroll = 0; \
    REQUEST->fade = (amount); \
    REQUEST->texturePage = (page); \
    REQUEST->palette = 0

/* Empties the next line of points and goes on to the one after it. */
#define START_TRAIL_LINE(size) \
    trail_lines[trail_next_line].head = trail_lines[trail_next_line].first = trail_lines[trail_next_line].count = 0; \
    trail_lines[trail_next_line].capacity = (size); \
    if (++trail_next_line >= TRAILS) { \
        trail_next_line = 0; \
    }

/* Three blows carry their target with them. The target's place, turn and display flags are kept; it loses its shadow and the mark that it is its
   turn. The parts of a large enemy are actors of their own at the same place: they follow, and get the same things back at the end. */
#define KEEP_TARGET_PLACE() \
    target_own_place = FIGHTERS[task->valueC].root.place; \
    target_own_turn = FIGHTERS[task->valueC].root.turn; \
    target_own_display_flags = FIGHTERS[task->valueC].displayFlags

#define FIND_FOLLOWERS(i) \
    FIGHTERS[task->valueC].displayFlags |= SHOW_NO_SHADOW | SHOW_NO_TURN_MARK; \
    i = 0; \
    for (follower_count = 0; i < FOLLOWERS; i++) { \
        if (i != task->valueC && FIGHTERS[i].root.place.vx == target_own_place.vx && FIGHTERS[i].root.place.vz == target_own_place.vz) { \
            follower_display_flags[i] = FIGHTERS[i].displayFlags; \
            FIGHTERS[i].displayFlags |= SHOW_NO_SHADOW | SHOW_NO_TURN_MARK; \
            follower_actors[follower_count] = i; \
            follower_count++; \
        } \
    }

#define MOVE_FOLLOWERS(i) \
    for (i = 0; i < follower_count; i++) { \
        FIGHTERS[follower_actors[i]].root.place = FIGHTERS[task->valueC].root.place; \
        FIGHTERS[follower_actors[i]].root.turn = FIGHTERS[task->valueC].root.turn; \
    }

#define PUT_TARGET_BACK() \
    FIGHTERS[task->valueC].root.place = target_own_place; \
    FIGHTERS[task->valueC].root.turn = target_own_turn; \
    if (!(target_own_display_flags & SHOW_NO_SHADOW)) { \
        FIGHTERS[task->valueC].displayFlags &= ~SHOW_NO_SHADOW; \
    } \
    if (!(target_own_display_flags & SHOW_NO_TURN_MARK)) { \
        FIGHTERS[task->valueC].displayFlags &= ~SHOW_NO_TURN_MARK; \
    }

#define PUT_FOLLOWERS_BACK(i, actor) \
    for (i = 0; i < follower_count; i++) { \
        actor = follower_actors[i]; \
        FIGHTERS[actor].root.place = target_own_place; \
        FIGHTERS[actor].root.turn = target_own_turn; \
        if (!(follower_display_flags[actor] & SHOW_NO_SHADOW)) { \
            FIGHTERS[actor].displayFlags &= ~SHOW_NO_SHADOW; \
        } \
        if (!(follower_display_flags[actor] & SHOW_NO_TURN_MARK)) { \
            FIGHTERS[actor].displayFlags &= ~SHOW_NO_TURN_MARK; \
        } \
    }

/* Commands of the geometry processor that gte.h does not have. */
#define gte_ldrgb3(a, b, c) __asm__ volatile("lwc2 $20,0(%0);lwc2 $21,0(%1);lwc2 $22,0(%2);lwc2 $6,0(%2)" : : "r"(a), "r"(b), "r"(c))
#define gte_SetFarColor(r, g, b) __asm__ volatile("sll $12,%0,4;sll $13,%1,4;sll $14,%2,4;ctc2 $12,$21;ctc2 $13,$22;ctc2 $14,$23" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")

/* The stack goes to the end of the fast RAM for one call, which makes that call faster. */
#define SPAD_STACK 0x1F8003FC
#define SetSpadStack(address) \
    __asm__ volatile("move $8,%0" : : "r"(address) : "$8", "memory"); \
    __asm__ volatile("sw $29,0($8)" : : : "$8", "memory"); \
    __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory"); \
    __asm__ volatile("move $29,$8" : : : "$8", "memory")
#define ResetSpadStack() \
    __asm__ volatile("addiu $29,$29,4" : : : "$8", "memory"); \
    __asm__ volatile("lw $29,0($29)" : : : "$8", "memory")

/* The battle's globals. */
extern FighterState battleModels[];
extern MATRIX battle_camera_matrix;
extern CameraShake cameraShakeY;
extern StageFade stage_colour_red;

/* The program's globals. */
extern Spark *hit_sparks;
extern void *tifa_next_packet;
extern s32 tifa_actor;
extern SVECTOR rays_middle;
extern SVECTOR tifa_place;
extern s32 trail_next_line;
extern TrailRing trail_lines[TRAILS];
extern SVECTOR trail_line_points[TRAILS][TRAIL_POINTS];
extern SVECTOR light_disc_points[RING_POINTS];
extern SVECTOR target_own_place;
extern SVECTOR target_own_turn;
extern u8 target_own_display_flags;
extern SVECTOR target_top;
extern SVECTOR target_bottom;
extern SVECTOR tifa_fist;
extern SVECTOR target_step;
extern s32 follower_actors[FOLLOWERS];
extern s32 follower_count;
extern u8 follower_display_flags[FOLLOWERS];

/* The battle's routines. */
extern void EffectTexturesLoad(u8 *picture, s16 page, s16 x, s16 y);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void StartFootDust(s32 actor);
extern void StartDustPuff(SVECTOR *place, s32 width, s32 height);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern EffectMessage *NewEffectMessage(s32 kind);
extern void PlayEffectSound();
extern s32 GetSoundPan(SVECTOR *place);
extern void ShowTargetHit(s32 target);

extern s32 RotAverage3(SVECTOR *a, SVECTOR *b, SVECTOR *c, s16 *sa, s16 *sb, s16 *sc, s32 *cue, s32 *flag);
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern s32 VectorNormalSS(SVECTOR *v, SVECTOR *unit);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *result);
extern MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);
extern s32 RotTransPers(SVECTOR *point, u32 *screen, s32 *cue, s32 *flag);
extern void DpqColor(u32 *colour, s32 amount, u32 *result);

/* The program's routines. */
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern void *DrawDolphinModel(ModelDrawWork *work, s32 fade);
extern void *TifaMeshDraw(ModelDrawWork *work, s32 fade);
extern void DrawBeatRushTrailStep(TrailWork *work, s32 step, s32 steps);
extern void TransformBeatRushPoints(TrailWork *work, SVECTOR *side, SVECTOR *otherSide, SVECTOR *middle);
extern void AddTifaTrailRecordPoint(TrailRing *ring, SVECTOR *point);
extern void GetTifaBonePoint(BodyPart *part, SVECTOR *offset, SVECTOR *result);
extern void CopyFinalHeavenGround(SVECTOR *piece, RECT *area);
extern void DrawTifaDisc(DiscWork *work, s32 corners, u32 colour, u32 edgeColour);
extern void DrawTifaRing(DiscWork *work, s32 corners, u32 colour, u32 innerColour);
extern void MakeTifaCirclePoints(s32 corners, s32 radius);
extern void MakeTifaRingPoints(s32 corners, s32 radius, SVECTOR *points);
extern void SomersaultTrailPointAdd(TrailRing *ring, SVECTOR *points, SVECTOR *point, SVECTOR *middle, s32 angle);
extern void WaterkickTrailPointAdd(TrailRing *ring, SVECTOR *points, SVECTOR *point, SVECTOR *middle, s32 angle);
extern void StartTifaFootDust(s32 otherFoot);
extern void HitPictureTask(void);
extern void SplashPictureTask(void);
extern void SplashLongPictureTask(void);
extern void HitFlashTask(void);
extern void HitShortFlashTask(void);
extern void DrawWaterkickRingTask(void);
extern void GroundWaveEvenTask(void);
extern void GroundWaveSlowingTask(void);
extern void TifaSparkBurstTask(void);
extern void DrawTifaRayTask(void);
extern void DirectBeatRushTask(void);
extern void DirectSomersaultTask(void);
extern void DirectWaterkickTask(void);
extern void DirectMeteodriveTask(void);
extern void DirectDolphinBlowTask(void);
extern void DirectMeteorStrikeTask(void);
extern void DirectFinalHeavenTask(void);

#endif

/* The records behind what an action shows: the tasks that move units, show hits, start effects and draw their small
 * pictures, and the services every effect program uses. */
#ifndef BATTLE_ACTIONS_H
#define BATTLE_ACTIONS_H

#include "ff7.h"
#include "battle_rules.h"

/* Values in fast RAM that routines hand to each other. */
#define WORK_A (*(s32 *)0x1F800000)
#define WORK_B (*(s32 *)0x1F800004)
#define WORK_C (*(s32 *)0x1F800008)
#define WORK_D (*(s32 *)0x1F80000C)
#define WORK_E (*(s32 *)0x1F800010)

/* The first unit that is an enemy. */
#define FIRST_ENEMY 4

/* actorLooks[].flags */
#define LOOK_VANISHES 0x08
#define LOOK_LAST_HIT 0x10
#define LOOK_OWN_SCALE 0x20

/* battleModels[].displayFlags */
#define SHOW_NO_TURN_MARK 0x01

/* battleModels[].modelFlags */
#define MODEL_KEEPS_FACING 0x40
#define MODEL_HAS_WEAPON 0x80

/* battleModels[].requestFlags */
#define ASK_RESTART 0x01

/* The states of a unit, as the rules count them. */
#define STATUS_STOP 0x400
#define STATUS_STONE 0x4000

typedef void (*Task)(void);

/* A place that turns and that other places may hang on. */
typedef struct Node {
    MATRIX m;                           /* 0x00 */
    SVECTOR turn;                       /* 0x20 */
    SVECTOR place;                      /* 0x28 */
    struct Node *parent;                /* 0x30 */
} Node;                                 /* 0x34 bytes */

/* Everything that shows one unit. */
typedef struct {
    s16 modelId;                        /* 0x000 */
    s16 actionScript;                   /* 0x002  the animation script that plays */
    s16 hurtScript;                     /* 0x004 */
    s16 scale;                          /* 0x006  0x1000 is 1 */
    s16 shadowScaleX;                   /* 0x008 */
    s16 shadowScaleZ;                   /* 0x00A */
    s16 shadowOffsetZ;                  /* 0x00C */
    s16 animation;                      /* 0x00E  the movement of the parts that plays */
    s16 partCount;                      /* 0x010 */
    s16 bodyRadius;                     /* 0x012 */
    s16 transparency;                   /* 0x014 */
    s16 slotOffset;                     /* 0x016 */
    s16 homeFacing;                     /* 0x018  which way it stands when nothing happens */
    u16 scriptSteps[4];                 /* 0x01A */
    u8 actionIndex;                     /* 0x022  which spell, item or blow */
    u8 actionKind;                      /* 0x023  the command it belongs to */
    u8 pulseTimer;                      /* 0x024 */
    u8 displayFlags;                    /* 0x025 */
    u8 scriptIdle;                      /* 0x026  1 when no action script plays */
    u8 modelFlags;                      /* 0x027 */
    u8 red, green, blue;                /* 0x028 */
    u8 bones[0x10];                     /* 0x02B  parts that effects aim at; 0 is the middle, 11 and 12 the feet */
    u8 scriptActive;                    /* 0x03B */
    u8 scriptPlace;                     /* 0x03C  the next byte of its script */
    u8 scriptWait;                      /* 0x03D */
    u8 requestFlags;                    /* 0x03E */
    u8 partFlags[0x35];                 /* 0x03F */
    s32 animationPlace;                 /* 0x074 */
    s32 *partModels[50];                /* 0x078 */
    Node root;                          /* 0x140 */
    Node parts[50];                     /* 0x174 */
} ActorState;                           /* 0xB9C bytes */

/* What the pictures keep of a unit beside its model. */
typedef struct {
    s32 statuses;                       /* 0x00 */
    u16 unk04[4];                       /* 0x04 */
    u16 flags;                          /* 0x0C */
    s16 unk0E[15];                      /* 0x0E */
    s16 restTurn;                       /* 0x2C  the turn it goes back to */
    u16 textureScroll;                  /* 0x2E  how far its picture is moved, x and then y */
    s16 cameraLift;                          /* 0x30 */
    u8 modelSlot;                       /* 0x32 */
    u8 speedState;                      /* 0x33 */
    u8 textureScrollRun;                /* 0x34  the number of the picture script that may play */
    u8 unk35[3];                        /* 0x35 */
    s16 scaleX, scaleY, scaleZ;         /* 0x38 */
    s16 actionArgument;                 /* 0x3E */
    Node number;                        /* 0x40 */
} ActorLook;                            /* 0x74 bytes */

/* A weapon in a unit's hand. */
typedef struct {
    s32 animationPlace;                 /* 0x00 */
    s32 *models[1];                     /* 0x04 */
    Node parts[1];                      /* 0x08 */
    s16 partCount;                      /* 0x3C */
    u8 partFlags[2];                    /* 0x3E */
} WeaponModel;                          /* 0x40 bytes */

/* A small task of the effects. These names are the ones a hit gives its values. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 value;                          /* 0x06  the damage record, or how a unit vanishes, or a delay */
    s16 target;                         /* 0x08 */
    s16 amount;                         /* 0x0A */
    s16 attacker;                       /* 0x0C */
    s16 hitFlags;                       /* 0x0E  2: a critical hit */
    s32 sound;                          /* 0x10  -1: none */
    s32 hitMark;                        /* 0x14  the low byte 255: none */
    u8 silent;                          /* 0x18  1: no number is shown */
    u8 eventNumber;                     /* 0x19 */
    u8 unk1A[6];                        /* 0x1A */
} EffectTask;                           /* 0x20 bytes */

/* A small task that moves a unit. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 phase;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 stepY;                          /* 0x06 */
    s16 actor;                          /* 0x08 */
    s16 otherActor;                     /* 0x0A  the unit it goes to; for the plain moves a step */
    s16 stepX;                          /* 0x0C */
    s16 stepZ;                          /* 0x0E */
    s32 fromY;                          /* 0x10  for a hop the number of its curve */
    s32 toY;                            /* 0x14 */
    u8 delay;                           /* 0x18 */
    u8 heightFrames;                    /* 0x19  how long the rise or the drop takes */
    u8 moveFrames;                      /* 0x1A */
    u8 unk1B[5];                        /* 0x1B */
} ActorTask;                            /* 0x20 bytes */

/* A small task that draws, or that waits to start something. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 value;                          /* 0x06  what it starts: a unit, a mark or a sound */
    s16 target;                         /* 0x08 */
    s16 eventNumber;                    /* 0x0A */
    s16 unk0C;                          /* 0x0C */
    s16 amount;                         /* 0x0E */
    s32 subject;                        /* 0x10  a unit, or the script it follows */
    s32 hitMark;                        /* 0x14 */
    u8 scriptPlace;                     /* 0x18 */
    u8 unk19[7];                        /* 0x19 */
} DrawTask;                             /* 0x20 bytes */

/* A unit's place on the screen: as shown, and as worked out for the next picture. */
typedef struct {
    s16 screenX, screenY;               /* 0x0 */
    s16 markX, markY;                   /* 0x4 */
} ScreenPlace;

/* Where a unit stands as the battle begins. */
typedef struct {
    s16 x, y, z;                        /* 0x0 */
} StartPlace;

/* Where an effect's program lies on the disc. */
typedef struct {
    s32 sector;                         /* 0x0 */
    s32 size;                           /* 0x4 */
} EffectFile;

/* What an effect tells the battle: which unit is hit now, and where its number stands. */
typedef struct {
    s16 unit;                           /* 0x00 */
    s16 unk02;                          /* 0x02 */
    s32 x, y, z;                        /* 0x04 */
    s16 number;                         /* 0x10 */
    s16 unk12;                          /* 0x12 */
} EffectMessage;                        /* 0x14 bytes */

/* A model and what it is drawn with. */
typedef struct {
    s32 *model;                         /* 0x0 */
    s32 flags;                          /* 0x4 */
    s16 textureScroll;                  /* 0x8 */
    s16 fade;                           /* 0xA */
    u16 texturePage;                    /* 0xC */
    u16 palette;                        /* 0xE */
} ModelDrawRequest;

/* What one picture of the battle is drawn with. */
typedef struct {
    DRAWENV drawing;                    /* 0x0000 */
    DISPENV display;                    /* 0x005C */
    u32 depths[0x1000];                 /* 0x0070 */
    u32 layers[0x20];                   /* 0x4070 */
} BattleFrame;

extern void *battle_packet_pointer;
extern u8 actingActor;
extern s16 actionTargets;
extern s16 current_effect_task;
extern s16 currentActorTask;
extern s16 currentDrawTask;
extern u8 attackedActor;
extern u8 severalTargets;
extern u8 singleTargetActor;
extern Node battle_camera_matrix;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern ActorLook actorLooks[];
extern WeaponModel actor_weapons[];
extern ScreenPlace actorScreenPlaces[];
extern StartPlace actorStartPlaces[];
extern EffectTask effect_tasks[];
extern ActorTask actorTasks[];
extern DrawTask drawTasks[];

/* Sony's library. */
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *RotMatrixZ(s32 angle, MATRIX *m);
extern MATRIX *TransposeMatrix(MATRIX *from, MATRIX *to);
extern MATRIX *MulMatrix(MATRIX *m, MATRIX *by);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *result);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *result);
extern s32 VectorNormal(VECTOR *v, VECTOR *result);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern s32 RotTransPers(SVECTOR *v, DVECTOR *screen, s32 *cue, s32 *flag);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s32 *screenA, s32 *screenB, s32 *screenC,
                       s32 *screenD, s32 *cue, s32 *flag);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void AddPrim(void *order, void *packet);

/* The rest of the battle. */
extern void CheckEffectThread(void);
extern void PlayBattleSoundAtActor(u16 sound, s16 unit, s32 side);
extern s32 StartEffectTask(Task task);
extern s32 StartActorTask(Task task);
extern s32 StartDrawTask(Task task);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);

/* These files. */
extern void ResetActorOwnScale(s16 actor);
extern void StartActorDeathVanish(s16 actor, u8 kind);
extern void UpdateGaugesTask(void);
extern void StartHitReaction(void);
extern void ReturnActorTask(void);
extern void StartActionEffect(u8 actor);
extern void ImageQueueLoad(RECT *area, void *picture);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void GetActorBonePosition(s32 unit, s32 bone, SVECTOR *place);
extern void MakeMatrixRelative(MATRIX *base, MATRIX *m, MATRIX *result);
extern MATRIX *PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *m);
extern void StartHitMark(s32 unit, s32 mark);
extern EffectMessage *NewEffectMessage(s32 kind);
extern SVECTOR *GetTargetsCentre(s32 targets, SVECTOR *place);
extern void StartHitMessages(s32 targets, s32 delay, s32 pause);
extern s32 DivideColourChannels(s32 colour, s32 divisor);

#endif

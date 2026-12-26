/* The records of the battle's picture: the actors as they are drawn, their models, tasks and places.
 * battle_rules.h holds those of the rules. */
#ifndef BATTLE_3_H
#define BATTLE_3_H

#define ENEMY_KINDS 3
#define NO_MODEL 200
#define FROG 6
#define FULL_SIZE 0x1000
#define HALF_TURN 0x800

/* Names for places that battle_rules.h leaves open. */
#define resultFlags unk210[2]           /* ActionWork 0x218  1: the attack misses */
#define targetStatus unk210[6]          /* ActionWork 0x228  the statuses the target has */
#define elementResult unk210[8]         /* ActionWork 0x230  how the target takes the elements */
#define facingFlags unk210[9]           /* ActionWork 0x234  1: hit from behind, 2: a hit turns the target */
#define weaponModel unk408[9]           /* Member 0x411  low half: the model in the character's file */

/* The bits of ActorState.displayFlags. */
#define HIDDEN 0x04
#define NO_SHADOW 0x10
#define REMOVED 0x40
#define DRAWN 0x80

/* The bits of ActorState.requestFlags. */
#define RESTART_SCRIPT 0x01
#define FADE_OUT 0x02
#define FADE_IN 0x04
#define SHOW_STATUSES 0x20

/* The bit of ActorState.renderFlags. */
#define SEE_THROUGH 0x08

/* The bit of ActorState.modelFlags. */
#define HAS_WEAPON 0x80

/* Fast RAM that the picture's routines use as they go. */
#define battleWorkA (*(s32 *)0x1F800000)
#define battleWorkB (*(s32 *)0x1F800004)
#define battleWorkC (*(s32 *)0x1F800008)

/* A list of files on the disc has two numbers for each: its sector and its size. */
#define DISC_FILE(list, number) (list)[(number) * 2], (list)[(number) * 2 + 1]

/* A matrix with the turn and the place it is made from, and the matrix it hangs on. */
typedef struct MotionNode {
    MATRIX matrix;                      /* 0x00 */
    SVECTOR turn;                       /* 0x20 */
    SVECTOR place;                      /* 0x28 */
    struct MotionNode *parent;          /* 0x30 */
} MotionNode;

#define PARTS 50
#define MARKS 49                        /* the last node of an actor carries the marks above it */

/* An actor of the battle as it is drawn. */
typedef struct {
    s16 modelId;                        /* 0x000 */
    s16 actionScript;                   /* 0x002 */
    s16 hurtScript;                     /* 0x004 */
    s16 scale;                          /* 0x006 */
    u16 shadowScaleX;                   /* 0x008 */
    u16 shadowScaleZ;                   /* 0x00A */
    s16 shadowOffsetZ;                  /* 0x00C */
    s16 unk00E;                         /* 0x00E */
    s16 partCount;                      /* 0x010 */
    s16 bodyRadius;                     /* 0x012 */
    s16 transparency;                   /* 0x014  0 solid, 0x1000 cannot be seen */
    s16 slotOffset;                     /* 0x016  192 apart for the actors; purpose not known */
    s16 homeFacing;                     /* 0x018 */
    s16 unk01A[4];                      /* 0x01A */
    u8 actionIndex;                     /* 0x022 */
    u8 actionKind;                      /* 0x023 */
    u8 pulseTimer;                      /* 0x024 */
    u8 displayFlags;                    /* 0x025 */
    u8 scriptIdle;                      /* 0x026  1 when no action script plays */
    u8 modelFlags;                      /* 0x027 */
    u8 red;                             /* 0x028  the colour added to it */
    u8 green;                           /* 0x029 */
    u8 blue;                            /* 0x02A */
    u8 effectParts[16];                 /* 0x02B  body parts that effects hang on */
    u8 unk03B[3];                       /* 0x03B */
    u8 requestFlags;                    /* 0x03E */
    u8 renderFlags[57];                 /* 0x03F  one for each part */
    void *partModels[PARTS];            /* 0x078 */
    MotionNode root;                    /* 0x140 */
    MotionNode parts[PARTS];            /* 0x174 */
} ActorState;

/* What the picture keeps of an actor beside it. */
typedef struct {
    s32 statuses;                       /* 0x00  as they are shown */
    u16 cameraFactors[4];               /* 0x04 */
    u16 flags;                          /* 0x0C  1 hangs on another, 8 plays its reaction, 0x20 has its own size */
    u16 cameraPlaces[6];                /* 0x0E */
    u16 cameraTargets[6];               /* 0x1A */
    s16 height;                         /* 0x26 */
    s16 jumpHeight;                          /* 0x28 */
    s16 countdownHeight;                /* 0x2A */
    s16 restTurn;                       /* 0x2C */
    u16 textureScroll;                  /* 0x2E */
    s16 cameraLift;                          /* 0x30 */
    u8 modelSlot;                       /* 0x32 */
    u8 speedState;                      /* 0x33 */
    u8 textureScrollRun;                /* 0x34 */
    u8 fading;                          /* 0x35 */
    u8 unk36;                           /* 0x36 */
    u8 textureScrollOn;                 /* 0x37 */
    s16 scaleX;                         /* 0x38 */
    s16 scaleY;                         /* 0x3A */
    s16 scaleZ;                         /* 0x3C */
    s16 actionArgument;                 /* 0x3E */
    u8 unk40[0x34];                     /* 0x40 */
} ActorLook;

/* An actor's weapon. */
typedef struct {
    s16 partCount;                      /* 0x0 */
    u8 renderFlags[10];                 /* 0x2 */
} WeaponParts;

typedef struct {
    MotionNode node;                    /* 0x00 */
    WeaponParts parts;                  /* 0x34 */
} ActorWeapon;

/* What a model file says about its actor. */
typedef struct {
    s16 modelNumber;                    /* 0x000 */
    u8 modelFlags;                      /* 0x002 */
    u8 unk003;                          /* 0x003 */
    s16 bodyRadius;                     /* 0x004 */
    u16 shadowScaleX;                   /* 0x006 */
    u16 shadowScaleZ;                   /* 0x008 */
    s16 shadowOffsetZ;                  /* 0x00A */
    s16 height;                         /* 0x00C */
    s16 jumpHeight;                         /* 0x00E */
    s16 countdownHeight;                /* 0x010 */
    u8 effectParts[16];                 /* 0x012 */
    s32 textures[8];                      /* 0x024  offsets, addresses once the file is taken in */
    u16 cameraFactors[4];               /* 0x044 */
    u16 cameraPlaces[6];                /* 0x04C */
    u16 cameraTargets[6];               /* 0x058 */
    s16 cameraLift;                         /* 0x064 */
    s32 scripts[74];                    /* 0x068  offsets, addresses once the file is taken in */
} ModelHeader;

#define PARTY_SCRIPTS 74
#define ENEMY_SCRIPTS 32

/* A model in memory. It begins with the offsets of its parts. */
typedef struct {
    s32 count;                          /* 0x0 */
    s32 skeleton;                       /* 0x4 */
    s32 header;                         /* 0x8  an address once the file is taken in */
    s32 parts[1];                       /* 0xC */
} ModelFile;

/* An enemy as the picture uses it. */
typedef struct {
    s16 modelIndex;                     /* 0x0  -1: nobody */
    s16 x, y, z;                        /* 0x2 */
    s32 startFlags;                     /* 0x8  1 is seen from the start, 4 is drawn at all */
} PicturePlace;

/* The enemies of the formation, as they are shown. */
typedef struct {
    u8 kindCount;                       /* 0x00 */
    s32 modelNumbers[ENEMY_KINDS];      /* 0x04  -1: no such kind */
    u8 enemyCount;                      /* 0x10 */
    PicturePlace places[ENEMIES];       /* 0x14 */
} FormationShown;

typedef struct { s16 x, y, z; } Place;

/* A task that moves or fades an actor. */
typedef struct {
    s16 state;                          /* 0x00  -1: it is over */
    s16 unk02;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 value0;                         /* 0x06  in a fade the actor */
    s16 redStep;                        /* 0x08 */
    s16 greenStep;                      /* 0x0A */
    s16 blueStep;                       /* 0x0C */
    s16 fadeStep;                       /* 0x0E */
    u8 unk10[0x10];                     /* 0x10 */
} ActorTask;

typedef struct {
    s16 state;                          /* 0x00  -1: it is over */
    s16 frame;                          /* 0x02 */
    s16 x;                              /* 0x04 */
    s16 y;                              /* 0x06 */
    u8 unk08[0x18];                     /* 0x08 */
} EffectTask;

/* What one picture of the battle is drawn from. The lists are drawn one after the other. */
typedef struct {
    u8 areas[0x70];                     /* 0x0000  where it is drawn and shown */
    u32 scene[4096];                    /* 0x0070  by depth */
    u32 list4070[2];                    /* 0x4070 */
    u32 modes[2];                       /* 0x4078 */
    u32 list4080[9];                    /* 0x4080 */
    u32 list40A4[16];                   /* 0x40A4 */
    u32 top[2];                         /* 0x40E4 */
    u32 list40EC[2];                    /* 0x40EC */
} PictureBuffer;

extern ActorState battleModels[];
extern ActorLook actorLooks[];
extern ActorWeapon actorWeapons[];
extern u8 partyWeaponModels[][0x100C];
extern ModelFile *loadedModels[];
extern MotionNode battle_camera_matrix;
extern Place actorStartPlaces[];
extern ActorTask actorTasks[];
extern EffectTask effect_tasks[];
extern s32 loadedModelNumbers[];
extern FormationShown formationShown;
extern u8 shownFormation;
extern u8 animRecordPlace;
extern u8 actingActor;
extern u8 actorIdleAnimations[];
extern s16 battleViewDistance;
extern u8 battleShowState;
extern u8 battleModelsReady;
extern u8 effectLoadRunning;
extern u8 openingMovement;
extern u8 battleShowIdle;
extern u8 actorFadeFrames;
extern BattleRequest battleRequest;

extern void DiscReadPacked(s32 sector, s32 size, void *to, void (*done)(void));
extern void MemoryCopyFast(void *to, void *from, s32 size);
extern void SetMatrixParent(MotionNode *parent, MotionNode *node);
extern void StartRecordCamera(void);
extern void StartDrawTask(void (*task)(void));
extern s32 StartEffectTask(void (*task)(void));
extern s32 StartActorTask(void (*task)(void));
extern void SetActorPicturePlace(s16 actor, s16 texture);
extern void ResetActorMatrices(s16 actor, s32 skeleton, s32 enemy);
extern void SetupWeaponSkeleton(WeaponParts *parts, void *model, s32 actor);
extern void EffectTexturesLoad(u8 *texture, s16 page, s16 x, s16 y);
extern void KeepActorPalettes(u8 *texture, s32 actor);

extern void SetBattleMenuBackground(void);
extern void OpenBattleMenuAtStart(void);
extern void LoadStageAndCameras(void);
extern void LoadEnemyModels(void);
extern void StartLoadingPartyModels(void);
extern void PrepareEnemyActors(void);
extern void PreparePartyActors(void);
extern void ResetBattleShow(void);
extern void ReadBattleFormation(void);
extern void SetupStageMatrices(void);
extern void PlacePartyActorsAtStart(void);
extern void LoadPlayerActorData(u8 actor);
extern void PlaceEnemyActorsAtStart(void);
extern void LoadEnemyActorData(u8 actor);
extern void PutEnemiesAtPlaces(void);
extern void ResetActorPlace(u8 actor);
extern void ReadMemberWeaponModel(s32 member);
extern s32 UnpackEnemyModel(s32 kind);
extern void LoadEnemyTextures(s32 kind);
extern void FinishPartyModel(s32 member);
extern void ResetActorLooks(s32 from, s32 to);
extern void CheckEffectThread(void);
extern void DrawBattleShowFrame(void);

#endif

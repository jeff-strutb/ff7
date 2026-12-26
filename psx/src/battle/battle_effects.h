/* The records behind what a battle shows beside the plain picture: status looks, hit numbers, the ways units vanish,
 * covers of the screen, summons and the scripts that move the units. */
#ifndef BATTLE_EFFECTS_H
#define BATTLE_EFFECTS_H

#include "ff7.h"
#include "battle_rules.h"

/* A unit number that stands for the middle of everybody aimed at. */
#define ALL_TARGETS 15
/* The place among the units that only a summon uses. */
#define SUMMON_PLACE 3
/* The part of every unit that is the mark of the one whose turn it is. */
#define TURN_MARK 49

/* Values in fast RAM that routines hand to each other. */
#define WORK_A (*(s32 *)0x1F800000)
#define WORK_B (*(s32 *)0x1F800004)
#define WORK_C (*(s32 *)0x1F800008)
#define WORK_D (*(s32 *)0x1F80000C)
#define WORK_E (*(s32 *)0x1F800010)
#define WORK_F (*(s32 *)0x1F800014)
#define WORK_G (*(s32 *)0x1F800018)
#define WORK_H (*(s32 *)0x1F80001C)

/* actorLooks[].flags */
#define LOOK_HANGS_ON_UNIT 0x01
#define LOOK_PARTS_STILL 0x02
#define LOOK_GIVEN_SCRIPT 0x04
#define LOOK_REACTS 0x08
#define LOOK_LAST_HIT 0x10
#define LOOK_OWN_SCALE 0x20
#define LOOK_FROG 0x40
#define LOOK_SMALL 0x80

/* actorLooks[].speedState */
#define SPEED_NORMAL 0
#define SPEED_FAST 1
#define SPEED_SLOW 2
#define SPEED_STOPPED 3

/* battleModels[].displayFlags */
#define SHOW_NO_TURN_MARK 0x01
#define SHOW_HALTED 0x02
#define SHOW_HIDDEN 0x04
#define SHOW_PULSE 0x08
#define SHOW_NO_SHADOW 0x10
#define SHOW_REMOVED 0x40
#define SHOW_IN_USE 0x80

/* battleModels[].requestFlags */
#define ASK_RESTART 0x01
#define ASK_FADE_OUT 0x02
#define ASK_FADE_IN 0x04
#define ASK_STATUSES 0x20

/* The states of a unit, as the rules count them. */
#define STATUS_NEAR_DEATH 0x2
#define STATUS_SLEEP 0x4
#define STATUS_POISON 0x8
#define STATUS_CONFUSION 0x40
#define STATUS_SILENCE 0x80
#define STATUS_HASTE 0x100
#define STATUS_SLOW 0x200
#define STATUS_STOP 0x400
#define STATUS_FROG 0x800
#define STATUS_SMALL 0x1000
#define STATUS_SLOW_NUMB 0x2000
#define STATUS_STONE 0x4000
#define STATUS_REGEN 0x8000
#define STATUS_DEATH_SENTENCE 0x200000
#define STATUS_MANIPULATE 0x400000
#define STATUS_BERSERK 0x800000
#define STATUS_PEERLESS 0x1000000
#define STATUS_PARALYSIS 0x2000000
#define STATUS_DARKNESS 0x4000000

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
    s16 shadowOffsetZ;                  /* 0x00C  -1: the shadow stays in the middle */
    s16 animation;                      /* 0x00E  the movement of the parts that plays */
    s16 partCount;                      /* 0x010 */
    s16 bodyRadius;                     /* 0x012 */
    s16 transparency;                   /* 0x014  0 solid, 0x1000 invisible */
    s16 slotOffset;                     /* 0x016  the palette's row by the place in the party */
    s16 homeFacing;                     /* 0x018  which way it stands when nothing happens */
    u16 scriptSteps[4];                 /* 0x01A  distances a script works with */
    u8 actionIndex;                     /* 0x022 */
    u8 actionKind;                      /* 0x023 */
    u8 pulseTimer;                      /* 0x024 */
    u8 displayFlags;                    /* 0x025 */
    u8 scriptIdle;                      /* 0x026  1 when no action script plays */
    u8 modelFlags;                      /* 0x027  0x80: has a weapon */
    u8 red, green, blue;                /* 0x028  the colour added to the unit */
    u8 bones[0x10];                     /* 0x02B  parts that effects and the camera aim at; the first is the middle */
    u8 scriptActive;                    /* 0x03B */
    u8 scriptPlace;                     /* 0x03C  the next byte of its script */
    u8 scriptWait;                      /* 0x03D  pictures a script still waits */
    u8 requestFlags;                    /* 0x03E */
    u8 partFlags[0x35];                 /* 0x03F */
    s32 animationPlace;                 /* 0x074  how far the movement of the parts has been read */
    s32 *partModels[50];                /* 0x078 */
    Node root;                          /* 0x140 */
    Node parts[50];                     /* 0x174 */
} ActorState;                           /* 0xB9C bytes */

typedef struct {
    s16 eyeX, eyeY, eyeZ;               /* 0x0 */
    s16 targetX, targetY, targetZ;      /* 0x6 */
} CameraShot;

/* What the pictures keep of a unit beside its model. */
typedef struct {
    s32 statuses;                       /* 0x00 */
    u16 cameraScaleX;                   /* 0x04  how far the camera stays away from it, 0x100 is 1 */
    u16 cameraScaleY;                   /* 0x06 */
    u16 cameraScaleZ;                   /* 0x08 */
    s16 cameraScaleSpare;                          /* 0x0A */
    u16 flags;                          /* 0x0C */
    CameraShot views[2];                /* 0x0E  from where the camera looks at it, beside its place */
    s16 height;                         /* 0x26 */
    s16 jumpHeight;                          /* 0x28 */
    s16 pictureHeight;                  /* 0x2A  where the status picture and the countdown stand */
    s16 restTurn;                       /* 0x2C */
    u16 textureScroll;                  /* 0x2E */
    s16 cameraLift;                     /* 0x30 */
    u8 modelSlot;                       /* 0x32  its place in the list of loaded models */
    u8 speedState;                      /* 0x33 */
    u8 textureScrollRun;                /* 0x34 */
    u8 fading;                          /* 0x35 */
    u8 framesPlayed;                    /* 0x36  pictures of the movement that plays */
    u8 unk37;                           /* 0x37 */
    s16 scaleX, scaleY, scaleZ;         /* 0x38 */
    u8 unk3E[2];                        /* 0x3E */
    Node number;                        /* 0x40  where a hit's number stands */
} ActorLook;                            /* 0x74 bytes */

/* A weapon in a unit's hand. */
typedef struct {
    s32 animationPlace;                 /* 0x00 */
    s32 *models[1];                     /* 0x04 */
    Node parts[1];                      /* 0x08 */
    s16 partCount;                      /* 0x3C */
    u8 partFlags[2];                    /* 0x3E */
} WeaponModel;                          /* 0x40 bytes */

/* A small task of the effects. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s16 x;                              /* 0x04  most often the pictures left */
    s16 y;                              /* 0x06 */
    s16 z;                              /* 0x08  most often the unit */
    s16 valueA;                         /* 0x0A */
    s16 stepX, stepY;                   /* 0x0C */
    s32 stepZ;                          /* 0x10 */
    s32 valueC;                         /* 0x14 */
    u8 valueD;                          /* 0x18 */
    u8 eventNumber;                     /* 0x19 */
    u8 unk1A[6];                        /* 0x1A */
} EffectTask;                           /* 0x20 bytes */

/* A small task that moves or fades a unit. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 value0;                         /* 0x06 */
    s16 actor;                          /* 0x08 */
    s16 from;                           /* 0x0A */
    s16 to;                             /* 0x0C */
    s16 step;                           /* 0x0E */
    u8 unk10[0x10];                     /* 0x10 */
} ActorTask;                            /* 0x20 bytes */

/* A small task that draws. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 actor;                          /* 0x06 */
    s16 valueA;                         /* 0x08 */
    s16 eventNumber;                    /* 0x0A */
    s16 stepX, stepY;                   /* 0x0C */
    s32 unit;                           /* 0x10 */
    s32 valueC;                         /* 0x14 */
    u8 valueD;                          /* 0x18 */
    u8 unk19[7];                        /* 0x19 */
} DrawTask;                             /* 0x20 bytes */

/* One end of the camera's line of sight, and how far the script that moves it has come. */
typedef struct {
    s16 x, y, z, pad;                   /* 0x0 */
    u16 at;                             /* 0x8  the next byte of the script; 255: start again */
    u16 wait;                           /* 0xA */
    u8 smooth;                          /* 0xC */
    u8 steady;                          /* 0xD */
} CameraEnd;                            /* 0xE bytes */

/* A unit's place on the screen: as shown, and as worked out for the next picture. */
typedef struct {
    s16 screenX, screenY;               /* 0x0 */
    s16 markX, markY;                   /* 0x4 */
} ScreenPlace;

/* Where a unit stands as the battle begins. */
typedef struct {
    s16 x, y, z;                        /* 0x0 */
} StartPlace;

/* A model and what it is drawn with. */
typedef struct {
    s32 *model;                         /* 0x0 */
    s32 flags;                          /* 0x4 */
    s16 textureScroll;                  /* 0x8 */
    s16 fade;                           /* 0xA */
    u16 texturePage;                    /* 0xC */
    u16 palette;                        /* 0xE */
} ModelDrawRequest;
#define DRAW_REQUEST ((ModelDrawRequest *)0x1F800020)

/* What one picture of the battle is drawn with. */
typedef struct {
    DRAWENV drawing;                    /* 0x0000 */
    DISPENV display;                    /* 0x005C */
    u32 depths[0x1000];                 /* 0x0070 */
    u32 layers[0x20];                   /* 0x4070  drawn before and after what has a depth */
} BattleFrame;

/* The half of a loaded model that its file does not start with. */
typedef struct {
    u8 unk00[0x24];                     /* 0x00 */
    s32 textures[8];                    /* 0x24  textures that a script can let run */
    u8 unk44[0x24];                     /* 0x44 */
    u8 *scripts[1];                     /* 0x68 */
} ModelHeader;

/* A loaded model. */
typedef struct {
    s32 count;                          /* 0x0 */
    s32 skeleton;                       /* 0x4 */
    ModelHeader *header;                /* 0x8 */
    s32 *parts[1];                      /* 0xC */
} ModelFile;

extern void *battle_packet_pointer;
extern u8 actingActor;
extern s16 actionTargets;
extern s16 current_effect_task;
extern s16 currentActorTask;
extern s16 currentDrawTask;
extern Node battle_camera_matrix;
extern Node stagePartMatrices[];
extern MATRIX stageViewMatrix;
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
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern s32 RotTransPers(SVECTOR *v, s32 *screen, s32 *cue, s32 *flag);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s32 *screenA, s32 *screenB, s32 *screenC,
                       s32 *screenD, s32 *cue, s32 *flag);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern s32 ratan2(s32 y, s32 x);
extern s32 SquareRoot0(s32 square);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern void SetDrawMode(DR_MODE *mode, s32 onScreen, s32 dither, s32 page, RECT *window);
extern void SetPolyFT4(POLY_FT4 *poly);
extern void SetPolyF4(POLY_F4 *poly);
extern void SetPolyG4(POLY_G4 *poly);
extern void SetLineG2(LINE_G2 *line);
extern void SetSprt(SPRT *sprite);
extern s32 RotTransPers4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s32 *screenA, s32 *screenB, s32 *screenC,
                         s32 *screenD, s32 *cue, s32 *flag);
extern void SetSemiTrans(void *packet, s32 on);
extern void SetDispMask(s32 on);
extern s32 LoadImage(RECT *place, void *from);
extern s32 StoreImage(RECT *place, void *to);

/* The rest of the battle. */
extern s32 AiRandomWord(void);
extern void LoadPlayerActorData(u8 unit);
extern void LoadEnemyActorData(s32 unit);
extern void ResetActorPlace(u8 unit);
extern void MakeActorTransparent(s32 unit);
extern void CheckEffectThread(void);
extern void ApplyChildMatrix(Node *node);
extern void SetMatrixParent(Node *parent, Node *child);
extern s32 StartEffectTask(Task task);
extern s32 StartActorTask(Task task);
extern s32 StartDrawTask(Task task);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void GetActorBonePosition(s32 unit, s32 bone, SVECTOR *place);
extern void GetTargetsCentre(s32 targets, SVECTOR *place);
extern s16 GetBattleWindowState(s32 window);
extern void RunSoundCommand(void);

/* These files. */
extern void *DrawBattleTexturePiece(u32 *order, s16 x, s16 y, s16 u, s16 v, s16 width, s16 height, s32 kind);
extern void DrawHitNumber(s16 x, s16 y, s16 number, s16 bounce, s16 kind);
extern u8 GetHitNumberDigits(s16 number, s16 *digits);
extern void PlayVanishSound(u8 unit, s16 sound, u8 wanted);
extern void *AddScreenColour(u8 red, u8 green, u8 blue);
extern void UpdateActorFrogForm(u8 unit);
extern void UpdateActorSmallForm(u8 unit);
extern void ScaleActorDrawTask(void);
extern void ScaleActorTask(void);
extern void QueueBattleMessage(s16 text, u8 wait, u8 time, s16 sound);
extern s32 GetMessageFrames(void);

#endif

/* The records of the battle's pictures: how a unit looks, the lists of small tasks, the camera and the stage. */
#ifndef BATTLE_PICTURES_H
#define BATTLE_PICTURES_H

#include "ff7.h"
#include "battle_rules.h"

#define EFFECT_TASKS 100
#define ACTOR_TASKS 10
#define DRAW_TASKS 60
#define CAMERA_TASKS 16
#define CAMERA_SCRIPTS 3

/* Values in fast RAM that the camera and the drawing hand to the routines they call. */
#define WORK_A (*(s32 *)0x1F800000)
#define WORK_B (*(s32 *)0x1F800004)
#define WORK_C (*(s32 *)0x1F800008)
#define WORK_D (*(s32 *)0x1F80000C)
#define WORK_E (*(s32 *)0x1F800010)
#define WORK_F (*(s32 *)0x1F800014)
#define WORK_G (*(s32 *)0x1F800018)
#define WORK_H (*(s32 *)0x1F80001C)
#define WORK_SCALE ((VECTOR *)0x1F800000)

/* actorLooks[].flags */
#define LOOK_LAST_HIT 0x10
#define LOOK_OWN_SCALE 0x20

/* battleModels[].displayFlags */
#define SHOW_HALTED 0x02
#define SHOW_HIDDEN 0x04
#define SHOW_NO_SHADOW 0x10
#define SHOW_REMOVED 0x40
#define SHOW_IN_USE 0x80

/* battleModels[].requestFlags */
#define ASK_RESTART 0x01
#define ASK_STATUSES 0x20

/* ModelDrawRequest.flags */
#define DRAW_HALF_CLEAR 0x08
#define DRAW_OWN_SHADE 0x80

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
    s16 unk00E;                         /* 0x00E */
    s16 partCount;                      /* 0x010 */
    s16 bodyRadius;                     /* 0x012 */
    s16 transparency;                   /* 0x014  0 solid, 0x1000 invisible */
    s16 slotOffset;                     /* 0x016  the palette's row by the place in the party */
    u8 unk018[0xA];                     /* 0x018 */
    u8 actionIndex;                     /* 0x022 */
    u8 actionKind;                      /* 0x023 */
    s8 pulseTimer;                      /* 0x024 */
    u8 displayFlags;                    /* 0x025 */
    u8 scriptIdle;                      /* 0x026  1 when no action script plays */
    u8 modelFlags;                      /* 0x027  0x80: has a weapon */
    u8 red, green, blue;                /* 0x028  the colour added to the unit */
    u8 bones[0x10];                     /* 0x02B  parts that effects and the camera aim at; the first is the middle */
    u8 unk03B[3];                       /* 0x03B */
    u8 requestFlags;                    /* 0x03E */
    u8 partFlags[0x35];                 /* 0x03F */
    s32 unk074;                         /* 0x074 */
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
    u8 unk04[8];                        /* 0x04 */
    u16 flags;                          /* 0x0C */
    CameraShot views[2];                /* 0x0E  from where the camera looks at it, beside its place */
    s16 height;                         /* 0x26 */
    u8 jumpHeight[6];                        /* 0x28 */
    u16 textureScroll;                  /* 0x2E */
    s16 cameraLift;                          /* 0x30 */
    u8 modelSlot;                       /* 0x32  its place in the list of loaded models */
    u8 unk33[5];                        /* 0x33 */
    s16 scaleX, scaleY, scaleZ;         /* 0x38 */
    u8 unk3E[0x36];                     /* 0x3E */
} ActorLook;                            /* 0x74 bytes */

/* A weapon in a unit's hand. */
typedef struct {
    s32 unk00;                          /* 0x00 */
    s32 *models[1];                     /* 0x04 */
    Node parts[1];                      /* 0x08 */
    s16 partCount;                      /* 0x3C */
    u8 partFlags[2];                    /* 0x3E */
} WeaponModel;                          /* 0x40 bytes */

/* A small task of the effects, of the units' movements or of the drawing. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task; at the start the task that made it */
    s16 frame;                          /* 0x02 */
    s16 x, y, z;                        /* 0x04 */
    s16 valueA;                         /* 0x0A */
    s16 stepX, stepY;                   /* 0x0C */
    s32 stepZ;                          /* 0x10 */
    s32 valueC;                         /* 0x14 */
    u8 valueD;                          /* 0x18 */
    u8 eventNumber;                     /* 0x19 */
    u8 unk1A[6];                        /* 0x1A */
} EffectTask;                           /* 0x20 bytes */

/* The tasks of the camera. All begin with the same three values. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 phase;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 toX, toY, toZ;                  /* 0x06 */
    s16 fromX, fromY, fromZ;            /* 0x0C */
    s16 script;                         /* 0x12 */
    u8 unk14[0x14];                     /* 0x14 */
} CameraMove;

typedef struct {
    s16 state, phase, framesLeft;       /* 0x00 */
    s16 heightStep;                     /* 0x06 */
    s16 angleStep;                      /* 0x08 */
    s16 radius;                         /* 0x0A */
    s16 angle;                          /* 0x0C */
    s16 radiusStep;                     /* 0x0E */
    u8 unk10[8];                        /* 0x10 */
    u8 script;                          /* 0x18 */
    u8 unk19[0xF];                      /* 0x19 */
} CameraCircle;

typedef struct {
    s16 state, phase, framesLeft;       /* 0x00 */
    s16 besideZ;                        /* 0x06 */
    s16 unit;                           /* 0x08 */
    s16 bone;                           /* 0x0A */
    s16 script;                         /* 0x0C */
    s16 besideX;                        /* 0x0E */
    s32 besideY;                        /* 0x10 */
    u8 unk14[4];                        /* 0x14 */
    u8 forTarget;                       /* 0x18  1: the unit is the one aimed at */
    u8 unk19[0xF];                      /* 0x19 */
} CameraFollow;

typedef union {
    CameraMove move;
    CameraCircle circle;
    CameraFollow follow;
} CameraTask;                           /* 0x28 bytes */

/* One end of the camera's line of sight, and how far the script that moves it has come. */
typedef struct {
    s16 x, y, z, pad;                   /* 0x0 */
    u16 at;                             /* 0x8  the next byte of the script; 255: start again */
    u16 wait;                           /* 0xA */
    u8 smooth;                          /* 0xC */
    u8 steady;                          /* 0xD */
} CameraEnd;                            /* 0xE bytes */

/* What a reader of a camera script keeps in fast RAM. */
typedef struct {
    u8 running;                         /* 0x0 */
    u8 op;                              /* 0x1 */
    u8 *script;                         /* 0x4 */
    s16 value;                          /* 0x8  the new task, or a distance */
    s16 angle;                          /* 0xA */
} CameraScriptWork;
#define CAMERA_WORK ((volatile CameraScriptWork *)0x1F800020)

/* A target of the action that is shown, and what becomes of it. */
typedef struct {
    s8 unit;                            /* 0x0 */
    u8 unk1;                            /* 0x1 */
    u16 flags;                          /* 0x2 */
    s32 statuses;                       /* 0x4 */
} TargetLook;

/* A unit's place on the screen: as shown, and as worked out for the next picture. */
typedef struct {
    s16 screenX, screenY;               /* 0x0 */
    s16 markX, markY;                   /* 0x4 */
} ScreenPlace;

/* A battle's stage: the count of its parts, then where each begins. The top bit asks for half clear. */
typedef struct {
    s32 count;                          /* 0x0 */
    s32 parts[1];                       /* 0x4 */
} StageFile;

typedef struct {
    u8 kind;                            /* 0x0  which parts move, and how */
    u8 firstNear;                       /* 0x1  the parts before it belong to the ground */
} StageHeader;
#define STAGE_HEADER ((StageHeader *)(stageFile.parts[0] + (s32)&stageFile))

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
    u32 layers[0x20];                   /* 0x4070  drawn before and after what has a depth */
} BattleFrame;

/* The part of the saved game that holds the settings of the menu. */
typedef struct {
    u8 unk0[2];                         /* 0x0 */
    u16 options;                        /* 0x2  0x300: the battle camera, 0x100 is the fixed one */
} GameSettings;

/* A loaded model. */
typedef struct {
    u8 unk00[0x68];                     /* 0x00 */
    u8 *scripts[1];                     /* 0x68 */
} ModelHeader;

typedef struct {
    s32 count;                          /* 0x0 */
    s32 skeleton;                       /* 0x4 */
    ModelHeader *header;                /* 0x8 */
    s32 parts[1];                       /* 0xC */
} ModelFile;

extern void *battle_packet_pointer;
extern u8 battleShowIdle;
extern u8 picture_enemy_count;
extern u8 victoryShown;
extern u8 stage_hide_flags;
extern u8 cameraViewNumber;
extern s16 camera_script_number;
extern u8 actingActor;
extern u8 camera_scripts_halted;
extern u8 animRecordPlace;
extern u8 cameraSubject;
extern u16 victoryPosePending;
extern u16 battleEndMusicPending;
extern GameSettings game_settings;
extern s16 current_effect_task;
extern s16 currentActorTask;
extern s16 currentDrawTask;
extern s16 currentCameraTask;
extern SVECTOR camera_eye;
extern SVECTOR camera_target;
extern Node battle_camera_matrix;
extern Node stagePartMatrices[];
extern StageFile stageFile;
extern BattleFrame *battle_frame;
extern ModelFile *loadedModels[];
extern ActorState battleModels[];
extern ActorLook actorLooks[];
extern TargetLook targetLooks[];
extern ScreenPlace actorScreenPlaces[];
extern u8 effectTargetList[];
extern EffectTask effect_tasks[];
extern EffectTask actorTasks[];
extern EffectTask drawTasks[];
extern CameraTask cameraTasks[];
extern CameraEnd camera_eye_ends[];
extern CameraEnd camera_target_ends[];
extern CameraShot formationCameras[];

/* Sony's library. */
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *TransMatrix(MATRIX *m, VECTOR *v);
extern MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void SetFarColor(s32 r, s32 g, s32 b);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern s32 RotTransPers(SVECTOR *v, s32 *screen, s32 *cue, s32 *flag);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void PadStop(void);
extern s32 ResetGraph(s32 mode);
extern s32 StopCallback(void);
extern void SystemError(s32 letter, s32 number);

/* Outside these files. */
extern void MemoryCopyFast(void *to, void *from, s32 size);
extern void DiscRead(s32 sector, s32 size, void *dest, void (*done)(void));
extern void CheckEffectThread(void);
extern void CancelBattlePause(void);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void GetActorBonePosition(s32 unit, s32 bone, SVECTOR *place);
extern void RunActorScript(s32 unit, u8 **scripts, s32 *parts, ModelFile *model);

/* These files. */
extern s16 FindActionTarget(s32 unit);
extern void FillHitTask(s32 place, s32 slot);
extern void HandleEffectMessages(void);
extern void RunPartyActorScripts(void);
extern void RunEnemyActorScripts(void);
extern void ActorScreenPlacesUpdate(void);
extern void DrawBattleStage(void);
extern void QueueEnemyModels(void);
extern void DrawBattleActor(s16 unit);
extern void ApplyChildMatrix(Node *node);
extern void ScaleAndUseMatrix(Node *node, VECTOR *scale);
extern void SetMatrixParent(Node *parent, Node *child);
extern void StartRecordCamera(void);
extern void BuildBattleCameraMatrix(Node *camera, MATRIX *view, SVECTOR *eye, SVECTOR *target);
extern void StartVictoryMusic(void);
extern void StartEndMusic(void);
extern s32 StartEffectTask(Task task);
extern s32 StartCameraTask(Task task);
extern void ClearCameraTasks(void);
extern void RunEffectTasks(void);
extern void RunActorTasks(void);
extern void RunDrawTasks(void);
extern void RunCameraTasks(void);
extern void RunCameraScripts(s16 number, s16 action);
extern void ChooseBattleCamera(s16 number);

#endif

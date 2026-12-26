/* What the files event_*.c share: the field's script, the state of the entities it moves, and what the scripts change. */
#ifndef EVENT_RECORDS_H
#define EVENT_RECORDS_H

/* The script of a field. After the names come 32 places of scripts for each entity, two bytes each, low one first. */
typedef struct {
    u8 version;                     /* 0x00  2 */
    u8 revision;                    /* 0x01  5 */
    u8 entityCount;                 /* 0x02 */
    u8 modelCount;                  /* 0x03 */
    u16 textsAt;                    /* 0x04 */
    u16 musicCount;                 /* 0x06  each has a word between the names and the places of the scripts */
    u16 scale;                      /* 0x08  of the models */
    u8 unk0A[6];
    u8 author[8];                   /* 0x10 */
    u8 name[8];                     /* 0x18 */
    u8 entityNames[1][8];           /* 0x20 */
} FieldScript;

/* The field's state. 0x132 bytes. */
typedef struct {
    u8 buffer;                      /* 0x00  which of the two pictures is drawn */
    u8 request;                     /* 0x01  what the field asks the program for */
    s16 requestValue;               /* 0x02 */
    u8 unk04[0x10 - 4];
    s16 scale;                      /* 0x10  of the models, 512 is their own size */
    u8 focusSteps;                  /* 0x12 */
    u8 focusStep;                   /* 0x13 */
    u8 focusMode;                   /* 0x14 */
    u8 unk15[3];
    s16 focusFrom;                  /* 0x18 */
    s16 focusTo;                    /* 0x1A */
    u8 unk1C;
    u8 scrollMode;                  /* 0x1D */
    u8 unk1E[0x26 - 0x1E];
    s16 requestState;               /* 0x26 */
    s16 modelCount;                 /* 0x28 */
    s16 playerSlot;                 /* 0x2A */
    s16 idleAnim;                   /* 0x2C */
    s16 walkAnim;                   /* 0x2E */
    s16 runAnim;                    /* 0x30 */
    u8 playerLocked;                /* 0x32 */
    u8 animsStopped;                /* 0x33 */
    u8 menuOff;                     /* 0x34 */
    u8 clearedPart;
    u8 gatewaysOff;                 /* 0x36 */
    u8 scriptFlag;                  /* 0x37 */
    u8 mapHidden;                   /* 0x38 */
    u8 movieCameraOff;              /* 0x39 */
    u8 backgroundMovie;             /* 0x3A */
    u8 encountersOff;               /* 0x3B */
    u8 encounterTable;              /* 0x3C */
    u8 battleModeHigh;              /* 0x3D */
    s16 battleMode;                 /* 0x3E */
    s16 clearedValue;
    u8 unk42[2];
    s32 battleMusic;                /* 0x44 */
    s32 fieldMusic;                 /* 0x48 */
    u8 unk4C[0x68 - 0x4C];
    s32 keysHeld;                   /* 0x68  those of the second pad in the upper half */
    u8 unk6C[0x80 - 0x6C];
    s32 mappedKeysPressed;          /* 0x80  after the player's own settings */
    u8 unk84[0x8A - 0x84];
    u8 shakeXOn;                    /* 0x8A */
    u8 shakeXRunning;               /* 0x8B */
    u8 unk8C[2];
    s16 shakeXSize;                 /* 0x8E */
    u8 unk90[4];
    s16 shakeXSteps;                /* 0x94 */
    s16 shakeXStep;                 /* 0x96 */
    u8 shakeYOn;                    /* 0x98 */
    u8 shakeYRunning;               /* 0x99 */
    u8 unk9A[2];
    s16 shakeYSize;                 /* 0x9C */
    u8 unk9E[4];
    s16 shakeYSteps;                /* 0xA2 */
    s16 shakeYStep;                 /* 0xA4 */
    u8 unkA6[0xB2 - 0xA6];
    u8 triangleLocks[0x40];         /* 0xB2 */
    u8 tileGroupStates[0x40];       /* 0xF2 */
} FieldState;

/* One model that stands on the field. 0x84 bytes. */
typedef struct {
    s16 effectState;                /* 0x00 */
    s16 effectStep;                 /* 0x02 */
    s32 effectArgs;                 /* 0x04 */
    u8 blinkOff;                    /* 0x08 */
    u8 blinkWait;                   /* 0x09 */
    u8 unk0A[2];
    s32 x, y, z;                    /* 0x0C  20.12 */
    u8 unk18[0x36 - 0x18];
    u8 moveDirection;               /* 0x36 */
    u8 keepsFacing;                 /* 0x37 */
    u8 direction;                   /* 0x38 */
    u8 turnSteps;                   /* 0x39 */
    u8 turnStep;                    /* 0x3A */
    u8 turnMode;                    /* 0x3B */
    s16 turnFrom;                   /* 0x3C */
    s16 turnTo;                     /* 0x3E */
    s16 offsetX, offsetFromX, offsetToX;    /* 0x40 */
    s16 offsetY, offsetFromY, offsetToY;    /* 0x46 */
    s16 offsetZ, offsetFromZ, offsetToZ;    /* 0x4C */
    u16 offsetSteps;                /* 0x52 */
    u16 offsetStep;                 /* 0x54 */
    u8 offsetMode;                  /* 0x56 */
    u8 entity;                      /* 0x57 */
    u8 touched;                     /* 0x58  1 when the player walks into it */
    u8 solidOff;                    /* 0x59 */
    u8 talked;                      /* 0x5A  1 when the player speaks to it */
    u8 talkOff;                     /* 0x5B */
    u8 visible;                     /* 0x5C */
    u8 moveMode;                    /* 0x5D  0: free, 1: walk, 3: jump, 4 and 5: ladder */
    u8 anim;                        /* 0x5E */
    u8 unk5F;
    s16 animSpeed;                  /* 0x60 */
    s16 animFrame;                  /* 0x62  12.4 */
    s16 lastFrame;                  /* 0x64 */
    s16 modelNumber;                /* 0x66 */
    s16 moveRange;                  /* 0x68 */
    s16 moveState;                  /* 0x6A */
    u16 solidRadius;                /* 0x6C */
    u16 talkRadius;                 /* 0x6E */
    u16 moveSpeed;                  /* 0x70 */
    u16 triangle;                   /* 0x72 */
    u16 goalTriangle;               /* 0x74 */
    u8 unk76[2];
    s32 goalX, goalY, goalZ;        /* 0x78 */
} FieldModelState;

/* A line on the ground that starts scripts. 0x18 bytes. */
typedef struct {
    s16 startX, startY, startZ, endX, endY, endZ;
    u8 active;                      /* 0x0C */
    u8 entity;                      /* 0x0D */
    u8 touching;                    /* 0x0E  while the player is on it */
    u8 crossed;                     /* 0x0F */
    u8 pushed;                      /* 0x10  the player walks against it */
    u8 pressed;                     /* 0x11  the player presses the button at it */
    u8 entered;                     /* 0x12 */
    u8 left;                        /* 0x13 */
    u8 unk14[2];
    u8 slideOff;                    /* 0x16 */
    u8 unk17;
} FieldLine;

/* What a field's model list says of one model. */
typedef struct {
    u8 unk00[4];
    u8 model;                       /* 0x04  its place in the set */
    u8 on;                          /* 0x05 */
    u8 unk06[2];
} ModelEntry;

typedef struct {
    u16 unk00;
    u16 count;
} ModelList;

/* A model as it is drawn. 0x24 bytes. */
typedef struct {
    u8 unk00[0x1A];
    u16 animationsAt;               /* 0x1A */
    u8 *data;                       /* 0x1C */
    MATRIX *matrices;               /* 0x20 */
} Model;

typedef struct {
    u8 count;
    u8 clearedByte[3];
    Model *models;                  /* 0x04 */
} ModelSet;

/* 0x10 bytes */
typedef struct {
    u16 frameCount;                 /* 0x00 */
    u8 unk02[14];
} Animation;

/* The saved game, as far as the field's scripts use it. */
typedef struct {
    u8 unk0000[0x4F8];
    u8 partyMembers[3];             /* 0x04F8  255: an empty place */
    u8 unk04FB[0xB80 - 0x4FB];
    u32 playSeconds;                /* 0x0B80 */
    u32 countdownTime;              /* 0x0B84  in seconds */
    u8 unk0B88[0xBA4 - 0xB88];
    u8 savedVars[0x1F];             /* 0x0BA4 */
    u8 savedStartFlags;             /* 0x0BC3 */
    u8 unk0BC4[0xCAD - 0xBC4];
    u8 fieldParty[3];               /* 0x0CAD */
    u8 unk0CB0[0xEC2 - 0xCB0];
    u8 pointerSetting;              /* 0x0EC2  0: off, 1: while the player may move, 2: always */
    u8 unk0EC3[0x10A6 - 0xEC3];
    u16 availableCharacters;        /* 0x10A6  a bit for each character */
} SavedGame;

/* script_trace_choice, what the script monitor does. */
#define MONITOR_WINDOWS 1           /* writes to its windows */
#define MONITOR_PRINTS 2            /* prints each line */
#define MONITOR_ONE_ENTITY 4        /* only the entities that are marked in script_traced_entities */

/* script_run_mode, how the scripts run. */
#define EVENTS_STOPPED 4
#define EVENTS_BY_STEP 5

#define NOTHING 255                 /* no model, no line, no entity */

extern FieldState *fieldState;
extern FieldModelState *scriptModels;
extern FieldScript *fieldScript;
extern SavedGame savedGame;
extern FieldLine watch_lines[];
extern FieldModelState field_models[];
extern ModelList *model_list;
extern ModelEntry *model_entries;
extern ModelSet *model_set;

extern u8 currentEntity;
extern u8 currentOpcode;
extern s32 (*opcode_handlers[])(void);
extern u16 scriptPlace[];
extern u16 waitingScriptPlace[][8];
extern u8 script_request_state[][8];
extern u8 requestAsker[][8];
extern u8 entityScriptNumber[][8];
extern u8 entityPriority[];
extern u8 entityModel[];
extern s16 entityWait[];
extern u8 partyGatherStep[];
extern u8 entityLine[];
extern u8 script_traced_entities[];
extern u8 modelIdleAnim[];
extern u8 modelAnimState[];
extern s16 modelAnimSpeed[];
extern s16 idleAnimSpeed[];
extern s16 fieldLineCount;
extern u8 characterEntity[];
extern u8 partyGatherEntity;
extern u8 scriptLocksPlayer;
extern u8 pointerHidden;
extern u8 script_trace_choice;
extern u8 script_monitor_forced;
extern u8 script_run_mode;
extern u8 script_step_wanted;
extern u8 musicLocked;
extern u8 script_trace_line[];             /* a line of the monitor while it is put together */
extern u8 script_trace_text[];             /* a number as text */
extern u8 actor_title[];             /* "Actor:" */

void SystemError(u8 letter, s32 number);
void DebugWindowSetLine(s16 window, s16 line, u8 *text);
void DebugWindowLineColor(s16 window, s16 line, u8 color);
void DebugWindowColor(s16 window, u8 red, u8 green, u8 blue);
void TextCopyLine(u8 *to, u8 *from);
void TextAppend(u8 *to, u8 *from);
void TextHexDigit(s32 value, u8 *to);
void TextHexByte(s32 value, u8 *to);
void TextHexWord(s32 value, u8 *to);
void ScriptTracePrint(u8 *text);

#endif

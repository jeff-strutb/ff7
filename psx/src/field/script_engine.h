/* What the script files share that change the engine around the scripts: the view, the screen, the party and the
 * saved game. field_script.h has the scripts' own part. Its records show the state of the field and of a model as far
 * as those files use them; the records here have the rest. */
#ifndef SCRIPT_ENGINE_H
#define SCRIPT_ENGINE_H

#include "field_script.h"

/* Shaking of the screen one way. 0xE bytes. */
typedef struct {
    u8 on;                  /* 0x00 */
    u8 running;             /* 0x01 */
    u8 random;              /* 0x02 */
    s8 shift;               /* 0x03 */
    s16 size;               /* 0x04 */
    s16 from;               /* 0x06 */
    s16 to;                 /* 0x08 */
    s16 steps;              /* 0x0A */
    s16 step;               /* 0x0C */
} SceneShake;

/* The field's state. */
typedef struct {
    u8 buffer;              /* 0x00 */
    u8 request;             /* 0x01  what the main loop does next, 0: nothing */
    s16 requestValue;       /* 0x02 */
    u8 unk04[6];
    s16 scrollToX;          /* 0x0A */
    s16 scrollToY;          /* 0x0C */
    u8 unk0E[4];
    u8 focusSteps;          /* 0x12 */
    u8 focusStep;           /* 0x13 */
    u8 focusMode;           /* 0x14  0: none, 1: even, 2: smooth, 3: done */
    u8 unk15;
    s16 focusHeight;        /* 0x16 */
    s16 focusFrom;          /* 0x18 */
    s16 focusTo;            /* 0x1A */
    u8 unk1C;
    u8 scrollMode;          /* 0x1D */
    u8 scrollModel;         /* 0x1E  the model the view goes to */
    u8 scrollState;         /* 0x1F  0: begins, 1: goes on, 2: done */
    s16 scrollSteps;        /* 0x20 */
    u8 unk22[4];
    s16 requestState;       /* 0x26  2: the request is carried out */
    s16 modelCount;         /* 0x28 */
    s16 playerSlot;         /* 0x2A  the player's model */
    u8 unk2C[6];
    u8 playerLocked;        /* 0x32 */
    u8 unk33;
    u8 menuOff;             /* 0x34 */
    u8 unk35;
    u8 gatewaysOff;         /* 0x36 */
    u8 unk37[5];
    u8 encounterTable;      /* 0x3C */
    u8 battleModeHigh;      /* 0x3D */
    s16 battleMode;         /* 0x3E */
    u8 unk40[4];
    s32 battleMusic;        /* 0x44 */
    s32 fieldMusic;         /* 0x48 */
    volatile s16 fadeMode;  /* 0x4C */
    volatile s16 fadeAmount;                    /* 0x4E */
    volatile s16 fadeSpeed; /* 0x50 */
    s16 fadeRed, fadeGreen, fadeBlue;           /* 0x52 */
    u8 unk58[6];
    s16 fadeToRed, fadeToGreen, fadeToBlue;     /* 0x5E */
    s16 previousField;      /* 0x64 */
    u8 unk66[0x8A - 0x66];
    SceneShake shakeX;      /* 0x8A */
    SceneShake shakeY;      /* 0x98 */
    s16 layer3ScrollSpeedX, layer3ScrollSpeedY; /* 0xA6 */
    s16 layer4ScrollSpeedX, layer4ScrollSpeedY; /* 0xAA */
    s16 layer4Depth;        /* 0xAE */
    s16 layer3Depth;        /* 0xB0 */
    u8 triangleLocks[0x40]; /* 0xB2  a bit for each triangle */
} SceneState;

/* One model that stands on the field. 0x84 bytes. */
typedef struct {
    s16 effectState;        /* 0x00  1 while a drawing effect runs */
    s16 effectStep;         /* 0x02 */
    u8 *effectArgs;         /* 0x04 */
    u8 blinkOff;            /* 0x08 */
    u8 blinkWait;           /* 0x09 */
    u8 unk0A[2];
    s32 x, y, z;            /* 0x0C  20.12 */
    u8 unk18[0x37 - 0x18];
    u8 keepsFacing;         /* 0x37 */
    u8 direction;           /* 0x38 */
    u8 turnSteps;           /* 0x39 */
    u8 turnStep;            /* 0x3A */
    u8 turnMode;            /* 0x3B  0: none, 1: even, 2: smooth, 3: done */
    s16 turnFrom;           /* 0x3C */
    s16 turnTo;             /* 0x3E */
    u8 unk40[0x59 - 0x40];
    u8 solidOff;            /* 0x59 */
    u8 talked;              /* 0x5A */
    u8 talkOff;             /* 0x5B */
    u8 visible;             /* 0x5C */
    u8 moveMode;            /* 0x5D  0: free, 1: walk */
    u8 anim;                /* 0x5E */
    u8 unk5F;
    s16 animSpeed;          /* 0x60 */
    s16 animFrame;          /* 0x62  12.4 */
    s16 lastFrame;          /* 0x64 */
    u8 unk66[2];
    s16 moveRange;          /* 0x68  how far off a walk ends */
    s16 moveState;          /* 0x6A  0: begins, 1: goes on, 2: done */
    u8 unk6C[4];
    u16 moveSpeed;          /* 0x70 */
    u16 triangle;           /* 0x72 */
    u8 unk74[4];
    s32 goalX, goalY, goalZ;                    /* 0x78 */
} SceneModel;

/* One of the nine characters in the saved game. 0x84 bytes. */
typedef struct {
    u8 unk00[0x1F];
    u8 statusFlags;         /* 0x1F  sadness and fury */
    u8 unk20[0x84 - 0x20];
} SavedCharacter;

/* The saved game, as far as these files use it. */
typedef struct {
    u8 unk0000[0x54];
    SavedCharacter characterRecords[9];         /* 0x0054 */
    u8 partyMembers[3];     /* 0x04F8  the party of the menu and the battles, 255: an empty place */
    u8 unk04FB[0xBA4 - 0x4FB];
    u8 savedVars[0xCAD - 0xBA4];                /* 0x0BA4  the scripts' variables go on behind the party */
    u8 fieldParty[3];       /* 0x0CAD  the party of the field */
    u8 unk0CB0[0xEC3 - 0xCB0];
    u8 materiaLeftOver;     /* 0x0EC3  1 when there was no place for the last piece of materia */
    u8 unk0EC4[0x10A4 - 0xEC4];
    u16 lockedCharacters;   /* 0x10A4  a bit for each */
    u16 availableCharacters;                    /* 0x10A6 */
    u8 unk10A8[0x10EC - 0x10A8];
    u8 fieldMessageSpeed;   /* 0x10EC  0 is the fastest */
} SavedGame;

#define PARTY_SIZE 3
#define EMPTY 255           /* a place of the party without a member */

extern SavedGame savedGame;
extern u8 characterEntity[];

#define STATE ((SceneState *)fieldState)
#define MODELS ((SceneModel *)scriptModels)
#define MODEL_OF(entity) MODELS[entityModel[entity]]

void GivePlayerToFirstMember(void);
void SyncMenuParty(s32 changed);
void SyncFieldParty(void);

#endif

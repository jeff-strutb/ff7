/* What the files on the world map's entities, state, messages and radar share. */
#ifndef MAP_RECORDS_H
#define MAP_RECORDS_H

#include "ff7.h"

#define FAST_RAM ((u8 *)0x1F800000)
#define FAST_WORD (*(s32 *)0x1F800000)

/* One figure, vehicle or animal on the world map. 0xE0 bytes. */
typedef struct {
    u8 unk00[0xC];
    VECTOR pos;                 /* 0C */
    VECTOR lastPos;             /* 1C */
    u8 unk2C[0x10];
    s16 facing;                 /* 3C: a full circle is 0x1000 */
    s16 turnOffset;             /* 3E: added to facing */
    s16 unk40;
    s16 groundHeight;           /* 42 */
    s16 lift;                   /* 44: added to the height it is drawn at */
    s16 unk46;
    s16 shadowHeight;           /* 48 */
    s16 groundInfo;             /* 4A: bits 0-4 the kind of ground */
    u8 unk4C[4];
    u8 modelId;                 /* 50 */
    u8 unk51[0xD];
    s8 drawKind;                /* 5E: way its model is drawn */
    u8 unk5F[0x31];
    POLY_FT4 shadow[2];         /* 90: one for each picture buffer */
} WorldEntity;

/* The polygons that hang on one bone. 0x20 bytes. */
typedef struct {
    u8 on;                      /* 00 */
    u8 bone;
    u8 points;
    u8 unk03;
    u8 quadsGt, trisGt, quadsFt, trisFt;    /* 04: how many there are of each kind */
    u8 trisF, quadsF, trisG, quadsG;        /* 08 */
    u8 unk0C[0xA];
    u16 packetsSize;            /* 16: for one picture buffer */
    u8 *data;                   /* 18 */
    u8 *packets;                /* 1C */
} ModelPart;

/* A loaded model with the place and angles it is drawn at. 0x24 bytes. */
typedef struct {
    u8 on;
    s8 drawKind;                /* 01: way the model is drawn */
    u8 bones;                   /* 02 */
    u8 parts;                   /* 03 */
    u8 animations;              /* 04 */
    u8 pitch, yaw, roll;        /* 05 */
    s32 x, y, z;                /* 08 */
    u8 unk14[2];
    s16 scale;                  /* 16 */
    u16 partsAt;                /* 18 */
    u16 animationsAt;           /* 1A */
    u8 *data;                   /* 1C */
    MATRIX *matrices;           /* 20 */
} WorldModelSlot;

/* What is saved with the game, as far as the world map reaches it. */
typedef struct {
    u8 unk000[0x4F8];
    u8 party[3];                /* 4F8: 255 is an empty place */
    u8 unk4FB[0xB80 - 0x4FB];
    s32 playSeconds;            /* B80 */
    u8 unkB84[0xBA4 - 0xB84];
    u16 storyProgress;          /* BA4: here the scripts' own variables begin */
    u8 unkBA6[0xBC2 - 0xBA6];
    u16 menuLocks;              /* BC2 */
    u8 unkBC4[0xC03 - 0xBC4];
    u8 timerFlags;              /* C03: bit 0 is set with the countdown, bit 1 lets the timer count up */
    u8 unkC04[0xC1E - 0xC04];
    u8 partyFieldFlags;         /* C1E: here bit 0 tells apart two stages of the story */
    u8 unkC1F[0xCAD - 0xC1F];
    u8 fieldParty[3];           /* CAD */
    u8 unkCB0[0xD29 - 0xCB0];
    u8 yuffieFlags;                  /* D29: bit 0 lets Yuffie appear */
    u8 unkD2A[0xF2A - 0xD2A];
    u8 laterStoryFlags;                  /* F2A: bit 4 tells apart two stages of the story */
    u8 unkF2B[0xF58 - 0xF2B];
    u16 lastBattle;             /* F58 */
    u16 bridgeHold;             /* F5A */
    s32 entityPlaces[12];       /* F5C */
    u32 snowPlaces[3];          /* F8C: x in the low half, z in the high */
    s32 ropeBridges;            /* F98 */
    u16 view;                   /* F9C: bits 0-11 the angle, 12-13 the mode, 14-15 the radar */
    u8 unkF9E;
    u8 snowMarker;              /* F9F */
    u8 chocoboRating;           /* FA0 */
    u8 riddenModel;             /* FA1 */
    u8 mapKind;                 /* FA2 */
    u8 checkByte;               /* FA3: makes the sum of the last 128 bytes 0 */
} SaveData;

/* State of the field that scripts and engine share. */
typedef struct {
    u8 unk00;
    u8 request;                 /* 01 */
    s16 requestValue;           /* 02 */
    s16 entryX, entryY;         /* 04 */
    u8 unk08[0x22 - 8];
    s16 entryTriangle;          /* 22 */
    s16 entryDirection;         /* 24 */
    u8 unk26[0x3B - 0x26];
    u8 encountersOff;           /* 3B */
    u8 unk3C[0x68 - 0x3C];
    s32 keysHeld;               /* 68 */
    s32 unk6C;
    s32 keysPressed;            /* 70 */
    s32 unk74;
    s32 mappedKeysHeld;         /* 78 */
    s32 unk7C;
    s32 mappedKeysPressed;      /* 80 */
} FieldState;

/* What the drawing of models takes from the main loop. */
typedef struct {
    u8 buffer;                  /* 00: the picture buffer that is filled */
    u8 bits;
    u32 *ot;                    /* 04 */
} ModelOrdering;

/* The start of a command for the sound driver. Its two values follow in sound_first_value and sound_second_value. */
typedef struct {
    s16 op;
    s16 pad;
} SoundCommand;

extern SoundCommand sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern SaveData savedGame;
extern u8 savedVars[];
extern FieldState field_state;
extern u32 *world_ordering_table;

s32 GetWorldBufferIndex(void);
s32 GetWorldViewMode(void);
s32 GetWorldMapKind(void);
s32 HasWorldPlayerControl(void);
void ReportWorldError(s32 error);
s32 GetPlayerEntityModel(void);
s32 IsPlayerModelInMask(s32 kinds);
s32 IsPlayerOnChocobo(void);
s32 IsChocoboModel(u8 kind);
s32 SelectEntityByModel(s32 kind);
void SetActiveEntityModel(s32 kind);
s32 GetPlayerTerrain(void);
WorldEntity *AddWorldEntity(void);
void SelectPlayerEntity(void);
void GetActiveEntityPosition(VECTOR *place);
void GetPlayerEntityPosition(VECTOR *place);

#endif

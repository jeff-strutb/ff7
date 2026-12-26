/* What the field's main loop, its background, its view and its models share. */
#ifndef FIELD_LOOP_H
#define FIELD_LOOP_H

/* Members that other programs change while a file waits for them: that file sets this to volatile. */
#ifndef SHARED
#define SHARED
#endif

/* One model that stands on the field: where it is, how it moves and what it shows. 0x84 bytes. */
typedef struct {
    s16 effectState;        /* 0x00 */
    s16 effectStep;         /* 0x02 */
    s32 effectArgs;         /* 0x04 */
    u8 blinkOff;            /* 0x08 */
    u8 blinkWait;           /* 0x09 */
    u8 unk0A[2];
    s32 x, y, z;            /* 0x0C  20.12 */
    s32 fromX, fromY, fromZ;                    /* 0x18  where a jump or a climb began */
    u8 unk24[8];
    s32 jumpSpeed;          /* 0x2C  upward, at the start of a jump */
    s16 moveSteps;          /* 0x30 */
    s16 moveStep;           /* 0x32 */
    u8 unk34;
    u8 turnFromKeys;        /* 0x35  what the shoulder buttons add to the direction */
    u8 moveDirection;       /* 0x36 */
    u8 keepsFacing;         /* 0x37 */
    u8 direction;           /* 0x38 */
    u8 turnSteps;           /* 0x39 */
    u8 turnStep;            /* 0x3A */
    u8 turnMode;            /* 0x3B  0: none, 1: even, 2: smooth, 3: done */
    s16 turnFrom;           /* 0x3C */
    s16 turnTo;             /* 0x3E */
    s16 offsetX, offsetFromX, offsetToX;        /* 0x40 */
    s16 offsetY, offsetFromY, offsetToY;        /* 0x46 */
    s16 offsetZ, offsetFromZ, offsetToZ;        /* 0x4C */
    u16 offsetSteps;        /* 0x52 */
    u16 offsetStep;         /* 0x54 */
    u8 offsetMode;          /* 0x56  as turnMode */
    u8 entity;              /* 0x57 */
    u8 touched;             /* 0x58 */
    u8 solidOff;            /* 0x59 */
    u8 talked;              /* 0x5A  1 when the player speaks to it */
    u8 talkOff;             /* 0x5B */
    u8 visible;             /* 0x5C */
    u8 moveMode;            /* 0x5D  0: free, 1: walk, 3: jump, 4 and 5: ladder */
    u8 anim;                /* 0x5E */
    u8 unk5F;
    s16 animSpeed;          /* 0x60 */
    s16 animFrame;          /* 0x62  12.4 */
    s16 lastFrame;          /* 0x64 */
    u8 unk66[2];
    s16 moveRange;          /* 0x68  how far off a walk ends; on a ladder which key goes up */
    s16 moveState;          /* 0x6A  0: begins, 1: goes on, 2: done */
    u16 solidRadius;        /* 0x6C */
    u16 talkRadius;         /* 0x6E */
    u16 moveSpeed;          /* 0x70 */
    u16 triangle;           /* 0x72 */
    u16 goalTriangle;       /* 0x74 */
    s32 goalX, goalY, goalZ;                    /* 0x78 */
} FieldModelState;

/* Shaking of the screen one way. 0xE bytes. */
typedef struct {
    u8 on;                  /* 0x00 */
    u8 running;             /* 0x01 */
    u8 random;              /* 0x02  place in the table of random bytes */
    s8 shift;               /* 0x03  how far off the screen is now */
    s16 size;               /* 0x04 */
    s16 from;               /* 0x06 */
    s16 to;                 /* 0x08 */
    s16 steps;              /* 0x0A */
    s16 step;               /* 0x0C */
} FieldShake;

/* The field's state, which the scripts change and other programs read. */
typedef struct {
    u8 buffer;              /* 0x00  which of the two pictures is drawn */
    SHARED u8 request;      /* 0x01  what the field asks the program for */
    s16 requestValue;       /* 0x02 */
    s16 entryX;             /* 0x04  0x7FFF: the middle of the triangle */
    s16 entryY;             /* 0x06 */
    u8 unk08[2];
    s16 scrollToX;          /* 0x0A */
    s16 scrollToY;          /* 0x0C */
    u8 unk0E[2];
    s16 scale;              /* 0x10 */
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
    u16 scrollSteps;        /* 0x20 */
    u16 entryTriangle;      /* 0x22 */
    u16 entryDirection;     /* 0x24 */
    SHARED s16 requestState;        /* 0x26 */
    s16 modelCount;         /* 0x28 */
    SHARED s16 playerSlot;  /* 0x2A */
    s16 idleAnim;           /* 0x2C */
    s16 walkAnim;           /* 0x2E */
    s16 runAnim;            /* 0x30 */
    u8 playerLocked;        /* 0x32 */
    u8 animsStopped;        /* 0x33 */
    u8 menuOff;             /* 0x34 */
    u8 clearedPart;
    u8 gatewaysOff;         /* 0x36 */
    u8 scriptFlag;          /* 0x37 */
    u8 mapHidden;           /* 0x38 */
    u8 movieCameraOff;      /* 0x39 */
    u8 backgroundMovie;     /* 0x3A */
    u8 encountersOff;       /* 0x3B */
    u8 encounterTable;      /* 0x3C */
    u8 unk3D[0x48 - 0x3D];
    SHARED s32 fieldMusic;  /* 0x48 */
    SHARED u16 fadeMode;    /* 0x4C */
    s16 fadeAmount;         /* 0x4E */
    s16 fadeSpeed;          /* 0x50 */
    s16 fadeRed, fadeGreen, fadeBlue;           /* 0x52 */
    u8 unk58[0x64 - 0x58];
    s16 previousField;      /* 0x64 */
    u8 unk66[2];
    u32 keysHeld;           /* 0x68 */
    u32 keysHeldBefore;     /* 0x6C */
    u32 keysPressed;        /* 0x70 */
    u32 keysReleased;       /* 0x74 */
    u32 mappedKeysHeld;     /* 0x78  after the player's own settings */
    u32 mappedKeysHeldBefore;       /* 0x7C */
    u32 mappedKeysPressed;  /* 0x80 */
    u32 mappedKeysReleased; /* 0x84 */
    u16 movieFrame;
    FieldShake shakeX;      /* 0x8A */
    FieldShake shakeY;      /* 0x98 */
    s16 layer3ScrollSpeedX, layer3ScrollSpeedY; /* 0xA6 */
    s16 layer4ScrollSpeedX, layer4ScrollSpeedY; /* 0xAA */
    u16 layer4Depth;        /* 0xAE */
    u16 layer3Depth;        /* 0xB0 */
    u8 triangleLocks[0x40]; /* 0xB2 */
    SHARED u8 tileGroupStates[0x40];            /* 0xF2  a bit for each state of a group of tiles */
} FieldState;

/* A line that leads to another field. 0x18 bytes. */
typedef struct {
    s16 startX, startY, startZ, endX, endY, endZ;
    s16 toX, toY;           /* 0x0C */
    u16 toTriangle;         /* 0x10 */
    u16 field;              /* 0x12  0x7FFF: none */
    u8 toDirection;         /* 0x14 */
    u8 unk15[3];
} Gateway;

/* The part of the field file with its exits, its lines and the size of its picture. */
typedef struct {
    u8 unk00[9];
    u8 controlTurn;         /* 0x09  the direction the key up means */
    u16 focusHeight;        /* 0x0A */
    s16 cameraLeft, cameraTop, cameraRight, cameraBottom;           /* 0x0C */
    u8 cameraLine;          /* 0x14  1, 2: the view keeps to one of the picture's diagonals */
    u8 unk15[3];
    s16 layer3Width, layer3Height, layer4Width, layer4Height;       /* 0x18 */
    s16 layer3X, layer3Y, layer4X, layer4Y;     /* 0x20  how far each has moved by itself, times 16 */
    s16 layer3RateX, layer3RateY, layer4RateX, layer4RateY;         /* 0x28  how far each goes with the view, 256 is as far */
    u8 unk30[8];
    Gateway gateways[12];   /* 0x038 */
    u8 layerLines[1];       /* 0x158 */
} FieldTriggers;

/* The camera of the field, or of the movie behind it. */
typedef struct {
    MATRIX view;
    s16 x, y;               /* 0x20 */
    s16 distance;           /* 0x24 */
} FieldCamera;

/* A tile's group, with the bit 0x80 when it is half transparent, and the state it shows in. */
typedef struct { u8 group, state; } TileState;

/* What is drawn in one of the two pictures. 0x1789C bytes. */
typedef struct {
    u32 ot[0x1000];
    u32 arrows[0x60];                   /* 0x04000 */
    DR_MODE arrowMode;                  /* 0x04180 */
    u32 endOt;                          /* 0x0418C  what comes after the scene */
    u32 startOt;                        /* 0x04190  what comes before it */
    DR_ENV endEnv;                      /* 0x04194 */
    DR_ENV startEnv;                    /* 0x041D4 */
    DR_ENV layer3Env;                   /* 0x04214 */
    DR_ENV layer4Env;                   /* 0x04254 */
    DR_ENV afterLayer3Env;              /* 0x04294 */
    DR_ENV afterLayer4Env;              /* 0x042D4 */
    u8 unk04314[0x600];
    SPRT_16 tiles[2500];                /* 0x04914  layers 1 and 2 */
    SPRT bigTiles[512];                 /* 0x0E554  layers 3 and 4 */
    TileState tileStates[3012];         /* 0x10D54 */
    DR_MODE tileModes[1700];            /* 0x124DC */
    u32 frontOt;                        /* 0x1748C  what lies over all */
    DR_MODE rainMode;                   /* 0x17490 */
    LINE_F2 rain[64];                   /* 0x1749C */
} FieldBuffer;

/* What a field's model list says of one model. */
typedef struct {
    u8 unk00[4];
    u8 model;               /* 0x04  its place in the set, 0xFF: none */
    u8 unk05[3];
} ModelEntry;

typedef struct {
    u16 unk00;
    u16 count;
    ModelEntry entries[1];
} ModelList;

/* A model as it is drawn. 0x24 bytes. */
typedef struct {
    u8 on;                  /* 0x00 */
    u8 unk01[0x1A - 1];
    u16 animationsAt;       /* 0x1A */
    u8 *data;               /* 0x1C */
    MATRIX *matrices;       /* 0x20 */
} Model;

typedef struct {
    u8 count;
    u8 clearedByte[3];
    Model *models;          /* 0x04 */
    s32 clearedWord;
} ModelSet;

/* 0x10 bytes */
typedef struct {
    u16 frameCount;         /* 0x00 */
    u8 unk02[14];
} Animation;

#endif

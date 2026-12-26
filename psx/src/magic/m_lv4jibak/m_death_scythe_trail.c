/* The same code as magic/m_death/scythe_trail.c, with the addresses of m_lv4jibak (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX battle_camera_matrix;
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
typedef struct {
    s32 unk00;                  /* 00 */
    s32 cue;                    /* 04 */
    s32 depth;                  /* 08 */
    s32 flag;                   /* 0C */
    SVECTOR inner;              /* 10 */
    SVECTOR outer;              /* 18 */
    SVECTOR fromInner;          /* 20 */
    SVECTOR fromOuter;          /* 28 */
    u32 screen[10];             /* 30 */
    s32 depths[10];             /* 58 */
    u32 lastScreen[10];         /* 80 */
    s32 lastDepths[10];         /* A8 */
    s32 lastDepth;              /* D0 */
    s32 baseColour;             /* D4 */
    s32 colour;                 /* D8 */
    s32 lastColour;             /* DC */
    s32 innerDistance;          /* E0 */
    s32 outerDistance;          /* E4 */
    s32 innerStep;              /* E8 */
    s32 outerStep;              /* EC */
    MATRIX turn;                /* F0 */
    VECTOR way;                 /* 110 */
    VECTOR nextWay;             /* 120 */
    VECTOR axis;                /* 130 */
} TrailWork;
extern void *level4_suicide_packet_pointer;
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);

/*
 * @routine m_lv4jibak 801B115C DrawLevel4SuicideLine
 * WHAT IT DOES: Draws a line between two points in the battle. Nothing is known to call it.
 * HOW: Half clear and of one colour. The depth of the first point gives its place in the order.
 * Entry: the working memory, the two points, the colour. Exit: the packet pointer moves on.
 */
void DrawLevel4SuicideLine(TrailWork *work, SVECTOR *from, SVECTOR *to, s32 colour)
{
    LINE_G2 *packet;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    packet = level4_suicide_packet_pointer;
    work->depth = RotTransPers(from, (u32 *)&packet->x0, &work->cue, &work->flag);
    RotTransPers(to, (u32 *)&packet->x1, &work->cue, &work->flag);
    *(u32 *)&packet->r0 = colour;
    *(u32 *)&packet->r1 = colour;
    setlen(packet, 4);
    setcode(packet, 0x52);
    addPrim(&battle_frame->depths[work->depth >> 2], packet);
    packet++;
    level4_suicide_packet_pointer = packet;
}

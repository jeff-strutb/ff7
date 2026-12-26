/* The same code as magic/m_brizag2/light_line.c, with the addresses of m_sldfang (tools/clone.py). */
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
#include "gte.h"
extern void *fang_packet_pointer;
#define setColourWord0(p, w) (*(u32 *)&(p)->r0 = (w))
#define setColourWord1(p, w) (*(u32 *)&(p)->r1 = (w))
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);

/*
 * @routine m_sldfang 801B0650 DrawFangLine
 * WHAT IT DOES: Draws a straight half clear line between two places in one colour. Nothing here is known to call it.
 * HOW: Projects both ends with the camera's matrix. The depth of the first gives the place in the order.
 * Entry: the two places, the colour as a word. Exit: the packet pointer moves on.
 */
void DrawFangLine(SVECTOR *from, SVECTOR *to, u32 colour)
{
    s32 cue;
    s32 flag;
    s32 depth;
    LINE_G2 *packet;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    packet = fang_packet_pointer;
    depth = RotTransPers(from, (u32 *)&packet->x0, &cue, &flag);
    RotTransPers(to, (u32 *)&packet->x1, &cue, &flag);
    setlen(packet, 4);
    setColourWord0(packet, colour);
    setColourWord1(packet, colour);
    setcode(packet, 0x52);
    addPrim(&battle_frame->depths[depth >> 2], packet);
    packet++;
    fang_packet_pointer = packet;
}

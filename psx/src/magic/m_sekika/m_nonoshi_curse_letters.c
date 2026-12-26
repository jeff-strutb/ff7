/* The same code as magic/m_nonoshi/curse_letters.c, with the addresses of m_sekika (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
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
extern ActorState battleModels[];
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xE];
    u8 pulseTimer;              /* 024 */
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[4];
    u8 attachPart5;             /* 030: a part, where Falling Rock starts */
    u8 unk031[2];
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorLook;
extern ActorLook battleModels[];
#define LETTER_PIECES 128
extern SVECTOR petrify_piece_places[LETTER_PIECES];
extern SVECTOR petrify_piece_ways[LETTER_PIECES];

/*
 * @routine m_sekika 801B1A5C MovePetrifyPieces
 * WHAT IT DOES: Moves the pieces of the stone on by one frame.
 * HOW: They fall, faster by 20 in each frame, and jump up again from the height they burst at.
 * Entry: nothing. Exit: the places and the steps of the pieces.
 */
void MovePetrifyPieces(void)
{
    s16 i;

    for (i = 0; i < LETTER_PIECES; i++) {
        petrify_piece_places[i].vx += petrify_piece_ways[i].vx;
        petrify_piece_places[i].vy += petrify_piece_ways[i].vy;
        petrify_piece_places[i].vz += petrify_piece_ways[i].vz;
        petrify_piece_ways[i].vy += 20;
        if (petrify_piece_places[i].vy > 0) {
            petrify_piece_places[i].vy = 0;
            petrify_piece_ways[i].vy = -petrify_piece_ways[i].vy;
        }
    }
}

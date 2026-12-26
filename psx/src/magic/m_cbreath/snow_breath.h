/* The breath of snow: a stream of flakes from one actor to another, a swirl round it, a block of ice and splashes. */
#ifndef SNOW_BREATH_H
#define SNOW_BREATH_H

#include "../m_altema/battle_calls.h"

#define FLAKES 200

/* One flake of the stream, placed round the stream's middle. */
typedef struct {
    s16 used;                   /* 00 */
    s16 distance;               /* 02 */
    s16 angle;                  /* 04 */
    s16 age;                    /* 06 */
} SnowFlake;

extern u8 snow_breath_textures[];
extern s16 snow_swirl_light;
extern VECTOR snow_swirl_scale;
extern ModelDrawRequest snow_swirl_request;
extern s16 snow_ice_fade_steps;
extern ModelDrawRequest snow_ice_request;
extern s16 snow_breath_turn;
extern SnowFlake snow_flakes[];
extern void *snow_breath_packet;

extern s32 ratan2(s32 y, s32 x);
extern void SetTile1(TILE_1 *tile);

extern void SnowBreathPacketBufferTask(void);
extern void DrawSnowBreathHit(void);
extern SnowFlake *NewSnowBreathFlake(void);
extern void StartSnowBreathOnTarget();

#endif

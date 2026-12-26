/* What spreads round Cloud's feet in Omnislash: the aura at the start, the ring at the leap, and the dust. */
#include "omnislash.h"

#define AURA_PIECES 32
#define AURA_RADIUS 100
#define AURA_HEIGHT 400
#define HALF_CLEAR_QUAD 0x2E000000

extern s32 omnislash_dust_frame_count;                  /* how many pictures the animation of the dust has */
extern SpriteFrameRequest omnislash_dust_request;
extern SVECTOR omnislash_aura_turn;
extern VECTOR omnislash_aura_scale;
extern s32 omnislash_aura_light;
extern ModelDrawRequest omnislash_leap_ring_request;
extern SVECTOR omnislash_leap_ring_turn;
extern VECTOR omnislash_leap_ring_scale;

extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);

/*
 * @routine m_bushin2 801B103C DrawOmnislashDust
 * WHAT IT DOES: Draws one puff of dust and moves it on.
 * HOW: Plays the sprite frame by frame, facing the camera. The speed falls to three quarters each frame; the task ends after the last frame of the
 *      sprite.
 * Entry: nothing; the running task has the place, the step and the size. Exit: the battle's packet pointer.
 */
void DrawOmnislashDust(void)
{
    MovingEffectTask *puff;

    puff = RUNNING_PART;
    PlaceScaledBillboard(&puff->place, puff->valueD, 0);
    omnislash_dust_request.frame = puff->frame;
    DRAW_SPRITE(&omnislash_dust_request, battle_packet_pointer);
    if (!battle_paused) {
        puff->place.vx += puff->step.vx;
        puff->place.vy += puff->step.vy;
        puff->place.vz += puff->step.vz;
        puff->step.vx = puff->step.vx * 192 / 256;
        puff->step.vy = puff->step.vy * 192 / 256;
        puff->step.vz = puff->step.vz * 192 / 256;
        puff->frame++;
        if (puff->frame == omnislash_dust_frame_count) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B118C StartOmnislashDust
 * WHAT IT DOES: Starts some puffs of dust that spread from a point.
 * HOW: Each puff flies in a random direction along the ground and gets a random size of 0x1000 to 0x27FF.
 * Entry: the point, the speed outwards, the speed along y (negative is up), the number of puffs. Exit: nothing.
 */
void StartOmnislashDust(SVECTOR *place, s16 speed, s16 rise, s16 count)
{
    MovingEffectTask *puff;
    s16 i;
    s16 angle;

    for (i = 0; i < count; i++) {
        puff = START_PART(DrawOmnislashDust);
        puff->place.vx = place->vx;
        puff->place.vy = place->vy;
        puff->place.vz = place->vz;
        angle = rand() % 0x1000;
        puff->step.vx = rsin(angle) * speed >> 12;
        puff->step.vz = rcos(angle) * speed >> 12;
        puff->valueD = rand() % 0x1800 + 0x1000;
        puff->step.vy = rise;
    }
}

/*
 * @routine m_bushin2 801B1580 DrawOmnislashAuraWall
 * WHAT IT DOES: Draws the wall of light of the aura, a tube round the actor.
 * HOW: It has 32 textured pieces, each a flat quad with one colour, half clear. The texture runs round it once. The matrix has to be set before.
 * Entry: the brightness. Exit: the packet pointer.
 */
void DrawOmnislashAuraWall(s16 light)
{
    SVECTOR upper0;
    SVECTOR upper1;
    SVECTOR lower0;
    SVECTOR lower1;
    s32 cue;
    s32 flag;
    u16 texturePage;
    u16 palette;
    u32 colour;
    s32 depth;
    POLY_FT4 *quad;
    s16 i;

    texturePage = GetTPage(0, 1, 832, 0);
    palette = GetClut(128, 485);
    colour = light | light << 8 | light << 16;
    quad = omnislash_packet_pointer;
    for (i = 0; i < AURA_PIECES; i++) {
        upper0.vx = lower0.vx = rsin(i * 128) * AURA_RADIUS >> 12;
        upper0.vz = lower0.vz = rcos(i * 128) * AURA_RADIUS >> 12;
        upper1.vx = lower1.vx = rsin((i + 1) * 128) * AURA_RADIUS >> 12;
        upper1.vz = lower1.vz = rcos((i + 1) * 128) * AURA_RADIUS >> 12;
        upper0.vy = upper1.vy = -AURA_HEIGHT;
        lower0.vy = lower1.vy = 0;
        depth = RotTransPers4(&upper0, &upper1, &lower0, &lower1, (u32 *)&quad->x0, (u32 *)&quad->x1, (u32 *)&quad->x2, (u32 *)&quad->x3,
                              &cue, &flag);
        if (depth > 0) {
            quad->tag = 0x9000000;
            setColour0(quad, colour | HALF_CLEAR_QUAD);
            quad->u0 = quad->u2 = i * 8;
            quad->u1 = i * 8 + 8;
            quad->u1 = quad->u3 = quad->u1 == 0 ? 255 : quad->u1;
            quad->v0 = quad->v1 = 128;
            quad->v2 = quad->v3 = 255;
            quad->tpage = texturePage;
            quad->clut = palette;
            addPrim(&battle_frame->depths[depth >> 2], quad);
            quad++;
        }
    }
    omnislash_packet_pointer = quad;
}

/*
 * @routine m_bushin2 801B1818 DrawOmnislashAura
 * WHAT IT DOES: Draws the aura that rises round Cloud at the start of Omnislash.
 * HOW: The wall of light is drawn twice, at two widths and turning at two speeds. It gets higher for 20 frames, dust spreads from it for 48, and
 *      from frame 52 on it gets darker. The task ends after 60.
 * Entry: nothing; the running task has the place. Exit: the packet pointer.
 */
void DrawOmnislashAura(void)
{
    MovingEffectTask *aura;
    MATRIX matrix;
    MATRIX view;

    aura = RUNNING_PART;
    omnislash_aura_turn.vy = aura->frame * 128;
    RotMatrix(&omnislash_aura_turn, &matrix);
    omnislash_aura_scale.vx = omnislash_aura_scale.vz = 0x6000;
    ScaleMatrix(&matrix, &omnislash_aura_scale);
    SET_PART_MATRIX(matrix, view, aura->place);
    DrawOmnislashAuraWall(omnislash_aura_light);
    omnislash_aura_turn.vy = aura->frame * 196;
    RotMatrix(&omnislash_aura_turn, &matrix);
    omnislash_aura_scale.vx = omnislash_aura_scale.vz = 0x7000;
    ScaleMatrix(&matrix, &omnislash_aura_scale);
    SET_PART_MATRIX(matrix, view, aura->place);
    DrawOmnislashAuraWall(omnislash_aura_light);
    if (!battle_paused) {
        if (aura->frame < 20) {
            omnislash_aura_scale.vy += (20 - aura->frame) * 100;
        }
        if (aura->frame < 48) {
            StartOmnislashDust(&aura->place, 600, -100, 4);
        }
        if (aura->frame >= 52) {
            omnislash_aura_light -= 16;
        }
        aura->frame++;
        if (aura->frame == 60) {
            aura->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B1A70 DrawOmnislashLeapRing
 * WHAT IT DOES: Draws the ring at Cloud's feet as he leaps, with some dust.
 * HOW: It turns by 128 a frame and widens with a quarter of a sine wave over its 16 frames. How far it is faded follows half a sine wave and stays
 *      small. Each frame starts one puff.
 * Entry: nothing; the running task has the place. Exit: the packet pointer.
 */
void DrawOmnislashLeapRing(void)
{
    MovingEffectTask *ring;
    MATRIX matrix;
    MATRIX view;

    ring = RUNNING_PART;
    omnislash_leap_ring_turn.vy = ring->frame * 128;
    RotMatrix(&omnislash_leap_ring_turn, &matrix);
    omnislash_leap_ring_scale.vx = omnislash_leap_ring_scale.vz = rsin(ring->frame * 64) * 0x7F00 >> 12;
    ScaleMatrix(&matrix, &omnislash_leap_ring_scale);
    SET_PART_MATRIX(matrix, view, ring->place);
    omnislash_leap_ring_request.fade = rsin(ring->frame * 128) * 128 >> 12;
    DRAW_MODEL(&omnislash_leap_ring_request, omnislash_packet_pointer);
    if (!battle_paused) {
        StartOmnislashDust(&ring->place, 600, -100, 1);
        ring->frame++;
        if (ring->frame == 16) {
            ring->state = -1;
        }
    }
}

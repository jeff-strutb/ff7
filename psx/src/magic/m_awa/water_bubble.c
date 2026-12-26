/* What is seen round the target of the foam: splashes and a bubble of water. */
#include "foam.h"

#define ROWS 32
#define SIDE 240                        /* of the picture, in texture and before it is made larger */

extern s32 foam_splash_length;
extern SpriteFrameRequest foam_splash_request;
extern s16 foam_water_light;
extern s16 foam_water_size;

extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);

/*
 * @routine m_awa 801B008C DrawFoamSplash
 * WHAT IT DOES: Draws one splash.
 * HOW: A sprite that faces the camera, one picture for each frame; it ends after the last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawFoamSplash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1000, 0);
    foam_splash_request.frame = task->frame;
    foam_packet = DrawEffectSpriteFrame(&foam_splash_request, battle_frame->depths, 12, foam_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= foam_splash_length) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_awa 801B0148 DrawFoamWaterBubble
 * WHAT IT DOES: Draws the bubble of water, a picture whose rows move from side to side.
 * HOW: 32 textured strips, one below the other. The left and right of each strip's upper and lower edge are moved by a sine; the angle
 *      grows from row to row. The matrix must be set before.
 * Entry: how far the rows move, the angle of the first row, the angle between two rows, the light. Exit: the packet pointer moves on.
 */
void DrawFoamWaterBubble(s16 reach, s16 angle, s16 angleStep, s16 light)
{
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    s32 cue;
    s32 flag;
    POLY_FT4 *packet;
    u16 palette;
    u16 page;
    s32 colour;
    s32 depth;
    s16 upper;
    s16 lower;
    s16 row;

    colour = light << 16 | 0x2E000000 | light << 8 | light;
    page = GetTPage(0, 1, 832, 0);
    palette = GetClut(128, 484);
    packet = foam_packet;
    for (row = 0; row < ROWS; row++) {
        upper = rsin(angle + row * angleStep) * reach >> 12;
        lower = rsin(angle + (row + 1) * angleStep) * reach >> 12;
        a.vx = upper - SIDE / 2;
        b.vx = upper + SIDE / 2;
        c.vx = lower - SIDE / 2;
        d.vx = lower + SIDE / 2;
        a.vy = b.vy = row * SIDE / ROWS - SIDE / 2;
        c.vy = d.vy = (row + 1) * SIDE / ROWS - SIDE / 2;
        a.vx <<= 3;
        b.vx <<= 3;
        c.vx <<= 3;
        d.vx <<= 3;
        a.vy <<= 3;
        b.vy <<= 3;
        c.vy <<= 3;
        d.vy <<= 3;
        a.vz = b.vz = c.vz = d.vz = 0;
        depth = RotTransPers4(&a, &b, &c, &d, (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &cue,
                              &flag);
        if (depth > 0) {
            packet->tag = 0x9000000;
            setColour0(packet, colour);
            packet->u0 = packet->u2 = 0;
            packet->u1 = packet->u3 = SIDE;
            packet->v0 = packet->v1 = row * SIDE / ROWS;
            packet->v2 = packet->v3 = (row + 1) * SIDE / ROWS;
            packet->tpage = page;
            packet->clut = palette;
            addPrim(&battle_frame->depths[depth >> 2], packet);
            packet++;
        }
    }
    foam_packet = packet;
}

/*
 * @routine m_awa 801B0458 RunFoamWaterBubble
 * WHAT IT DOES: Shows the bubble of water for 40 frames.
 * HOW: It gets lighter in the first 15 frames and gets smaller and darker from frame 33 on. Its rows move all the time.
 * Entry: nothing; the running task holds the place and, in stepC, the angle. Exit: the packet pointer moves on.
 */
void RunFoamWaterBubble(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, foam_water_size, -1000);
    DrawFoamWaterBubble(8, task->stepC, 0x100, foam_water_light);
    task->stepC += 0x100;
    if (!battle_paused) {
        if (task->frame < 15) {
            foam_water_light += 16;
        }
        if (task->frame > 32) {
            foam_water_size -= 300;
            foam_water_light -= 30;
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

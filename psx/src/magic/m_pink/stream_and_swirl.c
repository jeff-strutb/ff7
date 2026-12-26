/* The stream of rings from the caster to the targets, and the swirl that turns about it. */
#include "pink_hearts.h"

#define RING_FRAMES 25
#define SWIRL_FRAMES 45

extern s16 pink_swirl_light;
extern VECTOR pink_swirl_scale;
extern ModelDrawRequest pink_swirl_request;

extern PinkRing *TakePinkRing(void);
extern void DrawPinkRings(MovingEffectTask *stream);

/*
 * @routine m_pink 801B04EC RunPinkRings
 * WHAT IT DOES: Runs the stream of rings.
 * HOW: Draws all rings. From the second frame to the 25th four new ones start in each frame, at any angle and distance from the middle.
 *      Every ring turns about the middle and is gone after 25 frames; the stream gets wider all the time.
 * Entry: nothing; the running task has the start, the step and the direction. Exit: nothing; it ends when no ring is left.
 */
void RunPinkRings(void)
{
    MovingEffectTask *task;
    PinkRing *ring;
    s16 i;
    s16 left;

    task = &effect_tasks[current_effect_task];
    DrawPinkRings(task);
    if (!battle_paused) {
        task->stepD += 10;
        if (task->frame > 0 && task->frame < RING_FRAMES) {
            for (i = 0; i < 4; i++) {
                ring = TakePinkRing();
                if (ring) {
                    ring->distance = rand() % 800;
                    ring->angle = rand() & 0xFFF;
                }
            }
        }
        for (i = 0, left = 0; i < RING_COUNT; i++) {
            if (pink_rings[i].used) {
                left++;
                pink_rings[i].angle -= 0x80;
                if (++pink_rings[i].age == RING_FRAMES) {
                    pink_rings[i].used = 0;
                }
            }
        }
        task->frame++;
        if (task->frame > RING_FRAMES && !left) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_pink 801B06D4 DrawPinkSwirl
 * WHAT IT DOES: Draws the swirl round the stream, for 45 frames.
 * HOW: The model lies along the stream and reaches to the targets. It turns, gets wider, and its light comes in 8 frames and goes in the last
 *      seven.
 * Entry: nothing; the running task has the place, the direction and the length. Exit: the program's packet pointer moves on.
 */
void DrawPinkSwirl(void)
{
    MovingEffectTask *task;
    MATRIX placed;
    MATRIX view;

    task = &effect_tasks[current_effect_task];
    task->step.vx = -task->frame << 7;
    RotMatrixYXZ(&task->step, &placed);
    pink_swirl_scale.vy = task->valueD;
    pink_swirl_scale.vx = pink_swirl_scale.vz = (task->stepD + 0x100) * 0x1A00 >> 8;
    ScaleMatrix(&placed, &pink_swirl_scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    pink_swirl_request.fade = pink_swirl_light << 4;
    pink_hearts_packet_pointer = DrawEffectModel(&pink_swirl_request, battle_frame->depths, 12, pink_hearts_packet_pointer);
    if (!battle_paused) {
        task->stepD += 10;
        if (task->frame < 8) {
            pink_swirl_light++;
        }
        if (task->frame > 37) {
            pink_swirl_light--;
        }
        task->frame++;
        if (task->frame == SWIRL_FRAMES) {
            task->state = -1;
        }
    }
}

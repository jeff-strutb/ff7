/* The smoke that comes up from the ground round the tentacles. */
/* @build new early */
#include "ruby_tentacle.h"

extern SpriteAnimation ruby_tentacle_smoke_animation;
extern SpriteFrameRequest ruby_tentacle_smoke_request;
extern s32 ruby_tentacle_ground_smoke;
extern s32 ruby_tentacle_ground_smoke_side;
extern SVECTOR ruby_tentacle_smoke_ground_turn;
extern VECTOR ruby_tentacle_smoke_ground_scale;
extern s32 ruby_tentacle_smoke_before_rise;
extern s32 ruby_tentacle_smoke_at_sink;

extern MATRIX *PlaceRubyTentacleSprite(SVECTOR *place, s32 scale, s32 nearer);

/*
 * @routine m_sting 801B34BC DrawRubyTentacleSmoke
 * WHAT IT DOES: Draws one puff of smoke.
 * HOW: A sprite that faces the camera, moved 1000 along the line of sight.
 * Entry: the place, which picture, the size. Exit: the packet pointer moves on.
 */
void DrawRubyTentacleSmoke(SVECTOR *place, s32 picture, s32 size)
{
    PlaceRubyTentacleSprite(place, (s16)size, -1000);
    ruby_tentacle_smoke_request.frame = picture;
    battle_packet_pointer = DrawEffectSpriteFrame(&ruby_tentacle_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
}

/*
 * @routine m_sting 801B3524 DrawRubyTentacleSmokeTask
 * WHAT IT DOES: Shows one puff of smoke.
 * HOW: One picture for each frame, until there are no more.
 * Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
 */
void DrawRubyTentacleSmokeTask(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    DrawRubyTentacleSmoke(&puff->place, puff->frame, puff->step.vx);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= ruby_tentacle_smoke_animation.frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_sting 801B35F0 SmokeRubyTentacleGround
 * WHAT IT DOES: Lets smoke come up where the ground is bulging.
 * HOW: Three puffs for each call. Each looks from a random point of the ground's mesh on for the next one whose way to the new shape goes
 *      down, and starts there. The puffs go to the two halves of the ground by turns.
 * Entry: nothing. Exit: the amount of smoke that is left over is kept for the next call.
 */
void SmokeRubyTentacleGround(void)
{
    MATRIX matrix;
    VECTOR place;
    s32 flag;
    SVECTOR *points;
    MovingEffectTask *puff;
    s32 first;
    s32 i;
    s32 n;

    points = (SVECTOR *)(ruby_tentacle_ground_mesh + 1);
    RotMatrix(&ruby_tentacle_smoke_ground_turn, &matrix);
    ScaleMatrix(&matrix, &ruby_tentacle_smoke_ground_scale);
    matrix.t[0] = 1000;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ruby_tentacle_ground_smoke += 3 * SMOKE_UNIT;
    while (ruby_tentacle_ground_smoke >= SMOKE_UNIT) {
        first = rand() % GROUND_POINTS;
        for (i = 0; i < GROUND_POINTS; i++) {
            n = first + i;
            n %= GROUND_POINTS;
            if (ruby_tentacle_ground_ways[n].vy > 0) {
                puff = &effect_tasks[StartEffectTask(DrawRubyTentacleSmokeTask)];
                RotTrans(&points[n], &place, &flag);
                puff->place.vx = place.vx;
                puff->place.vy = place.vy;
                puff->place.vz = place.vz;
                if (ruby_tentacle_ground_smoke_side) {
                    puff->place.vx = -puff->place.vx;
                }
                ruby_tentacle_ground_smoke_side ^= 1;
                puff->step.vx = rand() % 0x800 + 0x1800;
                break;
            }
        }
        ruby_tentacle_ground_smoke -= SMOKE_UNIT;
    }
}

/*
 * @routine m_sting 801B3BEC SmokeRoundRubyTentacle
 * WHAT IT DOES: Lets smoke come up round a tentacle.
 * HOW: Each puff starts on the ground at a random angle, 300 to 799 from the middle.
 * Entry: the middle, the amount of smoke. Exit: the amount that is left over.
 */
s32 SmokeRoundRubyTentacle(SVECTOR *middle, s32 amount)
{
    MovingEffectTask *puff;
    s32 distance;
    s32 angle;

    while (amount >= SMOKE_UNIT) {
        angle = rand() & 0xFFF;
        distance = rand() % 500 + 300;
        puff = &effect_tasks[StartEffectTask(DrawRubyTentacleSmokeTask)];
        puff->place.vx = middle->vx + (rsin(angle) * distance >> 12);
        puff->place.vy = 0;
        puff->place.vz = middle->vz + (rcos(angle) * distance >> 12);
        puff->step.vx = rand() % 0x800 + 0x1800;
        amount -= SMOKE_UNIT;
    }
    return amount;
}

/*
 * @routine m_sting 801B4128 SmokeRubyTentacleRiseTask
 * WHAT IT DOES: Lets smoke come up at a place before a tentacle rises there.
 * HOW: Two puffs a frame on the ground at random angles, 500 to 999 from the middle. It ends after 10 frames.
 * Entry: nothing; the running task holds the middle. Exit: nothing.
 */
void SmokeRubyTentacleRiseTask(void)
{
    MovingEffectTask *puff;
    MovingEffectTask *task;
    s32 distance;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        ruby_tentacle_smoke_before_rise += 2 * SMOKE_UNIT;
        while (ruby_tentacle_smoke_before_rise >= SMOKE_UNIT) {
            angle = rand() & 0xFFF;
            distance = rand() % 500 + 500;
            puff = &effect_tasks[StartEffectTask(DrawRubyTentacleSmokeTask)];
            puff->place.vx = task->place.vx + (rsin(angle) * distance >> 12);
            puff->place.vy = 0;
            puff->place.vz = task->place.vz + (rcos(angle) * distance >> 12);
            puff->step.vx = rand() % 0x1000 + 0x1800;
            ruby_tentacle_smoke_before_rise -= SMOKE_UNIT;
        }
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_sting 801B42C4 SmokeRubyTentacleSinkTask
 * WHAT IT DOES: Lets smoke come up at a place while a tentacle goes back there.
 * HOW: The same as the smoke before the rise, but one puff a frame and for 40 frames.
 * Entry: nothing; the running task holds the middle. Exit: nothing.
 */
void SmokeRubyTentacleSinkTask(void)
{
    MovingEffectTask *puff;
    MovingEffectTask *task;
    s32 distance;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        ruby_tentacle_smoke_at_sink += SMOKE_UNIT;
        while (ruby_tentacle_smoke_at_sink >= SMOKE_UNIT) {
            angle = rand() & 0xFFF;
            distance = rand() % 500 + 500;
            puff = &effect_tasks[StartEffectTask(DrawRubyTentacleSmokeTask)];
            puff->place.vx = task->place.vx + (rsin(angle) * distance >> 12);
            puff->place.vy = 0;
            puff->place.vz = task->place.vz + (rcos(angle) * distance >> 12);
            puff->step.vx = rand() % 0x1000 + 0x1800;
            ruby_tentacle_smoke_at_sink -= SMOKE_UNIT;
        }
        task->frame++;
        if (task->frame >= 40) {
            task->state = -1;
        }
    }
}

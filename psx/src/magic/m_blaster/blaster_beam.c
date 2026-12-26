/* The Blaster attack: the beam, the shot at its head with the rings it leaves behind, and the ball of fire at the target. */
#include "blaster.h"

#define BEAM_GROWS 6                    /* frames the shot takes to its target */
#define FIREBALL_SHAPES 8

extern s32 blaster_shot_model_first[];
extern s32 blaster_shot_model_second[];
extern s32 blaster_shot_model_third[];
extern s32 blaster_fireball_model[];
extern SVECTOR blaster_trail_ring_turn;
extern ModelDrawRequest blaster_trail_ring_request;
extern s16 blaster_beam_brightness;
extern ModelDrawRequest blaster_beam_request;
extern SVECTOR blaster_beam_turn;
extern s16 blaster_shot_brightness;
extern VECTOR blaster_shot_size;
extern ModelDrawRequest blaster_shot_request;
extern TintedSpriteRequest blaster_shot_glow_request;
extern SVECTOR blaster_shot_turn;
extern ModelDrawRequest blaster_fireball_request;
extern s32 *blaster_fireball_shapes[FIREBALL_SHAPES];
extern SpriteFrameRequest blaster_fireball_glow_request;
extern SVECTOR blaster_shot_place;

/*
 * @routine m_blaster 801B0778 DrawBlasterTrailRing
 * WHAT IT DOES: Draws a ring that the shot leaves behind.
 * HOW: Shows from frame 2 on, turned the way the shot goes. Shrinks by 800 a frame and fades. Ends at 10.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBlasterTrailRing(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (task->frame > 1) {
        RotMatrixYXZ(&blaster_trail_ring_turn, &world);
        MulMatrix0(&blaster_way_matrix, &world, &world);
        scale.vx = scale.vy = scale.vz = 0x2000 - task->frame * 800;
        ScaleMatrix(&world, &scale);
        world.t[0] = task->place.vx;
        world.t[1] = task->place.vy;
        world.t[2] = task->place.vz;
        CompMatrix(&battle_camera_matrix, &world, &screen);
        SetRotMatrix(&screen);
        SetTransMatrix(&screen);
        SetFarColor(0, 0, 0);
        blaster_trail_ring_request.fade = task->frame * 400;
        blaster_next_packet = DrawEffectModel(&blaster_trail_ring_request, battle_frame->depths, 12, blaster_next_packet);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_blaster 801B08FC DrawBlasterBeam
 * WHAT IT DOES: Draws the beam from the muzzle to the shot.
 * HOW: One model twice, the second time half as thick. For six frames it gets longer and thinner; then it fades. Ends at 10.
 * Entry: nothing; the running task holds the place and in valueD the length. Exit: the packet pointer moves on.
 */
void DrawBlasterBeam(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;
    s16 grown;

    task = &effect_tasks[current_effect_task];
    grown = task->frame < BEAM_GROWS ? task->frame : BEAM_GROWS;
    RotMatrixYXZ(&blaster_beam_turn, &world);
    MulMatrix0(&blaster_way_matrix, &world, &world);
    scale.vx = scale.vz = 0x4000 - grown * 1024;
    scale.vy = task->valueD * grown / BEAM_GROWS;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    blaster_beam_request.fade = 0x1000 - blaster_beam_brightness * 128;
    blaster_next_packet = DrawEffectModel(&blaster_beam_request, battle_frame->depths, 12, blaster_next_packet);
    RotMatrixYXZ(&blaster_beam_turn, &world);
    MulMatrix0(&blaster_way_matrix, &world, &world);
    scale.vx = scale.vz = 0x2000 - grown * 512;
    scale.vy = task->valueD * grown / BEAM_GROWS;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    blaster_next_packet = DrawEffectModel(&blaster_beam_request, battle_frame->depths, 12, blaster_next_packet);
    if (!battle_paused) {
        if (task->frame > BEAM_GROWS) {
            blaster_beam_brightness -= 2;
        }
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_blaster 801B0BC4 DrawBlasterShot
 * WHAT IT DOES: Draws the shot itself on its way to the target.
 * HOW: Its place is the distance it has gone, turned the way the shot points. Three models and a light that flickers. In its first five frames it
 *      leaves a ring behind. It arrives after six frames, fades, and ends at 10.
 * Entry: nothing; the running task holds the muzzle's place and in valueD the distance. Exit: the packet pointer moves on.
 */
void DrawBlasterShot(void)
{
    MATRIX world;
    MATRIX screen;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *ring;
    s16 gone;

    task = &effect_tasks[current_effect_task];
    gone = task->frame < BEAM_GROWS ? task->frame : BEAM_GROWS;
    blaster_shot_place.vx = 0;
    blaster_shot_place.vy = 0;
    blaster_shot_place.vz = task->valueD * gone / BEAM_GROWS;
    blaster_way_matrix.t[0] = task->place.vx;
    blaster_way_matrix.t[1] = task->place.vy;
    blaster_way_matrix.t[2] = task->place.vz;
    SetRotMatrix(&blaster_way_matrix);
    SetTransMatrix(&blaster_way_matrix);
    RotTransSV(&blaster_shot_place, &blaster_shot_place, &flag);
    RotMatrixYXZ(&blaster_shot_turn, &world);
    MulMatrix0(&blaster_way_matrix, &world, &world);
    ScaleMatrix(&world, &blaster_shot_size);
    world.t[0] = blaster_shot_place.vx;
    world.t[1] = blaster_shot_place.vy;
    world.t[2] = blaster_shot_place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    blaster_shot_request.fade = 0x1000 - blaster_shot_brightness * 512;
    SetFarColor(0, 0, 0);
    blaster_shot_request.model = blaster_shot_model_first;
    blaster_next_packet = DrawEffectModel(&blaster_shot_request, battle_frame->depths, 12, blaster_next_packet);
    blaster_shot_request.model = blaster_shot_model_second;
    blaster_next_packet = DrawEffectModel(&blaster_shot_request, battle_frame->depths, 12, blaster_next_packet);
    blaster_shot_request.model = blaster_shot_model_third;
    blaster_next_packet = DrawEffectModel(&blaster_shot_request, battle_frame->depths, 12, blaster_next_packet);
    PlaceScaledBillboard(&blaster_shot_place, 0x3000, 0);
    blaster_shot_glow_request.colour.r = blaster_shot_glow_request.colour.g = blaster_shot_glow_request.colour.b = blaster_shot_brightness * 20;
    blaster_shot_glow_request.frame = task->frame % 2;
    blaster_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&blaster_shot_glow_request, battle_frame->depths, 12, blaster_next_packet);
    if (!battle_paused) {
        if (task->frame < 5) {
            ring = &effect_tasks[StartEffectTask(DrawBlasterTrailRing)];
            ring->place.vx = blaster_shot_place.vx;
            ring->place.vy = blaster_shot_place.vy;
            ring->place.vz = blaster_shot_place.vz;
        }
        if (task->frame > BEAM_GROWS) {
            blaster_shot_brightness -= 2;
        }
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_blaster 801B0F50 DrawBlasterFireball
 * WHAT IT DOES: Draws the ball of fire at the target.
 * HOW: Its size swells and sinks with half a sine wave. A model that stays, a second that is another of eight in each frame, and a light that
 *      flickers. Ends at 40.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBlasterFireball(void)
{
    MATRIX world;
    MATRIX screen;
    SVECTOR turn;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    scale.vx = scale.vy = scale.vz = rsin(task->frame * 51) * 0x3000 >> 12;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    blaster_fireball_request.model = blaster_fireball_model;
    blaster_next_packet = DrawEffectModel(&blaster_fireball_request, battle_frame->depths, 12, blaster_next_packet);
    blaster_fireball_request.model = blaster_fireball_shapes[task->frame % FIREBALL_SHAPES];
    blaster_next_packet = DrawEffectModel(&blaster_fireball_request, battle_frame->depths, 12, blaster_next_packet);
    PlaceScaledBillboard(&task->place, 0x3000, 0);
    blaster_fireball_glow_request.frame = task->frame % 2;
    blaster_next_packet = DrawEffectSpriteFrame(&blaster_fireball_glow_request, battle_frame->depths, 12, blaster_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

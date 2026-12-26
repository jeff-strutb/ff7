/* The shots of Emerald Beam: the balls of light with their tails, the rings they leave behind, and the explosions where they hit. */
/* @build old late */
#include "emerald_beam.h"

#define TAIL_LENGTH 6
#define FLIGHT 8                        /* frames from the eye to the ground */
#define SPREAD 600                      /* how far an explosion lies from where the shot hits, at most */
#define RING_FADE_STEP 682

extern s32 emerald_ring_model[];
extern VECTOR emerald_ring_axis;
extern SpriteFrameRequest emerald_explosion_request;
extern SpriteFrameRequest emerald_shot_request;

/*
 * @routine m_wep3 801B048C AddEmeraldBeamTailPoint
 * WHAT IT DOES: Adds a place to the tail of a shot.
 * HOW: The tail is a ring. When it is full the oldest place goes. The numbers of the newest place and the one before it are kept.
 * Entry: the tail and the place; the tail keeps its address only. Exit: the tail.
 */
void AddEmeraldBeamTailPoint(ShotTail *tail, SVECTOR *place)
{
    s32 head, first, count, size;

    tail->beforeLast = tail->last;
    tail->last = tail->head;
    head = tail->last;
    first = tail->first;
    count = tail->count;
    size = tail->size;
    tail->places[head] = place;
    head++;
    count++;
    if (head >= size) {
        head = 0;
    }
    if (count >= size) {
        count = size;
    }
    if (head == first) {
        first++;
        count--;
        if (first >= size) {
            first = 0;
        }
    }
    tail->head = head;
    tail->first = first;
    tail->count = count;
    tail->size = size;
}

/*
 * @routine m_wep3 801B067C DrawEmeraldBeamExplosion
 * WHAT IT DOES: Draws one explosion.
 * HOW: It waits its own number of frames first. Then the sprite shows a new picture in every frame and ends after frame 15. While the battle is
 *      paused it is drawn but does not go on.
 * Entry: nothing; the running task is the explosion: target is its wait and valueC its size. Exit: the packet pointer moves on.
 */
void DrawEmeraldBeamExplosion(void)
{
    MovingEffectTask *explosion;

    explosion = &effect_tasks[current_effect_task];
    if (explosion->target > 0) {
        if (!battle_paused) {
            explosion->target--;
        }
    } else {
        emerald_explosion_request.frame = explosion->frame;
        PlaceScaledBillboard(&explosion->place, explosion->valueC, -(explosion->valueC >> 3));
        emerald_beam_packets = DrawEffectSpriteFrame(&emerald_explosion_request, battle_frame->depths, 12, emerald_beam_packets);
        if (explosion->frame >= 15) {
            explosion->state = -1;
        }
        if (!battle_paused) {
            explosion->frame++;
        }
    }
}

/*
 * @routine m_wep3 801B0774 DrawEmeraldBeamShotBall
 * WHAT IT DOES: Moves one shot and draws it with its tail.
 * HOW: A ball is drawn at every place of the tail, the oldest first, and each is a third larger than the one before. The shot moves for 8 frames and
 *      ends after frame 11. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the shot: valueD is the number of its tail. Exit: the packet pointer moves on.
 */
void DrawEmeraldBeamShotBall(void)
{
    s32 spare[4];               /* never used; the original keeps room for it */
    MovingEffectTask *shot;
    ShotTail *tail;
    SVECTOR *places;
    s32 i, n, size;

    shot = &effect_tasks[current_effect_task];
    tail = &emerald_shot_tails[shot->valueD];
    places = emerald_shot_places[shot->valueD];
    size = 0xC80;
    n = tail->first;
    for (i = 0; i < tail->count; n++, i++) {
        if (n >= tail->size) {
            n = 0;
        }
        PlaceScaledBillboard(tail->places[n], size, -(size >> 4));
        emerald_beam_packets = DrawEffectSpriteFrame(&emerald_shot_request, battle_frame->depths, 12, emerald_beam_packets);
        size += size / 3;
    }
    if (shot->frame >= 11) {
        shot->state = -1;
    }
    if (!battle_paused) {
        places[tail->head] = shot->place;
        AddEmeraldBeamTailPoint(tail, &places[tail->head]);
        if (shot->frame < FLIGHT) {
            shot->place.vx += shot->step.vx;
            shot->place.vy += shot->step.vy;
            shot->place.vz += shot->step.vz;
        }
        shot->frame++;
    }
}

/*
 * @routine m_wep3 801B096C DrawEmeraldBeamRing
 * WHAT IT DOES: Draws one ring of light that grows out of the eye.
 * HOW: The ring is turned from its own axis to the direction of the beam. It grows faster in every frame, goes dark from frame 4 on and ends after
 *      frame 10. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the ring: valueC is its size. Exit: the packet pointer moves on.
 */
void DrawEmeraldBeamRing(void)
{
    SVECTOR spare;              /* never used; the original keeps room for it */
    MATRIX matrix;
    VECTOR scale;
    VECTOR axis;
    MovingEffectTask *ring;
    ModelDrawRequest *request;

    ring = &effect_tasks[current_effect_task];
    BuildAxisAngleMatrix(AngleBetweenVectors(&emerald_ring_axis, &emerald_beam_direction, &axis), &matrix, &axis);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    scale.vx = scale.vy = scale.vz = ring->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = emerald_ring_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_BOTH_SIDES | DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (ring->frame >= 4) {
        request->fade = (ring->frame - 4) * RING_FADE_STEP;
    }
    SetFarColor(0, 0, 0);
    emerald_beam_packets = DrawEffectModel(request, battle_frame->depths, 12, emerald_beam_packets);
    if (ring->frame >= 10) {
        ring->state = -1;
    }
    if (!battle_paused) {
        ring->valueC += ring->stepC;
        ring->stepC += ring->stepC >> 4;
        ring->frame++;
    }
}

/*
 * @routine m_wep3 801B10EC RunEmeraldBeamShot
 * WHAT IT DOES: The timetable of one shot: it leaves the eye, and explosions follow where it hits.
 * HOW: In frame 0 the shot begins with an empty tail, and every second shot also makes a ring. In frame 11 three explosions of about 3 times their
 *      size begin around the place of the hit, and the timetable ends. Nothing happens while the battle is paused.
 * Entry: nothing; the running task is the timetable: place is where the shot hits and target the number of its tail. Exit: the tasks of the shot, the
 *        ring and the explosions.
 */
void RunEmeraldBeamShot(void)
{
    MovingEffectTask *hit;
    MovingEffectTask *made;
    MovingEffectTask *shot;
    s32 i, size, part;

    if (!battle_paused) {
        hit = &effect_tasks[current_effect_task];
        if (hit->frame == 0) {
            if (!(hit->target & 1)) {
                made = &effect_tasks[StartEffectTask(DrawEmeraldBeamRing)];
                made->place = emerald_beam_eye;
                made->valueC = made->stepC = 0x61D;
            }
            shot = &effect_tasks[StartEffectTask(DrawEmeraldBeamShotBall)];
            shot->place = emerald_beam_eye;
            shot->step.vx = (hit->place.vx - shot->place.vx) / FLIGHT;
            shot->step.vy = (hit->place.vy - shot->place.vy) / FLIGHT;
            shot->step.vz = (hit->place.vz - shot->place.vz) / FLIGHT;
            shot->valueC = 0xC80;
            shot->valueD = hit->target;
            emerald_shot_tails[shot->valueD].head = emerald_shot_tails[shot->valueD].first = emerald_shot_tails[shot->valueD].count = 0;
            emerald_shot_tails[shot->valueD].size = TAIL_LENGTH;
            emerald_shot_tails[shot->valueD].last = -1;
            emerald_shot_places[shot->valueD][0] = shot->place;
            AddEmeraldBeamTailPoint(&emerald_shot_tails[shot->valueD], emerald_shot_places[shot->valueD]);
        }
        if (hit->frame == 11) {
            size = 0x30C0;
            for (i = 0; i < 3; i++) {
                made = &effect_tasks[StartEffectTask(DrawEmeraldBeamExplosion)];
                made->place = hit->place;
                made->place.vx += SPREAD - rand() % (SPREAD * 2);
                made->place.vy += SPREAD - rand() % (SPREAD * 2);
                made->place.vz += SPREAD - rand() % (SPREAD * 2);
                part = rand() % 0xA00 + 0xC00;
                made->valueC = size * part >> 12;
                made->target = rand() % 6;
            }
            hit->state = -1;
        }
        if (hit->frame >= 30) {
            hit->state = -1;
        }
        hit->frame++;
    }
}

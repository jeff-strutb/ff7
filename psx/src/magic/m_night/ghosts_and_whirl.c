/* What flies round the target of Nightmare: the ghosts with their trails, the streaks, the sparks and the whirl. */
#include "nightmare.h"

#define TRAIL_PLACES 8

extern s32 nightmare_ghost_model[];
extern s32 nightmare_streak_model[];
extern VECTOR nightmare_ghost_front;
extern TintedSpriteRequest nightmare_trail_request;
extern SpriteFrameRequest nightmare_spark_request;
extern SVECTOR nightmare_ghost_places[GHOSTS][TRAIL_ROOM];

/*
 * @routine m_night 801B0F4C UpdateNightmareGhost
 * WHAT IT DOES: Flies one of the four ghosts round the target and draws it with its trail.
 * HOW: It waits for its delay first. Its place goes round the middle and up, faster and faster, and is kept in a ring of eight. The ghost looks
 *      along the way between the last two places: it is turned flat first, then up. It comes out of black in 4 frames and goes back from frame 20
 *      on. The trail is a picture for each place in the ring. It ends after 28 frames.
 * Entry: nothing; the running task holds the middle, the delay in the fourth value of its place, the angle with its step in stepX and stepY, the
 *        distance in stepZ, the size in valueD, the step up in stepD and the ghost's number in valueE. Exit: the packet pointer moves on.
 */
void UpdateNightmareGhost(void)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    MATRIX upward;
    VECTOR scale;
    VECTOR flat;
    VECTOR way;
    ShownEffectTask *ghost;
    GhostTrail *trail;
    SVECTOR *places;
    ModelDrawRequest *request;
    s32 n;
    s32 number;
    s32 i;
    u8 light;

    ghost = RUNNING_TASK;
    trail = &nightmare_ghost_trails[ghost->valueE];
    places = nightmare_ghost_places[ghost->valueE];
    if (ghost->valueF < ghost->place.pad) {
        if (!battle_paused) {
            ghost->valueF++;
        }
    } else {
        turn.vx = 0;
        turn.vy = ghost->stepX;
        turn.vz = 0;
        RotMatrix(&turn, &matrix);
        place.vx = 0;
        place.vy = 0;
        place.vz = -ghost->stepZ;
        ApplyMatrixSV(&matrix, &place, &place);
        place.vx += ghost->place.vx;
        place.vy += ghost->place.vy;
        place.vz += ghost->place.vz;
        if (!battle_paused) {
            places[trail->head] = place;
            AddNightmareTrailPlace(trail, &places[trail->head]);
        }
        if (ghost->frame == 0) {
            if (!battle_paused) {
                ghost->frame++;
                ghost->stepX += ghost->stepY;
            }
        } else {
            n = trail->last;
            number = trail->beforeLast;
            flat.vx = places[n].vx - places[number].vx;
            flat.vy = 0;
            flat.vz = places[n].vz - places[number].vz;
            VectorNormal(&flat, &flat);
            i = AngleBetweenVectors(&nightmare_ghost_front, &flat, &way);
            BuildAxisAngleMatrix(i, &matrix, &way);
            way.vx = places[n].vx - places[number].vx;
            way.vy = places[n].vy - places[number].vy;
            way.vz = places[n].vz - places[number].vz;
            VectorNormal(&way, &way);
            i = AngleBetweenVectors(&flat, &way, &way);
            BuildAxisAngleMatrix(i, &upward, &way);
            MulMatrix2(&upward, &matrix);
            matrix.t[0] = places[n].vx;
            matrix.t[1] = places[n].vy;
            matrix.t[2] = places[n].vz;
            scale.vx = scale.vy = scale.vz = ghost->valueD;
            ScaleMatrix(&matrix, &scale);
            CompMatrix(&battle_camera_matrix, &matrix, &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            request = FAST_REQUEST;
            request->model = nightmare_ghost_model;
            request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            request->textureScroll = 0;
            request->fade = 0;
            request->texturePage = 0;
            request->palette = 0;
            if (ghost->frame < 4) {
                request->fade = 0x1000 - ghost->frame * 512;
                light = ghost->frame * 14;
            } else if (ghost->frame >= 20) {
                n = ghost->frame - 20;
                request->fade = n * 512;
                light = 112 - n * 14;
            } else {
                request->fade = 0;
                light = 112;
            }
            SetFarColor(0, 0, 0);
            DRAW_MODEL(request, nightmare_packet_pointer);
            nightmare_trail_request.colour.r = nightmare_trail_request.colour.g = nightmare_trail_request.colour.b = light;
            number = 7200;
            n = trail->first;
            for (i = 0; i < trail->count; n++, i++) {
                if (n >= TRAIL_PLACES) {
                    n = 0;
                }
                nightmare_trail_request.frame = i * 2;
                PlaceScaledBillboard(trail->points[n], number, -(number >> 4));
                DRAW_SPRITE(&nightmare_trail_request, nightmare_packet_pointer);
            }
            if (ghost->frame >= 28) {
                ghost->state = -1;
            }
            if (!battle_paused) {
                ghost->stepX += ghost->stepY;
                ghost->stepY += ghost->stepY >> 6;
                ghost->place.vy += ghost->stepD;
                if (ghost->frame < 12) {
                    ghost->stepD += ghost->stepD >> 4;
                } else {
                    ghost->stepD += ghost->stepD / 12;
                }
                ghost->frame++;
            }
        }
    }
}

/*
 * @routine m_night 801B14C8 UpdateNightmareStreak
 * WHAT IT DOES: Draws one of the streaks that go round the target, and lets it grow.
 * HOW: The first third of its time takes it from red to violet and the second one to blue; from the ninth frame on it gets dark. It turns about
 *      the upright axis and grows faster and faster.
 * Entry: nothing; the running task holds the place, the angle with its step in stepX and stepY, two more angles in stepZ and valueC, the size with
 *        its step in valueD and stepD, and how long it lasts in valueE. Exit: the packet pointer moves on.
 */
void UpdateNightmareStreak(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX leaning;
    VECTOR scale;
    ShownEffectTask *streak;
    NightWork *work;
    s32 part;
    s32 third;

    streak = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = streak->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = streak->place.vx;
    matrix.t[1] = streak->place.vy;
    matrix.t[2] = streak->place.vz;
    turn.vx = streak->stepZ;
    turn.vy = 0;
    turn.vz = streak->valueC;
    RotMatrix(&turn, &leaning);
    MulMatrix2(&leaning, &matrix);
    scale.vx = scale.vy = scale.vz = streak->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    work = NIGHT_WORK;
    work->model = nightmare_streak_model;
    work->order = battle_frame->depths;
    work->shift = 12;
    work->packet = nightmare_packet_pointer;
    third = streak->valueE / 3;
    if (streak->frame < third) {
        work->colour.r = 128;
        work->colour.g = 8;
        work->colour.b = 16;
        work->nextColour.r = 96;
        work->nextColour.g = 8;
        work->nextColour.b = 128;
        part = 0x1000 / third * streak->frame;
    } else if (streak->frame < third * 2) {
        work->colour.r = 96;
        work->colour.g = 8;
        work->colour.b = 128;
        work->nextColour.r = 16;
        work->nextColour.g = 8;
        work->nextColour.b = 128;
        part = 0x1000 / third * (streak->frame - third);
    } else if (streak->frame < 9) {
        work->colour.r = 16;
        work->colour.g = 8;
        work->colour.b = 128;
        work->nextColour.r = 16;
        work->nextColour.g = 8;
        work->nextColour.b = 128;
        part = 0;
    } else {
        work->colour.r = 16;
        work->colour.g = 8;
        work->colour.b = 128;
        work->nextColour.r = 0;
        work->nextColour.g = 0;
        work->nextColour.b = 0;
        part = (streak->frame - 9) * 512;
    }
    nightmare_packet_pointer = DrawNightmareStreak(work, part);
    if (streak->frame >= streak->valueE) {
        streak->state = -1;
    }
    if (!battle_paused) {
        streak->stepX += streak->stepY;
        streak->valueD += streak->stepD;
        streak->stepD += streak->stepD >> 4;
        streak->frame++;
    }
}

/*
 * @routine m_night 801B1860 UpdateNightmareSpark
 * WHAT IT DOES: Draws one of the sparks about the target.
 * HOW: An animated picture that faces the camera. It ends after 8 frames.
 * Entry: nothing; the running task holds the place, the size in valueD and the palette in stepD. Exit: the packet pointer moves on.
 */
void UpdateNightmareSpark(void)
{
    ShownEffectTask *spark;

    spark = RUNNING_TASK;
    nightmare_spark_request.frame = spark->frame | 0x8000;
    nightmare_spark_request.palette = spark->stepD;
    PlaceScaledBillboard(&spark->place, spark->valueD, -(spark->valueD >> 4));
    DRAW_SPRITE(&nightmare_spark_request, nightmare_packet_pointer);
    if (spark->frame >= 8) {
        spark->state = -1;
    }
    if (!battle_paused) {
        spark->frame++;
    }
}

/*
 * @routine m_night 801B1940 UpdateNightmareWhirl
 * WHAT IT DOES: Draws the whirl round the target.
 * HOW: It turns, slower and slower, gets wider all the time and higher for 22 frames. It gets darker from frame 24 on and ends after 36. A sound
 *      plays with its first frame.
 * Entry: nothing; the running task holds the place, the angle with its step in stepX and stepY, the width with its step in stepZ and valueB, the
 *        height with its step in valueC and stepC. Exit: the packet pointer moves on.
 */
void UpdateNightmareWhirl(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *whirl;

    whirl = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = whirl->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = whirl->place.vx;
    matrix.t[1] = whirl->place.vy;
    matrix.t[2] = whirl->place.vz;
    scale.vx = scale.vz = whirl->stepZ;
    scale.vy = whirl->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = nightmare_whirl_model;
    FAST_REQUEST->flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 128;
    FAST_REQUEST->texturePage = 32;
    FAST_REQUEST->palette = 0;
    if (whirl->frame >= 24) {
        FAST_REQUEST->fade -= (whirl->frame - 24) * 10;
    }
    DRAW_MODEL(FAST_REQUEST, nightmare_packet_pointer);
    if (whirl->frame >= 36) {
        whirl->state = -1;
    }
    if (!battle_paused) {
        whirl->stepX += whirl->stepY;
        whirl->stepY -= whirl->stepY >> 6;
        whirl->stepZ += whirl->valueB;
        if (whirl->frame < 22) {
            whirl->valueC += whirl->stepC;
        }
        if (whirl->frame == 0) {
            PlayEffectSound(41, GetSoundPan(&whirl->place), 539);
        }
        whirl->frame++;
    }
}

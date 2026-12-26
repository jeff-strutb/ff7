/* The stream of the foam: bubbles that turn round its middle, and the swirl they fly in. */
#include "foam.h"

#define NEW_IN_A_FRAME 4
#define LONGEST_AGE 25

/* A SpriteFrameRequest with its colour in bytes. */
typedef struct {
    SpriteAnimation *animation; /* 00 */
    u8 r, g, b, code;           /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} ColouredSpriteRequest;

extern ColouredSpriteRequest foam_bubble_request;
extern s16 foam_swirl_light;
extern VECTOR foam_swirl_scale;
extern ModelDrawRequest foam_swirl_request;

/*
 * @routine m_awa 801B0560 NewFoamBubble
 * WHAT IT DOES: Finds a free place for a bubble and marks it as used.
 * HOW: Goes through the table from the front.
 * Entry: nothing. Exit: the bubble with its age set to 0, or NULL when all are used.
 */
FoamBubble *NewFoamBubble(void)
{
    s16 i;

    for (i = 0; i < FOAM_BUBBLES; i++) {
        if (!foam_bubbles[i].used) {
            foam_bubbles[i].used = 1;
            foam_bubbles[i].age = 0;
            return &foam_bubbles[i];
        }
    }
    return NULL;
}

/*
 * @routine m_awa 801B05E0 DrawFoamBubbles
 * WHAT IT DOES: Draws all bubbles of the stream.
 * HOW: A bubble gets farther from the middle as it gets older, and with the stream's own width. Its angle and distance give a place
 *      that is turned the way the stream goes; to it comes the stream's start and its step for each frame of the bubble's age.
 *      After frame 16 it gets darker, and it gets larger all the time.
 * Entry: the stream's task. Exit: the packet pointer moves on.
 */
void DrawFoamBubbles(MovingEffectTask *stream)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    s32 flag;
    s16 light;
    s16 i;

    turn.vx = turn.vz = 0;
    turn.vy = stream->valueC;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    for (i = 0; i < FOAM_BUBBLES; i++) {
        if (foam_bubbles[i].used) {
            place.vx = rcos(foam_bubbles[i].angle) * foam_bubbles[i].distance * foam_bubbles[i].age / 20 * (stream->stepD + 0x100) >> 20;
            place.vy = rsin(foam_bubbles[i].angle) * foam_bubbles[i].distance * foam_bubbles[i].age / 20 * (stream->stepD + 0x100) >> 20;
            place.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&place, &place, &flag);
            place.vx += stream->place.vx + stream->step.vx * foam_bubbles[i].age;
            place.vy += stream->place.vy + stream->step.vy * foam_bubbles[i].age;
            place.vz += stream->place.vz + stream->step.vz * foam_bubbles[i].age;
            light = foam_bubbles[i].age < 17 ? 8 : LONGEST_AGE - foam_bubbles[i].age;
            PlaceScaledBillboard(&place, foam_bubbles[i].age * 64 + 0x800, 0);
            foam_bubble_request.r = foam_bubble_request.g = foam_bubble_request.b = light << 4;
            foam_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&foam_bubble_request, battle_frame->depths, 12, foam_packet);
        }
    }
}

/*
 * @routine m_awa 801B0904 RunFoamBubbles
 * WHAT IT DOES: Runs the bubbles of the stream: draws them, starts new ones and ends old ones.
 * HOW: Four new ones in each of the frames 1 to 24, at random angles and distances. All turn round the middle by the same angle. When
 *      the last one has ended, so does the task.
 * Entry: nothing; the running task is the stream. Exit: the table of bubbles is brought up to date.
 */
void RunFoamBubbles(void)
{
    MovingEffectTask *task;
    FoamBubble *bubble;
    s16 alive;
    s16 i;

    task = &effect_tasks[current_effect_task];
    DrawFoamBubbles(task);
    if (!battle_paused) {
        task->stepD += 8;
        if (task->frame > 0 && task->frame < 25) {
            for (i = 0; i < NEW_IN_A_FRAME; i++) {
                bubble = NewFoamBubble();
                if (bubble) {
                    bubble->distance = rand() % 800;
                    bubble->angle = rand() % 0x1000;
                }
            }
        }
        i = 0;
        for (alive = 0; i < FOAM_BUBBLES; i++) {
            if (foam_bubbles[i].used) {
                alive++;
                foam_bubbles[i].angle -= 0x80;
                if (++foam_bubbles[i].age == LONGEST_AGE) {
                    foam_bubbles[i].used = 0;
                }
            }
        }
        task->frame++;
        if (task->frame > 25 && !alive) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_awa 801B0B04 DrawFoamSwirl
 * WHAT IT DOES: Draws the swirl from the one actor to the other.
 * HOW: A model that turns round its own length, is as long as the way between the two and gets wider. It gets lighter in
 *      the first eight frames and darker in the last eight.
 * Entry: nothing; the running task holds place, turn, length and width. Exit: the packet pointer moves on.
 */
void DrawFoamSwirl(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->step.vx = -task->frame << 7;
    RotMatrixYXZ(&task->step, &world);
    foam_swirl_scale.vy = task->valueD;
    foam_swirl_scale.vx = foam_swirl_scale.vz = (task->stepD + 0x100) * 0x1A00 >> 8;
    ScaleMatrix(&world, &foam_swirl_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    foam_swirl_request.fade = foam_swirl_light << 4;
    foam_packet = DrawEffectModel(&foam_swirl_request, battle_frame->depths, 12, foam_packet);
    if (!battle_paused) {
        task->stepD += 8;
        if (task->frame < 8) {
            foam_swirl_light++;
        }
        if (task->frame > 37) {
            foam_swirl_light--;
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
        }
    }
}

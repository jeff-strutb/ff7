/* The smoke that shoots out where the block of ice breaks. */
#include "ice3_all.h"

#define PUFFS 8                         /* in each frame */
#define LARGEST_PUFF 11200

/* The task of one puff. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    VECTOR way;                 /* 0C: at length one */
    s16 size;                   /* 1C */
    s16 speed;                  /* 1E */
} PuffTask;

extern VECTOR ice3_all_puff_up;
extern SpriteFrameRequest ice3_all_puff_request[];

/*
 * @routine m_brizag2 801B3F24 RunIce3AllPuff
 * WHAT IT DOES: Draws one puff of smoke and moves it on.
 * HOW: The picture stands upright; it is turned so that it points the way the puff flies. Ends at 7, with its last picture.
 * Entry: nothing; the running task holds place, way, size and speed. Exit: the packet pointer moves on.
 */
void RunIce3AllPuff(void)
{
    PuffTask *task;
    IceWork *work;
    s32 speed;

    task = RUNNING(PuffTask);
    work = (IceWork *)FAST_RAM;
    work->way = task->way;
    BuildAxisAngleMatrix(AngleBetweenVectors(&ice3_all_puff_up, &work->way, &work->axis), &work->piece, &work->axis);
    work->piece.t[0] = task->place.vx;
    work->piece.t[1] = task->place.vy;
    work->piece.t[2] = task->place.vz;
    work->scale.vx = work->scale.vy = work->scale.vz = task->size;
    ScaleMatrix(&work->piece, &work->scale);
    CompMatrix(&battle_camera_matrix, &work->piece, &work->piece);
    SetRotMatrix(&work->piece);
    SetTransMatrix(&work->piece);
    ice3_all_puff_request[0].frame = task->frame;
    ice3_all_next_packet = DrawEffectSpriteFrame(ice3_all_puff_request, battle_frame->depths, 12, ice3_all_next_packet);
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        speed = task->speed;
        task->place.vx += speed * work->way.vx >> 12;
        task->place.vy += speed * work->way.vy >> 12;
        task->place.vz += speed * work->way.vz >> 12;
        task->frame++;
    }
}

/*
 * @routine m_brizag2 801B46E0 RunIce3AllSmoke
 * WHAT IT DOES: Sends out eight puffs of smoke in each of nine frames.
 * HOW: A puff starts on the ground or above it, half the spell's size from the middle or up to half as much again, and flies on outwards. Way, size
 *      and speed are random. Ends at 16.
 * Entry: nothing; the running task holds place and size. Exit: nothing.
 */
void RunIce3AllSmoke(void)
{
    VECTOR way;
    Ice3Task *task;
    PuffTask *puff;
    s32 largest;
    s32 spread;
    s32 distance;
    s32 part;
    s32 nearest;
    s32 i;

    task = RUNNING(Ice3Task);
    if (!battle_paused) {
        if (task->frame >= 1 && task->frame <= 9) {
            nearest = (s16)(task->size >> 1);
            spread = nearest >> 1;
            largest = LARGEST_PUFF;
            for (i = 0; i < PUFFS; i++) {
                puff = START(PuffTask, RunIce3AllPuff);
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = -(rand() % 0x800);
                way.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&way, &way);
                distance = nearest + rand() % spread;
                puff->place.vx = task->place.vx + (distance * way.vx >> 12);
                puff->place.vy = distance * way.vy >> 12;
                puff->place.vz = task->place.vz + (distance * way.vz >> 12);
                puff->way = way;
                part = rand() % 0x1100 + 0xA00;
                puff->size = largest * part >> 12;
                puff->speed = rand() % 210 + 130;
            }
        }
        if (task->frame >= 16) {
            task->state = -1;
        }
        task->frame++;
    }
}

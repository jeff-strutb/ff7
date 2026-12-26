/* An enemy skill that throws four streams of flames out of the attacker, and one hit on all targets. */
#include "../m_dokufuki/battle_effect_calls.h"

#define STREAMS 4
#define MOUTH_PART 2                    /* the body part the flames come out of */

/* One flame. */
typedef struct {
    s16 state;                  /* 00: -1 for a free place */
    s16 frame;                  /* 02 */
    SVECTOR start;              /* 04 */
    SVECTOR way;                /* 0C: how far it gets */
    s16 height;                 /* 14: what the flight adds to the way */
    s16 heightStep;             /* 16 */
    s16 heightChange;           /* 18: what the step grows by */
    s16 speed;                  /* 1A: the angle it has gone through after 20 frames */
    s16 unk1C;                  /* 1C */
    s16 frames;                 /* 1E: how long it lasts */
} FlameBit;

/* What the streams are worked out with, in the fast RAM. */
typedef struct {
    SVECTOR start;              /* 00 */
    SVECTOR way;                /* 08 */
    VECTOR moved;               /* 10 */
    MATRIX matrix;              /* 20 */
    s32 flag;                   /* 40 */
} StreamWork;

extern SpriteFrameRequest four_flames_request;
extern SVECTOR *four_flames_place_work;
extern SVECTOR four_flames_corners[STREAMS];
extern StreamWork *four_flames_stream_work;
extern void *four_flames_packets;
extern s32 four_flames_targets;
extern s32 four_flames_attacker;

extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);

extern void MakeMatrixRelative(MATRIX *base, MATRIX *matrix, MATRIX *result);
extern void UpdateFourFlames(void);
extern void ClearFourFlames(void);
extern FlameBit *TakeFourFlamesBit(void);

/*
 * @routine m_rollfire 801B0020 DrawFourFlamesBit
 * WHAT IT DOES: Draws one flame and moves it on.
 * HOW: A sine tells how much of its way the flame has gone; the height gets a part of its own that rises and falls. A flame that would be under the
 *      ground shows at random up to 99 above it. Its ten pictures are spread over the time it lasts.
 * Entry: the flame. Exit: the packet pointer moves on; the flame's place is free when its time is over.
 */
void DrawFourFlamesBit(FlameBit *flame)
{
    s32 part;

    part = rsin(flame->speed * flame->frame / 20);
    four_flames_place_work->vy = flame->start.vy + (flame->way.vy * part >> 12) + flame->height;
    if (four_flames_place_work->vy > 0) {
        four_flames_place_work->vy = -rand() % 100;
    }
    four_flames_place_work->vx = flame->start.vx + (flame->way.vx * part >> 12);
    four_flames_place_work->vz = flame->start.vz + (flame->way.vz * part >> 12);
    four_flames_request.frame = flame->frame * 10 / flame->frames;
    PlaceScaledBillboard(four_flames_place_work, 0x1800, -384);
    DRAW_SPRITE(&four_flames_request, four_flames_packets);
    if (!battle_paused) {
        flame->frame++;
        if (flame->frame >= flame->frames) {
            flame->state = -1;
        } else {
            flame->height += flame->heightStep;
            flame->heightStep += flame->heightChange;
        }
    }
}

/*
 * @routine m_rollfire 801B0384 EmitFourFlames
 * WHAT IT DOES: Starts new flames at the beginning of a stream.
 * HOW: Each starts up to 50 beside the place and gets its own time, length of way, height and speed by chance. The length also goes up and down with
 *      the frame.
 * Entry: the place, the direction, the frame, how many. Exit: the flames.
 */
void EmitFourFlames(SVECTOR *start, SVECTOR *way, s32 frame, s32 count)
{
    FlameBit *flame;
    s32 length;
    s32 i;

    for (i = 0; i < count; i++) {
        flame = TakeFourFlamesBit();
        flame->frames = rand() % 15 + 10;
        flame->start.vx = start->vx + (rand() % 100 - 50);
        flame->start.vy = start->vy + (rand() % 100 - 50);
        flame->start.vz = start->vz + (rand() % 100 - 50);
        length = (rsin((frame << 12) / 6) * 0x400 >> 12) + 0xE00 + rand() % 0x400;
        flame->way.vx = way->vx * length >> 12;
        flame->way.vy = way->vy * length >> 12;
        flame->way.vz = way->vz * length >> 12;
        flame->height = 0;
        flame->heightStep = 75;
        flame->heightChange = -(rand() % 5 + 5);
        flame->speed = rand() % 0x80 + 0x400;
    }
}

/*
 * @routine m_rollfire 801B0610 RunFourFlames
 * WHAT IT DOES: Runs the four streams of flames frame by frame.
 * HOW: Frame 0 empties the list of flames, starts the task that draws them and gives a sound. For 58 frames each stream gets two new flames; its
 *      place and direction come from the attacker's body part. Frame 50 tells the battle of the hits. The sound stops and the task ends at 78.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunFourFlames(void)
{
    MovingEffectTask *task;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            ClearFourFlames();
            StartEffectTask(UpdateFourFlames);
        }
        if (task->frame == 0) {
            PlayEffectSound(32, 64, 136);
        }
        if (task->frame >= 0 && task->frame < 58) {
            MakeMatrixRelative(&battle_camera_matrix, &battleModels[four_flames_attacker].parts[MOUTH_PART].matrix, &four_flames_stream_work->matrix);
            SetRotMatrix(&four_flames_stream_work->matrix);
            SetTransMatrix(&four_flames_stream_work->matrix);
            for (i = 0; i < STREAMS; i++) {
                RotTrans(&four_flames_corners[i], &four_flames_stream_work->moved, &four_flames_stream_work->flag);
                four_flames_stream_work->start.vx = four_flames_stream_work->moved.vx;
                four_flames_stream_work->start.vy = four_flames_stream_work->moved.vy;
                four_flames_stream_work->start.vz = four_flames_stream_work->moved.vz;
                four_flames_stream_work->way.vx = four_flames_corners[i].vx << 3;
                four_flames_stream_work->way.vy = four_flames_corners[i].vy << 3;
                four_flames_stream_work->way.vz = 2400;
                ApplyRotMatrix(&four_flames_stream_work->way, &four_flames_stream_work->moved);
                four_flames_stream_work->way.vx = four_flames_stream_work->moved.vx;
                four_flames_stream_work->way.vy = four_flames_stream_work->moved.vy;
                four_flames_stream_work->way.vz = four_flames_stream_work->moved.vz;
                EmitFourFlames(&four_flames_stream_work->start, &four_flames_stream_work->way, task->frame, 2);
            }
        }
        if (task->frame == 50) {
            for (i = 0; i < ACTORS; i++) {
                if (four_flames_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame == 78) {
            PlayEffectSound(32, 64, 0);
            task->state = -1;
        }
        task->frame++;
    }
}

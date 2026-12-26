/* Pieces of stone that tumble through the air: first those that fall from the summon as it rises, later those the
 * blast throws up. Both kinds take one of three models. */
#include "alexander.h"

typedef struct {
    s16 state;                  /* 00: which model; -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    u8 turnX, turnY, turnZ;     /* 14: 256 is a full turn */
    u8 unk17;                   /* 17 */
    s16 size;                   /* 18 */
    s16 push;                   /* 1A: speed upwards that dies out */
    s32 unk1C;                  /* 1C */
} TumblingEffectTask;

typedef struct {
    SVECTOR turn;               /* 00 */
    VECTOR scale;               /* 08 */
    MATRIX matrix;              /* 18 */
} PieceWork;

extern ModelDrawRequest falling_piece_request;
extern s32 *falling_piece_models[3];
extern PieceWork *falling_piece_work;
extern ModelDrawRequest blast_piece_request;
extern s32 *blast_piece_models[3];
extern PieceWork *blast_piece_work;

/*
 * @routine m_alex 801B3924 RunAlexanderFallingPiece
 * WHAT IT DOES: Draws and moves one piece that falls from the summon.
 * HOW: Solid for ten frames, then it fades out in five as a half clear model. It loses a sixteenth of its speed in each frame, falls faster
 *      by 50 and tumbles. It ends when it reaches the ground.
 * Entry: nothing; the running task is the piece. Exit: the packet pointer moves on.
 */
void RunAlexanderFallingPiece(void)
{
    TumblingEffectTask *piece;
    s32 frame;

    piece = (TumblingEffectTask *)&effect_tasks[current_effect_task];
    frame = piece->frame;
    if (frame < 10) {
        falling_piece_request.flags = DRAW_OWN_SHADE;
        falling_piece_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            falling_piece_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            falling_piece_request.fade = (frame << 12) / 5;
        } else {
            piece->state = -1;
            return;
        }
    }
    falling_piece_work->turn.vx = piece->turnX * 16;
    falling_piece_work->turn.vy = piece->turnY * 16;
    falling_piece_work->turn.vz = piece->turnZ * 16;
    RotMatrix(&falling_piece_work->turn, &falling_piece_work->matrix);
    falling_piece_work->matrix.t[0] = piece->place.vx;
    falling_piece_work->matrix.t[1] = piece->place.vy;
    falling_piece_work->matrix.t[2] = piece->place.vz;
    falling_piece_work->scale.vx = falling_piece_work->scale.vy = falling_piece_work->scale.vz = piece->size;
    ScaleMatrix(&falling_piece_work->matrix, &falling_piece_work->scale);
    CompMatrix(&summon_view, &falling_piece_work->matrix, &falling_piece_work->matrix);
    SetRotMatrix(&falling_piece_work->matrix);
    SetTransMatrix(&falling_piece_work->matrix);
    falling_piece_request.model = falling_piece_models[piece->state];
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&falling_piece_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        piece->frame++;
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        if (piece->place.vy > 0) {
            piece->state = -1;
        } else {
            piece->place.vz += piece->step.vz;
            piece->step.vx = piece->step.vx * 15 >> 4;
            piece->step.vy = (piece->step.vy * 15 >> 4) + 50;
            piece->step.vz = piece->step.vz * 15 >> 4;
            piece->turnX += 8;
            piece->turnY += 16;
            piece->turnZ += 32;
        }
    }
}

/*
 * @routine m_alex 801B3BAC StartAlexanderFallingPieces
 * WHAT IT DOES: Lets pieces fall from the summon for 50 frames.
 * HOW: Three in each frame, on an oval round the summon and 3000 to 7000 above its feet; they fly outwards at random speeds.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartAlexanderFallingPieces(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s32 angle;
    s32 speed;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            piece = &effect_tasks[StartEffectTask(RunAlexanderFallingPiece)];
            piece->state = rand() % 3;
            angle = rand() % 0xE00 - 0x300;
            piece->place.vx = rcos(angle) * 3000 >> 12;
            piece->place.vy = rand() % 4000 - 7000 + battleModels[SUMMON_ACTOR].y;
            piece->place.vz = (rsin(angle) * 1500 >> 12) - 500;
            speed = rand() % 70 + 80;
            piece->step.vx = speed * rcos(angle) >> 12;
            piece->step.vy = 0;
            piece->step.vz = speed * rsin(angle) >> 12;
            piece->valueD = rand() % 256 + 80;
        }
        task->frame++;
        if (task->frame >= 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_alex 801B5850 RunAlexanderBlastPiece
 * WHAT IT DOES: Draws and moves one piece the blast throws up.
 * HOW: Solid for eight frames, then it fades out in six as a half clear model. It goes straight up by 30 and by a push that
 *      loses three sixteenths in each frame, and it tumbles.
 * Entry: nothing; the running task is the piece. Exit: the packet pointer moves on.
 */
void RunAlexanderBlastPiece(void)
{
    TumblingEffectTask *piece;
    s32 frame;

    piece = (TumblingEffectTask *)&effect_tasks[current_effect_task];
    frame = piece->frame;
    if (frame < 8) {
        blast_piece_request.flags = DRAW_OWN_SHADE;
        blast_piece_request.fade = 0;
    } else {
        frame -= 8;
        if (frame < 6) {
            blast_piece_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            blast_piece_request.fade = (frame << 12) / 6;
        } else {
            piece->state = -1;
            return;
        }
    }
    blast_piece_work->turn.vx = piece->turnX * 16;
    blast_piece_work->turn.vy = piece->turnY * 16;
    blast_piece_work->turn.vz = piece->turnZ * 16;
    RotMatrix(&blast_piece_work->turn, &blast_piece_work->matrix);
    blast_piece_work->matrix.t[0] = piece->place.vx;
    blast_piece_work->matrix.t[1] = piece->place.vy;
    blast_piece_work->matrix.t[2] = piece->place.vz;
    blast_piece_work->scale.vx = blast_piece_work->scale.vy = blast_piece_work->scale.vz = piece->size;
    ScaleMatrix(&blast_piece_work->matrix, &blast_piece_work->scale);
    CompMatrix(&summon_view, &blast_piece_work->matrix, &blast_piece_work->matrix);
    SetRotMatrix(&blast_piece_work->matrix);
    SetTransMatrix(&blast_piece_work->matrix);
    blast_piece_request.model = blast_piece_models[piece->state];
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&blast_piece_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        piece->frame++;
        piece->place.vy += piece->push - 30;
        piece->push = piece->push * 13 >> 4;
        piece->turnX += 4;
        piece->turnY += 8;
        piece->turnZ += 21;
    }
}

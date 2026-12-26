/* The beam of the summon Bahamut: the light that gathers before its mouth, the lines that run into it, and the beam with
 * the rings round it. */
#include "bahamut_program.h"

#define LINE_RATE 1024                  /* lines in each frame, in 256ths */
#define BEAM_LENGTH 15000
#define BEAM_MODEL_LENGTH 1800          /* the model itself is 4026 long, so the body reaches back past its start */
#define LARGEST_SCALE 0x7FFF

/* What the beam starts: a ring or the flash at its end. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: of a ring only z, how far along the beam it stands */
    u8 unk0C[8];                /* 0C */
    s16 size;                   /* 14: of the flash */
    s16 unk16;                  /* 16 */
    MATRIX *beam;               /* 18: of a ring */
    s32 unk1C;                  /* 1C */
} BeamPartTask;

typedef struct {
    SVECTOR near;               /* 00 */
    SVECTOR far;                /* 08 */
    MATRIX matrix;              /* 10 */
    s32 depth;                  /* 30 */
    s32 fade;                   /* 34 */
    s32 flag;                   /* 38 */
} LineWork;

typedef struct {
    VECTOR scale;               /* 00 */
    u8 unk10[8];                /* 10 */
    MATRIX matrix;              /* 18 */
} RingWork;

typedef struct {
    SVECTOR point;              /* 00 */
    MATRIX beam;                /* 08 */
    MATRIX part;                /* 28 */
} BeamWork;

/* LINE_G2 with its colours and points as words. */
typedef struct {
    u32 tag, colour0;
    u32 point0, colour1, point1;
} PsxShadedLine;

extern ModelDrawRequest mouth_light_request;
extern LineWork *mouth_line_work;
extern ModelDrawRequest beam_ring_request;
extern MATRIX beam_ring_matrix;
extern RingWork *beam_ring_work;
extern ModelDrawRequest beam_tip_request;
extern ModelDrawRequest beam_request;
extern MATRIX beam_matrix;
extern MATRIX beam_tip_matrix;
extern VECTOR beam_tip_scale;
extern VECTOR beam_scale;
extern BeamWork *beam_work;

/*
 * @routine m_vahamut 801B2464 DrawBahamutCharge
 * WHAT IT DOES: Draws the light that gathers before the summon's mouth.
 * HOW: One flat model that is turned to the camera, drawn before everything else. It grows for 25 frames, waits for five, then grows
 *      to more than ten times the size in five frames while it fades out.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutCharge(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 25) {
        size = frame * 0x180 / 25;
        mouth_light_request.fade = 0;
    } else {
        frame -= 25;
        if (frame < 5) {
            size = 0x180;
            mouth_light_request.fade = 0;
        } else {
            frame -= 5;
            if (frame < 5) {
                size = frame * 0xE80 / 5 + 0x180;
                mouth_light_request.fade = (frame << 12) / 5;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    PlaceBahamutBillboard(&mouth_place, size, 0);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&mouth_light_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut 801B25E4 DrawBahamutStreak
 * WHAT IT DOES: Draws one line that runs into the light before the summon's mouth.
 * HOW: The line lies on the x axis of a turned space with the light in its middle. Its near end goes a tenth of the way in each frame.
 *      The line gets shorter from 500 to nothing over its ten frames. The near end is yellow, the far end half as bright.
 * Entry: nothing; the running task holds the turn (step), the distance (place.vx) and its change (place.vy). Exit: the packet pointer
 *        moves on.
 */
void DrawBahamutStreak(void)
{
    MovingEffectTask *task;
    PsxShadedLine *line;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        task->place.vx += task->place.vy;
    }
    RotMatrixYXZ(&task->step, &mouth_line_work->matrix);
    mouth_line_work->matrix.t[0] = mouth_place.vx;
    mouth_line_work->matrix.t[1] = mouth_place.vy;
    mouth_line_work->matrix.t[2] = mouth_place.vz;
    CompMatrix(&summon_view, &mouth_line_work->matrix, &mouth_line_work->matrix);
    SetRotMatrix(&mouth_line_work->matrix);
    SetTransMatrix(&mouth_line_work->matrix);
    line = battle_packet_pointer;
    done = (task->frame << 12) / 10;
    done = EaseBahamutMove(done, 511);
    mouth_line_work->near.vx = task->place.vx;
    mouth_line_work->near.vy = 0;
    mouth_line_work->near.vz = 0;
    mouth_line_work->far.vx = task->place.vx + ((0x1000 - done) * 500 >> 12);
    mouth_line_work->far.vy = mouth_line_work->far.vz = 0;
    mouth_line_work->depth = RotTransPers3(&mouth_line_work->near, &mouth_line_work->far, &mouth_line_work->far,
        &line->point0, &line->point1, &line->point1, &mouth_line_work->fade, &mouth_line_work->flag);
    if (!(mouth_line_work->flag & TOO_FAR_OUT)) {
        line->tag = 0x04000000;
        line->colour0 = 0x5200FFFF;
        line->colour1 = 0x02008080;
        AddPrim(&battle_frame->depths[mouth_line_work->depth >> 2], line);
        battle_packet_pointer = line + 1;
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut 801B2810 StartBahamutStreaks
 * WHAT IT DOES: Sends lines into the light before the summon's mouth for 30 frames.
 * HOW: Four in each frame, from random sides and from 1000 to 1500 away.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartBahamutStreaks(void)
{
    MovingEffectTask *task;
    MovingEffectTask *line;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * LINE_RATE & 0xFF) + LINE_RATE;
        while (due >= 256) {
            line = &effect_tasks[StartEffectTask(DrawBahamutStreak)];
            line->step.vx = rand() & 0xFFF;
            line->step.vy = -0x400;
            line->step.vz = rand() % 0x800 - 0x400;
            line->place.vx = rand() % 500 + 1000;
            line->place.vy = -line->place.vx / 10;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut 801B2BEC DrawBahamutBreathRing
 * WHAT IT DOES: Draws one ring round the beam.
 * HOW: Stands where the beam's tip was when it was made. It grows for ten frames, fast at first, and fades out in the last five.
 * Entry: nothing; the running task holds the beam's matrix and the distance. Exit: the packet pointer moves on.
 */
void DrawBahamutBreathRing(void)
{
    BeamPartTask *ring;
    s32 frame;
    s32 done;

    ring = (BeamPartTask *)&effect_tasks[current_effect_task];
    frame = ring->frame;
    if (frame < 5) {
        beam_ring_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 5) {
            beam_ring_request.fade = (frame << 12) / 5;
        } else {
            ring->state = -1;
            return;
        }
    }
    CompMatrix(&summon_view, ring->beam, &beam_ring_work->matrix);
    beam_ring_matrix.t[2] = -ring->place.vz;
    CompMatrix(&beam_ring_work->matrix, &beam_ring_matrix, &beam_ring_work->matrix);
    done = (ring->frame << 12) / 10;
    done = EaseBahamutMove(done, 1023);
    beam_ring_work->scale.vx = beam_ring_work->scale.vy = beam_ring_work->scale.vz = done * 0x1200 >> 12;
    ScaleMatrix(&beam_ring_work->matrix, &beam_ring_work->scale);
    SetRotMatrix(&beam_ring_work->matrix);
    SetTransMatrix(&beam_ring_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&beam_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
    }
}

/*
 * @routine m_vahamut 801B2DA8 DrawBahamutBreath
 * WHAT IT DOES: Shoots the beam from the summon's mouth at the targets.
 * HOW: The beam points down along its own z axis. Its tip runs out 15000 in 30 frames, and every fifth frame a ring starts there. Then the tip
 *      stays, a flash goes off there, and the beam gets shorter towards it and fades out in five frames. The body is one model that is made
 *      longer and turns round itself; the tip is a small model that keeps its size.
 * Entry: nothing; the running task counts the frames and holds the body's turn (step). Exit: the packet pointer moves on.
 */
void DrawBahamutBreath(void)
{
    MovingEffectTask *task;
    BeamPartTask *made;
    s32 frame;
    s32 done;
    s32 tip;
    s32 length;
    long stretch;               /* the kind of number Sony's VECTOR holds */

    task = &effect_tasks[current_effect_task];
    CompMatrix(&summon_view, &beam_matrix, &beam_work->beam);
    if (!task->frame) {
        beam_work->point.vx = 0x630;
        beam_work->point.vy = 0;
        beam_work->point.vz = 0;
        RotMatrixYXZ(&beam_work->point, &beam_matrix);
    }
    frame = task->frame;
    if (frame < 30) {
        done = (frame << 12) / 30;
        length = done * BEAM_LENGTH >> 12;
        tip = length;
        beam_tip_request.fade = beam_request.fade = 0;
        if (!battle_paused && !(frame % 5)) {
            made = (BeamPartTask *)&effect_tasks[StartEffectTask(DrawBahamutBreathRing)];
            made->beam = &beam_matrix;
            made->place.vz = tip;
        }
    } else {
        frame -= 30;
        if (frame < 5) {
            tip = BEAM_LENGTH;
            done = (frame << 12) / 5;
            length = (done * -BEAM_LENGTH >> 12) + BEAM_LENGTH;
            beam_tip_request.fade = beam_request.fade = done;
            if (!battle_paused && !frame) {
                made = (BeamPartTask *)&effect_tasks[StartEffectTask(DrawBahamutLight)];
                beam_work->point.vx = 0;
                beam_work->point.vy = 0;
                beam_work->point.vz = -BEAM_LENGTH;
                ApplyMatrixSV(&beam_work->beam, &beam_work->point, &beam_work->point);
                made->place.vx = beam_work->point.vx + beam_work->beam.t[0];
                made->place.vy = beam_work->point.vy + beam_work->beam.t[1];
                made->place.vz = beam_work->point.vz + beam_work->beam.t[2];
                made->size = 0x2000;
            }
        } else {
            task->state = -1;
            return;
        }
    }
    beam_tip_matrix.t[2] = -tip + 1000;
    CompMatrix(&beam_work->beam, &beam_tip_matrix, &beam_work->part);
    ScaleMatrix(&beam_work->part, &beam_tip_scale);
    SetRotMatrix(&beam_tip_matrix);
    SetTransMatrix(&beam_work->part);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&beam_tip_request, battle_frame->depths, 12, battle_packet_pointer);
    RotMatrixYXZ(&task->step, &beam_work->part);
    beam_work->part.t[0] = 0;
    beam_work->part.t[1] = 0;
    beam_work->part.t[2] = -tip;
    CompMatrix(&beam_work->beam, &beam_work->part, &beam_work->part);
    stretch = (length << 12) / BEAM_MODEL_LENGTH;
    beam_scale.vz = stretch <= LARGEST_SCALE ? stretch : LARGEST_SCALE;
    ScaleMatrix(&beam_work->part, &beam_scale);
    SetRotMatrix(&beam_work->part);
    SetTransMatrix(&beam_work->part);
    battle_packet_pointer = DrawEffectModel(&beam_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->step.vz += 128;
    }
}

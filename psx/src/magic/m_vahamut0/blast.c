/* The blast at the targets the summon Bahamut ZERO ends with: a sheet of fire that is thrown up, a shell, rings, rays, bursts and flashes. */
#include "bahamut_zero.h"

#define CIRCLES 33
#define CIRCLE_POINTS 16
#define BLAST_FRAMES 89
#define SPARK_FRAMES 30

/* A piece of the sheet between two circles. */
typedef struct {
    SVECTOR *corners[4];        /* 00 */
    POLY_GT4 packets[2];        /* 10: one for each of the two pictures */
} BlastQuad;

/* The sheet of fire: circles of points round the middle, each with its height, and the quads between them. */
typedef struct {
    SVECTOR points[CIRCLES][CIRCLE_POINTS];             /* 00000 */
    BlastQuad quads[CIRCLES - 1][CIRCLE_POINTS];        /* 01080 */
    s32 heights[CIRCLES];       /* 10080: in 1024ths, below zero */
    s32 speeds[CIRCLES];        /* 10104 */
    CVECTOR colours[CIRCLES];   /* 10188 */
} BlastSheet;

typedef struct {
    MATRIX matrix;              /* 00 */
    VECTOR scale;               /* 20 */
    s32 depth;                  /* 30 */
    s32 cue;                    /* 34 */
    s32 flag;                   /* 38 */
} SheetWork;

typedef struct {
    u8 unk00[0x28];             /* 00 */
    s32 flag;                   /* 28 */
} FlashWork;

/* What DrawBahamutZeroBombFrame draws. */
typedef struct {
    SpriteAnimation *animation; /* 00 */
    u32 colour;                 /* 04: and the kind of the packets */
    u16 frame;                  /* 08 */
    u16 unk0A;                  /* 0A */
} PieceSpriteRequest;

extern SpriteAnimation bahamut_zero_burst_animation;
extern CVECTOR blast_sheet_colour;
extern s32 blast_sheet_side;
extern SheetWork *blast_sheet_work;
extern ModelDrawRequest blast_glow_request;
extern SVECTOR blast_glow_place;
extern ModelDrawRequest blast_shell_request;
extern ScaledWork *blast_shell_work;
extern ModelDrawRequest blast_ring_request;
extern ScaledWork *blast_ring_work;
extern ModelDrawRequest blast_line_request;
extern MATRIX blast_line_matrix;
extern MATRIX *blast_line_work;
extern PieceSpriteRequest bahamut_zero_burst_request;
extern ModelDrawRequest first_strike_request;
extern ModelDrawRequest second_strike_request;
extern MATRIX first_strike_matrix;
extern MATRIX second_strike_matrix;
extern FlashWork *strike_work;
extern BlastSheet *blast_sheet;

extern void *DrawBahamutZeroBombFrame(PieceSpriteRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine m_vahamut0 801B53C0 BuildBahamutZeroBlast
 * WHAT IT DOES: Builds the sheet of fire.
 * HOW: It lies in the memory behind the sparks. Each quad keeps where its four corners are, and both its packets get their texture: across
 *      half the circle one way and across the other half back again, down from the middle to the rim. All points lie on the ground at first.
 * Entry: nothing. Exit: blast_sheet is the sheet.
 */
void BuildBahamutZeroBlast(void)
{
    s32 top;
    s32 bottom;
    s32 i;
    s32 j;
    s32 k;
    s32 angle;
    u16 left;
    u16 right;
    BlastQuad *quad;

    blast_sheet = (BlastSheet *)(sparks + SPARKS);
    for (i = 0; i < CIRCLES - 1; i++) {
        top = i * 4;
        bottom = top + 4 < 128 ? top + 4 : 127;
        for (j = 0; j < CIRCLE_POINTS; j++) {
            quad = &blast_sheet->quads[i][j];
            quad->corners[0] = &blast_sheet->points[i][j];
            quad->corners[1] = &blast_sheet->points[i][(j + 1) % CIRCLE_POINTS];
            quad->corners[2] = &blast_sheet->points[i + 1][j];
            quad->corners[3] = &blast_sheet->points[i + 1][(j + 1) % CIRCLE_POINTS];
            if (j < CIRCLE_POINTS / 2) {
                left = j;
                right = j + 1;
            } else {
                left = CIRCLE_POINTS - j;
                right = left - 1;
            }
            left = left * 255 / 8;
            right = right * 255 / 8;
            for (k = 0; k < 2; k++) {
                quad->packets[k].tag = 0x0C000000;
                setColour0(&quad->packets[k], 0x3C808080);
                setColour1(&quad->packets[k], 0x3C808080);
                setColour2(&quad->packets[k], 0x3C808080);
                setColour3(&quad->packets[k], 0x3C808080);
                quad->packets[k].u0 = left;
                quad->packets[k].v0 = top * 2;
                quad->packets[k].u1 = right;
                quad->packets[k].v1 = top * 2;
                quad->packets[k].u2 = left;
                quad->packets[k].v2 = bottom * 2;
                quad->packets[k].u3 = right;
                quad->packets[k].v3 = bottom * 2;
                quad->packets[k].tpage = 174;
                quad->packets[k].clut = 0x3FB0;
            }
        }
    }
    for (i = 0; i < CIRCLES; i++) {
        top = i < CIRCLES - 1 ? i * 256 : 0x1FC0;
        for (j = 0; j < CIRCLE_POINTS; j++) {
            angle = j * (0x1000 / CIRCLE_POINTS);
            blast_sheet->points[i][j].vx = top * rsin(angle) >> 12;
            blast_sheet->points[i][j].vy = 0;
            blast_sheet->points[i][j].vz = -top * rcos(angle) >> 12;
        }
        blast_sheet->heights[i] = 0;
        blast_sheet->speeds[i] = 0;
    }
}

/*
 * @routine m_vahamut0 801B563C MoveBahamutZeroBlast
 * WHAT IT DOES: Moves the sheet of fire for one frame.
 * HOW: Each circle goes up or down by its speed, but never under the ground. The speed is drawn down by 1500 and more, near the middle most. A circle
 *      less than 500 above the ground is the darker the lower it is.
 * Entry: nothing. Exit: heights, speeds and colours of the sheet.
 */
void MoveBahamutZeroBlast(void)
{
    s32 i;
    s32 j;
    s32 pull;
    s32 dark;

    for (i = 0; i < CIRCLES; i++) {
        blast_sheet->heights[i] += blast_sheet->speeds[i];
        if (blast_sheet->heights[i] > 0) {
            blast_sheet->heights[i] = 0;
        }
        for (j = 0; j < CIRCLE_POINTS; j++) {
            blast_sheet->points[i][j].vy = blast_sheet->heights[i] >> 10;
        }
        blast_sheet->speeds[i] += 1500;
        pull = rsin(i * 0x400 / 32 + 0x400);
        pull = EaseBahamutZeroProgress(pull, -960);
        blast_sheet->speeds[i] += pull * 5000 >> 12;
        if (-blast_sheet->points[i][0].vy < 500) {
            dark = (blast_sheet->points[i][0].vy << 12) / 500 + 0x1000;
        } else {
            dark = 0;
        }
        DpqColor(&blast_sheet_colour, dark, &blast_sheet->colours[i]);
    }
}

/*
 * @routine m_vahamut0 801B57F4 PushBahamutZeroBlast
 * WHAT IT DOES: Throws the sheet of fire up.
 * HOW: The middle gets all of the strength, the circles round it less and less, the last one nothing.
 * Entry: the strength. Exit: the speeds of the sheet.
 */
void PushBahamutZeroBlast(s32 strength)
{
    s32 i;

    for (i = 0; i < CIRCLES; i++) {
        blast_sheet->speeds[i] -= rsin(i * 0x400 / 32 + 0x400) * strength >> 12;
    }
}

/*
 * @routine m_vahamut0 801B5884 DrawBahamutZeroBlastTask
 * WHAT IT DOES: Draws the sheet of fire for 89 frames.
 * HOW: Builds it and throws it up in the first frame. It is drawn at first at its own size and at three times that size in the end. Each quad takes
 *      the colours of the two circles it lies between.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void DrawBahamutZeroBlastTask(void)
{
    MovingEffectTask *task;
    BlastQuad *quad;
    s32 i;
    s32 j;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            BuildBahamutZeroBlast();
        }
        if (!task->frame) {
            PushBahamutZeroBlast(160000);
        }
        MoveBahamutZeroBlast();
    }
    blast_sheet_work->matrix = bahamut_zero_view;
    done = (task->frame << 12) / BLAST_FRAMES;
    blast_sheet_work->scale.vx = blast_sheet_work->scale.vy = blast_sheet_work->scale.vz = (done * 0x2000 >> 12) + 0x1000;
    ScaleMatrix(&blast_sheet_work->matrix, &blast_sheet_work->scale);
    SetRotMatrix(&blast_sheet_work->matrix);
    SetTransMatrix(&bahamut_zero_view);
    for (i = 0; i < CIRCLES - 1; i++) {
        for (j = 0; j < CIRCLE_POINTS; j++) {
            quad = &blast_sheet->quads[i][j];
            blast_sheet_work->depth = RotAverage4(quad->corners[0], quad->corners[1], quad->corners[2], quad->corners[3],
                &quad->packets[blast_sheet_side].x0, &quad->packets[blast_sheet_side].x1, &quad->packets[blast_sheet_side].x2, &quad->packets[blast_sheet_side].x3,
                &blast_sheet_work->cue, &blast_sheet_work->flag);
            if (!(blast_sheet_work->flag & TOO_FAR_OUT)) {
                setColour0(&quad->packets[blast_sheet_side], setColour1(&quad->packets[blast_sheet_side], *(u32 *)&blast_sheet->colours[i]));
                setColour2(&quad->packets[blast_sheet_side], setColour3(&quad->packets[blast_sheet_side], *(u32 *)&blast_sheet->colours[i + 1]));
                AddPrim(&battle_frame->depths[blast_sheet_work->depth >> 2], &quad->packets[blast_sheet_side]);
            }
        }
    }
    blast_sheet_side ^= 1;
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= BLAST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B5B90 DrawBahamutZeroBlastGlowTask
 * WHAT IT DOES: Draws the glow of the blast.
 * HOW: A flat model turned to the camera, before everything else. It grows for 15 frames and goes dark in the last ten.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBlastGlowTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        blast_glow_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 10) {
            done = (frame << 12) / 10;
            blast_glow_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    done = (task->frame << 12) / 15;
    size = done * 0x1000 >> 12;
    PlaceBahamutZeroSprite(&blast_glow_place, size, 0);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&blast_glow_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B5CC8 DrawBahamutZeroBlastShellTask
 * WHAT IT DOES: Draws the shell of the blast.
 * HOW: The same model twice, the second time a sixteenth smaller. It grows to twice its size over 89 frames, slowly at first.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBlastShellTask(void)
{
    MATRIX matrix = { { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } }, { 0, 0, 0 } };
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!task->frame) {
        blast_shell_request.model = ARCHIVE_PART(bahamut_zero_archive, 1);
    }
    frame = task->frame;
    if (frame < BLAST_FRAMES) {
        done = (frame << 12) / BLAST_FRAMES;
        done = EaseBahamutZeroProgress(done, -640);
        matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = done * 0x2000 >> 12;
    } else {
        task->state = -1;
        return;
    }
    CompMatrix(&bahamut_zero_view, &matrix, &blast_shell_work->matrix);
    SetRotMatrix(&blast_shell_work->matrix);
    SetTransMatrix(&blast_shell_work->matrix);
    battle_packet_pointer = DrawEffectModel(&blast_shell_request, battle_frame->depths, 12, battle_packet_pointer);
    blast_shell_work->scale.vx = blast_shell_work->scale.vy = blast_shell_work->scale.vz = 0xF00;
    ScaleMatrix(&blast_shell_work->matrix, &blast_shell_work->scale);
    SetRotMatrix(&blast_shell_work->matrix);
    battle_packet_pointer = DrawEffectModel(&blast_shell_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B5EC4 DrawBahamutZeroBlastRingTask
 * WHAT IT DOES: Draws one ring of the blast.
 * HOW: It gets wider for 15 frames, slowly at first, and goes dark in the last five. Its height stays as it is.
 * Entry: nothing; the running task holds the place, the turn (step) and the width (target). Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBlastRingTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!blast_ring_request.model) {
        blast_ring_request.model = ARCHIVE_PART(bahamut_zero_archive, 2);
    }
    frame = task->frame;
    if (frame < 10) {
        blast_ring_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            done = (frame << 12) / 5;
            blast_ring_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, &blast_ring_work->matrix);
    blast_ring_work->matrix.t[0] = task->place.vx;
    blast_ring_work->matrix.t[1] = task->place.vy;
    blast_ring_work->matrix.t[2] = task->place.vz;
    done = (task->frame << 12) / 15;
    done = EaseBahamutZeroProgress(done, -640);
    blast_ring_work->scale.vx = blast_ring_work->scale.vz = task->target * done >> 12;
    blast_ring_work->scale.vy = 0x1000;
    ScaleMatrix(&blast_ring_work->matrix, &blast_ring_work->scale);
    CompMatrix(&bahamut_zero_view, &blast_ring_work->matrix, &blast_ring_work->matrix);
    SetRotMatrix(&blast_ring_work->matrix);
    SetTransMatrix(&blast_ring_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&blast_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B60CC StartBahamutZeroBlastRingsTask
 * WHAT IT DOES: Starts the five rings of the blast.
 * HOW: One above the other, 2000 apart from 5000 above the ground on, each narrower than the one under it. Then it ends.
 * Entry: nothing. Exit: nothing.
 */
void StartBahamutZeroBlastRingsTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ring;
    s32 i;
    s32 size;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        size = 0x6000;
        for (i = 0; i < 5; i++) {
            ring = &effect_tasks[StartEffectTask(DrawBahamutZeroBlastRingTask)];
            ring->place.vx = ring->place.vz = 0;
            ring->place.vy = i * -2000 - 5000;
            ring->step.vx = ring->step.vz = 0;
            ring->step.vy = rand() & 0xFFF;
            ring->target = size + 0x1000;
            size = size * 0x800 >> 12;
        }
        task->state = -1;
    }
}

/*
 * @routine m_vahamut0 801B619C DrawBahamutZeroBlastLine
 * WHAT IT DOES: Draws one ray that shoots out of the blast.
 * HOW: It lies along its own z axis, gets longer for 15 frames while it runs out, and goes dark in the last five.
 * Entry: the ray: its turn, its speed (place.vx) and how far it is (place.vz). Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBlastLine(Spark *ray)
{
    s32 frame;
    s32 done;

    if (!blast_line_request.model) {
        blast_line_request.model = ARCHIVE_PART(bahamut_zero_archive, 3);
    }
    frame = ray->frame;
    if (frame < 10) {
        blast_line_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            done = (frame << 12) / 5;
            blast_line_request.fade = done;
        } else {
            ray->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&ray->turn, blast_line_work);
    blast_line_work->t[0] = blast_line_work->t[1] = blast_line_work->t[2] = 0;
    CompMatrix(&bahamut_zero_view, blast_line_work, blast_line_work);
    done = (ray->frame << 12) / 15;
    blast_line_matrix.m[0][0] = blast_line_matrix.m[1][1] = 0x1000;
    blast_line_matrix.m[2][2] = done * 0x1000 >> 12;
    blast_line_matrix.t[2] = ray->place.vz + 2000;
    CompMatrix(blast_line_work, &blast_line_matrix, blast_line_work);
    SetRotMatrix(blast_line_work);
    SetTransMatrix(blast_line_work);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&blast_line_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        ray->frame++;
        ray->place.vz += ray->place.vx;
    }
}

/*
 * @routine m_vahamut0 801B6384 StartBahamutZeroBlastLinesTask
 * WHAT IT DOES: Sends rays out of the blast for 30 frames.
 * HOW: Ten in each frame at first, about two in the end, tilted by up to a quarter turn and to random sides.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartBahamutZeroBlastLinesTask(void)
{
    MovingEffectTask *task;
    Spark *ray;
    s32 done;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        done = (task->frame << 12) / SPARK_FRAMES;
        due = (done * -0x800 >> 12) + 0xA00;
        due = (due * task->frame & 0xFF) + due;
        while (due >= 256) {
            ray = AddBahamutZeroSpark(DrawBahamutZeroBlastLine);
            ray->turn.vx = -rand() & 0x3FF;
            ray->turn.vy = rand() & 0xFFF;
            ray->turn.vz = 0;
            ray->place.vz = 0;
            ray->place.vx = rand() % 200 + 800;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= SPARK_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B64D8 DrawBahamutZeroBomb
 * WHAT IT DOES: Shows one animated burst of the blast.
 * HOW: A sprite of several pieces turned to the camera; it ends with the last of its frames.
 * Entry: the burst: its place and its size. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBomb(Spark *burst)
{
    PlaceBahamutZeroSprite(&burst->place, burst->size, 0);
    bahamut_zero_burst_request.frame = burst->frame;
    battle_packet_pointer = DrawBahamutZeroBombFrame(&bahamut_zero_burst_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        burst->frame++;
        if (burst->frame >= bahamut_zero_burst_animation.frames) {
            burst->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B6584 StartBahamutZeroBombsTask
 * WHAT IT DOES: Lets bursts go off on the ground for 30 frames.
 * HOW: Ten in each frame at first, about two in the end, on a circle that runs out to 10000.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartBahamutZeroBombsTask(void)
{
    MovingEffectTask *task;
    Spark *burst;
    s32 done;
    s32 due;
    s32 radius;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        done = (task->frame << 12) / SPARK_FRAMES;
        due = (done * -0x800 >> 12) + 0xA00;
        due = (due * task->frame & 0xFF) + due;
        radius = done * 10000 >> 12;
        while (due >= 256) {
            burst = AddBahamutZeroSpark(DrawBahamutZeroBomb);
            angle = rand() & 0xFFF;
            burst->place.vx = radius * rsin(angle) >> 12;
            burst->place.vy = 0;
            burst->place.vz = radius * rcos(angle) >> 12;
            burst->size = rand() % 0x600 + 0x1000;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= SPARK_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B6718 DrawBahamutZeroStrikeTask
 * WHAT IT DOES: Draws the flash the blast begins with.
 * HOW: Two models at the middle of the targets, for 15 frames. The first gets thinner from seven times its width to nothing, the second
 *      keeps its size.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroStrikeTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!first_strike_request.model) {
        first_strike_request.model = ARCHIVE_PART(bahamut_zero_archive, 4);
        task->place.vx = task->place.vy = task->place.vz = 0;
    }
    frame = task->frame;
    if (frame < 0) {
        first_strike_matrix.m[0][0] = 0x7000;
    } else if (frame < 15) {
        done = (frame << 12) / 15;
        first_strike_matrix.m[0][0] = (done * -0x7000 >> 12) + 0x7000;
    } else {
        task->state = -1;
        return;
    }
    SetRotMatrix(&bahamut_zero_view);
    SetTransMatrix(&bahamut_zero_view);
    RotTrans(&task->place, (VECTOR *)first_strike_matrix.t, &strike_work->flag);
    SetRotMatrix(&first_strike_matrix);
    SetTransMatrix(&first_strike_matrix);
    battle_packet_pointer = DrawEffectModel(&first_strike_request, battle_frame->depths, 12, battle_packet_pointer);
    SetRotMatrix(&second_strike_matrix);
    battle_packet_pointer = DrawEffectModel(&second_strike_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

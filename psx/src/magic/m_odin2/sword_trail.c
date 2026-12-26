/* What the sword leaves behind it: smoke, faint copies of itself and the bright trail of its blade. */
#include "sword.h"

#define SWINGS 9                        /* frames of one swing */
#define PIECES 4                        /* pieces of the trail for each of them */
#define TRAIL_LENGTH 36                 /* pieces that are seen at once */
#define TRAIL_REACH 1400                /* how far the trail is drawn out beyond the point of the sword */
#define SMOKE_PLACES 6
#define EDGE_PLACES ((SWINGS - 1) * PIECES + 1)

/* The task of one faint copy. */
typedef struct {
    s16 state;                  /* 00: which one it is, -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[0x10];
    MATRIX *matrix;             /* 14 */
    u8 unk18[8];
} AfterimageTask;

/* The task of one piece of the trail. */
typedef struct {
    s16 state;                  /* 00: which one it is, -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[0x14];
    SVECTOR *edge;              /* 18: its later end; the two places before it are the earlier one */
    u8 unk1C[4];
} TrailTask;

/* Working memory for the trail, in the fast RAM. */
typedef struct {
    SVECTOR lastHilt;           /* 00 */
    SVECTOR lastPoint;          /* 08 */
    SVECTOR hilt;               /* 10 */
    SVECTOR point;              /* 18 */
    SVECTOR reach;              /* 20 */
    VECTOR newHilt;             /* 28 */
    VECTOR newPoint;            /* 38 */
    MATRIX matrix;              /* 48 */
    s32 flag;                   /* 68 */
} TrailWork;

extern SpriteAnimation odin_sword_smoke_animation;
extern SpriteFrameRequest odin_sword_smoke_request;
extern s16 odin_sword_smoke_parts[SMOKE_PLACES];
extern ModelDrawRequest odin_sword_afterimage_request;
extern MATRIX *odin_sword_afterimage_work;
extern CVECTOR odin_sword_trail_colour;
extern SVECTOR odin_sword_blade_ends[2];
extern TrailWork *odin_sword_trail_work;
extern MATRIX odin_sword_afterimage_matrices[SWINGS];
extern SVECTOR odin_sword_trail_edges[EDGE_PLACES][2];

/*
 * @routine m_odin2 801B379C DrawOdinSwordSmoke
 * WHAT IT DOES: Draws one puff of smoke from the summon until its animation ends.
 * HOW: It does not move. The request brings the palette.
 * Entry: nothing; the running task has the place, the size in target and counts the frames. Exit: the packet pointer moves on.
 */
void DrawOdinSwordSmoke(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->target, 0);
    odin_sword_smoke_request.frame = task->frame | 0x8000;
    battle_packet_pointer = DrawEffectSpriteFrame(&odin_sword_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= odin_sword_smoke_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_odin2 801B3860 StartOdinSwordSmoke
 * WHAT IT DOES: Starts some puffs of smoke at the summon.
 * HOW: Each lies up to 200 from one of six parts of the body, taken by chance, and has a size between one and two.
 * Entry: how many. Exit: nothing.
 */
void StartOdinSwordSmoke(s32 count)
{
    MovingEffectTask *made;
    s32 part;
    s32 i;

    for (i = 0; i < count; i++) {
        made = &effect_tasks[StartEffectTask(DrawOdinSwordSmoke)];
        part = odin_sword_smoke_parts[rand() % SMOKE_PLACES];
        GetActorBonePosition(SUMMON_ACTOR, part, &made->place);
        made->place.vx += rand() % 400 - 200;
        made->place.vy += rand() % 400 - 200;
        made->place.vz += rand() % 400 - 200;
        made->target = rand() % 0x1000 + 0x1000;
    }
}

/*
 * @routine m_odin2 801B3A10 DrawOdinSwordAfterimage
 * WHAT IT DOES: Draws one faint copy of the sword, which fades out in nine frames.
 * HOW: The later a copy was made, the sooner it goes: the 15th frame of the swing ends them all.
 * Entry: nothing; the running task has the copy's number and matrix and counts the frames. Exit: the packet pointer moves on.
 */
void DrawOdinSwordAfterimage(void)
{
    AfterimageTask *task;

    task = (AfterimageTask *)&effect_tasks[current_effect_task];
    if (task->frame + task->state < 15 && task->frame < SWINGS) {
        odin_sword_afterimage_request.fade = (task->frame << 12) / SWINGS;
    } else {
        task->state = -1;
        return;
    }
    CompMatrix(&odin_sword_view_matrix, task->matrix, odin_sword_afterimage_work);
    SetRotMatrix(odin_sword_afterimage_work);
    SetTransMatrix(odin_sword_afterimage_work);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&odin_sword_afterimage_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_odin2 801B3B3C StartOdinSwordAfterimages
 * WHAT IT DOES: A task that leaves a faint copy of the sword in each of the nine frames of a swing.
 * HOW: The matrix of the summon's hand is brought back into the summon's space and kept for the copy.
 * Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
 */
void StartOdinSwordAfterimages(void)
{
    MovingEffectTask *task;
    AfterimageTask *made;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        made = (AfterimageTask *)&effect_tasks[StartEffectTask(DrawOdinSwordAfterimage)];
        made->state = task->frame;
        MakeMatrixRelative(&odin_sword_view_matrix, &battle_creature_parts[SWORD_PART].matrix, &odin_sword_afterimage_matrices[task->frame]);
        made->matrix = &odin_sword_afterimage_matrices[task->frame];
        task->frame++;
        if (task->frame >= SWINGS) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_odin2 801B3D10 DrawOdinSwordTrailPiece
 * WHAT IT DOES: Draws one piece of the trail behind the sword.
 * HOW: A shaded quad between two edges of the trail, mixed with the picture. It fades to the far colour within 36 frames and moves on by four in
 *      each frame, as the swing makes four pieces in one. After the 36th piece the whole trail stops moving and goes.
 * Entry: nothing; the running task has the piece's number, its edge and the frame. Exit: the packet pointer moves on.
 */
void DrawOdinSwordTrailPiece(void)
{
    TrailTask *task;
    POLY_G4 *quad;
    s32 frame;
    s32 newer;
    s32 older;
    s32 depth;
    s32 cue;
    s32 flag;
    u32 colour;

    task = (TrailTask *)&effect_tasks[current_effect_task];
    frame = task->frame + task->state;
    if (frame < TRAIL_LENGTH) {
        if (task->frame >= TRAIL_LENGTH) {
            task->state = -1;
            return;
        }
        older = (task->frame + 1 << 12) / TRAIL_LENGTH;
        newer = (task->frame << 12) / TRAIL_LENGTH;
    } else {
        frame -= TRAIL_LENGTH;
        if (frame < 24) {
            older = (task->frame - frame + 1 << 12) / TRAIL_LENGTH;
            newer = (task->frame - frame << 12) / TRAIL_LENGTH;
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(&odin_sword_view_matrix);
    SetTransMatrix(&odin_sword_view_matrix);
    quad = battle_packet_pointer;
    depth = RotAverage4(&task->edge[-2], &task->edge[-1], &task->edge[0], &task->edge[1], (u32 *)&quad->x0, (u32 *)&quad->x1,
                        (u32 *)&quad->x2, (u32 *)&quad->x3, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        quad->tag = 0x08000000;
        DpqColor(&odin_sword_trail_colour, older, (CVECTOR *)&colour);
        setColour0(quad, setColour1(quad, colour | 0x3A000000));
        DpqColor(&odin_sword_trail_colour, newer, (CVECTOR *)&colour);
        setColour2(quad, setColour3(quad, colour));
        AddPrim(&battle_frame->depths[depth >> 2], quad);
        battle_packet_pointer = quad + 1;
    }
    if (!battle_paused) {
        task->frame += PIECES;
    }
}

/*
 * @routine m_odin2 801B3F54 BuildOdinSwordTrail
 * WHAT IT DOES: A task that builds the trail of the sword during the nine frames of a swing.
 * HOW: In every frame the two ends of the blade are brought into the summon's space. Four edges are put between the last place of the blade and
 *      the new one, and each is drawn out beyond the blade by 1400, the outer end twice as far. Each edge gets a task that draws the piece before
 *      it. The first frame only stores the place of the blade.
 * Entry: nothing; the running task has the number of edges in state and counts the frames. Exit: the edges, the tasks it starts.
 */
void BuildOdinSwordTrail(void)
{
    MovingEffectTask *task;
    TrailTask *made;
    s32 part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        MakeMatrixRelative(&odin_sword_view_matrix, &battle_creature_parts[SWORD_PART].matrix, &odin_sword_trail_work->matrix);
        SetRotMatrix(&odin_sword_trail_work->matrix);
        SetTransMatrix(&odin_sword_trail_work->matrix);
        RotTrans(&odin_sword_blade_ends[0], &odin_sword_trail_work->newHilt, &odin_sword_trail_work->flag);
        RotTrans(&odin_sword_blade_ends[1], &odin_sword_trail_work->newPoint, &odin_sword_trail_work->flag);
        if (task->state) {
            odin_sword_trail_work->lastHilt = odin_sword_trail_edges[task->state - 1][0];
            odin_sword_trail_work->lastPoint = odin_sword_trail_edges[task->state - 1][1];
            for (i = 1; i <= PIECES; i++) {
                part = (i << 12) / PIECES;
                odin_sword_trail_work->hilt.vx = odin_sword_trail_work->newHilt.vx * part + odin_sword_trail_work->lastHilt.vx * (0x1000 - part) >> 12;
                odin_sword_trail_work->hilt.vy = odin_sword_trail_work->newHilt.vy * part + odin_sword_trail_work->lastHilt.vy * (0x1000 - part) >> 12;
                odin_sword_trail_work->hilt.vz = odin_sword_trail_work->newHilt.vz * part + odin_sword_trail_work->lastHilt.vz * (0x1000 - part) >> 12;
                odin_sword_trail_work->point.vx = odin_sword_trail_work->newPoint.vx * part + odin_sword_trail_work->lastPoint.vx * (0x1000 - part) >> 12;
                odin_sword_trail_work->point.vy = odin_sword_trail_work->newPoint.vy * part + odin_sword_trail_work->lastPoint.vy * (0x1000 - part) >> 12;
                odin_sword_trail_work->point.vz = odin_sword_trail_work->newPoint.vz * part + odin_sword_trail_work->lastPoint.vz * (0x1000 - part) >> 12;
                PushOdinSwordTrailEdge(&odin_sword_trail_work->hilt, &odin_sword_trail_work->point, TRAIL_REACH, &odin_sword_trail_work->reach);
                odin_sword_trail_edges[task->state][0].vx = odin_sword_trail_work->hilt.vx + odin_sword_trail_work->reach.vx;
                odin_sword_trail_edges[task->state][0].vy = odin_sword_trail_work->hilt.vy + odin_sword_trail_work->reach.vy;
                odin_sword_trail_edges[task->state][0].vz = odin_sword_trail_work->hilt.vz + odin_sword_trail_work->reach.vz;
                odin_sword_trail_edges[task->state][1].vx = odin_sword_trail_work->point.vx + odin_sword_trail_work->reach.vx * 2;
                odin_sword_trail_edges[task->state][1].vy = odin_sword_trail_work->point.vy + odin_sword_trail_work->reach.vy * 2;
                odin_sword_trail_edges[task->state][1].vz = odin_sword_trail_work->point.vz + odin_sword_trail_work->reach.vz * 2;
                made = (TrailTask *)&effect_tasks[StartEffectTask(DrawOdinSwordTrailPiece)];
                made->state = task->frame * PIECES + i - 1;
                made->frame = PIECES - i;
                made->edge = &odin_sword_trail_edges[task->state][0];
                task->state++;
            }
        } else {
            odin_sword_trail_edges[task->state][0].vx = odin_sword_trail_work->newHilt.vx;
            odin_sword_trail_edges[task->state][0].vy = odin_sword_trail_work->newHilt.vy;
            odin_sword_trail_edges[task->state][0].vz = odin_sword_trail_work->newHilt.vz;
            odin_sword_trail_edges[task->state][1].vx = odin_sword_trail_work->newPoint.vx;
            odin_sword_trail_edges[task->state][1].vy = odin_sword_trail_work->newPoint.vy;
            odin_sword_trail_edges[task->state][1].vz = odin_sword_trail_work->newPoint.vz;
            task->state++;
        }
        task->frame++;
        if (task->frame >= SWINGS) {
            task->state = -1;
        }
    }
}

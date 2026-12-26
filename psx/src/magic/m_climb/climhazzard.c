/* Climhazzard, a limit break of Cloud: a flash at the sword's point, then the bright trail of its blade as it goes up. */
#include "../m_altema/battle_calls.h"

#define TRAIL_FRAMES 15                 /* frames in which the sword leaves a trail */
#define PIECES 4                        /* pieces of the trail for each of them */
#define PIECE_LIFE 40
#define TRAIL_REACH 1000                /* the trail is drawn out as if the blade were this long */

/* The task of one piece of the trail. */
typedef struct {
    s16 state;                  /* 00: which one it is, -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[8];
    SVECTOR *edge;              /* 0C: its later end; the two places before it are the earlier one */
    u8 unk10[0x10];
} TrailTask;

/* The task of the flash. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[6];
    s16 nearer;                 /* 12: how far it is moved along the line of sight */
    u8 unk14[0xC];
} FlashTask;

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

/* Working memory for the place of the flash, in the fast RAM. */
typedef struct {
    SVECTOR point;              /* 00 */
    MATRIX matrix;              /* 08 */
} PointWork;

extern u8 climhazzard_textures[];
extern SpriteAnimation climhazzard_flash_animation;
extern CVECTOR climhazzard_trail_colour;
extern SVECTOR climhazzard_blade_ends[2];
extern TrailWork *climhazzard_trail_work;
extern SpriteFrameRequest climhazzard_flash_request;
extern PointWork *climhazzard_flash_work;
extern SVECTOR climhazzard_trail_edges[TRAIL_FRAMES * PIECES][2];
extern s32 climhazzard_targets;
extern s32 climhazzard_attacker;
extern void *climhazzard_packet_pointer;

extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern void ClimhazzardPacketBufferTask(void);

/*
 * @routine m_climb 801B0028 GetClimhazzardEdgeStretch
 * WHAT IT DOES: Tells how far an edge of the trail is moved out so that it seems to come from a longer blade.
 * HOW: Goes the given length from the first end towards the second and takes the second end away from that place.
 * Entry: the two ends of the blade, the length, where the result goes. Exit: reach is the way from the second end to the new place.
 */
void GetClimhazzardEdgeStretch(SVECTOR *from, SVECTOR *to, s32 length, SVECTOR *reach)
{
    VECTOR way;

    way.vx = to->vx - from->vx;
    way.vy = to->vy - from->vy;
    way.vz = to->vz - from->vz;
    VectorNormal(&way, &way);
    reach->vx = from->vx + (way.vx * length >> 12) - to->vx;
    reach->vy = from->vy + (way.vy * length >> 12) - to->vy;
    reach->vz = from->vz + (way.vz * length >> 12) - to->vz;
}

/*
 * @routine m_climb 801B0124 DrawClimhazzardTrail
 * WHAT IT DOES: Draws one piece of the trail behind the sword.
 * HOW: A shaded quad between two edges of the trail, mixed with the picture. It fades to the far colour within 40 frames and moves on by four in
 *      each frame, as the swing makes four pieces in one.
 * Entry: nothing; the running task has the piece's edge and its frame. Exit: the packet pointer moves on.
 */
void DrawClimhazzardTrail(void)
{
    TrailTask *task;
    POLY_G4 *quad;
    s32 older;
    s32 newer;
    s32 depth;
    s32 cue;
    s32 flag;
    u32 colour;

    task = (TrailTask *)&effect_tasks[current_effect_task];
    older = (task->frame + 1 << 12) / PIECE_LIFE;
    newer = (task->frame << 12) / PIECE_LIFE;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    quad = climhazzard_packet_pointer;
    depth = RotAverage4(&task->edge[-2], &task->edge[-1], &task->edge[0], &task->edge[1], (u32 *)&quad->x0, (u32 *)&quad->x1,
                        (u32 *)&quad->x2, (u32 *)&quad->x3, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        quad->tag = 0x08000000;
        DpqColor(&climhazzard_trail_colour, older, (CVECTOR *)&colour);
        setColour0(quad, setColour1(quad, colour | 0x3A000000));
        DpqColor(&climhazzard_trail_colour, newer, (CVECTOR *)&colour);
        setColour2(quad, setColour3(quad, colour));
        AddPrim(&battle_frame->depths[depth >> 2], quad);
        climhazzard_packet_pointer = quad + 1;
    }
    if (!battle_paused) {
        task->frame += PIECES;
        if (task->frame >= PIECE_LIFE) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_climb 801B0304 TraceClimhazzardSword
 * WHAT IT DOES: A task that builds the trail of the sword for 15 frames.
 * HOW: In every frame the two ends of the blade are taken from the matrix of the attacker's weapon. Four edges are put between the last place of
 *      the blade and the new one, and each is drawn out beyond the blade, the outer end twice as far. Each edge gets a task that draws the piece
 *      before it. The first frame only stores the place of the blade.
 * Entry: nothing; the running task has the number of edges in state and counts the frames. Exit: the edges, the tasks it starts.
 */
void TraceClimhazzardSword(void)
{
    MovingEffectTask *task;
    TrailTask *made;
    s32 part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        MakeMatrixRelative(&battle_camera_matrix, &actor_weapons[climhazzard_attacker].matrix, &climhazzard_trail_work->matrix);
        SetRotMatrix(&climhazzard_trail_work->matrix);
        SetTransMatrix(&climhazzard_trail_work->matrix);
        RotTrans(&climhazzard_blade_ends[0], &climhazzard_trail_work->newHilt, &climhazzard_trail_work->flag);
        RotTrans(&climhazzard_blade_ends[1], &climhazzard_trail_work->newPoint, &climhazzard_trail_work->flag);
        if (task->state) {
            climhazzard_trail_work->lastHilt = climhazzard_trail_edges[task->state - 1][0];
            climhazzard_trail_work->lastPoint = climhazzard_trail_edges[task->state - 1][1];
            for (i = 1; i <= PIECES; i++) {
                part = (i << 12) / PIECES;
                climhazzard_trail_work->hilt.vx = climhazzard_trail_work->newHilt.vx * part + climhazzard_trail_work->lastHilt.vx * (0x1000 - part) >> 12;
                climhazzard_trail_work->hilt.vy = climhazzard_trail_work->newHilt.vy * part + climhazzard_trail_work->lastHilt.vy * (0x1000 - part) >> 12;
                climhazzard_trail_work->hilt.vz = climhazzard_trail_work->newHilt.vz * part + climhazzard_trail_work->lastHilt.vz * (0x1000 - part) >> 12;
                climhazzard_trail_work->point.vx = climhazzard_trail_work->newPoint.vx * part + climhazzard_trail_work->lastPoint.vx * (0x1000 - part) >> 12;
                climhazzard_trail_work->point.vy = climhazzard_trail_work->newPoint.vy * part + climhazzard_trail_work->lastPoint.vy * (0x1000 - part) >> 12;
                climhazzard_trail_work->point.vz = climhazzard_trail_work->newPoint.vz * part + climhazzard_trail_work->lastPoint.vz * (0x1000 - part) >> 12;
                GetClimhazzardEdgeStretch(&climhazzard_trail_work->hilt, &climhazzard_trail_work->point, TRAIL_REACH, &climhazzard_trail_work->reach);
                climhazzard_trail_edges[task->state][0].vx = climhazzard_trail_work->hilt.vx + climhazzard_trail_work->reach.vx;
                climhazzard_trail_edges[task->state][0].vy = climhazzard_trail_work->hilt.vy + climhazzard_trail_work->reach.vy;
                climhazzard_trail_edges[task->state][0].vz = climhazzard_trail_work->hilt.vz + climhazzard_trail_work->reach.vz;
                climhazzard_trail_edges[task->state][1].vx = climhazzard_trail_work->point.vx + climhazzard_trail_work->reach.vx * 2;
                climhazzard_trail_edges[task->state][1].vy = climhazzard_trail_work->point.vy + climhazzard_trail_work->reach.vy * 2;
                climhazzard_trail_edges[task->state][1].vz = climhazzard_trail_work->point.vz + climhazzard_trail_work->reach.vz * 2;
                made = (TrailTask *)&effect_tasks[StartEffectTask(DrawClimhazzardTrail)];
                made->state = task->frame * PIECES + i - 1;
                made->frame = PIECES - i;
                made->edge = &climhazzard_trail_edges[task->state][0];
                task->state++;
            }
        } else {
            climhazzard_trail_edges[task->state][0].vx = climhazzard_trail_work->newHilt.vx;
            climhazzard_trail_edges[task->state][0].vy = climhazzard_trail_work->newHilt.vy;
            climhazzard_trail_edges[task->state][0].vz = climhazzard_trail_work->newHilt.vz;
            climhazzard_trail_edges[task->state][1].vx = climhazzard_trail_work->newPoint.vx;
            climhazzard_trail_edges[task->state][1].vy = climhazzard_trail_work->newPoint.vy;
            climhazzard_trail_edges[task->state][1].vz = climhazzard_trail_work->newPoint.vz;
            task->state++;
        }
        task->frame++;
        if (task->frame >= TRAIL_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_climb 801B07F4 DrawClimhazzardFlash
 * WHAT IT DOES: Draws the flash at the sword until its animation ends.
 * HOW: It does not move, but it is drawn nearer to the camera or farther away as its task says.
 * Entry: nothing; the running task has the place and counts the frames. Exit: the packet pointer moves on.
 */
void DrawClimhazzardFlash(void)
{
    FlashTask *task;

    task = (FlashTask *)&effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1800, task->nearer);
    climhazzard_flash_request.frame = task->frame;
    climhazzard_packet_pointer = DrawEffectSpriteFrame(&climhazzard_flash_request, battle_frame->depths, 12, climhazzard_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= climhazzard_flash_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_climb 801B08B4 RunClimhazzard
 * WHAT IT DOES: Runs Climhazzard frame by frame.
 * HOW: The screen is white for a moment at frame 36. Frame 37 shows the flash at a point 500 along the attacker's weapon, frame 56 starts the
 *      trail, frame 59 plays the sound of the swing. Frame 79 tells the battle of the hits and ends the task.
 * Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
 */
void RunClimhazzard(void)
{
    MovingEffectTask *task;
    FlashTask *flash;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 36) {
            FadeScreenToWhite(1);
        }
        if (task->frame == 37) {
            flash = (FlashTask *)&effect_tasks[StartEffectTask(DrawClimhazzardFlash)];
            MakeMatrixRelative(&battle_camera_matrix, &actor_weapons[climhazzard_attacker].matrix, &climhazzard_flash_work->matrix);
            climhazzard_flash_work->point.vx = 0;
            climhazzard_flash_work->point.vy = 0;
            climhazzard_flash_work->point.vz = -500;
            ApplyMatrixSV(&climhazzard_flash_work->matrix, &climhazzard_flash_work->point, &climhazzard_flash_work->point);
            flash->place.vx = climhazzard_flash_work->point.vx + climhazzard_flash_work->matrix.t[0];
            flash->place.vy = climhazzard_flash_work->point.vy + climhazzard_flash_work->matrix.t[1];
            flash->place.vz = climhazzard_flash_work->point.vz + climhazzard_flash_work->matrix.t[2];
            flash->nearer = -1000;
            FadeScreenFromWhite(5);
            PlayEffectSound(32, GetSoundPan(&flash->place), 18);
        }
        if (task->frame == 56) {
            flash = (FlashTask *)&effect_tasks[StartEffectTask(TraceClimhazzardSword)];
            flash->state = 0;
        }
        if (task->frame == 59) {
            PlayEffectSound(32, GetSoundPan(&battleModels[climhazzard_attacker].place), 27);
        }
        if (task->frame == 79) {
            for (i = 0; i < ACTORS; i++) {
                if (climhazzard_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_climb 801B0B44 StartClimhazzard
 * WHAT IT DOES: Starts Climhazzard.
 * HOW: Loads the textures, keeps who takes part and starts the task of the packet buffer and the one that runs the show.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartClimhazzard(s32 targets, s32 attacker)
{
    EffectTexturesLoad(climhazzard_textures, 0, 0, 0);
    climhazzard_targets = targets;
    climhazzard_attacker = attacker;
    StartEffectTask(ClimhazzardPacketBufferTask);
    StartEffectTask(RunClimhazzard);
}

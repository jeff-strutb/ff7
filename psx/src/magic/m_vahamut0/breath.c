/* The breath of the summon Bahamut ZERO: rays and a glow that gather over its head, the ball of light at its mouth with rings and streaks round
 * it, the beam, and what is seen where the beam strikes the Earth. */
#include "bahamut_zero.h"

#define RAY_RATE 0x800                  /* rays in each frame, in 256ths */
#define STREAK_RATE 256
#define HEAD_MATRIX ACTORS[SUMMON_ACTOR].parts[HEAD_PART].matrix
#define BEAM_LENGTH 9141
#define BEAM_MODEL_LENGTH 5103

typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
    DVECTOR screen;             /* 30: the ball's middle on the screen */
    s32 depth;                  /* 34 */
    s32 cue;                    /* 38 */
    s32 flag;                   /* 3C */
    s32 centerX, centerY;       /* 40: the middle of the screen */
} StreakWork;

typedef struct {
    SVECTOR turn;               /* 00: also the beam's tip */
    VECTOR scale;               /* 08 */
    MATRIX part;                /* 18 */
    MATRIX matrix;              /* 38 */
    s32 flag;                   /* 58 */
} BeamWork;

extern ModelDrawRequest gather_ray_request;
extern ScaledWork *gather_ray_work;
extern ModelDrawRequest gather_glow_request;
extern SVECTOR gather_glow_place;
extern ModelDrawRequest bahamut_zero_breath_ring_request;
extern MATRIX breath_ring_matrix;
extern MATRIX *bahamut_zero_breath_ring_work;
extern s32 breath_rings_due;
extern ModelDrawRequest breath_ball_request;
extern MATRIX breath_ball_matrix;
extern SVECTOR breath_ball_place;
extern SVECTOR breath_streak_corners[3];
extern StreakWork *breath_streak_work;
extern ModelDrawRequest bahamut_zero_breath_beam_request;
extern ModelDrawRequest breath_tip_request;
extern ModelDrawRequest breath_end_request;
extern MATRIX breath_tip_matrix;
extern SVECTOR breath_beam_turn;
extern SVECTOR breath_no_turn;
extern BeamWork *bahamut_zero_breath_beam_work;
extern ModelDrawRequest first_impact_request;
extern SVECTOR first_impact_turn;
extern ScaledWork *first_impact_work;
extern ModelDrawRequest second_impact_request;
extern SVECTOR second_impact_turn;
extern ScaledWork *second_impact_work;
extern s32 breath_streak_angle;

extern s32 RotTransPers(SVECTOR *place, DVECTOR *screen, s32 *cue, s32 *flag);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern s32 ReadGeomScreen(void);

/*
 * @routine m_vahamut0 801B3708 DrawBahamutZeroGatherRayTask
 * WHAT IT DOES: Draws one ray that runs into the place where the light gathers.
 * HOW: A model that points at that place. Over ten frames it comes nearer along its way and gets shorter until nothing is left.
 * Entry: nothing; the running task holds the place, the way (step) and the turn (valueC and what follows). Exit: the packet pointer moves on.
 */
void DrawBahamutZeroGatherRayTask(void)
{
    MovingEffectTask *task;
    s32 done;
    s32 distance;

    task = &effect_tasks[current_effect_task];
    done = (task->frame << 12) / 10;
    distance = 0x1000 - EaseBahamutZeroProgress(done, 0) + 767;
    RotMatrixYXZ((SVECTOR *)&task->valueC, &gather_ray_work->matrix);
    gather_ray_work->matrix.t[0] = task->place.vx + (task->step.vx * distance >> 12);
    gather_ray_work->matrix.t[1] = task->place.vy + (task->step.vy * distance >> 12);
    gather_ray_work->matrix.t[2] = task->place.vz + (task->step.vz * distance >> 12);
    gather_ray_work->scale.vx = gather_ray_work->scale.vz = 0x400;
    gather_ray_work->scale.vy = (0x1000 - done) * 0x5000 >> 12;
    ScaleMatrix(&gather_ray_work->matrix, &gather_ray_work->scale);
    CompMatrix(&bahamut_zero_view, &gather_ray_work->matrix, &gather_ray_work->matrix);
    SetRotMatrix(&gather_ray_work->matrix);
    SetTransMatrix(&gather_ray_work->matrix);
    battle_packet_pointer = DrawEffectModel(&gather_ray_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B38D0 StartBahamutZeroGatherRaysTask
 * WHAT IT DOES: Sends rays into the gathering light for 35 frames.
 * HOW: Eight in each frame, from random sides and from 1400 to 1999 away.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartBahamutZeroGatherRaysTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ray;
    s32 due;
    s32 angle;
    s32 distance;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * RAY_RATE & 0xFF) + RAY_RATE;
        while (due >= 256) {
            ray = &effect_tasks[StartEffectTask(DrawBahamutZeroGatherRayTask)];
            ray->valueC = 0;
            ray->stepC = 0;
            angle = rand() & 0xFFF;
            ray->valueD = angle;
            distance = rand() % 600 + 1400;
            ray->step.vx = distance * rsin(angle) >> 12;
            ray->step.vy = -distance * rcos(angle) >> 12;
            ray->step.vz = 0;
            ray->place.vx = 0;
            ray->place.vy = -10000;
            ray->place.vz = -10000;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= 35) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B3A3C DrawBahamutZeroGatherGlowTask
 * WHAT IT DOES: Draws the glow where the rays gather.
 * HOW: A flat model turned to the camera. It grows for 45 frames and goes dark in the last 35 of them.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroGatherGlowTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        gather_glow_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 35) {
            done = (frame << 12) / 35;
            gather_glow_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    done = (task->frame << 12) / 45;
    done = EaseBahamutZeroProgress(done, 0);
    size = done * 0xA00 >> 12;
    PlaceBahamutZeroSprite(&gather_glow_place, size, 0);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&gather_glow_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B3B88 DrawBahamutZeroBreathRingTask
 * WHAT IT DOES: Draws one ring that closes in on the ball of light at the summon's mouth.
 * HOW: Hangs on the summon's head. It shrinks from its full size to nothing in ten frames and comes out of the dark in the first five.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBreathRingTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        done = (frame << 12) / 5;
        bahamut_zero_breath_ring_request.fade = 0x1000 - done;
    } else {
        frame -= 5;
        if (frame < 5) {
            bahamut_zero_breath_ring_request.fade = 0;
        } else {
            task->state = -1;
            return;
        }
    }
    done = (task->frame << 12) / 10;
    done = EaseBahamutZeroProgress(done, -767);
    breath_ring_matrix.m[0][0] = breath_ring_matrix.m[1][1] = breath_ring_matrix.m[2][2] = (done * -0x1000 >> 12) + 0x1000;
    CompMatrix(&HEAD_MATRIX, &breath_ring_matrix, bahamut_zero_breath_ring_work);
    SetRotMatrix(bahamut_zero_breath_ring_work);
    SetTransMatrix(bahamut_zero_breath_ring_work);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&bahamut_zero_breath_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B3D14 StartBahamutZeroBreathRingsTask
 * WHAT IT DOES: Lets rings close in on the ball of light for 65 frames.
 * HOW: The rate grows from one ring in 64 frames to one in every other frame.
 * Entry: nothing; the running task counts the frames. Exit: breath_rings_due holds what is due, in 256ths of a ring.
 */
void StartBahamutZeroBreathRingsTask(void)
{
    MovingEffectTask *task;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        done = (task->frame << 12) / 65;
        breath_rings_due += (done * 124 >> 12) + 4;
        while (breath_rings_due >= 256) {
            StartEffectTask(DrawBahamutZeroBreathRingTask);
            breath_rings_due -= 256;
        }
        task->frame++;
        if (task->frame >= 65) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B3E0C DrawBahamutZeroBreathBallTask
 * WHAT IT DOES: Draws the ball of light at the summon's mouth.
 * HOW: Flat and turned to the camera, before everything else. It grows slowly for 75 frames, swells to eight times that size in the next eight,
 *      falls back and is gone after 90. The way from the camera to the ball is worked out as well, but nothing of it is added.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBreathBallTask(void)
{
    VECTOR unit;
    s32 flag;
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 75) {
        done = (frame << 12) / 75;
        done = EaseBahamutZeroProgress(done, 0);
        size = done * 0x400 >> 12;
    } else {
        frame -= 75;
        if (frame < 8) {
            done = (frame << 12) / 8;
            done = EaseBahamutZeroProgress(done, 1279);
            size = (done * 0x1C00 >> 12) + 0x400;
        } else {
            frame -= 8;
            if (frame < 2) {
                done = (frame << 12) / 2;
                done = EaseBahamutZeroProgress(done, 511);
                size = (done * -0x1A00 >> 12) + 0x2000;
            } else {
                frame -= 2;
                if (frame < 5) {
                    size = 0x600;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
    }
    breath_ball_matrix.m[0][0] = breath_ball_matrix.m[1][1] = breath_ball_matrix.m[2][2] = size;
    SetRotMatrix(&HEAD_MATRIX);
    SetTransMatrix(&HEAD_MATRIX);
    RotTrans(&breath_ball_place, (VECTOR *)breath_ball_matrix.t, &flag);
    VectorNormal((VECTOR *)breath_ball_matrix.t, &unit);
    breath_ball_matrix.t[0] += 0;
    breath_ball_matrix.t[1] += 0;
    breath_ball_matrix.t[2] += 0;
    SetRotMatrix(&breath_ball_matrix);
    SetTransMatrix(&breath_ball_matrix);
    battle_packet_pointer = DrawEffectModel(&breath_ball_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B4018 ProjectBahamutZeroBreathStreak
 * WHAT IT DOES: Begins the packet of one streak of light.
 * HOW: Projects the three points of the streak's own small shape through the matrix that is set.
 * Entry: nothing. Exit: the packet, still without its colours; the packet pointer moves on.
 */
POLY_G3 *ProjectBahamutZeroBreathStreak(void)
{
    POLY_G3 *triangle;
    s32 cue;
    s32 flag;

    triangle = battle_packet_pointer;
    RotTransPers3(&breath_streak_corners[0], &breath_streak_corners[1], &breath_streak_corners[2], (s32 *)&triangle->x0, (s32 *)&triangle->x1, (s32 *)&triangle->x2,
        &cue, &flag);
    triangle->tag = 0x06000000;
    battle_packet_pointer = triangle + 1;
    return triangle;
}

/*
 * @routine m_vahamut0 801B4090 DrawBahamutZeroBreathStreakTask
 * WHAT IT DOES: Draws one streak of light that turns round the ball at the summon's mouth.
 * HOW: The ball's middle is projected first, then the streak is laid flat on the screen round that point. It gets longer for three frames,
 *      stays for six and gets shorter for three.
 * Entry: nothing; the running task holds the place, the turn (step), the length (target) and how far it turns in a frame (otherActor).
 * Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBreathStreakTask(void)
{
    MovingEffectTask *task;
    POLY_G3 *triangle;
    s32 frame;
    s32 done;
    s32 depth;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 3) {
        done = (frame << 12) / 3;
        breath_streak_work->scale.vx = task->target * done >> 12;
    } else {
        frame -= 3;
        if (frame < 6) {
            breath_streak_work->scale.vx = task->target;
        } else {
            frame -= 6;
            if (frame < 3) {
                done = (frame << 12) / 3;
                breath_streak_work->scale.vx = task->target * (0x1000 - done) >> 12;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    SetRotMatrix(&HEAD_MATRIX);
    SetTransMatrix(&HEAD_MATRIX);
    breath_streak_work->depth = RotTransPers(&task->place, &breath_streak_work->screen, &breath_streak_work->cue, &breath_streak_work->flag);
    RotMatrixYXZ(&task->step, &breath_streak_work->matrix);
    ReadGeomOffset(&breath_streak_work->centerX, &breath_streak_work->centerY);
    breath_streak_work->matrix.t[0] = breath_streak_work->screen.vx - breath_streak_work->centerX;
    breath_streak_work->matrix.t[1] = breath_streak_work->screen.vy - breath_streak_work->centerY;
    breath_streak_work->matrix.t[2] = ReadGeomScreen();
    breath_streak_work->scale.vy = breath_streak_work->scale.vz = 0x1000;
    ScaleMatrix(&breath_streak_work->matrix, &breath_streak_work->scale);
    SetRotMatrix(&breath_streak_work->matrix);
    SetTransMatrix(&breath_streak_work->matrix);
    triangle = ProjectBahamutZeroBreathStreak();
    setColour0(triangle, 0x32808080);
    setColour1(triangle, 0x802020);
    setColour2(triangle, 0x802020);
    depth = breath_streak_work->depth >> 2;
    if (depth > 0) {
        AddPrim(&battle_frame->depths[depth], triangle);
    }
    if (!battle_paused) {
        task->frame++;
        task->step.vz += task->otherActor;
    }
}

/*
 * @routine m_vahamut0 801B42F0 StartBahamutZeroBreathStreaksTask
 * WHAT IT DOES: Sends out streaks of light round the ball for 63 frames.
 * HOW: One in each frame. Each starts at a random angle beyond the one before it, with a random length, and turns either way.
 * Entry: nothing; the running task counts the frames. Exit: breath_streak_angle holds the last angle.
 */
void StartBahamutZeroBreathStreaksTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *streak;
    s32 due;
    s32 turn;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * STREAK_RATE & 0xFF) + STREAK_RATE;
        while (due >= 256) {
            streak = &effect_tasks[StartEffectTask(DrawBahamutZeroBreathStreakTask)];
            streak->state = task->frame;
            streak->place.vx = 0;
            streak->place.vy = 150;
            streak->place.vz = -750;
            streak->step.vx = streak->step.vy = 0;
            turn = (rand() & 0x7FF) + 0x400;
            streak->step.vz = breath_streak_angle += turn;
            streak->otherActor = rand() % 32 + 32;
            if (rand() & 0x800) {
                streak->otherActor = -streak->otherActor;
            }
            streak->target = rand() % 0xA00 + 0x600;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= 63) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B4470 DrawBahamutZeroBreathTask
 * WHAT IT DOES: Draws the beam from the summon's mouth down to the Earth.
 * HOW: For 15 frames a wide beam hangs on the summon's head and gets longer. Then the same model is drawn thin and long in the space of the
 *      view, with a tip that runs ahead of it until frame 30 and after that a glow at its end, which grows for 40 frames. In every
 *      other frame beam and tip are a little darker, so that they flicker.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroBreathTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 length;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 30) {
        done = (frame << 12) / 30;
        length = done * BEAM_LENGTH >> 12;
    } else {
        frame -= 30;
        if (frame < 40) {
            length = BEAM_LENGTH;
        } else {
            task->state = -1;
            return;
        }
    }
    bahamut_zero_breath_beam_request.fade = breath_tip_request.fade = task->frame & 1 ? 0 : 128;
    SetFarColor(0, 0, 0);
    if (task->frame < 15) {
        RotMatrixYXZ(&breath_no_turn, &bahamut_zero_breath_beam_work->part);
        bahamut_zero_breath_beam_work->part.t[0] = 0;
        bahamut_zero_breath_beam_work->part.t[1] = -50;
        bahamut_zero_breath_beam_work->part.t[2] = -950;
        bahamut_zero_breath_beam_work->scale.vx = bahamut_zero_breath_beam_work->scale.vy = 0x900;
        bahamut_zero_breath_beam_work->scale.vz = ((length << 12) / BEAM_MODEL_LENGTH << 12) / 512 * 0xC00 >> 12;
        ScaleMatrix(&bahamut_zero_breath_beam_work->part, &bahamut_zero_breath_beam_work->scale);
        CompMatrix(&HEAD_MATRIX, &bahamut_zero_breath_beam_work->part, &bahamut_zero_breath_beam_work->matrix);
        SetRotMatrix(&bahamut_zero_breath_beam_work->matrix);
        SetTransMatrix(&bahamut_zero_breath_beam_work->matrix);
        battle_packet_pointer = DrawEffectModel(&bahamut_zero_breath_beam_request, battle_frame->depths, 12, battle_packet_pointer);
    } else {
        RotMatrixYXZ(&breath_beam_turn, &bahamut_zero_breath_beam_work->part);
        bahamut_zero_breath_beam_work->part.t[0] = 0;
        bahamut_zero_breath_beam_work->part.t[1] = -10000;
        bahamut_zero_breath_beam_work->part.t[2] = -10000;
        bahamut_zero_breath_beam_work->scale.vx = bahamut_zero_breath_beam_work->scale.vy = 0x180;
        bahamut_zero_breath_beam_work->scale.vz = (length << 12) / BEAM_MODEL_LENGTH;
        ScaleMatrix(&bahamut_zero_breath_beam_work->part, &bahamut_zero_breath_beam_work->scale);
        CompMatrix(&bahamut_zero_view, &bahamut_zero_breath_beam_work->part, &bahamut_zero_breath_beam_work->matrix);
        SetRotMatrix(&bahamut_zero_breath_beam_work->matrix);
        SetTransMatrix(&bahamut_zero_breath_beam_work->matrix);
        battle_packet_pointer = DrawEffectModel(&bahamut_zero_breath_beam_request, battle_frame->depths, 12, battle_packet_pointer);
        if (task->frame < 30) {
            RotMatrixYXZ(&breath_beam_turn, &bahamut_zero_breath_beam_work->part);
            breath_tip_matrix.t[2] = -(length - 637);
            CompMatrix(&bahamut_zero_breath_beam_work->part, &breath_tip_matrix, &bahamut_zero_breath_beam_work->matrix);
            CompMatrix(&bahamut_zero_view, &bahamut_zero_breath_beam_work->matrix, &bahamut_zero_breath_beam_work->matrix);
            SetRotMatrix(&bahamut_zero_breath_beam_work->matrix);
            SetTransMatrix(&bahamut_zero_breath_beam_work->matrix);
            battle_packet_pointer = DrawEffectModel(&breath_tip_request, battle_frame->depths, 12, battle_packet_pointer);
        } else {
            frame = task->frame - 30;
            done = (frame << 12) / 40;
            done = EaseBahamutZeroProgress(done, 767);
            RotMatrixYXZ(&breath_no_turn, &bahamut_zero_breath_beam_work->matrix);
            bahamut_zero_breath_beam_work->scale.vx = bahamut_zero_breath_beam_work->scale.vy = bahamut_zero_breath_beam_work->scale.vz = done * 32 >> 12;
            ScaleMatrix(&bahamut_zero_breath_beam_work->matrix, &bahamut_zero_breath_beam_work->scale);
            bahamut_zero_breath_beam_work->turn.vx = breath_beam_turn.vx;
            bahamut_zero_breath_beam_work->turn.vy = breath_beam_turn.vy;
            bahamut_zero_breath_beam_work->turn.vz = 0;
            RotMatrixYXZ(&bahamut_zero_breath_beam_work->turn, &bahamut_zero_breath_beam_work->part);
            CompMatrix(&bahamut_zero_view, &bahamut_zero_breath_beam_work->part, &bahamut_zero_breath_beam_work->part);
            bahamut_zero_breath_beam_work->turn.vx = bahamut_zero_breath_beam_work->turn.vy = 0;
            bahamut_zero_breath_beam_work->turn.vz = -length;
            SetRotMatrix(&bahamut_zero_breath_beam_work->part);
            SetTransMatrix(&bahamut_zero_breath_beam_work->part);
            RotTrans(&bahamut_zero_breath_beam_work->turn, (VECTOR *)bahamut_zero_breath_beam_work->matrix.t, &bahamut_zero_breath_beam_work->flag);
            SetRotMatrix(&bahamut_zero_breath_beam_work->matrix);
            SetTransMatrix(&bahamut_zero_breath_beam_work->matrix);
            battle_packet_pointer = DrawEffectModel(&breath_end_request, battle_frame->depths, 12, battle_packet_pointer);
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B493C DrawBahamutZeroFirstImpactTask
 * WHAT IT DOES: Draws the first flash on the Earth where the beam strikes.
 * HOW: A flat model that lies on the Earth. It grows for 30 frames and goes dark in the last 25.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroFirstImpactTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        first_impact_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 25) {
            done = (frame << 12) / 25;
            first_impact_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    done = (task->frame << 12) / 30;
    first_impact_work->scale.vx = first_impact_work->scale.vy = first_impact_work->scale.vz = done * 0x1800 >> 12;
    RotMatrixYXZ(&first_impact_turn, &first_impact_work->matrix);
    first_impact_work->matrix.t[0] = 0;
    first_impact_work->matrix.t[1] = -3536;
    first_impact_work->matrix.t[2] = -3536;
    ScaleMatrix(&first_impact_work->matrix, &first_impact_work->scale);
    CompMatrix(&bahamut_zero_view, &first_impact_work->matrix, &first_impact_work->matrix);
    SetRotMatrix(&first_impact_work->matrix);
    SetTransMatrix(&first_impact_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&first_impact_request, &battle_frame->depths[FARTHEST_DEPTH - 6], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B4AEC DrawBahamutZeroSecondImpactTask
 * WHAT IT DOES: Draws the second flash, which runs out over the Earth from where the beam strikes.
 * HOW: Another flat model at the same place. It grows for 40 frames. The way half clear packets are mixed is changed before it and set back
 *      behind it.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroSecondImpactTask(void)
{
    MovingEffectTask *task;
    s32 done;

    task = &effect_tasks[current_effect_task];
    done = (task->frame << 12) / 40;
    second_impact_work->scale.vx = second_impact_work->scale.vy = second_impact_work->scale.vz = done * 0x2000 >> 12;
    RotMatrixYXZ(&second_impact_turn, &second_impact_work->matrix);
    second_impact_work->matrix.t[0] = 0;
    second_impact_work->matrix.t[1] = -3536;
    second_impact_work->matrix.t[2] = -3536;
    ScaleMatrix(&second_impact_work->matrix, &second_impact_work->scale);
    CompMatrix(&bahamut_zero_view, &second_impact_work->matrix, &second_impact_work->matrix);
    SetRotMatrix(&second_impact_work->matrix);
    SetTransMatrix(&second_impact_work->matrix);
    SetFarColor(0, 0, 0);
    ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH - 5], 0x20);
    battle_packet_pointer = DrawEffectModel(&second_impact_request, &battle_frame->depths[FARTHEST_DEPTH - 5], 0, battle_packet_pointer);
    ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH - 5], 0x40);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 40) {
            task->state = -1;
        }
    }
}

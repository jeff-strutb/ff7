/* What is seen in the tunnel: rays, a light, shining balls and a picture behind them. */
#include "knights.h"

/* A ray on its way across the picture. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[8];
    s16 distance;               /* 0C: from the middle, at its outer end */
    s16 step;                   /* 0E: not read */
    s16 angle;                  /* 10 */
    u8 unk12[14];
} RayTask;

/* A picture put on the screen as it is. */
typedef struct {
    s16 x, y;                   /* 00 */
    s16 u, v;                   /* 04 */
    s16 w, h;                   /* 08 */
    u8 r, g, b, code;           /* 0C */
    u16 texturePage;            /* 10 */
    u16 palette;                /* 12 */
} BackdropPicture;

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 framesIn;               /* 04 */
    s16 framesFull;             /* 06 */
    s16 framesOut;              /* 08 */
    u8 unk0A[22];
} FadedEffectTask;

/* How a shining ball turns, fades and looks. */
typedef struct {
    SVECTOR turn;               /* 00 */
    SVECTOR turnStep;           /* 08 */
    s16 framesIn;               /* 10 */
    s16 framesFull;             /* 12 */
    s16 framesOut;              /* 14 */
    s16 kind;                   /* 16: which of the two models */
} ShiningBall;

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[8];
    ShiningBall *ball;          /* 14 */
    u8 unk18[8];
} ShiningBallTask;

typedef struct Tunnel Tunnel;

struct Tunnel {
    u8 settings[0x34];          /* tunnel.c knows what they mean */
};

extern s32 light_turning_model[];
extern s32 light_facing_model[];
extern ModelDrawRequest inward_ray_request;
extern EffectWork *inward_ray_work;
extern s32 inward_rays_due;
extern ModelDrawRequest outward_ray_request;
extern EffectWork *outward_ray_work;
extern s32 outward_rays_due;
extern BackdropPicture backdrop_picture;
extern s32 backdrop_scroll;
extern ModelDrawRequest still_model_request;
extern ScaleWork *still_model_work;
extern ModelDrawRequest ball_request_a;
extern ModelDrawRequest ball_request_b;
extern ScaleWork *ball_work;
extern ModelDrawRequest beating_light_request;
extern EffectWork *beating_light_work;
extern Tunnel flight1_tunnels[2];
extern Tunnel flight2_tunnels[2];
extern Tunnel flight3_tunnel;
extern Tunnel flight4_tunnel;
extern Tunnel flight5_tunnel;
extern ShiningBall flight5_ball;
extern ShiningBall flight6_ball;
extern ModelDrawRequest *ball_request;

extern void SetDrawMode(DR_MODE *packet, s32 onScreen, s32 dither, s32 texturePage, RECT *window);
extern void StartKnightsTunnel(Tunnel *tunnel);

/*
 * @routine m_knights 801BB548 RunKnightsInwardRay
 * WHAT IT DOES: Runs a ray that flies into the middle of the picture.
 * HOW: It starts at its distance, moves inwards in ten frames, and gets shorter meanwhile.
 * Entry: nothing; the running task holds the distance and the angle. Exit: the packet pointer moves on.
 */
void RunKnightsInwardRay(void)
{
    RayTask *task;
    s32 amount;
    s32 distance;

    task = (RayTask *)&effect_tasks[current_effect_task];
    inward_ray_work->turn.vx = 0;
    inward_ray_work->turn.vy = 0;
    inward_ray_work->turn.vz = task->angle;
    RotMatrixYXZ(&inward_ray_work->turn, &inward_ray_work->matrix);
    amount = 0x1000 - EaseKnightsShare((task->frame << 12) / 10, 0x4E0);
    distance = task->distance * amount >> 12;
    inward_ray_work->matrix.t[0] = -(distance * rsin(task->angle) >> 12);
    inward_ray_work->matrix.t[1] = (distance * rcos(task->angle) >> 12) - 37;
    inward_ray_work->matrix.t[2] = 512;
    inward_ray_work->scale.vx = 32;
    inward_ray_work->scale.vy = amount * 0x100 >> 12;
    inward_ray_work->scale.vz = 0;
    ScaleMatrix(&inward_ray_work->matrix, &inward_ray_work->scale);
    SetRotMatrix(&inward_ray_work->matrix);
    SetTransMatrix(&inward_ray_work->matrix);
    battle_packet_pointer = DrawEffectModel(&inward_ray_request, &battle_frame->depths[0xFFD], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_knights 801BB6EC StartKnightsInwardRays
 * WHAT IT DOES: Sends rays into the middle of the picture.
 * HOW: The rate grows for 30 frames to 4 rays in a frame, stays for 56, and falls to nothing in 37. What is less than one ray is
 *      kept for the next frame. A ray's angle is random, and its distance is between 300 and 499.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartKnightsInwardRays(void)
{
    MovingEffectTask *task;
    RayTask *ray;
    s32 frame;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 30) {
            due = BETWEEN(0, 0x400, (frame << 12) / 30);
        } else {
            frame -= 30;
            if (frame < 56) {
                due = 0x400;
            } else {
                frame -= 56;
                if (frame >= 37) {
                    task->state = -1;
                    return;
                }
                due = BETWEEN(0x400, 0, (frame << 12) / 37);
            }
        }
        inward_rays_due = due + inward_rays_due;
        while (inward_rays_due >= 0x100) {
            ray = (RayTask *)&effect_tasks[StartEffectTask(RunKnightsInwardRay)];
            ray->distance = rand() % 200 + 300;
            ray->step = -ray->distance / 10;
            ray->angle = rand() & 0xFFF;
            inward_rays_due -= 0x100;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801BB8C4 RunKnightsOutwardRay
 * WHAT IT DOES: Runs a ray that flies out of the middle of the picture.
 * HOW: It moves outwards in ten frames and gets longer meanwhile.
 * Entry: nothing; the running task holds the distance and the angle. Exit: the packet pointer moves on.
 */
void RunKnightsOutwardRay(void)
{
    RayTask *task;
    s32 amount;
    s32 distance;

    task = (RayTask *)&effect_tasks[current_effect_task];
    outward_ray_work->turn.vx = 0;
    outward_ray_work->turn.vy = 0;
    outward_ray_work->turn.vz = task->angle;
    RotMatrixYXZ(&outward_ray_work->turn, &outward_ray_work->matrix);
    amount = (task->frame << 12) / 10;
    amount = EaseKnightsShare(amount, -0x4E0);
    distance = task->distance * amount >> 12;
    outward_ray_work->matrix.t[0] = -(distance * rsin(task->angle) >> 12);
    outward_ray_work->matrix.t[1] = (distance * rcos(task->angle) >> 12) - 37;
    outward_ray_work->matrix.t[2] = 512;
    outward_ray_work->scale.vx = 32;
    outward_ray_work->scale.vy = amount * 0x100 >> 12;
    outward_ray_work->scale.vz = 0;
    ScaleMatrix(&outward_ray_work->matrix, &outward_ray_work->scale);
    SetRotMatrix(&outward_ray_work->matrix);
    SetTransMatrix(&outward_ray_work->matrix);
    battle_packet_pointer = DrawEffectModel(&outward_ray_request, &battle_frame->depths[0xFFD], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_knights 801BBA64 StartKnightsOutwardRays
 * WHAT IT DOES: Sends rays out of the middle of the picture.
 * HOW: The rate grows for 57 frames to 3 rays in a frame, stays for 132, and falls to nothing in 15. What is less than one ray is
 *      kept for the next frame. A ray's angle is random, and its distance is between 300 and 499.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartKnightsOutwardRays(void)
{
    MovingEffectTask *task;
    RayTask *ray;
    s32 frame;
    s32 part;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 57) {
            part = (frame << 12) / 57;
            due = BETWEEN(0, 0x300, part);
        } else {
            frame -= 57;
            if (frame < 132) {
                due = 0x300;
            } else {
                frame -= 132;
                if (frame >= 15) {
                    task->state = -1;
                    return;
                }
                part = (frame << 12) / 15;
                due = BETWEEN(0x300, 0, part);
            }
        }
        outward_rays_due = due + outward_rays_due;
        while (outward_rays_due >= 0x100) {
            ray = (RayTask *)&effect_tasks[StartEffectTask(RunKnightsOutwardRay)];
            ray->distance = rand() % 200 + 300;
            ray->angle = rand() & 0xFFF;
            outward_rays_due -= 0x100;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801BBC20 DrawKnightsBackdropPiece
 * WHAT IT DOES: Puts a picture on the screen.
 * HOW: Writes a sprite and the command that sets its texture page. The page is put into the list last, so it is run first.
 * Entry: the picture, the order table, the place for the packets. Exit: the place behind the packets.
 */
void *DrawKnightsBackdropPiece(BackdropPicture *picture, u32 *order, void *packet)
{
    SPRT *sprite;
    DR_MODE *mode;

    sprite = packet;
    sprite->tag = 0x04000000;
    *(u32 *)&sprite->r0 = *(u32 *)&picture->r;
    *(u32 *)&sprite->x0 = *(u32 *)&picture->x;
    sprite->u0 = picture->u;
    sprite->v0 = picture->v;
    sprite->clut = picture->palette;
    *(u32 *)&sprite->w = *(u32 *)&picture->w;
    AddPrim(order, sprite);
    mode = (DR_MODE *)(sprite + 1);
    SetDrawMode(mode, 0, 1, picture->texturePage, 0);
    AddPrim(order, mode);
    return mode + 1;
}

/*
 * @routine m_knights 801BBCE0 RunKnightsBackdrop
 * WHAT IT DOES: Runs the picture behind the rays, which moves to the right all the time.
 * HOW: Puts the same picture on the screen three times, 256 dots apart, and moves all of them by four dots in each frame. The shade grows, stays and
 *      falls over the task's three spans of frames.
 * Entry: nothing; the running task holds the spans. Exit: the packet pointer moves on.
 */
void RunKnightsBackdrop(void)
{
    FadedEffectTask *task;
    s32 frame;
    s32 part;

    task = (FadedEffectTask *)&effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < task->framesIn) {
        part = (frame << 12) / task->framesIn;
        backdrop_picture.r = backdrop_picture.g = backdrop_picture.b = BETWEEN(0, 0x80, part);
    } else {
        frame -= task->framesIn;
        if (frame < task->framesFull) {
            backdrop_picture.r = backdrop_picture.g = backdrop_picture.b = 0x80;
        } else {
            frame -= task->framesFull;
            if (frame < task->framesOut) {
                part = (frame << 12) / task->framesOut;
                backdrop_picture.r = backdrop_picture.g = backdrop_picture.b = BETWEEN(0x80, 0, part);
            } else {
                task->state = -1;
                return;
            }
        }
    }
    backdrop_picture.x = backdrop_scroll - 0x100;
    battle_packet_pointer = DrawKnightsBackdropPiece(&backdrop_picture, &battle_frame->depths[FARTHEST_DEPTH], battle_packet_pointer);
    backdrop_picture.x += 0x100;
    battle_packet_pointer = DrawKnightsBackdropPiece(&backdrop_picture, &battle_frame->depths[FARTHEST_DEPTH], battle_packet_pointer);
    backdrop_picture.x += 0x100;
    battle_packet_pointer = DrawKnightsBackdropPiece(&backdrop_picture, &battle_frame->depths[FARTHEST_DEPTH], battle_packet_pointer);
    if (!battle_paused) {
        backdrop_scroll = (backdrop_scroll + 4) & 0xFF;
        task->frame++;
    }
}

/*
 * @routine m_knights 801BBEC8 RunKnightsStillModel
 * WHAT IT DOES: Runs a model in the middle of the picture that comes out of black, stays, and fades. Nothing in the summon starts it.
 * HOW: It is turned as the summon's space is, at three sixteenths of its size.
 * Entry: nothing; the running task holds the three spans of frames. Exit: the packet pointer moves on.
 */
void RunKnightsStillModel(void)
{
    FadedEffectTask *task;
    s32 frame;
    s32 part;

    task = (FadedEffectTask *)&effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < task->framesIn) {
        part = (frame << 12) / task->framesIn;
        still_model_request.fade = 0x1000 - part;
    } else {
        frame -= task->framesIn;
        if (frame < task->framesFull) {
            still_model_request.fade = 0;
        } else {
            frame -= task->framesFull;
            if (frame < task->framesOut) {
                part = (frame << 12) / task->framesOut;
                still_model_request.fade = part;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    still_model_work->matrix = knights_view;
    still_model_work->scale.vx = still_model_work->scale.vy = still_model_work->scale.vz = 0x300;
    ScaleMatrix(&still_model_work->matrix, &still_model_work->scale);
    still_model_work->matrix.t[0] = 0;
    still_model_work->matrix.t[1] = -37;
    still_model_work->matrix.t[2] = 512;
    SetRotMatrix(&still_model_work->matrix);
    SetTransMatrix(&still_model_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&still_model_request, &battle_frame->depths[0xFFE], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_knights 801BC0E0 RunKnightsBall
 * WHAT IT DOES: Runs a shining ball in the middle of the picture.
 * HOW: It comes out of black, stays, and fades back over its three spans of frames. It turns by the same step in each frame.
 * Entry: nothing; the running task holds the place and the settings. Exit: the packet pointer moves on.
 */
void RunKnightsBall(void)
{
    ShiningBallTask *task;
    ShiningBall *ball;
    s32 frame;
    s32 part;

    task = (ShiningBallTask *)&effect_tasks[current_effect_task];
    ball = task->ball;
    if (ball->kind == 0) {
        ball_request = &ball_request_a;
    } else {
        ball_request = &ball_request_b;
    }
    frame = task->frame;
    if (frame < ball->framesIn) {
        part = (frame << 12) / ball->framesIn;
        ball_request->fade = 0x1000 - part;
    } else {
        frame -= ball->framesIn;
        if (frame < ball->framesFull) {
            ball_request->fade = 0;
        } else {
            frame -= ball->framesFull;
            if (frame < ball->framesOut) {
                part = (frame << 12) / ball->framesOut;
                ball_request->fade = part;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    RotMatrixYXZ(&ball->turn, &ball_work->matrix);
    ball_work->scale.vx = ball_work->scale.vy = ball_work->scale.vz = 0x300;
    ScaleMatrix(&ball_work->matrix, &ball_work->scale);
    ball_work->matrix.t[0] = task->place.vx;
    ball_work->matrix.t[1] = task->place.vy;
    ball_work->matrix.t[2] = task->place.vz;
    SetRotMatrix(&ball_work->matrix);
    SetTransMatrix(&ball_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(ball_request, &battle_frame->depths[0xFFE], 0, battle_packet_pointer);
    if (!battle_paused) {
        ball->turn.vx += ball->turnStep.vx;
        ball->turn.vy += ball->turnStep.vy;
        ball->turn.vz += ball->turnStep.vz;
        task->frame++;
    }
}

/*
 * @routine m_knights 801BC334 RunKnightsLight
 * WHAT IT DOES: Runs a light in the middle of the picture that turns and beats.
 * HOW: Comes out of black in 36 frames. In the next 359 it grows by a quarter and beats once in 15 frames, the more the longer it lasts; it
 *      fades in the last thirty of them. The light is two models of one size: one turns about all axes, the other faces the camera.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunKnightsLight(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;
    s32 beat;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 36) {
        part = (frame << 12) / 36;
        beating_light_request.fade = 0x1000 - part;
        size = 64;
    } else {
        frame -= 36;
        if (frame < 359) {
            part = (frame << 12) / 359;
            size = BETWEEN(64, 80, part);
            beat = BETWEEN(-0x800, 0x1000, (rsin((frame % 15 << 12) / 15) + 0x1000) / 2);
            size = size * ((beat * part >> 12) + 0x1000) >> 12;
            if (frame < 329) {
                beating_light_request.fade = 0;
            } else {
                part = ((frame - 329) << 12) / 30;
                beating_light_request.fade = part;
            }
        } else {
            task->state = -1;
            return;
        }
    }
    beating_light_work->turn.vx = task->frame * 0x80;
    beating_light_work->turn.vy = task->frame * 0x40;
    beating_light_work->turn.vz = task->frame * 0x20;
    RotMatrixYXZ(&beating_light_work->turn, &beating_light_work->matrix);
    beating_light_work->matrix.t[0] = 0;
    beating_light_work->matrix.t[1] = -37;
    beating_light_work->matrix.t[2] = 512;
    beating_light_work->scale.vx = beating_light_work->scale.vy = beating_light_work->scale.vz = size;
    ScaleMatrix(&beating_light_work->matrix, &beating_light_work->scale);
    SetRotMatrix(&beating_light_work->matrix);
    SetTransMatrix(&beating_light_work->matrix);
    SetFarColor(0, 0, 0);
    beating_light_request.model = light_turning_model;
    battle_packet_pointer = DrawEffectModel(&beating_light_request, &battle_frame->depths[0xFFD], 0, battle_packet_pointer);
    beating_light_work->turn.vx = beating_light_work->turn.vy = beating_light_work->turn.vz = 0;
    RotMatrixYXZ(&beating_light_work->turn, &beating_light_work->matrix);
    ScaleMatrix(&beating_light_work->matrix, &beating_light_work->scale);
    SetRotMatrix(&beating_light_work->matrix);
    beating_light_request.model = light_facing_model;
    battle_packet_pointer = DrawEffectModel(&beating_light_request, &battle_frame->depths[0xFFC], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_knights 801BC65C StartKnightsFlight1
 * WHAT IT DOES: Starts the flight before the first knights.
 * HOW: Two tunnels are drawn, one in the other.
 * Entry: nothing. Exit: this task ends itself.
 */
void StartKnightsFlight1(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    StartKnightsTunnel(&flight1_tunnels[0]);
    StartKnightsTunnel(&flight1_tunnels[1]);
    task->state = -1;
}

/*
 * @routine m_knights 801BC6BC StartKnightsFlight2
 * WHAT IT DOES: Starts the flight before the third knight.
 * HOW: Two tunnels are drawn, one in the other.
 * Entry: nothing. Exit: this task ends itself.
 */
void StartKnightsFlight2(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    StartKnightsTunnel(&flight2_tunnels[0]);
    StartKnightsTunnel(&flight2_tunnels[1]);
    task->state = -1;
}

/*
 * @routine m_knights 801BC71C StartKnightsFlight3
 * WHAT IT DOES: Starts the flight before the fifth knight.
 * HOW: One tunnel, with rays that fly into its middle.
 * Entry: nothing. Exit: this task ends itself.
 */
void StartKnightsFlight3(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    StartKnightsTunnel(&flight3_tunnel);
    StartEffectTask(StartKnightsInwardRays);
    task->state = -1;
}

/*
 * @routine m_knights 801BC778 StartKnightsFlight4
 * WHAT IT DOES: Runs the start of the flight before the seventh knight.
 * HOW: The moving picture comes first, for 37, 115 and 108 frames. The tunnel follows 37 frames later, when the picture is at its full shade.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartKnightsFlight4(void)
{
    MovingEffectTask *task;
    FadedEffectTask *backdrop;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            backdrop = (FadedEffectTask *)&effect_tasks[StartEffectTask(RunKnightsBackdrop)];
            backdrop->framesIn = 37;
            backdrop->framesFull = 115;
            backdrop->framesOut = 108;
        } else if (task->frame == 37) {
            StartKnightsTunnel(&flight4_tunnel);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801BC838 StartKnightsFlight5
 * WHAT IT DOES: Starts the flight before the ninth knight.
 * HOW: One tunnel, with the light that beats and a shining ball in its middle.
 * Entry: nothing. Exit: this task ends itself.
 */
void StartKnightsFlight5(void)
{
    MovingEffectTask *task;
    ShiningBallTask *made;

    task = &effect_tasks[current_effect_task];
    StartEffectTask(RunKnightsLight);
    StartKnightsTunnel(&flight5_tunnel);
    made = (ShiningBallTask *)&effect_tasks[StartEffectTask(RunKnightsBall)];
    made->ball = &flight5_ball;
    made->place.vx = 0;
    made->place.vy = -37;
    made->place.vz = 512;
    task->state = -1;
}

/*
 * @routine m_knights 801BC8D4 StartKnightsFlight6
 * WHAT IT DOES: Starts the second shining ball, before the tenth knight.
 * HOW: It is put where the first one was.
 * Entry: nothing. Exit: this task ends itself.
 */
void StartKnightsFlight6(void)
{
    MovingEffectTask *task;
    ShiningBallTask *made;

    task = &effect_tasks[current_effect_task];
    made = (ShiningBallTask *)&effect_tasks[StartEffectTask(RunKnightsBall)];
    made->ball = &flight6_ball;
    made->place.vx = 0;
    made->place.vy = -37;
    made->place.vz = 512;
    task->state = -1;
}

/*
 * @routine m_knights 801BC950 StartKnightsFlight7
 * WHAT IT DOES: Starts the rays that fly out of the middle, before the eleventh knight.
 * HOW: Starts the task that sends them.
 * Entry: nothing. Exit: this task ends itself.
 */
void StartKnightsFlight7(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    StartEffectTask(StartKnightsOutwardRays);
    task->state = -1;
}

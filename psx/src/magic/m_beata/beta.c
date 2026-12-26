/* The enemy skill Beta: two walls of fire turn round the targets, and a storm of embers flies in the wind between them. */
#include "../m_hado/attack_effects.h"
#include "gte.h"

#define WIND_POINTS 16
#define EMBERS 120
#define EMBERS_A_FRAME 10
#define EMBER_AREA 8000                 /* how wide and how deep the embers lie */
#define EMBER_HEIGHT 3000
#define CLEAR_MIDDLE 800                /* no ember begins this near to the middle */

#define FIRE_FRAME 14                   /* of the timetable */
#define HIT_FRAME 60
#define LIGHT_FRAME 64
#define LAST_FRAME 72

/* One of the walls, and the timetable. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 turn;                   /* 0C */
    s16 turnStep;               /* 0E */
    s16 size;                   /* 10: of a wall, 0x1000 is 1; of the timetable, how far the fire reaches */
    s16 emberCount;             /* 12: the embers that have been lit */
    s16 unk14[6];               /* 14 */
} BetaTask;

/* A point where the wind is known. */
typedef struct {
    SVECTOR place;              /* 00 */
    SVECTOR wind;               /* 08 */
} BetaWindPoint;

typedef struct {
    s32 framesLeft;             /* 00: 0 is an ember that does not burn */
    SVECTOR place;              /* 04 */
    s32 alwaysZero[4];               /* 0C: set to 0, never read */
    s32 weight;                 /* 1C: the wind is divided by it */
} BetaEmber;

/* The working memory of the embers, at the start of the fast RAM. */
typedef struct {
    u32 *order;                 /* 00 */
    s32 shift;                  /* 04: makes a depth coarser */
    u8 *packet;                 /* 08 */
    s32 unk0C[2];               /* 0C */
    s32 depth;                  /* 14 */
    s32 flag;                   /* 18 */
    MATRIX camera;              /* 1C */
    SVECTOR next;               /* 3C: where the ember flies */
    u8 unk44[0x18];             /* 44 */
    s32 head;                   /* 5C: on the screen, x and y in one word */
    s32 tail;                   /* 60 */
    s32 nearestDistance;        /* 64 */
    s32 secondDistance;         /* 68 */
    s32 nearest;                /* 6C: the wind point */
    s32 second;                 /* 70: the one behind it */
} BetaEmberWork;

#define BETA_TASK(number) ((BetaTask *)&effect_tasks[number])

extern s16 stage_fade_level[];
extern u8 beta_textures[];
extern s32 beta_first_model[];
extern s32 beta_second_model[];
extern BetaWindPoint beta_wind[WIND_POINTS];
extern s16 beta_stage_level;
extern void *beta_packet_pointer;
extern MovingEffectTask *beta_packet_task;
extern BetaEmber beta_embers[EMBERS];
extern s32 beta_targets;
extern SVECTOR beta_center;

extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern void BetaPacketBufferTask(void);

/*
 * @routine m_beata 801B0074 DrawBetaFirstModel
 * WHAT IT DOES: Draws the first wall of fire and turns it.
 * HOW: The model is a third wider than it is high. It gets darker from frame 42 on and ends after frame 50. While the battle is paused it is drawn
 *      but does not turn.
 * Entry: nothing; the running task holds the place, the turn and the size. Exit: the packet pointer moves on.
 */
void DrawBetaFirstModel(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    BetaTask *wall;
    ModelDrawRequest *request;
    s16 third;

    wall = BETA_TASK(current_effect_task);
    turn.vx = 0;
    turn.vy = wall->turn;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = wall->place.vx;
    matrix.t[1] = wall->place.vy;
    matrix.t[2] = wall->place.vz;
    third = wall->size / 3;
    scale.vy = scale.vz = wall->size;
    scale.vx = third + scale.vy;
    scale.vz += third;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = beta_first_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (wall->frame >= 42) {
        request->fade -= (wall->frame - 42) * 16;
    }
    beta_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, beta_packet_pointer);
    if (wall->frame >= 50) {
        wall->state = -1;
    }
    if (!battle_paused) {
        wall->turn += wall->turnStep;
        wall->frame++;
    }
}

/*
 * @routine m_beata 801B0238 DrawBetaSecondModel
 * WHAT IT DOES: Draws the second wall of fire and turns it.
 * HOW: The same as for the first wall, with a model of its own.
 * Entry: nothing; the running task holds the place, the turn and the size. Exit: the packet pointer moves on.
 */
void DrawBetaSecondModel(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    BetaTask *wall;
    ModelDrawRequest *request;
    s16 third;

    wall = BETA_TASK(current_effect_task);
    turn.vx = 0;
    turn.vy = wall->turn;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = wall->place.vx;
    matrix.t[1] = wall->place.vy;
    matrix.t[2] = wall->place.vz;
    third = wall->size / 3;
    scale.vy = scale.vz = wall->size;
    scale.vx = third + scale.vy;
    scale.vz += third;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = beta_second_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (wall->frame >= 42) {
        request->fade -= (wall->frame - 42) * 16;
    }
    beta_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, beta_packet_pointer);
    if (wall->frame >= 50) {
        wall->state = -1;
    }
    if (!battle_paused) {
        wall->turn += wall->turnStep;
        wall->frame++;
    }
}

/*
 * @routine m_beata 801B03FC DrawBetaEmber
 * WHAT IT DOES: Draws one ember with its tail, both half clear.
 * HOW: The head is a square of 2 pixels. The tail is a triangle from there to the ember's old place and gets darker on the way. An ember too far out
 *      is left out. The tail begins at the head's corners, so two points on the screen are enough for both.
 * Entry: the working memory with order table, shift and packet pointer, the ember's new place, its old one. Exit: the packet pointer moves on.
 */
void DrawBetaEmber(BetaEmberWork *work, SVECTOR *place, SVECTOR *before)
{
    POLY_F4 *head;
    POLY_G3 *tail;
    u8 *next;
    s32 corner;
    s32 end;

    gte_ldv0(place);
    gte_rtps();
    gte_stflg(&work->flag);
    if (!(work->flag & TOO_FAR_OUT)) {
        gte_stsxy(&work->head);
        gte_stszotz(&work->depth);
        head = (POLY_F4 *)work->packet;
        tail = (POLY_G3 *)(head + 1);
        next = (u8 *)(tail + 1);
        gte_ldv0(before);
        gte_rtps();
        setPolyF4(head);
        setPolyG3(tail);
        setSemiTrans(head, 1);
        setSemiTrans(tail, 1);
        head->r0 = 66;
        head->g0 = 50;
        head->b0 = 34;
        tail->r0 = 48;
        tail->g0 = 20;
        tail->b0 = 16;
        tail->r1 = 50;
        tail->g1 = 22;
        tail->b1 = 18;
        tail->r2 = 4;
        tail->g2 = 4;
        tail->b2 = 4;
        gte_stsxy(&work->tail);
        corner = work->head;
        end = work->tail;
        *(s32 *)&head->x0 = corner;
        *(s32 *)&head->x1 = corner + 0x10001;
        *(s32 *)&head->x2 = corner + 0xFFFF;
        *(s32 *)&head->x3 = corner + 0x20000;
        *(s32 *)&tail->x0 = corner;
        *(s32 *)&tail->x1 = corner + 0x20000;
        *(s32 *)&tail->x2 = end;
        addPrim(&work->order[work->depth >> work->shift], head);
        addPrim(&work->order[work->depth >> work->shift], tail);
        work->packet = next;
    }
}

/*
 * @routine m_beata 801B0620 MoveBetaEmbers
 * WHAT IT DOES: Moves and draws all embers that burn.
 * HOW: Each ember looks for the two wind points that are nearest to it, with the sum of the three differences for the distance. The wind of the
 *      nearest and half of the other's, both divided by the ember's own weight, carry it on. While the battle is paused the embers are drawn, but
 *      they do not move and do not burn down.
 * Entry: the working memory. Exit: the place behind the last packet.
 */
void *MoveBetaEmbers(BetaEmberWork *work)
{
    s32 i;
    s32 n;                      /* the number of a wind point, and then the ember's weight */
    s32 x, y, z;
    s32 moveX, moveY, moveZ;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    for (i = 0; i < EMBERS; i++) {
        if (beta_embers[i].framesLeft == 0) {
            continue;
        }
        x = beta_embers[i].place.vx;
        y = beta_embers[i].place.vy;
        z = beta_embers[i].place.vz;
        work->nearestDistance = work->secondDistance = 0x7FFFFFFF;
        for (n = 0; n < WIND_POINTS; n++) {
            moveX = x - beta_wind[n].place.vx;
            moveX = moveX < 0 ? -moveX : moveX;
            moveY = y - beta_wind[n].place.vy;
            moveY = moveY < 0 ? -moveY : moveY;
            moveZ = z - beta_wind[n].place.vz;
            moveZ = moveZ < 0 ? -moveZ : moveZ;
            moveX = moveX + moveY + moveZ;
            if (moveX < work->nearestDistance) {
                if (work->nearestDistance < work->secondDistance) {
                    work->secondDistance = work->nearestDistance;
                    work->second = work->nearest;
                }
                work->nearestDistance = moveX;
                work->nearest = n;
            }
        }
        n = beta_embers[i].weight;
        if (battle_paused) {
            moveX = moveY = moveZ = 0;
        } else {
            moveX = beta_wind[work->nearest].wind.vx / n + (beta_wind[work->second].wind.vx >> 1) / n;
            moveY = beta_wind[work->nearest].wind.vy / n + (beta_wind[work->second].wind.vy >> 1) / n;
            moveZ = beta_wind[work->nearest].wind.vz / n + (beta_wind[work->second].wind.vz >> 1) / n;
            beta_embers[i].framesLeft--;
        }
        work->next.vx = x + moveX;
        work->next.vy = y + moveY;
        work->next.vz = z + moveZ;
        DrawBetaEmber(work, &work->next, &beta_embers[i].place);
        beta_embers[i].place.vx = work->next.vx;
        beta_embers[i].place.vy = work->next.vy;
        beta_embers[i].place.vz = work->next.vz;
    }
    return work->packet;
}

/*
 * @routine m_beata 801B0A04 PlaceBetaEmbers
 * WHAT IT DOES: Gives every ember a place and a weight, and moves the wind points to the targets.
 * HOW: The embers lie in a random place of a flat box around the middle of the targets, but not near the middle itself. None of them burns yet. The
 *      weight comes from the last bits of the place. The wind points are measured from the middle in the program's data; each start adds the middle
 *      to them, so the data is right for one use only.
 * Entry: nothing; the middle of the targets is set. Exit: the embers and the wind points.
 */
void PlaceBetaEmbers(void)
{
    s32 i, j;
    s32 x, y, z;
    s32 width;
    s32 height;
    s32 depth;

    width = EMBER_AREA;
    height = EMBER_HEIGHT;
    depth = EMBER_AREA;
    for (i = 0; i < EMBERS; i++) {
        beta_embers[i].framesLeft = 0;
        x = beta_center.vx + rand() % width - (width >> 1);
        z = beta_center.vz + rand() % depth - (depth >> 1);
        y = -(rand() % height);
        if (x > 0) {
            if (x < CLEAR_MIDDLE) {
                x += CLEAR_MIDDLE;
            }
        } else if (x > -CLEAR_MIDDLE) {
            x -= CLEAR_MIDDLE;
        }
        if (z > 0) {
            if (z < CLEAR_MIDDLE) {
                z += CLEAR_MIDDLE;
            }
        } else if (z > -CLEAR_MIDDLE) {
            z -= CLEAR_MIDDLE;
        }
        beta_embers[i].place.vx = x;
        beta_embers[i].place.vy = y;
        beta_embers[i].place.vz = z;
        for (j = 0; j < 4; j++) {
            beta_embers[i].alwaysZero[j] = 0;
        }
        beta_embers[i].weight = (x & 15) + 86 + (z & 15) + (y & 3) * 16;
    }
    for (i = 0; i < WIND_POINTS; i++) {
        beta_wind[i].place.vx += beta_center.vx;
        beta_wind[i].place.vy += beta_center.vy;
        beta_wind[i].place.vz += beta_center.vz;
    }
}

/*
 * @routine m_beata 801B0C90 RunBetaEmbers
 * WHAT IT DOES: Draws the embers and lights them.
 * HOW: Ten embers begin to burn in each of the first 12 frames, for 34 to 41 frames each. The task ends after frame 54. While the battle is paused
 *      the embers are drawn but no new ones are lit.
 * Entry: nothing; the running task counts the embers that are lit. Exit: the packet pointer moves on.
 */
void RunBetaEmbers(void)
{
    BetaTask *task;
    BetaEmberWork *work;
    s32 i;
    s32 end;

    task = BETA_TASK(current_effect_task);
    work = (BetaEmberWork *)0x1F800000;
    work->order = battle_frame->depths;
    work->shift = 2;
    work->packet = beta_packet_pointer;
    work->camera = battle_camera_matrix;
    beta_packet_pointer = MoveBetaEmbers(work);
    if (task->frame >= 54) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < EMBERS / EMBERS_A_FRAME) {
            i = task->emberCount;
            for (end = i + EMBERS_A_FRAME; i < end; i++) {
                beta_embers[i].framesLeft = rand() % 8 + 34;
            }
            task->emberCount = end;
        }
        task->frame++;
    }
}

/*
 * @routine m_beata 801B0E28 RunBeta
 * WHAT IT DOES: Runs Beta frame by frame.
 * HOW: The screen goes white in the first 10 frames. Frame 14 brings it back and starts the two walls, which turn at different speeds, and the
 *      embers. The stage goes to black from there to frame 34 and comes back from frame 64 on. Frame 60 tells the battle of the hits, frame 72 ends
 *      the task. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the middle of the targets and how far the fire reaches. Exit: nothing.
 */
void RunBeta(void)
{
    BetaTask *task;
    BetaTask *made;
    s32 i;

    task = BETA_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            FadeScreenToWhite(10);
        }
        if (task->frame == FIRE_FRAME) {
            FadeScreenFromWhite(36);
            made = BETA_TASK(StartEffectTask(DrawBetaFirstModel));
            made->place = task->place;
            made->turn = 0;
            made->turnStep = -16;
            made->size = (task->size << 12) / 2200;
            made = BETA_TASK(StartEffectTask(DrawBetaSecondModel));
            made->place = task->place;
            made->place.vy = -2500;
            made->turn = 0;
            made->turnStep = -12;
            made->size = (task->size << 12) / 2400;
            made = BETA_TASK(StartEffectTask(RunBetaEmbers));
            made->emberCount = 0;
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
        }
        if (task->frame >= FIRE_FRAME && task->frame < FIRE_FRAME + 20) {
            beta_stage_level = (task->frame - FIRE_FRAME) * 204;
            if (beta_stage_level > 0x1000) {
                beta_stage_level = 0x1000;
            }
        }
        if (task->frame >= LIGHT_FRAME) {
            beta_stage_level = 0x1000 - (task->frame - LIGHT_FRAME) * 512;
            if (beta_stage_level < 0) {
                beta_stage_level = 0;
            }
        }
        if (task->frame == HIT_FRAME) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & beta_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= LAST_FRAME) {
            beta_stage_level = 0;
            task->state = -1;
        }
        stage_fade_level[0] = beta_stage_level;
        task->frame++;
    }
}

/*
 * @routine m_beata 801B10DC SetUpBeta
 * WHAT IT DOES: Prepares Beta.
 * HOW: A task that lives for one frame. It starts the timetable in the middle of the targets and lays out the embers there.
 * Entry: nothing. Exit: the middle of the targets in the effect's global.
 */
void SetUpBeta(void)
{
    BetaTask *tasks;
    BetaTask *task;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    number = StartEffectTask(RunBeta);
    tasks = (BetaTask *)effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(beta_targets, &task->place);
    task->size = 3840;
    beta_center = task->place;
    PlaceBetaEmbers();
}

/*
 * @routine m_beata 801B1184 BeginBeta
 * WHAT IT DOES: Starts Beta.
 * HOW: Starts the task for the drawing memory, loads the textures, starts the task that prepares the effect, and plays the sound from the direction
 *      of the targets.
 * Entry: the targets as bits. Exit: the targets in the effect's global.
 */
void BeginBeta(s32 targets)
{
    beta_packet_task = &effect_tasks[StartEffectTask(BetaPacketBufferTask)];
    EffectTexturesLoad(beta_textures, 0, 0, 0);
    StartEffectTask(SetUpBeta);
    beta_targets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(beta_targets), 140);
}

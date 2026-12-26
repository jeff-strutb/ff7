/* The spell Shield: a shell of triangles closes round the target, flashes, and a second shell bursts off it. */
#include "../m_raise/spell_calls.h"
#include "gte.h"

#define FAST_RAM 0x1F800000
#define CLOSING_FRAMES 12               /* the triangles are in their places after so many */
#define OUTER_TRIANGLES 128             /* the triangles before this one move the other way */
#define LARGEST_BODY 1900
#define SHELL_MODEL_RADIUS 1000
#define BURST_MODEL_RADIUS 425
#define FRAME_SHELL 1
#define FRAME_WHITE 14
#define FRAME_BURST 15
#define FRAME_BACK 16
#define FRAME_HIT 32
#define FRAME_END 44

/* One triangle of the shell's model. */
typedef struct {
    u16 corners[3];             /* 00: offsets in bytes from the first point */
    u16 unk06;                  /* 06 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} ShellFace;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
} ShellPacket;

/* Where a triangle is, seen from its place in the shell. */
typedef struct {
    s16 x, y, z;                /* 00 */
    s16 unk06;                  /* 06 */
    s16 stepX, stepY, stepZ;    /* 08: what it comes nearer by in each frame */
    s16 unk0E[5];               /* 0E */
} ShellPiece;

/* What the shell is prepared and drawn with, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00: the length of its points, the points, then the faces */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    ShellPacket *packet;        /* 0C: where the next packet goes */
    u32 textureBits;            /* 10: the texture page, in the upper half */
    s32 facing;                 /* 14: not looked at here */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    s32 piece;                  /* 24: triangles gone through so far */
    u8 unk28[0x58];             /* 28 */
    VECTOR sideA;               /* 80: two sides of a triangle */
    VECTOR sideB;               /* 90 */
    VECTOR normal;              /* A0 */
    u8 unkB0[8];                /* B0 */
    SVECTOR corner0;            /* B8 */
    SVECTOR corner1;            /* C0 */
    SVECTOR corner2;            /* C8 */
} ShellWork;

#define CORNER(offset) ((SVECTOR *)(points + (offset)))

extern u8 shield_textures[];
extern s32 shield_shell_model[];
extern s32 shield_burst_model[];
extern void *shield_packet_pointer;
extern MovingEffectTask *shield_packet_task;
extern s32 shield_target;
extern ShellPiece shield_pieces[];

extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *result);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void ShieldPacketBufferTask(void);

/*
 * @routine m_seald 801B0074 PrepareShieldTriangles
 * WHAT IT DOES: Moves every triangle of the shell away from its place.
 * HOW: Each goes a random way of 1000 to 4999 along the line that stands on it, and will come back by a twelfth of that in each frame. The first 128
 *      go the opposite way, since their corners run the other way round.
 * Entry: the working memory, the points, the list of triangles. Exit: where the list ends; the number of triangles in the working memory grows.
 */
void *PrepareShieldTriangles(ShellWork *work, u8 *points, s32 *list)
{
    s32 count;
    s32 step;
    s32 distance;
    SVECTOR *c;
    s32 piece;
    SVECTOR *b;
    s32 i;
    SVECTOR *a;
    ShellFace *face;

    count = *list & 0xFFFF;
    piece = work->piece;
    face = (ShellFace *)(list + 1);
    for (i = 0; i < count; i++) {
        a = CORNER(face->corners[0]);
        b = CORNER(face->corners[1]);
        c = CORNER(face->corners[2]);
        work->sideA.vx = b->vx - c->vx;
        work->sideA.vy = b->vy - c->vy;
        work->sideA.vz = b->vz - c->vz;
        work->sideB.vx = a->vx - b->vx;
        work->sideB.vy = a->vy - b->vy;
        work->sideB.vz = a->vz - b->vz;
        distance = rand() % 4000 + 1000;
        step = distance / 12;
        OuterProduct12(&work->sideA, &work->sideB, &work->normal);
        VectorNormal(&work->normal, &work->normal);
        if (i < OUTER_TRIANGLES) {
            work->normal.vx = -work->normal.vx;
            work->normal.vy = -work->normal.vy;
            work->normal.vz = -work->normal.vz;
        }
        shield_pieces[piece].x = work->normal.vx * distance >> 12;
        shield_pieces[piece].y = work->normal.vy * distance >> 12;
        shield_pieces[piece].z = work->normal.vz * distance >> 12;
        shield_pieces[piece].stepX = work->normal.vx * step >> 12;
        shield_pieces[piece].stepY = work->normal.vy * step >> 12;
        shield_pieces[piece].stepZ = work->normal.vz * step >> 12;
        piece++;
        face++;
    }
    work->piece = piece;
    return face;
}

/*
 * @routine m_seald 801B0330 PrepareShieldPieces
 * WHAT IT DOES: Gets the triangles of the shell ready.
 * HOW: The list of the triangles stands behind the model's points. The stack lies in the fast RAM while it is read.
 * Entry: the working memory with the model. Exit: nothing.
 */
void PrepareShieldPieces(ShellWork *work)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->piece = 0;
    SetFastStack(FAST_STACK_TOP);
    list = PrepareShieldTriangles(work, points, list);
    ResetStack();
}

/*
 * @routine m_seald 801B0388 DrawShieldTriangles
 * WHAT IT DOES: Draws the triangles of the shell and moves each nearer to its place.
 * HOW: Every triangle is drawn, also one that shows its back. All get brighter for 8 frames. They stand still while the battle is halted.
 * Entry: the working memory, the points, the list of triangles, the frame. Exit: where the list ends; packet pointer and number of triangles in
 *        the working memory move on.
 */
void *DrawShieldTriangles(ShellWork *work, u8 *points, s32 *list, s32 frame)
{
    s32 count;
    s32 piece;
    s32 i;
    s32 y;
    s32 z;
    ShellPacket *packet;
    s32 x;
    ShellFace *face;
    s32 shift;
    u32 colour;

    count = *list & 0xFFFF;
    piece = work->piece;
    shift = 14 - work->depthShift;
    if (frame < 8) {
        colour = frame * 0xF0F0F;
        colour |= 0x26000000;
    } else {
        colour = 0x26808080;
    }
    face = (ShellFace *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, piece++, face++) {
        work->corner0 = *CORNER(face->corners[0]);
        work->corner1 = *CORNER(face->corners[1]);
        work->corner2 = *CORNER(face->corners[2]);
        x = shield_pieces[piece].x;
        y = shield_pieces[piece].y;
        z = shield_pieces[piece].z;
        if (!battle_paused) {
            shield_pieces[piece].x -= shield_pieces[piece].stepX;
            shield_pieces[piece].y -= shield_pieces[piece].stepY;
            shield_pieces[piece].z -= shield_pieces[piece].stepZ;
        }
        work->corner0.vx += x;
        work->corner0.vy += y;
        work->corner0.vz += z;
        work->corner1.vx += x;
        work->corner1.vy += y;
        work->corner1.vz += z;
        work->corner2.vx += x;
        work->corner2.vy += y;
        work->corner2.vz += z;
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        setPolyFT3(packet);
        packet->colour = colour;
        packet->uv1 = face->uv1 | work->textureBits;
        packet->uv0 = face->uv0;
        gte_nclip();
        packet->uv2 = face->uv2;
        gte_stopz(&work->facing);
        gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
        gte_avsz3();
        gte_stotz(&work->depth);
        addPrim(&work->order[work->depth >> shift], packet);
        packet++;
    }
    work->piece = piece;
    work->packet = packet;
    return face;
}

/*
 * @routine m_seald 801B0728 DrawShieldPieces
 * WHAT IT DOES: Draws the shell while it closes.
 * HOW: The word in front of the list has the number of triangles and the texture page. The stack lies in the fast RAM meanwhile.
 * Entry: the working memory with model, order, depth shift and packet pointer; the frame. Exit: the new packet pointer.
 */
void *DrawShieldPieces(ShellWork *work, s32 frame)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->textureBits = *list & 0xFFFF0000;
    work->piece = 0;
    SetFastStack(FAST_STACK_TOP);
    list = DrawShieldTriangles(work, points, list, frame);
    ResetStack();
    return work->packet;
}

/*
 * @routine m_seald 801B07A0 DrawShieldBurst
 * WHAT IT DOES: Draws the shell that bursts off the target.
 * HOW: It turns about all three axes, each with a speed of its own. From frame 12 on it fades to black; it ends after 25 frames.
 * Entry: nothing; the running task holds the place, the three angles in stepX, stepZ and valueC, their speeds in stepY, valueB and stepC, and the
 *        size in valueD. Exit: the packet pointer moves on.
 */
void DrawShieldBurst(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *task;
    ModelDrawRequest *request;

    task = RUNNING_TASK;
    turn.vx = task->stepX;
    turn.vy = task->stepZ;
    turn.vz = task->valueC;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = shield_burst_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 12) {
        request->fade = (task->frame - 12) * 341;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(request, shield_packet_pointer);
    if (task->frame >= 24) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        task->frame++;
    }
}

/*
 * @routine m_seald 801B0974 DrawShieldShell
 * WHAT IT DOES: Draws the shell that closes round the target.
 * HOW: For 12 frames its triangles come together; then the whole model is drawn half clear, until the task ends after 15 frames.
 * Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
 */
void DrawShieldShell(void)
{
    SVECTOR turn;
    SVECTOR unused;             /* never used; the original keeps room for it */
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *task;
    ShellWork *work;
    ModelDrawRequest *request;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (task->frame >= CLOSING_FRAMES) {
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = shield_shell_model;
        request->flags = DRAW_HALF_CLEAR;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 32;
        request->palette = 0;
        DRAW_MODEL(request, shield_packet_pointer);
    } else {
        work = (ShellWork *)FAST_RAM;
        work->model = shield_shell_model;
        work->order = battle_frame->depths;
        work->depthShift = 12;
        work->packet = shield_packet_pointer;
        shield_packet_pointer = DrawShieldPieces(work, task->frame);
    }
    if (task->frame >= 14) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_seald 801B0B3C RunShield
 * WHAT IT DOES: Runs the spell frame by frame.
 * HOW: The shell starts in frame 1. The screen goes white in frame 14 and comes back from 16 on; between them, in 15, the second shell bursts off
 *      with random speeds. Frame 32 lets the target react, frame 44 ends it.
 * Entry: nothing; the running task holds the target's middle and the sizes of the two shells in valueD and stepD. Exit: nothing.
 */
void RunShield(void)
{
    ShownEffectTask *task;
    ShownEffectTask *shell;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == FRAME_SHELL) {
            shell = START_TASK(DrawShieldShell);
            shell->place = task->place;
            shell->valueD = task->valueD;
        }
        if (task->frame == FRAME_WHITE) {
            FadeScreenToWhite(1);
        }
        if (task->frame == FRAME_BACK) {
            FadeScreenFromWhite(3);
        }
        if (task->frame == FRAME_BURST) {
            shell = START_TASK(DrawShieldBurst);
            shell->place = task->place;
            shell->stepX = 0;
            shell->stepY = rand() % 16 + 42;
            shell->stepZ = 16;
            shell->valueB = rand() % 8 + 8;
            shell->valueC = 4;
            shell->stepC = rand() % 24 + 32;
            shell->valueD = task->stepD;
        }
        if (task->frame == FRAME_HIT) {
            ShowTargetHit(shield_target);
        }
        if (task->frame >= FRAME_END) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_seald 801B0D4C SetUpShield
 * WHAT IT DOES: Sets the spell up.
 * HOW: Ends the task it runs in and starts the timetable at the target's middle. The shells get sizes that fit the target's body, up to a radius of
 *      1900. The triangles of the shell are moved apart.
 * Entry: nothing; the target is in a global. Exit: nothing.
 */
void SetUpShield(void)
{
    ShownEffectTask *task;
    ShellWork *work;
    s32 radius;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(RunShield);
    GetActorBonePosition(shield_target, battleModels[shield_target].centerPart, &task->place);
    radius = battleModels[shield_target].bodyRadius + 288;
    if (radius > LARGEST_BODY) {
        radius = LARGEST_BODY;
    }
    task->valueD = (radius << 12) / SHELL_MODEL_RADIUS;
    radius += 576;
    task->stepD = (radius << 12) / BURST_MODEL_RADIUS;
    work = (ShellWork *)FAST_RAM;
    work->model = shield_shell_model;
    PrepareShieldPieces(work);
}

/*
 * @routine m_seald 801B0E98 StartShieldTasks
 * WHAT IT DOES: Starts Shield.
 * HOW: Starts the task for the drawing memory, sends the textures, takes the first of the targets, starts the scene and plays the sound.
 * Entry: the targets as bits. Exit: the target in a global.
 */
void StartShieldTasks(s32 targets)
{
    s32 count;
    s32 i;

    shield_packet_task = &effect_tasks[StartEffectTask(ShieldPacketBufferTask)];
    EffectTexturesLoad(shield_textures, 0, 0, 0);
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets >> i & 1) {
            count++;
            if (count == 1) {
                shield_target = i;
            }
        }
    }
    StartEffectTask(SetUpShield);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 365);
}

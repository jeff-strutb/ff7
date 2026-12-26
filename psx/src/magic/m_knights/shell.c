/* The end of the summon: a shell round all of it closes, bursts, and its pieces fly off. */
#include "knights.h"

#define PIECES 273
#define ROWS 25
#define ROW_HEIGHT 984
#define DRAW_WITH_OWN_FLAGS 0x90

/* One piece of the shell, which is one face of its model. */
typedef struct {
    s16 row;                    /* 00: which row from the top or bottom it is in */
    s16 height;                 /* 02: 0x1000 is the piece as it is */
    s16 shrink;                 /* 04: how much height it loses in a frame */
    s16 unk06;                  /* 06 */
    SVECTOR middle;             /* 08 */
    SVECTOR step;               /* 10 */
    SVECTOR turn;               /* 18 */
    SVECTOR turnStep;           /* 20 */
} ShellPiece;

typedef struct {
    ShellPiece pieces[PIECES];  /* 0000 */
    MATRIX matrices[PIECES];    /* 2AA8 */
    u32 colours[PIECES];        /* 4CC8 */
    u32 depths[2][0x1000];      /* 510C: order tables of the shell's own, one for each picture */
} Shell;

/* The shell's model: the size of its points in bytes, the points, then the faces. */
typedef struct {
    s32 pointBytes;             /* 00 */
    u8 points[1];               /* 04 */
} ShellMesh;

extern ShellMesh shell_mesh;
extern Shell shell_memory;
extern ScaleWork *shell_wave_work;
extern ScaleWork *shell_scatter_work;
extern ModelDrawRequest shell_request;
extern s32 shell_side;
extern TILE shell_tiles[2];
extern EffectWork *shell_work;
extern ShellPiece *shell_pieces;
extern MATRIX *shell_matrices;
extern u32 *shell_colours;
extern u32 (*shell_depths)[0x1000];
extern struct { u16 scroll; u8 unk02[114]; } actor_texture_scrolls[];

extern void AddPrims(u32 *order, u32 *first, u32 *last);
extern void ClearOTagR(u32 *order, s32 count);
extern void OuterProduct0(VECTOR *a, VECTOR *b, VECTOR *result);

/*
 * @routine m_knights 801BC99C DrawKnightsActor
 * WHAT IT DOES: Draws an actor into an order table of the summon's own.
 * HOW: Draws the model at each bone with the matrix the battle left there. An actor that is not present is left out.
 * Entry: the actor, the order table, the shift, the place for the packets. Exit: the place behind the last packet.
 */
void *DrawKnightsActor(s32 number, u32 *order, s32 shift, void *packet)
{
    ShownActor *actor;
    ModelDrawRequest request;
    s32 i;

    actor = &SHOWN_ACTORS[number];
    if (actor->flags & ACTOR_PRESENT) {
        for (i = 0; i < actor->boneCount; i++) {
            if (actor->models[i]) {
                SetRotMatrix(&actor->bones[i].matrix);
                SetTransMatrix(&actor->bones[i].matrix);
                request.model = actor->models[i];
                request.flags = actor->modelFlags[i] | DRAW_WITH_OWN_FLAGS;
                request.textureScroll = actor_texture_scrolls[number].scroll;
                request.fade = 0;
                request.texturePage = 32;
                request.palette = actor->palette;
                packet = DrawEffectModel(&request, order, shift, packet);
            }
        }
    }
    return packet;
}

/*
 * @routine m_knights 801BCB04 BuildKnightsShell
 * WHAT IT DOES: Takes the shell's model apart into pieces.
 * HOW: Each face becomes a piece with its middle, the row it is in, a step along the way it faces at a random speed, and a random turn. Before a
 *      face's direction is brought to length one it is halved until each part is within 0x4000.
 * Entry: nothing. Exit: the pieces; their colours are full white.
 */
void BuildKnightsShell(void)
{
    VECTOR edge0;
    VECTOR edge1;
    VECTOR normal;
    u8 *points;
    TexturedTriangle *face;
    ShellPiece *piece;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 speed;
    s32 i;

    shell_pieces = shell_memory.pieces;
    shell_matrices = shell_memory.matrices;
    shell_colours = shell_memory.colours;
    shell_depths = shell_memory.depths;
    points = shell_mesh.points;
    face = (TexturedTriangle *)(points + shell_mesh.pointBytes);
    count = *(s16 *)face;
    face = (TexturedTriangle *)((u8 *)face + 4);
    piece = shell_memory.pieces;
    for (i = 0; i < count; i++) {
        corner0 = (SVECTOR *)(points + face->points[0]);
        corner1 = (SVECTOR *)(points + face->points[1]);
        corner2 = (SVECTOR *)(points + face->points[2]);
        piece->middle.vx = (corner0->vx + corner1->vx + corner2->vx) / 3;
        piece->middle.vy = (corner0->vy + corner1->vy + corner2->vy) / 3;
        piece->middle.vz = (corner0->vz + corner1->vz + corner2->vz) / 3;
        edge0.vx = corner0->vx - corner1->vx;
        edge0.vy = corner0->vy - corner1->vy;
        edge0.vz = corner0->vz - corner1->vz;
        edge1.vx = corner1->vx - corner2->vx;
        edge1.vy = corner1->vy - corner2->vy;
        edge1.vz = corner1->vz - corner2->vz;
        OuterProduct0(&edge0, &edge1, &normal);
        while (normal.vx < -0x4000 || normal.vx > 0x4000 || normal.vy < -0x4000 || normal.vy > 0x4000 || normal.vz < -0x4000 || normal.vz > 0x4000) {
            normal.vx >>= 1;
            normal.vy >>= 1;
            normal.vz >>= 1;
        }
        VectorNormal(&normal, &normal);
        speed = rand() % 500 + 1000;
        piece->step.vx = speed * normal.vx >> 12;
        piece->step.vy = speed * normal.vy >> 12;
        piece->step.vz = speed * normal.vz >> 12;
        piece->row = ROWS - (piece->middle.vy + 0x300C) / ROW_HEIGHT;
        piece->turn.vx = 0;
        piece->turn.vy = 0;
        piece->turn.vz = 0;
        piece->turnStep.vx = rand() % 16 - 8;
        piece->turnStep.vy = rand() % 16 - 8;
        piece->turnStep.vz = rand() % 16 - 8;
        piece->height = 0x1000;
        piece->shrink = rand() % 20 + 4;
        piece++;
        face++;
        shell_colours[i] = 0x22FFFFFF;
    }
}

/*
 * @routine m_knights 801BCF1C ThinKnightsShell
 * WHAT IT DOES: Lets a wave of turning pieces run over the shell while it still stands.
 * HOW: The pieces in the five rows from the given one on turn on and lose some height. Then every piece gets its matrix.
 * Entry: the shell's matrix, the first of the rows. Exit: the pieces' matrices.
 */
void ThinKnightsShell(MATRIX *base, s32 row)
{
    s32 i;
    ShellPiece *piece;
    MATRIX *matrix;

    piece = shell_pieces;
    matrix = shell_matrices;
    for (i = 0; i < PIECES; i++) {
        if (!battle_paused && piece->row >= row && piece->row < row + 5) {
            piece->turn.vx += piece->turnStep.vx;
            piece->turn.vy += piece->turnStep.vy;
            piece->turn.vz += piece->turnStep.vz;
            piece->height -= piece->shrink;
        }
        RotMatrix(&piece->turn, &shell_wave_work->matrix);
        shell_wave_work->matrix.t[0] = piece->middle.vx;
        shell_wave_work->matrix.t[1] = piece->middle.vy;
        shell_wave_work->matrix.t[2] = piece->middle.vz;
        shell_wave_work->scale.vx = shell_wave_work->scale.vy = 0x1000;
        shell_wave_work->scale.vz = piece->height;
        ScaleMatrix(&shell_wave_work->matrix, &shell_wave_work->scale);
        CompMatrix(base, &shell_wave_work->matrix, matrix);
        piece++;
        matrix++;
    }
}

/*
 * @routine m_knights 801BD080 ScatterKnightsShell
 * WHAT IT DOES: Lets the pieces of the shell fly off, row after row.
 * HOW: A row starts one frame after the one before. A piece's step shrinks to 15 sixteenths in each frame and gets 10 more upwards, and its
 *      colour falls from white to black in thirty frames. Then every piece gets its matrix.
 * Entry: the shell's matrix, the frame, the size of the pieces. Exit: the pieces' matrices and colours.
 */
void ScatterKnightsShell(MATRIX *base, s32 frame, s32 size)
{
    s32 i;
    s32 age;
    u32 colour;
    ShellPiece *piece;
    MATRIX *matrix;

    piece = shell_pieces;
    matrix = shell_matrices;
    for (i = 0; i < PIECES; i++) {
        if (!battle_paused && ROWS - piece->row < frame) {
            piece->middle.vx += piece->step.vx;
            piece->middle.vy += piece->step.vy;
            piece->middle.vz += piece->step.vz;
            piece->step.vx = piece->step.vx * 15 >> 4;
            piece->step.vy = (piece->step.vy * 15 >> 4) - 10;
            piece->step.vz = piece->step.vz * 15 >> 4;
            piece->turn.vx += piece->turnStep.vx;
            piece->turn.vy += piece->turnStep.vy;
            piece->turn.vz += piece->turnStep.vz;
            age = frame - (ROWS - piece->row);
            if (age < 30) {
                colour = 255 - (age << 8) / 30;
                colour = colour | 0x22000000 | colour << 8 | colour << 16;
            } else {
                colour = 0x22000000;
            }
            shell_colours[i] = colour;
        }
        RotMatrix(&piece->turn, &shell_scatter_work->matrix);
        shell_scatter_work->matrix.t[0] = piece->middle.vx;
        shell_scatter_work->matrix.t[1] = piece->middle.vy;
        shell_scatter_work->matrix.t[2] = piece->middle.vz;
        shell_scatter_work->scale.vx = piece->height * size >> 12;
        shell_scatter_work->scale.vz = shell_scatter_work->scale.vy = size;
        ScaleMatrix(&shell_scatter_work->matrix, &shell_scatter_work->scale);
        CompMatrix(base, &shell_scatter_work->matrix, matrix);
        piece++;
        matrix++;
    }
}

/*
 * @routine m_knights 801BD2D0 RunKnightsShell
 * WHAT IT DOES: Runs the shell at the end of the summon.
 * HOW: The summon draws everything in an order table of its own: the actors that stand in the summon, the shell's pieces, and a grey picture-wide
 *      tile. For thirty frames the wave runs over the shell; for 45 its pieces fly off while the tile goes from grey to black. The whole table is
 *      then put into the battle's.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunKnightsShell(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!task->frame) {
        BuildKnightsShell();
    }
    ClearOTagR(shell_depths[shell_side], 0x1000);
    for (i = 0; i < TARGET_COUNT; i++) {
        if ((knights_moved_targets >> i & 1) && (SHOWN_ACTOR_FLAGS(i) & ACTOR_PRESENT) && !(knights_actor_flags[i] & 0x46)) {
            battle_packet_pointer = DrawKnightsActor(i, shell_depths[shell_side], 12, battle_packet_pointer);
        }
    }
    shell_work->turn.vx = 0;
    shell_work->turn.vy = 0x400;
    shell_work->turn.vz = 0;
    RotMatrixYXZ(&shell_work->turn, &shell_work->matrix);
    shell_work->matrix.t[0] = shell_work->matrix.t[2] = 0;
    shell_work->matrix.t[1] = -2000;
    CompMatrix(&knights_view, &shell_work->matrix, &shell_work->matrix);
    frame = task->frame;
    if (frame < 30) {
        ThinKnightsShell(&shell_work->matrix, frame);
        setColour0(&shell_tiles[shell_side], 0x62808080);
    } else {
        frame -= 30;
        if (frame < 45) {
            if (!frame) {
                for (i = 0; i < PIECES; i++) {
                    shell_pieces[i].turnStep.vx = rand() % 0x200 - 0x100;
                    shell_pieces[i].turnStep.vy = rand() % 0x200 - 0x100;
                    shell_pieces[i].turnStep.vz = rand() % 0x200 - 0x100;
                }
            }
            part = (frame << 12) / 45;
            ScatterKnightsShell(&shell_work->matrix, frame, 0x1000);
            shell_tiles[shell_side].r0 = shell_tiles[shell_side].g0 = shell_tiles[shell_side].b0 = (0x1000 - part) * 0x80 >> 12;
            if (frame == 44) {
                task->state = -1;
            }
        }
    }
    ChangeTexturePage(&shell_depths[shell_side][0xFFE], 0x20);
    battle_packet_pointer = DrawKnightsShellPieces(&shell_request, &shell_depths[shell_side][0xFFE], 0, battle_packet_pointer, shell_matrices, shell_colours);
    ChangeTexturePage(&shell_depths[shell_side][0xFFE], 0x40);
    AddPrim(&shell_depths[shell_side][0xFFE], &shell_tiles[shell_side]);
    AddPrims(&battle_frame->depths[1], &shell_depths[shell_side][0xFFF], shell_depths[shell_side]);
    shell_side ^= 1;
    if (!battle_paused) {
        task->frame++;
    }
}

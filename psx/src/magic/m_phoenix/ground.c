/* The ground that Phoenix breaks out of: a round mesh with a picture of the stage's ground on it, that moves in rings like water. */
#include "phoenix.h"

#define GROUND_RINGS 32
#define GROUND_SIDES 16
#define PICTURE_MIDDLE 96               /* the picture's middle in its texture page */

typedef struct { u32 tag, colour; s16 x, y, w, h; } PsxRectangle;

/* One face of the ground, with a drawing command for each of the two pictures of the battle. */
typedef struct {
    SVECTOR *corners[4];        /* 00 */
    POLY_FT4 packets[2];        /* 10 */
} GroundFace;

/* What one picture of the battle is drawn with, as the table of the two has it. */
typedef struct {
    DRAWENV draw;               /* 0000 */
    u8 unk005C[0x4098];         /* 005C */
} BattleFrameSettings;

/* The order list for what lies under the ground. */
#define UNDER_GROUND ((u32 *)&battle_frame->layers[8])

extern s32 battle_frame_side;
extern BattleFrameSettings battle_frames[2];
extern s32 *stage_ground_model;
extern ModelDrawRequest phoenix_ground_picture_request;
extern MATRIX phoenix_ground_view;
extern MATRIX phoenix_turned_ground_view;
extern PsxRectangle phoenix_ground_picture_clear;
extern s32 phoenix_ground_side;
extern DR_ENV phoenix_ground_picture_restore;
extern u32 phoenix_ground_picture_clip[3];
extern u32 phoenix_ground_picture_offset[3];
extern u16 phoenix_ground_picture_corner[2];
extern SVECTOR phoenix_ground_points[GROUND_RINGS + 1][GROUND_SIDES];
extern GroundFace phoenix_ground_faces[GROUND_RINGS][GROUND_SIDES];

extern void AddPrims(u32 *order, void *first, void *last);
extern void CatPrim(void *first, void *second);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);

/*
 * @routine m_phoenix 801B3384 TakePhoenixGroundPicture
 * WHAT IT DOES: Draws the stage's ground, seen from straight above, into a piece of the texture memory.
 * HOW: There is a matrix for each of the two sides the summon can face. The commands go in front of an order list, so they run in the
 *      opposite order: the area and its corner are set, a rectangle clears it, the ground is drawn with the middle of the area as its
 *      centre, and the normal drawing settings come back.
 * Entry: the point that is looked from, the area. Exit: the packet pointer moves on.
 */
void TakePhoenixGroundPicture(SVECTOR *eye, RECT *area)
{
    MATRIX *matrix;
    s32 x;
    s32 y;

    if (!phoenix_scene_turn.vy) {
        phoenix_ground_view.t[0] = -eye->vx - phoenix_scene_matrix.t[0];
        phoenix_ground_view.t[1] = -eye->vz - phoenix_scene_matrix.t[2];
        phoenix_ground_view.t[2] = eye->vy;
        matrix = &phoenix_ground_view;
    } else {
        phoenix_turned_ground_view.t[0] = eye->vx - phoenix_scene_matrix.t[0];
        phoenix_turned_ground_view.t[1] = eye->vz - phoenix_scene_matrix.t[2];
        phoenix_turned_ground_view.t[2] = eye->vy;
        matrix = &phoenix_turned_ground_view;
    }
    SetDrawEnv(&phoenix_ground_picture_restore, &battle_frames[battle_frame_side ^ 1].draw);
    AddPrim(&battle_frame->behind, &phoenix_ground_picture_restore);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    phoenix_ground_picture_request.model = stage_ground_model;
    battle_packet_pointer = DrawPhoenixTexturedMesh(&phoenix_ground_picture_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(x, y);
    phoenix_ground_picture_clear.w = area->w;
    phoenix_ground_picture_clear.h = area->h;
    AddPrim(&battle_frame->behind, &phoenix_ground_picture_clear);
    SetDrawArea(phoenix_ground_picture_clip, area);
    AddPrim(&battle_frame->behind, phoenix_ground_picture_clip);
    phoenix_ground_picture_corner[0] = area->x;
    phoenix_ground_picture_corner[1] = area->y;
    SetDrawOffset(phoenix_ground_picture_offset, phoenix_ground_picture_corner);
    AddPrim(&battle_frame->behind, phoenix_ground_picture_offset);
}

/*
 * @routine m_phoenix 801B35F8 BuildPhoenixGround
 * WHAT IT DOES: Builds the round mesh of the ground.
 * HOW: 32 rings of 16 faces. A face knows its four points and has a drawing command for each picture of the battle. The picture of the
 *      ground lies on it with three of its points to a ring, the last ring one less. Each command is linked to the one of the face before it,
 *      so that all of them go into the order list at once. The points lie 72 apart from ring to ring, the outermost a little nearer.
 * Entry: nothing. Exit: nothing.
 */
void BuildPhoenixGround(void)
{
    GroundFace *face;
    s32 radius;
    s32 outer;
    s32 angle;
    s32 nextAngle;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < GROUND_RINGS; i++) {
        radius = i * 3;
        outer = radius + 3 < 96 ? radius + 3 : 95;
        for (j = 0; j < GROUND_SIDES; j++) {
            face = &phoenix_ground_faces[i][j];
            face->corners[0] = &phoenix_ground_points[i][j];
            face->corners[1] = &phoenix_ground_points[i][(j + 1) % GROUND_SIDES];
            face->corners[2] = &phoenix_ground_points[i + 1][j];
            face->corners[3] = &phoenix_ground_points[i + 1][(j + 1) % GROUND_SIDES];
            angle = j * 0x1000 / GROUND_SIDES;
            nextAngle = (j + 1) * 0x1000 / GROUND_SIDES;
            for (k = 0; k < 2; k++) {
                face->packets[k].tag = 0x09000000;
                setColour0(&face->packets[k], 0x2C808080);
                face->packets[k].u0 = (radius * rsin(angle) >> 12) + PICTURE_MIDDLE;
                face->packets[k].v0 = (radius * rcos(angle) >> 12) + PICTURE_MIDDLE;
                face->packets[k].u1 = (radius * rsin(nextAngle) >> 12) + PICTURE_MIDDLE;
                face->packets[k].v1 = (radius * rcos(nextAngle) >> 12) + PICTURE_MIDDLE;
                face->packets[k].u2 = (outer * rsin(angle) >> 12) + PICTURE_MIDDLE;
                face->packets[k].v2 = (outer * rcos(angle) >> 12) + PICTURE_MIDDLE;
                face->packets[k].u3 = (outer * rsin(nextAngle) >> 12) + PICTURE_MIDDLE;
                face->packets[k].v3 = (outer * rcos(nextAngle) >> 12) + PICTURE_MIDDLE;
                face->packets[k].tpage = 0x14C;
                if (i || j) {
                    CatPrim(&face[-1].packets[k], &face->packets[k]);
                }
            }
        }
    }
    for (i = 0; i < GROUND_RINGS + 1; i++) {
        radius = i < GROUND_RINGS ? i * 3 * 24 : 95 * 24;
        for (j = 0; j < GROUND_SIDES; j++) {
            angle = j * 0x1000 / GROUND_SIDES;
            phoenix_ground_points[i][j].vx = radius * rsin(angle) >> 12;
            phoenix_ground_points[i][j].vy = 0;
            phoenix_ground_points[i][j].vz = -radius * rcos(angle) >> 12;
        }
    }
}

/*
 * @routine m_phoenix 801B3960 SetPhoenixRipples
 * WHAT IT DOES: Lifts rings of the ground so that waves go outwards.
 * HOW: Every eighth ring behind the first wave is lifted, as far back as the waves reach. All others lie flat.
 * Entry: the ring the first wave is at, how many rings the waves reach back, the height. Exit: nothing.
 */
void SetPhoenixRipples(s32 front, s32 reach, s32 height)
{
    s32 ringHeight;
    s32 i;
    s32 j;

    for (i = 0; i < GROUND_RINGS + 1; i++) {
        if (front >= i && front - i < reach && (front - i) % 8 == 0) {
            ringHeight = height;
        } else {
            ringHeight = 0;
        }
        for (j = 0; j < GROUND_SIDES; j++) {
            phoenix_ground_points[i][j].vy = ringHeight;
        }
    }
}

/*
 * @routine m_phoenix 801B39D0 RunPhoenixGround
 * WHAT IT DOES: Draws the ground with the picture on it: flat for 20 frames, then with waves for 24.
 * HOW: The waves run two rings in each frame and get lower. After them comes one frame without the ground, and then the program's own textures go
 *      back to the place of the picture. All faces go into the order list in one piece, so only their points are worked out.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunPhoenixGround(void)
{
    MovingEffectTask *task;
    GroundFace *face;
    s32 cue;
    s32 flag;
    s32 frame;
    s32 i;
    s32 j;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame >= 20) {
        frame -= 20;
        if (frame < 24) {
            SetPhoenixRipples(frame * 2, 20, -(frame * -150 / 24 + 150));
        } else if (frame == 24) {
            task->frame++;
            return;
        } else {
            EffectTexturesLoad(phoenix_textures, 0, 0, 0);
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(&phoenix_view_matrix);
    SetTransMatrix(&phoenix_view_matrix);
    for (i = 0; i < GROUND_RINGS; i++) {
        for (j = 0; j < GROUND_SIDES; j++) {
            face = &phoenix_ground_faces[i][j];
            RotAverage4(face->corners[0], face->corners[1], face->corners[2], face->corners[3],
                        (u32 *)&face->packets[phoenix_ground_side].x0, (u32 *)&face->packets[phoenix_ground_side].x1,
                        (u32 *)&face->packets[phoenix_ground_side].x2, (u32 *)&face->packets[phoenix_ground_side].x3, &cue, &flag);
        }
    }
    AddPrims(UNDER_GROUND, &phoenix_ground_faces[0][0].packets[phoenix_ground_side],
             &phoenix_ground_faces[GROUND_RINGS - 1][GROUND_SIDES - 1].packets[phoenix_ground_side]);
    phoenix_ground_side ^= 1;
    if (!battle_paused) {
        task->frame++;
    }
}

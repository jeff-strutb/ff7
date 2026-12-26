/* The summon Typhon: once the world is upside down, the ground breaks away in pieces and falls into the sky. */
#include "typhon.h"

#define SHAPES 3
#define HOLE_CORNERS 6

/* A coordinate of a place on the ground, as one in the picture of the ground: 80 dots over 20000. */
#define GROUND_DOT(x) ((u8)(((x) + 10000) / 250))

/* Working memory for the holes, in the fast RAM. */
typedef struct {
    s32 cue;                    /* 00 */
    s32 flag;                   /* 04 */
} CornerWork;

/* The same for a dot. */
typedef struct {
    s32 depth;                  /* 00 */
    s32 cue;                    /* 04 */
    s32 flag;                   /* 08 */
} DotWork;

/* A textured face, with its points and its texture coordinates as whole words. */
typedef struct {
    u32 tag, colour;            /* 00 */
    u32 point0;                 /* 08 */
    u16 uv0, palette;           /* 0C */
    u32 point1;                 /* 10 */
    u16 uv1, texturePage;       /* 14 */
    u32 point2;                 /* 18 */
    u16 uv2, unk1E;             /* 1C */
    u32 point3;                 /* 20 */
    u16 uv3, unk26;             /* 24 */
} DotPacket;

extern SpriteAnimation typhon_smoke_animation;
extern SpriteFrameRequest typhon_impact_smoke_request;
extern SpriteFrameRequest typhon_target_smoke_request;
extern ModelWork *typhon_falling_piece_work;
extern s32 typhon_hole_count;
extern CornerWork *typhon_holes_work;
extern DotWork *typhon_crumb_work;
extern SVECTOR typhon_holes[][HOLE_CORNERS];

extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);

/*
 * @routine m_tupon 801B4A6C DrawTyphonImpactSmoke
 * WHAT IT DOES: Draws the smoke where a piece of ground strikes, one picture of it in each frame.
 * HOW: The picture faces the camera, has the piece's size and is drawn 1000 nearer than its place. The piece ends
 *      itself after the last one; while the battle is paused the picture stays the same.
 * Entry: the smoke. Exit: the packet pointer moves on. The value a piece's routine gives back is not used and not set.
 */
s32 DrawTyphonImpactSmoke(TyphonPiece *piece)
{
    PlaceTyphonBillboard(&piece->place, piece->size, -1000);
    typhon_impact_smoke_request.frame = piece->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&typhon_impact_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        piece->frame++;
        if (piece->frame >= typhon_smoke_animation.frames) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_tupon 801B4B1C DrawTyphonTargetSmoke
 * WHAT IT DOES: Draws the smoke where a target strikes, one picture of it in each frame.
 * HOW: As the routine before, with the camera's view in place of the scene's, and a request of its own for the sprite.
 * Entry: the smoke. Exit: the packet pointer moves on.
 */
s32 DrawTyphonTargetSmoke(TyphonPiece *piece)
{
    PlaceScaledBillboard(&piece->place, piece->size, -1000);
    typhon_target_smoke_request.frame = piece->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&typhon_target_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        piece->frame++;
        if (piece->frame >= typhon_smoke_animation.frames) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_tupon 801B4BCC DrawTyphonFallingPiece
 * WHAT IT DOES: Draws a piece of ground that falls into the sky and moves it on.
 * HOW: It falls faster and faster and tumbles. Where it strikes there is smoke. The first time it bounces, the second time it is gone.
 * Entry: the piece. Exit: the packet pointer moves on.
 */
void DrawTyphonFallingPiece(TyphonPiece *piece)
{
    TyphonPiece *smoke;
    s32 speed;

    typhon_falling_piece_work->turn.vx = piece->turn.angle.x * 16;
    typhon_falling_piece_work->turn.vy = piece->turn.angle.y * 16;
    typhon_falling_piece_work->turn.vz = piece->turn.angle.z * 16;
    RotMatrixYXZ(&typhon_falling_piece_work->turn, &typhon_falling_piece_work->matrix);
    typhon_falling_piece_work->matrix.t[0] = piece->place.vx;
    typhon_falling_piece_work->matrix.t[1] = piece->place.vy;
    typhon_falling_piece_work->matrix.t[2] = piece->place.vz;
    typhon_falling_piece_work->scale.vx = typhon_falling_piece_work->scale.vy = typhon_falling_piece_work->scale.vz = piece->size;
    ScaleMatrix(&typhon_falling_piece_work->matrix, &typhon_falling_piece_work->scale);
    CompMatrix(&typhon_scene_view_matrix, &typhon_falling_piece_work->matrix, &typhon_falling_piece_work->matrix);
    DrawTyphonGroundPiece(&typhon_falling_piece_work->matrix, piece->state, piece->texturePlace);
    if (!battle_paused) {
        piece->place.vy += piece->step.vy;
        if (piece->place.vy <= SKY_HEIGHT) {
            smoke = TakeTyphonPiece(DrawTyphonImpactSmoke);
            if (smoke) {
                smoke->place.vx = piece->place.vx;
                smoke->place.vy = SKY_HEIGHT;
                smoke->place.vz = piece->place.vz;
                smoke->size = rand() % 0x5000 + 0x3000;
            }
            piece->frame++;
            if (piece->frame == 1) {
                piece->place.vy = SKY_HEIGHT;
                piece->step.vy = rand() % 200 + 100;
            } else {
                piece->state = -1;
            }
        } else {
            speed = piece->step.vy;
            piece->step.vy = (speed * 31 >> 5) - 50;
            piece->turn.angle.x++;
            piece->turn.angle.y += 8;
            piece->turn.angle.z += 16;
        }
    }
}

/*
 * @routine m_tupon 801B4E00 DrawTyphonHoles
 * WHAT IT DOES: Draws the black holes that the pieces leave in the ground, for 45 frames.
 * HOW: Each hole has six corners and is drawn as two black faces with four, behind everything else.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawTyphonHoles(void)
{
    POLY_F4 *packet;
    s32 i;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    packet = battle_packet_pointer;
    SetRotMatrix(&typhon_scene_view_matrix);
    SetTransMatrix(&typhon_scene_view_matrix);
    for (i = 0; i < typhon_hole_count; i++) {
        RotTransPers4(&typhon_holes[i][1], &typhon_holes[i][2], &typhon_holes[i][0], &typhon_holes[i][3],
            (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &typhon_holes_work->cue, &typhon_holes_work->flag);
        if (!(typhon_holes_work->flag & TOO_FAR_OUT)) {
            packet->tag = 0x05000000;
            setColour0(packet, 0x28000000);
            AddPrim(&battle_frame->depths[FARTHEST_DEPTH], packet);
            packet++;
        }
        RotTransPers4(&typhon_holes[i][0], &typhon_holes[i][3], &typhon_holes[i][5], &typhon_holes[i][4],
            (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &typhon_holes_work->cue, &typhon_holes_work->flag);
        if (!(typhon_holes_work->flag & TOO_FAR_OUT)) {
            packet->tag = 0x05000000;
            setColour0(packet, 0x28000000);
            AddPrim(&battle_frame->depths[FARTHEST_DEPTH], packet);
            packet++;
        }
    }
    battle_packet_pointer = packet;
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 45) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_tupon 801B5050 DrawTyphonCrumb
 * WHAT IT DOES: Draws a crumb of ground, one dot on the screen, that falls into the sky, and moves it on. No code calls it.
 * HOW: The dot is a textured face with the picture of the ground on it. The texture coordinates of its last corner are those of the second. It
 *      falls faster and faster until it strikes.
 * Entry: the crumb. Exit: the packet pointer moves on.
 */
s32 DrawTyphonCrumb(TyphonPiece *piece)
{
    u32 colour;
    DotPacket *packet;

    colour = 0x2C808080;
    packet = battle_packet_pointer;
    typhon_crumb_work->depth = RotTransPers(&piece->place, &packet->point0, &typhon_crumb_work->cue, &typhon_crumb_work->flag);
    if (!(typhon_crumb_work->flag & TOO_FAR_OUT)) {
        packet->tag = 0x09000000;
        packet->colour = colour;
        packet->point1 = packet->point0 + 1;
        packet->point2 = packet->point0 + 0x10000;
        packet->point3 = packet->point0 + 0x10001;
        packet->uv0 = piece->texturePlace;
        packet->uv1 = piece->texturePlace + 1;
        packet->uv2 = piece->texturePlace + 0x100;
        packet->uv3 = piece->texturePlace + 1;
        packet->texturePage = 302;
        AddPrim(&battle_frame->depths[typhon_crumb_work->depth >> 2], packet);
        battle_packet_pointer = packet + 1;
    }
    if (!battle_paused) {
        piece->frame++;
        piece->place.vy += piece->step.vy;
        if (piece->place.vy <= SKY_HEIGHT) {
            piece->state = -1;
        } else {
            piece->step.vy = PART_OF(piece->step.vy, 0xF00) - 50;
        }
    }
}

/*
 * @routine m_tupon 801B51E0 StartTyphonGroundPieces
 * WHAT IT DOES: Lets pieces of the ground break away for 50 frames.
 * HOW: Five in each frame, 3000 to 10000 away from the middle of the targets. Each leaves a hole with six corners that is as large as the piece
 *      and has a chance shape.
 * Entry: nothing; the running task counts the frames. Exit: the pieces, the corners of the holes, how many holes there are.
 */
void StartTyphonGroundPieces(void)
{
    TyphonPiece *piece;
    s32 corner;
    s32 i;
    s32 z;
    s32 x;
    MovingEffectTask *task;
    s32 distance;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 5; i++) {
            piece = TakeTyphonPiece((PieceRoutine)DrawTyphonFallingPiece);
            piece->state = rand() % SHAPES;
            angle = rand() & 0xFFF;
            distance = rand() % 7000 + 3000;
            x = PART_OF(distance, rsin(angle));
            z = PART_OF(distance, rcos(angle));
            piece->place.vx = x;
            piece->place.vy = 0;
            piece->place.vz = z + SCENE_DISTANCE;
            piece->step.vy = 0;
            piece->turn.all = rand() & 0xFFFFFF;
            piece->size = rand() % 0x600 + 0x100;
            piece->texturePlace = GROUND_DOT(x) | GROUND_DOT(z) << 8;
            distance = PART_OF(piece->size, 5000);
            for (corner = 0; corner < HOLE_CORNERS; corner++) {
                angle = corner * 682 + rand() % 512;
                typhon_holes[typhon_hole_count][corner].vx = PART_OF(distance, rsin(angle)) + x;
                typhon_holes[typhon_hole_count][corner].vy = 0;
                typhon_holes[typhon_hole_count][corner].vz = PART_OF(distance, rcos(angle)) + z + SCENE_DISTANCE;
            }
            typhon_hole_count++;
        }
        task->frame++;
        if (task->frame >= 50) {
            task->state = -1;
        }
    }
}

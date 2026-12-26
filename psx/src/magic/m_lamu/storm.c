/* The lightning around the summon Ramuh: how a sprite made of pieces is drawn, the bolts and sparks of the storm, and the shaking camera. */
#include "ramuh.h"

#define PIECE_CORNERS 0x1F800300        /* in the fast RAM */

/* SpritePiece.flags */
#define PIECE_FLIP_X 0x001
#define PIECE_FLIP_Y 0x002
#define PIECE_OWN_TEXTURE_SIZE 0x200

/* One piece of a frame. Width and height are on the screen in the low byte, in the texture in the high one. */
typedef struct {
    s16 flags;                  /* 00 */
    s16 unk02;                  /* 02 */
    s16 x, y;                   /* 04 */
    u8 u;                       /* 08 */
    u8 unk09;                   /* 09 */
    u8 v;                       /* 0A */
    u8 unk0B;                   /* 0B */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
    u16 width, height;          /* 10 */
} SpritePiece;

/* The head of a frame; its pieces follow. */
typedef struct {
    s16 unk00;                  /* 00 */
    s16 count;                  /* 02 */
} SpriteFrame;

/*
 * @routine m_lamu 801B1090 DrawRamuhBoltFrame
 * WHAT IT DOES: Draws one frame of an animated sprite whose pieces are measured in units of 8.
 * HOW: Steps over the frames before it. Each piece is a textured quad in the plane of the matrix that is set; it can be mirrored, and it can
 *      be larger on the screen than in the texture. A piece with a corner too far out is left out.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. The table
 *        given is not used, the battle's own is. Exit: the place behind the last packet.
 */
void *DrawRamuhBoltFrame(TintedSpriteRequest *request, u32 *order, s32 shift, void *packet)
{
    SVECTOR *corners;
    POLY_FT4 *quad;
    SpritePiece *piece;
    s32 count;
    s32 i;
    s32 depth;
    s16 width;
    s16 height;
    s32 cue;
    s32 flag;

    corners = (SVECTOR *)PIECE_CORNERS;
    quad = packet;
    piece = (SpritePiece *)((u8 *)request->animation + sizeof(SpriteAnimation));
    for (i = 0; i < request->frame; i++) {
        piece = (SpritePiece *)((u8 *)piece + (((SpriteFrame *)piece)->count * sizeof(SpritePiece) + sizeof(SpriteFrame)));
    }
    count = ((SpriteFrame *)piece)->count;
    piece = (SpritePiece *)((u8 *)piece + sizeof(SpriteFrame));
    for (i = 0; i < count; i++) {
        width = piece->width & 0xFF;
        height = piece->height & 0xFF;
        corners[0].vx = corners[2].vx = piece->x << 3;
        corners[1].vx = corners[3].vx = (width + piece->x) << 3;
        corners[0].vy = corners[1].vy = piece->y << 3;
        corners[2].vy = corners[3].vy = (height + piece->y) << 3;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], &quad->x0, &quad->x1, &quad->x2, &quad->x3, &cue, &flag);
        if (!(flag & TOO_FAR_OUT)) {
            quad->tag = 0x09000000;
            setColour0(quad, *(u32 *)&request->colour);
            quad->clut = piece->palette;
            quad->tpage = piece->texturePage;
            flag = piece->flags;
            if (flag & PIECE_OWN_TEXTURE_SIZE) {
                width = piece->width >> 8;
                height = piece->height >> 8;
            }
            if (flag & PIECE_FLIP_X) {
                quad->u0 = quad->u2 = piece->u + width - 1;
                quad->u1 = quad->u3 = piece->u;
            } else {
                quad->u0 = quad->u2 = piece->u;
                quad->u1 = quad->u3 = piece->u + width;
            }
            if (flag & PIECE_FLIP_Y) {
                quad->v0 = quad->v1 = piece->v + height - 1;
                quad->v2 = quad->v3 = piece->v;
            } else {
                quad->v0 = quad->v1 = piece->v;
                quad->v2 = quad->v3 = piece->v + height;
            }
            addPrim(&battle_frame->depths[depth >> (14 - shift)], quad);
            quad++;
        }
        piece++;
    }
    return quad;
}

/*
 * @routine m_lamu 801B13A0 DrawRamuhBurstFrame
 * WHAT IT DOES: Draws one frame of an animated sprite whose pieces are measured in units of 32.
 * HOW: Steps over the frames before it. Each piece is a textured quad in the plane of the matrix that is set; it can be mirrored, and it can
 *      be larger on the screen than in the texture. A piece with a corner too far out is left out.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. The table
 *        given is not used, the battle's own is. Exit: the place behind the last packet.
 */
void *DrawRamuhBurstFrame(TintedSpriteRequest *request, u32 *order, s32 shift, void *packet)
{
    SVECTOR *corners;
    POLY_FT4 *quad;
    SpritePiece *piece;
    s32 count;
    s32 i;
    s32 depth;
    s16 width;
    s16 height;
    s32 cue;
    s32 flag;

    corners = (SVECTOR *)PIECE_CORNERS;
    quad = packet;
    piece = (SpritePiece *)((u8 *)request->animation + sizeof(SpriteAnimation));
    for (i = 0; i < request->frame; i++) {
        piece = (SpritePiece *)((u8 *)piece + (((SpriteFrame *)piece)->count * sizeof(SpritePiece) + sizeof(SpriteFrame)));
    }
    count = ((SpriteFrame *)piece)->count;
    piece = (SpritePiece *)((u8 *)piece + sizeof(SpriteFrame));
    for (i = 0; i < count; i++) {
        width = piece->width & 0xFF;
        height = piece->height & 0xFF;
        corners[0].vx = corners[2].vx = piece->x << 5;
        corners[1].vx = corners[3].vx = (width + piece->x) << 5;
        corners[0].vy = corners[1].vy = piece->y << 5;
        corners[2].vy = corners[3].vy = (height + piece->y) << 5;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], &quad->x0, &quad->x1, &quad->x2, &quad->x3, &cue, &flag);
        if (!(flag & TOO_FAR_OUT)) {
            quad->tag = 0x09000000;
            setColour0(quad, *(u32 *)&request->colour);
            quad->clut = piece->palette;
            quad->tpage = piece->texturePage;
            flag = piece->flags;
            if (flag & PIECE_OWN_TEXTURE_SIZE) {
                width = piece->width >> 8;
                height = piece->height >> 8;
            }
            if (flag & PIECE_FLIP_X) {
                quad->u0 = quad->u2 = piece->u + width - 1;
                quad->u1 = quad->u3 = piece->u;
            } else {
                quad->u0 = quad->u2 = piece->u;
                quad->u1 = quad->u3 = piece->u + width;
            }
            if (flag & PIECE_FLIP_Y) {
                quad->v0 = quad->v1 = piece->v + height - 1;
                quad->v2 = quad->v3 = piece->v;
            } else {
                quad->v0 = quad->v1 = piece->v;
                quad->v2 = quad->v3 = piece->v + height;
            }
            addPrim(&battle_frame->depths[depth >> (14 - shift)], quad);
            quad++;
        }
        piece++;
    }
    return quad;
}

/*
 * @routine m_lamu 801B16B0 ShakeRamuhCamera
 * WHAT IT DOES: A task that shakes the camera from side to side.
 * HOW: The eye and the point it looks at move one way in one frame and the other way in the next.
 * Entry: nothing; the running task's state is how far they move, and -1 ends it. Exit: nothing.
 */
void ShakeRamuhCamera(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (task->frame & 1) {
        camera_eye.vx += task->state;
        camera_target.vx += task->state;
    } else {
        camera_eye.vx -= task->state;
        camera_target.vx -= task->state;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_lamu 801B1774 SetRamuhCameraShake
 * WHAT IT DOES: Sets how strongly the camera shakes.
 * HOW: Starts the task that shakes it when there is none yet. The task's state is the strength.
 * Entry: the strength; 0 ends the shaking. Exit: the task in ramuh_camera_shake.
 */
void SetRamuhCameraShake(s32 strength)
{
    if (strength) {
        if (!ramuh_camera_shake) {
            ramuh_camera_shake = &START_TASK(ShakeRamuhCamera)->state;
        }
        *ramuh_camera_shake = strength;
    } else if (ramuh_camera_shake) {
        *ramuh_camera_shake = -1;
    }
}

/*
 * @routine m_lamu 801B1800 DrawRamuhGroundSpark
 * WHAT IT DOES: A task that draws a spark where the lightning strikes.
 * HOW: Eight pictures side by side in the texture, one for each frame, at the height of the place ramuh_strike_place points to.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawRamuhGroundSpark(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    task->place.vy = ramuh_strike_place->vy;
    ramuh_ground_spark_request.u = task->frame * 32;
    PlaceScaledBillboard(&task->place, 0x4000, -128);
    battle_packet_pointer = DrawEffectSprite(&ramuh_ground_spark_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lamu 801B18D4 DrawRamuhStrike
 * WHAT IT DOES: A task that draws one bolt of the storm at the place ramuh_strike_place points to.
 * HOW: The bolt stands in the summon's space with the task's turn and is then turned to the camera. Four pictures follow each other backwards.
 * Entry: nothing; the running task has the turn, and in frame the number of frames it still lasts. Exit: nothing.
 */
void DrawRamuhStrike(void)
{
    ShownEffectTask *task;
    MATRIX *matrix;

    task = RUNNING_TASK;
    matrix = (MATRIX *)0x1F800000;
    RotMatrixYXZ((SVECTOR *)&task->stepX, matrix);
    matrix->t[0] = ramuh_strike_place->vx;
    matrix->t[1] = ramuh_strike_place->vy;
    matrix->t[2] = ramuh_strike_place->vz;
    CompMatrix(&ramuh_scene_matrix, matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    OrthonormalizeFromSecondColumn(matrix);
    ScaleMatrix(matrix, &ramuh_strike_scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    ramuh_strike_request.frame = 3 - (task->frame & 3);
    battle_packet_pointer = DrawRamuhBoltFrame(&ramuh_strike_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame--;
        if (!task->frame) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lamu 801B1A10 RunRamuhStorm
 * WHAT IT DOES: A task that keeps the storm going for 157 frames.
 * HOW: A bolt with a turn of its own in every frame, and a spark near the place it strikes in every fourth one.
 * Entry: nothing. Exit: the tasks it starts.
 */
void RunRamuhStorm(void)
{
    ShownEffectTask *task;
    ShownEffectTask *made;
    SVECTOR *place;
    VECTOR *wide;
    s32 flag;

    task = RUNNING_TASK;
    place = (SVECTOR *)0x1F800000;
    wide = (VECTOR *)(place + 1);
    if (!battle_paused) {
        made = START_TASK(DrawRamuhStrike);
        made->place.vx = made->place.vy = made->place.vz = 0;
        made->stepX = (rand() & 0x3FF) - 512;
        made->stepY = 0;
        made->stepZ = (rand() & 0x3FF) - 512;
        made->frame = 3;
        if (!(task->frame % 4)) {
            made = START_TASK(DrawRamuhGroundSpark);
            place->vx = ramuh_strike_place->vx + rand() % 100 - 50;
            place->vy = ramuh_strike_place->vy;
            place->vz = ramuh_strike_place->vz + rand() % 100 - 50;
            SetRotMatrix(&ramuh_scene_matrix);
            SetTransMatrix(&ramuh_scene_matrix);
            RotTrans(place, wide, &flag);
            made->place.vx = wide->vx;
            made->place.vy = wide->vy;
            made->place.vz = wide->vz;
        }
        task->frame++;
        if (task->frame >= 157) {
            task->state = -1;
        }
    }
}

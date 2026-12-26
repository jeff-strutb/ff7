/* The pit of sand: its mesh, the ground and the turning sand on it, and how high it stands at a place. */
/* @build new early */
#include "whirlsand.h"

/* What the ground or the sand is drawn with. */
typedef struct {
    u8 unk00[0x18];             /* 00 */
    s32 depth;                  /* 18 */
    s32 cue;                    /* 1C */
    s32 flag;                   /* 20 */
    MATRIX matrix;              /* 24 */
    VECTOR scale;               /* 44 */
    CVECTOR colour;             /* 54 */
} PitWork;

extern PitMesh *whirlsand_pit;
extern s32 whirlsand_ground_side;
extern PitWork *whirlsand_ground_work;
extern s32 whirlsand_sand_side;
extern PitWork *whirlsand_sand_work;
extern SVECTOR whirlsand_sand_turn_a;
extern SVECTOR whirlsand_sand_turn_b;

/*
 * @routine m_antlion 801B1FA0 BuildWhirlsandPit
 * WHAT IT DOES: Builds the mesh of the pit: 16 rings of 16 pieces.
 * HOW: Each piece keeps pointers to its four corners and the drawing commands for its ground and its sand. The places in the
 *      sand's texture are the corners themselves, 128 in the middle. The corners stand on 17 flat circles, 256 units apart.
 * Entry: nothing. Exit: the mesh is filled and the radius is 0.
 */
void BuildWhirlsandPit(void)
{
    PitPiece *piece;
    s32 ring;
    s32 side;
    s32 distance;
    s32 nextDistance;
    s32 angle;
    s32 nextAngle;
    s32 i;

    for (ring = 0; ring < RINGS; ring++) {
        distance = ring * 4;
        nextDistance = distance + 4 < 64 ? distance + 4 : 63;
        for (side = 0; side < SIDES; side++) {
            piece = whirlsand_pit->pieces[ring] + side;
            piece->corners[0] = whirlsand_pit->places[ring] + side;
            piece->corners[1] = whirlsand_pit->places[ring] + (side + 1) % SIDES;
            piece->corners[2] = whirlsand_pit->places[ring + 1] + side;
            piece->corners[3] = whirlsand_pit->places[ring + 1] + (side + 1) % SIDES;
            angle = side * 0x1000 / SIDES;
            nextAngle = (side + 1) * 0x1000 / SIDES;
            for (i = 0; i < 2; i++) {
                piece->ground[i].tag = 0xC000000;
                piece->ground[i].tpage = 302;
            }
            for (i = 0; i < 4; i++) {
                piece->sand[i].tag = 0xC000000;
                piece->sand[i].u0 = (distance * rsin(angle) >> 11) + 128;
                piece->sand[i].v0 = (distance * rcos(angle) >> 11) + 128;
                piece->sand[i].u1 = (distance * rsin(nextAngle) >> 11) + 128;
                piece->sand[i].v1 = (distance * rcos(nextAngle) >> 11) + 128;
                piece->sand[i].u2 = (nextDistance * rsin(angle) >> 11) + 128;
                piece->sand[i].v2 = (nextDistance * rcos(angle) >> 11) + 128;
                piece->sand[i].u3 = (nextDistance * rsin(nextAngle) >> 11) + 128;
                piece->sand[i].v3 = (nextDistance * rcos(nextAngle) >> 11) + 128;
                piece->sand[i].tpage = 172;
                piece->sand[i].clut = 0x3FF0;
            }
        }
    }
    for (ring = 0; ring < RINGS + 1; ring++) {
        distance = ring < RINGS ? ring * 256 : 4032;
        for (side = 0; side < SIDES; side++) {
            angle = side * 0x1000 / SIDES;
            whirlsand_pit->places[ring][side].vx = distance * rsin(angle) >> 12;
            whirlsand_pit->places[ring][side].vy = 0;
            whirlsand_pit->places[ring][side].vz = -distance * rcos(angle) >> 12;
        }
        whirlsand_pit->colours[ring] = 0x3C808080;
    }
    whirlsand_radius = 0;
}

/*
 * @routine m_antlion 801B22D4 SetWhirlsandPit
 * WHAT IT DOES: Gives the rings of the pit their heights and their light.
 * HOW: The height is largest in the middle and goes to 0 at the edge along a soft curve. The light goes the same
 *      way from one value to the other, by as much as the pit is deep.
 * Entry: the depth of the middle, up to 1000; the light of the middle and of the edge. Exit: nothing.
 */
void SetWhirlsandPit(s32 depth, s32 innerLight, s32 outerLight)
{
    s32 share;
    s32 ring;
    s32 side;
    s32 out;
    s32 light;

    share = (depth << 12) / 1000;
    for (ring = 0; ring < RINGS; ring++) {
        out = (ring << 12) / (RINGS - 1);
        out = EaseWhirlsandShare(out, -0x3FF);
        for (side = 0; side < SIDES; side++) {
            whirlsand_pit->places[ring][side].vy = depth * (0x1000 - out) >> 12;
        }
        light = innerLight + ((outerLight - innerLight) * (share * out >> 12) >> 12);
        whirlsand_pit->colours[ring] = light | 0x3C000000 | light << 8 | light << 16;
    }
}

/*
 * @routine m_antlion 801B241C DrawWhirlsandGround
 * WHAT IT DOES: Draws the pit with the picture of the stage's ground.
 * HOW: The mesh is stretched by the radius. Each piece takes its place in the picture from its own corners, times the
 *      radius, and the light of its two rings.
 * Entry: the matrix of the pit. Exit: the other set of drawing commands is next.
 */
void DrawWhirlsandGround(MATRIX *matrix)
{
    POLY_GT4 *packet;
    PitPiece *piece;
    s32 ring;
    s32 side;
    s32 distance;
    s32 nextDistance;
    s32 angle;
    s32 nextAngle;

    whirlsand_ground_work->scale.vx = whirlsand_ground_work->scale.vy = whirlsand_ground_work->scale.vz = whirlsand_radius;
    whirlsand_ground_work->matrix = *matrix;
    ScaleMatrix(&whirlsand_ground_work->matrix, &whirlsand_ground_work->scale);
    SetRotMatrix(&whirlsand_ground_work->matrix);
    SetTransMatrix(&whirlsand_ground_work->matrix);
    for (ring = 0; ring < RINGS; ring++) {
        distance = ring * 4;
        nextDistance = distance + 4 < 64 ? distance + 4 : 63;
        for (side = 0; side < SIDES; side++) {
            piece = whirlsand_pit->pieces[ring] + side;
            packet = &piece->ground[whirlsand_ground_side];
            whirlsand_ground_work->depth = RotAverage4(piece->corners[0], piece->corners[1], piece->corners[2], piece->corners[3], (u32 *)&packet->x0,
                                            (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &whirlsand_ground_work->cue, &whirlsand_ground_work->flag);
            if (!(whirlsand_ground_work->flag & TOO_FAR_OUT)) {
                angle = side * 0x1000 / SIDES;
                nextAngle = (side + 1) * 0x1000 / SIDES;
                piece->ground[whirlsand_ground_side].u0 = ((distance * rsin(angle) >> 12) * whirlsand_radius >> 12) + 64;
                piece->ground[whirlsand_ground_side].v0 = ((distance * rcos(angle) >> 11) * whirlsand_radius >> 12) + 128;
                piece->ground[whirlsand_ground_side].u1 = ((distance * rsin(nextAngle) >> 12) * whirlsand_radius >> 12) + 64;
                piece->ground[whirlsand_ground_side].v1 = ((distance * rcos(nextAngle) >> 11) * whirlsand_radius >> 12) + 128;
                piece->ground[whirlsand_ground_side].u2 = ((nextDistance * rsin(angle) >> 12) * whirlsand_radius >> 12) + 64;
                piece->ground[whirlsand_ground_side].v2 = ((nextDistance * rcos(angle) >> 11) * whirlsand_radius >> 12) + 128;
                piece->ground[whirlsand_ground_side].u3 = ((nextDistance * rsin(nextAngle) >> 12) * whirlsand_radius >> 12) + 64;
                piece->ground[whirlsand_ground_side].v3 = ((nextDistance * rcos(nextAngle) >> 11) * whirlsand_radius >> 12) + 128;
                setColour0(&piece->ground[whirlsand_ground_side], setColour1(&piece->ground[whirlsand_ground_side], whirlsand_pit->colours[ring]));
                setColour2(&piece->ground[whirlsand_ground_side], setColour3(&piece->ground[whirlsand_ground_side], whirlsand_pit->colours[ring + 1]));
                AddPrim(UNDER_DEPTHS, &piece->ground[whirlsand_ground_side]);
            }
        }
    }
    whirlsand_ground_side ^= 1;
}

/*
 * @routine m_antlion 801B290C RunWhirlsandPit
 * WHAT IT DOES: Runs the pit's mesh: opens the pit, keeps it open and closes it again.
 * HOW: The first frame makes the ground's picture and the mesh. The radius grows evenly; the depth follows it along a soft curve
 *      while the pit opens. The deeper it is, the darker is its middle.
 * Entry: nothing; the running task counts the frames. Exit: the radius and the rings are set.
 */
void RunWhirlsandPit(void)
{
    MovingEffectTask *task;
    s32 n;
    s32 share;

    task = &effect_tasks[current_effect_task];
    if (!task->frame) {
        TakeWhirlsandGround();
        BuildWhirlsandPit();
        task->frame++;
    } else {
        n = task->frame;
        if (n < OPENING) {
            share = (n << 12) / OPENING;
            whirlsand_radius = share;
            share = EaseWhirlsandShare(share, 0x3FF);
            SetWhirlsandPit(share * 1000 >> 12, (share * -80 >> 12) + 128, 128);
        } else {
            n -= OPENING;
            if (n < OPEN) {
                whirlsand_radius = FULL_RADIUS;
            } else {
                n -= OPEN;
                if (n < CLOSING) {
                    share = (CLOSING - n << 12) / CLOSING;
                    whirlsand_radius = share;
                    share = EaseWhirlsandShare(share, 0);
                    SetWhirlsandPit(share * 1000 >> 12, (share * -80 >> 12) + 128, 128);
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        if (!battle_paused) {
            task->frame++;
        }
    }
}

/*
 * @routine m_antlion 801B2A7C RunWhirlsandGround
 * WHAT IT DOES: Draws the pit's ground for 120 frames.
 * HOW: Hands over the pit's matrix.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunWhirlsandGround(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (task->frame < OPENING + OPEN + CLOSING) {
        DrawWhirlsandGround(&whirlsand_view);
    } else {
        task->state = -1;
        return;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_antlion 801B2B0C DrawWhirlsandSand
 * WHAT IT DOES: Draws one layer of sand over the pit.
 * HOW: The same mesh as the ground's, stretched by the radius, with the sand's texture and the rings' light mixed with black.
 * Entry: the matrix, how far the light goes to black (0x1000 is all). Exit: the next of four sets of drawing commands is next.
 */
void DrawWhirlsandSand(MATRIX *matrix, s32 darkness)
{
    POLY_GT4 *packet;
    PitPiece *piece;
    s32 ring;
    s32 side;

    whirlsand_sand_work->scale.vx = whirlsand_sand_work->scale.vy = whirlsand_sand_work->scale.vz = whirlsand_radius;
    whirlsand_sand_work->matrix = *matrix;
    ScaleMatrix(&whirlsand_sand_work->matrix, &whirlsand_sand_work->scale);
    SetRotMatrix(&whirlsand_sand_work->matrix);
    SetTransMatrix(&whirlsand_sand_work->matrix);
    ChangeTexturePage(UNDER_DEPTHS, 64);
    for (ring = 0; ring < RINGS; ring++) {
        for (side = 0; side < SIDES; side++) {
            piece = whirlsand_pit->pieces[ring] + side;
            packet = &piece->sand[whirlsand_sand_side];
            whirlsand_sand_work->depth = RotAverage4(piece->corners[0], piece->corners[1], piece->corners[2], piece->corners[3], (u32 *)&packet->x0,
                                            (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &whirlsand_sand_work->cue, &whirlsand_sand_work->flag);
            if (!(whirlsand_sand_work->flag & TOO_FAR_OUT)) {
                SetFarColor(0, 0, 0);
                DpqColor((CVECTOR *)&whirlsand_pit->colours[ring], darkness, &whirlsand_sand_work->colour);
                whirlsand_sand_work->colour.cd = 62;
                setColour0(&piece->sand[whirlsand_sand_side], setColour1(&piece->sand[whirlsand_sand_side], *(u32 *)&whirlsand_sand_work->colour));
                DpqColor((CVECTOR *)&whirlsand_pit->colours[ring + 1], darkness, &whirlsand_sand_work->colour);
                setColour2(&piece->sand[whirlsand_sand_side], setColour3(&piece->sand[whirlsand_sand_side], *(u32 *)&whirlsand_sand_work->colour));
                AddPrim(UNDER_DEPTHS, &piece->sand[whirlsand_sand_side]);
            }
        }
    }
    whirlsand_sand_side = whirlsand_sand_side + 1 & 3;
}

/*
 * @routine m_antlion 801B2DF8 RunWhirlsandSand
 * WHAT IT DOES: Draws the two layers of turning sand.
 * HOW: Both turn, one twice as fast as the other. They get lighter as the pit opens and darker as it closes, down to black.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunWhirlsandSand(void)
{
    SVECTOR unusedTurn;
    MATRIX matrix;
    MovingEffectTask *task;
    s32 n;
    s32 darkness;

    task = &effect_tasks[current_effect_task];
    n = task->frame;
    if (n < OPENING) {
        darkness = 0x1000 - (n << 12) / OPENING;
    } else {
        n -= OPENING;
        if (n < OPEN) {
            darkness = 0;
        } else {
            n -= OPEN;
            if (n < CLOSING) {
                darkness = (n << 12) / CLOSING;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    RotMatrix(&whirlsand_sand_turn_a, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    CompMatrix(&whirlsand_view, &matrix, &matrix);
    DrawWhirlsandSand(&matrix, ((darkness - 0x1000) * 0x800 >> 12) + 0x1000);
    whirlsand_sand_turn_a.vy += 0x100;
    RotMatrix(&whirlsand_sand_turn_b, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    CompMatrix(&whirlsand_view, &matrix, &matrix);
    DrawWhirlsandSand(&matrix, ((darkness - 0x1000) * 0x800 >> 12) + 0x1000);
    whirlsand_sand_turn_b.vy += 0x80;
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_antlion 801B2FB0 GetWhirlsandDepth
 * WHAT IT DOES: Tells how high the sand stands at a place.
 * HOW: The distance from the pit's middle, divided by the radius, gives the ring and the part of the way to the next one. The height is mixed from
 *      the two rings.
 * Entry: the place; only x and z are used. Exit: the height, 0 outside the pit or when there is none.
 */
s32 GetWhirlsandDepth(SVECTOR *place)
{
    s32 n;
    s32 z;
    s32 part;
    s32 here;
    s32 next;

    if (!whirlsand_radius) {
        return 0;
    }
    z = place->vz - whirlsand_space.t[2];
    n = SquareRoot0(place->vx * place->vx + z * z) / 64;
    n = (n << 12) / whirlsand_radius;
    if (n / 4 < RINGS) {
        here = whirlsand_pit->places[n / 4][0].vy;
        next = whirlsand_pit->places[n / 4 + 1][0].vy;
        part = (n % 4 << 12) / 4;
        return here + ((next - here) * part >> 12);
    }
    return 0;
}

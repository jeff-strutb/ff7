/* The lightning that comes down on Kjata. Each bolt is a chain of pieces that hang on one another, all in one table; the
 * pieces swing with the first one of their bolt. At the end they are cut into triangles, which become the shell. */
#include "kjata.h"

extern SpriteFrameRequest lightning_spark_request;
extern SpriteAnimation lightning_spark_animation;
extern LightningDrawWork *lightning_draw_work;
extern LightningGrowWork *lightning_grow_work;
extern u16 lightning_cut_corners[2][3];
extern ShellWork *lightning_shell_work;
extern s32 lightning_piece_count;
extern s32 lightning_trunk_count;
extern TextureCorners lightning_pictures[];
extern s32 lightning_direction;
extern s16 kjata_unused_number_a;
extern s16 kjata_unused_number_b;
extern s16 kjata_unused_number_c;
extern s16 kjata_unused_number_d;
extern s16 kjata_unused_number_e;
extern s16 kjata_unused_number_f;
extern s16 kjata_unused_number_g;
extern s16 kjata_unused_number_h;
extern LightningPiece lightning_pieces[];
extern LightningTrunk lightning_trunks[];

/*
 * @routine m_kujata 801B3DE4 RunKjataSpark
 * WHAT IT DOES: Shows one spark where a bolt strikes, picture by picture.
 * HOW: The picture faces the camera, has the size the task was given and is drawn 1000 nearer than its place. One
 *      picture is shown for each frame; while the battle is paused it stays the same.
 * Entry: nothing. Exit: the task ends after the last picture.
 */
void RunKjataSpark(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceKjataBillboard(&task->place, task->valueC, -1000);
    lightning_spark_request.frame = task->frame | 0x8000;
    battle_packet_pointer = DrawEffectSpriteFrame(&lightning_spark_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= lightning_spark_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kujata 801B3EA8 DrawKjataLightning
 * WHAT IT DOES: Draws all pieces of the lightning.
 * HOW: Works out where each piece ends and draws a quad from the end of the one it hangs on. A piece that has struck
 *      throws a spark in every third frame.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawKjataLightning(void)
{
    SVECTOR points[150];
    s32 i;
    s32 parent;
    s32 picture;
    PsxTexturedQuad *quad;
    LightningPiece *piece;
    ShownEffectTask *spark;

    quad = battle_packet_pointer;
    SetRotMatrix(&summon_view);
    SetTransMatrix(&summon_view);
    piece = lightning_pieces;
    for (i = 0; i < lightning_piece_count; i++) {
        points[i].vx = piece->x + (rsin(piece->angle0) * piece->radius >> 12) + (rsin(piece->angle1) * piece->radius >> 12);
        points[i].vy = piece->y;
        points[i].vz = piece->z + (rcos(piece->angle0) * piece->radius >> 12) + (rcos(piece->angle1) * piece->radius >> 12);
        parent = piece->parent;
        if (parent) {
            lightning_draw_work->corners[0].vx = points[parent].vx - piece->width / 2;
            lightning_draw_work->corners[1].vx = lightning_draw_work->corners[0].vx + piece->width;
            lightning_draw_work->corners[0].vy = lightning_draw_work->corners[1].vy = points[parent].vy;
            lightning_draw_work->corners[0].vz = lightning_draw_work->corners[1].vz = points[parent].vz;
            lightning_draw_work->corners[2].vx = points[i].vx - piece->width / 2;
            lightning_draw_work->corners[3].vx = lightning_draw_work->corners[2].vx + piece->width;
            lightning_draw_work->corners[2].vy = lightning_draw_work->corners[3].vy = points[i].vy;
            lightning_draw_work->corners[2].vz = lightning_draw_work->corners[3].vz = points[i].vz;
            lightning_draw_work->depth = RotAverage4(&lightning_draw_work->corners[0], &lightning_draw_work->corners[1], &lightning_draw_work->corners[2],
                &lightning_draw_work->corners[3], &quad->point0, &quad->point1, &quad->point2, &quad->point3, &lightning_draw_work->cue, &lightning_draw_work->flag);
            if (!(lightning_draw_work->flag & TOO_FAR_OUT)) {
                picture = piece->picture;
                quad->tag = 0x09000000;
                quad->colour = 0x2E808080;
                quad->uv0 = lightning_pictures[picture].uv0 | 0x78080000;
                quad->uv1 = lightning_pictures[picture].uv1 | 0x2C0000;
                quad->uv2 = lightning_pictures[picture].uv2;
                quad->uv3 = lightning_pictures[picture].uv3;
                AddPrim(&battle_frame->depths[lightning_draw_work->depth >> 2], quad);
                quad++;
            }
        }
        if (piece->sparkFrame && !battle_paused) {
            if (!((piece->sparkFrame & 0x7F) % 3)) {
                spark = START_TASK(RunKjataSpark);
                spark->place.vx = (lightning_draw_work->corners[2].vx + lightning_draw_work->corners[3].vx) / 2;
                spark->place.vy = lightning_draw_work->corners[2].vy;
                spark->place.vz = lightning_draw_work->corners[2].vz;
                spark->valueC = rand() % 0x1000 + 0x6000;
            }
            piece->sparkFrame = piece->sparkFrame + 1 | 0x80;
        }
        piece++;
    }
    battle_packet_pointer = quad;
}

/*
 * @routine m_kujata 801B42B8 SwingKjataLightning
 * WHAT IT DOES: Lets the lightning swing.
 * HOW: Goes backwards through the pieces. The first piece of a bolt gets a new swing by chance, every other one takes that
 *      of the piece it hangs on, a little wider.
 * Entry: nothing. Exit: nothing.
 */
void SwingKjataLightning(void)
{
    s32 i;
    s32 parent;
    LightningPiece *before;
    LightningPiece *piece;
    LightningTrunk *trunk;

    piece = &lightning_pieces[lightning_piece_count];
    for (i = 0; i < lightning_piece_count; i++) {
        piece--;
        parent = piece->parent;
        if (!parent) {
            trunk = &lightning_trunks[piece->trunk];
            trunk->turn0 += rand() % 512 - 256;
            trunk->turn1 += rand() % 512 - 256;
            trunk->swingTurn += rand() % 512 - 256;
            trunk->swing += rsin(trunk->swingTurn) * 256 >> 12;
            trunk->thicknessTurn += rand() % 32 - 16;
            trunk->thickness += rsin(trunk->thicknessTurn) * 256 >> 12;
            piece->picture = rand() & 0xF;
            piece->angle0 += rsin(trunk->turn0) * 256 >> 12;
            piece->angle1 += rsin(trunk->turn1) * 256 >> 12;
            piece->radius = (rsin(trunk->swing) * 250 >> 12) + 250;
            piece->width = (rsin(trunk->thickness) * 150 >> 12) + 1350;
        } else {
            before = &lightning_pieces[parent];
            piece->angle0 = before->angle0;
            piece->angle1 = before->angle1;
            piece->radius = before->radius + 100;
            piece->width = before->width;
            piece->picture = piece->picture & LIGHTNING_TIP | before->picture & 0xF;
        }
    }
}

/*
 * @routine m_kujata 801B4570 GrowKjataLightning
 * WHAT IT DOES: Lets one bolt grow, two pieces in a frame, until it has fourteen.
 * HOW: The task's state is the piece the next one hangs on. After some pieces the bolt forks: the task climbs back by a
 *      chance number of pieces and goes on from there in a new direction, so that the old end stays as a twig. The end
 *      that is reached with ten pieces strikes and throws sparks.
 * Entry: nothing. Exit: the task ends itself.
 */
void GrowKjataLightning(void)
{
    ShownEffectTask *task;
    LightningPiece *piece;
    LightningTrunk *trunk;
    s32 i;
    s32 steps;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    piece = &lightning_pieces[lightning_piece_count];
    if (!task->frame) {
        piece->parent = 0;
        piece->picture = (rand() & 0xF) + LIGHTNING_TIP;
        piece->trunk = lightning_trunk_count;
        piece->x = task->place.vx;
        piece->y = task->place.vy;
        piece->z = task->place.vz;
        piece->angle0 = piece->angle1 = 0;
        piece->radius = rand() % 500;
        piece->width = rand() % 300 + 1200;
        piece->sparkFrame = 0;
        piece++;
        trunk = &lightning_trunks[lightning_trunk_count];
        trunk->turn0 = trunk->turn1 = 0;
        trunk->swingTurn = 0;
        trunk->thicknessTurn = 0;
        task->state = lightning_piece_count++;
        lightning_trunk_count++;
    }
    for (i = 0; i < 2; i++) {
        task->place.vx += task->stepX;
        task->place.vy += task->stepY;
        task->place.vz += task->stepZ;
        task->stepX = task->stepX * 0xE00 >> 12;
        task->stepZ = task->stepZ * 0xE00 >> 12;
        piece->parent = task->state;
        piece->picture = rand() & 0xF | LIGHTNING_TIP;
        piece->x = task->place.vx;
        piece->y = task->place.vy;
        piece->z = task->place.vz;
        piece->angle0 = piece->angle1 = 0;
        piece->radius = rand() % 500;
        piece->width = rand() % 300 + 1200;
        piece->sparkFrame = 0;
        lightning_pieces[task->state].picture &= 0xF;
        task->state = lightning_piece_count++;
        task->frame++;
        if (task->frame >= 14) {
            task->state = -1;
            break;
        }
        task->stepC--;
        if (!task->stepC) {
            if (task->frame == 10) {
                piece->picture &= 0xF;
                piece->sparkFrame = 0x80;
            }
            steps = rand() % (14 - task->frame) + 1;
            for (i = 0; i < steps + 1; i++) {
                task->state = lightning_pieces[task->state].parent;
            }
            task->place.vx = lightning_pieces[task->state].x;
            task->place.vy = lightning_pieces[task->state].y;
            task->place.vz = lightning_pieces[task->state].z;
            lightning_grow_work->way.vx = task->place.vx - lightning_pieces[lightning_pieces[task->state].parent].x;
            lightning_grow_work->way.vy = task->place.vy - lightning_pieces[lightning_pieces[task->state].parent].y;
            lightning_grow_work->way.vz = task->place.vz - lightning_pieces[lightning_pieces[task->state].parent].z;
            lightning_grow_work->turn.vx = 0;
            lightning_grow_work->turn.vy = 0;
            lightning_grow_work->turn.vz = rand() % 384 + 128;
            if (lightning_grow_work->way.vx < 0) {
                lightning_grow_work->turn.vz = -lightning_grow_work->turn.vz;
            }
            RotMatrixYXZ(&lightning_grow_work->turn, &lightning_grow_work->matrix);
            ApplyMatrixSV(&lightning_grow_work->matrix, &lightning_grow_work->way, (SVECTOR *)&task->stepX);
            task->stepC = steps;
        }
        piece++;
    }
}

/*
 * @routine m_kujata 801B4B88 StartKjataLightning
 * WHAT IT DOES: Starts the bolts, two in a frame.
 * HOW: Each one comes from high above the summon and goes out in a direction a good step round from the last one. The
 *      task's state is how many are still to come.
 * Entry: nothing. Exit: the task ends itself.
 */
void StartKjataLightning(void)
{
    ShownEffectTask *task;
    ShownEffectTask *bolt;
    s32 i;
    s32 length;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    for (i = 0; i < 2; i++) {
        bolt = START_TASK(GrowKjataLightning);
        bolt->place.vx = bolt->place.vz = 0;
        bolt->place.vy = -10000;
        lightning_direction += (rand() & 0x3FF) + 512;
        length = rand() % 700 + 100;
        bolt->stepX = length * rsin(lightning_direction) >> 12;
        bolt->stepY = 1000;
        bolt->stepZ = length * rcos(lightning_direction) >> 12;
        bolt->stepC = 10;
        task->state--;
        if (!task->state) {
            task->state = -1;
            return;
        }
    }
    task->frame++;
}

/*
 * @routine m_kujata 801B4D10 CutKjataLightning
 * WHAT IT DOES: Cuts the lightning into the triangles that will fly to the shell.
 * HOW: Every piece gives two triangles. For each one it notes where the piece is, the way out it will have in the shell,
 *      which is that of the shell's triangle and a quarter of the piece's place, and its three corners in the texture.
 *      The eight numbers at the start are the corners of two flat triangles; nothing known reads them.
 * Entry: nothing. Exit: the tables of places, ways and cuts, and the pointers to them.
 */
void CutKjataLightning(void)
{
    SVECTOR unused[150];
    SVECTOR *to;
    SVECTOR *normal;
    LightningPiece *piece;
    s32 i;
    s32 j;
    s32 k;
    s32 corner;
    SVECTOR *from;
    u16 *cut;

    kjata_unused_number_a = 0;
    kjata_unused_number_b = -600;
    kjata_unused_number_c = 0;
    kjata_unused_number_d = 600;
    kjata_unused_number_e = -1000;
    kjata_unused_number_f = -500;
    kjata_unused_number_g = 0;
    kjata_unused_number_h = -500;
    lightning_piece_places = shell_ways;
    from = lightning_piece_places;
    shell_piece_ways = lightning_piece_places + SHELL_FACES;
    to = shell_piece_ways;
    normal = shell_normals;
    lightning_cuts = (TriangleCut *)(shell_piece_ways + 3 * SHELL_FACES);
    cut = (u16 *)lightning_cuts;
    piece = lightning_pieces;
    for (i = 0; i < lightning_piece_count; i++) {
        if (piece->parent) {
            for (j = 0; j < 2; j++) {
                from->vx = piece->x + (rsin(piece->angle0) * piece->radius >> 12) + (rsin(piece->angle1) * piece->radius >> 12);
                from->vy = piece->y;
                from->vz = piece->z + (rcos(piece->angle0) * piece->radius >> 12) + (rcos(piece->angle1) * piece->radius >> 12);
                to->vx = normal->vx + (from->vx * 0x400 >> 12);
                to->vy = normal->vy + (from->vy * 0x400 >> 12);
                to->vz = normal->vz + (from->vz * 0x400 >> 12);
                corner = (lightning_pieces[i].picture & 3) * 64 | (lightning_pieces[i].picture & 4) << 12;
                for (k = 0; k < 3; k++) {
                    *cut = corner + lightning_cut_corners[j][k];
                    cut++;
                }
                from++;
                to++;
                normal++;
            }
        }
        piece++;
    }
}

/*
 * @routine m_kujata 801B500C RunKjataLightning
 * WHAT IT DOES: Shows the lightning for 45 frames, then for 15 the shell its pieces fly together to.
 * HOW: The shell makes half a turn on the way. From the middle on the lightning's texture fades.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataLightning(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 part;
    s32 fade;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 45) {
        if (!battle_paused) {
            SwingKjataLightning();
        }
        DrawKjataLightning();
    } else {
        frame -= 45;
        if (frame < 15) {
            if (!frame) {
                CutKjataLightning();
            }
            done = (frame << 12) / 15;
            part = EaseKjataValue(done, 960);
            fade = done < 0x800 ? 0 : done - 0x800;
            CompMatrix(&summon_view, &shell_place, &lightning_shell_work->view);
            lightning_shell_work->turn.vx = 0;
            lightning_shell_work->turn.vy = done << 12 >> 12;
            lightning_shell_work->turn.vz = 0;
            RotMatrixYXZ(&lightning_shell_work->turn, &lightning_shell_work->own);
            lightning_shell_work->scale.vx = lightning_shell_work->scale.vy = lightning_shell_work->scale.vz = 0x1000;
            ScaleMatrix(&lightning_shell_work->own, &lightning_shell_work->scale);
            battle_packet_pointer = DrawKjataLightningShell(&shell_request, battle_frame->depths, 12, battle_packet_pointer, lightning_piece_places, shell_piece_ways, lightning_cuts, part, fade,
                &lightning_shell_work->view, &lightning_shell_work->own);
        } else {
            task->state = -1;
            return;
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

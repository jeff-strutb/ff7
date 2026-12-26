/* The round piece of the screen that is copied, bent and drawn again: 16 rings of 16 tiles. */
#include "time_damage.h"

/*
 * @routine m_timedmg 801B0020 ProjectTimeDamageCentre
 * WHAT IT DOES: Finds where the disc's middle stands on the screen.
 * HOW: Projects the point with the battle's camera and then moves it as far as needed for the whole disc to fit into the picture.
 * Entry: the point, where to put the place on the screen. Exit: that place.
 */
void ProjectTimeDamageCentre(SVECTOR *point, DVECTOR *screen)
{
    s32 cue;
    s32 flag;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTransPers(point, screen, &cue, &flag);
    if (screen->vx < time_damage_disc_radius) {
        screen->vx = time_damage_disc_radius;
    } else if (screen->vx > SCREEN_RIGHT - time_damage_disc_radius) {
        screen->vx = SCREEN_RIGHT - time_damage_disc_radius;
    }
    if (screen->vy < time_damage_disc_radius) {
        screen->vy = time_damage_disc_radius;
    } else if (screen->vy > SCREEN_BOTTOM - time_damage_disc_radius) {
        screen->vy = SCREEN_BOTTOM - time_damage_disc_radius;
    }
}

/*
 * @routine m_timedmg 801B0124 DrawTimeDamageDisc
 * WHAT IT DOES: Draws the disc.
 * HOW: Puts the tiles' corners round the middle and links all the tiles in one go. Black triangles that fill the circle go in front of them in the
 *      list, so they are drawn first, and the command that copies the piece of the picture goes in front of those. The triangles take their
 *      angles from the counter of the loop before, which stands at 16, so all of them lie in one place.
 * Entry: the middle of the disc on the screen. Exit: nothing.
 */
void DrawTimeDamageDisc(s32 centerX, s32 centerY)
{
    s32 i;
    s32 j;

    for (i = 0; i < DISC_RINGS; i++) {
        for (j = 0; j < DISC_SECTORS; j++) {
            time_damage_tiles[i][j].packets[battle_frame_side].x0 = time_damage_tiles[i][j].corners[0]->vx + centerX;
            time_damage_tiles[i][j].packets[battle_frame_side].y0 = time_damage_tiles[i][j].corners[0]->vy + centerY;
            time_damage_tiles[i][j].packets[battle_frame_side].x1 = time_damage_tiles[i][j].corners[1]->vx + centerX;
            time_damage_tiles[i][j].packets[battle_frame_side].y1 = time_damage_tiles[i][j].corners[1]->vy + centerY;
            time_damage_tiles[i][j].packets[battle_frame_side].x2 = time_damage_tiles[i][j].corners[2]->vx + centerX;
            time_damage_tiles[i][j].packets[battle_frame_side].y2 = time_damage_tiles[i][j].corners[2]->vy + centerY;
            time_damage_tiles[i][j].packets[battle_frame_side].x3 = time_damage_tiles[i][j].corners[3]->vx + centerX;
            time_damage_tiles[i][j].packets[battle_frame_side].y3 = time_damage_tiles[i][j].corners[3]->vy + centerY;
        }
    }
    for (i = 0; i < DISC_SECTORS; i++) {
        time_damage_triangles[battle_frame_side][i].x0 = centerX;
        time_damage_triangles[battle_frame_side][i].y0 = centerY;
        time_damage_triangles[battle_frame_side][i].x1 = (rsin(j << 8) * time_damage_disc_radius >> 12) + centerX;
        time_damage_triangles[battle_frame_side][i].y1 = (rcos(j << 8) * time_damage_disc_radius >> 12) + centerY;
        time_damage_triangles[battle_frame_side][i].x2 = (rsin((j + 1) << 8) * time_damage_disc_radius >> 12) + centerX;
        time_damage_triangles[battle_frame_side][i].y2 = (rcos((j + 1) << 8) * time_damage_disc_radius >> 12) + centerY;
    }
    AddPrims(OVERLAY_ORDER, &time_damage_tiles[0][0].packets[battle_frame_side], &time_damage_tiles[DISC_RINGS - 1][DISC_SECTORS - 1].packets[battle_frame_side]);
    AddPrims(OVERLAY_ORDER, &time_damage_triangles[battle_frame_side][0], &time_damage_triangles[battle_frame_side][DISC_SECTORS - 1]);
    SetPictureMove(&time_damage_picture_moves[battle_frame_side]);
    time_damage_picture_moves[battle_frame_side].fromX = centerX - time_damage_disc_radius;
    time_damage_picture_moves[battle_frame_side].fromY = centerY - time_damage_disc_radius + (battle_frame_side ^ 1) * SCREEN_LINES;
    AddPrim(OVERLAY_ORDER, &time_damage_picture_moves[battle_frame_side]);
}

/*
 * @routine m_timedmg 801B06E0 ShapeTimeDamageDisc
 * WHAT IT DOES: Bends the disc.
 * HOW: Each corner is put back on its ring, moved towards or away from the viewer by its share of the bulge, and projected. Waves then run over
 *      the disc: a sine of the distance from the middle moves the corner in or out.
 * Entry: how far the middle bulges, where the waves stand, how strong they are, 0 for none. Exit: the corners of the tiles.
 */
void ShapeTimeDamageDisc(s32 bulge, s32 phase, s32 strength)
{
    s32 middleX;
    s32 middleY;
    s32 cue;
    s32 flag;
    SVECTOR *point;
    DVECTOR *screen;
    s32 radius;
    s32 distance;
    s32 scale;
    s32 i;
    s32 j;

    point = (SVECTOR *)0x1F800000;
    screen = (DVECTOR *)(point + 1);
    time_damage_disc_matrix.t[2] = ReadGeomScreen() * 4;
    ReadGeomOffset(&middleX, &middleY);
    SetRotMatrix(&time_damage_disc_matrix);
    SetTransMatrix(&time_damage_disc_matrix);
    for (i = 0; i < DISC_RINGS; i++) {
        radius = i * time_damage_disc_radius / DISC_RINGS;
        for (j = 0; j < DISC_SECTORS; j++) {
            point->vx = radius * rsin(j << 8) >> 12;
            point->vy = radius * rcos(j << 8) >> 12;
            point->vz = bulge * time_damage_bulge_shares[i][j] >> 12;
            RotTransPers(point, screen, &cue, &flag);
            if (strength) {
                screen->vx -= middleX;
                screen->vy -= middleY;
                distance = SquareRoot0(screen->vx * screen->vx + screen->vy * screen->vy);
                scale = (rsin(distance * 100 + phase) * strength >> 12) + 0x1000;
                screen->vx = (screen->vx * scale >> 12) + middleX;
                screen->vy = (screen->vy * scale >> 12) + middleY;
            }
            time_damage_points[i][j].vx = screen->vx - middleX;
            time_damage_points[i][j].vy = screen->vy - middleY;
        }
    }
}

/*
 * @routine m_timedmg 801B095C BuildTimeDamageDisc
 * WHAT IT DOES: Builds the disc.
 * HOW: The corners stand on 17 rings of 16. A corner's share of the bulge falls with the square from the middle to the edge. Each tile keeps its
 *      four corners and takes its place in the texture from them. The commands of one picture are linked with each other here, so that they need
 *      only be put into the order as one list later. The texture is the piece of the screen that is copied in every frame.
 * Entry: nothing. Exit: the disc's tables.
 */
void BuildTimeDamageDisc(void)
{
    s32 radius;
    s32 share;
    s32 i;
    s32 j;
    s32 k;
    DiscTile *tile;

    for (i = 0; i < DISC_RINGS + 1; i++) {
        radius = i * time_damage_disc_radius / DISC_RINGS;
        share = ((time_damage_disc_radius - radius) << 12) / time_damage_disc_radius;
        share = share * share >> 12;
        for (j = 0; j < DISC_SECTORS; j++) {
            time_damage_points[i][j].vx = radius * rsin(j << 8) >> 12;
            time_damage_points[i][j].vy = radius * rcos(j << 8) >> 12;
            time_damage_bulge_shares[i][j] = share;
        }
    }
    for (i = 0; i < DISC_RINGS; i++) {
        for (j = 0; j < DISC_SECTORS; j++) {
            tile = &time_damage_tiles[i][j];
            tile->corners[0] = &time_damage_points[i][j];
            tile->corners[1] = &time_damage_points[i][(j + 1) % DISC_SECTORS];
            tile->corners[2] = &time_damage_points[i + 1][j];
            tile->corners[3] = &time_damage_points[i + 1][(j + 1) % DISC_SECTORS];
            for (k = 0; k < 2; k++) {
                SetPolyFT4(&tile->packets[k]);
                tile->packets[k].u0 = tile->corners[0]->vx + time_damage_disc_radius;
                tile->packets[k].v0 = tile->corners[0]->vy + time_damage_disc_radius;
                tile->packets[k].u1 = tile->corners[1]->vx + time_damage_disc_radius;
                tile->packets[k].v1 = tile->corners[1]->vy + time_damage_disc_radius;
                tile->packets[k].u2 = tile->corners[2]->vx + time_damage_disc_radius;
                tile->packets[k].v2 = tile->corners[2]->vy + time_damage_disc_radius;
                tile->packets[k].u3 = tile->corners[3]->vx + time_damage_disc_radius;
                tile->packets[k].v3 = tile->corners[3]->vy + time_damage_disc_radius;
                tile->packets[k].r0 = tile->packets[k].g0 = tile->packets[k].b0 = 128;
                tile->packets[k].tpage = 268;
                if (i || j) {
                    CatPrim(&tile[-1].packets[k], &tile->packets[k]);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < DISC_SECTORS; j++) {
            SetPolyF3(&time_damage_triangles[i][j]);
            time_damage_triangles[i][j].r0 = time_damage_triangles[i][j].g0 = time_damage_triangles[i][j].b0 = 0;
            if (j) {
                CatPrim(&time_damage_triangles[i][j - 1], &time_damage_triangles[i][j]);
            }
        }
        SetPictureMove(&time_damage_picture_moves[i]);
        time_damage_picture_moves[i].toX = 768;
        time_damage_picture_moves[i].toY = 0;
        time_damage_picture_moves[i].w = time_damage_picture_moves[i].h = time_damage_disc_width + 1;
    }
}

/*
 * @routine m_timedmg 801B0DD0 RunTimeDamageDisc
 * WHAT IT DOES: Runs the disc.
 * HOW: It bulges for ten frames, stays for five, and goes flat again in five while the waves grow. The waves run inwards for 15 more and die away in
 *      ten.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunTimeDamageDisc(void)
{
    ShownEffectTask *task;
    s32 time;
    s32 frame;
    s32 bulge;
    s32 phase;
    s32 strength;

    task = RUNNING_TASK;
    time = task->frame;
    frame = time;
    if (time < 10) {
        bulge = time * 1500 / 10;
        phase = 0;
        strength = 0;
    } else {
        time -= 10;
        if (time < 5) {
            bulge = 1500;
            phase = 0;
            strength = 0;
        } else {
            time -= 5;
            if (time < 5) {
                bulge = time * -1500 / 5 + 1500;
                phase = -frame * 512;
                strength = time * 512 / 5;
            } else {
                time -= 5;
                if (time < 15) {
                    bulge = 0;
                    phase = -frame * 512;
                    strength = 512;
                } else {
                    time -= 15;
                    if (time < 10) {
                        bulge = 0;
                        phase = -frame * 512;
                        strength = time * -512 / 10 + 512;
                    } else {
                        task->state = -1;
                        return;
                    }
                }
            }
        }
    }
    ShapeTimeDamageDisc(bulge, phase, strength);
    DrawTimeDamageDisc(time_damage_centre.vx, time_damage_centre.vy);
    if (!battle_paused) {
        task->frame++;
    }
}

/* The fuse of the enemy skill Level 4 Suicide on the screen: a square tube from one section to the next, and the sparks where it burns. */
#include "gte.h"
#include "suicide_fuse.h"

#define SPARKS 40

/* Half the width of the fuse. */
#define FUSE_SIZE 26

/* The codes of a flat quad and a shaded triangle that are half clear. */
#define FLAT_QUAD_HALF_CLEAR 0x2A
#define SHADED_TRIANGLE_HALF_CLEAR 0x32

/* How a half clear face is mixed with what is behind it, as SetDrawMode takes it. */
#define MIX_ADD 0x20
#define MIX_SUBTRACT 0x40

/* A corner as one word. */
#define SCREEN_POINT(x) (*(u32 *)&(x))

extern void SetDrawMode(DR_MODE *mode, s32 drawToDisplay, s32 dither, s32 texturePage, RECT *window);

extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

void DrawLevel4SuicideFusePiece(FuseWork *work, FuseSection *section, s32 colour);
void PlaceLevel4SuicideFuseSection(FuseWork *work, FuseSection *section, s32 size);

/*
 * @routine m_lv4jibak 801B096C DrawLevel4SuicideSparks
 * WHAT IT DOES: Draws the sparks where the fuse burns.
 * HOW: Forty thin triangles in every frame. Each goes from the burning section into a random direction upwards; its foot is an eighth of its length
 *      wide. The far end has a random dark colour.
 * Entry: the working memory, the fuse. Exit: the packet pointer moves on.
 */
void DrawLevel4SuicideSparks(FuseWork *work, Fuse *fuse)
{
    POLY_G3 *spark;
    s32 burnt;
    s32 length;
    s32 i;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    spark = level4_suicide_packet_pointer;
    burnt = fuse->burnt;
    for (i = 0; i < SPARKS; i++, spark++) {
        work->way.vx = rand() % 0x1000 - 0x800;
        work->way.vy = -(rand() % 0x800);
        work->way.vz = rand() % 0x1000 - 0x800;
        work->side.vx = -work->way.vy - work->way.vz;
        work->side.vy = work->way.vx - work->way.vz;
        work->side.vz = work->way.vx + work->way.vy;
        VectorNormal(&work->way, &work->way);
        VectorNormal(&work->side, &work->side);
        length = rand() % 180 + 400;
        work->corners[0] = fuse->sections[burnt].place;
        work->corners[0].vx += length * work->way.vx >> 12;
        work->corners[0].vy += length * work->way.vy >> 12;
        work->corners[0].vz += length * work->way.vz >> 12;
        length >>= 3;
        work->corners[1] = fuse->sections[burnt].place;
        work->corners[1].vx += length * work->side.vx >> 12;
        work->corners[1].vy += length * work->side.vy >> 12;
        work->corners[1].vz += length * work->side.vz >> 12;
        work->depth = RotTransPers3(&work->corners[0], &work->corners[1], &fuse->sections[burnt].place, &SCREEN_POINT(spark->x0), &SCREEN_POINT(spark->x1),
                                    &SCREEN_POINT(spark->x2), &work->cue, &work->flag);
        setColour0(spark, 0x2030A);
        setColour1(spark, work->way.vx & 0x1F1F3F);
        setColour2(spark, 0xE0E24);
        setlen(spark, 6);
        setcode(spark, SHADED_TRIANGLE_HALF_CLEAR);
        addPrim(&battle_frame->depths[work->depth >> 2], spark);
    }
    level4_suicide_packet_pointer = spark;
}

/*
 * @routine m_lv4jibak 801B0CF4 DrawLevel4SuicideFuse
 * WHAT IT DOES: Draws what is left of a fuse.
 * HOW: Begins at the burning section and goes on to the last one. The corners of each section serve for the next piece too.
 * Entry: the working memory, the fuse, its colour. Exit: the packet pointer moves on.
 */
void DrawLevel4SuicideFuse(FuseWork *work, Fuse *fuse, s32 colour)
{
    s32 section;
    s32 next;
    s32 i;

    PlaceLevel4SuicideFuseSection(work, &fuse->sections[fuse->burnt], FUSE_SIZE);
    for (section = fuse->burnt; section < fuse->last; section++) {
        next = section + 1;
        for (i = 0; i < 4; i++) {
            work->previousScreen[i] = work->screen[i];
        }
        work->previousDepth = work->depth;
        PlaceLevel4SuicideFuseSection(work, &fuse->sections[next], FUSE_SIZE);
        DrawLevel4SuicideFusePiece(work, &fuse->sections[next], colour);
    }
}

/*
 * @routine m_lv4jibak 801B0DF0 DrawLevel4SuicideFusePiece
 * WHAT IT DOES: Draws the four sides of the fuse between the last section and this one.
 * HOW: Each side is a half clear flat quad at the depth between the two sections. Commands before and after them change how half clear faces are
 *      mixed: the later one in memory is drawn first. Nothing is drawn behind the camera.
 * Entry: the working memory, the section, which is not used, the colour. Exit: the packet pointer moves on.
 */
void DrawLevel4SuicideFusePiece(FuseWork *work, FuseSection *section, s32 colour)
{
    DR_MODE *mode;
    POLY_F4 *quad;
    s32 depth;
    s32 next;
    s32 i;

    depth = (work->previousDepth + work->depth) >> 1 >> 2;
    if (depth >= 0) {
        mode = level4_suicide_packet_pointer;
        SetDrawMode(mode, 0, 1, MIX_ADD, 0);
        addPrim(&battle_frame->depths[depth], mode);
        mode++;
        quad = (POLY_F4 *)mode;
        for (i = 0; i < 4; i++, quad++) {
            next = (i + 1) & 3;
            SCREEN_POINT(quad->x0) = work->screen[i];
            SCREEN_POINT(quad->x1) = work->screen[next];
            SCREEN_POINT(quad->x2) = work->previousScreen[i];
            SCREEN_POINT(quad->x3) = work->previousScreen[next];
            setColour0(quad, colour);
            setlen(quad, 5);
            setcode(quad, FLAT_QUAD_HALF_CLEAR);
            addPrim(&battle_frame->depths[depth], quad);
        }
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 1, MIX_SUBTRACT, 0);
        addPrim(&battle_frame->depths[depth], mode);
        mode++;
        level4_suicide_packet_pointer = mode;
    }
}

/*
 * @routine m_lv4jibak 801B0FE4 PlaceLevel4SuicideFuseSection
 * WHAT IT DOES: Finds where the corners of a section of the fuse lie on the screen.
 * HOW: The section is turned around its axis and set at its place. The four corners go through the geometry processor.
 * Entry: the working memory, the section, half the fuse's width. Exit: the corners on the screen and the depth in the working memory.
 */
void PlaceLevel4SuicideFuseSection(FuseWork *work, FuseSection *section, s32 size)
{
    BuildAxisAngleMatrix(section->angle, &work->turn, &section->axis);
    work->turn.t[0] = section->place.vx;
    work->turn.t[1] = section->place.vy;
    work->turn.t[2] = section->place.vz;
    work->corners[0].vx = 0;
    work->corners[0].vy = -size;
    work->corners[0].vz = 0;
    work->corners[1].vx = size;
    work->corners[1].vy = 0;
    work->corners[1].vz = 0;
    work->corners[2].vx = 0;
    work->corners[2].vy = size;
    work->corners[2].vz = 0;
    work->corners[3].vx = -size;
    work->corners[3].vy = 0;
    work->corners[3].vz = 0;
    CompMatrix(&battle_camera_matrix, &work->turn, &work->view);
    gte_SetRotMatrix(&work->view);
    gte_SetTransMatrix(&work->view);
    gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
    gte_rtpt();
    gte_stsxy3(&work->screen[0], &work->screen[1], &work->screen[2]);
    gte_ldv0(&work->corners[3]);
    gte_rtps();
    gte_stsxy(&work->screen[3]);
    gte_avsz4();
    gte_stotz(&work->depth);
}

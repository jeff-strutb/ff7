/* A missile of the enemy skill Matra Magic on the screen: its trail, a square tube that is drawn from one section to the next, and its model. */
#include "gte.h"
#include "matra_magic.h"

/* The code of a shaded quad that is half clear. */
#define SHADED_QUAD_HALF_CLEAR 0x3A

/* A corner as one word. */
#define SCREEN_POINT(x) (*(u32 *)&(x))

#define gte_SetFarColor(r, g, b) __asm__ volatile("sll $12,%0,4;sll $13,%1,4;sll $14,%2,4;ctc2 $12,$21;ctc2 $13,$22;ctc2 $14,$23" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")

extern s32 matra_magic_missile_model[];

/*
 * @routine m_matra 801B0EE0 DrawMatraMagicTrailPiece
 * WHAT IT DOES: Draws the four sides of the tube between the last section and this one.
 * HOW: The colour of the section lies between the trail's own and a grey, by how far along the trail it is. The tip takes the colours the other way
 *      round. Every side is a half clear shaded quad at the depth between the two sections.
 * Entry: the working memory, the section's number, how many there are, 1 for the tip. Exit: the section's colour; the packet pointer moves on.
 */
void DrawMatraMagicTrailPiece(MissileTrailWork *work, s32 section, s32 sections, s32 tip)
{
    POLY_G4 *quad;
    u32 colour;
    u32 previousColour;
    s32 depth;
    s32 next;
    s32 i;                      /* how far along the trail, then a count */

    if (tip) {
        colour = work->previousColour;
        previousColour = work->sectionColour;
    } else {
        gte_SetFarColor(96, 96, 96);
        i = 0x1000 / sections * section;
        gte_ldrgb(&work->colour);
        gte_lddp(i);
        gte_dpcs();
        gte_strgb(&work->sectionColour);
        colour = work->sectionColour;
        previousColour = work->previousColour;
    }
    quad = matra_magic_packet_pointer;
    depth = (work->previousDepth + work->depth) >> 1 >> 2;
    for (i = 0; i < 4; i++, quad++) {
        next = (i + 1) & 3;
        SCREEN_POINT(quad->x0) = work->screen[i];
        SCREEN_POINT(quad->x1) = work->screen[next];
        SCREEN_POINT(quad->x2) = work->previousScreen[i];
        SCREEN_POINT(quad->x3) = work->previousScreen[next];
        setColour0(quad, colour);
        setColour1(quad, colour);
        setColour2(quad, previousColour);
        setColour3(quad, previousColour);
        setlen(quad, 8);
        setcode(quad, SHADED_QUAD_HALF_CLEAR);
        addPrim(&battle_frame->depths[depth], quad);
    }
    matra_magic_packet_pointer = quad;
}

/*
 * @routine m_matra 801B107C PlaceMatraMagicTrailSection
 * WHAT IT DOES: Finds where the corners of a section lie on the screen.
 * HOW: The section stands across the way from start to end. For the tip the last section's turn stays and the place goes on by a quarter of the
 *      piece's length. The four corners go through the geometry processor.
 * Entry: the working memory with start and end, half the section's size, 1 for the tip. Exit: the corners on the screen, the depth, turn and way.
 */
void PlaceMatraMagicTrailSection(MissileTrailWork *work, s32 size, s32 tip)
{
    s32 amount;                 /* a length or an angle */

    if (tip) {
        amount = SquareRoot0(work->lengthSquared) >> 2;
        work->turn.t[0] += amount * work->way.vx >> 12;
        work->turn.t[1] += amount * work->way.vy >> 12;
        work->turn.t[2] += amount * work->way.vz >> 12;
    } else {
        work->way.vx = work->end.vx - work->start.vx;
        work->way.vy = work->end.vy - work->start.vy;
        work->way.vz = work->end.vz - work->start.vz;
        work->lengthSquared = VectorNormal(&work->way, &work->way);
        amount = AngleBetweenVectors(&matra_magic_missile_way, &work->way, &work->axis);
        BuildAxisAngleMatrix(amount, &work->turn, &work->axis);
        work->turn.t[0] = work->end.vx;
        work->turn.t[1] = work->end.vy;
        work->turn.t[2] = work->end.vz;
    }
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

/*
 * @routine m_matra 801B12B8 DrawMatraMagicMissile
 * WHAT IT DOES: Draws the missile itself at the end of its trail.
 * HOW: It takes the turn of the last section and stands a quarter of the last piece's length in front of it. The model gets its size from a global.
 * Entry: the working memory after the last section. Exit: the packet pointer moves on.
 */
void DrawMatraMagicMissile(MissileTrailWork *work)
{
    VECTOR scale;
    ModelDrawRequest *request;
    s32 amount;

    amount = SquareRoot0(work->lengthSquared) >> 2;
    work->turn.t[0] += amount * work->way.vx >> 12;
    work->turn.t[1] += amount * work->way.vy >> 12;
    work->turn.t[2] += amount * work->way.vz >> 12;
    scale.vx = scale.vy = scale.vz = matra_magic_missile_scale;
    ScaleMatrix(&work->turn, &scale);
    CompMatrix(&battle_camera_matrix, &work->turn, &work->view);
    gte_SetRotMatrix(&work->view);
    gte_SetTransMatrix(&work->view);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = matra_magic_missile_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    DRAW_MODEL(request, matra_magic_packet_pointer);
}

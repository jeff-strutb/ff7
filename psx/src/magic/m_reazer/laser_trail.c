/* The trail of a beam of the enemy skill Laser: a square tube that is drawn from one section to the next. */
#include "gte.h"
#include "laser_skill.h"

extern void SetFarColor(s32 r, s32 g, s32 b);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

/*
 * @routine m_reazer 801B102C DrawLaserSkillTrailPiece
 * WHAT IT DOES: Draws the four sides of the tube between the last section and this one.
 * HOW: The colour of the section lies between the trail's own and a dull red, by how far along the trail it is. The tip takes the colours the other
 *      way round. Every side is a half clear shaded quad at the depth between the two sections.
 * Entry: the working memory, the section's number, how many there are, 1 for the tip. Exit: the section's colour; the packet pointer moves on.
 */
void DrawLaserSkillTrailPiece(LaserTrailWork *work, s32 section, s32 sections, s32 tip)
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
        SetFarColor(104, 40, 40);
        i = 0x1000 / sections * section;
        DpqColor((CVECTOR *)&work->colour, i, (CVECTOR *)&work->sectionColour);
        colour = work->sectionColour;
        previousColour = work->previousColour;
    }
    quad = laser_skill_packets;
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
    laser_skill_packets = quad;
}

/*
 * @routine m_reazer 801B11C0 PlaceLaserSkillTrailSection
 * WHAT IT DOES: Finds where the corners of a section lie on the screen.
 * HOW: The section stands across the way from start to end. For the tip the last section's turn stays and the place goes on by a quarter of the
 *      piece's length. The four corners go through the geometry processor.
 * Entry: the working memory with start and end, half the section's size, 1 for the tip. Exit: the corners on the screen, the depth, turn and way.
 */
void PlaceLaserSkillTrailSection(LaserTrailWork *work, s32 size, s32 tip)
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
        amount = AngleBetweenVectors(&laser_skill_forward, &work->way, &work->axis);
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
    SetRotMatrix(&work->view);
    SetTransMatrix(&work->view);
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
 * @routine m_reazer 801B13CC DrawLaserSkillTrailSquare
 * WHAT IT DOES: Draws a grey half clear square at the start of a piece of the trail, across its way. Nothing is known to reach it.
 * HOW: The corners are turned, moved to the start and put on the screen; one quad with the same grey at every corner is drawn.
 * Entry: the working memory with start and end, half the square's size. Exit: the packet pointer moves on.
 */
void DrawLaserSkillTrailSquare(LaserTrailWork *work, s32 size)
{
    POLY_G4 *quad;

    work->way.vx = work->end.vx - work->start.vx;
    work->way.vy = work->end.vy - work->start.vy;
    work->way.vz = work->end.vz - work->start.vz;
    VectorNormal(&work->way, &work->way);
    BuildAxisAngleMatrix(AngleBetweenVectors(&laser_skill_forward, &work->way, &work->axis), &work->turn, &work->axis);
    work->corners[0].vx = 0;
    work->corners[0].vy = -size;
    work->corners[0].vz = 0;
    work->corners[1].vx = size;
    work->corners[1].vy = 0;
    work->corners[1].vz = 0;
    work->corners[2].vx = -size;
    work->corners[2].vy = 0;
    work->corners[2].vz = 0;
    work->corners[3].vx = 0;
    work->corners[3].vy = size;
    work->corners[3].vz = 0;
    ApplyMatrixSV(&work->turn, &work->corners[0], &work->corners[0]);
    ApplyMatrixSV(&work->turn, &work->corners[1], &work->corners[1]);
    ApplyMatrixSV(&work->turn, &work->corners[2], &work->corners[2]);
    ApplyMatrixSV(&work->turn, &work->corners[3], &work->corners[3]);
    work->corners[0].vx += work->start.vx;
    work->corners[0].vy += work->start.vy;
    work->corners[0].vz += work->start.vz;
    work->corners[1].vx += work->start.vx;
    work->corners[1].vy += work->start.vy;
    work->corners[1].vz += work->start.vz;
    work->corners[2].vx += work->start.vx;
    work->corners[2].vy += work->start.vy;
    work->corners[2].vz += work->start.vz;
    work->corners[3].vx += work->start.vx;
    work->corners[3].vy += work->start.vy;
    work->corners[3].vz += work->start.vz;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    quad = laser_skill_packets;
    work->depth = RotAverage4(&work->corners[0], &work->corners[1], &work->corners[2], &work->corners[3], &SCREEN_POINT(quad->x0), &SCREEN_POINT(quad->x1), &SCREEN_POINT(quad->x2),
                              &SCREEN_POINT(quad->x3), &work->cue, &work->flag);
    setlen(quad, 8);
    setColour0(quad, 0x686868);
    setColour1(quad, 0x686868);
    setColour2(quad, 0x686868);
    setColour3(quad, 0x686868);
    setcode(quad, SHADED_QUAD_HALF_CLEAR);
    addPrim(&battle_frame->depths[work->depth >> 2], quad);
    quad++;
    laser_skill_packets = quad;
}

/* The course of a chocobo race on the screen: the backdrop far away, the ground and the pictures beside it. */
#include "ff7.h"
#include "gte.h"
#include "chocobo.h"
#include "chocobo_gte.h"

/* So much of the depth shares one entry of the ordering table. */
#define DEPTH_PER_ENTRY 4

/*
 * @routine chocobo 800A2984 BuildBackdropTriangles
 * WHAT IT DOES: draws the backdrop of the course.
 * HOW: shaded triangles that all go into one entry of a small table of their own. Those that show their back or that the
 *      geometry processor cannot place are left out. At most 249 fit.
 * Entry: the view is in the geometry processor. Exit: nothing.
 */
void BuildBackdropTriangles(void)
{
    s32 unusedDepths[4];
    s32 side;
    s32 flags;
    s32 i;
    s32 count;
    BackdropTriangle *triangle;
    POLY_G3 *packet;

    count = 0;
    for (i = 0; i < race_course->backdropCount; i++) {
        triangle = &race_course->backdrop[i];
        gte_ldv3c(triangle);
        gte_rtpt();
        packet = &race_frame->backdrop[count];
        *(u32 *)&packet->r0 = triangle->colour0;
        setlen(packet, 6);
        setcode(packet, 0x30);
        gte_getflg(flags);
        if (flags >= 0) {
            gte_nclip();
            *(u32 *)&packet->r1 = triangle->colour1;
            *(u32 *)&packet->r2 = triangle->colour2;
            gte_stopz(&side);
            if (side >= 0) {
                if (count >= BACKDROP_PACKETS) {
                    break;
                }
                gte_stsxy3_g3(packet);
                addPrim(&race_frame->backdropTable[1], packet);
                count++;
            }
        }
    }
}

/*
 * @routine chocobo 800A2AFC DrawCourseInView
 * WHAT IT DOES: draws the part of the course that is in view.
 * HOW: the course is a ring, so a view over its end is drawn in two parts.
 * Entry: nothing. Exit: nothing; the count of polygons begins anew.
 */
void DrawCourseInView(void)
{
    s32 count = race_course->segmentCount;
    s32 first = (view_first_segment + count) % count;
    s32 last = (view_last_segment + count) % count;

    course_packet_count = 0;
    if (first > last) {
        DrawCourseSegments(0, last);
        DrawCourseSegments(first, count);
    } else {
        DrawCourseSegments(first, last);
    }
}

/* A shaded triangle. The third word of colour of each corner lies in the spare numbers of the corners. Gives 1 if it is drawn. */
extern __inline__ s32 DrawCourseTriangle(s32 number, s32 count, s32 isOneSided)
{
    s32 depths[4];
    s32 side;
    s32 flags;
    s32 far, second, third;
    CourseTriangle *triangle;
    POLY_G3 *packet;
    PackedWord colour;

    triangle = &race_course->triangles[number];
    gte_ldv3c(triangle);
    gte_rtpt();
    packet = &race_frame->packets[count].g3;
    colour.colour.rg = triangle->corner[0].pad;
    colour.colour.b = triangle->corner[1].pad;
    *(u32 *)&packet->r1 = colour.word;
    gte_getflg(flags);
    if (flags < 0) {
        return 0;
    }
    gte_nclip();
    *(u32 *)&packet->r0 = triangle->colour0;
    gte_stopz(&side);
    if (isOneSided && side <= 0) {
        return 0;
    }
    gte_stsz3c(depths);
    setlen(packet, 6);
    gte_stsxy3_g3(packet);
    far = depths[0];
    second = depths[1];
    third = depths[2];
    if (far < second) {
        far = second;
    }
    if (far < third) {
        far = third;
    }
    far /= DEPTH_PER_ENTRY;
    colour.colour.rg = triangle->corner[0].pad;
    colour.colour.b = triangle->corner[1].pad;
    colour.colour.rg = triangle->corner[2].pad;
    colour.colour.b = (u16)triangle->corner[1].pad >> 8;
    *(u32 *)&packet->r2 = colour.word;
    addPrim(&race_frame->table[far], packet);
    return 1;
}

/* A shaded quad, the same way. The fourth corner is turned by itself. */
extern __inline__ s32 DrawCourseQuad(s32 number, s32 count, s32 isOneSided)
{
    s32 depths[4];
    s32 side;
    s32 flags;
    s32 far, second, third, fourth;
    CourseQuad *quad;
    POLY_G4 *packet;
    PackedWord colour;

    quad = &race_course->quads[number];
    gte_ldv3c(quad);
    gte_rtpt();
    packet = &race_frame->packets[count].g4;
    *(u32 *)&packet->r0 = quad->colour0;
    setlen(packet, 8);
    gte_nop();
    gte_getflg(flags);
    if (flags < 0) {
        return 0;
    }
    gte_nclip();
    *(u32 *)&packet->r3 = quad->colour3;
    gte_stopz(&side);
    if (isOneSided && side < 0) {
        return 0;
    }
    gte_stsxy3_g3(packet);
    gte_ldv0(&quad->corner[3]);
    gte_rtps();
    colour.colour.b = (u16)quad->corner[1].pad >> 8;
    colour.colour.rg = quad->corner[2].pad;
    *(u32 *)&packet->r1 = colour.word;
    gte_getflg(flags);
    if (flags < 0) {
        return 0;
    }
    gte_stsxy(&packet->x3);
    gte_stsz4c(depths);
    far = depths[0];
    second = depths[1];
    third = depths[2];
    fourth = depths[3];
    if (far < second) {
        far = second;
    }
    if (far < third) {
        far = third;
    }
    if (far < fourth) {
        far = fourth;
    }
    far /= DEPTH_PER_ENTRY;
    colour.colour.rg = quad->corner[3].pad;
    colour.colour.b = ((u8 *)&quad->colour3)[3];
    *(u32 *)&packet->r2 = colour.word;
    addPrim(&race_frame->table[far], packet);
    return 1;
}

/* A picture that stands beside the course and always faces the view. Gives 1 if it is drawn. */
extern __inline__ s32 DrawCourseScenery(s32 number, s32 count)
{
    CourseScenery place;
    s32 depth;
    PackedWord middle;
    PackedWord top;
    PackedWord right;
    s32 flags;
    s32 width;
    POLY_FT4 *packet;

    place = race_course->scenery[number];
    gte_ldv0(&place);
    gte_rtps();
    packet = &race_frame->packets[count].ft4;
    gte_getflg(flags);
    if (flags < 0) {
        return 0;
    }
    gte_stszotz(&depth);
    if (depth > 4000) {
        return 0;
    }
    gte_stsxy(&middle);
    if (middle.at.x < -20 || middle.at.y < -20 || middle.at.x > 350 || middle.at.y > 270) {
        return 0;
    }
    width = place.width * 270 / depth;
    middle.at.x -= width / 2;
    right.at.x = middle.at.x + width;
    packet->x0 = middle.at.x;
    packet->y0 = middle.at.y;
    packet->x1 = right.at.x;
    packet->y1 = middle.at.y;
    packet->x2 = middle.at.x;
    packet->x3 = right.at.x;
    place.y -= place.height * 4;
    gte_ldv0(&place);
    gte_rtps();
    *(u16 *)&packet->u0 = place.uv0;
    *(u16 *)&packet->u1 = place.uv1;
    gte_stsxy(&top);
    packet->y2 = packet->y3 = top.at.y;
    *(u16 *)&packet->u2 = place.uv2;
    *(u16 *)&packet->u3 = place.uv3;
    *(u32 *)&packet->r0 = 0x2E808080;
    packet->clut = place.clut;
    packet->tpage = place.tpage;
    setlen(packet, 9);
    addPrim(&race_frame->table[depth], packet);
    return 1;
}

/*
 * @routine chocobo 800A2BD4 DrawCourseSegments
 * WHAT IT DOES: draws some steps of the course: its triangles, its quads and the pictures that stand beside it.
 * HOW: walks the list of what can be seen from the first step on. A word below zero begins the next step. Triangles and
 *      quads are shaded, sorted by their farthest corner, and left out from behind where the step says so. A picture is as
 *      wide as its distance makes it, and its top is found by turning a second point.
 * Entry: the first step and the one after the last. Exit: nothing; the count of polygons goes on from where it was.
 */
void DrawCourseSegments(s32 from, s32 to)
{
    s32 step = from;
    s32 steps = to - from;
    s32 count = course_packet_count;
    s32 isOneSided;
    CourseItem *list;
    CourseItem item;

    list = &race_course->items[race_course->listStarts[from]];
    while ((item.word = list->word) != -1) {
        if (item.word < 0) {
            steps--;
            if (steps < 0) {
                break;
            }
            step++;
            isOneSided = course_segments[step].ground & 0x80;
        }
        switch (item.part.kind) {
        case 0:
            count += DrawCourseTriangle(item.part.number, count, isOneSided);
            break;
        case 1:
            count += DrawCourseQuad(item.part.number, count, isOneSided);
            break;
        case 33:
            count += DrawCourseScenery(item.part.number, count);
            break;
        }
        list++;
        if (count >= COURSE_PACKETS) {
            break;
        }
    }
    course_packet_count = count;
}

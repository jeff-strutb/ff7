/* The same code as magic/m_alex/mesh_morph.c, with the addresses of m_sting (tools/clone.py). */
#include "ff7.h"

/*
 * @routine m_sting 801B1EAC StartRubyTentacleShape
 * WHAT IT DOES: Works out how far each point of a mesh is from another shape.
 * HOW: Takes the shape's points from the mesh's points, one after the other.
 * Entry: the mesh, the shape's points, where the ways go. Exit: the ways are filled.
 */
void StartRubyTentacleShape(s32 *mesh, SVECTOR *shape, SVECTOR *ways)
{
    s32 count;
    s32 i;
    SVECTOR *point;

    count = *mesh / 8;
    point = (SVECTOR *)(mesh + 1);
    for (i = 0; i < count; i++) {
        ways->vx = point->vx - shape->vx;
        ways->vy = point->vy - shape->vy;
        ways->vz = point->vz - shape->vz;
        point++;
        shape++;
        ways++;
    }
}

/*
 * @routine m_sting 801B1F3C MixRubyTentacleShape
 * WHAT IT DOES: Puts the points of a mesh somewhere between where they were and another shape.
 * HOW: Each point is the shape's point and what is left of the way to it.
 * Entry: the mesh, the shape's points, the ways of StartRubyTentacleShape, how much of the way is done (0x1000 is all). Exit:
 *        the mesh's points are changed.
 */
void MixRubyTentacleShape(s32 *mesh, SVECTOR *shape, SVECTOR *ways, s32 done)
{
    s32 count;
    s32 i;
    SVECTOR *point;

    count = *mesh / 8;
    point = (SVECTOR *)(mesh + 1);
    done = 0x1000 - done;
    for (i = 0; i < count; i++) {
        point->vx = shape->vx + (ways->vx * done >> 12);
        point->vy = shape->vy + (ways->vy * done >> 12);
        point->vz = shape->vz + (ways->vz * done >> 12);
        point++;
        shape++;
        ways++;
    }
}

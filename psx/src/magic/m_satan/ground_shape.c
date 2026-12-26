/* The shape of the ground in Satan Slam: its points, and how it lifts the actors that stand on it. */
#include "satan_slam.h"

/*
 * @routine m_satan 801B5760 ResetSatanSlamPoints
 * WHAT IT DOES: Gives the ground's mesh the places of its points anew.
 * HOW: Copies them all.
 * Entry: the places. Exit: nothing.
 */
void ResetSatanSlamPoints(SVECTOR *points)
{
    s32 i;

    for (i = 0; i < GROUND_POINTS; i++) {
        satan_ground_mesh.points[i] = points[i];
    }
}

/*
 * @routine m_satan 801B57AC FindSatanSlamPointMoves
 * WHAT IT DOES: Finds how far each point goes from one shape of the ground to another.
 * HOW: Takes the first place from the second.
 * Entry: the points of the first shape, those of the second, the room for the ways. Exit: the ways.
 */
void FindSatanSlamPointMoves(SVECTOR *from, SVECTOR *to, SVECTOR *ways)
{
    s32 i;

    for (i = 0; i < GROUND_POINTS; i++) {
        ways[i].vx = to[i].vx - from[i].vx;
        ways[i].vy = to[i].vy - from[i].vy;
        ways[i].vz = to[i].vz - from[i].vz;
    }
}

/*
 * @routine m_satan 801B5804 DrawSatanSlamGroundModel
 * WHAT IT DOES: Draws the ground with the battle's own routine for models. Nothing known reaches it.
 * HOW: Fills in a request without fading.
 * Entry: nothing; the view is set. Exit: the packet pointer moves on.
 */
void DrawSatanSlamGroundModel(void)
{
    ModelDrawRequest *request;

    request = FAST_REQUEST;
    request->model = (s32 *)&satan_ground_mesh;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0x20;
    request->palette = 0;
    satan_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, satan_packet_pointer);
}

/*
 * @routine m_satan 801B5884 DrawSatanSlamGroundPlain
 * WHAT IT DOES: Draws the ground in one piece. Nothing known reaches it.
 * HOW: Fills in the work record for the plain way of drawing.
 * Entry: the work record, the fade; the view is set. Exit: the packet pointer moves on.
 */
void DrawSatanSlamGroundPlain(GroundWork *work, s32 fade)
{
    work->model = (s32 *)&satan_ground_mesh;
    work->order = battle_frame->depths;
    work->shift = 12;
    work->packet = satan_packet_pointer;
    work->options = 0;
    satan_packet_pointer = DrawSatanSlamGround(work, fade);
}

/*
 * @routine m_satan 801B58DC LiftActorsOnSatanSlamGround
 * WHAT IT DOES: Puts every actor over the ground's mesh as high as the mesh is there.
 * HOW: For an actor inside the mesh it finds the face below and how far down that lies. A part of that distance is added to the place
 *      the actor had before the effect. An actor that is lifted loses its shadow, and gets it back at height 0 if it had one.
 * Entry: the work record, how much of the ground's height is there, 0x1000 for all. Exit: the actors' heights and display flags.
 */
void LiftActorsOnSatanSlamGround(GroundWork *work, s32 part)
{
    s32 lowX;
    s32 highX;
    s32 lowZ;
    s32 highZ;
    s32 i;
    s32 height;
    BodyPart *body;
    SVECTOR *place;

    work->model = (s32 *)&satan_ground_mesh;
    work->options = satan_turned_round;
    if (satan_turned_round) {
        lowX = satan_ground_space.t[0] - GROUND_BEYOND;
        highX = satan_ground_space.t[0] + GROUND_BEYOND;
        lowZ = satan_ground_space.t[2] - GROUND_BEFORE;
        highZ = satan_ground_space.t[2] + GROUND_BEHIND;
    } else {
        lowX = satan_ground_space.t[0] - GROUND_BEYOND;
        highX = satan_ground_space.t[0] + GROUND_BEYOND;
        lowZ = satan_ground_space.t[2] - GROUND_BEHIND;
        highZ = satan_ground_space.t[2] + GROUND_BEFORE;
    }
    model_faces_read = 0;
    model_faces_drawn = 0;
    for (i = 0; i < ACTORS; i++) {
        body = &battleModels[i].root;
        place = &body->place;
        if (place->vx >= lowX && place->vx <= highX && place->vz >= lowZ && place->vz <= highZ) {
            FindSatanSlamGroundUnder(work, place);
            if (work->facesFound) {
                work->place.vy = satan_actor_places[i].vy;
                height = DistanceDownToPlane(&work->place, &work->planePoint, &work->normal);
                height = height * part >> 12;
                battleModels[i].root.place.vy = satan_actor_places[i].vy - height;
                if (height) {
                    battleModels[i].displayFlags |= ACTOR_NO_SHADOW;
                } else if (!(satan_actor_flags[i] & ACTOR_NO_SHADOW)) {
                    battleModels[i].displayFlags &= ~ACTOR_NO_SHADOW;
                }
            }
        }
    }
}

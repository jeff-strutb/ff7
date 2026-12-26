/* The tentacles as they come out of the ground and go back: the part under the ground is not shown. */
/* @build new early */
#include "ruby_tentacle.h"
#include "mesh_faces.h"

#define RISE_FRAMES 15
#define SINK_FRAMES 30
#define HEIGHT_UNDER_GROUND 5000

/* Room for one part of a tentacle's body, with its points in the battle's space. */
typedef struct {
    VECTOR place;               /* 0000: the point that is being worked on */
    SVECTOR points[0x1FE];      /* 0010 */
} TurnedPoints;

extern s32 ruby_tentacle_rise_smoke;
extern s32 ruby_tentacle_sink_smoke;

/*
 * @routine m_sting 801B165C DrawRubyTentaclePart
 * WHAT IT DOES: Draws one part of a tentacle's body, cut off flat where it meets the ground.
 * HOW: Turns every point into the battle's space first and pulls each one that lies under the ground up to it. Then draws the shaded
 *      triangles and quads as the camera sees them; the two lists of textured faces are taken to be empty.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, the
 *      part's matrix in the battle, the camera's matrix. Exit: the place behind the last packet.
 */
void *DrawRubyTentaclePart(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *part, MATRIX *camera)
{
    TurnedPoints room;
    s32 flag;
    s32 facing;
    s32 depth;
    TurnedPoints *turned;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    PsxShadedTriangle *shadedTriangle;
    PsxShadedQuad *shadedQuad;

    turned = &room;
    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    SetRotMatrix(part);
    SetTransMatrix(part);
    for (i = 0; i < *request->model / (s32)sizeof(SVECTOR); i++) {
        RotTrans((SVECTOR *)points, &turned->place, &flag);
        turned->points[i].vx = turned->place.vx;
        turned->points[i].vy = turned->place.vy > 0 ? 0 : turned->place.vy;
        turned->points[i].vz = turned->place.vz;
        points += sizeof(SVECTOR);
    }
    points = (u8 *)turned->points;
    face += 8;
    SetRotMatrix(camera);
    SetTransMatrix(camera);
    count = *(s16 *)face;
    face += 4;
    shadedTriangle = packet;
    corner0 = (SVECTOR *)(points + SHADED_TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + SHADED_TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + SHADED_TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        gte_LoadCorners(corner0, corner1, corner2);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + SHADED_TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + SHADED_TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + SHADED_TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            if (request->flags & DRAW_BOTH_SIDES) {
                facing = 1;
            } else {
                gte_Facing();
                gte_StoreFacing(&facing);
            }
            if (facing > 0) {
                gte_AverageThree();
                shadedTriangle->tag = 0x06000000;
                gte_StoreAverageDepth(&depth);
                addPrim(&order[depth >> (14 - shift)], shadedTriangle);
                gte_StorePoints(&shadedTriangle->point0, &shadedTriangle->point1, &shadedTriangle->point2);
                if (request->fade) {
                    gte_LoadColours(&SHADED_TRIANGLE->colours[0], &SHADED_TRIANGLE->colours[1], &SHADED_TRIANGLE->colours[2]);
                    gte_LoadFade(request->fade);
                    gte_FadeThree();
                    gte_StoreColours(&shadedTriangle->colour0, &shadedTriangle->colour1, &shadedTriangle->colour2);
                } else {
                    shadedTriangle->colour0 = SHADED_TRIANGLE->colours[0];
                    shadedTriangle->colour1 = SHADED_TRIANGLE->colours[1];
                    shadedTriangle->colour2 = SHADED_TRIANGLE->colours[2];
                }
                if (request->flags & DRAW_HALF_CLEAR) {
                    setcode(shadedTriangle, getcode(shadedTriangle) | 2);
                }
                shadedTriangle++;
            }
        }
        face += sizeof(ShadedTriangle);
    }
    count = *(s16 *)face;
    face += 4;
    shadedQuad = (PsxShadedQuad *)shadedTriangle;
    corner0 = (SVECTOR *)(points + SHADED_QUAD->points[0]);
    corner1 = (SVECTOR *)(points + SHADED_QUAD->points[1]);
    corner2 = (SVECTOR *)(points + SHADED_QUAD->points[2]);
    for (i = 0; i < count; i++) {
        gte_LoadCorners(corner0, corner1, corner2);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + SHADED_QUAD[1].points[0]);
        corner1 = (SVECTOR *)(points + SHADED_QUAD[1].points[1]);
        corner2 = (SVECTOR *)(points + SHADED_QUAD[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            if (request->flags & DRAW_BOTH_SIDES) {
                facing = 1;
            } else {
                gte_Facing();
                gte_StoreFacing(&facing);
            }
            if (facing > 0) {
                gte_StorePoints(&shadedQuad->point0, &shadedQuad->point1, &shadedQuad->point2);
                gte_LoadCorner(points + SHADED_QUAD->points[3]);
                gte_TransformOne();
                gte_StorePoint(&shadedQuad->point3);
                gte_AverageFour();
                gte_StoreAverageDepth(&depth);
                shadedQuad->tag = 0x08000000;
                addPrim(&order[depth >> (14 - shift)], shadedQuad);
                if (request->fade) {
                    gte_LoadColours(&SHADED_QUAD->colours[0], &SHADED_QUAD->colours[1], &SHADED_QUAD->colours[2]);
                    gte_LoadFade(request->fade);
                    gte_FadeThree();
                    gte_StoreColours(&shadedQuad->colour0, &shadedQuad->colour1, &shadedQuad->colour2);
                    gte_LoadColour(&SHADED_QUAD->colours[3]);
                    gte_LoadFade(request->fade);
                    gte_FadeOne();
                    gte_StoreColour(&shadedQuad->colour3);
                } else {
                    shadedQuad->colour0 = SHADED_QUAD->colours[0];
                    shadedQuad->colour1 = SHADED_QUAD->colours[1];
                    shadedQuad->colour2 = SHADED_QUAD->colours[2];
                    shadedQuad->colour3 = SHADED_QUAD->colours[3];
                }
                if (request->flags & DRAW_HALF_CLEAR) {
                    setcode(shadedQuad, getcode(shadedQuad) | 2);
                }
                shadedQuad++;
            }
        }
        face += sizeof(ShadedQuad);
    }
    return shadedQuad;
}

/*
 * @routine m_sting 801B3AB0 DrawRubyTentacle
 * WHAT IT DOES: Draws a whole tentacle.
 * HOW: Goes through the parts of the actor's body. Each one that has a model is taken out of the camera's view into the battle's space and
 *      drawn with its own model.
 * Entry: the actor's number, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. Exit: the
 *      place behind the last packet.
 */
void *DrawRubyTentacle(s32 actor, u32 *order, s32 shift, void *packet)
{
    ModelDrawRequest request;
    MATRIX matrix;
    TentacleActor *tentacle;
    s32 i;

    tentacle = &battleModels[actor];
    for (i = 0; i < tentacle->partCount; i++) {
        if (tentacle->models[i]) {
            MakeMatrixRelative(&battle_camera_matrix, &tentacle->parts[i].matrix, &matrix);
            request.model = tentacle->models[i];
            request.flags = DRAW_OWN_SHADE;
            request.textureScroll = 0;
            request.fade = 0;
            request.texturePage = 32;
            request.palette = tentacle->palette;
            packet = DrawRubyTentaclePart(&request, order, shift, packet, &matrix, &battle_camera_matrix);
        }
    }
    return packet;
}

/*
 * @routine m_sting 801B3D20 RaiseRubyTentacleTask
 * WHAT IT DOES: Lets one tentacle come out of the ground.
 * HOW: The first frame puts the actor 5000 under the ground. Then it rises 333 in each of 14 frames, with smoke round it. The
 *      last of them puts it on the ground exactly and lets the battle show it itself. Until the end this task draws it.
 * Entry: nothing; the running task holds the actor's number in state. Exit: the packet pointer moves on.
 */
void RaiseRubyTentacleTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            battleModels[task->state].place.vy = HEIGHT_UNDER_GROUND;
            task->frame++;
            return;
        }
        if (task->frame < RISE_FRAMES) {
            battleModels[task->state].place.vy -= 333;
            if (task->frame == RISE_FRAMES - 1) {
                battleModels[task->state].displayFlags &= ~ACTOR_HIDDEN;
                battleModels[task->state].place.vy = 0;
            }
            ruby_tentacle_rise_smoke += SMOKE_UNIT;
            ruby_tentacle_rise_smoke = SmokeRoundRubyTentacle(&battleModels[task->state].place, ruby_tentacle_rise_smoke);
        } else {
            task->state = -1;
        }
        task->frame++;
    }
    battle_packet_pointer = DrawRubyTentacle(task->state, battle_frame->depths, 12, battle_packet_pointer);
}

/*
 * @routine m_sting 801B3F1C SinkRubyTentacleTask
 * WHAT IT DOES: Lets one tentacle go back into the ground.
 * HOW: The first frame stops the battle from showing the actor. Then it goes down 166 in each of 29 frames, with smoke round it, and
 *      this task draws it.
 * Entry: nothing; the running task holds the actor's number in state. Exit: the packet pointer moves on.
 */
void SinkRubyTentacleTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            battleModels[task->state].displayFlags |= ACTOR_HIDDEN;
            task->frame++;
            return;
        }
        if (task->frame < SINK_FRAMES) {
            battleModels[task->state].place.vy += 166;
            ruby_tentacle_sink_smoke += SMOKE_UNIT;
            ruby_tentacle_sink_smoke = SmokeRoundRubyTentacle(&battleModels[task->state].place, ruby_tentacle_sink_smoke);
        } else {
            task->state = -1;
        }
        task->frame++;
    }
    battle_packet_pointer = DrawRubyTentacle(task->state, battle_frame->depths, 12, battle_packet_pointer);
}

/*
 * @routine m_sting 801B40A0 TentacleRiseStart
 * WHAT IT DOES: Starts the rise of one tentacle.
 * HOW: Starts its task and gives it the actor.
 * Entry: the actor's number. Exit: nothing.
 */
void TentacleRiseStart(s32 actor)
{
    effect_tasks[StartEffectTask(RaiseRubyTentacleTask)].state = actor;
}

/*
 * @routine m_sting 801B40E4 TentacleSinkStart
 * WHAT IT DOES: Starts the way back of one tentacle.
 * HOW: Starts its task and gives it the actor.
 * Entry: the actor's number. Exit: nothing.
 */
void TentacleSinkStart(s32 actor)
{
    effect_tasks[StartEffectTask(SinkRubyTentacleTask)].state = actor;
}

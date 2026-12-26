/* Draws the models of the motorcycle chase. */
#include "ff7.h"
#include "highway.h"
#include "highway_gte.h"

#define COPY_MATRIX(to, from) \
    (to)->m[0][0] = (from)->m[0][0]; \
    (to)->m[0][1] = (from)->m[0][1]; \
    (to)->m[0][2] = (from)->m[0][2]; \
    (to)->m[1][0] = (from)->m[1][0]; \
    (to)->m[1][1] = (from)->m[1][1]; \
    (to)->m[1][2] = (from)->m[1][2]; \
    (to)->m[2][0] = (from)->m[2][0]; \
    (to)->m[2][1] = (from)->m[2][1]; \
    (to)->m[2][2] = (from)->m[2][2]; \
    (to)->t[0] = (from)->t[0]; \
    (to)->t[1] = (from)->t[1]; \
    (to)->t[2] = (from)->t[2]

/*
 * @routine highway 800A2ADC DrawChaseObject
 * WHAT IT DOES: draws an object if it is in the picture and not too far away.
 * HOW: its place and turn are joined with its parent's, unless that is the root, then with the camera's. The
 *      model's size decides whether it can be seen; what lies 1000 beyond the picture's reach is left out. A model with
 *      textures is drawn polygon by polygon, one without in one go.
 * Entry: frame = the frame that is being made, object = the object, order = its place in the drawing order; the last
 *        parameter is not used. Exit: the polygons are in the frame's main order.
 */
void DrawChaseObject(Frame *frame, Object *object, s16 order, s32 unused)
{
    MATRIX *work;
    s32 visible;
    POLY_FT3 *packet;
    u8 *mesh;
    s32 i;
    MeshRequest request;

    work = chase_work_matrix;
    COPY_MATRIX(work, &object->matrix);
    if (object->parent != &chase_root_object) {
        CompMatrix(&object->parent->matrix, work, work);
    }
    chase_work_matrix->t[0] -= chase_camera_pos.vx;
    chase_work_matrix->t[1] -= chase_camera_pos.vy;
    chase_work_matrix->t[2] -= chase_camera_pos.vz;
    gte_JoinMatrix(chase_camera, chase_work_matrix, chase_work_matrix);
    gte_UseRotation(chase_work_matrix);
    gte_UsePlace(chase_work_matrix);
    visible = IsNearChaseView((VECTOR *)chase_work_matrix->t, object->model->size);
    if (chase_work_matrix->t[2] < chase_view_reach + 1000) {
        visible &= 1;
    } else {
        visible = 0;
    }
    if (visible) {
        if (object->model->ft3Count) {
            mesh = object->model->ft3Meshes;
            packet = frame->packets.ft3;
            for (i = 0; i < object->model->ft3Count; i++) {
                packet = DrawChaseTexturedMesh(mesh, packet, &frame->mainOt[order]);
                mesh += 40;
            }
            frame->packets.ft3 = packet;
        } else {
            request.meshes = object->model->g3Meshes;
            request.packet = frame->packets.g3;
            request.ot = &frame->mainOt[order];
            request.model = object->model;
            frame->packets.g3 = DrawChasePlainMeshes(&request);
        }
    }
}

/*
 * @routine highway 800A2F4C DrawChaseTown
 * WHAT IT DOES: draws a far thing with textures, like the town, that keeps its distance from the camera.
 * HOW: only the camera's turn counts; the model stands around the camera at a given height. All its polygons go
 *      into the far order, behind everything else.
 * Entry: frame = the frame that is being made, object = the thing, height = its height. Exit: the frame's far order.
 */
void DrawChaseTown(Frame *frame, Object *object, s16 height)
{
    POLY_FT3 *packet;
    u8 *mesh;
    s32 i;

    chase_work_matrix->t[0] = 0;
    chase_work_matrix->t[1] = height;
    chase_work_matrix->t[2] = 0;
    if (chase_camera_way == 0) {
        gte_UseRotation(&chase_camera->farMatrix);
    } else {
        gte_UseRotation(chase_camera);
    }
    gte_UsePlace(chase_work_matrix);
    mesh = object->model->ft3Meshes;
    packet = frame->packets.ft3;
    for (i = 0; i < object->model->ft3Count; i++) {
        packet = DrawChaseFarTexturedMesh(mesh, packet, frame->farOt);
        mesh += 40;
    }
    frame->packets.ft3 = packet;
}

/*
 * @routine highway 800A30A0 DrawChaseSky
 * WHAT IT DOES: draws a far thing without textures, like the sky, that keeps its distance from the camera.
 * HOW: as DrawChaseTown, with all polygons in one go.
 * Entry: frame = the frame that is being made, object = the thing, height = its height. Exit: the frame's far order.
 */
void DrawChaseSky(Frame *frame, Object *object, s16 height)
{
    MeshRequest request;

    chase_work_matrix->t[0] = 0;
    chase_work_matrix->t[1] = height;
    chase_work_matrix->t[2] = 0;
    if (chase_camera_way == 0) {
        gte_UseRotation(&chase_camera->farMatrix);
    } else {
        gte_UseRotation(chase_camera);
    }
    gte_UsePlace(chase_work_matrix);
    request.meshes = object->model->g3Meshes;
    request.packet = frame->packets.g3;
    request.ot = frame->farOt;
    request.model = object->model;
    frame->packets.g3 = DrawChaseFarPlainMeshes(&request);
}

/*
 * @routine highway 800A31C8 PlaceChaseObjectInView
 * WHAT IT DOES: works out where an object is seen from the camera, without drawing it.
 * HOW: joins its place and turn with its parent's and the camera's and leaves the result in the processor's registers.
 * Entry: frame is not used, object = the object, out = room for the result. Exit: out, or 0 if the object is out of
 *        the picture.
 */
MATRIX *PlaceChaseObjectInView(Frame *frame, Object *object, MATRIX *out)
{
    COPY_MATRIX(out, &object->matrix);
    if (object->parent != &chase_root_object) {
        CompMatrix(&object->parent->matrix, out, out);
    }
    out->t[0] -= chase_camera_pos.vx;
    out->t[1] -= chase_camera_pos.vy;
    out->t[2] -= chase_camera_pos.vz;
    gte_JoinMatrix(chase_camera, out, out);
    gte_UseRotation(out);
    gte_UsePlace(out);
    if (IsInChaseView((VECTOR *)out->t)) {
        return out;
    }
    return NULL;
}

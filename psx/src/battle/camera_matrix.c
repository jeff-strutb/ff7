/* The battle camera: a new camera number, and the matrix made from eye and target. */
#include "battle_pictures.h"

#define KEEP_CAMERA -4

extern u8 battleFrameCounter;
extern VECTOR cameraUpDirection;
extern VECTOR battle_world_scale;

extern void BuildCameraMatrix(MATRIX *view, SVECTOR *eye, SVECTOR *target, VECTOR *up);

/*
 * @routine battle 800BB684 StartRecordCamera
 * WHAT IT DOES: Starts the camera scripts that the current step of the show asks for.
 * HOW: -4 keeps the camera as it is. Else every script begins anew, the running movements of the camera end, and one
 *      of the first three of its four views is picked by the count of pictures, unless the fourth is in use.
 * Entry: nothing. Exit: nothing; camera_script_number holds the camera number.
 */
void StartRecordCamera(void)
{
    s32 view;

    if (animRecords[animRecordPlace].camera != KEEP_CAMERA) {
        camera_script_number = animRecords[animRecordPlace].camera;
        camera_scripts_halted = 0;
        camera_eye_ends[0].at = camera_eye_ends[1].at = camera_eye_ends[2].at = camera_eye_ends[3].at =
            camera_target_ends[0].at = camera_target_ends[1].at = camera_target_ends[2].at = camera_target_ends[3].at = 255;
        ClearCameraTasks();
        if (cameraViewNumber != 3) {
            view = battleFrameCounter & 3;
            if (view != 3) {
                cameraViewNumber = view;
            }
        }
    }
}

/*
 * @routine battle 800BB75C BuildBattleCameraMatrix
 * WHAT IT DOES: Makes the matrix of the battle camera.
 * HOW: The view from the eye to the target is multiplied with the world's own turn and scale. The result is set for
 *      drawing and stays in the node on which the summons hang.
 * Entry: the camera's node, the matrix of the view, eye and target. Exit: nothing.
 */
void BuildBattleCameraMatrix(Node *camera, MATRIX *view, SVECTOR *eye, SVECTOR *target)
{
    s32 flag;

    BuildCameraMatrix(view, eye, target, &cameraUpDirection);
    RotMatrixYXZ(&camera->turn, &camera->m);
    TransMatrix(&camera->m, (VECTOR *)&camera->place);
    MulMatrix2(view, &camera->m);
    SetRotMatrix(view);
    SetTransMatrix(view);
    RotTrans(&camera->place, (VECTOR *)camera->m.t, &flag);
    ScaleAndUseMatrix(camera, &battle_world_scale);
}

/* A second camera for Satan Slam, moved by numbers in the code and not by a script. Nothing known starts it. */
#include "satan_slam.h"

/* One of the three things the camera moves. A way with a number of frames below 0 is one that has just been set. */
typedef struct {
    SVECTOR place;              /* 00 */
    s16 wayX, wayY, wayZ;       /* 08: in all frames together */
    s16 frames;                 /* 0E: left; 0 when it rests */
    s16 stepX, stepY, stepZ;    /* 10: in one frame */
    s16 unk16;                  /* 16 */
} CameraMove;

typedef struct {
    VECTOR direction;           /* 00: from the eye to the point looked at, of length one */
    CameraMove eye;             /* 10 */
    CameraMove aim;             /* 28 */
    CameraMove turn;            /* 40: the eye goes round its place, by the y values */
} HandCamera;

extern HandCamera satan_hand_camera;

/*
 * @routine m_satan 801B3A78 WaitForSatanSlamHandCamera
 * WHAT IT DOES: Counts its frames until the camera moved by hand is over.
 * HOW: Ends itself when that bit of the effect's state is set. It does nothing else.
 * Entry: nothing. Exit: nothing.
 */
void WaitForSatanSlamHandCamera(void)
{
    ShownEffectTask *task;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (satan_state & CAMERA_OVER) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_satan 801B3AD4 RunSatanSlamHandCamera
 * WHAT IT DOES: Moves the battle's camera through the effect by steps written in the code. Nothing known reaches it.
 * HOW: The steps set how the eye, the point looked at and the angle round the ground's middle move and in how many frames. After the
 *      step each of the three goes on by its share. The places go out through the ground's matrix. Step 10 moves the eye along the way
 *      the camera looks; no step leads there. The camera ends with the second part of the effect.
 * Entry: nothing; the running drawing task holds the step and its frames. Exit: the camera's two places.
 */
void RunSatanSlamHandCamera(void)
{
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    s32 flag;
    ShownEffectTask *task;
    s32 n;

    if (battle_paused) {
        SetRotMatrix(&satan_ground_space);
        SetTransMatrix(&satan_ground_space);
        RotTransSV(&satan_hand_camera.eye.place, &camera_eye, &flag);
        RotTransSV(&satan_hand_camera.aim.place, &camera_target, &flag);
        return;
    }
    task = RUNNING_DRAW_TASK;
    if (satan_state & SECOND_PART_OVER) {
        cinematicEffectActive = 0;
        task->state = -1;
        return;
    }
    switch (task->valueC) {
    case 0:
        satan_hand_camera.eye.place.vx = -3000;
        satan_hand_camera.eye.place.vy = -500;
        satan_hand_camera.eye.place.vz = -9000;
        satan_hand_camera.aim.place.vx = 0;
        satan_hand_camera.aim.place.vy = 0;
        satan_hand_camera.aim.place.vz = 0;
        satan_hand_camera.turn.place = satan_hand_camera.aim.place;
        satan_hand_camera.eye.frames = satan_hand_camera.aim.frames = satan_hand_camera.turn.frames = 0;
        cinematicEffectActive = 1;
        task->valueC++;
    case 1:
        if (task->stepC < 10) {
            break;
        }
        task->valueC++;
        task->stepC = 0;
    case 2:
        if (!task->stepC) {
            satan_hand_camera.eye.wayX = 0;
            satan_hand_camera.eye.wayY = -3500;
            satan_hand_camera.eye.wayZ = 0;
            satan_hand_camera.eye.frames = -24;
            satan_hand_camera.turn.stepY = 16;
            satan_hand_camera.turn.frames = 160;
        }
        if (satan_hand_camera.eye.frames) {
            break;
        }
        task->valueC++;
        task->stepC = 0;
    case 3:
        if (!task->stepC) {
            satan_hand_camera.turn.stepY = 16;
            satan_hand_camera.turn.frames = 80;
        }
        if (satan_hand_camera.eye.frames) {
            break;
        }
        task->valueC++;
        task->stepC = 0;
    case 4:
        if (!task->stepC) {
            satan_hand_camera.eye.wayX = 0;
            satan_hand_camera.eye.wayY = -3500;
            satan_hand_camera.eye.wayZ = 0;
            satan_hand_camera.eye.frames = -32;
            satan_hand_camera.turn.stepY = 16;
            satan_hand_camera.turn.frames = 160;
        }
        break;
    case 5:
        if (!task->stepC) {
            satan_hand_camera.eye.place.vx = 3000;
            satan_hand_camera.eye.place.vy = -2800;
            satan_hand_camera.eye.place.vz = -10000;
            StartEffectTask(WaitForSatanSlamHandCamera);
        }
        if (!(satan_state & SECOND_PART_OVER)) {
            break;
        }
        task->valueC++;
        task->stepC = 0;
    case 6:
        if (task->stepC >= 4) {
            cinematicEffectActive = 0;
            task->state = -1;
            satan_state |= CAMERA_OVER;
        }
        break;
    case 10:
        if (!task->stepC) {
            n = 1600;
            satan_hand_camera.eye.wayX = satan_hand_camera.direction.vx * n >> 12;
            satan_hand_camera.eye.wayY = 2000;
            satan_hand_camera.eye.wayZ = satan_hand_camera.direction.vz * n >> 12;
            satan_hand_camera.eye.frames = -40;
            satan_hand_camera.turn.stepY = 16;
            satan_hand_camera.turn.frames = 80;
            StartEffectTask(WaitForSatanSlamHandCamera);
        }
        if (satan_state & SECOND_PART_OVER) {
            task->valueC = 6;
            task->stepC = 0;
        }
    }
    if (satan_hand_camera.eye.frames) {
        if (satan_hand_camera.eye.frames < 0) {
            n = -satan_hand_camera.eye.frames;
            satan_hand_camera.eye.frames = n;
            satan_hand_camera.eye.stepX = satan_hand_camera.eye.wayX / n;
            satan_hand_camera.eye.stepY = satan_hand_camera.eye.wayY / n;
            satan_hand_camera.eye.stepZ = satan_hand_camera.eye.wayZ / n;
        } else {
            satan_hand_camera.eye.frames--;
            satan_hand_camera.eye.place.vx += satan_hand_camera.eye.stepX;
            satan_hand_camera.eye.place.vy += satan_hand_camera.eye.stepY;
            satan_hand_camera.eye.place.vz += satan_hand_camera.eye.stepZ;
        }
    }
    if (satan_hand_camera.aim.frames) {
        if (satan_hand_camera.aim.frames < 0) {
            n = -satan_hand_camera.aim.frames;
            satan_hand_camera.aim.frames = n;
            satan_hand_camera.aim.stepX = satan_hand_camera.aim.wayX / n;
            satan_hand_camera.aim.stepY = satan_hand_camera.aim.wayY / n;
            satan_hand_camera.aim.stepZ = satan_hand_camera.aim.wayZ / n;
        } else {
            satan_hand_camera.aim.frames--;
            satan_hand_camera.aim.place.vx += satan_hand_camera.aim.stepX;
            satan_hand_camera.aim.place.vy += satan_hand_camera.aim.stepY;
            satan_hand_camera.aim.place.vz += satan_hand_camera.aim.stepZ;
        }
    }
    if (satan_hand_camera.turn.frames) {
        if (satan_hand_camera.turn.frames < 0) {
            n = -satan_hand_camera.turn.frames;
            satan_hand_camera.turn.frames = n;
            satan_hand_camera.turn.stepY = satan_hand_camera.turn.wayY / n;
        } else {
            satan_hand_camera.turn.frames--;
            turn.vx = 0;
            turn.vy = satan_hand_camera.turn.stepY;
            turn.vz = 0;
            RotMatrix(&turn, &matrix);
            way.vx = satan_hand_camera.eye.place.vx - satan_hand_camera.turn.place.vx;
            way.vy = 0;
            way.vz = satan_hand_camera.eye.place.vz - satan_hand_camera.turn.place.vz;
            ApplyMatrixSV(&matrix, &way, &way);
            satan_hand_camera.eye.place.vx = way.vx + satan_hand_camera.turn.place.vx;
            satan_hand_camera.eye.place.vz = way.vz + satan_hand_camera.turn.place.vz;
        }
    }
    SetRotMatrix(&satan_ground_space);
    SetTransMatrix(&satan_ground_space);
    RotTransSV(&satan_hand_camera.eye.place, &camera_eye, &flag);
    RotTransSV(&satan_hand_camera.aim.place, &camera_target, &flag);
    satan_hand_camera.direction.vx = satan_hand_camera.aim.place.vx - satan_hand_camera.eye.place.vx;
    satan_hand_camera.direction.vy = satan_hand_camera.aim.place.vy - satan_hand_camera.eye.place.vy;
    satan_hand_camera.direction.vz = satan_hand_camera.aim.place.vz - satan_hand_camera.eye.place.vz;
    VectorNormal(&satan_hand_camera.direction, &satan_hand_camera.direction);
    task->frame++;
    task->stepC++;
}

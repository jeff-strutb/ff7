/* The summon Phoenix: the timetable of the scene, and its start. */
#include "phoenix.h"

#define TARGET_COUNT 10                 /* places among the actors */
#define SCENE_DISTANCE 5000             /* from the middle of the targets */
#define CLOSE_PART 11                   /* the part of Phoenix's body the camera goes to */

/* stage_hide_flags: a part of the stage that is not drawn. */
#define HIDE_FLAG 0x08

extern s16 phoenix_camera_script_a[];
extern s16 phoenix_camera_script_b[];
extern SVECTOR phoenix_ground_picture_eye;
extern RECT phoenix_ground_picture_area;
extern SVECTOR phoenix_close_view[2];
extern PlaceWork *phoenix_scene_work;
extern s32 phoenix_targets;

extern void MakeMatrixRelative(MATRIX *base, MATRIX *matrix, MATRIX *result);

/*
 * @routine m_phoenix 801B41C0 RunPhoenixScene
 * WHAT IT DOES: Runs the scene: starts every part of it at its frame.
 * HOW: The picture of the ground is taken first. A light falls at frame 10, the ground moves, and a ring of fire opens at 55. Phoenix comes at
 *      74 and rises from 75 on with lights and beams. From 95 to 109 the camera is held close to it by a part of its body. The burst goes off at
 *      120, the rainbow follows at 130, and at 150 Phoenix flies in its stream of flames. At 215 the targets show that they are hit.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunPhoenixScene(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    EffectMessage *message;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &phoenix_scene_matrix, &phoenix_view_matrix);
    if (battle_paused) {
        return;
    }
    frame = task->frame;
    if (frame < 10) {
        if (!frame) {
            phoenix_ground_picture_eye.vy = ReadGeomScreen() * 24;
            TakePhoenixGroundPicture(&phoenix_ground_picture_eye, &phoenix_ground_picture_area);
            BuildPhoenixGround();
        }
    } else {
        frame -= 10;
        if (frame < 45) {
            if (!frame) {
                made = &effect_tasks[StartEffectTask(RunPhoenixFallingLight)];
                made->place.vx = 0;
                made->place.vy = -3125;
                made->place.vz = 0;
                made->step.vx = 0;
                made->step.vy = 156;
                made->step.vz = 0;
                made->valueC = 0x1000;
                StartEffectTask(RunPhoenixGround);
            }
            if (!frame) {
                PlayEffectSound(34, 64, 497, 498, 499);
            }
        } else {
            frame -= 45;
            if (frame < 20) {
                if (!frame) {
                    PlayEffectSound(34, 64, 500, 501, 502);
                }
                if (!frame) {
                    made = &effect_tasks[StartEffectTask(RunPhoenixFireRing)];
                    made->place.vx = 0;
                    made->place.vy = 0;
                    made->place.vz = 0;
                }
                if (frame == 19) {
                    message = NewEffectMessage(1);
                    message->x = phoenix_scene_matrix.t[0];
                    message->y = -1000;
                    message->z = phoenix_scene_matrix.t[2];
                    message->angle = phoenix_scene_turn.vy ^ 0x800;
                }
            } else {
                frame -= 20;
                if (frame < 20) {
                    if (!frame) {
                        StartEffectTask(StartPhoenixRisingLights);
                        StartEffectTask(StartPhoenixBeams);
                        StartEffectTask(RaisePhoenix);
                        StartEffectTask(DrawPhoenixShine);
                    }
                } else {
                    frame -= 20;
                    if (frame < 25) {
                        if (frame < 15) {
                            MakeMatrixRelative(&battle_camera_matrix, &ACTOR_PARTS(SUMMON_ACTOR)[CLOSE_PART].matrix, &phoenix_scene_work->matrix);
                            SetRotMatrix(&phoenix_scene_matrix);
                            SetTransMatrix(&phoenix_scene_work->matrix);
                            RotTrans(&phoenix_close_view[0], &phoenix_scene_work->moved, &phoenix_scene_work->flag);
                            camera_target.vx = phoenix_scene_work->moved.vx;
                            camera_target.vy = phoenix_scene_work->moved.vy;
                            camera_target.vz = phoenix_scene_work->moved.vz;
                            RotTrans(&phoenix_close_view[1], &phoenix_scene_work->moved, &phoenix_scene_work->flag);
                            camera_eye.vx = phoenix_scene_work->moved.vx;
                            camera_eye.vy = phoenix_scene_work->moved.vy;
                            camera_eye.vz = phoenix_scene_work->moved.vz;
                        }
                    } else {
                        frame -= 25;
                        if (frame < 10) {
                            if (!frame) {
                                StartEffectTask(RunPhoenixBurst);
                                for (i = 0; i < BURST_LIGHTS; i++) {
                                    phoenix_burst_lights[i].place.vx = 0;
                                    phoenix_burst_lights[i].place.vy = -2000;
                                    phoenix_burst_lights[i].place.vz = 0;
                                    phoenix_burst_lights[i].size = rand() % 0x400 + 0x200;
                                    phoenix_scene_work->place.vx = rand() & 0x1FF;
                                    phoenix_scene_work->place.vy = 0;
                                    phoenix_scene_work->place.vz = rand() % 0x1000;
                                    RotMatrixYXZ(&phoenix_scene_work->place, &phoenix_scene_work->matrix);
                                    phoenix_scene_work->place.vx = 0;
                                    phoenix_scene_work->place.vy = -(rand() % 200 + 300);
                                    phoenix_scene_work->place.vz = 0;
                                    ApplyMatrixSV(&phoenix_scene_work->matrix, &phoenix_scene_work->place, &phoenix_burst_lights[i].step);
                                }
                            }
                        } else {
                            frame -= 10;
                            if (frame < 20) {
                                if (!frame) {
                                    made = &effect_tasks[StartEffectTask(RunPhoenixRainbow)];
                                    made->place.vx = 0;
                                    made->place.vy = -3000;
                                    made->place.vz = 0;
                                }
                            } else {
                                frame -= 20;
                                if (frame < 20) {
                                    if (!frame) {
                                        PlayEffectSound(34, 64, 503, 504, 505);
                                    }
                                    if (!frame) {
                                        made = &effect_tasks[StartEffectTask(StartPhoenixRays)];
                                        made->place.vx = 0;
                                        made->place.vy = -3000;
                                        made->place.vz = -1000;
                                        made = &effect_tasks[StartEffectTask(RunPhoenixFlameStream)];
                                        made->place.vx = 0;
                                        made->place.vy = -3000;
                                        made->place.vz = 14000;
                                        made->step.vx = 0;
                                        made->step.vy = -3000;
                                        made->step.vz = -7000;
                                        StartEffectTask(StartPhoenixFlyingLights);
                                    }
                                } else {
                                    frame -= 20;
                                    if (frame < 45) {
                                        if (frame == 43) {
                                            NewEffectMessage(2);
                                        }
                                    } else {
                                        for (i = 0; i < TARGET_COUNT; i++) {
                                            if (phoenix_targets >> i & 1) {
                                                ShowTargetHit(i);
                                            }
                                        }
                                        stage_hide_flags = 0;
                                        task->state = -1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    task->frame++;
}

/*
 * @routine m_phoenix 801B47DC StartPhoenixScene
 * WHAT IT DOES: Starts the summon Phoenix.
 * HOW: The scene stands 5000 from the middle of the targets, on the caster's side of them, and faces them. One of two camera scripts is
 *      taken by chance. The scene's task then starts everything else.
 * Entry: a bit for each target, the caster. Exit: nothing.
 */
void StartPhoenixScene(s32 targets, s32 actor)
{
    SVECTOR center;

    EffectTexturesLoad(phoenix_textures, 0, 0, 0);
    phoenix_targets = targets;
    GetTargetsCentre(targets, &center);
    if (center.vz > battleModels[actor].z) {
        phoenix_scene_matrix.t[2] = center.vz - SCENE_DISTANCE;
    } else {
        phoenix_scene_turn.vy = 0x800;
        phoenix_scene_matrix.t[2] = center.vz + SCENE_DISTANCE;
    }
    RotMatrixYXZ(&phoenix_scene_turn, &phoenix_scene_matrix);
    if (rand() & 0x100) {
        StartPhoenixCamera(phoenix_camera_script_a, &phoenix_scene_matrix, actor);
    } else {
        StartPhoenixCamera(phoenix_camera_script_b, &phoenix_scene_matrix, actor);
    }
    StartEffectTask(RunPhoenixScene);
    stage_hide_flags |= HIDE_FLAG;
}

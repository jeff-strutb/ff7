/* The course of the summon Choco/Mog. */
#include "chocobo.h"

/*
 * @routine m_choco0 801B1614 MoveChocoboMog
 * WHAT IT DOES: Moves the chocobo with the moogle.
 * HOW: For sixty frames it runs from far away to the middle of the targets. Nineteen frames later it stands to one side, a quarter
 *      turned. The task ends after 130 frames.
 * Entry: nothing; the running task holds the frame. Exit: the summon's place and turn among the actors.
 */
void MoveChocoboMog(void)
{
    MovingEffectTask *task;
    s32 n;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        n = task->frame;
        if (n < RUN_FRAMES) {
            chocobo_mog_place.vz = n * (RUN_DISTANCE / RUN_FRAMES) - RUN_DISTANCE;
        } else {
            n -= RUN_FRAMES;
            if (n < 20) {
                if (n == 19) {
                    battleModels[SUMMON_ACTOR].turn.vy += 0x400;
                    chocobo_mog_place.vz = -5000;
                    chocobo_mog_place.vx = -750;
                }
            } else {
                n -= 20;
                if (n >= 50) {
                    task->state = -1;
                    return;
                }
            }
        }
        SetRotMatrix(&chocobo_mog_space);
        SetTransMatrix(&chocobo_mog_space);
        RotTrans(&chocobo_mog_place, &chocobo_work->place, &chocobo_work->flag);
        battleModels[SUMMON_ACTOR].place.vx = chocobo_work->place.vx;
        battleModels[SUMMON_ACTOR].place.vy = chocobo_work->place.vy;
        battleModels[SUMMON_ACTOR].place.vz = chocobo_work->place.vz;
        task->frame++;
    }
}

/*
 * @routine m_choco0 801B1760 DrawChocoboMogStars
 * WHAT IT DOES: Draws the four stars that turn above the chocobo after the crash.
 * HOW: They stand a quarter turn apart on a circle round the task's place. The circle turns a little in every frame, for 35 frames.
 * Entry: nothing; the running task holds the middle and the angle. Exit: the packet pointer moves on.
 */
void DrawChocoboMogStars(void)
{
    MovingEffectTask *task;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    angle = task->step.vy;
    for (i = 0; i < 4; i++) {
        chocobo_star_place->vx = task->place.vx + (rsin(angle) * 150 >> 12);
        chocobo_star_place->vy = task->place.vy;
        chocobo_star_place->vz = task->place.vz + (rcos(angle) * 150 >> 12);
        SetChocoboMogSpriteMatrix(chocobo_star_place, 0x500, 0);
        battle_packet_pointer = DrawEffectSpriteFrame(&chocobo_star_request, battle_frame->depths, 12, battle_packet_pointer);
        angle += 0x400;
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 35) {
            task->state = -1;
        } else {
            task->step.vy += 0x40;
        }
    }
}

/*
 * @routine m_choco0 801B1B40 DrawChocoboMogEyes
 * WHAT IT DOES: Draws the dizzy eyes of the chocobo.
 * HOW: Two sprites with eight pictures each at fixed places on the chocobo's head. They are drawn behind all else, for fifty frames.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void DrawChocoboMogEyes(void)
{
    MovingEffectTask *task;
    s32 flag;

    task = &effect_tasks[current_effect_task];
    SetRotMatrix(&battleModels[SUMMON_ACTOR].parts[HEAD_PART].matrix);
    SetTransMatrix(&battleModels[SUMMON_ACTOR].parts[HEAD_PART].matrix);
    RotTrans(&chocobo_eye_place_a, (VECTOR *)chocobo_eye_matrix_a.t, &flag);
    RotTrans(&chocobo_eye_place_b, (VECTOR *)chocobo_eye_matrix_b.t, &flag);
    chocobo_eye_request.frame = task->frame & 7;
    SetRotMatrix(&chocobo_eye_matrix_a);
    SetTransMatrix(&chocobo_eye_matrix_a);
    battle_packet_pointer = DrawEffectSpriteFrame(&chocobo_eye_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetRotMatrix(&chocobo_eye_matrix_b);
    SetTransMatrix(&chocobo_eye_matrix_b);
    battle_packet_pointer = DrawEffectSpriteFrame(&chocobo_eye_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_choco0 801B1CA8 RunChocoboMogScene
 * WHAT IT DOES: Runs the timetable of the summon.
 * HOW: The battle is told to bring the summon in; then come the run with its smoke, the crash with its picture and smoke, the stars and
 *      the eyes. At last the battle is told to take the summon away, and the targets show the hit.
 * Entry: nothing; the running task holds the frame. Exit: the summon's space as the camera sees it.
 */
void RunChocoboMogScene(void)
{
    MovingEffectTask *task;
    MovingEffectTask *stars;
    EffectMessage *message;
    s32 n;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &chocobo_mog_space, &chocobo_mog_view);
    if (!battle_paused) {
        n = task->frame;
        if (n < 5) {
            if (n == 4) {
                message = NewEffectMessage(1);
                message->x = 0;
                message->y = 0;
                message->z = chocobo_mog_space.t[2] - RUN_DISTANCE;
                message->angle = chocobo_mog_turn.vy + 0x800;
            }
        } else {
            n -= 5;
            if (n < 20) {
                if (n == 0) {
                    StartEffectTask(StartChocoboMogRunSmoke);
                    StartEffectTask(MoveChocoboMog);
                }
                if (n == 0) {
                    PlayEffectSound(34, 64, 589, 590, 591);
                }
            } else {
                n -= 20;
                if (n >= 20) {
                    n -= 20;
                    if (n >= 20) {
                        n -= 20;
                        if (n < 20) {
                            if (n == 0) {
                                StartEffectTask(RunChocoboMogCrashPicture);
                                StartEffectTask(StartChocoboMogCrashSmoke);
                            }
                            if (n == 19) {
                                ImageQueueClear(&chocobo_cleared_area, 0, 0, 0);
                            }
                            if (n == 0) {
                                PlayEffectSound(34, 64, 592, 593, 594);
                            }
                        } else {
                            n -= 20;
                            if (n < 25) {
                                if (n == 0) {
                                    stars = &effect_tasks[StartEffectTask(DrawChocoboMogStars)];
                                    stars->place.vx = 50;
                                    stars->place.vy = -500;
                                    stars->place.vz = -5000;
                                    StartEffectTask(DrawChocoboMogEyes);
                                }
                            } else {
                                n -= 25;
                                if (n >= 5) {
                                    n -= 5;
                                    if (n < 20) {
                                        if (n == 18) {
                                            NewEffectMessage(2);
                                        }
                                    } else {
                                        n -= 20;
                                        if (n < 15) {
                                            if (n == 0) {
                                                for (i = 0; i < 10; i++) {
                                                    if (chocobo_mog_targets >> i & 1) {
                                                        ShowTargetHit(i);
                                                    }
                                                }
                                            }
                                        } else {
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
}

/*
 * @routine m_choco0 801B1F68 StartChocoboMogScene
 * WHAT IT DOES: Starts the summon Choco/Mog.
 * HOW: Sends the pictures to the texture memory and makes the summon's space: at the depth of the targets' middle, turned to the side the
 *      targets are on. Then it starts the timetable and one of two camera scripts.
 * Entry: the targets as bits, the actor's number. Exit: nothing.
 */
void StartChocoboMogScene(s32 targets, s32 actor)
{
    SVECTOR middle;

    EffectTexturesLoad(chocobo_mog_textures, 0, 0, 0);
    chocobo_mog_targets = targets;
    GetTargetsCentre(targets, &middle);
    chocobo_mog_space.t[0] = chocobo_mog_space.t[1] = 0;
    chocobo_mog_space.t[2] = middle.vz;
    if (middle.vz < battleModels[actor].place.vz) {
        chocobo_mog_turn.vy = 0x800;
    }
    RotMatrixYXZ(&chocobo_mog_turn, &chocobo_mog_space);
    StartEffectTask(RunChocoboMogScene);
    if (rand() & 0x100) {
        StartChocoboMogCamera(chocobo_mog_camera_script_a, &chocobo_mog_space, actor);
    } else {
        StartChocoboMogCamera(chocobo_mog_camera_script_b, &chocobo_mog_space, actor);
    }
}

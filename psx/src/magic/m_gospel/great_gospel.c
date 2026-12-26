/* The timetable of Great Gospel, its packet buffers, and its start. */
#include "gospel.h"

#define PACKET_BYTES 0x8000
#define HIDE_RAIN 0x08                  /* a bit of stage_hide_flags: the rain of stage 58 is not drawn */

extern u8 cinematicEffectActive;

extern u8 gospel_textures[];
extern SVECTOR gospel_scene_turn;
extern s16 gospel_camera_script_1[];
extern s16 gospel_camera_script_2[];
extern s32 gospel_targets;

extern void StartGreatGospelCamera(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void ClearGreatGospelDrops(void);
extern void RunGreatGospelRain(void);
extern void StartGreatGospelRain(void);
extern void RunGreatGospelUnusedLight(void);
extern void DrawGreatGospelSkyLight(void);
extern void DrawGreatGospelTurningLight(void);
extern void DrawGreatGospelFigure(void);
extern void StartGreatGospelThinBeams(void);
extern void DrawGreatGospelLensSpot(void);
extern void StartGreatGospelThickBeams(void);
extern void StartGreatGospelSparkles(s32 target);

/*
 * @routine m_gospel 801B3414 RunGreatGospel
 * WHAT IT DOES: Runs Great Gospel frame by frame.
 * HOW: Makes the view of the scene for this frame, also while the game is paused. Its frames are cut into spans, and most spans only wait. The
 *      rain begins at once, the darkness round a ring in frame 40, the light in the sky in frame 65. Frame 105 brings the turning light, three
 *      figures, the thin beams and five spots in the camera's glass. Frame 135 brings the thick beams and the sparkles on every target. After
 *      30 more frames nothing of the stage is hidden any more and the task ends.
 * Entry: nothing. Exit: nothing.
 */
void RunGreatGospel(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 frame;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &gospel_scene_matrix, &gospel_view_matrix);
    if (battle_paused) {
        return;
    }
    frame = task->frame;
    if (frame < 14) {
        if (!frame) {
            stage_colour_red = 0;
            stage_colour_green = 0;
            stage_colour_blue = 0;
            FadeStageBrightness(0x800, 10);
            StartEffectTask(StartGreatGospelRain);
            PlayEffectSound(0x20, 0x40, 578);
        }
    } else {
        frame -= 14;
        if (frame >= 8) {
            frame -= 8;
            if (frame >= 8) {
                frame -= 8;
                if (frame >= 10) {
                    frame -= 10;
                    if (frame < 25) {
                        if (!frame) {
                            StartEffectTask(RunGreatGospelUnusedLight);
                            FadeStageBrightness(0, 25);
                        }
                    } else {
                        frame -= 25;
                        if (frame < 10) {
                            if (!frame) {
                                StartEffectTask(DrawGreatGospelSkyLight);
                            }
                        } else {
                            frame -= 10;
                            if (frame >= 5) {
                                frame -= 5;
                                if (frame >= 5) {
                                    frame -= 5;
                                    if (frame >= 20) {
                                        frame -= 20;
                                        if (frame < 10) {
                                            if (!frame) {
                                                StartEffectTask(DrawGreatGospelTurningLight);
                                                for (i = 0; i < 3; i++) {
                                                    started = &effect_tasks[StartEffectTask(DrawGreatGospelFigure)];
                                                    started->state = rand() % 10;
                                                    angle = (i << 12) / 3 + rand() % 341;
                                                    started->place.vx = rand() % 100 + 400;
                                                    started->place.vy = rand() % 1500 - 10000;
                                                    started->place.vz = rand() % 40 - 20;
                                                    started->step.vx = 0x200;
                                                    started->step.vy = angle;
                                                    started->step.vz = 0;
                                                    started->valueD = rand() % 64 - 32;
                                                }
                                                StartEffectTask(StartGreatGospelThinBeams);
                                                for (i = 0; i < 5; i++) {
                                                    started = &effect_tasks[StartEffectTask(DrawGreatGospelLensSpot)];
                                                    started->place.vx = 0;
                                                    started->place.vy = -600;
                                                    started->place.vz = 0x1000;
                                                    started->step.vx = i * 1000 / 5;
                                                    started->step.vy = i * 1200 / 5;
                                                    started->step.vz = 0;
                                                    started->valueC = rand() % 0x300 + 0x100;
                                                }
                                            }
                                        } else {
                                            frame -= 10;
                                            if (frame >= 20) {
                                                frame -= 20;
                                                if (frame < 30) {
                                                    if (!frame) {
                                                        StartEffectTask(StartGreatGospelThickBeams);
                                                        ForEachTarget(gospel_targets, 0, 0, StartGreatGospelSparkles);
                                                    }
                                                } else {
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
            }
        }
    }
    task->frame++;
}

/*
 * @routine m_gospel 801B38A8 EndGreatGospelTask
 * WHAT IT DOES: Gives Great Gospel its buffer for packets, one of two by turns, and ends it.
 * HOW: When only the rain's task runs beside it, it ends and says that no film is running any more. The buffers lie over the textures,
 *      which are in the video memory by then.
 * Entry: nothing. Exit: the packet pointer stands at the start of a buffer.
 */
void EndGreatGospelTask(void)
{
    MovingEffectTask *task;
    u8 *buffer;

    task = &effect_tasks[current_effect_task];
    buffer = gospel_textures;
    if (!task->frame) {
        buffer += PACKET_BYTES;
    }
    gospel_packet_pointer = buffer;
    task->frame ^= 1;
    if (effect_task_count <= 2) {
        task->state = -1;
        cinematicEffectActive = 0;
    }
}

/*
 * @routine m_gospel 801B3914 StartGreatGospel
 * WHAT IT DOES: Starts Great Gospel.
 * HOW: Brings its textures to the video memory and puts the scene where the caster stands, turned the way he looks. Starts the tasks for
 *      the packets, the rain and the timetable, and one of two scripts for the camera by chance. Hides the stage's own rain. It also asks for the
 *      middle of the targets but does not use it.
 * Entry: the targets as bits, the caster. Exit: nothing.
 */
void StartGreatGospel(s32 targets, s32 attacker)
{
    SVECTOR center;

    EffectTexturesLoad(gospel_textures, 0, 0, 0);
    StartEffectTask(EndGreatGospelTask);
    gospel_targets = targets;
    GetTargetsCentre(targets, &center);
    gospel_scene_turn.vy = battleModels[attacker].turnY + 0x800;
    RotMatrixYXZ(&gospel_scene_turn, &gospel_scene_matrix);
    gospel_scene_matrix.t[0] = battleModels[attacker].place.vx;
    gospel_scene_matrix.t[2] = battleModels[attacker].place.vz;
    ClearGreatGospelDrops();
    StartEffectTask(RunGreatGospelRain);
    if (rand() & 0x100) {
        StartGreatGospelCamera(gospel_camera_script_1, &gospel_scene_matrix, attacker);
    } else {
        StartGreatGospelCamera(gospel_camera_script_2, &gospel_scene_matrix, attacker);
    }
    StartEffectTask(RunGreatGospel);
    cinematicEffectActive = 1;
    stage_hide_flags |= HIDE_RAIN;
}

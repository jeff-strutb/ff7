/* The summon Typhon as a whole: its timetable and its start. */
#include "typhon.h"

/* stage_hide_flags: parts of the stage that are not drawn. */
#define HIDE_GROUND 0x04
#define HIDE_RAIN 0x08

extern s16 stage_fade_level;
extern u8 typhon_textures[];
extern s16 typhon_camera_script[];
extern SVECTOR typhon_first_eye_place;
extern SVECTOR typhon_second_eye_place;
extern s16 typhon_actor_heights[ACTOR_COUNT];
extern s16 typhon_camera_last_hold;

extern void CameraScriptStart(s16 *script, MATRIX *scene, s32 caster);
extern void ClearTyphonPieces(void);
extern void RunTyphonPieces(void);
extern void CycleTyphonStageColour(void);
extern void StartTyphonWind(void);
extern void StartTyphonWindRings(void);
extern void DrawTyphonEyes(void);
extern void StartTyphonBreath(void);
extern void RunTyphonFunnel(void);
extern void PrepareTyphonGroundPicture(void);
extern void StartTyphonShards(void);
extern void DrawTyphonSky(void);
extern void TurnTyphonWorldOver(void);
extern void DrawTyphonHoles(void);
extern void StartTyphonGroundPieces(void);
extern void StartTyphonTargetFall(s32 actor);
extern void ShowTyphon(void);
extern void DrawTyphonBackdrop(void);
extern void FlashTyphonWhite(void);

/*
 * @routine m_tupon 801B5EE8 RunTyphonScene
 * WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
 * HOW: The frames are counted in sections, each taking its length from the count. The stage goes dark, the wind rises, Typhon appears in it and his
 *      eyes light up. A picture of the ground is made for the pieces. He blows, the whirlwind stands up and tears shards from the ground, the screen
 *      flashes white and the world turns over. Then the ground breaks away and the targets fall into the sky. In the end the actors get their
 *      heights back, the targets that the fall left out are hit, and the stage comes back. In every frame it also works out the view of the
 *      scene.
 * Entry: nothing; the running task counts the frames. Exit: the matrix typhon_scene_view_matrix, the tasks it starts.
 */
void RunTyphonScene(void)
{
    MovingEffectTask *part;
    s32 i;
    EffectMessage *message;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix.matrix, &typhon_scene_matrix, &typhon_scene_view_matrix);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 5) {
            if (!frame) {
                StartEffectTask(CycleTyphonStageColour);
                FadeStageBrightness(0x1000, 5);
            }
        } else {
            frame -= 5;
            if (frame < 50) {
                if (!frame) {
                    StartEffectTask(StartTyphonWind);
                    StartEffectTask(StartTyphonWindRings);
                    message = NewEffectMessage(7);
                    message->angle = 3;
                    message->data = typhon_textures;
                    PlayEffectSound(34, 64, 538, 539, 540);
                }
            } else {
                frame -= 50;
                if (frame < 10) {
                } else {
                    frame -= 10;
                    if (frame < 10) {
                        if (frame == 9) {
                            message = NewEffectMessage(1);
                            message->x = 0;
                            message->y = -20000;
                            message->z = typhon_scene_matrix.t[2];
                            message->angle = typhon_scene_turn.vy + 0x800;
                            StartEffectTask(ShowTyphon);
                        }
                    } else {
                        frame -= 10;
                        if (frame < 15) {
                            if (!frame) {
                                part = &effect_tasks[StartEffectTask(DrawTyphonEyes)];
                                part->place = typhon_first_eye_place;
                                part->step = typhon_second_eye_place;
                            }
                        } else {
                            frame -= 15;
                            if (frame < 30) {
                            } else {
                                frame -= 30;
                                if (frame < 35) {
                                    if (!frame) {
                                        PlayEffectSound(34, 64, 541, 542, 543);
                                    }
                                    if (frame == 34) {
                                        PrepareTyphonGroundPicture();
                                    }
                                } else {
                                    frame -= 35;
                                    if (frame < 15) {
                                        if (!frame) {
                                            StartEffectTask(StartTyphonBreath);
                                        }
                                    } else {
                                        frame -= 15;
                                        if (frame < 30) {
                                            if (!frame) {
                                                part = &effect_tasks[StartEffectTask(RunTyphonFunnel)];
                                                part->place.vx = rand() & 0xFFF;
                                                part->place.vy = rand() & 0xFFF;
                                                part->place.vz = rand() & 0xFFF;
                                                part->step.vx = part->step.vy = part->step.vz = 0;
                                                StartEffectTask(StartTyphonShards);
                                            }
                                        } else {
                                            frame -= 30;
                                            if (frame < 20) {
                                            } else {
                                                frame -= 20;
                                                if (frame < 30) {
                                                } else {
                                                    frame -= 30;
                                                    if (frame < 35) {
                                                        if (frame == 34) {
                                                            WaitForEffectLoad();
                                                            EffectTexturesLoad(typhon_textures, 0, 0, 0);
                                                            StartEffectTask(TurnTyphonWorldOver);
                                                        }
                                                        if (frame == 30) {
                                                            StartEffectTask(FlashTyphonWhite);
                                                            PlayEffectSound(34, 64, 544, 545, 546);
                                                        }
                                                    } else {
                                                        frame -= 35;
                                                        if (frame < 25) {
                                                            if (!frame) {
                                                                StartEffectTask(DrawTyphonSky);
                                                            }
                                                            if (frame == 23) {
                                                                NewEffectMessage(2);
                                                            }
                                                        } else {
                                                            frame -= 25;
                                                            if (frame < 45) {
                                                                if (!frame) {
                                                                    StartEffectTask(StartTyphonGroundPieces);
                                                                    StartEffectTask(DrawTyphonHoles);
                                                                    StartEffectTask(DrawTyphonBackdrop);
                                                                    PlayEffectSound(34, 64, 547, 548, 549);
                                                                }
                                                                if (frame == 10 && hitTargetMask) {
                                                                    ForEachTarget(hitTargetMask, 0, 2, StartTyphonTargetFall);
                                                                }
                                                            } else {
                                                                frame -= 45;
                                                                if (frame < 50) {
                                                                    if (frame == 25) {
                                                                        StartTyphonWhite(15);
                                                                    }
                                                                    if (frame == 49) {
                                                                        for (i = 0; i < ACTOR_COUNT; i++) {
                                                                            if (typhon_targets >> i & 1) {
                                                                                battleModels[i].place.vy = typhon_actor_heights[i];
                                                                            }
                                                                        }
                                                                        stage_fade_level = 0;
                                                                        stage_hide_flags &= 0xFF - HIDE_GROUND;
                                                                    }
                                                                } else {
                                                                    EndTyphonWhite(5);
                                                                    if (~hitTargetMask & typhon_targets) {
                                                                        for (i = 0; i < ACTOR_COUNT; i++) {
                                                                            if ((~hitTargetMask & typhon_targets) >> i & 1) {
                                                                                ShowTargetHit(i);
                                                                            }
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
 * @routine m_tupon 801B64C8 StartTyphonScene
 * WHAT IT DOES: Sets the summon up: its textures, its place, its pieces, its timetable and its camera.
 * HOW: The scene lies 7000 before the middle of the targets and is turned round when they are on the far side of the caster. The heights of all
 *      actors are kept, as the targets will fall. The last two commands of the camera's script take their number of frames from a variable that is
 *      set here: 15 when not every target is to fall, else 0. So the camera stays a little longer at the end when somebody is left standing.
 * Entry: the targets, one bit for each actor; the caster. Exit: the matrix of the scene, and the running tasks.
 */
void StartTyphonScene(s32 targets, s32 caster)
{
    s32 i;
    SVECTOR center;

    EffectTexturesLoad(typhon_textures, 0, 0, 0);
    GetTargetsCentre(typhon_targets = targets, &center);
    if (center.vz < battleModels[caster].place.vz) {
        typhon_scene_turn.vy = 0x800;
        typhon_scene_matrix.t[2] = center.vz + SCENE_DISTANCE;
    } else {
        typhon_scene_matrix.t[2] = center.vz - SCENE_DISTANCE;
    }
    RotMatrixYXZ(&typhon_scene_turn, &typhon_scene_matrix);
    for (i = 0; i < ACTOR_COUNT; i++) {
        typhon_actor_heights[i] = battleModels[i].place.vy;
    }
    ClearTyphonPieces();
    StartEffectTask(RunTyphonPieces);
    if (~hitTargetMask & typhon_targets) {
        typhon_camera_last_hold = 15;
    } else {
        typhon_camera_last_hold = 0;
    }
    CameraScriptStart(typhon_camera_script, &typhon_scene_matrix, caster);
    StartEffectTask(RunTyphonScene);
    stage_hide_flags |= HIDE_RAIN;
}

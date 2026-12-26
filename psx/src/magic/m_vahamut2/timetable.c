/* The timetable of the summon Neo Bahamut, and its start. */
#include "neo_bahamut.h"

extern s16 stage_fade_level;
extern s16 first_camera_script[];
extern s16 second_camera_script[];

/*
 * @routine m_vahamut2 801B7610 RunNeoBahamutSummon
 * WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
 * HOW: The frames are counted in sections, each taking its length from the count. A picture of the ground is made, lightning flashes round a piece
 *      of it and the stage goes dark; the piece is torn out with the targets on it and climbs through clouds that part. Over the sea of clouds
 *      the summon rises, light gathers at its mouth, and the breath blows the piece of ground up. The stage comes back, and stones and targets
 *      fall down on it. New textures are loaded behind the white in between. Then all targets are hit. In every frame it also works out the
 *      view of the summon's own space.
 * Entry: nothing; the running task counts the frames. Exit: the matrix neo_bahamut_view, the tasks it starts.
 */
void RunNeoBahamutSummon(void)
{
    MovingEffectTask *task;
    MovingEffectTask *clouds;
    EffectMessage *message;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &neo_bahamut_space, &neo_bahamut_view);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 5) {
            if (!frame) {
                stage_fade_level = 0;
            }
            if (frame == 4) {
                PrepareNeoBahamutGroundPictures();
            }
        } else {
            frame -= 5;
            if (frame < 10) {
                if (!frame) {
                    StartEffectTask(StartNeoBahamutLightning);
                    message = NewEffectMessage(7);
                    message->angle = 5;
                    message->textures = (u8 *)neo_bahamut_textures;
                    StartNeoBahamutShake(50, 0, 20, 0);
                }
                if (frame == 5) {
                    stage_colour_red = 0;
                    stage_colour_green = 0;
                    stage_colour_blue = 0;
                    FadeStageBrightness(0x800, 25);
                }
                if (!frame) {
                    PlayEffectSound(34, 64, 648, 649, 650);
                }
            } else {
                frame -= 10;
                if (frame < 10) {
                    if (frame == 9) {
                        ForEachTarget(0x3F0, 0, 0, StartNeoBahamutTargetRide);
                        ToggleNeoBahamutTargetShadows();
                    }
                } else {
                    frame -= 10;
                    if (frame < 25) {
                        if (!frame) {
                            StartEffectTask(RunNeoBahamutGroundBlock);
                            StartEffectTask(StartNeoBahamutDust);
                            StartEffectTask(StartNeoBahamutCrumblingStones);
                            StartNeoBahamutShake(100, 0, 45, 0);
                        }
                    } else {
                        frame -= 25;
                        if (frame < 20) {
                            if (frame == 18) {
                                WaitForEffectLoad();
                                EffectTexturesLoad((u8 *)neo_bahamut_textures, 0, 0, 0);
                                stage_hide_flags |= HIDE_STAGE;
                            }
                        } else {
                            frame -= 20;
                            if (frame < 100) {
                                if (!frame) {
                                    StartEffectTask(RunNeoBahamutFirstClouds);
                                    StartEffectTask(RunNeoBahamutSkyMask);
                                    message = NewEffectMessage(7);
                                    message->angle = 6;
                                    message->textures = (u8 *)neo_bahamut_textures;
                                }
                                if (frame == 15) {
                                    clouds = &effect_tasks[StartEffectTask(RunNeoBahamutPartingClouds)];
                                    clouds->place.vx = 9600;
                                    clouds->place.vy = SKY_LEVEL;
                                    clouds->place.vz = 0;
                                    clouds->step.vx = clouds->step.vy = clouds->step.vz = 0;
                                    clouds->valueD = 0x1F00;
                                }
                                if (frame == 30) {
                                    StartEffectTask(StartNeoBahamutLightLines);
                                }
                                if (frame == 80) {
                                    FadeScreenToWhite(10);
                                }
                                if (frame == 90) {
                                    stage_fade_level = 0;
                                    stage_hide_flags |= HIDE_STAGE;
                                }
                                if (frame == 98) {
                                    WaitForEffectLoad();
                                    EffectTexturesLoad((u8 *)ARCHIVE_PART(neo_bahamut_textures, 1), 0, 0, 0);
                                    EffectTexturesLoad((u8 *)ARCHIVE_PART(neo_bahamut_textures, 2), 0, 0, 0);
                                }
                            } else {
                                frame -= 100;
                                if (frame < 55) {
                                    if (!frame) {
                                        FadeScreenFromWhite(15);
                                        StartEffectTask(RunNeoBahamutCloudSea);
                                        StartEffectTask(RunNeoBahamutSky);
                                        PlayEffectSound(34, 64, 651, 652, 653);
                                    }
                                } else {
                                    frame -= 55;
                                    if (frame < 163) {
                                    } else {
                                        frame -= 163;
                                        if (frame < 42) {
                                            if (!frame) {
                                                StartEffectTask(StartNeoBahamutGatheringLights);
                                                StartEffectTask(RunNeoBahamutBreathGlow);
                                                StartEffectTask(StartNeoBahamutBlueRays);
                                                PlayEffectSound(34, 64, 654, 655, 656);
                                            }
                                        } else {
                                            frame -= 42;
                                            if (frame < 15) {
                                                if (!frame) {
                                                    StartEffectTask(RunNeoBahamutBreath);
                                                }
                                            } else {
                                                frame -= 15;
                                                if (frame < 45) {
                                                    if (!frame) {
                                                        StartEffectTask(StartNeoBahamutBlownStones);
                                                    }
                                                } else {
                                                    frame -= 45;
                                                    if (frame < 30) {
                                                    } else {
                                                        frame -= 30;
                                                        if (frame < 40) {
                                                            if (!frame) {
                                                                StartEffectTask(RunNeoBahamutFlash);
                                                                StartEffectTask(StartNeoBahamutFallingStones);
                                                                StartEffectTask(StartNeoBahamutYellowRays);
                                                            }
                                                            if (frame == 20) {
                                                                FadeScreenToWhite(10);
                                                            }
                                                            if (frame == 39) {
                                                                stage_hide_flags &= 0xFF - HIDE_STAGE;
                                                                ToggleNeoBahamutTargetShadows();
                                                            }
                                                            if (!frame) {
                                                                PlayEffectSound(34, 64, 657, 658, 659);
                                                            }
                                                        } else {
                                                            frame -= 40;
                                                            if (frame < 1) {
                                                                if (!frame) {
                                                                    FadeScreenFromWhite(10);
                                                                }
                                                            } else {
                                                                MagicNothing(DISPLAY_FLAGS(FIRST_ENEMY));
                                                                for (i = 0; i < TARGETS; i++) {
                                                                    if (neo_bahamut_targets >> i & 1) {
                                                                        ShowTargetHit(i);
                                                                    }
                                                                }
                                                                stage_hide_flags = 0;
                                                                task->state = -1;
                                                                return;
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
 * @routine m_vahamut2 801B7C4C SetUpNeoBahamutScene
 * WHAT IT DOES: Starts the summon.
 * HOW: Loads its textures and makes its own space, which lies at the middle of the targets and is turned round when they stand behind the summoner. A
 *      second space is made for the breath, which points a little down from the mouth. Then the flight, one of two camera scripts and the timetable
 *      are started, and the rain is hidden.
 * Entry: the targets as bits, the summoner. Exit: nothing.
 */
void SetUpNeoBahamutScene(s32 targets, s32 actor)
{
    SVECTOR center;

    EffectTexturesLoad((u8 *)neo_bahamut_textures, 0, 0, 0);
    GetTargetsCentre(neo_bahamut_targets = targets, &center);
    if (center.vz < battleModels[actor].z) {
        neo_bahamut_turn.vy = 0x800;
    }
    RotMatrixYXZ(&neo_bahamut_turn, &neo_bahamut_space);
    neo_bahamut_space.t[2] = center.vz;
    center.vx = -21;
    center.vy = center.vz = 0;
    RotMatrixYXZ(&center, &breath_space);
    breath_space.t[0] = neo_bahamut_mouth.vx;
    breath_space.t[1] = neo_bahamut_mouth.vy;
    breath_space.t[2] = neo_bahamut_mouth.vz;
    StartEffectTask(MoveNeoBahamut);
    if (rand() & 0x100) {
        CameraScriptStart(first_camera_script, &neo_bahamut_space, actor);
    } else {
        CameraScriptStart(second_camera_script, &neo_bahamut_space, actor);
    }
    StartEffectTask(RunNeoBahamutSummon);
    stage_hide_flags |= HIDE_RAIN;
    MagicNothing(DISPLAY_FLAGS(FIRST_ENEMY));
}

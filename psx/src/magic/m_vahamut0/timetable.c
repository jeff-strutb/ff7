/* The timetable of the summon Bahamut ZERO. */
#include "bahamut_zero.h"

extern s16 stage_fade_level;
extern u8 bahamut_zero_kept_display_flags[TARGETS];

/*
 * @routine m_vahamut0 801B6AE0 LeadBahamutZeroSummon
 * WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
 * HOW: The frames are counted in sections, each taking its length from the count. Behind a white screen the stage is hidden and the enemies'
 *      animations are halted; space opens and the view turns round the Earth; the sun comes out; light gathers, the breath goes down and strikes the
 *      Earth; the sky bursts open; the stage comes back for ten frames, then the blast covers it. New textures are loaded behind the white in
 *      between. Then all targets are hit. In every frame it also works out the view of the summon's own space.
 * Entry: nothing; the running task counts the frames. Exit: the matrix bahamut_zero_view, the tasks it starts.
 */
void LeadBahamutZeroSummon(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    EffectMessage *message;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &bahamut_zero_space, &bahamut_zero_view);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 5) {
        } else {
            frame -= 5;
            if (frame < 30) {
                if (!frame) {
                    message = NewEffectMessage(7);
                    message->angle = 7;
                    message->textures = (u8 *)bahamut_zero_archive;
                }
                if (frame == 28) {
                    WaitForEffectLoad();
                    ImageQueueLoad((RECT *)ARCHIVE_PART(bahamut_zero_archive, 1), ARCHIVE_PART(bahamut_zero_archive, 1) + 2);
                    ImageQueueLoad((RECT *)ARCHIVE_PART(bahamut_zero_archive, 2), ARCHIVE_PART(bahamut_zero_archive, 2) + 2);
                    ImageQueueLoad((RECT *)ARCHIVE_PART(bahamut_zero_archive, 3), ARCHIVE_PART(bahamut_zero_archive, 3) + 2);
                }
                if (!frame) {
                    FadeScreenToWhite(25);
                }
                if (frame == 29) {
                    stage_hide_flags |= HIDE_STAGE;
                    for (i = FIRST_ENEMY; i < TARGETS; i++) {
                        bahamut_zero_kept_display_flags[i] = DISPLAY_FLAGS(i);
                        DISPLAY_FLAGS(i) |= SHOW_HALTED;
                    }
                }
                if (!frame) {
                    PlayEffectSound(34, 64, 674, 675, 676);
                }
            } else {
                frame -= 30;
                if (frame < 20) {
                    if (frame == 5) {
                        FadeScreenFromWhite(15);
                    }
                    if (!frame) {
                        made = &effect_tasks[StartEffectTask(DrawBahamutZeroEarthTask)];
                        made->place.vx = made->place.vy = made->place.vz = 0;
                        made->step.vx = made->step.vy = made->step.vz = 0;
                        StartEffectTask(DrawBahamutZeroStarsTask);
                        StartEffectTask(DrawBahamutZeroNebulaeTask);
                    }
                } else {
                    frame -= 20;
                    if (frame < 180) {
                        RollBahamutZeroView(frame);
                    } else {
                        frame -= 180;
                        if (frame < 30) {
                            if (!frame) {
                                StartEffectTask(StartBahamutZeroSunTask);
                            }
                            if (frame == 5) {
                                PlayEffectSound(34, 64, 677, 678, 679);
                            }
                        } else {
                            frame -= 30;
                            if (frame < 15) {
                            } else {
                                frame -= 15;
                                if (frame < 10) {
                                } else {
                                    frame -= 10;
                                    if (frame < 15) {
                                    } else {
                                        frame -= 15;
                                        if (frame < 20) {
                                        } else {
                                            frame -= 20;
                                            if (frame < 20) {
                                            } else {
                                                frame -= 20;
                                                if (frame < 20) {
                                                } else {
                                                    frame -= 20;
                                                    if (frame < 30) {
                                                    } else {
                                                        frame -= 30;
                                                        if (frame < 30) {
                                                            if (!frame) {
                                                                StartEffectTask(StartBahamutZeroGatherRaysTask);
                                                                StartEffectTask(DrawBahamutZeroGatherGlowTask);
                                                            }
                                                        } else {
                                                            frame -= 30;
                                                            if (frame < 15) {
                                                            } else {
                                                                frame -= 15;
                                                                if (frame < 90) {
                                                                    if (!frame) {
                                                                        StartEffectTask(StartBahamutZeroBreathRingsTask);
                                                                        StartEffectTask(DrawBahamutZeroBreathBallTask);
                                                                        StartEffectTask(StartBahamutZeroBreathStreaksTask);
                                                                    }
                                                                    if (frame == 75) {
                                                                        StartEffectTask(DrawBahamutZeroBreathTask);
                                                                    }
                                                                    if (!frame) {
                                                                        PlayEffectSound(34, 64, 680, 681, 682);
                                                                    }
                                                                } else {
                                                                    frame -= 90;
                                                                    if (frame < 55) {
                                                                        if (frame == 15) {
                                                                            StartEffectTask(DrawBahamutZeroFirstImpactTask);
                                                                        }
                                                                        if (frame == 15) {
                                                                            StartEffectTask(DrawBahamutZeroSecondImpactTask);
                                                                        }
                                                                        if (frame == 35) {
                                                                            message = NewEffectMessage(7);
                                                                            message->angle = 8;
                                                                            message->textures = (u8 *)bahamut_zero_sky_archive;
                                                                        }
                                                                        if (frame == 46) {
                                                                            FadeScreenToWhite(6);
                                                                        }
                                                                        if (frame == 52) {
                                                                            WaitForEffectLoad();
                                                                            EffectTexturesLoad((u8 *)ARCHIVE_PART(bahamut_zero_sky_archive, 1), 0, 0, 0);
                                                                        }
                                                                    } else {
                                                                        frame -= 55;
                                                                        if (frame < 70) {
                                                                            if (!frame) {
                                                                                message = NewEffectMessage(7);
                                                                                message->angle = 9;
                                                                                message->textures = (u8 *)bahamut_zero_archive;
                                                                            }
                                                                            if (!frame) {
                                                                                FadeScreenFromWhite(6);
                                                                            }
                                                                            if (!frame) {
                                                                                StartEffectTask(DrawBahamutZeroSkyTask);
                                                                                StartEffectTask(BlackenBahamutZeroViewTask);
                                                                                StartEffectTask(DrawBahamutZeroSkyGlintTask);
                                                                            }
                                                                            if (frame == 25) {
                                                                                StartEffectTask(DrawBahamutZeroSkyGlowTask);
                                                                            }
                                                                            if (frame == 55) {
                                                                                WaitForEffectLoad();
                                                                                EffectTexturesLoad((u8 *)ARCHIVE_PART(bahamut_zero_archive, 1), 0, 0, 0);
                                                                            }
                                                                            if (frame == 57) {
                                                                                message = NewEffectMessage(7);
                                                                                message->angle = 10;
                                                                                message->textures = (u8 *)bahamut_zero_archive;
                                                                            }
                                                                            if (frame == 10) {
                                                                                PlayEffectSound(34, 64, 683, 684, 685);
                                                                            }
                                                                        } else {
                                                                            frame -= 70;
                                                                            if (frame < 10) {
                                                                                if (!frame) {
                                                                                    stage_hide_flags &= 0xFF - HIDE_STAGE;
                                                                                    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
                                                                                    stage_fade_level = 0;
                                                                                    FadeStageBrightness(0x1000, 10);
                                                                                }
                                                                                if (!frame) {
                                                                                    for (i = FIRST_ENEMY; i < TARGETS; i++) {
                                                                                        DISPLAY_FLAGS(i) = bahamut_zero_kept_display_flags[i];
                                                                                    }
                                                                                }
                                                                                if (!frame) {
                                                                                    WaitForEffectLoad();
                                                                                    EffectTexturesLoad((u8 *)ARCHIVE_PART(bahamut_zero_archive, 5), 0, 0, 0);
                                                                                }
                                                                                if (frame == 9) {
                                                                                    stage_hide_flags |= HIDE_STAGE;
                                                                                }
                                                                            } else {
                                                                                frame -= 10;
                                                                                if (frame < 90) {
                                                                                    if (!frame) {
                                                                                        sparks = (Spark *)ARCHIVE_PART(bahamut_zero_archive, 5);
                                                                                        ClearBahamutZeroSparks();
                                                                                        StartEffectTask(DrawBahamutZeroStrikeTask);
                                                                                        StartEffectTask(StartBahamutZeroBombsTask);
                                                                                        StartEffectTask(RunBahamutZeroSparksTask);
                                                                                    }
                                                                                    if (frame == 1) {
                                                                                        StartEffectTask(DrawBahamutZeroBlastGlowTask);
                                                                                    }
                                                                                    if (frame == 1) {
                                                                                        StartEffectTask(DrawBahamutZeroBlastShellTask);
                                                                                    }
                                                                                    if (frame == 1) {
                                                                                        StartEffectTask(DrawBahamutZeroBlastTask);
                                                                                    }
                                                                                    if (frame == 1) {
                                                                                        StartEffectTask(StartBahamutZeroBlastRingsTask);
                                                                                    }
                                                                                    if (frame == 1) {
                                                                                        StartEffectTask(StartBahamutZeroBlastLinesTask);
                                                                                    }
                                                                                    if (frame == 60) {
                                                                                        FadeScreenToWhite(15);
                                                                                    }
                                                                                    if (!frame) {
                                                                                        PlayEffectSound(34, 64, 686, 687, 688);
                                                                                    }
                                                                                } else {
                                                                                    FadeScreenFromWhite(15);
                                                                                    stage_hide_flags &= 0xFF - HIDE_STAGE;
                                                                                    stage_fade_level = 0;
                                                                                    for (i = 0; i < TARGETS; i++) {
                                                                                        if (bahamut_zero_targets >> i & 1) {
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

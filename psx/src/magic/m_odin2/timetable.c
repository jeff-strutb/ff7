/* Odin's cut with the sword as a whole: its start, its timetable, and the flash of each stroke. */
#include "sword.h"

#define KEPT_COLOURS 0x800              /* 256 by 8 */
#define ALPHA 0x8000

/* A command that copies a part of the picture memory. */
typedef struct {
    u32 tag;                    /* 00 */
    u32 code[2];                /* 04 */
    s16 fromX, fromY;           /* 0C */
    s16 toX, toY;               /* 10 */
    s16 width, height;          /* 14 */
} PictureMove;

extern u8 odin_sword_textures[];
extern s16 odin_sword_camera_script_1[];
extern s16 odin_sword_camera_script_2[];
extern RECT odin_sword_palette_source;
extern RECT odin_sword_palette_target;
extern PictureMove odin_sword_palette_move;
extern u16 odin_sword_kept_palettes[KEPT_COLOURS];
extern s16 odin_sword_script_frames;

extern void SetPictureMove(PictureMove *move);
extern void ImageQueueLoad(RECT *area, void *from);
extern void ImageQueueStore(RECT *area, void *to);
extern s32 CountTargets(s32 targets);
extern void StartOdinSwordCamera(s16 *script, MATRIX *parentMatrix, s32 actor);

/*
 * @routine m_odin2 801B4434 ToggleOdinSwordTargetsHeld
 * WHAT IT DOES: Makes the bodies of all targets stand still, or lets them move again.
 * HOW: Turns the flag for it round.
 * Entry: nothing. Exit: the flags of the targets' looks.
 */
void ToggleOdinSwordTargetsHeld(void)
{
    s32 i;

    for (i = 0; i < TARGETS; i++) {
        if (odin_sword_targets >> i & 1) {
            actorLooks[i].flags ^= LOOK_PARTS_STILL;
        }
    }
}

/*
 * @routine m_odin2 801B4B98 InvertOdinSwordPalettes
 * WHAT IT DOES: Turns the palettes kept from the video RAM into grey ones, with light and dark changed over.
 * HOW: The grey of a colour is three eighths of red, four of green and one of blue. A colour that gets no grey stays black, or becomes white when
 *      it is half clear.
 * Entry: nothing. Exit: the kept palettes.
 */
void InvertOdinSwordPalettes(void)
{
    u16 alpha;
    u16 red;
    u16 green;
    u16 blue;
    u16 grey;
    s32 i;

    for (i = 0; i < KEPT_COLOURS; i++) {
        alpha = odin_sword_kept_palettes[i] & ALPHA;
        red = odin_sword_kept_palettes[i] & 0x1F;
        green = odin_sword_kept_palettes[i] >> 5 & 0x1F;
        blue = odin_sword_kept_palettes[i] >> 10 & 0x1F;
        grey = (red * 3 + green * 4 + blue + 4) / 8;
        if (grey) {
            grey = 31 - grey;
        } else if (alpha) {
            grey = 31;
        }
        odin_sword_kept_palettes[i] = alpha | grey << 10 | grey << 5 | grey;
    }
}

/*
 * @routine m_odin2 801B4C38 FlashOdinSwordStroke
 * WHAT IT DOES: The flash of one stroke, six frames long.
 * HOW: The stage goes to a grey and the video RAM gets the grey palettes in the place of the actors' ones; after six frames the stage is half dark
 *      again and the right palettes come back.
 * Entry: nothing; the running task counts the frames. Exit: the colour of the stage, a command behind all else.
 */
void FlashOdinSwordStroke(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            stage_colour_red = 128;
            stage_colour_green = 128;
            stage_colour_blue = 128;
            stage_fade_level = 0x1000;
            SetPictureMove(&odin_sword_palette_move);
            odin_sword_palette_move.toX = 320;
            odin_sword_palette_move.toY = 504;
            odin_sword_palette_move.width = 256;
            odin_sword_palette_move.height = 8;
            odin_sword_palette_move.fromX = 768;
            odin_sword_palette_move.fromY = 8;
            AddPrim(&battle_frame->behind, &odin_sword_palette_move);
        } else if (task->frame == 6) {
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
            stage_fade_level = 0x800;
            SetPictureMove(&odin_sword_palette_move);
            odin_sword_palette_move.toX = 320;
            odin_sword_palette_move.toY = 504;
            odin_sword_palette_move.width = 256;
            odin_sword_palette_move.height = 8;
            odin_sword_palette_move.fromX = 768;
            odin_sword_palette_move.fromY = 0;
            AddPrim(&battle_frame->behind, &odin_sword_palette_move);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_odin2 801B4DD4 RunOdinSwordScene
 * WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
 * HOW: The frames are counted in sections, each taking its length from the count. The stage goes dark and a copy of the actors' palettes is made.
 *      Clouds and the moon are seen, then the rock with its mist. The stage comes back, and the palettes and their grey form are sent into the
 *      video RAM. Three strokes of the sword follow, each with a flash in which the targets stand still, and then the targets are cut one by one.
 *      In every frame it also works out the view of the summon's own space.
 * Entry: nothing; the running task counts the frames. Exit: the matrix odin_sword_view_matrix, the tasks it starts.
 */
void RunOdinSwordScene(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &odin_sword_summon_matrix, &odin_sword_view_matrix);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 10) {
            if (!frame) {
                stage_colour_red = 0;
                stage_colour_green = 0;
                stage_colour_blue = 0;
                FadeStageBrightness(0x1000, 10);
                ImageQueueStore(&odin_sword_palette_source, odin_sword_kept_palettes);
            }
            if (frame == 9) {
                stage_hide_flags |= HIDE_STAGE | HIDE_RAIN;
            }
        } else {
            frame -= 10;
            if (frame < 50) {
                if (!frame) {
                    made = &effect_tasks[StartEffectTask(DrawOdinSwordSky)];
                    made->place.vx = 0;
                    made->place.vy = 0;
                    made->place.vz = -5000;
                    made = &effect_tasks[StartEffectTask(DrawOdinSwordMoon)];
                    made->place.vx = 0;
                    made->place.vy = 0;
                    made->place.vz = -5000;
                }
                if (!frame) {
                    PlayEffectSound(34, 64, 569, 570, 571);
                }
            } else {
                frame -= 50;
                if (frame < 25) {
                } else {
                    frame -= 25;
                    if (frame < 40) {
                        if (!frame) {
                            StartEffectTask(DrawOdinSwordRock);
                            made = &effect_tasks[StartEffectTask(DrawOdinSwordMist)];
                            made->place.vx = 0;
                            made->place.vy = -70;
                            made->place.vz = -904;
                        }
                    } else {
                        frame -= 40;
                        if (frame < 20) {
                        } else {
                            frame -= 20;
                            if (frame < 25) {
                                if (!frame) {
                                    PlayEffectSound(34, 64, 572, 573, 574);
                                }
                            } else {
                                frame -= 25;
                                if (frame < 35) {
                                    if (!frame) {
                                        stage_hide_flags &= 0xF0;
                                        FadeStageBrightness(0, 35);
                                        ImageQueueLoad(&odin_sword_palette_target, odin_sword_kept_palettes);
                                    }
                                    if (frame == 5) {
                                        InvertOdinSwordPalettes();
                                        odin_sword_palette_target.y += odin_sword_palette_target.h;
                                        ImageQueueLoad(&odin_sword_palette_target, odin_sword_kept_palettes);
                                    }
                                } else {
                                    frame -= 35;
                                    if (frame < 25) {
                                        if (frame == 18) {
                                            StartEffectTask(FlashOdinSwordStroke);
                                            ToggleOdinSwordTargetsHeld();
                                        }
                                        if (frame == 24) {
                                            ToggleOdinSwordTargetsHeld();
                                        }
                                        if (frame == 10) {
                                            PlayEffectSound(34, 64, 583, 584, 585);
                                        }
                                    } else {
                                        frame -= 25;
                                        if (frame < 15) {
                                            if (frame == 8) {
                                                StartEffectTask(FlashOdinSwordStroke);
                                                ToggleOdinSwordTargetsHeld();
                                            }
                                            if (frame == 14) {
                                                ToggleOdinSwordTargetsHeld();
                                            }
                                            if (!frame) {
                                                PlayEffectSound(34, 64, 583, 584, 585);
                                            }
                                        } else {
                                            frame -= 15;
                                            if (frame < 15) {
                                                if (frame == 8) {
                                                    StartEffectTask(FlashOdinSwordStroke);
                                                    ToggleOdinSwordTargetsHeld();
                                                }
                                                if (frame == 14) {
                                                    stage_colour_red = 0;
                                                    stage_colour_green = 0;
                                                    stage_colour_blue = 0;
                                                    stage_fade_level = 0x800;
                                                    made = &effect_tasks[StartEffectTask(CutOdinSwordTargets)];
                                                    made->state = 0;
                                                    ToggleOdinSwordTargetsHeld();
                                                }
                                                if (!frame) {
                                                    PlayEffectSound(34, 64, 583, 584, 585);
                                                }
                                            } else {
                                                frame -= 15;
                                                if (frame < 0) {
                                                } else {
                                                    if (frame < odin_sword_cut_frames) {
                                                        if (frame == odin_sword_cut_frames - 1) {
                                                            stage_fade_level = 0;
                                                        }
                                                    } else {
                                                        frame -= odin_sword_cut_frames;
                                                        if (frame < 15) {
                                                            if (!frame) {
                                                                PlayEffectSound(34, 64, 586, 587, 588);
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
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_odin2 801B5264 StartOdinSwordScene
 * WHAT IT DOES: Starts the summon Odin who cuts all enemies with his sword.
 * HOW: Each target gets 15 frames for its cut. The summon's space is laid 5000 before the middle of the targets, on the side of the actor who calls
 *      him. The timetable and the rider start, and one of two camera scripts is taken by chance.
 * Entry: the targets as a set of bits, the actor who summons. Exit: nothing.
 */
void StartOdinSwordScene(s32 targets, s32 actor)
{
    SVECTOR center;
    MovingEffectTask *made;

    EffectTexturesLoad(odin_sword_textures, 0, 0, 0);
    odin_sword_cut_frames = CountTargets(targets) * FRAMES_A_TARGET;
    odin_sword_script_frames = odin_sword_cut_frames;
    GetTargetsCentre(odin_sword_targets = targets, &center);
    if (center.vz > battleModels[actor].z) {
        odin_sword_summon_matrix.t[2] = center.vz - 5000;
    } else {
        odin_sword_summon_turn.vy = 0x800;
        odin_sword_summon_matrix.t[2] = center.vz + 5000;
    }
    RotMatrixYXZ(&odin_sword_summon_turn, &odin_sword_summon_matrix);
    made = &effect_tasks[StartEffectTask(RunOdinSwordScene)];
    made->state = 0;
    StartEffectTask(MoveOdinSwordRider);
    if (rand() & 0x100) {
        StartOdinSwordCamera(odin_sword_camera_script_1, &odin_sword_summon_matrix, actor);
    } else {
        StartOdinSwordCamera(odin_sword_camera_script_2, &odin_sword_summon_matrix, actor);
    }
}

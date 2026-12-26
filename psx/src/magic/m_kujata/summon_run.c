/* The summon Kjata: its course from the first frame to the last. */
#include "kjata.h"

#define TARGETS 10
#define LATE_TEXTURES 2                 /* how many textures come in after the shell has burst */

extern s32 kjata_camera_script_a[];
extern s32 kjata_camera_script_b[];
extern ModelDrawRequest still_model_request;
extern MATRIX still_model_place;
extern MATRIX *still_model_view;
extern CVECTOR stage_shell_colour;
extern CVECTOR stage_gathering_colour;
extern CVECTOR stage_jump_colour;
extern SVECTOR kjata_place;
extern PlaceWork *kjata_place_work;
extern s32 summon_targets;

extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
extern void StartKjataCameraScript(s32 *script, MATRIX *parent, s32 actor);
extern void StartKjataWaveRider(s32 target);
extern void StartKjataShake(s32 height, s32 framesIn, s32 framesFull, s32 framesOut);

/*
 * @routine m_kujata 801B811C FlashKjataScreenWhite
 * WHAT IT DOES: Makes the screen white when the summon begins and brings it back from frame 12 on.
 * HOW: Counts its own frames from 0. In frame 0 it has the white come up over 7 frames, in frame 12 it has it go
 *      again over 10 and ends. Nothing happens while the battle is paused.
 * Entry: nothing. Exit: the task ends itself.
 */
void FlashKjataScreenWhite(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    if (!task->frame) {
        FadeScreenToWhite(7);
    }
    if (task->frame == 12) {
        FadeScreenFromWhite(10);
        task->state = -1;
    }
    task->frame++;
}

/*
 * @routine m_kujata 801B81A8 RunKjataStillModel
 * WHAT IT DOES: Draws one still model for 105 frames while Kjata is there.
 * HOW: It has a place of its own in the order, after the list of depths.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataStillModel(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    CompMatrix(&summon_view, &still_model_place, still_model_view);
    SetRotMatrix(still_model_view);
    SetTransMatrix(still_model_view);
    battle_packet_pointer = DrawEffectModel(&still_model_request, (u32 *)&battle_frame->layers[8], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 105) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kujata 801B8280 RunKjataSummon
 * WHAT IT DOES: Runs the summon: starts every part of it at its frame.
 * HOW: The frames are counted off span by span: the stage darkens (5), lightning (10 and 35), the shell comes together
 *      and stands (30), bursts (20), a pause (20), its lights are drawn in (15), the ground glows (30), lights jump to the
 *      summon's place (25), more textures come in (25), circles (15), Kjata stands there (30), the ground goes in waves
 *      (45), the targets are hit (30).
 * Entry: nothing. Exit: the battle is told of the summon's place and of its end; the task ends itself.
 */
void RunKjataSummon(void)
{
    ShownEffectTask *task;
    ShownEffectTask *started;
    EffectMessage *message;
    s32 frame;
    s32 i;

    task = RUNNING_TASK;
    CompMatrix(&battle_camera_matrix, &summon_space, &summon_view);
    if (battle_paused) {
        return;
    }
    frame = task->frame;
    if (frame < 5) {
        if (!frame) {
            stage_colour_red = 64;
            stage_colour_green = 64;
            stage_colour_blue = 0;
            FadeStageBrightness(0xA00, 5);
            StartEffectTask(FlashKjataScreenWhite);
        }
    } else if ((frame -= 5) < 10) {
        if (!frame) {
            started = START_TASK(StartKjataLightning);
            started->state = 10;
            StartEffectTask(RunKjataLightning);
            StartEffectTask(StartKjataFlashes);
        }
        if (frame == 5) {
            PlayEffectSound(34, 64, 623, 624, 625);
        }
    } else if ((frame -= 10) < 35) {
        if (!frame) {
            StartEffectTask(MeasureKjataShell);
        }
    } else if ((frame -= 35) < 30) {
        if (frame == 15) {
            StartKjataStageColour(&stage_shell_colour, 5);
            StartEffectTask(RunKjataShell);
        }
    } else if ((frame -= 30) < 20) {
        if (frame == 10) {
            StartEffectTask(StartKjataRays);
            PlayEffectSound(34, 64, 626, 627, 628);
        }
        if (frame == 15) {
            started = START_TASK(RunKjataShellFlash);
            started->place.vx = 0;
            started->place.vy = -1000;
            started->place.vz = 0;
        }
    } else if ((frame -= 20) < 20) {
    } else if ((frame -= 20) < 15) {
        if (!frame) {
            StartKjataStageColour(&stage_gathering_colour, 5);
            StartEffectTask(RunKjataGatheringLights);
        }
    } else if ((frame -= 15) < 30) {
        if (!frame) {
            started = START_TASK(RunKjataGroundGlow);
            started->place.vx = started->place.vy = started->place.vz = 0;
            started->stepX = started->stepY = started->stepZ = 0;
            StartEffectTask(StartKjataGroundBursts);
            StartEffectTask(StartKjataGlints);
        }
    } else if ((frame -= 30) < 25) {
        if (!frame) {
            StartKjataStageColour(&stage_jump_colour, 5);
            ClearKjataTrailLights();
            StartEffectTask(StartKjataJumpingLights);
        }
        if (frame == 1) {
            StartEffectTask(RunKjataTrailLights);
        }
        if (!frame) {
            message = NewEffectMessage(7);
            message->angle = 4;
            message->data = kjata_textures;
        }
        if (frame == 15) {
            PlayEffectSound(34, 64, 629, 630, 631);
        }
    } else if ((frame -= 25) < 25) {
        if (frame == 24) {
            WaitForEffectLoad();
            for (i = 1; i < LATE_TEXTURES + 1; i++) {
                EffectTexturesLoad((u8 *)&kjata_textures[kjata_textures[i]], 0, 0, 0);
            }
        }
    } else if ((frame -= 25) < 15) {
        if (!frame) {
            StartEffectTask(RunKjataCircle);
            StartEffectTask(StartKjataCircleRays);
        }
        if (frame == 14) {
            message = NewEffectMessage(1);
            SetRotMatrix(&summon_space);
            SetTransMatrix(&summon_space);
            RotTrans(&kjata_place, &kjata_place_work->place, &kjata_place_work->flag);
            message->x = kjata_place_work->place.vx;
            message->y = kjata_place_work->place.vy;
            message->z = kjata_place_work->place.vz;
            message->angle = summon_turn.vy + 0x800;
            battleModels[SUMMON_ACTOR].scale = 0xD00;
        }
    } else if ((frame -= 15) < 30) {
        if (!frame) {
            StartEffectTask(RunKjataStillModel);
            FadeStageBrightness(0, 10);
        }
    } else if ((frame -= 30) < 45) {
        if (!frame) {
            StartEffectTask(RunKjataGroundWave);
            ForEachTarget(0x3F0, 0, 0, StartKjataWaveRider);
        }
        if (frame == 8) {
            StartKjataShake(120, 0, 20, 10);
            PlayEffectSound(34, 64, 632, 633, 634);
        }
    }
    frame -= 45;
    if (frame < 30) {
        if (!frame) {
            for (i = 0; i < TARGETS; i++) {
                if (summon_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (frame == 28) {
            NewEffectMessage(2);
        }
    } else {
        stage_hide_flags = 0;
        task->state = -1;
    }
    task->frame++;
}

/*
 * @routine m_kujata 801B88A4 SetUpKjataScene
 * WHAT IT DOES: Sets the scene for the summon and starts it.
 * HOW: The space of the summon lies level with the middle of the targets; which way it is turned depends on the side the
 *      caller stands on. One of two camera scripts is taken by chance.
 * Entry: the targets, the actor that calls the summon. Exit: summon_space, the space of the summon; summon_targets, the targets;
 *        the stage's bit 8 in stage_hide_flags.
 */
void SetUpKjataScene(s32 targets, s32 actor)
{
    SVECTOR center;

    EffectTexturesLoad((u8 *)kjata_textures, 0, 0, 0);
    summon_targets = targets;
    GetTargetsCentre(summon_targets, &center);
    if (center.vz < battleModels[actor].z) {
        summon_turn.vy = 0x800;
    }
    RotMatrixYXZ(&summon_turn, &summon_space);
    summon_space.t[2] = center.vz;
    shell_normals = (SVECTOR *)kjata_textures;
    shell_piece_ways = shell_normals + SHELL_FACES;
    if (rand() & 0x100) {
        StartKjataCameraScript(kjata_camera_script_a, &summon_space, actor);
    } else {
        StartKjataCameraScript(kjata_camera_script_b, &summon_space, actor);
    }
    StartEffectTask(RunKjataSummon);
    stage_hide_flags |= 8;
}

/* The course of the spell Ultima: a burst of sparks, a light, a white screen, and a tunnel behind it. */
#include "ultima.h"

#define WHITE 0xFFFFFF
#define SPARKS 24                       /* started in one frame */

extern u8 ultima_textures[];
extern s16 ultima_stage_level;
extern s16 ultima_spark_steps_x[];
extern s16 ultima_spark_steps_y[];
extern s16 ultima_spark_steps_z[];
extern MovingEffectTask *ultima_buffer_task;
extern s32 ultima_targets;

extern void UltimaPacketBufferTask(void);
extern POLY_G4 *DrawUltimaWhiteBands(BandWork *work, s32 frame);
extern POLY_G4 *DrawUltimaOpeningBands(BandWork *work, s32 clear);

/*
 * @routine m_altema 801B0850 RunUltimaScreen
 * WHAT IT DOES: Runs the screen: makes it white, hides the stage behind it, opens it on the tunnel and brings the stage back.
 * HOW: The bands get brighter for 32 frames. Then two tunnels start, the larger one the faster, and the stage goes black; the white opens from the
 *      middle. From frame 74 on the stage gets its light back. Every target is hit in frame 78, and frame 84 ends it.
 * Entry: nothing; the running task holds the colours. Exit: the packet pointer moves on; the stage's colour, fade and flags are set.
 */
void RunUltimaScreen(void)
{
    ScreenBandsTask *task;
    TunnelTask *tunnel;
    BandWork *work;
    s32 i;

    task = (ScreenBandsTask *)&effect_tasks[current_effect_task];
    if (task->frame < 32) {
        work = (BandWork *)0x1F800000;
        work->height = 6;
        work->count = 30;
        work->depths = battle_frame->depths;
        work->packet = ultima_packet;
        work->colour = task->level;
        ultima_packet = DrawUltimaWhiteBands(work, task->frame);
    } else {
        work = (BandWork *)0x1F800000;
        work->height = 3;
        work->count = 30;
        work->depths = battle_frame->depths;
        work->packet = ultima_packet;
        work->colour = task->colourStep;
        ultima_packet = DrawUltimaOpeningBands(work, task->frame - 32);
    }
    if (task->frame == 32) {
        tunnel = (TunnelTask *)&effect_tasks[StartEffectTask(RunUltimaTunnel)];
        tunnel->size = 182;
        tunnel->depth = 512;
        tunnel->place = 0;
        tunnel->speed = 10;
        tunnel->length = 263;
        tunnel->last = 1;
        tunnel = (TunnelTask *)&effect_tasks[StartEffectTask(RunUltimaTunnel)];
        tunnel->size = 218;
        tunnel->depth = 552;
        tunnel->place = 0;
        tunnel->speed = 4;
        tunnel->length = 315;
        tunnel->last = 1;
        stage_hide_flags |= 7;
        stage_colour_red.red = stage_colour_red.green = stage_colour_red.blue = 0;
        ultima_stage_level = 0x1000;
    }
    if (task->frame >= 74) {
        if (task->frame == 75) {
            stage_hide_flags &= 0xF8;
        }
        ultima_stage_level = 0x1000 - (task->frame - 74) * 409;
        if (ultima_stage_level < 0) {
            ultima_stage_level = 0;
        }
    }
    if (task->frame >= 84) {
        ultima_stage_level = 0;
        task->state = -1;
    }
    stage_colour_red.level = ultima_stage_level;
    if (!battle_paused) {
        if (task->frame == 78) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & ultima_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame < 32) {
            task->level += 0x80808;
            if (task->level > WHITE) {
                task->level = WHITE;
            }
        } else {
            task->colourStep -= 0x20202;
            if (task->colourStep < 0x10101) {
                task->colourStep = 0x10101;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_altema 801B0BBC RunUltimaBurst
 * WHAT IT DOES: Runs the burst of sparks for three frames and then starts the light and the screen's bands.
 * HOW: 24 sparks in each frame, all from one place far before the camera. Those of the first frame fly as tables say, the
 *      others at random. Turn and size of a spark are random; bit 3 of the size gives the way its pictures run.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunUltimaBurst(void)
{
    MovingEffectTask *task;
    BurstPiece *piece;
    ScreenBandsTask *bands;
    s32 row;
    s32 i;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame < 1) {
            row = task->stepC;
            for (i = 0; i < SPARKS; i++, row++) {
                piece = (BurstPiece *)&effect_tasks[StartEffectTask(RunUltimaSpark)];
                piece->spark.place.vx = 0;
                piece->spark.place.vy = -30;
                piece->spark.place.vz = 0x1000;
                piece->spark.stepX = ultima_spark_steps_x[row] << 1;
                piece->spark.stepY = ultima_spark_steps_y[row] << 1;
                piece->spark.stepZ = ultima_spark_steps_z[row] << 2;
                piece->spark.size = rand() % 0x1000 + 0x800;
                piece->spark.backwards = piece->spark.size >> 3 & 1;
            }
            task->stepC = row;
        } else if (task->frame < 3) {
            for (i = 0; i < SPARKS; i++, row++) {
                piece = (BurstPiece *)&effect_tasks[StartEffectTask(RunUltimaSpark)];
                piece->spark.place.vx = 0;
                piece->spark.place.vy = -30;
                piece->spark.place.vz = 0x1000;
                piece->spark.stepX = (rand() % 128 - 64) * 2;
                piece->spark.stepY = (rand() % 128 - 64) * 2;
                piece->spark.stepZ = ((piece->spark.stepX & 0xF) + 10) * 4;
                piece->spark.size = rand() % 0x1000 + 0x800;
                piece->spark.backwards = piece->spark.size >> 3 & 1;
            }
        }
        if (task->frame >= 2) {
            piece = (BurstPiece *)&effect_tasks[StartEffectTask(RunUltimaLight)];
            piece->light.size = 0;
            piece->light.growth = 18;
            piece->light.alwaysZero = 0;
            bands = (ScreenBandsTask *)&effect_tasks[StartEffectTask(RunUltimaScreen)];
            bands->level = 0;
            bands->colourStep = 0x242424;
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_altema 801B0E7C SetUpUltima
 * WHAT IT DOES: Puts the burst in its own place, one frame after the start.
 * HOW: Ends itself and starts the burst's task.
 * Entry: nothing. Exit: nothing.
 */
void SetUpUltima(void)
{
    effect_tasks[current_effect_task].state = -1;
    StartEffectTask(RunUltimaBurst);
}

/*
 * @routine m_altema 801B0EC4 StartUltimaTasks
 * WHAT IT DOES: Starts the spell Ultima.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, and plays the two sounds.
 * Entry: the targets as bits. Exit: the targets are kept for the hit.
 */
void StartUltimaTasks(s32 targets)
{
    ultima_buffer_task = &effect_tasks[StartEffectTask(UltimaPacketBufferTask)];
    EffectTexturesLoad(ultima_textures, 0, 0, 0);
    StartEffectTask(SetUpUltima);
    ultima_targets = targets;
    PlayEffectSound(33, 64, 310, 311);
}

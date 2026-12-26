/* The spell's funnel, its timetable and how it is started. */
#include "tornado.h"

#define WHIRL_FRAME 4                   /* the funnel and all that whirls begin */
#define WHIRL_FRAMES 30
#define FADE_FRAMES 15
#define FUNNEL_SIZE 0x1500

/*
 * @routine m_tornado 801B0A1C DrawTornadoFunnel
 * WHAT IT DOES: Draws the funnel of the tornado, two models one in the other.
 * HOW: It opens in 15 frames and then gets wider and higher for 30 while its fade goes back. It turns by a 32nd of a turn in each frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawTornadoFunnel(void)
{
    FunnelTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 time;

    matrix = (MATRIX *)0x1F800000;
    scale = (VECTOR *)0x1F800020;
    task = (FunnelTask *)&effect_tasks[current_effect_task];
    time = task->frame;
    if (time < 15) {
        tornado_funnel_request.fade = time * 128 / 15;
        scale->vx = scale->vz = time * FUNNEL_SIZE / 15;
        scale->vy = FUNNEL_SIZE;
    } else {
        time -= 15;
        if (time < 0) {
            tornado_funnel_request.fade = 128;
            scale->vx = scale->vz = FUNNEL_SIZE;
            scale->vy = FUNNEL_SIZE;
        } else if (time < 30) {
            tornado_funnel_request.fade = time * -128 / 30 + 128;
            scale->vx = scale->vz = (time << 12) / 30 + FUNNEL_SIZE;
            scale->vy = (time << 12) / 30 + FUNNEL_SIZE;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&tornado_funnel_turn, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = 0;
    matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    tornado_funnel_request.model = tornado_funnel_model;
    DRAW_MODEL(&tornado_funnel_request, tornado_packet);
    tornado_funnel_request.model = tornado_second_funnel_model;
    DRAW_MODEL(&tornado_funnel_request, tornado_packet);
    if (!battle_paused) {
        tornado_funnel_turn.vy += 128;
        task->frame++;
    }
}

/*
 * @routine m_tornado 801B0C8C RunTornado
 * WHAT IT DOES: Leads the spell on one target.
 * HOW: The stage goes dark at once. In frame 4 the funnel and the tasks for the dots and the streaks begin. For 30 frames there is a new dot in each
 *      and a new streak in every fifth, far out at a random angle. The target is shown as hit in frame 34, and in the 15 frames from there all that
 *      whirls gets darker.
 * Entry: nothing; the running task holds the target. Exit: nothing.
 */
void RunTornado(void)
{
    TornadoTask *task;
    WhirlingThing *streak;
    WhirlingThing *dot;
    s32 time;

    task = (TornadoTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == WHIRL_FRAME) {
            tornado_dots_task = &effect_tasks[StartEffectTask(RunTornadoDots)];
            tornado_dots_task->state = 0;
            tornado_streaks_task = &effect_tasks[StartEffectTask(RunTornadoStreaks)];
            tornado_streaks_task->state = 0;
            tornado_funnel_task = (FunnelTask *)&effect_tasks[StartEffectTask(DrawTornadoFunnel)];
            tornado_funnel_task->place = tornado_centre;
        }
        if (task->frame == WHIRL_FRAME + WHIRL_FRAMES) {
            ShowTargetHit(task->target);
        }
        if (!task->frame) {
            FadeStageBrightness(0x400, 4);
            stage_colour_red = 0;
            stage_colour_green = 0;
            stage_colour_blue = 0;
        }
        time = task->frame - WHIRL_FRAME;
        if (time >= 0) {
            if (time < WHIRL_FRAMES) {
                if (!(time % 5)) {
                    streak = NewTornadoStreak();
                    if (streak) {
                        streak->radius = rand() % 1000 + 5000;
                        streak->height = 0;
                        streak->angle = rand() & 0xFFF;
                    }
                }
                dot = NewTornadoDot();
                if (dot) {
                    dot->radius = rand() % 1000 + 5000;
                    dot->height = 0;
                    dot->angle = rand() & 0xFFF;
                    dot->state = 0;
                }
            } else {
                time -= WHIRL_FRAMES;
                if (time < FADE_FRAMES) {
                    tornado_brightness = time * -0x1000 / FADE_FRAMES + 0x1000;
                } else {
                    tornado_dots_task->state = -1;
                    tornado_streaks_task->state = -1;
                }
            }
        }
        if (task->frame == WHIRL_FRAME + WHIRL_FRAMES + FADE_FRAMES) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_tornado 801B0F60 StartTornadoOnTarget
 * WHAT IT DOES: Starts the spell on one target.
 * HOW: All dots and streaks are free at first. The tornado stands on the ground below the middle of the target's body.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartTornadoOnTarget(s32 target, s32 attacker)
{
    TornadoTask *task;
    s32 i;

    for (i = 0; i < MOST_WHIRLING; i++) {
        tornado_dots[i].state = -1;
    }
    for (i = 0; i < MOST_WHIRLING; i++) {
        tornado_streaks[i].state = -1;
    }
    GetActorBonePosition(target, battleModels[target].centerPart, &tornado_centre);
    tornado_centre.vy = 0;
    tornado_brightness = 0x1000;
    task = (TornadoTask *)&effect_tasks[StartEffectTask(RunTornado)];
    task->target = target;
    task->attacker = attacker;
    PlayEffectSound(32, GetSoundPan(&tornado_centre), 78);
}

/*
 * @routine m_tornado 801B1070 TornadoPacketBufferTask
 * WHAT IT DOES: Gives the spell the buffer it may fill with packets in this frame, while anything else of it runs.
 * HOW: Changes between two buffers, as the other one is still being drawn. When it is the only task left the stage gets its light back and the
 *      task ends.
 * Entry: nothing. Exit: the packet pointer.
 */
void TornadoPacketBufferTask(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    tornado_packet = tornado_packets[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        FadeStageBrightness(0, 4);
        task->state = -1;
    }
}

/*
 * @routine m_tornado 801B10F4 StartTornadoTasks
 * WHAT IT DOES: Starts the spell.
 * HOW: Loads the textures, starts the task that gives the spell its packets, and lets it start on each target, 90 frames apart.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartTornadoTasks(s32 targets, s32 attacker)
{
    EffectTexturesLoad(tornado_textures, 0, 0, 0);
    StartEffectTask(TornadoPacketBufferTask);
    ForEachTarget(targets, attacker, 90, StartTornadoOnTarget);
}

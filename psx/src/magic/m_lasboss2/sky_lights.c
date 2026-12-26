/* The lights and shells of an attack of the last battle, each a task that draws one of them before the black sky. */
#include "super_nova.h"

/*
 * @routine m_lasboss2 801B013C DrawSuperNovaBackdrop
 * WHAT IT DOES: A task that draws one of the two pictures in the background.
 * HOW: Its light comes up over 16 frames and stays until frame 190.
 * Entry: nothing; the running task has the place, which picture, and the light. Exit: nothing.
 */
void DrawSuperNovaBackdrop(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_backdrop_turn, 0x1000);
    SET_GREY(super_nova_backdrop_request, task->stepD << 3);
    super_nova_backdrop_request.animation = super_nova_backdrop_animations[task->valueC];
    DRAW_SPRITE(super_nova_backdrop_request);
    if (!battle_paused) {
        if (task->frame < 16) {
            task->stepD++;
        }
        task->frame++;
        if (task->frame == 190) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B0248 DrawSuperNovaFirstShell
 * WHAT IT DOES: A task that draws a shell that grows quickly and fades out.
 * HOW: 15 frames; it goes to black.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawSuperNovaFirstShell(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_first_shell_turn, task->frame * 1000);
    SetFarColor(0, 0, 0);
    super_nova_first_shell_request.fade = task->frame * 273;
    DRAW_MODEL(super_nova_first_shell_request);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B0338 DrawSuperNovaPulseShell
 * WHAT IT DOES: A task that draws a shell that grows and shrinks once.
 * HOW: Half a sine over 60 frames, a quarter of the model's size at most.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawSuperNovaPulseShell(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_pulse_shell_turn, rsin(task->frame * 34) >> 2);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(super_nova_pulse_shell_request);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B0410 DrawSuperNovaShrinkingLight
 * WHAT IT DOES: A task that draws a light that shrinks away.
 * HOW: 15 frames, from half its size.
 * Entry: nothing; the running task has the place and which of two pictures. Exit: nothing.
 */
void DrawSuperNovaShrinkingLight(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_shrinking_light_turn, 0x800 - task->frame * 136);
    super_nova_shrinking_light_request.animation = super_nova_shrinking_light_animations[task->valueC];
    DRAW_SPRITE(super_nova_shrinking_light_request);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B04F4 DrawSuperNovaSmallShell
 * WHAT IT DOES: A task that draws a small shell that grows and then fades out.
 * HOW: Eight frames for each.
 * Entry: nothing; the running task has the place, the size and how far it has faded. Exit: nothing.
 */
void DrawSuperNovaSmallShell(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_small_shell_turn, task->valueD);
    SetFarColor(0, 0, 0);
    super_nova_small_shell_request.fade = task->stepD * 0x200;
    DRAW_MODEL(super_nova_small_shell_request);
    if (!battle_paused) {
        if (task->frame < 8) {
            task->valueD += 0x80;
        }
        if (task->frame >= 8) {
            task->stepD++;
        }
        task->frame++;
        if (task->frame == 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B05FC DrawSuperNovaStayingShell
 * WHAT IT DOES: A task that draws a shell that grows and stays for a while.
 * HOW: It grows for eight frames and ends after 30.
 * Entry: nothing; the running task has the place and the size. Exit: nothing.
 */
void DrawSuperNovaStayingShell(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_staying_shell_turn, task->valueD);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(super_nova_staying_shell_request);
    if (!battle_paused) {
        if (task->frame < 8) {
            task->valueD += 0x100;
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B06DC DrawSuperNovaWhiteShell
 * WHAT IT DOES: A task that draws the last shell, which turns the whole picture white.
 * HOW: It grows for 16 frames, stays for 16 and shrinks for 32. The light added to the picture goes with its size.
 * Entry: nothing; the running task has the place and the size. Exit: nothing.
 */
void DrawSuperNovaWhiteShell(void)
{
    ShownEffectTask *task;
    s16 light;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_white_shell_turn, task->valueD);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(super_nova_white_shell_request);
    light = task->valueD / 65;
    battle_packet_pointer = AddScreenColour(light, light, light);
    if (!battle_paused) {
        if (task->frame < 16) {
            task->valueD += 0x400;
        }
        if (task->frame >= 32) {
            task->valueD -= 0x200;
        }
        task->frame++;
        if (task->frame == 64) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B0824 DrawSuperNovaTurningLight
 * WHAT IT DOES: A task that draws a light that turns slowly.
 * HOW: Its light comes up over 16 frames and stays until frame 160.
 * Entry: nothing; the running task has the place, how fast it turns, and the light. Exit: nothing.
 */
void DrawSuperNovaTurningLight(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    super_nova_turning_light_turn.vz = task->frame * task->valueC + task->valueC * 0x300;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_turning_light_turn, 0x2000);
    SET_GREY(super_nova_turning_light_request, task->stepD * 4);
    DRAW_SPRITE(super_nova_turning_light_request);
    if (!battle_paused) {
        if (task->frame < 16) {
            task->stepD++;
        }
        task->frame++;
        if (task->frame == 160) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B0948 DrawSuperNovaStillGlow
 * WHAT IT DOES: A task that draws a still light for 120 frames.
 * HOW: Twice its size. From frame 88 on it gets darker.
 * Entry: nothing; the running task has the place and the light. Exit: nothing.
 */
void DrawSuperNovaStillGlow(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_still_glow_turn, 0x2000);
    SET_GREY(super_nova_still_glow_request, task->stepD);
    DRAW_SPRITE(super_nova_still_glow_request);
    if (!battle_paused) {
        if (task->frame >= 88) {
            task->stepD -= 2;
        }
        task->frame++;
        if (task->frame == 120) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B0A34 DrawSuperNovaTurningGlow
 * WHAT IT DOES: A task that draws a light that turns slowly for 120 frames.
 * HOW: Three times its size. From frame 88 on it gets darker.
 * Entry: nothing; the running task has the place and the light. Exit: nothing.
 */
void DrawSuperNovaTurningGlow(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    super_nova_turning_glow_turn.vz = -task->frame * 6;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_turning_glow_turn, 0x3000);
    SET_GREY(super_nova_turning_glow_request, task->stepD);
    DRAW_SPRITE(super_nova_turning_glow_request);
    if (!battle_paused) {
        if (task->frame >= 88) {
            task->stepD -= 2;
        }
        task->frame++;
        if (task->frame == 120) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B0B3C DrawSuperNovaBrightGlow
 * WHAT IT DOES: A task that draws a still and brighter light for 120 frames.
 * HOW: One and a half times its size. From frame 88 on it gets darker, twice as fast as the other two.
 * Entry: nothing; the running task has the place and the light. Exit: nothing.
 */
void DrawSuperNovaBrightGlow(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    SetSuperNovaPictureMatrix(&task->place, &super_nova_bright_glow_turn, 0x1800);
    SET_GREY(super_nova_bright_glow_request, task->stepD);
    DRAW_SPRITE(super_nova_bright_glow_request);
    if (!battle_paused) {
        if (task->frame >= 88) {
            task->stepD -= 4;
        }
        task->frame++;
        if (task->frame == 120) {
            task->state = -1;
        }
    }
}

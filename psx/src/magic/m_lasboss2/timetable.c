/* An attack of the last battle as a whole: its start and its timetable. */
#include "super_nova.h"

/*
 * @routine m_lasboss2 801B1024 RunSuperNova
 * WHAT IT DOES: The timetable of the attack: starts every part of it at its frame.
 * HOW: At 10 stage and actors are gone and the background comes. At 40 there are two shells and two turning lights, then more and more small lights
 *      and shells. At 180 the last shell makes the picture white; behind it other textures are loaded and other lights come. At 320 stage and actors
 *      come back, at 330 the targets are hit and at 350 all is over.
 * Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
 */
void RunSuperNova(void)
{
    s32 unused[12];             /* the original leaves room for it */
    ShownEffectTask *task;
    ShownEffectTask *made;
    EffectMessage *message;
    s16 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 10) {
            stage_hide_flags |= 7;
            for (i = 0; i < ACTORS; i++) {
                super_nova_display_flags[i] = battleModels[i].displayFlags;
                battleModels[i].displayFlags |= ACTOR_HALTED;
            }
            message = NewEffectMessage(7);
            message->angle = 27;
            message->data = super_nova_textures;
        }
        if (task->frame == 10) {
            made = START_TASK(DrawSuperNovaBackdrop);
            made->place.vx = -1600;
            made->place.vy = -800;
            made->place.vz = 5000;
            made->valueC = 0;
            made->stepD = 0;
            made = START_TASK(DrawSuperNovaBackdrop);
            made->place.vx = 320;
            made->place.vy = -1150;
            made->place.vz = 5000;
            made->valueC = 1;
            made->stepD = 0;
        }
        if (task->frame == 40) {
            made = START_TASK(DrawSuperNovaFirstShell);
            made->place.vx = 0;
            made->place.vy = -300;
            made->place.vz = 4800;
            made = START_TASK(DrawSuperNovaPulseShell);
            made->place.vx = 0;
            made->place.vy = -300;
            made->place.vz = 4800;
            for (i = 0; i < 2; i++) {
                made = START_TASK(DrawSuperNovaTurningLight);
                made->place.vx = 0;
                made->place.vy = -300;
                made->place.vz = 4800;
                made->valueC = -(i * 4 + 8);
                made->stepD = 0;
            }
            RUN_SOUND(40, 655);
        }
        if (task->frame >= 80 && task->frame < 140 && !(task->frame % 2)) {
            made = START_TASK(DrawSuperNovaShrinkingLight);
            made->place.vx = rand() % 400 - 200;
            made->place.vy = rand() % 400 - 500;
            made->place.vz = 4800;
            made->valueC = rand() % 2;
        }
        if (task->frame >= 120 && task->frame < 160 && !(task->frame % 3)) {
            made = START_TASK(DrawSuperNovaSmallShell);
            made->place.vx = rand() % 800 - 400;
            made->place.vy = rand() % 800 - 700;
            made->place.vz = 4800;
            made->valueD = made->stepD = 0;
        }
        if (task->frame >= 168 && task->frame < 176 && !(task->frame % 2)) {
            made = START_TASK(DrawSuperNovaStayingShell);
            made->place.vx = super_nova_shell_row[super_nova_shell_index++] - 600;
            made->place.vy = rand() % 800 - 700;
            made->place.vz = 4800;
            made->valueD = 0;
        }
        if (task->frame == 180) {
            made = START_TASK(DrawSuperNovaWhiteShell);
            made->place.vx = 0;
            made->place.vy = -300;
            made->place.vz = 4800;
            made->valueD = 0;
            RUN_SOUND(40, 386);
        }
        if (task->frame == 196) {
            WaitForEffectLoad();
            EffectTexturesLoad(super_nova_textures, 0, 0, 0);
        }
        if (task->frame == 200) {
            made = START_TASK(DrawSuperNovaStillGlow);
            made->place.vx = 0;
            made->place.vy = -300;
            made->place.vz = 5000;
            made->stepD = 64;
            made = START_TASK(DrawSuperNovaTurningGlow);
            made->place.vx = 0;
            made->place.vy = -300;
            made->place.vz = 5000;
            made->stepD = 64;
            made = START_TASK(DrawSuperNovaBrightGlow);
            made->place.vx = 50;
            made->place.vy = -400;
            made->place.vz = 4800;
            made->stepD = 128;
            made = START_TASK(RunSuperNovaSpecks);
            made->stepD = 128;
        }
        if (task->frame == 245) {
            RUN_SOUND(40, 325);
        }
        if (task->frame == 320) {
            stage_hide_flags &= ~7;
            for (i = 0; i < ACTORS; i++) {
                battleModels[i].displayFlags = super_nova_display_flags[i];
                battleModels[i].requestFlags |= FADE_IN;
            }
            FadeStageBrightness(0, 16);
        }
        if (task->frame == 330) {
            for (i = 0; i < ACTORS; i++) {
                if (super_nova_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 350) {
            cinematicEffectActive = 0;
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss2 801B1834 StartSuperNova
 * WHAT IT DOES: Starts the attack.
 * HOW: The stage goes black over 16 frames and the actors fade out. The timetable's task is told where the attacker and the targets are. All specks
 *      are free at first.
 * Entry: the targets, one bit each, and the attacker. Exit: the tasks it starts.
 */
void StartSuperNova(s32 targets, s32 attacker)
{
    ShownEffectTask *made;
    s16 i;

    StartEffectTask(SuperNovaPacketBufferTask);
    super_nova_targets = targets;
    EffectTexturesLoad(super_nova_textures, 0, 0, 0);
    made = START_TASK(RunSuperNova);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &made->place);
    GetTargetsCentre(targets, (SVECTOR *)&made->stepX);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 16);
    for (i = 0; i < ACTORS; i++) {
        battleModels[i].requestFlags |= FADE_OUT;
    }
    for (i = 0; i < SPECKS; i++) {
        super_nova_specks[i].inUse = 0;
    }
    RUN_SOUND(41, 652);
    cinematicEffectActive = 1;
}

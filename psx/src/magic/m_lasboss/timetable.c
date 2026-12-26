/* An attack of the last battle as a whole: its start, its timetable and the shaking camera. */
#include "orb_beam.h"

/* Gives the sound driver a command through the address of its first word. */
#define RUN_SOUND_AT(place, command, sound) \
    do { \
        (place)[0] = (command); \
        sound_first_value = 64; \
        sound_second_value = (sound); \
        RunSoundCommand(); \
    } while (0)

/*
 * @routine m_lasboss 801B21C8 ShakeLasboss1Camera
 * WHAT IT DOES: A task that shakes the camera up and down while the orb grows.
 * HOW: The eye and the point it looks at move together, up in one frame and down in the next, by one more in each of the 70 frames.
 * Entry: nothing; lasboss1_camera_shake is how far. Exit: nothing.
 */
void ShakeLasboss1Camera(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame < 70) {
            lasboss1_camera_shake++;
        }
        camera_target.vy += -lasboss1_camera_shake / 2 + task->frame % 2 * lasboss1_camera_shake;
        camera_eye.vy += -lasboss1_camera_shake / 2 + task->frame % 2 * lasboss1_camera_shake;
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B22EC RunLasboss1
 * WHAT IT DOES: The timetable of the attack: starts every part of it at its frame.
 * HOW: The orb comes first, with one puff of dust in each frame, then two. At 70 it bursts in a flash; at 110 the beam comes. From 130 to 190 there
 *      are rings, bolts and pieces, and from 170 on the rings get smaller. The targets are hit at 180 and all is over at 200.
 * Entry: nothing; the running task has the place of the orb. Exit: the tasks it starts.
 */
void RunLasboss1(void)
{
    s32 unused[14];             /* the original leaves room for it */
    ShownEffectTask *task;
    ShownEffectTask *made;
    s16 i;
    s16 *channel;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (!task->frame) {
            made = START_TASK(DrawLasboss1Orb);
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            made->valueD = 0;
            RUN_SOUND(40, 317);
        }
        if (task->frame < 70) {
            if (task->frame < 40) {
                made = START_TASK(DrawLasboss1Dust);
                made->place.vx = task->place.vx;
                made->place.vy = -400;
                made->place.vz = task->place.vz;
                made->stepY = -50;
                made->valueC = rand() % 0x800 - 0x400;
                made->valueD = rand() % 1000 + 500;
                made->stepD = 0x3000;
            } else {
                for (i = 0; i < 2; i++) {
                    made = START_TASK(DrawLasboss1Dust);
                    made->place.vx = task->place.vx;
                    made->place.vy = -400;
                    made->place.vz = task->place.vz;
                    made->stepY = -50;
                    made->valueC = rand() % 0x800 - 0x400;
                    made->valueD = rand() % 3000 + 1000;
                    made->stepD = 0x4000;
                }
            }
        }
        if (task->frame == 70) {
            StartEffectTask(FlashLasboss1Screen);
            made = START_TASK(DrawLasboss1Shell);
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            channel = sound_command;
            do { } while (0);       /* gives no code, but keeps the lines before it apart from those behind it, as in the original */
            made->place.vz = task->place.vz;
            RUN_SOUND_AT(channel, 40, 386);
            RUN_SOUND_AT(channel, 41, 577);
        }
        if (task->frame == 110) {
            made = START_TASK(DrawLasboss1Beam);
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
        }
        if (task->frame == 130) {
            RUN_SOUND(42, 318);
        }
        if (task->frame >= 130 && task->frame < 190) {
            if (!(task->frame % 10)) {
                made = START_TASK(DrawLasboss1Ring);
                made->place.vx = task->place.vx;
                made->place.vy = task->place.vy;
                made->place.vz = task->place.vz;
                made = START_TASK(DrawLasboss1Ring);
                made->place.vx = task->place.vx;
                made->place.vy = task->place.vy;
                made->place.vz = task->place.vz - 6995;
            }
            if (!(rand() % 2)) {
                made = START_TASK(DrawLasboss1Bolt);
                made->place.vx = 1000;
                made->place.vy = task->place.vy + rand() % 1000 - 500;
                made->place.vz = rand() % 4000 - 2000;
                made->stepX = 0;
                made->stepY = 0;
                made->stepZ = rand() % 0x400 - 0x600;
            }
            for (i = 0; i < 3; i++) {
                made = START_TASK(DrawLasboss1Debris);
                made->place.vx = rand() % 600 + 1600;
                made->place.vz = rand() % 4000 - 1000;
                made->place.vy = -rand() % 400;
                made->stepX = 0;
                made->stepY = -200;
                made->stepZ = rand() % 100 + 400;
            }
            if (task->frame >= 170) {
                lasboss1_ring_width -= 600;
            }
        }
        if (task->frame == 180) {
            for (i = 0; i < ACTORS; i++) {
                if (lasboss1_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 200) {
            sound_command[0] = 40;
            sound_first_value = 64;
            sound_second_value = 0;
            RunSoundCommand();
            cinematicEffectActive = 0;
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B2A50 StartLasboss1Tasks
 * WHAT IT DOES: Starts the attack.
 * HOW: Its space lies at the battle's own middle without a turn; the timetable is told where the orb is. A script moves the camera.
 * Entry: the targets, one bit each, and the attacker. Exit: the tasks it starts.
 */
void StartLasboss1Tasks(s32 targets, s32 attacker)
{
    ShownEffectTask *made;

    StartEffectTask(Lasboss1PacketBufferTask);
    EffectTexturesLoad(lasboss1_textures, 0, 0, 0);
    lasboss1_targets = targets;
    GetTargetsCentre(targets, &lasboss1_target_middle);
    made = START_TASK(RunLasboss1);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart15, &made->place);
    GetTargetsCentre(lasboss1_targets, (SVECTOR *)&made->stepX);
    lasboss1_space_matrix.t[0] = lasboss1_space_matrix.t[1] = 0;
    lasboss1_space_matrix.t[2] = 0;
    RotMatrixYXZ(&lasboss1_space_turn, &lasboss1_space_matrix);
    StartLasboss1Camera(lasboss1_camera_script, &lasboss1_space_matrix, attacker);
    StartEffectTask(ShakeLasboss1Camera);
    cinematicEffectActive = 1;
}

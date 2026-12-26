/* The course of the attack Jibasiri: something runs over the ground from the attacker to the target and bursts there. */
#include "../m_jibaku2/attack_calls.h"

#define SOUND_PLAY_ON_VOICE_1 40
#define SOUND_PLAY_ON_VOICE_2 41
#define SOUND_IN_THE_MIDDLE 64

#define PLAY_SOUND(command, sound)            \
    do {                                      \
        sound_command = command;                 \
        sound_first_value = SOUND_IN_THE_MIDDLE;     \
        sound_second_value = sound;                   \
        RunSoundCommand();                      \
    } while (0)

extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s16 jibasiri_red_light;
extern SVECTOR jibasiri_attacker_place;

extern void RunSoundCommand(void);
extern void DrawJibasiriExplosion(void);
extern void DrawJibasiriWhirl(void);
extern void DrawJibasiriStone(void);
extern void MoveJibasiriShock(void);

/*
 * @routine m_jibasiri 801B09B0 RunJibasiri
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: Red light comes over the picture until frame 15 and goes again. Frame 0 starts the piece that runs over the ground; it is there in ten
 *      frames. Frame 10 throws eight pieces up and starts a whirl. In the frames 7 to 13 bursts at random places come up at the target and the
 *      camera shakes. The hit comes in frame 12, and frame 30 is the end.
 * Entry: nothing; the running task holds the target's middle in step. Exit: the packet pointer moves on.
 */
void RunJibasiri(void)
{
    SVECTOR unusedPlace;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(jibasiri_red_light, 0, 0);
    if (!battle_paused) {
        if (task->frame < 16) {
            jibasiri_red_light += 4;
        }
        if (task->frame > 14) {
            jibasiri_red_light -= 4;
        }
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(MoveJibasiriShock)];
            started->place.vx = jibasiri_attacker_place.vx;
            started->place.vy = 0;
            started->place.vz = jibasiri_attacker_place.vz;
            started->step.vx = (task->step.vx - jibasiri_attacker_place.vx) / 10;
            started->step.vz = (task->step.vz - jibasiri_attacker_place.vz) / 10;
            started->step.vy = 0;
            PLAY_SOUND(SOUND_PLAY_ON_VOICE_1, 371);
        }
        if (task->frame == 10) {
            for (i = 0; i < 8; i++) {
                started = &effect_tasks[StartEffectTask(DrawJibasiriStone)];
                started->place.vx = task->step.vx + rand() % 400 - 200;
                started->place.vz = task->step.vz + rand() % 400 - 200;
                started->place.vy = 0;
                angle = rand() % 0x1000;
                started->step.vx = rcos(angle) * 100 >> 12;
                started->step.vz = rsin(angle) * 100 >> 12;
                started->step.vy = -rand() % 200 - 100;
                started->stepC = rand() % 20;
            }
            started = &effect_tasks[StartEffectTask(DrawJibasiriWhirl)];
            started->place.vx = task->step.vx;
            started->place.vy = 0;
            started->place.vz = task->step.vz;
            PLAY_SOUND(SOUND_PLAY_ON_VOICE_2, 250);
        }
        if (task->frame > 6 && task->frame < 14) {
            started = &drawTasks[StartDrawTask(DrawJibasiriExplosion)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + rand() % 1200 - 600;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = 0;
            started = &drawTasks[StartDrawTask(DrawJibasiriExplosion)];
            started->place.vx = task->step.vx + rand() % 1600 - 800;
            started->place.vy = task->step.vy + rand() % 1600 - 800;
            started->place.vz = task->step.vz + rand() % 1600 - 800;
            started->stepC = 1;
            camera_target.vy += 32 - task->frame % 2 * 64;
        }
        if (task->frame == 12) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

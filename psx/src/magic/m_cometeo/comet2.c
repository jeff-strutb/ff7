/* Comet 2: six rocks fall round the middle of all targets, one after the other. */
#include "../m_comet/comet.h"

#define FLIGHT_FRAMES 10
#define STONES 5
#define DARK_FRAMES 8                   /* before the first rock */
#define ROCKS_APART 10
#define ROCKS_END 60
#define FIRST_HIT 20
#define HITS_APART 8
#define TARGET_LIST_END 255
#define HIT_MESSAGE 10

extern u8 effectTargetList[];
extern u8 comet2_textures[];
extern s32 comet2_attacker;
extern s32 comet2_targets;
extern SVECTOR comet2_targets_center;

extern void DrawComet2Rock(void);
extern void DrawComet2Blast(void);
extern void DrawComet2Stone(void);
extern void DrawComet2Smoke(void);
extern void EndComet2Task(void);

/*
 * @routine m_cometeo 801B0C4C RunComet2Fall
 * WHAT IT DOES: Runs the fall of one rock.
 * HOW: Frame 0 starts the rock 6000 above a point 3000 from the attacker; it needs ten frames to its place and begins 500 further back on its way.
 *      Frame 9 starts the blast and five stones, and each of the frames 10 to 24 a puff of smoke.
 * Entry: nothing; the running task has the place where the rock comes down. Exit: the tasks it starts.
 */
void RunComet2Fall(void)
{
    VECTOR way;
    MovingEffectTask *task;
    CometTask *made;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            made = (CometTask *)&effect_tasks[StartEffectTask(DrawComet2Rock)];
            made->place.vx = battleModels[comet2_attacker].place.vx + (rsin(battleModels[comet2_attacker].turnY) * 3000 >> 12);
            made->place.vy = -6000;
            made->place.vz = battleModels[comet2_attacker].place.vz + (rcos(battleModels[comet2_attacker].turnY) * 3000 >> 12);
            way.vx = made->step.vx = (task->place.vx - made->place.vx) / FLIGHT_FRAMES;
            way.vy = made->step.vy = (task->place.vy - made->place.vy) / FLIGHT_FRAMES;
            way.vz = made->step.vz = (task->place.vz - made->place.vz) / FLIGHT_FRAMES;
            VectorNormal(&way, &way);
            made->place.vx -= way.vx * 500 >> 12;
            made->place.vy -= way.vy * 500 >> 12;
            made->place.vz -= way.vz * 500 >> 12;
        }
        if (task->frame == FLIGHT_FRAMES - 1) {
            made = (CometTask *)&effect_tasks[StartEffectTask(DrawComet2Blast)];
            made->place = task->place;
            for (i = 0; i < STONES; i++) {
                made = (CometTask *)&effect_tasks[StartEffectTask(DrawComet2Stone)];
                made->place = task->place;
                made->place.vy = 0;
                made->step.vx = rand() % 500 - 250;
                made->step.vy = -(rand() % 200 + 300);
                made->step.vz = rand() % 500 - 250;
                made->turnStepX = (rand() & 0x3F) - 32;
                made->turnStepY = (rand() & 0x3F) - 32;
                made->turnStepZ = (rand() & 0x3F) - 32;
                made->size = rand() % 0xE00 + 0x200;
                made->state = 0;
                made->kind = rand() & 1;
            }
        }
        if (task->frame >= 10 && task->frame < 25) {
            for (i = 0; i < 1; i++) {
                made = (CometTask *)&effect_tasks[StartEffectTask(DrawComet2Smoke)];
                made->place.vx = task->place.vx + (rand() % 0xA00 - 0x500);
                made->place.vy = task->place.vy - rand() % 0x500;
                made->place.vz = task->place.vz + (rand() % 0xA00 - 0x500);
            }
        }
        if (task->frame == 25) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_cometeo 801B11F4 RunComet2
 * WHAT IT DOES: Runs Comet 2 frame by frame.
 * HOW: Darkens the stage for eight frames. Then a rock starts every ten frames, six in all, each up to 3000 from the middle of the targets. From the
 *      20th of these frames on the battle is told every eight frames of one more target that is hit.
 * Entry: nothing; the running task has in state how many targets were told. Exit: the tasks it starts.
 */
void RunComet2(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    EffectMessage *message;
    s32 age;
    s32 target;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        age = task->frame;
        if (age == 0) {
            FadeStageBrightness(0x800, DARK_FRAMES);
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
        } else {
            age -= DARK_FRAMES;
            if (age >= 0) {
                if (age - FIRST_HIT >= 0 && (age - FIRST_HIT) % HITS_APART == 0) {
                    target = effectTargetList[task->state];
                    if (target != TARGET_LIST_END) {
                        message = NewEffectMessage(HIT_MESSAGE);
                        message->target = target;
                        message->angle = task->state;
                        task->state++;
                    }
                }
                if (age < ROCKS_END) {
                    if (age % ROCKS_APART == 0) {
                        made = &effect_tasks[StartEffectTask(RunComet2Fall)];
                        made->place.vx = comet2_targets_center.vx + rand() % 6000 - 3000;
                        made->place.vy = 0;
                        made->place.vz = comet2_targets_center.vz + rand() % 6000 - 3000;
                    }
                } else {
                    task->state = -1;
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_cometeo 801B1488 StartComet2OnTargets
 * WHAT IT DOES: Starts Comet 2.
 * HOW: Notes the middle of the targets, loads the textures if they are not there from the last time and plays both sounds from the side where the
 *      targets stand.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartComet2OnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(EndComet2Task);
    comet2_targets = targets;
    comet2_attacker = attacker;
    GetTargetsCentre(targets, &comet2_targets_center);
    if (!actionEffectWaiting) {
        EffectTexturesLoad(comet2_textures, 0, 0, 0);
    }
    effect_tasks[StartEffectTask(RunComet2)].state = 0;
    PlayEffectSound(33, GetTargetsSoundPan(targets), 148, 412);
}

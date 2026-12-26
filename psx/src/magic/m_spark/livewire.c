/* Livewire, an attack of Vincent as the Death Gigas: lightning runs from him to all targets, which are shaken by it. */
#include "livewire.h"

/* The timetable. */
#define FIRST_BOLT_FRAME 40
#define LAST_BOLT_FRAME 55
#define FIRST_FLASH_FRAME 42
#define LAST_FLASH_FRAME 60
#define HIT_FRAME 75
#define LAST_FRAME 80

#define STAGE_DARK 2560                 /* how dark the stage gets; it takes 8 frames */
#define STAGE_STEP 320
#define SHAKE_REACH 32

/* The colour the stage is faded to, taken as one record. */
#define STAGE_COLOUR ((CVECTOR *)&stage_colour_red)

void DirectLivewireTask(void);

/*
 * @routine m_spark 801B1098 StartLivewireSparks
 * WHAT IT DOES: Makes sparks and glows around the attacker's body.
 * HOW: Any place inside a box as wide as the body for the sparks; for the glows the box is 144 larger to each side. Sizes are random and go with
 *      the body's own. Of the glows there are half as many as of the sparks.
 * Entry: the timetable's task, which is not used, and how many sparks. Exit: the attacker's middle and radius are set, new tasks.
 */
void StartLivewireSparks(LivewireTask *task, s32 count)
{
    LivewireTask *made;
    s32 radius;
    s32 range;
    s32 sparkSize;
    s32 glowSize;
    s32 value;
    s32 i;

    GetActorBonePosition(livewire_attacker, battleModels[livewire_attacker].centerPart, &livewire_source);
    livewire_source.pad = battleModels[livewire_attacker].bodyRadius;
    radius = livewire_source.pad;
    sparkSize = (radius << 12) / 430;
    glowSize = (radius << 12) / 350;
    range = radius * 2;
    for (i = 0; i < count; i++) {
        made = LIVEWIRE_TASK(StartEffectTask(DrawLivewireSparkTask));
        made->place = livewire_source;
        made->place.vx += rand() % range - radius;
        made->place.vy += rand() % range - radius;
        made->place.vz += rand() % range - radius;
        made->way.vx = rand() % 2 * 0x800;
        value = rand() % 0xE00 + 0x500;
        made->size = sparkSize * value >> 12;
        made->growth = rand() % 64 + 80;
    }
    radius += 144;
    range = radius * 2;
    for (i = 0; i < count >> 1; i++) {
        made = LIVEWIRE_TASK(StartEffectTask(DrawLivewireGlowTask));
        made->place = livewire_source;
        made->place.vx += rand() % range - radius;
        made->place.vy += rand() % range - radius;
        made->place.vz += rand() % range - radius;
        value = rand() % 0xC00 + 0x500;
        made->size = glowSize * value >> 12;
        made->growth = rand() % 80 + 64;
    }
}

/*
 * @routine m_spark 801B1508 DirectLivewireTask
 * WHAT IT DOES: Runs Livewire: starts everything that is seen of it, each in its frame, shakes the targets and darkens the stage.
 * HOW: Sparks around the attacker all the time, at first in one frame of three, later in every frame and most in frames 38 to 62. Every fourth frame
 *      from 39 to 55 a wave from the attacker. In frames 40 to 55 a bolt and a streak each, which end anywhere in a box around the targets; the
 *      streak begins a third of the way beyond, as measured from the attacker, and flies across that line. In frames 42 to 60 two flashes each, and
 *      the targets jump by 32 to one side and the other. The stage gets dark in the first 8 frames and light again in the last 8. In frame 75 the
 *      targets are hit; in frame 80 they stand where they stood before, and the task ends.
 * Entry: nothing; the running task has the middle and the size of the box. Exit: new tasks, the targets' places, the stage's fade.
 */
void DirectLivewireTask(void)
{
    VECTOR way;
    VECTOR axis;
    MATRIX turn;
    LivewireTask *task;
    LivewireTask *made;
    s32 spread;
    s32 range;
    s32 height;
    s32 flashSize;
    s32 value;
    s32 i;
    s16 fade;

    if (!battle_paused) {
        task = LIVEWIRE_TASK(current_effect_task);
        if (task->frame < 16) {
            if (task->frame % 3 == 1) {
                StartLivewireSparks(task, 1);
            }
        } else if (task->frame < 25) {
            if (task->frame & 1) {
                StartLivewireSparks(task, 1);
            }
        } else if (task->frame < 38) {
            StartLivewireSparks(task, 1);
        } else if (task->frame < 63) {
            StartLivewireSparks(task, 2);
        } else if (task->frame < 65) {
            StartLivewireSparks(task, 1);
        } else if (task->frame < LAST_FRAME) {
            if (task->frame & 1) {
                StartLivewireSparks(task, 1);
            }
        } else if (task->frame % 3 == 1) {
            StartLivewireSparks(task, 1);
        }
        if (task->frame == 6) {
            PlayEffectSound(40, GetSoundPan(&livewire_source), 387);
        } else if (task->frame == 38) {
            PlayEffectSound(41, 64, 374);
        } else if (task->frame == 65) {
            PlayEffectSound(40, GetSoundPan(&livewire_source), 0);
        }
        if (task->frame >= 37 && task->frame <= 56) {
            i = (task->frame + 1) % 4;
            if (i == 0) {
                made = LIVEWIRE_TASK(StartEffectTask(DrawLivewireWaveTask));
                made->place = livewire_source;
                made->size = 0;
                made->growth = (livewire_source.pad << 12) / 900;
            }
        }
        if (task->frame >= FIRST_BOLT_FRAME && task->frame <= LAST_BOLT_FRAME) {
            spread = task->size;
            range = spread * 2;
            height = task->growth;
            made = LIVEWIRE_TASK(StartEffectTask(DrawLivewireBoltTask));
            made->place = task->place;
            made->place.vx += rand() % range - spread;
            made->place.vy += rand() % (height * 2) - height;
            spread = spread / 3 * 2;
            range = spread * 2;
            made->place.vz += rand() % range - spread;
            spread = 0x1800;
            range = rand() % 0x1200 + 0xE00;
            made->size = spread * range >> 12;
        }
        if (task->frame >= FIRST_BOLT_FRAME && task->frame <= LAST_BOLT_FRAME) {
            spread = task->size;
            range = spread * 2;
            height = task->growth;
            made = LIVEWIRE_TASK(StartEffectTask(DrawLivewireStreakTask));
            made->place = task->place;
            made->place.vx += rand() % range - spread;
            made->place.vy += rand() % (height * 2) - height;
            spread = spread / 3 * 2;
            range = spread * 2;
            made->place.vz += rand() % range - spread;
            made->place.pad = rand() % 32 + 16;
            way.vx = made->place.vx - livewire_source.vx;
            way.vy = made->place.vy - livewire_source.vy;
            way.vz = made->place.vz - livewire_source.vz;
            spread = SquareRoot0(VectorNormal(&way, &way)) / 3;
            made->place.vx += spread * way.vx >> 12;
            made->place.vy += spread * way.vy >> 12;
            made->place.vz += spread * way.vz >> 12;
            made->size = 8;
            made->growth = (rand() % 420 + 240) * 2;
            way.vx = -made->place.vy - made->place.vz;
            way.vy = made->place.vx - made->place.vz;
            way.vz = made->place.vx + made->place.vy;
            VectorNormal(&way, &way);
            spread = rand() % 0x1000;
            BuildAxisAngleMatrix(spread, &turn, &axis);
            ApplyMatrixLV(&turn, &way, &way);
            made->way.vx = way.vx;
            made->way.vy = way.vy;
            made->way.vz = way.vz;
            made->count = rand() % 8 + 10;
            made->growth = made->growth / made->count;
        }
        if (task->frame >= FIRST_FLASH_FRAME && task->frame <= LAST_FLASH_FRAME) {
            spread = task->size;
            range = spread * 2;
            height = task->growth;
            flashSize = 0x1CCC;
            for (i = 0; i < 2; i++) {
                made = LIVEWIRE_TASK(StartEffectTask(DrawLivewireFlashTask));
                made->place = task->place;
                made->place.vx += rand() % range - spread;
                made->place.vy += rand() % (height * 2) - height;
                made->place.vz += rand() % range - spread;
                value = rand() % 0x1000 + 0x200;
                made->size = flashSize * value >> 12;
                made->count = 0;
            }
            spread = SHAKE_REACH;
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & livewire_targets) {
                    if (livewire_shakes[i].count & 1) {
                        range = spread;
                    } else {
                        range = -spread;
                    }
                    if (livewire_shakes[i].side & 1) {
                        range = -range;
                    }
                    battleModels[i].place.vx = livewire_home_places[i].vx + range;
                    livewire_shakes[i].count++;
                }
            }
        }
        if (task->frame < 8) {
            STAGE_COLOUR->r = STAGE_COLOUR->g = STAGE_COLOUR->b = 0;
            fade = task->frame * STAGE_STEP;
        } else if (task->frame < 72) {
            fade = STAGE_DARK;
        } else {
            fade = STAGE_DARK - (task->frame - 72) * STAGE_STEP;
        }
        if (task->frame == HIT_FRAME) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & livewire_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= LAST_FRAME) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & livewire_targets) {
                    battleModels[i].place = livewire_home_places[i];
                }
            }
            fade = 0;
            task->state = -1;
        }
        stage_fade_level[0] = fade;
        task->frame++;
    }
}

/*
 * @routine m_spark 801B2014 SetUpLivewireTask
 * WHAT IT DOES: Gets Livewire ready and starts it.
 * HOW: Runs as a task for one frame. Notes the attacker's middle and radius, sets the box around the targets where the bolts strike, 3456 to each
 *      side and 1440 up and down, and keeps the place of every target together with a random number for the way it is shaken.
 * Entry: nothing; the targets and the attacker are in the globals. Exit: this task ends, the timetable runs.
 */
void SetUpLivewireTask(void)
{
    s32 number;
    LivewireTask *tasks;
    LivewireTask *made;
    s32 i;

    effect_tasks[current_effect_task].state = -1;
    GetActorBonePosition(livewire_attacker, battleModels[livewire_attacker].centerPart, &livewire_source);
    livewire_source.pad = battleModels[livewire_attacker].bodyRadius;
    number = StartEffectTask(DirectLivewireTask);
    tasks = (LivewireTask *)effect_tasks;
    made = &tasks[number];
    GetTargetsCentre(livewire_targets, &made->place);
    made->place.vy = -864;
    made->size = 3456;
    made->growth = 1440;
    made->count = 0;
    for (i = 0; i < ACTORS; i++) {
        if (1 << i & livewire_targets) {
            livewire_home_places[i] = battleModels[i].place;
            livewire_shakes[i].side = rand();
            livewire_shakes[i].count = 0;
        }
    }
}

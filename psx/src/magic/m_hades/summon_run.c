/* The course of the summon Hades: what starts when, and what is made ready before it. */
#include "hades.h"

#define BATTLE_ACTORS 10
#define AWAY_FROM_TARGETS 5500
#define PALETTES 15
#define SOUND_KIND 34
#define SOUND_MIDDLE 64

extern s32 loaded_pictures[];
extern s16 cauldron_colours[];
extern s16 camera_script[];

extern void EffectTexturesLoad(s32 *data, s32 a, s32 b, s32 c);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayEffectSound(s32 kind, s32 pan, s32 first, s32 second, s32 third);
extern void ShowTargetHit(s32 target);
extern void StartHadesCameraScript(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void DarkenHadesStage(void);
extern void LightenHadesStage(void);
extern void StartHadesFlames(void);
extern void StartHadesLightBands(void);
extern void StartHadesGround(void);
extern void StartHadesPillars(void);
extern void StartHadesFlameHolder(void);
extern void StartHadesLightShafts(void);
extern void StartHadesLightWall(void);
extern void ShowHades(void);
extern void StartHadesLightColumns(void);
extern void StartHadesCauldronSpray(void);
extern void StartHadesSmokeCloud(void);
extern void StartHadesTargetRings(void);

/*
 * @routine m_hades 801BA354 ShowHadesHits
 * WHAT IT DOES: A task that shows what the summon did to its targets, after 42 frames.
 * HOW: Goes through the ten actors and takes those whose bit is set.
 * Entry: nothing; the running task. Exit: the task ends with that.
 */
void ShowHadesHits(void)
{
    ShownEffectTask *task;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 42) {
            for (i = 0; i < BATTLE_ACTORS; i++) {
                if ((1 << i) & summon_targets) {
                    ShowTargetHit(i);
                }
            }
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801BA404 RunHadesSummon
 * WHAT IT DOES: The task that runs the summon: starts each part and each sound at its time.
 * HOW: The view of the summon's space and of Hades himself follow the camera also while the game is paused. The parts of the course
 *      last 5, 40, 10, 60, 60, 30, 30, 48, 62 and 30 frames; the last goes on until the stage is lit again.
 * Entry: nothing; the running task. Exit: the task ends 68 frames into the last part.
 */
void RunHadesSummon(void)
{
    ShownEffectTask *task;
    s32 frame;

    CompMatrix(&battle_camera_matrix, &summon_space, &summon_view);
    CompMatrix(&summon_view, &hades_matrix, &hades_view);
    if (!battle_paused) {
        task = RUNNING_TASK;
        frame = task->frame;
        if (frame < 5) {
            if (frame == 0) {
                StartEffectTask(DarkenHadesStage);
            }
        } else if ((frame -= 5) < 40) {
            if (frame == 0) {
                StartEffectTask(StartHadesFlames);
                StartEffectTask(StartHadesLightBands);
                PlayEffectSound(SOUND_KIND, SOUND_MIDDLE, 660, 661, 662);
            }
        } else if ((frame -= 40) < 10) {
            /* nothing starts */
        } else if ((frame -= 10) < 60) {
            if (frame == 0) {
                StartEffectTask(StartHadesGround);
            }
        } else if ((frame -= 60) < 60) {
            if (frame == 0) {
                StartEffectTask(StartHadesPillars);
            }
        } else if ((frame -= 60) < 30) {
            if (frame == 0) {
                StartEffectTask(StartHadesFlameHolder);
            }
            if (frame == 3) {
                PlayEffectSound(SOUND_KIND, SOUND_MIDDLE, 663, 664, 665);
            }
        } else if ((frame -= 30) < 30) {
            if (frame == 0) {
                shafts_started = 0;
                StartEffectTask(StartHadesLightShafts);
                StartEffectTask(StartHadesLightWall);
                StartEffectTask(ShowHades);
            }
        } else if ((frame -= 30) < 48) {
            if (frame == 41) {
                PlayEffectSound(SOUND_KIND, SOUND_MIDDLE, 666, 667, 668);
            }
        } else if ((frame -= 48) < 62) {
            /* nothing starts */
        } else if ((frame -= 62) < 30) {
            if (frame == 0) {
                StartEffectTask(StartHadesLightColumns);
                StartEffectTask(StartHadesCauldronSpray);
            }
            if (frame == 3) {
                PlayEffectSound(SOUND_KIND, SOUND_MIDDLE, 669, 670, 671);
            }
        } else if ((frame -= 30) < 999) {
            if (frame == 0) {
                StartEffectTask(StartHadesSmokeCloud);
                StartEffectTask(StartHadesTargetRings);
                StartEffectTask(ShowHadesHits);
            }
            if (frame == 68) {
                StartEffectTask(LightenHadesStage);
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801BA75C SetUpHadesScene
 * WHAT IT DOES: A task that makes the summon ready: where it stands, which way it looks, its palettes and its camera.
 * HOW: The summon's space lies 5500 from the middle of the targets, on the side of the actor that called it, and looks at them. The 15
 *      palettes hold the same 15 colours, each palette one place further.
 * Entry: nothing; the running task. Exit: the task ends at once; the one that runs the summon and the camera's go on.
 */
void SetUpHadesScene(void)
{
    VECTOR scale;
    SVECTOR turn;
    ShownEffectTask *task;
    s32 i;
    s32 j;
    s16 *colours;
    s16 colour;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(RunHadesSummon);
    GetTargetsCentre(summon_targets, &task->place);
    RotMatrixYXZ(&summon_turn, &hades_matrix);
    scale.vx = scale.vy = scale.vz = SUMMON_SCALE;
    ScaleMatrix(&hades_matrix, &scale);
    hades_matrix.t[0] = 0;
    hades_matrix.t[1] = -1665;
    hades_matrix.t[2] = 0;
    if (task->place.vz < battleModels[summon_caller].z) {
        summon_space.t[2] = task->place.vz + AWAY_FROM_TARGETS;
    } else {
        summon_turn.vy = 2048;
        summon_space.t[2] = task->place.vz - AWAY_FROM_TARGETS;
    }
    RotMatrixYXZ(&summon_turn, &summon_space);
    turn.vx = 0;
    turn.vy = 100;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &ground_matrix);
    colours = cauldron_colours;
    for (i = 0; i < PALETTES; i++) {
        colour = *colours++;
        cauldron_palettes[i][0] = 0;
        for (j = 0; j < PALETTES; j++) {
            cauldron_palettes[j][(j + i) % 15 + 1] = colour;
        }
    }
    StartHadesCameraScript(camera_script, &summon_space, summon_caller);
}

/*
 * @routine m_hades 801BA978 PrepareHadesScene
 * WHAT IT DOES: Starts the summon.
 * HOW: Hands the summon's pictures over to the texture memory; the dust and smoke use their place from then on.
 * Entry: the targets as bits, the actor that calls. Exit: nothing.
 */
void PrepareHadesScene(s32 targets, s32 actor)
{
    EffectTexturesLoad(loaded_pictures, 0, 0, 0);
    StartEffectTask(SetUpHadesScene);
    particles = (HadesParticles *)loaded_pictures;
    summon_targets = targets;
    summon_caller = actor;
    summon_over = 0;
}

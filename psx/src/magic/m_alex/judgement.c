/* The summon Alexander as a whole: its start, its timetable and the way the figure rises. */
#include "alexander.h"

#define CRACKS 100
#define TARGETS 10

/* What the battle is told while an effect runs. */
typedef struct {
    s16 target;                 /* 00 */
    s16 unk02;                  /* 02 */
    s16 x, y, z;                /* 04 */
    s16 unk0A;                  /* 0A */
    s32 *data;                  /* 0C */
    s16 angle;                  /* 10 */
    s16 unk12;                  /* 12 */
} EffectMessage;

typedef struct {
    SVECTOR corners[3];
} GroundCrack;

extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern u8 stage_hide_flags;
extern MATRIX battle_camera_matrix;
extern s32 alexander_textures[];
extern s32 alexander_light_textures[];
extern s16 alexander_camera_script_a[];
extern s16 alexander_camera_script_b[];
extern SVECTOR landing_puff_places[2];
extern SVECTOR *ground_crack_middle;
extern s32 summon_targets;
extern GroundCrack ground_cracks[CRACKS];

extern void WaitForEffectLoad(void);
extern void EffectTexturesLoad(s32 *data, s32 arg1, s32 arg2, s32 arg3);
extern EffectMessage *NewEffectMessage(s32 kind);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void FadeStageBrightness(s32 level, s32 frames);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayEffectSound(s32 kind, s32 pan, s32 sound0, s32 sound1, s32 sound2);
extern void ShowTargetHit(s32 target);
extern void CameraScriptStart(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void ParticlesClear(void);
extern void RunAlexanderParticles(void);
extern void ShakeAlexanderCamera(void);
extern void RunAlexanderGround(void);
extern void StartAlexanderSmoke(void);
extern void StartAlexanderFallingPieces(void);
extern void StartAlexanderBodySmoke(void);
extern void ShakeAlexanderCameraStep(void);
extern void RunAlexanderBlownSmoke(void);
extern void StartAlexanderSparks(void);
extern void RunAlexanderRay(void);
extern void RunAlexanderFlash(void);
extern void StartAlexanderBeams(void);
extern void RunAlexanderBlast(void);
extern void RunAlexanderExplosionPicture(void);
extern void RunAlexanderBlastPiece(void);
extern void DrawAlexanderDarkTriangles(void);

/*
 * @routine m_alex 801B5C14 RaiseAlexander
 * WHAT IT DOES: Lets the summon rise out of the ground.
 * HOW: For 40 frames it comes up from 20000 below, fast at first and slower at the end; in the first 30 it also grows from half to full size
 *      and becomes solid. In frames 30 to 39 it trembles along z more and more. Then it sinks by 200 for five frames.
 * Entry: nothing; the running task counts the frames. Exit: place, size and transparency of the summon.
 */
void RaiseAlexander(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 30 && task->frame < 40) {
            frame = task->frame - 30;
            part = (frame << 12) / 10;
            if (task->frame & 1) {
                battleModels[SUMMON_ACTOR].z = summon_space.t[2] + (part * 1000 >> 12);
            } else {
                battleModels[SUMMON_ACTOR].z = summon_space.t[2] - (part * 1000 >> 12);
            }
        } else {
            battleModels[SUMMON_ACTOR].z = summon_space.t[2];
        }
        if (task->frame < 30) {
            part = (task->frame + 1 << 12) / 30;
            part = 0x1000 - part;
            for (i = 0; i < 2; i++) {
                part = rsin(part / 4);
            }
            part = 0x1000 - part;
            battleModels[SUMMON_ACTOR].scale = (part * 0x800 >> 12) + 0x800;
            battleModels[SUMMON_ACTOR].transparency = 0x1000 - part;
        }
        frame = task->frame;
        if (frame < 40) {
            part = (frame + 1 << 12) / 40;
            part = 0x1000 - part;
            for (i = 0; i < 2; i++) {
                part = rsin(part / 4);
            }
            part = 0x1000 - part;
            battleModels[SUMMON_ACTOR].y = (part * -21000 >> 12) + 20000;
        } else {
            frame -= 40;
            if (frame < 5) {
                battleModels[SUMMON_ACTOR].y += 200;
            } else {
                task->state = -1;
                return;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_alex 801B5E98 RunAlexanderScene
 * WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
 * HOW: The frames are counted in sections, each taking its length from the count: the ground breaks, the summon rises, pieces and puffs fall from it,
 *      the puffs fly apart where it stands, the jets, the two rays, the flash and its spokes, the dome with 40 pieces and 100 cracks at random
 *      places, the last sprite. At the end the stage comes back and all targets are hit. In every frame it also works out the view of the summon's
 *      own space.
 * Entry: nothing; the running task counts the frames. Exit: the matrix summon_view, the tasks it starts.
 */
void RunAlexanderScene(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    EffectMessage *message;
    s32 frame;
    s32 angle;
    s32 amount;
    s32 i;
    s32 j;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &summon_space, &summon_view);
    if (!battle_paused) {
        if (task->frame == 105) {
            stage_colour_red = 0;
            stage_colour_green = 0;
            stage_colour_blue = 0;
            FadeStageBrightness(0x400, 50);
        }
        frame = task->frame;
        if (frame < 5) {
        } else {
            frame -= 5;
            if (frame < 10) {
                if (!frame) {
                    StartEffectTask(RunAlexanderGround);
                    StartEffectTask(StartAlexanderSmoke);
                    StartEffectTask(ShakeAlexanderCamera);
                }
                if (!frame) {
                    PlayEffectSound(34, 64, 525, 526, 527);
                }
            } else {
                frame -= 10;
                if (frame < 30) {
                    if (frame == 28) {
                        message = NewEffectMessage(1);
                        message->x = 0;
                        message->y = 20000;
                        message->z = summon_space.t[2];
                        message->angle = summon_turn.vy + 0x800;
                    }
                    if (frame == 29) {
                        battleModels[SUMMON_ACTOR].red = battleModels[SUMMON_ACTOR].green = battleModels[SUMMON_ACTOR].blue = 0;
                        battleModels[SUMMON_ACTOR].transparency = 0x1000;
                        StartEffectTask(RaiseAlexander);
                    }
                } else {
                    frame -= 30;
                    if (frame < 30) {
                    } else {
                        frame -= 30;
                        if (frame < 30) {
                            if (!frame) {
                                StartEffectTask(StartAlexanderFallingPieces);
                            }
                            if (frame == 10) {
                                PlayEffectSound(34, 64, 528, 529, 530);
                            }
                        } else {
                            frame -= 30;
                            if (frame < 40) {
                                if (!frame) {
                                    StartEffectTask(StartAlexanderBodySmoke);
                                }
                            } else {
                                frame -= 40;
                                if (frame < 10) {
                                } else {
                                    frame -= 10;
                                    if (frame < 35) {
                                        if (frame == 24) {
                                            StartEffectTask(ShakeAlexanderCameraStep);
                                            for (i = 0; i < 20; i++) {
                                                for (j = 0; j < 2; j++) {
                                                    made = &effect_tasks[StartEffectTask(RunAlexanderBlownSmoke)];
                                                    angle = (i << 12) / 20 + rand() % 204;
                                                    made->place.vx = landing_puff_places[j].vx + (rsin(angle) * 800 >> 12);
                                                    made->place.vy = 0;
                                                    made->place.vz = landing_puff_places[j].vz + (rcos(angle) * 800 >> 12);
                                                    amount = rand() % 50 + 50;
                                                    made->step.vx = amount * rsin(angle) >> 12;
                                                    made->step.vy = -(rand() % 20 + 30);
                                                    made->step.vz = amount * rcos(angle) >> 12;
                                                    made->valueD = rand() % 0x2000 + 0x2000;
                                                }
                                            }
                                        }
                                        if (!frame) {
                                            PlayEffectSound(34, 64, 531, 532, 533);
                                        }
                                    } else {
                                        frame -= 35;
                                        if (frame < 25) {
                                            if (!frame) {
                                                StartEffectTask(StartAlexanderSparks);
                                            }
                                        } else {
                                            frame -= 25;
                                            if (frame < 30) {
                                                if (!frame) {
                                                    EffectTexturesLoad(alexander_light_textures, 0, 0, 0);
                                                }
                                                if (frame == 1) {
                                                    message = NewEffectMessage(7);
                                                    message->angle = 1;
                                                    message->data = alexander_textures;
                                                }
                                                if (!frame) {
                                                    made = &effect_tasks[StartEffectTask(RunAlexanderRay)];
                                                    made->state = 0;
                                                    made->place.vx = rand() & 0xFFF;
                                                    angle = made->place.vx;
                                                    made->step.vx = 119;
                                                    made->place.vy = rand() % 0x800 - 0x400;
                                                    made->step.vy = -(rand() % 0x2000 + 0x1000) / 30;
                                                    made->place.vz = rand() % 256 + 384;
                                                    made->valueD = rand() % 1000 + 1000;
                                                    made = &effect_tasks[StartEffectTask(RunAlexanderRay)];
                                                    made->state = 1;
                                                    made->place.vx = angle + (rand() & 0x7FF) + 0x400;
                                                    made->step.vx = 119;
                                                    made->place.vy = rand() % 0x800 - 0x400;
                                                    made->step.vy = (rand() % 0x2000 + 0x1000) / 30;
                                                    made->place.vz = -(rand() % 256 + 384);
                                                    made->valueD = rand() % 1000 + 1000;
                                                    PlayEffectSound(34, 64, 534, 535, 536);
                                                }
                                            } else {
                                                frame -= 30;
                                                if (frame < 5) {
                                                    if (!frame) {
                                                        made = &effect_tasks[StartEffectTask(RunAlexanderFlash)];
                                                        made->place.vx = 0;
                                                        made->place.vy = 0;
                                                        made->place.vz = 5000;
                                                        StartEffectTask(StartAlexanderBeams);
                                                    }
                                                } else {
                                                    frame -= 5;
                                                    if (frame < 20) {
                                                        if (!frame) {
                                                            StartEffectTask(RunAlexanderBlast);
                                                            for (i = 0; i < 40; i++) {
                                                                made = &effect_tasks[StartEffectTask(RunAlexanderBlastPiece)];
                                                                made->state = rand() % 3;
                                                                angle = rand() & 0xFFF;
                                                                amount = rand() % 4500 + 500;
                                                                made->place.vx = amount * rsin(angle) >> 12;
                                                                made->place.vy = 0;
                                                                made->place.vz = (amount * rcos(angle) >> 12) + 5000;
                                                                made->step.vy = -(rand() % 600 + 100);
                                                                made->stepD = -(rand() % 600 + 200);
                                                                made->valueD = rand() % 512 + 80;
                                                                *(s32 *)&made->valueC = rand() & 0xFFFFFF;
                                                            }
                                                            for (i = 0; i < CRACKS; i++) {
                                                                angle = rand() & 0xFFF;
                                                                amount = rand() % 4500 + 500;
                                                                ground_crack_middle->vx = amount * rsin(angle) >> 12;
                                                                ground_crack_middle->vz = (amount * rcos(angle) >> 12) + 5000;
                                                                for (j = 0; j < 3; j++) {
                                                                    angle += rand() % 0x500 + 0x200;
                                                                    ground_cracks[i].corners[j].vx = ground_crack_middle->vx + (rsin(angle) * 1000 >> 12);
                                                                    ground_cracks[i].corners[j].vy = 0;
                                                                    ground_cracks[i].corners[j].vz = ground_crack_middle->vz + (rcos(angle) * 1000 >> 12);
                                                                }
                                                            }
                                                            StartEffectTask(DrawAlexanderDarkTriangles);
                                                        }
                                                        if (frame == 19) {
                                                            WaitForEffectLoad();
                                                            EffectTexturesLoad(alexander_textures, 0, 0, 0);
                                                        }
                                                    } else {
                                                        frame -= 20;
                                                        if (frame < 21) {
                                                            if (!frame) {
                                                                StartEffectTask(RunAlexanderExplosionPicture);
                                                            }
                                                            if (frame == 2) {
                                                                FadeScreenToWhite(10);
                                                            }
                                                            if (frame == 19) {
                                                                FadeStageBrightness(0, 1);
                                                                NewEffectMessage(2);
                                                            }
                                                        } else {
                                                            stage_hide_flags = 0;
                                                            FadeScreenFromWhite(8);
                                                            for (i = 0; i < TARGETS; i++) {
                                                                if (summon_targets >> i & 1) {
                                                                    ShowTargetHit(i);
                                                                }
                                                            }
                                                            task->state = -1;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_alex 801B6AB0 StartAlexanderScene
 * WHAT IT DOES: Starts the summon.
 * HOW: The summon stands 5000 away from the middle of the targets, on the side of the actor that called it, and is
 *      turned round for one of the two sides. One of two camera scripts is taken by chance. Then the timetable starts and a part of the stage
 *      is hidden.
 * Entry: the targets as bits, the actor that called it. Exit: the matrix of the summon's own space.
 */
void StartAlexanderScene(s32 targets, s32 actor)
{
    SVECTOR center;

    EffectTexturesLoad(alexander_textures, 0, 0, 0);
    GetTargetsCentre(summon_targets = targets, &center);
    if (center.vz < battleModels[actor].z) {
        summon_turn.vy = 0x800;
        summon_space.t[2] = center.vz + 5000;
    } else {
        summon_space.t[2] = center.vz - 5000;
    }
    RotMatrixYXZ(&summon_turn, &summon_space);
    ParticlesClear();
    StartEffectTask(RunAlexanderParticles);
    if (rand() & 0x100) {
        CameraScriptStart(alexander_camera_script_a, &summon_space, actor);
    } else {
        CameraScriptStart(alexander_camera_script_b, &summon_space, actor);
    }
    StartEffectTask(RunAlexanderScene);
    stage_hide_flags |= 8;
}

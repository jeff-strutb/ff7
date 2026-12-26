/* The course of Barret's limit break Catastrophe. */
#include "catastrophe.h"

#define FRAMES_FOR_ALL_TARGETS 90
#define SHAKE_HEIGHT 100

extern void MoveCatastropheActor(void);
extern void RunCatastrophe(void);
extern void WaitForCatastropheEnd(void);
extern void ListCatastropheHits(void);

/*
 * @routine m_catastro 801B1D00 ShakeCatastropheCamera
 * WHAT IT DOES: Shakes the camera while the beam burns.
 * HOW: It stands above its place in one frame and below it in the next, for a hundred frames.
 * Entry: nothing; the running task holds the frame. Exit: how far the camera is moved up or down; 0 at the end.
 */
void ShakeCatastropheCamera(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame & 1) {
            cameraShakeY = SHAKE_HEIGHT;
        } else {
            cameraShakeY = -SHAKE_HEIGHT;
        }
        task->frame++;
        if (task->frame >= 100) {
            cameraShakeY = 0;
            task->state = -1;
        }
    }
}

/*
 * @routine m_catastro 801B42A8 MoveCatastropheActor
 * WHAT IT DOES: Moves Barret through his jump.
 * HOW: He waits for 54 frames, less one, goes up for ten with less speed in each, stays there while the beam burns, and falls for ten. Dust
 *      starts as he leaves the ground and as he is back. For a part of the time in the air a bit of his looks is set.
 * Entry: nothing; the running task holds the frame. Exit: his place among the actors.
 */
void MoveCatastropheActor(void)
{
    MovingEffectTask *task;
    s32 n;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        n = task->frame + 1;
        if (n >= JUMP_FRAME) {
            n -= JUMP_FRAME;
            if (n < JUMP_FRAMES) {
                if (n == 0) {
                    StartEffectTask(StartCatastropheDust);
                }
                battleModels[catastrophe_actor].place.vy = n * n * 200 / 2 - n * 2000;
            } else {
                n -= JUMP_FRAMES;
                if (n >= WAIT_FRAMES) {
                    n -= WAIT_FRAMES;
                    if (n < BEAM_FRAMES) {
                        if (n == 49) {
                            actorLooks[catastrophe_actor].flags |= 2;
                        } else if (n == BEAM_FRAMES - 1) {
                            actorLooks[catastrophe_actor].flags &= ~2;
                        }
                    } else {
                        n -= BEAM_FRAMES;
                        if (n < JUMP_FRAMES) {
                            battleModels[catastrophe_actor].place.vy = n * n * 200 / 2 - 10000;
                        } else {
                            StartEffectTask(StartCatastropheDust);
                            battleModels[catastrophe_actor].place.vy = 0;
                            task->state = -1;
                            return;
                        }
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_catastro 801B4538 WhitenCatastropheScreen
 * WHAT IT DOES: Hides the end of the beam behind a white screen.
 * HOW: The screen goes white in four frames, then the stage gets its light back, and the white goes away again in five.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void WhitenCatastropheScreen(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            FadeScreenToWhite(4);
        }
        if (task->frame == 4) {
            stage_colour_red.level = 0;
        }
        if (task->frame == 5) {
            FadeScreenFromWhite(5);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_catastro 801B45DC RunCatastrophe
 * WHAT IT DOES: Runs the timetable of Catastrophe.
 * HOW: Every frame works out where the muzzle of the gun is. The stage turns dark, smoke trails the gun, the ground is made ready while
 *      Barret is in the air, and the beam starts with its flash, its sound and the shaking of the camera. While it burns
 *      the battle is told of one hit in every nine frames, ten at most. At last the screen goes white for a moment and he
 *      lands with a sound.
 * Entry: nothing; the running task holds the frame. Exit: the muzzle's place.
 */
void RunCatastrophe(void)
{
    MovingEffectTask *task;
    MovingEffectTask *flash;
    EffectMessage *message;
    s32 n;

    task = &effect_tasks[current_effect_task];
    MakeMatrixRelative(&battle_camera_matrix, &actor_weapons[catastrophe_actor].matrix, catastrophe_work_matrix);
    ApplyMatrixSV(catastrophe_work_matrix, &muzzle_offset, &catastrophe_muzzle);
    catastrophe_muzzle.vx += catastrophe_work_matrix->t[0];
    catastrophe_muzzle.vy += catastrophe_work_matrix->t[1];
    catastrophe_muzzle.vz += catastrophe_work_matrix->t[2];
    if (!battle_paused) {
        n = task->frame;
        if (n < JUMP_FRAME) {
            if (n == 0) {
                stage_colour_red.red = 64;
                stage_colour_red.green = 16;
                stage_colour_red.blue = 0;
                FadeStageBrightness(0x500, 10);
            }
            if (n == 30) {
                StartEffectTask(StartCatastropheSmoke);
                PlayEffectSound(32, GetSoundPan(&battleModels[catastrophe_actor].place), 396);
            }
        } else {
            n -= JUMP_FRAME;
            if (n >= JUMP_FRAMES) {
                n -= JUMP_FRAMES;
                if (n < WAIT_FRAMES) {
                    if (n == 0) {
                        burning_ground_task = &effect_tasks[StartEffectTask(RunCatastropheGround)];
                    }
                } else {
                    n -= WAIT_FRAMES;
                    if (n < BEAM_FRAMES) {
                        if (n == 0) {
                            StartEffectTask(DrawCatastropheBeam);
                            flash = &effect_tasks[StartEffectTask(DrawCatastropheMuzzleFlash)];
                            flash->place = catastrophe_muzzle;
                            PlayEffectSound(32, GetSoundPan(&catastrophe_muzzle), 386);
                        }
                        if (n == BEAM_GROW_FRAMES) {
                            StartEffectTask(ShakeCatastropheCamera);
                        }
                        if (n >= BEAM_GROW_FRAMES) {
                            n -= BEAM_GROW_FRAMES;
                            if (n % 9 == 4 && catastrophe_next_hit < ACTORS) {
                                message = NewEffectMessage(10);
                                message->target = catastrophe_hits[catastrophe_next_hit].target;
                                message->number = catastrophe_hits[catastrophe_next_hit].number;
                                catastrophe_next_hit++;
                            }
                        }
                    } else {
                        n -= BEAM_FRAMES;
                        if (n < JUMP_FRAMES) {
                            if (n == 0) {
                                StartEffectTask(WhitenCatastropheScreen);
                            }
                        } else {
                            n -= JUMP_FRAMES;
                            if (n < 10) {
                                if (n == 0) {
                                    PlayEffectSound(32, GetSoundPan(&battleModels[catastrophe_actor].place), 56);
                                }
                            } else {
                                stage_hide_flags = 0;
                                task->state = -1;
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
 * @routine m_catastro 801B49CC WaitForCatastropheEnd
 * WHAT IT DOES: Gives the smoke its own drawing memory in every frame and notices the end of the show.
 * HOW: Changes between two halves of the memory. When no other task is left, the menu's text comes back.
 * Entry: nothing; the running task holds the half. Exit: the program's own packet pointer.
 */
void WaitForCatastropheEnd(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    catastrophe_packet = catastrophe_packets[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
        cinematicEffectActive = 0;
    }
}

/*
 * @routine m_catastro 801B4A34 ListCatastropheHits
 * WHAT IT DOES: Lists the ten hits in the order of the targets.
 * HOW: For each actor it goes through the battle's list of targets and takes down every hit that is his.
 * Entry: nothing. Exit: the list of hits, each with its target and its number.
 */
void ListCatastropheHits(void)
{
    s32 count;
    s32 number;
    s32 actor;

    count = 0;
    for (actor = 0; actor < ACTORS; actor++) {
        for (number = 0; number < ACTORS; number++) {
            if (effectTargetList[number] == actor) {
                catastrophe_hits[count].target = actor;
                catastrophe_hits[count].number = number;
                count++;
            }
        }
    }
}

/*
 * @routine m_catastro 801B4AB0 StartCatastrophe
 * WHAT IT DOES: Starts Catastrophe.
 * HOW: Sends the pictures to the texture memory, makes the space of the show at the depth of the targets' middle and turned to their side,
 *      shares the beam's frames out among the targets, and starts the timetable, the jump and the camera's script.
 * Entry: the targets as bits, Barret's number. Exit: nothing.
 */
void StartCatastrophe(s32 targets, s32 actor)
{
    EffectTexturesLoad(catastrophe_textures, 0, 0, 0);
    StartEffectTask(WaitForCatastropheEnd);
    catastrophe_targets = targets;
    catastrophe_actor = actor;
    GetTargetsCentre(catastrophe_targets, &catastrophe_centre);
    if (catastrophe_centre.vz < battleModels[actor].place.vz) {
        catastrophe_turn.vy = 0x800;
    }
    RotMatrixYXZ(&catastrophe_turn, &catastrophe_space);
    catastrophe_space.t[0] = 0;
    catastrophe_space.t[1] = 0;
    catastrophe_space.t[2] = catastrophe_centre.vz;
    catastrophe_target_frames = FRAMES_FOR_ALL_TARGETS / CountTargets(targets);
    catastrophe_first_frames = catastrophe_target_frames / 2;
    catastrophe_second_frames = catastrophe_target_frames - catastrophe_first_frames;
    ListCatastropheHits();
    effect_tasks[StartEffectTask(RunCatastrophe)].place = catastrophe_centre;
    StartEffectTask(MoveCatastropheActor);
    StartCatastropheCamera(catastrophe_camera_script, &catastrophe_space, actor);
    cinematicEffectActive = 1;
    stage_hide_flags |= 8;
}

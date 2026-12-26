/* The flight of the summon Bahamut ZERO through space, and the summon's start. */
#include "bahamut_zero.h"

/* How far the summon flies in one frame, in its own space. */
#define SET_FLIGHT_STEP(v) ((v).vx = 40, (v).vy = -200, (v).vz = -360)

extern SVECTOR bahamut_zero_flight_place;
extern TurnedWork *bahamut_zero_flight_work;

/*
 * @routine m_vahamut0 801B7320 MoveBahamutZeroTask
 * WHAT IT DOES: Moves the summon through its flight.
 * HOW: In frame 264 the battle is told to bring in the summon, very small. It flies for 25 frames and grows to an eighth of its size, then
 *      turns half round over 20 frames and gets slower. For 50 frames it stands at its full size. For the next 120 it is lit
 *      white and goes clear and solid by turns, small again in the first 45 of them. After 15 more it stands tilted at another
 *      place for 35 frames, and the battle is told to take it away.
 * Entry: nothing; the running task counts the frames. Exit: place, turn, size and light of the summon.
 */
void MoveBahamutZeroTask(void)
{
    MovingEffectTask *task;
    ActorModel *summon;
    EffectMessage *message;
    s32 frame;
    s32 part;
    s32 done;

    task = &effect_tasks[current_effect_task];
    summon = &ACTORS[SUMMON_ACTOR];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 264) {
        } else {
            frame -= 264;
            if (frame < 25) {
                if (!frame) {
                    message = NewEffectMessage(1);
                    ApplyMatrixSV(&bahamut_zero_space, &bahamut_zero_flight_place, &bahamut_zero_flight_work->turn);
                    message->x = bahamut_zero_flight_work->turn.vx + bahamut_zero_space.t[0];
                    message->y = bahamut_zero_flight_work->turn.vy + bahamut_zero_space.t[1];
                    message->z = bahamut_zero_flight_work->turn.vz + bahamut_zero_space.t[2];
                    message->angle = bahamut_zero_turn.vy;
                    summon->scale = 16;
                }
                bahamut_zero_flight_work->turn.vx = bahamut_zero_flight_work->turn.vz = 0;
                bahamut_zero_flight_work->turn.vy = 0x1000;
                if (frame > 1) {
                    RotMatrixYXZ(&bahamut_zero_flight_work->turn, &bahamut_zero_flight_work->matrix);
                    SET_FLIGHT_STEP(bahamut_zero_flight_work->turn);
                    ApplyMatrixSV(&bahamut_zero_flight_work->matrix, &bahamut_zero_flight_work->turn, &bahamut_zero_flight_work->turn);
                    bahamut_zero_flight_place.vx += bahamut_zero_flight_work->turn.vx;
                    bahamut_zero_flight_place.vy += bahamut_zero_flight_work->turn.vy;
                    bahamut_zero_flight_place.vz += bahamut_zero_flight_work->turn.vz;
                }
                done = (frame << 12) / 25;
                summon->scale = (done * 496 >> 12) + 16;
            } else {
                frame -= 25;
                if (frame < 55) {
                    part = frame;
                    if (!frame) {
                        summon->scale = 512;
                    }
                    if (frame < 15) {
                        done = (frame << 12) / 15;
                        done = EaseBahamutZeroProgress(done, -511);
                    } else {
                        frame -= 15;
                        if (frame < 20) {
                            done = (frame << 12) / 20;
                            summon->whole.turn.vy = bahamut_zero_turn.vy + (done * -0x800 >> 12);
                        } else {
                            frame -= 20;
                            done = (frame << 12) / 20;
                            done = EaseBahamutZeroProgress(done, 511);
                            summon->whole.turn.vy = bahamut_zero_turn.vy - 0x800;
                        }
                    }
                    bahamut_zero_flight_work->turn.vx = bahamut_zero_flight_work->turn.vz = 0;
                    bahamut_zero_flight_work->turn.vy = summon->whole.turn.vy - bahamut_zero_turn.vy;
                    RotMatrixYXZ(&bahamut_zero_flight_work->turn, &bahamut_zero_flight_work->matrix);
                    SET_FLIGHT_STEP(bahamut_zero_flight_work->turn);
                    ApplyMatrixSV(&bahamut_zero_flight_work->matrix, &bahamut_zero_flight_work->turn, &bahamut_zero_flight_work->turn);
                    done = (part << 12) / 55;
                    done = 0x1000 - EaseBahamutZeroProgress(done, 704);
                    bahamut_zero_flight_place.vx += bahamut_zero_flight_work->turn.vx * done >> 12;
                    bahamut_zero_flight_place.vy += bahamut_zero_flight_work->turn.vy * done >> 12;
                    bahamut_zero_flight_place.vz += bahamut_zero_flight_work->turn.vz * done >> 12;
                } else {
                    frame -= 55;
                    if (frame < 50) {
                        if (!frame) {
                            bahamut_zero_flight_place.vx = 0;
                            bahamut_zero_flight_place.vy = -9750;
                            bahamut_zero_flight_place.vz = -10500;
                            summon->scale = 0x1000;
                        }
                    } else {
                        frame -= 50;
                        if (frame < 120) {
                            if (!frame) {
                                summon->red = 255;
                                summon->green = 255;
                                summon->blue = 255;
                                summon->scale = 512;
                            }
                            done = (rsin((frame << 12) / 8) + 0x1000) / 2;
                            summon->transparency = done * 0x400 >> 12;
                            if (frame == 45) {
                                summon->scale = 0x1000;
                            }
                        } else {
                            frame -= 120;
                            if (frame < 15) {
                                if (!frame) {
                                    summon->transparency = 0;
                                }
                            } else {
                                frame -= 15;
                                if (frame < 35) {
                                    if (!frame) {
                                        bahamut_zero_flight_place.vx = 0;
                                        bahamut_zero_flight_place.vy = -10050;
                                        bahamut_zero_flight_place.vz = -10650;
                                        summon->whole.turn.vx = 384;
                                        summon->scale = 512;
                                    }
                                    if (frame == 34) {
                                        NewEffectMessage(2);
                                        task->state = -1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        ApplyMatrixSV(&bahamut_zero_space, &bahamut_zero_flight_place, &bahamut_zero_flight_work->turn);
        summon->whole.place.vx = bahamut_zero_flight_work->turn.vx + bahamut_zero_space.t[0];
        summon->whole.place.vy = bahamut_zero_flight_work->turn.vy + bahamut_zero_space.t[1];
        summon->whole.place.vz = bahamut_zero_flight_work->turn.vz + bahamut_zero_space.t[2];
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B7920 StageBahamutZeroSummon
 * WHAT IT DOES: Starts the summon.
 * HOW: The summon's space lies at the middle of the targets and is turned round for one of the two sides. The timetable, the flight and the camera
 *      script start, and the stage's rain is hidden. A random number is drawn for the script, but both ways are the same script.
 * Entry: the targets as bits, the actor that called it. Exit: the matrix of the summon's own space.
 */
void StageBahamutZeroSummon(s32 targets, s32 actor)
{
    SVECTOR center;

    EffectTexturesLoad((u8 *)bahamut_zero_archive, 0, 0, 0);
    GetTargetsCentre(bahamut_zero_targets = targets, &center);
    if (center.vz < battleModels[actor].z) {
        bahamut_zero_turn.vy = 0x800;
    }
    RotMatrixYXZ(&bahamut_zero_turn, &bahamut_zero_space);
    bahamut_zero_space.t[2] = center.vz;
    StartEffectTask(LeadBahamutZeroSummon);
    StartEffectTask(MoveBahamutZeroTask);
    if (rand() & 0x100) {
        StartBahamutZeroCameraScript(bahamut_zero_camera_script, &bahamut_zero_space, actor);
    } else {
        StartBahamutZeroCameraScript(bahamut_zero_camera_script, &bahamut_zero_space, actor);
    }
    stage_hide_flags |= HIDE_RAIN;
}

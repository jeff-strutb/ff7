/* The flight of the summon Bahamut: how it comes down out of the sky, rises again and is gone, and the whirl it comes down in. */
#include "bahamut_program.h"

#define SKY_HEIGHT 27500                /* where the summon comes from */
#define WHIRL_MODEL_HEIGHT 2000         /* the model itself is 1709 high */
#define WHIRL_FRAMES 55
#define LARGEST_SCALE 0x7FFF

extern ModelDrawRequest whirl_request;
extern ModelDrawRequest whirl_flicker_request;
extern SVECTOR whirl_turn;
extern MATRIX whirl_flicker_matrix;
extern VECTOR whirl_scale;
extern s32 whirl_flicker;
extern SVECTOR flight_place;
extern SVECTOR *flight_work;

/*
 * @routine m_vahamut 801B2970 DrawBahamutWind
 * WHAT IT DOES: Draws the whirl the summon comes down in, for 55 frames.
 * HOW: Two models at the summon's place. The first turns and is stretched so that it reaches most of the way up to where the summon came
 *      from. The second turns the other way, and in every other frame it is a sixteenth nearer to black, so that it flickers. Both fade out from the
 *      first frame on.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutWind(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 done;
    long stretch;               /* the kind of number Sony's VECTOR holds */

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    done = (task->frame << 12) / WHIRL_FRAMES;
    stretch = (battleModels[SUMMON_ACTOR].y + SKY_HEIGHT << 12) / WHIRL_MODEL_HEIGHT;
    whirl_scale.vy = stretch <= LARGEST_SCALE ? stretch : LARGEST_SCALE;
    whirl_turn.vy = task->frame * 128;
    RotMatrixYXZ(&whirl_turn, matrix);
    ScaleMatrix(matrix, &whirl_scale);
    matrix->t[0] = battleModels[SUMMON_ACTOR].x;
    matrix->t[1] = battleModels[SUMMON_ACTOR].y + 2000;
    matrix->t[2] = battleModels[SUMMON_ACTOR].z;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    whirl_request.fade = done;
    battle_packet_pointer = DrawEffectModel(&whirl_request, battle_frame->depths, 12, battle_packet_pointer);
    MulMatrix0(&summon_view, &whirl_flicker_matrix, matrix);
    SetRotMatrix(matrix);
    if (whirl_flicker) {
        whirl_flicker_request.fade = done;
    } else {
        whirl_flicker_request.fade = done + ((0x1000 - done) * 256 >> 12);
    }
    whirl_flicker ^= 1;
    battle_packet_pointer = DrawEffectModel(&whirl_flicker_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= WHIRL_FRAMES) {
            task->state = -1;
        }
        task->place.vy += task->step.vy;
        RotMatrixY(-160, &whirl_flicker_matrix);
    }
}

/*
 * @routine m_vahamut 801B37F8 MoveBahamut
 * WHAT IT DOES: Moves the summon through its flight.
 * HOW: In frame 84 the battle is told to bring in the summon, turned to the targets and at three quarters of its size. For 60 frames it comes down
 *      from 27500 above the ground to 4000 and slows down on the way. In the next 65 it rises by 3000, slowly at first. After 104 more at 7000
 *      the battle is told to take it away. The height is kept in the summon's own space and turned into the battle's in every frame.
 * Entry: nothing; the running task counts the frames. Exit: place and size of the summon.
 */
void MoveBahamut(void)
{
    MovingEffectTask *task;
    ActorState *summon;
    EffectMessage *message;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    summon = &battleModels[SUMMON_ACTOR];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 84) {
        } else {
            frame -= 84;
            if (frame < 60) {
                if (!frame) {
                    message = NewEffectMessage(1);
                    ApplyMatrixSV(&summon_space, &flight_place, flight_work);
                    message->x = flight_work->vx + summon_space.t[0];
                    message->y = flight_work->vy + summon_space.t[1];
                    message->z = flight_work->vz + summon_space.t[2];
                    message->angle = summon_turn.vy + 0x800;
                    summon->scale = 0xC00;
                }
                done = (frame << 12) / 60;
                done = EaseBahamutMove(done, 640);
                flight_place.vy = (done * (SKY_HEIGHT - 4000) >> 12) - SKY_HEIGHT;
            } else {
                frame -= 60;
                if (frame < 65) {
                    done = (frame << 12) / 65;
                    done = EaseBahamutMove(done, -511);
                    flight_place.vy = (done * -3000 >> 12) - 4000;
                } else {
                    frame -= 65;
                    if (frame < 105) {
                        if (!frame) {
                            flight_place.vy = -7000;
                        }
                        if (frame == 104) {
                            NewEffectMessage(2);
                            task->state = -1;
                        }
                    }
                }
            }
        }
        ApplyMatrixSV(&summon_space, &flight_place, flight_work);
        summon->x = flight_work->vx + summon_space.t[0];
        summon->y = flight_work->vy + summon_space.t[1];
        summon->z = flight_work->vz + summon_space.t[2];
        task->frame++;
    }
}

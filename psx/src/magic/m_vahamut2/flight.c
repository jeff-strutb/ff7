/* The flight of the summon Neo Bahamut. */
#include "neo_bahamut.h"

#define COME_FRAME 207                  /* the summon appears */

/* A place on a straight way; done is 0x1000 at its end. */
#define PART_WAY(from, way, done) (((way) * (done) >> 12) + (from))

extern SVECTOR neo_bahamut_flight_place;
extern ActorState *neo_bahamut_actor;

/*
 * @routine m_vahamut2 801B7340 MoveNeoBahamut
 * WHAT IT DOES: Moves the summon through its flight.
 * HOW: In frame 207 the battle is told to bring in the summon, turned to the targets. For 110 frames it rises from below the sea of clouds. It hangs
 *      there for 112, then goes back 8000 in 15 frames, and its mouth goes with it. After 74 more the battle is told to take it away. The place is
 *      kept in the summon's own space and turned into the battle's in every frame.
 * Entry: nothing; the running task counts the frames. Exit: the place of the summon and of its mouth (neo_bahamut_mouth).
 */
void MoveNeoBahamut(void)
{
    MovingEffectTask *task;
    EffectMessage *message;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < COME_FRAME) {
            task->frame++;
            return;
        }
        frame -= COME_FRAME;
        if (frame < 110) {
            if (!frame) {
                message = NewEffectMessage(1);
                ApplyMatrixSV(&neo_bahamut_space, &neo_bahamut_flight_place, neo_bahamut_flight_work);
                message->x = neo_bahamut_flight_work->vx + neo_bahamut_space.t[0];
                message->y = neo_bahamut_flight_work->vy + neo_bahamut_space.t[1];
                message->z = neo_bahamut_flight_work->vz + neo_bahamut_space.t[2];
                message->angle = neo_bahamut_turn.vy + 0x800;
            }
            done = (frame << 12) / 110;
            done = EaseNeoBahamutValue(done, 992);
            neo_bahamut_flight_place.vy = PART_WAY(-10000, 11200, done);
        } else {
            frame -= 110;
            if (frame < 112) {
            } else {
                frame -= 112;
                if (frame < 15) {
                    done = (frame << 12) / 15;
                    done = EaseNeoBahamutValue(done, 448);
                    neo_bahamut_mouth.vx = neo_bahamut_flight_place.vx = PART_WAY(0, 0, done);
                    neo_bahamut_mouth.vy = (neo_bahamut_flight_place.vy = PART_WAY(1200, 0, done)) - 2700;
                    neo_bahamut_mouth.vz = (neo_bahamut_flight_place.vz = PART_WAY(-10000, -8000, done)) + 2500;
                } else {
                    frame -= 15;
                    if (frame < 75) {
                        if (frame == 74) {
                            NewEffectMessage(2);
                        }
                    } else {
                        task->state = -1;
                        return;
                    }
                }
            }
        }
        ApplyMatrixSV(&neo_bahamut_space, &neo_bahamut_flight_place, neo_bahamut_flight_work);
        neo_bahamut_actor->x = neo_bahamut_flight_work->vx + neo_bahamut_space.t[0];
        neo_bahamut_actor->y = neo_bahamut_flight_work->vy + neo_bahamut_space.t[1];
        neo_bahamut_actor->z = neo_bahamut_flight_work->vz + neo_bahamut_space.t[2];
        task->frame++;
    }
}

/* The volleys of ice shards of the spell Ice 3 on all targets. */
#include "ice3_all.h"

#define VOLLEYS 6
#define SHARDS 6                        /* in a volley */
#define FADING_VOLLEYS 3                /* the first ones go out again, the later ones stay until the end */
#define END_FRAME 26

extern s16 ice3_all_shard_turns_x[SHARDS];
extern s16 ice3_all_shard_turns_y[SHARDS];
extern s16 ice3_all_volley_frames[VOLLEYS];
extern s16 ice3_all_volley_flight_frames[VOLLEYS];
extern s16 ice3_all_volley_turns_x[VOLLEYS];
extern s16 ice3_all_volley_turns_y[VOLLEYS];

extern void RunIce3AllStuckShard(void);
extern void RunIce3AllShard(void);

/*
 * @routine m_brizag2 801B438C RunIce3AllShards
 * WHAT IT DOES: Sends six volleys of six shards at the middle of the targets.
 * HOW: Tables give the frame of each volley, how long it flies, and the turn of every shard and volley. The screen goes white at frame 24 and comes
 *      back from 26 on, where the task ends.
 * Entry: nothing; the running task holds place and size. Exit: nothing.
 */
void RunIce3AllShards(void)
{
    Ice3Task *task;
    Ice3Task *shard;
    s32 volley;
    s32 reach;
    s32 size;
    s32 i;

    if (!battle_paused) {
        task = RUNNING(Ice3Task);
        volley = task->volley;
        if (task->frame == ice3_all_volley_frames[volley] && volley < VOLLEYS) {
            reach = task->size;
            if (reach > 1000) {
                reach = 1000;
            }
            size = (reach << 12) / 1250;
            for (i = 0; i < SHARDS; i++) {
                if (volley < FADING_VOLLEYS) {
                    shard = START(Ice3Task, RunIce3AllShard);
                    shard->distance = rand() % 2000 + 4000;
                    shard->lastFrame = ice3_all_volley_flight_frames[volley] + (shard->distance & 3);
                    shard->speed = shard->distance / shard->lastFrame;
                } else {
                    shard = START(Ice3Task, RunIce3AllStuckShard);
                    shard->distance = rand() % 2000 + 4000;
                    shard->speed = shard->distance / (ice3_all_volley_flight_frames[volley] + (shard->distance & 3));
                    shard->lastFrame = 24 - ice3_all_volley_frames[volley];
                }
                shard->place = task->place;
                shard->turnX = ice3_all_shard_turns_x[i] + ice3_all_volley_turns_x[volley];
                shard->turnY = ice3_all_shard_turns_y[i] + ice3_all_volley_turns_y[volley];
                shard->size = size;
            }
            volley++;
            task->volley = volley;
        }
        if (task->frame == END_FRAME - 2) {
            FadeScreenToWhite(1);
        } else if (task->frame == END_FRAME) {
            FadeScreenFromWhite(4);
            task->state = -1;
        }
        task->frame++;
    }
}

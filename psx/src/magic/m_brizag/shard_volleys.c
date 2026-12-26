/* The volleys of ice shards of the spell Ice 3 and what follows them. */
#include "ice3.h"

#define VOLLEYS 6
#define SHARDS 6                        /* in a volley */
#define FADING_VOLLEYS 3                /* the first ones go out again, the later ones stay until the block comes */
#define BLOCK_FRAME 26

extern s16 ice3_shard_turns_x[SHARDS];
extern s16 ice3_shard_turns_y[SHARDS];
extern s16 ice3_volley_frames[VOLLEYS];
extern s16 ice3_volley_flight_frames[VOLLEYS];
extern s16 ice3_volley_turns_x[VOLLEYS];
extern s16 ice3_volley_turns_y[VOLLEYS];

/*
 * @routine m_brizag 801B210C RunIce3Shards
 * WHAT IT DOES: Sends six volleys of six shards at the target and then puts the block of ice in their place.
 * HOW: Tables give the frame of each volley, how long it flies, and the turn of every shard and volley. The screen goes white at frame 24 for the
 *      change. At 26 the block starts, the kind that bursts when the ribbons came first, and the task ends. Alone it also darkens the stage.
 * Entry: nothing; the running task holds place, size and whether the ribbons came first. Exit: the colour and the darkness of the stage.
 */
void RunIce3Shards(void)
{
    Ice3Task *task;
    Ice3Task *piece;
    void (*run)(void);
    s32 volley;
    s32 reach;
    s32 size;
    s32 i;

    if (!battle_paused) {
        task = RUNNING(Ice3Task);
        volley = task->volley;
        if (task->frame == ice3_volley_frames[volley] && volley < VOLLEYS) {
            reach = task->size;
            if (reach > 1000) {
                reach = 1000;
            }
            size = (reach << 12) / 1250;
            for (i = 0; i < SHARDS; i++) {
                if (volley < FADING_VOLLEYS) {
                    piece = START(Ice3Task, RunIce3Shard);
                    piece->distance = rand() % 2000 + 4000;
                    piece->value = ice3_volley_flight_frames[volley] + (piece->distance & 3);
                    piece->speed = piece->distance / piece->value;
                } else {
                    piece = START(Ice3Task, RunIce3StuckShard);
                    piece->distance = rand() % 2000 + 4000;
                    piece->speed = piece->distance / (ice3_volley_flight_frames[volley] + (piece->distance & 3));
                    piece->value = 24 - ice3_volley_frames[volley];
                }
                piece->place = task->place;
                piece->turnX = ice3_shard_turns_x[i] + ice3_volley_turns_x[volley];
                piece->turnY = ice3_shard_turns_y[i] + ice3_volley_turns_y[volley];
                piece->size = size;
            }
            volley++;
            task->volley = volley;
        }
        if (task->frame == BLOCK_FRAME - 2) {
            FadeScreenToWhite(1);
        } else if (task->frame == BLOCK_FRAME) {
            FadeScreenFromWhite(4);
            if (task->value) {
                run = RunIce3Burst;
            } else {
                run = RunIce3Melt;
            }
            piece = START(Ice3Task, run);
            piece->place = task->place;
            piece->size = (task->size << 12) / 1000;
            task->state = -1;
        }
        if (!task->value) {
            if (task->frame < 10) {
                STAGE_COLOUR.r = STAGE_COLOUR.g = STAGE_COLOUR.b = 0;
                stage_fade_level = task->frame * 204;
            } else {
                stage_fade_level = 0x800;
            }
        }
        task->frame++;
    }
}

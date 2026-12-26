/* The motorcycle chase from its start to its end, frame by frame. */
#include "ff7.h"
#include "highway.h"

/*
 * @routine highway 800A00D0 RunChase
 * WHAT IT DOES: plays the chase. The program that loads it jumps to its first instruction.
 * HOW: takes the kind of chase and the high score from the saved variables, sets everything up and
 *      then makes one frame after another: camera and road, riders, fade, the road's picture, sky, effects, then
 *      the arcade's scores or the story's gauges. Each frame waits for the last one's drawing, stops the processor
 *      that draws, clears the picture and draws the three orders: far things, the main one, and what lies on top.
 * Entry: the saved variables 371 (kind of chase), 621 and 622 (high score). Exit: the arcade leaves score and high
 *        score in 619 to 622, the story what strength the five have left in 372 to 381.
 */
void RunChase(void)
{
    s32 unused[4];
    s32 i;
    Frame *next;

    i = 371;
    chase_in_arcade = savedVars[i++];
    chase_begun = 1;
    chase_score = 0;
    chase_high_score = 0;
    chase_high_score = saved_chase_record_high << 8;
    chase_high_score += saved_chase_record_low;
    LoadChaseFiles();
    SetUpChaseFrames();
    SetUpChase();
    StartHighwayMusic();
    PlayHighwaySound(179, 4, 0);
    PlayHighwaySound(299, 3, 0);
    while (!chase_over) {
        model_ot = &chase_frame->mainOt[rider_order_shift + 75];
        ReadHighwayButtons();
        RunHighwayEvents();
        AdvanceHighwayRoad();
        RunHighwayActors(chase_place, chase_frame);
        if (chase_fade) {
            chase_fade = FadeChasePicture(chase_frame, chase_fade);
        }
        DrawChaseRoad(chase_frame);
        DrawChaseBackdrop(chase_frame);
        RunHighwayEffects(chase_frame);
        if (chase_in_arcade == 1) {
            DrawChaseArcadeScore(chase_frame);
        } else {
            DrawStrengthGauges(chase_frame);
        }
        AimHighwayCamera(chase_place);
        DrawSync(0);
        VSync(2);
        ResetGraph(1);
        PutDrawEnv(&chase_frame->draw);
        PutDispEnv(&chase_frame->disp);
        ClearImage(&chase_frame->draw.clip, 0, 0, 0);
        DrawOTag(&chase_frame->farOt[19]);
        DrawOTag(&chase_frame->mainOt[0xFFF]);
        DrawOTag(&chase_frame->topOt[9]);
        next = chase_frames;
        chase_frame_parity[0] ^= 1;
        if (chase_frame == next) {
            next++;
        }
        chase_frame = next;
        ClearOTagR(chase_frame->mainOt, 0x1000);
        ClearOTagR(chase_frame->farOt, 20);
        ClearOTagR(chase_frame->topOt, 10);
        FreeChasePolygons(&chase_frame->packets);
    }
    if (chase_in_arcade == 1) {
        if (chase_score > chase_high_score) {
            chase_high_score = chase_score;
        }
        saved_chase_record_high = ((u8 *)&chase_high_score)[1];
        saved_chase_record_low = chase_high_score;
        saved_chase_score_high = (u32)chase_score >> 8;
        saved_chase_score_low = chase_score;
    } else {
        savedVars[i++] = chase_strengths[0].left;
        savedVars[i++] = chase_strengths[0].left >> 8;
        savedVars[i++] = chase_strengths[1].left;
        savedVars[i++] = chase_strengths[1].left >> 8;
        savedVars[i++] = chase_strengths[3].left;
        savedVars[i++] = chase_strengths[3].left >> 8;
        savedVars[i++] = chase_strengths[2].left;
        savedVars[i++] = chase_strengths[2].left >> 8;
        savedVars[i++] = chase_strengths[4].left;
        savedVars[i++] = chase_strengths[4].left >> 8;
    }
}

/*
 * @routine highway 800A0554 MeasureChaseFrameTime
 * WHAT IT DOES: notes how many lines the screen has drawn since the last frame, a measure of the work done.
 *               Nothing is known to call it.
 * HOW: asks the library.
 * Entry: nothing. Exit: chase_frame_lines.
 */
void MeasureChaseFrameTime(void)
{
    chase_frame_lines = VSync(1);
}

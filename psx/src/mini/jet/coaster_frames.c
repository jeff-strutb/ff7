/* The shooting coaster's main loop. */
#include "ff7.h"
#include "coaster.h"

/*
 * @routine jet 800A0450 CoasterRun
 * WHAT IT DOES: The shooting coaster from start to end: it sets the game up, runs one frame after another and stops
 *      the music again.
 * HOW: The loop ends 16 places before the track's end, or when coaster_is_over is set. In a frame the pad is read, the
 *      camera moves on, the lists of track pieces are brought up to date and everything is drawn into the packets of
 *      the display that is not shown. The picture is only shown once coaster_picture_is_on is set. While the game is paused the
 *      word for it is drawn and nothing moves. The noise of the ride is silent below a speed of 0x4000.
 * Entry: nothing. Exit: the score.
 */
u16 CoasterRun(void)
{
    RECT area;
    Display *next;

    SetUpCoasterGame();
    SetDrawMode(&coaster_draw_mode, 0, 1, GetTPage(1, 1, 768, 0), 0);
    coaster_turns = coaster_loaded_turns;
    CoasterChooseTrack(0, 0);
    coaster_left_rail = coaster_chosen_track;
    CoasterChooseTrack(1, 0);
    coaster_right_rail = coaster_chosen_track;
    StartCoasterSounds();
    SetFogNearFar(coaster_fog_near, coaster_fog_far, 256);
    coaster_shot_node[0] = CreateCoasterInstance(30, 0, 0, 1, &coaster_root_node, 1200, 50, 3000, 0, 1000, 0);
    while (1) {
        if (coaster_step * 4 > coaster_track_length - 16) {
            break;
        }
        if (coaster_is_over == 1) {
            break;
        }
        CoasterReadPad();
        if (coaster_is_paused == 0) {
            CoasterMoveCar();
            AddCoasterScenery(coaster_speed);
            CoasterSetTrackView();
            DrawCoasterTrack();
            DrawCoasterScenery();
            ShowCoasterHit(coaster_display, coaster_shot_model, 5, 40, 0);
            RemoveCoasterScenery(coaster_speed);
            RunCoasterTargets(coaster_display);
            CoasterDrawNumber(coaster_score, 244, 200, 0, 0);
            CoasterDrawPicture(7, 204, 200, 39, 17, 0, 0, 39, 17, 0);
            CoasterDrawPicture(11, 18, 86, 12, 140, 0, 112, 12, 140, 0);
            CoasterDrawPowerGauge();
            if (coaster_speed < 0x4000) {
                coaster_car_volume = 0;
            } else {
                coaster_car_volume = 127;
            }
        } else {
            CoasterDrawPicture(9, 202, 192, 96, 32, 0, 80, 96, 32, 0);
            coaster_car_volume = 0;
            coaster_beam_volume = 0;
        }
        SetCoasterVolumes();
        CoasterSetBlendPages();
        CoasterDrawPicture(10, 200, 192, 111, 31, 0, 48, 112, 32, 0);
        DrawSync(0);
        VSync(0);
        ResetGraph(1);
        PutDrawEnv(&coaster_display->draw);
        PutDispEnv(&coaster_display->disp);
        ClearImage(&coaster_display->draw.clip, 0, 0, 0);
        if (coaster_picture_is_on != 0) {
            DrawOTag(&coaster_display->ot[4095]);
            DrawOTag(&coaster_display->ot2[179]);
        }
        next = coaster_displays;
        coaster_zero_each_frame = 0;
        if (coaster_display == next) {
            next++;
        }
        coaster_display = next;
        ClearOTagR(next->ot, 4096);
        ClearOTagR(coaster_display->ot2, 180);
        CoasterResetPackets(&coaster_display->packets);
    }
    sound_command.command = 184;
    sound_command.values[0] = 0;
    RunSoundCommand();
    return coaster_score;
}

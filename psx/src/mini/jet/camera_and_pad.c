/* The coaster's camera, which rides along the track, and what the pad does. */
#include "ff7.h"
#include "coaster.h"

#define PAD_L2 0x0001
#define PAD_R2 0x0002
#define PAD_L1 0x0004
#define PAD_R1 0x0008
#define PAD_TRIANGLE 0x0010
#define PAD_CIRCLE 0x0020
#define PAD_CROSS 0x0040
#define PAD_SQUARE 0x0080
#define PAD_START 0x0800
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000

/*
 * @routine jet 800A2BE0 CoasterSetUpCamera
 * WHAT IT DOES: Sets the camera up: its first place and the tracks it can ride on.
 * HOW: Takes the tables of the loaded file over, chooses track 0 and switches the pad to playing.
 * Entry: nothing. Exit: coaster_start_place, coaster_track_offsets, coaster_track_lengths and coaster_is_playing are set.
 */
void CoasterSetUpCamera(void)
{
    coaster_start_place.vy = -7030;
    coaster_start_place.vx = 0;
    coaster_start_place.vz = 200;
    coaster_track_lengths = coaster_loaded_track_lengths;
    coaster_track_offsets = coaster_loaded_track_offsets;
    CoasterChooseTrack(0, 3);
    coaster_is_playing = 1;
}

/*
 * @routine jet 800A2C50 CoasterMoveCar
 * WHAT IT DOES: Moves the car on by one frame and lets the camera look along the track from it.
 * HOW: The slope of the track changes the speed: it is slowed down above 43000 and gets faster below 120000. The
 *      view's matrix is the turn of the track with the signs changed, then the car's lean to the side.
 * Entry: nothing. Exit: coaster_car_position, coaster_speed, the car's place coaster_car_place, the camera's place coaster_camera and the view
 *      coaster_view.
 */
void CoasterMoveCar(void)
{
    VECTOR place;
    SVECTOR turn;
    SVECTOR view;
    s32 push;

    GetTrackPlace(coaster_car_position, -100, &place, &turn);
    coaster_car_position += coaster_speed;
    coaster_car_place.vx = place.vx;
    coaster_car_place.vy = place.vy;
    coaster_car_place.vz = place.vz;
    if (turn.vx < 0) {
        turn.vx += 0x1000;
    }
    coaster_lean.vz = -turn.vz;
    push = rsin(turn.vx) / 15;
    if (push > 0 && coaster_speed > 43000) {
        coaster_speed -= push;
    }
    if (push < 0 && coaster_speed < 120000) {
        coaster_speed -= push;
    }
    coaster_camera.vx = place.vx;
    coaster_camera.vy = place.vy;
    coaster_camera.vz = place.vz;
    view.vx = -turn.vx;
    view.vy = -turn.vy;
    view.vz = 0;
    RotMatrix(&view, &coaster_view);
    RotMatrix(&coaster_lean, &coaster_lean_matrix);
    CompMatrix(&coaster_lean_matrix, &coaster_view, &coaster_view);
}

/*
 * @routine jet 800A2DE4 CoasterChooseTrack
 * WHAT IT DOES: Chooses one of the loaded tracks.
 * HOW: The length is always that of the first track, whichever is chosen.
 * Entry: the number of the track, and a value not used. Exit: coaster_chosen_track is its first place, coaster_track_length the length.
 */
void CoasterChooseTrack(u8 track, s32 unused)
{
    s32 offset;

    offset = coaster_track_offsets[track];
    coaster_chosen_track = (SVECTOR *)(coaster_tracks + offset);
    coaster_track_length = *coaster_track_lengths;
}

/*
 * @routine jet 800A2E30 CoasterDoNothing
 * WHAT IT DOES: Nothing; nothing calls it either.
 * HOW: It is empty.
 * Entry: nothing. Exit: nothing.
 */
void CoasterDoNothing(void)
{
}

/*
 * @routine jet 800A2E38 CoasterReadPad
 * WHAT IT DOES: Reads the pad: it moves the sight, fires the beams and pauses the ride.
 * HOW: The sight moves by 5 and stays within 320 by 240. The beams fire in every second frame while the button is held.
 *      That costs power, which comes back while it is not. With coaster_is_playing at 0 the pad moves the fog, the point
 *      coaster_test_point and the speed instead; nothing sets that. Start pauses or goes on, once for each press.
 * Entry: nothing. Exit: the sight, coaster_is_firing, coaster_power, coaster_beam_phase and coaster_is_paused.
 */
void CoasterReadPad(void)
{
    s32 pad;

    pad = PadReadBoth(1);
    if (coaster_is_paused == 0) {
        coaster_pad_direction = 0;
        coaster_pad_unread = 0;
        if (pad & PAD_LEFT) {
            coaster_pad_direction = 4;
        }
        if (pad & PAD_RIGHT) {
            coaster_pad_direction = 6;
        }
        if (pad & PAD_UP) {
            coaster_pad_direction = 8;
            if (pad & PAD_LEFT) {
                coaster_pad_direction = 7;
            }
            if (pad & PAD_RIGHT) {
                coaster_pad_direction = 9;
            }
        }
        if (pad & PAD_DOWN) {
            coaster_pad_direction = 2;
            if (pad & PAD_LEFT) {
                coaster_pad_direction = 1;
            }
            if (pad & PAD_RIGHT) {
                coaster_pad_direction = 3;
            }
        }
        if (coaster_is_playing == 1) {
            if (pad & PAD_DOWN) {
                coaster_sight_y += 5;
            }
            if (pad & PAD_UP) {
                coaster_sight_y -= 5;
            }
            if (pad & PAD_LEFT) {
                coaster_sight_x -= 5;
            }
            if (pad & PAD_RIGHT) {
                coaster_sight_x += 5;
            }
            coaster_is_firing = 0;
            if (pad & PAD_CIRCLE) {
                SetBeamSound(coaster_power);
                if (coaster_power > 8) {
                    coaster_power--;
                }
                if (coaster_fire_delay == 0) {
                    coaster_fire_delay = 1;
                    coaster_is_firing = 1;
                    coaster_beam_phase = (u32)(u8)(coaster_beam_phase + 3) % 15;
                } else {
                    coaster_fire_delay--;
                }
            } else {
                SetBeamSound(0);
                if (coaster_power < 128) {
                    coaster_power++;
                }
            }
            if (coaster_sight_x > 320) {
                coaster_sight_x = 320;
            }
            if (coaster_sight_x < 0) {
                coaster_sight_x = 0;
            }
            if (coaster_sight_y > 240) {
                coaster_sight_y = 240;
            }
            if (coaster_sight_y < 0) {
                coaster_sight_y = 0;
            }
        }
        if (coaster_is_playing == 0) {
            if (pad & PAD_DOWN) {
                coaster_fog_far -= 10;
            }
            if (pad & PAD_UP) {
                coaster_fog_far += 10;
            }
            if (pad & PAD_LEFT) {
                coaster_fog_near -= 10;
            }
            if (pad & PAD_RIGHT) {
                coaster_fog_near += 10;
            }
            if (pad & PAD_CROSS) {
                coaster_test_point.vz -= 100;
            }
            if (pad & PAD_TRIANGLE) {
                coaster_test_point.vz += 100;
            }
            if (pad & PAD_SQUARE) {
                coaster_test_point.vx -= 100;
            }
            if (pad & PAD_CIRCLE) {
                coaster_test_point.vx += 100;
            }
            if (pad & PAD_R1) {
                coaster_test_point.vy -= 100;
            }
            if (pad & PAD_R2) {
                coaster_test_point.vy += 100;
            }
            if (pad & PAD_L1) {
                coaster_speed += 0x400;
            }
            if (pad & PAD_L2) {
                if (coaster_speed >= 0x400) {
                    coaster_speed -= 0x400;
                }
            }
            if (pad & PAD_START) {
                coaster_speed = 0;
            }
        }
    }
    if (pad & PAD_START) {
        coaster_start_frames++;
    } else {
        coaster_start_frames = 0;
    }
    if (coaster_start_frames == 1) {
        if (coaster_is_paused == 1) {
            coaster_is_paused = 0;
        } else {
            coaster_is_paused = 1;
        }
        PlayCoasterSound(59);
    }
}

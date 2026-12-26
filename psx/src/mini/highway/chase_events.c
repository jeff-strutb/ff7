/* The course of the motorcycle chase: its sounds, the road that passes, the events along it and the fade. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

/*
 * @routine highway 800AD854 FadeOutHighwaySounds
 * WHAT IT DOES: lets the music and the sounds fade out.
 * HOW: commands 193 and 185 of the sound program, over 240 steps down to 0.
 * Entry: nothing. Exit: the sound program works on it.
 */
__inline__ void FadeOutHighwaySounds(void)
{
    sound_command[0] = 193;
    sound_first_value = 240;
    sound_second_value = 0;
    RunSoundCommand();
    sound_command[0] = 185;
    sound_first_value = 240;
    sound_second_value = 0;
    RunSoundCommand();
}

/*
 * @routine highway 800AD8C8 StartHighwayMusic
 * WHAT IT DOES: begins the chase's music at full volume.
 * HOW: commands 192 and 184 for the volumes and 16 for the song.
 * Entry: nothing. Exit: the song plays.
 */
void StartHighwayMusic(void)
{
    sound_command[0] = 192;
    sound_first_value = 127;
    RunSoundCommand();
    sound_command[0] = 184;
    sound_first_value = 127;
    RunSoundCommand();
    sound_command[0] = 16;
    sound_first_value = chase_song;
    RunSoundCommand();
}

/*
 * @routine highway 800AD94C PlayHighwaySound
 * WHAT IT DOES: plays a sound on one of four channels.
 * HOW: commands 40 to 43. Channels 1 and 2 can be kept for some frames; until then other sounds are left out there. A
 *      negative time breaks in: the channel gets the sound at once, and is kept for that time.
 * Entry: sound = its number, 0 for silence, channel = 1 to 4, time = frames the channel is kept. Exit: sound_first_kept and
 *      sound_second_kept.
 */
__inline__ void PlayHighwaySound(s32 sound, s32 channel, s32 time)
{
    s32 isKept;

    isKept = 0;
    if (channel == 1 && sound_first_kept > 0) {
        isKept = 1;
    }
    if (channel == 2 && sound_second_kept > 0) {
        isKept = 1;
    }
    if (channel == 1 && time < 0) {
        sound_command[0] = 40;
        sound_first_value = 0;
        sound_second_value = sound;
        RunSoundCommand();
        isKept = 0;
    }
    if (channel == 2 && time < 0) {
        sound_command[0] = 41;
        sound_first_value = 0;
        sound_second_value = sound;
        RunSoundCommand();
        isKept = 0;
    }
    if (isKept != 1) {
        if (channel == 1) {
            sound_command[0] = 40;
        }
        if (channel == 2) {
            sound_command[0] = 41;
        }
        if (channel == 3) {
            sound_command[0] = 42;
        }
        if (channel == 4) {
            sound_command[0] = 43;
        }
        sound_first_value = 64;
        sound_second_value = sound;
        RunSoundCommand();
    }
    if (!isKept) {
        if (channel == 1) {
            sound_first_kept = time;
        }
        if (channel == 2) {
            sound_second_kept = time;
        }
    }
    if (channel == 1 && time < 0) {
        sound_first_kept = -time;
    }
    if (channel == 2 && time < 0) {
        sound_second_kept = -time;
    }
}

/*
 * @routine highway 800ADB20 SetHighwaySoundPitch
 * WHAT IT DOES: changes the pitch of a sound channel.
 * HOW: commands 176 to 179.
 * Entry: value = the pitch, channel = 1 to 4. Exit: nothing.
 */
__inline__ void SetHighwaySoundPitch(s32 value, s32 channel)
{
    if (channel == 1) {
        sound_command[0] = 176;
    }
    if (channel == 2) {
        sound_command[0] = 177;
    }
    if (channel == 3) {
        sound_command[0] = 178;
    }
    if (channel == 4) {
        sound_command[0] = 179;
    }
    sound_first_value = value;
    RunSoundCommand();
}

/*
 * @routine highway 800ADBA0 SetHighwaySoundVolume
 * WHAT IT DOES: sets how loud a sound channel is.
 * HOW: commands 160 to 163.
 * Entry: volume = 0 to 127, channel = 1 to 4. Exit: nothing.
 */
__inline__ void SetHighwaySoundVolume(s32 volume, u8 channel)
{
    if (channel == 1) {
        sound_command[0] = 160;
    }
    if (channel == 2) {
        sound_command[0] = 161;
    }
    if (channel == 3) {
        sound_command[0] = 162;
    }
    if (channel == 4) {
        sound_command[0] = 163;
    }
    sound_first_value = volume;
    RunSoundCommand();
}

/*
 * @routine highway 800ADC24 SetHighwaySoundSide
 * WHAT IT DOES: sets from which side a sound channel is heard.
 * HOW: commands 168 to 171.
 * Entry: side = 0 to 127, 64 the middle, channel = 1 to 4. Exit: nothing.
 */
void SetHighwaySoundSide(side, channel)
s16 side;
u8 channel;
{
    if (channel == 1) {
        sound_command[0] = 168;
    }
    if (channel == 2) {
        sound_command[0] = 169;
    }
    if (channel == 3) {
        sound_command[0] = 170;
    }
    if (channel == 4) {
        sound_command[0] = 171;
    }
    sound_first_value = side;
    RunSoundCommand();
}

/*
 * @routine highway 800ADCB4 AdvanceHighwayRoad
 * WHAT IT DOES: moves the chase on along the road.
 * HOW: adds the speed. For each piece of road that has passed, its things go and a new piece is laid ahead.
 * Entry: chase_speed = the speed. Exit: chase_place, road_pieces_passed and the road.
 */
void AdvanceHighwayRoad(void)
{
    s32 i;

    chase_way_ridden += chase_speed;
    piece_part_passed += chase_speed;
    pieces_this_frame = piece_part_passed >> 8;
    piece_part_passed &= 0xFF;
    road_pieces_passed += pieces_this_frame;
    chase_place = chase_way_ridden + 0x2300;
    for (i = 0; i < pieces_this_frame; i++) {
        RemoveRoadThings();
        LayRoadPiece();
    }
}

/*
 * @routine highway 800ADD6C RunHighwayEvents
 * WHAT IT DOES: lets the next event of the chase happen when the road has come to it, and plays the chase's end.
 * HOW: a list gives a place and a kind for each event: the camera's paths, the things far away, the messages, the end
 *      of the enemies, the boss's coming and the last blow. The arcade's end and the story's end each count their
 *      frames: the chase slows down, the sounds change, the picture fades and the chase is over.
 * Entry: chase_events the list, next_chase_event the next event. Exit: what the events change.
 */
void RunHighwayEvents(void)
{
    RiderState *state;

    if (sound_first_kept > 0) {
        sound_first_kept--;
    }
    if (sound_second_kept > 0) {
        sound_second_kept--;
    }
    if (chase_events[next_chase_event].place < road_pieces_passed - 45) {
        switch (chase_events[next_chase_event].kind) {
        case 18:
            StartHighwayCameraPath(5, CAMERA_ON_PATH, 160000);
            break;
        case 5:
            waiting_camera_offset.vx = 90;
            waiting_camera_offset.vy = 180;
            chase_camera_kind = CAMERA_WAITS;
            waiting_camera_place = chase_place + 0x29E0;
            break;
        case 19:
            waiting_camera_offset.vx = 90;
            waiting_camera_offset.vy = 180;
            chase_camera_kind = CAMERA_WAITS;
            waiting_camera_place = chase_place + 0x14F0;
            break;
        case 6:
            chase_camera_kind = CAMERA_FOLLOWS;
            break;
        case 11:
            backdrop_first_shown = 0;
            break;
        case 10:
            backdrop_first_shown = 1;
            break;
        case 13:
            backdrop_second_shown = 0;
            break;
        case 12:
            backdrop_second_shown = 1;
            break;
        case 17:
            backdrop_third_shown = 0;
            break;
        case 16:
            backdrop_third_shown = 1;
            break;
        case 26:
            backdrop_fourth_shown = 0;
            break;
        case 25:
            backdrop_fourth_shown = 1;
            break;
        case 8:
            riders[2].state.IS_LEAVING = 1;
            riders[3].state.IS_LEAVING = 1;
            riders[4].state.IS_LEAVING = 1;
            enemies_stopped = 1;
            break;
        case 14:
            PlayHighwaySound(0, 3, 0);
            PlayHighwaySound(294, 3, 0);
            riders[5].state.mode = RIDER_RIDES;
            break;
        case 20:
            state = &riders[0].state;
            state->fallFrames = 0;
            state->baseSide = -0xC800;
            state->baseAhead = 0x38400;
            SendChaseRiderOnPath(0, 7);
            state = &riders[5].state;
            state->baseSide = 0xAA00;
            state->baseAhead = 0x1F400;
            state->mode = RIDER_LEAVES;
            SendChaseRiderOnPath(5, 6);
            state = &riders[1].state;
            state->baseSide = -0xB400;
            state->baseAhead = 0x5DC00;
            state->mode = RIDER_LEAVES;
            SendChaseRiderOnPath(1, 8);
            StartHighwayCameraPath(2, CAMERA_ON_PATH, 0x10000);
            player_out_of_control = 1;
            story_end_going = 1;
            chase_end_frames = 0;
            break;
        case 21:
            if (arcade_end_going == 0) {
                riders[0].state.count--;
                riders[0].state.fallFrames = 74;
                riders[1].state.pushB = 49;
                StartHighwayCameraPath(9, CAMERA_ON_PATH, 0x10000);
                player_out_of_control = 1;
                arcade_end_going = 1;
                chase_end_frames = 0;
                chase_message = 2;
            }
            break;
        case 22:
            chase_message = 1;
            break;
        case 23:
            chase_message = 3;
            break;
        case 24:
            chase_message = 0;
            break;
        case 28:
            riders[0].state.mode = RIDER_LEAVES;
            break;
        }
        next_chase_event++;
    }
    if (arcade_end_going) {
        if (chase_end_frames > 5) {
            if (chase_speed > 0) {
                chase_speed -= 10;
            }
            if (chase_speed < 0) {
                chase_speed = 0;
            }
        }
        if (chase_end_frames == 265) {
            FadeOutHighwaySounds();
        }
        if (chase_end_frames == 5) {
            SetHighwaySoundVolume(127, 3);
            SetHighwaySoundVolume(127, 4);
            SetHighwaySoundPitch(1, 3);
            SetHighwaySoundPitch(1, 4);
            PlayHighwaySound(577, 3, 0);
            PlayHighwaySound(577, 4, 0);
            riders[0].state.ahead -= 0x2800;
            riders[1].state.ahead += 0x6400;
        }
        if (chase_end_frames == 25) {
            PlayHighwaySound(0, 3, 0);
            PlayHighwaySound(0, 4, 0);
            SetHighwaySoundVolume(0, 3);
            SetHighwaySoundVolume(0, 4);
        }
        if (chase_end_frames == 330) {
            chase_fade = 2;
        }
        if (chase_end_frames == 400) {
            chase_over = 1;
        }
        chase_end_frames++;
    }
    if (story_end_going) {
        if (chase_end_frames > 220) {
            riders[5].state.damage++;
        }
        if (chase_end_frames > 180) {
            if (chase_speed > 0) {
                chase_speed -= 3;
            }
            if (chase_speed < 0) {
                chase_speed = 0;
            }
        }
        if (chase_end_frames == 315) {
            FadeOutHighwaySounds();
        }
        if (chase_end_frames == 184) {
            SetHighwaySoundVolume(127, 3);
            SetHighwaySoundVolume(127, 4);
            SetHighwaySoundPitch(1, 3);
            SetHighwaySoundPitch(1, 4);
            PlayHighwaySound(577, 3, 0);
            PlayHighwaySound(577, 4, 0);
        }
        if (chase_end_frames == 203) {
            PlayHighwaySound(0, 3, 0);
            PlayHighwaySound(0, 4, 0);
            SetHighwaySoundVolume(0, 3);
            SetHighwaySoundVolume(0, 4);
        }
        if (chase_end_frames == 380) {
            chase_fade = 2;
        }
        if (chase_end_frames == 450) {
            chase_over = 1;
        }
        chase_end_frames++;
    }
}

/*
 * @routine highway 800AE6B4 FadeChasePicture
 * WHAT IT DOES: fades the picture in or out.
 * HOW: a see-through polygon over the whole screen whose grey changes by 4 in a frame. An empty polygon with a texture
 *      goes with it for its drawing mode.
 * Entry: frame = the frame, step = 1 begin with the grey at 252, 2 begin with it at 0, 3 it sinks, 4 it rises to 255.
 * Exit: the next step, 0 when the grey has sunk to 0.
 */
u8 FadeChasePicture(Frame *frame, s32 step)
{
    u8 next;
    POLY_G4 *cover;
    POLY_FT4 *mode;

    next = step;
    switch (next) {
    case 1:
        chase_fade_level = 252;
        next = 3;
        break;
    case 2:
        chase_fade_level = 0;
        next = 4;
        break;
    case 3:
        chase_fade_level -= 4;
        if (chase_fade_level == 0) {
            next = 0;
        }
        break;
    case 4:
        if (chase_fade_level < 240) {
            chase_fade_level += 4;
        } else {
            chase_fade_level = 255;
        }
        break;
    }
    cover = frame->packets.g4;
    mode = frame->packets.ft4;
    cover->x0 = 0;
    cover->y0 = 0;
    cover->x1 = 320;
    cover->y1 = 0;
    cover->x2 = 0;
    cover->y2 = 240;
    cover->x3 = 320;
    cover->y3 = 240;
    cover->r0 = chase_fade_level;
    cover->g0 = chase_fade_level;
    cover->b0 = chase_fade_level;
    cover->r1 = chase_fade_level;
    cover->g1 = chase_fade_level;
    cover->b1 = chase_fade_level;
    cover->r2 = chase_fade_level;
    cover->g2 = chase_fade_level;
    cover->b2 = chase_fade_level;
    cover->r3 = chase_fade_level;
    cover->g3 = chase_fade_level;
    cover->b3 = chase_fade_level;
    SetSemiTrans(cover, 1);
    addPrim(&frame->topOt[1], cover);
    cover++;
    mode->x0 = 0;
    mode->y0 = 0;
    mode->x1 = 0;
    mode->y1 = 0;
    mode->x2 = 0;
    mode->y2 = 0;
    mode->x3 = 0;
    mode->y3 = 0;
    mode->r0 = 0;
    mode->g0 = 0;
    mode->b0 = 0;
    mode->u0 = 0;
    mode->v0 = 0;
    mode->u1 = 0;
    mode->v1 = 0;
    mode->u2 = 0;
    mode->v2 = 0;
    mode->u3 = 0;
    mode->v3 = 0;
    mode->tpage = GetTPage(1, 2, 320, 224);
    mode->clut = GetClut(16, 484);
    addPrim(&frame->topOt[1], mode);
    mode++;
    frame->packets.ft4 = mode;
    frame->packets.g4 = cover;
    return next;
}

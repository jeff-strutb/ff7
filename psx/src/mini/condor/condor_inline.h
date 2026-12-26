/* Small routines the original kept in the places that use them. DimFort and PlayFortSound also exist by themselves, as
 * StartFortDimming and PlayFortSound, with the same bodies as here. Include this after condor.h, and after fort_notice.h
 * where that is needed: the notice calls those two instead. */
#ifndef CONDOR_INLINE_H
#define CONDOR_INLINE_H

/* DimFort: the map gets half as bright, from above or from below. */
extern __inline__ void StartFortDimming(void)
{
    if (fort_buffers[fort_draw_buffer].tiles[0].r0 > 80) {
        last_fort_fade = 1;
    } else {
        last_fort_fade = 3;
    }
    fort_fade = 2;
    fort_fade_first_buffer = fort_fade_second_buffer = 1;
}

/* Lets the map get as bright as normal. */
extern __inline__ void BrightenFort(void)
{
    fort_fade = 1;
    fort_fade_first_buffer = fort_fade_second_buffer = 1;
}

/* PlayFortSound: a sound from the middle on one of the channels. Sound 0 ends the one that plays. */
extern __inline__ void PlayFortSound(s16 id, s16 channel)
{
    sound_command = channel + 39;
    sound_first_value = 64;
    sound_second_value = id;
    RunSoundCommand();
}

/* The same from the side where x lies. */
extern __inline__ void PlayFortSoundAt(s16 id, s16 channel, s16 x)
{
    sound_command = channel + 39;
    sound_first_value = (x & 0x1FF) >> 2;
    sound_second_value = id;
    RunSoundCommand();
}

extern __inline__ void RestartFortSoundAt(s16 id, s16 channel, s16 x)
{
    PlayFortSound(0, channel);
    PlayFortSoundAt(id, channel, x);
}

/* The steps the cursor walks in one frame grow by one up to a limit. */
extern __inline__ void SpeedUpFortCursor(void)
{
    if (fort_cursor_steps < fort_cursor_steps_limit) {
        fort_cursor_steps++;
    } else {
        fort_cursor_steps = fort_cursor_steps_limit;
    }
}

#endif

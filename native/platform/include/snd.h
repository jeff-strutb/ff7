/* snd.h: the game's sound. The PlayStation's own sound driver runs on a native model of the PlayStation's
 * sound chip, and plays the songs, scripts and samples as they lie on the USA release's discs
 * (native/tools/psxsound.py takes them off). Everything the chip gives out is worked out at its
 * 44,100 samples a second, and the driver's ticks are counted in those samples.
 *
 * What the game asks for goes to the driver as the PlayStation game's own numbered commands: 16 plays
 * a song, 32 an effect, 192 sets the music's volume ... (audio/ak_state.c has them all).
 *
 * Any thread may call these. */
#ifndef FF7_SND_H
#define FF7_SND_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* 1: there is a device. Without one the sound runs on unheard, and all that asks about it is answered.
 * May be called again: each call has its snd_close. */
int  snd_open(void);
void snd_close(void);
void snd_pause_all(int paused);                  /* the window went to the background: all stands still */

/* A command and its values, for the driver's next tick. The commands that take a song (16, 20, 21, 24
 * and 25) are snd_song's. */
void snd_command(int number, int v0, int v1, int v2, int v3, int v4);
/* The song with this number in the original's own files, 1 to 99; ticks: over how many the song before it
 * fades out, for 24 and 25. Returns 0 when there is no such song. */
int  snd_song(int command, int number, int ticks);
int  snd_music_plays(void);                      /* 1: a song has voices; none has while it is halted */
int  snd_effect_exists(int number);

/* the player's own volumes for the music and the effects, 0 to 100 */
void snd_music_percent(int percent);
void snd_effects_percent(int percent);

/* A film's sound: interleaved 16-bit PCM, pushed as it is decoded. It is mixed where the console mixed
 * the disc's sound, with the volume that the commands 200 to 202 set; opening a stream brings that
 * volume up to full, as the start of a film did. tell counts the frames that have been heard. */
int      snd_stream_open(int rate, int channels);
int      snd_stream_push(const int16_t *pcm, int frames);    /* the frames taken */
uint64_t snd_stream_tell(void);
void     snd_stream_from(uint64_t frame);        /* just opened: tell counts from here */
void     snd_stream_pause(int paused);
void     snd_stream_close(void);
#ifdef __cplusplus
}
#endif
#endif

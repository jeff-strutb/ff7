/* sound.h: what sound.c gives to the checks in tests/ besides snd.h. */
#ifndef FF7_SOUND_H
#define FF7_SOUND_H
#include <stdint.h>
/* as snd_open, but nothing is heard: sound_render is called instead. Returns 0 without the game's data. */
int  sound_open_offline(void);
/* the chip's own samples, stereo, at 44,100 Hz */
void sound_render(int16_t *lr, int frames);
#endif

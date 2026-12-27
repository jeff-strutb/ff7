/* grain.h: the grain of film. For movie/ only. */
#ifndef FF7_MOV_GRAIN_H
#define FF7_MOV_GRAIN_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { GRAIN_TILE = 512 };
/* a square of film as RGBA8, GRAIN_TILE each way, to be laid side by side. How it goes over a picture: render/rdr.h */
void grain_make(uint8_t *rgba);
/* where in the square this moment of the film takes its grain from; it is another place 24 times a second */
void grain_places(double seconds, float at[4]);

#ifdef __cplusplus
}
#endif
#endif

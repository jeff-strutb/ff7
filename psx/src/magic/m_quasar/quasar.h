/* What the parts of the effect Quasar share: the globals and routines more than one part uses. */
#ifndef QUASAR_H
#define QUASAR_H

#include "../effect_more.h"

extern void *kueisa_packet_pointer;
extern MATRIX kueisa_matrix;
extern s16 kueisa_distance;

extern void DrawKueisaRay(void);
extern void DrawKueisaSpark(void);
extern void DrawKueisaBurst(void);
extern void DrawKueisaRock(void);
extern void DrawKueisaCore(void);
extern void DrawKueisaRing(void);

#endif

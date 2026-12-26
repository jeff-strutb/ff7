/* What the sources of Livewire share: the record of its tasks and its globals. */
#ifndef LIVEWIRE_H
#define LIVEWIRE_H

#include "../m_hado/attack_effects.h"

/* The task of anything that is drawn, and of the timetable that starts it. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: a streak has its speed behind it */
    SVECTOR way;                /* 0C: a streak's direction; a spark has its turn about y in the first place */
    u8 unk14[4];                /* 14 */
    s16 size;                   /* 18: 0x1000 is 1; a streak's length; for the timetable how far to a side the bolts go */
    s16 growth;                 /* 1A: of a wave and a streak; for sparks and glows their brightness, for the timetable how far up they go */
    s16 count;                  /* 1C: which size a flash has; how many frames a streak lives */
    u8 unk1E[2];                /* 1E */
} LivewireTask;

#define LIVEWIRE_TASK(number) ((LivewireTask *)&effect_tasks[number])

/* How a target is shaken. */
typedef struct {
    s16 side;                   /* 00: a random number; if it is odd, the target goes to the other side first */
    u8 unk02[4];                /* 02 */
    s16 count;                  /* 06 */
} LivewireShake;

extern s16 stage_fade_level[];
extern void *livewire_packet_pointer;
extern s32 livewire_targets;
extern s32 livewire_attacker;
extern SVECTOR livewire_source;
extern SVECTOR livewire_home_places[ACTORS];
extern LivewireShake livewire_shakes[ACTORS];

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

void DrawLivewireFlashTask(void);
void DrawLivewireWaveTask(void);
void DrawLivewireStreakTask(void);
void DrawLivewireBoltTask(void);
void DrawLivewireSparkTask(void);
void DrawLivewireGlowTask(void);

#endif

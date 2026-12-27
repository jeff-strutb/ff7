/* chase_tick.h: the motorcycle chase at 60 ticks a second (gfx/chase_tick.cpp).
 *
 * The PlayStation waits for two pictures of the screen after each step, so it made 30 a second; the PC release waits
 * for nothing. Here a step takes two ticks. In the first, the beat, the whole step is worked out as it was: events,
 * rolls, the enemies' ways, hits, counters and key frames. What is seen then is half way there: bikes, truck, camera
 * and poses. The second tick shows them where the step has brought them, so there everything stands as in the
 * original. Cloud's keys count in both ticks, each for half a step. */
#ifndef FF7_CHASE_TICK_H
#define FF7_CHASE_TICK_H

struct PsxTurnMatrix;

void StartChaseTicks(void);                      /* the next tick is a beat */
void NextChaseTick(void);
int  ChaseStepEnds(void);                        /* 1 in the second tick */
void KeepChaseSwing(void);                       /* after the buttons are read: a swing asked for between two beats */

void BeginChaseStep(void);                       /* on the beat, around the step */
int  KeepChaseNode(PsxTurnMatrix *node);         /* 1 while the step runs: the object is drawn later */
void KeepChaseEffects(void);                     /* the objects from here on are drawn after the road */
void KeepChaseCamera(void);                      /* before the camera moves: the original draws with the one of the step before */
void EndChaseStep(void);
void SteerBetweenBeats(void);                    /* in the second tick */

void DrawChase(void);                            /* road, bikes, truck, effects and backdrop, for this tick */

/* For checks: FF7_CHASE=file writes what each step has done; FF7_CHASE_SHOWN=file where the camera and the bikes
 * are seen in each tick. */
void TraceChase(void);
#endif

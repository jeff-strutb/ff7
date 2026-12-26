/* world_tick.h: the world map at 60 ticks a second (gfx/world_tick.cpp).
 *
 * The original ran 30 steps a second. Here a step takes two ticks. In both the player's keys are read, and all
 * that moves goes half of its way. What the original counts in steps, draws by chance or reads from its scripts
 * happens in the second tick alone, the beat: there everything stands where the original has it after the step. */
#ifndef FF7_WORLD_TICK_H
#define FF7_WORLD_TICK_H

struct WorldEntity;
struct SkeletonAnimation;

enum { WORLD_HALF, WORLD_BEAT, WORLD_WHOLE };    /* the first tick; the second; a step at once (the start, the end) */
extern int worldPart;
void StartWorldTicks(void);                      /* the next tick is a first one */
void NextWorldTick(void);

/* this tick's part of an amount that belongs to a step */
int WorldShare(int whole);
/* the buttons held in either tick of the step, for what looks at them on the beat only */
int GetBeatButtons(void);

/* A value that goes a part of its way in each step, to somewhere or by a rule of its own. Both ticks work out the
 * whole step from where the value stood on the last beat: the first shows half of it, the second all. */
struct WorldEase { int from, shown, step; };
int EaseFrom(WorldEase *e, int now);             /* where the step starts */
int EaseTo(WorldEase *e, int whole);             /* what this tick has of it */

/* Scripts walk their entities on the beat. The first tick shows half of the step that is about to come; the beat
 * takes that back before the scripts run. */
struct WorldAhead { int x, y, z, sunk, facingFrom, facingShown, isTurned; };
void MoveEntityAhead(WorldEntity *entity, int stepX, int stepY, int stepZ, int sinkStep);
void TurnEntityAhead(WorldEntity *entity, int facingFrom);
void TakeBackWorldAhead(void);
void StopWorldAhead(WorldEntity *entity, int keepsHeight);
void ForgetWorldAhead(WorldEntity *entity);
/* the entities' places on the last beat: "the last frame" for what looks at a whole step */
void KeepBeatPlaces(void);
void UseBeatPlaces(void);
/* asked on the beat: whether the player has moved in two more ticks, so that taps on a key count by their distance */
int HasWalkedStep(void);

/* the half way between the picture of an animation shown last and the next one */
void SetWorldPose(void *slot, int from);
void ClearWorldPoses(void);
SkeletonAnimation *GetWorldPose(void *slot, SkeletonAnimation *animation, int *picture);
#endif

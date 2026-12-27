/* scene_tick.h: the scene of a battle at 60 ticks a second (gfx/scene_tick.cpp).
 *
 * The original stepped it 15 times a second. Here a step has four ticks. In the first, the beat, everything runs as
 * it did: scripts, rolls, hits, sounds, what starts and what ends. In the other three all that is seen goes on a
 * quarter of the step at a time: the camera, the actors and their poses, the stage, and the effects, whose tasks run
 * in every tick. Between two beats a task finds itself as it was when it drew on the beat, and battlePaused is set,
 * so that nothing it counts moves on; what it draws it works out for the present quarter with what is declared here.
 * What it changes then is put back, so that the next beat finds what the last one left. */
#ifndef FF7_SCENE_TICK_H
#define FF7_SCENE_TICK_H

struct SkeletonAnimation;

enum { SCENE_TICKS = 4 };
extern int sceneTick;                            /* the tick of the step: 0 the beat */
extern int sceneQuarter;                         /* quarters of a step that have passed since the beat, 0 to 3 */
extern int sceneBetween;                         /* 1 while the scene is drawn between two beats */

/* ---- for the effects: on the beat all of these leave everything as it is ----
 * A number that a step changes after it has drawn is moved before the drawing, with one line where the routine
 * begins: SceneMoves(&task->x, &task->y); for an angle of 4096 to a turn, SceneTurns(&task->turnY). It is put back
 * after the tick. It may be a number of the running task (effectTasks or drawTasks), or a variable of the effect's
 * own, also one of an array, wherever it lies. What is worked out from a count of steps takes the quarters with it:
 * FrameBy(task->frame, 128) for task->frame * 128. */
void SceneMove(s16 *value, int turns);
void SceneMove(int *value, int turns);
void SceneMove(u8 *value, int turns);
static inline void SceneMoves(void) {}
/* An array whose elements end and begin anew after the drawing: named before the drawing, in every tick. Between two
 * beats it holds what the beat has drawn; the way of the elements is then theirs to give, with PartNow. */
void SceneKeeps(void *block, int size);
static inline void SceneTurns(void) {}
template <class T, class... More> static inline void SceneMoves(T *value, More... more) { SceneMove(value, 0); SceneMoves(more...); }
template <class T, class... More> static inline void SceneTurns(T *value, More... more) { SceneMove(value, 1); SceneTurns(more...); }

/* a count of steps with the quarters that have passed, and what such a count gives with an amount for each step */
static inline float FrameNow(int frame) { return (float)frame + (float)sceneQuarter * 0.25f; }
static inline int FrameBy(int frame, int step) { return frame * step + step * sceneQuarter / SCENE_TICKS; }
/* the part that has passed of an amount that is added in each step */
static inline int PartNow(int step) { return step * sceneQuarter / SCENE_TICKS; }
static inline float PartNowF(float step) { return step * (float)sceneQuarter * 0.25f; }
/* on the way from the value of this step to that of the next */
static inline int WayNow(int from, int to) { return from + (to - from) * sceneQuarter / SCENE_TICKS; }
static inline float WayNowF(float from, float to) { return from + (to - from) * (float)sceneQuarter * 0.25f; }
/* the same for an angle of 4096 to a turn, the short way round */
static inline int TurnNow(int from, int to) { return from + (((to - from) << 20) >> 20) * sceneQuarter / SCENE_TICKS; }
/* a colour or a strength that must not leave its range: from 0 to most */
static inline int WithinNow(int value, int most) { return !sceneQuarter ? value : value < 0 ? 0 : value > most ? most : value; }

/* The task's numbers are taken for the ticks between where it draws first. A task that changes them between working
 * out its matrix and drawing says here where they are the ones that are seen. */
void SceneDraws(const void *what = 0, int size = 0);           /* what: for checks, the numbers that are drawn */

/* ---- for the scene itself ---- */
enum { SCENE_EFFECTS, SCENE_DRAWS, SCENE_LISTS };
void BeginSceneTask(int list, int slot);         /* on the beat, around each task */
void EndSceneTask(int list, int slot);
void ForgetSceneTasks(int list);
void ForgetScene(void);                          /* a battle begins or ends */

void BeginSceneBeat(void);
void EndSceneBeat(void);                         /* the step is done: where does everything go from here */
int  BeginBetween(int tick);                     /* 0: the last beat showed no scene */
void EndBetween(void);
void RunTasksBetween(int list);
void MoveSceneCamera(int tick);                  /* the camera for the tick after this one */
void KeepActorDrawn(int actor);                  /* as it is drawn on the beat */
void PoseOfActor(int actor);                     /* the poses set from here on are this actor's; -1: nobody's */
void PoseOfCreature(int frame, int next);         /* the same for one of several creatures of one model */
extern int creatureNextFrame;                     /* set before DrawEffectCreature: the frame of the next step */
SkeletonAnimation *PoseBetween(int limitSet, int number, int *frame, int model, SkeletonAnimation *animation);
void KeepActorScripts(int actor, ref<u8> *scripts);
void SceneIsShown(void);
void KeepStageDrawn(int done);
enum { CAMERA_FIXED = -1, CAMERA_GLIDES = -2 };
void PlaceCamera(int view);                      /* a script has put this view's camera somewhere: a cut */
void TakeCamera(int view);                       /* the picture is seen from this view, or from one of the two above */
int  SceneStandsStill(void);                     /* the last beat was in a pause */
int  KeepsSilent(void);                          /* 1 between two beats, when no sound begins */

/* ---- for checks: FF7_TRACE=file writes what each beat has done (gfx/scene_trace.cpp) ---- */
void TraceBeat(void);
void TraceTick(int tick, const s16 *camera);
const char *TraceName(int routine);
void TraceSound(int kind, int a, int b, int c);
#endif

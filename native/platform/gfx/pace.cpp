/* pace.cpp: how long a step of each mode lasts, in 60ths of a second.
 *
 * Every mode of the original waits, reading the clock, until its step is over, and when it was late
 * it ran the next step without drawing it. Here it only says how long the step is: gfx_present keeps
 * the time, and shows the pictures between two steps. Nothing is ever skipped. */
#include "game.h"
#include "dev.h"
#include "os.h"

static void step(int ticks, int boxed)
{
    gfx_boxed = boxed;
    gfx_floor = 0;
    gfx_step(ticks);
}

/* battle: 60 for its menu, messages and gauges; the scene under it lasts four of these (gfx_over in RunBattleFrame) */
void WaitForFrameTime(int arg0)
{
    step(1, 0);
    gfx_floor = battleViewY + battleViewHeight;
    frameWasLate = 0;
}

/* the field: 60, two for each frame of the original's 30 (src/field/field_loop.cpp, fieldBeat); also while a
 * film plays, when the original did not wait at all */
void WaitForFieldFrameEnd(int arg0)
{
    step(1, 0);
    fieldFrameLate = 0;
}

void WaitForLateFieldFrame(int arg0)
{
    step(1, 0);
    fieldFrameLate = 0;
}

/* the world map: 60; two of them are one step of the original (include/world_tick.h) */
void WaitForWorldFrame(int arg0)
{
    step(1, 0);
    isWorldFrameLate = 0;
}

/* the menus: 60. They keep what they do not show outside the original's screen. */
void WaitForMenuFrame(int arg0)
{
    step(1, 1);
    menuSkipsDrawing = 0;
}

/* the war at Fort Condor: 60 */
void WaitForCondorFrame(int arg0)
{
    step(1, 0);
    condorFrameIsLate = 0;
}

/* the chocobo races: 60 */
void WaitForRaceFrame(int arg0)
{
    step(1, 0);
    raceFrameLate = 0;
}

/* The submarine: 60. subStepsDone says that a step is done and to be drawn; it comes here once before
 * the step and once after it. */
void KeepSubStepTime(SubmarineGraphics *arg0)
{
    step(1, 0);
    subStepsDone = !subStepsDone;
    subStepRepeated = 0;
}

/* the swirl before a battle, which the original never calls it for: 60 */
void WaitSwirlFrame(int arg0)
{
    swirlFrameLate = 0;
}

/* the credits: 60. They have a rate of their own, which patch/src/credits works in. */
void WaitForCreditsFrame(int arg0)
{
    step(1, 1);
    creditsFrameWasLate = 0;
}

/* waits this many thousandths of a second */
void WaitInCredits(double arg0, int arg1)
{
    if (arg0 > 0)
        gfx_wait((int)(arg0 * 60 / 1000 + 0.5));
}

/* The coaster and the snowboard count 60ths of a second and run a step for each. */
void MeasureCoasterTime(GraphicsState *arg0)
{
    step(1, 0);
    if (coasterClockUnset) {
        coasterStepsDue = 0.0f;
        coasterStepsDone = 0.0f;
        coasterClockUnset = 0;
    } else
        coasterStepsDue += 1.0f;
}

void CountSnowboardFrames(GraphicsState *arg0)
{
    step(1, 0);
    if (snowboardClockUnset) {
        snowboard->framesDue = 0.0f;
        snowboard->framesDone = 0.0f;
        snowboardClockUnset = 0;
    } else
        snowboard->framesDue += 1.0f;
}

/* The motorcycle chase: 60; two of them are one step of the PlayStation (include/chase_tick.h). The original measures the
 * time that has passed, in 25ths of a second, but nothing reads it. */
void MeasureHighwayFrameTime(GraphicsState *arg0)
{
    step(1, 0);
    if (highwayClockIsNew) {
        highwaySecondsPerTick = 1.0 / arg0->clockFrequency;
        highwayClockIsNew = 0;
    } else
        highwayFrameTicks = 25.0f / 60.0f;
}

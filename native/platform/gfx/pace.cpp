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
    gfx_step(ticks);
}

/* battle: 15 steps a second */
void WaitForFrameTime(int arg0)
{
    step(4, 0);
    frameWasLate = 0;
}

/* the field: 30, also while a film plays, when the original did not wait at all */
void WaitForFieldFrameEnd(int arg0)
{
    step(2, 0);
    fieldFrameLate = 0;
}

void WaitForLateFieldFrame(int arg0)
{
    step(2, 0);
    fieldFrameLate = 0;
}

/* the world map: 30 */
void WaitForWorldFrame(int arg0)
{
    step(2, 0);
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

/* the chocobo races: 30 */
void WaitForRaceFrame(int arg0)
{
    step(2, 0);
    raceFrameLate = 0;
}

/* The submarine: 30. subStepsDone says that a step is done and to be drawn; it comes here once before
 * the step and once after it. */
void KeepSubStepTime(SubmarineGraphics *arg0)
{
    step(2, 0);
    subStepsDone = !subStepsDone;
    subStepRepeated = 0;
}

/* the swirl before a battle */
void WaitSwirlFrame(int arg0)
{
    swirlFrameLate = 0;
}

/* the credits: at the speed they have set themselves */
void WaitForCreditsFrame(int arg0)
{
    double n = creditsFrameRate > 0 ? 60.0 / creditsFrameRate : 1;
    step(n < 1 ? 1 : n > 60 ? 60 : (int)(n + 0.5), 1);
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

/* the motorcycle moves everything by the time that has passed, in 25ths of a second */
void MeasureHighwayFrameTime(GraphicsState *arg0)
{
    step(1, 0);
    if (highwayClockIsNew) {
        highwaySecondsPerTick = 1.0 / arg0->clockFrequency;
        highwayClockIsNew = 0;
    } else
        highwayFrameTicks = 25.0f / 60.0f;
}

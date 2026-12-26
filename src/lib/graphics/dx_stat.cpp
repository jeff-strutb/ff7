#include "game.h"

/* WHAT IT DOES: Frees the record of the drawing times.
 * HOW: Hands the memory back.
 * Entry: the record.
 * Exit: nothing. */
/* @implements 0x006847A0 ff7 FreeDrawStats */
void FreeDrawStats(DrawStats *stats)
{
    FreeMemory((int)stats, "C:\\lib\\src\\graphics\\dx_stat.cpp", 14);
}

/* WHAT IT DOES: Makes the record of the drawing times.
 * HOW: Takes 252 cleared bytes and switches the display on.
 * Entry: nothing.
 * Exit: the record, or 0 when there is no memory. */
/* @implements 0x006847B8 ff7 NewDrawStats */
DrawStats *NewDrawStats(void)
{
    DrawStats *stats;

    stats = (DrawStats *)AllocateClearedMemory(1, 252, "C:\\lib\\src\\graphics\\dx_stat.cpp", 21);
    if (stats) {
        stats->displayOn = 1;
    }
    return stats;
}

/* WHAT IT DOES: Sets all counts and times of the record to 0.
 * HOW: Keeps the switch for the display.
 * Entry: the record; it may be 0.
 * Exit: nothing. */
/* @implements 0x006847EB ff7 ClearDrawStats */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ClearDrawStats(DrawStats *stats)
{
    int switchedOn;

    if (stats) {
        switchedOn = stats->displayOn;
        memset(stats, 0, 252);
        stats->displayOn = switchedOn;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Shows the counts and times of the drawing as up to six lines of text.
 * HOW: Each line is written with sprintf and given to a routine that draws it, 20 pixels below
 *      the one before. The averages are a time divided by its count, or 0 when the count is not
 *      above 0. The third line gives the times as parts of the time of a whole frame, once with
 *      and once without the time for text; it is left out when no frame time is known. The
 *      fifth and the sixth line are about the software renderer: the triangles that were left
 *      out for four reasons, and the four times of its work with their share of the sum. A few
 *      counts have only the short sign of the text as their name, since nothing else says what
 *      they mean.
 * Entry: x and y of the first line, a value handed on to the draw routine, the draw routine
 *        with x, y, text and that value, and the record.
 * Exit: nothing is shown without a record, without a routine or when the display is off. */
/* @implements 0x00684817 ff7 ShowDrawStats */
void ShowDrawStats(int x, int y, int drawValue, int drawText, DrawStats *stats)
{
    double textTime;
    double meanM43[1];
    double averageM4[1];
    int curTrianglesLeftOut;
    double oneTimeM43;
    double averageVertexTime[1];
    float setupTime;
    double timeM4;
    double meanDrawTime[1];
    double meanPolygonTime[1];
    double averageLockTime[1];
    double lockTime[1];
    double timeSsTotal[1];
    double timeMrHeld;
    float clearTimeNow;
    double averageMsNow[1];
    double timeSuTotalArea[1];
    double thisAverageSu[1];
    float timeTd;
    float softwareTime;
    double theAverageMr[1];
    double thisAverageM3[1];
    double frameTime[1];
    double timeM3;
    double timeMs;
    double meanSs[1];
    double animationTime[1];
    float timeVtHere;
    int myText[50];

    if (stats && (stats->displayOn && drawText)) {
        frameTime[0] = ClockTimeToDouble((ClockReading *)((int)stats + 152));
        timeM3 = ClockTimeToDouble((ClockReading *)((int)stats + 80));
        oneTimeM43 = ClockTimeToDouble((ClockReading *)((int)stats + 88));
        timeM4 = ClockTimeToDouble((ClockReading *)((int)stats + 96));
        timeMrHeld = ClockTimeToDouble((ClockReading *)((int)stats + 104));
        timeMs = ClockTimeToDouble((ClockReading *)((int)stats + 112));
        if (stats->countM3 > 0) {
            thisAverageM3[0] = timeM3 / (float)stats->countM3;
        } else {
            *(int *)thisAverageM3 = 0;
            *(int *)((char *)thisAverageM3 + 4) = 0;
        }
        if (stats->countM43 > 0) {
            meanM43[0] = oneTimeM43 / (float)stats->countM43;
        } else {
            *(int *)meanM43 = 0;
            *(int *)((char *)meanM43 + 4) = 0;
        }
        if (stats->countM4 > 0) {
            averageM4[0] = timeM4 / (float)stats->countM4;
        } else {
            *(int *)averageM4 = 0;
            *(int *)((char *)averageM4 + 4) = 0;
        }
        if (stats->countMr > 0) {
            theAverageMr[0] = timeMrHeld / (float)stats->countMr;
        } else {
            *(int *)theAverageMr = 0;
            *(int *)((char *)theAverageMr + 4) = 0;
        }
        if (stats->countMs > 0) {
            averageMsNow[0] = timeMs / (float)stats->countMs;
        } else {
            *(int *)averageMsNow = 0;
            *(int *)((char *)averageMsNow + 4) = 0;
        }
        sprintf((int)myText, (int)drawCountsFormat, stats->countG, stats->polygonCount, stats->vertexCount, stats->countM3, *(int *)thisAverageM3, *(int *)((char *)thisAverageM3 + 4), stats->countM43, *(int *)meanM43, *(int *)((char *)meanM43 + 4), stats->countM4, *(int *)averageM4, *(int *)((char *)averageM4 + 4), stats->countMr, *(int *)theAverageMr, *(int *)((char *)theAverageMr + 4), stats->countMs, *(int *)averageMsNow, *(int *)((char *)averageMsNow + 4), stats->countS2, stats->countS3);
        ((int (*)(int, int, int, int))drawText)(x, y, (int)myText, drawValue);
        *(int *)meanPolygonTime = 0;
        *(int *)((char *)meanPolygonTime + 4) = 0;
        if (stats->polygonCount > 0) {
            meanPolygonTime[0] = ClockTimeToDouble((ClockReading *)((int)stats + 128)) / (float)stats->polygonCount;
        }
        if (stats->animationTimeHigh < 0) {
            *(int *)animationTime = 0;
            *(int *)((char *)animationTime + 4) = 0;
        } else {
            animationTime[0] = ClockTimeToDouble((ClockReading *)((int)stats + 160));
        }
        sprintf((int)myText, (int)drawTimesFormat, ClockTimeToDouble((ClockReading *)((int)stats + 120)), ClockTimeToDouble((ClockReading *)((int)stats + 128)), ClockTimeToDouble((ClockReading *)((int)stats + 136)), *(int *)meanPolygonTime, *(int *)((char *)meanPolygonTime + 4), ClockTimeToDouble((ClockReading *)((int)stats + 144)), *(int *)frameTime, *(int *)((char *)frameTime + 4), *(int *)animationTime, *(int *)((char *)animationTime + 4), ClockTimeToDouble((ClockReading *)((int)stats + 168)));
        ((int (*)(int, int, int, int))drawText)(x, y + 20, (int)myText, drawValue);
        if (frameTime[0] > 0.0) {
            textTime = ClockTimeToDouble((ClockReading *)((int)stats + 168));
            sprintf((int)myText, (int)drawSharesFormat, ClockTimeToDouble((ClockReading *)((int)stats + 120)) / frameTime[0], ClockTimeToDouble((ClockReading *)((int)stats + 136)) / frameTime[0], animationTime[0] / frameTime[0], textTime / frameTime[0], ClockTimeToDouble((ClockReading *)((int)stats + 120)) / (frameTime[0] - textTime), ClockTimeToDouble((ClockReading *)((int)stats + 136)) / (frameTime[0] - textTime), animationTime[0] / (frameTime[0] - textTime), timeM3 / (frameTime[0] - textTime), oneTimeM43 / (frameTime[0] - textTime), timeMrHeld / (frameTime[0] - textTime), timeMs / (frameTime[0] - textTime));
            ((int (*)(int, int, int, int))drawText)(x, y + 40, (int)myText, drawValue);
        }
        lockTime[0] = ClockTimeToDouble((ClockReading *)((int)stats + 176));
        if (stats->countLv > 0) {
            averageLockTime[0] = lockTime[0] / (float)stats->countLv;
        } else {
            *(int *)averageLockTime = 0;
            *(int *)((char *)averageLockTime + 4) = 0;
        }
        timeSsTotal[0] = ClockTimeToDouble((ClockReading *)((int)stats + 184));
        timeSuTotalArea[0] = ClockTimeToDouble((ClockReading *)((int)stats + 192));
        if (stats->countTss > 0) {
            meanSs[0] = timeSsTotal[0] / (float)stats->countTss;
        } else {
            *(int *)meanSs = 0;
            *(int *)((char *)meanSs + 4) = 0;
        }
        if (stats->countTsu > 0) {
            thisAverageSu[0] = timeSuTotalArea[0] / (float)stats->countTsu;
        } else {
            *(int *)thisAverageSu = 0;
            *(int *)((char *)thisAverageSu + 4) = 0;
        }
        sprintf((int)myText, (int)"LV %d LVC %.0f LVA %.0f  TSS %03d SSA %.0f SST %.0f TSU %03d SUA %.0f SUT %.0f PC %03d PM %03d     ", stats->countLv, *(int *)lockTime, *(int *)((char *)lockTime + 4), *(int *)averageLockTime, *(int *)((char *)averageLockTime + 4), stats->countTss, *(int *)meanSs, *(int *)((char *)meanSs + 4), *(int *)timeSsTotal, *(int *)((char *)timeSsTotal + 4), stats->countTsu, *(int *)thisAverageSu, *(int *)((char *)thisAverageSu + 4), *(int *)timeSuTotalArea, *(int *)((char *)timeSuTotalArea + 4), stats->countPc, stats->countPm);
        ((int (*)(int, int, int, int))drawText)(x, y + 60, (int)myText, drawValue);
        curTrianglesLeftOut = stats->leftOutWc + stats->leftOutBf + stats->leftOutWc2 + stats->leftOutHc;
        timeVtHere = ClockTimeToDouble((ClockReading *)((int)stats + 208));
        setupTime = ClockTimeToDouble((ClockReading *)((int)stats + 216));
        timeTd = ClockTimeToDouble((ClockReading *)((int)stats + 224));
        clearTimeNow = ClockTimeToDouble((ClockReading *)((int)stats + 232));
        softwareTime = timeVtHere + setupTime + timeTd + clearTimeNow;
        if (softwareTime <= 0.0f) {
            softwareTime = 1.0f;
        }
        sprintf((int)myText, (int)leftOutFormat, stats->leftOutWc, stats->leftOutBf, stats->leftOutWc2, stats->leftOutHc, curTrianglesLeftOut, stats->polygonCount - curTrianglesLeftOut, softwareTime, ClockTimeToDouble((ClockReading *)((int)stats + 244)));
        ((int (*)(int, int, int, int))drawText)(x, y + 80, (int)myText, drawValue);
        *(int *)meanDrawTime = 0;
        *(int *)((char *)meanDrawTime + 4) = 0;
        if (stats->softwareDrawCount > 0) {
            meanDrawTime[0] = ClockTimeToDouble((ClockReading *)((int)stats + 224)) / (float)stats->softwareDrawCount;
        }
        *(int *)averageVertexTime = 0;
        *(int *)((char *)averageVertexTime + 4) = 0;
        if (stats->vertexCount > 0) {
            averageVertexTime[0] = ClockTimeToDouble((ClockReading *)((int)stats + 208)) / (float)stats->vertexCount;
        }
        sprintf((int)myText, (int)softwareTimesFormat, timeVtHere * 0.001f, *(int *)averageVertexTime, *(int *)((char *)averageVertexTime + 4), setupTime * 0.001f, timeTd * 0.001f, clearTimeNow * 0.001f, stats->softwareDrawCount, *(int *)meanDrawTime, *(int *)((char *)meanDrawTime + 4), timeVtHere / softwareTime * 100.0f, setupTime / softwareTime * 100.0f, timeTd / softwareTime * 100.0f, clearTimeNow / softwareTime * 100.0f);
        ((int (*)(int, int, int, int))drawText)(x, y + 100, (int)myText, drawValue);
    }
}

/* WHAT IT DOES: Adds one to the count that is shown as M3. Nothing calls it.
 * HOW: It is the first of seven such routines. What is counted is not known.
 * Entry: nothing.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x00685154 ff7 CountM3 */
void CountM3(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        state->drawStats->countM3++;
    }
}

/* WHAT IT DOES: Adds one to the count that is shown as M43. Nothing calls it.
 * HOW: It is the second of seven such routines. What is counted is not known.
 * Entry: nothing.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x00685191 ff7 CountM43 */
void CountM43(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        state->drawStats->countM43++;
    }
}

/* WHAT IT DOES: Adds one to the count that is shown as M4. Nothing calls it.
 * HOW: It is the third of seven such routines. What is counted is not known.
 * Entry: nothing.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x006851CE ff7 CountM4 */
void CountM4(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        state->drawStats->countM4++;
    }
}

/* WHAT IT DOES: Adds one to the count that is shown as MR. Nothing calls it.
 * HOW: It is the fourth of seven such routines. What is counted is not known.
 * Entry: nothing.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x0068520B ff7 CountMr */
void CountMr(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        state->drawStats->countMr++;
    }
}

/* WHAT IT DOES: Adds one to the count that is shown as MS. Nothing calls it.
 * HOW: It is the fifth of seven such routines. What is counted is not known.
 * Entry: nothing.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x00685248 ff7 CountMs */
void CountMs(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        state->drawStats->countMs++;
    }
}

/* WHAT IT DOES: Adds one to the count that is shown as S2. Nothing calls it.
 * HOW: It is the sixth of seven such routines. What is counted is not known.
 * Entry: nothing.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x00685285 ff7 CountS2 */
void CountS2(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        state->drawStats->countS2++;
    }
}

/* WHAT IT DOES: Adds one to the count that is shown as S3. Nothing calls it.
 * HOW: It is the seventh of seven such routines. What is counted is not known.
 * Entry: nothing.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x006852C2 ff7 CountS3 */
void CountS3(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        state->drawStats->countS3++;
    }
}

/* WHAT IT DOES: Adds a time to the one that is shown as M3. Nothing calls it.
 * HOW: It is the first of five such routines, each with a count of its own.
 * Entry: the address of the time.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x006852FF ff7 AddTimeM3 */
void AddTimeM3(int clockTime)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        AddClockTime(clockTime, (int)state->drawStats + 80);
    }
}

/* WHAT IT DOES: Adds a time to the one that is shown as M43. Nothing calls it.
 * HOW: It is the second of five such routines, each with a count of its own.
 * Entry: the address of the time.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x0068533A ff7 AddTimeM43 */
void AddTimeM43(int clockTime)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        AddClockTime(clockTime, (int)state->drawStats + 88);
    }
}

/* WHAT IT DOES: Adds a time to the one that is shown as M4. Nothing calls it.
 * HOW: It is the third of five such routines, each with a count of its own.
 * Entry: the address of the time.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x00685375 ff7 AddTimeM4 */
void AddTimeM4(int clockTime)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        AddClockTime(clockTime, (int)state->drawStats + 96);
    }
}

/* WHAT IT DOES: Adds a time to the one that is shown as MR. Nothing calls it.
 * HOW: It is the fourth of five such routines, each with a count of its own.
 * Entry: the address of the time.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x006853B0 ff7 AddTimeMr */
void AddTimeMr(int clockTime)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        AddClockTime(clockTime, (int)state->drawStats + 104);
    }
}

/* WHAT IT DOES: Adds a time to the one that is shown as MS. Nothing calls it.
 * HOW: It is the fifth of five such routines, each with a count of its own.
 * Entry: the address of the time.
 * Exit: nothing happens when there is no graphics record or no record of the times. */
/* @implements 0x006853EB ff7 AddTimeMs */
void AddTimeMs(int clockTime)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state && state->drawStats) {
        AddClockTime(clockTime, (int)state->drawStats + 112);
    }
}

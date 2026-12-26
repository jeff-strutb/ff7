/* The figures of the opening and the ending: names that stand still, names that roll by, and pictures that move. The
 * script starts one task for all of them and gives each figure its picture. */
#include "ff7.h"
#include "ending.h"

extern TILE top_bars[];
extern TILE bottom_bars[];

/* Where a rolling name stands, and the height at which it is taken away. */
#ifdef JAPAN
#define NAME_X 32
#define NAME_GONE_Y -200
#else
#define NAME_X 24
#define NAME_GONE_Y -16
#endif

/* Every figure away. */
#define CLEAR_FIGURES() \
    for (i = 0; i < FIGURE_COUNT; i++) { \
        figures[i].flags = 0; \
        figures[i].celTime = 0; \
        figures[i].cel = 0; \
        figures[i].file = 0; \
        setVector(figures[i].node.position, 0, 0, 0); \
        figures[i].red = 0; \
        figures[i].green = 0; \
        figures[i].blue = 0; \
    }

/*
 * @routine ending 800A09DC StillFiguresStep
 * WHAT IT DOES: The task for figures that stand still, all at one place.
 * HOW: Puts each shown figure at (40, 32), lets its cels and its fade go on and draws it.
 * Entry: the task, which is not used. Exit: the packets.
 */
void StillFiguresStep(Task *task)
{
    u8 unused[256];
    s32 i;

    for (i = 0; i < FIGURE_COUNT; i++) {
        if (figures[i].flags & FIGURE_SHOWN) {
            setVector(figures[i].node.position, 40, 32, 0);
            FigurePlay(&figures[i]);
            FigureFade(&figures[i]);
            next_figure_packet = FigureDraw(drawing_list, 0, next_figure_packet, &figures[i]);
        }
    }
}

/*
 * @routine ending 800A0AB8 ScriptStartStillFigures
 * WHAT IT DOES: Script order 11: takes all figures away and starts the task for figures that stand still.
 * HOW: Clears the 32 figures one by one.
 * Entry: nothing. Exit: 1, the script goes on.
 */
s32 ScriptStartStillFigures(void)
{
    s32 i;

    CLEAR_FIGURES();
    TaskAdd(&figures_task, KIND_FIGURES, 128, StillFiguresStep);
    return 1;
}

/*
 * @routine ending 800A0BA8 ScriptShowFigure
 * WHAT IT DOES: Script order 13: shows a figure that plays its cels over and over.
 * HOW: It begins black, so that a fade can bring it up.
 * Entry: in the script the figure and the entry of the file that was read. Exit: 1, the script goes on.
 */
s32 ScriptShowFigure(void)
{
    s32 figure;
    s32 entry;

    figure = *ending_script_next++;
    entry = *ending_script_next++;
    figures[figure].flags = FIGURE_SHOWN | FIGURE_PLAYS | FIGURE_REPEATS;
    figures[figure].celTime = 0;
    figures[figure].cel = 0;
    figures[figure].file = FileFindEntry((void *)READ_BUFFER, entry);
    setVector(figures[figure].node.position, 0, 0, 0);
    figures[figure].red = 0;
    figures[figure].green = 0;
    figures[figure].blue = 0;
    return 1;
}

/*
 * @routine ending 800A0CAC ScriptFadeFigure
 * WHAT IT DOES: Script order 15: lets a figure fade to a brightness.
 * HOW: Works out the step of each colour for one picture. The next order of the script runs in the same picture.
 * Entry: in the script the figure, the time in pictures and the brightness. Exit: 1, the script goes on.
 */
s32 ScriptFadeFigure(void)
{
    s32 figure;
    s32 time;
    s32 level;

    figure = *ending_script_next++;
    time = *ending_script_next++;
    level = *ending_script_next++;
    figures[figure].fadeTime = time;
    figures[figure].redEnd = level;
    figures[figure].greenEnd = level;
    figures[figure].blueEnd = level;
    figures[figure].flags |= FIGURE_FADES;
    figures[figure].redStep = (level - figures[figure].red) / time;
    figures[figure].greenStep = (level - figures[figure].green) / time;
    figures[figure].blueStep = (level - figures[figure].blue) / time;
    order_goes_on = 1;
    return 1;
}

/*
 * @routine ending 800A0E68 RollingNamesStep
 * WHAT IT DOES: The task for the names that roll up the screen.
 * HOW: Covers the top and the bottom with a black bar each. Every shown figure goes up by one point; 16 points above the
 *      screen it is taken away. In the Japanese release that is 200 points above it, and the figure is still drawn once.
 * Entry: the task, which is not used. Exit: the packets.
 */
void RollingNamesStep(Task *task)
{
    s32 i;

    AddPrim(drawing_list, &top_bars[drawn_picture]);
    AddPrim(drawing_list, &bottom_bars[drawn_picture]);
    for (i = 0; i < FIGURE_COUNT; i++) {
        if (figures[i].flags & FIGURE_SHOWN) {
            figures[i].node.position.vy--;
#ifndef JAPAN
            if (figures[i].node.position.vy == NAME_GONE_Y) {
                figures[i].flags = 0;
            }
#endif
            FigurePlay(&figures[i]);
            FigureFade(&figures[i]);
            next_figure_packet = FigureDraw(drawing_list, 0, next_figure_packet, &figures[i]);
#ifdef JAPAN
            if (figures[i].node.position.vy == NAME_GONE_Y) {
                figures[i].flags = 0;
            }
#endif
        }
    }
}

/*
 * @routine ending 800A0F90 ScriptStartRollingNames
 * WHAT IT DOES: Script order 17: takes all figures away and starts the task for rolling names.
 * HOW: Also sets up the two black bars, for each of the two pictures.
 * Entry: nothing. Exit: 1, the script goes on.
 */
s32 ScriptStartRollingNames(void)
{
    s32 i;

    CLEAR_FIGURES();
    TaskAdd(&figures_task, KIND_FIGURES, 128, RollingNamesStep);
    for (i = 0; i < 2; i++) {
        SetTile(&top_bars[i]);
        SetTile(&bottom_bars[i]);
        top_bars[i].x0 = 0;
        top_bars[i].y0 = 0;
        top_bars[i].w = 320;
        top_bars[i].h = 40;
        bottom_bars[i].x0 = 0;
        bottom_bars[i].y0 = 200;
        bottom_bars[i].w = 320;
        bottom_bars[i].h = 40;
        top_bars[i].r0 = 0;
        top_bars[i].g0 = 0;
        top_bars[i].b0 = 0;
        bottom_bars[i].r0 = 0;
        bottom_bars[i].g0 = 0;
        bottom_bars[i].b0 = 0;
    }
    return 1;
}

/*
 * @routine ending 800A11B4 ScriptAddRollingName
 * WHAT IT DOES: Script order 18: lets one more name roll in from below.
 * HOW: Takes the first free figure. The name is one cel of a file and does not change.
 * Entry: in the script the entry of the file that was read and the cel. Exit: 1, or 0 when no figure is free: then the
 *      order is tried again in the next picture.
 */
s32 ScriptAddRollingName(void)
{
    s32 i;
    s32 entry;
    s32 cel;

    entry = *ending_script_next++;
    cel = *ending_script_next++;
    for (i = 0; i < FIGURE_COUNT; i++) {
        if (!(figures[i].flags & FIGURE_SHOWN)) {
            figures[i].flags = FIGURE_SHOWN;
            figures[i].celTime = 0;
            figures[i].cel = cel;
            figures[i].file = FileFindEntry((void *)READ_BUFFER, entry);
            setVector(figures[i].node.position, NAME_X, 200, 0);
            figures[i].red = 128;
            figures[i].green = 128;
            figures[i].blue = 128;
            return 1;
        }
    }
    return 0;
}

/*
 * @routine ending 800A12F0 MovingFiguresStep
 * WHAT IT DOES: The task for figures that move.
 * HOW: Moves each shown figure, lets its cels and its fade go on and draws it.
 * Entry: the task, which is not used. Exit: the packets.
 */
void MovingFiguresStep(Task *task)
{
    s32 i;

    for (i = 0; i < FIGURE_COUNT; i++) {
        if (figures[i].flags & FIGURE_SHOWN) {
            FigureMove(&figures[i]);
            FigurePlay(&figures[i]);
            FigureFade(&figures[i]);
            next_figure_packet = FigureDraw(drawing_list, 0, next_figure_packet, &figures[i]);
        }
    }
}

/*
 * @routine ending 800A139C ScriptStartMovingFigures
 * WHAT IT DOES: Script order 20: takes all figures away and starts the task for figures that move.
 * HOW: Clears the 32 figures one by one, with their exact places.
 * Entry: nothing. Exit: 1, the script goes on.
 */
s32 ScriptStartMovingFigures(void)
{
    s32 i;

    for (i = 0; i < FIGURE_COUNT; i++) {
        figures[i].flags = 0;
        figures[i].celTime = 0;
        figures[i].cel = 0;
        figures[i].file = 0;
        setVector(figures[i].node.position, 0, 0, 0);
        setVector(figures[i].place, 0, 0, 0);
        figures[i].red = 0;
        figures[i].green = 0;
        figures[i].blue = 0;
    }
    TaskAdd(&figures_task, KIND_FIGURES, 128, MovingFiguresStep);
    return 1;
}

/*
 * @routine ending 800A14BC ScriptPlaceFigure
 * WHAT IT DOES: Script order 21: puts a figure on the screen.
 * HOW: The place is kept twice, in points and with 12 bits of fraction.
 * Entry: in the script the figure, its flags, the entry of the file that was read, the cel, the place and the colour.
 * Exit: 1, the script goes on.
 */
s32 ScriptPlaceFigure(void)
{
    s32 figure;
    s32 entry;
    s32 cel;

    figure = *ending_script_next++;
    figures[figure].flags = *ending_script_next++;
    entry = *ending_script_next++;
    cel = *ending_script_next++;
    figures[figure].celTime = 0;
    figures[figure].cel = cel;
    figures[figure].file = FileFindEntry((void *)READ_BUFFER, entry);
    figures[figure].node.position.vx = figures[figure].place.vx = *ending_script_next++;
    figures[figure].node.position.vy = figures[figure].place.vy = *ending_script_next++;
    figures[figure].node.position.vz = figures[figure].place.vz = *ending_script_next++;
    figures[figure].red = *ending_script_next++;
    figures[figure].green = *ending_script_next++;
    figures[figure].blue = *ending_script_next++;
    figures[figure].place.vx <<= 12;
    figures[figure].place.vy <<= 12;
    figures[figure].place.vz <<= 12;
    return 1;
}

/*
 * @routine ending 800A16E4 ScriptMoveFigure
 * WHAT IT DOES: Script order 23: lets a figure move to a place.
 * HOW: Only notes the target and the speed.
 * Entry: in the script the figure, the place and the speed, 4096 for one point a picture. Exit: 1, the script goes on.
 */
s32 ScriptMoveFigure(void)
{
    s32 figure;

    figure = *ending_script_next++;
    figures[figure].flags |= FIGURE_MOVES;
    figures[figure].target.vx = *ending_script_next++;
    figures[figure].target.vy = *ending_script_next++;
    figures[figure].target.vz = *ending_script_next++;
    figures[figure].speed = *ending_script_next++;
    return 1;
}

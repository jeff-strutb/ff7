/* What happens to a figure in each picture: it moves, fades, changes its cel and is drawn. */
#include "ff7.h"
#include "ending.h"

/* A quarter for the part of a cel; w and h are one less than its size. */
#define setXYWH(p, x, y, w, h) \
    (p)->x0 = (x), (p)->y0 = (y), (p)->x1 = (x) + (w), (p)->y1 = (y), \
    (p)->x2 = (x), (p)->y2 = (y) + (h), (p)->x3 = (x) + (w), (p)->y3 = (y) + (h)
#define setUVWH(p, u, v, w, h) \
    (p)->u0 = (u), (p)->v0 = (v), (p)->u1 = (u) + (w), (p)->v1 = (v), \
    (p)->u2 = (u), (p)->v2 = (v) + (h), (p)->u3 = (u) + (w), (p)->v3 = (v) + (h)

/*
 * @routine ending 800A3368 FigureMove
 * WHAT IT DOES: Moves a figure one step toward its target.
 * HOW: The place keeps 12 bits of fraction. The last step ends the moving.
 * Entry: the figure. Exit: its place and its position.
 */
void FigureMove(Figure *figure)
{
    VECTOR step;

    if (figure->flags & FIGURE_MOVES) {
        if (NodeStepOnScreen(&figure->node, &figure->target, &step, figure->speed)) {
            figure->flags ^= FIGURE_MOVES;
        }
        figure->place.vx += step.vx;
        figure->place.vy += step.vy;
        figure->place.vz += step.vz;
        figure->node.position.vx = figure->place.vx / ONE;
        figure->node.position.vy = figure->place.vy / ONE;
        figure->node.position.vz = figure->place.vz / ONE;
    }
}

/*
 * @routine ending 800A343C FigureFade
 * WHAT IT DOES: Lets a figure's fade go on by one step.
 * HOW: When the time is over the figure gets the exact colour the fade ends with.
 * Entry: the figure. Exit: its colour.
 */
void FigureFade(Figure *figure)
{
    if (figure->flags & FIGURE_FADES) {
        figure->red += figure->redStep;
        figure->green += figure->greenStep;
        figure->blue += figure->blueStep;
        figure->fadeTime--;
        if (figure->fadeTime == 0) {
            figure->flags ^= FIGURE_FADES;
            figure->red = figure->redEnd;
            figure->green = figure->greenEnd;
            figure->blue = figure->blueEnd;
        }
    }
}

/*
 * @routine ending 800A34C4 FigurePlay
 * WHAT IT DOES: Changes a figure's cel when the time of the one before is over.
 * HOW: After the last cel it begins again or stays there.
 * Entry: the figure. Exit: its cel and the time that is left.
 */
void FigurePlay(Figure *figure)
{
    u32 count;

    if (figure->flags & FIGURE_PLAYS) {
        count = *figure->file;
        if (figure->celTime == 0) {
            figure->cel++;
            if (figure->cel >= count) {
                if (figure->flags & FIGURE_REPEATS) {
                    figure->cel = 0;
                } else {
                    figure->cel--;
                }
            }
            CelFind(figure->file, figure->cel);
            figure->celTime = found_cel->time;
        }
        figure->celTime--;
    }
}

/*
 * @routine ending 800A358C FigureDraw
 * WHAT IT DOES: Draws a figure's cel.
 * HOW: One quarter for each part of the cel, in the figure's colour. When the figure blends, its kind of blending goes
 *      into the page.
 * Entry: the drawing list, a value that is not used, the place for the packets, the figure. Exit: the place behind the
 *      packets.
 */
POLY_FT4 *FigureDraw(u32 *ot, s32 unused, POLY_FT4 *poly, Figure *figure)
{
    u32 count;
    u32 i;
    CelPart *part;
    Cel *cel;
    s16 x;
    s16 y;
    u16 w;
    u16 h;

    count = CelFind(figure->file, figure->cel);
    part = found_cel_parts;
    cel = found_cel;
    for (i = 0; i < count; i++) {
        x = part->x - cel->x + figure->node.position.vx;
        y = part->y - cel->y + figure->node.position.vy;
        w = part->w - 1;
        h = part->h - 1;
        setRGB0(poly, figure->red, figure->green, figure->blue);
        setXYWH(poly, x, y, w, h);
        setUVWH(poly, part->u, part->v, w, h);
        poly->tpage = part->page;
        poly->clut = part->clut;
        SetPolyFT4(poly);
        if (figure->flags & FIGURE_BLENDS) {
            SetSemiTrans(poly, 1);
            poly->tpage |= (figure->flags & FIGURE_BLENDING) >> 8;
        }
        AddPrim(ot, poly);
        poly++;
        part++;
    }
    return poly;
}

/*
 * @routine ending 800A379C NodeStepOnScreen
 * WHAT IT DOES: Works out a node's next step toward a place on the screen.
 * HOW: As NodeStepToward, but straight across or straight up and down needs no root.
 * Entry: the node, the place, the place for the step, the speed, 4096 for one point. Exit: the step with 12 bits of
 *      fraction; 1 when it is the last one.
 */
s32 NodeStepOnScreen(Node *node, VECTOR *target, VECTOR *step, s32 speed)
{
    VECTOR way;
    s32 straight;

    way.vx = target->vx - node->position.vx;
    way.vy = target->vy - node->position.vy;
    way.vz = target->vz - node->position.vz;
    if (way.vx == 0) {
        straight = way.vy < 0 ? -ONE : ONE;
        setVector(*step, 0, straight, 0);
    } else if (way.vy == 0) {
        straight = way.vx < 0 ? -ONE : ONE;
        setVector(*step, straight, 0, 0);
    } else {
        VectorNormal(&way, step);
    }
    if (way.vx >= -2 && way.vx < 2 && way.vy >= -2 && way.vy < 2 && way.vz >= -2 && way.vz < 2) {
        step->vx = way.vx << 12;
        step->vy = way.vy << 12;
        step->vz = way.vz << 12;
        return 1;
    }
    if (speed != ONE) {
        step->vx = speed * step->vx / ONE;
        step->vy = speed * step->vy / ONE;
        step->vz = speed * step->vz / ONE;
    }
    return 0;
}

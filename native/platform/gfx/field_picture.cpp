/* field_picture.cpp: how a field's picture fills a window wider than the original's.
 *
 * A picture is painted for a screen of 320 points, and many are no wider. Such a one is shown larger, until both
 * its sides reach the window's (gfx_field). Fewer of its rows are left then, so they go up and down with whom they
 * have to show, within the rows the original showed. A room painted on black goes on in black and stays as it is.
 * A film that covers the field is shown whole until somebody stands before it. */
#include <stdlib.h>
#include "game.h"
#include <math.h>
#include "gfx.h"
#include "kept.h"
#include "field_picture.h"

extern int fieldBeat;
extern int fieldViewRest[8];                  /* patch/src/field/ad_bk.cpp: the pixels between two points */

/* ---- what is painted ------------------------------------------------------------------------------------------- */

static KEPT int s_left, s_right;              /* where it begins and ends across, inside the camera's limits */
static KEPT int s_all_left, s_all_right;      /* the same for a room on black, beyond those limits too */
static KEPT int s_on_black;                   /* it touches neither of them: nothing is cut off there */
static KEPT int s_age;                        /* the beats since the field was entered */
/* The third and the fourth layer as pictures that do not come again beside themselves: a sky as wide as the
 * original's screen, or a keyhole one looks through. The window shows nothing beside such a one. */
static KEPT struct { int is, left, right, top, bottom; } s_sheet[2];

enum { PAGE = 256, PAGES = 42, EDGE = 8, DARK = 1, SCREEN = 300, KEYHOLE = 219, VENT = 252, FOOTBRIDGE = 420,
       FLOATING = 765 };

/* a part of a field's plane, and which of its points are painted and not black; all in points */
typedef struct paint {
    int left, top, wide, high;
    u8 *lit;
    int from, to;                             /* the tiles that lie there begin and end here */
} paint;

static paint paint_room(int left, int top, int right, int bottom)
{
    paint p = { left, top, right - left, bottom - top, 0, right, left };
    if (p.wide > 2 * EDGE && p.high > 0)
        p.lit = (u8 *)calloc((size_t)p.wide, (size_t)p.high);
    return p;
}

static const BackgroundTile *tile_at(const char *tiles, int i) { return (const BackgroundTile *)(tiles + i * 4188); }

static void paint_layer(paint *p, const char *tiles, int count, int size)
{
    const u16 *colours = (const u16 *)((const char *)GetFieldSection(3) + 12);
    for (int i = 0; i < count; i++) {
        const BackgroundTile *t = tile_at(tiles, i);
        const int number = t->blends ? t->blendPage : t->page;       /* one tile of las4_2 names page 353 */
        const char *page = number < PAGES ? AT(const char *, tilePages[number]) : 0;
        const int left = t->x - p->left, top = t->y - p->top;
        const int u = (int)(t->textureU * PAGE + 0.5f), v = (int)(t->textureV * PAGE + 0.5f);
        const int palette = (t->palette & 0x7f) < imagePaletteCount ? t->palette & 0x7f : imagePaletteCount - 1;
        const char *pixels;
        if (left <= -size || left >= p->wide || top <= -size || top >= p->high || u + size > PAGE || v + size > PAGE)
            continue;
        pixels = page ? AT(const char *, *(int *)(page + 4)) : 0;
        if (!pixels)
            continue;
        p->from = t->x < p->from ? t->x : p->from;
        p->to = t->x + size > p->to ? t->x + size : p->to;
        for (int y = 0; y < size; y++)
            for (int x = 0; x < size; x++) {
                const int at = (v + y) * PAGE + u + x, px = left + x, py = top + y;
                int c, green, blue;
                if (px < 0 || px >= p->wide || py < 0 || py >= p->high)
                    continue;
                if (*(const u16 *)(page + 26) == 1) {       /* a colour of a palette; the first is not drawn */
                    c = palette < 0 || !pixels[at] ? 0 : colours[palette * 256 + (u8)pixels[at]];
                    green = c >> 5 & 31;
                    blue = c >> 10 & 31;
                } else {
                    c = ((const u16 *)pixels)[at];
                    green = c >> 6 & 31;
                    blue = c >> 11 & 31;
                }
                if ((c & 31) > DARK || green > DARK || blue > DARK)
                    p->lit[py * p->wide + px] = 1;
            }
    }
    p->from = p->from < p->left ? p->left : p->from;
    p->to = p->to > p->left + p->wide ? p->left + p->wide : p->to;
}

static int lit_rows(const paint *p, int x)
{
    int rows = 0;
    for (int y = 0; y < p->high; y++)
        rows += p->lit[y * p->wide + x - p->left];
    return rows;
}

/* 1 when the tiles end in black on both sides: less than a fifth of their first and last points is painted */
static int fades_out(const paint *p)
{
    int before = 0, after = 0;
    if (p->to - p->from < 2 * EDGE)
        return 1;
    for (int i = 0; i < EDGE; i++) {
        before += lit_rows(p, p->from + i);
        after += lit_rows(p, p->to - 1 - i);
    }
    return before * 5 < p->high * EDGE && after * 5 < p->high * EDGE;
}

/* the third or the fourth layer; 1 when it is a sky that comes again beside itself */
static int measure_sheet(int layer, const char *tiles, int count, int again)
{
    int left = 32767, top = 32767, right = -32768, bottom = -32768, mixed = 0, dark;
    paint p;
    s_sheet[layer].is = 0;
    for (int i = 0; i < count; i++) {
        const BackgroundTile *t = tile_at(tiles, i);
        left = t->x < left ? t->x : left;
        right = t->x + 32 > right ? t->x + 32 : right;
        top = t->y < top ? t->y : top;
        bottom = t->y + 32 > bottom ? t->y + 32 : bottom;
        mixed += t->blends != 0;
    }
    if (right - left < SCREEN || right - left > 2048 || bottom - top > 2048 || mixed * 2 > count)
        return 0;
    p = paint_room(left, top, right, bottom);
    if (!p.lit)
        return 0;
    paint_layer(&p, tiles, count, 32);
    dark = fades_out(&p);
    free(p.lit);
    if (again <= right - left + 8)
        return !dark;
    s_sheet[layer].is = layer == 1 || !dark;                /* what lies before all hides what is beside it, dark or not */
    s_sheet[layer].left = left;
    s_sheet[layer].right = right;
    s_sheet[layer].top = top;
    s_sheet[layer].bottom = bottom;
    return 0;
}

/* A room on black may be painted a little further than the camera of the original went: a footbridge, a pipe. */
static void measure_all_painted(const FieldSection *in)
{
    const char *tiles[2] = { layer1Loaded ? (const char *)layer1Tiles : 0, layer2Loaded ? (const char *)layer2Tiles : 0 };
    const int count[2] = { layer1TileCount, layer2TileCount };
    int left = in->cameraLeft, right = in->cameraRight;
    paint p;
    for (int layer = 0; layer < 2; layer++)
        for (int i = 0; tiles[layer] && i < count[layer]; i++) {
            const BackgroundTile *t = tile_at(tiles[layer], i);
            left = t->x < left ? t->x : left;
            right = t->x + 16 > right ? t->x + 16 : right;
        }
    if (right - left > 4096)
        return;
    p = paint_room(left, in->cameraTop, right, in->cameraBottom);
    if (!p.lit)
        return;
    for (int layer = 0; layer < 2; layer++)
        if (tiles[layer])
            paint_layer(&p, tiles[layer], count[layer], 16);
    for (int x = p.from; x < p.to; x++)
        if (lit_rows(&p, x)) {
            s_all_left = x < s_all_left ? x : s_all_left;
            s_all_right = x + 1 > s_all_right ? x + 1 : s_all_right;
        }
    free(p.lit);
}

/* the background of a field has just been read, its pages and palettes are at hand */
void MeasureFieldPicture(void)
{
    const FieldSection *in = GetFieldSection(7);
    paint p;
    int first = 0, last = 0, found = 0, sky;

    s_age = 0;
    s_on_black = 1;
    s_sheet[0].is = s_sheet[1].is = 0;
    s_left = s_all_left = -32768;
    s_right = s_all_right = 32767;
    if (!in || !GetFieldSection(3))
        return;
    sky = layer3Loaded && measure_sheet(0, (const char *)layer3Tiles, layer3TileCount, in->layer3Width);
    if (layer4Loaded)
        measure_sheet(1, (const char *)layer4Tiles, layer4TileCount, in->layer4Width);

    p = paint_room(in->cameraLeft, in->cameraTop, in->cameraRight, in->cameraBottom);
    if (!p.lit)
        return;
    if (layer1Loaded)
        paint_layer(&p, (const char *)layer1Tiles, layer1TileCount, 16);
    if (layer2Loaded)
        paint_layer(&p, (const char *)layer2Tiles, layer2TileCount, 16);
    /* (stairs and shafts narrower than the original's screen stood between black walls there too) */
    s_on_black = p.to - p.from < SCREEN || fades_out(&p);
    if (currentFieldId == FLOATING)
        s_on_black = 0;                       /* rocks in the dark, cut off where the picture ends: they go out of the window */
    for (int x = p.from; x < p.to; x++)
        if (lit_rows(&p, x) * 50 > p.high) {
            first = found ? first : x;
            last = x + 1;
            found = 1;
        }
    free(p.lit);
    if (sky || s_sheet[0].is || s_sheet[1].is) {
        if (s_on_black)
            found = 0;                        /* what is painted before the sky does not say where the picture ends */
        s_on_black = 0;
    }
    if (found) {
        s_left = first;
        s_right = last;
    } else {
        s_left = in->cameraLeft;
        s_right = in->cameraRight;
    }
    s_all_left = in->cameraLeft;
    s_all_right = in->cameraRight;
    if (s_on_black)
        measure_all_painted(in);
}

/* ---- whom the rows that are left have to show ------------------------------------------------------------------ */

static KEPT float s_want, s_owed;             /* on this beat; and what is still to go to it */
static KEPT float s_down, s_down_before;      /* the middle of the rows, below that of the original's; in points */

static int film_covers(void) { return moviePlaying && moviesLocked != 1 && fieldShownUnderMovie != 1; }

/* where a place of a model lies, from the middle of the original's picture; 0 when it is not before the camera */
static int place_of(int model, int above, float *x, float *y)
{
    FRAME {
        SLOT s16 place[4];
        SLOT s16 seen[4];
    } L;
    const FieldModelState *m = &fieldModelStates[model];
    int depth;
    L.place[0] = (s16)((m->x >> 12) + m->offsetX);
    L.place[1] = (s16)((m->y >> 12) + m->offsetY);
    L.place[2] = (s16)((m->z >> 12) + m->offsetZ + above);
    L.place[3] = L.seen[0] = L.seen[1] = 0;   /* (at the eye itself nothing is written) */
    depth = ProjectFieldPoint((EffectScratchVector *)L.place, (EffectScratchVector *)L.seen);
    *x = (float)(L.seen[0] + screenShiftX - screenShakeX);
    *y = (float)(L.seen[1] + screenShiftY - screenShakeY);
    return depth > 0;
}

/* 1 when a model stands in the original's picture, from high to low */
static int in_sight(int model, float *high, float *low)
{
    float x;
    if (!fieldModelStates[model].visible || !fieldModels[model].scene || !fieldModels[model].scene->isShown)
        return 0;
    return place_of(model, 0, &x, low) && place_of(model, (int)fieldScale * 128 >> 9, &x, high) && x >= -160 && x <= 160 && *low >= -112 && *high <= 112;
}

/* how far the rows have to go at least, so that they show those from high to low */
static float way_to(float high, float low, float half) { return low > half ? low - half : high < -half ? high + half : 0; }

static float wanted(float half)
{
    enum { HEAD = 12, FEET = 8 };
    float x, y, foot, high = 1e9f, low = -1e9f, own_high = 0, own_low = 0;
    int own = 0;

    if (!scriptScrolls && !film_covers()) {   /* the original's view follows the player, until its own rows end */
        return place_of(playerModelSlot, cameraFocusHeight, &x, &y) ? y : 0;
    }
    /* a script leads the view: it stays where that wants it, as long as everybody it shows is still seen */
    for (int i = 0; i < fieldModelCount; i++) {
        if (!in_sight(i, &y, &foot))
            continue;
        y -= HEAD;
        foot += FEET;
        high = fminf(high, y);
        low = fmaxf(low, foot);
        if (i == playerModelSlot) {
            own = 1;
            own_high = y;
            own_low = foot;
        }
    }
    if (low < high)
        return 0;
    if (low - high <= 2 * half)
        return way_to(high, low, half);
    return own ? way_to(own_high, own_low, half) : 0;
}

/* how much of the picture's width may be seen at once, in its pixels */
static float most_wide(void)
{
    /* four have a corner that is not painted. The original's view never came there, and so much of the width
     * keeps it out of sight wherever the player can go */
    static const struct { short field, points; } cut_corner[] = { { 172, 344 }, { 312, 328 }, { 429, 408 }, { 436, 376 } };
    int points = s_right - s_left;

    if (film_covers())
        return 640;
    if (s_on_black)
        return 1e9f;
    for (const auto &c : cut_corner)
        points = c.field == currentFieldId && c.points < points ? c.points : points;
    for (const auto &sheet : s_sheet)
        points = sheet.is && sheet.right - sheet.left < points ? sheet.right - sheet.left : points;
    return (float)(points * fieldPixelScale);
}

/* how many points the window shows to each side of the view's middle */
int FieldViewReach(void)
{
    const float wide = gfx_view.x1 - gfx_view.x0;
    return wide > 640 ? (int)(wide / gfx_field_zoom(most_wide()) / (float)(2 * fieldPixelScale)) : 160;
}

/* on the beat, when the view stands: cut is 1 when it has not come there from the last one */
void MoveFieldRows(int cut)
{
    const float half = 120 / gfx_field_zoom(most_wide()), most = 120 - half;
    float want;

    s_down_before = s_down;
    s_age += s_age < 1000;
    want = most > 0 ? fmaxf(-most, fminf(most, wanted(half))) : 0;
    if (cut || s_age < 10)
        s_owed = 0;
    else if (fabsf(want - s_want) > 6)        /* somebody has come or gone: there by and by */
        s_owed += s_want - want;
    s_want = want;
    s_owed *= 0.9f;
    s_down = want + s_owed;
    if (cut || s_age < 10)
        s_down_before = s_down;
}

/* ---- each picture ---------------------------------------------------------------------------------------------- */

static KEPT float s_share;                    /* how much of its full size it has been brought to */

/* what is drawn now is the field, or the film that covers it */
void BeginFieldPicture(void)
{
    const int covered = film_covers();
    gfx_view_t borders = { 0, 0, 640, 448 };
    gfx_fill fill = { 0, 640, most_wide(), 0, 0 };
    float share = 1, high, low;

    if (covered) {
        share = 0;
        for (int i = 0; i < fieldModelCount && !fieldPictureHidden; i++)
            share = in_sight(i, &high, &low) ? 1 : share;
    } else {
        const int left = s_left > fieldTriggers->cameraLeft ? s_left : fieldTriggers->cameraLeft;
        const int right = s_right < fieldTriggers->cameraRight ? s_right : fieldTriggers->cameraRight;
        const int across = 320 - layer2ViewX, down = 224 - layer2ViewY;
        borders.x0 = (float)((left + across) * fieldPixelScale - fieldViewRest[0]);
        borders.x1 = (float)((right + across) * fieldPixelScale - fieldViewRest[0]);
        borders.y0 = (float)((fieldTriggers->cameraTop + down) * fieldPixelScale - fieldViewRest[1]);
        borders.y1 = (float)((fieldTriggers->cameraBottom + down) * fieldPixelScale - fieldViewRest[1]);
        fill.x0 = borders.x0;
        fill.x1 = borders.x1;
        if (s_on_black) {                        /* a room on black: all that was painted of it, the camera's end or not */
            borders.x0 = (float)((s_all_left + across) * fieldPixelScale - fieldViewRest[0]);
            borders.x1 = (float)((s_all_right + across) * fieldPixelScale - fieldViewRest[0]);
        }
        if (currentFieldId == VENT || currentFieldId == FOOTBRIDGE) {    /* a model stands half beside the picture */
            borders.x0 = gfx_view.x0;
            borders.x1 = gfx_view.x1;
        }
        for (int i = 0; i < 2; i++)
            if (s_sheet[i].is) {
                const int from = 320 - (i ? layer4ViewX : layer3ViewX), rest = fieldViewRest[2 + 2 * i];
                fill.x0 = fmaxf(fill.x0, (float)((s_sheet[i].left + from) * fieldPixelScale - rest));
                fill.x1 = fminf(fill.x1, (float)((s_sheet[i].right + from) * fieldPixelScale - rest));
            }
        if (s_sheet[1].is && currentFieldId == KEYHOLE) {      /* nor is there anything to be seen above and below it */
            const int from = 224 - layer4ViewY, rest = fieldViewRest[5];
            borders.y0 = fmaxf(borders.y0, (float)((s_sheet[1].top + from) * fieldPixelScale - rest));
            borders.y1 = fminf(borders.y1, (float)((s_sheet[1].bottom + from) * fieldPixelScale - rest));
        }
        fill.x0 -= (float)(screenShakeX * fieldPixelScale);
        fill.x1 -= (float)(screenShakeX * fieldPixelScale);
    }
    if (s_age < 30)
        s_share = share;
    else
        s_share += fmaxf(-1 / 40.0f, fminf(1 / 40.0f, share - s_share));
    fill.share = s_share * s_share * (3 - 2 * s_share);
    fill.down = (fieldBeat ? (s_down + s_down_before) / 2 : s_down) * fieldPixelScale;
    gfx_field(&borders, !covered && s_on_black ? 0 : &fill);
}

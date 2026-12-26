/* The stars that fly past at the end of the ending. Each is a short line that comes nearer. */
#include "ff7.h"
#include "ending.h"

#define FAR_AWAY 0x4000

extern SVECTOR star_line[];
extern s32 star_picture;
extern s32 star_shift_depth;
extern s32 star_shift_across;
extern s32 star_shift_down;
extern Node star_view;
extern Node stars[];
extern LINE_G2 star_lines[][STAR_COUNT];
extern VECTOR star_view_upright;
extern SVECTOR star_view_target;
extern u32 star_lists[][256];

s32 rand(void);
void srand(u32 seed);
s32 RotTransPers3(SVECTOR *a, SVECTOR *b, SVECTOR *c, void *screenA, void *screenB, void *screenC, s32 *shade, s32 *flag);

/*
 * @routine ending 800A17C0 ScriptStartStars
 * WHAT IT DOES: Script order 28: sets up the stars.
 * HOW: 256 stars stand in 16 columns and 16 rows, each at a depth by chance. Their lines are blue where they are
 *      nearer and black at the far end.
 * Entry: nothing. Exit: 1, the script goes on; the screen is switched on.
 */
s32 ScriptStartStars(void)
{
    s32 i;
    s32 x;                              /* later the number of the picture */
    s32 y;
    s32 z;
    SVECTOR *place;

    srand(VSync(1));
    NodeHang(0, &star_view);
    setVector(star_view.position, 0, 0, -1024);
    for (i = 0, x = -0x2000, y = -1005; i < STAR_COUNT; i++) {
        NodeHang(&star_view, &stars[i]);
        place = &stars[i].position;
        z = rand() / 2 + FAR_AWAY;
        setVector(*place, x, y, z);
        x += 0x400;
        if (x >= 0x2000) {
            x = -0x2000;
            y += 0x100;
        }
    }
    for (x = 0; x < 2; x++) {
        for (i = 0; i < STAR_COUNT; i++) {
            star_lines[x][i].r1 = 160;
            star_lines[x][i].g1 = 220;
            star_lines[x][i].b1 = 250;
            star_lines[x][i].r0 = 16;
            star_lines[x][i].g0 = 16;
            star_lines[x][i].b0 = 16;
            star_lines[x][i].r0 = star_lines[x][i].g0 = star_lines[x][i].b0 = 0;
            SetLineG2(&star_lines[x][i]);
        }
    }
    SetDispMask(1);
    return 1;
}

/*
 * @routine ending 800A19A4 ScriptRunStars
 * WHAT IT DOES: Script order 29: moves and draws the stars of one picture.
 * HOW: Works out the view, then takes each star nearer; one that is behind the viewer goes back to the far end. The
 *      far ones are darker. The lines are sorted by depth in a list of their own. Six buttons change three numbers
 *      that nothing reads.
 * Entry: nothing. Exit: 0, so that the script stays at this order.
 */
s32 ScriptRunStars(void)
{
    s32 i;
    s32 shade;
    s32 red;
    s32 green;
    s32 blue;
    s32 light;
    s32 flag;
    u32 depth;
    u32 *ot;
    SVECTOR *to;

    star_picture ^= 1;
    if (first_pad_held & 0x1000) {
        star_shift_down -= 8;
    } else if (first_pad_held & 0x4000) {
        star_shift_down += 8;
    } else if (first_pad_held & 0x2000) {
        star_shift_across += 8;
    } else if (first_pad_held & 0x8000) {
        star_shift_across -= 8;
    } else if (first_pad_held & 4) {
        star_shift_depth -= 16;
    } else if (first_pad_held & 8) {
        star_shift_depth += 16;
    }
    to = &star_view_target;
    star_view_target.vz = 0;
    setVector(star_view_target, 0, 0, 0);
    setVector(star_view_upright, 0, -ONE, 0);
    ViewFromPlaces(&star_view.matrix, &star_view.position, to, &star_view_upright);
    ot = star_lists[star_picture];
    ClearOTag(ot, 256);
    for (i = 0; i < STAR_COUNT; i++) {
        if (star_picture) {
            stars[i].position.vz -= 32;
        } else {
            stars[i].position.vz -= 128;
        }
        if (stars[i].position.vz < 0) {
            stars[i].position.vz = FAR_AWAY;
        }
        NodeMatrixUprightFirst(&stars[i]);
        SetRotMatrix(&stars[i].matrix);
        SetTransMatrix(&stars[i].matrix);
        depth = RotTransPers3(&star_line[0], &star_line[1], &star_line[2], &star_lines[star_picture][i].x0,
                              &star_lines[star_picture][i].x1, &shade, &light, &flag);
        shade = stars[i].position.vz >> 6;
        red = 160 - shade;
        if (red < 0) {
            star_lines[star_picture][i].r1 = 0;
        } else {
            star_lines[star_picture][i].r1 = red;
        }
        green = 220 - shade;
        if (green < 0) {
            star_lines[star_picture][i].g1 = 0;
        } else {
            star_lines[star_picture][i].g1 = green;
        }
        blue = 250 - shade;
        if (blue < 0) {
            star_lines[star_picture][i].b1 = 0;
        } else {
            star_lines[star_picture][i].b1 = blue;
        }
        depth >>= 6;
        AddPrim(&ot[depth], &star_lines[star_picture][i]);
    }
    DrawOTag(ot);
    return 0;
}

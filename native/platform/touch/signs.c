/* signs.c: see signs.h. Each picture is put together once from the files of the player's game. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "os.h"
#include "rdr.h"
#include "signs.h"

enum { SIDE = 96 };                              /* the largest: a portrait's height */
typedef struct canvas { int w, h; uint8_t at[SIDE * SIDE][4]; } canvas;

/* ---- drawn ones --------------------------------------------------------------------------------------------- */
/* A letter is a colour of the list below, a point is clear. */
typedef struct drawing { int sign; const char *row[16]; } drawing;
static const drawing drawings[] = {
    { SIGN_EYE, {
        "................",
        ".....kkkkkk.....",
        "...kkmmmmmmkk...",
        "..kmmwwwwwwmmk..",
        ".kmwwwbbbbwwwmk.",
        "kmwwwbllllbwwwmk",
        "kwwwbllkklwbwwwk",
        "kwwwblkkkkwbwwwk",
        "kwwwblkkkklbwwwk",
        "kgwwbllkkllbwwgk",
        ".kgwwbllllbwwgk.",
        "..kggwbbbbwggk..",
        "...kkggggggkk...",
        ".....kkkkkk.....",
        "................",
        "................" } },
    { SIGN_TICK, {
        "................",
        ".............kk.",
        "............kwwk",
        "...........kwwgk",
        "..........kwwgk.",
        ".........kwwgk..",
        ".kk......kwwk...",
        "kwwk....kwwgk...",
        "kwwgk..kwwgk....",
        ".kwwgkkwwgk.....",
        "..kwwgwwwk......",
        "...kwwwwgk......",
        "....kwwgk.......",
        ".....kkk........",
        "................",
        "................" } },
    { SIGN_HELP, {
        "................",
        "....kkkkkkk.....",
        "...kyyyyyyyk....",
        "..kyyyooyyyyk...",
        "..kyyokkkyyyk...",
        "..kyyk..kyyyk...",
        "...kk..kyyyok...",
        "......kyyyok....",
        ".....kyyyok.....",
        ".....kyyok......",
        ".....kyyk.......",
        "......kk........",
        ".....kyyk.......",
        ".....kyok.......",
        "......kk........",
        "................" } },
    { SIGN_SWAP, {
        "................",
        "..........kk....",
        "..........kwk...",
        ".kkkkkkkkkkwwk..",
        ".kwwwwwwwwwwwwk.",
        ".kgggggggggwwgk.",
        ".kkkkkkkkkkwgk..",
        "....kk....kgk...",
        "...kwk....kk....",
        "..kwwkkkkkkkkkk.",
        ".kwwwwwwwwwwwwk.",
        ".kgwwgggggggggk.",
        "..kgwkkkkkkkkkk.",
        "...kgk..........",
        "....kk..........",
        "................" } },
    { SIGN_FLAG, {
        "................",
        "..kk............",
        ".kywkkkkk.......",
        "..kwrrrrrkkk....",
        "..kwrrrrrrrrkkk.",
        "..kwrrrrrrrrrrk.",
        "..kwrrrrrrrrrk..",
        "..kwRRrrrrrrk...",
        "..kwkkRRRrrrrk..",
        "..kwk.kkkRRRRRk.",
        "..kwk....kkkkk..",
        "..kmk...........",
        "..kmk...........",
        "..kmk...........",
        ".kkmkk..........",
        "................" } },
    { SIGN_FINISH, {
        "................",
        ".kk.............",
        "kywkkkkkkkkkkkk.",
        ".kwkkwwkkwwkkwk.",
        ".kwkkwwkkwwkkwk.",
        ".kwwwkkwwkkwwkk.",
        ".kwwwkkwwkkwwkk.",
        ".kwkkwwkkwwkkwk.",
        ".kwkkwwkkwwkkwk.",
        ".kwwwkkwwkkwwkk.",
        ".kwkkkkkkkkkkkk.",
        ".kmk............",
        ".kmk............",
        ".kmk............",
        "kkmkk...........",
        "................" } },
    { SIGN_SKIP, {
        "................",
        "................",
        "kk.....kk.......",
        "kwkk...kwkk.....",
        "kwwwkk.kwwwkk...",
        "kwwwwwkkwwwwwkk.",
        "kwwwwwwwwwwwwwwk",
        "kgwwwwwggwwwwwgk",
        "kgggggkkgggggkk.",
        "kgggkk.kgggkk...",
        "kgkk...kgkk.....",
        "kk.....kk.......",
        "................",
        "................",
        "................",
        "................" } },
    { SIGN_HALT, {
        "................",
        "................",
        "..kkkkk..kkkkk..",
        "..kwwgk..kwwgk..",
        "..kwwgk..kwwgk..",
        "..kwwgk..kwwgk..",
        "..kwwgk..kwwgk..",
        "..kwwgk..kwwgk..",
        "..kwwgk..kwwgk..",
        "..kwwgk..kwwgk..",
        "..kwwgk..kwwgk..",
        "..kwwgk..kwwgk..",
        "..kgggk..kgggk..",
        "..kkkkk..kkkkk..",
        "................",
        "................" } },
    { SIGN_TURN, {
        "................",
        ".....kkkkk......",
        "...kkwwwwwkk....",
        "..kwwwwwwwwwk...",
        ".kwwwgkkkgwwwk..",
        ".kwwgk...kgwwk..",
        "kwwgk.....kwwgk.",
        "kwwk....kkkwwgkk",
        "kwwk....kwwwwwwk",
        "kwwk.....kwwwwk.",
        "kwwgk.....kwwk..",
        ".kwwk......kk...",
        ".kwwgk..........",
        "..kgwwk.........",
        "...kkk..........",
        "................" } },
    { SIGN_TORPEDO, {
        "................",
        "................",
        "................",
        "kk..............",
        "kmkkkkkkkkkkk...",
        "kmmkwwwwwwwrrkk.",
        ".kmkggggggggrrrk",
        "kmmmmmmmmmmmrRRk",
        ".kdkddddddddRRRk",
        "kddkddddddddRRk.",
        "kdkkkkkkkkkkkk..",
        "kk..............",
        "................",
        "................",
        "................",
        "................" } },
    { SIGN_CHART, {
        "................",
        "kkkk........kkkk",
        "kllllkkkkkkllllk",
        "klllblllllllbllk",
        "klelbllllllebllk",
        "kleebllleellbelk",
        "klelblleeellbeek",
        "klllbllleelleelk",
        "kllebllllllebllk",
        "kleeblllllllbllk",
        "klelbllrrlllbllk",
        "klllbllrrlllbllk",
        "kllllkkkkkkllllk",
        "kkkk........kkkk",
        "................",
        "................" } },
    { SIGN_BUGGY, {
        "................",
        "................",
        "......kkkkk.....",
        ".....klllkwk....",
        "....kllllkwwk...",
        "...klllllkwwwk..",
        "..kkkkkkkkkkkkk.",
        ".kooooooooooooyk",
        "kyoooonnnnooooyk",
        "konkkkonnokkkook",
        "knkdddknnkdddknk",
        ".kddmddkkddmddk.",
        ".kdmwmdkkdmwmdk.",
        ".kddmddkkddmddk.",
        "..kdddk..kdddk..",
        "...kkk....kkk..." } },
    { SIGN_PLANE, {
        "................",
        "..............kk",
        ".kk..........krk",
        "kmk.........krrk",
        "kmk.kkkkkkkkrrRk",
        ".kkkwwwwllwwwRk.",
        ".kywwwwwllwwggk.",
        ".kygggggggggkk..",
        "kmkkkrrrrrkkk...",
        "kmk.krrrrrRk....",
        ".kk..kRRRRRk....",
        "..kkkkkkkkkkk...",
        ".kgggggggggggk..",
        "..kddddddddkk...",
        "...kkkkkkkk.....",
        "................" } },
    { SIGN_AIRSHIP, {
        "................",
        "kk....k.....k...",
        "krk..kgk...kgk..",
        "krrkkkmkkkkkmkkk",
        ".krrkkmmmmmmmmk.",
        "k.kooooooooookk.",
        "gkooyyyyyyyyoook",
        "wkollkllkllkooyk",
        "wkooooooooooonk.",
        "gkknnnnnnnnnnk..",
        "k.kknnnnnnnkk...",
        ".krrkkmmmkk.....",
        "krrk.kgggk......",
        "kkk...kkk.......",
        "................",
        "................" } },
    { SIGN_HEART, {
        "................",
        "................",
        "...kkk...kkk....",
        "..krrrk.krrrk...",
        ".krwwrrkrrrrrk..",
        ".krwrrrrrrrrRk..",
        ".krrrrrrrrrrRk..",
        ".krrrrrrrrrrRk..",
        "..krrrrrrrrRk...",
        "...krrrrrrRk....",
        "....krrrrRk.....",
        ".....krrRk......",
        "......kRk.......",
        ".......k........",
        "................",
        "................" } },
    { SIGN_CROSS, {
        "................",
        "..kk........kk..",
        ".krrk......krrk.",
        ".krrrk....krrRk.",
        "..krrrk..krrRk..",
        "...krrrkkrrRk...",
        "....krrrrrRk....",
        ".....krrrRk.....",
        ".....krrrrk.....",
        "....krrrrrrk....",
        "...krrRkkrrrk...",
        "..krrRk..krrRk..",
        ".krrRk....krrRk.",
        ".kRRk......kRRk.",
        "..kk........kk..",
        "................" } },
    { SIGN_KEYS, {
        "................",
        "................",
        "................",
        "kkkkkkkkkkkkkkkk",
        "kggggggggggggggk",
        "kgwkwkwkwkwkwkgk",
        "kgkkkkkkkkkkkkgk",
        "kgkwkwkwkwkwkwgk",
        "kgkkkkkkkkkkkkgk",
        "kgwkwwwwwwwkwwgk",
        "kggggggggggggggk",
        "kmmmmmmmmmmmmmmk",
        "kkkkkkkkkkkkkkkk",
        "................",
        "................",
        "................" } },
    { SIGN_NUT, {
        "................",
        "........kk......",
        ".......knk......",
        "....kkkknkkk....",
        "...knnnnnnnnk...",
        "..knonononononk.",
        "..knnnnnnnnnnnk.",
        "..kkkkkkkkkkkkk.",
        "..kyyoooooooonk.",
        "..kywyooooooonk.",
        "..kyyooooooonnk.",
        "...kooooooonnk..",
        "....koooonnnk...",
        ".....kkonnkk....",
        ".......kkk......",
        "................" } },
    { SIGN_WIND, {
        "................",
        ".......kkkk.....",
        "......kwwwwk....",
        "......kkkkwwk...",
        ".kkkkkkkkkwwk...",
        "kwwwwwwwwwwk....",
        "kkkkkkkkkkkkkk..",
        "..kllllllllllwk.",
        "...kkkkkkkkkkwwk",
        "kkkkkkkk.kkkkwwk",
        "kwwwwwwwkkwwwwk.",
        ".kkkkkkwwkkkkk..",
        "....kkkwwk......",
        "....kwwwk.......",
        ".....kkk........",
        "................" } },
    { SIGN_WHEEL, {
        "................",
        "......kkkk......",
        "..kk..kwgk..kk..",
        ".kwgkkkwgkkkwgk.",
        ".kgwwwwwwwwwgmk.",
        "..kwwgkkkkgwgk..",
        ".kkwgk....kwgkk.",
        "kwwwk......kwggk",
        "kgggk......kgmmk",
        ".kkwgk....kggkk.",
        "..kwwgkkkkggmk..",
        ".kwgggggggggmmk.",
        ".kgmkkkggkkkgmk.",
        "..kk..kgmk..kk..",
        "......kkkk......",
        "................" } },
    { SIGN_FLAME, {
        ".......k........",
        "......krk.......",
        "......krrk......",
        ".....krrrk......",
        "....krrrrk.k....",
        "...krrorrkkrk...",
        "...kroorrrrrk...",
        "..krrooorrrrrk..",
        "..krooooorrorrk.",
        "..krooyooroorrk.",
        "..krooyyoooorrk.",
        "..krroyyyyoorRk.",
        "...krooywyoork..",
        "...kRroywyorRk..",
        "....kkRoooRkk...",
        "......kkkkk....." } },
    { SIGN_SUBMARINE, {
        "................",
        "......kkk.......",
        "......kmkk......",
        "......kmmk......",
        "....kkkmkkk.....",
        "....krrrrrk.....",
        "k.kkkrrrrrkkkk..",
        "kkrrrrrrrrrrrrk.",
        "krrrrrwwrrwwrrrk",
        "kRrrrwllwwllwrrk",
        "kRRrrwllwwllwrrk",
        "kkRRRRwwRRwwRRk.",
        "k.kkRRRRRRRRkk..",
        "....kkkkkkkk....",
        "................",
        "................" } },
};

/* what stands in a bubble, 14 x 9 */
static const drawing in_bubble[] = {
    { SIGN_LOOK, { "......rr", "......rr", "......rr", "......rr", "......RR", "", "......rr", "......RR" } },
    { SIGN_CLIMB, { "....nn....nn", "....oooooooo", "....nn....nn", "....oooooooo", "....nn....nn", "....oooooooo", "....nn....nn", "....oooooooo",
                    "....nn....nn" } },
    { SIGN_JUMP, { ".......bb", "......bbbb", ".....bbbbbb", "....bbbbbbbb", "......bbbb", "......bbbb", "......BBBB", "......BBBB" } },
    { SIGN_READ, { "..nnnnn.nnnnn", "..nwwwwnwwwwn", "..nwddwnwddwn", "..nwwwwnwwwwn", "..nwddwnwddwn", "..nwwwwnwwwwn", "..nnnnnnnnnnn" } },
    { SIGN_OPEN, { "....nnnnnnn", "....nooooon", "....nonnnon", "....nooooon", "....noooyon", "....nooooon", "....nonnnon", "....nooooon", "....nnnnnnn" } },
};

static void dot(canvas *c, int x, int y, uint32_t rgb)
{
    uint8_t *d;
    if (x < 0 || y < 0 || x >= c->w || y >= c->h)
        return;
    d = c->at[y * SIDE + x];
    d[0] = (uint8_t)(rgb >> 16);
    d[1] = (uint8_t)(rgb >> 8);
    d[2] = (uint8_t)rgb;
    d[3] = 255;
}

/* the colours of the game's menu pictures */
static uint32_t ink(char letter)
{
    static const struct { char letter; uint32_t rgb; } inks[] = {
        { 'k', 0x181818 }, { 'w', 0xffffff }, { 'g', 0xbdbdbd }, { 'm', 0x8b8b8b }, { 'd', 0x4a4a4a }, { 'r', 0xf60818 }, { 'R', 0x9c0008 },
        { 'b', 0x0062bd }, { 'B', 0x104173 }, { 'l', 0x52bdff }, { 'y', 0xffbd39 }, { 'o', 0xe69429 }, { 'n', 0x835a18 }, { 'e', 0x5ac529 }
    };
    for (size_t i = 0; i < sizeof inks / sizeof *inks; i++)
        if (inks[i].letter == letter)
            return inks[i].rgb;
    return 0;
}

static char at(const drawing *d, int x, int y)
{
    return x < 0 || y < 0 || x > 15 || y > 15 || !d->row[y] || (size_t)x >= strlen(d->row[y]) ? '.' : d->row[y][x];
}

static void put(canvas *c, int x, int y, char letter)
{
    if (letter != '.')
        dot(c, x, y, ink(letter));
}

/* twice as large, with the corners of its steps filled: the game's own signs have dots half as large */
static void draw_twice(canvas *c, const drawing *d)
{
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {
            char p = at(d, x, y), up = at(d, x, y - 1), right = at(d, x + 1, y), left = at(d, x - 1, y), down = at(d, x, y + 1);
            put(c, x * 2, y * 2, left == up && left != down && up != right ? up : p);
            put(c, x * 2 + 1, y * 2, up == right && up != left && right != down ? right : p);
            put(c, x * 2, y * 2 + 1, down == left && down != right && left != up ? left : p);
            put(c, x * 2 + 1, y * 2 + 1, right == down && right != up && down != left ? down : p);
        }
}

static void draw(canvas *c, const drawing *d, int x, int y, int rows)
{
    for (int r = 0; r < rows; r++)
        for (int k = 0; k < 16; k++)
            put(c, x + k, y + r, at(d, k, r));
}

/* ---- the game's --------------------------------------------------------------------------------------------------- */
typedef struct source { int sign, file, palette, x, y, w, h, mirror, cut; } source;
static const source sources[] = {
    { SIGN_HAND, ART_WIN_B, 1, 192, 16, 48, 26, 0, 0 },
    { SIGN_MAP, ART_RADAR, 0, 0, 0, 72, 56, 0, 0 },
    { SIGN_CHOCOBO, ART_CHOCOBO, 0, 0, 16, 84, 80, 0, 0 },
    { SIGN_BOOT, ART_SLOTS, 6, 2, 130, 60, 60, 0, 1 },
    { SIGN_WATCH, ART_SLOTS, 4, 2, 194, 60, 60, 0, 1 },
    { SIGN_POINTS, ART_SLOTS, 6, 194, 194, 60, 60, 0, 1 },
    { SIGN_BAG, ART_WIN_A, 1, 192, 224, 32, 32, 0, 0 },
    { SIGN_SWORD, ART_WIN_A, 1, 224, 224, 32, 32, 0, 0 },
    { SIGN_SWORD_LEFT, ART_WIN_A, 1, 224, 224, 32, 32, 1, 0 },
    { SIGN_GLOVE, ART_WIN_C, 1, 224, 0, 32, 32, 0, 0 },
    { SIGN_ARMLET, ART_WIN_C, 1, 192, 128, 32, 32, 0, 0 },
    { SIGN_UP, ART_WIN_A, 7, 160, 68, 26, 24, 0, 0 },
    { SIGN_DOWN, ART_WIN_A, 7, 192, 68, 26, 24, 0, 0 },
    { SIGN_RIGHT, ART_WIN_A, 7, 160, 100, 26, 24, 0, 0 },
    { SIGN_LEFT, ART_WIN_A, 7, 192, 100, 26, 24, 0, 0 },
    { SIGN_ALL, ART_WIN_A, 6, 240, 32, 16, 14, 0, 0 },
    { SIGN_TARGET, ART_WIN_C, 1, 0, 170, 64, 18, 0, 0 },
    { SIGN_NOTES, ART_WIN_A, 1, 100, 132, 34, 28, 0, 0 },
    { SIGN_TALK, ART_WIN_C, 1, 192, 222, 32, 26, 0, 0 },
    { SIGN_ORB, ART_SLOTS, 2, 2, 2, 60, 60, 0, 1 },
    { SIGN_ORB_FAR, ART_SLOTS, 6, 2, 2, 60, 60, 0, 1 },
};

/* The pictures of the battle square stand on white: it goes, from the border inwards, and what is white inside stays. */
static int pale(const uint8_t *p) { return p[0] > 150 && p[1] > 150 && p[2] > 150; }

static void cut_out(canvas *c)
{
    int again = 1, x, y;
    for (y = 0; y < c->h; y++)
        for (x = 0; x < c->w; x++) {
            const uint8_t *p = c->at[y * SIDE + x];
            if ((x == 0 || y == 0 || x == c->w - 1 || y == c->h - 1) && pale(p))
                c->at[y * SIDE + x][3] = 0;
        }
    while (again)
        for (again = 0, y = 1; y < c->h - 1; y++)
            for (x = 1; x < c->w - 1; x++) {
                uint8_t *p = c->at[y * SIDE + x];
                if (p[3] && pale(p) && (!p[-1] || !p[7] || !p[3 - SIDE * 4] || !p[3 + SIDE * 4])) {
                    p[3] = 0;
                    again = 1;
                }
            }
}

static int from_game(canvas *c, int sign)
{
    for (size_t i = 0; i < sizeof sources / sizeof *sources; i++) {
        const source *s = &sources[i];
        if (s->sign != sign)
            continue;
        c->w = s->w;
        c->h = s->h;
        if (!art_pixels(s->file, s->palette, s->x, s->y, s->w, s->h, c->at[0], SIDE))
            return 0;
        if (s->cut)
            cut_out(c);
        for (int y = 0; sign == SIGN_MAP && y < c->h; y++)           /* the game shows it over the world, darker */
            for (int x = 0; x < c->w * 3; x++) {
                uint8_t *p = &c->at[y * SIDE + x / 3][x % 3];
                *p = (uint8_t)(*p > 127 ? 255 : *p * 2);
            }
        for (int y = 0; sign == SIGN_TALK && y < c->h; y++)          /* white, so that it is seen over any picture */
            for (int x = 0; x < c->w; x++) {
                uint8_t *p = c->at[y * SIDE + x];
                if (p[3] && p[0] > 100)
                    p[0] = p[1] = p[2] = p[0] > 170 ? 255 : 200;
            }
        for (int y = 0; s->mirror && y < c->h; y++)
            for (int x = 0; x < c->w / 2; x++) {
                uint8_t *a = c->at[y * SIDE + x], *b = c->at[y * SIDE + c->w - 1 - x], keep[4];
                memcpy(keep, a, 4);
                memcpy(a, b, 4);
                memcpy(b, keep, 4);
            }
        return 1;
    }
    return 0;
}

/* the game's bubble without its dots, and something else in it */
static int bubble(canvas *c, const drawing *d)
{
    if (!from_game(c, SIGN_TALK))
        return 0;
    for (int y = 9; y < 18; y++)
        for (int x = 5; x < 25; x++)
            if (c->at[y * SIDE + x][3])
                dot(c, x, y, 0xffffff);
    draw(c, d, 8, 8, 9);
    return 1;
}

/* ---- made once ---------------------------------------------------------------------------------------------------- */
typedef struct made { int state, w, h; uint32_t texture[2]; } made;       /* as it is, and under a finger */
static made s_made[SIGNS];

static uint32_t upload(const canvas *c, int lit)
{
    uint8_t *rgba = (uint8_t *)malloc((size_t)(c->w * c->h) * 4);
    uint32_t t;
    if (!rgba)
        ff7_die("out of memory for the controls");
    for (int y = 0; y < c->h; y++)
        for (int x = 0; x < c->w; x++) {
            const uint8_t *p = c->at[y * SIDE + x];
            uint8_t *d = rgba + (y * c->w + x) * 4;
            memcpy(d, p, 4);
            if (!d[3])
                d[0] = d[1] = d[2] = 0;
            else if (lit)                        /* the game's yellow, as the letters have it */
                d[2] = (uint8_t)(d[2] / 3);
        }
    t = rdr_texture(0, rgba, c->w, c->h);
    check_texture(t, rgba, c->w, c->h);
    free(rgba);
    return t;
}

static const made *picture(int sign)
{
    static canvas c;
    made *m;
    int there = 0;
    if (sign <= SIGN_NONE || sign >= SIGNS)
        return NULL;
    m = &s_made[sign];
    if (m->state)
        return m->state > 0 ? m : NULL;
    memset(&c, 0, sizeof c);
    for (size_t i = 0; !there && i < sizeof drawings / sizeof *drawings; i++)
        if (drawings[i].sign == sign) {
            c.w = c.h = 32;
            draw_twice(&c, &drawings[i]);
            there = 1;
        }
    for (size_t i = 0; !there && i < sizeof in_bubble / sizeof *in_bubble; i++)
        if (in_bubble[i].sign == sign)
            there = bubble(&c, &in_bubble[i]) ? 1 : -1;
    if (!there)
        there = from_game(&c, sign) ? 1 : -1;
    m->state = there;
    if (there < 0)
        return NULL;
    m->w = c.w;
    m->h = c.h;
    m->texture[0] = upload(&c, 0);
    m->texture[1] = upload(&c, 1);
    return m;
}

/* ---- for the controls ----------------------------------------------------------------------------------------------- */
int sign_for(const char *text, int placed)
{
    static const struct { const char *text; int sign; } bubbles[] = {
        { "Talk", SIGN_TALK }, { "Look", SIGN_LOOK }, { "Climb", SIGN_CLIMB }, { "Jump", SIGN_JUMP }, { "Read", SIGN_READ }, { "Open", SIGN_OPEN }
    }, signs[] = {
        { "Exits", SIGN_HAND }, { "One", SIGN_HAND }, { "Give orders", SIGN_HAND }, { "Map", SIGN_MAP }, { "Chart", SIGN_CHART },
        { "View", SIGN_EYE }, { "Watch", SIGN_EYE }, { "Get on", SIGN_CHOCOBO }, { "Take the reins", SIGN_CHOCOBO }, { "Let it run", SIGN_CHOCOBO },
        { "Get off", SIGN_BOOT }, { "Flee", SIGN_BOOT }, { "Sprint", SIGN_BOOT }, { "Push off", SIGN_BOOT }, { "Fly", SIGN_AIRSHIP },
        { "Go inside", SIGN_AIRSHIP }, { "Slide", SIGN_SWAP }, { "Change", SIGN_SWAP }, { "Switch", SIGN_SWAP }, { "Set marker", SIGN_FLAG },
        { "Forward", SIGN_UP }, { "Surface", SIGN_UP }, { "Rise", SIGN_UP }, { "Faster", SIGN_UP }, { "Jump", SIGN_UP }, { "Get up", SIGN_UP },
        { "Land", SIGN_DOWN }, { "Dive", SIGN_DOWN }, { "Slower", SIGN_DOWN }, { "Squat", SIGN_DOWN }, { "Back", SIGN_LEFT },
        { "Previous", SIGN_LEFT }, { "Leave", SIGN_LEFT }, { "Cancel", SIGN_LEFT }, { "Next", SIGN_RIGHT }, { "Go on", SIGN_RIGHT },
        { "Carry on", SIGN_RIGHT }, { "Continue", SIGN_RIGHT }, { "Skip", SIGN_SKIP }, { "OK", SIGN_TICK }, { "Done", SIGN_TICK }, { "Here", SIGN_FLAG }, { "Go", SIGN_GLOVE }, { "Start Game", SIGN_FINISH }, { "Form Party", SIGN_SWAP },
        { "Defend", SIGN_ARMLET }, { "All", SIGN_ALL }, { "Targets", SIGN_TARGET }, { "Help", SIGN_HELP }, { "Status", SIGN_POINTS },
        { "Hire", SIGN_BAG }, { "Start race", SIGN_FINISH }, { "End race", SIGN_FINISH }, { "Recover", SIGN_HEART }, { "Brake", SIGN_HALT },
        { "Halt", SIGN_HALT }, { "Stop", SIGN_HALT }, { "Hard turn", SIGN_TURN }, { "Torpedo", SIGN_TORPEDO }, { "Left", SIGN_SWORD_LEFT },
        { "Right", SIGN_SWORD }, { "Start battle", SIGN_SWORD }, { "Whistle", SIGN_NOTES }, { "Slap", SIGN_GLOVE }, { "Push", SIGN_GLOVE },
        { "Materia", SIGN_ORB }, { "Remove Materia", SIGN_ORB }, { "Equip", SIGN_SWORD }, { "Take off", SIGN_CROSS }, { "More", SIGN_RIGHT },
        { "Buy", SIGN_BAG }, { "Sell", SIGN_BAG }, { "Keyboard", SIGN_KEYS }, { "Options", SIGN_WHEEL }, { "Breathe", SIGN_WIND },
        { "Change Party", SIGN_SWAP }, { "Close", SIGN_CROSS }, { "End", SIGN_CROSS }, { "Give up", SIGN_CROSS }, { "Head", SIGN_HAND },
        { "Left arm", SIGN_GLOVE }, { "Right arm", SIGN_GLOVE }, { "Legs", SIGN_BOOT }, { "Warm up", SIGN_FLAME }, { "Hi attack", SIGN_SWORD },
        { "Mid attack", SIGN_SWORD }, { "Low attack", SIGN_SWORD }, { "Kupo nut", SIGN_NUT }, { "Left lever up", SIGN_UP },
        { "Right lever up", SIGN_UP }, { "Left lever down", SIGN_DOWN }, { "Right lever down", SIGN_DOWN }, { "Proceed", SIGN_RIGHT },
        { "Ready", SIGN_TICK }, { "Start", SIGN_TICK }, { "Release", SIGN_DOWN }, { "Signal", SIGN_HAND }, { "Spin", SIGN_TURN },
        { "Assist", SIGN_HELP }, { "Camera", SIGN_EYE }, { "Target", SIGN_TARGET }
    };
    for (size_t i = 0; placed && i < sizeof bubbles / sizeof *bubbles; i++)
        if (!strcmp(bubbles[i].text, text))
            return bubbles[i].sign;
    for (size_t i = 0; i < sizeof signs / sizeof *signs; i++)
        if (!strcmp(signs[i].text, text))
            return signs[i].sign;
    return SIGN_NONE;
}

int sign_is_bubble(int sign) { return sign >= SIGN_TALK && sign <= SIGN_OPEN; }
int sign_fills(int sign) { return sign >= SIGN_FACE || sign == SIGN_MAP || sign == SIGN_CHOCOBO; }

void sign_size(int sign, float *w, float *h)
{
    const made *m = picture(sign);
    *w = m ? (float)m->w : 0;
    *h = m ? (float)m->h : 0;
}

void sign_draw(int sign, float x, float y, float w, float h, int held)
{
    const made *m;
    if (sign >= SIGN_FACE) {
        art_face(x, y, w, h, sign - SIGN_FACE);
        return;
    }
    m = picture(sign);
    if (!m)
        return;
    if (sign_fills(sign)) {                      /* as much of it as the shape shows, from the top */
        float part = h / w * (float)m->w / (float)m->h;
        art_image(m->texture[0], x, y, w, h, part < 1 ? 1 : 1 / part, part < 1 ? part : 1, 0);
        return;
    }
    art_image(m->texture[held != 0], x, y, w, h, 1, 1, 0);
}

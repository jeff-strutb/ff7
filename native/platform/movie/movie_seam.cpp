/* movie_seam.cpp: the game's own movie functions (src/lib/movie/movie.cpp) over mov.h.
 *
 * The films are the PlayStation's. Both releases know a film by its number on a disc, and the numbers
 * are the same, so the name the game asks for is looked up in its own lists and the number in
 * films.txt: the discs' tables of films, which tools/psxmovies.py writes beside them.
 *
 * The game opens a film, starts it, and then once a step reads the picture's number and draws it.
 * The number is what field scripts and the field's camera wait on, so one picture is chosen for a
 * step, by whichever comes first, and stays until it has been drawn.
 *
 * A film that is not there is one that ended at once: it opens and starts, and the first draw says
 * it is over. Its picture number is then past any a script could wait for, until the next film. The
 * two companies' signs before the title are such: the PlayStation shows no film for them.
 *
 * The rest of the game reads three of the original's variables:
 *   movieOpened      a film is open
 *   isMovieRunning   it plays
 *   movieEnded       its end has been reached, told at a draw */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "ref.h"
#include "host.h"
#include "mov.h"
#include "ahead.h"
#include "os.h"
#include "rdr.h"
#include "../gfx/dev.h"
#include "../gfx/field_picture.h"
#include "../gfx/backdrop.h"
#include "grain.h"
#include "../os/quick_io.h"

enum { PAST_ALL = 0x7FFF, RING = 3, COMMON = 20, EXPLOSION = 19, ENDING = 29 };
enum { SONG = 16, MUSIC_VOLUME = 192, DISC_VOLUME_FADE = 201, FADE = 30, FULL = 0x7FFF };

/* a row of films.txt */
struct FilmRow {
    int disc, number;
    char file[32];
    int x, y, w, h, frames, kind;
};

static mov *film;
static FilmRow row;                      /* of the film that is open */
static int missing;                      /* the film that is open is not there */
static int chosen;                       /* this step's picture has been */
static int begun;
static int ended_at;                     /* the number that stays after a film, until the next is opened */
static int music_waits;                  /* the ending's music has not begun yet */
static int fades;                        /* the film's sound is on its way out */

/* A picture goes to the next texture of a few, so that one in a frame still being drawn, or kept
 * by the gfx part to blend two steps, stays what it was. */
static uint32_t ring[RING];
static int ring_w[RING], ring_h[RING], ring_at;
static float place_x, place_y, place_w, place_h;     /* in the game's 640 x 480 */
static int drawable;                     /* a picture of this film is in ring[ring_at] */

/* ---- finding a film ------------------------------------------------------------------- */
/* a file of the films' folder: where FF7_MOVIES says, beside the rest of the game's data, in the
 * program's own data, or where psxmovies.py puts them for a game started from the repository */
static int find_file(const char *name, char *path, size_t cap)
{
    const char *env = getenv("FF7_MOVIES"), *res = host_resource_dir();
    char want[128];
    for (int i = 0; i < 4; i++) {
        FILE *f;
        switch (i) {
        case 0:
            if (!env || (size_t)snprintf(path, cap, "%s/%s", env, name) >= cap)
                continue;
            break;
        case 1:
            snprintf(want, sizeof want, "data/psx/movies/%s", name);
            if (!ff7_path(want, 0, path, cap))
                continue;
            break;
        case 2:
            if (!res || !res[0] || (size_t)snprintf(path, cap, "%s/data/psx/movies/%s", res, name) >= cap)
                continue;
            break;
        default:
            if ((size_t)snprintf(path, cap, "build/native/data/psx/movies/%s", name) >= cap)
                continue;
        }
        f = fopen(path, "rb");
        if (f) {
            fclose(f);
            return 1;
        }
    }
    return 0;
}

#ifdef FF7_FILM_COMPUTE
extern "C" {
#include "sharp.h"

/* What ff7.cfg keeps of it:
 *   Cinematics         1 Restored, 0 Original: the player's choice, once there is one. Restored where there is none
 *   CinematicsNet      the best net that this machine keeps up with (film_gpu.h): 2 full, 1 light, 0 none
 *   CinematicsLooks    how many launches have measured it. A first one may come at a bad moment (another program busy, a
 *                      machine still hot), so anything below the best is looked at again at the next ones, and only ever
 *                      goes up there. After MEASURED it stands.
 *   CinematicsPace     how long the full net takes (sharp_pace) */
enum { NO_NET, LIGHT_NET, FULL_NET, MEASURED = 3 };

/* A choice of Original from before there were two */
static int players_choice(void)
{
    int old = ff7_setting("CinematicQuality", -1) == 0 && ff7_setting("CinematicQualityAuto", -1) == 0 ? 0 : -1;
    return ff7_setting("Cinematics", old);
}

void film_calibrate(void)
{
    const char *dir = getenv("FF7_FILM_AUTO"), *manual = getenv("FF7_FILM_GPU");
    if ((manual && *manual) || getenv("FF7_PLAIN_FILMS") || (dir && !*dir))
        return;
    int saved = ff7_setting("CinematicsNet", -1), looks = ff7_setting("CinematicsLooks", 0), original = players_choice() == 0;
    sharp_set_pace(ff7_setting("CinematicsPace", 0));
    if (saved < 0 || (saved < FULL_NET && looks < MEASURED)) {
        char path[4096], ending[4096];
        sharp_calibrate(find_file("OPENINGE.MOV", path, sizeof path) ? path : nullptr,
                        find_file("ENDING2E.MOV", ending, sizeof ending) ? ending : nullptr);
        if (sharp_quality() < saved)
            sharp_select(saved);
        if (sharp_quality() > saved)
            ff7_setting_put("CinematicsNet", sharp_quality());
        ff7_setting_put("CinematicsLooks", looks + 1);
        ff7_setting_put("CinematicsPace", sharp_pace());
    } else if (!original && !sharp_select(saved) && (saved < FULL_NET || !sharp_select(LIGHT_NET))) {
        sharp_select(NO_NET);                    /* it cannot run just now; what was measured stays */
    }
    if (original)
        sharp_select(NO_NET);
}

void film_restore(int on)
{
    int net = ff7_setting("CinematicsNet", FULL_NET);
    if (!on)
        sharp_select(NO_NET);
    else if (net != FULL_NET || !sharp_select(FULL_NET))
        if (!sharp_select(LIGHT_NET))            /* it was too slow for both: the player wants it all the same */
            return;
    ff7_setting_put("Cinematics", on);
}
}

/* The first launch cannot know how a machine does once it is hot. So where a film came late with the full net, the next
 * ones get the light one; and none at all after that one, but not where the player chose Restored. A film never changes
 * while it plays. */
static void learn_from(mov *m)
{
    static int strikes;
    int of, late = mov_late(m, &of), net = sharp_quality();
    if (net <= NO_NET || of < 30 || late < 8 || late * 20 < of || (net == LIGHT_NET && players_choice() > 0))
        return;
    strikes += late * 4 >= of ? 2 : 1;           /* a quarter of it late says it at once, less must happen twice */
    ff7_log("films: %d of %d pictures came late with net %d\n", late, of, net);
    if (strikes < 2)
        return;
    strikes = 0;
    if (sharp_select(--net) || sharp_select(net = NO_NET))
        ff7_setting_put("CinematicsNet", net);
    ff7_setting_put("CinematicsLooks", MEASURED);        /* what a whole film showed outweighs a measurement */
}
#endif

/* the name in the game's path, small letters, without its end */
static void film_name(const char *path, char *name, size_t cap)
{
    const char *from = path, *p;
    size_t n = 0;
    for (p = path; *p; p++)
        if (*p == '/' || *p == '\\' || *p == ':')
            from = p + 1;
    for (; *from && *from != '.' && n + 1 < cap; from++)
        name[n++] = (char)tolower((unsigned char)*from);
    name[n] = 0;
}

/* a film's number on a disc by the game's own lists, or -1 */
static int number_on(int disc, const char *name)
{
    static const int many[4] = { COMMON, 34, 41, 10 };
    const int *lists[4] = { commonMovieNames, disc1MovieNames, disc2MovieNames, disc3MovieNames };
    char own[64];
    for (int list = 0; list <= disc; list += disc)
        for (int i = 0; i < many[list]; i++) {
            film_name(AT(const char *, lists[list][i]), own, sizeof own);
            if (!strcmp(own, name))
                return list ? COMMON + i : i;
        }
    return -1;
}

/* the film of this number on this disc; 0 when the disc has none */
static int find_row(FILE *f, int disc, int number, FilmRow *r)
{
    char line[256];
    rewind(f);
    while (fgets(line, sizeof line, f))
        if (sscanf(line, "%d %d %31s %d %d %d %d %d %d", &r->disc, &r->number, r->file, &r->x, &r->y, &r->w,
                   &r->h, &r->frames, &r->kind) == 9
            && r->disc == disc && r->number == number)
            return strcmp(r->file, "-") != 0;
    return 0;
}

/* The disc the story needs comes first: a few names stand for two films. Where that disc leaves a film
 * out, as disc 2 does with five, another has it. */
static int find_film(const char *name, FilmRow *r)
{
    char path[1024];
    int first = requiredDisc >= 1 && requiredDisc <= 3 ? requiredDisc : 1, found = 0;
    FILE *f = find_file("films.txt", path, sizeof path) ? fopen(path, "r") : 0;
    if (!f)
        return 0;
    for (int i = 0; i < 3 && !found; i++) {
        int disc = i == 0 ? first : i <= first - 1 ? i : i + 1;
        /* the blue flames before the title are the film the PlayStation opens with */
        int number = !strcmp(name, "explode") ? (int)EXPLOSION : number_on(disc, name);
        found = number >= 0 && find_row(f, disc, number, r);
    }
    fclose(f);
    return found;
}

static int plain_films(void);
static void select_presentation(void);
static const uint8_t *grain_square(void);

/* ---- opening and closing ---------------------------------------------------------------- */
void CloseMovie(void)
{
    ahead_must_show();
    if (movieOpened) {
        movieOpened = 0;
        if (isMovieRunning) {
            isMovieRunning = 0;
            movieEnded = 0;
        }
#ifdef FF7_FILM_COMPUTE
        if (film)
            learn_from(film);
        backdrop_film(0);
#endif
        mov_close(film);
        film = 0;
        begun = 0;
        drawable = 0;
        music_waits = 0;
    }
}

/* Where the picture goes, by the size of the screen the player chose: the whole of it, or half as
 * large, in the middle or not. The PlayStation's screen has 240 lines, with 320 points in each or 640. */
static void place(int w, int h)
{
    int kind = ReadScreenSizeMode();
    float all = kind == 2 ? 1.0f : 0.5f, wide = w > 320 ? 1.0f : 2.0f;
    place_x = (kind == 1 ? 160.0f : 0.0f) + (float)row.x * wide * all;
    place_y = (kind == 1 ? 120.0f : 0.0f) + (float)row.y * 2.0f * all;
    place_w = (float)w * wide * all;
    place_h = (float)h * 2.0f * all;
}

/* Where it is drawn, unless the player chose the small screen or it is a part of a picture, as the sky before the
 * airship. It stays for the change to the field behind a film that has been closed. */
int film_place(gfx_view_t *at)
{
    if (place_w < 640 || place_h < 384 || ReadScreenSizeMode() != 2)
        return 0;
    at->x0 = place_x;
    at->y0 = place_y;
    at->x1 = place_x + place_w;
    at->y1 = place_y + place_h;
    return 1;
}

static const mov_setup *setup(void)
{
    static mov_setup how;
    memset(&how, 0, sizeof how);
    how.kind = row.kind;
    how.frames = row.frames;
    how.w = row.w;
    how.h = row.h;
    /* one picture in a step: 30 a second in a field, 15 in the opening */
    how.rate = row.number == EXPLOSION ? 15 : 30;
    how.left = row.w & 255;              /* for a film from the disc the same two are its volume */
    how.right = row.h & 255;
    return &how;
}

/* opens a film by its path. Whether it goes round and round is in the disc's table; the other two
 * were DirectDraw. */
int OpenMovie(int path, int, int *, int *)
{
    ahead_must_show();
    char name[64], file[1024];
    int w, h;
    CloseMovie();
    film_name(AT(const char *, path), name, sizeof name);
    isMovieRunning = 0;
    movieEnded = 0;
    chosen = begun = drawable = ended_at = music_waits = fades = 0;
    select_presentation();
    if (find_film(name, &row) && find_file(row.file, file, sizeof file)) {
        film = mov_open_at(file, setup(), 0);
        /* the disc's sound comes up; one film starts silent and one soft, and the field's script does the rest */
        RunSoundCommand(DISC_VOLUME_FADE, FADE,
                        row.disc != 1 ? FULL : row.number == 38 ? 0 : row.number == 49 ? 0x1800 : FULL, 0, 0, 0, 0, 0, 0);
    } else if (!strcmp(name, "eidoslogo") || !strcmp(name, "sqlogo")) {
        ff7_log("film %s: the PlayStation has none; passed over\n", name);
    } else {
        ff7_log("film %s: not there, so it is passed over (tools/psxmovies.py copies it from the discs)\n", name);
    }
    missing = !film;
    if (film) {
        mov_size(film, &w, &h);
        place(w, h);
        music_waits = row.disc == 3 && row.number == ENDING;
    }
    movieOpened = 1;
    return 1;
}

/* ---- playing ------------------------------------------------------------------------------ */
/* starts it, or goes on after a stop */
int StartMovie(void)
{
    ahead_must_show();
    if (!isMovieRunning && movieOpened) {
        if (film) {
#ifdef FF7_FILM_COMPUTE
            backdrop_film(sharp_quality() > 0);
#endif
            if (begun)
                mov_pause(film, 0);
            else
                mov_start(film);
        }
        begun = 1;
        if (missing)
            ended_at = PAST_ALL;
        isMovieRunning = 1;
    }
    return 1;
}

/* Stops a film that has come to its end. The game also calls this when another program comes to the
 * front: the original lost its screen then, and the film with it. A window keeps its picture, so the
 * film goes on. (A window that cannot be seen stops the game and its sound, and so the film.) */
int StopMovie(void)
{
    ahead_must_show();
    if (isMovieRunning && movieEnded) {
        if (film)
            mov_pause(film, 1);
        isMovieRunning = 0;
        movieEnded = 0;
    }
    return 1;
}

/* after the program was in the background: nothing was lost */
int RestoreMovieSurface(void)
{
    return 1;
}

static void choose(void)
{
    if (chosen)
        return;
    chosen = 1;
    mov_advance(film);
    if (!mov_from_disc(film))
        return;
    if (mov_done(film))
        ended_at = mov_frame(film);
    /* 15 pictures before the end the sound fades out; the console has read one more than it shows */
    if (!fades && mov_frame(film) + 1 >= row.frames - 15) {
        fades = 1;
        RunSoundCommand(DISC_VOLUME_FADE, FADE, 0, 0, 0, 0, 0, 0, 0);
    }
    /* The ending has no music in its sound from here on: the PlayStation's own script for it has the
     * sequencer play its song 97, which is 96 here. */
    if (music_waits && mov_frame(film) >= 615) {
        music_waits = 0;
        RunSoundCommand(MUSIC_VOLUME, 127, 0, 0, 0, 0, 0, 0, 0);
        RunSoundCommand(SONG, 96, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* The number of the picture shown, from 1. After a film it stays at the number behind its last until
 * the next is opened, as on the PlayStation. A film in memory has none for the field's scripts; the
 * title, which grows with the number, counts the flames' pictures from 0. */
int GetMovieFrameNumber(void)
{
    if (ended_at || !isMovieRunning || !film)
        return ended_at;
    choose();
    if (mov_from_disc(film))
        return mov_frame(film);
    return row.number == EXPLOSION ? mov_frame(film) - 1 : 0;
}

/* How strong the film's grain is, in parts of white, on the average, where it is strongest: the one number to turn.
 * It is three quarters of the FF6 port's, for here a grain is a whole square of the picture (render/film_shader.h) and
 * easily seen. FF7_FILM_GRAIN is another, 0 for none. */
static float grain_strength(void)
{
    static float strength = -1;
    if (strength < 0) {
        const char *env = getenv("FF7_FILM_GRAIN");
        strength = env ? fabsf((float)atof(env)) : 0.0045f;
    }
    return strength;
}

/* Latch presentation with the decoder so a pause-menu change cannot alter
 * the texture layout of a movie already playing. */
static int plain;
static float grain;                              /* its strength */
static int plain_films(void) { return plain; }

static void select_presentation(void)
{
    plain = getenv("FF7_PLAIN_FILMS") != nullptr;
#ifdef FF7_FILM_COMPUTE
    plain |= sharp_quality() == NO_NET;
#endif
    grain = grain_strength();
    if (!plain)
        grain_square();
}

/* the grain is made once, when the program opens its first film: the publishers' before the title */
static const uint8_t *grain_square(void)
{
    static uint8_t *square;
    if (!square) {
        square = (uint8_t *)malloc(GRAIN_TILE * GRAIN_TILE * 4);
        if (!square)
            ff7_die("out of memory for a film's picture");
        grain_make(square);
    }
    return square;
}

/* A picture has a square of grain below it in its texture, which stays there from picture to picture. */
static uint32_t new_texture(uint32_t id, const uint8_t *rgba, int w, int h)
{
    int wide = w > GRAIN_TILE ? w : GRAIN_TILE;
    size_t line = (size_t)wide * 4;
    const uint8_t *square;
    uint8_t *sheet;
    if (plain_films())
        return rdr_texture(id, rgba, w, h);
    sheet = (uint8_t *)calloc(line, (size_t)h + GRAIN_TILE);
    if (!sheet)
        ff7_die("out of memory for a film's picture");
    for (int y = 0; y < h; y++)
        memcpy(sheet + line * y, rgba + (size_t)w * 4 * y, (size_t)w * 4);
    square = grain_square();
    for (int y = 0; y < GRAIN_TILE; y++)
        memcpy(sheet + line * (h + y), square + y * GRAIN_TILE * 4, GRAIN_TILE * 4);
    id = rdr_texture(id, sheet, wide, h + GRAIN_TILE);
    free(sheet);
    return id;
}

/* A field's backdrop is shown in squares, each a point of the disc's or, drawn anew, half as large, and it often is the
 * very place the film before it ends on. So a film in a field settles into such squares over its last second, the size of
 * the backdrop's and in the same places, and the cut to the field shows no change of kind. 0: as it was drawn, 1: squares only. */
enum { SETTLES = 15 };                           /* pictures */
static float settled;

static const uint8_t *settle(const uint8_t *rgba, int w, int h)
{
    static uint8_t *own;
    static size_t room;
    int fw, fh;
    mov_size(film, &fw, &fh);
    const int side = w / fw / (backdrops() > 0 ? 2 : 1), left = row.frames - mov_frame(film);
    const size_t size = (size_t)w * (size_t)h * 4;
    settled = 0;
    if (!field_picture_on || !mov_from_disc(film) || fw > 320 || side < 2 || left >= SETTLES)
        return rgba;
    const float t = left > 0 ? 1 - (float)left / SETTLES : 1;
    settled = t * t * (3 - 2 * t);
    if (size > room) {
        free(own);
        own = (uint8_t *)malloc(size);
        room = own ? size : 0;
    }
    if (!own) {
        settled = 0;
        return rgba;
    }
    const int part = (int)(settled * 256 + 0.5f), all = side * side;
    for (int y = 0; y + side <= h; y += side)
        for (int x = 0; x + side <= w; x += side) {
            const size_t at = ((size_t)y * (size_t)w + (size_t)x) * 4, line = (size_t)w * 4;
            for (int c = 0; c < 4; c++) {
                int sum = all / 2;
                for (int k = 0; k < all; k++)
                    sum += rgba[at + (size_t)(k / side) * line + (size_t)(k % side) * 4 + (size_t)c];
                const int mean = sum / all;
                for (int k = 0; k < all; k++) {
                    const size_t i = at + (size_t)(k / side) * line + (size_t)(k % side) * 4 + (size_t)c;
                    own[i] = (uint8_t)(rgba[i] + (mean - rgba[i]) * part / 256);
                }
            }
        }
    return own;
}

static void to_texture(const uint8_t *rgba)
{
    int w, h;
    mov_picture_size(film, &w, &h);
    rgba = settle(rgba, w, h);
    ring_at = (ring_at + 1) % RING;
    if (ring[ring_at] && w == ring_w[ring_at] && h == ring_h[ring_at]) {
        rdr_texture_part(ring[ring_at], rgba, 0, 0, w, h, w * 4);
    } else {
        ring[ring_at] = new_texture(ring[ring_at], rgba, w, h);
        ring_w[ring_at] = w;
        ring_h[ring_at] = h;
    }
    drawable = ring[ring_at] != 0;
}

/* draws the picture; its argument was the surface */
int DrawMovieFrame(int *)
{
    const uint8_t *rgba;
    GraphicsState *g;
    gfx_view_t to = { place_x, place_y, place_x + place_w, place_y + place_h }, at;
    const int space = gfx_space;
    movieEnded = 0;
    if (!isMovieRunning || !movieOpened)
        return 0;
    if (!film) {
        movieEnded = 1;
        return 1;
    }
    choose();
    chosen = 0;
    rgba = mov_picture(film);
    if (rgba)
        to_texture(rgba);
    /* the original's states: 21 clamps the texture, 2 is its filter. What is drawn next counts on
     * how they are left. */
    g = GetGraphicsState();
    SetRenderFeature(21, 0, g);
    SetRenderFeature(2, 0, g);
    if (!field_picture_on && film_place(&at)) {      /* in a field all of its picture is shown larger (field_picture.cpp) */
        /* The two films of the ending have a picture of 152 rows and black below it, where the first has its
         * subtitles, down to row 177: 180 rows are as wide as 16:9. The picture is in the middle if they leave room. */
        const int ending = place_h == 384;
        const float all = at.y1 - at.y0, seen = !ending ? all : row.number == ENDING ? 360.0f : 304.0f;
        at.y1 = at.y0 + seen;
        const float zoom = film_zoom(&at), wide = (at.x1 - at.x0) * zoom / 2;
        to.x0 = 320 - wide;
        to.x1 = 320 + wide;
        to.y0 = fminf(240 - (ending ? 152 : seen / 2) * zoom, gfx_view.y1 - seen * zoom);
        to.y1 = to.y0 + all * zoom;
        gfx_space = GFX_SPACE_OPEN;              /* it may be wider than the original's screen */
    }
    if (drawable && !plain_films()) {
        float at[4];
        grain_places(mov_seconds(film), at);
        gfx_film(ring[ring_at], ring_w[ring_at], ring_h[ring_at], to.x0, to.y0, to.x1, to.y1,
                 grain * (1 - settled), at);
    } else if (drawable)
        gfx_picture(ring[ring_at], to.x0, to.y0, to.x1, to.y1, 1.0f, 1.0f);
    gfx_space = space;
    SetRenderFeature(21, 1, g);
    if (mov_done(film))
        movieEnded = 1;
    return 1;
}

/* ---- what the game asks -------------------------------------------------------------------- */
int IsMovieStopped(void)
{
    return !isMovieRunning;
}

int IsMovieFinished(void)
{
    return movieEnded;
}

int IsMovieOpen(void)
{
    return movieOpened;
}

int film_waits(void)
{
    return fieldState->request == 3 || fieldState->request == 4 || (film && !isMovieRunning);
}

/* A field's script has a film read, and goes on when its first picture is there */
int IsFilmReady(void)
{
    return !film || mov_ready(film);
}

/* and plays it: 0 while the picture still changes from the field to the film */
int IsFilmToBegin(void)
{
    return isMovieRunning || !film || !mov_from_disc(film) || fieldShownUnderMovie == 1 || moviesLocked == 1 || FilmMayBegin();
}

int film_from_disc(void)
{
    return film && isMovieRunning && mov_from_disc(film);
}

/* The field camera's record for the picture shown: 40 bytes, or all 0 without a film. Every picture on
 * the PlayStation's discs brings its own, the same that the PC keeps in moviecam.lgp. */
FieldSection *GetMovieCameraFrame(void)
{
    const uint8_t *camera = 0;
    if (movieCameraOff != 1 && !IsMovieStopped() && film) {
        choose();
        camera = mov_camera(film);
    }
    if (camera)
        memcpy(&movieCameraFrame[0], camera, 40);
    else if (movieCameraOff == 1 || IsMovieStopped() || !film)
        memset(&movieCameraFrame[0], 0, 40);
    return (FieldSection *)&movieCameraFrame[0];
}

/* ---- the field's music ----------------------------------------------------------------------- */
/* One of the field's pieces of music, by a sound command (src/field/opcode.cpp). The PC started none in
 * field 116, the opening, for its film had the music in its sound. The PlayStation's has not: the
 * field's script starts it behind picture 664, and so it does here. */
int RunFieldMusicCommand(void)
{
    ahead_bar();
    if (!musicLocked) {
        const u8 *script = (const u8 *)(FieldSection *)fieldScript;
        const FieldMusicBlock *block;
        s16 song;
        block = (const FieldMusicBlock *)(script + GetScriptBlockOffset(script[scriptPlace[currentEntity] + 1]));
        song = block->songNumber - 1;
        soundCommand->firstParam = song;
        fieldState->fieldMusic = song;
        currentFieldMusic = song;
        if (fieldNumber != 778 || song != 10)
            RunSoundCommand(soundCommand->command, soundCommand->firstParam, soundCommand->secondParam,
                            soundCommand->thirdParam, 0, 0, 0, 0, 0);
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* ---- the pause menu and the quick save --------------------------------------------------------- */
extern "C" void film_hold(int on)
{
    ahead_must_show();
    if (film && !on)
        mov_go_on(film);
}

/* A film is opened again and read up to the picture it had come to; that takes a moment, for its sound
 * is worked out from its beginning. */
extern "C" void film_quick(quick_io *q)
{
    char file[1024];
    int there = quick_int(q, film != 0), done = 0, w, h;
    int64_t at = film ? mov_at(film) : 0;
    if (!q->saving) {
        mov_close(film);
        film = 0;
        drawable = 0;
    }
    quick_bytes(q, &row, sizeof row);
    missing = quick_int(q, missing);
    chosen = quick_int(q, chosen);
    begun = quick_int(q, begun);
    ended_at = quick_int(q, ended_at);
    music_waits = quick_int(q, music_waits);
    fades = quick_int(q, fades);
    if (!there)
        return;
    done = quick_int(q, film ? mov_done(film) : 0);
    quick_bytes(q, &at, sizeof at);
    if (q->saving || q->bad)
        return;
    select_presentation();
    if (find_file(row.file, file, sizeof file))
        film = mov_open_at(file, setup(), at);
    if (!film) {
        ff7_log("film %s: it was playing in the quick save and is not there now\n", row.file);
        missing = 1;
        ended_at = PAST_ALL;
        return;
    }
    mov_size(film, &w, &h);
    place(w, h);
    if (done)
        mov_finish(film);
    if (begun) {
        mov_start(film);
        if (!isMovieRunning)
            mov_pause(film, 1);
    }
}

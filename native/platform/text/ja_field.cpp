/* ja_field.cpp: the Japanese text of the fields, the world map and the lessons in the menu.
 *
 * The scripts are the PC's in both languages. Where one shows a text or places a window, the Japanese script's own is
 * looked up by the place of the instruction (ja/field.bin, made by native/tools/japanese_fields.py). The windows are
 * placed for both languages all the time, so that a turn finds them right whatever the script has done before. */
#include <stdio.h>
#include <string.h>

#include "game.h"
#include "ja_field.h"
#include "language.h"

extern int touch_text(int window, int text, int field);    /* platform/touch/field.cpp */

enum { MESSAGE = 0x40, MAP_NAME = 0x43, CHOICE = 0x48, PLACED = 0x50, EXTRA = 0x36, CHARACTER = 0x0F };
enum { SPACE = 0x3F, NOBODY = 0xD2, END = 0xFF, PLACE_LETTERS = 23, REGIONS = 20 };

/* ---- the files ------------------------------------------------------------------------------------------------- */
static uint32_t u16_at(const u8 *p) { return p[0] | p[1] << 8; }
static uint32_t u32_at(const u8 *p) { return u16_at(p) | u16_at(p + 2) << 16; }

struct FieldFile {
    const u8 *data;
    uint32_t fields, rows, names, lessons;
    const u8 *first, *row, *name, *character, *lesson;
};
static const FieldFile *field_file(void)
{
    static FieldFile f;
    static int asked;
    if (!asked) {
        uint32_t size = 0;
        const u8 *d = language_file("field.bin", &size);
        asked = 1;
        if (d && size > 20 && !memcmp(d, "JAF1", 4)) {
            f.fields = u32_at(d + 4);
            f.rows = u32_at(d + 8);
            f.names = u32_at(d + 12);
            f.lessons = u32_at(d + 16);
            f.first = d + 20;
            f.row = f.first + 4 * (f.fields + 1);
            f.name = f.row + 12 * f.rows;
            f.character = f.name + 8 * f.names;
            f.lesson = f.character + 4 * 9;
            f.data = d;
        }
    }
    return f.data ? &f : 0;
}

/* the row of the instruction at a place of a field's script */
static const u8 *row_at(int field, int at)
{
    const FieldFile *f = field_file();
    uint32_t low, high;
    if (!f || field < 0 || (uint32_t)field >= f->fields)
        return 0;
    low = u32_at(f->first + 4 * field);
    high = u32_at(f->first + 4 * field + 4);
    while (low < high) {
        uint32_t half = (low + high) / 2;
        const u8 *r = f->row + 12 * half;
        if ((int)u16_at(r) == at)
            return r;
        if ((int)u16_at(r) < at)
            low = half + 1;
        else
            high = half;
    }
    return 0;
}

extern "C" const uint8_t *ja_field_text(int field, int at)
{
    const u8 *r = row_at(field, at);
    return r && (r[2] == MESSAGE || r[2] == CHOICE || r[2] == MAP_NAME || r[2] == CHARACTER) ? field_file()->data + u32_at(r + 4) : 0;
}

extern "C" int ja_field_lines(int field, int at, int *first, int *last)
{
    const u8 *r = row_at(field, at);
    if (!r || r[2] != CHOICE)
        return 0;
    *first = r[8];
    *last = r[9];
    return 1;
}

extern "C" int ja_field_window(int field, int at, int16_t window[4])
{
    const u8 *r = row_at(field, at);
    if (!r || r[2] != PLACED)
        return 0;
    for (int i = 0; i < 4; i++)
        window[i] = (int16_t)u16_at(r + 4 + 2 * i);
    return 1;
}

static const u8 *world_row(int number)
{
    uint32_t size = 0;
    const u8 *d = language_file("world.bin", &size);
    return d && size > 8 && !memcmp(d, "JAW1", 4) && number >= 0 && (uint32_t)number < u32_at(d + 4) ? d + 8 + 16 * number : 0;
}

extern "C" const uint8_t *ja_world_message(int number, int16_t window[4])
{
    const u8 *r = world_row(number);
    if (!r)
        return 0;
    for (int i = 0; window && i < 4; i++)
        window[i] = (int16_t)u16_at(r + 8 + 2 * i);
    return language_file("world.bin", 0) + u32_at(r);
}

/* ---- letters --------------------------------------------------------------------------------------------------- */
/* how many bytes a code of a text takes; they are the same in both languages */
static int length_of(const u8 *t)
{
    return *t == 0xFE ? t[1] == 0xDD ? 4 : t[1] == 0xE2 ? 6 : 2 : *t >= 0xFA && *t <= 0xFD ? 2 : 1;
}

/* a letter of the English font in the Japanese one, or 0 */
static int letter_of(int c)
{
    static const u8 signs[][2] = {
        { 0x00, SPACE }, { 0x01, 0xAE }, { 0x05, 0xD3 }, { 0x06, 0xD6 }, { 0x08, 0xDF }, { 0x09, 0xE0 }, { 0x0A, 0xCF },
        { 0x0B, 0xB3 }, { 0x0C, 0x3D }, { 0x0D, 0xE1 }, { 0x0E, 0xB2 }, { 0x0F, 0xD4 }, { 0x1A, 0xD5 }, { 0x1D, 0xE2 },
        { 0x1F, 0xAF }, { SPACE, SPACE }, { 0xA9, NOBODY }, { 0xB2, 0xDD }, { 0xB3, 0xDE },
    };
    if (c >= 0x10 && c <= 0x19)
        return 0x33 + c - 0x10;
    if (c >= 0x21 && c <= 0x3A)
        return 0xB4 + c - 0x21;
    if (c >= 0x41 && c <= 0x5A)
        return 0xB4 + c - 0x41;
    for (auto &s : signs)
        if (s[0] == c)
            return s[1];
    return 0;
}

extern "C" int ja_letters(const uint8_t *from, uint8_t *to, int size)
{
    int n = 0;
    for (; *from != END && n + 6 < size; from += length_of(from)) {
        int c = *from, k = letter_of(c);
        if (k)
            to[n++] = (u8)k;
        else if (c == 0xE0 || c == 0xE1) {       /* ten and four narrow spaces */
            to[n++] = SPACE;
            if (c == 0xE0)
                to[n++] = SPACE;
        } else if (c >= 0xE2 && c <= 0xE4) {     /* a comma and a space, a stop and a quote, three stops and a quote */
            to[n++] = c == 0xE2 ? 0x3D : c == 0xE3 ? 0x3E : NOBODY;
            if (c != 0xE2)
                to[n++] = 0xDE;
        } else if (c >= 0xE7 && c <= 0xF9)       /* a new line or page, a name, a button */
            to[n++] = (u8)c;
        else if (c == 0xFE)
            for (int i = 0; i < length_of(from); i++)
                to[n++] = from[i];
    }
    to[n] = END;
    return n;
}

int ja_code(int letter)
{
    return language_japanese && letter >= 0xE0 && letter <= 0xE4 ? 1 : letter;
}

int ja_blank(int *letter)
{
    if (!language_japanese)
        return 9;
    *letter = NOBODY;
    return 6;
}

/* Numbers and what scripts have written into the saved variables is in English letters. The words among it are those
 * for the sex of a chocobo; else it is its class or a name. */
void ja_insert(uint8_t *text)
{
    static const u8 female[] = { 0x26, 0x25, 0x2D, 0x21, 0x2C, 0x25 };
    u8 old[17];
    int i, n;
    if (!language_japanese)
        return;
    for (n = 0; n < 16 && text[n] != END; n++) {
        old[n] = text[n];
        if (!letter_of(text[n]) || text[n] >= 0xA9)
            return;                              /* it is Japanese */
    }
    old[n] = END;
    if (n >= 4 && (!memcmp(old, female, 6) || !memcmp(old, female + 2, 4))) {
        text[0] = n == 6 && old[0] == female[0] ? 0x82 : 0x70;    /* mesu, osu */
        text[1] = 0x58;
        text[2] = END;
        return;
    }
    for (i = 0; i < n; i++)
        text[i] = (u8)letter_of(old[i]);
}

/* A text with the names of the characters written out, as SetMapName does it */
static void write_out(const u8 *from, u8 *to, int most)
{
    int n = 0;
    while (*from != END && n < most) {
        int k = length_of(from);
        if (*from >= 0xEA && *from <= 0xF2) {
            const u8 *name = GetCharacterName(*from - 0xEA);
            for (int i = 0; i < 9 && name[i] != END && n < most; i++)
                to[n++] = name[i];
        } else if (n + k > most)
            break;
        else
            for (int i = 0; i < k; i++)
                to[n++] = from[i];
        from += k;
    }
    to[n] = END;
}

/* ---- windows --------------------------------------------------------------------------------------------------- */
struct WindowPlace { s16 x, y, width, height; u8 extraX, extraY; };
static KEPT WindowPlace s_place[2][4];           /* where the script has put each window, in English and in Japanese */
enum { NONE, FIELD, WORLD };
struct OpenMessage {
    int english;                                 /* its text in the field's file */
    int at, number;                              /* of the field: the instruction that shows it; its number */
    s16 side, field;
};
static KEPT OpenMessage s_open[4];
static KEPT u8 s_text[4][4096];                  /* a message in Japanese: what the game points at must lie in the program */

/* PlaceFieldWindow, SetWorldWindowFrame */
static void put(WindowPlace *p, int x, int y, int width, int height)
{
    x = x < 8 ? 8 : x;
    if (x + width > 312)
        x = 312 - width;
    y = y < 8 ? 8 : y;
    if (y + height > 224)
        y = 224 - height;
    p->x = (s16)x;
    p->y = (s16)y;
    p->width = (s16)width;
    p->height = (s16)height;
}

static void show_place(int window)
{
    const WindowPlace *p = &s_place[language_japanese][window];
    MessageWindow *w = &fieldWindows[window];
    w->x = p->x;
    w->y = p->y;
    w->width = p->width;
    w->height = p->height;
    w->extraX = p->extraX;
    w->extraY = p->extraY;
}

static void as_it_is(WindowPlace *p, int window)
{
    const MessageWindow *w = &fieldWindows[window];
    p->x = w->x;
    p->y = w->y;
    p->width = w->width;
    p->height = w->height;
    p->extraX = (u8)w->extraX;
    p->extraY = (u8)w->extraY;
}

/* The game has done it to the window already, as English has it. */
void ja_window(int window, int what, int a, int b, int c, int d)
{
    int at = scriptPlace[currentEntity];
    int16_t r[4];
    if (window < 0 || window > 3)
        return;
    WindowPlace *en = &s_place[0][window], *ja = &s_place[1][window];
    const u8 *row;
    switch (what) {
    case JA_RESET:
        as_it_is(en, window);
        *ja = *en;
        s_open[window].side = NONE;
        return;
    case JA_PLACED:
        put(en, a, b, c, d);
        if (ja_field_window(currentFieldId, at, r))
            put(ja, r[0], r[1], r[2], r[3]);
        else
            put(ja, a, b, c, d);
        break;
    case JA_MOVED:
        en->x += a;
        en->y += b;
        ja->x += a;
        ja->y += b;
        break;
    case JA_ROWS:
        en->height = ja->height = (s16)a;
        break;
    case JA_EXTRA:
        en->extraX = ja->extraX = (u8)a;
        en->extraY = ja->extraY = (u8)b;
        row = row_at(currentFieldId, at);
        if (row && row[2] == EXTRA) {
            ja->extraX = row[4];
            ja->extraY = row[6];
        }
        break;
    }
    if (language_japanese)
        show_place(window);
}

/* ---- messages -------------------------------------------------------------------------------------------------- */
/* the text an open message is written from, in the language of now */
static int text_of(int window)
{
    const OpenMessage *o = &s_open[window];
    const u8 *t;
    u8 *to = s_text[window];
    int n = 0;
    if (!language_japanese) {
        t = language_english ? language_script(o->side == WORLD ? -1 : o->field, o->number) : 0;
        return touch_text(window, t ? REF(t) : o->english, o->side == WORLD ? 1 : o->field);
    }
    t = o->side == WORLD ? ja_world_message(o->number, 0) : ja_field_text(o->field, o->at);
    if (!t) {                                    /* not on the disc: the English one in letters of that font */
        ja_letters(AT(u8 *, o->english), to, sizeof s_text[0]);
        return REF(to);
    }
    while (t[n] != END && n + 8 < (int)sizeof s_text[0])
        for (int k = length_of(t + n); k; k--, n++)
            to[n] = t[n];
    to[n] = END;
    return touch_text(window, REF(to), o->side == WORLD ? 1 : o->field);
}

int ja_open(int window, int text, int number)
{
    OpenMessage *o = &s_open[window & 3];
    o->english = text;
    o->side = FIELD;
    o->field = currentFieldId;
    o->at = scriptPlace[currentEntity];
    o->number = number;
    return text_of(window & 3);
}

int ja_choice(int *first, int *last)
{
    int own = *first;
    if (!language_japanese || !ja_field_lines(currentFieldId, scriptPlace[currentEntity], first, last))
        return 0;
    return *first - own;
}

void ja_character_name(int character)
{
    const u8 *t = language_japanese ? ja_field_text(currentFieldId, scriptPlace[currentEntity]) : 0;
    u8 *name;
    int n;
    if (!t)
        return;
    name = GetCharacterName((s16)character);
    for (n = 0; n < 9 && t[n] != END; n++)
        name[n] = t[n];
    if (n < 9)
        name[n] = END;
}

/* ---- the world map --------------------------------------------------------------------------------------------- */
/* The scripts there place the window just before its message, so the Japanese one goes by the message; one without a
 * window of its own stays where the last was. */
void ja_world_placed(int window)
{
    as_it_is(&s_place[0][window & 3], window & 3);
    if (fieldWindows[window & 3].state && language_japanese)
        show_place(window & 3);
}

void ja_world_window(int window, int number)
{
    int16_t r[4];
    window &= 3;
    if (ja_world_message(number, r) && r[2] > 0)
        put(&s_place[1][window], r[0], r[1], r[2], r[3]);
    if (language_japanese)
        show_place(window);
}

int ja_world_open(int window, int text, int number)
{
    OpenMessage *o = &s_open[window & 3];
    o->english = text;
    o->side = WORLD;
    o->field = 0;
    o->at = o->number = number;
    return text_of(window & 3);
}

const uint8_t *ja_region(int number, const uint8_t *english)
{
    const u8 *t = language_japanese ? ja_world_message(number, 0) : 0;
    return t ? t : english;
}

/* ---- names of places ------------------------------------------------------------------------------------------- */
static KEPT int s_named_field = -1, s_named_at;  /* the instruction that named the place last */

struct Found { const u8 *name; int code, length; };   /* the character's name in a place's */

/* 1 when the name is the pattern with some name of a character put in. A name of 23 letters may have been cut. */
static int fits(const u8 *pattern, const u8 *name, int at, Found *f)
{
    for (;;) {
        if (name[at] == END)
            return *pattern == END || at == PLACE_LETTERS;
        if (*pattern == END)
            return 0;
        if (*pattern >= 0xEA && *pattern <= 0xF2) {
            for (int n = 1; n <= 9 && name[at + n - 1] != END; n++) {
                Found inner = { name + at, *pattern - 0xEA, n };
                if (fits(pattern + 1, name, at + n, &inner)) {
                    *f = inner;
                    f->name = name + at;
                    f->code = *pattern - 0xEA;
                    f->length = n;
                    return 1;
                }
            }
            return 0;
        }
        if (*pattern++ != name[at++])
            return 0;
    }
}

/* the names the characters come with */
static const u8 *own_name(int code, int japanese)
{
    const FieldFile *f = field_file();
    return japanese ? f->data + u32_at(f->character + 4 * code) : (const u8 *)defaultNames + 12 * code;
}

static int same(const u8 *name, const u8 *found, int length)
{
    return !memcmp(name, found, (size_t)length) && (length == 9 || name[length] == END);
}

/* the place's name in the other language, with the character's put in */
static void carry_over(const u8 *pattern, const Found *f, int to_japanese, u8 *to, int most)
{
    int n = 0;
    while (*pattern != END && n < most) {
        int k = length_of(pattern);
        if (*pattern >= 0xEA && *pattern <= 0xF2) {
            u8 old[10], now[24];
            const u8 *name = now;
            if (!f->name || f->code != *pattern - 0xEA || same(own_name(f->code, !to_japanese), f->name, f->length))
                name = own_name(*pattern - 0xEA, to_japanese);
            else if (to_japanese) {
                memcpy(old, f->name, (size_t)f->length);
                old[f->length] = END;
                ja_letters(old, now, sizeof now);
            } else {                             /* a name of his own: only capitals and digits can be said in English */
                int i;
                for (i = 0; i < f->length; i++) {
                    int c = f->name[i];
                    now[i] = (u8)(c >= 0xB4 && c <= 0xCD ? c - 0xB4 + 0x21 : c >= 0x33 && c <= 0x3C ? c - 0x33 + 0x10 : END);
                    if (now[i] == END)
                        break;
                }
                now[i] = END;
                if (i < f->length)
                    name = own_name(f->code, 0);
            }
            for (int i = 0; i < 9 && name[i] != END && n < most; i++)
                to[n++] = name[i];
        } else if (n + k > most)
            break;
        else
            for (int i = 0; i < k; i++)
                to[n++] = pattern[i];
        pattern += k;
    }
    to[n] = END;
}

extern "C" int ja_map_name(const uint8_t *from, int to_japanese, uint8_t *to, int size)
{
    const FieldFile *f = field_file();
    const u8 *best = 0, *pair[2];
    Found found = { 0, 0, 0 };
    int most = (size - 1 < PLACE_LETTERS ? size - 1 : PLACE_LETTERS), length = 0;
    u8 name[PLACE_LETTERS + 1];
    if (!f || most < 1)
        return 0;
    while (length < PLACE_LETTERS && from[length] != END) {
        name[length] = from[length];
        length++;
    }
    name[length] = END;
    if (!length)
        return 0;
    /* first the names as they are, or with a character's as he is called now or was at first; then with any name */
    for (int round = 0; round < 2 && !best; round++) {
        for (uint32_t i = 0; i < f->names + REGIONS && !best; i++) {
            Found g = { 0, 0, 0 };
            if (i < f->names) {
                pair[0] = f->data + u32_at(f->name + 8 * i);
                pair[1] = f->data + u32_at(f->name + 8 * i + 4);
            } else {
                const u8 *r = world_row((int)(i - f->names));
                if (!r)
                    break;
                pair[0] = language_file("world.bin", 0) + u32_at(r + 4);
                pair[1] = language_file("world.bin", 0) + u32_at(r);
            }
            if (!fits(pair[!to_japanese], name, 0, &g))
                continue;
            if (!round && g.name && !same(own_name(g.code, !to_japanese), g.name, g.length) &&
                !same(GetCharacterName((s16)g.code), g.name, g.length))
                continue;
            best = pair[!!to_japanese];
            found = g;
        }
    }
    if (!best)
        return 0;
    carry_over(best, &found, to_japanese, to, most);
    return 1;
}

/* SetMapName has done it for the English one */
void ja_place_name(void)
{
    s_named_field = currentFieldId;
    s_named_at = scriptPlace[currentEntity];
    if (language_japanese) {
        const u8 *t = ja_field_text(s_named_field, s_named_at);
        u8 name[24], to[24];
        if (t)
            write_out(t, &mapName[0], PLACE_LETTERS);
        else {
            memcpy(name, &mapName[0], sizeof name);
            name[23] = END;
            if (!ja_map_name(name, 1, to, sizeof to))
                ja_letters(name, to, sizeof to);
            memcpy(&mapName[0], to, sizeof to);
        }
    }
}

static void turn_place_name(void)
{
    const u8 *r = row_at(s_named_field, s_named_at);
    Found g = { 0, 0, 0 };
    u8 name[24], to[24];
    memcpy(name, &mapName[0], sizeof name);
    name[23] = END;
    if (name[0] == END)
        return;
    /* the script's own pair, as several places have the same name in one language; if the name is still from there */
    if (r && r[2] == MAP_NAME && fits(field_file()->data + u32_at(r + (language_japanese ? 8 : 4)), name, 0, &g))
        write_out(field_file()->data + u32_at(r + (language_japanese ? 4 : 8)), &mapName[0], PLACE_LETTERS);
    else {
        memset(to, END, sizeof to);
        if (ja_map_name(name, language_japanese, to, sizeof to))
            memcpy(&mapName[0], to, sizeof to);
    }
}

/* ---- the lessons in the menu (src/menu/menu_05.cpp) ------------------------------------------------------------ */
static KEPT int s_lesson;                        /* 1 more than the lesson's number in its field; 0: none runs */
static KEPT int s_lesson_field;
static KEPT u8 s_lesson_script[2048];            /* it in Japanese */

static int find_lesson(void)
{
    const FieldFile *f = field_file();
    for (uint32_t i = 0; f && i < f->lessons; i++) {
        const u8 *r = f->lesson + 12 * i;
        uint32_t length = u32_at(r + 8);
        if ((int)u16_at(r) == s_lesson_field && (int)u16_at(r + 2) == s_lesson - 1 && length <= sizeof s_lesson_script) {
            memcpy(s_lesson_script, f->data + u32_at(r + 4), length);
            return 1;
        }
    }
    return 0;
}

GameText *ja_lesson(GameText *script)
{
    s_lesson = 0;
    if (!script || !fieldTutorialFile)
        return script;
    for (int i = 0; i < 9; i++)
        if (GetTutorialText((s16 *)&*fieldTutorialFile, i) == script) {
            s_lesson = i + 1;
            break;
        }
    s_lesson_field = currentFieldId;
    return s_lesson && find_lesson() && language_japanese ? (GameText *)s_lesson_script : script;
}

/* one order of a lesson's script: its length; 0 at the end */
static int order_length(const u8 *p)
{
    if (*p == 17)
        return 0;
    if (*p == 16) {
        const u8 *t = p + 1;
        while (*t != END)
            t += length_of(t);
        return (int)(t - p) + 1;
    }
    return *p == 0 ? 3 : *p == 18 ? 5 : 1;
}

static int is_button(int order) { return order != 0 && order != 16 && order != 18 && order != END; }

/* Both scripts press the same buttons, with other texts between them. It goes on behind the same button, after as many
 * texts; one that is open is shown again. */
static void turn_lesson(void)
{
    const u8 *english, *p, *stop, *next, *last;
    int buttons = 0, texts = 0, n;
    if (!menuTutorialRuns || !s_lesson || !fieldTutorialFile || !find_lesson())
        return;
    english = (const u8 *)&*GetTutorialText((s16 *)&*fieldTutorialFile, s_lesson - 1);
    p = language_japanese ? english : s_lesson_script;
    stop = (const u8 *)&*tutorialPosition;
    for (; p < stop && (n = order_length(p)) != 0; p += n) {
        if (is_button(*p)) {
            buttons++;
            texts = 0;
        }
        texts += *p == 16;
    }
    if (p != stop)
        return;                                  /* it is not that script */
    next = language_japanese ? s_lesson_script : english;
    for (p = next; buttons && (n = order_length(p)) != 0; p += n) {
        if (*p == 18) {
            tutorialTextX = (s16)u16_at(p + 1);
            tutorialTextY = (s16)u16_at(p + 3);
        }
        buttons -= is_button(*p);
    }
    for (last = p, next = 0; texts && (n = order_length(p)) != 0 && !is_button(*p); p += n) {
        if (*p == 18) {
            tutorialTextX = (s16)u16_at(p + 1);
            tutorialTextY = (s16)u16_at(p + 3);
        }
        if (*p == 16) {
            next = p;
            last = p + n;
            texts--;
        }
    }
    if (!tutorialTextOpen)
        tutorialPosition = (GameText *)last;
    else {
        SetMenuMessagePlace(0, 0, 0);
        tutorialTextOpen = 0;
        tutorialWait = 0;
        tutorialPosition = (GameText *)(next ? next : last);
    }
}

/* ---- the turn -------------------------------------------------------------------------------------------------- */
/* An open message begins again in a window that is open already. One that still opens goes on opening. */
static void begin_again(int window)
{
    MessageWindow *w = &fieldWindows[window];
    int world = s_open[window].side == WORLD;
    if (w->state != 1) {
        w->state = 2;
        w->shownWidth = w->width;
        w->shownHeight = w->height;
    } else {
        w->shownWidth = w->shownWidth < w->width ? w->shownWidth : w->width;
        w->shownHeight = w->shownHeight < w->height ? w->shownHeight : w->height;
    }
    w->textScroll = 0;
    w->shownLength = 0;
    w->textLength = 0;
    w->lineCount = 0;
    w->cursorShown = 0;
    if (world) {
        worldWindowTexts[window].firstLetter = END;
        worldWindowSource[window] = text_of(window);
        worldWindowSpeed[window] = 1;
        worldWindowCredit[window] = 0;
        worldWindowLinesGone[window] = 0;
        worldWindowNameAt[window] = 0;
        worldWindowNumberIndex[window] = 0;
        worldWindowInsertAt[window] = -1;
        worldWindowWaitFrames[window] = 0;
    } else {
        windowTextBuffers[window].firstLetter = END;
        windowTextPlace[window] = text_of(window);
        windowWriteSpeed[window] = 1;
        windowLetterBudget[window] = 0;
        windowScrolledLines[window] = 0;
        windowNamePlace[window] = 0;
        windowVariableIndex[window] = 0;
        windowNumberPlace[window] = -1;
        windowPauseFrames[window] = 0;
    }
}

extern "C" void ja_field_turn(void)
{
    for (int i = 0; i < 4; i++) {
        MessageWindow *w = &fieldWindows[i];
        if (!s_place[0][i].width)                /* no field and no map has been there yet */
            continue;
        show_place(i);
        if (w->state && w->state != 5 && w->state != 7 && s_open[i].side != NONE)
            begin_again(i);
    }
    turn_place_name();
    turn_lesson();
}

/* from the restored script to the English of 1998 or back: only what is open and differs begins again */
extern "C" void ja_script_turn(void)
{
    for (int i = 0; i < 4; i++) {
        const OpenMessage *o = &s_open[i];
        int state = fieldWindows[i].state;
        if (state && state != 5 && state != 7 && o->side != NONE && language_script(o->side == WORLD ? -1 : o->field, o->number))
            begin_again(i);
    }
}

extern "C" void ja_note_windows(const char *file)
{
    FILE *f = fopen(file, "a");
    if (!f)
        return;
    fprintf(f, "%s field %d mode %d place", language_japanese ? "ja" : language_english ? "en" : "restored", currentFieldId, currentGameMode);
    for (int i = 0; i < 24 && mapName[i] != END; i++)
        fprintf(f, " %02x", mapName[i]);
    fprintf(f, "\n");
    for (int i = 0; i < 4; i++) {
        const MessageWindow *w = &fieldWindows[i];
        const u8 *t = s_open[i].side == WORLD ? (const u8 *)&worldWindowTexts[i] : (const u8 *)&windowTextBuffers[i];
        if (!w->state)
            continue;
        fprintf(f, "  window %d state %d at %d %d %d %d shown %d %d hand %d %d extra %d %d %d script %d letters %d:", i, w->state,
                w->x, w->y, w->width, w->height, w->shownWidth, w->shownHeight, w->cursorShown, w->cursorY, w->extraKind,
                w->extraX, w->extraY, s_open[i].at, w->shownLength);
        for (int n = 0; n < 512 && t[n] != END; n++)
            fprintf(f, " %02x", t[n]);
        fprintf(f, "\n");
    }
    if (menuTutorialRuns && s_lesson && fieldTutorialFile) {
        const u8 *script = language_japanese ? s_lesson_script : (const u8 *)&*GetTutorialText((s16 *)&*fieldTutorialFile, s_lesson - 1);
        fprintf(f, "  lesson %d text %d at %d %d wait %d script %d\n", s_lesson, tutorialTextOpen, tutorialTextX, tutorialTextY,
                tutorialWait, (int)((const u8 *)&*tutorialPosition - script));
    }
    fclose(f);
}

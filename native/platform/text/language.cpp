/* language.cpp: the game's texts in the language that is chosen (include/language.h, native/LANGUAGE.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "data.h"
#include "ja_field.h"
#include "kept.h"
#include "ahead.h"
#include "language.h"
#include "os.h"

extern "C" int os_threads(void);

enum { END = 0xFF };

extern "C" {
KEPT int language_japanese, language_english;
}

/* ---- the files ---------------------------------------------------------------------------------------- */
/* They lie in the program, where the game's 32 bits reach them (include/ref.h), and always in the order of
 * language_there: a quick save may point at a text in one. */
static uint8_t s_files[8 << 20];
static size_t s_files_end;

const uint8_t *language_file(const char *name, uint32_t *size)
{
    static struct { char name[24]; uint8_t *data; uint32_t size; int asked; } kept[16];
    static int begun;
    int i;
    if (!begun) {
        begun = 1;
        language_there();
    }
    for (i = 0; i < 16 && kept[i].asked; i++)
        if (!strcmp(kept[i].name, name)) {
            if (size)
                *size = kept[i].size;
            return kept[i].data;
        }
    if (i == 16)
        ff7_die("language: too many files");
    char game[80], path[1200];
    long n;
    FILE *f = 0;
    snprintf(kept[i].name, sizeof kept[i].name, "%s", name);
    snprintf(game, sizeof game, "C:\\FF7\\DATA\\ja\\%s", name);
    kept[i].asked = 1;
    if (ff7_path(game, 0, path, sizeof path) && (f = fopen(path, "rb")) && !fseek(f, 0, SEEK_END) && (n = ftell(f)) > 0) {
        uint8_t *d = s_files + s_files_end;
        rewind(f);
        if ((size_t)n < sizeof s_files - s_files_end && fread(d, 1, (size_t)n, f) == (size_t)n) {
            d[n] = END;
            kept[i].data = d;
            kept[i].size = (uint32_t)n;
            s_files_end += ((size_t)n + 16) & ~(size_t)15;
        }
    }
    if (f)
        fclose(f);
    if (size)
        *size = kept[i].size;
    return kept[i].data;
}

static uint32_t word(const uint8_t *p) { return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static unsigned half(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }

enum { LETTERS = 1302, SCENE = 1120, TABLES = 640 + 270 + 24 };

int language_there(void)
{
    static int there = -1;
    if (there < 0) {
        static const struct { const char *name; uint32_t least; } need[] = {
            { "font.tex", 1049836 }, { "widths.bin", LETTERS }, { "kernel.bin", 72 }, { "scenes.bin", 256 * SCENE }, { "lines.bin", 4 },
            { "words.bin", 4 }, { "tables.bin", TABLES }, { "names.bin", 4 }, { "letters.bin", 4 }, { "field.bin", 4 }, { "world.bin", 4 }
        };
        there = 1;
        for (auto &n : need) {
            uint32_t size;
            if (!language_file(n.name, &size) || size < n.least) {
                ff7_log("language: there is no ja/%s, so there is no Japanese", n.name);
                there = 0;
                break;
            }
        }
    }
    return there;
}

/* ---- the English of 1998 ------------------------------------------------------------------------------------ */
/* field/english.bin: 'ENG1', how many, for each the field (0xFFFF: the world map) and the message, 16 bits each, and the
 * place of its text in the file, in the order of field and message. In the program for the same reason. */
static const uint8_t *english_file(void)
{
    static uint8_t file[256 << 10];
    static int there = -1;
    if (there < 0) {
        char path[1200];
        FILE *f = ff7_path("C:\\FF7\\DATA\\field\\english.bin", 0, path, sizeof path) ? fopen(path, "rb") : 0;
        size_t n = f ? fread(file, 1, sizeof file, f) : 0;
        if (f)
            fclose(f);
        there = n > 8 && n < sizeof file && !memcmp(file, "ENG1", 4) && 8 + 8 * (size_t)word(file + 4) < n && file[n - 1] == END;
        if (!there)
            ff7_log("language: there is no field/english.bin, so the restored script is the only English one");
    }
    return there ? file : 0;
}

const uint8_t *language_script(int field, int message)
{
    const uint8_t *d = english_file();
    uint32_t low = 0, high = d ? word(d + 4) : 0, wanted = ((uint32_t)field & 0xFFFF) << 16 | ((uint32_t)message & 0xFFFF);
    while (low < high) {
        uint32_t i = (low + high) / 2;
        const uint8_t *e = d + 8 + 8 * i;
        uint32_t is = half(e) << 16 | half(e + 2);
        if (is == wanted)
            return d + word(e + 4);
        if (is < wanted)
            low = i + 1;
        else
            high = i;
    }
    return 0;
}

/* ---- what was misspelt outside the messages ------------------------------------------------------------------- */
/* (config/script/corrected.txt has those of the fields and the world map) */
static uint8_t *in_letters(const char *text, uint8_t *to)
{
    while (*text)
        *to++ = (uint8_t)(*text++ - 32);
    return to;
}

static void correct_words(void)
{
    static const struct { uint32_t at; const char *is; } words[] = {
        { 0x9105A8, "Yesss! No handicap!" }, { 0x910A74, "Defense" }, { 0x910AB6, "Magic defense" },
        { 0x9124E8, "Encounter Down" }, { 0x9124FC, "Encounter Up" }, { 0x9142F0, "Encounter Down" }, { 0x914304, "Encounter Up" },
        { 0x917778, "Cannot allocate save file memory buffer!" },
    };
    for (auto &w : words)
        *in_letters(w.is, (uint8_t *)ff7_data_at(w.at)) = END;
}

/* The new text goes behind the last section, for others point back into the old one. */
static void correct_kernel(void)
{
    static const struct { int section, number; const char *was, *is; } texts[] = {
        { 1, 143, "stop the", "stops the" }, { 1, 145, "guage", "gauge" }, { 1, 175, "Hellmask!", "Hellmasker!" },
        { 5, 16, "put you", "puts you" }, { 6, 26, "Increases power", "increases power" },
    };
    enum { STORE = 0x6C00, MOST = 256 };
    for (auto &t : texts) {
        GameText *packed = FindKernelText(t.section, t.number, 0);
        const uint8_t *from = (const uint8_t *)&*UnpackKernelText(packed, packed);
        uint8_t was[32], now[MOST + 32], *to = now;
        size_t n = (size_t)(in_letters(t.was, was) - was);
        int done = 0;
        for (int i = 0; i < MOST && *from != END; i++)
            if (!done && !memcmp(from, was, n)) {
                to = in_letters(t.is, to);
                from += n;
                done = 1;
            } else
                *to++ = *from++;
        *to++ = END;
        if (!done || kernelTextSize + (int)(to - now) > STORE)
            continue;
        ((u16 *)(kernelTextStore + kernelTextPlaces[t.section]))[t.number] = (u16)(kernelTextSize - kernelTextPlaces[t.section]);
        memcpy(kernelTextStore + kernelTextSize, now, (size_t)(to - now));
        kernelTextSize += (int)(to - now);
    }
}

static void correct_attacks(u8 *names)
{
    static const char *const attacks[][2] = { { "Bizzarro Enegy", "Bizarro Energy" }, { "Muyddle Mallet", "Muddle Mallet" } };
    enum { NAME = 32 };
    for (int i = 0; i < 32; i++)
        for (auto &a : attacks) {
            uint8_t was[NAME];
            size_t n = (size_t)(in_letters(a[0], was) - was);
            u8 *name = names + i * NAME;
            if (!memcmp(name, was, n) && name[n] == END) {
                memset(name, END, NAME);
                in_letters(a[1], name);
            }
        }
}

/* A line of an enemy's script: itself, or corrected in a place of its own. The first boss's first two are one
 * sentence, a warning: with "up!" it reads as if one were to attack then. The third is Barret's, when Cloud is down. */
static u8 *correct_line(u8 *text)
{
    static const char *const lines[][2] = {
        { "Attack while it's tail's up!", "Attack while its tail's up," },
        { "It's gonna counterattack with its laser.", "it's gonna counterattack with its laser." },
        { "when it's tail's up", "when its tail's up" },
    };
    static KEPT u8 corrected[sizeof lines / sizeof lines[0]][256];
    for (size_t which = 0; which < sizeof lines / sizeof lines[0]; which++) {
        u8 *line = corrected[which], was[64];
        size_t n = (size_t)(in_letters(lines[which][0], was) - was), i, k;
        for (i = 0; text[i] != END && i < sizeof corrected[0] - sizeof was; i += text[i] == 249 ? 2 : text[i] >= 234 && text[i] < 242 ? 3 : 1)
            if (!memcmp(text + i, was, n)) {
                memcpy(line, text, i);
                uint8_t *to = in_letters(lines[which][1], line + i);
                for (k = i + n; text[k] != END && to < line + sizeof corrected[0] - 1;)
                    *to++ = text[k++];
                *to = END;
                return line;
            }
    }
    return text;
}

/* ---- letters ------------------------------------------------------------------------------------------- */
static uint8_t s_widths[LETTERS];                /* the PC's */

const uint8_t *language_widths(int japanese)
{
    return japanese ? language_file("widths.bin", 0) : language_japanese ? s_widths : (const uint8_t *)letterWidthTable;
}

int language_digit(void) { return language_japanese ? 0x33 : 0x10; }
int language_space(void) { return language_japanese ? 0x3F : 0; }

/* the picture has 42 cells of 24 to a row and is 1024 x 1024 */
void language_letter(int letter, float *u, float *v, float *w, float *h)
{
    if (!language_japanese)
        return;
    *u = (float)(letter % 42 * 24) / 1024;
    *v = (float)(letter / 42 * 24) / 1024;
    *w = *h = 24.0f / 1024;
}

/* the code of a character in the Japanese texts, a page in the upper byte; -1: there is none */
static int code_of(unsigned character)
{
    const uint8_t *d = language_file("letters.bin", 0);
    int low = 0, high = d ? (int)word(d) - 1 : -1;
    while (low <= high) {
        int i = (low + high) / 2;
        unsigned c = half(d + 4 + i * 4);
        if (c == character)
            return (int)half(d + 6 + i * 4);
        if (c < character)
            low = i + 1;
        else
            high = i - 1;
    }
    return -1;
}

static unsigned character_of(int code)
{
    const uint8_t *d = language_file("letters.bin", 0);
    for (uint32_t i = 0; d && i < word(d); i++)
        if ((int)half(d + 6 + i * 4) == code)
            return half(d + 4 + i * 4);
    return 0;
}

int language_letters(const char *text, uint8_t *to, int size)
{
    const unsigned char *s = (const unsigned char *)text;
    int n = 0;
    while (*s && n < size - 2) {
        unsigned c = *s++;
        int code;
        if (c >= 0xE0 && s[0] && s[1]) {
            c = (c & 15) << 12 | (s[0] & 63u) << 6 | (s[1] & 63u);
            s += 2;
        } else if (c >= 0xC0 && s[0])
            c = (c & 31) << 6 | (*s++ & 63u);
        if (c >= 'a' && c <= 'z')
            c -= 32;
        code = code_of(c);
        if (code > 255)
            to[n++] = (uint8_t)(code >> 8);
        if (code >= 0)
            to[n++] = (uint8_t)code;
    }
    to[n] = END;
    return n;
}

void language_plain(const uint8_t *letters, int most, int japanese, char *to, int size)
{
    int n = 0;
    for (int i = 0; i < most && letters[i] != END && n < size - 5; i++) {
        unsigned c = letters[i];
        if (japanese) {
            if (c >= 0xFA && i + 1 < most)
                c = c << 8 | letters[++i];
            if (c == 0xE6) {
                n += snprintf(to + n, 5, "XIII");
                continue;
            }
            c = character_of((int)c);
        } else
            c = c < 0x5F ? c + 32 : 0;
        if (c >= 0x800) {
            to[n++] = (char)(0xE0 | c >> 12);
            to[n++] = (char)(0x80 | (c >> 6 & 63));
            to[n++] = (char)(0x80 | (c & 63));
        } else if (c >= 0x80) {
            to[n++] = (char)(0xC0 | c >> 6);
            to[n++] = (char)(0x80 | (c & 63));
        } else if (c)
            to[n++] = (char)c;
    }
    to[n] = 0;
}

/* ---- names by their sound ---------------------------------------------------------------------------------- */
/* katakana from U+30A1 on; hiragana are 0x60 before them. A capital is a small sign that changes the one before */
static const char sounds[][4] = {
    "A", "a", "I", "i", "U", "u", "E", "e", "O", "o", "ka", "ga", "ki", "gi", "ku", "gu", "ke", "ge", "ko", "go",
    "sa", "za", "shi", "ji", "su", "zu", "se", "ze", "so", "zo", "ta", "da", "chi", "ji", "*", "tsu", "zu", "te", "de", "to", "do",
    "na", "ni", "nu", "ne", "no", "ha", "ba", "pa", "hi", "bi", "pi", "fu", "bu", "pu", "he", "be", "pe", "ho", "bo", "po",
    "ma", "mi", "mu", "me", "mo", "Ya", "ya", "Yu", "yu", "Yo", "yo", "ra", "ri", "ru", "re", "ro", "Wa", "wa", "wi", "we", "wo",
    "n", "vu", "Ka", "Ke"
};
enum { NAME_ROOM = 12, NAME_LONG = 9 };

static void latin_name(const u8 *from, u8 *to)
{
    char out[64];
    int n = 0, i, twice = 0, more = 0;
    for (i = 0; i < NAME_ROOM && from[i] != END && n < 40; i++) {
        unsigned c = character_of(from[i]);
        const char *s;
        if (c >= 0x3041 && c <= 0x3096)
            c += 0x60;
        if (c < 0x30A1 || c >= 0x30A1 + sizeof sounds / sizeof sounds[0]) {
            if (from[i] == 0xE6)
                n += snprintf(out + n, 5, "XIII");
            else if (c >= 32 && c < 127)
                out[n++] = (char)c;
            else if (c == 0x3000 || c == 0x30FB)                  /* a space, the dot between two names */
                out[n++] = ' ';
            more = 0;
            continue;
        }
        s = sounds[c - 0x30A1];
        if (*s == '*') {
            twice = 1;
            continue;
        }
        if (*s >= 'A' && *s <= 'Z' && more && n) {
            char last = out[n - 1];
            const char *rest = s[1] ? s : s;
            char first = (char)(*s + 32);
            n--;                                  /* its vowel goes */
            if (s[1] && last == 'i' && n && (out[n - 1] == 'h' || out[n - 1] == 'j'))
                rest = s + 1;                     /* sha, cho, ju */
            if (rest == s)
                out[n++] = first;
            for (s++; *s; s++)
                out[n++] = *s;
            continue;
        }
        if (twice)
            out[n++] = *s == 'c' ? 't' : *s;
        twice = 0;
        for (; *s; s++)
            out[n++] = *s >= 'A' && *s <= 'Z' ? (char)(*s + 32) : *s;
        more = 1;
    }
    out[n] = 0;
    for (i = 0; i < n && i < NAME_LONG; i++) {
        int c = out[i];
        if (c >= 'a' && c <= 'z' && (!i || out[i - 1] == ' '))
            c -= 32;
        to[i] = (u8)(c - 32);
    }
    memset(to + i, END, (size_t)(NAME_ROOM - i));
}

static void capital_name(const u8 *from, u8 *to)
{
    char out[NAME_ROOM * 2];
    int n = 0;
    for (int i = 0; i < NAME_ROOM && from[i] != END; i++)
        out[n++] = from[i] < 0x5F ? (char)(from[i] + 32) : '?';
    out[n] = 0;
    memset(to, END, NAME_ROOM);
    language_letters(out, to, NAME_ROOM);
}

static int same_name(const u8 *a, const u8 *b, int most)
{
    int i;
    for (i = 0; i < most && a[i] != END; i++)
        if (a[i] != b[i])
            return 0;
    return i == most || b[i] == END;
}

/* the names the game comes with, in both languages */
enum { DEFAULTS = 0x913378, DEFAULT_N = 10 };
static u8 s_first[DEFAULT_N][2][NAME_ROOM];
static int s_first_n;

static const u8 *first_name(const u8 *now, int to, int most)
{
    const uint8_t *d = language_file("names.bin", 0);
    for (uint32_t i = 0; d && i < word(d); i++)
        if (same_name(d + 4 + i * 24 + (to ? 0 : 12), now, most))
            return d + 4 + i * 24 + (to ? 12 : 0);
    for (int i = 0; i < s_first_n; i++)
        if (same_name(s_first[i][!to], now, most))
            return s_first[i][to];
    return 0;
}

/* A name in both languages. The one in the other language is made once; if nobody types a new name it comes back. */
struct Pair {
    u8 made, name[2][NAME_ROOM];                 /* English, Japanese */
};
enum { PEOPLE = 9, CHOCOBOS = 7, NAMES = PEOPLE + CHOCOBOS };
static KEPT Pair s_pair[NAMES];

static const u8 *other_name(Pair *p, const u8 *now, int to, int most)
{
    if (!p->made || !same_name(p->name[!to], now, most)) {
        const u8 *first = first_name(now, to, most);
        int i;
        p->made = 1;
        for (i = 0; i < NAME_ROOM; i++)
            p->name[!to][i] = i < most ? now[i] : END;
        if (first)
            memcpy(p->name[to], first, NAME_ROOM);
        else if (now[0] == END)
            memset(p->name[to], END, NAME_ROOM);
        else if (to)
            capital_name(p->name[0], p->name[1]);
        else
            latin_name(p->name[1], p->name[0]);
        for (i = most; i < NAME_ROOM; i++)
            p->name[to][i] = END;
    }
    return p->name[to];
}

/* where the names are in the saved game: the nine, the chocobo that was named last, those of the six stables */
static u8 *name_place(int i, int *most)
{
    *most = i < PEOPLE ? NAME_ROOM : 6;
    if (i < PEOPLE)
        return (u8 *)characterRecords + i * 132 + 16;
    return i == PEOPLE ? (u8 *)chocoboName : (u8 *)&savedGame + 0xEC4 + (i - PEOPLE - 1) * 6;
}

static void turn_names(int to)
{
    for (int i = 0; i < NAMES; i++) {
        int most;
        u8 *place = name_place(i, &most);
        if (i >= PEOPLE && !place[0] && !place[1])
            continue;                             /* no name was given yet */
        memcpy(place, other_name(&s_pair[i], place, to, most), (size_t)most);
    }
}

/* The records of a new game, and those of young Cloud and Sephiroth, come from the PC's files at any time. */
static void watch_names(void)
{
    if (!language_japanese)
        return;
    for (int i = 0; i < PEOPLE; i++) {
        int most;
        u8 *place = name_place(i, &most);
        const u8 *first;
        if (place[0] != END && !(s_pair[i].made && same_name(s_pair[i].name[1], place, most)) && (first = first_name(place, 1, most)) != 0) {
            s_pair[i].made = 0;
            memcpy(place, other_name(&s_pair[i], place, 1, most), (size_t)most);
        }
    }
}

/* ---- the words of the program ---------------------------------------------------------------------------------- */
/* What the PC has at the places that change, as it was when the program began. */
static uint8_t *s_english;
static uint8_t s_order[640];

static int room_of(const uint8_t *d, uint32_t i, const uint8_t **now, const uint8_t **ja)
{
    int n, k;
    *now = (const uint8_t *)ff7_data_at(word(d + 4 + i * 8));
    *ja = d + word(d + 8 + i * 8);
    for (n = 0; (*ja)[n] != END; n++)
        ;
    for (k = 0; (*now)[k] != END && k < 64; k++)
        ;
    return (n > k ? n : k) + 1;
}

static void keep_words(void)
{
    const uint8_t *d = language_file("words.bin", 0), *now, *ja;
    uint8_t *o = s_english = (uint8_t *)malloc(word(d) * 65);
    if (!o)
        ff7_die("out of memory for the texts");
    for (uint32_t i = 0; i < word(d); i++) {
        int n = room_of(d, i, &now, &ja);
        *o++ = (uint8_t)n;
        memcpy(o, now, (size_t)n);
        o += n;
    }
    memcpy(s_order, itemNameOrder, sizeof s_order);
    for (s_first_n = 0; s_first_n < DEFAULT_N; s_first_n++)
        memcpy(s_first[s_first_n][0], ff7_data_at(DEFAULTS + 12u * (uint32_t)s_first_n), NAME_ROOM);
}

static void turn_words(int to)
{
    const uint8_t *d = language_file("words.bin", 0), *o = s_english;
    for (uint32_t i = 0; i < word(d); i++) {
        uint8_t *place = (uint8_t *)ff7_data_at(word(d + 4 + i * 8));
        const uint8_t *ja = d + word(d + 8 + i * 8);
        int n = *o++, k;
        if (!to)
            memcpy(place, o, (size_t)n);
        else {
            for (k = 0; ja[k] != END; k++)
                place[k] = ja[k];
            memset(place + k, END, (size_t)(n - k));
        }
        o += n;
    }
    memcpy(itemNameOrder, to ? language_file("tables.bin", 0) : s_order, sizeof s_order);
}

/* the racers have been given their names at the start of the race */
static void turn_racers(int to)
{
    static KEPT u8 before[45][7];
    int racer[6], i, k;
    enum { NAME_AT = 136, RACER = 164 };
    u8 *all = (u8 *)chocoboRacers;
    if (!to == !language_japanese)
        return;
    memcpy(before, racerNames, sizeof before);
    for (i = 0; i < 6; i++)
        for (racer[i] = -1, k = 0; k < 45 && racer[i] < 0; k++)
            if (!memcmp(all + i * RACER + NAME_AT, before[k], 6))
                racer[i] = k;
    turn_words(to);
    for (i = 0; i < 6; i++) {
        u8 *name = all + i * RACER + NAME_AT;
        if (racer[i] >= 0)
            memcpy(name, racerNames + racer[i] * 7, 6);
        else if (raceAgainstTeioh && i == 1)
            memcpy(name, teiohName, 8);
        else if (playerInRace && !i)
            memcpy(name, chocoboName, 6);
    }
}

/* ---- names and descriptions of magic, items and the like --------------------------------------------------------- */
static KEPT int s_kernel;                        /* the game has read them */

static void japanese_kernel(void)
{
    const uint8_t *d = language_file("kernel.bin", 0);
    ResetKernelTextStore();
    for (int i = 0; i < 18; i++) {
        int n = (int)word(d);
        memcpy(ReserveKernelText(n), d + 4, (size_t)n);
        d += 4 + n;
    }
    memcpy(letterWidthTable, language_widths(1), LETTERS);
}

void language_kernel(void)
{
    s_kernel = 1;
    memcpy(s_widths, letterWidthTable, sizeof s_widths);
    if (language_japanese)
        japanese_kernel();
    else
        correct_kernel();
}

static void turn_kernel(int to)
{
    char path[256];
    GameText *signs;
    if (!s_kernel)
        return;
    if (to)
        japanese_kernel();
    else {
        snprintf(path, sizeof path, "%skernel/kernel2.bin", (const char *)dataPath);
        int file = REF(ff7_strdup(path));        /* the game takes places in its own memory alone */
        LoadKernelTexts(AT(void *, file));
        ff7_free(AT(void *, file));
        correct_kernel();
        memcpy(letterWidthTable, s_widths, sizeof s_widths);
    }
    signs = GetUnpackedBattleText(126);
    digitZeroChar = *(s8 *)signs;
    battleLetterACode = *((s8 *)signs + 1);
}

/* ---- the letters' pictures ---------------------------------------------------------------------------------------- */
/* Both are loaded together; which of them is used is all that changes. */
static KEPT struct { int place, list[2]; } s_font[2];

void language_font(int which, int *place, int sprite_kit)
{
    GraphicsLoadOptions options;
    s_font[which].place = REF(place);
    s_font[which].list[0] = *place;
    s_font[which].list[1] = 0;
    if (!language_there())
        return;
    InitBlendLoadOptions(4, &options);
    options.convertsSource = 0;
    options.flags |= 0x10;
    options.textureMakeFlags |= 1;
    options.imageFlags |= 0x20;
    s_font[which].list[1] = REF(CreateSprite(1, 12, &options, (char *)"C:\\FF7\\DATA\\ja\\font.tex", AT(SoftwareRenderer *, sprite_kit)));
    if (language_japanese)
        *place = s_font[which].list[1];
}

void language_font_free(int which, int *place)
{
    if (*place && *place != s_font[which].list[0] && *place != s_font[which].list[1])
        FreeSpriteAt(place);
    if (*place) {
        FreeSpriteAt(&s_font[which].list[0]);
        FreeSpriteAt(&s_font[which].list[1]);
    }
    memset(&s_font[which], 0, sizeof s_font[which]);
    *place = 0;
}

static void turn_fonts(int to)
{
    for (auto &f : s_font)
        if (f.place && *AT(int *, f.place) == f.list[!to])
            *AT(int *, f.place) = f.list[to];
}

/* ---- pictures with words in them -------------------------------------------------------------------------------------- */
/* Fort Condor's sheets and the snowboard's signs and results. Both textures are kept, and the render state gets the one of
 * the language. */
static const char *const PICTURES[] = {
    "emes00", "emes00a", "emes00b", "emes00c", "emes00d", "emes01", "emes01a", "emes01b", "emes08",
    "eunit01", "eunit01a", "eunit01b", "eunit01c", "eunit01d", "ea_k", "eb_k", "ec_k", "eg_k", "eita_k", "estamp0", "estamp1",
};
static KEPT struct { int state, other, texture[2]; } s_picture[48];
enum { TEXTURE = 20 };                           /* its place in a render state */

void language_picture(int state, const char *file, const GraphicsLoadOptions *like, int smooth, GraphicsState *graphics)
{
    static int inside;
    const char *p, *name = file;
    char path[80];
    GraphicsLoadOptions options;
    if (inside || !state || !file || !language_there())
        return;
    for (p = file; *p; p++)
        if (*p == '\\' || *p == '/')
            name = p + 1;
    size_t n = strcspn(name, ".");
    for (const char *known : PICTURES) {
        if (strlen(known) != n || strncasecmp(known, name, n))
            continue;
        for (auto &e : s_picture) {
            if (e.state)
                continue;
            InitBlendLoadOptions(like->blendMode, &options);
            options.convertsSource = 0;
            options.flags = like->flags & ~0x200;
            options.imageFlags = like->imageFlags;
            options.textureMakeFlags = like->textureMakeFlags;
            options.paletteNumber = like->paletteNumber;
            snprintf(path, sizeof path, "C:\\FF7\\DATA\\ja\\pic\\%s.tex", known);
            inside = 1;
            e.other = LoadTexturedRenderState(0, smooth, REF(path), &options, graphics);
            inside = 0;
            if (!e.other)
                return;
            e.state = state;
            e.texture[0] = *(int *)(AT(char *, state) + TEXTURE);
            e.texture[1] = *(int *)(AT(char *, e.other) + TEXTURE);
            *(int *)(AT(char *, state) + TEXTURE) = e.texture[language_japanese];
            return;
        }
    }
}

int language_picture_free(int state)
{
    for (auto &e : s_picture)
        if (state && e.state == state) {
            int other = e.other;
            *(int *)(AT(char *, state) + TEXTURE) = e.texture[0];
            memset(&e, 0, sizeof e);
            return other;
        }
    return 0;
}

int *language_fort_help(int *file)
{
    uint32_t size;
    const uint8_t *d = language_japanese && condorScreenMode == 2 ? language_file("pic/ehelp1.tim", &size) : 0;
    void *p = d ? (void *)&*AllocateMemory((int)size, __FILE__, __LINE__) : 0;
    return p ? (int *)memcpy(p, d, size) : file;
}

static void turn_pictures(int to)
{
    for (auto &e : s_picture)
        if (e.state)
            *(int *)(AT(char *, e.state) + TEXTURE) = e.texture[to];
    if (fortHelpFile && fortHelpPicture) {
        FreeFortHelpPicture();
        MakeFortHelpPicture((int *)&*fortHelpFile);
    }
}

/* the Japanese results of the snowboard: one sheet of 512 x 256, and the places of the disc's own table */
const ResultPicture *language_result(int number, const ResultPicture *english)
{
    static KEPT ResultPicture made;
    static const short WHERE[13][5] = {          /* left, top, size, place in the sheet */
        { 24, 152, 64, 0, 0 }, { 24, 152, 64, 64, 0 }, { 24, 152, 64, 128, 0 }, { 24, 152, 64, 0, 128 }, { 24, 152, 64, 64, 128 },
        { 24, 152, 64, 128, 64 }, { 24, 152, 64, 128, 128 }, { 24, 152, 64, 0, 64 }, { 24, 152, 64, 64, 64 },
        { 26, 154, 60, 192, 0 }, { 16, 144, 80, 256, 0 }, { 6, 134, 100, 336, 0 }, { 16, 144, 80, 256, 80 },
    };
    if (!language_japanese || number > 11)
        return english;                          /* 12 is the disc's in both */
    const short *w = WHERE[number];
    float u = w[3] / 512.0f, v = w[4] / 256.0f, right = (w[3] + w[2]) / 512.0f, bottom = (w[4] + w[2]) / 256.0f;
    made = *english;
    made.x = w[0] * 2;
    made.y = w[1] * 2;
    made.width = made.height = w[2] * 2;
    memcpy(&made.leftU, &u, 4);
    memcpy(&made.topV, &v, 4);
    memcpy(&made.rightU, &right, 4);
    memcpy(&made.bottomV, &bottom, 4);
    return &made;
}

/* ---- battles ------------------------------------------------------------------------------------------------------- */
static KEPT int s_scene;                         /* its number and 1 */
static KEPT u8 s_scene_names[SCENE];             /* the PC's */
enum { ENEMY = 184, ENEMIES = 3, SCRIPTS = 0x1000 };

static void turn_scene(int to)
{
    const uint8_t *from = to ? language_file("scenes.bin", 0) + (s_scene - 1) * SCENE : s_scene_names;
    if (!s_scene)
        return;
    for (int i = 0; i < ENEMIES; i++)
        memcpy(sceneEnemies + i * ENEMY, from + i * 32, 32);
    memcpy(sceneAttackNames, from + ENEMIES * 32, SCENE - ENEMIES * 32);
}

void language_scene(int scene)
{
    s_scene = scene + 1;
    correct_attacks((u8 *)sceneAttackNames);
    for (int i = 0; i < ENEMIES; i++)
        memcpy(s_scene_names + i * 32, sceneEnemies + i * ENEMY, 32);
    memcpy(s_scene_names + ENEMIES * 32, sceneAttackNames, SCENE - ENEMIES * 32);
    if (language_japanese)
        turn_scene(1);
}

static void *line_at(int place)
{
    if (language_japanese && s_scene) {
        const uint8_t *d = language_file("lines.bin", 0);
        for (uint32_t i = 0; i < word(d); i++)
            if ((int)half(d + 4 + i * 8) == s_scene - 1 && (int)half(d + 6 + i * 8) == place)
                return (void *)(d + word(d + 8 + i * 8));
    }
    return correct_line((u8 *)enemyAiScripts + place);
}

/* What was put together before the change is put together again when it is read. */
static KEPT struct { int text, line; u8 japanese; u16 value[6]; } s_message[64];
static KEPT int s_text = -1;
static KEPT u8 s_again[256];

void language_message_text(int number) { s_text = number; }

void language_message_made(int number, void *text, void *values)
{
    long at = (long)((char *)text - enemyAiScripts);
    auto &m = s_message[number & 63];
    const u8 *t = (const u8 *)text;
    int n = 0;
    memset(&m, 0, sizeof m);
    m.japanese = (u8)language_japanese;
    m.line = at >= 0 && at < SCRIPTS ? (int)at : -1;
    m.text = m.line < 0 ? s_text : -1;
    s_text = -1;
    for (; *t != END; t++)
        if (*t == 249)
            t++;
        else if (*t >= 234 && *t < 242) {
            n += t[1] == 255 && t[2] == 255;
            t += 2;
        }
    memcpy(m.value, values, (size_t)(n < 6 ? n : 6) * 2);
}

void *language_message_again(int number)
{
    auto &m = s_message[number & 63];
    if (m.japanese == language_japanese || (m.line < 0 && m.text < 0))
        return 0;
    FillInTextValues((GameText *)s_again, m.line >= 0 ? (GameText *)line_at(m.line) : GetUnpackedBattleText(m.text), m.value);
    return s_again;
}

/* The script goes on behind the PC's text: only what is made of it is Japanese. A text of the reading program lies
 * outside the game's memory, so it is brought there first. */
void *language_line(void *text)
{
    static KEPT u8 line[256];
    long at = (long)((char *)text - enemyAiScripts);
    if (at < 0 || at >= SCRIPTS)
        return text;
    if (!language_japanese)
        return correct_line((u8 *)text);
    const u8 *ja = (const u8 *)line_at((int)at);
    int n = 0;
    while (n < 255 && ja[n] != END)
        n++;
    memcpy(line, ja, (size_t)n + 1);
    return line;
}

/* ---- saved games --------------------------------------------------------------------------------------------------- */
/* A saved game has its names in English, whatever the language, so the PC game reads it, too. Behind the fifteen games of
 * a file, where the original does not look, are the names in both. That is written only when there is something to tell. */
struct Told {
    u8 there, sum[2];                            /* of the game it belongs to */
    Pair pair[NAMES];
};
static KEPT struct { char mark[4]; Told game[15]; } s_told;
static const char MARK[4] = { 'F', '7', 'J', '1' };
enum { GAME = 0x10F4, MAP_NAME = 24 };

void language_save_in(int file)
{
    memset(&s_told, 0, sizeof s_told);
    if (file && (ReadGameFilePart((int)sizeof s_told, REF(&s_told), AT(GameFile *, file)) != (int)sizeof s_told || memcmp(s_told.mark, MARK, 4)))
        memset(&s_told, 0, sizeof s_told);
}

static void turn_place_name(u8 *place, int to, int size)
{
    u8 name[64];
    if (ja_map_name(place, to, name, size < 64 ? size : 64))
        memcpy(place, name, (size_t)size);
}

void language_save_begins(void)
{
    if (language_japanese) {
        turn_names(0);
        turn_place_name((u8 *)mapName, 0, MAP_NAME);
    }
}

void language_save_put(int place)
{
    Told *t = &s_told.game[place];
    int any = 0, i;
    memset(t, 0, sizeof *t);
    for (i = 0; i < NAMES; i++)
        any |= s_pair[i].made;
    if (any) {
        t->there = 1;
        memcpy(t->sum, &savedGame, 2);
        memcpy(t->pair, s_pair, sizeof s_pair);
        memcpy(s_told.mark, MARK, 4);
    }
    if (language_japanese) {
        turn_names(1);
        turn_place_name((u8 *)mapName, 1, MAP_NAME);
    }
}

void language_save_out(int file)
{
    if (s_told.mark[0])
        WriteGameFile((int)sizeof s_told, REF(&s_told), AT(WrittenGameFile *, file));
}

static const Told *told_of(int place)
{
    const Told *t = &s_told.game[place];         /* another program may have written over the game since */
    return t->there && !memcmp(t->sum, AT(const u8 *, saveFileData + place * GAME), 2) ? t : 0;
}

void language_save_taken(int place)
{
    const Told *t = told_of(place);
    memset(s_pair, 0, sizeof s_pair);
    if (t)
        memcpy(s_pair, t->pair, sizeof s_pair);
    if (language_japanese) {
        turn_names(1);
        turn_place_name((u8 *)mapName, 1, MAP_NAME);
    }
}

void language_save_shown(int place)
{
    enum { WHO = 5, NAME = 8, PLACE = 40 };
    u8 *shown = (u8 *)savePreviews + place * 84;
    const Told *t = told_of(place);
    Pair pair;
    int i;
    if (!language_japanese)
        return;
    memset(&pair, 0, sizeof pair);
    for (i = 0; i < 3 && shown[WHO + i] >= PEOPLE; i++)
        ;
    if (t && i < 3)
        pair = t->pair[shown[WHO + i]];
    memcpy(shown + NAME, other_name(&pair, shown + NAME, 1, NAME_ROOM), NAME_ROOM);
    turn_place_name(shown + PLACE, 1, MAP_NAME);
}

/* ---- the screen for names ------------------------------------------------------------------------------------------- */
int language_name_letter(int page, int column, int row)
{
    return language_file("tables.bin", 0)[640 + page * 90 + row * 10 + column];
}

const char *language_name_word(int w)
{
    if (!language_japanese)
        return nameChoiceTexts + w * 8;
    return w < 3 ? (const char *)language_file("tables.bin", 0) + 640 + 270 + w * 8 : nameChoiceTexts + (w - 3) * 8;
}

int language_word_line(int w) { return !language_japanese || w < 3 ? w : w + 1; }

char *language_words(const char *english, const char *letters)
{
    static uint8_t said[64];
    const char *ja = language_japanese ? language_say(english) : 0;
    if (!ja)
        return (char *)letters;
    language_letters(ja, said, sizeof said);
    return (char *)said;
}

/* the name that is being typed */
static void turn_typed(int to)
{
    static Pair pair;
    if (nameScreenOpen != 1)
        return;
    pair.made = 0;
    memcpy(typedName, other_name(&pair, typedName, to, 9), 10);
    SetNameLanguage();
    int n = 0, last = to ? NAME_LETTERS_JA - 1 : namedCharacter != 9 ? 8 : 5;
    while (n < last && typedName[n] != END)
        n++;
    typedNameLength = n;
    typedName[last + 1] = END;
}

/* ---- from one to the other --------------------------------------------------------------------------------------------- */
static int s_wanted;                             /* LANGUAGE_... */

int language_choice(void) { return s_wanted; }
int language_wanted(void) { return s_wanted == LANGUAGE_JAPANESE; }
int language_choices(void) { return 1 + (english_file() != 0) + (language_there() != 0); }

static int there_is(int language)
{
    return language == LANGUAGE_RESTORED || (language == LANGUAGE_JAPANESE && language_there()) || (language == LANGUAGE_ENGLISH && english_file());
}

void language_choose(int language)
{
    s_wanted = there_is(language) ? language : LANGUAGE_RESTORED;
    ff7_setting_put("Language", s_wanted);
}

void language_next(void)
{
    static const int order[] = { LANGUAGE_RESTORED, LANGUAGE_ENGLISH, LANGUAGE_JAPANESE };
    int i = 0;
    while (order[i] != s_wanted)
        i++;
    do
        i = (i + 1) % 3;
    while (!there_is(order[i]));
    language_choose(order[i]);
}

void language_start(void)
{
    const char *check = getenv("FF7_LANGUAGE");
    int wanted = check ? atoi(check) : ff7_setting("Language", ff7_setting("Japanese", 0) == 1 ? LANGUAGE_JAPANESE : LANGUAGE_RESTORED);
    correct_words();
    s_wanted = there_is(wanted) ? wanted : LANGUAGE_RESTORED;
    if (!language_there())
        return;
    keep_words();
    const uint8_t *d = language_file("words.bin", 0);
    for (uint32_t i = 0; i < word(d); i++) {
        uint32_t at = word(d + 4 + i * 8) - DEFAULTS;
        if (at < 12 * DEFAULT_N && !(at % 12)) {
            u8 *to = s_first[at / 12][1];
            memset(to, END, NAME_ROOM);
            for (const uint8_t *s = d + word(d + 8 + i * 8); *s != END; s++)
                *to++ = *s;
        }
    }
}

static void turn(int to)
{
    turn_racers(to);                             /* and all the words */
    language_japanese = to;
    turn_kernel(to);
    turn_fonts(to);
    turn_pictures(to);
    turn_scene(to);
    turn_names(to);
    turn_typed(to);
    turn_place_name((u8 *)mapName, to, MAP_NAME);
    if (saveFileData)
        for (int i = 0; i < 15; i++)
            CopySavePreview(0, i);
    ja_field_turn();
}

void language_round(void)
{
    int japanese = s_wanted == LANGUAGE_JAPANESE, english = s_wanted == LANGUAGE_ENGLISH;
    if ((japanese != language_japanese || english != language_english) && !os_threads() && !menuMessageState) {
        int only_script = japanese == language_japanese;
        ahead_bar();
        language_english = english;
        if (only_script)
            ja_script_turn();
        else
            turn(japanese);
        ff7_log("language: %s", japanese ? "Japanese" : english ? "English" : "restored");
    }
    if (language_there())
        watch_names();
}

/* ja_field.h: the Japanese text of the fields, the world map and the lessons in the menu (platform/text/ja_field.cpp).
 *
 * The files are ja/field.bin and ja/world.bin of the made data; native/tools/japanese_fields.py makes them and says what
 * is in them. A field's text is known by the place of the script's instruction that shows it. Everything that is asked
 * for here answers for the language of that moment (language.h). */
#ifndef FF7_JA_FIELD_H
#define FF7_JA_FIELD_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Once, right after language_japanese has changed and the characters have their names in the new language: an open message
 * begins again in its new window, a choice keeps its answer, a lesson goes on where it was, the place's name changes. */
void ja_field_turn(void);
void ja_script_turn(void);                       /* the same for language_english: only open messages change */
/* The name of the same place in the other language, for one that was saved: 1 when there is one. The names are the
 * game's: in letters of their own language, up to 255. */
int ja_map_name(const uint8_t *from, int to_japanese, uint8_t *to, int size);
/* English letters (a name, a number) in those of the Japanese font, which has only capitals; gives the length */
int ja_letters(const uint8_t *english, uint8_t *to, int size);

/* What the files have; NULL or 0 when there is nothing. The texts end with 255. */
const uint8_t *ja_field_text(int field, int at);                 /* message, choice, map name or name shown at that place */
int ja_field_lines(int field, int at, int *first, int *last);    /* a choice's lines with answers */
int ja_field_window(int field, int at, int16_t window[4]);       /* left, top, width, height */
const uint8_t *ja_world_message(int number, int16_t window[4]);  /* window may be 0; its width is 0 when it has none */

/* for a run that checks itself: the four windows as they are now, added to a file */
void ja_note_windows(const char *file);
#ifdef __cplusplus
}

/* ---- where the game asks (native/patch) ------------------------------------------------------------------------- */
int ja_open(int window, int text, int number);   /* a message of the field opens: the text it is written from */
int ja_world_open(int window, int text, int number);
void ja_world_window(int window, int number);    /* before that: the window it opens in */
void ja_world_placed(int window);                /* the script has placed the window */
enum { JA_RESET, JA_PLACED, JA_MOVED, JA_ROWS, JA_EXTRA };
void ja_window(int window, int what, int a = 0, int b = 0, int c = 0, int d = 0);  /* after the script did that to it */
int ja_choice(int *first, int *last);            /* the lines of this choice; gives how much further down they are */
void ja_place_name(void);                        /* the script has named the place */
void ja_character_name(int character);           /* ... and a character */
const uint8_t *ja_region(int number, const uint8_t *english);
struct GameText;
GameText *ja_lesson(GameText *script);           /* a lesson starts */
int ja_code(int letter);                         /* a letter of a message as WriteFieldWindowText is to take it */
int ja_blank(int *letter);                       /* how often what stands for nobody is written */
void ja_insert(uint8_t *text);                   /* a number or a saved name that goes into a message */
#endif
#endif

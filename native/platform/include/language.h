/* language.h: the game's script restored, in the English of 1998, or in Japanese (native/LANGUAGE.md).
 *
 * The fields' files have the restored script. What English says in another way is in field/english.bin of the made
 * data (tools/uncensor.py), and only messages of the fields and the world map differ.
 * tools/japanese.py and japanese_fields.py take the Japanese texts, letters and pictures from the player's own
 * disc into the made data's folder ja. The words of the program change in their own places in the game's data, so
 * whoever draws them does not know of it. What is read from files is read from the other one. The game's thread only. */
#ifndef FF7_LANGUAGE_H
#define FF7_LANGUAGE_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* ---- the player's choice ---- */
enum { LANGUAGE_RESTORED, LANGUAGE_JAPANESE, LANGUAGE_ENGLISH };       /* as ff7.cfg has them */
int  language_there(void);                       /* the Japanese data is there */
int  language_choices(void);                     /* how many there are */
int  language_choice(void);                      /* the one that is wanted */
void language_choose(int language);              /* one that is not there: the restored script */
void language_next(void);                        /* from Restored to English to Japanese */
int  language_wanted(void);                      /* 1: it is Japanese */
void language_start(void);                       /* before anything of the game runs, when its data is in place */
/* The top of a round of the main loop, where nothing of the game is half done: the texts become those of the
 * language that is wanted, as soon as nobody reads what was put together in the other one. */
void language_round(void);

/* ---- for the game ---- */
extern int language_japanese;                    /* 1 while the game's texts are Japanese; part of its state */
extern int language_english;                     /* 1 while the script is the English of 1998; the same */
/* what English says for a message of a field, or of the world map (field -1), where that is not the restored text; or NULL */
const uint8_t *language_script(int field, int message);
/* a file of the made data's folder ja, read once and kept; NULL: it is not there */
const uint8_t *language_file(const char *name, uint32_t *size);

/* A letter of the Japanese font by its place in the table of widths: where it lies in the picture, as parts of the
 * whole. English: nothing changes. */
void language_letter(int letter, float *u, float *v, float *w, float *h);
int  language_digit(void);                       /* the code of the digit 0 */
int  language_space(void);                       /* and of the space */

/* ---- for what the platform draws itself ---- */
/* the words of the platform's own menus and controls in Japanese (UTF-8), or NULL */
const char *language_say(const char *english);
/* UTF-8 in the game's letters: capitals only, what is no letter is left out. Returns the bytes before the 0xFF */
int  language_letters(const char *text, uint8_t *to, int size);
/* the other way: letters of the game, up to 0xFF or `most`, in UTF-8 */
void language_plain(const uint8_t *letters, int most, int japanese, char *to, int size);
const uint8_t *language_widths(int japanese);    /* of the letters: three bits of room before one, five of its width */

#ifdef __cplusplus
}

/* ---- the seams in the game's own files (native/patch) ---- */
enum { FONT_MENU, FONT_BATTLE };
void language_font(int which, int *place, int sprite_kit);       /* the English letters are at `place`: the others, too */
void language_font_free(int which, int *place);
/* pictures with words: a render state was made from that file; it goes (gives the other one, to be freed, or 0); the help
 * page of Fort Condor in the language (the file itself, or another to be freed); a result of the snowboard */
struct GraphicsLoadOptions;
struct GraphicsState;
struct ResultPicture;
void language_picture(int state, const char *file, const GraphicsLoadOptions *like, int smooth, GraphicsState *graphics);
int language_picture_free(int state);
int *language_fort_help(int *file);
const ResultPicture *language_result(int number, const ResultPicture *english);
void language_kernel(void);                      /* the game has just read its texts and the widths */
void language_scene(int scene);                  /* a battle's names are in their places */
void *language_line(void *text);                 /* what an enemy says, where it stands in its script */
void language_message_text(int number);          /* the next message is made of this battle text */
void language_message_made(int number, void *text, void *values);
void *language_message_again(int number);        /* it was made before the language changed: made anew, or 0 */
void language_save_in(int file);                 /* behind the fifteen games of a file: the names in both languages */
void language_save_begins(void);                 /* the names are English until ... */
void language_save_put(int place);               /* ... the game has gone to its place in the file */
void language_save_out(int file);
void language_save_taken(int place);
void language_save_shown(int place);

extern float language_narrow;                     /* menu_draw.cpp: 1, or how wide its letters are for a moment */
int  DrawFittedText(int x, int y, char *text, int room, int colour, int depth);
/* where a column of a battle's commands begins behind the first */
inline int language_command_x(int column) { return !column ? 0 : language_japanese ? column * 100 + 12 : column * 88 + 16; }
/* a word of the port's own in the game's letters: `english` in Japanese, or `letters` as they are */
char *language_words(const char *english, const char *letters);

/* the screen for names: the Japanese one has three pages, nine rows and seven words */
enum { NAME_LETTERS_JA = 6, NAME_ROWS_JA = 9, NAME_LATIN_JA = 5, NAME_TOP_JA = 203, NAME_LINE_JA = 30, NAME_WORDS_JA = 7 };
int  language_name_letter(int page, int column, int row);
const char *language_name_word(int word);
int  language_word_line(int word);               /* the line of the letters it stands beside */
void SetNameLanguage(void);                      /* namemenu.cpp */
#endif
#endif

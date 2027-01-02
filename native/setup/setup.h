/* setup.h: a release's first launch: the game's data made from the player's own copy of the game.
 *
 * A release is the finished game with none of the original's data in it (BARE=1, native/build.sh). The first time it is
 * started it asks for the player's disc images, checks each by MD5, and makes its data folder of them, in its own process:
 *
 *   battle/ field/ kernel/ ... program.bin psx/ ja/
 *                             what the game loads, the same bytes on every system (convert/)
 *   setup.txt                 which data it is, and every file with its size: written last, so a folder without it is not whole
 *   unverified.txt            only in data that did not come out as expected and that the player wanted all the same
 *
 * The discs are not needed after that. The Japanese one can be added later, by itself.
 *
 * Where the folders "saves" and "data" are:
 *   Windows, Linux   beside the program
 *   macOS            in "Final Fantasy VII Data" beside the app: in the app they would break its signature, and an update
 *                    would delete them
 *   iOS, Android     in the app's own storage. The data is left out of backups; the saves are where they always were
 * Where the game's folder cannot be written they are in the system's place for a program's files, until it can be: then
 * both are brought over. That place else has only a note of which copy was played last (last-played.txt), so that a new
 * version in another folder takes its saves and its data. What is copied is copied: nothing is ever taken away from where
 * it was, and saves that others take the place of are kept beside them.
 *
 * The work is here, in portable C. Each system has the screens (setup_macos.m, setup_windows.c, setup_linux.c, setup_ios.m,
 * setup_android.c; setup_null.c has none). Paths are UTF-8, or "fd:12" for a file that is open already. */
#ifndef FF7_SETUP_H
#define FF7_SETUP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SETUP_GAME "Final Fantasy VII"
#define SETUP_ID "Final Fantasy VII"    /* the game's folder among the system's */

/* ---- the player's files ---- */
/* All are needed but the last. They stand as in convert/fc.h. */
enum { SETUP_PC, SETUP_USA1, SETUP_USA2, SETUP_USA3, SETUP_JAPAN, SETUP_FILES };

const char *setup_file_title(int file);
const char *setup_file_adds(int file);          /* what it is for */
const char *setup_file_md5(int file);           /* the one expected */
bool setup_file_needed(int file);

typedef struct SetupCheck {
    bool ok;                                    /* it is the file asked for */
    bool may;                                   /* it is not, but a disc of that kind: the player can try it anyway */
    char md5[33];                               /* its own, as it is; "" if it cannot be read */
    char note[400];                             /* why it is not, or how it was taken */
} SetupCheck;

/* Another image of the PC's disc will do, too, if the same game is on it. It reads all of the file. progress and cancel may
 * be NULL. */
bool setup_check(const char *path, int file, SetupCheck *out, void (*progress)(void *ctx, double fraction), void *ctx,
                 volatile int *cancel);
int setup_file_of(const char *path);            /* which of them a file looks to be by what is in it; -1: none */
/* The lines under a file that was checked: the sum expected, its own, and how it went. */
void setup_check_text(int file, const char *name, const SetupCheck *check, char *out, size_t bytes);

/* ---- where all is ---- */

/* The folders are found, and the saves made ready in them. `beside`: the folder that has or gets "saves" and "data", NULL
 * where there can be none; `system`: the place in the system. */
void setup_begin(const char *beside, const char *system);
void setup_begin_phone(const char *folder);     /* the data's folder is made in it */

const char *setup_folder(void);                 /* the one with "saves" and "data" in it */
const char *setup_saves(void);
const char *setup_data(void);
bool setup_is_beside(void);                     /* it is the game's own folder, not the system's place */
void setup_data_path(const char *name, char *out, size_t bytes);
void setup_playing(void);                       /* the note says that this copy was played last */

/* ---- what is to be done ---- */
enum {
    SETUP_ASK,                                  /* ask for files */
    SETUP_RENEW,                                /* take another copy's data */
    SETUP_READY,                                /* nothing: play */
    SETUP_STUCK                                 /* the saves could not be brought (setup_trouble): not to be played */
};
int setup_look(void);
const char *setup_trouble(void);
bool setup_has(int file);                       /* what it gives is there already: it need not be chosen. Of data that is
                                                 * unverified nothing counts: adding files makes all of it anew */
bool setup_has_all(void);                       /* and so of every one: there is nothing to add */
bool setup_asked_for(void);                     /* the player wanted to add files: the data is whole without them */

/* The player wants to add files: asked at the next start. */
bool setup_want_files(void);
void setup_want_no_files(void);

typedef void (*SetupProgress)(void *ctx, double fraction, const char *status);      /* status NULL: the same as before */

/* The work, on a thread with a stack of SETUP_STACK. `files`: what was chosen, NULL or "" for each that was not, or NULL for
 * SETUP_RENEW. `anyway`: data that is not as expected is taken too, and marked. false, with the reason in `error`, "" if it was
 * cancelled: what was there before is there still. */
#define SETUP_STACK (64u << 20)
bool setup_work(const char *const files[SETUP_FILES], bool anyway, SetupProgress progress, void *ctx, volatile int *cancel,
                char *error, size_t bytes);
bool setup_differs(void);                       /* it failed only as the data is not as expected: `anyway` would take it */

/* ---- what the screens say, the same words everywhere ---- */
#define SETUP_ASK_TITLE   "Your copy of the game"
#define SETUP_ASK_TEXT    "The game's data is copyrighted, so it is not included. It is made once from images of your own discs: the PC " \
                          "release's install disc and the three PlayStation discs. A Japanese disc adds the Japanese texts."
#define SETUP_ADD_TITLE   "Add to your game"
#define SETUP_ADD_TEXT    "Choose what you want to add. What is here already need not be chosen again."
#define SETUP_ANEW_TEXT   "The game's data was made from images that did not match. Choose all of them again to make it anew. What is here " \
                          "stays until that is done."
#define SETUP_LOST_TEXT   "Some of the game's data is damaged, gone or an older version's, and has to be made again from your discs."
#define SETUP_WORK_TITLE  "Setting up " SETUP_GAME
#define SETUP_AGAIN_TITLE "Updating " SETUP_GAME
#define SETUP_DONE_TITLE  SETUP_GAME " is ready"
#define SETUP_DONE_TEXT   "Your disc images are not needed to play. You can archive them or remove them from this device."
#define SETUP_OPEN_TEXT   "Keep the app open until this is done. It takes a few minutes."
#define SETUP_FAIL_TITLE  "The setup did not finish"
#define SETUP_ANYWAY      "Continue Anyway"
#define SETUP_STUCK_TITLE "Your saved games are elsewhere"
#define SETUP_KEYS_TEXT   "The arrow keys move, Z is OK, X is Cancel, S opens the menu, A is Switch and Space is Start; a controller works as " \
                          "it is plugged in. Escape, or a controller's menu button, opens the pause menu, where the language and every " \
                          "key and button can be changed."
const char *setup_ask_title(void);
const char *setup_ask_text(void);
const char *setup_more_text(void);              /* what can be added later, "" if nothing */
void setup_saves_text(char *out, size_t bytes); /* where the saves are, and that they go with the game's folder */

/* ---- the start of the program (setup_start.c; on Android the activities have the screens) ---- */

/* Before the host's: false if the program is to end, with its status. A start with everything in place shows nothing.
 * For tests and scripts, without a window: --setup, with --file FILE for each, and --anyway for files that do not match. */
bool setup_start(int argc, char **argv, int *status);
bool setup_told_anyway(void);                   /* --anyway was given */

/* Each system's: its folders, and its screens, which do the work: true to play. They run on the thread of the windows. */
bool setup_host_beside(char *out, size_t bytes);
bool setup_host_system(char *out, size_t bytes);
bool setup_host_screens(int todo);
void setup_host_playing(void);                  /* what is left to do before the game starts */

/* A thread with a stack of SETUP_STACK; with `wait` it is over when this returns. */
bool setup_thread(void (*work)(void *ctx), void *ctx, bool wait);

/* A page of the screens: which files are chosen, and whether that is enough to go on. */
typedef struct SetupChoice {
    bool chosen[SETUP_FILES], checking[SETUP_FILES];
    bool anyway[SETUP_FILES];                   /* it does not match, and the player wants it all the same */
    SetupCheck check[SETUP_FILES];
} SetupChoice;
bool setup_can_go(const SetupChoice *choice);
bool setup_takes(const SetupChoice *choice, int file);      /* the work is to be given it */
bool setup_any_anyway(const SetupChoice *choice);           /* ... and is to be done `anyway` */

/* Before the work, the questions about files that do not match, from 0 to SETUP_DOUBTS - 1: the needed ones, and the Japanese
 * one, which can be left out. false: there is no such question. The answer says whether to go on, to the next or to the work. */
#define SETUP_DOUBTS 2
typedef struct SetupDoubt { const char *title, *yes, *no; char text[1200]; } SetupDoubt;
bool setup_doubt(const SetupChoice *choice, int n, SetupDoubt *out);
bool setup_answer(SetupChoice *choice, int n, bool yes);
#define SETUP_HERE_TEXT "\xE2\x9C\x93 Here already"

#endif

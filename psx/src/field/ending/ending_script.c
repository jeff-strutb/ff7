/* The script of the opening and the ending. An order is one 16-bit number, and so is each of its values. A table names the
 * routine of each order. A routine that gives 0 has not finished: it is called again in the next picture, from the
 * same place in the script. The orders for figures and stars stand in files of their own. */
#include "ff7.h"
#include "ending.h"

#define DISC_IS_FREE 0
#define DISC_PLAYS_MOVIE 8

/* What the kernel knows of the movie that plays. */
typedef struct {
    u8 unk00[8];
    u32 picture;
} MovieState;

extern MovieState *movie_frame_head;
extern s32 script_files[];                /* pairs: the first sector of a file and its size */
extern s32 script_wait;
extern s32 (*script_orders[])(void);
extern void *movie_buffer;

s32 DiscRead(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscReadPacked(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscGetState(void);
void UnpackBegin(void *from, void *to);
s32 UnpackPart(void);
s32 MovieStart(void *to, s32 movie);

/*
 * @routine ending 800A1E20 ScriptStep
 * WHAT IT DOES: Runs the script for one picture.
 * HOW: Calls the routine of the order. When it has not finished, the script goes back to the order. An order can ask for
 *      the next one to run in the same picture.
 * Entry: nothing. Exit: the place in the script, and whether the next order is called for the first time.
 */
void ScriptStep(void)
{
    s16 *order;

    do {
        order = ending_script_next;
        order_goes_on = 0;
        if (!script_orders[*ending_script_next++]()) {
            ending_script_next = order;
            order_is_new = 0;
        } else {
            order_is_new = 1;
        }
    } while (order_goes_on);
}

/*
 * @routine ending 800A1ED4 ScriptSet
 * WHAT IT DOES: Sets the script.
 * HOW: Only keeps the place.
 * Entry: the script. Exit: nothing.
 */
void ScriptSet(s16 *script)
{
    ending_script_next = script;
}

/*
 * @routine ending 800A1EE4 ScriptEnd
 * WHAT IT DOES: Script order 0: the script stays here for good.
 * HOW: Never says that it has finished.
 * Entry: nothing. Exit: 0.
 */
s32 ScriptEnd(void)
{
    return 0;
}

/*
 * @routine ending 800A1EEC ScriptReadFile
 * WHAT IT DOES: Script order 1: starts to read a file.
 * HOW: The table gives its sector and size.
 * Entry: in the script the number of the file. Exit: 1, the script goes on while the disc reads.
 */
s32 ScriptReadFile(void)
{
    s32 file;

    file = *ending_script_next++;
    DiscRead(script_files[file * 2], script_files[file * 2 + 1], (void *)READ_BUFFER, 0);
    return 1;
}

/*
 * @routine ending 800A1F48 ScriptReadPackedFile
 * WHAT IT DOES: Script order 2: starts to read a packed file.
 * HOW: The kernel unpacks it while it reads.
 * Entry: in the script the number of the file. Exit: 1, the script goes on while the disc reads.
 */
s32 ScriptReadPackedFile(void)
{
    s32 file;

    file = *ending_script_next++;
    DiscReadPacked(script_files[file * 2], script_files[file * 2 + 1], (void *)READ_BUFFER, 0);
    return 1;
}

/*
 * @routine ending 800A1FA4 ScriptWaitForFile
 * WHAT IT DOES: Script order 3: waits until the file is read.
 * HOW: Asks for the state of the disc.
 * Entry: nothing. Exit: 1 when the disc has nothing to do.
 */
s32 ScriptWaitForFile(void)
{
    return DiscGetState() == DISC_IS_FREE;
}

/*
 * @routine ending 800A1FC8 ScriptLoadPicture
 * WHAT IT DOES: Script order 4: puts a picture of the file that was read into video memory.
 * HOW: The picture says itself where it goes.
 * Entry: in the script the entry of the file. Exit: 1, the script goes on.
 */
s32 ScriptLoadPicture(void)
{
    s16 page;
    s16 clut;

    ScreenPictureLoad(FileFindEntry((void *)READ_BUFFER, *ending_script_next++), &page, &clut);
    return 1;
}

/*
 * @routine ending 800A2014 ScriptUnpackPicture
 * WHAT IT DOES: Script order 5: unpacks a picture of the file that was read and puts it into video memory.
 * HOW: The first call starts the unpacking, each call does a part of it.
 * Entry: in the script the entry of the file. Exit: 1 when the picture is there.
 */
s32 ScriptUnpackPicture(void)
{
    s16 page;
    s16 clut;
    s32 entry;

    entry = *ending_script_next++;
    if (order_is_new) {
        UnpackBegin(FileFindEntry((void *)READ_BUFFER, entry), (void *)UNPACK_BUFFER);
    }
    if (UnpackPart()) {
        return 0;
    }
    ScreenPictureLoad((u32 *)UNPACK_BUFFER, &page, &clut);
    return 1;
}

/*
 * @routine ending 800A208C ScriptStartMovie
 * WHAT IT DOES: Script order 6: starts a movie.
 * HOW: The kernel plays it and needs memory of its own.
 * Entry: in the script the number of the movie. Exit: 1, the script goes on.
 */
s32 ScriptStartMovie(void)
{
    movie_buffer = (void *)MOVIE_BUFFER;
    MovieStart((void *)MOVIE_BUFFER, *ending_script_next++);
    return 1;
}

/*
 * @routine ending 800A20D4 ScriptWaitForMovie
 * WHAT IT DOES: Script order 7: waits until the movie ends.
 * HOW: Asks for the state of the disc.
 * Entry: nothing. Exit: 1 when the disc has nothing to do.
 */
s32 ScriptWaitForMovie(void)
{
    return DiscGetState() == DISC_IS_FREE;
}

/*
 * @routine ending 800A20F8 ScriptSetScreen
 * WHAT IT DOES: Script order 8: sets up the screen anew.
 * HOW: Changes over to the next picture once.
 * Entry: in the script the width, the height, the distance of the view and the colour behind everything.
 * Exit: 1, the script goes on; the screen is off.
 */
s32 ScriptSetScreen(void)
{
    RECT unused;

    ScreenSet(*ending_script_next++, *ending_script_next++, *ending_script_next++, *ending_script_next++, *ending_script_next++, *ending_script_next++);
    ScreenShowNext(0);
    return 1;
}

/*
 * @routine ending 800A2190 ScriptSwitchScreen
 * WHAT IT DOES: Script order 9: switches the screen on or off.
 * HOW: Hands the value to the library.
 * Entry: in the script 1 for on. Exit: 1, the script goes on.
 */
s32 ScriptSwitchScreen(void)
{
    SetDispMask(*ending_script_next++);
    return 1;
}

/*
 * @routine ending 800A21CC ScriptWait
 * WHAT IT DOES: Script order 10: waits a number of pictures.
 * HOW: The first call takes the number, each call counts down.
 * Entry: in the script the number. Exit: 1 when the time is over.
 */
s32 ScriptWait(void)
{
    if (order_is_new) {
        script_wait = *ending_script_next++;
    } else {
        ending_script_next++;
    }
    return --script_wait == 0;
}

/*
 * @routine ending 800A2248 ScriptStopFigures
 * WHAT IT DOES: Script order 12: ends the task of the figures.
 * HOW: Looks for it by its kind and takes it out of the list.
 * Entry: nothing. Exit: 1, the script goes on.
 */
s32 ScriptStopFigures(void)
{
    TaskRemove(TaskFind(KIND_FIGURES));
    return 1;
}

/*
 * @routine ending 800A2274 ScriptGoBack
 * WHAT IT DOES: Script order 14: goes back in the script.
 * HOW: Counts from the order itself, which is one more than from its value.
 * Entry: in the script how many numbers. Exit: 1, the script goes on there.
 */
s32 ScriptGoBack(void)
{
    s32 back;

    back = *ending_script_next + 1;
    ending_script_next -= back;
    return 1;
}

/*
 * @routine ending 800A22A4 ScriptSetPictureTime
 * WHAT IT DOES: Script order 16: sets how long each picture is shown.
 * HOW: The value goes to the library's wait: 2 is 30 pictures a second.
 * Entry: in the script the number of screen times. Exit: 1, the script goes on.
 */
s32 ScriptSetPictureTime(void)
{
    picture_time = *ending_script_next++;
    return 1;
}

/*
 * @routine ending 800A22D4 ScriptStop
 * WHAT IT DOES: Script order 19: ends the script, which begins again then.
 * HOW: Clears a word that the main loop reads.
 * Entry: nothing. Exit: 1.
 */
s32 ScriptStop(void)
{
    script_runs = 0;
    return 1;
}

/*
 * @routine ending 800A22E4 ScriptRemoveFigure
 * WHAT IT DOES: Script order 22: takes a figure away.
 * HOW: Clears its flags.
 * Entry: in the script the figure. Exit: 1, the script goes on.
 */
s32 ScriptRemoveFigure(void)
{
    s32 figure;

    figure = *ending_script_next++;
    figures[figure].flags = 0;
    return 1;
}

/*
 * @routine ending 800A2328 ScriptPlayMusic
 * WHAT IT DOES: Script order 24: plays a piece of music from the file that was read.
 * HOW: Hands its address to the sound driver.
 * Entry: in the script the entry of the file. Exit: 1, the script goes on.
 */
s32 ScriptPlayMusic(void)
{
    sound_command = SOUND_MUSIC;
    sound_first_value = (s32)FileFindEntry((void *)READ_BUFFER, *ending_script_next++);
    RunSoundCommand();
    return 1;
}

/*
 * @routine ending 800A2380 ScriptSoundCommand
 * WHAT IT DOES: Script order 26: gives the sound driver a command.
 * HOW: The three numbers go to it as they are.
 * Entry: in the script the command and its two values. Exit: 1, the script goes on.
 */
s32 ScriptSoundCommand(void)
{
    sound_command = *ending_script_next++;
    sound_first_value = *ending_script_next++;
    sound_second_value = *ending_script_next++;
    RunSoundCommand();
    return 1;
}

/*
 * @routine ending 800A23F8 ScriptWaitForMovieStart
 * WHAT IT DOES: Script order 25: waits until a movie has begun to play.
 * HOW: Asks for the state of the disc: 8 once the first picture of the movie has been read.
 * Entry: nothing. Exit: 1 when it is so.
 */
s32 ScriptWaitForMovieStart(void)
{
    return DiscGetState() == DISC_PLAYS_MOVIE;
}

/*
 * @routine ending 800A2420 ScriptWaitForMoviePicture
 * WHAT IT DOES: Script order 27: waits for a picture of the movie.
 * HOW: The kernel counts the pictures it has shown.
 * Entry: in the script the number of the picture. Exit: 1 when the movie has come that far.
 */
s32 ScriptWaitForMoviePicture(void)
{
    s32 picture;

    picture = *ending_script_next++;
    return movie_frame_head->picture >= picture;
}

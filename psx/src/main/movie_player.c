/* The movie player. A picture comes from the disc in sectors, the processor unpacks it to codes, the picture chip
 * turns those into strips, and each strip is copied to the video memory. */
#include "sound_driver.h"
#include "disc_reader.h"
#include "packed_files.h"
#include "movie_player.h"

/*
 * @routine main 80034F5C MovieTableRead
 * WHAT IT DOES: Reads the table of the movies of the disc.
 * HOW: Tries until the disc has the file and it is read without an error.
 * Entry: nothing. Exit: the table in movie_table.
 */
void MovieTableRead(void)
{
    s32 result;
    DiscFile file;

    do {
        while (CdSearchFile(&file, "\\MINT\\MOVIE_ID.BIN;1") == 0)
            ;
        CdControlB(CD_SET_PLACE, &file, 0);
        CdRead(1, movie_table, CD_DOUBLE_SPEED);
        while ((result = CdReadSync(1, 0)) > 0)
            ;
    } while (result != 0);
}

/*
 * @routine main 80034FC8 MovieStart
 * WHAT IT DOES: Starts a movie.
 * HOW: Sets the disc's own sound to its full volume, but less for two movies of the first disc: 38 is
 *      silent and 49 is soft. A movie from the disc gets a ring of sectors, and the head moves to its
 *      start. A short one is read as a whole.
 * Entry: the memory the movie may use, its number in the table. Exit: the first address behind what it
 *      uses; 0 when the reader is busy or there is no such movie.
 */
void *MovieStart(u8 *to, s32 movie)
{
    if (disc_reader->state != DISC_FREE) {
        return 0;
    }
    sound_command->args[0] = 30;
    sound_command->args[1] = 0x7FFF;
    if (disc_reader->disc == 1) {
        if (movie == 38) {
            sound_command->args[1] = 0;
        } else if (movie == 49) {
            sound_command->args[1] = 0x1800;
        }
    }
    sound_command->number = 201;
    RunSoundCommand();
    DecDCTReset(1);
    movie_player.current = 0;
    movie_player.is24Bit = 0;
    movie_player.isOver = 0;
    movie_player.kind = movie_table[movie].kind;
    movie_first_head->id = 0;
    movie_first_head->w = 320;
    movie_first_head->h = 224;
    movie_frame_head = movie_first_head;
    movie_strips_done = 0;
    movie_first_head->type = 0;
    movie_first_head->sector = 0;
    movie_first_head->sectors = 0;
    movie_first_head->size = 0;
    movie_first_head->codeCountAndMark = 0;
    movie_first_head->scaleAndVersion = 0;
    movie_first_head->frame = 0;
    movie_file_frame = 1;
    movie_last_frame = 0;
    switch (movie_player.kind) {
    case MOVIE_NONE:
        return 0;
    case MOVIE_FROM_DISC:
        movie_player.x = movie_table[movie].x;
        movie_player.y = movie_table[movie].y;
        movie_player.frames = movie_table[movie].frames;
        movie_player.codes[0] = (u32 *)to;
        to += 0x19B00;
        movie_player.codes[1] = (u32 *)to;
        to += 0x19B00;
        movie_player.pixels = (u32 *)to;
        to += 0x2D00;
        movie_player.w = 320;
        movie_player.h = 224;
        StSetRing(to, RING_SECTORS);
        to += RING_BYTES;
        movie_kept_head_pointer = movie_kept_head;
        DecDCToutCallback(MovieStripDone);
        StSetStream(1, 0, -1, 0, 0);
        DiscSeek(movie_table[movie].sector, MovieArrived);
        DiscSetVolume(movie_table[movie].w, 0, movie_table[movie].h, 0);
        movie_from_memory = 0;
        movie_from_memory_too = 0;
        break;
    case MOVIE_ENDLESS:
    case MOVIE_ONCE:
        movie_player.x = movie_table[movie].x;
        movie_player.y = movie_table[movie].y;
        movie_player.frames = movie_table[movie].frames;
        movie_player.w = movie_table[movie].w;
        movie_player.h = movie_table[movie].h;
        movie_file = to;
        to += (u32)(movie_table[movie].size + 3) / 4 * 4;
        movie_player.codes[0] = (u32 *)to;
        to += 0xC800;
        movie_player.codes[1] = (u32 *)to;
        to += 0xC800;
        movie_player.pixels = (u32 *)to;
        to += 0x1C00;
        DecDCToutCallback(MovieStripDoneMemory);
        DiscSetVolume(255, 0, 255, 0);
        StSetStream(0, 0, -1, 0, 0);
        DiscRead(movie_table[movie].sector, movie_table[movie].size, movie_file, MovieArrived);
        movie_from_memory = 1;
        movie_from_memory_too = 1;
        break;
    }
    return to;
}

/*
 * @routine main 80035430 MovieStepWait
 * WHAT IT DOES: A step of the reader: waits until enough of a movie is there to show it.
 * HOW: A movie from the disc needs eight sectors in the ring; one in memory is ready at once.
 * Entry: nothing. Exit: the state; the screen shows 16 bits a point.
 */
void MovieStepWait(void)
{
    s16 freeSectors;
    s16 usedSectors;

    if (disc_reader->state == DISC_MOVIE_WAIT) {
        if (movie_player.kind == MOVIE_FROM_DISC) {
            StRingStatus(&freeSectors, &usedSectors);
            if (usedSectors < 8) {
                return;
            }
        }
        disc_reader->state = DISC_MOVIE_READY;
        shown_display->isrgb24 = 0;
        movie_colours_change = 0;
        movie_colours_next = 0;
        movie_colours_now = 0;
        movie_player.is24Bit = 0;
    }
}

/*
 * @routine main 800354CC MoviePlay
 * WHAT IT DOES: Lets a movie that is ready begin to play.
 * HOW: Unpacks the first picture. A change of the kind of colours is taken over one picture later, when the
 *      picture is on the screen.
 * Entry: nothing. Exit: the state of the reader; 0 when no picture came.
 */
s32 MoviePlay(void)
{
    u32 left;
    u32 *frame;
    s32 colours;

    if (disc_reader->state == DISC_MOVIE_READY) {
        if (movie_player.kind == MOVIE_FROM_DISC) {
            left = PATIENCE;
            while ((frame = MovieNextFrame()) == 0) {
                if (--left == 0) {
                    return 0;
                }
            }
            for (left = 0; left < 10; left++) {
                movie_kept_head[left] = *frame++;
            }
            if (movie_colours_change != 0) {
                movie_colours_change = 0;
                movie_player.is24Bit = movie_colours_next;
            } else {
                colours = movie_kept_colours;
                if (movie_colours_now != colours) {
                    movie_colours_now = colours;
                    movie_colours_next = colours;
                    movie_colours_change = 1;
                }
            }
            DecDCTvlc(frame, movie_player.codes[movie_player.current]);
            StFreeRing(frame);
        } else {
            DecDCTvlc(FileFindEntry(movie_file, 0), movie_player.codes[movie_player.current]);
        }
        disc_reader->state = DISC_MOVIE_PLAYS;
        movie_sound_fades = 0;
    }
    return disc_reader->state;
}

/*
 * @routine main 80035658 MovieStop
 * WHAT IT DOES: Stops a movie.
 * HOW: Has the drive pause and takes the calls of the libraries off. If the screen shows 24 bits a point,
 *      the picture is made black, so that nothing wrong is seen when the screen changes back.
 * Entry: nothing. Exit: the reader is free. Without a movie nothing happens.
 */
__inline__ void MovieStop(void)
{
    RECT area;

    switch (disc_reader->state) {
    case DISC_MOVIE_PLAYS:
    case DISC_MOVIE_WAIT:
    case DISC_MOVIE_READY:
        CdControl(CD_PAUSE, 0, 0);
        if (movie_player.kind == MOVIE_FROM_DISC) {
            StUnSetRing();
        }
        DecDCToutCallback(0);
        disc_reader->state = DISC_FREE;
        movie_from_memory = 0;
        movie_from_memory_too = 0;
        if (shown_display->isrgb24) {
            area.x = 0;
            area.y = 0;
            area.w = shown_scene_area->clip.w * 3 / 2;
            area.h = 480;
            ClearImage(&area, 0, 0, 0);
            DrawSync(0);
        }
        break;
    }
}

/*
 * @routine main 80035744 MovieStepPlay
 * WHAT IT DOES: A step of the reader: shows one picture of a movie.
 * HOW: The picture that was unpacked last goes to the picture chip, which hands it back strip by strip, and
 *      the next one is unpacked meanwhile. If no sector comes the head goes back to the last good place.
 *      Fifteen pictures before the end the sound fades out. A movie in memory starts over or ends.
 * Entry: nothing. Exit: the picture in the video memory; the state.
 */
void MovieStepPlay(void)
{
    u8 place[8];

    shown_display->isrgb24 = movie_colours_next;
    movie_player.left = shown_scene_area->clip.x;
    movie_player.top = shown_scene_area->clip.y;
    movie_player.right = shown_scene_area->clip.x + movie_player.w;
    movie_player.bottom = shown_scene_area->clip.y + movie_player.h;
    movie_player.strip.x = movie_player.left + movie_player.x;
    movie_player.strip.y = movie_player.top + movie_player.y;
    movie_player.strip.h = movie_player.h;
    if (movie_player.is24Bit == 0) {
        movie_player.strip.w = STRIP_WIDTH;
    } else {
        movie_player.strip.w = STRIP_WIDTH * 3 / 2;
        movie_player.right = movie_player.right * 3 / 2;
    }
    switch (movie_player.kind) {
    case MOVIE_FROM_DISC:
        DecDCTin(movie_player.codes[movie_player.current], movie_player.is24Bit);
        DecDCTout(movie_player.pixels, movie_player.strip.w * movie_player.strip.h / 2);
        while (MovieUnpackNext() == 0) {
            StSetMask(1, StGetBackloc(place), -1);
            MovieReadOn(place);
        }
        MovieWaitStrips();
        if (movie_player.isOver == 1) {
            MovieStop();
        }
        if (movie_sound_fades == 0 && movie_frame_head->frame >= movie_player.frames - 15) {
            sound_command->number = 201;
            sound_command->args[0] = 30;
            sound_command->args[1] = 0;
            RunSoundCommand();
            movie_sound_fades = 1;
        }
        break;
    case MOVIE_ENDLESS:
        DecDCTin(movie_player.codes[movie_player.current], 2);
        DecDCTout(movie_player.pixels, movie_player.strip.w * movie_player.strip.h / 2);
        movie_player.current = movie_player.current == 0;
        DecDCTvlc(FileFindEntry(movie_file, movie_file_frame), movie_player.codes[movie_player.current]);
        if (movie_file_frame++ >= movie_player.frames) {
            movie_file_frame = 0;
        }
        MovieWaitStrips();
        break;
    case MOVIE_ONCE:
        DecDCTin(movie_player.codes[movie_player.current], 2);
        DecDCTout(movie_player.pixels, movie_player.strip.w * movie_player.strip.h / 2);
        movie_player.current = movie_player.current == 0;
        DecDCTvlc(FileFindEntry(movie_file, movie_file_frame), movie_player.codes[movie_player.current]);
        if (movie_file_frame++ >= movie_player.frames) {
            MovieStop();
        }
        MovieWaitStrips();
        break;
    }
}

/*
 * @routine main 80035CF0 MovieReadOn
 * WHAT IT DOES: Reads a movie on from a place on the disc.
 * HOW: Sets the place and the double speed, each until the drive takes it, and starts again if the library
 *      refuses.
 * Entry: the place on the disc. Exit: the sectors come in again.
 */
void MovieReadOn(void *place)
{
    u8 mode;

    mode = CD_DOUBLE_SPEED;
    do {
        while (CdControl(CD_SET_PLACE, place, 0) == 0)
            ;
        while (CdControl(CD_SET_MODE, &mode, 0) == 0)
            ;
        VSync(3);
    } while (CdRead2(STREAM_MODE) == 0);
}

/*
 * @routine main 80035D64 MovieArrived
 * WHAT IT DOES: Goes on with a movie when its start is reached or it is read.
 * HOW: The reader calls it at the end of the seek or of the file. A movie from the disc begins to come in.
 * Entry: nothing. Exit: the reader waits for enough of the movie.
 */
void MovieArrived(void)
{
    disc_reader->state = DISC_MOVIE_WAIT;
    if (movie_player.kind == MOVIE_FROM_DISC) {
        while (CdRead2(STREAM_MODE) == 0) {
            while (CdControl(CD_SET_PLACE, &disc_reader->place, 0) == 0)
                ;
        }
    }
}

/*
 * @routine main 80035DC8 MovieNextFrame
 * WHAT IT DOES: Takes the next picture from the ring of sectors.
 * HOW: Marks the end of the movie, which is the last picture or one with a number that is not higher than
 *      the last. When the size of the pictures changes, the edges change too.
 * Entry: nothing. Exit: the picture, or 0 when none came.
 */
u32 *MovieNextFrame(void)
{
    u32 left;
    u32 *frame;

    left = PATIENCE;
    while (StGetNext(&frame, &movie_frame_head) != 0) {
        if (--left == 0) {
            return 0;
        }
    }
    if (movie_frame_head->frame >= movie_player.frames) {
        movie_player.isOver = 1;
    }
    if (movie_last_frame >= movie_frame_head->frame) {
        movie_player.isOver = 1;
    }
    if (movie_player.w != movie_frame_head->w || movie_player.h != movie_frame_head->h) {
        movie_player.w = movie_frame_head->w;
        movie_player.h = movie_frame_head->h;
        if (movie_player.is24Bit == 0) {
            movie_player.right = movie_player.w;
            movie_player.strip.h = movie_player.bottom = movie_player.h;
        } else {
            movie_player.right = movie_player.w * 3 >> 1;
            movie_player.strip.h = movie_player.bottom = movie_player.h;
        }
    }
    movie_last_frame = movie_frame_head->frame;
    return frame;
}

/*
 * @routine main 80035F14 MovieUnpackNext
 * WHAT IT DOES: Unpacks the next picture of a movie from the disc.
 * HOW: Into the buffer that does not play. A change of the kind of colours is taken over one picture later.
 * Entry: nothing. Exit: 1, or 0 when no picture came.
 */
s32 MovieUnpackNext(void)
{
    u32 left;
    u32 *frame;
    s32 colours;

    left = PATIENCE;
    while ((frame = MovieNextFrame()) == 0) {
        if (--left == 0) {
            return 0;
        }
    }
    for (left = 0; left < 10; left++) {
        movie_kept_head[left] = *frame++;
    }
    if (movie_colours_change != 0) {
        movie_colours_change = 0;
        movie_player.is24Bit = movie_colours_next;
    } else {
        colours = movie_kept_colours;
        if (movie_colours_now != colours) {
            movie_colours_now = colours;
            movie_colours_next = colours;
            movie_colours_change = 1;
        }
    }
    movie_player.current = movie_player.current == 0;
    DecDCTvlc(frame, movie_player.codes[movie_player.current]);
    StFreeRing(frame);
    return 1;
}

/*
 * @routine main 80036038 MovieStripDone
 * WHAT IT DOES: Puts a strip of a picture into the video memory and has the picture chip make the next one.
 * HOW: The library calls it when a strip is done. A sector that came in the meantime is dealt with first.
 * Entry: nothing. Exit: the strip; movie_strips_done is 1 behind the last one.
 */
void MovieStripDone(void)
{
    if (movie_sector_waits != 0) {
        StCdInterrupt();
        movie_sector_waits = 0;
    }
    LoadImage(&movie_player.strip, movie_player.pixels);
    movie_player.strip.x += movie_player.strip.w;
    if (movie_player.strip.x < movie_player.right) {
        DecDCTout(movie_player.pixels, movie_player.strip.w * movie_player.strip.h / 2);
    } else {
        movie_strips_done = 1;
    }
}

/*
 * @routine main 80036100 MovieWaitStrips
 * WHAT IT DOES: Waits until all strips of a picture are done.
 * HOW: Only while a movie plays. After a long time it gives the picture up and starts at its first strip
 *      again.
 * Entry: nothing. Exit: the mark is taken off again.
 */
void MovieWaitStrips(void)
{
    s32 left;

    if (disc_reader->state == DISC_MOVIE_PLAYS) {
        left = PATIENCE;
        while (movie_strips_done == 0) {
            if (--left == 0) {
                movie_strips_done = 1;
                movie_player.strip.x = movie_player.left + movie_player.x;
                movie_player.strip.y = movie_player.top + movie_player.y;
            }
        }
        movie_strips_done = 0;
    }
}

/*
 * @routine main 80036190 MovieStripDoneMemory
 * WHAT IT DOES: Puts a strip of a picture into the video memory, for a movie that plays from memory.
 * HOW: As MovieStripDone, but no sectors come in.
 * Entry: nothing. Exit: the strip; movie_strips_done is 1 behind the last one.
 */
void MovieStripDoneMemory(void)
{
    LoadImage(&movie_player.strip, movie_player.pixels);
    movie_player.strip.x += movie_player.strip.w;
    if (movie_player.strip.x < movie_player.right) {
        DecDCTout(movie_player.pixels, movie_player.strip.w * movie_player.strip.h / 2);
    } else {
        movie_strips_done = 1;
    }
}

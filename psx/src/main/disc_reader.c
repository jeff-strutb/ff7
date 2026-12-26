/* The disc reader. Files are read a step at a time: the game calls DiscStep once a picture, which calls the
 * routine of the reader's state, until the state is 0. */
#include "sound_driver.h"
#include "disc_reader.h"
#include "packed_files.h"

/*
 * @routine main 80033B70 DiscStart
 * WHAT IT DOES: Starts the disc drive and finds out which disc is in it.
 * HOW: Tries until the drive answers, sets it to double speed, reads the number of the disc and the table
 *      of its movies.
 * Entry: nothing. Exit: the reader is free and disc_reader knows the disc.
 */
void DiscStart(void)
{
    while (CdInit() == 0)
        ;
    disc_reader->state = DISC_FREE;
    CdSetDebug(0);
    MovieDecoderReset();
    CdControlB(CD_SET_MODE, (void *)CD_DOUBLE_SPEED, 0);
    VSync(3);
    disc_reader->disc = DiscReadNumber();
    MovieTableRead();
}

/*
 * @routine main 80033BE0 DiscReset
 * WHAT IT DOES: Stops whatever the disc drive does and resets it.
 * HOW: Breaks off the reading, waits until the reader is free, then clears the drive.
 * Entry: nothing. Exit: the reader is free.
 */
void DiscReset(void)
{
    DiscStop();
    while (DiscStep() != 0)
        ;
    CdFlush();
    CdReset(0);
}

/*
 * @routine main 80033C20 DiscSetVolume
 * WHAT IT DOES: Sets how loud the disc's own sound is on each side.
 * HOW: In stereo the four values go to the drive as they are. In mono each side gives half to both
 *      speakers. In the Japanese release mono gives the whole left side to both speakers and drops the right one.
 * Entry: left and right, and how much of each goes to the other side. Exit: the drive.
 */
void DiscSetVolume(s32 left, s32 leftToRight, s32 right, s32 rightToLeft)
{
#ifndef JAPAN
    s32 half;
#endif

    if (music_player->outputMode & OUTPUT_STEREO) {
        disc_volume_sides.left = left;
        disc_volume_sides.leftToRight = leftToRight;
        disc_volume_sides.right = right;
        disc_volume_sides.rightToLeft = rightToLeft;
    } else {
#ifdef JAPAN
        disc_volume_sides.left = left;
        disc_volume_sides.leftToRight = left;
        disc_volume_sides.right = 0;
        disc_volume_sides.rightToLeft = 0;
#else
        half = left / 2;
        disc_volume_sides.left = half;
        disc_volume_sides.leftToRight = half;
        half = right / 2;
        disc_volume_sides.right = half;
        disc_volume_sides.rightToLeft = half;
#endif
    }
    CdMix(&disc_volume_sides);
}

/*
 * @routine main 80033CB8 DiscBegin
 * WHAT IT DOES: Gives the reader something new to do.
 * HOW: Waits until it is free. A movie that runs is stopped, and music that plays from the disc is paused.
 * Entry: the first state, the sector on the disc, the size in bytes, where it goes to and what is called at
 *      the end. Exit: disc_reader.
 */
void DiscBegin(s32 state, s32 sector, u32 size, void *to, void (*done)(void))
{
    s32 now;

    do {
        now = DiscStep();
        switch (now) {
        case DISC_MOVIE_PLAYS:
        case DISC_MOVIE_WAIT:
        case DISC_MOVIE_READY:
            MovieStop();
            break;
        case DISC_IDLE_MUSIC:
            CdControl(CD_PAUSE, 0, 0);
            break;
        }
    } while (now != DISC_FREE);
    CdIntToPos(sector, &disc_reader->place);
    disc_reader->sectors = (size + SECTOR_SIZE - 1) >> 11;
    disc_reader->buffer = to;
    disc_reader->done = done;
    disc_reader->state = state;
}

/*
 * @routine main 80033DAC DiscSeek
 * WHAT IT DOES: Has the head move to a sector.
 * HOW: Only starts it. The reader goes on with each call of DiscStep.
 * Entry: the sector, what is called at the end. Exit: 0.
 */
s32 DiscSeek(s32 sector, void (*done)(void))
{
    DiscBegin(DISC_SEEK, sector, 0, 0, done);
    return 0;
}

/*
 * @routine main 80033DE4 DiscSetPlace
 * WHAT IT DOES: Tells the drive a sector and does not wait.
 * HOW: Sends the command until the drive takes it. Nothing is known to reach it.
 * Entry: the sector. Exit: 0.
 */
s32 DiscSetPlace(s32 sector)
{
    DiscBegin(DISC_FREE, sector, 0, 0, 0);
    while (CdControl(CD_SET_PLACE, &disc_reader->place, 0) == 0)
        ;
    return 0;
}

/*
 * @routine main 80033E34 DiscRead
 * WHAT IT DOES: Starts to read a file.
 * HOW: The reader goes on with each call of DiscStep, which gives 0 when the file is there.
 * Entry: the sector, the size in bytes, where it goes to, what is called at the end. Exit: 0.
 */
s32 DiscRead(s32 sector, u32 size, void *to, void (*done)(void))
{
    DiscBegin(DISC_READ, sector, size, to, done);
    return 0;
}

/*
 * @routine main 80033E74 DiscReadPacked
 * WHAT IT DOES: Starts to read a packed file, which is unpacked as it comes in.
 * HOW: Reads nine sectors at a time into packed_part, and the unpacking goes on with each part.
 * Entry: the sector, the packed size in bytes, where the unpacked file goes to, what is called at the end.
 *      Exit: 0.
 */
s32 DiscReadPacked(s32 sector, u32 size, void *to, void (*done)(void))
{
    DiscBegin(DISC_UNPACK, sector, size, to, done);
    packed_sector[0] = sector;
    UnpackBegin(packed_part, to);
    return 0;
}

/*
 * @routine main 80033EDC DiscSeekWait
 * WHAT IT DOES: Has the head move to a sector and waits for it.
 * HOW: One step a picture. Nothing is known to reach it.
 * Entry: the sector, what is called at the end. Exit: 0.
 */
s32 DiscSeekWait(s32 sector, void (*done)(void))
{
    while (DiscSeek(sector, done) != 0)
        ;
    while (DiscStep() != 0) {
        VSync(0);
    }
    return 0;
}

/*
 * @routine main 80033F40 DiscReadWait
 * WHAT IT DOES: Reads a file and waits for it.
 * HOW: One step a picture.
 * Entry: as DiscRead. Exit: 0, the file is there.
 */
s32 DiscReadWait(s32 sector, u32 size, void *to, void (*done)(void))
{
    while (DiscRead(sector, size, to, done) != 0)
        ;
    while (DiscStep() != 0) {
        VSync(0);
    }
    return 0;
}

/*
 * @routine main 80033FC4 DiscReadPackedWait
 * WHAT IT DOES: Reads a packed file and waits for it.
 * HOW: One step a picture.
 * Entry: as DiscReadPacked. Exit: 0, the file is there and unpacked.
 */
s32 DiscReadPackedWait(s32 sector, u32 size, void *to, void (*done)(void))
{
    while (DiscReadPacked(sector, size, to, done) != 0)
        ;
    while (DiscStep() != 0) {
        VSync(0);
    }
    return 0;
}

/*
 * @routine main 80034048 DiscBreakOff
 * WHAT IT DOES: Breaks off what is read.
 * HOW: Forgets the file and has the drive pause.
 * Entry: nothing. Exit: the reader waits for the pause, then it is free.
 */
void DiscBreakOff(void)
{
    disc_reader->sectors = 0;
    disc_reader->buffer = 0;
    disc_reader->done = 0;
    disc_reader->state = DISC_STOP;
    DiscStep();
}

/*
 * @routine main 8003408C DiscStop
 * WHAT IT DOES: Stops the reader, whatever it does.
 * HOW: A movie is stopped, a file is broken off. If sectors come in, the library's calls are taken off
 *      first. A free reader and one that waits for another disc are left alone.
 * Entry: nothing. Exit: the reader.
 */
void DiscStop(void)
{
    switch (disc_reader->state) {
    case DISC_FREE:
    case DISC_IS_CHANGED:
        break;
    case DISC_READ_START:
    case DISC_READ_WAIT:
    case DISC_UNPACK_START:
    case DISC_UNPACK_WAIT:
        CdSyncCallback(0);
        CdReadyCallback(0);
        DiscBreakOff();
        break;
    case DISC_MOVIE_PLAYS:
    case DISC_MOVIE_WAIT:
    case DISC_MOVIE_READY:
        MovieStop();
        break;
    case DISC_SEEK:
    case DISC_SEEK_WAIT:
    case DISC_READ:
    case DISC_READ_WAIT_SEEK:
    case DISC_UNPACK:
    case DISC_UNPACK_WAIT_SEEK:
    case 15:
    case DISC_END:
    case DISC_DONE:
    case DISC_IDLE_MUSIC:
    default:
        DiscBreakOff();
        break;
    }
}

/*
 * @routine main 80034104 DiscStopForChange
 * WHAT IT DOES: Stops the disc, so that the player can change it.
 * HOW: Sets the drive to normal speed first.
 * Entry: nothing. Exit: the reader waits for a disc.
 */
void DiscStopForChange(void)
{
    CdControlB(CD_SET_MODE, 0, 0);
    VSync(3);
    CdControlB(CD_STOP, 0, 0);
    disc_reader->state = DISC_IS_CHANGED;
}

/*
 * @routine main 80034150 DiscCheckNew
 * WHAT IT DOES: Looks whether the player has put in a disc of the game.
 * HOW: Only while the reader waits for a disc. Has the disc spin, for ten seconds at most, asks what kind
 *      it is, moves the head to a sector and then reads the disc's number. A disc that is not of the game
 *      is stopped again.
 * Entry: nothing. Exit: 0 all is well; 1 the disc cannot be read; 2 the drive reports an error; 3 the lid
 *      is open; 4 it is a music disc; 5 there is no disc; 6 the disc's number is 0.
 */
s32 DiscCheckNew(void)
{
    s32 left;
    s32 kind;
    s32 disc;
    u8 result[8];
    DiscPlace place;

    if (disc_reader->state == DISC_IS_CHANGED) {
        CdControlB(CD_NOTHING, 0, result);
        if (result[0] & 0x10) {
            return 3;
        }
        left = 600;
        CdControlB(CD_SPIN, 0, 0);
        do {
            VSync(0);
            left--;
            if (left == 0) {
                return 5;
            }
            CdControlB(CD_NOTHING, 0, result);
        } while (!(result[0] & 2));
        switch (CdDiskReady(0)) {
        case CD_ERROR:
            return 2;
        case CD_SHELL_OPEN:
            return 3;
        default:
            return 1;
        case CD_COMPLETE:
            break;
        }
        switch (CdGetDiskType()) {
        case 0:
            return 5;
        case 1:
            return 4;
        case CD_SHELL_OPEN:
            return 3;
        default:
            return 1;
        case 2:
            break;
        }
        CdIntToPos(23, &place);
        CdControlB(CD_SEEK, &place, result);
        if (result[0] & 1) {
            return 1;
        }
        if (result[1] & 0x40) {
            return 1;
        }
        CdControlB(CD_SET_MODE, (void *)CD_DOUBLE_SPEED, result);
        VSync(3);
        disc_reader->state = DISC_FREE;
        disc = DiscReadNumber();
        disc_reader->disc = disc;
        switch (disc) {
        case 0:
            DiscStopForChange();
            return 6;
        case -1:
            DiscStopForChange();
            return 1;
        default:
            MovieTableRead();
            break;
        }
    }
    return 0;
}

/*
 * @routine main 80034350 DiscReadNumber
 * WHAT IT DOES: Reads the number of the disc.
 * HOW: It is a digit in the disc's own file, behind seven letters.
 * Entry: nothing. Exit: the number, or -1 if the disc has no such file.
 */
s32 DiscReadNumber(void)
{
    s32 result;
    DiscFile file;

    while (DiscStep() != 0)
        ;
    do {
        result = CdSearchFile(&file, DISC_NUMBER_FILE);
        if (result <= 0) {
            if (result >= -1) {
                return -1;
            }
        }
        CdControlB(CD_SET_PLACE, &file, 0);
        CdRead(1, packed_part, CD_DOUBLE_SPEED);
        while ((result = CdReadSync(1, 0)) > 0)
            ;
    } while (result != 0);
    return packed_part[7] - '0';
}

/*
 * @routine main 80034410 DiscGetState
 * WHAT IT DOES: Tells what the reader is doing.
 * HOW: Gives the state without taking a step.
 * Entry: nothing. Exit: the state.
 */
s32 DiscGetState(void)
{
    return disc_reader->state;
}

/*
 * @routine main 80034420 DiscStepNothing
 * WHAT IT DOES: A step of the reader that does nothing.
 * HOW: Stands in the table for the states 0, 10, 15 and 18.
 * Entry: nothing. Exit: nothing.
 */
void DiscStepNothing(void)
{
}

/*
 * @routine main 80034428 DiscStepChange
 * WHAT IT DOES: A step of the reader while the player changes the disc.
 * HOW: Does nothing; DiscCheckNew ends this state.
 * Entry: nothing. Exit: nothing.
 */
void DiscStepChange(void)
{
}

/*
 * @routine main 80034430 DiscStepDone
 * WHAT IT DOES: A step of the reader when a file is complete.
 * HOW: Goes on to the last state, which frees the reader.
 * Entry: nothing. Exit: the state.
 */
void DiscStepDone(void)
{
    disc_reader->state = DISC_END;
}

/*
 * @routine main 80034444 DiscStepEnd
 * WHAT IT DOES: The end of a file: the reader is free again.
 * HOW: Calls the routine that was given with the file, if there is one.
 * Entry: nothing. Exit: the state.
 */
void DiscStepEnd(void)
{
    void (*done)(void);

    done = disc_reader->done;
    disc_reader->state = DISC_FREE;
    if (done != 0) {
        done();
    }
}

/*
 * @routine main 8003447C DiscStepSeek
 * WHAT IT DOES: A step of the reader: begins to move the head.
 * HOW: Sends the command and does not wait; the next state does.
 * Entry: nothing. Exit: the state.
 */
void DiscStepSeek(void)
{
    CdControlF(CD_SET_PLACE, &disc_reader->place);
    disc_reader->state = DISC_SEEK_WAIT;
    disc_wait_count = 0;
    seek_errors[0] = 0;
}

/*
 * @routine main 800344C0 DiscStepSeekWait
 * WHAT IT DOES: A step of the reader: waits until the head has reached its place.
 * HOW: When the drive reports an error it is tried again. After 16 errors the disc is stopped and looked at
 *      until one of the game is in the drive. After a minute without an answer the seek begins anew.
 * Entry: nothing. Exit: the state.
 */
void DiscStepSeekWait(void)
{
    s32 now;

    switch (CdSync(1, 0)) {
    case CD_COMPLETE:
        disc_reader->state = DISC_DONE;
        break;
    case CD_ERROR:
        if (++seek_errors[0] < DISC_TRIES) {
            disc_reader->state = DISC_SEEK;
        } else {
            seek_errors[0] = 0;
            DiscStopForChange();
            do {
                DiscErrorSound(3);
            } while (DiscCheckNew() != 0);
            disc_reader->state = DISC_SEEK;
        }
        break;
    default:
        now = VSync(-1);
        if (disc_last_look[0] != now) {
            disc_last_look[0] = now;
            if (++disc_wait_count == DISC_PATIENCE) {
                disc_reader->state = DISC_SEEK;
                DiscErrorSound(3);
            }
        }
        break;
    }
}

/*
 * @routine main 800345BC DiscStepReadSeek
 * WHAT IT DOES: A step of the reader: begins to move the head to a file.
 * HOW: Sends the command and does not wait; the next state does.
 * Entry: nothing. Exit: the state.
 */
void DiscStepReadSeek(void)
{
    CdControlF(CD_SET_PLACE, &disc_reader->place);
    disc_reader->state = DISC_READ_WAIT_SEEK;
    disc_wait_count = 0;
    seek_errors[0] = 0;
}

/*
 * @routine main 80034600 DiscStepReadSeekWait
 * WHAT IT DOES: A step of the reader: waits until the head has reached the file.
 * HOW: When the drive reports an error it is tried again. After 16 errors the disc is stopped and looked at
 *      until one of the game is in the drive. After a minute without an answer the seek begins anew.
 * Entry: nothing. Exit: the state.
 */
void DiscStepReadSeekWait(void)
{
    s32 now;

    switch (CdSync(1, 0)) {
    case CD_COMPLETE:
        disc_reader->state = DISC_READ_START;
        break;
    case CD_ERROR:
        if (++seek_errors[0] < DISC_TRIES) {
            disc_reader->state = DISC_READ;
        } else {
            seek_errors[0] = 0;
            DiscStopForChange();
            do {
                DiscErrorSound(3);
            } while (DiscCheckNew() != 0);
            disc_reader->state = DISC_READ;
        }
        break;
    default:
        now = VSync(-1);
        if (disc_last_look[0] != now) {
            disc_last_look[0] = now;
            if (++disc_wait_count == DISC_PATIENCE) {
                disc_reader->state = DISC_READ;
                DiscErrorSound(3);
            }
        }
        break;
    }
}

/*
 * @routine main 800346F8 DiscStepRead
 * WHAT IT DOES: A step of the reader: begins to read a file.
 * HOW: If the library refuses, the seek begins anew after a second.
 * Entry: nothing. Exit: the state.
 */
void DiscStepRead(void)
{
    if (CdRead(disc_reader[0].sectors, disc_reader[0].buffer, CD_DOUBLE_SPEED) == 0) {
        disc_reader[0].state = DISC_READ;
        DiscErrorSound(16);
    } else {
        disc_reader[0].state = DISC_READ_WAIT;
    }
}

/*
 * @routine main 80034754 DiscStepReadWait
 * WHAT IT DOES: A step of the reader: waits until the file is there.
 * HOW: After an error the seek begins anew.
 * Entry: nothing. Exit: the state.
 */
void DiscStepReadWait(void)
{
    switch (CdReadSync(1, 0)) {
    case 0:
        disc_reader->state = DISC_DONE;
        break;
    case -1:
        disc_reader->state = DISC_READ;
        DiscErrorSound(3);
        break;
    }
}

/*
 * @routine main 800347B4 DiscStepPackedSeek
 * WHAT IT DOES: A step of the reader: begins to move the head to the next part of a packed file.
 * HOW: Sends the command and does not wait; the next state does.
 * Entry: nothing. Exit: the state.
 */
void DiscStepPackedSeek(void)
{
    CdControlF(CD_SET_PLACE, &disc_reader->place);
    disc_reader->state = DISC_UNPACK_WAIT_SEEK;
    disc_wait_count = 0;
    seek_errors[0] = 0;
}

/*
 * @routine main 800347F8 DiscStepPackedSeekWait
 * WHAT IT DOES: A step of the reader: waits until the head has reached the part.
 * HOW: When the drive reports an error it is tried again. After 16 errors the disc is stopped and looked at
 *      until one of the game is in the drive. After a minute without an answer the seek begins anew.
 * Entry: nothing. Exit: the state.
 */
void DiscStepPackedSeekWait(void)
{
    s32 now;

    switch (CdSync(1, 0)) {
    case CD_COMPLETE:
        disc_reader->state = DISC_UNPACK_START;
        break;
    case CD_ERROR:
        if (++seek_errors[0] < DISC_TRIES) {
            disc_reader->state = DISC_UNPACK;
        } else {
            seek_errors[0] = 0;
            DiscStopForChange();
            do {
                DiscErrorSound(3);
            } while (DiscCheckNew() != 0);
            disc_reader->state = DISC_UNPACK;
        }
        break;
    default:
        now = VSync(-1);
        if (disc_last_look[0] != now) {
            disc_last_look[0] = now;
            if (++disc_wait_count == DISC_PATIENCE) {
                disc_reader->state = DISC_UNPACK;
                DiscErrorSound(3);
            }
        }
        break;
    }
}

/*
 * @routine main 800348F4 DiscStepPackedRead
 * WHAT IT DOES: A step of the reader: begins to read a part of a packed file.
 * HOW: Nine sectors at most. If the library refuses, the seek begins anew.
 * Entry: nothing. Exit: the state.
 */
void DiscStepPackedRead(void)
{
    packed_part_sectors = disc_reader[0].sectors;
    if (packed_part_sectors >= UNPACK_SECTORS) {
        packed_part_sectors = UNPACK_SECTORS;
    }
    if (CdRead(packed_part_sectors, packed_part, CD_DOUBLE_SPEED) == 0) {
        disc_reader[0].state = DISC_UNPACK;
        DiscErrorSound(3);
    } else {
        disc_reader[0].state = DISC_UNPACK_WAIT;
    }
}

/*
 * @routine main 80034974 DiscStepPackedReadWait
 * WHAT IT DOES: A step of the reader: waits until a part of a packed file is there and unpacks it.
 * HOW: The unpacking says whether it needs more; then the head moves on to the next part. After an error
 *      the same part is read again.
 * Entry: nothing. Exit: the state.
 */
void DiscStepPackedReadWait(void)
{
    switch (CdReadSync(1, 0)) {
    case 0:
        unpack_state.from = packed_part;
        disc_reader->sectors -= UNPACK_SECTORS;
        packed_sector[0] += UNPACK_SECTORS;
        if (UnpackPart() == 0) {
            disc_reader->state = DISC_DONE;
        } else {
            CdIntToPos(packed_sector[0], &disc_reader->place);
            disc_reader->state = DISC_UNPACK;
        }
        break;
    case -1:
        CdIntToPos(packed_sector[0], &disc_reader->place);
        disc_reader->state = DISC_UNPACK;
        DiscErrorSound(3);
        break;
    }
}

/*
 * @routine main 80034A58 DiscStepStop
 * WHAT IT DOES: A step of the reader: has the drive pause.
 * HOW: Sends the command and does not wait; the next state does.
 * Entry: nothing. Exit: the state.
 */
void DiscStepStop(void)
{
    CdControlF(CD_PAUSE, 0);
    disc_reader->state = DISC_STOP_WAIT;
    disc_wait_count = 0;
}

/*
 * @routine main 80034A90 DiscStepStopWait
 * WHAT IT DOES: A step of the reader: waits until the drive pauses, then the reader is free.
 * HOW: After an error, or a minute without an answer, the command is sent again.
 * Entry: nothing. Exit: the state.
 */
void DiscStepStopWait(void)
{
    s32 now;

    switch (CdSync(1, 0)) {
    case CD_COMPLETE:
        DiscStepEnd();
        break;
    case CD_ERROR:
        disc_reader->state = DISC_STOP;
        break;
    default:
        now = VSync(-1);
        if (disc_last_look[0] != now) {
            disc_last_look[0] = now;
            if (++disc_wait_count == DISC_PATIENCE) {
                disc_reader->state = DISC_STOP;
                DiscErrorSound(3);
            }
        }
        break;
    }
}

/*
 * @routine main 80034B44 DiscStep
 * WHAT IT DOES: Has the reader take one step.
 * HOW: Calls the routine of its state. A state that does not exist stops the game here for good.
 * Entry: nothing. Exit: the state after the step; 0 when the reader is free.
 */
s32 DiscStep(void)
{
    if (disc_reader->state >= DISC_STATES) {
        while (1)
            ;
    }
    disc_step_table[disc_reader->state]();
    return disc_reader->state;
}

/*
 * @routine main 80034CAC DiscErrorSound
 * WHAT IT DOES: Plays a sound for an error of the disc and waits a second.
 * HOW: Sound command 48 with the sound on both sides of the menu's voices.
 * Entry: the number of the sound. Exit: a second later.
 */
void DiscErrorSound(s32 what)
{
    sound_command->number = 48;
    sound_command->args[0] = what;
    sound_command->args[1] = what;
    RunSoundCommand();
    VSync(60);
}

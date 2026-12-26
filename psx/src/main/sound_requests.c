/* The way from the game to the sound driver. The game fills in sound_command and calls RunSoundCommand, which
 * puts one command or two into a queue. The driver works the queue off at its next tick. */
#include "sound_driver.h"

/* The game's own numbers; most are the driver's, but these stand for others. */
#define PLAY_SONG 16
#define PLAY_SONG_KEEP 20
#define PLAY_KEPT_SONG 21
#define FADE_TO_SONG 24
#define FADE_TO_SONG_KEEP 25
#define EFFECT_1 32
#define EFFECT_2 33
#define EFFECT_3 34
#define EFFECT_4 35
#define PLAY_EFFECT 36                  /* on one channel */
#define PLAY_EFFECT_WIDE 37             /* the effect and the next, on two channels */
#define PLAY_EFFECT_WIDER 38
#define PLAY_EFFECT_WIDEST 39
#define ALL_GO_ON 152
#define ALL_STOP 153
#define MUSIC_GOES_ON 154
#define MUSIC_STOPS 155
#define EFFECTS_GO_ON 156
#define EFFECTS_STOP 157
#define TEMPO_SET 208
#define TEMPO_SLIDE 209
#define TEMPO_FROM_TO 210
#define PITCH_SET 212
#define PITCH_SLIDE 213
#define PITCH_FROM_TO 214
#define SPEED_SET 216                   /* tempo and pitch together */
#define SPEED_SLIDE 217
#define SPEED_FROM_TO 218

/*
 * @routine main 8002DA30 CommandQueueEntry
 * WHAT IT DOES: Gives out the next free entry of the queue.
 * HOW: Counts one more command. There is no check for a full queue.
 * Entry: where the entry's address goes. Exit: the entry; sound_queue_count.
 */
void CommandQueueEntry(SoundCommand **entry)
{
    *entry = sound_queue;
    *entry = &sound_queue[sound_queue_count];
    sound_queue_count++;
}

/*
 * @routine main 8002DA7C RunSoundCommand
 * WHAT IT DOES: Carries out one numbered command for music and sound effects.
 * HOW: The queue is locked while it is filled. A song must begin with "AKAO"; its number, its size and its
 *      kind of reverb follow, and the driver's data at 0x10. A song that plays already is left alone. An
 *      effect over several channels takes the effects with the next numbers. Numbers for both players or
 *      for tempo and pitch become two commands.
 * Entry: sound_command. Exit: 0, 1 if the song plays already, -1 if it is no song.
 */
s32 RunSoundCommand(void)
{
    s32 result;
    u8 *file;
    u16 song;
    s32 size;
    s32 reverb;
    SoundCommand *entry;

    result = 0;
    sound_queue_locked = 1;
    switch (sound_command->number) {
    case PLAY_SONG:
    case PLAY_SONG_KEEP:
    case PLAY_KEPT_SONG:
    case FADE_TO_SONG:
    case FADE_TO_SONG_KEEP:
        file = (u8 *)sound_command->args[0];
        if (file[0] == 'A' && file[1] == 'K' && file[2] == 'A' && file[3] == 'O') {
            file += 4;
            song = *(u16 *)file;
            file += 2;
            size = *(u16 *)file;
            file += 2;
            reverb = *(u16 *)file;
            file += 8;
            if (music_player->songId != song) {
                ReverbTypeSet(reverb);
                CommandQueueEntry(&entry);
                entry->args[0] = (s32)file;
                entry->args[1] = size;
                entry->args[2] = song;
                entry->args[3] = sound_command->args[1];
                entry->number = sound_command->number;
            } else {
                result = 1;
            }
        } else {
            result = -1;
        }
        break;
    case PLAY_EFFECT:
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->number = EFFECT_1;
        break;
    case PLAY_EFFECT_WIDE:
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->args[2] = sound_command->args[1] + 1;
        entry->number = EFFECT_2;
        break;
    case PLAY_EFFECT_WIDER:
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->args[2] = sound_command->args[1] + 1;
        entry->args[3] = sound_command->args[1] + 2;
        entry->number = EFFECT_3;
        break;
    case PLAY_EFFECT_WIDEST:
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->args[2] = sound_command->args[1] + 1;
        entry->args[3] = sound_command->args[1] + 2;
        entry->args[4] = sound_command->args[1] + 3;
        entry->number = EFFECT_4;
        break;
    case SPEED_SET:
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->number = TEMPO_SET;
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->number = PITCH_SET;
        break;
    case SPEED_SLIDE:
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->number = TEMPO_SLIDE;
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->number = PITCH_SLIDE;
        break;
    case SPEED_FROM_TO:
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->args[2] = sound_command->args[2];
        entry->number = TEMPO_FROM_TO;
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->args[2] = sound_command->args[2];
        entry->number = PITCH_FROM_TO;
        break;
    case ALL_STOP:
        CommandQueueEntry(&entry);
        entry->number = MUSIC_STOPS;
        CommandQueueEntry(&entry);
        entry->number = EFFECTS_STOP;
        break;
    case ALL_GO_ON:
        CommandQueueEntry(&entry);
        entry->number = MUSIC_GOES_ON;
        CommandQueueEntry(&entry);
        entry->number = EFFECTS_GO_ON;
        break;
    default:
        CommandQueueEntry(&entry);
        entry->args[0] = sound_command->args[0];
        entry->args[1] = sound_command->args[1];
        entry->args[2] = sound_command->args[2];
        entry->args[3] = sound_command->args[3];
        entry->args[4] = sound_command->args[4];
        entry->number = sound_command->number;
        break;
    }
    sound_queue_locked = 0;
    return result;
}

/*
 * @routine main 8002DF88 RunSoundCommandAtOnce
 * WHAT IT DOES: Carries out a command at once, past the queue. The battle uses it.
 * HOW: Changes the number as RunSoundCommand does. Of two commands the first runs from inside the choice.
 *      Songs are not allowed here: they become command 0.
 * Entry: the command's record, which is changed. Exit: 0.
 */
s32 RunSoundCommandAtOnce(SoundCommand *command)
{
    switch (command->number) {
    case PLAY_SONG:
    case PLAY_SONG_KEEP:
    case PLAY_KEPT_SONG:
    case FADE_TO_SONG:
    case FADE_TO_SONG_KEEP:
        command->number = 0;
        break;
    case PLAY_EFFECT:
        command->number = EFFECT_1;
        break;
    case PLAY_EFFECT_WIDE:
        command->number = EFFECT_2;
        command->args[2] = command->args[1] + 1;
        break;
    case PLAY_EFFECT_WIDER:
        command->number = EFFECT_3;
        command->args[2] = command->args[1] + 1;
        command->args[3] = command->args[1] + 2;
        break;
    case PLAY_EFFECT_WIDEST:
        command->number = EFFECT_4;
        command->args[2] = command->args[1] + 1;
        command->args[3] = command->args[1] + 2;
        command->args[4] = command->args[1] + 3;
        break;
    case SPEED_SET:
        sound_command_table[TEMPO_SET](command);
        command->number = PITCH_SET;
        break;
    case SPEED_SLIDE:
        sound_command_table[TEMPO_SLIDE](command);
        command->number = PITCH_SLIDE;
        break;
    case SPEED_FROM_TO:
        sound_command_table[TEMPO_FROM_TO](command);
        command->number = PITCH_FROM_TO;
        break;
    case ALL_STOP:
        sound_command_table[MUSIC_STOPS](command);
        command->number = EFFECTS_STOP;
        break;
    case ALL_GO_ON:
        sound_command_table[MUSIC_GOES_ON](command);
        command->number = EFFECTS_GO_ON;
        break;
    }
    sound_command_table[(u8)command->number](command);
    return 0;
}

/*
 * @routine main 8002E1A8 CommandQueueRun
 * WHAT IT DOES: Carries out all commands in the queue.
 * HOW: The driver calls it at every tick. While the game fills the queue it waits.
 * Entry: nothing. Exit: the queue is empty.
 */
void CommandQueueRun(void)
{
    SoundCommand *entry;

    if (sound_queue_locked == 0) {
        for (entry = sound_queue; sound_queue_count != 0; entry++) {
            sound_command_table[(u8)entry->number](entry);
            sound_queue_count--;
        }
    }
}

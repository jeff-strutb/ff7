/* The way from the game to the sound driver. The game fills in ak_sound_command and calls ak_command, which
 * puts one command or two into a queue. The driver works the queue off at its next tick. */
#include "ak_driver.h"
#include "os.h"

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

/* Calls the routine of a number, if it has one. */
static void carry_out(u8 number, SoundCommand *command)
{
    if (ak_sound_command_table[number]) {
        ak_sound_command_table[number](command);
    }
}

/* Gives out the next free entry of the queue. */
void ak_CommandQueueEntry(SoundCommand **entry)
{
    /* the original has room for a few and does not look; a game that sends this many between two ticks
     * has stopped listening */
    if (ak_sound_queue_count == QUEUE) {
        ff7_log("sound: the queue of commands is full, the last one is lost\n");
        ak_sound_queue_count--;
    }
    *entry = &ak_sound_queue[ak_sound_queue_count];
    ak_sound_queue_count++;
}

/* Carries out one numbered command for music and sound effects. */
s32 ak_command(void)
{
    s32 result;
    const u8 *file;
    u16 song;
    s32 size;
    s32 reverb;
    SoundCommand *entry;

    result = 0;
    ak_sound_queue_locked = 1;
    switch (ak_sound_command->number) {
    case PLAY_SONG:
    case PLAY_SONG_KEEP:
    case PLAY_KEPT_SONG:
    case FADE_TO_SONG:
    case FADE_TO_SONG_KEEP:
        file = ak_sound_command->data[0];
        if (file[0] == 'A' && file[1] == 'K' && file[2] == 'A' && file[3] == 'O') {
            file += 4;
            song = file[0] | file[1] << 8;
            file += 2;
            size = file[0] | file[1] << 8;
            file += 2;
            reverb = file[0] | file[1] << 8;
            file += 8;
            if (ak_music_player->songId != song) {
                ak_ReverbTypeSet(reverb);
                ak_CommandQueueEntry(&entry);
                entry->data[0] = file;
                entry->args[1] = size;
                entry->args[2] = song;
                entry->args[3] = ak_sound_command->args[1];
                entry->number = ak_sound_command->number;
            } else {
                result = 1;
            }
        } else {
            result = -1;
        }
        break;
    case PLAY_EFFECT:
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->number = EFFECT_1;
        break;
    case PLAY_EFFECT_WIDE:
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->args[2] = ak_sound_command->args[1] + 1;
        entry->number = EFFECT_2;
        break;
    case PLAY_EFFECT_WIDER:
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->args[2] = ak_sound_command->args[1] + 1;
        entry->args[3] = ak_sound_command->args[1] + 2;
        entry->number = EFFECT_3;
        break;
    case PLAY_EFFECT_WIDEST:
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->args[2] = ak_sound_command->args[1] + 1;
        entry->args[3] = ak_sound_command->args[1] + 2;
        entry->args[4] = ak_sound_command->args[1] + 3;
        entry->number = EFFECT_4;
        break;
    case SPEED_SET:
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->number = TEMPO_SET;
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->number = PITCH_SET;
        break;
    case SPEED_SLIDE:
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->number = TEMPO_SLIDE;
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->number = PITCH_SLIDE;
        break;
    case SPEED_FROM_TO:
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->args[2] = ak_sound_command->args[2];
        entry->number = TEMPO_FROM_TO;
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->args[2] = ak_sound_command->args[2];
        entry->number = PITCH_FROM_TO;
        break;
    case ALL_STOP:
        ak_CommandQueueEntry(&entry);
        entry->number = MUSIC_STOPS;
        ak_CommandQueueEntry(&entry);
        entry->number = EFFECTS_STOP;
        break;
    case ALL_GO_ON:
        ak_CommandQueueEntry(&entry);
        entry->number = MUSIC_GOES_ON;
        ak_CommandQueueEntry(&entry);
        entry->number = EFFECTS_GO_ON;
        break;
    default:
        ak_CommandQueueEntry(&entry);
        entry->args[0] = ak_sound_command->args[0];
        entry->args[1] = ak_sound_command->args[1];
        entry->args[2] = ak_sound_command->args[2];
        entry->args[3] = ak_sound_command->args[3];
        entry->args[4] = ak_sound_command->args[4];
        entry->data[0] = ak_sound_command->data[0];
        entry->data[1] = ak_sound_command->data[1];
        entry->number = ak_sound_command->number;
        break;
    }
    ak_sound_queue_locked = 0;
    return result;
}

/* Carries out a command at once, past the queue. The battle uses it. */
s32 ak_command_at_once(SoundCommand *command)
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
        carry_out(TEMPO_SET, command);
        command->number = PITCH_SET;
        break;
    case SPEED_SLIDE:
        carry_out(TEMPO_SLIDE, command);
        command->number = PITCH_SLIDE;
        break;
    case SPEED_FROM_TO:
        carry_out(TEMPO_FROM_TO, command);
        command->number = PITCH_FROM_TO;
        break;
    case ALL_STOP:
        carry_out(MUSIC_STOPS, command);
        command->number = EFFECTS_STOP;
        break;
    case ALL_GO_ON:
        carry_out(MUSIC_GOES_ON, command);
        command->number = EFFECTS_GO_ON;
        break;
    }
    carry_out((u8)command->number, command);
    return 0;
}

/* Carries out all commands in the queue. */
void ak_CommandQueueRun(void)
{
    SoundCommand *entry;

    if (ak_sound_queue_locked == 0) {
        for (entry = ak_sound_queue; ak_sound_queue_count != 0; entry++) {
            carry_out((u8)entry->number, entry);
            ak_sound_queue_count--;
        }
    }
}

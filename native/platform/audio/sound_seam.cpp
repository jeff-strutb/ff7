/* sound_seam.cpp: the game's sound functions (src/lib/sound) over snd.h.
 *
 * The PC game kept the PlayStation game's calls: numbered commands for music and effects, from the same
 * field scripts and mostly the same code. Its own sound code acted them out with MIDI files and
 * recordings; here they go to the PlayStation's driver as they are. What the PC game adds, functions of
 * its own for a sound effect or a song, becomes the command the PlayStation game has at that place.
 *
 *   songs    the PlayStation's number of a song is the PC's and one more. Number 1 is silence, which the
 *            PlayStation plays where the PC stops the music.
 *   effects  the numbers are the same. The PC's 740 to 743, for its long Supernova, are its own.
 *
 * Fades, channels, pitches and what may play beside what are the driver's. Functions here that are named for
 * MIDI or wave files keep the names the game calls them by; none of the PC's music is there or read. */
#undef _FORTIFY_SOURCE
#define _FORTIFY_SOURCE 0
#include <string.h>

#include "game.h"
#include "scene_tick.h"
#include "ref.h"
#include "os.h"
#include "snd.h"
#include "../os/quick_io.h"
#include "ahead.h"

enum {
    MIDDLE = 64, FULL = 127, SETS = 16, SET_SIZE = 4,
    PLAY_SONG = 16, PLAY_SONG_KEEP = 20, SWAP_SONG = 21, FADE_TO_SONG = 24, FADE_TO_SONG_KEEP = 25,
    PLAY_ONE = 32, PLAY_ON_CHANNEL_1 = 40, CHANNEL_4 = 43, PLAY_MENU = 48,
    ALL_GOES_ON = 152, MUSIC_GOES_ON = 154, MUSIC_HALTS = 155, EFFECTS_GO_ON = 156, EFFECTS_HALT = 157,
    CHANNEL_1_VOLUME = 160, ALL_VOLUMES = 184, ALL_PITCHES = 188,
    ALL_PITCHES_SLIDE = 189, MUSIC_VOLUME = 192, MUSIC_TEMPO = 208, MUSIC_STOPS = 240, EFFECTS_STOP = 241,
    EFFECTS_ASIDE = 244, EFFECTS_BACK = 245,
    CURSOR = 1, SUBMARINE_WARNING = 579
};

static int effects_on, music_on;                 /* the switches of the command line */
static int music_percent = 100, effects_percent = 100;
static int aside;                                /* the effects have just been put aside for a battle */
static int sets[SETS][SET_SIZE];

/* ---- to the driver ------------------------------------------------------------------------- */
static void tell(int command, int v0, int v1, int v2, int v3, int v4)
{
    const int all[6] = { command, v0, v1, v2, v3, v4 };
    if (!ahead_heard(all))
        snd_command(command, v0, v1, v2, v3, v4);
}

/* ---- effects ------------------------------------------------------------------------------- */
static void look_up(int effect)
{
    if (effect && !snd_effect_exists(effect))
        ff7_log("sound: the PlayStation has no effect %d\n", effect);
}

/* one to four effects as one, at a place from 0, left, to 127 */
static void play(u8 pan, int one, int two, int three, int four)
{
    int count = four ? 4 : three ? 3 : two ? 2 : 1;
    if (!effects_on)
        return;
    look_up(one);
    look_up(two);
    look_up(three);
    look_up(four);
    tell(PLAY_ONE + count - 1, pan, one, two, three, four);
}

static void effects(int number, int v0, int v1)
{
    if (effects_on)
        tell(number, v0, v1, 0, 0, 0);
}

/* ---- commands ------------------------------------------------------------------------------ */
static int song(int command, int number, int ticks)
{
    const int all[6] = { command, number, ticks, 0, 0, 0 };
    if (!music_on)
        return 0;
    ahead_bar();                                 /* the song is read, and halts or starts */
    return ahead_heard(all) || snd_song(command, number + 1, ticks);
}

/* whether a command has to do with effects only, or with music only, and that is switched off */
static int is_off(u16 command)
{
    if ((command >= PLAY_ONE && command <= 52) || command == EFFECTS_GO_ON || command == EFFECTS_HALT
        || (command >= CHANNEL_1_VOLUME && command <= ALL_PITCHES_SLIDE)
        || command == EFFECTS_STOP || command == EFFECTS_ASIDE || command == EFFECTS_BACK)
        return !effects_on;
    if (command == MUSIC_GOES_ON || command == MUSIC_HALTS || (command >= MUSIC_VOLUME && command < 200)
        || (command >= MUSIC_TEMPO && command <= MUSIC_STOPS))
        return !music_on;
    return 0;
}

/* What the PC's own code answered: 1 for a command it carried out, whether or not anything can be heard.
 * It said 0 for those of the speed and for 194, though it did them. Some callers hand the answer on. */
static int answer(u16 command, int value1)
{
    switch (command) {
    case PLAY_SONG:
    case PLAY_SONG_KEEP:
    case FADE_TO_SONG:
    case FADE_TO_SONG_KEEP:
        return value1 > 0 && value1 <= 98;
    }
    return (command >= PLAY_ONE && command <= CHANNEL_4) || command == PLAY_MENU
        || (command >= ALL_GOES_ON && command <= EFFECTS_HALT)
        || (command >= CHANNEL_1_VOLUME && command <= ALL_PITCHES_SLIDE)
        || command == MUSIC_VOLUME || command == MUSIC_VOLUME + 1
        || command == MUSIC_STOPS || command == EFFECTS_STOP;
}

int RunSoundCommand(u16 command, int value1, int value2, int value3, int value4, int value5, int, int, int)
{
    int done = answer(command, value1);
    if (KeepsSilent())
        return done;
    TraceSound(0, command, value1, value2);
    switch (command) {
    case PLAY_SONG:
    case PLAY_SONG_KEEP:
    case SWAP_SONG:
    case FADE_TO_SONG:
    case FADE_TO_SONG_KEEP:
        song(command, value1, value2);
        return done;
    case EFFECTS_BACK:
        /* The PC sends this right behind the command that puts the effects aside, and brings them back
         * after the battle with a function of its own. The PlayStation sends it after the battle. */
        if (aside) {
            aside = 0;
            return done;
        }
        break;
    case PLAY_MENU:
        look_up(value1);
        break;
    default:
        if (command >= PLAY_ONE && command < PLAY_MENU)
            look_up(value2);
    }
    if (!is_off(command))
        tell(command, value1, value2, value3, value4, value5);
    return done;
}

/* ---- starting an effect --------------------------------------------------------------------- */
/* Channel 5 is the menu's own: the PlayStation has a command for it that needs no place. */
void PlaySoundOnChannel(u8 pan, int effect, int channel)
{
    if (KeepsSilent())
        return;
    TraceSound(1, pan, effect, channel);
    look_up(effect);
    if (channel == 5)
        effects(PLAY_MENU, effect, effect);
    else if (channel >= 1 && channel <= 4)
        effects(PLAY_ON_CHANNEL_1 + channel - 1, pan, effect);
}

void PlaySoundOnChannels(u8 pan, int one, int two, int three, int four)
{
    if (KeepsSilent())
        return;
    TraceSound(2, pan, one, two);
    play(pan, one, two, three, four);
}

void PlaySoundEffect(int effect)
{
    if (KeepsSilent())
        return;
    TraceSound(3, effect, 0, 0);
    look_up(effect);
    effects(PLAY_MENU, effect, effect);
}

/* The PC plays an effect beside its channels here. The PlayStation plays the sound that opens a battle on
 * channel 1, the submarine's cursor as the menu's, and has the submarine's warning in the song (number 88),
 * whose volume the game sets with a command as well: the effect the PC adds would be a second one. */
void PlaySoundEffectAt(int effect, u8 pan, u8, u8)
{
    if (KeepsSilent())
        return;
    if (effect == SUBMARINE_WARNING)
        return;
    if (effect == CURSOR)
        PlaySoundEffect(effect);
    else
        play(pan, effect, 0, 0, 0);
}

/* the sound of the summons' and the enemies' opening light; the PlayStation plays it in the middle */
void RestartSoundEffect(int effect)
{
    play(MIDDLE, effect, 0, 0, 0);
}

/* only for the submarine's warning */
void StopSoundEffect(int) {}
void PauseSoundEffect(int) {}
void ResumeSoundEffect(int) {}
void SetSoundEffectVolume(int, u8) {}

void StopAllSoundEffects(void)
{
    effects(EFFECTS_STOP, 0, 0);
}

/* ---- sets of effects for one battle effect ----------------------------------------------------- */
/* a list of addresses of four numbers each, ended by 0 */
void LoadSoundSets(char *setList)
{
    int i;
    memset(sets, 0, sizeof sets);
    for (i = 0; i < SETS && ((int *)setList)[i]; i++)
        memcpy(sets[i], AT(int *, ((int *)setList)[i]), sizeof sets[i]);
}

void PlaySoundSet(u8 pan, int set)
{
    if (KeepsSilent())
        return;
    TraceSound(4, pan, set, 0);
    if (set >= 0 && set < SETS)
        play(pan, sets[set][0], sets[set][1], sets[set][2], sets[set][3]);
}

/* all effects are in the sound memory from the start */
int LoadSoundEffect(int, int *) { return 1; }
void UnloadSoundEffect(int, int) {}
void WaitForSoundSet(int) {}

/* ---- the channels ------------------------------------------------------------------------- */
void SetAllChannelVolumes(u8 volume)
{
    effects(ALL_VOLUMES, volume, 0);
}

void SetSoundChannelVolume(u8 volume, int channel)
{
    if (channel >= 1 && channel <= 4)
        effects(CHANNEL_1_VOLUME + channel - 1, volume, 0);
}

void SetAllChannelPitches(u8 pitch)
{
    effects(ALL_PITCHES, pitch, 0);
}

void SlideAllChannelPitches(u8 pitch, u8 frames)
{
    effects(ALL_PITCHES_SLIDE, frames, pitch);
}

/* ---- effects that go round, kept over a battle --------------------------------------------------- */
void SaveLoopingSounds(void)
{
    aside = 1;                                   /* command 244, just before, has kept them */
}

void RestoreLoopingSounds(void)
{
    aside = 0;
    effects(EFFECTS_BACK, 0, 0);
}

void ForgetLoopingSounds(void)
{
    aside = 0;
}

/* ---- songs --------------------------------------------------------------------------------- */
static void music(int number, int value)
{
    if (music_on)
        tell(number, value, 0, 0, 0, 0);
}

/* The minigames start their songs with this. The PlayStation sends the volume with the song there. */
void PlayMidiSong(int number, int, int volume)
{
    if (song(PLAY_SONG, number, 0) && volume)
        music(MUSIC_VOLUME, volume);
}

void PauseMidi(void) { music(MUSIC_HALTS, 0); }
void ResumeMidi(void) { music(MUSIC_GOES_ON, 0); }
void StopMidi(void) { music(MUSIC_STOPS, 0); }
void SetMidiVolume(u32 volume) { music(MUSIC_VOLUME, (int)volume); }
void SetMidiTempo(s8 change) { music(MUSIC_TEMPO, change); }
int IsMidiPlaying(void) { return snd_music_plays(); }

/* ---- the options menu ---------------------------------------------------------------------- */
int IsMidiVolumeSupported(void) { return 1; }

void SetWaveMusicMasterVolume(int percent)
{
    music_percent = percent < 0 ? 0 : percent > 100 ? 100 : percent;
    snd_music_percent(music_percent);
}

void SetMidiMasterVolume(u32 percent) { SetWaveMusicMasterVolume((int)percent); }
int GetWaveMusicMasterVolume(void) { return music_percent; }

void SetEffectsMasterVolume(int percent)
{
    effects_percent = percent < 0 ? 0 : percent > 100 ? 100 : percent;
    snd_effects_percent(effects_percent);
}

int GetEffectsMasterVolume(void) { return effects_percent; }

/* ---- start and end ------------------------------------------------------------------------- */
/* The two are separate switches of the game; the sound itself is one. */
int StartSoundSystem(void *, void *, int)
{
    if (!effects_on)
        snd_open();                              /* without a device everything runs on, unheard */
    effects_on = 1;
    return 1;
}

void ShutDownSoundSystem(void)
{
    if (effects_on)
        snd_close();
    effects_on = 0;
}

int StartMidi(void *, int)
{
    if (!music_on)
        snd_open();
    music_on = 1;
    return 1;
}

void ShutDownMidi(void)
{
    if (music_on)
        snd_close();
    music_on = 0;
}

/* The driver keeps its own time. */
void UpdateSound(void) {}

/* ---- the quick save ---- */
extern "C" void snd_seam_quick(quick_io *q)
{
    aside = quick_int(q, aside);
    quick_bytes(q, sets, sizeof sets);
}

extern "C" void snd_seam_ahead(ahead_part *part)
{
    part(&aside, sizeof aside);
    part(sets, sizeof sets);
}

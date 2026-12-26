/* ak_driver.h: the sound driver of the PlayStation game, as plain C. Its routines are the original's one for
 * one, with their names after ak_; the numbers have the original's widths and are worked out in its order,
 * since what is lost in a shift can be heard.
 *
 * Here are the records of its tracks, of the sound chip's voices and of the two players, its
 * globals, and the library routines it calls.
 *
 * There are 56 tracks in one table: 24 of the music, 24 of a second music that fades out under it (or of
 * effects put aside), and 8 of the sound effects, which take the voices 16 to 23. A track is a script
 * that is read note by note. Sets of voices are masks with one bit for each of the 24 voices.
 * Values of 32 bits that slide over time have the part in use in their upper half. */
#ifndef FF7_AK_DRIVER_H
#define FF7_AK_DRIVER_H

#include "spulib.h"
#include <stddef.h>
#include <stdint.h>

typedef int8_t s8;
typedef uint8_t u8;
typedef int16_t s16;
typedef uint16_t u16;
typedef int32_t s32;
typedef uint32_t u32;

#define VOICES 24
#define ALL_VOICES 0xFFFFFF
#define FIRST_EFFECT_VOICE 16
#define SECOND_MUSIC 24                 /* where in the table the second music's tracks begin */
#define EFFECTS 48                      /* and the effects' */
#define TRACK_WORDS (sizeof(Track) / 4)
#define MUSIC_WORDS (VOICES * TRACK_WORDS)
#define EFFECT_WORDS (8 * TRACK_WORDS)
#define STATE_WORDS (sizeof(MusicState) / 4)
#define EFFECT_STATE_WORDS (sizeof(EffectState) / 4)

#define MENU_EFFECT_VOICES 0xC00000     /* 22 and 23 */
#define NOT_MENU_EFFECT_VOICES 0xFF3FFFFF
#define KIND_EFFECT 1
#define KIND_MENU_EFFECT 2
#define END_NOW 0x204                   /* note times that make a track read its script very soon */
#define START_EFFECT 0x101
#define START_MUSIC 0x103
#define NO_SCRIPT 0xFFFF

#define BATTLE_SONG 14                  /* this one is kept in the second place, all others in the first */
#define SONG_WORDS 0xC00
#define TRACKS 56
#define EFFECT_FILE_BYTES 51200
#define QUEUE 64
#define INSTRUMENTS 128

/* Bits of a track. */
#define TRACK_VIBRATO 1
#define TRACK_TREMOLO 2
#define TRACK_PAN_SWING 4
#define TRACK_PITCH_FROM_LAST 0x10      /* the voice before moves this one's pitch */
#define TRACK_VOLUME_FROM_LAST 0x20     /* the voice before moves this one's volume */
#define TRACK_OVERLAY 0x100
#define TRACK_ALTERNATE 0x200
#define TRACK_ALTERNATE_SOUNDS 0x400

/* What of a voice has changed and must be written to the sound chip. */
#define VOICE_VOLUME 3
#define VOICE_PITCH 0x10
#define VOICE_START 0x80
#define VOICE_ATTACK 0x900
#define VOICE_SUSTAIN 0x2200
#define VOICE_RELEASE 0x4400
#define VOICE_DECAY 0x9000
#define VOICE_LOOP 0x10000
#define VOICE_SILENCE 0x2203
#define VOICE_ALL 0x1FF93

/* ak_sound_driver_flags, the state of the whole driver. */
#define MUSIC_PAUSED 1
#define EFFECTS_PAUSED 2
#define REVERB_ON_ALL 0x10
#define EFFECTS_PUT_ASIDE 0x100

/* What of a player has changed. */
#define UPDATE_NOISE_CLOCK 0x10
#define UPDATE_REVERB 0x80

#define OUTPUT_STEREO 1
#define OUTPUT_MONO 2
#define OUTPUT_SURROUND 4
#define PAN_MIDDLE 64

/* A sound that is too long for the sound memory plays from two buffers in turn. */
#define STREAM_BUFFER 0x77000
#define STREAM_BUFFER_2 0x78000
#define STREAM_BUFFER_SIZE 0x1000
#define STREAM_RIGHT 0x800              /* where the right side lies in a buffer */
#define STREAM_STEREO 1
#define STREAM_LOOPS 2

/* A voice as it is to be written to the sound chip. */
typedef struct {
    s32 voice;
    s32 mask;                /* what has changed */
    s32 startAddress;
    s32 loopAddress;
    s32 attackMode;
    s32 sustainMode;
    s32 releaseMode;
    u16 pitch;
    u16 attackRate;
    u16 decayRate;
    u16 sustainLevel;
    u16 sustainRate;
    u16 releaseRate;
    s16 volumeLeft;
    s16 volumeRight;
} VoiceState;

/* One track with everything that moves its voice. A wave is a row of values, two zeros at its end and
 * then the way back, counted in values. */
typedef struct {
    u8 *script;
    u8 *loopStarts[4];
    u8 *song;               /* the start of the song's data */
    s16 *vibratoWave;
    s16 *tremoloWave;
    s16 *panSwingWave;
    s32 overlayVoice;       /* a second voice that sounds with this one */
    s32 alternateVoice;     /* a second voice that takes turns with this one */
    u32 instrumentVolume;
    u32 notePitch;
    s32 pitchSlide;
    s32 flags;
    s32 pitchShift;         /* set by a command, not by the script */
    s32 pitchShiftStep;
    s32 volume;
    s32 volumeStep;
    s32 pitchSlideStep;
    s32 tickCount;
    u16 kind;
    u16 noteTime;           /* low byte: until the next order; high byte: until the key goes up */
    u16 instrument;
    u16 pitchShiftTime;
    u16 volumeTime;
    u16 balanceTime;
    u16 pan;
    u16 panTime;
    u16 pitchSlideTime;
    u16 octave;
    u16 nextSlideTime;
    u16 lastNoteNumber;
    u16 portamentoTime;
    u16 noteJoining;
    u16 unk70;
    u16 vibratoDelayStart;
    u16 vibratoDelay;
    u16 vibratoRate;
    u16 vibratoCounter;
    u16 vibratoWaveKind;
    u16 vibratoAmplitude;
    u16 vibratoDepth;       /* the highest bit makes it wider */
    u16 vibratoDepthTime;
    u16 vibratoDepthStep;
    u16 unk84;
    u16 tremoloDelayStart;
    u16 tremoloDelay;
    u16 tremoloRate;
    u16 tremoloCounter;
    u16 tremoloWaveKind;
    u16 tremoloDepth;
    u16 tremoloDepthTime;
    u16 tremoloDepthStep;
    u16 unk96;
    u16 panSwingRate;
    u16 panSwingCounter;
    u16 panSwingWaveKind;
    u16 panSwingDepth;
    u16 panSwingDepthTime;
    u16 panSwingDepthStep;
    u16 noiseTime;          /* noise ends when this runs out */
    u16 pitchModulationTime;
    u8 unkA8[16];
    u16 loopDepth;
    u16 loopCounts[4];
    u16 lastNoteLength;
    u16 fixedNoteLength;
    s16 balance;            /* music: against the overlay voice; effects: a command's volume */
    s16 balanceStep;
    s16 panStep;
    s16 transpose;
    s16 fineTune;
    s16 noteNumber;
    s16 slideHalfTones;
    s16 lastTranspose;
    s16 vibratoPitch;       /* what the three waves add at the moment */
    s16 tremoloVolume;
    s16 panSwing;
    VoiceState voice;
} Track;

/* The music's player. */
typedef struct {
    s32 outputMode;
    s32 active;              /* the voices with a track */
    s32 keyOn;               /* those whose key goes down next */
    s32 playing;
    s32 keyOff;
    s32 paused;              /* what was active when the music was stopped for a while */
    s32 tempo;
    s32 tempoStep;
    s32 tempoCounter;
    s32 overlayVoices;
    s32 alternateVoices;
    s32 noiseVoices;
    s32 reverbVoices;
    s32 modulatedVoices;
    s32 updateFlags;
    s32 reverbType;
    s32 reverbDepth;
    s32 reverbDepthStep;
    u16 tempoTime;
    u16 songId;
    u16 partPlaying;
    u16 condition;           /* a script can branch on it */
    u16 reverbDepthTime;
    u16 noiseClock;
    u16 pauseWanted;
    u16 beatsInMeasure;
    u16 beat;
    u16 ticksInBeat;
    u16 tick;
    u16 measure;
} MusicState;

/* The effects' player. */
typedef struct {
    s32 active;
    s32 keyOn;
    s32 playing;
    s32 keyOff;
    s32 paused;
    s32 tempo;
    s32 tempoStep;
    s32 tempoCounter;
    s32 noiseVoices;
    s32 reverbVoices;
    s32 modulatedVoices;
    u16 unk2C;
    u16 noiseClock;
} EffectState;

/* How loud a voice of the second music still is while the new one comes in. */
typedef struct {
    s32 level;
    s32 step;
    u16 time;
} VoiceFade;

/* A numbered command of the game to the driver. Where the original passes the address of a song, of two
 * scripts or of a stream among the numbers, it is in data here. */
typedef struct {
    u16 number;
    s32 args[8];
    const u8 *data[2];
} SoundCommand;

extern void (*const ak_sound_command_table[256])(SoundCommand *command);
extern u8 ak_track_end_script[4];
extern u8 ak_silent_samples[32];
extern s16 ak_pan_left[256];
extern s16 ak_pan_right[256];
extern s32 ak_stream_voices;
extern u32 ak_stream_loop_size;
extern u32 ak_stream_flags;
extern s32 ak_music_pitch_step;
extern s32 ak_music_volume_step;
extern s32 ak_music_tempo_step;
extern u16 ak_music_pitch_time;
extern s16 ak_music_volume_time;
extern u16 ak_music_tempo_time;
extern s32 ak_music_volume;
extern s32 ak_second_music_voices;
extern u16 ak_reverb_balance;
extern u16 ak_effect_offsets[0x800];
extern u8 ak_effect_scripts[EFFECT_FILE_BYTES - 0x1000];
extern s32 ak_sound_queue_locked;
extern s32 ak_stream_volume;
extern s32 ak_stream_pan;
extern s32 ak_disc_volume_step;
extern u16 ak_reverb_amount;
extern u16 ak_music_fade_ticks;
extern u16 ak_disc_volume_time;
extern s32 ak_disc_volume;
extern s32 ak_muted_voices;
extern const u8 *ak_stream_data;
extern s32 ak_music_pitch_change;
extern s32 ak_music_tempo_change;
extern s32 ak_sound_driver_flags;
extern const u8 *ak_stream_loop_data;
extern u32 ak_stream_left;
extern s32 ak_sound_queue_count;
extern VoiceState ak_loose_voice[];
extern Track ak_kept_tracks[][VOICES];
extern SoundCommand ak_sound_queue[];
extern MusicState ak_kept_music[];
extern s32 ak_song_data[];                 /* the song, and behind it the one that fades out */
#define ak_sound_tracks (ak_all_tracks + 1)
extern Track ak_all_tracks[1 + TRACKS];        /* the first stands before track 0, which may look back at it */
#define ak_effect_tracks (&ak_sound_tracks[EFFECTS])
#define ak_menu_effect_tracks (&ak_effect_tracks[6])
extern EffectState ak_effect_player[];
extern SoundCommand ak_sound_command[];
extern MusicState ak_music_player[];
extern SpuReverbAttr ak_reverb_attributes;
extern SpuCommonAttr ak_sound_chip_attributes;
extern VoiceFade ak_voice_fades[];

/* ak_state.c: the tables of the original's executable (DRIVER.TAB); 0 if they are not what they should be */
s32 ak_TablesLoad(const u8 *table, u32 size);
void ak_SoundStateReset(void);
void ak_InstrumentsLoad(const u8 *samples, const u8 *instruments);
void ak_InstrumentsLoadMore(const u8 *samples, const u8 *instruments);
void ak_SoundDriverStart(const u8 *samples, const u8 *instruments);
void ak_EffectScriptsLoad(const u8 *effects);
void ak_SoundDriverStop(void);
void ak_StreamStop(void);
void ak_ReverbTypeSet(s32 type);
void ak_SongCopyIn(const u8 *song, u32 size);
void ak_TrackResetForEffect(Track *track, u8 *script);
void ak_SongStart(void);
void ak_SongStop(void);
void ak_SongStopBoth(void);
void ak_EffectStart(u16 pan, u16 trackNumber, u8 *first, u8 *second);
void ak_EffectStartMenu(u8 *first, u8 *second);
void ak_EffectsStop(void);
void ak_EffectsMakeRoom(u16 channel, s32 pairs);
void ak_EffectFindScripts(u8 **first, u8 **second, u16 effect);
void ak_SongVolumeRenew(void);
void ak_EffectsVolumeRenew(void);
void ak_SongFindSounding(void);
void ak_EffectsFindSounding(void);
void ak_SongBringBack(u16 place);
void ak_SongMoveToFadeOut(void);
void ak_SongStateCopy(s32 *tracks, s32 *toTracks, s32 *state, s32 *toState);
void ak_CommandSongPlay(SoundCommand *command);
void ak_CommandSongPlayKeep(SoundCommand *command);
void ak_CommandSongSwap(SoundCommand *command);
void ak_CommandSongPlayFade(SoundCommand *command);
void ak_CommandSongPlayKeepFade(SoundCommand *command);
void ak_CommandEffectOfScripts(SoundCommand *command);
void ak_CommandEffectTwo(SoundCommand *command);
void ak_CommandEffectThree(SoundCommand *command);
void ak_CommandEffectFour(SoundCommand *command);
void ak_CommandEffectMenu(SoundCommand *command);
void ak_CommandEffectChannel1(SoundCommand *command);
void ak_CommandEffectChannel2(SoundCommand *command);
void ak_CommandEffectChannel3(SoundCommand *command);
void ak_CommandEffectChannel4(SoundCommand *command);
void ak_CommandSongVolume(SoundCommand *command);
void ak_CommandSongVolumeSlide(SoundCommand *command);
void ak_CommandSongVolumeFromTo(SoundCommand *command);
void ak_CommandDiscVolume(SoundCommand *command);
void ak_CommandDiscVolumeSlide(SoundCommand *command);
void ak_CommandDiscVolumeFromTo(SoundCommand *command);
void ak_ChannelVolumeSet(SoundCommand *command, Track *track);
void ak_ChannelVolumeSlide(SoundCommand *command, Track *track);
void ak_CommandVolumeAll(SoundCommand *command);
void ak_CommandVolumeSlideAll(SoundCommand *command);
void ak_CommandVolume1(SoundCommand *command);
void ak_CommandVolumeSlide1(SoundCommand *command);
void ak_CommandVolume2(SoundCommand *command);
void ak_CommandVolumeSlide2(SoundCommand *command);
void ak_CommandVolume3(SoundCommand *command);
void ak_CommandVolumeSlide3(SoundCommand *command);
void ak_CommandVolume4(SoundCommand *command);
void ak_CommandVolumeSlide4(SoundCommand *command);
void ak_ChannelPanSet(SoundCommand *command, Track *track);
void ak_ChannelPanSlide(SoundCommand *command, Track *track);
void ak_CommandPanAll(SoundCommand *command);
void ak_CommandPanSlideAll(SoundCommand *command);
void ak_CommandPan1(SoundCommand *command);
void ak_CommandPanSlide1(SoundCommand *command);
void ak_CommandPan2(SoundCommand *command);
void ak_CommandPanSlide2(SoundCommand *command);
void ak_CommandPan3(SoundCommand *command);
void ak_CommandPanSlide3(SoundCommand *command);
void ak_CommandPan4(SoundCommand *command);
void ak_CommandPanSlide4(SoundCommand *command);
void ak_ChannelPitchSet(SoundCommand *command, Track *track);
void ak_ChannelPitchSlide(SoundCommand *command, Track *track);
void ak_CommandPitchAll(SoundCommand *command);
void ak_CommandPitchSlideAll(SoundCommand *command);
void ak_CommandPitch1(SoundCommand *command);
void ak_CommandPitchSlide1(SoundCommand *command);
void ak_CommandPitch2(SoundCommand *command);
void ak_CommandPitchSlide2(SoundCommand *command);
void ak_CommandPitch3(SoundCommand *command);
void ak_CommandPitchSlide3(SoundCommand *command);
void ak_CommandPitch4(SoundCommand *command);
void ak_CommandPitchSlide4(SoundCommand *command);
void ak_CommandSongTempo(SoundCommand *command);
void ak_CommandSongTempoSlide(SoundCommand *command);
void ak_CommandSongTempoFromTo(SoundCommand *command);
void ak_CommandSongPitch(SoundCommand *command);
void ak_CommandSongPitchSlide(SoundCommand *command);
void ak_CommandSongPitchFromTo(SoundCommand *command);
void ak_CommandSongStop(SoundCommand *command);
void ak_CommandEffectsStop(SoundCommand *command);
void ak_CommandStereo(SoundCommand *command);
void ak_CommandSurround(SoundCommand *command);
void ak_CommandMono(SoundCommand *command);
void ak_CommandMuteVoices(SoundCommand *command);
void ak_CommandSongCondition(SoundCommand *command);
void ak_CommandSongPause(SoundCommand *command);
void ak_CommandSongGoOn(SoundCommand *command);
void ak_CommandEffectsPause(SoundCommand *command);
void ak_CommandEffectsGoOn(SoundCommand *command);
void ak_CommandReverbBalance(SoundCommand *command);
void ak_CommandReverbAmount(SoundCommand *command);
void ak_CommandForgetSong(SoundCommand *command);
void ak_CommandForgetBattleSong(SoundCommand *command);
void ak_CommandEffectsPutAside(SoundCommand *command);
void ak_CommandEffectsBringBack(SoundCommand *command);
void ak_CommandStreamPlay(SoundCommand *command);
void ak_CommandStreamPlayReverb(SoundCommand *command);
void ak_CommandStreamStop(SoundCommand *command);
void ak_StreamStart(SoundCommand *command);
void ak_StreamVoiceMono(void);
void ak_StreamVoicesStereo(void);
void ak_StreamBeginMono(void);
void ak_StreamBeginStereo(void);
void ak_StreamFillFirstMono(void);
void ak_StreamFillSecondMono(void);
void ak_StreamFillFirstStereo(void);
void ak_StreamFillSecondStereo(void);
void ak_CommandQueueEntry(SoundCommand **entry);
s32 ak_command(void);
s32 ak_command_at_once(SoundCommand *command);
void ak_CommandQueueRun(void);
void ak_VoiceWrite(s32 number, VoiceState *voice);
/* The player's own settings, in percent; the original has none. 100 leaves everything as it is. */
extern s32 ak_music_percent, ak_effects_percent;
void ak_DiscVolumeWrite(void);
void ak_TrackSlideSong(Track *track, MusicState *state, s32 voice);
void ak_TrackSlideEffect(Track *track, s32 voice);
void ak_VoiceWorkOutSong(Track *track, s32 voice, u16 number);
void ak_VoicesNoiseWrite(void);
void ak_VoicesReverbWrite(void);
void ak_VoicesModulationWrite(void);
void ak_SoundDriverTimer(void);
void ak_TrackSetInstrument(Track *track, s32 instrument);
u8 ak_TrackIsEndless(Track *track);

/* Copies a player with its 24 tracks. */
#define COPY_MUSIC(tracks, toTracks, state, toState) \
    ak_SongStateCopy((s32 *)(tracks), (s32 *)(toTracks), (s32 *)(state), (s32 *)(toState))

#endif

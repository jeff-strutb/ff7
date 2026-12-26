/* The sound driver: the records of its tracks, of the sound chip's voices and of the two players, its
 * globals, and the library routines it calls.
 *
 * There are 56 tracks in one table: 24 of the music, 24 of a second music that fades out under it (or of
 * effects put aside), and 8 of the sound effects, which take the voices 16 to 23. A track is a script
 * that is read note by note. Sets of voices are masks with one bit for each of the 24 voices.
 * Values of 32 bits that slide over time have the part in use in their upper half. */
#ifndef SOUND_DRIVER_H
#define SOUND_DRIVER_H

#include "ff7.h"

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

/* sound_driver_flags, the state of the whole driver. */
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
    /* 0x00 */ s32 voice;
    /* 0x04 */ s32 mask;                /* what has changed */
    /* 0x08 */ s32 startAddress;
    /* 0x0C */ s32 loopAddress;
    /* 0x10 */ s32 attackMode;
    /* 0x14 */ s32 sustainMode;
    /* 0x18 */ s32 releaseMode;
    /* 0x1C */ u16 pitch;
    /* 0x1E */ u16 attackRate;
    /* 0x20 */ u16 decayRate;
    /* 0x22 */ u16 sustainLevel;
    /* 0x24 */ u16 sustainRate;
    /* 0x26 */ u16 releaseRate;
    /* 0x28 */ s16 volumeLeft;
    /* 0x2A */ s16 volumeRight;
} VoiceState;                                       /* 0x2C bytes */

/* One track with everything that moves its voice. A wave is a row of values, two zeros at its end and
 * then the way back, counted in values. */
typedef struct {
    /* 0x000 */ u8 *script;
    /* 0x004 */ u8 *loopStarts[4];
    /* 0x014 */ u8 *song;               /* the start of the song's data */
    /* 0x018 */ s16 *vibratoWave;
    /* 0x01C */ s16 *tremoloWave;
    /* 0x020 */ s16 *panSwingWave;
    /* 0x024 */ s32 overlayVoice;       /* a second voice that sounds with this one */
    /* 0x028 */ s32 alternateVoice;     /* a second voice that takes turns with this one */
    /* 0x02C */ u32 instrumentVolume;
    /* 0x030 */ u32 notePitch;
    /* 0x034 */ s32 pitchSlide;
    /* 0x038 */ s32 flags;
    /* 0x03C */ s32 pitchShift;         /* set by a command, not by the script */
    /* 0x040 */ s32 pitchShiftStep;
    /* 0x044 */ s32 volume;
    /* 0x048 */ s32 volumeStep;
    /* 0x04C */ s32 pitchSlideStep;
    /* 0x050 */ s32 tickCount;
    /* 0x054 */ u16 kind;
    /* 0x056 */ u16 noteTime;           /* low byte: until the next order; high byte: until the key goes up */
    /* 0x058 */ u16 instrument;
    /* 0x05A */ u16 pitchShiftTime;
    /* 0x05C */ u16 volumeTime;
    /* 0x05E */ u16 balanceTime;
    /* 0x060 */ u16 pan;
    /* 0x062 */ u16 panTime;
    /* 0x064 */ u16 pitchSlideTime;
    /* 0x066 */ u16 octave;
    /* 0x068 */ u16 nextSlideTime;
    /* 0x06A */ u16 lastNoteNumber;
    /* 0x06C */ u16 portamentoTime;
    /* 0x06E */ u16 noteJoining;
    /* 0x070 */ u16 unk70;
    /* 0x072 */ u16 vibratoDelayStart;
    /* 0x074 */ u16 vibratoDelay;
    /* 0x076 */ u16 vibratoRate;
    /* 0x078 */ u16 vibratoCounter;
    /* 0x07A */ u16 vibratoWaveKind;
    /* 0x07C */ u16 vibratoAmplitude;
    /* 0x07E */ u16 vibratoDepth;       /* the highest bit makes it wider */
    /* 0x080 */ u16 vibratoDepthTime;
    /* 0x082 */ u16 vibratoDepthStep;
    /* 0x084 */ u16 unk84;
    /* 0x086 */ u16 tremoloDelayStart;
    /* 0x088 */ u16 tremoloDelay;
    /* 0x08A */ u16 tremoloRate;
    /* 0x08C */ u16 tremoloCounter;
    /* 0x08E */ u16 tremoloWaveKind;
    /* 0x090 */ u16 tremoloDepth;
    /* 0x092 */ u16 tremoloDepthTime;
    /* 0x094 */ u16 tremoloDepthStep;
    /* 0x096 */ u16 unk96;
    /* 0x098 */ u16 panSwingRate;
    /* 0x09A */ u16 panSwingCounter;
    /* 0x09C */ u16 panSwingWaveKind;
    /* 0x09E */ u16 panSwingDepth;
    /* 0x0A0 */ u16 panSwingDepthTime;
    /* 0x0A2 */ u16 panSwingDepthStep;
    /* 0x0A4 */ u16 noiseTime;          /* noise ends when this runs out */
    /* 0x0A6 */ u16 pitchModulationTime;
    /* 0x0A8 */ u8 unkA8[16];
    /* 0x0B8 */ u16 loopDepth;
    /* 0x0BA */ u16 loopCounts[4];
    /* 0x0C2 */ u16 lastNoteLength;
    /* 0x0C4 */ u16 fixedNoteLength;
    /* 0x0C6 */ s16 balance;            /* music: against the overlay voice; effects: a command's volume */
    /* 0x0C8 */ s16 balanceStep;
    /* 0x0CA */ s16 panStep;
    /* 0x0CC */ s16 transpose;
    /* 0x0CE */ s16 fineTune;
    /* 0x0D0 */ s16 noteNumber;
    /* 0x0D2 */ s16 slideHalfTones;
    /* 0x0D4 */ s16 lastTranspose;
    /* 0x0D6 */ s16 vibratoPitch;       /* what the three waves add at the moment */
    /* 0x0D8 */ s16 tremoloVolume;
    /* 0x0DA */ s16 panSwing;
    /* 0x0DC */ VoiceState voice;
} Track;                                            /* 0x108 bytes */

/* The music's player. */
typedef struct {
    /* 0x00 */ s32 outputMode;
    /* 0x04 */ s32 active;              /* the voices with a track */
    /* 0x08 */ s32 keyOn;               /* those whose key goes down next */
    /* 0x0C */ s32 playing;
    /* 0x10 */ s32 keyOff;
    /* 0x14 */ s32 paused;              /* what was active when the music was stopped for a while */
    /* 0x18 */ s32 tempo;
    /* 0x1C */ s32 tempoStep;
    /* 0x20 */ s32 tempoCounter;
    /* 0x24 */ s32 overlayVoices;
    /* 0x28 */ s32 alternateVoices;
    /* 0x2C */ s32 noiseVoices;
    /* 0x30 */ s32 reverbVoices;
    /* 0x34 */ s32 modulatedVoices;
    /* 0x38 */ s32 updateFlags;
    /* 0x3C */ s32 reverbType;
    /* 0x40 */ s32 reverbDepth;
    /* 0x44 */ s32 reverbDepthStep;
    /* 0x48 */ u16 tempoTime;
    /* 0x4A */ u16 songId;
    /* 0x4C */ u16 partPlaying;
    /* 0x4E */ u16 condition;           /* a script can branch on it */
    /* 0x50 */ u16 reverbDepthTime;
    /* 0x52 */ u16 noiseClock;
    /* 0x54 */ u16 pauseWanted;
    /* 0x56 */ u16 beatsInMeasure;
    /* 0x58 */ u16 beat;
    /* 0x5A */ u16 ticksInBeat;
    /* 0x5C */ u16 tick;
    /* 0x5E */ u16 measure;
} MusicState;                                       /* 0x60 bytes */

/* The effects' player. */
typedef struct {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 keyOn;
    /* 0x08 */ s32 playing;
    /* 0x0C */ s32 keyOff;
    /* 0x10 */ s32 paused;
    /* 0x14 */ s32 tempo;
    /* 0x18 */ s32 tempoStep;
    /* 0x1C */ s32 tempoCounter;
    /* 0x20 */ s32 noiseVoices;
    /* 0x24 */ s32 reverbVoices;
    /* 0x28 */ s32 modulatedVoices;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u16 noiseClock;
} EffectState;                                      /* 0x30 bytes */

/* How loud a voice of the second music still is while the new one comes in. */
typedef struct {
    /* 0x0 */ s32 level;
    /* 0x4 */ s32 step;
    /* 0x8 */ u16 time;
} VoiceFade;                                        /* 0xC bytes */

/* A numbered command of the game to the driver. */
typedef struct {
    /* 0x00 */ u16 number;
    /* 0x04 */ s32 args[8];
} SoundCommand;                                     /* 0x24 bytes */

/* Two records of the sound library. */
typedef struct {
    /* 0x00 */ u32 mask;
    /* 0x04 */ s32 mode;
    /* 0x08 */ s16 depthLeft;
    /* 0x0A */ s16 depthRight;
    /* 0x0C */ s32 delay;
    /* 0x10 */ s32 feedback;
} SpuReverbAttr;

typedef struct {
    /* 0x00 */ u32 mask;
    /* 0x04 */ s16 volumeLeft;
    /* 0x06 */ s16 volumeRight;
    /* 0x08 */ s16 volumeModeLeft;
    /* 0x0A */ s16 volumeModeRight;
    /* 0x0C */ s16 volumeNowLeft;
    /* 0x0E */ s16 volumeNowRight;
    /* 0x10 */ s16 cdLeft;
    /* 0x12 */ s16 cdRight;
    /* 0x14 */ s32 cdReverb;
    /* 0x18 */ s32 cdMix;
    /* 0x1C */ s16 extLeft;
    /* 0x1E */ s16 extRight;
    /* 0x20 */ s32 extReverb;
    /* 0x24 */ s32 extMix;
} SpuCommonAttr;

extern void (*sound_command_table[])(SoundCommand *command);
extern u8 track_end_script[];
extern s16 pan_left[];
extern s16 pan_right[];
extern s32 stream_voices;
extern u32 stream_loop_size;
extern u32 stream_flags;
extern s32 music_pitch_step;
extern s32 music_volume_step;
extern s32 music_tempo_step;
extern u16 music_pitch_time;
extern s16 music_volume_time;
extern u16 music_tempo_time;
extern s32 music_volume;
extern s32 second_music_voices;
extern u16 reverb_balance;
extern u16 *effect_offsets;
extern u16 driver_last_frame;
extern u8 *effect_scripts;
extern s32 sound_queue_locked;
extern s32 stream_volume;
extern s32 stream_pan;
extern s32 disc_volume_step;
extern u16 reverb_amount;
extern u16 music_fade_ticks;
extern u16 disc_volume_time;
extern s32 disc_volume;
extern s32 muted_voices;
extern u32 *stream_data;
extern s32 music_pitch_change;
extern s32 music_tempo_change;
extern s32 sound_driver_flags;
extern u32 *stream_loop_data;
extern u32 stream_left;
extern s32 sound_queue_count;
extern VoiceState loose_voice[];
extern Track kept_tracks[][VOICES];
extern SoundCommand sound_queue[];
extern MusicState kept_music[];
extern s32 song_data[];
extern Track sound_tracks[];
extern Track effect_tracks[];
extern EffectState effect_player[];
extern SoundCommand sound_command[];
extern MusicState music_player[];
extern SpuReverbAttr reverb_attributes;
extern SpuCommonAttr sound_chip_attributes;
extern VoiceFade voice_fades[];

void SpuInitMalloc(s32 count, void *table);
s32 SpuMalloc();
void SpuRead(void *data, u32 size);
void SpuWrite(void *data, u32 size);
void SpuSetTransferMode(s32 mode);
void SpuSetTransferStartAddr(u32 address);
void SpuSetTransferCallback(void (*routine)(void));
void SpuSetIRQ(s32 on);
void SpuSetIRQAddr(u32 address);
void SpuSetIRQCallback(void (*routine)(void));
void SpuSetReverb(s32 on);
void SpuSetReverbModeParam(SpuReverbAttr *attr);
void SpuGetReverbModeParam(SpuReverbAttr *attr);
void SpuSetCommonAttr(SpuCommonAttr *attr);
void SpuSetKey(s32 on, u32 voices);
s32 SpuGetKeyStatus(u32 voice);
void SpuSetVoiceVolume(s32 voice, s16 left, s16 right);
void SpuSetVoiceVolumeAttr(s32 voice, s16 left, s16 right, s16 modeLeft, s16 modeRight);
void SpuSetVoicePitch(s32 voice, u16 pitch);
void SpuSetVoiceStartAddr(s32 voice, u32 address);
void SpuSetVoiceLoopStartAddr(s32 voice, u32 address);
void SpuSetVoiceDR(s32 voice, u16 rate);
void SpuSetVoiceSL(s32 voice, u16 level);
void SpuSetVoiceARAttr(s32 voice, u16 rate, s32 mode);
void SpuSetVoiceSRAttr(s32 voice, u16 rate, s32 mode);
void SpuSetVoiceRRAttr(s32 voice, u16 rate, s32 mode);

void SamplesArrived(void);
void SamplesUnderWay(void);
void SamplesSend(void *data, u32 size);
void SamplesReadBack(void *data, u32 size);
void SamplesWait(void);
void SoundStateReset(void);
void InstrumentsLoad(s32 *samples, s32 *instruments);
void InstrumentsLoadMore(s32 *samples, s32 *instruments);
void SoundDriverStart(s32 *samples, s32 *instruments);
void EffectScriptsLoad(s32 *effects);
void SoundDriverStop(void);
void StreamStop(void);
void ReverbTypeSet(s32 type);
void SongCopyIn(s32 *song, u32 size);
void TrackResetForEffect(Track *track, u8 *script);
void SongStart(void);
void SongStop(void);
void SongStopBoth(void);
void EffectStart(u16 pan, u16 trackNumber, u8 *first, u8 *second);
void EffectStartMenu(u8 *first, u8 *second);
void EffectsStop(void);
void EffectsMakeRoom(u16 channel, s32 pairs);
void EffectFindScripts(u8 **first, u8 **second, u16 effect);
void SongVolumeRenew(void);
void EffectsVolumeRenew(void);
void SongFindSounding(void);
void EffectsFindSounding(void);
void SongBringBack(u16 place);
void SongMoveToFadeOut(void);
void SongStateCopy(s32 *tracks, s32 *toTracks, s32 *state, s32 *toState);
void CommandSongPlay(SoundCommand *command);
void CommandSongPlayKeep(SoundCommand *command);
void CommandSongSwap(SoundCommand *command);
void CommandSongPlayFade(SoundCommand *command);
void CommandSongPlayKeepFade(SoundCommand *command);
void CommandEffectOfScripts(SoundCommand *command);
void CommandEffectTwo(SoundCommand *command);
void CommandEffectThree(SoundCommand *command);
void CommandEffectFour(SoundCommand *command);
void CommandEffectMenu(SoundCommand *command);
void CommandEffectChannel1(SoundCommand *command);
void CommandEffectChannel2(SoundCommand *command);
void CommandEffectChannel3(SoundCommand *command);
void CommandEffectChannel4(SoundCommand *command);
void CommandSongVolume(SoundCommand *command);
void CommandSongVolumeSlide(SoundCommand *command);
void CommandSongVolumeFromTo(SoundCommand *command);
void CommandDiscVolume(SoundCommand *command);
void CommandDiscVolumeSlide(SoundCommand *command);
void CommandDiscVolumeFromTo(SoundCommand *command);
void ChannelVolumeSet(SoundCommand *command, Track *track);
void ChannelVolumeSlide(SoundCommand *command, Track *track);
void CommandVolumeAll(SoundCommand *command);
void CommandVolumeSlideAll(SoundCommand *command);
void CommandVolume1(SoundCommand *command);
void CommandVolumeSlide1(SoundCommand *command);
void CommandVolume2(SoundCommand *command);
void CommandVolumeSlide2(SoundCommand *command);
void CommandVolume3(SoundCommand *command);
void CommandVolumeSlide3(SoundCommand *command);
void CommandVolume4(SoundCommand *command);
void CommandVolumeSlide4(SoundCommand *command);
void ChannelPanSet(SoundCommand *command, Track *track);
void ChannelPanSlide(SoundCommand *command, Track *track);
void CommandPanAll(SoundCommand *command);
void CommandPanSlideAll(SoundCommand *command);
void CommandPan1(SoundCommand *command);
void CommandPanSlide1(SoundCommand *command);
void CommandPan2(SoundCommand *command);
void CommandPanSlide2(SoundCommand *command);
void CommandPan3(SoundCommand *command);
void CommandPanSlide3(SoundCommand *command);
void CommandPan4(SoundCommand *command);
void CommandPanSlide4(SoundCommand *command);
void ChannelPitchSet(SoundCommand *command, Track *track);
void ChannelPitchSlide(SoundCommand *command, Track *track);
void CommandPitchAll(SoundCommand *command);
void CommandPitchSlideAll(SoundCommand *command);
void CommandPitch1(SoundCommand *command);
void CommandPitchSlide1(SoundCommand *command);
void CommandPitch2(SoundCommand *command);
void CommandPitchSlide2(SoundCommand *command);
void CommandPitch3(SoundCommand *command);
void CommandPitchSlide3(SoundCommand *command);
void CommandPitch4(SoundCommand *command);
void CommandPitchSlide4(SoundCommand *command);
void CommandSongTempo(SoundCommand *command);
void CommandSongTempoSlide(SoundCommand *command);
void CommandSongTempoFromTo(SoundCommand *command);
void CommandSongPitch(SoundCommand *command);
void CommandSongPitchSlide(SoundCommand *command);
void CommandSongPitchFromTo(SoundCommand *command);
void CommandSongStop(void);
void CommandEffectsStop(void);
void CommandStereo(void);
void CommandSurround(void);
void CommandMono(void);
void CommandMuteVoices(SoundCommand *command);
void CommandSongCondition(SoundCommand *command);
void CommandSongPause(void);
void CommandSongGoOn(void);
void CommandEffectsPause(void);
void CommandEffectsGoOn(void);
void CommandReverbBalance(SoundCommand *command);
void CommandReverbAmount(SoundCommand *command);
void CommandForgetSong(void);
void CommandForgetBattleSong(void);
void CommandEffectsPutAside(SoundCommand *command);
void CommandEffectsBringBack(void);
void CommandStreamPlay(SoundCommand *command);
void CommandStreamPlayReverb(SoundCommand *command);
void CommandStreamStop(void);
void CommandNothing(void);
void StreamStart(SoundCommand *command);
void StreamVoiceMono(void);
void StreamVoicesStereo(void);
void StreamBeginMono(void);
void StreamBeginStereo(void);
void StreamFillFirstMono(void);
void StreamFillSecondMono(void);
void StreamFillFirstStereo(void);
void StreamFillSecondStereo(void);
void CommandQueueEntry(SoundCommand **entry);
s32 RunSoundCommand(void);
s32 RunSoundCommandAtOnce(SoundCommand *command);
void CommandQueueRun(void);
void VoiceWrite(s32 number, VoiceState *voice);
void DiscVolumeWrite(void);
void TrackSlideSong(Track *track, MusicState *state, s32 voice);
void TrackSlideEffect(Track *track, s32 voice);
void VoiceWorkOutSong(Track *track, s32 voice, u16 number);
void VoicesNoiseWrite(void);
void VoicesReverbWrite(void);
void VoicesModulationWrite(void);
s32 SoundDriverTimer(void);
void TrackSetInstrument(Track *track, s32 instrument);
u8 TrackIsEndless(Track *track);

/* Copies a player with its 24 tracks. */
#define COPY_MUSIC(tracks, toTracks, state, toState) \
    SongStateCopy((s32 *)(tracks), (s32 *)(toTracks), (s32 *)(state), (s32 *)(toState))

#endif

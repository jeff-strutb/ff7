/* The part of the sound driver that runs all the time: it reads the scripts of the tracks and sends the
 * voices to the sound chip. The records are those of sound_driver.h; here are the instruments, the drums,
 * the bits of a note's joining, and the routine of every order a script can give. */
#ifndef SOUND_PLAYER_H
#define SOUND_PLAYER_H

#include "sound_driver.h"

#define KIND_MUSIC 0
#define TRACK_DRUMS 8                   /* the notes choose a drum each */

/* How a note joins the one before: unk6E of a track. */
#define JOIN_SLUR 1                     /* the notes run into one another */
#define JOIN_SLURRED 2                  /* the last note was such a one, so the key stays down */
#define JOIN_FULL_LENGTH 4              /* the key stays down for the whole note */

/* The bytes of a script. */
#define NOTE_LENGTHS 11                 /* each note has this many lengths */
#define FIRST_TIE 132                   /* the note goes on */
#define FIRST_REST 143
#define FIRST_UNUSED 154
#define FIRST_ORDER 0xA0
#define ORDER_END 0xA0
#define ORDER_LOOP_FOR_EVER 202
#define ORDER_ZERO_IS_256 0x100         /* a time of 0 in a script */

#define KEY_UP_EARLY 0x200              /* two ticks, in the high byte of a note's time */
#define BOTH_TIMES_DOWN 0xFEFF          /* takes 1 off both bytes of a note's time */
#define VOICE_ENVELOPE 0xFF00
#define VOICE_INSTRUMENT 0x1FF80        /* all but volume and pitch */
#define VOICE_INSTRUMENT_NO_RELEASE 0x1BB80

#define RUN_FAST 4                      /* sound_driver_flags: the music runs at double speed */

/* An instrument and how its sound swells and fades. The pitches are those of one octave. */
typedef struct {
    /* 0x00 */ s32 start;
    /* 0x04 */ s32 loop;
    /* 0x08 */ u8 attackRate;
    /* 0x09 */ u8 decayRate;
    /* 0x0A */ u8 sustainLevel;
    /* 0x0B */ u8 sustainRate;
    /* 0x0C */ u8 releaseRate;
    /* 0x0D */ u8 attackMode;
    /* 0x0E */ u8 sustainMode;
    /* 0x0F */ u8 releaseMode;
    /* 0x10 */ u32 pitches[12];
} Instrument;                                       /* 0x40 bytes */

/* A drum of a song's set. */
typedef struct {
    /* 0x0 */ u8 instrument;
    /* 0x1 */ u8 note;
    /* 0x2 */ u8 volumeLow;
    /* 0x3 */ u8 volumeHigh;
    /* 0x4 */ u8 pan;
} Drum;                                             /* 0x5 bytes */

/* A track keeps its set of drums where the start of the song was. */
#define DRUMS(track) ((Drum *)(track)->song)

typedef void (*TrackOrder)(Track *track, MusicState *state, s32 voice);

extern TrackOrder track_order_table[];
extern u8 order_sizes_to_note[];
extern u8 order_sizes_to_end[];
extern u16 note_lengths[];
extern s32 driver_time_first;
extern s32 driver_time_second;
extern s32 driver_time_third;
extern s32 driver_time_last;
extern s16 *swing_waves[];
extern s32 driver_time_sum;
extern u16 driver_tick_count;
extern s32 second_music_runs;
extern Instrument instrument_table[];

s32 GetRCnt(u32 counter);
s32 VSync(s32 mode);
void SpuSetNoiseClock(s32 clock);
void SpuSetNoiseVoice(s32 on, u32 voices);
void SpuSetPitchLFOVoice(s32 on, u32 voices);
void SpuSetReverbDepth(SpuReverbAttr *attr);
void SpuSetReverbVoice(s32 on, u32 voices);

void VoiceWorkOutEffect(Track *track, s32 voice);
void VoiceWriteOverlaid(Track *track, s32 free, s32 number);
void VoicesUpdate(void);
void VoicesAddSecond(Track *track, s32 *voicesOut, s32 voices, s32 free);
void VoicesKeyUp(void);
void SoundDriverSlide(void);
void SoundDriverTick(void);
void TrackReadNote(Track *track, MusicState *state, s32 voice);
u8 TrackPeekNote(Track *track);

void OrderTempo(Track *track, MusicState *state, s32 voice);
void OrderTempoSlide(Track *track, MusicState *state, s32 voice);
void OrderReverbDepth(Track *track, MusicState *state, s32 voice);
void OrderReverbDepthSlide(Track *track, MusicState *state, s32 voice);
void OrderInstrumentVolume(Track *track, MusicState *state, s32 voice);
void OrderVolume(Track *track, MusicState *state, s32 voice);
void OrderVolumeSlide(Track *track, MusicState *state, s32 voice);
void OrderOverlayOn(Track *track, MusicState *state, s32 voice);
void OrderOverlayOff(Track *track, MusicState *state, s32 voice);
void OrderBalance(Track *track, MusicState *state, s32 voice);
void OrderBalanceSlide(Track *track, MusicState *state, s32 voice);
void OrderPan(Track *track, MusicState *state, s32 voice);
void OrderPanSlide(Track *track, MusicState *state, s32 voice);
void OrderOctave(Track *track, MusicState *state, s32 voice);
void OrderOctaveUp(Track *track, MusicState *state, s32 voice);
void OrderOctaveDown(Track *track, MusicState *state, s32 voice);
void OrderInstrument(Track *track, MusicState *state, s32 voice);
void OrderInstrumentStreamed(Track *track, MusicState *state, s32 voice);
void OrderEnvelopeReset(Track *track, MusicState *state, s32 voice);
void OrderTranspose(Track *track, MusicState *state, s32 voice);
void OrderTransposeAdd(Track *track, MusicState *state, s32 voice);
void OrderPitchSlide(Track *track, MusicState *state, s32 voice);
void OrderPortamentoOn(Track *track, MusicState *state, s32 voice);
void OrderPortamentoOff(Track *track, MusicState *state, s32 voice);
void OrderFineTune(Track *track, MusicState *state, s32 voice);
void OrderFineTuneAdd(Track *track, MusicState *state, s32 voice);
void OrderVibratoOn(Track *track, MusicState *state, s32 voice);
void OrderVibratoDepth(Track *track, MusicState *state, s32 voice);
void OrderVibratoDepthSlide(Track *track, MusicState *state, s32 voice);
void OrderVibratoOff(Track *track, MusicState *state, s32 voice);
void OrderTremoloOn(Track *track, MusicState *state, s32 voice);
void OrderTremoloDepth(Track *track, MusicState *state, s32 voice);
void OrderTremoloDepthSlide(Track *track, MusicState *state, s32 voice);
void OrderTremoloOff(Track *track, MusicState *state, s32 voice);
void OrderPanSwingOn(Track *track, MusicState *state, s32 voice);
void OrderPanSwingDepth(Track *track, MusicState *state, s32 voice);
void OrderPanSwingDepthSlide(Track *track, MusicState *state, s32 voice);
void OrderPanSwingOff(Track *track, MusicState *state, s32 voice);
void OrderNoiseOn(Track *track, MusicState *state, s32 voice);
void OrderNoiseOff(Track *track, MusicState *state, s32 voice);
void OrderModulationOn(Track *track, MusicState *state, s32 voice);
void OrderModulationOff(Track *track, MusicState *state, s32 voice);
void OrderReverbOn(Track *track, MusicState *state, s32 voice);
void OrderReverbOff(Track *track, MusicState *state, s32 voice);
void OrderSlurOn(Track *track, MusicState *state, s32 voice);
void OrderSlurOff(Track *track, MusicState *state, s32 voice);
void OrderFullLengthOn(Track *track, MusicState *state, s32 voice);
void OrderFullLengthOff(Track *track, MusicState *state, s32 voice);
void OrderNoiseClock(Track *track, MusicState *state, s32 voice);
void OrderAttackRate(Track *track, MusicState *state, s32 voice);
void OrderDecayRate(Track *track, MusicState *state, s32 voice);
void OrderSustainLevel(Track *track, MusicState *state, s32 voice);
void OrderSustainRate(Track *track, MusicState *state, s32 voice);
void OrderReleaseRate(Track *track, MusicState *state, s32 voice);
void OrderAttackMode(Track *track, MusicState *state, s32 voice);
void OrderSustainMode(Track *track, MusicState *state, s32 voice);
void OrderReleaseMode(Track *track, MusicState *state, s32 voice);
void OrderAlternateOn(Track *track, MusicState *state, s32 voice);
void OrderAlternateOff(Track *track, MusicState *state, s32 voice);
void OrderLoopStart(Track *track, MusicState *state, s32 voice);
void OrderLoopEnd(Track *track, MusicState *state, s32 voice);
void OrderLoopJump(Track *track, MusicState *state, s32 voice);
void OrderLoopLeave(Track *track, MusicState *state, s32 voice);
void OrderLoopForever(Track *track, MusicState *state, s32 voice);
void OrderNextLength(Track *track, MusicState *state, s32 voice);
void OrderFixedLength(Track *track, MusicState *state, s32 voice);
void OrderDrumsOn(Track *track, MusicState *state, s32 voice);
void OrderDrumsOff(Track *track, MusicState *state, s32 voice);
void OrderBeat(Track *track, MusicState *state, s32 voice);
void OrderMeasure(Track *track, MusicState *state, s32 voice);
void OrderMusicPause(Track *track, MusicState *state, s32 voice);
void OrderDecayAndSustain(Track *track, MusicState *state, s32 voice);
void OrderNoiseOnTimed(Track *track, MusicState *state, s32 voice);
void OrderNoiseSwitchTimed(Track *track, MusicState *state, s32 voice);
void OrderModulationOnTimed(Track *track, MusicState *state, s32 voice);
void OrderModulationSwitchTimed(Track *track, MusicState *state, s32 voice);
void OrderEffectsOff(Track *track, MusicState *state, s32 voice);
void OrderPitchFromLastOn(Track *track, MusicState *state, s32 voice);
void OrderPitchFromLastOff(Track *track, MusicState *state, s32 voice);
void OrderVolumeFromLastOn(Track *track, MusicState *state, s32 voice);
void OrderVolumeFromLastOff(Track *track, MusicState *state, s32 voice);
void OrderJump(Track *track, MusicState *state, s32 voice);
void OrderJumpOnCondition(Track *track, MusicState *state, s32 voice);
void OrderEnd(Track *track, MusicState *state, s32 voice);

#endif

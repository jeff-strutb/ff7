/* ak_player.h: the part of the sound driver that runs all the time: it reads the scripts of the tracks and sends the
 * voices to the sound chip. The records are those of ak_driver.h; here are the instruments, the drums,
 * the bits of a note's joining, and the routine of every order a script can give. */
#ifndef FF7_AK_PLAYER_H
#define FF7_AK_PLAYER_H

#include "ak_driver.h"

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

#define RUN_FAST 4                      /* ak_sound_driver_flags: the music runs at double speed */

/* An instrument and how its sound swells and fades. The pitches are those of one octave. */
typedef struct {
    s32 start;
    s32 loop;
    u8 attackRate;
    u8 decayRate;
    u8 sustainLevel;
    u8 sustainRate;
    u8 releaseRate;
    u8 attackMode;
    u8 sustainMode;
    u8 releaseMode;
    u32 pitches[12];
} Instrument;

/* A drum of a song's set. */
typedef struct {
    u8 instrument;
    u8 note;
    u8 volumeLow;
    u8 volumeHigh;
    u8 pan;
} Drum;

/* A track keeps its set of drums where the start of the song was. */
#define DRUMS(track) ((Drum *)(track)->song)

typedef void (*TrackOrder)(Track *track, MusicState *state, s32 voice);

extern const TrackOrder ak_track_order_table[256];
extern u8 ak_order_sizes_to_note[256];
extern u8 ak_order_sizes_to_end[256];
extern u16 ak_note_lengths[NOTE_LENGTHS];
extern s16 *ak_swing_waves[256];              /* 16 waves; the numbers above them give the first */
extern u16 ak_driver_tick_count;
extern s32 ak_second_music_runs;
extern Instrument ak_instrument_table[INSTRUMENTS + 128];  /* a script can name 256 */

void ak_VoiceWorkOutEffect(Track *track, s32 voice);
void ak_VoiceWriteOverlaid(Track *track, s32 free, s32 number);
void ak_VoicesUpdate(void);
void ak_VoicesAddSecond(Track *track, s32 *voicesOut, s32 voices, s32 free);
void ak_VoicesKeyUp(void);
void ak_SoundDriverSlide(void);
void ak_SoundDriverTick(void);
void ak_TrackReadNote(Track *track, MusicState *state, s32 voice);
u8 ak_TrackPeekNote(Track *track);

void ak_OrderTempo(Track *track, MusicState *state, s32 voice);
void ak_OrderTempoSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderReverbDepth(Track *track, MusicState *state, s32 voice);
void ak_OrderReverbDepthSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderInstrumentVolume(Track *track, MusicState *state, s32 voice);
void ak_OrderVolume(Track *track, MusicState *state, s32 voice);
void ak_OrderVolumeSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderOverlayOn(Track *track, MusicState *state, s32 voice);
void ak_OrderOverlayOff(Track *track, MusicState *state, s32 voice);
void ak_OrderBalance(Track *track, MusicState *state, s32 voice);
void ak_OrderBalanceSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderPan(Track *track, MusicState *state, s32 voice);
void ak_OrderPanSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderOctave(Track *track, MusicState *state, s32 voice);
void ak_OrderOctaveUp(Track *track, MusicState *state, s32 voice);
void ak_OrderOctaveDown(Track *track, MusicState *state, s32 voice);
void ak_OrderInstrument(Track *track, MusicState *state, s32 voice);
void ak_OrderInstrumentStreamed(Track *track, MusicState *state, s32 voice);
void ak_OrderEnvelopeReset(Track *track, MusicState *state, s32 voice);
void ak_OrderTranspose(Track *track, MusicState *state, s32 voice);
void ak_OrderTransposeAdd(Track *track, MusicState *state, s32 voice);
void ak_OrderPitchSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderPortamentoOn(Track *track, MusicState *state, s32 voice);
void ak_OrderPortamentoOff(Track *track, MusicState *state, s32 voice);
void ak_OrderFineTune(Track *track, MusicState *state, s32 voice);
void ak_OrderFineTuneAdd(Track *track, MusicState *state, s32 voice);
void ak_OrderVibratoOn(Track *track, MusicState *state, s32 voice);
void ak_OrderVibratoDepth(Track *track, MusicState *state, s32 voice);
void ak_OrderVibratoDepthSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderVibratoOff(Track *track, MusicState *state, s32 voice);
void ak_OrderTremoloOn(Track *track, MusicState *state, s32 voice);
void ak_OrderTremoloDepth(Track *track, MusicState *state, s32 voice);
void ak_OrderTremoloDepthSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderTremoloOff(Track *track, MusicState *state, s32 voice);
void ak_OrderPanSwingOn(Track *track, MusicState *state, s32 voice);
void ak_OrderPanSwingDepth(Track *track, MusicState *state, s32 voice);
void ak_OrderPanSwingDepthSlide(Track *track, MusicState *state, s32 voice);
void ak_OrderPanSwingOff(Track *track, MusicState *state, s32 voice);
void ak_OrderNoiseOn(Track *track, MusicState *state, s32 voice);
void ak_OrderNoiseOff(Track *track, MusicState *state, s32 voice);
void ak_OrderModulationOn(Track *track, MusicState *state, s32 voice);
void ak_OrderModulationOff(Track *track, MusicState *state, s32 voice);
void ak_OrderReverbOn(Track *track, MusicState *state, s32 voice);
void ak_OrderReverbOff(Track *track, MusicState *state, s32 voice);
void ak_OrderSlurOn(Track *track, MusicState *state, s32 voice);
void ak_OrderSlurOff(Track *track, MusicState *state, s32 voice);
void ak_OrderFullLengthOn(Track *track, MusicState *state, s32 voice);
void ak_OrderFullLengthOff(Track *track, MusicState *state, s32 voice);
void ak_OrderNoiseClock(Track *track, MusicState *state, s32 voice);
void ak_OrderAttackRate(Track *track, MusicState *state, s32 voice);
void ak_OrderDecayRate(Track *track, MusicState *state, s32 voice);
void ak_OrderSustainLevel(Track *track, MusicState *state, s32 voice);
void ak_OrderSustainRate(Track *track, MusicState *state, s32 voice);
void ak_OrderReleaseRate(Track *track, MusicState *state, s32 voice);
void ak_OrderAttackMode(Track *track, MusicState *state, s32 voice);
void ak_OrderSustainMode(Track *track, MusicState *state, s32 voice);
void ak_OrderReleaseMode(Track *track, MusicState *state, s32 voice);
void ak_OrderAlternateOn(Track *track, MusicState *state, s32 voice);
void ak_OrderAlternateOff(Track *track, MusicState *state, s32 voice);
void ak_OrderLoopStart(Track *track, MusicState *state, s32 voice);
void ak_OrderLoopEnd(Track *track, MusicState *state, s32 voice);
void ak_OrderLoopJump(Track *track, MusicState *state, s32 voice);
void ak_OrderLoopLeave(Track *track, MusicState *state, s32 voice);
void ak_OrderLoopForever(Track *track, MusicState *state, s32 voice);
void ak_OrderNextLength(Track *track, MusicState *state, s32 voice);
void ak_OrderFixedLength(Track *track, MusicState *state, s32 voice);
void ak_OrderDrumsOn(Track *track, MusicState *state, s32 voice);
void ak_OrderDrumsOff(Track *track, MusicState *state, s32 voice);
void ak_OrderBeat(Track *track, MusicState *state, s32 voice);
void ak_OrderMeasure(Track *track, MusicState *state, s32 voice);
void ak_OrderMusicPause(Track *track, MusicState *state, s32 voice);
void ak_OrderDecayAndSustain(Track *track, MusicState *state, s32 voice);
void ak_OrderNoiseOnTimed(Track *track, MusicState *state, s32 voice);
void ak_OrderNoiseSwitchTimed(Track *track, MusicState *state, s32 voice);
void ak_OrderModulationOnTimed(Track *track, MusicState *state, s32 voice);
void ak_OrderModulationSwitchTimed(Track *track, MusicState *state, s32 voice);
void ak_OrderEffectsOff(Track *track, MusicState *state, s32 voice);
void ak_OrderPitchFromLastOn(Track *track, MusicState *state, s32 voice);
void ak_OrderPitchFromLastOff(Track *track, MusicState *state, s32 voice);
void ak_OrderVolumeFromLastOn(Track *track, MusicState *state, s32 voice);
void ak_OrderVolumeFromLastOff(Track *track, MusicState *state, s32 voice);
void ak_OrderJump(Track *track, MusicState *state, s32 voice);
void ak_OrderJumpOnCondition(Track *track, MusicState *state, s32 voice);
void ak_OrderEnd(Track *track, MusicState *state, s32 voice);
void ak_OrderUnused(Track *track, MusicState *state, s32 voice);

/* A division whose divisor can be 0: the original's processor then gives all ones. */
static inline u32 ak_divide(u32 a, u32 b)
{
    return b ? a / b : 0xFFFFFFFF;
}

#endif

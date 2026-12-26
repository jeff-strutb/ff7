/* What the sound driver keeps between its ticks, its tables of commands and orders, and those tables that
 * are the original's data: they are read from DRIVER.TAB, a piece of its executable. */
#include "ak_player.h"
#include "../os/quick_io.h"
#include <string.h>

/* Two songs, as on the original: the one that plays and the one that fades out. The credits' are longer
 * than one place and run into the second, which nothing uses then; a third is for the end of a copy. */
#define SONG_DATA (3 * SONG_WORDS)

u8 ak_track_end_script[4];
u8 ak_silent_samples[32];
s16 ak_pan_left[256];
s16 ak_pan_right[256];
s32 ak_stream_voices;
u32 ak_stream_loop_size;
u32 ak_stream_flags;
s32 ak_music_pitch_step;
s32 ak_music_volume_step;
s32 ak_music_tempo_step;
u16 ak_music_pitch_time;
s16 ak_music_volume_time;
u16 ak_music_tempo_time;
s32 ak_music_volume;
s32 ak_second_music_voices;
u16 ak_reverb_balance;
u16 ak_effect_offsets[0x800];
u8 ak_effect_scripts[EFFECT_FILE_BYTES - 0x1000];
s32 ak_sound_queue_locked;
s32 ak_stream_volume;
s32 ak_stream_pan;
s32 ak_disc_volume_step;
u16 ak_reverb_amount;
u16 ak_music_fade_ticks;
u16 ak_disc_volume_time;
s32 ak_disc_volume;
s32 ak_muted_voices;
const u8 *ak_stream_data;
s32 ak_music_pitch_change;
s32 ak_music_tempo_change;
s32 ak_sound_driver_flags;
const u8 *ak_stream_loop_data;
u32 ak_stream_left;
s32 ak_sound_queue_count;
VoiceState ak_loose_voice[1];
Track ak_kept_tracks[2][VOICES];
SoundCommand ak_sound_queue[QUEUE];
MusicState ak_kept_music[2];
s32 ak_song_data[SONG_DATA];
Track ak_all_tracks[1 + TRACKS];
EffectState ak_effect_player[1];
SoundCommand ak_sound_command[1];
MusicState ak_music_player[2];
SpuReverbAttr ak_reverb_attributes;
SpuCommonAttr ak_sound_chip_attributes;
VoiceFade ak_voice_fades[VOICES];
u8 ak_order_sizes_to_note[256];
u8 ak_order_sizes_to_end[256];
u16 ak_note_lengths[NOTE_LENGTHS];
s16 *ak_swing_waves[256];
u16 ak_driver_tick_count;
s32 ak_second_music_runs;
Instrument ak_instrument_table[INSTRUMENTS + 128];
s32 ak_music_percent = 100, ak_effects_percent = 100;

/* Every other number has ak_CommandNothing on the original, which does nothing. */
void (*const ak_sound_command_table[256])(SoundCommand *command) = {
    [16] = ak_CommandSongPlay,
    [20] = ak_CommandSongPlayKeep,
    [21] = ak_CommandSongSwap,
    [24] = ak_CommandSongPlayFade,
    [25] = ak_CommandSongPlayKeepFade,
    [32] = ak_CommandEffectChannel1,
    [33] = ak_CommandEffectTwo,
    [34] = ak_CommandEffectThree,
    [35] = ak_CommandEffectFour,
    [40] = ak_CommandEffectChannel1,
    [41] = ak_CommandEffectChannel2,
    [42] = ak_CommandEffectChannel3,
    [43] = ak_CommandEffectChannel4,
    [48] = ak_CommandEffectMenu,
    [52] = ak_CommandEffectOfScripts,
    [128] = ak_CommandStereo,
    [129] = ak_CommandMono,
    [130] = ak_CommandSurround,
    [144] = ak_CommandMuteVoices,
    [146] = ak_CommandSongCondition,
    [154] = ak_CommandSongGoOn,
    [155] = ak_CommandSongPause,
    [156] = ak_CommandEffectsGoOn,
    [157] = ak_CommandEffectsPause,
    [160] = ak_CommandVolume1,
    [161] = ak_CommandVolume2,
    [162] = ak_CommandVolume3,
    [163] = ak_CommandVolume4,
    [164] = ak_CommandVolumeSlide1,
    [165] = ak_CommandVolumeSlide2,
    [166] = ak_CommandVolumeSlide3,
    [167] = ak_CommandVolumeSlide4,
    [168] = ak_CommandPan1,
    [169] = ak_CommandPan2,
    [170] = ak_CommandPan3,
    [171] = ak_CommandPan4,
    [172] = ak_CommandPanSlide1,
    [173] = ak_CommandPanSlide2,
    [174] = ak_CommandPanSlide3,
    [175] = ak_CommandPanSlide4,
    [176] = ak_CommandPitch1,
    [177] = ak_CommandPitch2,
    [178] = ak_CommandPitch3,
    [179] = ak_CommandPitch4,
    [180] = ak_CommandPitchSlide1,
    [181] = ak_CommandPitchSlide2,
    [182] = ak_CommandPitchSlide3,
    [183] = ak_CommandPitchSlide4,
    [184] = ak_CommandVolumeAll,
    [185] = ak_CommandVolumeSlideAll,
    [186] = ak_CommandPanAll,
    [187] = ak_CommandPanSlideAll,
    [188] = ak_CommandPitchAll,
    [189] = ak_CommandPitchSlideAll,
    [192] = ak_CommandSongVolume,
    [193] = ak_CommandSongVolumeSlide,
    [194] = ak_CommandSongVolumeFromTo,
    [200] = ak_CommandDiscVolume,
    [201] = ak_CommandDiscVolumeSlide,
    [202] = ak_CommandDiscVolumeFromTo,
    [208] = ak_CommandSongTempo,
    [209] = ak_CommandSongTempoSlide,
    [210] = ak_CommandSongTempoFromTo,
    [212] = ak_CommandSongPitch,
    [213] = ak_CommandSongPitchSlide,
    [214] = ak_CommandSongPitchFromTo,
    [224] = ak_CommandReverbBalance,
    [228] = ak_CommandReverbAmount,
    [240] = ak_CommandSongStop,
    [241] = ak_CommandEffectsStop,
    [242] = ak_CommandForgetSong,
    [243] = ak_CommandForgetBattleSong,
    [244] = ak_CommandEffectsPutAside,
    [245] = ak_CommandEffectsBringBack,
    [248] = ak_CommandStreamPlay,
    [249] = ak_CommandStreamPlayReverb,
    [250] = ak_CommandStreamStop,
};

#define O(name) ak_Order##name
const TrackOrder ak_track_order_table[256] = {
    [FIRST_ORDER] =
    O(End), O(Instrument), O(NextLength), O(InstrumentVolume), O(PitchSlide), O(Octave), O(OctaveUp),
    O(OctaveDown), O(Volume), O(VolumeSlide), O(Pan), O(PanSlide), O(NoiseClock), O(AttackRate), O(DecayRate),
    O(SustainLevel), O(DecayAndSustain), O(SustainRate), O(ReleaseRate), O(EnvelopeReset), O(VibratoOn),
    O(VibratoDepth), O(VibratoOff), O(AttackMode), O(TremoloOn), O(TremoloDepth), O(TremoloOff), O(SustainMode),
    O(PanSwingOn), O(PanSwingDepth), O(PanSwingOff), O(ReleaseMode), O(Transpose), O(TransposeAdd), O(ReverbOn),
    O(ReverbOff), O(NoiseOn), O(NoiseOff), O(ModulationOn), O(ModulationOff), O(LoopStart), O(LoopEnd),
    O(LoopForever), O(EffectsOff), O(SlurOn), O(SlurOff), O(NoiseOnTimed), O(NoiseSwitchTimed), O(FullLengthOn),
    O(FullLengthOff), O(ModulationOnTimed), O(ModulationSwitchTimed), O(PitchFromLastOn), O(PitchFromLastOff),
    O(VolumeFromLastOn), O(VolumeFromLastOff), O(FineTune), O(FineTuneAdd), O(PortamentoOn), O(PortamentoOff),
    O(FixedLength), O(VibratoDepthSlide), O(TremoloDepthSlide), O(PanSwingDepthSlide), O(Unused), O(Unused),
    O(Unused), O(Unused), O(Unused), O(Unused), O(Unused), O(Unused), O(Tempo), O(TempoSlide), O(ReverbDepth),
    O(ReverbDepthSlide), O(DrumsOn), O(DrumsOff), O(Jump), O(JumpOnCondition), O(LoopJump), O(LoopLeave),
    O(InstrumentStreamed), O(MusicPause), O(OverlayOn), O(OverlayOff), O(Balance), O(BalanceSlide),
    O(AlternateOn), O(AlternateOff), O(Unused), O(Unused), O(Unused), O(Beat), O(Measure), O(Unused),
};
#undef O

/* Where DRIVER.TAB begins in the original's memory, and what lies where. */
#define TABLE 0x800498A8
#define TABLE_BYTES 3460
#define SIZES_TO_NOTE 0x800498A8
#define SIZES_TO_END 0x800499A8
#define LENGTHS 0x80049C28
#define END_SCRIPT 0x80049C40
#define PAN_LEFT 0x80049C44
#define PAN_RIGHT 0x80049E44
#define WAVES 0x8004A044
#define WAVE_PLACES 0x8004A5CC
#define SILENCE 0x8004A60C
#define WAVE_VALUES ((WAVE_PLACES - WAVES) / 2)

static s16 wave_values[WAVE_VALUES];

static u32 half(const u8 *table, u32 address)
{
    return table[address - TABLE] | table[address - TABLE + 1] << 8;
}

s32 ak_TablesLoad(const u8 *table, u32 size)
{
    s32 i;
    u32 at;

    if (size != TABLE_BYTES || table[END_SCRIPT - TABLE] != ORDER_END) {
        return 0;
    }
    memcpy(ak_order_sizes_to_note, table + (SIZES_TO_NOTE - TABLE), 256);
    memcpy(ak_order_sizes_to_end, table + (SIZES_TO_END - TABLE), 256);
    memcpy(ak_track_end_script, table + (END_SCRIPT - TABLE), 4);
    memcpy(ak_silent_samples, table + (SILENCE - TABLE), 32);
    for (i = 0; i < NOTE_LENGTHS; i++) {
        ak_note_lengths[i] = half(table, LENGTHS + i * 2);
    }
    for (i = 0; i < 256; i++) {
        ak_pan_left[i] = half(table, PAN_LEFT + i * 2);
        ak_pan_right[i] = half(table, PAN_RIGHT + i * 2);
    }
    for (i = 0; i < (s32)WAVE_VALUES; i++) {
        wave_values[i] = half(table, WAVES + i * 2);
    }
    for (i = 0; i < 256; i++) {
        at = WAVE_PLACES + (i < 16 ? i : 0) * 4;
        at = half(table, at) | half(table, at + 2) << 16;
        if (at < WAVES || at >= WAVE_PLACES) {
            return 0;
        }
        ak_swing_waves[i] = &wave_values[(at - WAVES) / 2];
    }
    return 1;
}

/* ---- the quick save: all but the tables, which every start reads again, the player's volumes, and the
 * commands, which sound.c keeps. */
static void quick_tracks(quick_io *q, Track *t, int n)
{
    int i;
    for (; n > 0; n--, t++) {
        quick_bytes(q, t, sizeof *t);
        quick_ptr(q, &t->script);
        for (i = 0; i < 4; i++)
            quick_ptr(q, &t->loopStarts[i]);
        quick_ptr(q, &t->song);
        quick_ptr(q, &t->vibratoWave);
        quick_ptr(q, &t->tremoloWave);
        quick_ptr(q, &t->panSwingWave);
    }
}

void ak_quick(quick_io *q)
{
#define KEEP(name) quick_bytes(q, &name, sizeof name)
    KEEP(ak_stream_voices);
    KEEP(ak_stream_loop_size);
    KEEP(ak_stream_flags);
    KEEP(ak_music_pitch_step);
    KEEP(ak_music_volume_step);
    KEEP(ak_music_tempo_step);
    KEEP(ak_music_pitch_time);
    KEEP(ak_music_volume_time);
    KEEP(ak_music_tempo_time);
    KEEP(ak_music_volume);
    KEEP(ak_second_music_voices);
    KEEP(ak_reverb_balance);
    KEEP(ak_sound_queue_locked);
    KEEP(ak_stream_volume);
    KEEP(ak_stream_pan);
    KEEP(ak_disc_volume_step);
    KEEP(ak_reverb_amount);
    KEEP(ak_music_fade_ticks);
    KEEP(ak_disc_volume_time);
    KEEP(ak_disc_volume);
    KEEP(ak_muted_voices);
    KEEP(ak_music_pitch_change);
    KEEP(ak_music_tempo_change);
    KEEP(ak_sound_driver_flags);
    KEEP(ak_stream_left);
    KEEP(ak_sound_queue_count);
    KEEP(ak_loose_voice);
    KEEP(ak_kept_music);
    KEEP(ak_song_data);
    KEEP(ak_effect_player);
    KEEP(ak_music_player);
    KEEP(ak_reverb_attributes);
    KEEP(ak_sound_chip_attributes);
    KEEP(ak_voice_fades);
    KEEP(ak_driver_tick_count);
    KEEP(ak_second_music_runs);
    KEEP(ak_instrument_table);
#undef KEEP
    quick_ptr(q, &ak_stream_data);
    quick_ptr(q, &ak_stream_loop_data);
    quick_tracks(q, ak_all_tracks, 1 + TRACKS);
    quick_tracks(q, ak_kept_tracks[0], 2 * VOICES);
}

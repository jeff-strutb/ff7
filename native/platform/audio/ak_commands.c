/* The commands of the sound driver. The game numbers them; the driver's queue calls the routine with
 * that number, with the command's record. Values for volume, pan and pitch exist for each of the four
 * effect channels and for all of them; each comes in two forms, at once and over a number of ticks. */
#include "ak_driver.h"

/* The four channels of effects, a pair of tracks each. */
#define CHANNEL_1 (&ak_effect_tracks[4])
#define CHANNEL_2 (&ak_effect_tracks[2])
#define CHANNEL_3 (&ak_effect_tracks[0])
#define CHANNEL_4 (&ak_effect_tracks[6])

#define TO_UPPER(value) ((value) << 16)
#define STEPS(value) ((value) ? (value) : 1)

/* Command 16: plays a song. */
void ak_CommandSongPlay(SoundCommand *command)
{
    ak_SongCopyIn(command->data[0], command->args[1]);
    if (ak_music_player->songId == BATTLE_SONG) {
        ak_SongFindSounding();
        COPY_MUSIC(ak_sound_tracks, ak_kept_tracks[1], ak_music_player, &ak_kept_music[1]);
    }
    ak_SongStop();
    if (ak_kept_music->songId != 0 && ak_kept_music->songId == (u16)command->args[2]) {
        ak_SongBringBack(0);
    } else if (ak_kept_music[1].songId != 0 && ak_kept_music[1].songId == (u16)command->args[2]) {
        ak_SongBringBack(1);
    } else {
        ak_SongStart();
    }
    ak_music_player->songId = command->args[2];
}

/* Command 20: plays a song from its beginning and keeps the one before. */
void ak_CommandSongPlayKeep(SoundCommand *command)
{
    ak_SongCopyIn(command->data[0], command->args[1]);
    ak_SongFindSounding();
    if (ak_music_player->songId != 0) {
        if (ak_music_player->songId == BATTLE_SONG) {
            COPY_MUSIC(ak_sound_tracks, ak_kept_tracks[1], ak_music_player, &ak_kept_music[1]);
        } else {
            COPY_MUSIC(ak_sound_tracks, ak_kept_tracks[0], ak_music_player, &ak_kept_music[0]);
        }
    }
    ak_SongStop();
    ak_SongStart();
    ak_music_player->songId = command->args[2];
}

/* Command 21: keeps the song that plays and goes on with another one that was kept. */
void ak_CommandSongSwap(SoundCommand *command)
{
    ak_sound_driver_flags &= ~EFFECTS_PUT_ASIDE;
    ak_SongCopyIn(command->data[0], command->args[1]);
    ak_SongFindSounding();
    if (ak_kept_music[0].songId == (u16)command->args[2]) {
        COPY_MUSIC(ak_sound_tracks, &ak_sound_tracks[SECOND_MUSIC], ak_music_player, &ak_music_player[1]);
        ak_SongStop();
        ak_SongBringBack(0);
        if (ak_music_player[1].songId == BATTLE_SONG) {
            COPY_MUSIC(&ak_sound_tracks[SECOND_MUSIC], ak_kept_tracks[1], &ak_music_player[1], &ak_kept_music[1]);
        } else {
            COPY_MUSIC(&ak_sound_tracks[SECOND_MUSIC], ak_kept_tracks[0], &ak_music_player[1], &ak_kept_music[0]);
        }
    } else if (ak_kept_music[1].songId == (u16)command->args[2]) {
        COPY_MUSIC(ak_sound_tracks, &ak_sound_tracks[SECOND_MUSIC], ak_music_player, &ak_music_player[1]);
        ak_SongStop();
        ak_SongBringBack(1);
        if (ak_music_player[1].songId == BATTLE_SONG) {
            COPY_MUSIC(&ak_sound_tracks[SECOND_MUSIC], ak_kept_tracks[1], &ak_music_player[1], &ak_kept_music[1]);
        } else {
            COPY_MUSIC(&ak_sound_tracks[SECOND_MUSIC], ak_kept_tracks[0], &ak_music_player[1], &ak_kept_music[0]);
        }
    } else {
        if (ak_music_player->songId != 0) {
            if (ak_music_player->songId == BATTLE_SONG) {
                COPY_MUSIC(ak_sound_tracks, ak_kept_tracks[1], ak_music_player, &ak_kept_music[1]);
            } else {
                COPY_MUSIC(ak_sound_tracks, ak_kept_tracks[0], ak_music_player, &ak_kept_music[0]);
            }
        }
        ak_SongStop();
        ak_SongStart();
    }
    ak_music_player[1].alternateVoices = 0;
    ak_music_player[1].overlayVoices = 0;
    ak_music_player[1].active = 0;
    ak_music_player->songId = command->args[2];
}

/* Command 24: as command 16, and the song before fades out under the new one. */
void ak_CommandSongPlayFade(SoundCommand *command)
{
    if (ak_music_player->songId != 0) {
        ak_music_fade_ticks = command->args[3] ? command->args[3] : 16;
        ak_SongMoveToFadeOut();
    }
    ak_CommandSongPlay(command);
}

/* Command 25: as command 20, and the song before fades out under the new one. */
void ak_CommandSongPlayKeepFade(SoundCommand *command)
{
    if (ak_music_player->songId != 0) {
        ak_music_fade_ticks = command->args[3] ? command->args[3] : 16;
        ak_SongMoveToFadeOut();
    }
    ak_CommandSongPlayKeep(command);
}

/* Command 52: plays an effect from scripts that the game hands over. */
void ak_CommandEffectOfScripts(SoundCommand *command)
{
    ak_EffectsMakeRoom(4, 1);
    ak_EffectStart(PAN_MIDDLE, 52, (u8 *)command->data[0], (u8 *)command->data[1]);
}

/* Command 33: plays two effects as one, on the channels 2 and 1. */
void ak_CommandEffectTwo(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    ak_EffectsMakeRoom(4, 2);
    ak_EffectFindScripts(&first, &second, command->args[1]);
    ak_EffectStart(command->args[0], 50, first, second);
    ak_EffectFindScripts(&first, &second, command->args[2]);
    ak_EffectStart(command->args[0], 52, first, second);
}

/* Command 34: plays three effects as one, on the channels 3, 2 and 1. */
void ak_CommandEffectThree(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    ak_EffectsMakeRoom(4, 3);
    ak_StreamStop();
    ak_EffectFindScripts(&first, &second, command->args[1]);
    ak_EffectStart(command->args[0], 48, first, second);
    ak_EffectFindScripts(&first, &second, command->args[2]);
    ak_EffectStart(command->args[0], 50, first, second);
    ak_EffectFindScripts(&first, &second, command->args[3]);
    ak_EffectStart(command->args[0], 52, first, second);
}

/* Command 35: plays four effects as one, on all channels. */
void ak_CommandEffectFour(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    ak_EffectsMakeRoom(6, 4);
    ak_StreamStop();
    ak_EffectFindScripts(&first, &second, command->args[1]);
    ak_EffectStart(command->args[0], 48, first, second);
    ak_EffectFindScripts(&first, &second, command->args[2]);
    ak_EffectStart(command->args[0], 50, first, second);
    ak_EffectFindScripts(&first, &second, command->args[3]);
    ak_EffectStart(command->args[0], 52, first, second);
    ak_EffectFindScripts(&first, &second, command->args[4]);
    ak_EffectStart(command->args[0], 54, first, second);
}

/* Command 48: plays a sound of the menu. */
void ak_CommandEffectMenu(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    ak_EffectsMakeRoom(6, 1);
    ak_EffectFindScripts(&first, &second, command->args[0]);
    ak_EffectStartMenu(first, second);
}

/* Command 32 and 40: plays an effect on channel 1. */
void ak_CommandEffectChannel1(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    ak_EffectsMakeRoom(4, 1);
    ak_EffectFindScripts(&first, &second, command->args[1]);
    ak_EffectStart(command->args[0], 52, first, second);
}

/* Command 41: plays an effect on channel 2. */
void ak_CommandEffectChannel2(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    ak_EffectsMakeRoom(2, 1);
    ak_EffectFindScripts(&first, &second, command->args[1]);
    ak_EffectStart(command->args[0], 50, first, second);
}

/* Command 42: plays an effect on channel 3. */
void ak_CommandEffectChannel3(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    ak_EffectsMakeRoom(0, 1);
    ak_StreamStop();
    ak_EffectFindScripts(&first, &second, command->args[1]);
    ak_EffectStart(command->args[0], 48, first, second);
}

/* Command 43: plays an effect on channel 4. */
void ak_CommandEffectChannel4(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    ak_EffectsMakeRoom(6, 1);
    ak_EffectFindScripts(&first, &second, command->args[1]);
    ak_EffectStart(command->args[0], 54, first, second);
}

/* Command 192: sets the volume of the music. */
void ak_CommandSongVolume(SoundCommand *command)
{
    ak_music_volume_time = 0;
    ak_music_volume = TO_UPPER(command->args[0] & 0x7F);
    ak_SongVolumeRenew();
}

/* Command 193: fades the music to another volume. */
void ak_CommandSongVolumeSlide(SoundCommand *command)
{
    s32 steps;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    ak_music_volume_time = steps;
    ak_music_volume_step = (TO_UPPER(command->args[1] & 0x7F) - ak_music_volume) / steps;
    ak_SongVolumeRenew();
}

/* Command 194: fades the music from one volume to another. */
void ak_CommandSongVolumeFromTo(SoundCommand *command)
{
    s32 steps;
    s32 first;
    s32 last;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    last = TO_UPPER(command->args[2] & 0x7F);
    first = TO_UPPER(command->args[1] & 0x7F);
    ak_music_volume_time = steps;
    ak_music_volume = first;
    ak_music_volume_step = (last - first) / steps;
    ak_SongVolumeRenew();
}

/* Command 200: sets the volume of the disc's own sound. */
void ak_CommandDiscVolume(SoundCommand *command)
{
    ak_disc_volume_time = 0;
    ak_disc_volume = TO_UPPER((u16)command->args[0]);
    ak_DiscVolumeWrite();
}

/* Command 201: fades the disc's own sound to another volume. */
void ak_CommandDiscVolumeSlide(SoundCommand *command)
{
    s32 steps;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    ak_disc_volume_time = steps;
    ak_disc_volume_step = (TO_UPPER((u16)command->args[1]) - ak_disc_volume) / steps;
}

/* Command 202: fades the disc's own sound from one volume to another. */
void ak_CommandDiscVolumeFromTo(SoundCommand *command)
{
    s32 steps;
    s32 first;
    s32 last;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    last = TO_UPPER((u16)command->args[2]);
    first = TO_UPPER((u16)command->args[1]);
    ak_disc_volume_time = steps;
    ak_disc_volume = first;
    ak_disc_volume_step = (last - first) / steps;
}

/* Sets the volume of one effect channel. */
void ak_ChannelVolumeSet(SoundCommand *command, Track *track)
{
    track[0].balance = track[1].balance = (command->args[0] & 0x7F) << 8;
    track[1].balanceTime = 0;
    track[0].balanceTime = 0;
    track[0].voice.mask |= VOICE_VOLUME;
    track[1].voice.mask |= VOICE_VOLUME;
}

/* Lets the volume of one effect channel slide to another value. */
void ak_ChannelVolumeSlide(SoundCommand *command, Track *track)
{
    s16 steps;

    steps = STEPS(command->args[0]);
    track[0].balanceStep = (s16)(((command->args[1] & 0x7F) << 8) - track[0].balance) / steps;
    track[1].balanceStep = (s16)(((command->args[1] & 0x7F) << 8) - track[1].balance) / steps;
    track[1].balanceTime = steps;
    track[0].balanceTime = steps;
}

/* Command 184: sets the volume of all effects. */
void ak_CommandVolumeAll(SoundCommand *command)
{
    ak_ChannelVolumeSet(command, CHANNEL_4);
    ak_ChannelVolumeSet(command, CHANNEL_1);
    ak_ChannelVolumeSet(command, CHANNEL_2);
    ak_ChannelVolumeSet(command, CHANNEL_3);
}

/* Command 185: fades the volume of all effects. */
void ak_CommandVolumeSlideAll(SoundCommand *command)
{
    ak_ChannelVolumeSlide(command, CHANNEL_4);
    ak_ChannelVolumeSlide(command, CHANNEL_1);
    ak_ChannelVolumeSlide(command, CHANNEL_2);
    ak_ChannelVolumeSlide(command, CHANNEL_3);
}

/* Command 160: sets the volume of effect channel 1. */
void ak_CommandVolume1(SoundCommand *command)
{
    ak_ChannelVolumeSet(command, CHANNEL_1);
}

/* Command 164: fades the volume of effect channel 1. */
void ak_CommandVolumeSlide1(SoundCommand *command)
{
    ak_ChannelVolumeSlide(command, CHANNEL_1);
}

/* Command 161: sets the volume of effect channel 2. */
void ak_CommandVolume2(SoundCommand *command)
{
    ak_ChannelVolumeSet(command, CHANNEL_2);
}

/* Command 165: fades the volume of effect channel 2. */
void ak_CommandVolumeSlide2(SoundCommand *command)
{
    ak_ChannelVolumeSlide(command, CHANNEL_2);
}

/* Command 162: sets the volume of effect channel 3. */
void ak_CommandVolume3(SoundCommand *command)
{
    ak_ChannelVolumeSet(command, CHANNEL_3);
}

/* Command 166: fades the volume of effect channel 3. */
void ak_CommandVolumeSlide3(SoundCommand *command)
{
    ak_ChannelVolumeSlide(command, CHANNEL_3);
}

/* Command 163: sets the volume of effect channel 4. */
void ak_CommandVolume4(SoundCommand *command)
{
    ak_ChannelVolumeSet(command, CHANNEL_4);
}

/* Command 167: fades the volume of effect channel 4. */
void ak_CommandVolumeSlide4(SoundCommand *command)
{
    ak_ChannelVolumeSlide(command, CHANNEL_4);
}

/* Sets the pan of one effect channel. */
void ak_ChannelPanSet(SoundCommand *command, Track *track)
{
    track[0].pan = track[1].pan = (command->args[0] & 0x7F) << 8;
    track[1].panTime = 0;
    track[0].panTime = 0;
    track[0].voice.mask |= VOICE_VOLUME;
    track[1].voice.mask |= VOICE_VOLUME;
}

/* Lets the pan of one effect channel slide to another value. */
void ak_ChannelPanSlide(SoundCommand *command, Track *track)
{
    s16 steps;

    steps = STEPS(command->args[0]);
    track[0].panStep = (s16)(((command->args[1] & 0x7F) << 8) - track[0].pan) / steps;
    track[1].panStep = (s16)(((command->args[1] & 0x7F) << 8) - track[1].pan) / steps;
    track[1].panTime = steps;
    track[0].panTime = steps;
}

/* Command 186: sets the pan of all effects. */
void ak_CommandPanAll(SoundCommand *command)
{
    ak_ChannelPanSet(command, CHANNEL_4);
    ak_ChannelPanSet(command, CHANNEL_1);
    ak_ChannelPanSet(command, CHANNEL_2);
    ak_ChannelPanSet(command, CHANNEL_3);
}

/* Command 187: moves the pan of all effects. */
void ak_CommandPanSlideAll(SoundCommand *command)
{
    ak_ChannelPanSlide(command, CHANNEL_4);
    ak_ChannelPanSlide(command, CHANNEL_1);
    ak_ChannelPanSlide(command, CHANNEL_2);
    ak_ChannelPanSlide(command, CHANNEL_3);
}

/* Command 168: sets the pan of effect channel 1. */
void ak_CommandPan1(SoundCommand *command)
{
    ak_ChannelPanSet(command, CHANNEL_1);
}

/* Command 172: moves the pan of effect channel 1. */
void ak_CommandPanSlide1(SoundCommand *command)
{
    ak_ChannelPanSlide(command, CHANNEL_1);
}

/* Command 169: sets the pan of effect channel 2. */
void ak_CommandPan2(SoundCommand *command)
{
    ak_ChannelPanSet(command, CHANNEL_2);
}

/* Command 173: moves the pan of effect channel 2. */
void ak_CommandPanSlide2(SoundCommand *command)
{
    ak_ChannelPanSlide(command, CHANNEL_2);
}

/* Command 170: sets the pan of effect channel 3. */
void ak_CommandPan3(SoundCommand *command)
{
    ak_ChannelPanSet(command, CHANNEL_3);
}

/* Command 174: moves the pan of effect channel 3. */
void ak_CommandPanSlide3(SoundCommand *command)
{
    ak_ChannelPanSlide(command, CHANNEL_3);
}

/* Command 171: sets the pan of effect channel 4. */
void ak_CommandPan4(SoundCommand *command)
{
    ak_ChannelPanSet(command, CHANNEL_4);
}

/* Command 175: moves the pan of effect channel 4. */
void ak_CommandPanSlide4(SoundCommand *command)
{
    ak_ChannelPanSlide(command, CHANNEL_4);
}

/* Shifts the pitch of one effect channel. */
void ak_ChannelPitchSet(SoundCommand *command, Track *track)
{
    track[0].pitchShift = track[1].pitchShift = (s8)command->args[0] << 8;
    track[1].pitchShiftTime = 0;
    track[0].pitchShiftTime = 0;
    track[0].voice.mask |= VOICE_PITCH;
    track[1].voice.mask |= VOICE_PITCH;
}

/* Lets the pitch of one effect channel slide to another shift. */
void ak_ChannelPitchSlide(SoundCommand *command, Track *track)
{
    s32 steps;
    s32 change;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    change = ((s8)command->args[1] << 8) - track[0].pitchShift;
    track[0].pitchShiftStep = change / steps;
    change = ((s8)command->args[1] << 8) - track[1].pitchShift;
    track[1].pitchShiftStep = change / steps;
    track[0].pitchShiftTime = track[1].pitchShiftTime = steps;
}

/* Command 188: shifts the pitch of all effects. */
void ak_CommandPitchAll(SoundCommand *command)
{
    ak_ChannelPitchSet(command, CHANNEL_4);
    ak_ChannelPitchSet(command, CHANNEL_1);
    ak_ChannelPitchSet(command, CHANNEL_2);
    ak_ChannelPitchSet(command, CHANNEL_3);
}

/* Command 189: slides the pitch of all effects. */
void ak_CommandPitchSlideAll(SoundCommand *command)
{
    ak_ChannelPitchSlide(command, CHANNEL_4);
    ak_ChannelPitchSlide(command, CHANNEL_1);
    ak_ChannelPitchSlide(command, CHANNEL_2);
    ak_ChannelPitchSlide(command, CHANNEL_3);
}

/* Command 176: shifts the pitch of effect channel 1. */
void ak_CommandPitch1(SoundCommand *command)
{
    ak_ChannelPitchSet(command, CHANNEL_1);
}

/* Command 180: slides the pitch of effect channel 1. */
void ak_CommandPitchSlide1(SoundCommand *command)
{
    ak_ChannelPitchSlide(command, CHANNEL_1);
}

/* Command 177: shifts the pitch of effect channel 2. */
void ak_CommandPitch2(SoundCommand *command)
{
    ak_ChannelPitchSet(command, CHANNEL_2);
}

/* Command 181: slides the pitch of effect channel 2. */
void ak_CommandPitchSlide2(SoundCommand *command)
{
    ak_ChannelPitchSlide(command, CHANNEL_2);
}

/* Command 178: shifts the pitch of effect channel 3. */
void ak_CommandPitch3(SoundCommand *command)
{
    ak_ChannelPitchSet(command, CHANNEL_3);
}

/* Command 182: slides the pitch of effect channel 3. */
void ak_CommandPitchSlide3(SoundCommand *command)
{
    ak_ChannelPitchSlide(command, CHANNEL_3);
}

/* Command 179: shifts the pitch of effect channel 4. */
void ak_CommandPitch4(SoundCommand *command)
{
    ak_ChannelPitchSet(command, CHANNEL_4);
}

/* Command 183: slides the pitch of effect channel 4. */
void ak_CommandPitchSlide4(SoundCommand *command)
{
    ak_ChannelPitchSlide(command, CHANNEL_4);
}

/* Command 208: changes the tempo of the music at once. */
void ak_CommandSongTempo(SoundCommand *command)
{
    ak_music_tempo_change = TO_UPPER((s8)command->args[0]);
    ak_music_tempo_time = 0;
}

/* Command 209: lets the tempo of the music slide to another change. */
void ak_CommandSongTempoSlide(SoundCommand *command)
{
    s32 steps;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    ak_music_tempo_step = (TO_UPPER((s8)command->args[1]) - ak_music_tempo_change) / steps;
    ak_music_tempo_time = steps;
}

/* Command 210: lets the tempo of the music slide from one change to another. */
void ak_CommandSongTempoFromTo(SoundCommand *command)
{
    s32 steps;

    ak_music_tempo_change = TO_UPPER((s8)command->args[0]);
    steps = 1;
    if (command->args[1]) {
        steps = command->args[1];
    }
    ak_music_tempo_step = (TO_UPPER((s8)command->args[2]) - ak_music_tempo_change) / steps;
    ak_music_tempo_time = steps;
}

/* Command 212: changes the pitch of the music at once. */
void ak_CommandSongPitch(SoundCommand *command)
{
    ak_music_pitch_change = TO_UPPER((s8)command->args[0]);
    ak_music_pitch_time = 0;
}

/* Command 213: lets the pitch of the music slide to another change. */
void ak_CommandSongPitchSlide(SoundCommand *command)
{
    s32 steps;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    ak_music_pitch_step = (TO_UPPER((s8)command->args[1]) - ak_music_pitch_change) / steps;
    ak_music_pitch_time = steps;
}

/* Command 214: lets the pitch of the music slide from one change to another. */
void ak_CommandSongPitchFromTo(SoundCommand *command)
{
    s32 steps;

    ak_music_pitch_change = TO_UPPER((s8)command->args[0]);
    steps = 1;
    if (command->args[1]) {
        steps = command->args[1];
    }
    ak_music_pitch_step = (TO_UPPER((s8)command->args[2]) - ak_music_pitch_change) / steps;
    ak_music_pitch_time = steps;
}

/* Command 240: stops the music. */
void ak_CommandSongStop(SoundCommand *command)
{
    ak_SongStopBoth();
}

/* Command 241: stops the sound effects. */
void ak_CommandEffectsStop(SoundCommand *command)
{
    ak_EffectsStop();
}

/* Command 128: switches to stereo. */
void ak_CommandStereo(SoundCommand *command)
{
    ak_music_player->outputMode = OUTPUT_STEREO;
    ak_SongVolumeRenew();
    ak_EffectsVolumeRenew();
}

/* Command 130: switches to surround sound: some voices have one side upside down. */
void ak_CommandSurround(SoundCommand *command)
{
    ak_music_player->outputMode = OUTPUT_SURROUND;
    ak_SongVolumeRenew();
    ak_EffectsVolumeRenew();
}

/* Command 129: switches to mono. */
void ak_CommandMono(SoundCommand *command)
{
    ak_music_player->outputMode = OUTPUT_MONO;
    ak_SongVolumeRenew();
    ak_EffectsVolumeRenew();
}

/* Command 144: mutes some of the voices. */
void ak_CommandMuteVoices(SoundCommand *command)
{
    u16 i;
    Track *track;

    i = 0;
    track = ak_sound_tracks;
    ak_muted_voices = command->args[0];
    do {
        i++;
        track->voice.mask |= VOICE_VOLUME;
        track++;
    } while (i < VOICES);
}

/* Command 146: sets the number that a song's script can branch on. */
void ak_CommandSongCondition(SoundCommand *command)
{
    ak_music_player->condition = command->args[0];
}

/* Command 155: stops the music for a while. */
void ak_CommandSongPause(SoundCommand *command)
{
    s32 voices;
    s32 voice;
    u16 number;

    if (ak_music_player->active) {
        voices = (ak_music_player->active | ak_music_player->overlayVoices | ak_music_player->alternateVoices) &
                 ~(ak_effect_player->active | ak_stream_voices);
        if (voices) {
            voice = 1;
            number = 0;
            ak_loose_voice->volumeRight = 0;
            ak_loose_voice->volumeLeft = 0;
            ak_loose_voice->sustainRate = 127;
            do {
                if (voices & voice) {
                    ak_loose_voice->mask = VOICE_SILENCE;
                    ak_VoiceWrite(number, ak_loose_voice);
                    voices ^= voice;
                }
                voice <<= 1;
                number++;
            } while (voices);
        }
        ak_music_player->paused = ak_music_player->active;
        ak_music_player->active = 0;
    }
    ak_sound_driver_flags |= MUSIC_PAUSED;
}

/* Command 154: lets the music go on. */
void ak_CommandSongGoOn(SoundCommand *command)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = ak_music_player->paused;
    if (voices) {
        voice = 1;
        track = ak_sound_tracks;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->voice.mask |= VOICE_SILENCE;
            }
            voice <<= 1;
            track++;
        } while (voices);
        ak_music_player->active = ak_music_player->paused;
        ak_music_player->paused = 0;
        ak_VoicesNoiseWrite();
        ak_VoicesReverbWrite();
        ak_VoicesModulationWrite();
    }
    ak_sound_driver_flags &= ~MUSIC_PAUSED;
}

/* Command 157: stops the sound effects for a while, but not the menu's. */
void ak_CommandEffectsPause(SoundCommand *command)
{
    s32 active;
    s32 voices;
    s32 voice;
    u16 number;

    active = ak_effect_player->active;
    voices = active;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        if (ak_effect_tracks[6].kind == KIND_MENU_EFFECT) {
            voices &= NOT_MENU_EFFECT_VOICES;
        }
        ak_effect_player->paused = voices;
        ak_effect_player->active = voices ^ active;
        ak_loose_voice->volumeRight = 0;
        ak_loose_voice->volumeLeft = 0;
        ak_loose_voice->sustainRate = 127;
        number = FIRST_EFFECT_VOICE;
        while (voices) {
            if (voices & voice) {
                ak_loose_voice->mask = VOICE_SILENCE;
                ak_VoiceWrite(number, ak_loose_voice);
                voices ^= voice;
            }
            voice <<= 1;
            number++;
        }
    }
    ak_sound_driver_flags |= EFFECTS_PAUSED;
}

/* Command 156: lets the sound effects go on. */
void ak_CommandEffectsGoOn(SoundCommand *command)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = ak_effect_player->paused;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        track = ak_effect_tracks;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->voice.mask |= VOICE_SILENCE;
            }
            voice <<= 1;
            track++;
        } while (voices);
        ak_effect_player->active = ak_effect_player->paused;
        ak_effect_player->paused = 0;
        ak_VoicesNoiseWrite();
        ak_VoicesReverbWrite();
        ak_VoicesModulationWrite();
    }
    ak_sound_driver_flags &= ~EFFECTS_PAUSED;
}

/* Command 224: sets on which side the reverb is louder. */
void ak_CommandReverbBalance(SoundCommand *command)
{
    ak_reverb_balance = command->args[0] & 0x7F;
    ak_music_player->updateFlags |= UPDATE_REVERB;
}

/* Command 228: sets how much reverb the game adds to all voices. */
void ak_CommandReverbAmount(SoundCommand *command)
{
    s32 amount;

    amount = (u8)command->args[0];
    ak_reverb_amount = amount;
    if (amount) {
        ak_sound_driver_flags |= REVERB_ON_ALL;
    } else {
        ak_sound_driver_flags &= ~REVERB_ON_ALL;
    }
    ak_VoicesReverbWrite();
    ak_music_player->updateFlags |= UPDATE_REVERB;
}

/* Command 242: forgets the song that was kept. */
void ak_CommandForgetSong(SoundCommand *command)
{
    ak_kept_music[0].songId = 0;
}

/* Command 243: forgets the battle song that was kept. */
void ak_CommandForgetBattleSong(SoundCommand *command)
{
    ak_kept_music[1].songId = 0;
}

/* Command 244: puts the sound effects aside, for a battle. */
void ak_CommandEffectsPutAside(SoundCommand *command)
{
    s32 *from;
    s32 *to;
    u16 count;
    EffectState *kept;

    ak_EffectsFindSounding();
    from = (s32 *)&ak_sound_tracks[EFFECTS];
    to = (s32 *)&ak_sound_tracks[SECOND_MUSIC];
    count = EFFECT_WORDS;
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    count = EFFECT_STATE_WORDS;
    from = (s32 *)ak_effect_player;
    kept = (EffectState *)to;
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    if (ak_effect_tracks[6].kind == KIND_MENU_EFFECT) {
        kept->active &= NOT_MENU_EFFECT_VOICES;
        kept->keyOn &= NOT_MENU_EFFECT_VOICES;
    }
    ak_sound_driver_flags |= EFFECTS_PUT_ASIDE;
    ak_EffectsStop();
    command->args[0] = 127;
    ak_CommandVolumeAll(command);
    command->args[0] = 0;
    ak_CommandPitchAll(command);
}

/* Command 245: brings back the sound effects that were put aside. */
void ak_CommandEffectsBringBack(SoundCommand *command)
{
    s32 *from;
    s32 *to;
    u16 count;
    s32 active;

    if (ak_sound_driver_flags & EFFECTS_PUT_ASIDE) {
        from = (s32 *)&ak_sound_tracks[SECOND_MUSIC];
        to = (s32 *)&ak_sound_tracks[EFFECTS];
        count = EFFECT_WORDS;
        do {
            count--;
            *to++ = *from++;
        } while (count != 0);
        active = ak_effect_player->active;
        count = EFFECT_STATE_WORDS;
        to = (s32 *)ak_effect_player;
        do {
            count--;
            *to++ = *from++;
        } while (count != 0);
        ak_effect_player->keyOff = active & ~ak_effect_player->active;
        ak_sound_driver_flags &= ~EFFECTS_PUT_ASIDE;
        ak_VoicesNoiseWrite();
        ak_VoicesReverbWrite();
        ak_VoicesModulationWrite();
        ak_music_player->updateFlags |= UPDATE_NOISE_CLOCK;
    }
}

/* Command 248: plays a long sound as a stream, without reverb. */
void ak_CommandStreamPlay(SoundCommand *command)
{
    ak_StreamStart(command);
    ak_effect_player->active &= ~ak_stream_voices;
    ak_effect_player->reverbVoices &= ~ak_stream_voices;
    ak_VoicesReverbWrite();
}

/* Command 249: plays a long sound as a stream, with reverb. */
void ak_CommandStreamPlayReverb(SoundCommand *command)
{
    ak_StreamStart(command);
    ak_effect_player->active &= ~ak_stream_voices;
    ak_effect_player->reverbVoices |= ak_stream_voices;
    ak_VoicesReverbWrite();
}

/* Command 250: ends the streamed sound. */
void ak_CommandStreamStop(SoundCommand *command)
{
    ak_StreamStop();
}

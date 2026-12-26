/* The commands of the sound driver. The game numbers them; the driver's queue calls the routine with
 * that number, with the command's record. Values for volume, pan and pitch exist for each of the four
 * effect channels and for all of them; each comes in two forms, at once and over a number of ticks. */
#include "sound_driver.h"

/* The four channels of effects, a pair of tracks each. */
#define CHANNEL_1 (&effect_tracks[4])
#define CHANNEL_2 (&effect_tracks[2])
#define CHANNEL_3 (&effect_tracks[0])
#define CHANNEL_4 (&effect_tracks[6])

#define TO_UPPER(value) ((value) << 16)
#define STEPS(value) ((value) ? (value) : 1)

/*
 * @routine main 8002B1F8 CommandSongPlay
 * WHAT IT DOES: Command 16: plays a song.
 * HOW: The battle song is kept if it plays. A song that was kept goes on where it was; any other starts
 *      from the beginning.
 * Entry: the song, its size, its number. Exit: the music.
 */
void CommandSongPlay(SoundCommand *command)
{
    SongCopyIn((s32 *)command->args[0], command->args[1]);
    if (music_player->songId == BATTLE_SONG) {
        SongFindSounding();
        COPY_MUSIC(sound_tracks, kept_tracks[1], music_player, &kept_music[1]);
    }
    SongStop();
    if (kept_music->songId != 0 && kept_music->songId == (u16)command->args[2]) {
        SongBringBack(0);
    } else if (kept_music[1].songId != 0 && kept_music[1].songId == (u16)command->args[2]) {
        SongBringBack(1);
    } else {
        SongStart();
    }
    music_player->songId = command->args[2];
}

/*
 * @routine main 8002B2F8 CommandSongPlayKeep
 * WHAT IT DOES: Command 20: plays a song from its beginning and keeps the one before.
 * HOW: The battle song has a place of its own, all others share one.
 * Entry: the song, its size, its number. Exit: the music.
 */
void CommandSongPlayKeep(SoundCommand *command)
{
    SongCopyIn((s32 *)command->args[0], command->args[1]);
    SongFindSounding();
    if (music_player->songId != 0) {
        if (music_player->songId == BATTLE_SONG) {
            COPY_MUSIC(sound_tracks, kept_tracks[1], music_player, &kept_music[1]);
        } else {
            COPY_MUSIC(sound_tracks, kept_tracks[0], music_player, &kept_music[0]);
        }
    }
    SongStop();
    SongStart();
    music_player->songId = command->args[2];
}

/*
 * @routine main 8002B3B4 CommandSongSwap
 * WHAT IT DOES: Command 21: keeps the song that plays and goes on with another one that was kept.
 * HOW: The song that plays goes by way of the second music's place, as it may have to go where the other
 *      one is taken from. If the song was not kept it starts from the beginning.
 * Entry: the song, its size, its number. Exit: the music; the second music is empty.
 */
void CommandSongSwap(SoundCommand *command)
{
    sound_driver_flags &= ~EFFECTS_PUT_ASIDE;
    SongCopyIn((s32 *)command->args[0], command->args[1]);
    SongFindSounding();
    if (kept_music[0].songId == (u16)command->args[2]) {
        COPY_MUSIC(sound_tracks, &sound_tracks[SECOND_MUSIC], music_player, &music_player[1]);
        SongStop();
        SongBringBack(0);
        if (music_player[1].songId == BATTLE_SONG) {
            COPY_MUSIC(&sound_tracks[SECOND_MUSIC], kept_tracks[1], &music_player[1], &kept_music[1]);
        } else {
            COPY_MUSIC(&sound_tracks[SECOND_MUSIC], kept_tracks[0], &music_player[1], &kept_music[0]);
        }
    } else if (kept_music[1].songId == (u16)command->args[2]) {
        COPY_MUSIC(sound_tracks, &sound_tracks[SECOND_MUSIC], music_player, &music_player[1]);
        SongStop();
        SongBringBack(1);
        if (music_player[1].songId == BATTLE_SONG) {
            COPY_MUSIC(&sound_tracks[SECOND_MUSIC], kept_tracks[1], &music_player[1], &kept_music[1]);
        } else {
            COPY_MUSIC(&sound_tracks[SECOND_MUSIC], kept_tracks[0], &music_player[1], &kept_music[0]);
        }
    } else {
        if (music_player->songId != 0) {
            if (music_player->songId == BATTLE_SONG) {
                COPY_MUSIC(sound_tracks, kept_tracks[1], music_player, &kept_music[1]);
            } else {
                COPY_MUSIC(sound_tracks, kept_tracks[0], music_player, &kept_music[0]);
            }
        }
        SongStop();
        SongStart();
    }
    music_player[1].alternateVoices = 0;
    music_player[1].overlayVoices = 0;
    music_player[1].active = 0;
    music_player->songId = command->args[2];
}

/*
 * @routine main 8002B5A8 CommandSongPlayFade
 * WHAT IT DOES: Command 24: as command 16, and the song before fades out under the new one.
 * HOW: The song that plays moves to the second place first.
 * Entry: the song, its size, its number, the ticks one voice fades longer than the next (16 if it is 0).
 *      Exit: the music and the second music.
 */
void CommandSongPlayFade(SoundCommand *command)
{
    if (music_player->songId != 0) {
        music_fade_ticks = command->args[3] ? command->args[3] : 16;
        SongMoveToFadeOut();
    }
    CommandSongPlay(command);
}

/*
 * @routine main 8002B608 CommandSongPlayKeepFade
 * WHAT IT DOES: Command 25: as command 20, and the song before fades out under the new one.
 * HOW: The song that plays moves to the second place first.
 * Entry: the song, its size, its number, the ticks one voice fades longer than the next (16 if it is 0).
 *      Exit: the music and the second music.
 */
void CommandSongPlayKeepFade(SoundCommand *command)
{
    if (music_player->songId != 0) {
        music_fade_ticks = command->args[3] ? command->args[3] : 16;
        SongMoveToFadeOut();
    }
    CommandSongPlayKeep(command);
}

/*
 * @routine main 8002B668 CommandEffectOfScripts
 * WHAT IT DOES: Command 52: plays an effect from scripts that the game hands over.
 * HOW: Channel 1, in the middle.
 * Entry: the two scripts. Exit: the effect's tracks.
 */
void CommandEffectOfScripts(SoundCommand *command)
{
    EffectsMakeRoom(4, 1);
    EffectStart(PAN_MIDDLE, 52, (u8 *)command->args[0], (u8 *)command->args[1]);
}

/*
 * @routine main 8002B6AC CommandEffectTwo
 * WHAT IT DOES: Command 33: plays two effects as one, on the channels 2 and 1.
 * HOW: Each effect has a pair of voices.
 * Entry: the pan, the two effects. Exit: the effects' tracks.
 */
void CommandEffectTwo(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    EffectsMakeRoom(4, 2);
    EffectFindScripts(&first, &second, command->args[1]);
    EffectStart(command->args[0], 50, first, second);
    EffectFindScripts(&first, &second, command->args[2]);
    EffectStart(command->args[0], 52, first, second);
}

/*
 * @routine main 8002B730 CommandEffectThree
 * WHAT IT DOES: Command 34: plays three effects as one, on the channels 3, 2 and 1.
 * HOW: Channel 3 has the voices of the streamed sound, so that ends.
 * Entry: the pan, the three effects. Exit: the effects' tracks.
 */
void CommandEffectThree(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    EffectsMakeRoom(4, 3);
    StreamStop();
    EffectFindScripts(&first, &second, command->args[1]);
    EffectStart(command->args[0], 48, first, second);
    EffectFindScripts(&first, &second, command->args[2]);
    EffectStart(command->args[0], 50, first, second);
    EffectFindScripts(&first, &second, command->args[3]);
    EffectStart(command->args[0], 52, first, second);
}

/*
 * @routine main 8002B7E0 CommandEffectFour
 * WHAT IT DOES: Command 35: plays four effects as one, on all channels.
 * HOW: Channel 3 has the voices of the streamed sound, so that ends.
 * Entry: the pan, the four effects. Exit: the effects' tracks.
 */
void CommandEffectFour(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    EffectsMakeRoom(6, 4);
    StreamStop();
    EffectFindScripts(&first, &second, command->args[1]);
    EffectStart(command->args[0], 48, first, second);
    EffectFindScripts(&first, &second, command->args[2]);
    EffectStart(command->args[0], 50, first, second);
    EffectFindScripts(&first, &second, command->args[3]);
    EffectStart(command->args[0], 52, first, second);
    EffectFindScripts(&first, &second, command->args[4]);
    EffectStart(command->args[0], 54, first, second);
}

/*
 * @routine main 8002B8B4 CommandEffectMenu
 * WHAT IT DOES: Command 48: plays a sound of the menu.
 * HOW: It has channel 4 for itself and goes on when the other effects stop.
 * Entry: the effect. Exit: the effect's tracks.
 */
void CommandEffectMenu(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    EffectsMakeRoom(6, 1);
    EffectFindScripts(&first, &second, command->args[0]);
    EffectStartMenu(first, second);
}

/*
 * @routine main 8002B904 CommandEffectChannel1
 * WHAT IT DOES: Command 32 and 40: plays an effect on channel 1.
 * HOW: Whatever the channel played ends.
 * Entry: the pan, the effect. Exit: the effects' tracks.
 */
void CommandEffectChannel1(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    EffectsMakeRoom(4, 1);
    EffectFindScripts(&first, &second, command->args[1]);
    EffectStart(command->args[0], 52, first, second);
}

/*
 * @routine main 8002B958 CommandEffectChannel2
 * WHAT IT DOES: Command 41: plays an effect on channel 2.
 * HOW: Whatever the channel played ends.
 * Entry: the pan, the effect. Exit: the effects' tracks.
 */
void CommandEffectChannel2(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    EffectsMakeRoom(2, 1);
    EffectFindScripts(&first, &second, command->args[1]);
    EffectStart(command->args[0], 50, first, second);
}

/*
 * @routine main 8002B9AC CommandEffectChannel3
 * WHAT IT DOES: Command 42: plays an effect on channel 3.
 * HOW: The streamed sound has the same voices, so that ends too.
 * Entry: the pan, the effect. Exit: the effects' tracks.
 */
void CommandEffectChannel3(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    EffectsMakeRoom(0, 1);
    StreamStop();
    EffectFindScripts(&first, &second, command->args[1]);
    EffectStart(command->args[0], 48, first, second);
}

/*
 * @routine main 8002BA08 CommandEffectChannel4
 * WHAT IT DOES: Command 43: plays an effect on channel 4.
 * HOW: Whatever the channel played ends.
 * Entry: the pan, the effect. Exit: the effects' tracks.
 */
void CommandEffectChannel4(SoundCommand *command)
{
    u8 *first;
    u8 *second;

    EffectsMakeRoom(6, 1);
    EffectFindScripts(&first, &second, command->args[1]);
    EffectStart(command->args[0], 54, first, second);
}

/*
 * @routine main 8002BA5C CommandSongVolume
 * WHAT IT DOES: Command 192: sets the volume of the music.
 * HOW: A fade that is on its way ends.
 * Entry: the volume, 0 to 127. Exit: music_volume.
 */
void CommandSongVolume(SoundCommand *command)
{
    music_volume_time = 0;
    music_volume = TO_UPPER(command->args[0] & 0x7F);
    SongVolumeRenew();
}

/*
 * @routine main 8002BA98 CommandSongVolumeSlide
 * WHAT IT DOES: Command 193: fades the music to another volume.
 * HOW: Works out how much the volume changes with every tick.
 * Entry: the ticks, the volume. Exit: music_volume_step and music_volume_time.
 */
void CommandSongVolumeSlide(SoundCommand *command)
{
    s32 steps;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    music_volume_time = steps;
    music_volume_step = (TO_UPPER(command->args[1] & 0x7F) - music_volume) / steps;
    SongVolumeRenew();
}

/*
 * @routine main 8002BB20 CommandSongVolumeFromTo
 * WHAT IT DOES: Command 194: fades the music from one volume to another.
 * HOW: As CommandSongVolumeSlide.
 * Entry: the ticks, the first volume, the last. Exit: music_volume, music_volume_step and music_volume_time.
 */
void CommandSongVolumeFromTo(SoundCommand *command)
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
    music_volume_time = steps;
    music_volume = first;
    music_volume_step = (last - first) / steps;
    SongVolumeRenew();
}

/*
 * @routine main 8002BBB4 CommandDiscVolume
 * WHAT IT DOES: Command 200: sets the volume of the disc's own sound.
 * HOW: A fade that is on its way ends.
 * Entry: the volume. Exit: disc_volume and the sound chip.
 */
void CommandDiscVolume(SoundCommand *command)
{
    disc_volume_time = 0;
    disc_volume = TO_UPPER((u16)command->args[0]);
    DiscVolumeWrite();
}

/*
 * @routine main 8002BBEC CommandDiscVolumeSlide
 * WHAT IT DOES: Command 201: fades the disc's own sound to another volume.
 * HOW: Works out how much the volume changes with every tick.
 * Entry: the ticks, the volume. Exit: disc_volume_step and disc_volume_time.
 */
void CommandDiscVolumeSlide(SoundCommand *command)
{
    s32 steps;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    disc_volume_time = steps;
    disc_volume_step = (TO_UPPER((u16)command->args[1]) - disc_volume) / steps;
}

/*
 * @routine main 8002BC58 CommandDiscVolumeFromTo
 * WHAT IT DOES: Command 202: fades the disc's own sound from one volume to another.
 * HOW: As CommandDiscVolumeSlide.
 * Entry: the ticks, the first volume, the last. Exit: disc_volume, disc_volume_step and disc_volume_time.
 */
void CommandDiscVolumeFromTo(SoundCommand *command)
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
    disc_volume_time = steps;
    disc_volume = first;
    disc_volume_step = (last - first) / steps;
}

/*
 * @routine main 8002BCCC ChannelVolumeSet
 * WHAT IT DOES: Sets the volume of one effect channel.
 * HOW: Both tracks of the pair get the same value. A slide that is on its way ends.
 * Entry: the command with the value, 0 to 127; the channel's first track. Exit: the two tracks.
 */
void ChannelVolumeSet(SoundCommand *command, Track *track)
{
    track[0].balance = track[1].balance = (command->args[0] & 0x7F) << 8;
    track[1].balanceTime = 0;
    track[0].balanceTime = 0;
    track[0].voice.mask |= VOICE_VOLUME;
    track[1].voice.mask |= VOICE_VOLUME;
}

/*
 * @routine main 8002BD04 ChannelVolumeSlide
 * WHAT IT DOES: Lets the volume of one effect channel slide to another value.
 * HOW: Works out how much it changes with every tick, for each track of the pair.
 * Entry: the command with the ticks and the value; the channel's first track. Exit: the two tracks.
 */
void ChannelVolumeSlide(SoundCommand *command, Track *track)
{
    s16 steps;

    steps = STEPS(command->args[0]);
    track[0].balanceStep = (s16)(((command->args[1] & 0x7F) << 8) - track[0].balance) / steps;
    track[1].balanceStep = (s16)(((command->args[1] & 0x7F) << 8) - track[1].balance) / steps;
    track[1].balanceTime = steps;
    track[0].balanceTime = steps;
}

/*
 * @routine main 8002BDCC CommandVolumeAll
 * WHAT IT DOES: Command 184: sets the volume of all effects.
 * HOW: Channel by channel, the last first.
 * Entry: the command. Exit: the eight effect tracks.
 */
void CommandVolumeAll(SoundCommand *command)
{
    ChannelVolumeSet(command, CHANNEL_4);
    ChannelVolumeSet(command, CHANNEL_1);
    ChannelVolumeSet(command, CHANNEL_2);
    ChannelVolumeSet(command, CHANNEL_3);
}

/*
 * @routine main 8002BE2C CommandVolumeSlideAll
 * WHAT IT DOES: Command 185: fades the volume of all effects.
 * HOW: Channel by channel, the last first.
 * Entry: the command. Exit: the eight effect tracks.
 */
void CommandVolumeSlideAll(SoundCommand *command)
{
    ChannelVolumeSlide(command, CHANNEL_4);
    ChannelVolumeSlide(command, CHANNEL_1);
    ChannelVolumeSlide(command, CHANNEL_2);
    ChannelVolumeSlide(command, CHANNEL_3);
}

/*
 * @routine main 8002BE8C CommandVolume1
 * WHAT IT DOES: Command 160: sets the volume of effect channel 1.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandVolume1(SoundCommand *command)
{
    ChannelVolumeSet(command, CHANNEL_1);
}

/*
 * @routine main 8002BEB4 CommandVolumeSlide1
 * WHAT IT DOES: Command 164: fades the volume of effect channel 1.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandVolumeSlide1(SoundCommand *command)
{
    ChannelVolumeSlide(command, CHANNEL_1);
}

/*
 * @routine main 8002BEDC CommandVolume2
 * WHAT IT DOES: Command 161: sets the volume of effect channel 2.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandVolume2(SoundCommand *command)
{
    ChannelVolumeSet(command, CHANNEL_2);
}

/*
 * @routine main 8002BF04 CommandVolumeSlide2
 * WHAT IT DOES: Command 165: fades the volume of effect channel 2.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandVolumeSlide2(SoundCommand *command)
{
    ChannelVolumeSlide(command, CHANNEL_2);
}

/*
 * @routine main 8002BF2C CommandVolume3
 * WHAT IT DOES: Command 162: sets the volume of effect channel 3.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandVolume3(SoundCommand *command)
{
    ChannelVolumeSet(command, CHANNEL_3);
}

/*
 * @routine main 8002BF54 CommandVolumeSlide3
 * WHAT IT DOES: Command 166: fades the volume of effect channel 3.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandVolumeSlide3(SoundCommand *command)
{
    ChannelVolumeSlide(command, CHANNEL_3);
}

/*
 * @routine main 8002BF7C CommandVolume4
 * WHAT IT DOES: Command 163: sets the volume of effect channel 4.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandVolume4(SoundCommand *command)
{
    ChannelVolumeSet(command, CHANNEL_4);
}

/*
 * @routine main 8002BFA4 CommandVolumeSlide4
 * WHAT IT DOES: Command 167: fades the volume of effect channel 4.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandVolumeSlide4(SoundCommand *command)
{
    ChannelVolumeSlide(command, CHANNEL_4);
}

/*
 * @routine main 8002BFCC ChannelPanSet
 * WHAT IT DOES: Sets the pan of one effect channel.
 * HOW: Both tracks of the pair get the same value. A slide that is on its way ends.
 * Entry: the command with the value, 0 to 127; the channel's first track. Exit: the two tracks.
 */
void ChannelPanSet(SoundCommand *command, Track *track)
{
    track[0].pan = track[1].pan = (command->args[0] & 0x7F) << 8;
    track[1].panTime = 0;
    track[0].panTime = 0;
    track[0].voice.mask |= VOICE_VOLUME;
    track[1].voice.mask |= VOICE_VOLUME;
}

/*
 * @routine main 8002C004 ChannelPanSlide
 * WHAT IT DOES: Lets the pan of one effect channel slide to another value.
 * HOW: Works out how much it changes with every tick, for each track of the pair.
 * Entry: the command with the ticks and the value; the channel's first track. Exit: the two tracks.
 */
void ChannelPanSlide(SoundCommand *command, Track *track)
{
    s16 steps;

    steps = STEPS(command->args[0]);
    track[0].panStep = (s16)(((command->args[1] & 0x7F) << 8) - track[0].pan) / steps;
    track[1].panStep = (s16)(((command->args[1] & 0x7F) << 8) - track[1].pan) / steps;
    track[1].panTime = steps;
    track[0].panTime = steps;
}

/*
 * @routine main 8002C0CC CommandPanAll
 * WHAT IT DOES: Command 186: sets the pan of all effects.
 * HOW: Channel by channel, the last first.
 * Entry: the command. Exit: the eight effect tracks.
 */
void CommandPanAll(SoundCommand *command)
{
    ChannelPanSet(command, CHANNEL_4);
    ChannelPanSet(command, CHANNEL_1);
    ChannelPanSet(command, CHANNEL_2);
    ChannelPanSet(command, CHANNEL_3);
}

/*
 * @routine main 8002C12C CommandPanSlideAll
 * WHAT IT DOES: Command 187: moves the pan of all effects.
 * HOW: Channel by channel, the last first.
 * Entry: the command. Exit: the eight effect tracks.
 */
void CommandPanSlideAll(SoundCommand *command)
{
    ChannelPanSlide(command, CHANNEL_4);
    ChannelPanSlide(command, CHANNEL_1);
    ChannelPanSlide(command, CHANNEL_2);
    ChannelPanSlide(command, CHANNEL_3);
}

/*
 * @routine main 8002C18C CommandPan1
 * WHAT IT DOES: Command 168: sets the pan of effect channel 1.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPan1(SoundCommand *command)
{
    ChannelPanSet(command, CHANNEL_1);
}

/*
 * @routine main 8002C1B4 CommandPanSlide1
 * WHAT IT DOES: Command 172: moves the pan of effect channel 1.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPanSlide1(SoundCommand *command)
{
    ChannelPanSlide(command, CHANNEL_1);
}

/*
 * @routine main 8002C1DC CommandPan2
 * WHAT IT DOES: Command 169: sets the pan of effect channel 2.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPan2(SoundCommand *command)
{
    ChannelPanSet(command, CHANNEL_2);
}

/*
 * @routine main 8002C204 CommandPanSlide2
 * WHAT IT DOES: Command 173: moves the pan of effect channel 2.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPanSlide2(SoundCommand *command)
{
    ChannelPanSlide(command, CHANNEL_2);
}

/*
 * @routine main 8002C22C CommandPan3
 * WHAT IT DOES: Command 170: sets the pan of effect channel 3.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPan3(SoundCommand *command)
{
    ChannelPanSet(command, CHANNEL_3);
}

/*
 * @routine main 8002C254 CommandPanSlide3
 * WHAT IT DOES: Command 174: moves the pan of effect channel 3.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPanSlide3(SoundCommand *command)
{
    ChannelPanSlide(command, CHANNEL_3);
}

/*
 * @routine main 8002C27C CommandPan4
 * WHAT IT DOES: Command 171: sets the pan of effect channel 4.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPan4(SoundCommand *command)
{
    ChannelPanSet(command, CHANNEL_4);
}

/*
 * @routine main 8002C2A4 CommandPanSlide4
 * WHAT IT DOES: Command 175: moves the pan of effect channel 4.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPanSlide4(SoundCommand *command)
{
    ChannelPanSlide(command, CHANNEL_4);
}

/*
 * @routine main 8002C2CC ChannelPitchSet
 * WHAT IT DOES: Shifts the pitch of one effect channel.
 * HOW: Both tracks of the pair get the same value. A slide that is on its way ends.
 * Entry: the command with the shift, -128 to 127; the channel's first track. Exit: the two tracks.
 */
void ChannelPitchSet(SoundCommand *command, Track *track)
{
    track[0].pitchShift = track[1].pitchShift = (s8)command->args[0] << 8;
    track[1].pitchShiftTime = 0;
    track[0].pitchShiftTime = 0;
    track[0].voice.mask |= VOICE_PITCH;
    track[1].voice.mask |= VOICE_PITCH;
}

/*
 * @routine main 8002C300 ChannelPitchSlide
 * WHAT IT DOES: Lets the pitch of one effect channel slide to another shift.
 * HOW: Works out how much it changes with every tick, for each track of the pair.
 * Entry: the command with the ticks and the shift; the channel's first track. Exit: the two tracks.
 */
void ChannelPitchSlide(SoundCommand *command, Track *track)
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

/*
 * @routine main 8002C3A8 CommandPitchAll
 * WHAT IT DOES: Command 188: shifts the pitch of all effects.
 * HOW: Channel by channel, the last first.
 * Entry: the command. Exit: the eight effect tracks.
 */
void CommandPitchAll(SoundCommand *command)
{
    ChannelPitchSet(command, CHANNEL_4);
    ChannelPitchSet(command, CHANNEL_1);
    ChannelPitchSet(command, CHANNEL_2);
    ChannelPitchSet(command, CHANNEL_3);
}

/*
 * @routine main 8002C408 CommandPitchSlideAll
 * WHAT IT DOES: Command 189: slides the pitch of all effects.
 * HOW: Channel by channel, the last first.
 * Entry: the command. Exit: the eight effect tracks.
 */
void CommandPitchSlideAll(SoundCommand *command)
{
    ChannelPitchSlide(command, CHANNEL_4);
    ChannelPitchSlide(command, CHANNEL_1);
    ChannelPitchSlide(command, CHANNEL_2);
    ChannelPitchSlide(command, CHANNEL_3);
}

/*
 * @routine main 8002C468 CommandPitch1
 * WHAT IT DOES: Command 176: shifts the pitch of effect channel 1.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPitch1(SoundCommand *command)
{
    ChannelPitchSet(command, CHANNEL_1);
}

/*
 * @routine main 8002C490 CommandPitchSlide1
 * WHAT IT DOES: Command 180: slides the pitch of effect channel 1.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPitchSlide1(SoundCommand *command)
{
    ChannelPitchSlide(command, CHANNEL_1);
}

/*
 * @routine main 8002C4B8 CommandPitch2
 * WHAT IT DOES: Command 177: shifts the pitch of effect channel 2.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPitch2(SoundCommand *command)
{
    ChannelPitchSet(command, CHANNEL_2);
}

/*
 * @routine main 8002C4E0 CommandPitchSlide2
 * WHAT IT DOES: Command 181: slides the pitch of effect channel 2.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPitchSlide2(SoundCommand *command)
{
    ChannelPitchSlide(command, CHANNEL_2);
}

/*
 * @routine main 8002C508 CommandPitch3
 * WHAT IT DOES: Command 178: shifts the pitch of effect channel 3.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPitch3(SoundCommand *command)
{
    ChannelPitchSet(command, CHANNEL_3);
}

/*
 * @routine main 8002C530 CommandPitchSlide3
 * WHAT IT DOES: Command 182: slides the pitch of effect channel 3.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPitchSlide3(SoundCommand *command)
{
    ChannelPitchSlide(command, CHANNEL_3);
}

/*
 * @routine main 8002C558 CommandPitch4
 * WHAT IT DOES: Command 179: shifts the pitch of effect channel 4.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPitch4(SoundCommand *command)
{
    ChannelPitchSet(command, CHANNEL_4);
}

/*
 * @routine main 8002C580 CommandPitchSlide4
 * WHAT IT DOES: Command 183: slides the pitch of effect channel 4.
 * HOW: Names the channel's tracks.
 * Entry: the command. Exit: the channel's two tracks.
 */
void CommandPitchSlide4(SoundCommand *command)
{
    ChannelPitchSlide(command, CHANNEL_4);
}

/*
 * @routine main 8002C5A8 CommandSongTempo
 * WHAT IT DOES: Command 208: changes the tempo of the music at once.
 * HOW: The value is added to what the song asks for. A slide that is on its way ends.
 * Entry: the change, -128 to 127. Exit: music_tempo_change.
 */
void CommandSongTempo(SoundCommand *command)
{
    music_tempo_change = TO_UPPER((s8)command->args[0]);
    music_tempo_time = 0;
}

/*
 * @routine main 8002C5C8 CommandSongTempoSlide
 * WHAT IT DOES: Command 209: lets the tempo of the music slide to another change.
 * HOW: Works out the step of every tick.
 * Entry: the ticks, the change. Exit: music_tempo_step and music_tempo_time.
 */
void CommandSongTempoSlide(SoundCommand *command)
{
    s32 steps;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    music_tempo_step = (TO_UPPER((s8)command->args[1]) - music_tempo_change) / steps;
    music_tempo_time = steps;
}

/*
 * @routine main 8002C634 CommandSongTempoFromTo
 * WHAT IT DOES: Command 210: lets the tempo of the music slide from one change to another.
 * HOW: As CommandSongTempoSlide. Here the ticks are the second value, not the first.
 * Entry: the first change, the ticks, the last change. Exit: music_tempo_change, music_tempo_step and music_tempo_time.
 */
void CommandSongTempoFromTo(SoundCommand *command)
{
    s32 steps;

    music_tempo_change = TO_UPPER((s8)command->args[0]);
    steps = 1;
    if (command->args[1]) {
        steps = command->args[1];
    }
    music_tempo_step = (TO_UPPER((s8)command->args[2]) - music_tempo_change) / steps;
    music_tempo_time = steps;
}

/*
 * @routine main 8002C6A8 CommandSongPitch
 * WHAT IT DOES: Command 212: changes the pitch of the music at once.
 * HOW: The value is added to what the song asks for. A slide that is on its way ends.
 * Entry: the change, -128 to 127. Exit: music_pitch_change.
 */
void CommandSongPitch(SoundCommand *command)
{
    music_pitch_change = TO_UPPER((s8)command->args[0]);
    music_pitch_time = 0;
}

/*
 * @routine main 8002C6C8 CommandSongPitchSlide
 * WHAT IT DOES: Command 213: lets the pitch of the music slide to another change.
 * HOW: Works out the step of every tick.
 * Entry: the ticks, the change. Exit: music_pitch_step and music_pitch_time.
 */
void CommandSongPitchSlide(SoundCommand *command)
{
    s32 steps;

    steps = 1;
    if (command->args[0]) {
        steps = command->args[0];
    }
    music_pitch_step = (TO_UPPER((s8)command->args[1]) - music_pitch_change) / steps;
    music_pitch_time = steps;
}

/*
 * @routine main 8002C734 CommandSongPitchFromTo
 * WHAT IT DOES: Command 214: lets the pitch of the music slide from one change to another.
 * HOW: As CommandSongPitchSlide. Here the ticks are the second value, not the first.
 * Entry: the first change, the ticks, the last change. Exit: music_pitch_change, music_pitch_step and music_pitch_time.
 */
void CommandSongPitchFromTo(SoundCommand *command)
{
    s32 steps;

    music_pitch_change = TO_UPPER((s8)command->args[0]);
    steps = 1;
    if (command->args[1]) {
        steps = command->args[1];
    }
    music_pitch_step = (TO_UPPER((s8)command->args[2]) - music_pitch_change) / steps;
    music_pitch_time = steps;
}

/*
 * @routine main 8002C7A8 CommandSongStop
 * WHAT IT DOES: Command 240: stops the music.
 * HOW: Also one that is fading out.
 * Entry: nothing. Exit: the music's tracks.
 */
void CommandSongStop(void)
{
    SongStopBoth();
}

/*
 * @routine main 8002C7C8 CommandEffectsStop
 * WHAT IT DOES: Command 241: stops the sound effects.
 * HOW: Not those of the menu.
 * Entry: nothing. Exit: the effects' tracks.
 */
void CommandEffectsStop(void)
{
    EffectsStop();
}

/*
 * @routine main 8002C7E8 CommandStereo
 * WHAT IT DOES: Command 128: switches to stereo.
 * HOW: Has all volumes worked out again.
 * Entry: nothing. Exit: music_player.
 */
void CommandStereo(void)
{
    music_player->outputMode = OUTPUT_STEREO;
    SongVolumeRenew();
    EffectsVolumeRenew();
}

/*
 * @routine main 8002C81C CommandSurround
 * WHAT IT DOES: Command 130: switches to surround sound: some voices have one side upside down.
 * HOW: Has all volumes worked out again.
 * Entry: nothing. Exit: music_player.
 */
void CommandSurround(void)
{
    music_player->outputMode = OUTPUT_SURROUND;
    SongVolumeRenew();
    EffectsVolumeRenew();
}

/*
 * @routine main 8002C850 CommandMono
 * WHAT IT DOES: Command 129: switches to mono.
 * HOW: Has all volumes worked out again.
 * Entry: nothing. Exit: music_player.
 */
void CommandMono(void)
{
    music_player->outputMode = OUTPUT_MONO;
    SongVolumeRenew();
    EffectsVolumeRenew();
}

/*
 * @routine main 8002C884 CommandMuteVoices
 * WHAT IT DOES: Command 144: mutes some of the voices.
 * HOW: Has the volume of all 24 worked out again.
 * Entry: the voices. Exit: muted_voices.
 */
void CommandMuteVoices(SoundCommand *command)
{
    u16 i;
    Track *track;

    i = 0;
    track = sound_tracks;
    muted_voices = command->args[0];
    do {
        i++;
        track->voice.mask |= VOICE_VOLUME;
        track++;
    } while (i < VOICES);
}

/*
 * @routine main 8002C8C4 CommandSongCondition
 * WHAT IT DOES: Command 146: sets the number that a song's script can branch on.
 * HOW: So the game can have a song go on in another way.
 * Entry: the number. Exit: music_player.
 */
void CommandSongCondition(SoundCommand *command)
{
    music_player->condition = command->args[0];
}

/*
 * @routine main 8002C8DC CommandSongPause
 * WHAT IT DOES: Command 155: stops the music for a while.
 * HOW: Turns down its voices, but those that an effect has taken, and puts the set of its tracks aside.
 * Entry: nothing. Exit: music_player and sound_driver_flags.
 */
void CommandSongPause(void)
{
    s32 voices;
    s32 voice;
    u16 number;

    if (music_player->active) {
        voices = (music_player->active | music_player->overlayVoices | music_player->alternateVoices) &
                 ~(effect_player->active | stream_voices);
        if (voices) {
            voice = 1;
            number = 0;
            loose_voice->volumeRight = 0;
            loose_voice->volumeLeft = 0;
            loose_voice->sustainRate = 127;
            do {
                if (voices & voice) {
                    loose_voice->mask = VOICE_SILENCE;
                    VoiceWrite(number, loose_voice);
                    voices ^= voice;
                }
                voice <<= 1;
                number++;
            } while (voices);
        }
        music_player->paused = music_player->active;
        music_player->active = 0;
    }
    sound_driver_flags |= MUSIC_PAUSED;
}

/*
 * @routine main 8002C9E4 CommandSongGoOn
 * WHAT IT DOES: Command 154: lets the music go on.
 * HOW: Has the voices that were turned down written again and takes back the set of tracks.
 * Entry: nothing. Exit: music_player and sound_driver_flags.
 */
void CommandSongGoOn(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = music_player->paused;
    if (voices) {
        voice = 1;
        track = sound_tracks;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->voice.mask |= VOICE_SILENCE;
            }
            voice <<= 1;
            track++;
        } while (voices);
        music_player->active = music_player->paused;
        music_player->paused = 0;
        VoicesNoiseWrite();
        VoicesReverbWrite();
        VoicesModulationWrite();
    }
    sound_driver_flags &= ~MUSIC_PAUSED;
}

/*
 * @routine main 8002CA84 CommandEffectsPause
 * WHAT IT DOES: Command 157: stops the sound effects for a while, but not the menu's.
 * HOW: As CommandSongPause does it with the music.
 * Entry: nothing. Exit: effect_player and sound_driver_flags.
 */
void CommandEffectsPause(void)
{
    s32 active;
    s32 voices;
    s32 voice;
    u16 number;

    active = effect_player->active;
    voices = active;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        if (effect_tracks[6].kind == KIND_MENU_EFFECT) {
            voices &= NOT_MENU_EFFECT_VOICES;
        }
        effect_player->paused = voices;
        effect_player->active = voices ^ active;
        loose_voice->volumeRight = 0;
        loose_voice->volumeLeft = 0;
        loose_voice->sustainRate = 127;
        number = FIRST_EFFECT_VOICE;
        while (voices) {
            if (voices & voice) {
                loose_voice->mask = VOICE_SILENCE;
                VoiceWrite(number, loose_voice);
                voices ^= voice;
            }
            voice <<= 1;
            number++;
        }
    }
    sound_driver_flags |= EFFECTS_PAUSED;
}

/*
 * @routine main 8002CB78 CommandEffectsGoOn
 * WHAT IT DOES: Command 156: lets the sound effects go on.
 * HOW: As CommandSongGoOn does it with the music.
 * Entry: nothing. Exit: effect_player and sound_driver_flags.
 */
void CommandEffectsGoOn(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = effect_player->paused;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        track = effect_tracks;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->voice.mask |= VOICE_SILENCE;
            }
            voice <<= 1;
            track++;
        } while (voices);
        effect_player->active = effect_player->paused;
        effect_player->paused = 0;
        VoicesNoiseWrite();
        VoicesReverbWrite();
        VoicesModulationWrite();
    }
    sound_driver_flags &= ~EFFECTS_PAUSED;
}

/*
 * @routine main 8002CC18 CommandReverbBalance
 * WHAT IT DOES: Command 224: sets on which side the reverb is louder.
 * HOW: Has the reverb's depth written again.
 * Entry: the balance, 64 for the middle. Exit: reverb_balance.
 */
void CommandReverbBalance(SoundCommand *command)
{
    reverb_balance = command->args[0] & 0x7F;
    music_player->updateFlags |= UPDATE_REVERB;
}

/*
 * @routine main 8002CC44 CommandReverbAmount
 * WHAT IT DOES: Command 228: sets how much reverb the game adds to all voices.
 * HOW: Any value but 0 gives every voice reverb, whatever the song says.
 * Entry: the amount. Exit: reverb_amount and sound_driver_flags.
 */
void CommandReverbAmount(SoundCommand *command)
{
    s32 amount;

    amount = (u8)command->args[0];
    reverb_amount = amount;
    if (amount) {
        sound_driver_flags |= REVERB_ON_ALL;
    } else {
        sound_driver_flags &= ~REVERB_ON_ALL;
    }
    VoicesReverbWrite();
    music_player->updateFlags |= UPDATE_REVERB;
}

/*
 * @routine main 8002CCBC CommandForgetSong
 * WHAT IT DOES: Command 242: forgets the song that was kept.
 * HOW: The place counts as free when its song's number is 0.
 * Entry: nothing. Exit: kept_music.
 */
void CommandForgetSong(void)
{
    kept_music[0].songId = 0;
}

/*
 * @routine main 8002CCCC CommandForgetBattleSong
 * WHAT IT DOES: Command 243: forgets the battle song that was kept.
 * HOW: As CommandForgetSong.
 * Entry: nothing. Exit: kept_music.
 */
void CommandForgetBattleSong(void)
{
    kept_music[1].songId = 0;
}

/*
 * @routine main 8002CCDC CommandEffectsPutAside
 * WHAT IT DOES: Command 244: puts the sound effects aside, for a battle.
 * HOW: Copies their tracks and their player to where the second music has its tracks, without the menu's
 *      effect. Then it stops the effects and sets all channels to full volume and normal pitch.
 * Entry: the command's record, which is used again for the volume and the pitch. Exit: sound_driver_flags.
 */
void CommandEffectsPutAside(SoundCommand *command)
{
    s32 *from;
    s32 *to;
    u16 count;
    EffectState *kept;

    EffectsFindSounding();
    from = (s32 *)&sound_tracks[EFFECTS];
    to = (s32 *)&sound_tracks[SECOND_MUSIC];
    count = EFFECT_WORDS;
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    count = EFFECT_STATE_WORDS;
    from = (s32 *)effect_player;
    kept = (EffectState *)to;
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    if (effect_tracks[6].kind == KIND_MENU_EFFECT) {
        kept->active &= NOT_MENU_EFFECT_VOICES;
        kept->keyOn &= NOT_MENU_EFFECT_VOICES;
    }
    sound_driver_flags |= EFFECTS_PUT_ASIDE;
    EffectsStop();
    command->args[0] = 127;
    CommandVolumeAll(command);
    command->args[0] = 0;
    CommandPitchAll(command);
}

/*
 * @routine main 8002CDD0 CommandEffectsBringBack
 * WHAT IT DOES: Command 245: brings back the sound effects that were put aside.
 * HOW: Copies tracks and player back and lets the keys of the voices go that are no longer in use.
 * Entry: nothing. Exit: the effects; sound_driver_flags.
 */
void CommandEffectsBringBack(void)
{
    s32 *from;
    s32 *to;
    u16 count;
    s32 active;

    if (sound_driver_flags & EFFECTS_PUT_ASIDE) {
        from = (s32 *)&sound_tracks[SECOND_MUSIC];
        to = (s32 *)&sound_tracks[EFFECTS];
        count = EFFECT_WORDS;
        do {
            count--;
            *to++ = *from++;
        } while (count != 0);
        active = effect_player->active;
        count = EFFECT_STATE_WORDS;
        to = (s32 *)effect_player;
        do {
            count--;
            *to++ = *from++;
        } while (count != 0);
        effect_player->keyOff = active & ~effect_player->active;
        sound_driver_flags &= ~EFFECTS_PUT_ASIDE;
        VoicesNoiseWrite();
        VoicesReverbWrite();
        VoicesModulationWrite();
        music_player->updateFlags |= UPDATE_NOISE_CLOCK;
    }
}

/*
 * @routine main 8002CEC0 CommandStreamPlay
 * WHAT IT DOES: Command 248: plays a long sound as a stream, without reverb.
 * HOW: The voices it takes are no longer the effects'.
 * Entry: the sound, the pan, the volume. Exit: the stream runs.
 */
void CommandStreamPlay(SoundCommand *command)
{
    StreamStart(command);
    effect_player->active &= ~stream_voices;
    effect_player->reverbVoices &= ~stream_voices;
    VoicesReverbWrite();
}

/*
 * @routine main 8002CF1C CommandStreamPlayReverb
 * WHAT IT DOES: Command 249: plays a long sound as a stream, with reverb.
 * HOW: As CommandStreamPlay.
 * Entry: the sound, the pan, the volume. Exit: the stream runs.
 */
void CommandStreamPlayReverb(SoundCommand *command)
{
    StreamStart(command);
    effect_player->active &= ~stream_voices;
    effect_player->reverbVoices |= stream_voices;
    VoicesReverbWrite();
}

/*
 * @routine main 8002CF78 CommandStreamStop
 * WHAT IT DOES: Command 250: ends the streamed sound.
 * HOW: Leaves it to StreamStop.
 * Entry: nothing. Exit: the stream's voices are free.
 */
void CommandStreamStop(void)
{
    StreamStop();
}

/*
 * @routine main 8002CF98 CommandNothing
 * WHAT IT DOES: Nothing. It stands in the table for all numbers without a command.
 * HOW: Empty.
 * Entry: nothing. Exit: nothing.
 */
void CommandNothing(void)
{
}

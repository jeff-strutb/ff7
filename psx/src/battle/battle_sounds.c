/* The sounds of a battle: the music at its end, and single sounds from the side where they belong. */
#include "battle_pictures.h"

#define MUSIC_BUFFER 0x801D0000

/* Commands of the sound driver. */
#define SOUND_PLAY_MUSIC 0x10
#define SOUND_PLAY_MUSIC_2 0x14
#define SOUND_PLAY 0x20
#define SOUND_PLAY_VOICE_4 0x2B
#define SOUND_PLAY_BOTH_SIDES 0x30
#define SOUND_VOLUME 0xA0
#define SOUND_FADE_MUSIC 0xC1
#define SOUND_STOP_EFFECTS 0xF1

/* A command with its values, for the door that takes a record. */
typedef struct {
    s16 op;                             /* 0x0 */
    s32 values[2];                      /* 0x4 */
} SoundCall;

extern s32 kept_music_voices;
extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern SoundCall menu_sound_call;

extern void RunSoundCommand(void);
extern void RunSoundCommandAtOnce(SoundCall *call);
void PlayBattleEndMusic(void);

/*
 * @routine battle 800BB804 StartVictoryMusic
 * WHAT IT DOES: Starts the music of a won battle.
 * HOW: Reads it from the disc; PlayBattleEndMusic plays it when it is there. A battle that ends without it only forgets
 *      the request.
 * Entry: nothing. Exit: nothing.
 */
void StartVictoryMusic(void)
{
    if (!(battleSetup.battleModeFlags & 0x20)) {
        DiscRead(30695, 4096, (void *)MUSIC_BUFFER, PlayBattleEndMusic);
        CheckEffectThread();
    } else {
        battleEndMusicPending = 0;
        victoryPosePending = 0;
    }
}

/*
 * @routine battle 800BB864 StartEndMusic
 * WHAT IT DOES: Starts the other music of a battle's end.
 * HOW: Reads it from the disc; PlayBattleEndMusic plays it when it is there.
 * Entry: nothing. Exit: nothing.
 */
void StartEndMusic(void)
{
    DiscRead(30694, 2048, (void *)MUSIC_BUFFER, PlayBattleEndMusic);
    CheckEffectThread();
}

/*
 * @routine battle 800BB89C PlayBattleEndMusic
 * WHAT IT DOES: Plays the music that was read for the end of the battle.
 * HOW: Two commands can start it. The second is used when flag 0x10 of the battle is not set and kept_music_voices is 0.
 * Entry: nothing. Exit: nothing; the requests for music are done.
 */
void PlayBattleEndMusic(void)
{
    battleEndMusicPending = 0;
    victoryPosePending = 0;
    if (battleSetup.battleModeFlags & 0x10 || kept_music_voices != 0) {
        sound_command = SOUND_PLAY_MUSIC;
    } else {
        sound_command = SOUND_PLAY_MUSIC_2;
    }
    sound_first_value = MUSIC_BUFFER;
    RunSoundCommand();
}

/*
 * @routine battle 800BB90C ResetBattleSoundVolume
 * WHAT IT DOES: Sets the volume of the battle's sounds back to full.
 * HOW: Command 0xA0 with 127.
 * Entry: nothing. Exit: nothing.
 */
void ResetBattleSoundVolume(void)
{
    sound_command = SOUND_VOLUME;
    sound_first_value = 127;
    RunSoundCommand();
}

/*
 * @routine battle 800BB944 StopBattleSounds
 * WHAT IT DOES: Stops the sounds of the battle.
 * HOW: Sets the volume back, then command 0xF1.
 * Entry: nothing. Exit: nothing.
 */
void StopBattleSounds(void)
{
    ResetBattleSoundVolume();
    sound_command = SOUND_STOP_EFFECTS;
    RunSoundCommand();
}

/*
 * @routine battle 800BB978 FadeOutBattleMusic
 * WHAT IT DOES: Lets the battle's music fade away.
 * HOW: Command 0xC1 with 300 and 0.
 * Entry: nothing. Exit: nothing.
 */
void FadeOutBattleMusic(void)
{
    sound_command = SOUND_FADE_MUSIC;
    sound_first_value = 300;
    sound_second_value = 0;
    RunSoundCommand();
}

/*
 * @routine battle 800BB9B8 SoundPlayBothSides
 * WHAT IT DOES: Plays a sound of the battle menu.
 * HOW: Hands the driver a record of its own, with the sound for both of its values.
 * Entry: the sound. Exit: nothing.
 */
void SoundPlayBothSides(u16 sound)
{
    menu_sound_call.op = SOUND_PLAY_BOTH_SIDES;
    menu_sound_call.values[0] = sound;
    menu_sound_call.values[1] = sound;
    RunSoundCommandAtOnce(&menu_sound_call);
}

/*
 * @routine battle 800BB9FC PlayBattleSoundVoice4
 * WHAT IT DOES: Plays a sound in the middle on voice 4.
 * HOW: Command 0x2B with 64 for the side.
 * Entry: the sound. Exit: nothing.
 */
void PlayBattleSoundVoice4(u16 sound)
{
    sound_command = SOUND_PLAY_VOICE_4;
    sound_first_value = 64;
    sound_second_value = sound;
    RunSoundCommand();
}

/*
 * @routine battle 800BBA40 PlayBattleSoundCentred
 * WHAT IT DOES: Plays a sound in the middle.
 * HOW: Command 0x20 with 64 for the side.
 * Entry: the sound. Exit: nothing.
 */
void PlayBattleSoundCentred(u16 sound)
{
    sound_command = SOUND_PLAY;
    sound_first_value = 64;
    sound_second_value = sound;
    RunSoundCommand();
}

/*
 * @routine battle 800BBA84 PlayBattleSoundAtActor
 * WHAT IT DOES: Plays a sound from the side on which a unit stands.
 * HOW: The unit's place across the screen, 0 to 319, becomes 0 to 126.
 * Entry: the sound, the unit, or -1 for the side given last. Exit: nothing.
 */
void PlayBattleSoundAtActor(u16 sound, s16 unit, u8 side)
{
    if (unit == -1) {
        sound_first_value = side;
    } else {
        sound_first_value = actorScreenPlaces[unit].screenX / 5 * 2 & 0x7F;
    }
    sound_command = SOUND_PLAY;
    sound_second_value = sound;
    RunSoundCommand();
}

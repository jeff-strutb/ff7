/* Opcodes for music and sound. */
#include "ff7.h"
#include "field_script.h"

/* Commands of the sound driver. */
#define SOUND_MUSIC 16
#define SOUND_MUSIC_VT 20
#define SOUND_MUSIC_VM 21
#define SOUND_EFFECT 32

/* A command for the sound driver, in words: the number, then its six values. */
typedef struct {
    s16 command;
    s16 unk02;
    s32 values[6];          /* 0x04 */
} SoundCommand;

/* Byte n of the entry for one block in the file's table of offsets. */
#define BLOCK_START(block, n) ((u8 *)fieldScript)[fieldScript->entity_count * 8 + block * 4 + 0x20 + n]

extern SoundCommand sound_command;
extern u8 musicLocked;

void RunSoundCommand(void);
s32 RunFieldMusicCommand(void);

/*
 * @routine field 800C46A4 ClearSoundCommand
 * WHAT IT DOES: Clears the record of the sound command.
 * HOW: Sets the command and its six values to 0.
 * Entry: nothing. Exit: nothing.
 */
void ClearSoundCommand(void)
{
    SoundCommand *sound = &sound_command;
    s32 i;

    sound->command = 0;
    for (i = 0; i < 6; i++) {
        sound->values[i] = 0;
    }
}

/*
 * @routine field 800C46D0 SoundCommandOpcode
 * WHAT IT DOES: Opcode F2, akao: gives the sound driver any command, the first value one byte.
 * HOW: The command is the fourth byte; the five values may come from variables.
 * Entry: nothing. Exit: goes on.
 */
s32 SoundCommandOpcode(void)
{
    TRACE_OPCODE("akao", 3)
    ClearSoundCommand();
    sound_command.command = ARGUMENT(4);
    sound_command.values[0] = ReadFieldArgumentByte(1, 5);
    sound_command.values[1] = ReadFieldArgumentWord(2, 6);
    sound_command.values[2] = ReadFieldArgumentWord(3, 8);
    sound_command.values[3] = ReadFieldArgumentWord(4, 10);
    sound_command.values[4] = ReadFieldArgumentWord(6, 12);
    RunSoundCommand();
    PLACE += 14;
    return GO_ON;
}

/*
 * @routine field 800C4804 SoundCommandWideOpcode
 * WHAT IT DOES: Opcode DA, akao2: gives the sound driver any command, all values two bytes.
 * HOW: The command is the fourth byte; the five values may come from variables.
 * Entry: nothing. Exit: goes on.
 */
s32 SoundCommandWideOpcode(void)
{
    TRACE_OPCODE("akao2", 3)
    ClearSoundCommand();
    sound_command.command = ARGUMENT(4);
    sound_command.values[0] = ReadFieldArgumentWord(1, 5);
    sound_command.values[1] = ReadFieldArgumentWord(2, 7);
    sound_command.values[2] = ReadFieldArgumentWord(3, 9);
    sound_command.values[3] = ReadFieldArgumentWord(4, 11);
    sound_command.values[4] = ReadFieldArgumentWord(6, 13);
    RunSoundCommand();
    PLACE += 15;
    return GO_ON;
}

/*
 * @routine field 800C493C PlaySoundOpcode
 * WHAT IT DOES: Opcode F1, se: plays a sound effect.
 * HOW: The first argument is the sound; the second, one byte, goes in front of it.
 * Entry: nothing. Exit: goes on.
 */
s32 PlaySoundOpcode(void)
{
    TRACE_OPCODE("se", 3)
    ClearSoundCommand();
    sound_command.command = SOUND_EFFECT;
    sound_command.values[0] = ReadFieldArgumentByte(2, 4);
    sound_command.values[1] = ReadFieldArgumentWord(1, 2);
    RunSoundCommand();
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800C49EC PlayMusicOpcode
 * WHAT IT DOES: Opcode F0, music: starts a piece of the field's music with the driver's command 16.
 * HOW: Sets the command; RunFieldMusicCommand finds the piece.
 * Entry: nothing. Exit: goes on.
 */
s32 PlayMusicOpcode(void)
{
    TRACE_OPCODE("music", 1)
    ClearSoundCommand();
    sound_command.command = SOUND_MUSIC;
    return RunFieldMusicCommand();
}

/*
 * @routine field 800C4A40 PlayMusicSecondOpcode
 * WHAT IT DOES: Opcode F3, musvt: starts a piece of the field's music with the driver's command 20.
 * HOW: Sets the command; RunFieldMusicCommand finds the piece.
 * Entry: nothing. Exit: goes on.
 */
s32 PlayMusicSecondOpcode(void)
{
    TRACE_OPCODE("musvt", 1)
    ClearSoundCommand();
    sound_command.command = SOUND_MUSIC_VT;
    return RunFieldMusicCommand();
}

/*
 * @routine field 800C4A94 PlayMusicThirdOpcode
 * WHAT IT DOES: Opcode F4, musvm: starts a piece of the field's music with the driver's command 21.
 * HOW: Sets the command; RunFieldMusicCommand finds the piece.
 * Entry: nothing. Exit: goes on.
 */
s32 PlayMusicThirdOpcode(void)
{
    TRACE_OPCODE("musvm", 1)
    ClearSoundCommand();
    sound_command.command = SOUND_MUSIC_VM;
    return RunFieldMusicCommand();
}

/*
 * @routine field 800C4AE8 MusicCommandOpcode
 * WHAT IT DOES: Opcode FD, cmusc: starts a piece of the field's music with a command and two values of the script's choice.
 * HOW: The command is the third byte. RunFieldMusicCommand finds the piece and moves on 2 bytes; the other 6 are added here.
 * Entry: nothing. Exit: goes on.
 */
s32 MusicCommandOpcode(void)
{
    s32 result;

    TRACE_OPCODE("cmusc", 5)
    ClearSoundCommand();
    sound_command.command = ARGUMENT(3);
    sound_command.values[1] = ReadFieldArgumentWord(3, 4);
    sound_command.values[2] = ReadFieldArgumentWord(4, 6);
    result = RunFieldMusicCommand();
    PLACE += 6;
    return result;
}

/*
 * @routine field 800C4BCC RunFieldMusicCommand
 * WHAT IT DOES: Gives the sound driver the command that was made ready, with the piece of music the opcode names.
 * HOW: The piece is an extra block of the script file. It is noted as the field's music. While the music is locked
 *      nothing happens.
 * Entry: sound_command with the command. Exit: goes on, 2 bytes further.
 */
s32 RunFieldMusicCommand(void)
{
    s16 block;

    if (musicLocked == 0) {
        block = ARGUMENT(1);
        TRACE_VALUE("music=", block, 2)
        fieldState->field_music = sound_command.values[0] = (s32)fieldScript + GetScriptBlockOffset(block);
        RunSoundCommand();
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C4C9C GetScriptBlockOffset
 * WHAT IT DOES: Gives the offset of one of the extra blocks of the script file.
 * HOW: The table of offsets stands behind the entities' names, four bytes each, lowest byte first.
 * Entry: the block's number. Exit: its offset from the file's start.
 */
s32 GetScriptBlockOffset(s16 block)
{
    s32 offset;

    offset = BLOCK_START(block, 0);
    offset |= BLOCK_START(block, 1) << 8;
    offset |= BLOCK_START(block, 2) << 16;
    offset |= BLOCK_START(block, 3) << 24;
    return offset;
}

/*
 * @routine field 800C4CE8 SetBattleMusicOpcode
 * WHAT IT DOES: Opcode F6, bmusc: chooses the music of the battles.
 * HOW: The piece is an extra block of the script file. While the music is locked the place is set to 0.
 * Entry: nothing. Exit: goes on.
 */
s32 SetBattleMusicOpcode(void)
{
    s16 block;

    TRACE_OPCODE("bmusc", 1)
    if (musicLocked == 0) {
        block = ARGUMENT(1);
        TRACE_VALUE("bmusic=", block, 2)
        fieldState->battle_music = (s32)fieldScript + GetScriptBlockOffset(block);
    } else {
        fieldState->battle_music = 0;
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C4DE8 SetFieldMusicOpcode
 * WHAT IT DOES: Opcode FC, fmusc: notes a piece as the music of the field without starting it.
 * HOW: The piece is an extra block of the script file. While the music is locked the place is set to 0.
 * Entry: nothing. Exit: goes on.
 */
s32 SetFieldMusicOpcode(void)
{
    s16 block;

    TRACE_OPCODE("fmusc", 1)
    if (musicLocked == 0) {
        block = ARGUMENT(1);
        TRACE_VALUE("bmusic=", block, 2)
        fieldState->field_music = (s32)fieldScript + GetScriptBlockOffset(block);
    } else {
        fieldState->field_music = 0;
    }
    PLACE += 2;
    return GO_ON;
}

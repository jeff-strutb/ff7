/* Opcodes that ask about the music, set the countdown, put a clock or a number into a window, and set how the battles
 * of the field go. */
#include "ff7.h"
#include "script_engine.h"

/* One message window with its text. 0x30 bytes. */
typedef struct {
    u8 *text;               /* 0x00 */
    s16 x, y;               /* 0x04 */
    s16 width, height;      /* 0x08 */
    s16 shownWidth;         /* 0x0C  while the window opens or closes */
    s16 shownHeight;        /* 0x0E */
    s16 textScroll;         /* 0x10 */
    s16 shownLength;        /* 0x12  characters shown so far */
    s16 textLength;         /* 0x14  characters of the page */
    s16 lineCount;          /* 0x16  lines of the page */
    u8 unk18;
    u8 style;               /* 0x19 */
    u8 cursorShown;         /* 0x1A */
    u8 extraKind;           /* 0x1B  1 adds a clock, 2 a number */
    u8 numberOption;        /* 0x1C */
    u8 numberDigits;        /* 0x1D */
    u8 unk1E[2];
    s32 number;             /* 0x20 */
    s16 cursorX, cursorY;   /* 0x24 */
    s16 extraX, extraY;     /* 0x28 */
    s16 state;              /* 0x2C */
    u16 lockFlags;          /* 0x2E */
} MessageWindow;

/* What the opcode chmst answers. */
#define MUSIC_PLAYS 1
#define EFFECT_PLAYS 2

extern s16 music_measure;
extern s16 music_beat;
extern s32 music_active_voices;
extern s32 effect_player;
extern MessageWindow fieldWindows[];
extern s16 battleExitFlags;
extern volatile s32 countdownTime[];   /* the time left on the countdown, in seconds */

/*
 * @routine field 800D3D40 GetSoundStateOpcode
 * WHAT IT DOES: Opcode F7, chmph: puts into two variables how far the music is.
 * HOW: Both numbers are the sound driver's.
 * Entry: nothing. Exit: goes on.
 */
s32 GetSoundStateOpcode(void)
{
    TRACE_OPCODE("chmph", 3)
    WriteFieldVariableWord(1, 2, music_measure);
    WriteFieldVariableByte(2, 3, music_beat);
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800D3DCC IsMusicPlayingOpcode
 * WHAT IT DOES: Opcode FE, chmst: puts into a variable whether something is to be heard.
 * HOW: 1 is for music, 2 for sound effects; the driver has a word for each with the voices in use.
 * Entry: nothing. Exit: goes on.
 */
s32 IsMusicPlayingOpcode(void)
{
    u8 playing;

    TRACE_OPCODE("chmst", 2)
    playing = 0;
    if (music_active_voices != 0) {
        playing = MUSIC_PLAYS;
    }
    if (effect_player != 0) {
        playing |= EFFECT_PLAYS;
    }
    WriteFieldVariableByte(2, 2, playing);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800D3E64 SetCountdownOpcode
 * WHAT IT DOES: Opcode 38, sttim: sets the countdown.
 * HOW: Hours, minutes and seconds become seconds.
 * Entry: nothing. Exit: goes on.
 */
s32 SetCountdownOpcode(void)
{
    s32 seconds;

    TRACE_OPCODE("sttim", 5)
    seconds = ReadFieldArgumentByte(1, 3) * 60 * 60;
    seconds += ReadFieldArgumentByte(2, 4) * 60;
    seconds += ReadFieldArgumentByte(4, 5);
    countdownTime[0] = seconds;
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800D3F30 AddWindowExtraOpcode
 * WHAT IT DOES: Opcode 36, wspcl: gives a window a clock or a number.
 * HOW: The arguments are the window, what it gets and the place in the window.
 * Entry: nothing. Exit: goes on.
 */
s32 AddWindowExtraOpcode(void)
{
    s32 window;

    TRACE_OPCODE("wspcl", 5)
    window = ARGUMENT(1);
    fieldWindows[window].extraKind = ARGUMENT(2);
    fieldWindows[window].extraX = ARGUMENT(3);
    fieldWindows[window].extraY = ARGUMENT(4);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D4038 SetWindowNumberOpcode
 * WHAT IT DOES: Opcode 37, wnumb: sets the number a window shows.
 * HOW: The arguments are the window, the number in two halves, the low one first, and how many digits it has.
 * Entry: nothing. Exit: goes on.
 */
s32 SetWindowNumberOpcode(void)
{
    s32 window;
    s32 number;

    TRACE_OPCODE("wnumb", 7)
    window = ARGUMENT(2);
    number = ReadFieldArgumentWord(1, 3);
    number |= ReadFieldArgumentWord(2, 5) << 16;
    fieldWindows[window].number = number;
    fieldWindows[window].numberDigits = ARGUMENT(7);
    PLACE += 8;
    return GO_ON;
}

/*
 * @routine field 800D4160 SetBattleModeOpcode
 * WHAT IT DOES: Opcode 72, btlmd: sets how the battles of the field go.
 * HOW: The two bytes are flags that the battle reads. The first is stored as 16 bits.
 * Entry: nothing. Exit: goes on.
 */
s32 SetBattleModeOpcode(void)
{
    TRACE_OPCODE("btlmd", 2)
    STATE->battleMode = ARGUMENT(1);
    STATE->battleModeHigh = ARGUMENT(2);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800D4214 SetBattleModeWideOpcode
 * WHAT IT DOES: Opcode 22, btmd2: sets how the battles of the field go, with two bytes for each number.
 * HOW: The fourth byte is lost, for its number has room for one byte only.
 * Entry: nothing. Exit: goes on.
 */
s32 SetBattleModeWideOpcode(void)
{
    TRACE_OPCODE("btmd2", 2)
    STATE->battleMode = ARGUMENT(1);
    STATE->battleMode |= ARGUMENT(2) << 8;
    STATE->battleModeHigh = ARGUMENT(3);
    STATE->battleModeHigh |= ARGUMENT(4) << 8;
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D4300 GetBattleResultOpcode
 * WHAT IT DOES: Opcode 23, btrlt: puts into a variable how the last battle ended.
 * HOW: The battle leaves its flags in battleExitFlags.
 * Entry: nothing. Exit: goes on.
 */
s32 GetBattleResultOpcode(void)
{
    TRACE_OPCODE("btrlt", 2)
    WriteFieldVariableWord(2, 2, battleExitFlags);
    PLACE += 3;
    return GO_ON;
}

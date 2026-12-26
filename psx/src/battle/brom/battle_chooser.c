/* A test program that lets a number be chosen and starts that battle. */
#include "ff7.h"

#define PACKED ((u8 *)0x801B0000)
#define PICTURE ((u8 *)0x801C0000)
#define PICTURE_FILE 4                  /* its number in the battle's table of files */
#define LAST_BATTLE 1023
#define MEMBERS 3
#define DIGITS 4
#define PACKETS 0x2000
#define HELD_LONG 9                     /* pictures until a held button counts again and again */

/* The buttons. */
#define TRIANGLE 0x10
#define CIRCLE 0x20
#define SELECT 0x100
#define START 0x800
#define UP 0x1000
#define RIGHT 0x2000
#define DOWN 0x4000
#define LEFT 0x8000

extern u16 battleRequest;
extern u16 battleExitFlags;
extern s16 screen_buffer;
extern volatile u16 blank_picture;
extern u16 game_mode;
extern u8 chooserLabelText[];
extern u8 chooserZeroText[];
extern RECT chooserBar;
extern DRAWENV chooserDrawEnv;
extern DISPENV chooserDisplayEnv;
extern u8 chooserPackets[][PACKETS];
extern u32 chooserLists[];

extern s32 ClearImage(RECT *area, s32 red, s32 green, s32 blue);
extern void ClearOTag(u32 *list, s32 length);
extern void DrawOTag(u32 *list);
extern s32 DrawSync(s32 mode);
extern void PutDispEnv(DISPENV *env);
extern void PutDrawEnv(DRAWENV *env);
extern s32 ResetGraph(s32 mode);
extern DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern void SetDispMask(s32 on);
extern s32 SetGraphDebug(s32 level);
extern s32 VSync(s32 mode);
extern void NextProgramLoad(void);
extern void BattleFileLoad(s32 file, void *dest, void (*done)(void));
extern void DiscWait(void (*work)(void));
extern s32 UnpackGzip(u8 *source, u8 *dest);
extern void UpdatePartyWideBonuses(void);
extern void UpdateCharacterStats(u8 member);
extern s32 PadReadBoth(void);
extern void PadUpdateBattle(void);
extern void ComputeMemberStats(s32 member);
extern void MenuTestStart(void);
extern void UpdatePartyLimits(void);
extern void PacketPlaceSet(void *packets);
extern void DrawListSet(u32 *list);
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *text, s32 color);
extern void ConvertRawPicture(void *picture);
extern s32 SendRawPicture(void *picture, s32 x, s32 y);
void ChooseBattleNumber(void);

/*
 * @routine brom 800A0000 SetUpChooserScreen
 * WHAT IT DOES: Sets up the screen for the chooser.
 * HOW: Drawing goes to the picture that is shown, so that what stands there stays until it is drawn over.
 * Entry: nothing. Exit: nothing.
 */
void SetUpChooserScreen(void)
{
    ResetGraph(0);
    SetGraphDebug(0);
    SetDispMask(1);
    SetDefDispEnv(&chooserDisplayEnv, 0, 232, 320, 240);
    SetDefDrawEnv(&chooserDrawEnv, 0, 240, 320, 224);
    chooserDisplayEnv.isrgb24 = 0;
    chooserDrawEnv.dfe = 1;
    chooserDrawEnv.dtd = 0;
    chooserDrawEnv.isbg = 0;
    chooserDrawEnv.tpage = 0;
    VSync(0);
    PutDispEnv(&chooserDisplayEnv);
    PutDrawEnv(&chooserDrawEnv);
}

/*
 * @routine brom 800A00CC RunBattleChooser
 * WHAT IT DOES: Runs the chooser and says which program follows.
 * HOW: Waits until the blank draws nothing of its own any more. A chosen battle is loaded, unless the chooser
 *      was left.
 * Entry: nothing. Exit: game_mode is 1 for the battle, 2 when the chooser was left.
 */
void RunBattleChooser(void)
{
    while (blank_picture) {
    }
    screen_buffer = 1;
    SetUpChooserScreen();
    ChooseBattleNumber();
    if (battleExitFlags) {
        game_mode = 2;
    } else {
        game_mode = 1;
        NextProgramLoad();
    }
}

/*
 * @routine brom 800A015C ShowChooserPicture
 * WHAT IT DOES: Shows the background picture as soon as it is read.
 * HOW: Unpacks it, changes red and blue over and sends it to the middle of the screen.
 * Entry: nothing; the packed picture is at PACKED. Exit: nothing.
 */
void ShowChooserPicture(void)
{
    if (UnpackGzip(PACKED, PICTURE) > 0) {
        ConvertRawPicture(PICTURE);
        SendRawPicture(PICTURE, -1, -1);
    }
}

/*
 * @routine brom 800A01A0 ChooseBattleNumber
 * WHAT IT DOES: Lets the number of a battle be chosen.
 * HOW: Up and down change it by 1, left and right by 10. Select starts the battle, start or circle leaves.
 *      Triangle works the party out anew and reads the picture again. A button that is held counts again
 *      after a while.
 * Entry: battleRequest is the number to begin with. Exit: the number there; battleExitFlags is not 0 when the chooser
 *        was left.
 */
void ChooseBattleNumber(void)
{
    u8 text[96];
    s32 number;
    s32 done;
    s32 held;
    s32 last;
    s32 now;
    s32 pressed;
    s32 page;
    s32 rest;
    s32 digit;
    s32 i;
    u32 at;

    number = battleRequest;
    battleExitFlags = 0;
    done = 0;
    PadUpdateBattle();
    PadUpdateBattle();
    for (i = 0; i < MEMBERS; i++) {
        ComputeMemberStats(i);
        UpdateCharacterStats(i);
    }
    UpdatePartyWideBonuses();
    while (!done) {
        held = 0;
        last = 0;
        BattleFileLoad(PICTURE_FILE, PACKED, ShowChooserPicture);
        DiscWait(NULL);
        page = 0;
        while (1) {
            now = PadReadBoth();
            pressed = (last ^ now) & now;
            ClearOTag(&chooserLists[page], 1);
            DrawListSet(&chooserLists[page]);
            PacketPlaceSet(chooserPackets[page]);
            if (last == now) {
                if (held++ >= HELD_LONG) {
                    pressed = last;
                }
            } else {
                held = 0;
            }
            last = now;
            if (pressed & SELECT) {
                done = 1;
                break;
            }
            if (pressed & (START | CIRCLE)) {
                battleExitFlags = 0x8000;
                done = 1;
                break;
            }
            if (!(pressed & CIRCLE)) {
                if (pressed & TRIANGLE) {
                    ComputeMemberStats(0);
                    UpdateCharacterStats(0);
                    ComputeMemberStats(1);
                    UpdateCharacterStats(1);
                    ComputeMemberStats(2);
                    UpdateCharacterStats(2);
                    UpdatePartyWideBonuses();
                    MenuTestStart();
                    UpdatePartyLimits();
                    ComputeMemberStats(0);
                    UpdateCharacterStats(0);
                    ComputeMemberStats(1);
                    UpdateCharacterStats(1);
                    ComputeMemberStats(2);
                    UpdateCharacterStats(2);
                    UpdatePartyWideBonuses();
                    break;
                }
                if (pressed & UP) {
                    number++;
                } else if (pressed & DOWN) {
                    number--;
                } else if (pressed & LEFT) {
                    if (number < 0) {
                        number = 0;
                    } else {
                        number += 10;
                    }
                } else if (pressed & RIGHT) {
                    number -= 10;
                }
            }
            if (number < 0) {
                number = 0;
            } else if (number > LAST_BATTLE) {
                number = LAST_BATTLE;
            }
            rest = number;
            for (at = 0; at < 8; at++) {
                text[at] = chooserZeroText[at];
            }
            digit = DIGITS;
            while (rest) {
                digit--;
                text[digit] += rest % 10;
                rest /= 10;
            }
            DrawMenuSignsLow(chooserBar.x, 178, chooserLabelText, 0);
            DrawMenuSignsLow(chooserBar.x + 48, 178, text, 0);
            ClearImage(&chooserBar, 255, 255, 255);
            DrawOTag(&chooserLists[page]);
            page ^= 1;
            DrawSync(0);
            VSync(2);
        }
    }
    battleRequest = number;
}

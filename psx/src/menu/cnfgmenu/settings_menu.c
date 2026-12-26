/* The Config menu: ten settings with a cursor over them, the colours of the windows, and the screen
 * that gives the buttons other uses. */
#include "../menu.h"

#define SETTINGS 10
#define SETTING_WINDOW 0                /* the rows of the menu */
#define SETTING_SOUND 1
#define SETTING_CONTROLLER 2
#define SETTING_CURSOR 3
#define SETTING_ATB 4
#define SETTING_BATTLE_SPEED 5
#define SETTING_BATTLE_MESSAGE 6
#define SETTING_FIELD_MESSAGE 7
#define SETTING_CAMERA 8
#define SETTING_MAGIC_ORDER 9

#define STEP_SETTINGS 0                 /* config_step: the cursor is on the ten settings */
#define STEP_CORNER 1                   /* on the four corners of the window */
#define STEP_COLOUR 2                   /* on red, green and blue of one corner */
#define STEP_BUTTONS 3                  /* on the uses of the buttons */

/* Rows of the texts config_texts. */
#define TEXT_SOUNDS 15
#define TEXT_CONTROLLERS 18
#define TEXT_CURSORS 20
#define TEXT_ATB 22
#define TEXT_CAMERAS 25
#define TEXT_SLOW 28
#define TEXT_FAST 29
#define TEXT_MAGIC_ORDER 33
#define TEXT_SPELL_KINDS 34
#define TEXT_NUMBER 38
#define TEXT_BUTTON_USES 39
#define TEXT_TO_CUSTOMIZE 48
#define TEXT_TO_END 49

/* The Japanese release writes its texts with the small signs, the American one with the letters of the
 * other texts. The rows of the texts and the places of the magic order differ with them. */
#ifdef JAPAN
#define DrawLabelLow DrawMenuSignsLow
#define TEXT_LENGTH 28
#define COLOUR_TEXT_LENGTH TEXT_LENGTH  /* the signs of the colours are three more rows of the texts */
#define MAGIC_ORDER_X 213
#define MAGIC_ORDER_WIDTH 40
#define MAGIC_NUMBER_X 165
#define BUTTON_LABEL_UP 0               /* how far the name of a use stands above its row */
#else
#define DrawLabelLow DrawMenuTextLow
#define TEXT_LENGTH 48
#define COLOUR_TEXT_LENGTH 6
#define MAGIC_ORDER_X 189
#define MAGIC_ORDER_WIDTH 52
#define MAGIC_NUMBER_X 149
#define BUTTON_LABEL_UP 2
#endif

#define BUTTON_USES 10                  /* rows of the screen for the buttons */
#define BUTTONS 16
#define PRESSABLE_BUTTONS 12            /* the lowest bits of the pad, without the directions */
#define NEEDED_USES 3
#define BUTTON_START 0x800
#define COLOUR_BYTES 12                 /* red, green and blue of four corners */
#define LARGEST 255

/* The settings in the saved game. Those of two or three bits share one word. */
#define SAVED_BATTLE_SPEED savedGame.unk10A8[0x30]
#define SAVED_BATTLE_MESSAGE savedGame.unk10A8[0x31]
#define SAVED_SETTINGS (*(u16 *)&savedGame.unk10A8[0x32])
#define SAVED_BUTTON_USES (&savedGame.unk10A8[0x34])
#define SAVED_FIELD_MESSAGE savedGame.unk10A8[0x44]

/* The sound driver's commands. */
#define SOUND_STEREO 128
#define SOUND_MONO 129
#define SOUND_WIDE 130

typedef struct {
    /* 0x0 */ u8 place;                 /* where its picture lies: column in the low two bits, row above */
    /* 0x1 */ u8 colour;
} ButtonPicture;

extern u8 window_colours[];
extern u16 heldButtons;                  /* first pad: buttons that are down */
extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s32 config_step;
extern ButtonPicture button_pictures[];
extern u8 config_button_order[];
extern u8 config_texts[][TEXT_LENGTH];
extern u8 config_colour_letters[][COLOUR_TEXT_LENGTH];
extern u8 config_magic_orders[][3];
extern RECT config_windows[];
extern u16 config_pad_held;
extern u16 config_pad_before;
extern u16 config_pad_pressed;
extern s32 config_needed_uses[];
extern MenuCursor config_cursors[];
extern s32 config_button_row;
extern u8 config_colours[];

#ifdef JAPAN
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 colour);
#endif
extern void RunSoundCommand(void);
extern s32 PadReadBoth(void);
extern void SaveWindowColours(void);
extern void RestoreWindowColours(void);
extern void UseWindowColours(u8 *colours);
extern void DrawColourRect(RECT *rect, u8 red, u8 green, u8 blue);
extern void DrawRaisedBoxLow(RECT *box);
extern void PlayConfigMenuSound(s32 sound);

/*
 * @routine cnfgmenu 801D0080 SoundSetSpeakers
 * WHAT IT DOES: Tells the sound driver how to use the two speakers.
 * HOW: Each setting has a command of its own. The driver is called for any other number too.
 * Entry: 0 mono, 1 stereo, 2 wide. Exit: nothing.
 */
void SoundSetSpeakers(s32 setting)
{
    switch (setting) {
    case 0:
        sound_command = SOUND_MONO;
        sound_first_value = SOUND_MONO;
        sound_second_value = SOUND_MONO;
        break;
    case 1:
        sound_command = SOUND_STEREO;
        sound_first_value = SOUND_STEREO;
        sound_second_value = SOUND_STEREO;
        break;
    case 2:
        sound_command = SOUND_WIDE;
        sound_first_value = SOUND_WIDE;
        sound_second_value = SOUND_WIDE;
        break;
    }
    RunSoundCommand();
}

/*
 * @routine cnfgmenu 801D0118 ButtonFindPressed
 * WHAT IT DOES: Finds the button that was pressed.
 * HOW: The lowest of the twelve bits that are not directions.
 * Entry: the buttons, one bit each. Exit: the number of the button, 255 for none.
 */
u8 ButtonFindPressed(u16 buttons)
{
    s32 i;

    for (i = 0; i < PRESSABLE_BUTTONS; i++) {
        if (buttons >> i & 1) {
            return i;
        }
    }
    return NOTHING;
}

/*
 * @routine cnfgmenu 801D014C ButtonDrawPicture
 * WHAT IT DOES: Draws the picture of a button.
 * HOW: The table says where in the menus' picture it lies and which palette it has.
 * Entry: the place, the button's number. Exit: nothing.
 */
void ButtonDrawPicture(s32 x, s32 y, s32 button)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */
    u32 place;
    s32 colour;

    place = button_pictures[button].place;
    colour = button_pictures[button].colour;
    DrawMenuSpriteLow(x, y, (place & 3) * 16 + 96, (place >> 2) * 16 + 64, 16, 16, colour, 0);
}

/*
 * @routine cnfgmenu 801D01C8 DrawConfigOptionsLow
 * WHAT IT DOES: Draws the ten settings with their choices.
 * HOW: The choice that holds is white, the others grey. The three speeds are boxes on a bar. The choices
 *      for the turn gauge have places of their own in the Japanese release; in the American one each
 *      stands behind the one before it.
 * Entry: nothing. Exit: nothing.
 */
void DrawConfigOptionsLow(void)
{
    RECT box;
    s32 top;
    s32 width;
    s32 i;

    top = config_windows[1].y + 33;
    DrawLabelLow(40, config_windows[1].y + 14, config_texts[0], COLOUR_BLUE);
    for (i = 1; i < SETTINGS - 1; i++) {
        DrawLabelLow(40, top + (i - 1) * 18, config_texts[i], COLOUR_BLUE);
    }
    DrawLabelLow(40, top + (i - 1) * 18, config_texts[TEXT_MAGIC_ORDER], COLOUR_BLUE);
    for (i = 0; i < 2; i++) {
        DrawLabelLow(165 + i * 65, top, config_texts[i + TEXT_SOUNDS], (SAVED_SETTINGS & 3) == i ? COLOUR_WHITE : COLOUR_GREY);
    }
    for (i = 0; i < 2; i++) {
        DrawLabelLow(165 + i * 65, top + 18, config_texts[i + TEXT_CONTROLLERS],
                     (SAVED_SETTINGS >> 2 & 3) == i ? COLOUR_WHITE : COLOUR_GREY);
    }
    for (i = 0; i < 2; i++) {
        DrawLabelLow(165 + i * 65, top + 36, config_texts[i + TEXT_CURSORS],
                     (SAVED_SETTINGS >> 4 & 3) == i ? COLOUR_WHITE : COLOUR_GREY);
    }
#ifdef JAPAN
    for (i = 0; i < 3; i++) {
        DrawLabelLow(165 + i * 65, top + 54, config_texts[i + TEXT_ATB],
                     (SAVED_SETTINGS >> 6 & 3) == i ? COLOUR_WHITE : COLOUR_GREY);
    }
#else
    DrawLabelLow(165, top + 54, config_texts[TEXT_ATB], (SAVED_SETTINGS >> 6 & 3) == 0 ? COLOUR_WHITE : COLOUR_GREY);
    width = GetTextWidthLow(config_texts[TEXT_ATB]);
    DrawLabelLow(width + 175, top + 54, config_texts[TEXT_ATB + 1], (SAVED_SETTINGS >> 6 & 3) == 1 ? COLOUR_WHITE : COLOUR_GREY);
    width += GetTextWidthLow(config_texts[TEXT_ATB + 1]);
    DrawLabelLow(width + 185, top + 54, config_texts[TEXT_ATB + 2], (SAVED_SETTINGS >> 6 & 3) == 2 ? COLOUR_WHITE : COLOUR_GREY);
#endif
    for (i = 0; i < 2; i++) {
        DrawLabelLow(165 + i * 65, top + 126, config_texts[i + TEXT_CAMERAS],
                     (SAVED_SETTINGS >> 8 & 3) == i ? COLOUR_WHITE : COLOUR_GREY);
    }
    for (i = 0; i < 3; i++) {
        DrawLabelLow(MAGIC_ORDER_X + i * MAGIC_ORDER_WIDTH, top + 144, config_texts[config_magic_orders[SAVED_SETTINGS >> 10 & 7][i] + TEXT_SPELL_KINDS], COLOUR_WHITE);
    }
    DrawLabelLow(MAGIC_NUMBER_X, top + 144, config_texts[TEXT_NUMBER], COLOUR_WHITE);
#ifdef JAPAN
    DrawNumberZerosLow(MAGIC_NUMBER_X + 24, top + 144, (SAVED_SETTINGS >> 10 & 7) + 1, 1, COLOUR_WHITE);
#endif
    box.x = (SAVED_BATTLE_SPEED >> 1) + 184;
    box.y = top + 72;
    box.w = 8;
    box.h = 11;
    DrawRaisedBoxLow(&box);
    box.x = (SAVED_BATTLE_MESSAGE >> 1) + 184;
    box.y = top + 90;
    box.w = 8;
    box.h = 11;
    DrawRaisedBoxLow(&box);
    box.x = (SAVED_FIELD_MESSAGE >> 1) + 184;
    box.y = top + 108;
    box.w = 8;
    box.h = 11;
    DrawRaisedBoxLow(&box);
    for (i = 0; i < 3; i++) {
        DrawLabelLow(157, top + (i + 4) * 18 + 2, config_texts[TEXT_FAST], COLOUR_WHITE);
        DrawLabelLow(324, top + (i + 4) * 18 + 2, config_texts[TEXT_SLOW], COLOUR_WHITE);
#ifndef JAPAN
    }
    for (i = 0; i < 3; i++) {
#endif
        box.x = 184;
        box.y = top + (i + 4) * 18;
        box.w = 136;
        box.h = 11;
        DrawRectFrameLow(&box);
    }
#ifndef JAPAN
    DrawNumberZerosLow(MAGIC_NUMBER_X + 24, top + 146, (SAVED_SETTINGS >> 10 & 7) + 1, 1, COLOUR_WHITE);
#endif
    box.x = 0;
    box.y = 0;
    box.w = 256;
    box.h = 256;
    DrawModeAdd(0, 1, 31, &box);
}

/*
 * @routine cnfgmenu 801D069C ConfigMenuOpen
 * WHAT IT DOES: Opens the Config menu.
 * HOW: It sets the four cursors and takes a copy of the windows' colours to work on.
 * Entry: nothing. Exit: nothing.
 */
void ConfigMenuOpen(void)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */
    s32 i;

    MenuCursorInit(&config_cursors[0], 0, 0, 1, SETTINGS, 0, 0, 1, SETTINGS, 0, 0, 0, 1, 0);
    MenuCursorInit(&config_cursors[1], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0);
    MenuCursorInit(&config_cursors[2], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    MenuCursorInit(&config_cursors[3], 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0);
    config_step = STEP_SETTINGS;
    for (i = 0; i < COLOUR_BYTES; i++) {
        config_colours[i] = window_colours[i];
    }
}

/*
 * @routine cnfgmenu 801D080C RunConfigMenu
 * WHAT IT DOES: One picture of the Config menu: draws all of it and does what the buttons ask.
 * HOW: What is drawn first lies on top, so the settings and the windows come last. The small window
 *      has the colours that are being mixed; they are taken over when the corners are left with
 *      cross. Start opens the list of button uses. Left or right leaves it, but only when the three
 *      uses in config_needed_uses each lie on some button.
 * Entry: the number of the picture; a cursor that waits blinks with it. Exit: nothing.
 */
void RunConfigMenu(s32 frame)
{
    RECT area;
    RECT box;
    RECT unused[2];                     /* the frame has room for them, nothing uses them */
    s32 x;
    s32 y;
    s32 first;
    s32 place;
    s32 found;
    s32 i;
    u16 value;

    config_pad_held = PadReadBoth();
    config_pad_pressed = config_pad_held & (config_pad_before ^ config_pad_held);
    DrawMenuTitleLow(menu_picture);
    switch (config_step) {
    case STEP_SETTINGS:
        DrawMenuTextLow(16, 11, GetKernelText(TEXTS_BATTLE, config_cursors[0].row + 55, TEXT_NAME), COLOUR_WHITE);
        if (config_cursors[0].row == 0) {
            DrawWindowHand(12, config_windows[1].y + 16);
        } else {
            DrawWindowHand(12, config_windows[1].y + 35 + (config_cursors[0].row - 1) * 18);
        }
        break;
    case STEP_CORNER:
        if (frame & 2) {
            if (config_cursors[0].row == 0) {
                DrawWindowHand(12, config_windows[1].y + 16);
            } else {
                DrawWindowHand(12, config_windows[1].y + 37 + (config_cursors[0].row - 1) * 18);
            }
        }
        DrawWindowHand(config_cursors[1].column * 61 + 141, config_windows[1].y + 4 + config_cursors[1].row * 18);
        break;
    case STEP_COLOUR:
        if (frame & 2) {
            DrawWindowHand(12, config_windows[1].y + 16 + config_cursors[0].row * 18);
            DrawWindowHand(config_cursors[1].column * 61 + 141, config_windows[1].y + 4 + config_cursors[1].row * 19);
        }
        DrawWindowHand(147, config_windows[1].y + 36 + config_cursors[2].row * 12);
        x = config_windows[1].x + 173;
        y = config_windows[1].y + 35;
        DrawMenuSignLow(x, y, config_colour_letters[0][0], 2);
        DrawMenuSignLow(x, y + 12, config_colour_letters[1][0], 4);
        DrawMenuSignLow(x, y + 24, config_colour_letters[2][0], 1);
        for (i = 0; i < 3; i++) {
            DrawNumberZerosLow(x + 16, y + i * 12, config_colours[config_cursors[1].column * 3 + config_cursors[1].row * 6 + i], 3, COLOUR_WHITE);
            box.x = (config_colours[config_cursors[1].column * 3 + config_cursors[1].row * 6 + i] >> 1) + 213;
            box.y = config_windows[1].y + 33 + i * 12;
            box.w = 8;
            box.h = 11;
            DrawRaisedBoxLow(&box);
            box.x = 213;
            box.y = config_windows[1].y + 33 + i * 12;
            box.w = 136;
            box.h = 11;
            DrawRectFrameLow(&box);
        }
        box.x = 0;
        /* The original has a test here whose outcome nothing reads; what it was is not known. This one keeps x on the screen. */
        if (x < 0) {
            x = 0;
        }
        box.y = 0;
        box.w = 256;
        box.h = 256;
        DrawModeAdd(0, 1, 31, &box);
        SetMenuRect(&area, config_windows[1].x + 165, config_windows[1].y + 29, 192, 43);
        DrawMenuWindowLow(&area);
        SetMenuRect(&area, config_windows[1].x + 248, config_windows[1].y + 7, 26, 18);
        first = config_cursors[1].row * 6 + config_cursors[1].column * 3;
        DrawColourRect(&area, config_colours[first], config_colours[first + 1], config_colours[first + 2]);
        SetMenuRect(&area, config_windows[1].x + 245, config_windows[1].y + 4, 32, 24);
        DrawMenuWindowLow(&area);
        break;
    case STEP_BUTTONS:
        if (frame & 2) {
            DrawWindowHand(12, config_windows[1].y + 10 + config_cursors[0].row * 21);
        }
        if (config_button_row == 0) {
            DrawMenuTextLow(16, 11, config_texts[TEXT_TO_CUSTOMIZE], COLOUR_WHITE);
        } else {
            DrawMenuTextLow(16, 11, config_texts[TEXT_TO_END], COLOUR_WHITE);
        }
        x = config_windows[1].x + 140;
        y = config_windows[1].y + 3;
        if (config_button_row != 0) {
            DrawWindowHand(x - 20, y + 10 + (config_button_row - 1) * 18);
        }
        for (i = 0; i < BUTTON_USES; i++) {
            DrawMenuSignLow(x + 34, y + 10 + i * 18, 218, COLOUR_BLUE);
        }
        SetMenuRect(&area, x, y, 120, 187);
        y += 6;
        x += 10;
        for (i = 0; i < BUTTON_USES; i++) {
            ButtonDrawPicture(x, y + i * 18, config_button_order[i]);
            ButtonDrawPicture(x + 44, y + i * 18, SAVED_BUTTON_USES[config_button_order[i]]);
#ifndef JAPAN
            box.x = 0;
            box.y = 0;
            box.w = 256;
            box.h = 256;
            DrawModeAdd(0, 1, 31, &box);
#endif
            DrawLabelLow(x + 62, y + 4 + i * 18 - BUTTON_LABEL_UP, config_texts[SAVED_BUTTON_USES[config_button_order[i]] + TEXT_BUTTON_USES], COLOUR_GREEN);
        }
#ifdef JAPAN
        box.x = 0;
        box.y = 0;
        box.w = 256;
        box.h = 256;
        DrawModeAdd(0, 1, 31, &box);
#endif
        DrawMenuWindowLow(&area);
        break;
    }
    DrawConfigOptionsLow();
    box.x = 0;
    box.y = 0;
    box.w = 255;
    box.h = 255;
    DrawModeAdd(0, 1, 31, &box);
    SaveWindowColours();
    UseWindowColours(config_colours);
    SetMenuRect(&area, config_windows[1].x + 165, config_windows[1].y + 4, 64, 24);
    DrawMenuWindowLow(&area);
    RestoreWindowColours();
    for (i = 0; i < 2; i++) {
        DrawMenuWindowLow(&config_windows[i]);
    }
    if (!GetMenuTransition()) {
        MenuCursorMove(&config_cursors[config_step]);
        switch (config_step) {
        case STEP_SETTINGS:
            if (menu_pad_repeated & BUTTON_CROSS) {
                PlayConfigMenuSound(SOUND_BACK);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
                break;
            }
            switch (config_cursors[0].row) {
            case SETTING_WINDOW:
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    config_step = STEP_CORNER;
                    PlayConfigMenuSound(SOUND_CURSOR);
                }
                break;
            case SETTING_SOUND:
                value = SAVED_SETTINGS & 3;
                if (menu_pad_repeated & BUTTON_RIGHT && value != 1) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value++;
                    SAVED_SETTINGS &= 0xFFFC;
                    SAVED_SETTINGS |= value;
                    SoundSetSpeakers(value);
                }
                if (menu_pad_repeated & BUTTON_LEFT && value != 0) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value--;
                    SAVED_SETTINGS &= 0xFFFC;
                    SAVED_SETTINGS |= value;
                    SoundSetSpeakers(value);
                }
                break;
            case SETTING_CONTROLLER:
                value = SAVED_SETTINGS >> 2 & 3;
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    if (value == 1) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                        config_step = STEP_BUTTONS;
                        config_button_row = 0;
                    }
                    break;
                }
                if (menu_pad_repeated & BUTTON_RIGHT && value != 1) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value++;
                    SAVED_SETTINGS &= 0xFFF3;
                    SAVED_SETTINGS |= value << 2;
                }
                if (menu_pad_repeated & BUTTON_LEFT && value != 0) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value--;
                    SAVED_SETTINGS &= 0xFFF3;
                    SAVED_SETTINGS |= value << 2;
                }
                break;
            case SETTING_CURSOR:
                value = SAVED_SETTINGS >> 4 & 3;
                if (menu_pad_repeated & BUTTON_RIGHT && value != 1) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value++;
                    SAVED_SETTINGS &= 0xFFCF;
                    SAVED_SETTINGS |= value << 4;
                }
                if (menu_pad_repeated & BUTTON_LEFT && value != 0) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value--;
                    SAVED_SETTINGS &= 0xFFCF;
                    SAVED_SETTINGS |= value << 4;
                }
                break;
            case SETTING_ATB:
                value = SAVED_SETTINGS >> 6 & 3;
                if (menu_pad_repeated & BUTTON_RIGHT && value != 2) {
                    value++;
                    PlayConfigMenuSound(SOUND_CURSOR);
                    SAVED_SETTINGS &= 0xFF3F;
                    SAVED_SETTINGS |= value << 6;
                }
                if (menu_pad_repeated & BUTTON_LEFT && value != 0) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value--;
                    SAVED_SETTINGS &= 0xFF3F;
                    SAVED_SETTINGS |= value << 6;
                }
                break;
            case SETTING_BATTLE_SPEED:
                if (heldButtons & BUTTON_RIGHT && SAVED_BATTLE_SPEED != LARGEST) {
                    if (frame & 4) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                    }
                    SAVED_BATTLE_SPEED++;
                }
                if (heldButtons & BUTTON_LEFT && SAVED_BATTLE_SPEED != 0) {
                    if (frame & 4) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                    }
                    SAVED_BATTLE_SPEED--;
                }
                break;
            case SETTING_BATTLE_MESSAGE:
                if (heldButtons & BUTTON_RIGHT && SAVED_BATTLE_MESSAGE != LARGEST) {
                    if (frame & 4) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                    }
                    SAVED_BATTLE_MESSAGE++;
                }
                if (heldButtons & BUTTON_LEFT && SAVED_BATTLE_MESSAGE != 0) {
                    if (frame & 4) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                    }
                    SAVED_BATTLE_MESSAGE--;
                }
                break;
            case SETTING_FIELD_MESSAGE:
                if (heldButtons & BUTTON_RIGHT && SAVED_FIELD_MESSAGE != LARGEST) {
                    if (frame & 4) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                    }
                    SAVED_FIELD_MESSAGE++;
                }
                if (heldButtons & BUTTON_LEFT && SAVED_FIELD_MESSAGE != 0) {
                    if (frame & 4) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                    }
                    SAVED_FIELD_MESSAGE--;
                }
                break;
            case SETTING_CAMERA:
                value = SAVED_SETTINGS >> 8 & 3;
                if (menu_pad_repeated & BUTTON_RIGHT && value != 1) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value++;
                    SAVED_SETTINGS &= 0xFCFF;
                    SAVED_SETTINGS |= value << 8;
                }
                if (menu_pad_repeated & BUTTON_LEFT && value != 0) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value--;
                    SAVED_SETTINGS &= 0xFCFF;
                    SAVED_SETTINGS |= value << 8;
                }
                break;
            case SETTING_MAGIC_ORDER:
                value = SAVED_SETTINGS >> 10 & 7;
                if (menu_pad_repeated & BUTTON_RIGHT && value != 5) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value++;
                    SAVED_SETTINGS &= 0xE3FF;
                    SAVED_SETTINGS |= value << 10;
                }
                if (menu_pad_repeated & BUTTON_LEFT && value != 0) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    value--;
                    SAVED_SETTINGS &= 0xE3FF;
                    SAVED_SETTINGS |= value << 10;
                }
                break;
            }
            break;
        case STEP_CORNER:
            if (menu_pad_pressed & BUTTON_CROSS) {
                for (i = 0; i < COLOUR_BYTES; i++) {
                    window_colours[i] = config_colours[i];
                }
                PlayConfigMenuSound(SOUND_BACK);
                config_step = STEP_SETTINGS;
            } else if (menu_pad_pressed & BUTTON_CIRCLE) {
                config_step = STEP_COLOUR;
                PlayConfigMenuSound(SOUND_CURSOR);
            }
            break;
        case STEP_COLOUR:
            place = config_cursors[1].column * 3 + config_cursors[1].row * 6 + config_cursors[2].row;
            if (menu_pad_pressed & BUTTON_CROSS) {
                PlayConfigMenuSound(SOUND_BACK);
                config_step = STEP_CORNER;
            } else if (heldButtons & BUTTON_RIGHT) {
                if (config_colours[place] != LARGEST) {
                    if (frame & 4) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                    }
                    config_colours[place]++;
                }
            } else if (heldButtons & BUTTON_LEFT) {
                if (config_colours[place] != 0) {
                    if (frame & 4) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                    }
                    config_colours[place]--;
                }
            }
            break;
        case STEP_BUTTONS:
            if (config_pad_pressed & BUTTON_CROSS && config_button_row == 0) {
                PlayConfigMenuSound(SOUND_BACK);
                config_step = STEP_SETTINGS;
            } else if (config_button_row == 0) {
                if (config_pad_pressed & BUTTON_START) {
                    config_button_row = 1;
                }
            } else if (config_pad_pressed != 0) {
                if (ButtonFindPressed(config_pad_pressed) != NOTHING) {
                    SAVED_BUTTON_USES[config_button_order[config_button_row - 1]] = ButtonFindPressed(config_pad_pressed);
                } else if (menu_pad_repeated & BUTTON_UP && config_button_row != 1) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    config_button_row--;
                } else if (menu_pad_repeated & BUTTON_DOWN && config_button_row != BUTTON_USES) {
                    PlayConfigMenuSound(SOUND_CURSOR);
                    config_button_row++;
                } else if (menu_pad_repeated & (BUTTON_LEFT | BUTTON_RIGHT)) {
                    found = 0;
                    for (value = 0; value < NEEDED_USES; value++) {
                        for (i = 0; i < BUTTONS; i++) {
                            if (config_needed_uses[value] == SAVED_BUTTON_USES[i]) {
                                found |= 1 << value;
                            }
                        }
                    }
                    if (found == 7) {
                        PlayConfigMenuSound(SOUND_CURSOR);
                        config_button_row = 0;
                        config_step = STEP_SETTINGS;
                    } else {
                        PlayConfigMenuSound(SOUND_WRONG);
                    }
                }
            }
            break;
        case 4:
            break;
        }
    }
    config_pad_before = config_pad_held;
}

/*
 * @routine cnfgmenu 801D1AA0 ConfigMenuClose
 * WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void ConfigMenuClose(void)
{
}

#include "game.h"

/* WHAT IT DOES: Sets the start values of the configuration screen of the main menu.
 * HOW: Sets up the cursor of the two volumes, starts on the first row of the list, copies the
 *      four window colours so that they can be changed, chooses the window places for the
 *      screen size and reads the volumes. When the MIDI device has no volume, the music counts
 *      as 100.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B8120 ff7 OpenConfigMenu */
void OpenConfigMenu(void)
{
    int corner;

    InitMenuCursor((MenuCursor *)configVolumeCursor, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
    configMenuState = 0;
    configMenuRow = 0;
    for (corner = 0; corner < 4; corner++) {
        *(int *)((char *)editedWindowColours + corner * 4) = windowColours[corner];
    }
    if (isLowResolution != 1) {
        configRects = (ConfigMenuRects *)configWindowRects;
    } else {
        configRects = (ConfigMenuRects *)configWindowRectsLow;
    }
    musicVolumeSupported = IsMidiVolumeSupported();
    if (musicVolumeSupported) {
        configMusicVolume = GetWaveMusicMasterVolume();
    } else {
        configMusicVolume = 100;
    }
    configEffectsVolume = GetEffectsMasterVolume();
}

/* WHAT IT DOES: Draws the configuration screen of the main menu and handles its input, for one
 *      frame.
 * HOW: configMenuState is the step: 0 the list of ten options, 1 and 2 the window colours, 3
 *      the keys and buttons, 10 the two volumes. The drawing stands there twice, for the 640 by
 *      480 and the 320 by 240 screen. In the list, up and down choose the row, left and right
 *      change the options that are packed in optionFlags: buttons, cursor, battle mode, camera
 *      and order of magic. The three speeds run from 0 to 255 while a direction is held. Button
 *      32 opens the colours, the volumes, or the button screen when the buttons are the
 *      player's own; button 64 saves the settings and goes back to the main menu. The volumes
 *      take effect at once, and the music row works only when its volume can be set. No input
 *      is read while the change between two screens runs.
 * Entry: frame counter; its bit 1 makes the hand that waits blink, its bit 2 beats the sound of
 *        the speed rows.
 * Exit: nothing; the options, volumes and speeds are changed. */
/* @implements 0x006B81E5 ff7 RunConfigMenu */
void RunConfigMenu(int frame)
{
    int buttonsDone;
    u16 theChoice;
    int rowY;
    int labelX;
    int myWindowIndex;
    int panelRect[2];
    s16 barPlace[2];
    s16 size[2];

    if (isLowResolution != 1) {
        DrawMenuTitle(menuTitleNumber);
        switch ((u32)configMenuState) {
        case 0:
            DrawMenuText(16, 13, (char *)GetKernelText(8, configMenuRow + 55, 8), 7, 0x3dcccccd);
            DrawMenuHand(6, configMenuRow * 40 + configRects->window1Y + 32, 0x3dcccccd);
            break;
        case 1:
        case 2:
            if (frame & 2) {
                DrawMenuHand(6, configMenuRow * 40 + configRects->window1Y + 32, 0x3dcccccd);
            }
            RunWindowColourPicker(frame);
            break;
        case 3:
            buttonsDone = 0;
            RunButtonScreen(&buttonsDone);
            break;
        case 10:
            if (frame & 2) {
                DrawMenuHand(6, configMenuRow * 40 + configRects->window1Y + 32, 0x3dcccccd);
            }
            labelX = configRects->window1X + 277;
            rowY = configRects->window1Y + 75;
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 264, configRects->window1Y + 62, 314, 92);
            DrawMenuWindow((MenuRects *)panelRect, 0.01f);
            if (musicVolumeSupported) {
                barPlace[0] = 354;
                barPlace[1] = rowY;
                size[0] = 214;
                size[1] = 22;
                DrawRectFrame((PsxShortVector *)barPlace, 0.001f);
                barPlace[0] = configMusicVolume * 2 + 354;
                barPlace[1] = rowY;
                size[0] = 13;
                size[1] = 22;
                DrawRaisedBox((PsxShortVector *)barPlace, 0x38d1b717);
                DrawNumberZeros(labelX + 36, rowY + 4, configMusicVolume, 3, 7, 0);
            } else {
                DrawMenuText(354, rowY, configNotSupportedText, 0, 0);
            }
            barPlace[0] = 354;
            barPlace[1] = rowY + 38;
            size[0] = 214;
            size[1] = 22;
            DrawRectFrame((PsxShortVector *)barPlace, 0.001f);
            barPlace[0] = configEffectsVolume * 2 + 354;
            barPlace[1] = rowY + 38;
            size[0] = 13;
            size[1] = 22;
            DrawRaisedBox((PsxShortVector *)barPlace, 0x38d1b717);
            DrawNumberZeros(labelX + 36, rowY + 42, configEffectsVolume, 3, 7, 0);
            DrawMenuSprite(configRects->window1X + 272, rowY - 10, 50, 64, 16, 16, 11, 0, 0, 0);
            DrawMenuSprite(configRects->window1X + 272, rowY + 26, 66, 64, 16, 16, 11, 0, 0, 0);
            DrawMenuHand(configRects->window1X + 224, rowY + configVolumeRow * 38, 0);
        }
        if (configMenuState != 3) {
            DrawConfigOptions();
            SaveWindowColours();
            UseWindowColours((int *)&editedWindowColours[0].blue);
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 264, configRects->window1Y + 9, 102, 51);
            DrawMenuWindow((MenuRects *)panelRect, 0.1f);
            RestoreWindowColours();
            for (myWindowIndex = 0; myWindowIndex < 2; myWindowIndex++) {
                DrawMenuWindow((MenuRects *)(myWindowIndex * 8 + (int)configRects), 0.2f);
            }
        } else if (buttonsDone) {
            configMenuState = 0;
        }
    } else {
        DrawMenuTitleLow(menuTitleNumber);
        switch ((u32)configMenuState) {
        case 0:
            DrawMenuTextLow(8, 7, (char *)GetKernelText(8, configMenuRow + 55, 8), 7, 0x3dcccccd);
            DrawMenuHandLow(3, configMenuRow * 20 + configRects->window1Y + 16, 0x3dcccccd);
            break;
        case 1:
        case 2:
            if (frame & 2) {
                DrawMenuHandLow(3, configMenuRow * 20 + configRects->window1Y + 16, 0x3dcccccd);
            }
            RunWindowColourPicker(frame);
            break;
        case 3:
            buttonsDone = 0;
            RunButtonScreen(&buttonsDone);
            break;
        case 10:
            if (frame & 2) {
                DrawMenuHandLow(3, configMenuRow * 20 + configRects->window1Y + 16, 0x3dcccccd);
            }
            labelX = configRects->window1X + 139;
            rowY = configRects->window1Y + 38;
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 132, configRects->window1Y + 31, 157, 46);
            DrawMenuWindowLow((MenuRects *)panelRect, 0.01f);
            if (musicVolumeSupported) {
                barPlace[0] = 177;
                barPlace[1] = rowY;
                size[0] = 107;
                size[1] = 11;
                DrawRectFrameLow((PsxShortVector *)barPlace, 0.001f);
                barPlace[0] = configMusicVolume + 177;
                barPlace[1] = rowY;
                size[0] = 7;
                size[1] = 11;
                DrawRaisedBoxLow((PsxShortVector *)barPlace, 0x38d1b717);
                DrawNumberZerosLow(labelX + 18, rowY + 2, configMusicVolume, 3, 7, 0);
            } else {
                DrawMenuTextLow(177, rowY, configNotSupportedText, 0, 0);
            }
            barPlace[0] = 177;
            barPlace[1] = rowY + 19;
            size[0] = 107;
            size[1] = 11;
            DrawRectFrameLow((PsxShortVector *)barPlace, 0.001f);
            barPlace[0] = configEffectsVolume + 177;
            barPlace[1] = rowY + 19;
            size[0] = 7;
            size[1] = 11;
            DrawRaisedBoxLow((PsxShortVector *)barPlace, 0x38d1b717);
            DrawNumberZerosLow(labelX + 18, rowY + 21, configEffectsVolume, 3, 7, 0);
            DrawMenuSpriteLow(configRects->window1X + 136, rowY - 5, 50, 64, 16, 16, 11, 0, 0, 0);
            DrawMenuSpriteLow(configRects->window1X + 136, rowY + 13, 66, 64, 16, 16, 11, 0, 0, 0);
            DrawMenuHandLow(configRects->window1X + 112, rowY + configVolumeRow * 19, 0);
        }
        if (configMenuState != 3) {
            DrawConfigOptionsLow();
            SaveWindowColours();
            UseWindowColours((int *)&editedWindowColours[0].blue);
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 132, configRects->window1Y + 5, 51, 26);
            DrawMenuWindowLow((MenuRects *)panelRect, 0.1f);
            RestoreWindowColours();
            for (myWindowIndex = 0; myWindowIndex < 2; myWindowIndex++) {
                DrawMenuWindowLow((MenuRects *)(myWindowIndex * 8 + (int)configRects), 0.2f);
            }
        } else if (buttonsDone) {
            configMenuState = 0;
        }
    }
    if (!GetMenuTransition()) {
        switch (configMenuState) {
        case 0:
            if (IsMenuInputRepeated(0x1000, 1)) {
                PlaySoundEffect(1);
                configMenuRow--;
                if (configMenuRow < 0) {
                    configMenuRow = 9;
                }
            } else {
                if (IsMenuInputRepeated(0x4000, 2)) {
                    PlaySoundEffect(1);
                    configMenuRow++;
                    configMenuRow %= 10;
                } else {
                    switch ((u32)configMenuRow) {
                    case 2:
                        theChoice = optionFlags >> 2 & 3;
                        if (IsMenuInputRepeated(0x8000, 8) && theChoice) {
                            PlaySoundEffect(1);
                            theChoice--;
                            optionFlags &= 0xfff3;
                            optionFlags |= theChoice * 4;
                            SetDefaultKeyBindings();
                        }
                        if (IsMenuInputRepeated(0x2000, 4) && theChoice != 1) {
                            PlaySoundEffect(1);
                            theChoice++;
                            optionFlags &= 0xfff3;
                            optionFlags |= theChoice * 4;
                            UseCustomButtons();
                        }
                        break;
                    case 3:
                        theChoice = optionFlags >> 4 & 3;
                        if (IsMenuInputRepeated(0x8000, 8) && theChoice) {
                            PlaySoundEffect(1);
                            theChoice--;
                            optionFlags &= 0xffcf;
                            optionFlags |= theChoice * 16;
                        }
                        if (IsMenuInputRepeated(0x2000, 4) && theChoice != 1) {
                            PlaySoundEffect(1);
                            theChoice++;
                            optionFlags &= 0xffcf;
                            optionFlags |= theChoice * 16;
                        }
                        break;
                    case 4:
                        theChoice = optionFlags >> 6 & 3;
                        if (IsMenuInputRepeated(0x8000, 8) && theChoice) {
                            theChoice--;
                            PlaySoundEffect(1);
                            optionFlags &= 0xff3f;
                            optionFlags |= theChoice * 64;
                        }
                        if (IsMenuInputRepeated(0x2000, 4) && theChoice != 2) {
                            theChoice++;
                            PlaySoundEffect(1);
                            optionFlags &= 0xff3f;
                            optionFlags |= theChoice * 64;
                        }
                        break;
                    case 5:
                        if (IsMenuInputHeld(0x8000, 8) && battleSpeed) {
                            if (frame & 4) {
                                PlaySoundEffect(1);
                            }
                            battleSpeed--;
                        }
                        if (IsMenuInputHeld(0x2000, 4) && battleSpeed != 255) {
                            if (frame & 4) {
                                PlaySoundEffect(1);
                            }
                            battleSpeed++;
                        }
                        break;
                    case 6:
                        if (IsMenuInputHeld(0x8000, 8) && battleMessageSpeed) {
                            if (frame & 4) {
                                PlaySoundEffect(1);
                            }
                            battleMessageSpeed--;
                        }
                        if (IsMenuInputHeld(0x2000, 4) && battleMessageSpeed != 255) {
                            if (frame & 4) {
                                PlaySoundEffect(1);
                            }
                            battleMessageSpeed++;
                        }
                        break;
                    case 7:
                        if (IsMenuInputHeld(0x8000, 8) && fieldMessageSpeed) {
                            if (frame & 4) {
                                PlaySoundEffect(1);
                            }
                            fieldMessageSpeed--;
                        }
                        if (IsMenuInputHeld(0x2000, 4) && fieldMessageSpeed != 255) {
                            if (frame & 4) {
                                PlaySoundEffect(1);
                            }
                            fieldMessageSpeed++;
                        }
                        break;
                    case 8:
                        theChoice = optionFlags >> 8 & 3;
                        if (IsMenuInputRepeated(0x8000, 8) && theChoice) {
                            PlaySoundEffect(1);
                            theChoice--;
                            optionFlags &= 0xfcff;
                            optionFlags |= theChoice * 256;
                        }
                        if (IsMenuInputRepeated(0x2000, 4) && theChoice != 1) {
                            PlaySoundEffect(1);
                            theChoice++;
                            optionFlags &= 0xfcff;
                            optionFlags |= theChoice * 256;
                        }
                        break;
                    case 9:
                        theChoice = optionFlags >> 10 & 7;
                        if (IsMenuInputRepeated(0x8000, 8) && theChoice) {
                            PlaySoundEffect(1);
                            theChoice--;
                            optionFlags &= 0xe3ff;
                            optionFlags |= theChoice * 0x400;
                        }
                        if (IsMenuInputRepeated(0x2000, 4) && theChoice != 5) {
                            PlaySoundEffect(1);
                            theChoice++;
                            optionFlags &= 0xe3ff;
                            optionFlags |= theChoice * 0x400;
                        }
                    }
                }
            }
            if (AreButtonsPressed(32)) {
                switch (configMenuRow) {
                case 0:
                    PlaySoundEffect(1);
                    configMenuState = 1;
                    break;
                case 1:
                    PlaySoundEffect(1);
                    configMenuState = 10;
                    break;
                case 2:
                    theChoice = optionFlags >> 2 & 3;
                    if (theChoice == 1) {
                        PlaySoundEffect(1);
                        configMenuState = 3;
                        OpenButtonScreen();
                    }
                }
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    SaveConfigSettings();
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                }
            }
            break;
        case 10:
            if (AreButtonsPressed(64)) {
                PlaySoundEffect(4);
                configMenuState = 0;
            }
            MoveMenuCursor((MenuCursor *)configVolumeCursor);
            switch (configVolumeRow) {
            case 0:
                if (IsMenuButtonRepeated(0x8000)) {
                    if (configMusicVolume && musicVolumeSupported) {
                        PlaySoundEffect(1);
                        configMusicVolume--;
                        SetWaveMusicMasterVolume(configMusicVolume);
                        SetMidiMasterVolume(configMusicVolume);
                    }
                } else {
                    if (IsMenuButtonRepeated(0x2000) && (configMusicVolume != 100 && musicVolumeSupported)) {
                        PlaySoundEffect(1);
                        configMusicVolume++;
                        SetWaveMusicMasterVolume(configMusicVolume);
                        SetMidiMasterVolume(configMusicVolume);
                    }
                }
                break;
            case 1:
                if (IsMenuButtonRepeated(0x8000)) {
                    if (configEffectsVolume) {
                        PlaySoundEffect(1);
                        configEffectsVolume--;
                        SetEffectsMasterVolume(configEffectsVolume);
                    }
                } else {
                    if (IsMenuButtonRepeated(0x2000) && configEffectsVolume != 100) {
                        PlaySoundEffect(1);
                        configEffectsVolume++;
                        SetEffectsMasterVolume(configEffectsVolume);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the names of the ten options and what each is set to, on the 640 by 480
 *      screen.
 * HOW: The texts lie in a table of 48 bytes each, which starts with the words for the window
 *      colour; an option's words are found by their number. The choice that is set is drawn
 *      white, the others grey. The order of magic shows its number and its three words from
 *      configMagicOrderWords. The speeds of battle, battle messages and field messages are
 *      sliders between the words for fast and slow.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B9357 ff7 DrawConfigOptions */
void DrawConfigOptions(void)
{
    int baseY;
    int i;
    s16 barPlace[2];
    s16 size[2];

    baseY = configRects->window1Y + 66;
    DrawMenuText(62, configRects->window1Y + 28, "7INDOW", 5, 0x3dcccccd);
    for (i = 1; i < 9; i++) {
        DrawMenuText(62, baseY + (i - 1) * 40, (char *)(i * 48 + (int)("7INDOW")), 5, 0x3dcccccd);
    }
    DrawMenuText(62, baseY + (i - 1) * 40, "-AGIC", 5, 0x3dcccccd);
    for (i = 0; i < 2; i++) {
        DrawMenuText(264, baseY, configSoundText, 7, 0x3dcccccd);
        DrawMenuText(i * 13 * 8 + 264, baseY + 40, (char *)((i + 18) * 48 + (int)("7INDOW")), (optionFlags >> 2 & 3) - i ? 0 : 7, 0x3dcccccd);
        DrawMenuText(i * 13 * 8 + 264, baseY + 80, (char *)((i + 20) * 48 + (int)("7INDOW")), (optionFlags >> 4 & 3) - i ? 0 : 7, 0x3dcccccd);
        DrawMenuText(i * 13 * 8 + 264, baseY + 280, (char *)((i + 25) * 48 + (int)("7INDOW")), (optionFlags >> 8 & 3) - i ? 0 : 7, 0x3dcccccd);
    }
    for (i = 0; i < 2; i++) {
        DrawMenuText(i * 11 * 8 + 264, baseY + 120, (char *)((i + 22) * 48 + (int)("7INDOW")), (optionFlags >> 6 & 3) - i ? 0 : 7, 0x3dcccccd);
    }
    DrawMenuText(530, baseY + 120, configWaitText, (optionFlags >> 6 & 3) - 2 ? 0 : 7, 0x3dcccccd);
    for (i = 0; i < 3; i++) {
        DrawMenuText(i * 88 + 341, baseY + 320, (char *)((*(s8 *)((char *)configMagicOrderWords + (optionFlags >> 10 & 7) * 3 + i) + 34) * 48 + (int)("7INDOW")), 7, 0x3dcccccd);
    }
    DrawMenuText(264, baseY + 320, configOrderNumberText, 7, 0x3dcccccd);
    DrawNumberZeros(304, baseY + 324, (optionFlags >> 10 & 7) + 1, 1, 7, 0x3dcccccd);
    barPlace[0] = battleSpeed + 294;
    barPlace[1] = baseY + 160;
    size[0] = 13;
    size[1] = 22;
    DrawRaisedBox((PsxShortVector *)barPlace, 0x3dcccccd);
    barPlace[0] = battleMessageSpeed + 294;
    barPlace[1] = baseY + 200;
    size[0] = 13;
    size[1] = 22;
    DrawRaisedBox((PsxShortVector *)barPlace, 0x3dcccccd);
    barPlace[0] = fieldMessageSpeed + 294;
    barPlace[1] = baseY + 240;
    size[0] = 13;
    size[1] = 22;
    DrawRaisedBox((PsxShortVector *)barPlace, 0x3dcccccd);
    for (i = 0; i < 3; i++) {
        DrawMenuText(243, baseY + (i + 4) * 40 + 4, configFastText, 7, 0x3dcccccd);
        DrawMenuText(568, baseY + (i + 4) * 40 + 4, configSlowText, 7, 0x3dcccccd);
        barPlace[0] = 294;
        barPlace[1] = baseY + (i + 4) * 40;
        size[0] = 268;
        size[1] = 22;
        DrawRectFrame((PsxShortVector *)barPlace, 0.101f);
    }
}

/* WHAT IT DOES: Draws the names of the ten options and what each is set to, on the 320 by 240
 *      screen.
 * HOW: The texts lie in a table of 48 bytes each, which starts with the words for the window
 *      colour; an option's words are found by their number. The choice that is set is drawn
 *      white, the others grey. The order of magic shows its number and its three words from
 *      configMagicOrderWords. The speeds of battle, battle messages and field messages are
 *      sliders between the words for fast and slow.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B97E4 ff7 DrawConfigOptionsLow */
void DrawConfigOptionsLow(void)
{
    int baseY;
    int i;
    s16 barPlace[2];
    s16 size[2];

    baseY = configRects->window1Y + 33;
    DrawMenuTextLow(31, configRects->window1Y + 14, "7INDOW", 5, 0x3dcccccd);
    for (i = 1; i < 9; i++) {
        DrawMenuTextLow(31, baseY + (i - 1) * 20, (char *)(i * 48 + (int)("7INDOW")), 5, 0x3dcccccd);
    }
    DrawMenuTextLow(31, baseY + (i - 1) * 20, "-AGIC", 5, 0x3dcccccd);
    for (i = 0; i < 2; i++) {
        DrawMenuTextLow(132, baseY, configSoundText, 7, 0x3dcccccd);
        DrawMenuTextLow(i * 13 * 4 + 132, baseY + 20, (char *)((i + 18) * 48 + (int)("7INDOW")), (optionFlags >> 2 & 3) - i ? 0 : 7, 0x3dcccccd);
        DrawMenuTextLow(i * 13 * 4 + 132, baseY + 40, (char *)((i + 20) * 48 + (int)("7INDOW")), (optionFlags >> 4 & 3) - i ? 0 : 7, 0x3dcccccd);
        DrawMenuTextLow(i * 13 * 4 + 132, baseY + 140, (char *)((i + 25) * 48 + (int)("7INDOW")), (optionFlags >> 8 & 3) - i ? 0 : 7, 0x3dcccccd);
    }
    for (i = 0; i < 2; i++) {
        DrawMenuTextLow(i * 11 * 4 + 132, baseY + 60, (char *)((i + 22) * 48 + (int)("7INDOW")), (optionFlags >> 6 & 3) - i ? 0 : 7, 0x3dcccccd);
    }
    DrawMenuTextLow(265, baseY + 60, configWaitText, (optionFlags >> 6 & 3) - 2 ? 0 : 7, 0x3dcccccd);
    for (i = 0; i < 3; i++) {
        DrawMenuTextLow(i * 48 + 170, baseY + 160, (char *)((*(s8 *)((char *)configMagicOrderWords + (optionFlags >> 10 & 7) * 3 + i) + 34) * 48 + (int)("7INDOW")), 7, 0x3dcccccd);
    }
    DrawMenuTextLow(132, baseY + 160, configOrderNumberText, 7, 0x3dcccccd);
    DrawNumberZerosLow(152, baseY + 162, (optionFlags >> 10 & 7) + 1, 1, 7, 0x3dcccccd);
    barPlace[0] = (battleSpeed >> 1) + 147;
    barPlace[1] = baseY + 80;
    size[0] = 7;
    size[1] = 11;
    DrawRaisedBoxLow((PsxShortVector *)barPlace, 0x3dcccccd);
    barPlace[0] = (battleMessageSpeed >> 1) + 147;
    barPlace[1] = baseY + 100;
    size[0] = 7;
    size[1] = 11;
    DrawRaisedBoxLow((PsxShortVector *)barPlace, 0x3dcccccd);
    barPlace[0] = (fieldMessageSpeed >> 1) + 147;
    barPlace[1] = baseY + 120;
    size[0] = 7;
    size[1] = 11;
    DrawRaisedBoxLow((PsxShortVector *)barPlace, 0x3dcccccd);
    for (i = 0; i < 3; i++) {
        DrawMenuTextLow(122, baseY + (i + 4) * 20 + 1, configFastText, 7, 0x3dcccccd);
        DrawMenuTextLow(284, baseY + (i + 4) * 20 + 1, configSlowText, 7, 0x3dcccccd);
        barPlace[0] = 147;
        barPlace[1] = baseY + (i + 4) * 20;
        size[0] = 134;
        size[1] = 11;
        DrawRectFrameLow((PsxShortVector *)barPlace, 0.101f);
    }
}

/* WHAT IT DOES: Writes the settings that are not part of a saved game when the player leaves
 *      the configuration screen.
 * HOW: The two volumes go to the registry, the keys and buttons to their file.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B9C6E ff7 SaveConfigSettings */
void SaveConfigSettings(void)
{
    SaveVolumeSettings(configMusicVolume, configEffectsVolume);
    SaveButtonFile();
}

/* WHAT IT DOES: Draws the part of the configuration screen that changes the window colours and
 *      handles its input, for one frame.
 * HOW: On its first frame it sets its cursors to 0. In step 0 the player chooses one of the
 *      four corners, in step 1 one of the sliders red, green and blue, each 0 to 255; a small
 *      window shows the corner in the colour it has now. The colours are changed in a copy.
 *      Button 64 in step 0 puts the copy into the player's colours and the window colours and
 *      goes back to the list; there is no way to leave without keeping the changes. The answer
 *      to a step 2 is there, but nothing sets that step.
 * Entry: frame counter; its bit 1 makes the hand that waits blink, its bit 2 beats the sound of
 *        the sliders.
 * Exit: nothing; when it closes, chosenWindowRed, chosenWindowGreen, chosenWindowBlue and the
 *        window colours are set. */
/* @implements 0x006B9C8D ff7 RunWindowColourPicker */
void RunWindowColourPicker(int frame)
{
    int place;
    int labelY;
    int labelX;
    int theI;
    int panelRect[2];
    s16 barPlace[2];
    s16 size[2];

    if (!colourPickerStarted) {
        colourPickerState = 0;
        colourCornerColumn = 0;
        colourCornerRow = 0;
        colourPickerSpare = 0;
        colourSliderRow = 0;
        colourPickerStarted = 1;
    }
    if (isLowResolution != 1) {
        switch (colourPickerState) {
        case 0:
            DrawMenuHand(colourCornerColumn * 102 + configRects->window1X + 216, colourCornerRow * 42 + configRects->window1Y + 8, 0);
            break;
        case 1:
            if (frame & 2) {
                DrawMenuHand(colourCornerColumn * 102 + configRects->window1X + 216, colourCornerRow * 42 + configRects->window1Y + 8, 0x38d1b717);
            }
            labelX = configRects->window1X + 277;
            labelY = configRects->window1Y + 75;
            DrawMenuSign(labelX, labelY, configRedSigns, 2, 0x3a83126f);
            DrawMenuSign(labelX, labelY + 26, configGreenSigns, 4, 0x3a83126f);
            DrawMenuSign(labelX, labelY + 51, configBlueSigns, 1, 0x3a83126f);
            for (theI = 0; theI < 3; theI++) {
                switch (theI) {
                case 0:
                    DrawNumberZeros(labelX + 32, labelY + theI * 26, editedWindowColours[colourCornerRow + colourCornerColumn * 2].red, 3, 7, 0x3a83126f);
                    barPlace[0] = editedWindowColours[colourCornerRow + colourCornerColumn * 2].red + 354;
                    barPlace[1] = configRects->window1Y + theI * 26 + 71;
                    size[0] = 13;
                    size[1] = 22;
                    DrawRaisedBox((PsxShortVector *)barPlace, 0x38d1b717);
                    break;
                case 1:
                    DrawNumberZeros(labelX + 32, labelY + theI * 26, editedWindowColours[colourCornerRow + colourCornerColumn * 2].green, 3, 7, 0x3a83126f);
                    barPlace[0] = editedWindowColours[colourCornerRow + colourCornerColumn * 2].green + 354;
                    barPlace[1] = configRects->window1Y + theI * 26 + 71;
                    size[0] = 13;
                    size[1] = 22;
                    DrawRaisedBox((PsxShortVector *)barPlace, 0x38d1b717);
                    break;
                case 2:
                    DrawNumberZeros(labelX + 32, labelY + theI * 26, editedWindowColours[colourCornerRow + colourCornerColumn * 2].blue, 3, 7, 0x3a83126f);
                    barPlace[0] = editedWindowColours[colourCornerRow + colourCornerColumn * 2].blue + 354;
                    barPlace[1] = configRects->window1Y + theI * 26 + 71;
                    size[0] = 13;
                    size[1] = 22;
                    DrawRaisedBox((PsxShortVector *)barPlace, 0x38d1b717);
                }
                barPlace[0] = 354;
                barPlace[1] = configRects->window1Y + theI * 26 + 71;
                size[0] = 268;
                size[1] = 22;
                DrawRectFrame((PsxShortVector *)barPlace, 0.001f);
            }
            DrawMenuHand(226, colourSliderRow * 26 + configRects->window1Y + 72, 0);
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 264, configRects->window1Y + 62, 368, 92);
            DrawMenuWindow((MenuRects *)panelRect, 0.01f);
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 397, configRects->window1Y + 14, 45, 42);
            FillMenuRect((MenuRects *)panelRect, *(int *)((char *)editedWindowColours + (colourCornerRow + colourCornerColumn * 2) * 4), 0);
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 392, configRects->window1Y + 8, 51, 51);
            DrawMenuWindow((MenuRects *)panelRect, 0.0f);
        }
    } else {
        switch (colourPickerState) {
        case 0:
            DrawMenuHandLow(colourCornerColumn * 51 + configRects->window1X + 108, colourCornerRow * 21 + configRects->window1Y + 4, 0);
            break;
        case 1:
            if (frame & 2) {
                DrawMenuHandLow(colourCornerColumn * 51 + configRects->window1X + 108, colourCornerRow * 21 + configRects->window1Y + 4, 0x38d1b717);
            }
            labelX = configRects->window1X + 139;
            labelY = configRects->window1Y + 39;
            DrawMenuSignLow(labelX, labelY, configRedSigns, 2, 0x3a83126f);
            DrawMenuSignLow(labelX, labelY + 13, configGreenSigns, 4, 0x3a83126f);
            DrawMenuSignLow(labelX, labelY + 26, configBlueSigns, 1, 0x3a83126f);
            for (theI = 0; theI < 3; theI++) {
                switch (theI) {
                case 0:
                    DrawNumberZerosLow(labelX + 16, labelY + theI * 13, editedWindowColours[colourCornerRow + colourCornerColumn * 2].red, 3, 7, 0x3a83126f);
                    barPlace[0] = (editedWindowColours[colourCornerRow + colourCornerColumn * 2].red >> 1) + 177;
                    barPlace[1] = configRects->window1Y + theI * 13 + 36;
                    size[0] = 7;
                    size[1] = 11;
                    DrawRaisedBoxLow((PsxShortVector *)barPlace, 0x38d1b717);
                    break;
                case 1:
                    DrawNumberZerosLow(labelX + 16, labelY + theI * 13, editedWindowColours[colourCornerRow + colourCornerColumn * 2].green, 3, 7, 0x3a83126f);
                    barPlace[0] = (editedWindowColours[colourCornerRow + colourCornerColumn * 2].green >> 1) + 177;
                    barPlace[1] = configRects->window1Y + theI * 13 + 36;
                    size[0] = 7;
                    size[1] = 11;
                    DrawRaisedBoxLow((PsxShortVector *)barPlace, 0x38d1b717);
                    break;
                case 2:
                    DrawNumberZerosLow(labelX + 16, labelY + theI * 13, editedWindowColours[colourCornerRow + colourCornerColumn * 2].blue, 3, 7, 0x3a83126f);
                    barPlace[0] = (editedWindowColours[colourCornerRow + colourCornerColumn * 2].blue >> 1) + 177;
                    barPlace[1] = configRects->window1Y + theI * 13 + 36;
                    size[0] = 7;
                    size[1] = 11;
                    DrawRaisedBoxLow((PsxShortVector *)barPlace, 0x38d1b717);
                }
                barPlace[0] = 177;
                barPlace[1] = configRects->window1Y + theI * 13 + 36;
                size[0] = 134;
                size[1] = 11;
                DrawRectFrameLow((PsxShortVector *)barPlace, 0.001f);
            }
            DrawMenuHandLow(113, colourSliderRow * 13 + configRects->window1Y + 36, 0);
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 132, configRects->window1Y + 31, 184, 46);
            DrawMenuWindowLow((MenuRects *)panelRect, 0.01f);
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 199, configRects->window1Y + 7, 23, 21);
            FillMenuRect((MenuRects *)panelRect, *(int *)((char *)editedWindowColours + (colourCornerRow + colourCornerColumn * 2) * 4), 0);
            SetMenuRect((MenuRects *)panelRect, configRects->window1X + 196, configRects->window1Y + 4, 26, 26);
            DrawMenuWindowLow((MenuRects *)panelRect, 0.0f);
        }
    }
    if (IsMenuInputRepeated(0x1000, 1)) {
        PlaySoundEffect(1);
        switch (colourPickerState) {
        case 0:
            colourCornerRow ^= 1;
            break;
        case 1:
            colourSliderRow--;
            if (colourSliderRow < 0) {
                colourSliderRow = 2;
            }
        }
    } else {
        if (IsMenuInputRepeated(0x4000, 2)) {
            PlaySoundEffect(1);
            switch (colourPickerState) {
            case 0:
                colourCornerRow ^= 1;
                break;
            case 1:
                colourSliderRow++;
                colourSliderRow %= 3;
            }
        } else {
            switch (colourPickerState) {
            case 0:
                if (IsMenuInputRepeated(0x8000, 8)) {
                    PlaySoundEffect(1);
                    colourCornerColumn ^= 1;
                }
                if (IsMenuInputRepeated(0x2000, 4)) {
                    PlaySoundEffect(1);
                    colourCornerColumn ^= 1;
                }
                break;
            case 1:
                switch (colourSliderRow) {
                case 0:
                    if (IsMenuInputHeld(0x8000, 8) && editedWindowColours[colourCornerRow + colourCornerColumn * 2].red) {
                        if (frame & 4) {
                            PlaySoundEffect(1);
                        }
                        editedWindowColours[colourCornerRow + colourCornerColumn * 2].red--;
                    }
                    if (IsMenuInputHeld(0x2000, 4) && editedWindowColours[colourCornerRow + colourCornerColumn * 2].red != 255) {
                        if (frame & 4) {
                            PlaySoundEffect(1);
                        }
                        editedWindowColours[colourCornerRow + colourCornerColumn * 2].red++;
                    }
                    break;
                case 1:
                    if (IsMenuInputHeld(0x8000, 8) && editedWindowColours[colourCornerRow + colourCornerColumn * 2].green) {
                        if (frame & 4) {
                            PlaySoundEffect(1);
                        }
                        editedWindowColours[colourCornerRow + colourCornerColumn * 2].green--;
                    }
                    if (IsMenuInputHeld(0x2000, 4) && editedWindowColours[colourCornerRow + colourCornerColumn * 2].green != 255) {
                        if (frame & 4) {
                            PlaySoundEffect(1);
                        }
                        editedWindowColours[colourCornerRow + colourCornerColumn * 2].green++;
                    }
                    break;
                case 2:
                    if (IsMenuInputHeld(0x8000, 8) && editedWindowColours[colourCornerRow + colourCornerColumn * 2].blue) {
                        if (frame & 4) {
                            PlaySoundEffect(1);
                        }
                        editedWindowColours[colourCornerRow + colourCornerColumn * 2].blue--;
                    }
                    if (IsMenuInputHeld(0x2000, 4) && editedWindowColours[colourCornerRow + colourCornerColumn * 2].blue != 255) {
                        if (frame & 4) {
                            PlaySoundEffect(1);
                        }
                        editedWindowColours[colourCornerRow + colourCornerColumn * 2].blue++;
                    }
                }
            }
        }
    }
    if (AreButtonsPressed(32)) {
        switch (colourPickerState) {
        case 0:
            PlaySoundEffect(1);
            colourPickerState = 1;
            configMenuState = 2;
        }
    } else {
        if (AreButtonsPressed(64)) {
            PlaySoundEffect(4);
            switch (colourPickerState) {
            case 0:
                colourPickerState = -1;
                for (theI = 0; theI < 4; theI++) {
                    place = theI * 3;
                    chosenWindowRed[place] = editedWindowColours[theI].red;
                    chosenWindowGreen[place] = editedWindowColours[theI].green;
                    chosenWindowBlue[place] = editedWindowColours[theI].blue;
                }
                UseWindowColours((int *)&editedWindowColours[0].blue);
                colourPickerStarted = 0;
                configMenuState = 0;
                ReadInputDevices(0);
                break;
            case 1:
                colourPickerState = 0;
                configMenuState = 1;
                break;
            case 2:
                configMenuState = 1;
                colourPickerState = 1;
            }
        }
    }
}

/* WHAT IT DOES: Sets the volume of the music and of the sound effects.
 * HOW: The music volume goes to both kinds of music, wave files and MIDI.
 * Entry: volume of the music and of the effects, 0 to 100 each.
 * Exit: nothing. */
/* @implements 0x006BAB06 ff7 SetGameVolumes */
void SetGameVolumes(int musicVolume, int effectsVolume)
{
    SetWaveMusicMasterVolume(musicVolume);
    SetMidiMasterVolume(musicVolume);
    SetEffectsMasterVolume(effectsVolume);
}

/* The save screen. */
#include "save_menu.h"

/*
 * @routine savemenu 801D05C0 OpenSaveScreen
 * WHAT IT DOES: Makes the save screen ready.
 * HOW: It sets the first step and its cursor, puts parts of the video memory aside, loads the portraits
 *      and makes the memory cards ready.
 * Entry: 1 if the screen runs by itself, 0 if it is part of the menu. Exit: nothing.
 */
void OpenSaveScreen(u8 separate)
{
    save_card_wait = 240;
    save_separate = separate;
    save_step = STEP_SLOT;
    MenuCursorInit(&save_cursors[STEP_SLOT], 0, 0, 1, SAVE_SLOTS, 0, 0, 1, SAVE_SLOTS, 0, 0, 0, 1, 0);
    MenuPictureAreaStore(save_portrait_backup);
    AllPalettesStore(save_text_backup);
    PortraitsLoadAll();
    PrepareMemoryCards();
}

/*
 * @routine savemenu 801D0670 CloseSaveScreen
 * WHAT IT DOES: Puts the video memory back as it was before the save screen.
 * HOW: Two parts of it were put aside.
 * Entry: nothing. Exit: nothing.
 */
void CloseSaveScreen(void)
{
    MenuPictureAreaLoad(save_portrait_backup);
    AllPalettesLoad(save_text_backup);
    CloseMemoryCards();
}

/*
 * @routine savemenu 801D06B0 StepSaveScreen
 * WHAT IT DOES: Draws the save screen and does what the buttons ask, for one picture.
 * HOW: save_step is the step. The first half draws what belongs to it: the choice of the slot, the list
 *      of files, the bar while the files are read, the questions. The second half looks at the buttons,
 *      unless a message is open or the screen comes or goes. In the Japanese release a file of the first
 *      release counts as empty here, the window of the last question is as wide as its text, and the slots
 *      are not shown behind the question about formatting.
 * Entry: the frame's number. Exit: nothing.
 */
s32 StepSaveScreen(s32 frame)
{
    RECT area;
    RECT clip;
    s32 i;
    s32 rows;
    s32 red;
    s32 green;
    s32 blue;
    s32 width;
    s32 result;                         /* where the list stood, or what a routine gave */
    s32 answer;
    s32 file;

    if (save_separate == 0) {
        DrawMenuTitleLow(menu_picture);
    } else if (save_screen_state == SCREEN_OPENS) {
        if (FadeTileStep(-15) == 0) {
            save_screen_state = SCREEN_OPEN;
        }
    } else if (save_screen_state == SCREEN_CLOSES) {
        if (FadeTileStep(15) == FADE_DARK) {
            save_screen_state = SCREEN_CLOSED;
        }
    }
    if ((GetMenuTransition() == 0 || (save_separate != 0 && save_screen_state == SCREEN_OPEN)) && IsMenuMessageOpen() == 0) {
        if (save_step == STEP_SLOT || save_step == STEP_FILE) {
            CheckMemoryCards(frame);
        }
        if (save_card_wait != 0) {
            save_card_wait--;
        }
    }

    MarkMenuPart(128);
    switch (save_step) {
    case STEP_SLOT:
        DrawWindowHand(save_slot_window.x - 18, save_slot_window.y + 6 + save_cursors[STEP_SLOT].row * 12);
        DrawMenuTextLow(10, 11, save_texts[TEXT_SELECT_SLOT], COLOUR_WHITE);
        DrawChoiceText(save_slot_window.x + SLOT_TEXT_X, save_slot_window.y + SLOT_TEXT_Y, save_texts[TEXT_SLOT_1],
                      card_states[0].present ? COLOUR_WHITE : COLOUR_GREY);
        DrawChoiceText(save_slot_window.x + SLOT_TEXT_X, save_slot_window.y + SLOT_TEXT_Y + 12, save_texts[TEXT_SLOT_2],
                      card_states[1].present ? COLOUR_WHITE : COLOUR_GREY);
        SET_RECT(clip, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 127, &clip);
        DrawMenuWindowLow(&save_slot_window);
        break;
    case STEP_QUESTION:
#ifdef JAPAN
        width = GetTextWidthLow(save_texts[TEXT_ARE_YOU_SURE]) + 16;
        SET_RECT(save_question_window, 182 - width / 2, 86, width, 47);
#endif
        DrawWindowHand(save_question_window.x + 22, save_question_window.y + 21 + save_cursors[STEP_QUESTION].row * 12);
        SET_RECT(clip, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 127, &clip);
        DrawMenuTextLow(save_question_window.x + 10, save_question_window.y + 6, save_texts[TEXT_ARE_YOU_SURE], COLOUR_WHITE);
        DrawMenuTextLow(save_question_window.x + 48, save_question_window.y + 19, save_texts[TEXT_YES], COLOUR_WHITE);
        DrawMenuTextLow(save_question_window.x + 48, save_question_window.y + 31, save_texts[TEXT_NO], COLOUR_WHITE);
        DrawMenuWindowLow(&save_question_window);
        /* the list stays behind the question */
    case STEP_FILE:
        if (!card_states[save_cursors[STEP_SLOT].row].present) {
            save_step = STEP_SLOT;
            break;
        }
        PacketPlaceKeep();
        if (save_separate == 0) {
            PacketPlaceSet(save_list_packets[menu_picture]);
        } else {
            PacketPlaceSet(save_list_packets[save_picture]);
        }
        if (save_step != STEP_QUESTION || (frame & 2)) {
            DrawWindowHand(8, save_cursors[STEP_FILE].row * 64 + 56);
        }
        rows = save_cursors[STEP_FILE].scrollState == 0 ? 3 : 4;
        for (i = 0; i < rows; i++) {
            if (HAS_OWN_FILE(i + save_cursors[STEP_FILE].firstRow)) {
                SaveWindowColours();
                DrawSavePreviewLow(0, i * 64 + 29 + save_cursors[STEP_FILE].rowStep * 8,
                              i + save_cursors[STEP_FILE].firstRow);
                RestoreWindowColours();
            } else {
                DrawMenuTextLow(50, i * 64 + 55 + save_cursors[STEP_FILE].rowStep * 8, save_texts[TEXT_EMPTY],
                              COLOUR_GREEN);
                CopyMenuRect(&area, &save_frames[FRAME_FILE]);
                MoveMenuRect(&area, 0, i * 64 + 29 + save_cursors[STEP_FILE].rowStep * 8);
                DrawMenuWindowLow(&area);
            }
        }
        MarkMenuPart(128);
        SET_RECT(clip, 0, 29, 364, 195);
        if (save_separate == 0) {
            DrawAreaAdd(&menu_draw_envs[menu_picture], &clip);
        } else {
            DrawAreaAdd(&save_draw_envs[save_picture], &clip);
        }
        DrawMenuTextLow(10, 11, save_texts[TEXT_SELECT_FILE], COLOUR_WHITE);
        DrawMenuTextLow(FILE_LABEL_X, 11, save_texts[TEXT_FILE], COLOUR_GREEN);
        DrawMenuTextLow(FILE_NUMBER_X, 11,
                      save_texts[save_cursors[STEP_FILE].row + TEXT_FIRST_NUMBER + save_cursors[STEP_FILE].firstRow],
                      COLOUR_WHITE);
        SetMenuRect(&area, 200, 5, 78, 24);
        DrawMenuWindowLow(&area);
        PacketPlaceRestore();
        break;
    case STEP_CHECK:
    case STEP_CHECKED:
        if (save_step == STEP_CHECK) {
            red = 64;
            green = 32;
            blue = 160;
        } else {
            red = 224;
            green = 128;
            blue = 0;
        }
        DrawMenuTextLow(10, 11, save_texts[TEXT_CHECKING], COLOUR_WHITE);
        if (save_files_unknown == 0) {
            DrawShadedBarLow(122, 117, (save_file_read + 1) * 8, 8, red, green, blue);
            SET_RECT(clip, 0, 0, 255, 255);
            DrawModeAdd(0, 1, 63, &clip);
        }
        SetMenuRect(&area, 112, 109, 140, 24);
        DrawMenuWindowLow(&area);
        break;
    case STEP_COPY:
        width = GetTextWidthLow(save_texts[TEXT_SAVING]);
        DrawMenuTextLow(190 - (width + 16) / 2, 115, save_texts[TEXT_SAVING], COLOUR_WHITE);
        SetMenuRect(&area, 182 - (width + 16) / 2, 109, width + 16, 24);
        DrawMenuWindowLow(&area);
        break;
    case STEP_FORMAT:
#ifdef JAPAN
        DrawMenuTextLow(10, 11, card_texts[TEXT_NOT_FORMATTED], COLOUR_WHITE);
        width = GetTextWidthLow(card_texts[TEXT_FORMAT_QUESTION]);
        DrawMenuTextLow(190 - (width + 16) / 2, 91, card_texts[TEXT_FORMAT_QUESTION], COLOUR_WHITE);
        DrawMenuTextLow(228 - (width + 16) / 2, 104, save_texts[TEXT_YES], COLOUR_WHITE);
        DrawMenuTextLow(228 - (width + 16) / 2, 116, save_texts[TEXT_NO], COLOUR_WHITE);
        DrawWindowHand(200 - (width + 16) / 2, save_cursors[STEP_FORMAT].row * 12 + 107);
        SetMenuRect(&area, 182 - (width + 16) / 2, 85, width + 16, 48);
#else
        if (frame & 2) {
            DrawWindowHand(save_slot_window.x - 18, save_slot_window.y + 6 + save_cursors[STEP_SLOT].row * 12);
        }
        DrawMenuTextLow(save_slot_window.x + 12, save_slot_window.y + 5, save_texts[TEXT_SLOT_1],
                      card_states[0].present ? COLOUR_WHITE : COLOUR_GREY);
        DrawMenuTextLow(save_slot_window.x + 12, save_slot_window.y + 17, save_texts[TEXT_SLOT_2],
                      card_states[1].present ? COLOUR_WHITE : COLOUR_GREY);
        SET_RECT(clip, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 127, &clip);
        DrawMenuWindowLow(&save_slot_window);
        DrawMenuTextLow(10, 11, card_texts[TEXT_NOT_FORMATTED], COLOUR_WHITE);
        /* the question stands below the slots' window, by that window's height */
        width = GetTextWidthLow(card_texts[TEXT_FORMAT_QUESTION]);
        DrawMenuTextLow(190 - (width + 16) / 2, save_slot_window.h + 99, card_texts[TEXT_FORMAT_QUESTION], COLOUR_WHITE);
        DrawMenuTextLow(228 - (width + 16) / 2, save_slot_window.h + 112, save_texts[TEXT_YES], COLOUR_WHITE);
        DrawMenuTextLow(228 - (width + 16) / 2, save_slot_window.h + 124, save_texts[TEXT_NO], COLOUR_WHITE);
        DrawWindowHand(200 - (width + 16) / 2, save_cursors[STEP_FORMAT].row * 12 + 115 + save_slot_window.h);
        SetMenuRect(&area, 182 - (width + 16) / 2, save_slot_window.h + 93, width + 16, 48);
#endif
        DrawMenuWindowLow(&area);
        break;
    }
    if (save_separate != 0) {
        MarkMenuPart(128);
        DrawMenuTextLow(294, 11, save_screen_label, COLOUR_WHITE);
        DrawMenuWindowLow(&save_frames[FRAME_SAVE_LABEL]);
    }
    SetMenuRect(&area, 0, 5, 364, 24);
    DrawMenuWindowLow(&area);

    if (((save_separate == 0 && GetMenuTransition() == 0) || (save_separate != 0 && save_screen_state == SCREEN_OPEN))
        && IsMenuMessageOpen() == 0) {
        switch (save_step) {
        case STEP_SLOT:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (card_states[save_cursors[STEP_SLOT].row].present) {
                    PlaySaveMenuSound(SOUND_CURSOR);
                    if (card_states[save_cursors[STEP_SLOT].row].notFormatted) {
                        save_step = STEP_FORMAT;
                        MenuCursorInit(&save_cursors[STEP_FORMAT], 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
                    } else {
                        save_unused_flag = save_file_read = 0;
                        used_save_files = 0;
                        save_step = STEP_CHECK;
                        save_files_unknown = 1;
                        save_wait = 60;
                        MenuCursorInit(&save_cursors[STEP_FILE], 0, 0, 1, 3, 0, 0, 1, SAVE_FILES, 0, 0, 0, 0, 0);
                    }
                } else {
                    PlaySaveMenuSound(SOUND_WRONG);
                    if (save_card_wait == 0) {
                        OpenMenuMessage(card_texts[TEXT_NO_CARD_AGAIN], COLOUR_WHITE);
                    } else {
                        OpenMenuMessage(card_texts[TEXT_NO_CARD], COLOUR_WHITE);
                    }
                }
            } else {
                MenuCursorMove(&save_cursors[STEP_SLOT]);
                if (save_separate != 0) {
                    if (menu_pad_pressed & BUTTON_CROSS) {
                        PlaySaveMenuSound(SOUND_BACK);
                        save_screen_state = SCREEN_CLOSES;
                    }
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    PlaySaveMenuSound(SOUND_BACK);
                    CloseSaveScreen();
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                }
            }
            break;
        case STEP_FILE:
            result = save_cursors[STEP_FILE].rowStep;
            MoveSaveListCursor(&save_cursors[STEP_FILE]);
            if (save_cursors[STEP_FILE].rowStep == 0 && result == 0) {
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    save_step = STEP_QUESTION;
                    MenuCursorInit(&save_cursors[STEP_QUESTION], 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
                    PlaySaveMenuSound(SOUND_CURSOR);
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    PlaySaveMenuSound(SOUND_BACK);
                    save_step = STEP_SLOT;
                }
            }
            break;
        case STEP_CHECK:
            if (save_wait != 0) {
                save_wait--;
            } else if (save_files_unknown != 0) {
                save_files_unknown = save_wait = 0;
                used_save_files = FindSaveFiles(save_cursors[STEP_SLOT].row);
            } else {
                if (HAS_FILE(save_file_read)) {
                    result = TryReadSavePreview(save_cursors[STEP_SLOT].row, save_file_read);
                } else {
                    result = 0;
                }
                save_file_read++;
                if (result) {
                    save_step = STEP_SLOT;
                    OpenMenuMessage(card_texts[TEXT_READ_FAILED], COLOUR_RED);
                }
                if (save_file_read == SAVE_FILES) {
                    save_file_read = SAVE_FILES - 1;
                    save_step = STEP_CHECKED;
                    save_wait = 10;
                    PlaySaveMenuSound(SOUND_CHECKED);
                }
            }
            break;
        case STEP_CHECKED:
            if (save_wait == 0) {
                save_step = STEP_FILE;
            }
            save_wait--;
            break;
        case STEP_COPY:
            if (save_wait != 0) {
                save_wait--;
            } else {
                save_step = STEP_FILE;
                file = save_cursors[STEP_FILE].row + save_cursors[STEP_FILE].firstRow;
                if (save_cursors[STEP_SLOT].row != 0) {
                    file |= FILE_IN_SLOT_2;
                }
                if (SaveGameToFile(file) == 0) {
                    PlaySaveMenuSound(SOUND_DONE);
                    OpenMenuMessage(save_texts[TEXT_SAVED], COLOUR_WHITE);
                    used_save_files |= OWN_FILE_BIT(save_cursors[STEP_FILE].row + save_cursors[STEP_FILE].firstRow);
                } else {
                    PlaySaveMenuSound(SOUND_WRONG);
                    OpenMenuMessage(card_texts[TEXT_NO_ROOM], COLOUR_WHITE);
                }
            }
            break;
        case STEP_FORMAT:
            MenuCursorMove(&save_cursors[STEP_FORMAT]);
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (save_cursors[STEP_FORMAT].row != 0) {
                    save_step = STEP_SLOT;
                    PlaySaveMenuSound(SOUND_BACK);
                } else {
                    if (save_cursors[STEP_SLOT].row != 0) {
                        answer = format("bu10:");
                    } else {
                        answer = format("bu00:");
                    }
                    save_step = STEP_SLOT;
                    if (answer == 1) {
                        card_states[save_cursors[STEP_SLOT].row].notFormatted = 0;
                        OpenMenuMessage(card_texts[TEXT_FORMATTED], COLOUR_WHITE);
                        PlaySaveMenuSound(SOUND_DONE);
                    } else {
                        OpenMenuMessage(card_texts[TEXT_FORMAT_FAILED], COLOUR_WHITE);
                        PlaySaveMenuSound(SOUND_WRONG);
                    }
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                save_step = STEP_SLOT;
                PlaySaveMenuSound(SOUND_BACK);
            }
            break;
        case STEP_QUESTION:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                switch (save_cursors[STEP_QUESTION].row) {
                case 0:
                    PlaySaveMenuSound(SOUND_CURSOR);
                    save_step = STEP_COPY;
                    save_wait = 10;
                    break;
                case 1:
                    PlaySaveMenuSound(SOUND_BACK);
                    save_step = STEP_FILE;
                    break;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                save_step = STEP_FILE;
                PlaySaveMenuSound(SOUND_BACK);
            } else {
                MenuCursorMove(&save_cursors[STEP_QUESTION]);
            }
            break;
        }
    }
}

/*
 * @routine savemenu 801D1774 RunSaveMenu
 * WHAT IT DOES: Runs the save screen by itself, until the player leaves it.
 * HOW: It draws one picture while the other is shown and changes them over.
 * Entry: nothing. Exit: whatever StepSaveScreen leaves behind; it returns nothing of meaning.
 */
s32 RunSaveMenu(void)
{
    s32 frame;
    s32 result;

    MenuPicturesSetUp(save_draw_envs, save_disp_envs);
    frame = 0;
    save_screen_state = SCREEN_OPENS;
    OpenSaveScreen(1);
    save_picture = 0;
    while (1) {
        PadUpdateMenus();
        PacketPlaceSet(window_packet_buffers[save_picture]);
        save_draw_list = &save_draw_lists[save_picture];
        ClearOTag(save_draw_list, 1);
        DrawListSet(save_draw_list);
        DrawMenuMessageLow();
        result = StepSaveScreen(frame);
        if (save_screen_state == SCREEN_CLOSED) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&save_disp_envs[save_picture]);
        PutDrawEnv(&save_draw_envs[save_picture]);
        DrawOTag(save_draw_list);
        frame++;
        save_picture ^= 1;
    }
    CloseSaveScreen();
    VSync(0);
    PutDispEnv(&save_disp_envs[0]);
    PutDrawEnv(&save_draw_envs[0]);
    VSync(0);
    PutDispEnv(&save_disp_envs[1]);
    PutDrawEnv(&save_draw_envs[1]);
    return result;
}

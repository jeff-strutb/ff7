/* The load screen, and one saved game of the list as both screens show it. */
#include "save_menu.h"

#define PORTRAIT 48                     /* width and height of a character's portrait */
#define PORTRAITS_IN_COLUMN 5
#define PICTURE_X 896                   /* where the picture behind the screen lies in the video memory */
#define PICTURE_PALETTE_Y 480

/* The rows of save_preview_labels, which only the Japanese release has. */
#define LABEL_HP 0
#define LABEL_MP 1
#define LABEL_LEVEL 2

/*
 * @routine savemenu 801D370C DrawSavePreviewLow
 * WHAT IT DOES: Draws one saved game of the list: the party, name, level, time, gil and place.
 * HOW: It comes from the file's preview. The three windows get the colours of that game. The Japanese release
 *      also shows the HP and MP.
 * Entry: a number that is not used, how far down it stands, and the file's number. Exit: nothing.
 */
void DrawSavePreviewLow(s32 unused, s32 y, s32 number)
{
    RECT area;
    RECT window;
    SavePreview *preview;
    s32 i;
    s32 frame;

    preview = GetSavePreview(number);
    DrawMenuTextLow(192, y + 46, preview->place, COLOUR_WHITE);
    for (i = 0; i < PARTY_SIZE; i++) {
        if (preview->partyMembers[i] != NOBODY) {
            DrawCharacterPortraitLow(i * 52 + 22, y + 6, PORTRAIT, PORTRAIT,
                          preview->partyMembers[i] < PORTRAITS_IN_COLUMN ? 0 : PORTRAIT,
                          preview->partyMembers[i] % PORTRAITS_IN_COLUMN * PORTRAIT, PORTRAIT, PORTRAIT,
                          preview->partyMembers[i], 0);
        }
    }
    SET_RECT(window, 0, 0, 255, 255);
    DrawModeAdd(0, 1, 127, &window);
#ifdef JAPAN
    MarkMenuPart(6);
    DrawMenuSignsLow(184, y + 8, preview->name, COLOUR_WHITE);
    DrawMenuSignsLow(236, y + 8, save_preview_labels[LABEL_LEVEL], COLOUR_BLUE);
    DrawNumberLow(262, y + 8, preview->level, 2, COLOUR_WHITE);
    DrawMenuSignsLow(188, y + 20, save_preview_labels[LABEL_HP], COLOUR_BLUE);
    DrawNumberLow(212, y + 20, preview->hp, 4, COLOUR_WHITE);
    DrawNumberLow(244, y + 20, preview->maxHp, 4, COLOUR_WHITE);
    DrawMenuSignsLow(188, y + 30, save_preview_labels[LABEL_MP], COLOUR_BLUE);
    DrawNumberLow(219, y + 30, preview->mp, 3, COLOUR_WHITE);
    DrawNumberLow(251, y + 30, preview->maxMp, 3, COLOUR_WHITE);
    /* the strokes between what is left and the most */
    DrawMenuSpriteLow(240, y + 20, 216, 0, 4, 8, 1, 0);
    DrawMenuSpriteLow(240, y + 30, 216, 0, 4, 8, 1, 0);
#else
    DrawNumberLow(GetTextWidthLow(save_level_label) + 194, y + 28, preview->level, 2, COLOUR_WHITE);
#endif
    DrawMenuSignLow(338, y + 12, SIGN_COLON, COLOUR_WHITE);
    DrawNumberZerosLow(324, y + 11, GetHours(preview->seconds), 2, COLOUR_WHITE);
    DrawNumberZerosLow(345, y + 11, GetMinutes(preview->seconds), 2, COLOUR_WHITE);
#ifdef JAPAN
    DrawMenuSignsLow(284, y + 12, time_and_gil_labels[0], COLOUR_WHITE);
    DrawNumberLow(288, y + 25, preview->gil, 10, COLOUR_WHITE);
    DrawMenuSignsLow(284, y + 26, time_and_gil_labels[1], COLOUR_WHITE);
#else
    DrawNumberLow(309, y + 25, preview->gil, 7, COLOUR_WHITE);
#endif
    SET_RECT(window, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 127, &window);
#ifndef JAPAN
    DrawMenuTextLow(189, y + 26, save_level_label, COLOUR_BLUE);
    DrawMenuTextLow(184, y + 8, preview->name, COLOUR_WHITE);
    DrawMenuTextLow(284, y + 9, time_and_gil_labels[0], COLOUR_WHITE);
    DrawMenuTextLow(284, y + 23, time_and_gil_labels[1], COLOUR_WHITE);
#endif
    UseWindowColours(preview->windowColours);
    for (frame = 0; frame < FILE_FRAMES; frame++) {
        CopyMenuRect(&area, &load_frames[frame]);
        MoveMenuRect(&area, 0, y);
        DrawMenuWindowLow(&area);
    }
}

/*
 * @routine savemenu 801D39C4 StartLoadScreen
 * WHAT IT DOES: Makes the load screen ready.
 * HOW: It sets the first step and the colours of the windows, brings the picture behind the screen into
 *      the video memory, puts three other parts of it aside, loads the portraits and makes the memory
 *      cards ready.
 * Entry: nothing. Exit: nothing.
 */
void StartLoadScreen(void)
{
    new_game_chosen = 0;
    load_step = STEP_QUESTION;
    UseWindowColours(load_window_colours);
    PictureFileLoad(save_list_packets[0], PICTURE_X, 0, 0, PICTURE_PALETTE_Y);
    DrawSync(0);
    MenuCursorInit(&load_cursors[STEP_QUESTION], 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
    PartyPalettesStore(load_palette_backup);
    MenuPictureAreaStore(save_portrait_backup);
    AllPalettesStore(save_text_backup);
    PortraitsLoadAll();
    PrepareMemoryCards();
}

/*
 * @routine savemenu 801D3AB0 UpdateLoadScreen
 * WHAT IT DOES: Draws the load screen and does what the buttons ask, for one picture.
 * HOW: load_step is the step, as in the save screen. It begins with the choice between a new game and
 *      a saved one, over a picture. A loaded game must have the right checksum. If a file cannot be
 *      loaded the message is the wrong one of the texts, "/15". The Japanese release does not show the
 *      slots behind the question about formatting.
 * Entry: the frame's number. Exit: 1 if a new game is to begin.
 */
s32 UpdateLoadScreen(s32 frame)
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

    if ((load_step == STEP_SLOT || load_step == STEP_FILE || load_step == STEP_QUESTION)
        && load_screen_state != SCREEN_CLOSES && load_screen_state != SCREEN_OPENS) {
        CheckMemoryCards(frame);
    }
    MarkMenuPart(128);
    if (load_screen_state == SCREEN_OPENS) {
        if (FadeLoadTileStep(-15) == 0) {
            load_screen_state = SCREEN_OPEN;
        }
    } else if (load_screen_state == SCREEN_CLOSES) {
        if (FadeLoadTileStep(15) == FADE_DARK) {
            load_screen_state = SCREEN_CLOSED;
        }
    }
    IsMenuMessageOpen();
    switch (load_step) {
    case STEP_SLOT:
        DrawWindowHand(load_frames[FRAME_CHOICE].x - 18,
                      load_frames[FRAME_CHOICE].y + 6 + load_cursors[STEP_SLOT].row * 12);
        DrawMenuTextLow(10, 11, save_texts[TEXT_SELECT_SLOT], COLOUR_WHITE);
        DrawChoiceText(load_frames[FRAME_CHOICE].x + SLOT_TEXT_X, load_frames[FRAME_CHOICE].y + SLOT_TEXT_Y,
                      save_texts[TEXT_SLOT_1], card_states[0].present ? COLOUR_WHITE : COLOUR_GREY);
        DrawChoiceText(load_frames[FRAME_CHOICE].x + SLOT_TEXT_X, load_frames[FRAME_CHOICE].y + SLOT_TEXT_Y + 12,
                      save_texts[TEXT_SLOT_2], card_states[1].present ? COLOUR_WHITE : COLOUR_GREY);
        SET_RECT(clip, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 127, &clip);
        DrawMenuWindowLow(&load_frames[FRAME_CHOICE]);
        break;
    case STEP_FILE:
        if (!card_states[load_cursors[STEP_SLOT].row].present) {
            load_step = STEP_SLOT;
            break;
        }
        PacketPlaceKeep();
        PacketPlaceSet(save_list_packets[load_picture]);
        DrawWindowHand(8, load_cursors[STEP_FILE].row * 64 + 56);
        rows = load_cursors[STEP_FILE].scrollState == 0 ? 3 : 4;
        for (i = 0; i < rows; i++) {
            if (HAS_FILE(i + load_cursors[STEP_FILE].firstRow)) {
                SaveWindowColours();
                DrawSavePreviewLow(0, i * 64 + 29 + load_cursors[STEP_FILE].rowStep * 8,
                              i + load_cursors[STEP_FILE].firstRow);
                RestoreWindowColours();
            } else {
                DrawMenuTextLow(50, i * 64 + 55 + load_cursors[STEP_FILE].rowStep * 8, save_texts[TEXT_EMPTY],
                              COLOUR_GREEN);
                CopyMenuRect(&area, &load_frames[FRAME_FILE]);
                MoveMenuRect(&area, 0, i * 64 + 29 + load_cursors[STEP_FILE].rowStep * 8);
                DrawMenuWindowLow(&area);
            }
        }
        MarkMenuPart(128);
        SET_RECT(clip, 0, 29, 364, 195);
        DrawAreaAdd(&load_draw_envs[load_picture], &clip);
        DrawMenuTextLow(10, 11, save_texts[TEXT_SELECT_FILE], COLOUR_WHITE);
        DrawMenuTextLow(FILE_LABEL_X, 11, save_texts[TEXT_FILE], COLOUR_GREEN);
        DrawMenuTextLow(FILE_NUMBER_X, 11,
                      save_texts[load_cursors[STEP_FILE].row + TEXT_FIRST_NUMBER + load_cursors[STEP_FILE].firstRow],
                      COLOUR_WHITE);
        SetMenuRect(&area, 200, 5, 78, 24);
        DrawMenuWindowLow(&area);
        PacketPlaceRestore();
        break;
    case STEP_CHECK:
    case STEP_CHECKED:
        if (load_step == STEP_CHECK) {
            red = 64;
            green = 32;
            blue = 160;
        } else {
            red = 224;
            green = 128;
            blue = 0;
        }
        DrawMenuTextLow(10, 11, save_texts[TEXT_CHECKING], COLOUR_WHITE);
        if (load_files_unknown == 0) {
            DrawShadedBarLow(122, 117, (load_file_read + 1) * 8, 8, red, green, blue);
            SET_RECT(clip, 0, 0, 255, 255);
            DrawModeAdd(0, 1, 63, &clip);
        }
        SetMenuRect(&area, 112, 109, 140, 24);
        DrawMenuWindowLow(&area);
        break;
    case STEP_COPY:
        if (load_screen_state != SCREEN_CLOSES) {
            width = GetTextWidthLow(save_texts[TEXT_LOADING]);
            DrawMenuTextLow(190 - (width + 16) / 2, 115, save_texts[TEXT_LOADING], COLOUR_WHITE);
            SetMenuRect(&area, 182 - (width + 16) / 2, 109, width + 16, 24);
            DrawMenuWindowLow(&area);
        }
        break;
    case STEP_FORMAT:
#ifdef JAPAN
        DrawMenuTextLow(10, 11, card_texts[TEXT_NOT_FORMATTED], COLOUR_WHITE);
        width = GetTextWidthLow(card_texts[TEXT_FORMAT_QUESTION]);
        DrawMenuTextLow(190 - (width + 16) / 2, 91, card_texts[TEXT_FORMAT_QUESTION], COLOUR_WHITE);
        DrawMenuTextLow(228 - (width + 16) / 2, 104, save_texts[TEXT_YES], COLOUR_WHITE);
        DrawMenuTextLow(228 - (width + 16) / 2, 116, save_texts[TEXT_NO], COLOUR_WHITE);
        DrawWindowHand(200 - (width + 16) / 2, load_cursors[STEP_FORMAT].row * 12 + 107);
        SetMenuRect(&area, 182 - (width + 16) / 2, 85, width + 16, 48);
#else
        if (frame & 2) {
            DrawWindowHand(load_frames[FRAME_CHOICE].x - 18,
                          load_frames[FRAME_CHOICE].y + 6 + load_cursors[STEP_SLOT].row * 12);
        }
        DrawMenuTextLow(load_frames[FRAME_CHOICE].x + 12, load_frames[FRAME_CHOICE].y + 5, save_texts[TEXT_SLOT_1],
                      card_states[0].present ? COLOUR_WHITE : COLOUR_GREY);
        DrawMenuTextLow(load_frames[FRAME_CHOICE].x + 12, load_frames[FRAME_CHOICE].y + 17, save_texts[TEXT_SLOT_2],
                      card_states[1].present ? COLOUR_WHITE : COLOUR_GREY);
        SET_RECT(clip, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 127, &clip);
        DrawMenuWindowLow(&load_frames[FRAME_CHOICE]);
        DrawMenuTextLow(10, 11, card_texts[TEXT_NOT_FORMATTED], COLOUR_WHITE);
        /* the question stands below the slots' window, by that window's height */
        width = GetTextWidthLow(card_texts[TEXT_FORMAT_QUESTION]);
        DrawMenuTextLow(190 - (width + 16) / 2, load_frames[FRAME_CHOICE].h + 99, card_texts[TEXT_FORMAT_QUESTION],
                      COLOUR_WHITE);
        DrawMenuTextLow(228 - (width + 16) / 2, load_frames[FRAME_CHOICE].h + 112, save_texts[TEXT_YES],
                      COLOUR_WHITE);
        DrawMenuTextLow(228 - (width + 16) / 2, load_frames[FRAME_CHOICE].h + 124, save_texts[TEXT_NO],
                      COLOUR_WHITE);
        DrawWindowHand(200 - (width + 16) / 2,
                      load_cursors[STEP_FORMAT].row * 12 + 115 + load_frames[FRAME_CHOICE].h);
        SetMenuRect(&area, 182 - (width + 16) / 2, load_frames[FRAME_CHOICE].h + 93, width + 16, 48);
#endif
        DrawMenuWindowLow(&area);
        break;
    case STEP_QUESTION:
        DrawWindowHand(load_frames[FRAME_CHOICE].x - 18,
                      load_frames[FRAME_CHOICE].y + 6 + load_cursors[STEP_QUESTION].row * 12);
        DrawChoiceText(load_frames[FRAME_CHOICE].x + 8, load_frames[FRAME_CHOICE].y + 6, save_texts[TEXT_NEW_GAME],
                      COLOUR_WHITE);
        DrawChoiceText(load_frames[FRAME_CHOICE].x + 8, load_frames[FRAME_CHOICE].y + 18, save_texts[TEXT_CONTINUE],
                      card_states[0].present || card_states[1].present ? COLOUR_WHITE : COLOUR_GREY);
        SET_RECT(clip, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 127, &clip);
        SetPolyFT4(next_packet.polyFt4);
        next_packet.polyFt4->r0 = 96;
        next_packet.polyFt4->g0 = 96;
        next_packet.polyFt4->b0 = 96;
        next_packet.polyFt4->x0 = 111;
        next_packet.polyFt4->y0 = 84;
        next_packet.polyFt4->x1 = 281;
        next_packet.polyFt4->y1 = 84;
        next_packet.polyFt4->x2 = 111;
        next_packet.polyFt4->y2 = 234;
        next_packet.polyFt4->x3 = 281;
        next_packet.polyFt4->y3 = 234;
        next_packet.polyFt4->u0 = 0;
        next_packet.polyFt4->v0 = 0;
        next_packet.polyFt4->u1 = 150;
        next_packet.polyFt4->v1 = 0;
        next_packet.polyFt4->u2 = 0;
        next_packet.polyFt4->v2 = 150;
        next_packet.polyFt4->u3 = 150;
        next_packet.polyFt4->v3 = 150;
        next_packet.polyFt4->clut = GetClut(0, PICTURE_PALETTE_Y);
        next_packet.polyFt4->tpage = GetTPage(1, 0, PICTURE_X, 0);
        AddPrim(menu_draw_list, next_packet.polyFt4);
        next_packet.polyFt4++;
        break;
    }
    if (load_step != STEP_QUESTION) {
        DrawMenuTextLow(294, 11, save_texts[TEXT_LOAD], COLOUR_WHITE);
        SetMenuRect(&area, 278, 5, 86, 24);
        DrawMenuWindowLow(&area);
        SetMenuRect(&area, 0, 5, 364, 24);
        DrawMenuWindowLow(&area);
    }

    if (IsMenuMessageOpen() == 0 && load_screen_state == SCREEN_OPEN) {
        switch (load_step) {
        case STEP_SLOT:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                switch (load_cursors[STEP_SLOT].row) {
                case 0:
                case 1:
                    if (card_states[load_cursors[STEP_SLOT].row].present) {
                        PlayLoadMenuSound(SOUND_CURSOR);
                        if (card_states[load_cursors[STEP_SLOT].row].notFormatted) {
                            load_step = STEP_FORMAT;
                            MenuCursorInit(&load_cursors[STEP_FORMAT], 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
                        } else {
                            load_wait = 10;
                            load_unused_flag = load_file_read = 0;
                            used_save_files = 0;
                            load_step = STEP_CHECK;
                            load_files_unknown = 1;
                            MenuCursorInit(&load_cursors[STEP_FILE], 0, 0, 1, 3, 0, 0, 1, SAVE_FILES, 0, 0, 0, 0, 0);
                        }
                    } else {
                        PlayLoadMenuSound(SOUND_WRONG);
                        OpenMenuMessage(card_texts[TEXT_NO_CARD_AGAIN], COLOUR_WHITE);
                    }
                    break;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayLoadMenuSound(SOUND_BACK);
                load_step = STEP_QUESTION;
            } else {
                MenuCursorMove(&load_cursors[STEP_SLOT]);
            }
            break;
        case STEP_FILE:
            result = load_cursors[STEP_FILE].rowStep;
            MoveSaveListCursor(&load_cursors[STEP_FILE]);
            if (load_cursors[STEP_FILE].rowStep == 0 && result == 0) {
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    if (!HAS_FILE(load_cursors[STEP_FILE].row + load_cursors[STEP_FILE].firstRow)) {
                        PlayLoadMenuSound(SOUND_WRONG);
                        break;
                    }
                    PlayLoadMenuSound(SOUND_CURSOR);
                    load_step = STEP_COPY;
                    load_wait = 10;
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    PlayLoadMenuSound(SOUND_BACK);
                    load_step = STEP_SLOT;
                }
            }
            break;
        case STEP_CHECK:
            if (load_wait != 0) {
                load_wait--;
            } else if (load_files_unknown != 0) {
                load_files_unknown = load_wait = 0;
                used_save_files = FindSaveFiles(load_cursors[STEP_SLOT].row);
            } else {
                if (HAS_FILE(load_file_read)) {
                    result = TryReadSavePreview(load_cursors[STEP_SLOT].row, load_file_read);
                } else {
                    result = 0;
                }
                load_file_read++;
                if (result) {
                    load_step = STEP_SLOT;
                    OpenMenuMessage(card_texts[TEXT_READ_FAILED], COLOUR_RED);
                    PlayLoadMenuSound(SOUND_WRONG);
                }
                if (load_file_read == SAVE_FILES) {
                    load_file_read = SAVE_FILES - 1;
                    load_step = STEP_CHECKED;
                    load_wait = 10;
                    PlayLoadMenuSound(SOUND_CHECKED);
                }
            }
            break;
        case STEP_CHECKED:
            if (load_wait == 0) {
                load_step = STEP_FILE;
            }
            load_wait--;
            break;
        case STEP_COPY:
            if (load_wait != 0) {
                load_wait--;
            } else {
                isBattlePaused = 1;
                file = load_cursors[STEP_FILE].row + load_cursors[STEP_FILE].firstRow;
                if (load_cursors[STEP_SLOT].row != 0) {
                    file |= FILE_IN_SLOT_2;
                }
                result = ReadSaveFile(file);
                if (result == 0) {
                    if (PREVIEW.checksum != ComputeSaveChecksum(CHECKED_BYTES, &PREVIEW.level)) {
                        load_step = STEP_FILE;
                        PlayLoadMenuSound(SOUND_WRONG);
                        OpenMenuMessage(save_texts[TEXT_FILE_RUINED], result);
                    } else {
                        PlayLoadMenuSound(SOUND_DONE);
                        load_screen_state = SCREEN_CLOSES;
                        SoundSetSpeakers(menu_settings & 3);
                    }
                } else {
                    load_step = STEP_FILE;
                    PlayLoadMenuSound(SOUND_WRONG);
                    OpenMenuMessage(save_texts[TEXT_OF_15], result);
                }
                isBattlePaused = 0;
            }
            break;
        case STEP_FORMAT:
            MenuCursorMove(&load_cursors[STEP_FORMAT]);
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (load_cursors[STEP_FORMAT].row == 0) {
                    if (load_cursors[STEP_SLOT].row != 0) {
                        answer = format("bu10:");
                    } else {
                        answer = format("bu00:");
                    }
                    load_step = STEP_SLOT;
                    if (answer == 1) {
                        card_states[load_cursors[STEP_SLOT].row].notFormatted = 0;
                        OpenMenuMessage(card_texts[TEXT_FORMATTED], COLOUR_WHITE);
                        PlayLoadMenuSound(SOUND_DONE);
                    } else {
                        OpenMenuMessage(card_texts[TEXT_FORMAT_FAILED], COLOUR_WHITE);
                        PlayLoadMenuSound(SOUND_WRONG);
                    }
                } else {
                    load_step = STEP_SLOT;
                    PlayLoadMenuSound(SOUND_BACK);
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                load_step = STEP_SLOT;
                PlayLoadMenuSound(SOUND_BACK);
            }
            break;
        case STEP_QUESTION:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                switch (load_cursors[STEP_QUESTION].row) {
                case 0:
                    PlayLoadMenuSound(SOUND_DONE);
                    new_game_chosen = 1;
                    load_screen_state = SCREEN_CLOSES;
                    break;
                case 1:
                    if (card_states[0].present || card_states[1].present) {
                        PlayLoadMenuSound(SOUND_CURSOR);
                        MenuCursorInit(&load_cursors[STEP_SLOT], 0, 0, 1, SAVE_SLOTS, 0, 0, 1, SAVE_SLOTS, 0, 0, 0,
                                      1, 0);
                        load_step = STEP_SLOT;
                    } else {
                        PlayLoadMenuSound(SOUND_WRONG);
                    }
                    break;
                }
            } else {
                MenuCursorMove(&load_cursors[STEP_QUESTION]);
            }
            break;
        }
    }
    return new_game_chosen;
}

/*
 * @routine savemenu 801D4C38 CloseLoadScreen
 * WHAT IT DOES: Puts the video memory back as it was before the load screen.
 * HOW: The party's portraits come back, then the parts that were put aside. The first picture is shown.
 * Entry: nothing. Exit: nothing.
 */
void CloseLoadScreen(void)
{
    PortraitsPutParty();
    PartyPalettesStore(party_palettes);
    PartyPalettesLoad(load_palette_backup);
    MenuPictureAreaLoad(save_portrait_backup);
    AllPalettesLoad(save_text_backup);
    CloseMemoryCards();
    PutDispEnv(&load_disp_envs[0]);
    PutDrawEnv(&load_draw_envs[0]);
}

/*
 * @routine savemenu 801D4CC0 RunLoadMenu
 * WHAT IT DOES: Runs the load screen until a game is loaded or a new one is chosen.
 * HOW: It draws one picture while the other is shown and changes them over. At the end it works out the
 *      figures of the party.
 * Entry: nothing. Exit: 1 if a new game is to begin.
 */
s32 RunLoadMenu(void)
{
    s32 frame;
    s32 result;
    s32 i;

    MenuPicturesSetUp(load_draw_envs, load_disp_envs);
    load_screen_state = SCREEN_OPENS;
    frame = 0;
    StartLoadScreen();
    load_picture = 0;
    while (1) {
        PadUpdateMenus();
        PacketPlaceSet(window_packet_buffers[load_picture]);
        load_draw_list = load_draw_lists[load_picture];
        ClearOTag(load_draw_list, 1);
        DrawListSet(load_draw_list);
        DrawMenuMessageLow();
        result = UpdateLoadScreen(frame);
        if (load_screen_state == SCREEN_CLOSED) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&load_disp_envs[load_picture]);
        PutDrawEnv(&load_draw_envs[load_picture]);
        DrawOTag(load_draw_list);
        frame++;
        load_picture ^= 1;
    }
    CloseLoadScreen();
    VSync(0);
    PutDispEnv(&load_disp_envs[1]);
    PutDrawEnv(&load_draw_envs[1]);
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            ComputeMemberStats(i);
            UpdateCharacterStats(i);
        }
    }
    UpdatePartyWideBonuses();
    return result;
}

/* @build old late G8 */
/* The main menu: its lines, the three members, the title of the open screen and the change between them. */
#include "menu_records.h"

/* The change from screen to screen. */
#define SHOW_TITLE 0
#define SHOW_LINES 1
#define LINES_TO_TITLE 2
#define TITLE_LIGHTER 3
#define TITLE_TO_TITLE 4
#define TITLE_DARKER 5
#define TITLE_TO_LINES 6
#define CHANGE_STEPS 16

/* The main menu itself. */
#define OPENS 0
#define IS_OPEN 1
#define CLOSES 2
#define IS_CLOSED -1

/* Which cursor moves. */
#define IN_LINES 0
#define IN_MEMBERS 1                    /* the member the menu is for */
#define IN_ORDER 2                      /* the members change places */

#define LINE_COUNT 10
#define LINE_ORDER 5
#define LINE_SAVE 8
#define LINES_WITHOUT_ORDER 0x41        /* what an equipment lock closes */
#define DOES_NOTHING 0                  /* what a line does */
#define OPENS_SCREEN 1
#define ASKS_MEMBER 2

#define LINES_X 294
#define LINE_HEIGHT 12
#define TITLE_Y 11
#define MEMBER_HEIGHT 60
#define SLIDE_END 20
#define SLIDE_OUT 100
#define MOST_SECONDS 359999             /* 99:59:59 */
#define FULL_GAUGE 255

/* The portraits of the party in video memory, and a free place beside them. */
#define PORTRAIT_X 960
#define PORTRAIT_Y 312
#define PORTRAIT_WIDTH 24
#define PORTRAIT_HEIGHT 48
#define SPARE_X 832
#define SPARE_Y 256
#define PALETTE_X 256
#define PALETTE_Y 493

/* Where the limit level stands below the upper edge of its member. */
#ifdef JAPAN
#define LIMIT_LEVEL_TOP 40
#else
#define LIMIT_LEVEL_TOP 39
#endif

/* These belong to this file, so they are not reached through $gp. */
u16 menu_pad_pressed;
u8 menu_draw_flag;
s32 button_script_running;

extern u8 time_and_gil_labels[][12];
extern u8 next_and_limit_labels[][12];
extern u8 main_menu_message[];
extern void (*menu_screen_starts[])();
extern void (*menu_screen_runs[])(s32 frame);
extern u8 main_menu_line_screens[];
extern u8 main_menu_line_kinds[];
extern s32 seconds_in_ten_hours;
extern s32 seconds_in_hour;
extern s32 seconds_in_ten_minutes;
extern s32 seconds_in_minute;
extern s32 seconds_in_ten;
extern s32 seconds_in_one;
extern u8 limit_gauge_colours[][3];
extern u32 main_menu_draw_lists[][20];
extern u8 window_packet_buffers[][WINDOW_PACKET_BYTES];
extern u32 game_time_fraction;
extern u8 mapName[];

/*
 * @routine main 80023050 GetMenuTransition
 * WHAT IT DOES: Says where the change from one screen to the next is.
 * HOW: 0 when a menu is open and at rest, 1 in the main menu, more while something changes.
 * Entry: nothing. Exit: the step.
 */
s32 GetMenuTransition(void)
{
    return menu_transition;
}

/*
 * @routine main 8002305C StartMenuTransition
 * WHAT IT DOES: Starts the change to another screen.
 * HOW: Keeps the old title. On the way back to the main menu its cursor goes to the line that was open.
 * Entry: the kind of change, the screen's number. Exit: nothing.
 */
void StartMenuTransition(s32 way, s32 screen)
{
    screen--;
    menu_transition = way;
    last_menu_title = menu_title;
    menu_title = screen;
    switch (way) {
    case SHOW_TITLE:
        break;
    case LINES_TO_TITLE:
        menu_transition_step = CHANGE_STEPS;
        break;
    case TITLE_TO_TITLE:
        menu_transition_step = CHANGE_STEPS;
        break;
    case TITLE_DARKER:
        main_menu_cursors[IN_LINES].row = last_menu_title;
        title_return_step = 0;
        menu_transition_step = CHANGE_STEPS;
    }
}

/*
 * @routine main 800230C4 DrawMenuTitleLow
 * WHAT IT DOES: Draws the title of the open screen or the lines of the main menu, and the change between
 * them.
 * HOW: The line that is chosen slides up to the title's place while its window gets smaller, and back when
 * the screen closes. The rest of the screen gets darker or lighter meanwhile. A new screen starts only when
 * its program is loaded.
 * Entry: the picture that is drawn. Exit: nothing.
 */
void DrawMenuTitleLow(s32 picture)
{
    RECT part;
    RECT window;
    s32 isLoading;
    s32 top;
    s32 line;                   /* also how far the chosen line still is from the title's place */
    s32 i;

    isLoading = DiscStep();
    CLIP_TO(part, picture, 0, 5, 364, 219);
    top = 0;
    switch (menu_transition) {
    case LINES_TO_TITLE:
        if (menu_transition_step) {
            menu_transition_step--;
        } else if (!isLoading) {
            menu_screen_starts[menu_screen](0);
            menu_transition = TITLE_LIGHTER;
        }
        line = menu_title * LINE_HEIGHT * menu_transition_step / 16;
        DrawMenuTextLow(LINES_X, line + TITLE_Y, main_menu_titles[menu_title], COLOUR_WHITE);
        menu_title_height = menu_transition_step * 108 / 16 + 24;
        break;
    case TITLE_TO_TITLE:
        if (menu_transition_step) {
            menu_transition_step--;
        } else {
            menu_transition = TITLE_LIGHTER;
            menu_screen_starts[menu_screen]();
        }
        DrawMenuTextLow(LINES_X, TITLE_Y, main_menu_titles[last_menu_title], COLOUR_WHITE);
        menu_title_height = 24;
        break;
    case TITLE_LIGHTER:
        if (menu_transition_step < CHANGE_STEPS - 1) {
            menu_transition_step++;
        } else {
            menu_transition = SHOW_TITLE;
        }
    case SHOW_TITLE:
        menu_title_height = 24;
        DrawMenuTextLow(LINES_X, TITLE_Y, main_menu_titles[menu_title], COLOUR_WHITE);
        break;
    case SHOW_LINES:
        menu_title_height = 132;
        if (main_menu_state != IS_OPEN) {
            top = menu_slide * 5 - 100;
        }
        for (i = 0; i < LINE_COUNT; i++) {
            line = i * LINE_HEIGHT + TITLE_Y;
            if (visible_menu_items >> i & 1) {
                DrawMenuTextLow(LINES_X, top + line, main_menu_titles[i],
                              locked_menu_items >> i & 1 ? COLOUR_GREY : COLOUR_WHITE);
            }
        }
        break;
    case TITLE_DARKER:
        if (menu_transition_step) {
            menu_transition_step--;
            if (!menu_transition_step && main_menu_state == CLOSES) {
                main_menu_state = IS_CLOSED;
                menu_transition = SHOW_LINES;
            }
        } else {
            menu_transition = TITLE_TO_LINES;
        }
        DrawMenuTextLow(LINES_X, TITLE_Y, main_menu_titles[last_menu_title], COLOUR_WHITE);
        menu_title_height = 24;
        break;
    case TITLE_TO_LINES:
        if (menu_transition_step < CHANGE_STEPS - 1) {
            menu_transition_step++;
        } else {
            menu_transition = SHOW_LINES;
        }
        line = last_menu_title * LINE_HEIGHT * title_return_step / 16;
        DrawMenuTextLow(LINES_X, line + TITLE_Y, main_menu_titles[last_menu_title], COLOUR_WHITE);
        menu_title_height = title_return_step * 108 / 16 + 24;
        title_return_step++;
        break;
    }
    if (main_menu_state == IS_OPEN) {
        CLIP_TO(part, picture, 282, top + 8, 86, menu_title_height - 6);
    }
    SHOW_WINDOW(window, 278, top + 5, 86, menu_title_height);
    if (menu_transition != SHOW_TITLE && menu_transition != SHOW_LINES) {
        s32 shade;

        shade = 255 - menu_transition_step * 16;
        SHADE_SCREEN(shade);
    }
    USE_PAGE(part, 255, 255, FONT_PAGE(2));
    CLIP_TO(part, menu_picture, 0, 5, 364, 219);
}

/*
 * @routine main 8002368C OpenMainMenu
 * WHAT IT DOES: Sets up the three cursors of the main menu.
 * HOW: One for the ten lines, two for the three members. Each goes round at its ends.
 * Entry: nothing. Exit: nothing.
 */
void OpenMainMenu(void)
{
    main_menu_cursor = IN_LINES;
    MenuCursorInit(&main_menu_cursors[IN_LINES], 0, 0, 1, 10, 0, 0, 1, 10, 0, 0, 0, 1, 0);
    MenuCursorInit(&main_menu_cursors[IN_MEMBERS], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    MenuCursorInit(&main_menu_cursors[IN_ORDER], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
}

/*
 * @routine main 80023788 GetHours
 * WHAT IT DOES: Gives the hours of a time.
 * HOW: Tens and ones are divided out one after the other. The time stops at 99:59:59.
 * Entry: the time in seconds. Exit: the hours.
 */
s32 GetHours(s32 time)
{
    s32 hours;

    if (time > MOST_SECONDS) {
        time = MOST_SECONDS;
    }
    hours = time / seconds_in_ten_hours;
    hours *= 10;
    time %= seconds_in_ten_hours;
    hours += time / seconds_in_hour;
    return hours;
}

/*
 * @routine main 8002382C GetMinutes
 * WHAT IT DOES: Gives the minutes of a time.
 * HOW: Takes the hours away and divides out tens and ones.
 * Entry: the time in seconds. Exit: the minutes, 0 to 59.
 */
s32 GetMinutes(s32 time)
{
    s32 minutes;

    if (time > MOST_SECONDS) {
        time = MOST_SECONDS;
    }
    time %= seconds_in_ten_hours;
    time %= seconds_in_hour;
    minutes = time / seconds_in_ten_minutes;
    minutes *= 10;
    time %= seconds_in_ten_minutes;
    minutes += time / seconds_in_minute;
    return minutes;
}

/*
 * @routine main 80023940 GetClockSeconds
 * WHAT IT DOES: Gives the seconds of a time.
 * HOW: Takes hours and minutes away and divides out tens and ones.
 * Entry: the time in seconds. Exit: the seconds, 0 to 59.
 */
s32 GetClockSeconds(s32 time)
{
    s32 seconds;

    if (time > MOST_SECONDS) {
        time = MOST_SECONDS;
    }
    time %= seconds_in_ten_hours;
    time %= seconds_in_hour;
    time %= seconds_in_ten_minutes;
    time %= seconds_in_minute;
    seconds = time / seconds_in_ten;
    seconds *= 10;
    time %= seconds_in_ten;
    seconds += time / seconds_in_one;
    return seconds;
}

/*
 * @routine main 80023AC4 CloseMainMenu
 * WHAT IT DOES: Starts to close the main menu.
 * HOW: Sets its state. The windows leave in the next pictures.
 * Entry: nothing. Exit: nothing.
 */
void CloseMainMenu(void)
{
    main_menu_state = CLOSES;
}

/*
 * @routine main 80023AD4 RunMainMenuScreen
 * WHAT IT DOES: The main menu's screen: moves its cursors, opens the menus, changes the order of the party
 * and draws the members, the time, the gil and the place.
 * HOW: Some lines open their screen at once, others ask for a member first. In the order, choosing the same
 * member twice changes the row, and two different ones change places: their places in the party, their
 * records for battle, their palettes and their portraits in video memory. Picked places blink. The windows
 * slide in when the menu opens and out when it closes. In the Japanese release the words beside the time, the
 * gil and the gauges are in small signs, and no colon stands between minutes and seconds.
 * Entry: the number of the picture. Exit: nothing.
 */
void RunMainMenuScreen(s32 frame)
{
    RECT window;
    RECT part;
    Member kept;
    s32 x;
    s32 y;
    s32 i;

    if (party_limits_stale) {
        UpdatePartyLimits();
    }
    visible_menu_items = savedGame.visibleItemsLow;
    visible_menu_items |= savedGame.visibleItemsHigh << 8;
    locked_menu_items = savedGame.lockedItemsLow;
    locked_menu_items |= savedGame.lockedItemsHigh << 8;
    if (savedGame.equipmentLockFlags & 1) {
        locked_menu_items |= LINES_WITHOUT_ORDER;
    }
    if (GetMenuTransition() == SHOW_LINES && main_menu_state == IS_OPEN) {
        MenuCursorMove(&main_menu_cursors[main_menu_cursor]);
        switch (main_menu_cursor) {
        case IN_LINES:
            if ((menu_pad_pressed & BUTTON_CIRCLE) && (visible_menu_items >> main_menu_cursors[IN_LINES].row & 1)
                && !(locked_menu_items >> main_menu_cursors[IN_LINES].row & 1)) {
                if (main_menu_cursors[IN_LINES].row == LINE_ORDER) {
                    main_menu_cursor = IN_ORDER;
                    order_member_picked = 0;
                } else {
                    SoundPlayInMenu(SOUND_CURSOR);
                    switch (main_menu_line_kinds[main_menu_cursors[IN_LINES].row]) {
                    case DOES_NOTHING:
                        break;
                    case OPENS_SCREEN:
                        StartMenuTransition(LINES_TO_TITLE, main_menu_line_screens[main_menu_cursors[IN_LINES].row]);
                        SetMenuScreen(main_menu_line_screens[main_menu_cursors[IN_LINES].row]);
                        if (main_menu_cursors[IN_LINES].row == LINE_SAVE) {
                            SoundPlayInMenu(SOUND_SAVE_MENU);
                        }
                        break;
                    case ASKS_MEMBER:
                        main_menu_cursor = IN_MEMBERS;
                        break;
                    }
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                SoundPlayInMenu(SOUND_BACK);
                menu_slide_speed = 3;
                main_menu_state = CLOSES;
            }
            break;
        case IN_MEMBERS:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (savedGame.partyMembers[main_menu_cursors[IN_MEMBERS].row] == NOBODY) {
                    SoundPlayInMenu(SOUND_WRONG);
                } else {
                    SoundPlayInMenu(SOUND_CURSOR);
                    StartMenuTransition(LINES_TO_TITLE, main_menu_line_screens[main_menu_cursors[IN_LINES].row]);
                    SetMenuScreen(main_menu_line_screens[main_menu_cursors[IN_LINES].row]);
                    menu_member = main_menu_cursors[IN_MEMBERS].row;
                    main_menu_cursor = IN_LINES;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                SoundPlayInMenu(SOUND_BACK);
                main_menu_cursor = IN_LINES;
            }
            break;
        case IN_ORDER:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (!order_member_picked) {
                    SoundPlayInMenu(SOUND_CURSOR);
                    order_member_picked++;
                    order_picked_member = main_menu_cursors[IN_ORDER].row;
                } else {
                    order_member_picked = 0;
                    if (order_picked_member == main_menu_cursors[IN_ORDER].row) {
                        if (savedGame.partyMembers[order_picked_member] != NOBODY) {
                            character_records[characterRecordNumbers[savedGame.partyMembers[order_picked_member]]].row ^= 1;
                            SoundPlayInMenu(SOUND_CURSOR);
                        }
                    } else {
                        u8 character;

                        SoundPlayInMenu(SOUND_CURSOR);
                        character = savedGame.partyMembers[order_picked_member];
                        savedGame.partyMembers[order_picked_member] = savedGame.partyMembers[main_menu_cursors[IN_ORDER].row];
                        savedGame.partyMembers[main_menu_cursors[IN_ORDER].row] = character;
                        kept = memberBattleRecords[main_menu_cursors[IN_ORDER].row];
                        memberBattleRecords[main_menu_cursors[IN_ORDER].row] = memberBattleRecords[order_picked_member];
                        memberBattleRecords[order_picked_member] = kept;
                        SET_RECT(part, PALETTE_X, main_menu_cursors[IN_ORDER].row + PALETTE_Y, 256, 1);
                        StoreImage(&part, party_palettes[order_picked_member]);
                        SET_RECT(part, PALETTE_X, order_picked_member + PALETTE_Y, 256, 1);
                        StoreImage(&part, party_palettes[main_menu_cursors[IN_ORDER].row]);
                        SET_RECT(part, PORTRAIT_X, order_picked_member * PORTRAIT_HEIGHT + PORTRAIT_Y, PORTRAIT_WIDTH,
                                 PORTRAIT_HEIGHT);
                        MoveImage(&part, SPARE_X, SPARE_Y);
                        DrawSync(0);
                        SET_RECT(part, PORTRAIT_X, main_menu_cursors[IN_ORDER].row * PORTRAIT_HEIGHT + PORTRAIT_Y,
                                 PORTRAIT_WIDTH, PORTRAIT_HEIGHT);
                        MoveImage(&part, PORTRAIT_X, order_picked_member * PORTRAIT_HEIGHT + PORTRAIT_Y);
                        DrawSync(0);
                        SET_RECT(part, SPARE_X, SPARE_Y, PORTRAIT_WIDTH, PORTRAIT_HEIGHT);
                        MoveImage(&part, PORTRAIT_X, main_menu_cursors[IN_ORDER].row * PORTRAIT_HEIGHT + PORTRAIT_Y);
                        DrawSync(0);
                        PartyPalettesLoad(party_palettes[0]);
                        DrawSync(0);
                    }
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                SoundPlayInMenu(SOUND_BACK);
                if (order_member_picked) {
                    order_member_picked--;
                } else {
                    main_menu_cursor = IN_LINES;
                }
            }
            break;
        }
    }
    if (GetMenuTransition() == SHOW_LINES && main_menu_state == IS_OPEN) {
        switch (main_menu_cursor) {
        case IN_LINES:
            DrawWindowHand(267, main_menu_cursors[IN_LINES].row * LINE_HEIGHT + 13);
            break;
        case IN_ORDER:
            if ((frame & 2) && order_member_picked) {
                DrawWindowHand(-4, order_picked_member * MEMBER_HEIGHT + 43);
            }
        case IN_MEMBERS:
            if (frame & 2) {
                DrawWindowHand(267, main_menu_cursors[IN_LINES].row * LINE_HEIGHT + 13);
            }
            DrawWindowHand(0, main_menu_cursors[main_menu_cursor].row * MEMBER_HEIGHT + 47);
            break;
        }
    }
    CLIP_TO(part, menu_picture, 0, 5, 364, 219);
    DrawMenuTitleLow(menu_picture);
    y = 284 - menu_slide * 84 / 20;
    DrawMenuTextLow(192, y + 6, mapName, COLOUR_WHITE);
    SHOW_WINDOW(window, 184, y, 180, 24);
    x = 462 - menu_slide * 184 / 20;
#ifndef JAPAN
    DrawMenuTextLow(x + 4, 170, time_and_gil_labels[0], COLOUR_WHITE);
    DrawMenuTextLow(x + 5, 184, time_and_gil_labels[1], COLOUR_WHITE);
#endif
    DrawNumberLow(x + 31, 172, GetHours(play_seconds), 2, COLOUR_WHITE);
    DrawMenuSignLow(x + 44, 173, 213, game_time_fraction > 0x7FFF ? COLOUR_GREY : COLOUR_WHITE);
    DrawNumberZerosLow(x + 50, 172, GetMinutes(play_seconds), 2, COLOUR_WHITE);
#ifndef JAPAN
    DrawMenuSignLow(x + 62, 173, 213, COLOUR_WHITE);
#endif
    DrawNumberZerosLow(x + 67, 172, GetClockSeconds(play_seconds), 2, COLOUR_WHITE);
#ifdef JAPAN
    DrawMenuSignsLow(x + 4, 172, time_and_gil_labels[0], COLOUR_WHITE);
#endif
    DrawNumberLow(x + 11, 186, party_gil[0], 10, COLOUR_WHITE);
#ifdef JAPAN
    DrawMenuSignsLow(x + 5, 186, time_and_gil_labels[1], COLOUR_WHITE);
#endif
    USE_PAGE(part, 256, 256, FONT_PAGE(3));
    SHOW_WINDOW(window, x, 164, 86, 36);
    x = menu_slide * 184 / 20 - 184;
    y = 17;
    for (i = 0; i < PARTY_SIZE; i++) {
        if (party_members[i] != NOBODY) {
            u8 character;
            s32 back;
            s32 top;
            s32 r;
            s32 g;
            s32 b;

            character = characterRecordNumbers[party_members[i]];
            top = i * MEMBER_HEIGHT + 18;
            back = (!(character_records[character].row & 1)) * 24;
            DrawMemberSummaryLow(x + 102, top + 13, i);
            DrawPartyPortraitLow(x + back + 22, top + 11, 48, 48, 0, i * 48 + 56, 48, 48, i + 13, 0);
            DrawShadedBarLow(x + 203, top + 28, character_records[character].levelProgress, 6, 128, 32, 32);
            if (character_records[character].limitGauge == FULL_GAUGE) {
                r = limit_gauge_colours[frame >> 1 & 7][0];
                g = limit_gauge_colours[frame >> 1 & 7][1];
                b = limit_gauge_colours[frame >> 1 & 7][2];
            } else if (character_records[character].statusFlags & SADNESS) {
                r = limit_gauge_colours[0][0];
                g = limit_gauge_colours[0][1];
                b = limit_gauge_colours[0][2];
            } else if (character_records[character].statusFlags & FURY) {
                r = limit_gauge_colours[2][0];
                g = limit_gauge_colours[2][1];
                b = limit_gauge_colours[2][2];
            } else {
                r = 128;
                g = 32;
                b = 80;
            }
            DrawShadedBarLow(x + 203, top + 49, character_records[character].limitGauge * 61 / 256, 6, r, g, b);
            DrawMenuSpriteLow(x + 202, top + 27, 136, 8, 64, 8, 7, 0);
            DrawMenuSpriteLow(x + 202, top + 48, 136, 8, 64, 8, 7, 0);
#ifdef JAPAN
            DrawMenuSignsLow(x + 186, top + 19, next_and_limit_labels[0], COLOUR_WHITE);
            DrawMenuSignsLow(x + 186, top + 40, next_and_limit_labels[1], COLOUR_WHITE);
#endif
            DrawNumberLow(x + 250, top + LIMIT_LEVEL_TOP, character_records[characterRecordNumbers[party_members[i]]].limitLevel, 1, COLOUR_WHITE);
            USE_PAGE(part, 256, 256, PORTRAIT_PAGE);
#ifndef JAPAN
            DrawMenuTextLow(x + 186, top + 16, next_and_limit_labels[0], COLOUR_WHITE);
            DrawMenuTextLow(x + 186, top + 37, next_and_limit_labels[1], COLOUR_WHITE);
#endif
        }
    }
    SHOW_WINDOW(window, x, y, 300, 190);
    switch (main_menu_state) {
    case OPENS:
        menu_slide += menu_slide_speed;
        if (menu_slide < SLIDE_END) {
            menu_slide = SLIDE_END;
            main_menu_state = IS_OPEN;
        }
        break;
    case CLOSES:
        menu_slide += menu_slide_speed;
        if (menu_slide > SLIDE_OUT) {
            main_menu_state = IS_CLOSED;
        }
        break;
    }
}

/*
 * @routine main 80024A04 MainMenuShowLastPicture
 * WHAT IT DOES: Leaves the menu with the second picture drawn and the first one shown.
 * HOW: Gives the chip the records of the two.
 * Entry: nothing. Exit: nothing.
 */
void MainMenuShowLastPicture(void)
{
    PutDispEnv(&menu_display_envs[0]);
    PutDrawEnv(&menu_draw_envs[1]);
}

/*
 * @routine main 80024A3C RunMainMenu
 * WHAT IT DOES: Runs the main menu and all menus below it until it is closed.
 * HOW: Works out the values of the party, keeps the palettes of video memory and gives them back at the
 * end. Each picture runs the routine of the screen that is open, or of the last one while the change to the
 * next has not come to its middle. With a message the menu opens for a special case, and a text blinks.
 * Entry: a message, or nothing. Exit: 0.
 */
s32 RunMainMenu(u8 *message)
{
    RECT part;
    u8 palettes[0x700];
    RECT window;
    RECT unused[2];                     /* the frame has room for them, nothing uses it */
    u16 i;
    s32 frame;
    s32 way;

    menu_transition = SHOW_LINES;
    main_menu_state = OPENS;
    last_menu_title = 0;
    menu_title = 0;
    last_menu_screen = 0;
    menu_screen = 0;
    menu_draw_flag = 0;
    if (message == 0) {
        SetMenuMessagePlace(0, 0, 0);
        button_script_running = 0;
    } else {
        StartMenuTutorial(message);
        button_script_running = 1;
    }
    i = visible_menu_items_low[0];                  /* the lines that are there; 4 is the materia menu */
    if (i & 4) {
        materia_menu_visible = 1;
    } else {
        materia_menu_visible = 0;
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        if (party_members[i] != NOBODY) {
            ComputeMemberStats(i);
            UpdateCharacterStats(i);
            UpdatePartyWideBonuses();
        }
    }
    MenuPicturesSetUp(menu_draw_envs, menu_display_envs);
    frame = 0;
    menu_slide = SLIDE_OUT;
    menu_slide_speed = -3;
    PartyPalettesStore(palettes);
    PartyPalettesLoad(party_palettes[0]);
    main_menu_state = OPENS;
    OpenMainMenu();
    menu_picture = 0;
    do {
        PadUpdateMenus();
        PacketPlaceSet(window_packet_buffers[menu_picture]);
        menu_picture_draw_list = main_menu_draw_lists[menu_picture];
        ClearOTag(menu_picture_draw_list, 20);
        DrawListSet(menu_picture_draw_list);
        if (button_script_running && main_menu_state != IS_CLOSED && (frame & 16)) {
            DrawMenuTextLow(40, 206, main_menu_message, 4);
            SHOW_WINDOW(window, 32, 200, GetTextWidthLow(main_menu_message) + 16, 24);
        }
        DrawMenuMessageLow();
        way = GetMenuTransition();
        if (way == LINES_TO_TITLE || way == TITLE_TO_TITLE || way == TITLE_DARKER) {
            (menu_screen_runs)[last_menu_screen](frame);
        } else {
            (menu_screen_runs)[menu_screen](frame);
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&menu_display_envs[menu_picture]);
        PutDrawEnv(&menu_draw_envs[menu_picture]);
        DrawOTag(menu_picture_draw_list);
        frame++;
        menu_picture ^= 1;
    } while (main_menu_state != IS_CLOSED);
    PartyPalettesLoad(palettes);
    MainMenuShowLastPicture();
    button_script_running = 0;
    VSync(4);
    return 0;
}

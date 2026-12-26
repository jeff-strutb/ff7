/* menus.cpp: the menus that fill the screen, the shops, names, saved games, the title, by touch (touch.h).
 *
 * An entry is touched where it is drawn, so each list has its place here: the game draws its hand by formulas in
 * src/menu, and the places are theirs. A finger moves the list's own cursor and its lifting presses the button
 * that chooses, in the same look, so all that follows is the game's. What the game has a button without a picture for
 * is a control named by what it does, and is there only while it does something.
 *
 * The state is that at the end of the last frame. Where a finger may leave a list for another one that is to be
 * seen too, the step is changed here as the game's own button for it would. */
#include <math.h>
#include <string.h>

#include "game.h"
#include "host.h"
#include "touch.h"

void ChoosePlayerButtons(int own);

/* a list's place: its first entry that is seen, and the way to the next ones */
struct lies { float x, y, w, h, dx, dy; };

static int s_ready;                              /* the entry chosen by a tap, where a second tap does it */

/* ---- fingers and controls ------------------------------------------------------------------------------- */

/* What is live now. When that changes, the fingers that are down count for nothing any more, and a list
 * that was still rolling stands. */
static void live(int screen, int step)
{
    static int s_live = -1;
    static touch_list nowhere = { -9999, -9999, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 };
    touch_finger *f;
    int i, now = screen * 1000 + step;
    if (now == s_live)
        return;
    s_live = now;
    s_ready = -1;
    for (i = 0; (f = touch_on_picture(i)) != 0; i++)
        if (!f->fresh) {
            f->taken = 0;
            f->moved = 1;
            f->x0 = f->x;
            f->y0 = f->y;
        }
    for (i = 0; i < 80; i++)
        touch_list_run(&nowhere);
}

/* a control that presses its button once, however long the finger stays */
static int once(const char *text, unsigned bits)
{
    offer(text, 0);
    if (touch_control(text) != 2)
        return 0;
    if (bits)
        touch_press(bits);
    return 1;
}
static int once_above(const char *text, unsigned bits)
{
    offer_above(text, 0);
    if (touch_control(text) != 2)
        return 0;
    if (bits)
        touch_press(bits);
    return 1;
}
static int back(unsigned bits)
{
    offer_back(0);
    if (touch_control("Back") != 2)
        return 0;
    if (bits)
        touch_press(bits);
    return 1;
}

static int tap(void)
{
    float x, y;
    return touch_tap(&x, &y);
}

/* a stroke to the side that began on no list: -1 to the left, 1 to the right */
static int stroke(void)
{
    static int s_done = -1;
    touch_finger *f;
    for (int i = 0; (f = touch_on_picture(i)) != 0; i++) {
        float dx = f->x - f->x0, dy = f->y - f->y0;
        if (f->fresh && f->id == s_done)
            s_done = -1;
        if (f->taken || f->id == s_done || fabsf(dx) < 60 || fabsf(dx) < fabsf(dy) * 2)
            continue;
        s_done = f->id;
        return dx < 0 ? -1 : 1;
    }
    return 0;
}

/* the finger that is on a list */
static touch_finger *holder(void)
{
    touch_finger *f;
    for (int i = 0; (f = touch_on_picture(i)) != 0; i++)
        if (f->taken == 1)
            return f;
    return 0;
}

/* ---- lists --------------------------------------------------------------------------------------------------- */
static MenuCursor *nth(const void *first, int n) { return (MenuCursor *)((char *)first + n * 56); }

/* a finger has just landed there */
static int lands(const lies &p, int columns, int rows)
{
    touch_finger *f;
    for (int i = 0; (f = touch_on_picture(i)) != 0; i++)
        if (f->fresh && f->x0 >= p.x && f->x0 < p.x + p.dx * (float)(columns - 1) + p.w &&
            f->y0 >= p.y && f->y0 < p.y + p.dy * (float)(rows - 1) + p.h)
            return 1;
    return 0;
}
static int lands(const lies &p, MenuCursor *c) { return lands(p, c->visibleColumns, c->visibleRows); }

/* Entries that do not scroll. `skips` tells which ones the cursor passes over. 1: one was chosen. */
static int pick(int *column, int *row, int columns, int rows, const lies &p, int (*skips)(int column, int row) = 0)
{
    int none = 0, got;
    if (!column)
        column = &none;
    touch_list l = { p.x, p.y, p.w, p.h, p.dx, p.dy, columns, rows, 0, 0, *column, *row };
    got = touch_list_run(&l);
    if (l.column != *column || l.row != *row) {
        if (skips && skips(l.column, l.row))
            return 0;
        *column = l.column;
        *row = l.row;
        PlaySoundEffect(1);
    } else if (skips && skips(*column, *row))
        return 0;
    return got == 2;
}

/* the entries of one of the game's cursors */
static int run(MenuCursor *c, const lies &p)
{
    int got;
    if (c->scrollState && touch_on_picture(0)) { /* the step it is doing ends now */
        if (c->scrollState == 2)
            c->firstRow++;
        c->scrollState = c->rowStep = 0;
    }
    touch_list l = { p.x, p.y, p.w, p.h, p.dx, p.dy, c->visibleColumns, c->visibleRows, c->firstRow, c->totalRows, c->column, c->row };
    if (l.total <= l.rows)
        l.total = 0;
    got = touch_list_run(&l);
    if (c->scrollState)
        return 0;
    if (l.column != c->column || l.row != c->row)
        PlaySoundEffect(1);
    c->column = l.column;
    c->row = l.row;
    c->firstRow = l.first;
    return got == 2;
}

/* the same, and what was chosen is what the game's button chooses */
static void choose(MenuCursor *c, const lies &p)
{
    if (run(c, p))
        touch_press(ACT_OK);
}

/* Where choosing does the thing at once, as buying: the first tap only shows the entry. */
static int twice(MenuCursor *c, const lies &p)
{
    int at;
    if (!run(c, p))
        return 0;
    at = (c->firstRow + c->row) * c->visibleColumns + c->column;
    if (at == s_ready)
        return 1;
    s_ready = at;
    return 0;
}

/* ---- the party ------------------------------------------------------------------------------------------------ */

/* The member's name as a control's words, between spaces, so that no name is one of the other controls. */
static void name_of(int member, char *to, const char *without)
{
    const u8 *name = (const u8 *)characterRecords + characterRecordNumbers[partyMembers[member]] * 132 + 16;
    int i, n = 0;
    to[n++] = ' ';
    for (i = 0; i < 12 && name[i] != 255; i++) {
        if (name[i] > 94) {                      /* not one of the plain letters */
            strcpy(to, without);
            return;
        }
        to[n++] = (char)(name[i] + 32);
    }
    to[n++] = ' ';
    to[n] = 0;
}

/* the screens of one member: the others, by name, and by a stroke to the side */
static void members(int now)
{
    static char before[20], after[20];
    int next = now, last = now, way;
    if ((unsigned)now > 2)
        return;
    do
        next = (next + 1) % 3;
    while (partyMembers[next] == 255 && next != now);
    if (next == now)
        return;
    do
        last = (last + 2) % 3;
    while (partyMembers[last] == 255);
    name_of(next, after, "Next");
    if (last != next) {
        name_of(last, before, "Previous");
        if (!strcmp(before, after))
            strcat(before, " ");
        once_above(before, ACT_PAGE_UP);
        if (partyMembers[last] < 11)
            offer_sign(before, SIGN_FACE + partyMembers[last]);
    }
    once_above(after, ACT_PAGE_DOWN);
    if (partyMembers[next] < 11)
        offer_sign(after, SIGN_FACE + partyMembers[next]);
    way = stroke();
    if (way)
        touch_press(way < 0 ? ACT_PAGE_DOWN : ACT_PAGE_UP);
}

/* ---- the main menu ------------------------------------------------------------------------------------------------ */
enum { NO_SCREEN, MAIN, ITEM, MAGIC, MATERIA, EXCHANGE, EQUIP, STATUS, LIMIT, CONFIG, PHS, SAVE, LOAD, NAME, SHOP, SPOILS,
       MESSAGE, QUIT, TUTORIAL };

static int main_skips(int, int row) { return !(shownMenuChoices & 1 << row); }

static void main_menu(void)
{
    static const lies choices = { 480, 11, 160, 26, 0, 26 }, party = { 0, 36, 470, 120, 0, 120 };
    MenuCursor *c = nth(mainMenuCursors, 0);
    if (mainMenuCursorNumber && lands(choices, c)) {
        orderPickMade = 0;
        mainMenuCursorNumber = 0;
    }
    live(MAIN, mainMenuCursorNumber);
    if (mainMenuCursorNumber)
        choose(nth(mainMenuCursors, mainMenuCursorNumber), party);
    else if (pick(0, &c->row, 1, c->visibleRows, choices, main_skips))
        touch_press(ACT_OK);
    back(ACT_CANCEL);
}

static void item_menu(void)
{
    static const lies top = { 45, 4, 93, 43, 93, 0 }, list = { 305, 100, 310, 37, 0, 37 }, target = { 0, 102, 300, 120, 0, 120 },
                      keys = { 10, 112, 300, 36, 293, 36 }, orders = { 220, 32, 145, 26, 0, 26 };
    MenuCursor *first = nth(&itemChoiceColumn, 0);
    int s = itemMenuState;
    if (itemPanelSlide)
        return live(NO_SCREEN, 0);
    if ((s == 1 || s == 3 || s == 5) && lands(top, first)) {
        itemPicked = 0;
        s = 0;
    } else if ((s == 0 || s == 2) && lands(list, nth(first, 1)))
        s = 1;
    itemMenuState = s;
    live(ITEM, s);
    if (s == 3)
        run(nth(first, 3), keys);                /* they are only read */
    else
        choose(nth(first, s), s == 0 ? top : s == 2 ? target : s == 4 ? orders : list);
    back(ACT_CANCEL);
}

static int magic_skips(int, int row) { return row > 0 && !(ownedMagicKinds & row); }

static void magic_menu(void)
{
    static const lies kinds = { 476, 46, 164, 34, 0, 34 }, target = { 167, 66, 293, 120, 0, 120 },
                      spells = { 20, 214, 168, 36, 168, 36 }, others = { 10, 214, 300, 36, 310, 36 };
    MenuCursor *c = nth(magicKindCursor, magicMenuState);
    const MagicScreenEntry *spell;
    live(MAGIC, magicMenuState);
    switch (magicMenuState) {
    case 0:
        if (pick(0, &c->row, 1, c->visibleRows, kinds, magic_skips))
            touch_press(ACT_OK);
        members(magicMember);
        break;
    case 1:
        choose(c, target);
        spell = (const MagicScreenEntry *)(memberMagicLists + magicMember * 0x440) + magicSpellColumn + (magicSpellRow + magicSpellFirstRow) * 3;
        if (spell->allCount)
            once(magicOnAll ? "One" : "All", ACT_PAGE_DOWN);
        break;
    case 2:
        choose(c, spells);
        break;
    default:
        run(c, others);                          /* they are only read */
    }
    back(ACT_CANCEL);
}

static void equip_menu(void)
{
    static const lies kinds = { 207, 5, 266, 36, 0, 36 }, list = { 393, 185, 225, 36, 0, 36 };
    const SavedCharacter *who = &characterRecords[characterRecordNumbers[partyMembers[equipMember]]];
    if (equipMenuState == 1 && lands(kinds, 1, 3))
        equipMenuState = 0;
    live(EQUIP, equipMenuState);
    if (equipMenuState) {
        choose(nth(equipCursors, 1), list);
        back(ACT_CANCEL);
        return;
    }
    choose(nth(equipCursors, 0), kinds);
    if (equipKindRow == 2 && who->accessory != 255 && !(equipmentLockFlags & 1))
        once("Take off", ACT_MENU);
    if (materiaScreenAlwaysOpen || materiaMenuVisible)
        once("Materia", ACT_SWITCH);
    members(equipMember);
    back(ACT_CANCEL);
}

static void status_menu(void)
{
    live(STATUS, 0);
    if (!once("More", ACT_OK) && tap())
        touch_press(ACT_OK);
    members(statusMember);
    back(ACT_CANCEL);
}

static void limit_menu(void)
{
    static const lies top = { 325, 66, 80, 40, 80, 0 }, levels = { 20, 185, 290, 132, 292, 137 }, answer = { 240, 153, 230, 45, 0, 45 };
    MenuCursor *first = nth(&limitSetColumn, 0);
    int s = limitMenuState;
    if (s != 4 && s != 1 && lands(top, 2, 1))
        s = 1;
    lies one = { 20 + 292 * (float)limitLookColumn, 210 + 137 * (float)limitLookRow, 290, 34, 0, 34 };
    if (s == 3 && lands(levels, 2, 2) && !lands(one, 1, 3))
        s = 2;
    limitMenuState = s;
    live(LIMIT, s);
    if (s == 3)
        run(nth(first, 3), one);                 /* they are only read */
    else
        choose(nth(first, s), s == 1 ? top : s == 4 ? answer : levels);
    if (s == 1)
        members(limitMember);
    back(ACT_CANCEL);
}

/* ---- the options ---------------------------------------------------------------------------------------------------- */

/* Where a finger is on one of n bars, the first of which begins at x, y; 0 to 1 along its w. */
static int bar(int n, float x, float y, float w, float dy, float *part)
{
    touch_finger *f;
    for (int i = 0; (f = touch_on_picture(i)) != 0; i++) {
        int row = (int)floorf((f->y0 - y) / dy);
        if (f->x0 < x - 16 || f->x0 > x + w + 16 || row < 0 || row >= n || (f->taken != 3 && !f->fresh))
            continue;
        f->taken = 3;
        *part = fminf(fmaxf((f->x - x) / w, 0), 1);
        return row;
    }
    return -1;
}

static int option(int shift) { return optionFlags >> shift & 7; }
static void set_option(int shift, int mask, int value)
{
    PlaySoundEffect(1);
    optionFlags = (u16)((optionFlags & ~(mask << shift)) | value << shift);
}

/* A line of the options was tapped at x: the value that stands there. */
static void config_value(int row, float x)
{
    int second = x >= 350;
    switch (row) {
    case 0:
    case 1:
        touch_press(ACT_OK);
        break;
    case 2:
        if (x < 250)
            break;
        if ((option(2) & 3) != second) {
            set_option(2, 3, second);
            ChoosePlayerButtons(second);
        }
        if (second)
            touch_press(ACT_OK);                 /* the page where they are changed */
        break;
    case 3:
        if (x >= 250)
            set_option(4, 3, second);
        break;
    case 4:
        if (x >= 250)
            set_option(6, 3, x < 340 ? 0 : x < 505 ? 1 : 2);
        break;
    case 8:
        if (x >= 250)
            set_option(8, 3, second);
        break;
    case 9:
        if (x >= 250)
            set_option(10, 7, option(10) > 4 ? 0 : option(10) + 1);
    }
}

static void config_menu(void)
{
    static const lies corners = { 264, 58, 51, 27, 51, 27 }, cells = { 160, 123, 190, 24, 200, 24 };
    touch_finger *f;
    float part;
    int row;
    live(CONFIG, configMenuState * 10 + (configMenuState == 3 && bindingState));
    switch (configMenuState) {
    case 0:
        row = bar(3, 300, 267, 255, 40, &part);
        if (row >= 0) {
            u8 *speed[3] = { &battleSpeed, &battleMessageSpeed, &fieldMessageSpeed };
            configMenuRow = row + 5;
            *speed[row] = (u8)(part * 255 + 0.5f);
        }
        for (int i = 0; (f = touch_on_picture(i)) != 0; i++) {
            if (f->taken == 3 || (!f->fresh && !f->taken) || f->x < 0 || f->x > 640 || f->y < 56 || f->y > 474)
                continue;
            f->taken = 1;
            row = f->y < 107 ? 0 : (int)((f->y - 107) / 40) + 1;
            row = row > 9 ? 9 : row;
            if (row != configMenuRow) {
                configMenuRow = row;
                PlaySoundEffect(1);
            }
            if (f->lifted && f->ticks < 36)
                config_value(row, f->x);
        }
        break;
    case 1:                                      /* the four corners */
        if (pick(&colourCornerColumn, &colourCornerRow, 2, 2, corners))
            touch_press(ACT_OK);
        break;
    case 2:                                      /* the bars of one */
        if (colourPickerState == 1) {
            row = bar(3, 360, 120, 255, 26, &part);
            if (row >= 0) {
                WindowColour *w = &editedWindowColours[colourCornerRow + colourCornerColumn * 2];
                colourSliderRow = row;
                (row == 0 ? w->red : row == 1 ? w->green : w->blue) = (u8)(part * 255 + 0.5f);
            }
            if (lands(corners, 2, 2))            /* another corner, with the bars open */
                pick(&colourCornerColumn, &colourCornerRow, 2, 2, corners);
        }
        break;
    case 3:
        if (!bindingState)
            choose(nth(&bindingCursorColumn, 0), cells);
        else if (back(0)) {                      /* it waits for a key: there may be none */
            bindingState = 0;
            PlaySoundEffect(4);
            return;
        }
        break;
    case 10:
        row = bar(2, 360, 122, 200, 38, &part);
        if (row >= 0) {
            int volume = (int)(part * 100 + 0.5f);
            configVolumeRow = row;
            if (row) {
                configEffectsVolume = volume;
                SetEffectsMasterVolume(volume);
            } else if (musicVolumeSupported) {
                configMusicVolume = volume;
                SetWaveMusicMasterVolume(volume);
                SetMidiMasterVolume((u32)volume);
            }
            if (row && (f = touch_on_picture(0)) != 0 && f->lifted)
                PlaySoundEffect(1);              /* how loud that is */
        }
    }
    if (configMenuState != 3 || !bindingState)
        back(ACT_CANCEL);
}

/* ---- materia ---------------------------------------------------------------------------------------------------------------- */
static int command_skips(int column, int row) { return shownMemberCommands[column * 4 + row].cursorSkips; }

/* the materia in a slot of a character's weapon or armour, -1 for none and for no slot */
static int in_slot(int character, int row, int column)
{
    const SavedCharacter *who = &characterRecords[character];
    const char *slots = row ? (const char *)&armorTable[0].materiaSlots + who->armor * 36 : (const char *)&weaponTable[0].materiaSlots + who->weapon * 44;
    return slots[column] ? ((const int *)(row ? &who->armorMateria : &who->weaponMateria))[column] : -1;
}

static void exchange(void)
{
    static const lies stock = { 385, 104, 230, 36, 0, 36 };
    int seen = exchangeCharacterCount > 4 ? 4 : exchangeCharacterCount, got;
    lies all = { 0, 103, 370, 94, 0, 94 };
    touch_finger *f;
    if (exchangeScrollState) {                   /* the step it is doing ends now */
        if (exchangeScrollState == 1)
            exchangeFirstCharacter++;
        exchangeScrollState = exchangeScrollStep = 0;
    }
    if (exchangePart == 1 && lands(all, 1, seen))
        exchangePart = 0;
    else if (exchangePart != 1 && lands(stock, 1, 10) && !(exchangePicked && exchangePickedPart == 2))
        exchangePart = 1;
    live(EXCHANGE, exchangePart == 1);
    if (exchangePart == 1) {
        if (run(nth(exchangeStockCursor, 0), stock) && exchangePicked)
            touch_press(ACT_OK);
    } else {
        touch_list l = { all.x, all.y, all.w, all.h, 0, all.dy, 1, seen, exchangeFirstCharacter,
                         exchangeCharacterCount > seen ? exchangeCharacterCount : 0, 0, exchangeCharacterRow };
        got = touch_list_run(&l);
        exchangeFirstCharacter = l.first;
        f = holder();
        if (f) {
            /* a character's name, "Wpn." or "Arm." with all that is in it, or one slot */
            float y = f->y - all.y - (float)l.row * all.dy;
            int column = (int)floorf((f->x - 110) / 28), gear = y < 29 ? 0 : y < 54 ? 1 : 2, whole = f->x < 106 || !gear;
            if (exchangePicked) {
                whole = exchangePickedPart == 2;
                if (whole && !exchangePickedRow)
                    gear = 0;
                else if (!gear)
                    gear = 1;
            }
            column = column < 0 ? 0 : column > 7 ? 7 : column;
            if (exchangeCharacterRow != l.row || exchangePart != (whole ? 2 : 0) ||
                (whole ? exchangeGearRow != gear : exchangeSlotRow != gear - 1 || exchangeSlotColumn != column))
                PlaySoundEffect(1);
            exchangeCharacterRow = l.row;
            exchangePart = whole ? 2 : 0;
            if (whole)
                exchangeGearRow = gear;
            else {
                exchangeSlotRow = gear - 1;
                exchangeSlotColumn = column;
            }
            if (got == 2)
                touch_press(ACT_OK);
        }
        if (!exchangePart && in_slot(exchangeCharacters[exchangeFirstCharacter + exchangeCharacterRow], exchangeSlotRow, exchangeSlotColumn) != -1)
            once("Take off", ACT_MENU);
    }
    back(ACT_CANCEL);
}

static void materia_menu(void)
{
    static const lies labels = { 240, 43, 108, 50, 0, 51 }, slots = { 351, 43, 28, 50, 28, 51 }, stock = { 385, 204, 230, 26, 0, 26 },
                      commands = { 50, 219, 76, 26, 76, 26 }, spells = { 52, 345, 130, 34, 130, 34 }, summons = { 52, 345, 400, 34, 0, 34 },
                      skills = { 52, 345, 200, 34, 200, 34 }, orders = { 247, 37, 120, 26, 0, 26 }, answer = { 160, 45, 280, 45, 0, 45 };
    MenuCursor *first = nth(materiaCursors, 0), *c;
    int s = materiaMenuState, locked = equipmentLockFlags & 1, kind;
    if (materiaExchangeOpen)
        return exchange();
    /* the labels, the slots and what they opened can all be seen: a finger goes from one to the other */
    if (s != 9 && s != 10 && s != 8) {
        if (lands(labels, 1, 2))
            s = 0;
        else if (lands(slots, 8, 2)) {
            if (s >= 4)
                materiaCursorRows[0].row = 0;
            s = 1;
        } else if (s >= 5 && s <= 7 && lands(commands, nth(&materiaCommandColumn, 0)))
            s = 4;
        else if (s == 0 && !touch_on_picture(0)) {
            materiaSlotRow = materiaCursorRows[0].row;
            s = 1;
        }
    }
    materiaMenuState = s;
    live(MATERIA, s);
    switch (s) {
    case 0:
        choose(first, labels);
        break;
    case 1:
        c = (MenuCursor *)&materiaCursorRows[0].nextColumn;
        if (pick(&c->column, &c->row, 8, 2, slots))
            touch_press(ACT_OK);
        break;
    case 4:
        c = nth(&materiaCommandColumn, 0);
        if (pick(&c->column, &c->row, c->visibleColumns, 4, commands, command_skips)) {
            kind = shownMemberCommands[c->column * 4 + c->row].listKind;
            if (kind == 1 || kind == 2 || kind == 4 || kind == 8 || kind == 9)
                touch_press(ACT_OK);
        }
        break;
    case 5:
        run(nth(&materiaSpellColumn, 0), spells);          /* these are only read */
        break;
    case 6:
        run(nth(&materiaSummonColumn, 0), summons);
        break;
    case 7:
        run(nth(&materiaSkillColumn, 0), skills);
        break;
    case 11:
        return;
    default:
        choose(nth(first, s), s == 8 ? orders : s == 10 ? answer : stock);
    }
    if ((s == 1 || s == 3) && !locked) {
        if (in_slot(materiaRecordNumber, materiaSlotRow, materiaCursorRows[0].nextColumn) != -1 && once("Take off", ACT_MENU))
            materiaMenuState = 1;
    }
    if (s == 1)
        once("Equip", ACT_SWITCH);
    if (s == 0 || s == 1 || s == 8)
        members(materiaMember);
    back(ACT_CANCEL);
}

/* ---- the party's change, saved games -------------------------------------------------------------------------------- */
static void phs_menu(void)
{
    static const lies party = { 0, 51, 307, 137, 0, 137 }, reserve = { 347, 171, 77, 99, 77, 99 };
    if (phsArea == 2) {                          /* what one character can do */
        live(PHS, 2);
        if (tap())
            touch_press(ACT_OK);
        back(ACT_CANCEL);
        return;
    }
    if (lands(party, 1, 3))
        phsArea = 0;
    else if (lands(reserve, 3, 3))
        phsArea = 1;
    live(PHS, phsArea);
    if (phsArea ? pick(&phsReserveColumn, &phsReserveRow, 3, 3, reserve) : pick(0, &phsMemberRow, 1, 3, party))
        touch_press(ACT_OK);
    if (phsFromField) {
        if (IsPhsPartyComplete())
            once("Done", ACT_START);
        if (phsPickMade)
            back(ACT_CANCEL);
    } else if (phsPickMade || IsPhsPartyComplete())
        back(ACT_CANCEL);
}

/* the ten files, two lines close to each other; the three places of a file; Yes and No */
static const lies files = { 82, 197, 94, 45, 94, 45 }, places = { 0, 51, 640, 137, 0, 137 }, save_answer = { 190, 207, 260, 45, 0, 45 };

static void save_menu(void)
{
    live(SAVE, saveScreenStep);
    switch (saveScreenStep) {
    case 0:
        choose(nth(&saveFileColumn, 0), files);
        break;
    case 1:
        choose(nth(savePlaceCursor, 0), places);
        break;
    case 7:
        choose(nth(saveAnswerCursor, 0), save_answer);
        break;
    default:
        return;
    }
    back(ACT_CANCEL);
}

static int start_skips(int, int row) { return row && !anySaveFileExists; }

static void load_menu(void)
{
    static const lies start = { 210, 170, 210, 45, 0, 45 };
    live(LOAD, loadStep);
    switch (loadStep) {
    case 7:
        if (pick(0, &startChoiceRow, 1, 2, start, start_skips))
            touch_press(ACT_OK);
        return;
    case 0:
        choose(nth(&loadFileCursor, 0), files);
        break;
    case 1:
        choose(nth(loadPlaceCursor, 0), places);
        break;
    default:
        return;
    }
    back(ACT_CANCEL);
}

/* ---- names ----------------------------------------------------------------------------------------------------------------- */
static int s_keyboard, s_typed_end;              /* the phone's own is shown; its return was pressed */

static void keyboard(int on)
{
    if (on || s_keyboard)
        host_text(on);
    s_keyboard = on;
}

static void name_menu(void)
{
    static const lies letters = { 73, 203, 33, 34, 33, 34 }, choices = { 470, 322, 170, 34, 0, 34 }, line = { 150, 77, 250, 80, 0, 0 };
    MenuCursor *c;
    if (lands(letters, 10, 7))
        nameCursorNumber = 0;
    else if (lands(choices, 1, 4))
        nameCursorNumber = 1;
    live(NAME, nameCursorNumber);
    c = nth(&nameCursors[0].column, nameCursorNumber);
    if (nameCursorNumber ? pick(0, &c->row, 1, 4, choices) : pick(&c->column, &c->row, 10, 7, letters))
        touch_press(ACT_OK);
    if (s_typed_end) {
        nameCursorNumber = 1;
        nameCursors[1].row = 2;
        touch_press(ACT_OK);
    }
    s_typed_end = 0;
    if (once_above("Keyboard", 0) || lands(line, 1, 1))
        keyboard(1);
}

/* A character typed on the phone's keyboard: 8 takes one away, 13 ends the name, 0 the keyboard was put away. */
extern "C" void touch_typed(int ch)
{
    u8 letter[2];
    s8 plain[2] = { (s8)ch, 0 };
    if (!ch)
        s_keyboard = 0;
    if (!nameScreenOpen || nameScreenState != 1)
        return;
    if (ch == 8) {
        DeleteNameLetter();
        PlaySoundEffect(4);
    } else if (ch == 13)
        s_typed_end = 1;
    else if (ch >= 32 && ch < 256 && ch != 127) {
        if (ch < 127)
            letter[0] = (u8)(ch - 32);
        else
            EncodeMenuText(letter, plain);
        if (letter[0] || ch == 32) {
            AddNameLetter(letter[0]);
            PlaySoundEffect(1);
        }
    }
}

/* ---- shops -------------------------------------------------------------------------------------------------------------------- */

/* How many: held, the signs go on as the game's own arrows do. More and less are apart, so that neither
 * comes to lie where the other one was when that has reached its end. */
static void amount(int most)
{
    once("OK", ACT_OK);
    if (shopAmount < most)
        offer("+", ACT_RIGHT);
    if (shopAmount + 10 < most)
        offer("+10", ACT_UP);
    if (shopAmount > 1)
        offer_above("-", ACT_LEFT);
    if (shopAmount > 10)
        offer_above("-10", ACT_DOWN);
}

static void shop_menu(void)
{
    static const lies top = { 243, 48, 51, 54, 51, 0 }, kinds = { 235, 104, 80, 50, 80, 0 }, goods = { 0, 104, 440, 36, 0, 36 },
                      items = { 10, 113, 290, 36, 290, 36 }, materia = { 385, 204, 230, 26, 0, 26 };
    MenuCursor *c;
    const char *ware;
    int number, most;
    u32 price;
    if (shopStep == 6 && lands(top, 3, 1)) {
        shopStep = 0;
        menuClearsScreen = 1;
    }
    live(SHOP, shopStep);
    c = nth(&shopTopCursor, shopStep);
    ware = (const char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4;
    number = *(const int *)(ware + 4);
    switch (shopStep) {
    case 0:
        choose(c, top);
        break;
    case 6:
        choose(c, kinds);
        break;
    case 1:
        if (*(const s16 *)ware != 1) {
            choose(c, goods);
            break;
        }
        if (twice(c, goods))
            touch_press(ACT_OK);
        ware = (const char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4;
        if (*(const s16 *)ware == 1 && shopPriceTable[(ware[4] & 0xff) + 384] <= partyGil && IsMateriaPlaceFree())
            once("Buy", ACT_OK);
        break;
    case 2:
        choose(c, items);
        break;
    case 3:
        if (twice(c, materia)) {
            touch_press(ACT_OK);
            s_ready = -1;
        }
        if (materiaStock[sellMateriaRow + sellMateriaFirstRow] != (u32)-1 && once("Sell", ACT_OK))
            s_ready = -1;
        break;
    case 4:
        price = shopPriceTable[number];
        most = GetShopBuyLimit();
        if (price && (u32)most > partyGil / price)
            most = (int)(partyGil / price);
        amount(most);
        break;
    case 5:
        if (shopSellSlide)
            return;
        amount(itemStock[(sellItemRow + sellItemFirstRow) * 2 + sellItemCursor] >> 9);
    }
    back(ACT_CANCEL);
}

/* ---- after a battle --------------------------------------------------------------------------------------------------------- */
static void results(void)
{
    touch_finger *f;
    if (battleResultStep != 2 || !spoilsHaveItems) {
        live(SPOILS, 0);
        if (tap())
            touch_press(ACT_OK);
        return;
    }
    live(SPOILS, 1);
    if (spoilsFade)
        return;
    for (int i = 0; (f = touch_on_picture(i)) != 0; i++) {
        /* take everything, the four items, the end */
        int at = f->y < 110 ? -1 : f->y < 160 ? 0 : f->y < 428 ? 1 + (int)((f->y - 160) / 67) : 5;
        if (!f->fresh && !f->taken)
            continue;
        f->taken = 1;
        if (at < 0 || (at > 0 && at < 5 && wonItems[at - 1].item == -1))
            continue;
        if (spoilsChoice != at)
            PlaySoundEffect(1);
        spoilsChoice = at;
        if (f->lifted)
            touch_press(ACT_OK);
    }
}

/* ---- the parts ----------------------------------------------------------------------------------------------------------------- */
static void main_menu_screens(void)
{
    static const struct { int (*is)(int routine); void (*look)(void); } screen[] = {
#define SCREEN(routine, look) { [](int r) -> int { return r == REF(routine); }, look }
        SCREEN(RunItemMenu, item_menu), SCREEN(RunMagicMenu, magic_menu), SCREEN(RunMateriaMenu, materia_menu),
        SCREEN(RunEquipMenu, equip_menu), SCREEN(UpdateStatusScreen, status_menu), SCREEN(RunLimitMenu, limit_menu),
        SCREEN(RunConfigMenu, config_menu), SCREEN(StepPhsScreen, phs_menu), SCREEN(StepSaveScreen, save_menu),
#undef SCREEN
    };
    int now = GetMenuTransition();
    if (now == 1 && mainMenuState == 1)
        return main_menu();
    if (now)
        return live(NO_SCREEN, 0);
    for (auto &s : screen)
        if (s.is(menuScreenRoutines[currentMenuScreen]))
            return s.look();
    live(NO_SCREEN, 0);
}

void touch_menus(void)
{
    static const lies yes_no = { 190, 270, 140, 60, 140, 0 };
    int request = currentGameMode == 5 ? fieldRequest : currentGameMode == 3 ? 9 : currentGameMode == 20 ? 20 : 0, line = 0;
    if (request != 6 || nameScreenState != 1)
        keyboard(0);
    if (quitQuestionOpen == 1 && !quitIsAnswered) {
        live(QUIT, 0);
        if (pick(&quitChoosesNo, &line, 2, 1, yes_no))
            touch_press(ACT_OK);
        return;
    }
    if (menuTutorialRuns) {                      /* it shows itself; only its messages wait */
        live(TUTORIAL, 0);
        if (tap() && menuMessageState == 2 && menuMessageTime < 20)
            menuMessageState = 3;
        return;
    }
    if (screenChangeStep == 4)
        return results();
    if (IsMenuMessageOpen()) {
        live(MESSAGE, 0);
        if (tap() && menuMessageState == 2)
            menuMessageState = 3;                /* as the button does */
        return;
    }
    switch (request) {
    case 6:
        if (nameScreenOpen && nameScreenState == 1)
            return name_menu();
        break;
    case 7:
        if (phsScreenState == 1)
            return phs_menu();
        break;
    case 8:
        if (shopFadeState == 1)
            return shop_menu();
        break;
    case 9:
        return main_menu_screens();
    case 14:
        if (saveScreenFade == 1)
            return save_menu();
        break;
    case 20:
        if (loadFadeState == 1)
            return load_menu();
    }
    live(NO_SCREEN, 0);
}

/* The films, the names and the pictures before the title go on by any button. Nothing does so in the roll at the
 * end. */
void touch_title(void)
{
    GraphicsState *g = GetGraphicsState();
    live(NO_SCREEN, 1);
    if (g->runMode == REF(RunCredits) && creditsPart)
        return;
    if (tap())
        touch_press(ACT_OK);
}

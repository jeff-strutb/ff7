/* The files of saved games on the memory cards: finding, reading and writing them. */
#include "save_menu.h"

#define EVENT_CARD 0xF4000001           /* the card's own events */
#define EVENT_CARD_DRIVER 0xF0000011    /* those of the driver below */
#define EVENT_DONE 0x4
#define EVENT_FAILED 0x8000
#define EVENT_MISSING 0x100
#define EVENT_NEW 0x2000
#define EVENT_KEPT 0x2000               /* the mode: the event is asked for, nothing is called */
#define CARD_EVENTS 8

#define READ_TRIES 30
#define LIST_READ_BYTES 640             /* the header and the preview lie in these */
#ifdef JAPAN
#define DIGIT_0 0x66                    /* place of the letter 0 in shift_jis_letters */
#else
#define DIGIT_0 0x20
#endif
#define TITLE_HOURS 22                  /* places in a file's title */
#define TITLE_MINUTES 28

/*
 * @routine savemenu 801D1950 ComputeSaveChecksum
 * WHAT IT DOES: Works out the checksum of a saved game.
 * HOW: A 16 bit CRC with the polynomial 0x1021, bit by bit. At the end all bits are turned over.
 * Entry: the count of bytes and where they begin. Exit: the checksum.
 */
u16 ComputeSaveChecksum(u16 bytes, u8 *from)
{
    u16 bit;
    u16 i;
    u16 sum;

    sum = 0xFFFF;
    for (i = 0; i < bytes; i++) {
        sum ^= from[i] << 8;
        for (bit = 0; bit < 8; bit++) {
            if (sum & 0x8000) {
                sum = sum << 1 ^ 0x1021;
            } else {
                sum <<= 1;
            }
        }
    }
    return ~sum;
}

/*
 * @routine savemenu 801D19C4 PrepareMemoryCards
 * WHAT IT DOES: Makes the memory cards ready.
 * HOW: The first time it opens eight events, four of the card and four of its driver, and starts the
 *      card's program of the console. Each time it forgets what it knew of the two cards.
 * Entry: nothing. Exit: card_events the events, card_events_open set once they are open.
 */
void PrepareMemoryCards(void)
{
    s32 i;

    if (card_events_open == 0) {
        EnterCriticalSection();
        card_events[0] = OpenEvent(EVENT_CARD, EVENT_DONE, EVENT_KEPT, NULL);
        card_events[1] = OpenEvent(EVENT_CARD, EVENT_FAILED, EVENT_KEPT, NULL);
        card_events[2] = OpenEvent(EVENT_CARD, EVENT_MISSING, EVENT_KEPT, NULL);
        card_events[3] = OpenEvent(EVENT_CARD, EVENT_NEW, EVENT_KEPT, NULL);
        card_events[4] = OpenEvent(EVENT_CARD_DRIVER, EVENT_DONE, EVENT_KEPT, NULL);
        card_events[5] = OpenEvent(EVENT_CARD_DRIVER, EVENT_FAILED, EVENT_KEPT, NULL);
        card_events[6] = OpenEvent(EVENT_CARD_DRIVER, EVENT_MISSING, EVENT_KEPT, NULL);
        card_events[7] = OpenEvent(EVENT_CARD_DRIVER, EVENT_NEW, EVENT_KEPT, NULL);
        InitCARD(1);
        StartCARD();
        ChangeClearPAD(0);
        _bu_init();
        _card_auto(0);
        for (i = 0; i < CARD_EVENTS; i++) {
            EnableEvent(card_events[i]);
        }
        ExitCriticalSection();
        card_events_open = 1;
    }
    for (i = 0; i < SAVE_SLOTS; i++) {
        card_states[i].present = 0;
        card_states[i].failed = 0;
        card_states[i].notFormatted = 0;
    }
}

/*
 * @routine savemenu 801D1BA4 CloseMemoryCards
 * WHAT IT DOES: Nothing. It is called when the screen closes.
 * HOW: It is empty. The events stay open for the next time.
 * Entry: nothing. Exit: nothing.
 */
void CloseMemoryCards(void)
{
}

/*
 * @routine savemenu 801D1BAC TestCardEvent
 * WHAT IT DOES: Asks if one of the card's events has come.
 * HOW: It asks Sony's library. Nothing calls it.
 * Entry: a number that is not used, and the event's. Exit: 1 if it has come.
 */
s32 TestCardEvent(s32 unused, s32 event)
{
    return TestEvent(card_events[event]);
}

/*
 * @routine savemenu 801D1BE0 AreFileNamesEqual
 * WHAT IT DOES: Tells whether two names of files are the same.
 * HOW: It compares letter by letter until both have ended.
 * Entry: the two names, ended with 0. Exit: 1 if they are the same, else 0.
 */
s32 AreFileNamesEqual(u8 *name, u8 *other)
{
    do {
        if (*name++ != *other++) {
            return 0;
        }
    } while (*name != 0 || *other != 0);
    return 1;
}

/*
 * @routine savemenu 801D1C2C FindSaveFiles
 * WHAT IT DOES: Finds which of the fifteen files lie on a card.
 * HOW: It asks for the first file up to a hundred times. Then it goes through all files of the card and
 *      compares each name with the fifteen. The Japanese release also knows the fifteen names of the
 *      first one.
 * Entry: the slot, 0 or 1. Exit: one bit for each file that is there; in the Japanese release two, as
 *        used_save_files has them.
 */
#ifdef JAPAN
u32 FindSaveFiles(s32 slot)
#else
u16 FindSaveFiles(s32 slot)
#endif
{
    CardFile file;
    CardFile *found;
    s32 files;
    s32 i;

    files = 0;
    for (i = 0; i < 100; i++) {
        if (slot != 0) {
            found = firstfile("bu10:*", &file);
        } else {
            found = firstfile("bu00:*", &file);
        }
        if (found != NULL) {
            break;
        }
    }
    if (found != NULL) {
        do {
            for (i = 0; i < SAVE_FILES; i++) {
#ifdef JAPAN
                if (AreFileNamesEqual(found->name, first_release_file_names[i])) {
                    files |= FIRST_RELEASE_FILE << i * 2;
                } else if (AreFileNamesEqual(found->name, save_file_names[i])) {
                    files |= OWN_FILE << i * 2;
                }
#else
                if (AreFileNamesEqual(found->name, save_file_names[i])) {
                    files |= 1 << i;
                }
#endif
            }
            found = nextfile(found);
        } while (found != NULL);
    } else {
        files = 0;
    }
    return files;
}

/*
 * @routine savemenu 801D1D1C GetSavePreview
 * WHAT IT DOES: Gives the preview of one file of the list.
 * HOW: The previews lie one after the other.
 * Entry: the file's number, 0 to 14. Exit: where its preview is.
 */
SavePreview *GetSavePreview(s32 number)
{
    return &save_previews[number];
}

/*
 * @routine savemenu 801D1D40 ReadSavePreview
 * WHAT IT DOES: Reads the preview of one file.
 * HOW: It reads the beginning of the file, with up to thirty tries. A read that stops early makes the
 *      next one shorter; the next one still begins at the same place of the buffer. In the Japanese
 *      release used_save_files tells which of the two names the file has.
 * Entry: the file's number, with FILE_IN_SLOT_2 for the second card.
 * Exit: 0 done, 1 the file cannot be opened, 2 it cannot be read.
 */
s32 ReadSavePreview(s32 file)
{
    CardFile unused;
    u8 path[32];
    s32 handle;
    s32 tries;
    s32 count;
#ifdef JAPAN
    s32 number;
    u8 release;
#endif

    save_bytes_left = LIST_READ_BYTES;
#ifdef JAPAN
    number = file & FILE_NUMBER;
    release = used_save_files >> number * 2 & (FIRST_RELEASE_FILE | OWN_FILE);
    if (file & FILE_IN_SLOT_2) {
        if (release == FIRST_RELEASE_FILE) {
            sprintf(path, "bu10:%s", first_release_file_names[number]);
        } else {
            sprintf(path, "bu10:%s", save_file_names[number]);
        }
    } else {
        if (release == FIRST_RELEASE_FILE) {
            sprintf(path, "bu00:%s", first_release_file_names[number]);
        } else {
            sprintf(path, "bu00:%s", save_file_names[number]);
        }
    }
#else
    if (file & FILE_IN_SLOT_2) {
        sprintf(path, "bu10:%s", save_file_names[file & FILE_NUMBER]);
    } else {
        sprintf(path, "bu00:%s", save_file_names[file & FILE_NUMBER]);
    }
#endif
    handle = open(path, OPEN_READ);
    if (handle == NO_FILE) {
        return 1;
    }
    tries = READ_TRIES;
    while (1) {
        count = read(handle, save_buffer, save_bytes_left);
        if (count == save_bytes_left) {
            break;
        }
        tries--;
        if (count != -1) {
            save_bytes_left -= count;
        }
        if (tries == 0) {
            close(handle);
            return 2;
        }
    }
    close(handle);
    memcpy(&save_previews[file & FILE_NUMBER], &save_buffer[FILE_HEADER_BYTES], sizeof(SavePreview));
    return 0;
}

/*
 * @routine savemenu 801D1F40 ReadSaveFile
 * WHAT IT DOES: Loads a saved game.
 * HOW: It reads the whole file and copies the game out of it. The windows take the colours of that game.
 *      The tries are counted up from thirty instead of down, so it goes on until the read succeeds. The
 *      Japanese release also loads the files of the first one, as ReadSavePreview does.
 * Entry: the file's number, with FILE_IN_SLOT_2 for the second card.
 * Exit: 0 done, 1 the file cannot be opened, 2 it cannot be read.
 */
s16 ReadSaveFile(s32 file)
{
    CardFile unused;
    u8 path[32];
    s32 handle;
    s32 tries;
    s32 count;
#ifdef JAPAN
    s32 number;
    u8 release;
#endif

    save_bytes_left = FILE_BYTES;
#ifdef JAPAN
    number = file & FILE_NUMBER;
    release = used_save_files >> number * 2 & (FIRST_RELEASE_FILE | OWN_FILE);
    if (file & FILE_IN_SLOT_2) {
        if (release == FIRST_RELEASE_FILE) {
            sprintf(path, "bu10:%s", first_release_file_names[number]);
        } else {
            sprintf(path, "bu10:%s", save_file_names[number]);
        }
    } else {
        if (release == FIRST_RELEASE_FILE) {
            sprintf(path, "bu00:%s", first_release_file_names[number]);
        } else {
            sprintf(path, "bu00:%s", save_file_names[number]);
        }
    }
#else
    if (file & FILE_IN_SLOT_2) {
        sprintf(path, "bu10:%s", save_file_names[file & FILE_NUMBER]);
    } else {
        sprintf(path, "bu00:%s", save_file_names[file & FILE_NUMBER]);
    }
#endif
    handle = open(path, OPEN_READ);
    if (handle == NO_FILE) {
        return 1;
    }
    tries = READ_TRIES;
    while (1) {
        count = read(handle, save_buffer, save_bytes_left);
        if (count != save_bytes_left) {
            tries++;
            if (count != -1) {
                save_bytes_left -= count;
            }
            if (tries == 0) {
                close(handle);
                return 2;
            }
        } else {
            close(handle);
            break;
        }
    }
    memcpy(&savedGame, &save_buffer[FILE_HEADER_BYTES], sizeof(SaveData));
    for (count = 0; count < COLOUR_BYTES; count++) {
        window_colours[count] = PREVIEW_COLOURS[count];
    }
    return 0;
}

/*
 * @routine savemenu 801D2150 IsRareShiftJisByte
 * WHAT IT DOES: Tells whether a byte begins one of the rarer letters of Shift-JIS.
 * HOW: It looks for 0x99 to 0x9F and 0xE1 to 0xFC. Nothing calls it.
 * Entry: the byte. Exit: 1 if it does, else 0.
 */
s32 IsRareShiftJisByte(u8 letter)
{
    if ((letter >= 0x99 && letter <= 0x9F) || (letter >= 0xE1 && letter <= 0xFC)) {
        return 1;
    }
    return 0;
}

/*
 * @routine savemenu 801D2184 IsShiftJisLeadByte
 * WHAT IT DOES: Tells whether a byte begins a letter of two bytes in Shift-JIS.
 * HOW: It looks for 0x81 to 0x9F and 0xE0 to 0xFC. Nothing calls it.
 * Entry: the byte. Exit: 1 if it does, else 0.
 */
s32 IsShiftJisLeadByte(u8 letter)
{
    if ((letter >= 0x81 && letter <= 0x9F) || (letter >= 0xE0 && letter <= 0xFC)) {
        return 1;
    }
    return 0;
}

/*
 * @routine savemenu 801D21B8 CopySaveTitle
 * WHAT IT DOES: Copies the title of a file.
 * HOW: All 64 bytes, one by one. The Japanese release copies letter by letter, one or two bytes each, and
 *      ends after the closing 0.
 * Entry: where it goes and the title. Exit: nothing.
 */
void CopySaveTitle(u8 *to, u8 *from)
{
#ifdef JAPAN
    while (1) {
        if (IsShiftJisLeadByte(*from)) {
            *to++ = *from++;
            *to = *from;
        } else {
            *to = *from;
        }
        to++;
        if (*from == 0) {
            break;
        }
        from++;
    }
#else
    s32 i;

    for (i = 0; i < FILE_TITLE_BYTES; i++) {
        *to++ = *from++;
    }
#endif
}

/*
 * @routine savemenu 801D21E0 SetSavedTextLimit
 * WHAT IT DOES: Sets how many letters the next names may have.
 * HOW: CopySavedText looks at the number.
 * Entry: the count. Exit: save_text_length.
 */
void SetSavedTextLimit(s32 letters)
{
    save_text_length = letters;
}

/*
 * @routine savemenu 801D21F0 CopySavedText
 * WHAT IT DOES: Copies a name.
 * HOW: It ends after the closing 255 or after as many letters as SetSavedTextLimit has set.
 * Entry: where it goes and the name. Exit: nothing.
 */
void CopySavedText(u8 *to, u8 *from)
{
    s32 i;

    for (i = 0; i < save_text_length; i++) {
        *to = *from;
        if (*from == 255) {
            break;
        }
        to++;
        from++;
    }
}

/*
 * @routine savemenu 801D224C FillSavePreview
 * WHAT IT DOES: Writes the preview at the head of the saved game.
 * HOW: Name, level, HP and MP are those of the first member of the party that is there. The rest is the
 *      party, the colours of the windows, the gil, the time and the name of the place.
 * Entry: nothing. Exit: the first 0x54 bytes of savedGame.
 */
void FillSavePreview(void)
{
    s32 i;
    s32 number;

    for (i = 0; i < PARTY_SIZE; i++) {
        PREVIEW_PARTY[i] = savedGame.partyMembers[i];
    }
    SetSavedTextLimit(PREVIEW_NAME_BYTES);
    for (i = 0; i < PARTY_SIZE; i++) {
        number = savedGame.partyMembers[i];
        if (number != NOBODY) {
            CopySavedText(PREVIEW_NAME, savedGame.characterRecords[number].name);
            PREVIEW_LEVEL = savedGame.characterRecords[number].level;
            PREVIEW.hp = memberBattleRecords[i].hp;
            PREVIEW.maxHp = memberBattleRecords[i].maxHp;
            PREVIEW.mp = memberBattleRecords[i].mp;
            PREVIEW.maxMp = memberBattleRecords[i].maxMp;
            break;
        }
    }
    for (i = 0; i < COLOUR_BYTES; i++) {
        PREVIEW_COLOURS[i] = window_colours[i];
    }
    PREVIEW_GIL = savedGame.partyGil;
    PREVIEW_SECONDS = savedGame.playSeconds;
    SetSavedTextLimit(PREVIEW_PLACE_BYTES);
    CopySavedText(PREVIEW_PLACE, PLACE_NAME);
}

/*
 * @routine savemenu 801D2408 WriteSaveFile
 * WHAT IT DOES: Writes the saved game to a file of a memory card.
 * HOW: It makes the file's head: the title with the hours and minutes played, and the file's picture.
 *      Behind it goes the game with its checksum. The old file is erased, a new one is made, and the
 *      whole block is written with up to thirty tries.
 * Entry: the file's path and its title. The Japanese release is also given the path that the file has in the
 *        first release, and does not use it. Exit: 0 done, 1 no file can be made, 2 it cannot be opened, 3 it
 *        cannot be written.
 */
#ifdef JAPAN
s16 WriteSaveFile(u8 *firstReleasePath, u8 *path, u8 *title)
#else
s16 WriteSaveFile(u8 *path, u8 *title)
#endif
{
    SaveHeader unused;
    s32 handle;
    s32 tries;
    s32 count;
    s32 i;
    u8 number;
    u8 letter;

    FillSavePreview();
    save_bytes_left = FILE_BYTES;
    save_header.magic[0] = 'S';
    save_header.magic[1] = 'C';
    save_header.iconKind = 0x11;
    save_header.blocks = 1;
    CopySaveTitle(save_header.title, title);
#ifndef JAPAN
    for (i = 0; i < 28; i++) {
        save_header.reserved[i] = 0;
    }
#endif

    number = GetHours(PREVIEW_SECONDS);
    letter = number / 10 * 2 + DIGIT_0;
    save_header.title[TITLE_HOURS] = shift_jis_letters[letter];
    save_header.title[TITLE_HOURS + 1] = shift_jis_letters[letter + 1];
    letter = number % 10 * 2 + DIGIT_0;
    save_header.title[TITLE_HOURS + 2] = shift_jis_letters[letter];
    save_header.title[TITLE_HOURS + 3] = shift_jis_letters[letter + 1];

    number = GetMinutes(PREVIEW_SECONDS);
    letter = number / 10 * 2 + DIGIT_0;
    save_header.title[TITLE_MINUTES] = shift_jis_letters[letter];
    save_header.title[TITLE_MINUTES + 1] = shift_jis_letters[letter + 1];
    letter = number % 10 * 2 + DIGIT_0;
    save_header.title[TITLE_MINUTES + 2] = shift_jis_letters[letter];
    save_header.title[TITLE_MINUTES + 3] = shift_jis_letters[letter + 1];

    memcpy(save_header.palette, save_icons[save_file_number].palette, 32);
    memcpy(save_header.pixels, save_icons[save_file_number].pixels, 128);
    memcpy(save_buffer, &save_header, FILE_HEADER_BYTES);
    isBattlePaused = 1;
    PREVIEW_CHECKSUM = ComputeSaveChecksum(CHECKED_BYTES, &PREVIEW_LEVEL);
    memcpy(&save_buffer[FILE_HEADER_BYTES], &savedGame, sizeof(SaveData));
    isBattlePaused = 0;

    for (tries = 0; tries < 10; tries++) {
        handle = open(path, OPEN_READ);
        if (handle != NO_FILE) {
            erase(path);
            close(handle);
            break;
        }
    }
    tries = READ_TRIES;
    while ((handle = open(path, save_header.blocks << 16 | OPEN_CREATE)) == NO_FILE) {
        if (--tries == 0) {
            return 1;
        }
    }
    close(handle);
    tries = READ_TRIES;
    while ((handle = open(path, OPEN_WRITE)) == NO_FILE) {
        if (--tries == 0) {
            return 2;
        }
    }
    tries = READ_TRIES;
    while (1) {
        count = write(handle, save_buffer, save_bytes_left);
        if (count == save_bytes_left) {
            break;
        }
        tries--;
        if (count != -1) {
            save_bytes_left -= count;
        }
        if (tries == 0) {
            close(handle);
            return 3;
        }
    }
    close(handle);
    return 0;
}

/*
 * @routine savemenu 801D2A34 SaveGameToFile
 * WHAT IT DOES: Saves the game to one of the fifteen files.
 * HOW: It makes the path and hands it on with the file's title. If the file is written the list gets the
 *      new preview.
 * Entry: the file's number, with FILE_IN_SLOT_2 for the second card. Exit: what WriteSaveFile gives.
 */
s16 SaveGameToFile(s32 file)
#ifdef JAPAN
{
    u8 firstReleasePath[64];
    u8 path[64];
    s32 number;
    s16 result;

    if (file & FILE_IN_SLOT_2) {
        sprintf(firstReleasePath, "bu10:%s", first_release_file_names[file & FILE_NUMBER]);
        sprintf(path, "bu10:%s", save_file_names[file & FILE_NUMBER]);
    } else {
        sprintf(firstReleasePath, "bu00:%s", first_release_file_names[file & FILE_NUMBER]);
        sprintf(path, "bu00:%s", save_file_names[file & FILE_NUMBER]);
    }
    number = file & FILE_NUMBER;
    save_file_number = number;
    result = WriteSaveFile(firstReleasePath, path, save_file_titles[number]);
    if (result == 0) {
        save_previews[number] = PREVIEW;
    }
    return result;
}
#else
{
    u8 path[64];
    s16 result;

    if (file & FILE_IN_SLOT_2) {
        sprintf(path, "bu10:%s", save_file_names[file & FILE_NUMBER]);
    } else {
        sprintf(path, "bu00:%s", save_file_names[file & FILE_NUMBER]);
    }
    file &= FILE_NUMBER;
    save_file_number = file;
    result = WriteSaveFile(path, save_file_titles[file]);
    if (result == 0) {
        save_previews[file] = PREVIEW;
    }
    return result;
}
#endif

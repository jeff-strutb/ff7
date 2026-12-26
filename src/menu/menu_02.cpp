#include "game.h"

/* WHAT IT DOES: Sets the start values of the twelfth menu screen, whose title is Beginner. No
 *      choice of the menu leads to it.
 * HOW: Fills two cursors with three visible rows each; the second list has nine.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F4470 ff7 OpenBeginnerScreen */
void OpenBeginnerScreen(void)
{
    int unused[8];

    InitMenuCursor((MenuCursor *)beginnerCursor, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    InitMenuCursor((MenuCursor *)beginnerListCursor, 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0, 0);
    beginnerCursorNumber = 0;
}

/* WHAT IT DOES: Runs the unused beginner screen for one frame.
 * HOW: Draws the title, two windows and a hand that moves over three rows. The button that
 *      chooses does nothing; the one that cancels goes back to the main menu. It is drawn only
 *      for the 640 by 480 screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F44D6 ff7 RunBeginnerScreen */
void RunBeginnerScreen(void)
{
    int notUsed[4];
    int i;
    int unused[7];

    DrawMenuTitle(menuTitleNumber);
    switch (beginnerCursorNumber) {
    case 0:
        DrawMenuHand(0, beginnerListTop + beginnerCursorRow * 64 + 32, 0);
    }
    DrawMenuText(16, 11, beginnerTitleText, 7, 0);
    for (i = 0; i < 2; i++) {
        DrawMenuWindow((MenuRects *)((int)beginnerWindows + i * 8), 0.0f);
    }
    MoveMenuCursor((MenuCursor *)(beginnerCursorNumber * 56 + (int)beginnerCursor));
    switch (beginnerCursorNumber) {
    case 0:
        AreButtonsPressed(32);
    }
    if (IsMenuButtonRepeated(64)) {
        StartMenuTransition(5, 0);
        SetMenuScreen(0);
    }
}

/* WHAT IT DOES: Does nothing. It stands behind the two routines of the beginner screen; purpose
 *      not known.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F45B9 ff7 IdleBeginnerScreen */
void IdleBeginnerScreen(void)
{
}

/* WHAT IT DOES: Counts the pieces of materia a character wears.
 * HOW: Looks at the eight slots of the weapon and the eight of the armour. Nothing calls it.
 * Entry: number of the record.
 * Exit: how many. */
/* @implements 0x006F45BE ff7 CountWornMateria */
int CountWornMateria(int record)
{
    int count;
    int slot;

    slot = 0;
    for (count = slot; slot < 8; slot++) {
        if (*(int *)((char *)characterRecords + record * 132 + slot * 4 + 64) != -1) {
            count++;
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (*(int *)((char *)characterRecords + record * 132 + slot * 4 + 96) != -1) {
            count++;
        }
    }
    return count;
}

/* WHAT IT DOES: Puts two bytes together to a number of 16 bits.
 * HOW: The first byte is the lower half.
 * Entry: the two bytes.
 * Exit: the number. */
/* @implements 0x006F4643 ff7 ReadSplitWord */
int ReadSplitWord(SplitWord *source)
{
    return source->lowByte | source->highByte * 256;
}

/* WHAT IT DOES: Writes a number of 16 bits as two bytes.
 * HOW: The first byte is the lower half. Nothing calls it.
 * Entry: place for the two bytes, the number.
 * Exit: nothing. */
/* @implements 0x006F465E ff7 WriteSplitWord */
void WriteSplitWord(SplitWordStore *target, s16 number)
{
    target->lowByte = number & 0xff;
    target->highByte = number >> 8;
}

/* WHAT IT DOES: Lowers the hit points of the first five characters to a part that the field
 *      script has set.
 * HOW: Multiplies the hit points of the record by a number of 16 bits for each character and
 *      divides by 0xFFFF. They never go below 1.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F467E ff7 ScaleHitPoints */
void ScaleHitPoints(void)
{
    int notUsed;
    int record;
    int hpLeft;
    int unused;

    for (record = 0; record < 5; record++) {
        hpLeft = characterRecords[record].hp * ReadSplitWord((SplitWord *)((int)hitPointScales + record * 2)) / 0xffff;
        if (hpLeft < 1) {
            hpLeft = 1;
        }
        characterRecords[record].hp = hpLeft;
    }
}

/* WHAT IT DOES: Finds out whether the party has a whole set of materia, for the trade at the
 *      huge materia.
 * HOW: Sets 0 to 2 are all magic, summon and command materia, each mastered. Set 3 is Bahamut
 *      and Neo Bahamut, which need not be mastered. It stops at the first piece that is
 *      missing.
 * Entry: number of the set.
 * Exit: nothing; a flag for the field script is 1 when the set is whole. */
/* @implements 0x006F46FA ff7 CheckMateriaSet */
void CheckMateriaSet(int setNumber)
{
    int entry;

    materiaSetComplete = 0;
    switch (setNumber) {
    case 0:
        for (entry = 0; entry < 21; entry++) {
            if (!IsMateriaMastered(masterMagicSet[entry])) {
                return;
            }
        }
        break;
    case 1:
        for (entry = 0; entry < 16; entry++) {
            if (!IsMateriaMastered(masterSummonSet[entry])) {
                return;
            }
        }
        break;
    case 2:
        for (entry = 0; entry < 7; entry++) {
            if (!IsMateriaMastered(masterCommandSet[entry])) {
                return;
            }
        }
        break;
    case 3:
        for (entry = 0; entry < 2; entry++) {
            if (!IsMateriaOwned(bahamutZeroSet[entry])) {
                return;
            }
        }
    }
    materiaSetComplete = 1;
}

/* WHAT IT DOES: Tells whether the party has a mastered piece of a kind of materia.
 * HOW: Looks at both sets of eight slots of each character met so far and at the 200 places of
 *      the stock. A mastered piece has 0xFFFFFF ability points.
 * Entry: kind of the materia.
 * Exit: 1 when there is one, else 0. */
/* @implements 0x006F4814 ff7 IsMateriaMastered */
int IsMateriaMastered(int wantedKind)
{
    int kind;
    int slot;
    int character;
    int thisAbility;

    for (character = 0; character < 9; character++) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            thisAbility = (u32)*(int *)((char *)characterRecords + character * 132 + slot * 4 + 64) >> 8;
            kind = *(int *)((char *)characterRecords + character * 132 + slot * 4 + 64) & 0xff;
            if (thisAbility == 0xffffff && kind == wantedKind) {
                return 1;
            }
        }
        for (slot = 0; slot < 8; slot++) {
            thisAbility = (u32)*(int *)((char *)characterRecords + character * 132 + slot * 4 + 96) >> 8;
            kind = *(int *)((char *)characterRecords + character * 132 + slot * 4 + 96) & 0xff;
            if (thisAbility == 0xffffff && kind == wantedKind) {
                return 1;
            }
        }
    }
    for (slot = 0; slot < 200; slot++) {
        thisAbility = materiaStock[slot] >> 8;
        kind = materiaStock[slot] & 0xff;
        if (thisAbility == 0xffffff && kind == wantedKind) {
            return 1;
        }
    }
    return 0;
}

/* WHAT IT DOES: Tells whether the party has a piece of a kind of materia, mastered or not.
 * HOW: Looks at both sets of eight slots of each character met so far and at the 200 places of
 *      the stock.
 * Entry: kind of the materia.
 * Exit: 1 when there is one, else 0. */
/* @implements 0x006F4985 ff7 IsMateriaOwned */
int IsMateriaOwned(int wantedKind)
{
    int kind;
    int slot;
    int character;

    for (character = 0; character < 9; character++) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            kind = *(int *)((char *)characterRecords + character * 132 + slot * 4 + 64) & 0xff;
            if (kind == wantedKind) {
                return 1;
            }
        }
        for (slot = 0; slot < 8; slot++) {
            kind = *(int *)((char *)characterRecords + character * 132 + slot * 4 + 96) & 0xff;
            if (kind == wantedKind) {
                return 1;
            }
        }
    }
    for (slot = 0; slot < 200; slot++) {
        kind = materiaStock[slot] & 0xff;
        if (kind == wantedKind) {
            return 1;
        }
    }
    return 0;
}

/* WHAT IT DOES: Trades a set of mastered materia for the master materia.
 * HOW: Takes one mastered piece of each kind and gives Master Magic (73), Master Summon (90) or
 *      Master Command (48). Set 3 gives Bahamut Zero (88) and takes nothing.
 * Entry: number of the set.
 * Exit: nothing. */
/* @implements 0x006F4A9A ff7 TradeMateriaSet */
void TradeMateriaSet(int setNumber)
{
    int entry;

    switch (setNumber) {
    case 0:
        for (entry = 0; entry < 21; entry++) {
            TakeMasteredMateria(masterMagicSet[entry]);
        }
        AddMateria(73);
        break;
    case 1:
        for (entry = 0; entry < 16; entry++) {
            TakeMasteredMateria(masterSummonSet[entry]);
        }
        AddMateria(90);
        break;
    case 2:
        for (entry = 0; entry < 7; entry++) {
            TakeMasteredMateria(masterCommandSet[entry]);
        }
        AddMateria(48);
        break;
    case 3:
        AddMateria(88);
    }
}

/* WHAT IT DOES: Takes one mastered piece of a kind of materia from the party.
 * HOW: The number of the kind with all bits of the ability points set is what the slot of a
 *      mastered piece holds. Looks through the characters met so far and then the stock, and
 *      empties the first one it finds.
 * Entry: kind of the materia.
 * Exit: always 0. */
/* @implements 0x006F4B83 ff7 TakeMasteredMateria */
int TakeMasteredMateria(int wantedKind)
{
    int slot;
    int character;

    wantedKind |= ~0xff;
    for (character = 0; character < 9; character++) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if (*(int *)((char *)characterRecords + character * 132 + slot * 4 + 64) == wantedKind) {
                *(int *)((char *)characterRecords + character * 132 + slot * 4 + 64) = -1;
                return 0;
            }
        }
        for (slot = 0; slot < 8; slot++) {
            if (*(int *)((char *)characterRecords + character * 132 + slot * 4 + 96) == wantedKind) {
                *(int *)((char *)characterRecords + character * 132 + slot * 4 + 96) = -1;
                return 0;
            }
        }
    }
    for (slot = 0; slot < 200; slot++) {
        if (materiaStock[slot] == wantedKind) {
            materiaStock[slot] = -1;
            return 0;
        }
    }
    return 0;
}

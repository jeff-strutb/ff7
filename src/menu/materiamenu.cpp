#include "game.h"

#pragma pack(push, 1)
/* One command of a character's battle command window. */
struct MenuCommand {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 _01[5];
};

/* One magic, summon or enemy skill entry of a character. */
struct MenuAbility {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 _01[7];
};

/* What a character can do in battle, one record of 0x440 bytes for each member of the party.
 * The abilities are one list: magic from 0, summons from 56, enemy skills from 72. */
struct MateriaMenuCharacter {
    /* 0x000 */ u8 _00[0x4C];
    /* 0x04C */ MenuCommand commands[16];
    /* 0x0AC */ u8 _AC[0x5C];
    /* 0x108 */ MenuAbility abilities[96];
    /* 0x408 */ u8 _408[0x38];
};
#pragma pack(pop)

/* WHAT IT DOES: Does nothing.
 * HOW: The function is empty. The materia menu calls it on the 640 by 480 screen before it
 *      draws the materia in the slot under the cursor.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006FE830 ff7 DoNothingBeforeMateriaInfo */
void DoNothingBeforeMateriaInfo(void)
{
}

/* WHAT IT DOES: Gives the description of a materia or of a command.
 * HOW: Another kind than the two below leaves the result without a value.
 * Entry: 1 for a materia or 0 for a command; number of it.
 * Exit: the text. */
/* @implements 0x006FE835 ff7 GetMateriaHelpText */
GameText *GetMateriaHelpText(int kind, int number)
{
    GameText *text;

    switch (kind) {
    case 1:
        text = GetKernelText(13, number, 0);
        break;
    case 0:
        text = GetKernelText(5, number, 0);
    }
    return text;
}

/* WHAT IT DOES: Draws the battle commands of the member the materia menu shows, on the 640 by
 *      480 screen.
 * HOW: Four commands stand below each other in a column; the window gets wider with the number
 *      of columns. A place with 255 is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006FE87E ff7 DrawMemberCommands */
void DrawMemberCommands(void)
{
    int columnCount;
    int gap;
    int rowIndex;
    int side;
    int windowRect[2];
    CommandWindowMember *record;

    record = (CommandWindowMember *)(materiaMember * 0x440 + (int)memberBattleRecords);
    columnCount = record->commandColumns;
    for (side = 0; side < columnCount; side++) {
        for (rowIndex = 0; rowIndex < 4; rowIndex++) {
            if (*(u8 *)((char *)record + (side * 4 + rowIndex) * 6 + 76) != 255) {
                gap = columnCount > 1 && side > 0 ? 8 : 0;
                DrawMenuText(commandRects->commandX + side * 73 + gap + 10, commandRects->commandY + rowIndex * 26 + 11, (char *)GetKernelText(5, *(u8 *)((char *)record + (side * 4 + rowIndex) * 6 + 76), 8), 7, 0x3dcccccd);
            }
        }
    }
    SetMenuRect((MenuRects *)windowRect, commandRects->commandX, commandRects->commandY, commandWidths[columnCount - 1], commandRects->commandHeight);
    DrawMenuWindow((MenuRects *)windowRect, 0.101f);
}

/* WHAT IT DOES: Draws the battle commands of the member the materia menu shows, on the 320 by
 *      240 screen.
 * HOW: Four commands stand below each other in a column; the window gets wider with the number
 *      of columns. A place with 255 is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006FE9D7 ff7 DrawMemberCommandsLow */
void DrawMemberCommandsLow(void)
{
    int columnCount;
    int gap;
    int rowIndex;
    int side;
    int windowRect[2];
    CommandWindowMemberLow *record;

    record = (CommandWindowMemberLow *)(materiaMember * 0x440 + (int)memberBattleRecords);
    columnCount = record->commandColumns;
    for (side = 0; side < columnCount; side++) {
        for (rowIndex = 0; rowIndex < 4; rowIndex++) {
            if (*(u8 *)((char *)record + (side * 4 + rowIndex) * 6 + 76) != 255) {
                gap = columnCount > 1 && side > 0 ? 8 : 0;
                DrawMenuTextLow(commandRects->commandX + side * 37 + gap + 5, commandRects->commandY + rowIndex * 13 + 6, (char *)GetKernelText(5, *(u8 *)((char *)record + (side * 4 + rowIndex) * 6 + 76), 8), 7, 0x3dcccccd);
            }
        }
    }
    SetMenuRect((MenuRects *)windowRect, commandRects->commandX, commandRects->commandY, commandWidths[columnCount - 1], commandRects->commandHeight);
    DrawMenuWindowLow((MenuRects *)windowRect, 0.101f);
}

/* WHAT IT DOES: Draws the magic of the member the materia menu shows, with the cost of the
 *      spell under the cursor, on the 640 by 480 screen.
 * HOW: Three rows of three spells, one row more while the list moves. A mark stands beside a
 *      spell that a linked materia sends to all or casts four times, but only when flags 4 and
 *      8 of the spell are both set. The scroll bar is filled in as one record.
 * Entry: the attack records, not used.
 * Exit: nothing. */
/* @implements 0x006FEB30 ff7 DrawMemberMagicList */
void DrawMemberMagicList(int attackData)
{
    MagicListEntry *curSpells;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 barSpan[2];
    s16 barLength;
    int shownRows;
    int theRow;
    int column;
    int firstSpell;
    int worksOnAll;
    int rect[2];

    BeginMenuClip(commandRects->listX, commandRects->listY + 6, commandRects->listWidth, commandRects->listHeight - 12);
    scrollBar[0] = 3;
    scrollBar[1] = 18;
    barStart[0] = materiaSpellFirstRow;
    barStart[1] = commandRects->listX + 397;
    barSpan[0] = commandRects->listY + 6;
    barSpan[1] = 17;
    barLength = 108;
    DrawScrollBar((ScrollBar *)scrollBar, 0x3e570a3d);
    curSpells = (MagicListEntry *)(materiaMember * 0x440 + (int)memberMagicLists);
    shownRows = (materiaSpellScrollState != 0) + 3;
    firstSpell = materiaSpellFirstRow * 3;
    for (theRow = 0; theRow < shownRows; theRow++) {
        for (column = 0; column < 3; column++) {
            if (curSpells[column + theRow * 3 + firstSpell].ability != 255) {
                DrawMenuText(commandRects->listX + column * 130 + 35, commandRects->listY + 13 + theRow * 34 + materiaSpellRowStep * 9, (char *)GetKernelText(0, curSpells[column + theRow * 3 + firstSpell].ability, 8), 7, 0x3e570a3d);
            }
        }
    }
    for (theRow = 0; theRow < shownRows; theRow++) {
        for (column = 0; column < 3; column++) {
            if (curSpells[column + firstSpell + theRow * 3].ability != 255) {
                if ((curSpells[column + firstSpell + theRow * 3].allCount || curSpells[column + firstSpell + theRow * 3].quadraCount) && (curSpells[column + firstSpell + theRow * 3].targetFlags & 4 && curSpells[column + firstSpell + theRow * 3].targetFlags & 8)) {
                    worksOnAll = 1;
                } else {
                    worksOnAll = 0;
                }
                if (worksOnAll) {
                    DrawMenuSprite(commandRects->listX + column * 130 + 122, commandRects->listY + 17 + theRow * 34 + materiaSpellRowStep * 9, 128, 8, 8, 8, 2, 0, 0, 0x3e570a3d);
                }
            }
        }
    }
    EndMenuClip();
    column = commandRects->listX + commandRects->listWidth;
    theRow = commandRects->listY;
    DrawAbilityCost(column, theRow, materiaSpellColumn + materiaSpellRow * 3 + materiaSpellFirstRow * 3, materiaMember, 0);
    DrawMenuWindow((MenuRects *)((int)commandRects + 8), 0.21f);
    SetMenuRect((MenuRects *)rect, column, theRow, commandRects->costWidth, commandRects->costHeight);
    DrawMenuWindow((MenuRects *)rect, 0.21f);
}

/* WHAT IT DOES: Draws what a spell, summon or enemy skill costs, the MP the member has and how
 *      often linked materia works on it, on the 640 by 480 screen.
 * HOW: The uses that send it to all or cast it four times are shown as a number, or as the sign
 *      for without end when they are 255. Enemy skills have no such uses.
 * Entry: x, y, place in the list, party place, list: 0 magic, 1 summons, 2 enemy skills.
 * Exit: nothing. */
/* @implements 0x006FEEBC ff7 DrawAbilityCost */
void DrawAbilityCost(int x, int y, int entry, int member, int kind)
{
    AbilityCostEntry *entries;

    x += 20;
    DrawMenuSprite(x + 5, y, 0, 16, 40, 16, 1, 0, 0, 0);
    switch (kind) {
    case 0:
        entries = (AbilityCostEntry *)(member * 0x440 + (int)memberMagicLists);
        if (entries[entry].ability != 255 && entries[entry].allCount) {
            DrawMenuText(x - 8, y + 84, (char *)GetKernelText(5, 14, 8), 7, 0);
        }
        break;
    case 1:
        entries = (AbilityCostEntry *)(member * 0x440 + (int)memberSummonLists);
        break;
    case 2:
        entries = (AbilityCostEntry *)(member * 0x440 + (int)memberEnemySkillLists);
    }
    if (entries[entry].ability != 255) {
        if (kind != 2) {
            if (entries[entry].quadraCount) {
                DrawMenuText(x - 8, y + 60, (char *)GetKernelText(5, 15, 8), 7, 0);
                if (entries[entry].quadraCount != 255) {
                    DrawNumber(x + 32, y + 64, entries[entry].quadraCount, 2, 7, 0);
                } else {
                    DrawMenuSprite(x + 32, y + 64, 144, 96, 16, 8, 6, 0, 0, 0);
                }
                DrawMenuSprite(x + 58, y + 64, 120, 8, 8, 8, 7, 0, 0, 0);
            }
            if (entries[entry].allCount) {
                if (entries[entry].allCount != 255) {
                    DrawNumber(x + 32, y + 90, entries[entry].allCount, 2, 7, 0);
                } else {
                    DrawMenuSprite(x + 32, y + 90, 144, 96, 16, 8, 6, 0, 0, 0);
                }
                DrawMenuSprite(x + 58, y + 90, 120, 8, 8, 8, 7, 0, 0, 0);
            }
        }
        DrawNumber(x, y + 39, entries[entry].mpCost, 3, 7, 0);
    }
    DrawNumber(x + 44, y + 39, memberStats[member].mp, 3, 7, 0);
    DrawMenuSprite(x + 35, y + 39, 216, 0, 4, 8, 1, 0, 0, 0);
}

/* WHAT IT DOES: Draws the magic of the member the materia menu shows, with the cost of the
 *      spell under the cursor, on the 320 by 240 screen.
 * HOW: Three rows of three spells, one row more while the list moves. A mark stands beside a
 *      spell that a linked materia sends to all or casts four times, but only when flags 4 and
 *      8 of the spell are both set. The scroll bar is filled in as one record. The marks move
 *      by 9 pixels for each step of the list, the names by 5, so the two part while the list
 *      moves.
 * Entry: the attack records, not used.
 * Exit: nothing. */
/* @implements 0x006FF19F ff7 DrawMemberMagicListLow */
void DrawMemberMagicListLow(int attackData)
{
    MagicListEntryLow *curSpells;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 barSpan[2];
    s16 barLength;
    int shownRows;
    int theRow;
    int column;
    int firstSpell;
    int worksOnAll;
    int rect[2];

    BeginMenuClipLow(commandRects->listX, commandRects->listY + 3, commandRects->listWidth, commandRects->listHeight - 6);
    scrollBar[0] = 3;
    scrollBar[1] = 18;
    barStart[0] = materiaSpellFirstRow;
    barStart[1] = commandRects->listX + 199;
    barSpan[0] = commandRects->listY + 3;
    barSpan[1] = 9;
    barLength = 54;
    DrawScrollBarLow((ScrollBar *)scrollBar, 0x3e570a3d);
    curSpells = (MagicListEntryLow *)(materiaMember * 0x440 + (int)memberMagicLists);
    shownRows = (materiaSpellScrollState != 0) + 3;
    firstSpell = materiaSpellFirstRow * 3;
    for (theRow = 0; theRow < shownRows; theRow++) {
        for (column = 0; column < 3; column++) {
            if (curSpells[column + theRow * 3 + firstSpell].ability != 255) {
                DrawMenuTextLow(commandRects->listX + column * 65 + 17, commandRects->listY + 7 + theRow * 17 + materiaSpellRowStep * 5, (char *)GetKernelText(0, curSpells[column + theRow * 3 + firstSpell].ability, 8), 7, 0x3e570a3d);
            }
        }
    }
    for (theRow = 0; theRow < shownRows; theRow++) {
        for (column = 0; column < 3; column++) {
            if (curSpells[column + firstSpell + theRow * 3].ability != 255) {
                if ((curSpells[column + firstSpell + theRow * 3].allCount || curSpells[column + firstSpell + theRow * 3].quadraCount) && (curSpells[column + firstSpell + theRow * 3].targetFlags & 4 && curSpells[column + firstSpell + theRow * 3].targetFlags & 8)) {
                    worksOnAll = 1;
                } else {
                    worksOnAll = 0;
                }
                if (worksOnAll) {
                    DrawMenuSpriteLow(commandRects->listX + column * 65 + 61, commandRects->listY + 9 + theRow * 17 + materiaSpellRowStep * 9, 128, 8, 8, 8, 2, 0, 0, 0x3e570a3d);
                }
            }
        }
    }
    EndMenuClipLow();
    column = commandRects->listX + commandRects->listWidth;
    theRow = commandRects->listY;
    DrawAbilityCostLow(column, theRow, materiaSpellColumn + materiaSpellRow * 3 + materiaSpellFirstRow * 3, materiaMember, 0);
    DrawMenuWindowLow((MenuRects *)((int)commandRects + 8), 0.21f);
    SetMenuRect((MenuRects *)rect, column, theRow, commandRects->costWidth, commandRects->costHeight);
    DrawMenuWindowLow((MenuRects *)rect, 0.21f);
}

/* WHAT IT DOES: Draws what a spell, summon or enemy skill costs, the MP the member has and how
 *      often linked materia works on it, on the 320 by 240 screen.
 * HOW: The uses that send it to all or cast it four times are shown as a number, or as the sign
 *      for without end when they are 255. Enemy skills have no such uses.
 * Entry: x, y, place in the list, party place, list: 0 magic, 1 summons, 2 enemy skills.
 * Exit: nothing. */
/* @implements 0x006FF525 ff7 DrawAbilityCostLow */
void DrawAbilityCostLow(int x, int y, int entry, int member, int kind)
{
    AbilityCostEntryLow *entries;

    x += 10;
    DrawMenuSpriteLow(x + 3, y, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
    switch (kind) {
    case 0:
        entries = (AbilityCostEntryLow *)(member * 0x440 + (int)memberMagicLists);
        if (entries[entry].ability != 255 && entries[entry].allCount) {
            DrawMenuTextLow(x - 4, y + 42, (char *)GetKernelText(5, 14, 8), 7, 0);
        }
        break;
    case 1:
        entries = (AbilityCostEntryLow *)(member * 0x440 + (int)memberSummonLists);
        break;
    case 2:
        entries = (AbilityCostEntryLow *)(member * 0x440 + (int)memberEnemySkillLists);
    }
    if (entries[entry].ability != 255) {
        if (kind != 2) {
            if (entries[entry].quadraCount) {
                DrawMenuTextLow(x - 4, y + 30, (char *)GetKernelText(5, 15, 8), 7, 0);
                if (entries[entry].quadraCount != 255) {
                    DrawNumberLow(x + 16, y + 32, entries[entry].quadraCount, 2, 7, 0);
                } else {
                    DrawMenuSpriteLow(x + 16, y + 32, 144, 96, 16, 8, 6, 0, 0, 0);
                }
                DrawMenuSpriteLow(x + 29, y + 32, 120, 8, 8, 8, 7, 0, 0, 0);
            }
            if (entries[entry].allCount) {
                if (entries[entry].allCount != 255) {
                    DrawNumberLow(x + 16, y + 45, entries[entry].allCount, 2, 7, 0);
                } else {
                    DrawMenuSpriteLow(x + 16, y + 45, 144, 96, 16, 8, 6, 0, 0, 0);
                }
                DrawMenuSpriteLow(x + 29, y + 45, 120, 8, 8, 8, 7, 0, 0, 0);
            }
        }
        DrawNumberLow(x, y + 20, entries[entry].mpCost, 3, 7, 0);
    }
    DrawNumberLow(x + 22, y + 20, memberStats[member].mp, 3, 7, 0);
    DrawMenuSpriteLow(x + 18, y + 20, 216, 0, 4, 8, 1, 0, 0, 0);
}

/* WHAT IT DOES: Draws the summons of the member the materia menu shows, with the cost of the
 *      one under the cursor, on the 640 by 480 screen.
 * HOW: Three rows of one summon, one row more while the list moves. The scroll bar is filled in
 *      as one record.
 * Entry: the attack records, not used.
 * Exit: nothing. */
/* @implements 0x006FF80B ff7 DrawMemberSummonList */
void DrawMemberSummonList(int attackData)
{
    u8 *summonsNow;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 barSpan[2];
    s16 barLength;
    int shownRows;
    int row;
    int costX;
    int firstEntryUsed;
    int rect[2];

    BeginMenuClip(commandRects->listX, commandRects->listY + 6, commandRects->listWidth, commandRects->listHeight - 12);
    scrollBar[0] = 3;
    scrollBar[1] = 16;
    barStart[0] = materiaSummonFirstRow;
    barStart[1] = commandRects->listX + 397;
    barSpan[0] = commandRects->listY + 6;
    barSpan[1] = 17;
    barLength = 108;
    DrawScrollBar((ScrollBar *)scrollBar, 0x3dcccccd);
    summonsNow = (u8 *)(materiaMember * 0x440 + (int)memberSummonLists);
    shownRows = (materiaSummonScrollState != 0) + 3;
    firstEntryUsed = materiaSummonFirstRow;
    for (row = 0; row < shownRows; row++) {
        if (*(u8 *)((char *)summonsNow + (row + firstEntryUsed) * 8) != 255) {
            DrawMenuText(commandRects->listX + 93, commandRects->listY + 13 + row * 34 + materiaSummonRowStep * 9, (char *)GetKernelText(1, *(u8 *)((char *)summonsNow + (row + firstEntryUsed) * 8), 8), 7, 0x3dcccccd);
        }
    }
    EndMenuClip();
    costX = commandRects->listX + commandRects->listWidth;
    row = commandRects->listY;
    DrawAbilityCost(costX, row, materiaSummonColumn + materiaSummonRow + materiaSummonFirstRow, materiaMember, 1);
    DrawMenuWindow((MenuRects *)((int)commandRects + 8), 0.1f);
    SetMenuRect((MenuRects *)rect, costX, row, commandRects->costWidth, commandRects->costHeight);
    DrawMenuWindow((MenuRects *)rect, 0.1f);
}

/* WHAT IT DOES: Draws the summons of the member the materia menu shows, with the cost of the
 *      one under the cursor, on the 320 by 240 screen.
 * HOW: Three rows of one summon, one row more while the list moves. The scroll bar is filled in
 *      as one record.
 * Entry: the attack records, not used.
 * Exit: nothing. */
/* @implements 0x006FFA03 ff7 DrawMemberSummonListLow */
void DrawMemberSummonListLow(int attackData)
{
    u8 *summonsNow;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 barSpan[2];
    s16 barLength;
    int shownRows;
    int row;
    int costX;
    int firstEntryUsed;
    int rect[2];

    BeginMenuClipLow(commandRects->listX, commandRects->listY + 3, commandRects->listWidth, commandRects->listHeight - 6);
    scrollBar[0] = 3;
    scrollBar[1] = 16;
    barStart[0] = materiaSummonFirstRow;
    barStart[1] = commandRects->listX + 199;
    barSpan[0] = commandRects->listY + 3;
    barSpan[1] = 9;
    barLength = 54;
    DrawScrollBarLow((ScrollBar *)scrollBar, 0x3dcccccd);
    summonsNow = (u8 *)(materiaMember * 0x440 + (int)memberSummonLists);
    shownRows = (materiaSummonScrollState != 0) + 3;
    firstEntryUsed = materiaSummonFirstRow;
    for (row = 0; row < shownRows; row++) {
        if (*(u8 *)((char *)summonsNow + (row + firstEntryUsed) * 8) != 255) {
            DrawMenuTextLow(commandRects->listX + 47, commandRects->listY + 7 + row * 17 + materiaSummonRowStep * 5, (char *)GetKernelText(1, *(u8 *)((char *)summonsNow + (row + firstEntryUsed) * 8), 8), 7, 0x3dcccccd);
        }
    }
    EndMenuClipLow();
    costX = commandRects->listX + commandRects->listWidth;
    row = commandRects->listY;
    DrawAbilityCostLow(costX, row, materiaSummonColumn + materiaSummonRow + materiaSummonFirstRow, materiaMember, 1);
    DrawMenuWindowLow((MenuRects *)((int)commandRects + 8), 0.1f);
    SetMenuRect((MenuRects *)rect, costX, row, commandRects->costWidth, commandRects->costHeight);
    DrawMenuWindowLow((MenuRects *)rect, 0.1f);
}

/* WHAT IT DOES: Draws the enemy skills of the member the materia menu shows, with the cost of
 *      the one under the cursor, on the 640 by 480 screen.
 * HOW: Three rows of two skills, one row more while the list moves. The scroll bar is filled in
 *      as one record.
 * Entry: the attack records, not used.
 * Exit: nothing. */
/* @implements 0x006FFBFB ff7 DrawMemberEnemySkillList */
void DrawMemberEnemySkillList(int attackData)
{
    u8 *skills;
    s16 barRows[2];
    s16 barFirstRow[2];
    s16 barPlace[2];
    s16 barHeight;
    int theVisibleRows;
    int line;
    int costX;
    int firstEntryUsed;
    int rect[2];

    BeginMenuClip(commandRects->listX, commandRects->listY + 6, commandRects->listWidth, commandRects->listHeight - 12);
    barRows[0] = 3;
    barRows[1] = 12;
    barFirstRow[0] = materiaSkillFirstRow;
    barFirstRow[1] = commandRects->listX + 397;
    barPlace[0] = commandRects->listY + 6;
    barPlace[1] = 17;
    barHeight = 108;
    DrawScrollBar((ScrollBar *)barRows, 0x3dcccccd);
    skills = (u8 *)(materiaMember * 0x440 + (int)memberEnemySkillLists);
    theVisibleRows = (materiaSkillScrollState != 0) + 3;
    firstEntryUsed = materiaSkillFirstRow * 2;
    for (line = 0; line < theVisibleRows; line++) {
        for (costX = 0; costX < 2; costX++) {
            if (*(u8 *)((char *)skills + (line * 2 + costX + firstEntryUsed) * 8) != 255) {
                DrawMenuText(commandRects->listX + costX * 200 + 40, commandRects->listY + 13 + line * 34 + materiaSkillRowStep * 9, (char *)GetKernelText(2, *(u8 *)((char *)skills + (line * 2 + costX + firstEntryUsed) * 8), 8), 7, 0x3dcccccd);
            }
        }
    }
    EndMenuClip();
    costX = commandRects->listX + commandRects->listWidth;
    line = commandRects->listY;
    DrawAbilityCost(costX, line, materiaSkillRow * 2 + materiaSkillColumn + materiaSkillFirstRow * 2, materiaMember, 2);
    DrawMenuWindow((MenuRects *)((int)commandRects + 8), 0.1f);
    SetMenuRect((MenuRects *)rect, costX, line, commandRects->costWidth, commandRects->costHeight);
    DrawMenuWindow((MenuRects *)rect, 0.1f);
}

/* WHAT IT DOES: Draws the enemy skills of the member the materia menu shows, with the cost of
 *      the one under the cursor, on the 320 by 240 screen.
 * HOW: Three rows of two skills, one row more while the list moves. The scroll bar is filled in
 *      as one record.
 * Entry: the attack records, not used.
 * Exit: nothing. */
/* @implements 0x006FFE3A ff7 DrawMemberEnemySkillListLow */
void DrawMemberEnemySkillListLow(int attackData)
{
    u8 *skills;
    s16 barRows[2];
    s16 barFirstRow[2];
    s16 barPlace[2];
    s16 barHeight;
    int theVisibleRows;
    int line;
    int costX;
    int firstEntryUsed;
    int rect[2];

    BeginMenuClipLow(commandRects->listX, commandRects->listY + 3, commandRects->listWidth, commandRects->listHeight - 6);
    barRows[0] = 3;
    barRows[1] = 12;
    barFirstRow[0] = materiaSkillFirstRow;
    barFirstRow[1] = commandRects->listX + 199;
    barPlace[0] = commandRects->listY + 3;
    barPlace[1] = 9;
    barHeight = 54;
    DrawScrollBarLow((ScrollBar *)barRows, 0x3dcccccd);
    skills = (u8 *)(materiaMember * 0x440 + (int)memberEnemySkillLists);
    theVisibleRows = (materiaSkillScrollState != 0) + 3;
    firstEntryUsed = materiaSkillFirstRow * 2;
    for (line = 0; line < theVisibleRows; line++) {
        for (costX = 0; costX < 2; costX++) {
            if (*(u8 *)((char *)skills + (line * 2 + costX + firstEntryUsed) * 8) != 255) {
                DrawMenuTextLow(commandRects->listX + costX * 100 + 20, commandRects->listY + 7 + line * 17 + materiaSkillRowStep * 5, (char *)GetKernelText(2, *(u8 *)((char *)skills + (line * 2 + costX + firstEntryUsed) * 8), 8), 7, 0x3dcccccd);
            }
        }
    }
    EndMenuClipLow();
    costX = commandRects->listX + commandRects->listWidth;
    line = commandRects->listY;
    DrawAbilityCostLow(costX, line, materiaSkillRow * 2 + materiaSkillColumn + materiaSkillFirstRow * 2, materiaMember, 2);
    DrawMenuWindowLow((MenuRects *)((int)commandRects + 8), 0.1f);
    SetMenuRect((MenuRects *)rect, costX, line, commandRects->costWidth, commandRects->costHeight);
    DrawMenuWindowLow((MenuRects *)rect, 0.1f);
}

/* WHAT IT DOES: Sets the start values of the materia menu.
 * HOW: Starts at the materia slots, takes over the member the other screens show, sets up the
 *      cursors, chooses the window places for the screen size, and works out the values of the
 *      whole party anew.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00700076 ff7 OpenMateriaMenu */
void OpenMateriaMenu(void)
{
    int member;

    materiaMenuState = 1;
    materiaMember = menuMember;
    InitMenuCursor((MenuCursor *)materiaCursors, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
    InitMenuCursor((MenuCursor *)&materiaCursorRows[0].nextColumn, 0, 0, 8, 2, 0, 0, 8, 2, 0, 0, 0, 0, 0, 0);
    InitMenuCursor((MenuCursor *)materiaStockCursor, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 1);
    if (isLowResolution != 1) {
        materiaRects = (MenuRects *)materiaWindowRects;
        commandRects = (CommandWindowRects *)commandWindowRects;
        commandWidths = (s16 *)materiaCommandWidths;
    } else {
        materiaRects = (MenuRects *)materiaWindowRectsLow;
        commandRects = (CommandWindowRects *)commandWindowRectsLow;
        commandWidths = (s16 *)materiaCommandWidthsLow;
    }
    for (member = 0; member < 3; member++) {
        ComputeMemberStats(member);
        UpdateCharacterStats(member);
    }
    UpdatePartyWideBonuses();
    materiaMenuOpen = 1;
}

/* WHAT IT DOES: Draws the cursors of the materia menu and the texts that belong to them, on the
 *      640 by 480 screen.
 * HOW: One case for each step in materiaMenuState. The steps that show commands, magic, summons
 *      and enemy skills also draw the text for the entry under the cursor, when it is not empty
 *      (255). The member's abilities are one list: magic from 0, summons from 56, enemy skills
 *      from 72.
 * Entry: frame counter; its bit 1 makes the cursors that wait blink.
 * Exit: nothing. */
/* @implements 0x00700198 ff7 DrawMateriaMenuCursors */
void DrawMateriaMenuCursors(int frame)
{
    int ability;
    int handX;
    int i;
    MateriaMenuCharacter *member;

    member = (MateriaMenuCharacter *)(materiaMember * 0x440 + (int)memberBattleRecords);
    switch ((u32)materiaMenuState) {
    case 0:
        DrawMenuHand(240, materiaCursorRows[0].row * 51 + 62, 0x3dced917);
        break;
    case 1:
        DrawMenuHand(materiaCursorRows[0].nextColumn * 28 + 317, materiaSlotRow * 51 + 62, 0x3dced917);
        break;
    case 3:
        if (frame & 2) {
            DrawMenuHand(materiaCursorRows[0].nextColumn * 28 + 317, materiaSlotRow * 51 + 62, 0x3dced917);
        }
        DrawMenuHand(362, materiaStockRow * 26 + 214, 0x3dced917);
        break;
    case 4:
        if (frame & 2) {
            DrawMenuHand(240, materiaCursorRows[0].row * 51 + 62, 0);
        }
        handX = commandRects->commandX + materiaCommandColumn * 73 + (-33);
        if (materiaCommandColumn) {
            handX += 13;
        }
        DrawMenuHand(handX, commandRects->commandY + materiaCommandRow * 26 + 17, 0);
        ability = member->commands[materiaCommandColumn * 4 + materiaCommandRow].id;
        if (ability != 255) {
            DrawMenuText(27, materiaRects->window1Y + 13, (char *)GetKernelText(5, ability, 0), 7, 0x3dced917);
        }
        break;
    case 5:
        if (frame & 2) {
            DrawMenuHand(240, materiaCursorRows[0].row * 51 + 62, 0x3dcccccd);
        }
        DrawMenuHand(commandRects->listX + materiaSpellColumn * 130 + (-5), commandRects->listY + materiaSpellRow * 34 + 17, 0x3dcccccd);
        ability = member->abilities[materiaSpellColumn + materiaSpellRow * 3 + materiaSpellFirstRow * 3].id;
        if (ability != 255) {
            DrawMenuText(27, materiaRects->window1Y + 13, (char *)GetKernelText(0, ability, 0), 7, 0x3dced917);
        }
        break;
    case 6:
        if (frame & 2) {
            DrawMenuHand(240, materiaCursorRows[0].row * 51 + 62, 0x3dcccccd);
        }
        DrawMenuHand(commandRects->listX + 50, commandRects->listY + materiaSummonRow * 34 + 17, 0x3dcccccd);
        ability = member->abilities[materiaSummonRow + 56 + materiaSummonFirstRow].id;
        if (ability != 255) {
            DrawMenuText(27, materiaRects->window1Y + 13, (char *)GetKernelText(1, ability, 0), 7, 0x3dced917);
        }
        break;
    case 7:
        if (frame & 2) {
            DrawMenuHand(240, materiaCursorRows[0].row * 51 + 62, 0x3dcccccd);
        }
        DrawMenuHand(commandRects->listX + materiaSkillColumn * 200, commandRects->listY + materiaSkillRow * 34 + 17, 0x3dcccccd);
        ability = member->abilities[materiaSkillColumn + 72 + materiaSkillRow * 2 + materiaSkillFirstRow * 2].id;
        if (ability != 255) {
            DrawMenuText(27, materiaRects->window1Y + 13, (char *)GetKernelText(2, ability, 0), 7, 0x3dced917);
        }
        break;
    case 9:
        DrawMenuHand(362, trashRow * 26 + 214, 0x3a83126f);
    case 8:
        if (materiaMenuState == 9) {
            if (frame & 2) {
                DrawMenuHand(materiaRects->window5X - 30, materiaRects->window5Y + materiaArrangeRow * 26 + 11, 0x3a83126f);
            }
        } else {
            DrawMenuHand(materiaRects->window5X - 30, materiaRects->window5Y + materiaArrangeRow * 26 + 11, 0x3a83126f);
        }
        for (i = 0; i < 4; i++) {
            DrawMenuText(materiaRects->window5X + 13, materiaRects->window5Y + i * 26 + 9, (char *)((i + 10) * 20 + (int)materiaMenuTexts), 7, 0x3c23d70a);
        }
        DrawMenuWindow((MenuRects *)((int)materiaRects + 40), 0.01f);
        break;
    case 10:
        if (frame & 2) {
            DrawMenuHand(347, trashRow * 26 + 214, 0);
        }
        DrawMenuHand(materiaRects->window6X + 53, materiaRects->window6Y + trashAnswerRow * 26 + 51, 0);
        DrawMenuText(materiaRects->window6X + 13, materiaRects->window6Y + 13, "$O", 7, 0);
        DrawMenuText(materiaRects->window6X + 107, materiaRects->window6Y + 45, trashYesText, 7, 0);
        DrawMenuText(materiaRects->window6X + 107, materiaRects->window6Y + 73, "7AIT", 7, 0);
        DrawMenuWindow((MenuRects *)((int)materiaRects + 48), 0.0f);
    }
}

/* WHAT IT DOES: Draws the cursors of the materia menu and the texts that belong to them, on the
 *      320 by 240 screen.
 * HOW: One case for each step in materiaMenuState. The steps that show commands, magic, summons
 *      and enemy skills also draw the text for the entry under the cursor, when it is not empty
 *      (255). The member's abilities are one list: magic from 0, summons from 56, enemy skills
 *      from 72.
 * Entry: frame counter; its bit 1 makes the cursors that wait blink.
 * Exit: nothing. */
/* @implements 0x007007CA ff7 DrawMateriaMenuCursorsLow */
void DrawMateriaMenuCursorsLow(int frame)
{
    int ability;
    int handX;
    int i;
    MateriaMenuCharacter *member;

    member = (MateriaMenuCharacter *)(materiaMember * 0x440 + (int)memberBattleRecords);
    switch ((u32)materiaMenuState) {
    case 0:
        DrawMenuHandLow(120, materiaCursorRows[0].row * 26 + 31, 0x3dced917);
        break;
    case 1:
        DrawMenuHandLow(materiaCursorRows[0].nextColumn * 14 + 157, materiaSlotRow * 26 + 31, 0x3dced917);
        break;
    case 3:
        if (frame & 2) {
            DrawMenuHandLow(materiaCursorRows[0].nextColumn * 14 + 157, materiaSlotRow * 26 + 31, 0x3dced917);
        }
        DrawMenuHandLow(181, materiaStockRow * 13 + 107, 0x3dced917);
        break;
    case 4:
        if (frame & 2) {
            DrawMenuHandLow(120, materiaCursorRows[0].row * 26 + 31, 0);
        }
        handX = commandRects->commandX + materiaCommandColumn * 37 + (-17);
        if (materiaCommandColumn) {
            handX += 7;
        }
        DrawMenuHandLow(handX, commandRects->commandY + materiaCommandRow * 13 + 9, 0x3c23d70a);
        ability = member->commands[materiaCommandColumn * 4 + materiaCommandRow].id;
        if (ability != 255) {
            DrawMenuTextLow(14, materiaRects->window1Y + 7, (char *)GetKernelText(5, ability, 0), 7, 0x3dced917);
        }
        break;
    case 5:
        if (frame & 2) {
            DrawMenuHandLow(120, materiaCursorRows[0].row * 26 + 31, 0x3dcccccd);
        }
        DrawMenuHandLow(commandRects->listX + materiaSpellColumn * 65 + (-3), commandRects->listY + materiaSpellRow * 17 + 9, 0x3dcccccd);
        ability = member->abilities[materiaSpellColumn + materiaSpellRow * 3 + materiaSpellFirstRow * 3].id;
        if (ability != 255) {
            DrawMenuTextLow(14, materiaRects->window1Y + 7, (char *)GetKernelText(0, ability, 0), 7, 0x3dced917);
        }
        break;
    case 6:
        if (frame & 2) {
            DrawMenuHandLow(120, materiaCursorRows[0].row * 26 + 31, 0x3dcccccd);
        }
        DrawMenuHandLow(commandRects->listX + 25, commandRects->listY + materiaSummonRow * 17 + 9, 0x3dcccccd);
        ability = member->abilities[materiaSummonRow + 56 + materiaSummonFirstRow].id;
        if (ability != 255) {
            DrawMenuTextLow(14, materiaRects->window1Y + 7, (char *)GetKernelText(1, ability, 0), 7, 0x3dced917);
        }
        break;
    case 7:
        if (frame & 2) {
            DrawMenuHandLow(120, materiaCursorRows[0].row * 26 + 31, 0x3dcccccd);
        }
        DrawMenuHandLow(commandRects->listX + materiaSkillColumn * 100, commandRects->listY + materiaSkillRow * 17 + 9, 0x3dcccccd);
        ability = member->abilities[materiaSkillColumn + 72 + materiaSkillRow * 2 + materiaSkillFirstRow * 2].id;
        if (ability != 255) {
            DrawMenuTextLow(14, materiaRects->window1Y + 7, (char *)GetKernelText(2, ability, 0), 7, 0x3dced917);
        }
        break;
    case 9:
        DrawMenuHandLow(181, trashRow * 13 + 107, 0x3a83126f);
    case 8:
        if (materiaMenuState == 9) {
            if (frame & 2) {
                DrawMenuHandLow(materiaRects->window5X - 15, materiaRects->window5Y + materiaArrangeRow * 13 + 6, 0x3a83126f);
            }
        } else {
            DrawMenuHandLow(materiaRects->window5X - 15, materiaRects->window5Y + materiaArrangeRow * 13 + 6, 0x3a83126f);
        }
        for (i = 0; i < 4; i++) {
            DrawMenuTextLow(materiaRects->window5X + 7, materiaRects->window5Y + i * 13 + 5, (char *)((i + 10) * 20 + (int)materiaMenuTexts), 7, 0x3c23d70a);
        }
        DrawMenuWindowLow((MenuRects *)((int)materiaRects + 40), 0.01f);
        break;
    case 10:
        if (frame & 2) {
            DrawMenuHandLow(174, trashRow * 13 + 107, 0);
        }
        DrawMenuHandLow(materiaRects->window6X + 27, materiaRects->window6Y + trashAnswerRow * 13 + 26, 0);
        DrawMenuTextLow(materiaRects->window6X + 7, materiaRects->window6Y + 7, "$O", 7, 0);
        DrawMenuTextLow(materiaRects->window6X + 54, materiaRects->window6Y + 23, trashYesText, 7, 0);
        DrawMenuTextLow(materiaRects->window6X + 54, materiaRects->window6Y + 37, "7AIT", 7, 0);
        DrawMenuWindowLow((MenuRects *)((int)materiaRects + 48), 0.0f);
    }
}

/* WHAT IT DOES: Draws the description of the materia under the cursor, on the 640 by 480
 *      screen.
 * HOW: Takes the materia from the slot of the weapon or armour or from the stock, as the step
 *      asks, and keeps its kind in shownMateriaKind.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00700DE4 ff7 DrawMateriaHelp */
void DrawMateriaHelp(void)
{
    shownMateriaKind = -1;
    switch (materiaMenuState) {
    case 1:
        switch (materiaSlotRow) {
        case 0:
            if (*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) != -1) {
                DrawMenuText(16, materiaRects->window1Y + 13, (char *)GetMateriaHelpText(1, *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) & 0xff), 7, 0x3e4ccccd);
            }
            shownMateriaKind = *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) & 0xff;
            break;
        case 1:
            if (*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) != -1) {
                DrawMenuText(16, materiaRects->window1Y + 13, (char *)GetMateriaHelpText(1, *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) & 0xff), 7, 0x3e4ccccd);
            }
            shownMateriaKind = *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) & 0xff;
        }
        break;
    case 3:
        MarkMenuPart(128);
        if (materiaStock[materiaStockRow + materiaStockFirstRow] != -1) {
            DrawMenuText(16, materiaRects->window1Y + 13, (char *)GetMateriaHelpText(1, materiaStock[materiaStockRow + materiaStockFirstRow] & 0xff), 7, 0x3e4ccccd);
        }
        shownMateriaKind = materiaStock[materiaStockRow + materiaStockFirstRow] & 0xff;
    }
}

/* WHAT IT DOES: Draws the description of the materia under the cursor, on the 320 by 240
 *      screen.
 * HOW: Takes the materia from the slot of the weapon or armour or from the stock, as the step
 *      asks, and keeps its kind in shownMateriaKind.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00700FEB ff7 DrawMateriaHelpLow */
void DrawMateriaHelpLow(void)
{
    shownMateriaKind = -1;
    switch (materiaMenuState) {
    case 1:
        switch (materiaSlotRow) {
        case 0:
            if (*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) != -1) {
                DrawMenuTextLow(8, materiaRects->window1Y + 7, (char *)GetMateriaHelpText(1, *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) & 0xff), 7, 0x3e4ccccd);
            }
            shownMateriaKind = *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) & 0xff;
            break;
        case 1:
            if (*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) != -1) {
                DrawMenuTextLow(8, materiaRects->window1Y + 7, (char *)GetMateriaHelpText(1, *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) & 0xff), 7, 0x3e4ccccd);
            }
            shownMateriaKind = *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) & 0xff;
        }
        break;
    case 3:
        MarkMenuPart(128);
        if (materiaStock[materiaStockRow + materiaStockFirstRow] != -1) {
            DrawMenuTextLow(8, materiaRects->window1Y + 7, (char *)GetMateriaHelpText(1, materiaStock[materiaStockRow + materiaStockFirstRow] & 0xff), 7, 0x3e4ccccd);
        }
        shownMateriaKind = materiaStock[materiaStockRow + materiaStockFirstRow] & 0xff;
    }
}

/* WHAT IT DOES: Draws what the materia under the cursor in the stock does, on the 640 by 480
 *      screen.
 * HOW: Has the materia worked out into shownMateriaInfo only, without giving it to a member,
 *      and lets DrawMateriaInfo draw it.
 * Entry: which cursor of the materia menu, frame counter.
 * Exit: nothing. */
/* @implements 0x007011F2 ff7 DrawStockMateriaInfo */
void DrawStockMateriaInfo(int cursor, int frame)
{
    materiaInfoOnly = 1;
    ApplyMateria(materiaStock[materiaCursorRows[cursor].row + materiaCursorRows[cursor].firstRow]);
    DrawMateriaInfo(materiaStock[materiaCursorRows[cursor].row + materiaCursorRows[cursor].firstRow], frame);
}

/* WHAT IT DOES: Draws what a materia is and does, on the 640 by 480 screen: name, element,
 *      level, AP, abilities and changes of the values.
 * HOW: The upper 24 bits of a materia are its AP; all bits set mean that it is mastered. A star
 *      stands for each level, a bright one for a level reached. materiaEffectKind says what it
 *      gives: 1 magic, 2 a summon, 3 or 19 commands; for the others the number of the materia
 *      chooses the text. Abilities not reached yet are grey. The masters 48, 73 and 90 show
 *      only their name. Enemy skill, 44, shows its 24 skills as stars, and the names of those
 *      it has learned run through a frame below.
 * Entry: the materia, -1 for none; frame counter, which moves the names of the enemy skills.
 * Exit: nothing. */
/* @implements 0x00701252 ff7 DrawMateriaInfo */
void DrawMateriaInfo(int materia, int frame)
{
    int skills;
    int ap;
    int ownElement;
    int i;
    int myLine;
    int materiaKind;
    s16 place[2];
    s16 myFrameSize[2];
    int textColour;
    GameText *unusedText;

    materiaKind = materia & 0xff;
    if (materia != -1) {
        unusedText = GetKernelText(8, 11, 8);
        ownElement = materiaRecords[materiaKind].element;
        if (ownElement < 9) {
            DrawMenuText(40, 244, (char *)(ownElement * 10 + (int)elementNames), 6, 0x3dcccccd);
        }
        DrawMenuText(40, 214, (char *)GetMateriaName(materiaKind), 7, 0x3dced917);
        textColour = GetMateriaColour(materia & 0xff);
        DrawMenuSprite(13, 212, 128, 32, 16, 16, textColour, 0, 0, 0x3dcccccd);
        if (materiaKind != 48 && (materiaKind != 73 && (materiaKind != 90 && materiaKind != 44))) {
            for (i = 0; i < shownMateriaInfo->levelCount; i++) {
                if (i < shownMateriaInfo->level) {
                    DrawMenuSprite(i * 25 + 207, 212, 144, 32, 16, 16, textColour, 0, 0, 0x3dcccccd);
                } else {
                    DrawMenuSprite(i * 25 + 207, 212, 144, 48, 16, 16, textColour, 0, 0, 0x3dcccccd);
                }
            }
            DrawNumber(250, 270, shownMateriaInfo->apToNext, 7, 7, 0x3dcccccd);
            ap = (u32)materia >> 8 & 0xffffff;
            if (ap != 0xffffff) {
                DrawNumber(238, 244, ap, 8, 7, 0x3dcccccd);
            } else {
                DrawMenuText(250, 244, materiaMasterText, 7, 0x3dcccccd);
            }
            DrawMenuText(108, 270, "4O", 5, 0x3dcccccd);
            DrawMenuText(187, 300, "%QUIP", 5, 0x3dcccccd);
            DrawMenuText(207, 244, materiaApText, 5, 0x3dcccccd);
            DrawMenuText(8, 300, "!BILITY", 5, 0x3dcccccd);
            DrawMenuText(187, 300, "%QUIP", 5, 0x3dcccccd);
            switch (materiaEffectKind) {
            case 1:
                i = 0;
                for (myLine = i; i < 5; i++) {
                    if (*(u8 *)((char *)shownMateriaInfo + i * 2 + 26) != 255) {
                        textColour = *(u8 *)((char *)shownMateriaInfo + i * 2 + 27) ? 7 : 0;
                        DrawMenuText(40, myLine * 26 + 326, (char *)GetKernelText(0, *(u8 *)((char *)shownMateriaInfo + i * 2 + 26), 8), textColour, 0x3dced917);
                        myLine++;
                    }
                }
                break;
            case 2:
                DrawMenuText(33, 326, (char *)GetKernelText(1, shownMateriaInfo->effectId, 8), 7, 0x3dced917);
                break;
            case 3:
            case 19:
                i = 0;
                for (myLine = i; i < 5; i++) {
                    if (*(u8 *)((char *)shownMateriaInfo + i * 2 + 26) != 255) {
                        textColour = *(u8 *)((char *)shownMateriaInfo + i * 2 + 27) ? 7 : 0;
                        DrawMenuText(40, myLine * 26 + 326, (char *)GetKernelText(5, *(u8 *)((char *)shownMateriaInfo + i * 2 + 26), 8), textColour, 0x3dced917);
                        myLine++;
                    }
                }
                break;
            default:
                switch (materiaKind) {
                case 0:
                    DrawMenuText(30, 326, materiaMaxMpText, 7, 0);
                    DrawNumberZeros(140, 330, shownMateriaInfo->effectAmount, 2, 6, 0x3dced917);
                    DrawMenuSign(127, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(163, 330, 211, 7, 0x3dced917);
                    break;
                case 1:
                    DrawMenuText(30, 326, materiaMaxHpText, 7, 0x3dcccccd);
                    DrawNumberZeros(140, 330, shownMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSign(127, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(163, 330, 211, 7, 0x3dced917);
                    break;
                case 2:
                    DrawMenuText(30, 326, materiaDexterityText, 7, 0x3dcccccd);
                    DrawNumberZeros(143, 330, shownMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSign(130, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(166, 330, 211, 7, 0x3dced917);
                    break;
                case 3:
                    DrawMenuText(30, 326, materiaMagicText, 7, 0);
                    DrawNumberZeros(113, 328, shownMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSign(100, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(137, 330, 211, 7, 0x3dced917);
                    break;
                case 4:
                    DrawMenuText(18, 326, materiaLuckText, 7, 0x3dcccccd);
                    DrawNumberZeros(100, 330, shownMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSign(87, 328, 179, 7, 0x3dced917);
                    DrawMenuSign(123, 328, 211, 7, 0x3dced917);
                    break;
                case 16:
                    DrawMenuText(30, 326, materiaCoverText, 7, 0x3dcccccd);
                    DrawNumberZeros(113, 330, shownMateriaInfo->effectAmount, 3, 6, 0x3dcccccd);
                    DrawMenuSign(102, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(148, 330, 211, 7, 0x3dced917);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    DrawMenuText(30, 326, (char *)((materiaKind + 25) * 20 + (int)materiaMenuTexts), 7, 0x3dcccccd);
                    break;
                default:
                    DrawMenuText(30, 326, (char *)GetMateriaName(materiaKind), 7, 0x3dcccccd);
                }
            }
            DrawMateriaStatChanges();
        } else {
            switch (materiaKind) {
            case 44:
                skills = (u32)materia >> 8;
                BeginMenuClip(40, 306, 300, 156);
                for (i = 0; i < 7; i++) {
                    for (ownElement = 0; ownElement < 2; ownElement++) {
                        if (skills & 1 << (ownElement + i * 2 + frame / 26 * 2) % 24) {
                            DrawMenuText(ownElement ? 203 : 48, i * 26 + 309 - frame % 26, (char *)GetKernelText(2, (ownElement + i * 2 + frame / 26 * 2) % 24, 8), 7, 0x3dcccccd);
                        }
                    }
                }
                EndMenuClip();
                place[0] = 40;
                place[1] = 304;
                myFrameSize[0] = 300;
                myFrameSize[1] = 161;
                DrawRectFrame((PsxShortVector *)place, 0.11f);
                for (i = 0; i < 24; i++) {
                    if (skills & 1 << i) {
                        DrawMenuSprite(i % 12 * 25 + 40, i / 12 * 29 + 246, 144, 32, 16, 16, textColour, 0, 0, 0x3dcccccd);
                    } else {
                        DrawMenuSprite(i % 12 * 25 + 40, i / 12 * 29 + 246, 144, 48, 16, 16, textColour, 0, 0, 0x3dcccccd);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws how a materia changes the values of the one who wears it, on the 640 by
 *      480 screen.
 * HOW: Eight values, only those that change: a gain is yellow, a loss red. The last two, HP and
 *      MP, are in percent.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00701C3E ff7 DrawMateriaStatChanges */
void DrawMateriaStatChanges(void)
{
    int stat;
    int line;
    int colourHere;

    stat = 0;
    for (line = stat; stat < 8; stat++) {
        if (*(s16 *)((char *)shownMateriaInfo + stat * 2 + 10)) {
            if (IsStatChangeNegative(*(s16 *)((char *)shownMateriaInfo + stat * 2 + 10))) {
                DrawMenuSign(300, line * 24 + 330, 225, 7, 0x3dcccccd);
                colourHere = 2;
            } else {
                DrawMenuSign(300, line * 24 + 330, 179, 7, 0x3dcccccd);
                colourHere = 6;
            }
            DrawNumberZeros(313, line * 24 + 330, GetStatChangeSize(*(s16 *)((char *)shownMateriaInfo + stat * 2 + 10)), 2, colourHere, 0x3dcccccd);
            DrawMenuText(200, line * 24 + 326, (char *)((stat + 20) * 20 + (int)materiaMenuTexts), 7, 0x3dcccccd);
            if (stat > 5) {
                DrawMenuSign(337, line * 24 + 328, 211, 7, 0x3dcccccd);
            }
            line++;
        }
    }
}

/* WHAT IT DOES: Tells whether a materia lowers a value.
 * HOW: Tests the sign of the change.
 * Entry: change.
 * Exit: 1 when it is below 0, else 0. */
/* @implements 0x00701D9A ff7 IsStatChangeNegative */
int IsStatChangeNegative(int change)
{
    return change < 0;
}

/* WHAT IT DOES: Gives the size of a change without its sign, for the display.
 * HOW: Turns a number below 0 round.
 * Entry: change.
 * Exit: the size. */
/* @implements 0x00701DA8 ff7 GetStatChangeSize */
int GetStatChangeSize(int change)
{
    return change < 0 ? 0 - change : change;
}

/* WHAT IT DOES: Draws what the materia under the cursor in the stock does, on the 320 by 240
 *      screen.
 * HOW: Has the materia worked out into shownMateriaInfo only, without giving it to a member,
 *      and lets DrawMateriaInfoLow draw it.
 * Entry: which cursor of the materia menu, frame counter.
 * Exit: nothing. */
/* @implements 0x00701DC9 ff7 DrawStockMateriaInfoLow */
void DrawStockMateriaInfoLow(int cursor, int frame)
{
    materiaInfoOnly = 1;
    ApplyMateria(materiaStock[materiaCursorRows[cursor].row + materiaCursorRows[cursor].firstRow]);
    DrawMateriaInfoLow(materiaStock[materiaCursorRows[cursor].row + materiaCursorRows[cursor].firstRow], frame);
}

/* WHAT IT DOES: Draws what a materia is and does, on the 320 by 240 screen: name, element,
 *      level, AP, abilities and changes of the values.
 * HOW: The upper 24 bits of a materia are its AP; all bits set mean that it is mastered. A star
 *      stands for each level, a bright one for a level reached. materiaEffectKind says what it
 *      gives: 1 magic, 2 a summon, 3 or 19 commands; for the others the number of the materia
 *      chooses the text. Abilities not reached yet are grey. The masters 48, 73 and 90 show
 *      only their name. Enemy skill, 44, shows its 24 skills as stars, and the names of those
 *      it has learned run through a frame below.
 * Entry: the materia, -1 for none; frame counter, which moves the names of the enemy skills.
 * Exit: nothing. */
/* @implements 0x00701E29 ff7 DrawMateriaInfoLow */
void DrawMateriaInfoLow(int materia, int frame)
{
    int skills;
    int ap;
    int ownElement;
    int i;
    int myLine;
    int materiaKind;
    s16 place[2];
    s16 myFrameSize[2];
    int textColour;
    GameText *unusedText;

    materiaKind = materia & 0xff;
    if (materia != -1) {
        unusedText = GetKernelText(8, 11, 8);
        ownElement = materiaRecords[materiaKind].element;
        if (ownElement < 9) {
            DrawMenuTextLow(20, 122, (char *)(ownElement * 10 + (int)elementNames), 6, 0x3dcccccd);
        }
        DrawMenuTextLow(20, 107, (char *)GetMateriaName(materiaKind), 7, 0x3dced917);
        textColour = GetMateriaColour(materia & 0xff);
        DrawMenuSpriteLow(7, 106, 128, 32, 16, 16, textColour, 0, 0, 0x3dcccccd);
        if (materiaKind != 48 && (materiaKind != 73 && (materiaKind != 90 && materiaKind != 44))) {
            for (i = 0; i < shownMateriaInfo->levelCount; i++) {
                if (i < shownMateriaInfo->level) {
                    DrawMenuSpriteLow(i * 13 + 104, 106, 144, 32, 16, 16, textColour, 0, 0, 0x3dcccccd);
                } else {
                    DrawMenuSpriteLow(i * 13 + 104, 106, 144, 48, 16, 16, textColour, 0, 0, 0x3dcccccd);
                }
            }
            DrawNumberLow(125, 135, shownMateriaInfo->apToNext, 7, 7, 0x3dcccccd);
            ap = (u32)materia >> 8 & 0xffffff;
            if (ap != 0xffffff) {
                DrawNumberLow(119, 122, ap, 8, 7, 0x3dcccccd);
            } else {
                DrawMenuTextLow(125, 122, materiaMasterText, 7, 0x3dcccccd);
            }
            DrawMenuTextLow(54, 135, "4O", 5, 0x3dcccccd);
            DrawMenuTextLow(94, 150, "%QUIP", 5, 0x3dcccccd);
            DrawMenuTextLow(104, 122, materiaApText, 5, 0x3dcccccd);
            DrawMenuTextLow(4, 150, "!BILITY", 5, 0x3dcccccd);
            DrawMenuTextLow(94, 150, "%QUIP", 5, 0x3dcccccd);
            switch (materiaEffectKind) {
            case 1:
                i = 0;
                for (myLine = i; i < 5; i++) {
                    if (*(u8 *)((char *)shownMateriaInfo + i * 2 + 26) != 255) {
                        textColour = *(u8 *)((char *)shownMateriaInfo + i * 2 + 27) ? 7 : 0;
                        DrawMenuTextLow(20, myLine * 13 + 163, (char *)GetKernelText(0, *(u8 *)((char *)shownMateriaInfo + i * 2 + 26), 8), textColour, 0x3dced917);
                        myLine++;
                    }
                }
                break;
            case 2:
                DrawMenuTextLow(17, 163, (char *)GetKernelText(1, shownMateriaInfo->effectId, 8), 7, 0x3dced917);
                break;
            case 3:
            case 19:
                i = 0;
                for (myLine = i; i < 5; i++) {
                    if (*(u8 *)((char *)shownMateriaInfo + i * 2 + 26) != 255) {
                        textColour = *(u8 *)((char *)shownMateriaInfo + i * 2 + 27) ? 7 : 0;
                        DrawMenuTextLow(20, myLine * 13 + 163, (char *)GetKernelText(5, *(u8 *)((char *)shownMateriaInfo + i * 2 + 26), 8), textColour, 0x3dced917);
                        myLine++;
                    }
                }
                break;
            default:
                switch (materiaKind) {
                case 0:
                    DrawMenuTextLow(15, 163, materiaMaxMpText, 7, 0);
                    DrawNumberZerosLow(70, 165, shownMateriaInfo->effectAmount, 2, 6, 0x3dced917);
                    DrawMenuSignLow(64, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(82, 165, 211, 7, 0x3dced917);
                    break;
                case 1:
                    DrawMenuTextLow(15, 163, materiaMaxHpText, 7, 0x3dcccccd);
                    DrawNumberZerosLow(70, 165, shownMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSignLow(64, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(82, 165, 211, 7, 0x3dced917);
                    break;
                case 2:
                    DrawMenuTextLow(15, 163, materiaDexterityText, 7, 0x3dcccccd);
                    DrawNumberZerosLow(72, 165, shownMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSignLow(65, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(83, 165, 211, 7, 0x3dced917);
                    break;
                case 3:
                    DrawMenuTextLow(15, 163, materiaMagicText, 7, 0);
                    DrawNumberZerosLow(57, 164, shownMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSignLow(50, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(69, 165, 211, 7, 0x3dced917);
                    break;
                case 4:
                    DrawMenuTextLow(9, 163, materiaLuckText, 7, 0x3dcccccd);
                    DrawNumberZerosLow(50, 165, shownMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSignLow(44, 164, 179, 7, 0x3dced917);
                    DrawMenuSignLow(62, 164, 211, 7, 0x3dced917);
                    break;
                case 16:
                    DrawMenuTextLow(15, 163, materiaCoverText, 7, 0x3dcccccd);
                    DrawNumberZerosLow(57, 165, shownMateriaInfo->effectAmount, 3, 6, 0x3dcccccd);
                    DrawMenuSignLow(51, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(74, 165, 211, 7, 0x3dced917);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    DrawMenuTextLow(15, 163, (char *)((materiaKind + 25) * 20 + (int)materiaMenuTexts), 7, 0x3dcccccd);
                    break;
                default:
                    DrawMenuTextLow(15, 163, (char *)GetMateriaName(materiaKind), 7, 0x3dcccccd);
                }
            }
            DrawMateriaStatChangesLow();
        } else {
            switch (materiaKind) {
            case 44:
                skills = (u32)materia >> 8;
                BeginMenuClipLow(20, 153, 150, 78);
                for (i = 0; i < 7; i++) {
                    for (ownElement = 0; ownElement < 2; ownElement++) {
                        if (skills & 1 << (ownElement + i * 2 + frame / 13 * 2) % 24) {
                            DrawMenuTextLow(ownElement ? 102 : 24, i * 13 + 155 - frame % 13, (char *)GetKernelText(2, (ownElement + i * 2 + frame / 13 * 2) % 24, 8), 7, 0x3dcccccd);
                        }
                    }
                }
                EndMenuClipLow();
                place[0] = 20;
                place[1] = 152;
                myFrameSize[0] = 150;
                myFrameSize[1] = 81;
                DrawRectFrameLow((PsxShortVector *)place, 0.11f);
                for (i = 0; i < 24; i++) {
                    if (skills & 1 << i) {
                        DrawMenuSpriteLow(i % 12 * 13 + 20, i / 12 * 15 + 123, 144, 32, 16, 16, textColour, 0, 0, 0x3dcccccd);
                    } else {
                        DrawMenuSpriteLow(i % 12 * 13 + 20, i / 12 * 15 + 123, 144, 48, 16, 16, textColour, 0, 0, 0x3dcccccd);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws how a materia changes the values of the one who wears it, on the 320 by
 *      240 screen.
 * HOW: Eight values, only those that change: a gain is yellow, a loss red. The last two, HP and
 *      MP, are in percent.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007027C1 ff7 DrawMateriaStatChangesLow */
void DrawMateriaStatChangesLow(void)
{
    int stat;
    int line;
    int colourHere;

    stat = 0;
    for (line = stat; stat < 8; stat++) {
        if (*(s16 *)((char *)shownMateriaInfo + stat * 2 + 10)) {
            if (IsStatChangeNegative(*(s16 *)((char *)shownMateriaInfo + stat * 2 + 10))) {
                DrawMenuSignLow(150, line * 12 + 165, 225, 7, 0x3dcccccd);
                colourHere = 2;
            } else {
                DrawMenuSignLow(150, line * 12 + 165, 179, 7, 0x3dcccccd);
                colourHere = 6;
            }
            DrawNumberZerosLow(157, line * 12 + 165, GetStatChangeSize(*(s16 *)((char *)shownMateriaInfo + stat * 2 + 10)), 2, colourHere, 0x3dcccccd);
            DrawMenuTextLow(100, line * 12 + 163, (char *)((stat + 20) * 20 + (int)materiaMenuTexts), 7, 0x3dcccccd);
            if (stat > 5) {
                DrawMenuSignLow(169, line * 12 + 164, 211, 7, 0x3dcccccd);
            }
            line++;
        }
    }
}

/* WHAT IT DOES: Draws the list of the materia in the stock, on the 640 by 480 screen.
 * HOW: Ten rows of the 200, eleven while the list moves: the names, the bar beside them, then
 *      the picture of each materia. An entry of -1 is empty.
 * Entry: which cursor of the materia menu.
 * Exit: nothing. */
/* @implements 0x0070291A ff7 DrawMateriaStockList */
void DrawMateriaStockList(int cursor)
{
    int shownRows;
    int i;
    int colour;

    BeginMenuClip(0, 197, 640, 277);
    shownRows = (materiaCursorRows[cursor].scrollState != 0) + 10;
    for (i = 0; i < shownRows; i++) {
        if (materiaStock[i + materiaCursorRows[cursor].firstRow] != -1) {
            DrawMenuText(427, i * 26 + materiaCursorRows[cursor].rowStep * 6 + 210, (char *)GetMateriaName(materiaStock[i + materiaCursorRows[cursor].firstRow] & 0xff), 7, 0x3e4ccccd);
        }
    }
    materiaBarVisibleRows = 10;
    materiaBarTotalRows = 200;
    materiaBarFirstRow = materiaCursorRows[cursor].firstRow;
    materiaBarX = 618;
    materiaBarY = 197;
    materiaBarWidth = 17;
    materiaBarHeight = 277;
    DrawScrollBar((ScrollBar *)&materiaBarVisibleRows, 0x3e4ccccd);
    for (i = 0; i < shownRows; i++) {
        colour = GetMateriaColour(materiaStock[i + materiaCursorRows[cursor].firstRow] & 0xff);
        if (materiaStock[i + materiaCursorRows[cursor].firstRow] != -1) {
            DrawMenuSprite(403, i * 26 + materiaCursorRows[cursor].rowStep * 6 + 210, 128, 32, 16, 16, colour, 0, 0, 0x3e4ccccd);
        }
    }
    EndMenuClip();
}

/* WHAT IT DOES: Draws the list of the materia in the stock, on the 320 by 240 screen.
 * HOW: Ten rows of the 200, eleven while the list moves: the names, the bar beside them, then
 *      the picture of each materia. An entry of -1 is empty.
 * Entry: which cursor of the materia menu.
 * Exit: nothing. */
/* @implements 0x00702AEB ff7 DrawMateriaStockListLow */
void DrawMateriaStockListLow(int cursor)
{
    int shownRows;
    int i;
    int colour;

    BeginMenuClipLow(0, 99, 320, 139);
    shownRows = (materiaCursorRows[cursor].scrollState != 0) + 10;
    for (i = 0; i < shownRows; i++) {
        if (materiaStock[i + materiaCursorRows[cursor].firstRow] != -1) {
            DrawMenuTextLow(214, i * 13 + materiaCursorRows[cursor].rowStep * 3 + 105, (char *)GetMateriaName(materiaStock[i + materiaCursorRows[cursor].firstRow] & 0xff), 7, 0x3e4ccccd);
        }
    }
    materiaBarVisibleRows = 10;
    materiaBarTotalRows = 200;
    materiaBarFirstRow = materiaCursorRows[cursor].firstRow;
    materiaBarX = 309;
    materiaBarY = 99;
    materiaBarWidth = 9;
    materiaBarHeight = 139;
    DrawScrollBarLow((ScrollBar *)&materiaBarVisibleRows, 0x3e4ccccd);
    for (i = 0; i < shownRows; i++) {
        colour = GetMateriaColour(materiaStock[i + materiaCursorRows[cursor].firstRow] & 0xff);
        if (materiaStock[i + materiaCursorRows[cursor].firstRow] != -1) {
            DrawMenuSpriteLow(202, i * 13 + materiaCursorRows[cursor].rowStep * 3 + 105, 128, 32, 16, 16, colour, 0, 0, 0x3e4ccccd);
        }
    }
    EndMenuClipLow();
}

/* WHAT IT DOES: Draws the lower part of the materia menu for the step it is in, on the 640 by
 *      480 screen.
 * HOW: In the slots it shows the materia there; while one is chosen from the stock or thrown
 *      away, that materia and the stock; else the commands of the member and, below them, the
 *      list the chosen command opens.
 * Entry: frame counter, handed on to the drawing.
 * Exit: nothing. */
/* @implements 0x00702CB0 ff7 DrawMateriaMenuBody */
void DrawMateriaMenuBody(int frame)
{
    switch (materiaMenuState) {
    case 1:
        DoNothingBeforeMateriaInfo();
        materiaInfoOnly = 1;
        switch (materiaSlotRow) {
        case 0:
            ApplyMateria(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64));
            DrawMateriaInfo(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64), frame);
            break;
        case 1:
            ApplyMateria(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96));
            DrawMateriaInfo(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96), frame);
        }
        break;
    case 3:
        DrawStockMateriaInfo(3, frame);
        DrawMateriaStockList(3);
        break;
    case 0:
        if (!materiaCursorRows[0].row) {
            DrawMemberCommands();
        }
    case 8:
    case 9:
    case 10:
        if (materiaCursorRows[0].row) {
            if (materiaMenuState && materiaMenuState != 8) {
                DrawStockMateriaInfo(9, frame);
            }
            DrawMateriaStockList(9);
        }
        break;
    case 4:
        DrawMemberCommands();
        break;
    default:
        DrawMemberCommands();
        switch (shownMemberCommands[materiaCommandRow + materiaCommandColumn * 4].listKind) {
        case 1:
        case 8:
            DrawMemberMagicList((int)attackRecords);
            break;
        case 2:
        case 9:
            DrawMemberSummonList((int)summonAttackRecords);
            break;
        case 4:
            DrawMemberEnemySkillList((int)enemySkillAttackRecords);
        }
    }
}

/* WHAT IT DOES: Draws the lower part of the materia menu for the step it is in, on the 320 by
 *      240 screen.
 * HOW: In the slots it shows the materia there; while one is chosen from the stock or thrown
 *      away, that materia and the stock; else the commands of the member and, below them, the
 *      list the chosen command opens.
 * Entry: frame counter, handed on to the drawing.
 * Exit: nothing. */
/* @implements 0x00702EC0 ff7 DrawMateriaMenuBodyLow */
void DrawMateriaMenuBodyLow(int frame)
{
    switch (materiaMenuState) {
    case 1:
        materiaInfoOnly = 1;
        switch (materiaSlotRow) {
        case 0:
            ApplyMateria(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64));
            DrawMateriaInfoLow(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64), frame);
            break;
        case 1:
            ApplyMateria(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96));
            DrawMateriaInfoLow(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96), frame);
        }
        break;
    case 3:
        DrawStockMateriaInfoLow(3, frame);
        DrawMateriaStockListLow(3);
        break;
    case 0:
        if (!materiaCursorRows[0].row) {
            DrawMemberCommandsLow();
        }
    case 8:
    case 9:
    case 10:
        if (materiaCursorRows[0].row) {
            if (materiaMenuState && materiaMenuState != 8) {
                DrawStockMateriaInfoLow(9, frame);
            }
            DrawMateriaStockListLow(9);
        }
        break;
    case 4:
        DrawMemberCommandsLow();
        break;
    default:
        DrawMemberCommandsLow();
        switch (shownMemberCommands[materiaCommandRow + materiaCommandColumn * 4].listKind) {
        case 1:
        case 8:
            DrawMemberMagicListLow((int)attackRecords);
            break;
        case 2:
        case 9:
            DrawMemberSummonListLow((int)summonAttackRecords);
            break;
        case 4:
            DrawMemberEnemySkillListLow((int)enemySkillAttackRecords);
        }
    }
}

/* WHAT IT DOES: Draws the materia menu and handles its input, for one frame.
 * HOW: Finds the records of the character shown, draws the parts of the menu for the 640 by 480
 *      or the 320 by 240 screen, and runs the step in materiaMenuState. While the lowest bit of
 *      equipmentLockFlags is set, several of the actions are refused. Each empty if (0) is a
 *      test the compiler left out: no code of it is left, only a gap in the order the registers
 *      are used. The steps: 0 the choices beside weapon and armour, 1 the slots, 3 the stock
 *      for a slot, 4 the commands, 5 magic, 6 summons, 7 enemy skills, 8 the choices sort,
 *      exchange, take all off and throw away, 9 the list for throwing away, 10 its question, 11
 *      the exchange screen. Step 2 is not used. In the slots button 32 opens the stock, 16
 *      takes the materia out, 128 goes to the equipment screen; 4 and 8 change the member.
 *      While the materia is locked, character 10 answers with a message. The cursor on the
 *      commands passes over those marked with cursorSkips.
 * Entry: frame counter, handed on to the drawing.
 * Exit: nothing. */
/* @implements 0x007030CB ff7 RunMateriaMenu */
void RunMateriaMenu(int frame)
{
    int myIsLocked;
    int curUnused[2];
    int previousRow;
    int columnBefore;
    u8 *slotsPointer;
    int i;
    int rowStep;
    int ownMateria;
    int columnMove;
    int unused[4];

    if (0) {
        /* left out by the compiler */
    }
    myIsLocked = equipmentLockFlags & 1;
    shownMateriaInfo = (MateriaInfo *)&materiaInfoRoom[0];
    materiaInfo = (MateriaInfo *)&materiaInfoRoom[0];
    for (i = 0; i < 128; i++) {
        materiaInfoRoom[i] = 255;
    }
    shownMemberCommands = (CommandMenuEntry *)(materiaMember * 0x440 + (int)partyCommandMenus);
    materiaRecordNumber = characterRecordNumbers[partyMembers[materiaMember]];
    materiaCharacters = (SavedCharacter *)&characterRecords[0].character;
    if (isLowResolution != 1) {
        DrawMenuTitle(menuTitleNumber);
        if (!materiaExchangeOpen) {
            DrawMateriaMenuCursors(frame);
            DrawMateriaHelp();
            DrawMateriaMenuBody(frame);
            DrawMateriaMenuHeader();
            MarkMenuPart(10);
            DrawMenuText(320, 32, (char *)GetItemName(materiaCharacters[materiaRecordNumber].weapon + 128), 7, 0x3e4ccccd);
            DrawMenuText(320, 84, (char *)GetItemName(materiaCharacters[materiaRecordNumber].armor + 256), 7, 0x3e4ccccd);
            DrawMenuText(267, 32, materiaMenuTexts, 5, 0x3e4ccccd);
            DrawMenuText(267, 84, materiaArmorLabel, 5, 0x3e4ccccd);
            DrawMenuText(280, 60, materiaCheckText, 7, 0x3e4ccccd);
            DrawMenuText(280, 111, materiaArrangeText, myIsLocked ? 0 : 7, 0x3e4ccccd);
            DrawMateriaSlots(357, 59, (u8 *)(materiaCharacters[materiaRecordNumber].weapon * 44 + (int)&weaponTable[0].materiaSlots), (int *)((int)materiaCharacters + materiaRecordNumber * 132 + 64));
            DrawMateriaSlots(357, 109, (u8 *)(materiaCharacters[materiaRecordNumber].armor * 36 + (int)&armorTable[0].materiaSlots), (int *)((int)materiaCharacters + materiaRecordNumber * 132 + 96));
            DrawMenuWindow(materiaRects, 0.3f);
            DrawMenuWindow((MenuRects *)((int)materiaRects + 8), 0.4f);
            switch ((u32)materiaMenuState) {
            case 1:
            case 3:
            case 8:
            case 9:
drawBothLists:
                DrawMenuWindow((MenuRects *)((int)materiaRects + 16), 0.5f);
                DrawMenuWindow((MenuRects *)((int)materiaRects + 24), 0.6f);
                break;
            default:
                if (materiaCursorRows[0].row) {
                    goto drawBothLists;
                }
                DrawMenuWindow((MenuRects *)((int)materiaRects + 32), 0.5f);
            }
        } else {
            DrawMateriaExchange(frame);
        }
    } else {
        DrawMenuTitleLow(menuTitleNumber);
        if (!materiaExchangeOpen) {
            DrawMateriaMenuCursorsLow(frame);
            DrawMateriaHelpLow();
            DrawMateriaMenuBodyLow(frame);
            DrawMateriaMenuHeaderLow();
            MarkMenuPart(10);
            DrawMenuTextLow(160, 16, (char *)GetItemName(materiaCharacters[materiaRecordNumber].weapon + 128), 7, 0x3e4ccccd);
            DrawMenuTextLow(160, 42, (char *)GetItemName(materiaCharacters[materiaRecordNumber].armor + 256), 7, 0x3e4ccccd);
            DrawMenuTextLow(134, 16, materiaMenuTexts, 5, 0x3e4ccccd);
            DrawMenuTextLow(134, 42, materiaArmorLabel, 5, 0x3e4ccccd);
            DrawMenuTextLow(140, 30, materiaCheckText, 7, 0x3e4ccccd);
            DrawMenuTextLow(140, 56, materiaArrangeText, myIsLocked ? 0 : 7, 0x3e4ccccd);
            DrawMateriaSlotsLow(179, 30, (u8 *)(materiaCharacters[materiaRecordNumber].weapon * 44 + (int)&weaponTable[0].materiaSlots), (int *)((int)materiaCharacters + materiaRecordNumber * 132 + 64));
            DrawMateriaSlotsLow(179, 55, (u8 *)(materiaCharacters[materiaRecordNumber].armor * 36 + (int)&armorTable[0].materiaSlots), (int *)((int)materiaCharacters + materiaRecordNumber * 132 + 96));
            DrawMenuWindowLow(materiaRects, 0.3f);
            DrawMenuWindowLow((MenuRects *)((int)materiaRects + 8), 0.4f);
            switch ((u32)materiaMenuState) {
            case 1:
            case 3:
            case 8:
            case 9:
drawBothListsLow:
                DrawMenuWindowLow((MenuRects *)((int)materiaRects + 16), 0.5f);
                DrawMenuWindowLow((MenuRects *)((int)materiaRects + 24), 0.6f);
                break;
            default:
                if (materiaCursorRows[0].row) {
                    goto drawBothListsLow;
                }
                DrawMenuWindowLow((MenuRects *)((int)materiaRects + 32), 0.5f);
            }
        } else {
            DrawMateriaExchangeLow(frame);
        }
    }
    if (!GetMenuTransition() && !IsMenuMessageOpen()) {
        switch (materiaMenuState) {
        case 0:
        case 1:
        case 8:
            if (IsMenuButtonRepeated(4)) {
                do {
                    materiaMember--;
                    if (materiaMember < 0) {
                        materiaMember = 2;
                    }
                } while (partyMembers[materiaMember] == 255);
            } else {
                if (IsMenuButtonRepeated(8)) {
                    do {
                        materiaMember++;
                        if (materiaMember > 2) {
                            materiaMember = 0;
                        }
                    } while (partyMembers[materiaMember] == 255);
                }
            }
        }
        switch (materiaMenuState) {
        case 1:
            columnBefore = materiaCursorRows[0].nextColumn;
            MoveMenuCursor((MenuCursor *)&materiaCursorRows[0].nextColumn);
            break;
        case 4:
            columnBefore = materiaCommandColumn;
            previousRow = materiaCommandRow;
            MoveMenuCursor((MenuCursor *)&materiaCommandColumn);
            columnMove = materiaCommandColumn - columnBefore;
            rowStep = materiaCommandRow - previousRow;
            while (1) {
                if (!rowStep && (!columnMove && shownMemberCommands[materiaCommandColumn * 4 + materiaCommandRow].cursorSkips)) {
                    materiaCommandRow = 0;
                    materiaCommandColumn = 0;
                }
                if (!shownMemberCommands[materiaCommandColumn * 4 + materiaCommandRow].cursorSkips) {
                    break;
                }
                materiaCommandRow += rowStep;
                materiaCommandColumn += columnMove;
                materiaCommandRow &= 3;
                materiaCommandColumn %= memberStats[materiaMember].commandColumns;
            }
            break;
        case 11:
            break;
        default:
            MoveMenuCursor((MenuCursor *)(materiaMenuState * 56 + (int)materiaCursors));
        }
        switch ((u32)materiaMenuState) {
        case 0:
            if (IsMenuButtonRepeated(64) || IsMenuInputPressed(0x2000, 4)) {
                materiaSlotRow = materiaCursorRows[0].row;
                materiaMenuState = 1;
            } else {
                if (AreButtonsPressed(32)) {
                    if (!materiaCursorRows[0].row) {
                        PlaySoundEffect(1);
                        materiaMenuState = 4;
                        InitMenuCursor((MenuCursor *)&materiaCommandColumn, 0, 0, memberStats[materiaMember].commandColumns, 4, 0, 0, memberStats[materiaMember].commandColumns, 4, 0, 0, 1, 1, 0, 0);
                    } else if (!myIsLocked) {
                        PlaySoundEffect(1);
                        materiaMenuState = 8;
                        SetMenuClearsScreen(1);
                        InitMenuCursor((MenuCursor *)materiaArrangeCursor, 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 0, 1, 0, 0);
                        InitMenuCursor((MenuCursor *)trashCursor, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 0);
                    } else {
                        PlaySoundEffect(3);
                    }
                }
            }
            break;
        case 1:
            if (IsMenuInputPressed(0x8000, 8) && (columnBefore == materiaCursorRows[0].nextColumn && !columnBefore)) {
                materiaCursorRows[0].row = materiaSlotRow;
                materiaMenuState = 0;
            } else {
                if (AreButtonsPressed(32)) {
                    switch (materiaSlotRow) {
                    case 0:
                        slotsPointer = GetWeaponSlots(materiaMember);
                        break;
                    case 1:
                        slotsPointer = GetArmorSlots(materiaMember);
                    }
                    if (slotsPointer[materiaCursorRows[0].nextColumn] && !myIsLocked) {
                        PlaySoundEffect(1);
                        materiaMenuState = 3;
                    } else {
                        if (myIsLocked && partyMembers[materiaMember] == 10) {
                            OpenMenuMessage(sephirothMateriaText, 7);
                        }
                        PlaySoundEffect(3);
                    }
                } else {
                    if (AreButtonsPressed(16)) {
                        switch (materiaSlotRow) {
                        case 0:
                            slotsPointer = GetWeaponSlots(materiaMember);
                            if (slotsPointer[materiaCursorRows[0].nextColumn] && !myIsLocked) {
                                if (*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) != -1) {
                                    if (AddMateria(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64)) == -1) {
                                        PlaySoundEffect(447);
                                        *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) = -1;
                                        ComputeMemberStats(materiaMember);
                                        UpdateCharacterStats(materiaMember);
                                        UpdatePartyWideBonuses();
                                    } else {
                                        PlaySoundEffect(3);
                                    }
                                } else {
                                    PlaySoundEffect(3);
                                }
                            } else {
                                if (myIsLocked && partyMembers[materiaMember] == 10) {
                                    OpenMenuMessage(sephirothMateriaText, 7);
                                }
                                PlaySoundEffect(3);
                            }
                            break;
                        case 1:
                            slotsPointer = GetArmorSlots(materiaMember);
                            if (slotsPointer[materiaCursorRows[0].nextColumn] && !myIsLocked) {
                                if (*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) != -1) {
                                    if (AddMateria(*(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96)) == -1) {
                                        PlaySoundEffect(447);
                                        *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) = -1;
                                        ComputeMemberStats(materiaMember);
                                        UpdateCharacterStats(materiaMember);
                                        UpdatePartyWideBonuses();
                                    } else {
                                        PlaySoundEffect(3);
                                    }
                                } else {
                                    PlaySoundEffect(3);
                                }
                            } else {
                                if (myIsLocked && partyMembers[materiaMember] == 10) {
                                    OpenMenuMessage(sephirothMateriaText, 7);
                                }
                                PlaySoundEffect(3);
                            }
                        }
                    } else {
                        if (AreButtonsPressed(64)) {
                            PlaySoundEffect(4);
                            StartMenuTransition(5, 0);
                            SetMenuScreen(0);
                            CloseMateriaMenu();
                        } else {
                            if (AreButtonsPressed(128)) {
                                PlaySoundEffect(1);
                                StartMenuTransition(4, 4);
                                SetMenuScreen(4);
                                menuMember = materiaMember;
                                CloseMateriaMenu();
                            }
                        }
                    }
                }
            }
            break;
        case 3:
            if (!materiaStockScrollState) {
                if (AreButtonsPressed(32)) {
                    PlaySoundEffect(447);
                    switch (materiaSlotRow) {
                    case 0:
                        ownMateria = *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64);
                        *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 64) = materiaStock[materiaStockFirstRow + materiaStockRow];
                        materiaStock[materiaStockFirstRow + materiaStockRow] = ownMateria;
                        materiaMenuState = 1;
                        break;
                    case 1:
                        ownMateria = *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96);
                        *(int *)((char *)materiaCharacters + materiaRecordNumber * 132 + materiaCursorRows[0].nextColumn * 4 + 96) = materiaStock[materiaStockFirstRow + materiaStockRow];
                        materiaStock[materiaStockFirstRow + materiaStockRow] = ownMateria;
                        materiaMenuState = 1;
                    }
                    ComputeMemberStats(materiaMember);
                    UpdateCharacterStats(materiaMember);
                    UpdatePartyWideBonuses();
                } else {
                    if (AreButtonsPressed(64)) {
                        PlaySoundEffect(4);
                        materiaMenuState = 1;
                    }
                }
            }
            break;
        case 4:
            if (AreButtonsPressed(32)) {
                PlaySoundEffect(1);
                switch ((u32)shownMemberCommands[materiaCommandColumn * 4 + materiaCommandRow].listKind) {
                case 1:
                case 8:
                    ClearUselessAll();
                    materiaMenuState = 5;
                    InitMenuCursor((MenuCursor *)&materiaSpellColumn, 0, 0, 3, 3, 0, 0, 3, 18, 0, 0, 2, 0, 0, 1);
                    break;
                case 2:
                case 9:
                    materiaMenuState = 6;
                    InitMenuCursor((MenuCursor *)&materiaSummonColumn, 0, 0, 1, 3, 0, 0, 1, 16, 0, 0, 0, 0, 0, 1);
                    break;
                case 4:
                    materiaMenuState = 7;
                    InitMenuCursor((MenuCursor *)&materiaSkillColumn, 0, 0, 2, 3, 0, 0, 2, 12, 0, 0, 2, 0, 0, 1);
                }
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    materiaMenuState = 0;
                }
            }
            break;
        case 5:
            if (!materiaSpellScrollState && AreButtonsPressed(64)) {
                PlaySoundEffect(4);
                materiaMenuState = 4;
            }
            break;
        case 6:
            if (!materiaSummonScrollState && AreButtonsPressed(64)) {
                PlaySoundEffect(4);
                materiaMenuState = 4;
            }
            break;
        case 7:
            if (!materiaSkillScrollState && AreButtonsPressed(64)) {
                PlaySoundEffect(4);
                materiaMenuState = 4;
            }
            break;
        case 8:
            if (AreButtonsPressed(32)) {
                switch ((u32)materiaArrangeRow) {
                case 0:
                    PlaySoundEffect(1);
                    SortMateriaStock(0);
                    break;
                case 1:
                    OpenMateriaExchange();
                    PlaySoundEffect(1);
                    materiaMenuState = 11;
                    materiaExchangeOpen = 1;
                    break;
                case 2:
                    PlaySoundEffect(447);
                    for (i = 0; i < 8; i++) {
                        ownMateria = *(int *)((char *)characterRecords + characterRecordNumbers[partyMembers[materiaMember]] * 132 + i * 4 + 64);
                        if (ownMateria != -1 && ownMateria != AddMateria(ownMateria)) {
                            *(int *)((char *)characterRecords + characterRecordNumbers[partyMembers[materiaMember]] * 132 + i * 4 + 64) = -1;
                        }
                        ownMateria = *(int *)((char *)characterRecords + characterRecordNumbers[partyMembers[materiaMember]] * 132 + i * 4 + 96);
                        if (ownMateria != -1 && ownMateria != AddMateria(ownMateria)) {
                            *(int *)((char *)characterRecords + characterRecordNumbers[partyMembers[materiaMember]] * 132 + i * 4 + 96) = -1;
                        }
                    }
                    ComputeMemberStats(materiaMember);
                    UpdateCharacterStats(materiaMember);
                    UpdatePartyWideBonuses();
                    break;
                case 3:
                    PlaySoundEffect(1);
                    materiaMenuState = 9;
                }
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    materiaMenuState = 0;
                }
            }
            break;
        case 9:
            if (!trashScrollState) {
                if (AreButtonsPressed(32)) {
                    if (materiaStock[trashRow + trashFirstRow] != -1) {
                        PlaySoundEffect(1);
                        InitMenuCursor((MenuCursor *)trashAnswerCursor, 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
                        materiaMenuState = 10;
                    } else {
                        PlaySoundEffect(3);
                    }
                } else {
                    if (AreButtonsPressed(64)) {
                        PlaySoundEffect(4);
                        materiaMenuState = 8;
                    }
                }
            }
            break;
        case 10:
            if (AreButtonsPressed(32)) {
                if (!trashAnswerRow) {
                    PlaySoundEffect(1);
                    materiaStock[trashRow + trashFirstRow] = -1;
                    materiaMenuState = 9;
                } else {
                    PlaySoundEffect(1);
                }
                materiaMenuState = 9;
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    materiaMenuState = 9;
                }
            }
            break;
        case 11:
            RunMateriaExchange();
        }
    }
}

/* WHAT IT DOES: Sorts the materia in the stock.
 * HOW: There is only one way to sort, 0; all other numbers do nothing.
 * Entry: the way to sort.
 * Exit: nothing. */
/* @implements 0x0070446A ff7 SortMateriaStock */
void SortMateriaStock(int order)
{
    switch (order) {
    case 0:
        QuickSortMateria((int)&materiaStock[0], 200, (int)CompareMateria, (int)SwapMateriaEntries);
    }
}

/* WHAT IT DOES: Sorts the list of materia, with the order and the exchange given as functions.
 * HOW: A quicksort without recursion: the first entry of a part divides it, two arrays of 64
 *      hold the parts still to do, and the larger part is put there first. The exchange inside
 *      a part moves both ends on after it has taken their values.
 * Entry: the list, its length, function that compares two entries by index, function that
 *        exchanges two.
 * Exit: 1 when sorted, 0 when 64 parts or more are waiting. */
/* @implements 0x0070449C ff7 QuickSortMateria */
s16 QuickSortMateria(int list, u32 count, int compare, int exchange)
{
    int starts[64];
    u32 right;
    u32 ownLower;
    u32 divider;
    u32 partCount;
    int partEnds[64];

    if (count < 2) {
        return 1;
    }
    partCount = 1;
    starts[0] = 0;
    partEnds[0] = count - 1;
    while (partCount--) {
        divider = starts[partCount];
        ownLower = divider + 1;
        right = partEnds[partCount];
        count = right;
        while (ownLower < right) {
            while (ownLower < right && ((s16 (*)(s16, s16, int))compare)(ownLower, divider, (int)&list) < 1) {
                ownLower++;
            }
            while (ownLower <= right && ((s16 (*)(s16, s16, int))compare)(divider, right, (int)&list) < 1) {
                right--;
            }
            if (ownLower < right) {
                ((int (*)(s16, s16, int))exchange)(ownLower++, right--, (int)&list);
            }
        }
        if (((s16 (*)(s16, s16, int))compare)(divider, right, (int)&list) > 0) {
            ((int (*)(s16, s16, int))exchange)(divider, right, (int)&list);
        }
        if (right > divider) {
            right--;
        }
        if (right > divider && (count > ownLower && right - divider < count - ownLower)) {
            SwapMateriaSortBounds((int *)&right, (int *)&count);
            SwapMateriaSortBounds((int *)&divider, (int *)&ownLower);
        }
        if (right > divider) {
            starts[partCount] = divider;
            partEnds[partCount] = right;
            partCount++;
        }
        if (count > ownLower) {
            starts[partCount] = ownLower;
            partEnds[partCount] = count;
            partCount++;
        }
        if (partCount >= 64) {
            return 0;
        }
    }
    return 1;
}

/* WHAT IT DOES: Exchanges two places of the materia list, for the sort.
 * HOW: The sort calls it when the first part is the smaller one, so that the larger part is put
 *      away first.
 * Entry: addresses of the two numbers.
 * Exit: nothing. */
/* @implements 0x00704778 ff7 SwapMateriaSortBounds */
void SwapMateriaSortBounds(int *first, int *second)
{
    int kept;

    kept = *first;
    *first = *second;
    *second = kept;
}

/* WHAT IT DOES: Compares two entries of the materia list, for the sort: first by colour, then
 *      by kind and AP.
 * HOW: The key is the kind in the upper eight bits and the AP below; the larger key goes first.
 *      An empty entry (-1) gets a colour above all others and goes to the end.
 * Entry: two indexes, address of the list pointer.
 * Exit: the order, left in the return register by CompareMateriaKeys. */
/* @implements 0x0070479A ff7 CompareMateria */
void CompareMateria(u16 first, u16 second, int *list)
{
    u8 secondColour;
    u8 firstColour;
    int secondKey;
    int firstKey;

    if (*(int *)((char *)*list + first * 4) == -1) {
        firstColour = 128;
        firstKey = 0;
    } else {
        firstColour = GetMateriaColour(*(int *)((char *)*list + first * 4));
        firstKey = ((u32)*(int *)((char *)*list + first * 4) >> 8) + ((*(int *)((char *)*list + first * 4) & 0xff) << 24);
    }
    if (*(int *)((char *)*list + second * 4) == -1) {
        secondColour = 128;
        secondKey = 0;
    } else {
        secondColour = GetMateriaColour(*(int *)((char *)*list + second * 4));
        secondKey = ((u32)*(int *)((char *)*list + second * 4) >> 8) + ((*(int *)((char *)*list + second * 4) & 0xff) << 24);
    }
    CompareMateriaKeys(firstColour, secondColour, firstKey, secondKey);
}

/* WHAT IT DOES: Gives the order of two materia from their colours and keys.
 * HOW: The smaller colour goes first; with the same colour the larger key.
 * Entry: colour of the first and of the second, key of the first and of the second.
 * Exit: -1 when the first one goes first, 1 when the second does, 0 when they are the same. */
/* @implements 0x0070489A ff7 CompareMateriaKeys */
int CompareMateriaKeys(u8 firstColour, u8 secondColour, u32 firstKey, u32 secondKey)
{
    if (firstColour == secondColour) {
        if (firstKey == secondKey) {
            return 0;
        }
        if (firstKey > secondKey) {
            return -1;
        }
        return 1;
    }
    if (firstColour > secondColour) {
        return 1;
    }
    return -1;
}

/* WHAT IT DOES: Exchanges two entries of the materia list, for the sort.
 * HOW: Works out the two addresses and lets SwapMateriaWords do it.
 * Entry: two indexes, address of the list pointer.
 * Exit: nothing. */
/* @implements 0x007048F4 ff7 SwapMateriaEntries */
void SwapMateriaEntries(u16 first, u16 second, int *list)
{
    SwapMateriaWords((int *)(*list + first * 4), (int *)(*list + second * 4));
}

/* WHAT IT DOES: Exchanges two entries of the materia list, given by their addresses.
 * HOW: An entry is one word: the kind in the lowest eight bits, the AP in the rest.
 * Entry: addresses of the two entries.
 * Exit: nothing. */
/* @implements 0x00704924 ff7 SwapMateriaWords */
void SwapMateriaWords(int *first, int *second)
{
    int kept;

    kept = *first;
    *first = *second;
    *second = kept;
}

/* WHAT IT DOES: Clears the uses of the All materia on every spell of the party that it cannot
 *      work on.
 * HOW: These are the spells for which flags 4 and 8 of the targets are not both set.
 *      OpenMagicMenu does the same.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00704946 ff7 ClearUselessAll */
void ClearUselessAll(void)
{
    MateriaMenuSpell *spells;
    int place;
    int partyPlace;

    for (partyPlace = 0; partyPlace < 3; partyPlace++) {
        spells = (MateriaMenuSpell *)(partyPlace * 0x440 + (int)memberMagicLists);
        for (place = 0; place < 56; place++) {
            if (spells[place].ability != 255 && (spells[place].allCount && (!(spells[place].targetFlags & 4) || !(spells[place].targetFlags & 8)))) {
                spells[place].allCount = 0;
            }
        }
    }
}

/* WHAT IT DOES: Draws the materia slots of a weapon or armour with the materia in them, on the
 *      640 by 480 screen.
 * HOW: There are eight places. 0 is no slot; a number above 4 is a slot in which materia grows,
 *      1 to 4 one in which it does not. 3 and 7 are the right half of a pair, so the link to
 *      the slot before is drawn there. A frame goes around the row.
 * Entry: x, y, the eight slot kinds, the eight materia.
 * Exit: nothing. */
/* @implements 0x007049F1 ff7 DrawMateriaSlots */
void DrawMateriaSlots(int x, int y, u8 *slots, int *materia)
{
    int theSlot;
    s16 framePlace[2];
    s16 frameExtent[2];
    int colour;

    for (theSlot = 0; theSlot < 8; theSlot++) {
        if (slots[theSlot]) {
            if ((materia[theSlot] & 0xff) != 255) {
                colour = GetMateriaColour(materia[theSlot] & 0xff);
                DrawMenuSprite(x + theSlot * 28, y, 128, 32, 16, 16, colour, 1, 0, 0x3e4ccccd);
            }
            if (slots[theSlot] > 4) {
                DrawMenuSprite(x + theSlot * 28, y, 128, 48, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            } else {
                DrawMenuSprite(x + theSlot * 28, y, 112, 32, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            }
        }
    }
    for (theSlot = 0; theSlot < 8; theSlot++) {
        if (slots[theSlot] && (slots[theSlot] == 3 || slots[theSlot] == 7)) {
            DrawMenuSprite(x + theSlot * 28 + (-12), y, 112, 48, 16, 16, 1, 0, 0, 0x3e4ce704);
        }
    }
    framePlace[0] = x - 3;
    framePlace[1] = y;
    frameExtent[0] = 226;
    frameExtent[1] = 24;
    DrawRectFrame((PsxShortVector *)framePlace, 0.201f);
}

/* WHAT IT DOES: Draws the materia slots of a weapon or armour with the materia in them, on the
 *      320 by 240 screen.
 * HOW: There are eight places. 0 is no slot; a number above 4 is a slot in which materia grows,
 *      1 to 4 one in which it does not. 3 and 7 are the right half of a pair, so the link to
 *      the slot before is drawn there. A frame goes around the row.
 * Entry: x, y, the eight slot kinds, the eight materia.
 * Exit: nothing. */
/* @implements 0x00704B9C ff7 DrawMateriaSlotsLow */
void DrawMateriaSlotsLow(int x, int y, u8 *slots, int *materia)
{
    int theSlot;
    s16 framePlace[2];
    s16 frameExtent[2];
    int colour;

    for (theSlot = 0; theSlot < 8; theSlot++) {
        if (slots[theSlot]) {
            if ((materia[theSlot] & 0xff) != 255) {
                colour = GetMateriaColour(materia[theSlot] & 0xff);
                DrawMenuSpriteLow(x + theSlot * 14, y, 128, 32, 16, 16, colour, 1, 0, 0x3e4ccccd);
            }
            if (slots[theSlot] > 4) {
                DrawMenuSpriteLow(x + theSlot * 14, y, 128, 48, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            } else {
                DrawMenuSpriteLow(x + theSlot * 14, y, 112, 32, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            }
        }
    }
    for (theSlot = 0; theSlot < 8; theSlot++) {
        if (slots[theSlot] && (slots[theSlot] == 3 || slots[theSlot] == 7)) {
            DrawMenuSpriteLow(x + theSlot * 14 + (-7), y, 112, 48, 16, 16, 1, 0, 0, 0x3e4ce704);
        }
    }
    framePlace[0] = x - 2;
    framePlace[1] = y;
    frameExtent[0] = 113;
    frameExtent[1] = 12;
    DrawRectFrameLow((PsxShortVector *)framePlace, 0.201f);
}

/* WHAT IT DOES: Draws the portrait and the values of the member the materia menu shows, on the
 *      640 by 480 screen.
 * HOW: The values stand at 103, 30, the portrait at 17, 19.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00704D47 ff7 DrawMateriaMenuHeader */
void DrawMateriaMenuHeader(void)
{
    DrawMemberSummary(103, 30, materiaMember, 0x3e4ccccd);
    DrawPartyPortrait(17, 19, materiaMember, 0x3de147ae);
}

/* WHAT IT DOES: Draws the portrait and the values of the member the materia menu shows, on the
 *      320 by 240 screen.
 * HOW: The values stand at 52, 15, the portrait at 9, 10.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00704D7B ff7 DrawMateriaMenuHeaderLow */
void DrawMateriaMenuHeaderLow(void)
{
    DrawMemberSummaryLow(52, 15, materiaMember, 0x3e4ccccd);
    DrawPartyPortraitLow(9, 10, materiaMember, 0x3de147ae);
}

/* WHAT IT DOES: Gets the exchange screen ready, in which materia moves between all characters.
 * HOW: Lists the characters who are available, the rest of the nine places is 255, and sets up
 *      the cursors on the stock, on the slots and on the rows of a character.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00704DAF ff7 OpenMateriaExchange */
void OpenMateriaExchange(void)
{
    int count;
    int character;

    for (character = 0; character < 9; character++) {
        exchangeCharacters[character] = 255;
    }
    character = 0;
    for (count = character; character < 9; character++) {
        if (availableCharacters & 1 << character) {
            exchangeCharacters[count] = character;
            count++;
        }
    }
    exchangeCharacterCount = count;
    InitMenuCursor((MenuCursor *)exchangeStockCursor, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 1);
    InitMenuCursor((MenuCursor *)&exchangeSlotColumn, 0, 0, 8, 2, 0, 0, 8, 2, 0, 0, 0, 0, 0, 0);
    InitMenuCursor((MenuCursor *)&exchangeGearColumn, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Draws the exchange screen of the materia menu, on the 640 by 480 screen.
 * HOW: Four characters, five while the list moves, each with name, weapon slots and armour
 *      slots; beside them the stock, and at the top the materia under the cursor. A second hand
 *      blinks at the slot or row that was picked first, as long as it is not above the visible
 *      part. The bar beside the characters is drawn only when there are more than four.
 * Entry: frame counter; its bit 1 makes the hand that waits blink.
 * Exit: nothing. */
/* @implements 0x00704EB4 ff7 DrawMateriaExchange */
void DrawMateriaExchange(int frame)
{
    int entry;
    int shownRows;
    int y;
    int rowX;
    int i;
    int hiddenCountUsed;
    int curLastRow;
    int windowRect[2];
    int *record;
    int tint;

    curLastRow = exchangeCharacterCount > 4 ? 3 : exchangeCharacterCount - 1;
    hiddenCountUsed = exchangeCharacterCount - 4;
    record = (int *)(*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + (int)&characterRecords[0].character);
    if (exchangePicked) {
        switch (exchangePickedPart) {
        case 0:
            if (frame & 2 && exchangePickedCharacter - exchangeFirstCharacter >= 0) {
                DrawMenuHand(exchangePickedColumn * 27 + 69, exchangePickedRow * 26 + 135 + (exchangePickedCharacter - exchangeFirstCharacter) * 92 + exchangeScrollStep * 11, 0);
            }
            break;
        case 2:
            if (frame & 2 && exchangePickedCharacter - exchangeFirstCharacter >= 0) {
                DrawMenuHand(12, exchangePickedRow * 26 + 120 + (exchangePickedCharacter - exchangeFirstCharacter) * 94 + exchangeScrollStep * 11, 0);
            }
        }
    }
    materiaInfoOnly = 1;
    switch (exchangePart) {
    case 0:
        DrawMenuHand(exchangeSlotColumn * 28 + 72, exchangeSlotRow * 26 + exchangeCharacterRow * 94 + 139, 0x3c23d70a);
        MarkMenuPart(128);
        switch (exchangeSlotRow) {
        case 0:
            if (record[exchangeSlotColumn + 16] != -1) {
                DrawMenuText(16, 64, (char *)GetMateriaHelpText(1, record[exchangeSlotColumn + 16] & 0xff), 7, 0x3c23d70a);
                tint = DrawExchangeMateriaTitle(27, 13, record[exchangeSlotColumn + 16]);
            }
            break;
        case 1:
            if (record[exchangeSlotColumn + 24] != -1) {
                DrawMenuText(16, 64, (char *)GetMateriaHelpText(1, record[exchangeSlotColumn + 24] & 0xff), 7, 0x3c23d70a);
                tint = DrawExchangeMateriaTitle(27, 13, record[exchangeSlotColumn + 24]);
            }
        }
        break;
    case 1:
        DrawMenuHand(materiaRects->window9X - 18, materiaRects->window9Y + exchangeStockRow * 36 + 17, 0x3c23d70a);
        if (materiaStock[exchangeStockRow + exchangeStockFirstRow] != -1) {
            DrawMenuText(16, 64, (char *)GetMateriaHelpText(1, materiaStock[exchangeStockRow + exchangeStockFirstRow] & 0xff), 7, 0x3c23d70a);
            tint = DrawExchangeMateriaTitle(27, 13, materiaStock[exchangeStockRow + exchangeStockFirstRow]);
        }
        break;
    case 2:
        DrawMenuHand(15, exchangeGearRow * 26 + exchangeCharacterRow * 94 + 114, 0x3c23d70a);
    }
    DrawExchangeStockList();
    DrawMenuWindow((MenuRects *)((int)materiaRects + 56), 0.1f);
    DrawMenuWindow((MenuRects *)((int)materiaRects + 64), 0.1f);
    DrawMenuWindow((MenuRects *)((int)materiaRects + 72), 0.2f);
    shownRows = (exchangeScrollState != 0) + 4;
    BeginMenuClip(0, 103, 640, 377);
    for (i = 0; i < shownRows; i++) {
        entry = exchangeFirstCharacter + i;
        rowX = 0;
        y = i * 94 + exchangeScrollStep * 11 + 103;
        if (exchangeCharacters[entry] != 255) {
            DrawMateriaSlots(rowX + 112, y + 32, (u8 *)(materiaCharacters[exchangeCharacters[entry]].weapon * 44 + (int)&weaponTable[0].materiaSlots), (int *)((int)materiaCharacters + exchangeCharacters[entry] * 132 + 64));
            DrawMateriaSlots(rowX + 112, y + 58, (u8 *)(materiaCharacters[exchangeCharacters[entry]].armor * 36 + (int)&armorTable[0].materiaSlots), (int *)((int)materiaCharacters + exchangeCharacters[entry] * 132 + 96));
            DrawMenuText(rowX + 55, y + 9, (char *)(exchangeCharacters[entry] * 132 + (int)&characterRecords[0].name), 7, 0x3e4ccccd);
            DrawMenuText(rowX + 55, y + 34, materiaMenuTexts, 5, 0x3e4ccccd);
            DrawMenuText(rowX + 55, y + 60, materiaArmorLabel, 5, 0x3e4ccccd);
        }
        SetMenuRect((MenuRects *)windowRect, rowX, y, 359, 95);
        DrawMenuWindow((MenuRects *)windowRect, 0.3f);
    }
    EndMenuClip();
    if (hiddenCountUsed > 0) {
        materiaBarVisibleRows = 4;
        materiaBarTotalRows = exchangeCharacterCount;
        materiaBarFirstRow = exchangeFirstCharacter;
        materiaBarX = materiaRects->window10X + 9;
        materiaBarY = 109;
        materiaBarWidth = 17;
        materiaBarHeight = 365;
        DrawScrollBar((ScrollBar *)&materiaBarVisibleRows, 0x3ecccccd);
    }
    DrawMenuWindow((MenuRects *)((int)materiaRects + 80), 0.4f);
}

/* WHAT IT DOES: Draws the list of materia in the exchange screen, on the 640 by 480 screen.
 * HOW: Draws the names of ten rows, eleven while the list is moving, then the bar beside it,
 *      then the picture of each materia. An entry of -1 is empty.
 * Entry: nothing.
 * Exit: nothing; the record of the bar at materiaBarVisibleRows is filled. */
/* @implements 0x007054A9 ff7 DrawExchangeStockList */
void DrawExchangeStockList(void)
{
    int shownRows;
    int y;
    int x;
    int row;
    int colourHere;

    BeginMenuClip(0, 0, 640, 480);
    x = 427;
    y = 116;
    shownRows = (exchangeStockScrollState != 0) + 10;
    for (row = 0; row < shownRows; row++) {
        if (materiaStock[row + exchangeStockFirstRow] != -1) {
            DrawMenuText(x, y + row * 36 + exchangeStockRowStep * 9, (char *)GetMateriaName(materiaStock[row + exchangeStockFirstRow] & 0xff), 7, 0x3e4ccccd);
        }
    }
    materiaBarVisibleRows = 10;
    materiaBarTotalRows = 200;
    materiaBarFirstRow = exchangeStockFirstRow;
    materiaBarX = 618;
    materiaBarY = 109;
    materiaBarWidth = 17;
    materiaBarHeight = 365;
    DrawScrollBar((ScrollBar *)&materiaBarVisibleRows, 0x3e4ccccd);
    for (row = 0; row < shownRows; row++) {
        colourHere = GetMateriaColour(materiaStock[row + exchangeStockFirstRow] & 0xff);
        if (materiaStock[row + exchangeStockFirstRow] != -1) {
            DrawMenuSprite(x - 27, y - 2 + row * 36 + exchangeStockRowStep * 9, 128, 32, 16, 16, colourHere, 0, 0, 0x3e4ccccd);
        }
    }
    EndMenuClip();
}

/* WHAT IT DOES: Draws the name, the picture and the level of a materia at the top of the
 *      exchange screen, on the 640 by 480 screen.
 * HOW: One star for each level it can have, a bright one for each it has reached. The masters
 *      and enemy skill have no levels. The stars always stand at the same place, only name and
 *      picture follow x and y.
 * Entry: x, y, the materia.
 * Exit: colour of the materia. */
/* @implements 0x00705651 ff7 DrawExchangeMateriaTitle */
int DrawExchangeMateriaTitle(int x, int y, int materia)
{
    int i;
    int materiaKind;
    int colour;

    materiaKind = materia & 0xff;
    DrawMenuText(x + 27, y, (char *)GetMateriaName(materia & 0xff), 7, 0x3c23d70a);
    colour = GetMateriaColour(materia & 0xff);
    DrawMenuSprite(x, y - 2, 128, 32, 16, 16, colour, 0, 0, 0x3c23d70a);
    ApplyMateria(materia);
    if (materiaKind != 48 && (materiaKind != 73 && (materiaKind != 90 && materiaKind != 44))) {
        for (i = 0; i < shownMateriaInfo->levelCount; i++) {
            if (i < shownMateriaInfo->level) {
                DrawMenuSprite(i * 25 + 283, 13, 144, 32, 16, 16, colour, 0, 0, 0x3c23d70a);
            } else {
                DrawMenuSprite(i * 25 + 283, 13, 144, 48, 16, 16, colour, 0, 0, 0x3c23d70a);
            }
        }
    }
    return colour;
}

/* WHAT IT DOES: Draws the exchange screen of the materia menu, on the 320 by 240 screen.
 * HOW: Four characters, five while the list moves, each with name, weapon slots and armour
 *      slots; beside them the stock, and at the top the materia under the cursor. A second hand
 *      blinks at the slot or row that was picked first, as long as it is not above the visible
 *      part. The bar beside the characters is drawn only when there are more than four.
 * Entry: frame counter; its bit 1 makes the hand that waits blink.
 * Exit: nothing. */
/* @implements 0x0070579E ff7 DrawMateriaExchangeLow */
void DrawMateriaExchangeLow(int frame)
{
    int entry;
    int shownRows;
    int y;
    int rowX;
    int i;
    int hiddenCountUsed;
    int curLastRow;
    int windowRect[2];
    int *record;
    int tint;

    curLastRow = exchangeCharacterCount > 4 ? 3 : exchangeCharacterCount - 1;
    hiddenCountUsed = exchangeCharacterCount - 4;
    record = (int *)(*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + (int)&characterRecords[0].character);
    if (exchangePicked) {
        switch (exchangePickedPart) {
        case 0:
            if (frame & 2 && exchangePickedCharacter - exchangeFirstCharacter >= 0) {
                DrawMenuHandLow(exchangePickedColumn * 14 + 34, exchangePickedRow * 13 + 67 + (exchangePickedCharacter - exchangeFirstCharacter) * 46 + exchangeScrollStep * 5, 0);
            }
            break;
        case 2:
            if (frame & 2 && exchangePickedCharacter - exchangeFirstCharacter >= 0) {
                DrawMenuHandLow(6, exchangePickedRow * 13 + 60 + (exchangePickedCharacter - exchangeFirstCharacter) * 47 + exchangeScrollStep * 5, 0);
            }
        }
    }
    materiaInfoOnly = 1;
    switch (exchangePart) {
    case 0:
        DrawMenuHandLow(exchangeSlotColumn * 14 + 36, exchangeSlotRow * 13 + exchangeCharacterRow * 47 + 70, 0x3c23d70a);
        MarkMenuPart(128);
        switch (exchangeSlotRow) {
        case 0:
            if (record[exchangeSlotColumn + 16] != -1) {
                DrawMenuTextLow(8, 32, (char *)GetMateriaHelpText(1, record[exchangeSlotColumn + 16] & 0xff), 7, 0x3c23d70a);
                tint = DrawExchangeMateriaTitleLow(14, 7, record[exchangeSlotColumn + 16]);
            }
            break;
        case 1:
            if (record[exchangeSlotColumn + 24] != -1) {
                DrawMenuTextLow(8, 32, (char *)GetMateriaHelpText(1, record[exchangeSlotColumn + 24] & 0xff), 7, 0x3c23d70a);
                tint = DrawExchangeMateriaTitleLow(14, 7, record[exchangeSlotColumn + 24]);
            }
        }
        break;
    case 1:
        DrawMenuHandLow(materiaRects->window9X - 9, materiaRects->window9Y + exchangeStockRow * 18 + 9, 0x3c23d70a);
        if (materiaStock[exchangeStockRow + exchangeStockFirstRow] != -1) {
            DrawMenuTextLow(8, 32, (char *)GetMateriaHelpText(1, materiaStock[exchangeStockRow + exchangeStockFirstRow] & 0xff), 7, 0x3c23d70a);
            tint = DrawExchangeMateriaTitleLow(14, 7, materiaStock[exchangeStockRow + exchangeStockFirstRow]);
        }
        break;
    case 2:
        DrawMenuHandLow(8, exchangeGearRow * 13 + exchangeCharacterRow * 47 + 57, 0x3c23d70a);
    }
    DrawExchangeStockListLow();
    DrawMenuWindowLow((MenuRects *)((int)materiaRects + 56), 0.1f);
    DrawMenuWindowLow((MenuRects *)((int)materiaRects + 64), 0.1f);
    DrawMenuWindowLow((MenuRects *)((int)materiaRects + 72), 0.2f);
    shownRows = (exchangeScrollState != 0) + 4;
    BeginMenuClipLow(0, 51, 320, 189);
    for (i = 0; i < shownRows; i++) {
        entry = exchangeFirstCharacter + i;
        rowX = 0;
        y = i * 47 + exchangeScrollStep * 5 + 52;
        if (exchangeCharacters[entry] != 255) {
            DrawMateriaSlotsLow(rowX + 56, y + 16, (u8 *)(materiaCharacters[exchangeCharacters[entry]].weapon * 44 + (int)&weaponTable[0].materiaSlots), (int *)((int)materiaCharacters + exchangeCharacters[entry] * 132 + 64));
            DrawMateriaSlotsLow(rowX + 56, y + 29, (u8 *)(materiaCharacters[exchangeCharacters[entry]].armor * 36 + (int)&armorTable[0].materiaSlots), (int *)((int)materiaCharacters + exchangeCharacters[entry] * 132 + 96));
            DrawMenuTextLow(rowX + 28, y + 5, (char *)(exchangeCharacters[entry] * 132 + (int)&characterRecords[0].name), 7, 0x3e4ccccd);
            DrawMenuTextLow(rowX + 28, y + 17, materiaMenuTexts, 5, 0x3e4ccccd);
            DrawMenuTextLow(rowX + 28, y + 30, materiaArmorLabel, 5, 0x3e4ccccd);
        }
        SetMenuRect((MenuRects *)windowRect, rowX, y, 180, 47);
        DrawMenuWindowLow((MenuRects *)windowRect, 0.3f);
    }
    EndMenuClipLow();
    if (hiddenCountUsed > 0) {
        materiaBarVisibleRows = 4;
        materiaBarTotalRows = exchangeCharacterCount;
        materiaBarFirstRow = exchangeFirstCharacter;
        materiaBarX = materiaRects->window10X + 5;
        materiaBarY = 55;
        materiaBarWidth = 9;
        materiaBarHeight = 183;
        DrawScrollBarLow((ScrollBar *)&materiaBarVisibleRows, 0x3ecccccd);
    }
    DrawMenuWindowLow((MenuRects *)((int)materiaRects + 80), 0.4f);
}

/* WHAT IT DOES: Draws the list of materia in the exchange screen, on the 320 by 240 screen.
 * HOW: Draws the names of ten rows, eleven while the list is moving, then the bar beside it,
 *      then the picture of each materia. An entry of -1 is empty.
 * Entry: nothing.
 * Exit: nothing; the record of the bar at materiaBarVisibleRows is filled. */
/* @implements 0x00705D8D ff7 DrawExchangeStockListLow */
void DrawExchangeStockListLow(void)
{
    int shownRows;
    int y;
    int x;
    int row;
    int colourHere;

    BeginMenuClipLow(0, 0, 320, 240);
    x = 214;
    y = 58;
    shownRows = (exchangeStockScrollState != 0) + 10;
    for (row = 0; row < shownRows; row++) {
        if (materiaStock[row + exchangeStockFirstRow] != -1) {
            DrawMenuTextLow(x, y + row * 18 + exchangeStockRowStep * 5, (char *)GetMateriaName(materiaStock[row + exchangeStockFirstRow] & 0xff), 7, 0x3e4ccccd);
        }
    }
    materiaBarVisibleRows = 10;
    materiaBarTotalRows = 200;
    materiaBarFirstRow = exchangeStockFirstRow;
    materiaBarX = 309;
    materiaBarY = 55;
    materiaBarWidth = 9;
    materiaBarHeight = 183;
    DrawScrollBarLow((ScrollBar *)&materiaBarVisibleRows, 0x3e4ccccd);
    for (row = 0; row < shownRows; row++) {
        colourHere = GetMateriaColour(materiaStock[row + exchangeStockFirstRow] & 0xff);
        if (materiaStock[row + exchangeStockFirstRow] != -1) {
            DrawMenuSpriteLow(x - 14, y - 2 + row * 18 + exchangeStockRowStep * 5, 128, 32, 16, 16, colourHere, 0, 0, 0x3e4ccccd);
        }
    }
    EndMenuClipLow();
}

/* WHAT IT DOES: Draws the name, the picture and the level of a materia at the top of the
 *      exchange screen, on the 320 by 240 screen.
 * HOW: One star for each level it can have, a bright one for each it has reached. The masters
 *      and enemy skill have no levels. The stars always stand at the same place, only name and
 *      picture follow x and y.
 * Entry: x, y, the materia.
 * Exit: colour of the materia. */
/* @implements 0x00705F35 ff7 DrawExchangeMateriaTitleLow */
int DrawExchangeMateriaTitleLow(int x, int y, int materia)
{
    int i;
    int materiaKind;
    int colour;

    materiaKind = materia & 0xff;
    DrawMenuTextLow(x + 14, y, (char *)GetMateriaName(materia & 0xff), 7, 0x3c23d70a);
    colour = GetMateriaColour(materia & 0xff);
    DrawMenuSpriteLow(x, y - 1, 128, 32, 16, 16, colour, 0, 0, 0x3c23d70a);
    ApplyMateria(materia);
    if (materiaKind != 48 && (materiaKind != 73 && (materiaKind != 90 && materiaKind != 44))) {
        for (i = 0; i < shownMateriaInfo->levelCount; i++) {
            if (i < shownMateriaInfo->level) {
                DrawMenuSpriteLow(i * 13 + 142, 7, 144, 32, 16, 16, colour, 0, 0, 0x3c23d70a);
            } else {
                DrawMenuSpriteLow(i * 13 + 142, 7, 144, 48, 16, 16, colour, 0, 0, 0x3c23d70a);
            }
        }
    }
    return colour;
}

/* WHAT IT DOES: Handles the input of the exchange screen of the materia menu, for one frame.
 * HOW: exchangePart says where the cursor is: 0 a slot, 1 the stock, 2 a row of a character:
 *      name, weapon or armour. Button 32 picks a slot or row, and at the second press exchanges
 *      it with the one under the cursor: a slot with a slot or a place of the stock, a weapon
 *      or armour with another, a name with another name, which moves the materia of both. The
 *      stock can be entered only after a slot was picked. Button 16 puts the materia under the
 *      cursor into the stock. The list of characters moves in eight steps, and no input is
 *      taken while it does. Button 64 drops what was picked; with nothing picked it works out
 *      the values of the party anew and goes back to the materia menu. For an armour slot
 *      button 16 tests the slot at the column of the cursor of the materia menu and not at the
 *      one of this screen, so it can refuse a slot that holds a materia.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00706082 ff7 RunMateriaExchange */
void RunMateriaExchange(void)
{
    int thisOldRow;
    int myOldColumn;
    u8 *thisSlots;
    u8 *otherSlots;
    u8 *pickedSlots;
    int member;
    int hiddenCountUsed;
    int *otherMateria;
    int kept;
    int lastVisibleRow;
    int *ownPicked;

    lastVisibleRow = exchangeCharacterCount > 4 ? 3 : exchangeCharacterCount - 1;
    hiddenCountUsed = exchangeCharacterCount - 4;
    if (!exchangeScrollState) {
        if (AreButtonsPressed(64)) {
            if (!exchangePicked) {
                PlaySoundEffect(4);
                SetMenuClearsScreen(1);
                materiaExchangeOpen = 0;
                materiaMenuState = 8;
                for (member = 0; member < 3; member++) {
                    ComputeMemberStats(member);
                    UpdateCharacterStats(member);
                }
                UpdatePartyWideBonuses();
            } else {
                exchangePicked = 0;
                if (exchangePart == 1) {
                    exchangePart = 0;
                }
            }
        } else {
            if (AreButtonsPressed(16) && !exchangePart) {
                switch (exchangeSlotRow) {
                case 0:
                    thisSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].weapon * 44 + (int)&weaponTable[0].materiaSlots);
                    ownPicked = (int *)((int)&characterRecords[0].weaponMateria + *(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + exchangeSlotColumn * 4);
                    if (thisSlots[exchangeSlotColumn]) {
                        if (*ownPicked != -1) {
                            if (AddMateria(*ownPicked) == -1) {
                                PlaySoundEffect(447);
                                *ownPicked = -1;
                            } else {
                                PlaySoundEffect(3);
                            }
                        } else {
                            PlaySoundEffect(3);
                        }
                    } else {
                        PlaySoundEffect(3);
                    }
                    break;
                case 1:
                    thisSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].armor * 36 + (int)&armorTable[0].materiaSlots);
                    ownPicked = (int *)((int)&characterRecords[0].armorMateria + *(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + exchangeSlotColumn * 4);
                    if (thisSlots[materiaCursorRows[0].nextColumn]) {
                        if (*ownPicked != -1) {
                            if (AddMateria(*ownPicked) == -1) {
                                PlaySoundEffect(447);
                                *ownPicked = -1;
                            } else {
                                PlaySoundEffect(3);
                            }
                        } else {
                            PlaySoundEffect(3);
                        }
                    } else {
                        PlaySoundEffect(3);
                    }
                }
            } else {
                if (AreButtonsPressed(32)) {
                    if (!exchangePicked) {
                        exchangePickedPart = exchangePart;
                        switch (exchangePart) {
                        case 0:
                            if (!exchangeSlotRow) {
                                thisSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].weapon * 44 + (int)&weaponTable[0].materiaSlots);
                            } else {
                                thisSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].armor * 36 + (int)&armorTable[0].materiaSlots);
                            }
                            if (thisSlots[exchangeSlotColumn]) {
                                exchangePickedColumn = exchangeSlotColumn;
                                exchangePickedRow = exchangeSlotRow;
                                exchangePickedCharacter = exchangeFirstCharacter + exchangeCharacterRow;
                                exchangePicked = 1;
                                PlaySoundEffect(1);
                            } else {
                                PlaySoundEffect(3);
                            }
                            break;
                        case 2:
                            exchangePickedColumn = 0;
                            exchangePickedRow = exchangeGearRow;
                            exchangePickedCharacter = exchangeFirstCharacter + exchangeCharacterRow;
                            exchangePicked = 1;
                        }
                    } else {
                        switch (exchangePickedPart) {
                        case 0:
                            if (!exchangePart) {
                                if (!exchangeSlotRow) {
                                    thisSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].weapon * 44 + (int)&weaponTable[0].materiaSlots);
                                } else {
                                    thisSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].armor * 36 + (int)&armorTable[0].materiaSlots);
                                }
                                if (!thisSlots[exchangeSlotColumn]) {
                                    PlaySoundEffect(3);
                                    break;
                                }
                            }
                            if (!exchangePickedRow) {
                                ownPicked = (int *)((int)&characterRecords[0].weaponMateria + exchangeCharacters[exchangePickedCharacter] * 132 + exchangePickedColumn * 4);
                            } else {
                                ownPicked = (int *)((int)&characterRecords[0].armorMateria + exchangeCharacters[exchangePickedCharacter] * 132 + exchangePickedColumn * 4);
                            }
                            switch (exchangePart) {
                            case 0:
                                if (!exchangeSlotRow) {
                                    otherMateria = (int *)((int)&characterRecords[0].weaponMateria + *(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + exchangeSlotColumn * 4);
                                } else {
                                    otherMateria = (int *)((int)&characterRecords[0].armorMateria + *(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + exchangeSlotColumn * 4);
                                }
                                break;
                            case 1:
                                otherMateria = (int *)((int)&materiaStock[0] + (exchangeStockRow + exchangeStockFirstRow) * 4);
                            }
                            kept = *ownPicked;
                            *ownPicked = *otherMateria;
                            *otherMateria = kept;
                            exchangePicked = 0;
                            if (exchangePart == 1) {
                                exchangePart = 0;
                            }
                            break;
                        case 2:
                            switch (exchangePickedRow) {
                            case 0:
                                if (exchangeGearRow) {
                                    PlaySoundEffect(3);
                                    break;
                                }
                                pickedSlots = (u8 *)(characterRecords[exchangeCharacters[exchangePickedCharacter]].weapon * 44 + (int)&weaponTable[0].materiaSlots);
                                ownPicked = (int *)(exchangeCharacters[exchangePickedCharacter] * 132 + (int)&characterRecords[0].weaponMateria);
                                otherSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].weapon * 44 + (int)&weaponTable[0].materiaSlots);
                                otherMateria = (int *)(*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + (int)&characterRecords[0].weaponMateria);
                                ExchangeGearMateria(pickedSlots, otherSlots, ownPicked, otherMateria);
                                pickedSlots = (u8 *)(characterRecords[exchangeCharacters[exchangePickedCharacter]].armor * 36 + (int)&armorTable[0].materiaSlots);
                                ownPicked = (int *)(exchangeCharacters[exchangePickedCharacter] * 132 + (int)&characterRecords[0].armorMateria);
                                otherSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].armor * 36 + (int)&armorTable[0].materiaSlots);
                                otherMateria = (int *)(*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + (int)&characterRecords[0].armorMateria);
                                ExchangeGearMateria(pickedSlots, otherSlots, ownPicked, otherMateria);
                                exchangePicked = 0;
                                break;
                            case 1:
                            case 2:
                                if (!exchangeGearRow) {
                                    PlaySoundEffect(3);
                                } else {
                                    if (exchangePickedRow == 1) {
                                        pickedSlots = (u8 *)(characterRecords[exchangeCharacters[exchangePickedCharacter]].weapon * 44 + (int)&weaponTable[0].materiaSlots);
                                        ownPicked = (int *)(exchangeCharacters[exchangePickedCharacter] * 132 + (int)&characterRecords[0].weaponMateria);
                                    } else {
                                        pickedSlots = (u8 *)(characterRecords[exchangeCharacters[exchangePickedCharacter]].armor * 36 + (int)&armorTable[0].materiaSlots);
                                        ownPicked = (int *)(exchangeCharacters[exchangePickedCharacter] * 132 + (int)&characterRecords[0].armorMateria);
                                    }
                                    if (exchangeGearRow == 1) {
                                        otherSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].weapon * 44 + (int)&weaponTable[0].materiaSlots);
                                        otherMateria = (int *)(*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + (int)&characterRecords[0].weaponMateria);
                                    } else {
                                        otherSlots = (u8 *)(characterRecords[*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow)].armor * 36 + (int)&armorTable[0].materiaSlots);
                                        otherMateria = (int *)(*(u8 *)((char *)exchangeCharacters + exchangeFirstCharacter + exchangeCharacterRow) * 132 + (int)&characterRecords[0].armorMateria);
                                    }
                                    ExchangeGearMateria(pickedSlots, otherSlots, ownPicked, otherMateria);
                                    exchangePicked = 0;
                                }
                            }
                        }
                    }
                } else {
                    switch (exchangePart) {
                    case 0:
                        myOldColumn = exchangeSlotColumn;
                        thisOldRow = exchangeSlotRow;
                        MoveMenuCursor((MenuCursor *)&exchangeSlotColumn);
                        if (IsMenuInputRepeated(0x2000, 4) && myOldColumn == exchangeSlotColumn) {
                            if (exchangePicked) {
                                PlaySoundEffect(1);
                                exchangePart = 1;
                            }
                        } else {
                            if (IsMenuInputRepeated(0x4000, 2) && thisOldRow == exchangeSlotRow) {
                                if (exchangeCharacterRow < lastVisibleRow) {
                                    PlaySoundEffect(1);
                                    exchangeCharacterRow++;
                                    exchangeSlotRow = 0;
                                } else if (exchangeCharacterRow == 3 && exchangeFirstCharacter < hiddenCountUsed) {
                                    PlaySoundEffect(1);
                                    exchangeScrollState = 1;
                                    exchangeScrollStep = -1;
                                    exchangeSlotRow = 0;
                                }
                            } else {
                                if (IsMenuInputRepeated(0x1000, 1) && thisOldRow == exchangeSlotRow) {
                                    if (exchangeCharacterRow) {
                                        PlaySoundEffect(1);
                                        exchangeCharacterRow--;
                                        exchangeSlotRow = 1;
                                    } else if (exchangeFirstCharacter > 0) {
                                        PlaySoundEffect(1);
                                        exchangeScrollState = 2;
                                        exchangeScrollStep = -7;
                                        exchangeFirstCharacter--;
                                        exchangeSlotRow = 1;
                                    }
                                } else {
                                    if (IsMenuInputRepeated(0x8000, 8) && (myOldColumn == exchangeSlotColumn && !exchangePicked)) {
                                        PlaySoundEffect(1);
                                        exchangeGearRow = exchangeSlotRow + 1;
                                        exchangePart = 2;
                                    }
                                }
                            }
                        }
                        break;
                    case 1:
                        MoveMenuCursor((MenuCursor *)exchangeStockCursor);
                        if (IsMenuInputPressed(0x8000, 8) && !exchangeStockScrollState) {
                            PlaySoundEffect(1);
                            exchangePart = 0;
                        }
                        break;
                    case 2:
                        myOldColumn = exchangeGearColumn;
                        thisOldRow = exchangeGearRow;
                        MoveMenuCursor((MenuCursor *)&exchangeGearColumn);
                        if (IsMenuInputPressed(0x2000, 4) && (exchangeGearRow && !exchangePicked)) {
                            PlaySoundEffect(1);
                            exchangePart = 0;
                            exchangeSlotRow = exchangeGearRow - 1;
                        } else {
                            if (IsMenuInputRepeated(0x4000, 2) && thisOldRow == exchangeGearRow) {
                                if (exchangeCharacterRow < lastVisibleRow) {
                                    PlaySoundEffect(1);
                                    exchangeCharacterRow++;
                                    exchangeGearRow = 0;
                                } else if (exchangeCharacterRow == 3 && exchangeFirstCharacter < hiddenCountUsed) {
                                    PlaySoundEffect(1);
                                    exchangeScrollState = 1;
                                    exchangeScrollStep = -1;
                                    exchangeGearRow = 0;
                                }
                            } else {
                                if (IsMenuInputRepeated(0x1000, 1) && thisOldRow == exchangeGearRow) {
                                    if (exchangeCharacterRow) {
                                        PlaySoundEffect(1);
                                        exchangeCharacterRow--;
                                        exchangeGearRow = 2;
                                    } else if (exchangeFirstCharacter > 0) {
                                        PlaySoundEffect(1);
                                        exchangeScrollState = 2;
                                        exchangeScrollStep = -7;
                                        exchangeFirstCharacter--;
                                        exchangeGearRow = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        switch (exchangeScrollState) {
        case 2:
            exchangeScrollStep++;
            if (!exchangeScrollStep) {
                exchangeScrollStep = 0;
                exchangeScrollState = exchangeScrollStep;
            }
            break;
        case 1:
            exchangeScrollStep--;
            if (exchangeScrollStep == -8) {
                exchangeFirstCharacter++;
                exchangeScrollStep = 0;
                exchangeScrollState = exchangeScrollStep;
            }
        }
    }
}

/* WHAT IT DOES: Exchanges the materia of two weapons or armours.
 * HOW: Goes through the eight places and exchanges only where both have a slot; the rest stays
 *      where it is.
 * Entry: slot kinds of the first and of the second, materia of the first and of the second.
 * Exit: nothing. */
/* @implements 0x00706D90 ff7 ExchangeGearMateria */
void ExchangeGearMateria(u8 *firstSlots, u8 *secondSlots, int *firstMateria, int *secondMateria)
{
    int i;
    int kept;

    for (i = 0; i < 8; i++) {
        if (firstSlots[i] && secondSlots[i]) {
            kept = firstMateria[i];
            firstMateria[i] = secondMateria[i];
            secondMateria[i] = kept;
        }
    }
}

/* WHAT IT DOES: Notes that the materia menu is closed.
 * HOW: Clears materiaMenuOpen, which nothing reads.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00706DFC ff7 CloseMateriaMenu */
void CloseMateriaMenu(void)
{
    materiaMenuOpen = 0;
}

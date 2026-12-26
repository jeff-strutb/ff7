/* What a member can do with the materia worn: the windows of commands, magic, summons and enemy
 * skills that Check opens. */
#include "materia_menu.h"

#define ROWS_SEEN 3
#define MAGIC_COLUMNS 3
#define SKILL_COLUMNS 2

/*
 * @routine eqipmenu 801D2EB4 MateriaMenuDrawNothing
 * WHAT IT DOES: Nothing.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void MateriaMenuDrawNothing(void)
{
}

/*
 * @routine eqipmenu 801D2EBC GetMateriaHelpText
 * WHAT IT DOES: Gives the help text of a materia or of a command.
 * HOW: The kernel has the texts. For any other choice the result is not set.
 * Entry: 1 materia, 0 command; its number. Exit: the text.
 */
u8 *GetMateriaHelpText(s32 which, s32 number)
{
    u8 *text;

    switch (which) {
    case 1:
        text = GetKernelText(TEXTS_MATERIA, number, TEXT_HELP);
        break;
    case 0:
        text = GetKernelText(TEXTS_COMMANDS, number, TEXT_HELP);
        break;
    }
    return text;
}

/*
 * @routine eqipmenu 801D2EFC DrawMemberCommandsLow
 * WHAT IT DOES: Draws the window with the member's commands.
 * HOW: Four rows to a column. The window is as wide as the number of columns asks.
 * Entry: materia_member the member. Exit: nothing.
 */
void DrawMemberCommandsLow(void)
{
    RECT area;                          /* the American release does not use it */
    RECT window;
    Member *member;
    s32 columns;
    s32 column;
    s32 row;
    s32 gap;

    member = &memberBattleRecords[materia_member];
    columns = member->commandColumns;
    for (column = 0; column < columns; column++) {
        for (row = 0; row < 4; row++) {
            if (member->commands[row + column * 4].id != NOTHING) {
                gap = columns > 1 && column > 0 ? 8 : 0;
#ifdef JAPAN
                DrawMenuSignsLow(ability_windows[0].x + 6 + column * 44 + gap, ability_windows[0].y + row * 12 + 7,
#else
                DrawMenuTextLow(ability_windows[0].x + 6 + column * 44 + gap, ability_windows[0].y + row * 12 + 5,
#endif
                              GetKernelText(TEXTS_COMMANDS, member->commands[row + column * 4].id, TEXT_NAME), COLOUR_WHITE);
            }
        }
    }
#ifdef JAPAN
    area.x = 0;
    area.y = 0;
    area.w = 255;
    area.h = 255;
    DrawModeAdd(0, 1, 127, &area);
#endif
    SetMenuRect(&window, ability_windows[0].x, ability_windows[0].y, command_window_widths[columns - 1], ability_windows[0].h);
    DrawMenuWindowLow(&window);
}

/*
 * @routine eqipmenu 801D3074 DrawMemberMagicListLow
 * WHAT IT DOES: Draws the member's magic: three rows of three, a scroll bar and the box with the costs.
 * HOW: An arrow stands beside a spell that All or Quadra Magic can send at more than one. While the list
 *      slides, a fourth row is drawn and cut off by the drawing area.
 * Entry: the kernel's data of these attacks, not used. Exit: nothing.
 */
void DrawMemberMagicListLow(Attack *attacks)
{
    RECT area;
    RECT window;
    ScrollBar bar;
    s32 first;
    SpellLine *lines;
    s32 rows;
    s32 row;
    s32 column;
    s32 linked;

    area.x = 0;
    area.y = 5;
    area.w = 364;
    area.h = 219;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    bar.visibleRows = ROWS_SEEN;
    bar.totalRows = 18;
    bar.firstRow = materia_cursors[STEP_MAGIC].firstRow;
    bar.x = ability_windows[1].x + 238;
    bar.y = ability_windows[1].y + 3;
    bar.w = 10;
    bar.h = 50;
    DrawScrollBarLow(&bar);
    lines = memberBattleRecords[materia_member].spells;
    rows = ROWS_SEEN + 1;
    if (materia_cursors[STEP_MAGIC].scrollState == 0) {
        rows = ROWS_SEEN;
    }
    first = materia_cursors[STEP_MAGIC].firstRow * MAGIC_COLUMNS;
    for (row = 0; row < rows; row++) {
        for (column = 0; column < MAGIC_COLUMNS; column++) {
            if (lines[row * MAGIC_COLUMNS + column + first].id != NOTHING) {
                DrawMenuTextLow(ability_windows[1].x + 24 + column * 78 - SPELL_LEFT,
                              ability_windows[1].y + 6 + row * 16 + materia_cursors[STEP_MAGIC].rowStep * 4,
                              GetKernelText(TEXTS_MAGIC, lines[row * MAGIC_COLUMNS + column + first].id, TEXT_NAME), COLOUR_WHITE);
            }
        }
    }
    for (row = 0; row < rows; row++) {
        for (column = 0; column < MAGIC_COLUMNS; column++) {
            if (lines[row * MAGIC_COLUMNS + (column + first)].id != NOTHING) {
                if ((lines[row * MAGIC_COLUMNS + (column + first)].uses != 0
                     || lines[row * MAGIC_COLUMNS + (column + first)].quadraUses != 0)
                    && lines[row * MAGIC_COLUMNS + (column + first)].targetFlags & 4
                    && lines[row * MAGIC_COLUMNS + (column + first)].targetFlags & 8) {
                    linked = 1;
                } else {
                    linked = 0;
                }
                if (linked) {
                    DrawMenuSpriteLow(ability_windows[1].x + 68 + column * 78 + ARROW_RIGHT,
                                  ability_windows[1].y + 8 + row * 16 + materia_cursors[STEP_MAGIC].rowStep * 4,
                                  128, 8, 8, 8, 2, 0);
                }
            }
        }
    }
    area.x = 0;
    area.y = ability_windows[1].y + 3;
    area.w = 364;
    area.h = ability_windows[1].h - 6;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    column = ability_windows[1].x + ability_windows[1].w;
    row = ability_windows[1].y;
    DrawAbilityCostLow(column, row,
                  materia_cursors[STEP_MAGIC].column + materia_cursors[STEP_MAGIC].row * MAGIC_COLUMNS
                      + materia_cursors[STEP_MAGIC].firstRow * MAGIC_COLUMNS,
                  materia_member, 0);
    area.x = 0;
    area.y = 0;
    area.w = 255;
    area.h = 255;
    DrawModeAdd(0, 1, 127, &area);
    DrawMenuWindowLow(&ability_windows[1]);
    SetMenuRect(&window, column, row, ability_windows[2].w, ability_windows[2].h);
    DrawMenuWindowLow(&window);
}

/*
 * @routine eqipmenu 801D3490 DrawMemberSummonListLow
 * WHAT IT DOES: Draws the member's summons: three rows, a scroll bar and the box with the costs.
 * HOW: As for magic, with one name in a row. The Japanese release has two.
 * Entry: the kernel's data of these attacks, not used. Exit: nothing.
 */
void DrawMemberSummonListLow(Attack *attacks)
{
    RECT area;
    RECT window;
    ScrollBar bar;
    SpellLine *lines;
    s32 rows;
    s32 row;
    s32 column;                         /* of the list, later the left end of the box with the costs */
    s32 first;

    area.x = 0;
    area.y = 5;
    area.w = 364;
    area.h = 219;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    bar.visibleRows = ROWS_SEEN;
    bar.totalRows = SUMMON_LINES / SUMMON_COLUMNS;
    bar.firstRow = materia_cursors[STEP_SUMMONS].firstRow;
    bar.x = ability_windows[1].x + 238;
    bar.y = ability_windows[1].y + 3;
    bar.w = 10;
    bar.h = 50;
    DrawScrollBarLow(&bar);
    lines = &memberBattleRecords[materia_member].spells[FIRST_SUMMON];
    rows = ROWS_SEEN + 1;
    if (materia_cursors[STEP_SUMMONS].scrollState == 0) {
        rows = ROWS_SEEN;
    }
    first = materia_cursors[STEP_SUMMONS].firstRow * SUMMON_COLUMNS;
    for (row = 0; row < rows; row++) {
#ifdef JAPAN
        for (column = 0; column < SUMMON_COLUMNS; column++) {
            if (lines[row * SUMMON_COLUMNS + column + first].id != NOTHING) {
                DrawMenuTextLow(ability_windows[1].x + 24 + column * 120,
                              ability_windows[1].y + 6 + row * 16 + materia_cursors[STEP_SUMMONS].rowStep * 4,
                              GetKernelText(TEXTS_SUMMONS, lines[row * SUMMON_COLUMNS + column + first].id, TEXT_NAME), COLOUR_WHITE);
            }
        }
#else
        if (lines[row + first].id != NOTHING) {
            DrawMenuTextLow(ability_windows[1].x + 56,
                          ability_windows[1].y + 6 + row * 16 + materia_cursors[STEP_SUMMONS].rowStep * 4,
                          GetKernelText(TEXTS_SUMMONS, lines[row + first].id, TEXT_NAME), COLOUR_WHITE);
        }
#endif
    }
    area.x = 0;
    area.y = ability_windows[1].y + 3;
    area.w = 364;
    area.h = ability_windows[1].h - 6;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    column = ability_windows[1].x + ability_windows[1].w;
    row = ability_windows[1].y;
    DrawAbilityCostLow(column, row,
                  materia_cursors[STEP_SUMMONS].column + materia_cursors[STEP_SUMMONS].row * SUMMON_COLUMNS
                      + materia_cursors[STEP_SUMMONS].firstRow * SUMMON_COLUMNS,
                  materia_member, 1);
    area.x = 0;
    area.y = 0;
    area.w = 255;
    area.h = 255;
    DrawModeAdd(0, 1, 127, &area);
    DrawMenuWindowLow(&ability_windows[1]);
    SetMenuRect(&window, column, row, ability_windows[2].w, ability_windows[2].h);
    DrawMenuWindowLow(&window);
}

/*
 * @routine eqipmenu 801D373C DrawMemberEnemySkillListLow
 * WHAT IT DOES: Draws the member's enemy skills: three rows of two, a scroll bar and the box with the costs.
 * HOW: As for magic, with two names in a row.
 * Entry: the kernel's data of these attacks, not used. Exit: nothing.
 */
void DrawMemberEnemySkillListLow(Attack *attacks)
{
    RECT area;
    RECT window;
    ScrollBar bar;
    SpellLine *lines;
    s32 rows;
    s32 row;
    s32 column;
    s32 first;

    area.x = 0;
    area.y = 5;
    area.w = 364;
    area.h = 219;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    bar.visibleRows = ROWS_SEEN;
    bar.totalRows = ENEMY_SKILL_LINES / SKILL_COLUMNS;
    bar.firstRow = materia_cursors[STEP_ENEMY_SKILLS].firstRow;
    bar.x = ability_windows[1].x + 238;
    bar.y = ability_windows[1].y + 3;
    bar.w = 10;
    bar.h = 50;
    DrawScrollBarLow(&bar);
    lines = &memberBattleRecords[materia_member].spells[FIRST_ENEMY_SKILL];
    rows = ROWS_SEEN + 1;
    if (materia_cursors[STEP_ENEMY_SKILLS].scrollState == 0) {
        rows = ROWS_SEEN;
    }
    first = materia_cursors[STEP_ENEMY_SKILLS].firstRow * SKILL_COLUMNS;
    for (row = 0; row < rows; row++) {
        for (column = 0; column < SKILL_COLUMNS; column++) {
            if (lines[row * SKILL_COLUMNS + column + first].id != NOTHING) {
                DrawMenuTextLow(ability_windows[1].x + 24 + column * 120,
                              ability_windows[1].y + 6 + row * 16 + materia_cursors[STEP_ENEMY_SKILLS].rowStep * 4,
                              GetKernelText(TEXTS_ENEMY_SKILLS, lines[row * SKILL_COLUMNS + column + first].id, TEXT_NAME), COLOUR_WHITE);
            }
        }
    }
    area.x = 0;
    area.y = ability_windows[1].y + 3;
    area.w = 364;
    area.h = ability_windows[1].h - 6;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    column = ability_windows[1].x + ability_windows[1].w;
    row = ability_windows[1].y;
    DrawAbilityCostLow(column, row,
                  materia_cursors[STEP_ENEMY_SKILLS].column + materia_cursors[STEP_ENEMY_SKILLS].row * SKILL_COLUMNS
                      + materia_cursors[STEP_ENEMY_SKILLS].firstRow * SKILL_COLUMNS,
                  materia_member, 2);
    area.x = 0;
    area.y = 0;
    area.w = 255;
    area.h = 255;
    DrawModeAdd(0, 1, 127, &area);
    DrawMenuWindowLow(&ability_windows[1]);
    SetMenuRect(&window, column, row, ability_windows[2].w, ability_windows[2].h);
    DrawMenuWindowLow(&window);
}

/*
 * @routine eqipmenu 801D3A24 ClearUselessAll
 * WHAT IT DOES: Takes the uses of All away from spells that cannot be sent at more than one.
 * HOW: It looks at the flags for the target of all spells of the party. Both bits 2 and 3 must be set.
 * Entry: nothing. Exit: the uses in the members' lists.
 */
void ClearUselessAll(void)
{
    SpellLine *lines;
    s32 member;
    s32 i;

    for (member = 0; member < PARTY_SIZE; member++) {
        lines = memberBattleRecords[member].spells;
        for (i = 0; i < MAGIC_LINES; i++) {
            if (lines[i].id != NOTHING && lines[i].uses != 0
                && (!(lines[i].targetFlags & 4) || !(lines[i].targetFlags & 8))) {
                lines[i].uses = 0;
            }
        }
    }
}

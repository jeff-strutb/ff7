/* @build old late G8 */
/* Loads one of the menu programs and runs it: naming, party, shop, saving, and what the field and the
 * battle leave to them. Also a start for tests. */
#include "menu_records.h"

/* The menu programs by their number. */
#define PROGRAM_EQUIPMENT 1
#define PROGRAM_SAVE 10
#define PROGRAM_BATTLE 12
#define PROGRAM_NAME 13
#define PROGRAM_PARTY 14
#define PROGRAM_SHOP 15
#define PROGRAM_LOAD 16

#define ALL_LINES 255

/* The programs lie at the same address, so these are never there together. */
extern void RunNameMenu(s32 character);
extern void RunPhsMenu(s32 mode);
extern void RunShopMenu(s32 shop);
extern s32 RunLoadMenu(void);
extern void RunSaveMenu(void);
extern void StealBestMateria(void);
extern void ReturnStolenMateria(void);
extern void UnequipCharacter(s32 character);
extern void RestorePartyAfterFlashback(s32 value);
extern void StorePartyForFlashback(s32 value);
extern void ItemMenuLoadPicture(void);
extern void ScaleHitPoints(void);
extern void CheckMateriaSet(s32 value);
extern void TradeMateriaSet(s32 value);

extern s32 RunMainMenu(u8 *message);
extern s32 stored_level_characters[];                /* the eight characters whose levels the scripts read */
extern s16 item_stock[];                /* the stock of items, here with a sign */
extern u8 stored_levels[];
extern u16 available_characters[];

/*
 * @routine main 80024D88 NameMenuRun
 * WHAT IT DOES: Lets the player name a character.
 * HOW: Loads the program, waits for its end and half a second, and runs it.
 * Entry: the character. Exit: nothing.
 */
void NameMenuRun(s32 character)
{
    MenuProgramLoad(PROGRAM_NAME);
    while (DiscStep()) {
    }
    VSync(30);
    RunNameMenu(character);
}

/*
 * @routine main 80024DD4 PartyMenuRun
 * WHAT IT DOES: Lets the player choose the party.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: how the menu is opened. Exit: nothing.
 */
void PartyMenuRun(s32 mode)
{
    MenuProgramLoad(PROGRAM_PARTY);
    while (DiscStep()) {
    }
    RunPhsMenu(mode);
}

/*
 * @routine main 80024E18 ShopMenuRun
 * WHAT IT DOES: Opens a shop.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: the shop's number. Exit: nothing.
 */
void ShopMenuRun(s32 shop)
{
    MenuProgramLoad(PROGRAM_SHOP);
    while (DiscStep()) {
    }
    RunShopMenu(shop);
}

/*
 * @routine main 80024E5C LoadMenuRun
 * WHAT IT DOES: Lets the player load a saved game.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: nothing. Exit: what the program answers.
 */
s32 LoadMenuRun(void)
{
    MenuProgramLoad(PROGRAM_LOAD);
    while (DiscStep()) {
    }
    return RunLoadMenu();
}

/*
 * @routine main 80024E94 SaveMenuRun
 * WHAT IT DOES: Lets the player save the game.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: nothing. Exit: nothing.
 */
void SaveMenuRun(void)
{
    MenuProgramLoad(PROGRAM_SAVE);
    while (DiscStep()) {
    }
    RunSaveMenu();
}

/*
 * @routine main 80024ECC MateriaStealRun
 * WHAT IT DOES: Takes all materia away from the party, as Yuffie does.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: nothing. Exit: nothing.
 */
void MateriaStealRun(void)
{
    MenuProgramLoad(PROGRAM_EQUIPMENT);
    while (DiscStep()) {
    }
    StealBestMateria();
}

/*
 * @routine main 80024F04 MateriaReturnRun
 * WHAT IT DOES: Gives the materia back that was taken.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: nothing. Exit: nothing.
 */
void MateriaReturnRun(void)
{
    MenuProgramLoad(PROGRAM_EQUIPMENT);
    while (DiscStep()) {
    }
    ReturnStolenMateria();
}

/*
 * @routine main 80024F3C CharacterUnequipRun
 * WHAT IT DOES: Takes the equipment of a character off.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: the character. Exit: nothing.
 */
void CharacterUnequipRun(s32 character)
{
    MenuProgramLoad(PROGRAM_EQUIPMENT);
    while (DiscStep()) {
    }
    UnequipCharacter(character);
}

/*
 * @routine main 80024F80 FlashbackPartyRestoreRun
 * WHAT IT DOES: Gives the party back that was kept for a flashback.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: a value for the program. Exit: nothing.
 */
void FlashbackPartyRestoreRun(s32 value)
{
    MenuProgramLoad(PROGRAM_EQUIPMENT);
    while (DiscStep()) {
    }
    RestorePartyAfterFlashback(value);
}

/*
 * @routine main 80024FC4 FlashbackPartyStoreRun
 * WHAT IT DOES: Keeps the party while a flashback runs.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: a value for the program. Exit: nothing.
 */
void FlashbackPartyStoreRun(s32 value)
{
    MenuProgramLoad(PROGRAM_EQUIPMENT);
    while (DiscStep()) {
    }
    StorePartyForFlashback(value);
}

/*
 * @routine main 80025008 ItemMenuPictureRun
 * WHAT IT DOES: Runs a part of the equipment program that a new game needs.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: nothing. Exit: nothing.
 */
void ItemMenuPictureRun(void)
{
    MenuProgramLoad(PROGRAM_EQUIPMENT);
    while (DiscStep()) {
    }
    ItemMenuLoadPicture();
}

/*
 * @routine main 80025040 StoreCharacterLevels
 * WHAT IT DOES: Writes the levels of the characters met so far where the field scripts read them.
 * HOW: Goes through eight characters. The bits say who was met.
 * Entry: nothing. Exit: nothing.
 */
void StoreCharacterLevels(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (available_characters[0] >> stored_level_characters[i] & 1) {
            stored_levels[i] = character_records[stored_level_characters[i]].level;
        }
    }
}

/*
 * @routine main 800250B4 HitPointsScaleRun
 * WHAT IT DOES: Scales hit points.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: nothing. Exit: nothing.
 */
void HitPointsScaleRun(void)
{
    MenuProgramLoad(PROGRAM_BATTLE);
    while (DiscStep()) {
    }
    ScaleHitPoints();
}

/*
 * @routine main 800250EC MasteredMateriaCheckRun
 * WHAT IT DOES: Looks for mastered materia.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: a value for the program. Exit: nothing.
 */
void MasteredMateriaCheckRun(s32 value)
{
    MenuProgramLoad(PROGRAM_BATTLE);
    while (DiscStep()) {
    }
    CheckMateriaSet(value);
}

/*
 * @routine main 80025130 MasteredMateriaTradeRun
 * WHAT IT DOES: Trades mastered materia.
 * HOW: Loads the program, waits for its end and runs it.
 * Entry: a value for the program. Exit: nothing.
 */
void MasteredMateriaTradeRun(s32 value)
{
    MenuProgramLoad(PROGRAM_BATTLE);
    while (DiscStep()) {
    }
    TradeMateriaSet(value);
}

/*
 * @routine main 80025174 MenuTestStart
 * WHAT IT DOES: A start for tests: opens a menu by the button that is held.
 * HOW: L1 the first shop; R1 loads a game, puts 99 of six items into the last places of the stock and
 * saves; L2 the party; R2 names all characters; no button the main menu with all its lines.
 * Entry: nothing. Exit: nothing.
 */
void MenuTestStart(void)
{
    s32 buttons;
    s32 i;
    s32 j;
    s32 last;

    buttons = PadReadBoth();
    if (buttons & BUTTON_L1) {
        ShopMenuRun(0);
    } else if (buttons & BUTTON_R1) {
        LoadMenuRun();
        for (i = 0; i < 5; i++) {
            last = ITEM_PLACES - 1 - i * 6;
            for (j = 0; j < 6; j++) {
                item_stock[last - j] = (j + 71) | 99 << ITEM_COUNT_SHIFT;
            }
        }
        SaveMenuRun();
    } else if (buttons & BUTTON_L2) {
        PartyMenuRun(0);
    } else if (buttons & BUTTON_R2) {
        for (i = 0; i < 9; i++) {
            NameMenuRun(i);
        }
        NameMenuRun(100);
    } else {
        visible_menu_items_low[0] = ALL_LINES;
        visible_menu_items_high = ALL_LINES;
        RunMainMenu(0);
    }
}

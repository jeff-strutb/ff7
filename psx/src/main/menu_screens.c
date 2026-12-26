/* @build old late G8 */
/* Opens the menus' screens: the two pictures that are drawn in turn, and the program of each menu. */
#include "menu_records.h"

/* Pairs of words: where a menu program lies on the disc, and how long it is. */
extern s32 menu_program_files[];

/*
 * @routine main 80021044 MenuPicturesSetUp
 * WHAT IT DOES: Sets up the two pictures that a menu draws in turn, and clears the screen.
 * HOW: Clears the whole area once, puts the pictures one above the other, each shown while the other is
 * drawn, both with a black ground. The page's kind depends on the graphics chip.
 * Entry: two drawing records, two display records. Exit: the screen is on.
 */
void MenuPicturesSetUp(DRAWENV *draw, DISPENV *show)
{
    VSync(0);
    SetDefDrawEnv(draw, 0, 0, 384, 472);
    draw->dfe = 1;
    draw->isbg = 1;
    PutDrawEnv(draw);
    VSync(0);
    SetDefDrawEnv(&draw[0], 0, 8, 384, 224);
    SetDefDrawEnv(&draw[1], 0, 240, 384, 224);
    SetDefDispEnv(&show[0], 0, 232, 364, 240);
    SetDefDispEnv(&show[1], 0, 0, 364, 240);
    draw[0].isbg = draw[1].isbg = 1;
    draw[0].dfe = draw[1].dfe = 1;
    draw[0].dtd = draw[1].dtd = 1;
    SET_RGB(&draw[0], 0, 0, 0);
    SET_RGB(&draw[1], 0, 0, 0);
    draw[0].tpage = draw[1].tpage = GetGraphType() == 1 || GetGraphType() == 2 ? 175 : 63;
    VSync(0);
    PutDispEnv(show);
    PutDrawEnv(draw);
    SetDispMask(1);
}

/*
 * @routine main 800211B8 MenuProgramSetPlace
 * WHAT IT DOES: Says where in memory the menu programs are to be loaded.
 * HOW: Keeps the address.
 * Entry: the address. Exit: nothing.
 */
void MenuProgramSetPlace(s32 place)
{
    menu_program_place = place;
}

/*
 * @routine main 800211C4 MenuProgramLoad
 * WHAT IT DOES: Loads a menu program.
 * HOW: Asks for the file and looks once whether the disc is busy. The caller has to wait for the end.
 * Entry: the program's number. Exit: nothing.
 */
void MenuProgramLoad(s32 program)
{
    DiscRead(menu_program_files[program * 2], menu_program_files[program * 2 + 1], (void *)menu_program_place, 0);
    DiscStep();
}

/*
 * @routine main 8002120C SetMenuScreen
 * WHAT IT DOES: Changes to another screen of the menu and loads its program.
 * HOW: Keeps the old screen. The main menu itself has no program, and screens 3 and 4 share one, so
 * nothing is loaded between these two.
 * Entry: the screen's number. Exit: nothing.
 */
void SetMenuScreen(s32 screen)
{
    last_menu_screen = menu_screen;
    menu_screen = screen;
    if (screen != 0 && ((last_menu_screen != 3 && last_menu_screen != 4) || (screen != 3 && screen != 4))) {
        MenuProgramLoad(screen);
    }
}

/*
 * @routine main 80021258 GetMateriaName
 * WHAT IT DOES: Gives the name of a materia.
 * HOW: Asks for the text of its kind.
 * Entry: the materia's number. Exit: the name.
 */
u8 *GetMateriaName(s32 materia)
{
    return GetKernelText(TEXT_MATERIA, materia, TEXT_NAME);
}

/*
 * @routine main 80021280 GetItemName
 * WHAT IT DOES: Gives the name of an item.
 * HOW: Asks for the text of its kind.
 * Entry: the item's number. Exit: the name.
 */
u8 *GetItemName(s32 item)
{
    return GetKernelText(TEXT_ITEM, item, TEXT_NAME);
}

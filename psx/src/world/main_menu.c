/* The same code as main/main_menu.c, with the addresses of world (tools/clone.py). */
/* @build old late G8 */
#include "ff7.h"
extern DRAWENV world_lift_step[];
extern DISPENV world_view_matrix[];
extern void SetTransMatrix(DRAWENV *env);
extern void SetRotMatrix(DISPENV *env);
extern void SetWorldViewMatrix(void);

/*
 * @routine world 800A2040 SetWorldViewMatrix
 * WHAT IT DOES: Calls SetRotMatrix, then SetTransMatrix.
 * HOW: The same few steps as MainMenuShowLastPicture of main.
 * Entry and exit: those of what it calls.
 */
void SetWorldViewMatrix(void)
{
    SetRotMatrix(&world_view_matrix[0]);
    SetTransMatrix(&world_lift_step[1]);
}

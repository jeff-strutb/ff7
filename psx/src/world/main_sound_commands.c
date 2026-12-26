/* The same code as main/sound_commands.c, with the addresses of world (tools/clone.py). */
#include "ff7.h"
void CancelWorldBlockLoad(void);
void FinishWorldBlockLoad(void);
void SearchChocoboPath(void);
void RunChocoboPathSearch(void);

/*
 * @routine world 800A7F18 FinishWorldBlockLoad
 * WHAT IT DOES: Calls CancelWorldBlockLoad, which stops the loading of map sections and gives up the one that is being read.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void FinishWorldBlockLoad(void)
{
    CancelWorldBlockLoad();
}

/*
 * @routine world 800B22E4 RunChocoboPathSearch
 * WHAT IT DOES: Calls SearchChocoboPath, which does one step of the search for the path.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void RunChocoboPathSearch(void)
{
    SearchChocoboPath();
}

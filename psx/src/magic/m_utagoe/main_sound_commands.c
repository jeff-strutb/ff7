/* The same code as main/sound_commands.c, with the addresses of m_utagoe (tools/clone.py). */
#include "ff7.h"
void StartSongNotes(void);
void StartSongEffect(void);

/*
 * @routine m_utagoe 801B0054 StartSongEffect
 * WHAT IT DOES: Calls StartSongNotes, which begins the song.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSongEffect(void)
{
    StartSongNotes();
}

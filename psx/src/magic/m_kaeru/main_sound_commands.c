/* The same code as main/sound_commands.c, with the addresses of m_kaeru (tools/clone.py). */
#include "ff7.h"
void BeginFrogSong(void);
void StartFrogSongEffect(void);

/*
 * @routine m_kaeru 801B0054 StartFrogSongEffect
 * WHAT IT DOES: Calls BeginFrogSong, which starts Frog Song.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFrogSongEffect(void)
{
    BeginFrogSong();
}

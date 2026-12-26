/* The same code as main/sound_commands.c, with the addresses of m_hatena (tools/clone.py). */
#include "ff7.h"
void BeginQuestionMarks(void);
void StartQuestionMarksEffect(void);

/*
 * @routine m_hatena 801B0054 StartQuestionMarksEffect
 * WHAT IT DOES: Calls BeginQuestionMarks, which starts the tasks of the skill ????, takes its target and plays its sound.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartQuestionMarksEffect(void)
{
    BeginQuestionMarks();
}

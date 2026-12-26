/* The same code as battle/summon_effects.c, with the addresses of battle (tools/clone.py). */
#include "ff7.h"
typedef void (*Task)(void);
extern s32 StartEffectTask(Task task);
void ShortScreenFadeTask(void);
extern s32 PacketPlaceSet(Task task);
void window_packet_buffers(void);
extern s32 GetTextWidthLow(Task task);
void worry_answer_text(void);

/*
 * @routine battle 800D7340 StartShortScreenFade
 * WHAT IT DOES: Starts the task that turns the screen white for two pictures. Nothing is known to call it.
 * HOW: As an effect task, ShortScreenFadeTask.
 * Entry: nothing. Exit: nothing.
 */
void StartShortScreenFade(void)
{
    StartEffectTask(ShortScreenFadeTask);
}

/*
 * @routine battle 800DBF54 BattleMenuPrepareDraw
 * WHAT IT DOES: Calls PacketPlaceSet, which says where the next packets are to be made.
 * HOW: The same few steps as StartSummonIntro of battle.
 * Entry and exit: those of what it calls.
 */
void BattleMenuPrepareDraw(void)
{
    PacketPlaceSet(window_packet_buffers);
}

#ifndef JAPAN
/*
 * @us-routine battle 800E6820 GetWorryAnswerWidthLow
 * WHAT IT DOES: Calls GetTextWidthLow, which measures how wide a text is.
 * HOW: The same few steps as StartSummonIntro of battle.
 * Entry and exit: those of what it calls.
 */
void GetWorryAnswerWidthLow(void)
{
    GetTextWidthLow(worry_answer_text);
}
#endif

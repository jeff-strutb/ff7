/* The same code as magic/m_alex/camera_script.c, with the addresses of m_garyu (tools/clone.py). */
#include "ff7.h"
extern u8 finishing_touch_movements[];
extern void StartFinishingTouchTasks(void);
extern void ResumeFinishingTouch(void);

/*
 * @routine m_garyu 801B0060 StartFinishingTouch
 * WHAT IT DOES: Calls StartFinishingTouchTasks, which starts the first part of Finishing Touch.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartFinishingTouch(void)
{
    StartFinishingTouchTasks();
    return finishing_touch_movements;
}

/*
 * @routine m_garyu 801B0088 ContinueFinishingTouch
 * WHAT IT DOES: Calls ResumeFinishingTouch, which lets the second part of Finishing Touch run.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *ContinueFinishingTouch(void)
{
    ResumeFinishingTouch();
    return finishing_touch_movements;
}

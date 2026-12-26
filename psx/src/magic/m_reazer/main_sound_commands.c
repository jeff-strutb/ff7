/* The same code as main/sound_commands.c, with the addresses of m_reazer (tools/clone.py). */
#include "ff7.h"
void BeginLaserSkill(void);
void StartLaserSkillEffect(void);

/*
 * @routine m_reazer 801B0088 StartLaserSkillEffect
 * WHAT IT DOES: Calls BeginLaserSkill, which begins the enemy skill Laser.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartLaserSkillEffect(void)
{
    BeginLaserSkill();
}

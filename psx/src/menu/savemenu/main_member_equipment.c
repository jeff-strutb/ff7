/* The same code as main/member_equipment.c, with the addresses of savemenu (tools/clone.py). */
/* @build old late G8 */
#include "ff7.h"
extern void RunSoundCommand(void);
extern void PlaySaveMenuSound(u16 sound);
#define PLAY_IN_MIDDLE 48               /* the sound driver's commands */
extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern void PlayLoadMenuSound(u16 sound);

/*
 * @routine savemenu 801D0408 PlaySaveMenuSound
 * WHAT IT DOES: Plays a sound effect of the menus.
 * HOW: Gives the sound driver its command with the number for both sides.
 * Entry: the sound's number. Exit: nothing.
 */
void PlaySaveMenuSound(u16 sound)
{
    sound_command = PLAY_IN_MIDDLE;
    sound_first_value = sound;
    sound_second_value = sound;
    RunSoundCommand();
}

/*
 * @routine savemenu 801D2B58 PlayLoadMenuSound
 * WHAT IT DOES: Plays a sound effect of the menus.
 * HOW: Gives the sound driver its command with the number for both sides.
 * Entry: the sound's number. Exit: nothing.
 */
void PlayLoadMenuSound(u16 sound)
{
    sound_command = PLAY_IN_MIDDLE;
    sound_first_value = sound;
    sound_second_value = sound;
    RunSoundCommand();
}

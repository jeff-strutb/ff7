/* The same code as menu/cnfgmenu/settings_menu.c, with the addresses of savemenu (tools/clone.py). */
#include "ff7.h"
#define SOUND_STEREO 128
#define SOUND_MONO 129
#define SOUND_WIDE 130
extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern void RunSoundCommand(void);

/*
 * @routine savemenu 801D2D10 SoundSetSpeakers
 * WHAT IT DOES: Tells the sound driver how to use the two speakers.
 * HOW: Each setting has a command of its own. The driver is called for any other number too.
 * Entry: 0 mono, 1 stereo, 2 wide. Exit: nothing.
 */
void SoundSetSpeakers(s32 setting)
{
    switch (setting) {
    case 0:
        sound_command = SOUND_MONO;
        sound_first_value = SOUND_MONO;
        sound_second_value = SOUND_MONO;
        break;
    case 1:
        sound_command = SOUND_STEREO;
        sound_first_value = SOUND_STEREO;
        sound_second_value = SOUND_STEREO;
        break;
    case 2:
        sound_command = SOUND_WIDE;
        sound_first_value = SOUND_WIDE;
        sound_second_value = SOUND_WIDE;
        break;
    }
    RunSoundCommand();
}

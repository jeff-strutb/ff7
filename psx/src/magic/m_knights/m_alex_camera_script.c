/* The same code as magic/m_alex/camera_script.c, with the addresses of m_knights (tools/clone.py). */
#include "ff7.h"
extern s16 camera_script_variables[];

/*
 * @routine m_knights 801B1E40 ReadKnightsCameraFrames
 * WHAT IT DOES: Reads the next number of a script.
 * HOW: A number below zero stands for a variable, whose value is given in its place.
 * Entry: where the script's place is kept. Exit: the number; the place moves on.
 */
s32 ReadKnightsCameraFrames(s16 **script)
{
    s32 n;

    n = *(*script)++;
    if (n < 0) {
        n = camera_script_variables[-n];
    }
    return n;
}

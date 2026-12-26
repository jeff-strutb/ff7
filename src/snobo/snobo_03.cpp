#include "game.h"

/* WHAT IT DOES: Makes a colour object from the number a model holds.
 * HOW: The constructor of the object. It keeps the number as it is.
 * Entry: this = the object; the colour.
 * Exit: returns the object. */
/* @implements 0x00729500 ff7 Object::InitTmdColour */
int *Object::InitTmdColour(int colour)
{
    *(int *)this = colour;
    return (int *)this;
}

/* The change of two words that the item menu's general sort uses for its own bounds. */
#include "ff7.h"

/*
 * @routine itemmenu 801D03B4 WordsExchange
 * WHAT IT DOES: Changes two words over, for the ends of the parts that are being sorted.
 * HOW: Through a local.
 * Entry: the two words. Exit: nothing.
 */
void WordsExchange(u32 *left, u32 *right)
{
    u32 kept;

    kept = *left;
    *left = *right;
    *right = kept;
}

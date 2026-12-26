#include "game.h"

/* WHAT IT DOES: Works out how far every pixel of a row lies from the first in the texture.
 * HOW: Hand-written assembly in the original. Steps u and v from 0 with the steps of the span
 *      record and stores the offset that their whole parts give. The first entry is 0. Only the
 *      setup of textured triangles that is not used calls it.
 * Entry: number of pixels, the table, the span record.
 * Exit: nothing; the table is filled. */
/* @behaves 0x006B24A0 ff7 FillTexelOffsetRow */
void FillTexelOffsetRow(int count, int table, int state)
{
    SpanState *s;
    int *entry;
    SpanFixed u;
    SpanFixed v;
    int offset;

    s = (SpanState *)state;
    entry = (int *)table;
    u.all = 0;
    v.all = 0;
    offset = 0;
    do {
        *entry = offset;
        entry++;
        u.all += s->uStep.all;
        v.all += s->vStep.all;
        offset = u.whole + (v.whole << s->vShift);
        count--;
    } while (count > 0);
}

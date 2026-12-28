/* opening_key.cpp: the key to the opening's sharper picture is the game's own one, in six parts. */
#include "game.h"
#include "os.h"
#include "sealed.h"

int opening_key(uint8_t key[32])
{
    static char name[6][16] = { "opback_a.tex", "opback_b.tex", "opback_c.tex", "opback_d.tex", "opback_e.tex", "opback_f.tex" };
    static const int size[6] = { 66796, 66796, 34028, 66796, 66796, 34028 };
    int all = 0, at = 0, i;
    for (i = 0; i < 6; i++)
        all += size[i];
    uint8_t *b = (uint8_t *)ff7_calloc((size_t)all, 1);
    if (!b)
        return 0;
    for (i = 0; i < 6 && !ReadCreditsFile(name[i], size[i], REF(b + at)); i++)
        at += size[i];
    if (i == 6)
        sealed_hash(b, (size_t)all, key);
    ff7_free(b);
    return i == 6;
}

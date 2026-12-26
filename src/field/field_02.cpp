#include "game.h"

/* WHAT IT DOES: Puts the tables of the model effects back to their first state.
 * HOW: Marks the store of shine colours of 18 models as empty and copies four fixed tables to
 *      memory. Only the first, the sines and cosines, is read again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006491B0 ff7 InitModelEffectTables */
void InitModelEffectTables(void)
{
    int model;

    for (model = 0; model < 18; model++) {
        shineColourStores[model].isEmpty = 1;
    }
    *(Block1024 *)fieldSineTable = *(Block1024 *)fieldSineTableSource;
    *(Block1920 *)fieldNormalTable = *(Block1920 *)fieldNormalTableSource;
    *(Block238 *)sevenByteRows = *(Block238 *)sevenByteRowsSource;
    *(Block102 *)threeByteRows = *(Block102 *)threeByteRowsSource;
}

/* The same code as main/battle_programs.c, with the addresses of main (tools/clone.py). */
#include "ff7.h"
extern s32 SpuSetTransferCallback(s32 mode);
void SpuCallbackClear(void);
extern s32 DecDCTReset(s32 mode);
void MovieDecoderReset(void);

/*
 * @routine main 8002CFA0 SpuCallbackClear
 * WHAT IT DOES: Sets that nothing is called when samples have been sent. Nothing is known to call it.
 * HOW: Calls SpuSetTransferCallback with 0.
 * Entry and exit: those of what it calls.
 */
void SpuCallbackClear(void)
{
    SpuSetTransferCallback(0);
}

/*
 * @routine main 80034F3C MovieDecoderReset
 * WHAT IT DOES: Calls DecDCTReset.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void MovieDecoderReset(void)
{
    DecDCTReset(0);
}

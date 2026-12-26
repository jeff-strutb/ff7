/* The same code as mini/snobo/rider_model.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
extern s16 saucer_pose_frames_left;
extern s16 saucer_board_sound;
extern s16 saucer_board_volume;
void ResetRiderModelAndSound(void);
#define GTE_STEP(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15")
#define GTE_COMMAND(text) { \
    GTE_STEP("nop"); \
    GTE_STEP("nop"); \
    GTE_STEP(text); \
}
#undef gte_rtps
#undef gte_rtpt
#undef gte_rt
#undef gte_rtv0
#undef gte_rtir
#undef gte_nclip
#undef gte_avsz3
#undef gte_dpct
#define gte_rtps() GTE_COMMAND("cop2 0x0180001")
#define gte_rtpt() GTE_COMMAND("cop2 0x0280030")
#define gte_rt() GTE_COMMAND("cop2 0x0480012")
#define gte_rtv0() GTE_COMMAND("cop2 0x0486012")
#define gte_rtir() GTE_COMMAND("cop2 0x049E012")
#define gte_nclip() GTE_COMMAND("cop2 0x1400006")
#define gte_avsz3() GTE_COMMAND("cop2 0x158002D")
#define gte_dpct() GTE_COMMAND("cop2 0x0F8002A")

/*
 * @routine snobo2 800A80C4 ResetRiderModelAndSound
 * WHAT IT DOES: Puts the rider's animation and two values that go with it to what they are at the start of a race.
 * HOW: No frame of a pose is left, so the first step's script runs at once. The two values are the sound the board
 *      makes, which is none, and its volume, which is 127.
 * Entry: nothing. Exit: nothing.
 */
void ResetRiderModelAndSound(void)
{
    saucer_pose_frames_left = 0;
    saucer_board_sound = 0;
    saucer_board_volume = 127;
}

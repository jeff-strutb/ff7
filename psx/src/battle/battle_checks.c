/* Two routines from the making of the game that nothing calls any more: a show to test with, and a check that the
 * drawing packets still fit. */
#include "battle_pictures.h"

#define TEST_STEPS 6
#define FIRST_BUFFER_END ((void *)0x80184000)
#define SECOND_BUFFER_END ((void *)0x801A0000)

extern s32 battle_frame_side;
extern void *packet_end_first;
extern void *packet_end_second;
extern DamageRecord damageRecords[];

/*
 * @routine battle 800BBB20 SetTestAnimRecord
 * WHAT IT DOES: Fills the lists of the show with a fixed test. Nothing is known to call it.
 * HOW: The kind of six steps is always set to 1. When unit 1 acts in the first, six attacks with the damages 100 to
 *      500 against the units 4, 5 and 6, then 4 and 2, are written over the lists.
 * Entry: nothing. Exit: nothing.
 */
void SetTestAnimRecord(void)
{
    animRecords[0].kind = 1;
    animRecords[1].kind = 1;
    animRecords[2].kind = 1;
    animRecords[3].kind = 1;
    animRecords[4].kind = 1;
    animRecords[5].kind = 1;
    if (animRecords[0].actor == 1) {
        animRecords[0].actor = 1;
        animRecords[1].actor = 1;
        animRecords[2].actor = 1;
        animRecords[3].actor = 1;
        animRecords[4].actor = 1;
        animRecords[5].actor = 1;
        animRecords[6].actor = -1;
        animRecords[1].firstTarget = 2;
        animRecords[2].firstTarget = 4;
        animRecords[3].firstTarget = 6;
        animRecords[4].firstTarget = 8;
        animRecords[5].firstTarget = 10;
        animRecords[0].animation = 60;
        animRecords[1].animation = 61;
        animRecords[2].animation = 62;
        animRecords[3].animation = 63;
        animRecords[4].animation = 64;
        animRecords[5].animation = 71;
        animRecords[0].command = 20;
        animRecords[1].command = 20;
        animRecords[2].command = 20;
        animRecords[3].command = 20;
        animRecords[4].command = 20;
        animRecords[5].command = 20;
        animRecords[0].action = 30;
        animRecords[1].action = 30;
        animRecords[2].action = 30;
        animRecords[3].action = 30;
        animRecords[4].action = 30;
        animRecords[5].action = 30;
        animRecords[0].firstTarget = 0;
        animRecords[0].camera = 0;
        animRecords[1].camera = -4;
        animRecords[2].camera = -4;
        animRecords[3].camera = -4;
        animRecords[4].camera = -4;
        animRecords[5].camera = -4;
        damageRecords[0].amount = 100;
        damageRecords[0].flags = 0;
        damageRecords[0].sound = -1;
        damageRecords[0].hitEffect = -1;
        damageRecords[1].amount = 200;
        damageRecords[1].flags = 0;
        damageRecords[1].sound = -1;
        damageRecords[1].hitEffect = -1;
        damageRecords[2].amount = 300;
        damageRecords[2].flags = 0;
        damageRecords[2].sound = -1;
        damageRecords[2].hitEffect = -1;
        damageRecords[3].amount = 400;
        damageRecords[3].flags = 0;
        damageRecords[3].sound = -1;
        damageRecords[3].hitEffect = -1;
        damageRecords[4].amount = 500;
        damageRecords[4].flags = 0;
        damageRecords[4].sound = -1;
        damageRecords[4].hitEffect = -1;
        targetResults[0].target = 4;
        targetResults[0].reaction = 1;
        targetResults[0].damageRecord = 0;
        targetResults[0].flags = 0;
        targetResults[1].target = -1;
        targetResults[2].target = 5;
        targetResults[2].reaction = 1;
        targetResults[2].damageRecord = 1;
        targetResults[2].flags = 0;
        targetResults[3].target = -1;
        targetResults[4].target = 4;
        targetResults[4].reaction = 1;
        targetResults[4].damageRecord = 2;
        targetResults[4].flags = 0;
        targetResults[5].target = -1;
        targetResults[6].target = 6;
        targetResults[6].reaction = 1;
        targetResults[6].damageRecord = 3;
        targetResults[6].flags = 0;
        targetResults[7].target = -1;
        targetResults[8].target = 4;
        targetResults[8].reaction = 1;
        targetResults[8].damageRecord = 4;
        targetResults[8].flags = 0;
        targetResults[9].target = -1;
        targetResults[10].target = 2;
        targetResults[10].reaction = 0;
        targetResults[10].damageRecord = 0;
        targetResults[10].flags = 0;
        targetResults[11].target = -1;
    }
}

/*
 * @routine battle 800BBDF8 PacketSpaceCheck
 * WHAT IT DOES: Stops the game when the packets of a picture do not fit in their memory. Nothing is known to call it.
 * HOW: Each of the two buffers has an end of its own; error b says which one ran over.
 * Entry: nothing. Exit: nothing; how far the buffer was used is noted.
 */
void PacketSpaceCheck(void)
{
    if (battle_frame_side == 0) {
        packet_end_first = battle_packet_pointer;
        if (battle_packet_pointer > FIRST_BUFFER_END) {
            PadStop();
            ResetGraph(1);
            StopCallback();
            SystemError('b', 0);
        }
    } else {
        packet_end_second = battle_packet_pointer;
        if (battle_packet_pointer > SECOND_BUFFER_END) {
            PadStop();
            ResetGraph(1);
            StopCallback();
            SystemError('b', 1);
        }
    }
}

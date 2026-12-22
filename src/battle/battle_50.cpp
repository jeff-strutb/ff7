#include "game.h"

/* WHAT IT DOES: Sorts the magic list of a party member into the order chosen in the settings.
 * HOW: Copies the 56 entries, notes the place of each spell and empties the list. The fixed order of the
 *      spells is spread over four groups according to the setting. Every row of three with at least one
 *      known spell is then written back, with empty places left where a spell is missing. Two entries have
 *      one of their bytes cleared afterwards.
 * Entry: index of the party slot. Exit: nothing; the list of that slot is changed. */
/* @implements 0x005DD670 ff7 func_005DD670 */
void func_005DD670(int arg0)
{
    int local_2BCg;
    int local_2B8e;
    u8 *local_2B4b;
    u8 local_2B0;
    u8 local_2ACd;
    u8 local_2A8a;
    int local_2A4o;
    int local_2A0;
    int local_29Cf[111];
    u8 local_E0j[56];
    S_005DD670_mA8 *local_A8h;
    int local_A4i;
    int local_A0f;
    u8 local_9C[56];
    u8 local_64k[96];
    int local_4i;

    local_A8h = (S_005DD670_mA8 *)(arg0 * 0x440 + (int)D_00DABB88);
    local_2A4o = D_00DB23FA >> 10 & 7;
    for (local_A0f = 0; local_A0f < 56; local_A0f++) {
        *(Block8 *)((char *)&local_2A0 + local_A0f * 8) = ((Block8 *)local_A8h)[local_A0f];
        if (local_A8h[local_A0f].f00 != 255) {
            local_E0j[local_A8h[local_A0f].f00] = local_A0f;
        }
        local_A8h[local_A0f].f00 = 255;
    }
    for (local_A0f = 0; local_A0f < 4; local_A0f++) {
        for (local_A4i = 0; local_A4i < 24; local_A4i++) {
            *(u8 *)((char *)local_64k + local_A0f * 24 + local_A4i) = 255;
        }
    }
    for (local_A0f = 0; local_A0f < 54; local_A0f++) {
        local_2A8a = D_0098F41C[local_A0f];
        *(u8 *)((char *)local_64k + *(u8 *)((char *)D_007AD680 + (local_2A8a >> 5) + local_2A4o * 4) * 24 + (local_2A8a & 0x1f)) = local_A0f;
    }
    for (local_A0f = 0; local_A0f < 56; local_A0f++) {
        local_9C[local_A0f] = 255;
    }
    for (local_A0f = 0; local_A0f < 56; local_A0f++) {
        local_2ACd = *(u8 *)((char *)&local_2A0 + local_A0f * 8);
        if (local_2ACd != 255) {
            local_9C[local_2ACd] = local_2ACd;
        }
    }
    for (local_A0f = 0; local_A0f < 4; local_A0f++) {
        for (local_A4i = 0; local_A4i < 24; local_A4i++) {
            local_2B0 = *(u8 *)((char *)local_64k + local_A0f * 24 + local_A4i);
            if (local_2B0 != 255) {
                *(u8 *)((char *)local_64k + local_A0f * 24 + local_A4i) = local_9C[local_2B0];
            }
        }
    }
    local_4i = 0;
    for (local_A0f = 0; local_A0f < 4; local_A0f++) {
        for (local_A4i = 0; local_A4i < 24; local_A4i += 3) {
            local_2B4b = (u8 *)((int)local_64k + local_A0f * 24 + local_A4i);
            if ((*local_2B4b & local_2B4b[1] & local_2B4b[2]) != 255) {
                for (local_2B8e = 0; local_2B8e < 3; local_2B8e++) {
                    if (local_2B4b[local_2B8e] != 255) {
                        ((Block8 *)local_A8h)[local_4i] = ((Block8 *)&local_2A0)[local_E0j[local_2B4b[local_2B8e]]];
                    }
                    local_4i++;
                }
            }
        }
    }
    for (local_A0f = 0; local_A0f < 72; local_A0f++) {
        local_2BCg = local_A8h[local_A0f].f00;
        if (local_2BCg != 255) {
            if (local_A0f >= 56) {
                local_2BCg += 56;
            }
            switch (local_2BCg) {
            case 25:
            case 71:
                *(u8 *)((char *)local_A8h + local_A0f * 8 + 4) = 0;
            }
        }
    }
}

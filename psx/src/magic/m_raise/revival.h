/* What the two files of the reviving effects share: who is revived, by whom, and which form of the effect runs. */
#ifndef REVIVAL_H
#define REVIVAL_H

#include "spell_calls.h"

/* The actor's place that the creature of these effects takes in the battle. */
#define CREATURE 3

extern u8 life_battle_data[];
extern void *revive_packets;
extern MovingEffectTask *revive_packet_task;
extern s32 revive_targets;
extern s32 life_2_only_target;
extern s32 revive_caster;
extern s32 revive_second_form;

extern void RevivePacketBufferTask(void);

#endif

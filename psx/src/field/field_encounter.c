/* Battles that come up while the player walks. */
#include "ff7.h"
#include "field_models.h"

extern FieldState field_state;
extern FieldModel field_models[];
extern u8 random_numbers[];         /* 256 numbers in no order */
extern s16 *encounter_tables;
extern u8 encounter_place;
extern u8 encounter_shift;
extern u8 battle_pick_place;
extern u8 encounterStepCount;
extern u8 saved_walk_count_low[];
extern u8 saved_walk_count_high;
extern volatile s16 moviePlaying;
extern s16 player_model;
extern u16 encounter_danger;
extern u8 encounter_rate;
extern u8 preemptive_bonus;
extern u8 battle_request_flags;
extern u8 randomBattlePending;
extern s16 last_battle;

void HealCatsBellWearers(void);
void NextFieldDrop(void);

/*
 * @routine field 800AB9C8 EncounterChance
 * WHAT IT DOES: Gives a chance number for the encounters.
 * HOW: Goes through the table of 256 numbers and takes an offset off that grows by 13 with every round.
 * Entry: nothing. Exit: 0 to 255.
 */
u8 EncounterChance(void)
{
    encounter_place++;
    if (encounter_place == 0) {
        encounter_shift += 13;
    }
    return random_numbers[encounter_place] - encounter_shift;
}

/*
 * @routine field 800ABA34 EncounterPick
 * WHAT IT DOES: Gives a chance number for the choice of the battle.
 * HOW: Goes through the table of 256 numbers with a place of its own.
 * Entry: nothing. Exit: 0 to 255.
 */
u8 EncounterPick(void)
{
    battle_pick_place++;
    return random_numbers[battle_pick_place];
}

/*
 * @routine field 800ABA70 EncounterStep
 * WHAT IT DOES: Decides at a walked step whether a battle comes up, and which.
 * HOW: Every eighth step the danger grows by the model's speed over the table's rate, and is weighed against a
 *      chance number. The battle is one of four special ones or one of six common ones, each with a chance of 64ths;
 *      the bit 0x80 of the party's rate halves those of three special ones. The last common battle is not given
 *      twice running, but for one more draw.
 * Entry: nothing. Exit: the command and the battle in the field's state.
 */
void EncounterStep(void)
{
    s16 *table;
    u8 chance, sum;
    s32 i;

    if (field_state.encounter_table == 0) {
        table = encounter_tables;
    } else {
        table = encounter_tables + 12;
    }
    encounterStepCount += 32;
    if (encounterStepCount == 0) {
        HealCatsBellWearers();
        saved_walk_count_low[0]++;
        if (saved_walk_count_low[0] == 0 && saved_walk_count_high != 255) {
            saved_walk_count_high++;
        }
        if (table[0] & 1 && moviePlaying == 0 && field_state.encounters_off == 0) {
            encounter_danger += field_models[player_model].speed / ((table[0] & 0xFF00) >> 8);
            chance = EncounterChance();
            if (chance < (preemptive_bonus & 0x7F)) {
                battle_request_flags = 4;
            } else {
                battle_request_flags = 0;
            }
            chance = EncounterChance();
            if (chance < (u32)(encounter_danger * encounter_rate) >> 12) {
                NextFieldDrop();
                field_state.command = 2;
                randomBattlePending = 1;
                sum = 0;
                chance = EncounterPick() >> 2;
                if (!(preemptive_bonus & 0x80)) {
                    sum += table[7] >> 10;
                } else {
                    sum += table[7] >> 11;
                }
                if (chance < sum) {
                    field_state.command_map = table[7] & 0x3FF;
                    battle_request_flags = 0;
                } else {
                    if (!(preemptive_bonus & 0x80)) {
                        sum += table[8] >> 10;
                    } else {
                        sum += table[8] >> 11;
                    }
                    if (chance < sum) {
                        field_state.command_map = table[8] & 0x3FF;
                        battle_request_flags = 0;
                    } else {
                        sum += table[9] >> 10;
                        if (chance < sum) {
                            field_state.command_map = table[9] & 0x3FF;
                        } else {
                            if (!(preemptive_bonus & 0x80)) {
                                sum += table[10] >> 10;
                            } else {
                                sum += table[10] >> 11;
                            }
                            if (chance < sum) {
                                field_state.command_map = table[10] & 0x3FF;
                            } else {
                                sum = 0;
                                chance = EncounterPick() >> 2;
                                field_state.command_map = table[6] & 0x3FF;
                                for (i = 0; i < 5; i++) {
                                    sum += table[i + 1] >> 10;
                                    if (chance < sum) {
                                        field_state.command_map = table[i + 1] & 0x3FF;
                                        break;
                                    }
                                }
                                if (field_state.command_map != last_battle) {
                                    last_battle = field_state.command_map;
                                } else {
                                    sum = 0;
                                    chance = EncounterPick() >> 2;
                                    field_state.command_map = table[6] & 0x3FF;
                                    for (i = 0; i < 5; i++) {
                                        sum += table[i + 1] >> 10;
                                        if (chance < sum) {
                                            field_state.command_map = table[i + 1] & 0x3FF;
                                            last_battle = field_state.command_map;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

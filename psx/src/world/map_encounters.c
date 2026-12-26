/* Battles that come by chance on the world map. */
#include "map_records.h"

/* A battle in the low ten bits, its chance in the high six: taken as a whole the chance counts in steps of 1024. */
typedef struct {
    u16 rate;                   /* 00: bit 0 there are battles here, the high byte how seldom they are */
    u16 usual[6];               /* 02 */
    u16 back[2];                /* 0E: attacks from behind */
    u16 side;                   /* 12: attack from the side */
    u16 pincer;                 /* 14: attack from both sides */
    u16 chocobo[4];             /* 16 */
    u16 unk1E;
} EncounterTable;

typedef struct { u16 level, battle; } YuffieEncounter;
typedef struct { u16 battle, rating; } ChocoboRating;

#define BATTLE(entry) ((entry) & 0x3FF)

extern u8 encounter_grounds[][4];
extern u8 yuffie_chances[];
extern EncounterTable world_encounters[][4];
extern YuffieEncounter yuffieEncounters[];
extern ChocoboRating chocobo_ratings[];
extern u16 battleExitFlags;
extern u8 encounter_rate;
extern u8 chocobo_bonus;
extern u8 preemptive_bonus;
extern s32 encounter_steps;
extern s32 world_encounters_on;
extern s32 world_encounter_danger;

s32 GetCloudLevel(s32 member);
void HealCatsBellWearers(void);
void StartWorldBattle(s32 battle);
s32 GetPlayerRegion(void);
s32 IsPlayerOnChocoboTracks(void);
s32 GetPlayerGroundTrigger(void);
void PlacePlayerEntity(VECTOR *place);
void GetPlayerEntityLastPosition(VECTOR *place);
s32 GetWorldRandom(void);
s32 IsChocoboWalking(void);
void SetWorldMusicChangeOn(s32 on);
void PlayWorldMusic(s32 piece);

void DelayWorldEncounters(void);

/*
 * @routine world 800B7B1C SetLastChocoboClass
 * WHAT IT DOES: Keeps how good the chocobo of the coming battle is.
 * HOW: Writes the saved byte.
 * Entry: the rating. Exit: nothing.
 */
void SetLastChocoboClass(s32 rating)
{
    savedGame.chocoboRating = rating;
}

/*
 * @routine world 800B7B2C GetLastChocoboClass
 * WHAT IT DOES: Gives how good the chocobo of the last battle is.
 * HOW: Reads the saved byte.
 * Entry: nothing. Exit: the rating.
 */
s32 GetLastChocoboClass(void)
{
    return savedGame.chocoboRating;
}

/*
 * @routine world 800B7B3C HasFledLastBattle
 * WHAT IT DOES: Gives bit 3 of the settings of the last battle.
 * HOW: Reads battleExitFlags.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 HasFledLastBattle(void)
{
    return battleExitFlags >> 3 & 1;
}

/*
 * @routine world 800B7B54 GetEncounterRate
 * WHAT IT DOES: Gives how often battles come, as the party's equipment has it.
 * HOW: A value above 16, which is the usual one, counts twice.
 * Entry: nothing. Exit: the rate, 0 for no battles.
 */
s32 GetEncounterRate(void)
{
    u32 rate;

    rate = encounter_rate;
    if (rate > 16) {
        rate *= 2;
    }
    return rate;
}

/*
 * @routine world 800B7B78 GetPreemptiveRate
 * WHAT IT DOES: Gives the chance of a first strike, as the party's equipment has it.
 * HOW: The low seven bits. A value above 16 counts twice.
 * Entry: nothing. Exit: the chance out of 256.
 */
s32 GetPreemptiveRate(void)
{
    s32 chance;

    chance = preemptive_bonus & 0x7F;
    if (chance > 16) {
        chance *= 2;
    }
    return chance;
}

/*
 * @routine world 800B7BA0 AreBackAttacksHalved
 * WHAT IT DOES: Says whether the party's equipment halves the attacks from behind.
 * HOW: The high bit of the byte with the first strikes.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 AreBackAttacksHalved(void)
{
    return preemptive_bonus >> 7;
}

/*
 * @routine world 800B7BB0 GetChocoboLure
 * WHAT IT DOES: Gives how strongly the party's equipment lures chocobos.
 * HOW: Reads chocobo_bonus.
 * Entry: nothing. Exit: the strength, 0 for none.
 */
s32 GetChocoboLure(void)
{
    return chocobo_bonus;
}

/*
 * @routine world 800B7BC0 MayYuffieAppear
 * WHAT IT DOES: Says whether Yuffie may appear.
 * HOW: Bit 0 of a saved variable.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 MayYuffieAppear(void)
{
    return savedGame.yuffieFlags & 1;
}

/*
 * @routine world 800B7BD0 MayBackAttackCome
 * WHAT IT DOES: Says whether attacks from behind may come: always.
 * HOW: Gives 1.
 * Entry: nothing. Exit: 1.
 */
s32 MayBackAttackCome(void)
{
    return 1;
}

/*
 * @routine world 800B7BD8 MaySideAttackCome
 * WHAT IT DOES: Says whether an attack from the side may come: with two members or more.
 * HOW: Counts the places of the party that are not empty.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 MaySideAttackCome(void)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 3; i++) {
        count += savedGame.party[i] != 255;
    }
    return count > 1;
}

/*
 * @routine world 800B7C14 MayPincerAttackCome
 * WHAT IT DOES: Says whether an attack from both sides may come: always.
 * HOW: Gives 1.
 * Entry: nothing. Exit: 1.
 */
s32 MayPincerAttackCome(void)
{
    return 1;
}

/*
 * @routine world 800B7C1C ResetWorldEncounters
 * WHAT IT DOES: Clears the counter that leads to a battle.
 * HOW: The danger starts at 0, and the first battle waits.
 * Entry: nothing. Exit: nothing.
 */
void ResetWorldEncounters(void)
{
    world_encounter_danger = 0;
    DelayWorldEncounters();
}

/*
 * @routine world 800B7C44 DelayWorldEncounters
 * WHAT IT DOES: Keeps battles away for some time.
 * HOW: Sets the count of steps to -140.
 * Entry: nothing. Exit: nothing.
 */
void DelayWorldEncounters(void)
{
    encounter_steps = -140;
}

/*
 * @routine world 800B7C58 DelayEncountersShortly
 * WHAT IT DOES: Keeps battles away for a short time, after getting off a vehicle.
 * HOW: Sets the count of steps to -30.
 * Entry: nothing. Exit: nothing.
 */
void DelayEncountersShortly(void)
{
    encounter_steps = -30;
}

/*
 * @routine world 800B7C6C SetWorldEncountersOn
 * WHAT IT DOES: Switches battles on the map on or off.
 * HOW: Keeps the switch.
 * Entry: 1 or 0. Exit: nothing.
 */
void SetWorldEncountersOn(s32 on)
{
    world_encounters_on = on;
}

/*
 * @routine world 800B7C7C ChooseWorldBattle
 * WHAT IT DOES: Says whether a battle comes now, and which.
 * HOW: Region and ground choose one of 64 tables. The danger grows with each call, the faster the smaller the table's
 *      number, and is compared with a random number. On ground 1 and 25 Yuffie can come instead, by the first
 *      member's level. With a lure and on chocobo tracks one of four battles with a chocobo is tried. Unless the
 *      party strikes first, attacks from behind, from the side and from both sides are tried next, then the usual six;
 *      the battle that came last is thrown again once.
 * Entry: nothing. Exit: the battle, bit 30 for Yuffie, bit 31 for a first strike; -1 for none, to which the bits can still
 *        be added.
 */
s32 ChooseWorldBattle(void)
{
    EncounterTable *table;
    s32 tries;
    s32 i;
    s32 level;
    s32 battle;
    s32 yuffie;
    s32 ground;
    s32 region;
    s32 chocobo;
    s32 sum;
    s32 rate;
    s32 throw;
    s32 first;

    first = 0;
    chocobo = 0;
    yuffie = 0;
    battle = -1;
    ground = GetPlayerTerrain();
    region = GetPlayerRegion();
    if (GetEncounterRate()) {
        if (region < 0) {
            region = 0;
        } else if (region > 15) {
            region = 15;
        }
        if (ground == 16) {
            ground = 0;
        }
        if (ground == 24) {
            ground = 8;
        }
        if (encounter_grounds[region][0] == ground) {
            ground = 0;
        } else if (encounter_grounds[region][1] == ground) {
            ground = 1;
        } else if (encounter_grounds[region][2] == ground) {
            ground = 2;
        } else if (encounter_grounds[region][3] == ground) {
            ground = 3;
        } else {
            ground = 0;
        }
        table = &world_encounters[region][ground];
        rate = table->rate >> 8;
        world_encounter_danger += rate ? GetEncounterRate() * 1024 / rate : 0x7FFF;
        if (GetWorldRandom() < world_encounter_danger >> 8 && table->rate & 1) {
            if (GetWorldRandom() < yuffie_chances[region] && (GetPlayerTerrain() == 1 || GetPlayerTerrain() == 25) && MayYuffieAppear()) {
                level = GetCloudLevel(0);
                for (i = 0; i < 8 && level > yuffieEncounters[i].level; i++) {
                }
                if (i >= 8) {
                    i = 7;
                }
                battle = BATTLE(yuffieEncounters[i].battle) + (GetPlayerTerrain() == 25 ? 1 : 0);
                yuffie = 1;
            } else {
                world_encounter_danger = 0;
                if (IsPlayerOnChocoboTracks() && GetChocoboLure() && IsPlayerModelInMask(7)) {
                    throw = (GetWorldRandom() << 12) / GetChocoboLure();
                    sum = table->chocobo[0];
                    if (sum > throw) {
                        battle = BATTLE(table->chocobo[0]);
                    } else {
                        sum += table->chocobo[1];
                        if (sum > throw) {
                            battle = BATTLE(table->chocobo[1]);
                        } else {
                            sum += table->chocobo[2];
                            if (sum > throw) {
                                battle = BATTLE(table->chocobo[2]);
                            } else {
                                sum += table->chocobo[3];
                                if (sum > throw) {
                                    battle = BATTLE(table->chocobo[3]);
                                }
                            }
                        }
                    }
                    for (i = 0; i < 32 && chocobo_ratings[i].battle != battle; i++) {
                    }
                    if (i < 32) {
                        SetLastChocoboClass(chocobo_ratings[i].rating);
                    }
                    chocobo = battle != -1;
                }
                first = GetWorldRandom() < GetPreemptiveRate();
                if (!first) {
                    if (MayBackAttackCome() && battle < 0) {
                        throw = GetWorldRandom() << (AreBackAttacksHalved() + 8);
                        sum = table->back[0];
                        if (sum > throw) {
                            battle = BATTLE(table->back[0]);
                        } else {
                            sum += table->back[1];
                            if (sum > throw) {
                                battle = BATTLE(table->back[1]);
                            }
                        }
                    }
                    if (MaySideAttackCome() && battle < 0) {
                        throw = GetWorldRandom() * 256;
                        sum = table->side;
                        if (sum > throw) {
                            battle = BATTLE(table->side);
                        }
                    }
                    if (MayPincerAttackCome() && battle < 0) {
                        throw = GetWorldRandom() << (AreBackAttacksHalved() + 8);
                        sum = table->pincer;
                        if (sum > throw) {
                            battle = BATTLE(table->pincer);
                        }
                    }
                }
                if (battle < 0) {
                    tries = 0;
                    do {
                        throw = GetWorldRandom() * 256;
                        sum = table->usual[0];
                        if (sum > throw) {
                            battle = BATTLE(table->usual[0]);
                        } else {
                            sum += table->usual[1];
                            if (sum > throw) {
                                battle = BATTLE(table->usual[1]);
                            } else {
                                sum += table->usual[2];
                                if (sum > throw) {
                                    battle = BATTLE(table->usual[2]);
                                } else {
                                    sum += table->usual[3];
                                    if (sum > throw) {
                                        battle = BATTLE(table->usual[3]);
                                    } else {
                                        sum += table->usual[4];
                                        if (sum > throw) {
                                            battle = BATTLE(table->usual[4]);
                                        } else {
                                            sum += table->usual[5];
                                            if (sum > throw) {
                                                battle = BATTLE(table->usual[5]);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } while (tries++ < 1 && battle == savedGame.lastBattle);
                }
            }
        }
    }
    if (battle != -1) {
        savedGame.lastBattle = battle;
        SetWorldMusicChangeOn(1);
        PlayWorldMusic(chocobo ? 5 : 4);
    }
    return battle | first << 31 | yuffie << 30;
}

/*
 * @routine world 800B832C UpdateWorldEncounters
 * WHAT IT DOES: Counts the player's steps and starts a battle by chance.
 * HOW: Only while the player moves on foot, in the buggy or on model 6, and is not under water, on ground with a script or in
 *      an encounter with the wild chocobo. After 8 and 16 frames of moving the Cat's Bell heals; at the
 *      16th ChooseWorldBattle is asked. The player goes back to his last place before the battle.
 * Entry: nothing. Exit: nothing.
 */
void UpdateWorldEncounters(void)
{
    VECTOR here;
    VECTOR last;
    s32 script;
    s32 battle;
    s32 kind;

    kind = GetWorldMapKind();
    if (!field_state.encountersOff && kind != 2 && !IsChocoboWalking() && HasWorldPlayerControl()) {
        script = GetPlayerGroundTrigger();
        GetPlayerEntityPosition(&here);
        GetPlayerEntityLastPosition(&last);
        if (IsPlayerModelInMask(71) && world_encounters_on) {
            if (!script && (here.vx != last.vx || here.vz != last.vz)) {
                if (encounter_steps == 8 || encounter_steps == 16) {
                    HealCatsBellWearers();
                }
                if (encounter_steps++ >= 16) {
                    encounter_steps = 0;
                    battle = ChooseWorldBattle();
                    if (battle != -1) {
                        PlacePlayerEntity(&last);
                        StartWorldBattle(battle);
                    }
                }
            }
        } else {
            encounter_steps = 0;
        }
    }
}

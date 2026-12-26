/* What a battle leaves behind: experience and level counted up on the screen, items put in the bag.
 * The routine that ends a battle's queue when it runs full stands here too. */
#include "ff7.h"
#include "save_records.h"

#define PARTY 3
#define CHARACTERS 9
#define NOBODY 255
#define LEVEL_STEPS 11
#define TOP_LEVEL 99
#define ITEM_MOST 99
#define FIRST_MATERIA 384

/* The counting of experience. Three of each four are used. */
typedef struct {
    /* 0x00 */ u32 now[4];
    /* 0x10 */ u32 goal[4];
    /* 0x20 */ u32 step[4][12];                     /* what this level and the next ones need */
    /* 0xE0 */ u8 rest[4];                          /* 256ths that are left over */
    /* 0xE4 */ u8 level[4];
} ExpCount;

/* What the screen shows of one character. */
typedef struct {
    /* 0x00 */ s32 toNext;
    /* 0x04 */ s32 exp;
    /* 0x08 */ u8 bar;
    /* 0x09 */ u8 level;
    /* 0x0A */ u8 unk0A[2];
} ExpShown;

/* An item won. */
typedef struct {
    s16 item;
    s16 count;
    u16 taken;
} ItemWon;


extern s32 experience_count_steps;
extern s32 experience_count_done;
extern s32 experience_hidden_levels;
extern s32 battle_error;
extern s32 battle_error_text_time;
extern ExpCount experience_count;
extern u8 character_limit_attacks[];
extern ExpShown experience_shown[];
extern ItemWon items_won[];
extern u16 battle_end_flags[];

/* The battle's buttons. This file has them too, beside pad_buttons.c, so they are not reached through $gp. */
volatile u16 battle_pad_held;

extern void ClearAnimQueue(void);
extern void RunAnimRecords(void);

/*
 * @routine main 800155A4 BattleErrorSet
 * WHAT IT DOES: Notes that one of the battle's queues has run full.
 * HOW: Keeps the number of the error.
 * Entry: the error. Exit: battle_error.
 */
void BattleErrorSet(s32 error)
{
    battle_error = error;
}

/*
 * @routine main 800155B0 BattleErrorStop
 * WHAT IT DOES: Stops the battle when an error was noted, until a certain set of buttons is held.
 * HOW: The picture goes on being drawn while it waits for the buttons. It does so once in a battle.
 * Entry: the error in battle_error. Exit: bit 3 of battle_end_flags says it was done.
 */
void BattleErrorStop(void)
{
    if (battle_error >= 0 && !(battle_end_flags[0] & 8)) {
        battle_error |= 0x100;
        battle_error_text_time = 0;
        while (battle_pad_held != 0x10C) {
            ClearAnimQueue();
            RunAnimRecords();
        }
        battle_end_flags[0] |= 8;
    }
}

/*
 * @routine main 80015654 ResetExpGauges
 * WHAT IT DOES: Gets ready to count experience up.
 * HOW: Nothing is counted and nobody is finished yet.
 * Entry: a bit for each member of the party whose level is not to be shown. Exit: nothing.
 */
void ResetExpGauges(s32 hidden)
{
    experience_count_steps = 0;
    experience_count_done = 0;
    experience_hidden_levels = hidden;
}

/*
 * @routine main 80015668 StepExpGauges
 * WHAT IT DOES: Counts the experience won in a battle up by one step and works out what to show.
 * HOW: For each of the party it looks up which level the count has reached. A step adds a 256th of
 *      what lies between two levels. The first call only shows. At the goal, or at level 99, the
 *      values of the saved game are shown. The bar has 61 steps.
 * Entry: whether to go to the end at once. Exit: whether anybody still counts; experience_shown.
 */
s32 StepExpGauges(s32 finish)
{
    s32 i;
    s32 c;
    s32 n;
    s32 id;
    u32 last;
    u32 next;
    u32 rest;

    if (finish != 0) {
        experience_count_done |= 7;
    }
    for (i = 0; i < PARTY; i++) {
        id = party_members[i];
        if (id == NOBODY) {
            experience_count_done |= 1 << i;
            continue;
        }
        for (c = 0; c < CHARACTERS; c++) {
            if (character_records[c].id == id) {
                last = experience_count.step[i][0];
                for (n = 1; next = experience_count.step[i][n], n < LEVEL_STEPS; n++) {
                    if (experience_count.now[i] < next) {
                        break;
                    }
                    last = next;
                }
                if (n == LEVEL_STEPS) {
                    experience_count.now[i] = experience_count.goal[i];
                }
                if (experience_count_steps != 0) {
                    if (experience_count.goal[i] > experience_count.now[i]) {
                        if (experience_count.now[i] < next) {
                            rest = experience_count.rest[i];
                            rest += next - last;
                            experience_count.now[i] += rest >> 8;
                            experience_count.rest[i] = rest;
                        }
                        if (experience_count.now[i] >= next) {
                            experience_count.now[i] = next;
                            experience_count.rest[i] = 0;
                        }
                    } else {
                        experience_count_done |= 1 << i;
                        experience_count.now[i] = experience_count.goal[i];
                    }
                }
                if (((experience_count_done >> i) & 1) || experience_count.level[i] + n - 1 >= TOP_LEVEL) {
                    experience_shown[i].level = character_records[c].level;
                    experience_shown[i].exp = character_records[c].exp;
                    experience_shown[i].toNext = character_records[c].expToNext;
                    experience_shown[i].bar = character_records[c].levelBar;
                } else {
                    experience_shown[i].level = experience_count.level[i] + n - 1;
                    experience_shown[i].exp = experience_count.now[i];
                    experience_shown[i].toNext = next - experience_count.now[i];
                    experience_shown[i].bar = 0;
                    if (next != last) {
                        experience_shown[i].bar = (experience_count.now[i] - last) * 61 / (next - last);
                    }
                }
                break;
            }
        }
        if ((experience_hidden_levels >> i) & 1) {
            experience_shown[i].level = 0;
        }
    }
    experience_count_steps++;
    return experience_count_done != 7;
}

/*
 * @routine main 800159B0 TakeBattleItems
 * WHAT IT DOES: Puts the items that were taken after a battle into the bag.
 * HOW: An item joins the ones of its kind, up to 99, or takes the first empty place. From 384 on it
 *      is materia, and each piece takes an empty place of its own.
 * Entry: the four items in items_won. Exit: the bag.
 */
void TakeBattleItems(void)
{
    s32 i;
    s32 j;
    s32 empty;
    s32 count;
    s16 item;

    for (i = 0; i < 4; i++) {
        if (items_won[i].taken != 0 && (item = items_won[i].item) != -1) {
            empty = -1;
            count = items_won[i].count;
            if (item < FIRST_MATERIA) {
                for (j = 0; j < 320; j++) {
                    if ((item_stock.item[j] & 0x1FF) == item) {
                        count += item_stock.item[j] >> 9;
                        if (count > ITEM_MOST) {
                            count = ITEM_MOST;
                        }
                        item_stock.item[j] = item | (count << 9);
                        break;
                    }
                    if (item_stock.item[j] == 0xFFFF && empty == -1) {
                        empty = j;
                    }
                }
                if (j == 320 && empty != -1) {
                    item_stock.item[empty] = item | (count << 9);
                }
            } else {
                for (j = 0; j < 256; j++) {
                    if (item_stock.materia[j] == -1) {
                        item_stock.materia[j] = item - FIRST_MATERIA;
                        if (--count == 0) {
                            break;
                        }
                    }
                }
            }
        }
    }
}

/*
 * @routine main 80015AFC GetCharacterLimitAttack
 * WHAT IT DOES: Reads one value of a character's record of growth and limits.
 * HOW: The record has 56 bytes and the values are kept with 128 added.
 * Entry: the character, the place in the record. Exit: the value, or 127 when there is no such
 *        character.
 */
s32 GetCharacterLimitAttack(s32 character, s32 at)
{
    s32 value = 127;
    u32 record;
    u8 unused[48];                      /* the original leaves room for this on the stack */

    if (character >= 0 && character < CHARACTERS) {
        record = character * 56 + (u32)character_limit_attacks;
        value = *(u8 *)(at + record) - 128;
    }
    return value;
}

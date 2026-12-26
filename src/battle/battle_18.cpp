#include "game.h"

/* WHAT IT DOES: Adds the kills and limit breaks of a battle to a character and finds out which
 *      limit breaks he learns.
 * HOW: The first limit break of the levels 2 and 3 comes with a number of kills. The other ones
 *      of a level come with the uses of the limit breaks of that level. 0xFFFF in the table
 *      means never. Both counts stop at 0xFFFF. At level 4 the uses are not counted.
 * Entry: the character's record, the enemies killed, the limit breaks used.
 * Exit: one bit for each limit break that is new. */
/* @implements 0x005C7000 ff7 UpdateLearnedLimits */
int UpdateLearnedLimits(SavedCharacter *record, int newKills, int newUses)
{
    int neededUsesUsed;
    int usesBit;
    int step;
    u16 *useTable;
    int usesHeld;
    int oneNeededKills;
    int killBit;
    int killStep;
    int theCharacter;
    int learned;
    u16 learnedBefore;
    int killsHere;
    int levelIndex;

    theCharacter = record->character;
    levelIndex = record->limitLevel - 1 & 3;
    killsHere = record->kills;
    learned = record->limitsLearned;
    learnedBefore = learned;
    killsHere += newKills;
    if (killsHere > 0xffff) {
        killsHere = 0xffff;
    }
    if (theCharacter < 9) {
        killBit = 8;
        for (killStep = 0; killStep < 2; killStep++) {
            if (!(learned & killBit)) {
                oneNeededKills = *(u16 *)((char *)characterGrowth + theCharacter * 56 + killStep * 2 + 14);
                if (oneNeededKills != 0xffff && oneNeededKills <= killsHere) {
                    learned |= killBit;
                }
            }
            killBit *= 8;
        }
    }
    if (levelIndex < 3) {
        usesHeld = *(u16 *)((char *)record + levelIndex * 2 + 38);
        usesHeld += newUses;
        if (usesHeld > 0xffff) {
            usesHeld = 0xffff;
        }
        if (theCharacter < 9) {
            useTable = (u16 *)((int)limitUsesNeeded + theCharacter * 56 + levelIndex * 4);
            usesBit = 2;
            for (step = 0; step < levelIndex; step++) {
                usesBit *= 8;
            }
            for (step = 0; step < 2; step++) {
                if (!(learned & usesBit)) {
                    neededUsesUsed = useTable[step];
                    if (neededUsesUsed != 0xffff && neededUsesUsed <= usesHeld) {
                        learned |= usesBit;
                    }
                }
                usesBit *= 2;
            }
        }
        *(s16 *)((char *)record + levelIndex * 2 + 38) = usesHeld;
    }
    record->kills = killsHere;
    record->limitsLearned = learned;
    return learnedBefore ^ learned;
}

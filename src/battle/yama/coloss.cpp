#include "game.h"

/* WHAT IT DOES: Runs the screen between two battles of the arena: loads the reels, asks the
 *      player whether to go on, and chooses the next battle.
 * HOW: Goes on step by step from frame to frame. Step 0 notes which of the four following
 *      battles of the formation exist and ends at once when there is none. Step 1 waits until
 *      the battle animations are done. Step 2 unpacks CO.BIN, each kind of entry to its own 32
 *      KB of a buffer, and keeps entry 0 as the data of the reels in a block four times its
 *      size; it draws one of the noted battles by chance, writes the HP and MP of the party
 *      back to the characters of the saved game, and counts the battle as won. After the eighth
 *      win the interval ends there. Step 3 asks the question; when the player stops, flag 4 of
 *      the battle's end is set.
 * Entry: none; called until arenaIntervalDone is set.
 * Exit: the number of the next battle, or 0xffff when there is none or the screen is not done
 *        yet. */
/* @implements 0x00431800 ff7 RunBattleArenaInterval */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int RunBattleArenaInterval(void)
{
    int ownAnswer;
    int curCharacter;
    u8 *target;
    int thePath[50];
    u16 entryType;
    int unpackedSize;
    int record;
    int ownI;
    int nextBattle;

    nextBattle = 0xffff;
    switch (arenaIntervalStep) {
    case 0:
        arenaNextMask = 0;
        for (ownI = 0; ownI < 4; ownI++) {
            if (arenaNextBattles[ownI] != 0xffff) {
                arenaNextMask |= 1 << ownI;
            }
        }
        if (!arenaNextMask) {
            arenaIntervalDone = 1;
            return nextBattle;
        }
        arenaIntervalStep = 1;
    case 1:
        RunBattleAnimations();
        if (animationsDone) {
            animationsDone = 0;
            arenaIntervalStep = 2;
        }
        arenaWaitFrame = 1;
        break;
    case 2:
        sprintf((int)thePath, (int)"%s/CO.BIN", (int)GetBattleDataDir());
        LoadFilePart(thePath, 0, 0, (int *)&battleFileData, 0);
        kernelFileData = AllocateMemory(0x10000, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 87);
        SetBinArchive((BinArchiveHeader *)battleFileData);
        while (entryType = GetBinEntryType(), entryType != 0xffff) {
            target = (u8 *)((int)kernelFileData + (entryType << 15));
            unpackedSize = UnpackNextBinEntry(target);
            if (!entryType && unpackedSize > 0) {
                if (arenaReelData) {
                    FreeMemory((int)arenaReelData, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 105);
                }
                arenaReelData = AllocateMemory(unpackedSize * 4, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 107);
                if (arenaReelData) {
                    memcpy(arenaReelData, (const void *)kernelFileData, unpackedSize);
                }
            }
        }
        FreeMemory((int)battleFileData, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 115);
        battleFileData = 0;
        FreeMemory((int)kernelFileData, "C:\\FF7\\src\\Battle\\yama\\coloss.cpp", 118);
        kernelFileData = 0;
        arenaNextChoice = GetHighestBit(PickRandomBit(arenaNextMask));
        for (ownI = 0; ownI < 3; ownI++) {
            curCharacter = partyMembers[ownI];
            for (record = 0; record < 9; record++) {
                if (characterRecords[record].character == curCharacter) {
                    characterRecords[record].hp = battleActors[ownI].hp;
                    characterRecords[record].mp = battleActors[ownI].mp;
                    break;
                }
            }
        }
        arenaBattlesWon++;
        if (arenaBattlesWon < 8) {
            arenaIntervalStep = 3;
        } else {
            arenaIntervalStep = 0;
            arenaIntervalDone = 1;
            break;
        }
    case 3:
        ownAnswer = RunArenaPrompt();
        if (arenaPromptDone) {
            arenaPromptDone = 0;
            arenaIntervalStep = 0;
            arenaIntervalDone = 1;
            if (ownAnswer) {
                nextBattle = arenaNextBattles[arenaNextChoice];
            } else {
                battleEndFlags |= 4;
            }
        }
        if (arenaPromptWaitFrame) {
            arenaPromptWaitFrame = 0;
            arenaWaitFrame = 1;
        }
        break;
    default:
        arenaIntervalStep = 0;
        arenaIntervalDone = 1;
    }
    return nextBattle;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

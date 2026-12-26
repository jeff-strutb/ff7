/* The messages that wait to be shown in a battle, and which model each party member is shown with. */
#include "battle_effects.h"

#define MESSAGES 64
#define NO_MESSAGE -1
#define MESSAGE_SHOWS 2                 /* battleMessageFlags */
#define PARTY 3
#define NOBODY -1
#define NO_MODEL 200
#define STAGE_IN_ARMOUR 78
#define weaponModel unk408[9]           /* Member 0x411  high half: which model goes with the weapon */

typedef struct {
    s16 text;                           /* 0x0  -1: free */
    s16 sound;                          /* 0x2 */
    u8 wait;                            /* 0x4  pictures before it is shown */
    u8 time;                            /* 0x5  pictures it stays */
} BattleMessage;

/* A member's model. The three are sorted, so that members with one file stand together. */
typedef struct {
    s16 model;                          /* 0x0 */
    s16 partySlot;                      /* 0x2 */
} ModelChoice;

extern u8 battleMessageSpeed;
extern u16 battleMessageFlags;
extern BattleMessage battleMessageQueue[];
extern ModelChoice partyModelsToLoad[];

extern Member *GetMemberBattleRecord(s32 member);
extern void PlayBattleSoundCentred(u16 sound);

/*
 * @routine battle 800C5BEC ClearBattleMessages
 * WHAT IT DOES: Empties the queue of battle messages.
 * HOW: Marks all 64 places as free.
 * Entry: nothing. Exit: nothing.
 */
void ClearBattleMessages(void)
{
    s32 i;

    for (i = 0; i < MESSAGES; i++) {
        battleMessageQueue[i].text = NO_MESSAGE;
    }
}

/*
 * @routine battle 800C5C18 QueueBattleMessage
 * WHAT IT DOES: Puts a message in the first free place of the queue.
 * HOW: Without a time it stays as long as the player's setting says.
 * Entry: the text, the pictures to wait and one more, the pictures it stays or 0, whether it has a sound. Exit: nothing.
 */
void QueueBattleMessage(s16 text, u8 wait, u8 time, s16 sound)
{
    s32 i;

    for (i = 0; i < MESSAGES; i++) {
        if (battleMessageQueue[i].text == NO_MESSAGE) {
            battleMessageQueue[i].text = text;
            battleMessageQueue[i].wait = wait - 1;
            battleMessageQueue[i].sound = sound;
            if (time == 0) {
                battleMessageQueue[i].time = GetMessageFrames();
            } else {
                battleMessageQueue[i].time = time;
            }
            break;
        }
    }
}

/*
 * @routine battle 800C5CC0 RunBattleMessages
 * WHAT IT DOES: Shows the first message of the queue, and moves the queue up when its time is over.
 * HOW: The first picture plays the sound. While the first message waits, or when there is none, the window is empty. The
 *      queue moves up as long as its first place is free.
 * Entry: nothing. Exit: nothing.
 */
void RunBattleMessages(void)
{
    s32 i;
    s32 j;

    battleMessageFlags |= MESSAGE_SHOWS;
    if (battleMessageQueue[0].text != NO_MESSAGE) {
        if (battleMessageQueue[0].wait == 0) {
            if (battleMessageQueue[0].sound != 0) {
                PlayBattleSoundCentred(727);
                battleMessageQueue[0].sound = 0;
            }
            if (battleMessageQueue[0].time == 0) {
                battleMessageQueue[0].text = NO_MESSAGE;
                for (i = 0; i < MESSAGES; i++) {
                    if (battleMessageQueue[0].text == NO_MESSAGE) {
                        for (j = 0; j < MESSAGES - 1; j++) {
                            battleMessageQueue[j].text = battleMessageQueue[j + 1].text;
                            battleMessageQueue[j].wait = battleMessageQueue[j + 1].wait;
                            battleMessageQueue[j].time = battleMessageQueue[j + 1].time;
                            battleMessageQueue[j].sound = battleMessageQueue[j + 1].sound;
                        }
                        battleMessageQueue[MESSAGES - 1].text = NO_MESSAGE;
                    }
                }
                return;
            }
            ShowBattleMessage(battleMessageQueue[0].text);
            battleMessageQueue[0].time--;
            return;
        }
        battleMessageQueue[0].wait--;
    }
    ShowBattleMessage(NO_MESSAGE);
    battleMessageFlags &= ~MESSAGE_SHOWS;
}

/*
 * @routine battle 800C5E94 ChoosePlayerModels
 * WHAT IT DOES: Picks the model of each party member, and sorts the three by the number of the model.
 * HOW: Two characters have models that go with the weapon. On one stage the first character is shown in armour. A place
 *      with nobody gets a number above all others.
 * Entry: nothing. Exit: partyModelsToLoad.
 */
void ChoosePlayerModels(void)
{
    s32 i;
    s32 round;
    s32 kept;

    for (i = 0; i < PARTY; i++) {
        if (shown_actors[i].character == NOBODY) {
            partyModelsToLoad[i].model = NO_MODEL;
        } else {
            switch (shown_actors[i].character) {
            case 1:
                switch (GetMemberBattleRecord(i)->weaponModel & 0xF0) {
                case 0x10:
                    partyModelsToLoad[i].model = 11;
                    break;
                case 0x20:
                    partyModelsToLoad[i].model = 12;
                    break;
                case 0x30:
                    partyModelsToLoad[i].model = 13;
                    break;
                default:
                    partyModelsToLoad[i].model = 1;
                    break;
                }
                break;
            case 7:
                switch (GetMemberBattleRecord(i)->weaponModel & 0xF0) {
                case 0x10:
                    partyModelsToLoad[i].model = 14;
                    break;
                case 0x20:
                    partyModelsToLoad[i].model = 15;
                    break;
                default:
                    partyModelsToLoad[i].model = 7;
                    break;
                }
                break;
            default:
                if (battleSetup.stage == STAGE_IN_ARMOUR && shown_actors[i].character == 0) {
                    partyModelsToLoad[i].model = 16;
                } else {
                    partyModelsToLoad[i].model = shown_actors[i].character;
                }
                break;
            }
        }
        partyModelsToLoad[i].partySlot = i;
    }
    for (round = 0; round < PARTY - 1; round++) {
        for (i = 0; i < PARTY - 1; i++) {
            if (partyModelsToLoad[i].model > partyModelsToLoad[i + 1].model) {
                kept = partyModelsToLoad[i].model;
                partyModelsToLoad[i].model = partyModelsToLoad[i + 1].model;
                partyModelsToLoad[i + 1].model = kept;
                kept = partyModelsToLoad[i].partySlot;
                partyModelsToLoad[i].partySlot = partyModelsToLoad[i + 1].partySlot;
                partyModelsToLoad[i + 1].partySlot = kept;
            }
        }
    }
}

/*
 * @routine battle 800C60F4 GetMessageFrames
 * WHAT IT DOES: Tells how many pictures a message stays, by the player's setting.
 * HOW: A quarter of the setting, and 4.
 * Entry: nothing. Exit: the pictures.
 */
s32 GetMessageFrames(void)
{
    return (battleMessageSpeed >> 2) + 4;
}

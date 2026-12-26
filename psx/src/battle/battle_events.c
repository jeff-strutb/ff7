/* Small jobs for the menu, the party and the rules: each waits in a queue until its part of the frame. */
#include "ff7.h"
#include "battle_rules.h"

#define QUEUES 3
#define PLACES 128

typedef struct {
    u8 actor;                           /* 0x0  NOBODY: the place is free */
    u8 job;                             /* 0x1 */
    u16 value;                          /* 0x2 */
} Event;

extern Event battleEvents[QUEUES][PLACES];
extern s32 battleEventRead[];
extern s32 battleEventWrite[];
extern void (**battleEventRoutines[])(s32 unit, s32 value);
extern const u8 timedStatusBits[];
extern u8 battleItemsChanged;
extern void UpdateActorTimeSteps(s32 unit);

/*
 * @routine battle 800A64B4 TakeOneBattleItem
 * WHAT IT DOES: Takes one item from a line of the bag.
 * HOW: Lowers the count. An empty line is freed and locked, and the menu is told to draw the bag again.
 * Entry: the line. Exit: the item, or 0xFFFF when the line was empty.
 */
s32 TakeOneBattleItem(s32 line)
{
    s32 item;

    item = NOTHING;
    if (battleItems[line].count) {
        battleItems[line].count--;
        item = battleItems[line].item;
        if (!battleItems[line].count) {
            battleItems[line].item = NOTHING;
            battleItems[line].restrictions = 10;
        }
        battleItemsChanged = 255;
    }
    return item;
}

/*
 * @routine battle 800A653C EventResetTurnGauge
 * WHAT IT DOES: Job: empties a unit's gauge after its turn.
 * HOW: For an enemy under control it is the gauge of the one who controls it. The mark of having chosen goes.
 * Entry: the unit, not used. Exit: nothing.
 */
void EventResetTurnGauge(s32 unit, s32 value)
{
    unit = GetControllingMember(unit);
    battleWork.actorTimers[unit].gauge = 0;
    battleWork.busyActors &= ~(1 << unit);
}

/*
 * @routine battle 800A65B0 EventEmptyLimitGauge
 * WHAT IT DOES: Job: takes a party member's ready limit away.
 * HOW: Its gauge runs at its own speed again, the limit bar is empty and its mark for the menu goes.
 * Entry: the unit, not used. Exit: nothing.
 */
void EventEmptyLimitGauge(s32 unit, s32 value)
{
    if (unit < PARTY) {
        ClearLimitCommand(unit);
        memberBattleRecords[unit].limitGauge = 0;
        battleSetup.readyMembers &= ~(1 << unit);
    }
}

/*
 * @routine battle 800A661C EventRenewCommandLine
 * WHAT IT DOES: Job: closes a unit's menu and puts the unit in line again when its gauge is still full.
 * HOW: Takes it out of the line first. Without a full gauge its mark of waiting goes.
 * Entry: the unit. Exit: nothing.
 */
void EventRenewCommandLine(s32 unit)
{
    RemoveReadyActor(unit);
    if (battleWork.openMenus & 1 << unit) {
        if (battleWork.actorTimers[unit].gauge == NOTHING) {
            AddReadyActor(unit);
        } else {
            battleWork.openMenus &= ~(1 << unit);
        }
    }
}

/*
 * @routine battle 800A66A4 EventDropActor
 * WHAT IT DOES: Job: takes a unit out of the battle's turns, as when it falls.
 * HOW: Empties its gauge and its limit, takes it out of the line and clears its marks.
 * Entry: the unit, not used. Exit: nothing.
 */
void EventDropActor(s32 unit, s32 value)
{
    EventResetTurnGauge(unit, value);
    EventEmptyLimitGauge(unit, value);
    RemoveReadyActor(unit);
    battleWork.openMenus &= ~(1 << unit);
    battleWork.selfActingMembers &= ~(1 << unit);
}

/*
 * @routine battle 800A6720 EventAddItemToList
 * WHAT IT DOES: Job: sets an item aside that the party has won.
 * HOW: Unit 10 stands for the party.
 * Entry: not used, the item. Exit: nothing.
 */
void EventAddItemToList(s32 unit, s32 item)
{
    ReserveBattleItem(10, item);
}

/*
 * @routine battle 800A6748 EventEndActorTurn
 * WHAT IT DOES: Job: empties a unit's gauge and closes its menu.
 * HOW: As when the unit leaves the turns, but its limit stays.
 * Entry: the unit, not used. Exit: nothing.
 */
void EventEndActorTurn(s32 unit, s32 value)
{
    EventResetTurnGauge(unit, value);
    RemoveReadyActor(unit);
    battleWork.openMenus &= ~(1 << unit);
}

/*
 * @routine battle 800A6798 EventSetGaugeWait
 * WHAT IT DOES: Job: sets what the battle is busy with, for the modes where time waits.
 * HOW: Passes the state on.
 * Entry: not used, the state. Exit: nothing.
 */
void EventSetGaugeWait(s32 unit, s32 state)
{
    GetOrSetGaugeWait(state);
}

/*
 * @routine battle 800A67B8 EventStartActingAlone
 * WHAT IT DOES: Job: lets a party member act by itself, as when it is berserk.
 * HOW: Closes its menu and marks it. When it was waiting for its choice its first command is queued.
 * Entry: the unit. Exit: nothing.
 */
void EventStartActingAlone(s32 unit)
{
    RemoveReadyActor(unit);
    battleWork.selfActingMembers |= 1 << unit;
    if (battleWork.openMenus & 1 << unit) {
        QueuePlayerCommand(unit, GetFirstCommand(unit), 0, 0);
    }
}

/*
 * @routine battle 800A6834 EventStopActingAlone
 * WHAT IT DOES: Job: lets a party member be chosen for again.
 * HOW: Clears its mark.
 * Entry: the unit. Exit: nothing.
 */
void EventStopActingAlone(s32 unit)
{
    battleWork.selfActingMembers &= ~(1 << unit);
}

/*
 * @routine battle 800A6858 EventSetManipulated
 * WHAT IT DOES: Job: puts a unit under another's control, or frees it.
 * HOW: Under control it leaves the turns. When it is freed while its menu is open, an action without a
 *      command takes its place.
 * Entry: the unit, not 0 for control. Exit: nothing.
 */
void EventSetManipulated(s32 unit, s32 value)
{
    if (value) {
        EventDropActor(unit, value);
        battleWork.controlledActors |= 1 << unit;
    } else {
        battleWork.controlledActors &= ~(1 << unit);
        if (battleWork.openMenus & 1 << unit) {
            RemoveReadyActor(unit);
            QueuePlayerCommand(unit, -1, 0, 0);
        }
    }
}

/*
 * @routine battle 800A68FC EventStealRandomItem
 * WHAT IT DOES: Job: takes a random item from the bag.
 * HOW: Counts the lines that can be used in battle and walks to a random one of them. The item is told to
 *      the party's queue.
 * Entry: the unit it is for. Exit: nothing.
 */
void EventStealRandomItem(s32 unit)
{
    s32 count;
    s32 i;
    u16 item;

    count = 0;
    item = NOTHING;
    for (i = 0; i < BAG; i++) {
        if (battleItems[i].item != NOTHING && !(battleItems[i].restrictions & 1)) {
            count++;
        }
    }
    if (count) {
        count = battleWork.randomWord % count;
        for (i = 0; i < BAG; i++) {
            if (battleItems[i].item != NOTHING && !(battleItems[i].restrictions & 1) && --count < 0) {
                item = TakeOneBattleItem(i);
                break;
            }
        }
        if (item != NOTHING) {
            QueueBattleEvent(TO_PARTY, unit, 2, item);
        }
    }
}

/*
 * @routine battle 800A6A3C EventRefreshMenu
 * WHAT IT DOES: Job: has some of a unit's lists made again.
 * HOW: Adds the bits.
 * Entry: the unit, the bits. Exit: nothing.
 */
void EventRefreshMenu(s32 unit, s32 lists)
{
    battleWork.actorTimers[unit].menuPartsToRefresh |= lists;
}

/*
 * @routine battle 800A6A70 EventAddEnemySkill
 * WHAT IT DOES: Job: teaches a party member an enemy skill.
 * HOW: Writes the line and has the commands and the skills made again.
 * Entry: the unit, the spell. Exit: nothing.
 */
void EventAddEnemySkill(s32 unit, s32 spell)
{
    AddEnemySkillToMenu(unit, spell);
    battleWork.actorTimers[unit].menuPartsToRefresh |= 9;
}

/*
 * @routine battle 800A6AC4 EventForgetEnemies
 * WHAT IT DOES: Job: clears all marks of the six enemies.
 * HOW: Keeps only the bits of the party.
 * Entry: nothing. Exit: nothing.
 */
void EventForgetEnemies(void)
{
    battleWork.selfActingMembers &= 0xFC0F;
    battleWork.controlledActors &= 0xFC0F;
    battleWork.openMenus &= 0xFC0F;
    battleWork.busyActors &= 0xFC0F;
}

/*
 * @routine battle 800A6B1C EventFreeBusyMembers
 * WHAT IT DOES: Job: lets the party members that have chosen choose again.
 * HOW: The mark of having chosen becomes the mark of waiting, but not for one that acts by itself.
 * Entry: nothing. Exit: nothing.
 */
void EventFreeBusyMembers(void)
{
    s32 i;

    for (i = 0; i < PARTY; i++) {
        if (!(battleWork.selfActingMembers & 1 << i) && battleWork.busyActors & 1 << i) {
            battleWork.busyActors &= ~(1 << i);
            battleWork.openMenus |= 1 << i;
        }
    }
}

/*
 * @routine battle 800A6B88 EventRemoveThrownWeapon
 * WHAT IT DOES: Job: takes one item of a kind from the bag.
 * HOW: Looks for its line. A line that is locked is left as it is.
 * Entry: not used, the item. Exit: nothing.
 */
void EventRemoveThrownWeapon(s32 unit, s32 item)
{
    s32 i;

    for (i = 0; i < BAG; i++) {
        if (battleItems[i].item == item) {
            if (!(battleItems[i].restrictions & 9)) {
                TakeOneBattleItem(i);
            }
            break;
        }
    }
}

/*
 * @routine battle 800A6BFC EventWithoutEffect
 * WHAT IT DOES: Job: nothing.
 * HOW: An empty routine that fills a place in the table.
 * Entry: nothing. Exit: nothing.
 */
void EventWithoutEffect(void)
{
}

/*
 * @routine battle 800A6C04 EventShowLimitMessage
 * WHAT IT DOES: Job: shows a message with a character's name.
 * HOW: Puts text 38 together; it stays for 15 frames.
 * Entry: the unit. Exit: nothing.
 */
void EventShowLimitMessage(s32 unit)
{
    s16 character;

    character = shown_actors[unit].character;
    battleWork.messageText = MakeBattleMessage(GetBattleText(38), &character) + 256;
    battleWork.messageTime = 15;
}

/*
 * @routine battle 800A6C5C EventKeepStolenItem
 * WHAT IT DOES: Job: gives a unit a value its script can read.
 * HOW: Tells the rules and writes it down at once.
 * Entry: the unit, the value. Exit: nothing.
 */
void EventKeepStolenItem(s32 unit, s32 value)
{
    QueueBattleEvent(TO_RULES, unit, 20, value);
    battleScriptVars.battleActors[unit].stolenItem = value;
}

/*
 * @routine battle 800A6CC0 EventStatusRunsOut
 * WHAT IT DOES: Job: a status of a unit has run out.
 * HOW: A table turns the clock's number into the bit of the status.
 * Entry: the unit, the clock. Exit: nothing.
 */
void EventStatusRunsOut(s32 unit, s32 clock)
{
    s32 status;

    status = 1 << timedStatusBits[clock];
    battleScriptVars.battleActors[unit].statuses &= ~status;
}

/*
 * @routine battle 800A6D10 EventDeathSentenceEnds
 * WHAT IT DOES: Job: queues spell 54 for a unit, as when its doom has come.
 * HOW: Without targets it falls on the unit.
 * Entry: the unit. Exit: nothing.
 */
void EventDeathSentenceEnds(s32 unit)
{
    QueueBattleCommand(unit, 3, 2, 54, 0);
}

/*
 * @routine battle 800A6D3C EventTurnToStone
 * WHAT IT DOES: Job: a unit that was turning to stone is stone.
 * HOW: Changes one status bit into the other.
 * Entry: the unit. Exit: nothing.
 */
void EventTurnToStone(s32 unit)
{
    if (battleScriptVars.battleActors[unit].statuses & 0x2000) {
        battleScriptVars.battleActors[unit].statuses &= ~0x2000;
        battleScriptVars.battleActors[unit].statuses |= 0x4000;
    }
}

/*
 * @routine battle 800A6D88 EventPoisonHurts
 * WHAT IT DOES: Job: the poison of a unit bites.
 * HOW: Starts its clock again and queues command 35.
 * Entry: the unit. Exit: nothing.
 */
void EventPoisonHurts(s32 unit)
{
    if (battleScriptVars.battleActors[unit].statuses & 8) {
        battleWork.actorTimers[unit].statusTimers[6] = 10;
        QueueBattleCommand(unit, 3, 35, 0, 0);
    }
}

/*
 * @routine battle 800A6DFC EventUnusedTimerEnds
 * WHAT IT DOES: Job: nothing.
 * HOW: An empty routine that fills a place in the table.
 * Entry: nothing. Exit: nothing.
 */
void EventUnusedTimerEnds(void)
{
}

/*
 * @routine battle 800A6E04 EventNothing16
 * WHAT IT DOES: Job: nothing.
 * HOW: An empty routine that fills a place in the table.
 * Entry: nothing. Exit: nothing.
 */
void EventNothing16(void)
{
}

/*
 * @routine battle 800A6E0C EventLimitBreakUsed
 * WHAT IT DOES: Job: empties a party member's limit.
 * HOW: Clears it in the rules and tells the menu.
 * Entry: the unit. Exit: nothing.
 */
void EventLimitBreakUsed(s32 unit)
{
    if (unit < PARTY) {
        battleWork.partyActors[unit].shownLimitGauge = 0;
        battleWork.partyActors[unit].limitGauge = 0;
        QueueBattleEvent(TO_MENU, unit, 1, 0);
    }
}

/*
 * @routine battle 800A6E6C EventEnemySkillLearned
 * WHAT IT DOES: Job: passes a value on to the menu as job 13, the learning of an enemy skill.
 * HOW: Queues it.
 * Entry: the unit, the value. Exit: nothing.
 */
void EventEnemySkillLearned(s32 unit, s32 value)
{
    QueueBattleEvent(TO_MENU, unit, 13, value);
}

/*
 * @routine battle 800A6E9C EventRemoveMembers
 * WHAT IT DOES: Job: takes party members out of the battle for good.
 * HOW: For each bit: its place in the party, its record and its clocks are cleared, its queued actions lose
 *      their actor, and the items it had set aside go back.
 * Entry: not used, a bit for each member. Exit: nothing.
 */
void EventRemoveMembers(s32 unit, s32 members)
{
    s32 bit;
    s32 j;
    s32 i;

    for (i = 0; i < PARTY; i++) {
        bit = 1 << i;
        if (members & bit) {
            battleScriptVars.presentActors &= ~bit;
            battleScriptVars.partyActorMask &= ~bit;
            savedGame.partyMembers[i] = NOBODY;
            shown_actors[i].character = -1;
            battleScriptVars.battleActors[i].kind = -1;
            battleScriptVars.battleActors[i].nameNumber = 255;
            battleScriptVars.battleActors[i].statuses = 0;
            battleScriptVars.battleActors[i].flags = 0;
            battleWork.actorTimers[i].hpDrift = 0;
            for (j = 0; j < 16; j++) {
                battleWork.actorTimers[i].statusTimers[j] = 0;
            }
            for (j = 0; j < ACTIONS; j++) {
                if (battleWork.queuedActions[j].actor == i) {
                    battleWork.queuedActions[j].actor = -1;
                }
            }
            UpdateActorTimeSteps(i);
            ReturnReservedItems(i);
            QueueBattleEvent(TO_MENU, i, 2, 0);
        }
    }
}

/*
 * @routine battle 800A7034 EventShowStolenItem
 * WHAT IT DOES: Job: shows text 83 with a value in it.
 * HOW: Queues the text with the value as its argument.
 * Entry: the unit, the value. Exit: nothing.
 */
void EventShowStolenItem(s32 unit, s32 value)
{
    s16 arg;

    arg = value;
    ShowBattleTextWithValues(unit, 83, 1, &arg);
}

/*
 * @routine battle 800A7060 EventAskMenuRefresh
 * WHAT IT DOES: Job: has the menu make lists of a unit again.
 * HOW: Passes the bits on as job 12.
 * Entry: the unit, the bits. Exit: nothing.
 */
void EventAskMenuRefresh(s32 unit, s32 lists)
{
    QueueBattleEvent(TO_MENU, unit, 12, lists);
}

/*
 * @routine battle 800A7090 EventSetTimerFlag64
 * WHAT IT DOES: Job: sets bit 6 of a unit's second flags.
 * HOW: One store.
 * Entry: the unit. Exit: nothing.
 */
void EventSetTimerFlag64(s32 unit)
{
    battleWork.actorTimers[unit].flags |= 0x40;
}

/*
 * @routine battle 800A70C4 EventShowArenaHandicap
 * WHAT IT DOES: Job: shows the effect of a spell on a unit without casting it.
 * HOW: Adds a step with the spell's effect and the unit's status to the show.
 * Entry: the unit, the spell. Exit: nothing.
 */
void EventShowArenaHandicap(s32 unit, s32 spell)
{
    QueueSingleAnimation(unit, 52, 2, attackRecords[spell].effect, 0, 9, battleScriptVars.battleActors[unit].statuses);
}

/*
 * @routine battle 800A7130 EventSetShownMaximum
 * WHAT IT DOES: Job: changes the largest HP and MP the menu shows for a party member.
 * HOW: Either the values of the battle or the ones that were kept before.
 * Entry: the unit, 1 for the battle's. Exit: nothing.
 */
void EventSetShownMaximum(s32 unit, s32 battle)
{
    if (unit < PARTY) {
        if (battle) {
            memberBattleRecords[unit].maxHp = battleScriptVars.battleActors[unit].maxHp;
            memberBattleRecords[unit].maxMp = battleScriptVars.battleActors[unit].maxMp;
        } else {
            memberBattleRecords[unit].maxHp = battleWork.partyActors[unit].baseMaxHp;
            memberBattleRecords[unit].maxMp = battleWork.partyActors[unit].baseMaxMp;
        }
    }
}

/*
 * @routine battle 800A71E0 EventNothing25
 * WHAT IT DOES: Job: nothing.
 * HOW: An empty routine that fills a place in the table.
 * Entry: nothing. Exit: nothing.
 */
void EventNothing25(void)
{
}

/*
 * @routine battle 800A71E8 NextEventPlace
 * WHAT IT DOES: Gives the place after another in a queue of jobs.
 * HOW: The queue is a ring of 128.
 * Entry: the place. Exit: the next.
 */
s32 NextEventPlace(s32 place)
{
    place++;
    return place & (PLACES - 1);
}

/*
 * @routine battle 800A71F4 ClearBattleEvents
 * WHAT IT DOES: Empties the three queues of jobs.
 * HOW: Frees every place and sets both ends to 0.
 * Entry: nothing. Exit: nothing.
 */
void ClearBattleEvents(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < QUEUES; i++) {
        for (j = 0; j < PLACES; j++) {
            battleEvents[i][j].actor = NOBODY;
        }
        battleEventRead[i] = 0;
        battleEventWrite[i] = 0;
    }
}

/*
 * @routine battle 800A7254 QueueBattleEvent
 * WHAT IT DOES: Puts a job into a queue.
 * HOW: The unit is written last, because it is what makes the place count. When the queue is full the job
 *      is lost.
 * Entry: the queue, the unit, the job, a value. Exit: nothing.
 */
void QueueBattleEvent(s32 queue, s32 unit, s32 job, s32 value)
{
    s32 place;
    Event *event;

    place = battleEventWrite[queue];
    event = &battleEvents[queue][place];
    if (event->actor == NOBODY) {
        event->value = value;
        event->job = job;
        event->actor = unit;
        battleEventWrite[queue] = NextEventPlace(place);
    }
}

/*
 * @routine battle 800A72C8 RunBattleEvents
 * WHAT IT DOES: Does the jobs that wait in a queue.
 * HOW: Each queue has a table of routines, one for each job. The place is freed after the routine returns.
 * Entry: the queue. Exit: nothing.
 */
void RunBattleEvents(s32 queue)
{
    s32 place;
    Event *event;

    while (place = battleEventRead[queue], event = &battleEvents[queue][place], event->actor != NOBODY) {
        battleEventRoutines[queue][event->job](event->actor, event->value);
        event->actor = NOBODY;
        battleEventRead[queue] = NextEventPlace(place);
    }
}

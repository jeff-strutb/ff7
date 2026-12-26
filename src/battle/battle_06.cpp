#include "game.h"

/* WHAT IT DOES: Battle event: an action is over and the turn gauge starts again at zero.
 * HOW: For a manipulated enemy it is the gauge of the member who controls it. The actor is no
 *      longer busy.
 * Entry: the actor, a value that is not used.
 * Exit: nothing. */
/* @implements 0x00434600 ff7 EventResetTurnGauge */
void EventResetTurnGauge(int actor, int value)
{
    actor = GetControllingMember(actor);
    actorTimers[actor].gauge = 0;
    busyActors &= ~(1 << actor);
}

/* WHAT IT DOES: Battle event: takes an actor out of the line for commands.
 * HOW: The command window closes when it was the first one.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x0043463E ff7 EventLeaveCommandLine */
void EventLeaveCommandLine(int actor)
{
    RemoveReadyActor(actor);
}

/* WHAT IT DOES: Battle event: the limit gauge shown for a member falls to zero.
 * HOW: Attack takes the place of Limit in the menu again. Enemies have no such gauge.
 * Entry: the actor, a value that is not used.
 * Exit: nothing. */
/* @implements 0x0043464F ff7 EventEmptyLimitGauge */
void EventEmptyLimitGauge(int actor, int value)
{
    if (actor < 3) {
        ClearLimitCommand(actor);
        memberStats[actor].limitGauge = 0;
        limitReadyMembers &= ~(1 << actor);
    }
}

/* WHAT IT DOES: Battle event: a member can act again and gets into the line for commands anew.
 * HOW: Only when it was waiting for a command: with a full gauge it goes to the end of the
 *      line, otherwise it no longer waits.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00434693 ff7 EventRenewCommandLine */
void EventRenewCommandLine(int actor)
{
    RemoveReadyActor(actor);
    if (waitingMembers & 1 << actor) {
        if (actorTimers[actor].gauge == 0xffff) {
            AddReadyActor(actor);
        } else {
            waitingMembers &= ~(1 << actor);
        }
    }
}

/* WHAT IT DOES: Battle event: an actor has died or left the battle.
 * HOW: Empties its turn and limit gauges, takes it out of the line for commands and clears the
 *      marks for waiting and acting by itself.
 * Entry: the actor, a value that is not used.
 * Exit: nothing. */
/* @implements 0x004346FF ff7 EventDropActor */
void EventDropActor(int actor, int value)
{
    EventResetTurnGauge(actor, value);
    EventEmptyLimitGauge(actor, value);
    RemoveReadyActor(actor);
    waitingMembers &= ~(1 << actor);
    automaticMembers &= ~(1 << actor);
}

/* WHAT IT DOES: Battle event: an item has come into the battle, for instance by stealing, and
 *      goes to the item list.
 * HOW: Reserves it for actor 10, who is nobody. Such items are put in the list after the
 *      action.
 * Entry: the actor, which is not used; the item.
 * Exit: nothing. */
/* @implements 0x00434766 ff7 EventAddItemToList */
void EventAddItemToList(int actor, s16 item)
{
    ReserveBattleItem(10, item);
}

/* WHAT IT DOES: Battle event: ends the turn of an actor without a command.
 * HOW: Its turn gauge starts at zero and it leaves the line for commands.
 * Entry: the actor, a value that is not used.
 * Exit: nothing. */
/* @implements 0x0043477A ff7 EventEndActorTurn */
void EventEndActorTurn(int actor, int value)
{
    EventResetTurnGauge(actor, value);
    RemoveReadyActor(actor);
    waitingMembers &= ~(1 << actor);
}

/* WHAT IT DOES: Battle event: sets the marks for a gauge that waits behind a running action.
 * HOW: Hands them to GetOrSetGaugeWait, which starts the waiting time again.
 * Entry: the actor, which is not used; the marks.
 * Exit: nothing. */
/* @implements 0x004347B8 ff7 EventSetGaugeWait */
void EventSetGaugeWait(int actor, int marks)
{
    GetOrSetGaugeWait(marks);
}

/* WHAT IT DOES: Battle event: a member has become berserk or confused and acts without
 *      commands.
 * HOW: Leaves the line for commands. When it was waiting for a command, its first command is
 *      queued at once.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x004347C9 ff7 EventStartActingAlone */
void EventStartActingAlone(int actor)
{
    RemoveReadyActor(actor);
    automaticMembers |= 1 << actor;
    if (waitingMembers & 1 << actor) {
        QueuePlayerCommand(actor, GetFirstCommand(actor), 0, 0);
    }
}

/* WHAT IT DOES: Battle event: a member is no longer berserk or confused and gets commands
 *      again.
 * HOW: Clears its bit in automaticMembers.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x0043482C ff7 EventStopActingAlone */
void EventStopActingAlone(int actor)
{
    automaticMembers &= ~(1 << actor);
}

/* WHAT IT DOES: Battle event: an enemy is manipulated, or is free again.
 * HOW: A manipulated enemy loses its gauge and its turn. When it gets free while it was
 *      waiting, a turn by its script is queued.
 * Entry: the enemy, 1 when it is manipulated.
 * Exit: nothing. */
/* @implements 0x0043484E ff7 EventSetManipulated */
void EventSetManipulated(int actor, int isManipulated)
{
    if (isManipulated) {
        EventDropActor(actor, isManipulated);
        manipulatedActors |= 1 << actor;
    } else {
        manipulatedActors &= ~(1 << actor);
        if (waitingMembers & 1 << actor) {
            RemoveReadyActor(actor);
            QueuePlayerCommand(actor, -1, 0, 0);
        }
    }
}

/* WHAT IT DOES: Battle event: an enemy steals an item from the party.
 * HOW: Counts the items without restriction 1 and takes the one that the random number of the
 *      frame points at. A further event shows which item is gone and leaves it with the thief.
 * Entry: the enemy.
 * Exit: nothing. */
/* @implements 0x004348D9 ff7 EventStealRandomItem */
void EventStealRandomItem(int thief)
{
    u16 theStolen;
    int itemsToSkip;
    int place;
    int itemCount;

    itemCount = 0;
    theStolen = 0xffff;
    for (place = 0; place < 320; place++) {
        if (battleItems[place].item != 0xffff && !(battleItems[place].restrictions & 1)) {
            itemCount++;
        }
    }
    if (itemCount) {
        itemsToSkip = frameRandomWord % itemCount;
        for (place = 0; place < 320; place++) {
            if (battleItems[place].item != 0xffff && (!(battleItems[place].restrictions & 1) && (--itemsToSkip) < 0)) {
                theStolen = TakeOneBattleItem(place);
                break;
            }
        }
        if (theStolen != 0xffff) {
            QueueBattleEvent(1, thief, 2, theStolen);
        }
    }
}

/* WHAT IT DOES: Takes one piece out of a place of the battle's item list.
 * HOW: The last piece empties the place, which then gets the restrictions 2 and 8. The open
 *      item list starts again.
 * Entry: the place.
 * Exit: the item, or -1 when the place holds none. */
/* @implements 0x004349F0 ff7 TakeOneBattleItem */
s16 TakeOneBattleItem(int place)
{
    s16 takenItem;

    takenItem = 0xffff;
    if (battleItems[place].count) {
        battleItems[place].count--;
        takenItem = battleItems[place].item;
        if (!battleItems[place].count) {
            battleItems[place].item = 0xffff;
            battleItems[place].restrictions = 10;
        }
        battleItemsChanged = 255;
    }
    return takenItem;
}

/* WHAT IT DOES: Battle event: parts of an actor's battle menu are to be worked out again.
 * HOW: Adds the bits to those that wait already.
 * Entry: the actor, the mask of the parts.
 * Exit: nothing. */
/* @implements 0x00434A74 ff7 EventRefreshMenu */
void EventRefreshMenu(int actor, u8 menuParts)
{
    actorTimers[actor].menuPartsToRefresh |= menuParts;
}

/* WHAT IT DOES: Battle event: a member has learned an enemy skill, which goes into the battle
 *      menu.
 * HOW: Fills the entry of the skill and has the command list and the list of enemy skills
 *      worked out again.
 * Entry: the member, the number of the attack.
 * Exit: nothing. */
/* @implements 0x00434A94 ff7 EventAddEnemySkill */
void EventAddEnemySkill(int member, int attack)
{
    AddEnemySkillToMenu(member, attack);
    actorTimers[member].menuPartsToRefresh |= 9;
}

/* WHAT IT DOES: Battle event: clears all marks of the enemies before the next battle of a row.
 * HOW: Keeps the low four bits of the masks for acting alone, manipulated, waiting and busy,
 *      and those above the ten actors.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00434AC3 ff7 EventForgetEnemies */
void EventForgetEnemies(void)
{
    automaticMembers &= 0xfc0f;
    manipulatedActors &= 0xfc0f;
    waitingMembers &= 0xfc0f;
    busyActors &= 0xfc0f;
}

/* WHAT IT DOES: Battle event: members whose command was not carried out in the last battle of a
 *      row get to choose again.
 * HOW: Those that are busy and do not act alone are marked as waiting for a command.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00434B0E ff7 EventFreeBusyMembers */
void EventFreeBusyMembers(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        if (!(automaticMembers & 1 << member) && busyActors & 1 << member) {
            busyActors &= ~(1 << member);
            waitingMembers |= 1 << member;
        }
    }
}

/* WHAT IT DOES: Battle event: a weapon that was picked for throwing leaves the battle items.
 * HOW: Takes one piece from the first place with this item, when nothing speaks against
 *      throwing it.
 * Entry: the actor, which is not used; the weapon.
 * Exit: nothing. */
/* @implements 0x00434B9A ff7 EventRemoveThrownWeapon */
void EventRemoveThrownWeapon(int actor, int weapon)
{
    int place;

    for (place = 0; place < 320; place++) {
        if (battleItems[place].item == weapon) {
            if (!(battleItems[place].restrictions & 9)) {
                TakeOneBattleItem(place);
            }
            break;
        }
    }
}

/* WHAT IT DOES: Battle event that does nothing.
 * HOW: It is the first of the second queue.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00434BF6 ff7 EventWithoutEffect */
void EventWithoutEffect(void)
{
}

/* WHAT IT DOES: Battle event: shows for 15 frames that the limit gauge of a member is full.
 * HOW: Puts the character into battle text 38 and notes the message as the one on top.
 * Entry: the member.
 * Exit: nothing. */
/* @implements 0x00434BFB ff7 EventShowLimitMessage */
void EventShowLimitMessage(int member)
{
    int message;
    s16 theCharacter;
    GameText *messageText;

    theCharacter = shownActors[member].character;
    messageText = GetBattleText(38);
    message = MakeBattleMessage(messageText, (u16 *)&theCharacter);
    topMessage = message + 256;
    topMessageFrames = 15;
}

/* WHAT IT DOES: Battle event: a thief keeps the item it has stolen.
 * HOW: Notes it on the thief and queues the event that shows the message.
 * Entry: the thief, the item.
 * Exit: nothing. */
/* @implements 0x00434C50 ff7 EventKeepStolenItem */
void EventKeepStolenItem(int thief, int item)
{
    QueueBattleEvent(2, thief, 20, item);
    battleActors[thief].stolenItem = item;
}

/* WHAT IT DOES: Battle event: a timed status is over.
 * HOW: Clears the status bit that belongs to the timer.
 * Entry: the actor, the number of the timer.
 * Exit: nothing. */
/* @implements 0x00434C7A ff7 EventStatusRunsOut */
void EventStatusRunsOut(int actor, int timer)
{
    int statusBit;

    statusBit = 1 << timedStatusBits[timer];
    battleActors[actor].statuses &= ~statusBit;
}

/* WHAT IT DOES: Battle event: the countdown of the death sentence is over.
 * HOW: Queues with priority 3 the spell 54, which the actor casts without a target mask of its
 *      own.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00434CB6 ff7 EventDeathSentenceEnds */
void EventDeathSentenceEnds(int actor)
{
    QueueBattleCommand(actor, 3, 2, 54, 0);
}

/* WHAT IT DOES: Battle event: an actor that was slowly turning to stone is stone now.
 * HOW: Does nothing when the status was healed in the meantime.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00434CCF ff7 EventTurnToStone */
void EventTurnToStone(int actor)
{
    if (battleActors[actor].statuses & 0x2000) {
        battleActors[actor].statuses &= ~0x2000;
        battleActors[actor].statuses |= 0x4000;
    }
}

/* WHAT IT DOES: Battle event: poison hurts an actor.
 * HOW: Sets the timer to 10 again and queues command 35, which takes the HP, with priority 3.
 *      Nothing happens when the poison was healed.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00434D20 ff7 EventPoisonHurts */
void EventPoisonHurts(int actor)
{
    if (battleActors[actor].statuses & 8) {
        actorTimers[actor].poisonTimer = 10;
        QueueBattleCommand(actor, 3, 35, 0, 0);
    }
}

/* WHAT IT DOES: Battle event for the four timers without a status; it does nothing.
 * HOW: It stands in the table of the third queue at the numbers 12 to 15.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00434D59 ff7 EventUnusedTimerEnds */
void EventUnusedTimerEnds(void)
{
}

/* WHAT IT DOES: Battle event that does nothing.
 * HOW: It is number 16 of the third queue.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00434D5E ff7 EventNothing16 */
void EventNothing16(void)
{
}

/* WHAT IT DOES: Battle event: a member has used a limit break.
 * HOW: Clears the limit gauge and its copy for the picture and queues the event that empties
 *      the one in the menu.
 * Entry: the actor; enemies are ignored.
 * Exit: nothing. */
/* @implements 0x00434D63 ff7 EventLimitBreakUsed */
void EventLimitBreakUsed(int actor)
{
    if (actor < 3) {
        partyActors[actor].shownLimitGauge = 0;
        partyActors[actor].limitGauge = 0;
        QueueBattleEvent(0, actor, 1, 0);
    }
}

/* WHAT IT DOES: Battle event: passes a learned enemy skill on to the battle menu.
 * HOW: Puts the event of the first queue behind it.
 * Entry: the member, the number of the attack.
 * Exit: nothing. */
/* @implements 0x00434D9E ff7 EventEnemySkillLearned */
void EventEnemySkillLearned(int member, int attack)
{
    QueueBattleEvent(0, member, 13, attack);
}

/* WHAT IT DOES: Battle event: takes party members out of the battle for good, because an attack
 *      has blown them away or they were joined into another one.
 * HOW: Clears for each of them presence, character, statuses, flags and timers, strikes its
 *      queued actions, gives back its items and drops it from the turns.
 * Entry: the actor, which is not used; the mask of the members.
 * Exit: nothing. */
/* @implements 0x00434DB7 ff7 EventRemoveMembers */
void EventRemoveMembers(int actor, int members)
{
    int bit;
    int timer;
    int member;

    for (member = 0; member < 3; member++) {
        bit = 1 << member;
        if (members & bit) {
            presentActors &= ~bit;
            partyActorMask &= ~bit;
            partyMembers[member] = 255;
            shownActors[member].character = 255;
            battleActors[member].kind = 255;
            battleActors[member].nameNumber = 255;
            battleActors[member].statuses = 0;
            battleActors[member].flags = 0;
            actorTimers[member].hpDrift = 0;
            for (timer = 0; timer < 16; timer++) {
                *(u8 *)((char *)actorTimers + member * 68 + timer + 16) = 0;
            }
            for (timer = 0; timer < 64; timer++) {
                if (actionQueue[timer].actor == member) {
                    actionQueue[timer].actor = 255;
                }
            }
            UpdateActorTimeSteps(member);
            ReturnReservedItems(member);
            QueueBattleEvent(0, member, 2, 0);
        }
    }
}

/* WHAT IT DOES: Battle event: shows which item was stolen from the party.
 * HOW: Fills the item into battle text 83.
 * Entry: the thief, the item.
 * Exit: nothing. */
/* @implements 0x00434F14 ff7 EventShowStolenItem */
void EventShowStolenItem(int thief, s16 item)
{
    s16 shownItem;

    shownItem = item;
    ShowBattleTextWithValues(thief, 83, 1, (u16 *)&shownItem);
}

/* WHAT IT DOES: Battle event: passes on that parts of a battle menu are to be worked out again.
 * HOW: Puts the event of the first queue behind it.
 * Entry: the actor, the mask of the parts.
 * Exit: nothing. */
/* @implements 0x00434F38 ff7 EventAskMenuRefresh */
void EventAskMenuRefresh(int actor, int menuParts)
{
    QueueBattleEvent(0, actor, 12, menuParts);
}

/* WHAT IT DOES: Battle event: marks an actor whose values were shown to the player by the
 *      command Sense.
 * HOW: Sets flag 64 of its timers' record. Nothing in the battle reads this flag.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00434F51 ff7 EventSetTimerFlag64 */
void EventSetTimerFlag64(int actor)
{
    actorTimers[actor].flags |= 0x40;
}

/* WHAT IT DOES: Battle event: shows on a member what the handicap of the arena did to it.
 * HOW: Plays script 52 with the effect of the given attack as if the member had cast it, with
 *      the member as its own target.
 * Entry: the member, the number of the attack.
 * Exit: nothing. */
/* @implements 0x00434F71 ff7 EventShowArenaHandicap */
void EventShowArenaHandicap(int member, int attack)
{
    int effectNumber;

    effectNumber = attackRecordCosts[attack].effectNumber;
    QueueSingleAnimation(member, 52, 2, effectNumber, 0, 9, battleActors[member].statuses);
}

/* WHAT IT DOES: Battle event: sets the highest HP and MP that the menu shows for a member.
 * HOW: Takes them from the battle record when the battle has changed them, or the normal ones.
 * Entry: the actor, 1 for the changed values or 0 for the normal ones.
 * Exit: nothing. */
/* @implements 0x00434FAF ff7 EventSetShownMaximum */
void EventSetShownMaximum(int actor, int useChanged)
{
    if (actor < 3) {
        if (useChanged) {
            memberStats[actor].maxHp = battleActors[actor].maxHp;
            memberStats[actor].maxMp = battleActors[actor].maxMp;
        } else {
            memberStats[actor].maxHp = partyActors[actor].baseMaxHp;
            memberStats[actor].maxMp = partyActors[actor].baseMaxMp;
        }
    }
}

/* WHAT IT DOES: Battle event that does nothing.
 * HOW: It is number 25, the last of the third queue.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00435036 ff7 EventNothing25 */
void EventNothing25(void)
{
}

/* WHAT IT DOES: Empties the three event queues of the battle.
 * HOW: Sets the actor of all 128 places to 255 and both ends of each queue to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0043503B ff7 ClearBattleEvents */
void ClearBattleEvents(void)
{
    int j;
    int i;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 128; j++) {
            *(u8 *)((char *)battleEventQueues + i * 512 + j * 4) = 255;
        }
        battleEventRead[i] = 0;
        battleEventWrite[i] = 0;
    }
}

/* WHAT IT DOES: Puts an event in one of the three event queues of the battle.
 * HOW: The queues 0 and 1 are worked off in every frame, by the turn gauges and by the turn
 *      state; queue 2 between two actions. A full queue loses the event.
 * Entry: the queue, the actor, the kind of the event, its value.
 * Exit: nothing. */
/* @implements 0x004350A9 ff7 QueueBattleEvent */
void QueueBattleEvent(int queue, int actor, int kind, int value)
{
    int place;
    BattleEvent *battleEvent;

    place = battleEventWrite[queue];
    battleEvent = (BattleEvent *)((int)&battleEventQueues[0].actor + queue * 512 + place * 4);
    if (battleEvent->actor == 255) {
        battleEvent->value = value;
        battleEvent->kind = kind;
        battleEvent->actor = actor;
        battleEventWrite[queue] = NextEventPlace(place);
    }
}

/* WHAT IT DOES: Gives the place after a place in an event queue.
 * HOW: After the last of the 128 places comes the first.
 * Entry: the place.
 * Exit: the next one. */
/* @implements 0x00435113 ff7 NextEventPlace */
int NextEventPlace(int place)
{
    place++;
    place &= 0x7f;
    return place;
}

/* WHAT IT DOES: Carries out all events that wait in one event queue.
 * HOW: Each queue has its own table of routines, chosen by the kind of the event. Events that a
 *      routine adds to the same queue are carried out too.
 * Entry: the queue.
 * Exit: nothing; the queue is empty. */
/* @implements 0x0043512D ff7 RunBattleEvents */
void RunBattleEvents(int queue)
{
    int *routines;
    int place;
    WaitingBattleEvent *battleEvent;

    while (place = battleEventRead[queue], battleEvent = (WaitingBattleEvent *)((int)&battleEventQueues[0].actor + queue * 512 + place * 4), battleEvent->actor != 255) {
        routines = (int *)battleEventRoutines[queue];
        ((int (*)(int, int))routines[battleEvent->kind])(battleEvent->actor, battleEvent->value);
        battleEvent->actor = 255;
        battleEventRead[queue] = NextEventPlace(place);
    }
}

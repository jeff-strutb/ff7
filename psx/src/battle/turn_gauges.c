/* The turn gauges and what a picture of the battle does to the rules. */
#include "ff7.h"
#include "battle_rules.h"

#define WAITING 16

extern s32 playerCommandRead;
extern s32 playerCommandWrite;
extern QueuedAction playerCommands[];
extern s32 battleMenuState;
extern s32 battleMenuStateTime;
extern s32 countdownFrames;
extern u16 battleTimeStopped;
extern s32 battle_error_text_time;
extern s32 currentBattleFormation;
extern u8 battleShowState;
extern u16 battleMessageFlags;
extern u8 cinematicEffectActive;
extern s32 BattleRandomWord(void);
extern void AddBattleTime(void);
extern void UpdateMemberGauges(void);
extern s32 GetCountdownTimePassed(s32 unit);

/*
 * @routine battle 800A37F8 GetOrSetGaugeWait
 * WHAT IT DOES: Sets or reads what the player is doing in the menus, for the modes where time waits.
 * HOW: Setting it also starts the count of frames it has lasted.
 * Entry: the new state, or a negative number to read it. Exit: the state when read, else 0.
 */
s32 GetOrSetGaugeWait(s32 state)
{
    s32 now;

    now = 0;
    if (state < 0) {
        now = battleMenuState;
    } else {
        battleMenuState = state;
        battleMenuStateTime = 0;
    }
    return now;
}

/*
 * @routine battle 800A3828 AreTurnGaugesStopped
 * WHAT IT DOES: Says whether the gauges stand still in this frame.
 * HOW: They do in the full waiting mode while certain windows are open, while a show or a script holds the
 *      battle, and when a menu has been open too long with a unit waiting.
 * Entry: nothing. Exit: not 0 when they stand still.
 */
s32 AreTurnGaugesStopped(void)
{
    s32 still;

    still = 0;
    if (battleMenuState == 3) {
        battleMenuStateTime += battleWork.battleTimeStep;
    }
    if (battleWork.waitMode == 2) {
        switch (battleInputWindow) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 24:
        case 26:
        case 27:
            still = 1;
        }
    }
    still |= IsBattlePictureBusy();
    still |= battleScriptVars.specialBattleFlags & 3 ? 1 : 0;
    if (battleMenuStateTime > 0x4000) {
        still = 1;
    }
    return still;
}

/*
 * @routine battle 800A38FC UpdateAtbGauges
 * WHAT IT DOES: Moves the battle's clocks on by one frame.
 * HOW: While both shoulder buttons are held the party's chance to run is counted. Every unit that may act
 *      gets its step added to its gauge, four times as much with a full limit. A full gauge queues the turn
 *      of an enemy or of a unit that acts by itself, or puts a party member in line for the menu. Then the
 *      limit gauges follow their values by four a frame, and the bag takes in what was given back.
 * Entry: nothing. Exit: nothing.
 */
void UpdateAtbGauges(void)
{
    s32 shown;
    s32 fill;
    Member *member;
    ActorTimers *work;
    s32 gauge;
    s32 step;
    s32 i;
    s32 pad;

    pad = heldButtons;
    RunBattleEvents(TO_MENU);
    battleTimeStopped |= 1;
    if (!AreTurnGaugesStopped()) {
        battleTimeStopped &= 0xFFFE;
        if (battleWork.escapeCounter && battleWork.escapeCounter == battleWork.escapeCounterSeen) {
            if ((pad & 0xC) == 0xC) {
                battleWork.runHeld++;
            }
            battleWork.runFrames++;
            battleWork.runTime += battleWork.battleTimeStep;
            if (battleWork.runTime > 0x2000) {
                battleWork.runTime -= 0x2000;
                if (battleWork.runFrames < battleWork.runHeld * 2 && (battleWork.randomWord < 0x4000 || battleWork.battleAttackType == 1 || battleWork.battleAttackType == 3)) {
                    battleWork.escapeCounter--;
                }
                battleWork.runFrames = 0;
                battleWork.runHeld = 0;
            }
        }
        AddBattleTime();
        for (i = 0; i < UNITS; i++) {
            if (1 << i & ((battleSetup.activeActors | 0x3F0) & (battleSetup.selfActingActors | 7))) {
                work = &battleWork.actorTimers[i];
                gauge = work->gauge;
                step = work->gaugeStep;
                if (gauge != NOTHING) {
                    if (work->gaugeFlags & 1) {
                        step *= 4;
                    }
                    if (battleWork.controlledActors & 1 << i) {
                        step = 0;
                    }
                    gauge += step;
                    if (gauge > 0xFFFF) {
                        gauge = 0xFFFF;
                    }
                    work->gauge = gauge;
                    if (gauge == 0xFFFF) {
                        if (i >= PARTY || battleScriptVars.battleActors[i].flags & 0x10) {
                            QueuePlayerCommand(i, -1, 0, 0);
                        } else if (battleWork.selfActingMembers & 1 << i) {
                            QueuePlayerCommand(i, GetFirstCommand(i), 0, 0);
                        } else {
                            AddReadyActor(i);
                            battleWork.openMenus |= 1 << i;
                        }
                        work->gaugeFlags &= 0xFFFE;
                        battleMenuState |= 2;
                    }
                }
            }
        }
    }
    UpdateMemberGauges();
    for (i = 0; i < PARTY; i++) {
        member = &memberBattleRecords[i];
        shown = member->limitGauge >> 8;
        fill = battleWork.partyActors[i].shownLimitGauge;
        if (battleScriptVars.specialBattleFlags & 8) {
            fill = countdownFrames * 255 / battleScriptVars.battleCountdown;
            if (fill > 255) {
                fill = 255;
            }
        }
        if (shown < fill) {
            shown += 4;
            if (shown > fill) {
                shown = fill;
            }
            if (shown == 255) {
                ReadyLimitCommand(i);
                QueueBattleEvent(TO_PARTY, i, 1, 0);
            }
            member->limitGauge = shown << 8;
        }
    }
    for (i = 0; i < PARTY; i++) {
        memberBattleRecords[i].turnGauge = battleWork.actorTimers[i].gauge;
    }
    PutBackReturnedItems();
}

/*
 * @routine battle 800A3D4C QueueBattleAction
 * WHAT IT DOES: Puts an action in the queue.
 * HOW: The first free entry takes it with the next number of its priority. For a turn of a unit the mark
 *      of defending is cleared, and set again when the action is to defend.
 * Entry: the action; its number is filled in. Exit: nothing.
 */
void QueueBattleAction(QueuedAction *action)
{
    QueuedAction *new;
    s32 priority;
    s32 i;

    new = action;
    priority = new->priority;
    for (i = 0; i < ACTIONS; i++) {
        if (battleWork.queuedActions[i].priority == NOBODY) {
            new->order = battleWork.actionQueueWrite[priority];
            battleWork.queuedActions[i] = *new;
            battleWork.actionQueueWrite[priority]++;
            battleWork.lastQueuedPriority = priority;
            if (new->priority >= 2) {
                battleScriptVars.battleActors[new->actor].flags &= ~0x20;
                if ((new->command & 0x3F) == 19) {
                    battleScriptVars.battleActors[new->actor].flags |= 0x20;
                }
            }
            break;
        }
    }
}

/*
 * @routine battle 800A3E98 QueueBattleCommand
 * WHAT IT DOES: Puts an action in the queue, given by its parts.
 * HOW: Builds the record and queues it.
 * Entry: the unit, the priority, the command, its parameter, the targets. Exit: nothing.
 */
void QueueBattleCommand(s32 unit, s32 priority, s32 command, s32 param, s32 targets)
{
    QueuedAction new;

    new.priority = priority;
    new.actor = unit;
    new.command = command;
    new.argument = param;
    new.targets = targets;
    QueueBattleAction(&new);
}

/*
 * @routine battle 800A3ED0 UpdateBattleTurnState
 * WHAT IT DOES: Brings the rules and the picture together before each frame is drawn.
 * HOW: A loading error shows a message and nothing else. Otherwise: what the menus asked for is done; when
 *      running succeeds the end flag is set and the party turns; messages count down; the player's actions
 *      go to the queue. The party's standing animations follow from death, low HP, status and the running
 *      buttons. The two counters over a unit's head are worked out from their clocks.
 * Entry: nothing. Exit: nothing.
 */
void UpdateBattleTurnState(void)
{
    s32 turn;
    s32 running;
    s32 bit;
    s32 cannot;
    s32 i;
    s32 anim;
    s32 low;
    s32 left;
    Member *member;
    BattleActor *unit;
    ActorTimers *work;
    s16 args[2];

    cannot = 0;
    running = (heldButtons & 0xC) == 0xC;
    countdownFrames++;
    if (battle_error >= 0x100) {
        turn = battle_error_text_time++ / 32;
        args[0] = currentBattleFormation;
        args[1] = battle_error & 0xFF;
        ShowBattleMessage(MakeBattleMessage(GetBattleText(turn % 3 + 110), args) + 0x100);
        return;
    }
    battleWork.randomWord = BattleRandomWord();
    RunBattleEvents(TO_PARTY);
    for (i = 0; i < PARTY; i++) {
        bit = 1 << i;
        if (battleScriptVars.partyActorMask & bit && battleWork.actorTimers[i].gaugeStep == 0) {
            cannot |= bit;
        }
    }
    if (battleScriptVars.battleEndFlags == 0 && running) {
        if (!(battleSetup.battleModeFlags & 8) && cannot != battleScriptVars.partyActorMask && battleSetup.targetGroup < 2) {
            if (battleWork.escapeCounterSeen != battleWork.escapeCounter && battleWork.escapeCounter == 0) {
                battleScriptVars.battleEndFlags |= 4;
                for (i = 0; i < PARTY; i++) {
                    battleScriptVars.battleActors[i].forcedIdleAnimation = 13;
                }
            }
            battleWork.escapeCounterSeen = battleWork.escapeCounter;
        } else {
            ShowBattleMessage(54);
        }
    }
    if (battleWork.messageTime) {
        ShowBattleMessage(battleWork.messageText);
        battleWork.messageTime--;
    }
    while (playerCommandRead != playerCommandWrite) {
        QueueBattleAction(&playerCommands[playerCommandRead]);
        playerCommandRead = (playerCommandRead + 1) & (WAITING - 1);
    }
    for (i = 0; i < PARTY; i++) {
        member = &memberBattleRecords[i];
        unit = &battleScriptVars.battleActors[i];
        low = member->hp << 2 < member->maxHp;
        anim = unit->forcedIdleAnimation;
        if (shown_actors[i].shownStatuses & 1) {
            anim = 2;
        } else if (battleScriptVars.battleEndFlags == 0 && anim == 0) {
            if (low || shown_actors[i].shownStatuses & 0xE20008C) {
                anim = 1;
            }
            if (running && !(cannot & 1 << i)) {
                anim = 13;
            }
        }
        unit->idleAnimation = anim;
    }
    for (i = 0; i < UNITS; i++) {
        work = &battleWork.actorTimers[i];
        left = 255;
        if (shown_actors[i].shownStatuses & 0x200000) {
            left = work->statusTimers[2];
            if (left != 255) {
                left -= GetCountdownTimePassed(i);
            }
            if (left < 0) {
                left = 0;
            }
        }
        shown_actors[i].deathCountdown = left;
        left = 255;
        if (shown_actors[i].shownStatuses & 0x2000) {
            left = work->statusTimers[3] - GetCountdownTimePassed(i);
            if (left < 0) {
                left = 0;
            }
        }
        shown_actors[i].stoneCountdown = left;
    }
    for (i = 0; i < PARTY; i++) {
        shown_actors[i].idleAnimation = battleScriptVars.battleActors[i].idleAnimation;
    }
}

/*
 * @routine battle 800A4350 QueuePlayerCommand
 * WHAT IT DOES: Hands a unit's chosen action over from the menus to the rules.
 * HOW: The actions wait in a ring of 16; when it is full the action is lost. A limit goes one priority
 *      earlier. An item is set aside so that no one else can use it. The unit leaves the line for the menu.
 * Entry: the unit, the command, its parameter, the targets. Exit: nothing.
 */
void QueuePlayerCommand(s16 unit, s16 command, s16 param, s16 targets)
{
    s32 owner;
    QueuedAction *new;

    if (playerCommandRead != ((playerCommandWrite + 1) & (WAITING - 1))) {
        new = &playerCommands[playerCommandWrite];
        new->priority = command == 20 ? 5 : 6;
        new->actor = unit;
        new->command = command;
        new->argument = param;
        new->targets = targets;
        switch (command) {
        case 4:
        case 8:
        case 23:
            ReserveBattleItem(unit, param);
        }
        owner = GetControllingMember(unit);
        RemoveReadyActor(owner);
        battleWork.openMenus &= ~(1 << unit);
        battleWork.busyActors |= 1 << unit;
        playerCommandWrite = (playerCommandWrite + 1) & (WAITING - 1);
    }
}

/*
 * @routine battle 800A4480 CopyHpMpToDisplay
 * WHAT IT DOES: Brings the HP and MP the menu shows up to date.
 * HOW: Copies them for all ten units.
 * Entry: nothing. Exit: nothing.
 */
void CopyHpMpToDisplay(void)
{
    s32 i;

    for (i = 0; i < UNITS; i++) {
        battleWork.actorTimers[i].shownHp = battleScriptVars.battleActors[i].hp;
        battleWork.actorTimers[i].shownMp = battleScriptVars.battleActors[i].mp;
    }
}

/*
 * @routine battle 800A44D8 GetControllingMember
 * WHAT IT DOES: Finds the party member behind an enemy that is under control.
 * HOW: Looks for the member that controls it. All other units stand for themselves.
 * Entry: the unit. Exit: the party member, or the unit given.
 */
s32 GetControllingMember(s32 unit)
{
    s32 i;

    if (unit >= FIRST_ENEMY && battleWork.controlledActors & 1 << unit) {
        for (i = 0; i < PARTY; i++) {
            if (battleWork.partyActors[i].manipulatedEnemy == unit) {
                unit = i;
                break;
            }
        }
    }
    return unit;
}

/*
 * @routine battle 800A4540 UpdateTargetMasks
 * WHAT IT DOES: Works out who is there, who can act, who is down and which enemies hide behind others.
 * HOW: Four masks come from the flags and the status of the ten units. An enemy is covered while another
 *      in a nearer row shares a bit of its cover mask. The nearest row that is left counts as the front;
 *      enemies behind it get a mark. In the kind of battle that comes in waves the number of the wave is
 *      looked up.
 * Entry: nothing. Exit: nothing; sets the masks of battleSetup.
 */
void UpdateTargetMasks(void)
{
    s32 unit_flags;
    s32 status;
    s32 front;
    u16 row;
    u16 covers;
    u16 bit;
    u16 here;
    u16 covered;
    u16 automatic;
    u16 petrified;
    u16 down;
    s32 i;
    s32 j;
    s32 able;
    s32 others;
    s32 left;

    here = 0;
    covered = 0;
    automatic = 0;
    petrified = 0;
    down = 0;
    for (i = 0; i < UNITS; i++) {
        bit = 1 << i;
        unit_flags = battleScriptVars.battleActors[i].flags;
        status = battleScriptVars.battleActors[i].statuses;
        if (unit_flags & 8) {
            here |= bit;
        }
        if (unit_flags & 0x10) {
            automatic |= bit;
        }
        if (status & 0x4000) {
            petrified |= bit;
        }
        if (status & 1) {
            down |= bit;
        }
        if (status & 0x80000000) {
            switch (battleWork.specialStatusMode) {
            case 0:
            case 3:
                down |= bit;
            }
        }
    }
    battleWork.petrifiedActors = petrified;
    battleSetup.targetableActors = here;
    battleSetup.selfActingActors = automatic;
    battleSetup.deadActors = down;
    front = 0xFFFF;
    for (i = 0; i < ENEMIES; i++) {
        bit = 1 << (i + FIRST_ENEMY);
        if (here & bit) {
            covers = 0;
            row = battleScriptVars.battleActors[i + FIRST_ENEMY].row;
            battleScriptVars.battleActors[i + FIRST_ENEMY].flags &= ~0x840;
            for (j = 0; j < ENEMIES; j++) {
                if (here & 1 << (j + FIRST_ENEMY) && battleScriptVars.battleActors[j + FIRST_ENEMY].row < row) {
                    covers |= battleSetup.formationEnemies[j].cover;
                }
            }
            if (covers & battleSetup.formationEnemies[i].cover) {
                covered |= bit;
                battleScriptVars.battleActors[i + FIRST_ENEMY].flags |= 0x800;
            }
            if (front > row) {
                front = row;
            }
        }
    }
    for (i = 0; i < ENEMIES; i++) {
        if (here & 1 << (i + FIRST_ENEMY) && battleScriptVars.battleActors[i + FIRST_ENEMY].row != front) {
            battleScriptVars.battleActors[i + FIRST_ENEMY].flags |= 0x40;
        }
    }
    battleSetup.uncoveredTargets = here ^ covered;
    battleSetup.livingEnemies = here;
    able = ~down & 0xF;
    others = (automatic | here) & 0x3F0;
    battleSetup.activeActors = battleScriptVars.presentActors & (able | others);
    if (battleWork.battleAttackType == 4) {
        left = battleSetup.activeActors & 0x3F0;
        for (i = 0; i < 2; i++) {
            if (!(left & battleSetup.targetGroups[i * 2])) {
                break;
            }
        }
        battleSetup.targetGroup = i;
    }
}

/*
 * @routine battle 800A4A80 IsBattlePictureBusy
 * WHAT IT DOES: Says whether the drawing part holds the battle's time.
 * HOW: It does not in two states of the picture, when no text and no effect is running.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsBattlePictureBusy(void)
{
    s32 held;

    held = 1;
    if ((battleShowState == 4 || battleShowState == 5) && !(battleMessageFlags & 1) && !cinematicEffectActive) {
        held = 0;
    }
    return held;
}

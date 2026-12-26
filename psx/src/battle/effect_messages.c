/* What an effect tells the battle while it runs: that a target is hit, that a flash or a sound is due. */
#include "battle_pictures.h"

#define SHOWN_TARGETS 78
#define TARGET_FALLS 4

/* What an effect hands over. */
typedef struct {
    s16 unit;                           /* 0x00 */
    u8 unk02[2];                        /* 0x02 */
    s16 x, y, z;                        /* 0x04 */
    u8 unk0A[2];                        /* 0x0A */
    s32 loadAddress;                          /* 0x0C  where a file goes */
    s16 number;                         /* 0x10  the target's place in the list, the size of a mark, or a file */
} EffectMessage;

/* The numbers that wait to be shown over a target. */
typedef struct {
    s16 amount;                         /* 0x0 */
    s16 flags;                          /* 0x2 */
    s16 hpLeft;                         /* 0x4 */
    s16 mpLeft;                         /* 0x6 */
    s16 sound;                          /* 0x8 */
    s16 eventNumber;                    /* 0xA */
} PendingHit;

typedef struct {
    s32 sector;                         /* 0x0 */
    s32 size;                           /* 0x4 */
} DiscFile;

extern u8 effectCreatureState;
extern u8 oneHitOfSeveral;
extern u8 hitTaskSilent;
extern u8 hitsShown;
extern s16 creatureFacing;
extern SVECTOR creaturePlaceX;
extern PendingHit pendingHits[];
extern DiscFile effect_files[];

extern void DiscReadPacked(s32 sector, s32 size, s32 dest, void (*done)(void));
extern void RunEffectCreatureTask(void);
extern void ShowHitTask(void);
extern s32 ReadEffectMessage(EffectMessage **message);
extern void StartBarrierEffect(s32 unit);

/*
 * @routine battle 800B888C FindActionTarget
 * WHAT IT DOES: Finds a unit among the targets of the action that is shown.
 * HOW: Walks the list of 78. The original gives no result when the unit is not in it.
 * Entry: the unit. Exit: its place in the list.
 */
s16 FindActionTarget(s32 unit)
{
    s32 i;

    for (i = 0; i < SHOWN_TARGETS; i++) {
        if (unit == effectTargetList[i]) {
            return i;
        }
    }
}

/*
 * @routine battle 800B88CC ShowActorHit
 * WHAT IT DOES: Starts the task that shows how a unit is hit.
 * HOW: The numbers come from the unit's first place in the list of targets.
 * Entry: the unit. Exit: nothing.
 */
void ShowActorHit(s32 unit)
{
    s32 slot;

    slot = StartEffectTask(ShowHitTask);
    effect_tasks[slot].x = 0;
    effect_tasks[slot].z = unit;
    FillHitTask(FindActionTarget(unit), slot);
}

/*
 * @routine battle 800B8944 ShowActorHitOfSeveral
 * WHAT IT DOES: Starts the task that shows one hit of several on a unit.
 * HOW: The place in the list of targets is given. The unit is marked when it falls with this hit.
 * Entry: the unit, the place. Exit: nothing.
 */
void ShowActorHitOfSeveral(s32 unit, s32 place)
{
    s32 slot;

    slot = StartEffectTask(ShowHitTask);
    effect_tasks[slot].x = 0;
    effect_tasks[slot].z = unit;
    FillHitTask(place, slot);
    if (targetLooks[place].flags & TARGET_FALLS) {
        actorLooks[unit].flags |= LOOK_LAST_HIT;
    } else {
        actorLooks[unit].flags &= ~LOOK_LAST_HIT;
    }
}

/*
 * @routine battle 800B8A34 FillHitTask
 * WHAT IT DOES: Gives a hit's task the numbers it shows.
 * HOW: Copies the waiting record and adds the unit that acts and whether the hit is silent.
 * Entry: the place in the list of targets, the task. Exit: nothing.
 */
void FillHitTask(s32 place, s32 slot)
{
    effect_tasks[slot].valueA = pendingHits[place].amount;
    effect_tasks[slot].stepY = pendingHits[place].flags;
    effect_tasks[slot].stepX = actingActor;
    effect_tasks[slot].stepZ = pendingHits[place].hpLeft;
    effect_tasks[slot].valueC = pendingHits[place].mpLeft;
    effect_tasks[slot].y = pendingHits[place].sound;
    effect_tasks[slot].valueD = hitTaskSilent;
    effect_tasks[slot].eventNumber = pendingHits[place].eventNumber;
}

/*
 * @routine battle 800B8B48 HandleEffectMessages
 * WHAT IT DOES: Does what the effects asked for since the last picture.
 * HOW: Takes one message after the other. 1 and 2 begin and end a mark at a point, 4 and 5 show a hit with the new
 *      statuses, 6 is a barrier, 7 reads a file, 9 is a hit alone, 10 is one hit of several.
 * Entry: nothing. Exit: nothing.
 */
void HandleEffectMessages(void)
{
    EffectMessage *message;
    s32 kind;
    s32 unit;

    while ((kind = ReadEffectMessage(&message)) != 0) {
        switch (kind) {
        case 4:
        case 5:
            oneHitOfSeveral = 0;
            unit = message->unit;
            ShowActorHit(unit);
            battleModels[unit].requestFlags |= ASK_STATUSES;
            actorLooks[unit].statuses = targetLooks[FindActionTarget(unit)].statuses;
            break;
        case 9:
            oneHitOfSeveral = 0;
            ShowActorHit(message->unit);
            break;
        case 10:
            oneHitOfSeveral = 1;
            unit = message->unit;
            ShowActorHitOfSeveral(unit, message->number);
            battleModels[unit].requestFlags |= ASK_STATUSES;
            actorLooks[unit].statuses = targetLooks[FindActionTarget(unit)].statuses;
            hitsShown++;
            break;
        case 1:
            creaturePlaceX.vx = message->x;
            creaturePlaceX.vy = message->y;
            creaturePlaceX.vz = message->z;
            creatureFacing = message->number;
            StartEffectTask(RunEffectCreatureTask);
            effectCreatureState = 0;
            break;
        case 2:
            effectCreatureState = 255;
            break;
        case 6:
            unit = message->unit;
            StartBarrierEffect(unit);
            battleModels[unit].scriptIdle = 1;
            break;
        case 7:
            DiscReadPacked(effect_files[message->number].sector, effect_files[message->number].size, message->loadAddress, NULL);
            CheckEffectThread();
            break;
        }
    }
}

/*
 * @routine battle 800B8E48 EndActorSpecialLook
 * WHAT IT DOES: Ends the special look a unit had during an effect.
 * HOW: Its script counts as over; the 0x80 of its display flags and its own scale go.
 * Entry: the unit. Exit: nothing.
 */
void EndActorSpecialLook(u8 unit)
{
    battleModels[unit].scriptIdle = 1;
    battleModels[unit].displayFlags &= ~SHOW_IN_USE;
    actorLooks[unit].flags &= ~LOOK_OWN_SCALE;
}

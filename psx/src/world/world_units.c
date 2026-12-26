/* The models on the world map: the lists they stand in, the current one, the player's one, and their places. */
#include "world_models.h"

/* A loaded model's data. Only what is used here. */
typedef struct {
    u8 unk00;
    s8 state;
} Model;

typedef struct {
    s32 unk00, unk04, unk08, unk0C;
    s16 x, z;
} Block;

extern u8 unit_shapes[][8];

void ReportWorldError(s32);
void SetPlayerEntityTilt(s16, s16, s16);
Model *GetWorldModel(s32);
void RestoreWorldModel(Model *);
s32 IsHighwindUpgraded(void);
void SetWorldModelColour(s32, s16);
void GroundPictureMakeShadow(POLY_FT4 *, RECT *);
void RestoreWorldEntityPlace(Unit *);
void WrapWorldPosition(VECTOR *);
s32 GetWorldMapKind(void);
void GetWorldMeshPlace(VECTOR *, SVECTOR *, s16 *, s16 *);
void FindWorldGround(Block *, SVECTOR *, Ground *, s16 *, s32, s16 *, u8);
void PlaceMidgarZolom(Block *);
void ExtendChocoboPath(Block *);

void ClearWorldEntity(Unit *);
void DetachWorldEntity(Unit *);

/*
 * @routine world 800A891C ResetWorldEntities
 * WHAT IT DOES: Sets the models of the world map up.
 * HOW: Chains the sixteen records to the list of free ones, clears the two fixed records (the map's own, for
 *      scripts without a model, and the one of kind 9 that kind 3 carries), and forgets the current models.
 * Entry: the table of kept places in the save data. Exit: the lists are ready.
 */
void ResetWorldEntities(s32 *places)
{
    extern s32 *kept_places;
    s32 i;

    for (i = 0; i < 15; i++) {
        map_unit_records[i].next = &map_unit_records[i + 1];
    }
    map_unit_records[i].next = NULL;
    free_units = &map_unit_records[0];
    active_units = current_unit = player_unit = NULL;
    ClearWorldEntity(&map_script_unit);
    ClearWorldEntity(&unit9_record);
    unit9_record.kind = 9;
    map_script_unit.next = NULL;
    unit9_record.next = NULL;
    SetPlayerEntityTilt(0, 0, 0);
    kept_places = places;
    unit6_tilt_x = unit6_tilt_z = 0;
    player_height_step = player_soft_steps = unit19_sunk = 0;
}

/*
 * @routine world 800A8A1C AddWorldEntity
 * WHAT IT DOES: Puts a new model on the map and makes it the current one.
 * HOW: Takes a free record, error 50 when there is none, puts it first in the list and clears it.
 * Entry: nothing. Exit: the record.
 */
Unit *AddWorldEntity(void)
{
    Unit *unit;

    unit = free_units;
    if (!unit) {
        ReportWorldError(50);
    }
    free_units = unit->next;
    unit->next = active_units;
    active_units = current_unit = unit;
    ClearWorldEntity(unit);
    return unit;
}

/*
 * @routine world 800A8A88 ClearWorldEntityDrawKinds
 * WHAT IT DOES: Sets a mark in every model of the map.
 * HOW: Writes -1 to unk5E of each record in the list.
 * Entry: nothing. Exit: nothing.
 */
void ClearWorldEntityDrawKinds(void)
{
    Unit *unit;

    for (unit = active_units; unit; unit = unit->next) {
        unit->drawKind = -1;
    }
}

/*
 * @routine world 800A8ABC ClearWorldEntity
 * WHAT IT DOES: Clears the record of a model.
 * HOW: Sets every word but the link to 0. The mark of -1 it sets first is cleared with the rest.
 * Entry: the record. Exit: nothing.
 */
void ClearWorldEntity(Unit *unit)
{
    s32 *word;
    s32 *end;

    unit->drawKind = -1;
    word = (s32 *)&unit->touched;
    end = (s32 *)(unit + 1);
    while (word < end) {
        *word++ = 0;
    }
}

/*
 * @routine world 800A8AF4 RemoveWorldEntity
 * WHAT IT DOES: Removes a model from the map for good.
 * HOW: Takes it out of the list and gives its record back to the free ones.
 * Entry: the record. Exit: nothing.
 */
void RemoveWorldEntity(Unit *unit)
{
    DetachWorldEntity(unit);
    unit->next = free_units;
    free_units = unit;
}

/*
 * @routine world 800A8B30 DetachWorldEntity
 * WHAT IT DOES: Takes a model out of the list of those on the map. The record stays as it is.
 * HOW: It is no longer the current model, nor the player's, nor touched or carried by another. When its
 *      model's data is in state 12, it is given up too.
 * Entry: the record. Exit: nothing.
 */
void DetachWorldEntity(Unit *unit)
{
    Model *model;
    Unit *last;
    Unit *other;

    if (unit == current_unit) {
        current_unit = NULL;
    }
    if (unit == player_unit) {
        player_unit = NULL;
    }
    for (other = active_units; other; other = other->next) {
        if (other->touched == unit) {
            other->touched = NULL;
        }
        if (other->carried == unit) {
            other->carried = NULL;
        }
    }
    last = NULL;
    for (other = active_units; other && other != unit; other = other->next) {
        last = other;
    }
    if (other) {
        if (last) {
            last->next = other->next;
        } else {
            active_units = other->next;
        }
    }
    if (other) {
        other->next = NULL;
    }
    model = GetWorldModel(unit->kind);
    if (model && model->state == 12) {
        RestoreWorldModel(model);
        unit->drawKind = -1;
    }
}

/*
 * @routine world 800A8C70 AttachWorldEntity
 * WHAT IT DOES: Puts a model that is out of the list back on the map.
 * HOW: Only when its link is empty; it becomes the first of the list.
 * Entry: the record. Exit: nothing.
 */
void AttachWorldEntity(Unit *unit)
{
    if (unit && !unit->next) {
        unit->next = active_units;
        active_units = unit;
    }
}

/*
 * @routine world 800A8CA4 HasExtraModelEntity
 * WHAT IT DOES: Says whether a model of kind 32 or above is on the map.
 * HOW: Goes through the list up to the first one.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 HasExtraModelEntity(void)
{
    Unit *unit;

    for (unit = active_units; unit && unit->kind < 32; unit = unit->next) {
    }
    return unit != NULL;
}

/*
 * @routine world 800A8CE4 PutPlayerIntoActiveEntity
 * WHAT IT DOES: Puts the player's model into the current one, which the player then moves.
 * HOW: Only when the current one is empty. The old one leaves the map's list and hangs on the new one.
 * Entry: nothing. Exit: the current model is the player's.
 */
void PutPlayerIntoActiveEntity(void)
{
    Unit *rider;

    if (player_unit && current_unit && !current_unit->carried) {
        rider = player_unit;
        DetachWorldEntity(rider);
        current_unit->carried = rider;
        player_unit = current_unit;
    }
}

/*
 * @routine world 800A8D58 ReleasePlayerRider
 * WHAT IT DOES: Lets out the model the player's one carries, and gives it to the player.
 * HOW: Puts it on the map at the same place, looking the same way, and has it drawn.
 * Entry: nothing. Exit: the model let out is the player's.
 */
void ReleasePlayerRider(void)
{
    Unit *rider;

    if (player_unit && player_unit->carried) {
        rider = player_unit->carried;
        AttachWorldEntity(rider);
        rider->touched = player_unit;
        rider->pos = player_unit->pos;
        rider->before = player_unit->before;
        rider->aim = player_unit->aim;
        rider->course = player_unit->course;
        rider->facing = player_unit->facing;
        rider->lean = player_unit->lean;
        rider->flags |= SHOWN;
        player_unit->carried = NULL;
        player_unit = rider;
    }
}

/*
 * @routine world 800A8E50 ReleaseActiveEntityRider
 * WHAT IT DOES: Lets out the model the current one carries, and makes it the current one.
 * HOW: The same as ReleasePlayerRider for the current model.
 * Entry: nothing. Exit: the model let out is the current one.
 */
void ReleaseActiveEntityRider(void)
{
    Unit *rider;

    if (current_unit && current_unit->carried) {
        rider = current_unit->carried;
        AttachWorldEntity(rider);
        rider->touched = current_unit;
        rider->pos = current_unit->pos;
        rider->before = current_unit->before;
        rider->aim = current_unit->aim;
        rider->course = current_unit->course;
        rider->facing = current_unit->facing;
        rider->lean = current_unit->lean;
        rider->flags |= SHOWN;
        current_unit->carried = NULL;
        current_unit = rider;
    }
}

/*
 * @routine world 800A8F48 HasActiveEntityRider
 * WHAT IT DOES: Says whether the current model carries another.
 * HOW: Tests its field carried.
 * Entry: nothing. Exit: 1 or 0; 0 without a current model.
 */
s32 HasActiveEntityRider(void)
{
    return current_unit ? current_unit->carried != NULL : 0;
}

/*
 * @routine world 800A8F74 RemovePlayerEntity
 * WHAT IT DOES: Removes the player's model from the map.
 * HOW: Calls RemoveWorldEntity when there is one.
 * Entry: nothing. Exit: nothing.
 */
void RemovePlayerEntity(void)
{
    if (player_unit) {
        RemoveWorldEntity(player_unit);
    }
}

/*
 * @routine world 800A8FA0 RemoveActiveWorldEntity
 * WHAT IT DOES: Removes the current model from the map.
 * HOW: Calls RemoveWorldEntity when there is one.
 * Entry: nothing. Exit: nothing.
 */
void RemoveActiveWorldEntity(void)
{
    if (current_unit) {
        RemoveWorldEntity(current_unit);
    }
}

/*
 * @routine world 800A8FCC RemovePlayerEntityRider
 * WHAT IT DOES: Removes the model the player's one carries.
 * HOW: Frees its record and clears the link to it.
 * Entry: nothing. Exit: nothing.
 */
void RemovePlayerEntityRider(void)
{
    if (player_unit && player_unit->carried) {
        RemoveWorldEntity(player_unit->carried);
        player_unit->carried = NULL;
    }
}

/*
 * @routine world 800A9018 RemoveActiveEntityRider
 * WHAT IT DOES: Removes the model the current one carries. Nothing is known to call it.
 * HOW: Frees its record and clears the link to it.
 * Entry: nothing. Exit: nothing.
 */
void RemoveActiveEntityRider(void)
{
    if (current_unit && current_unit->carried) {
        RemoveWorldEntity(current_unit->carried);
        current_unit->carried = NULL;
    }
}

/*
 * @routine world 800A9064 ForgetWorldMeshGround
 * WHAT IT DOES: Makes the models forget the ground of a block that leaves the memory.
 * HOW: Clears the triangle in each of the six places a model keeps, where the block is that one.
 * Entry: the block's column and row. Exit: nothing.
 */
void ForgetWorldMeshGround(s16 x, s16 z)
{
    Unit *unit;
    Ground *ground;

    for (unit = active_units; unit; unit = unit->next) {
        for (ground = unit->ground; ground < unit->ground + 6; ground++) {
            if (ground->block_x == x && ground->block_z == z) {
                ground->triangle = NULL;
            }
        }
    }
}

/*
 * @routine world 800A90EC SelectPlayerEntity
 * WHAT IT DOES: Makes the player's model the current one.
 * HOW: Only when there is one.
 * Entry: nothing. Exit: nothing.
 */
void SelectPlayerEntity(void)
{
    if (player_unit) {
        current_unit = player_unit;
    }
}

/*
 * @routine world 800A9110 MakeActiveEntityPlayer
 * WHAT IT DOES: Gives the current model to the player.
 * HOW: Only when there is one.
 * Entry: nothing. Exit: nothing.
 */
void MakeActiveEntityPlayer(void)
{
    if (current_unit) {
        player_unit = current_unit;
    }
}

/*
 * @routine world 800A9134 GetPlayerGroundCache
 * WHAT IT DOES: Gives the places on the ground the player's model keeps.
 * HOW: The address of its field ground.
 * Entry: nothing. Exit: the six places, NULL without a model.
 */
Ground *GetPlayerGroundCache(void)
{
    return player_unit ? player_unit->ground : NULL;
}

/*
 * @routine world 800A9154 GetActiveEntityModel
 * WHAT IT DOES: Gives the kind of the current model.
 * HOW: Reads its field kind.
 * Entry: nothing. Exit: the kind, 0 without a model.
 */
s32 GetActiveEntityModel(void)
{
    return current_unit ? current_unit->kind : 0;
}

/*
 * @routine world 800A9174 GetPlayerEntityModel
 * WHAT IT DOES: Gives the kind of the player's model.
 * HOW: Reads its field kind.
 * Entry: nothing. Exit: the kind, 0 without a model.
 */
s32 GetPlayerEntityModel(void)
{
    return player_unit ? player_unit->kind : 0;
}

/*
 * @routine world 800A9194 GetActiveWorldEntity
 * WHAT IT DOES: Gives the current model.
 * HOW: Reads current_unit.
 * Entry: nothing. Exit: the record or NULL.
 */
Unit *GetActiveWorldEntity(void)
{
    return current_unit;
}

/*
 * @routine world 800A91A4 IsPlayerModelInMask
 * WHAT IT DOES: Says whether the player's model is of one of some kinds.
 * HOW: The kind is the number of a bit; kinds from 32 on never are.
 * Entry: a bit for each kind. Exit: 1 or 0.
 */
s32 IsPlayerModelInMask(s32 kinds)
{
    return player_unit && player_unit->kind < 32 ? (kinds >> player_unit->kind) & 1 : 0;
}

/*
 * @routine world 800A91E0 IsActiveModelInMask
 * WHAT IT DOES: Says whether the current model is of one of some kinds.
 * HOW: The kind is the number of a bit; kinds from 32 on never are.
 * Entry: a bit for each kind. Exit: 1 or 0.
 */
s32 IsActiveModelInMask(s32 kinds)
{
    return current_unit && current_unit->kind < 32 ? (kinds >> current_unit->kind) & 1 : 0;
}

/*
 * @routine world 800A921C IsWorldModelInMask
 * WHAT IT DOES: Says whether a kind of model is one of some kinds.
 * HOW: The kind is the number of a bit; kinds from 32 on never are.
 * Entry: a bit for each kind, and the kind. Exit: 1 or 0.
 */
s32 IsWorldModelInMask(s32 kinds, u8 kind)
{
    return kind < 32 ? (kinds >> kind) & 1 : 0;
}

/*
 * @routine world 800A9240 IsPlayerOnChocobo
 * WHAT IT DOES: Says whether the player's model is of kind 4, 19, 41 or 42.
 * HOW: Compares.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsPlayerOnChocobo(void)
{
    return player_unit ? player_unit->kind == 4 || player_unit->kind == 19 || player_unit->kind == 41 || player_unit->kind == 42 : 0;
}

/*
 * @routine world 800A929C IsActiveEntityChocobo
 * WHAT IT DOES: Says whether the current model is of kind 4, 19, 41 or 42.
 * HOW: Compares.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsActiveEntityChocobo(void)
{
    return current_unit ? current_unit->kind == 4 || current_unit->kind == 19 || current_unit->kind == 41 || current_unit->kind == 42 : 0;
}

/*
 * @routine world 800A92F8 IsChocoboModel
 * WHAT IT DOES: Says whether a kind of model is 4, 19, 41 or 42.
 * HOW: Compares.
 * Entry: the kind. Exit: 1 or 0.
 */
s32 IsChocoboModel(u8 kind)
{
    return kind == 4 || kind == 19 || kind == 41 || kind == 42;
}

/*
 * @routine world 800A9334 SetActiveEntityModel
 * WHAT IT DOES: Makes the current model one of a given kind.
 * HOW: Chooses the piece of the texture its shadow shows and its rate, both by the kind. Kind 3 also carries
 *      the fixed model of kind 9, unless IsHighwindUpgraded says otherwise. Then fetches the place that is kept
 *      for the kind in the save data.
 * Entry: the kind. Exit: nothing.
 */
void SetActiveEntityModel(s32 kind)
{
    RECT piece;

    if (current_unit) {
        current_unit->kind = kind;
        switch (kind) {
        case 3:
            if (!IsHighwindUpgraded()) {
                current_unit->carried = &unit9_record;
            }
            piece.x = 24;
            piece.y = 72;
            piece.w = 14;
            piece.h = 31;
            break;
        case 10:
            piece.x = 144;
            piece.y = 0;
            piece.w = 15;
            piece.h = 15;
            current_unit->rate = 128;
            break;
        case 28:
            break;
        case 11:
            piece.x = 0;
            piece.y = 56;
            piece.w = 23;
            piece.h = 47;
            current_unit->rate = 32;
            break;
        case 4:
            SetWorldModelColour(4, 0);
        default:
            piece.x = 24;
            piece.y = 56;
            piece.w = 15;
            piece.h = 15;
            current_unit->rate = 32;
        case 5:
        case 13:
            break;
        }
        GroundPictureMakeShadow(current_unit->shadow, &piece);
        RestoreWorldEntityPlace(current_unit);
    }
}

/*
 * @routine world 800A9480 SetActiveEntityDirection
 * WHAT IT DOES: Sets the way the current model is to look and move, and takes its lean away.
 * HOW: Writes aim, course and lean.
 * Entry: the angle. Exit: nothing.
 */
void SetActiveEntityDirection(s16 angle)
{
    if (current_unit) {
        current_unit->aim = angle;
        current_unit->course = angle;
        current_unit->lean = 0;
    }
}

/*
 * @routine world 800A94A8 SetPlayerEntityDirection
 * WHAT IT DOES: Sets the way the player's model is to look and move, and takes its lean away.
 * HOW: Writes aim, course and lean.
 * Entry: the angle. Exit: nothing.
 */
void SetPlayerEntityDirection(s16 angle)
{
    if (player_unit) {
        player_unit->aim = angle;
        player_unit->course = angle;
        player_unit->lean = 0;
    }
}

/*
 * @routine world 800A94D0 TurnActiveEntity
 * WHAT IT DOES: Sets the way the current model is to look and move.
 * HOW: Writes aim and course.
 * Entry: the angle. Exit: nothing.
 */
void TurnActiveEntity(s16 angle)
{
    if (current_unit) {
        current_unit->aim = angle;
        current_unit->course = angle;
    }
}

/*
 * @routine world 800A94F4 FaceActiveEntity
 * WHAT IT DOES: Turns the current model at once.
 * HOW: Writes facing beside aim and course, and takes the lean away.
 * Entry: the angle. Exit: nothing.
 */
void FaceActiveEntity(s16 angle)
{
    if (current_unit) {
        current_unit->aim = angle;
        current_unit->facing = angle;
        current_unit->course = angle;
        current_unit->lean = 0;
    }
}

/*
 * @routine world 800A9520 EaseWorldEntityTurn
 * WHAT IT DOES: Turns a model some of the way to an angle.
 * HOW: Of the angle and the same one a circle more or less, takes the nearest. Goes a quarter of the way,
 *      or an eighth when a frame lasts one tick. Keeps the result within 0 to 0xFFF.
 * Entry: the model, the angle. Exit: nothing.
 */
void EaseWorldEntityTurn(Unit *unit, s16 angle)
{
    s16 way;
    s16 above;
    s16 below;

    if (unit) {
        if (angle < 0) {
            angle += 0x1000;
        }
        way = ABS(unit->facing - angle);
        above = ABS(unit->facing - angle + 0x1000);
        below = ABS(unit->facing - angle - 0x1000);
        if (way > above) {
            if (above > below) {
                angle += 0x1000;
            } else {
                angle -= 0x1000;
            }
        } else if (way > below) {
            angle += 0x1000;
        }
        unit->facing = worldFrameStep == 1 ? (unit->facing * 7 + angle) >> 3 : (unit->facing * 3 + angle) >> 2;
        if (unit->facing < 0) {
            unit->facing += 0x1000;
        } else if (unit->facing >= 0x1000) {
            unit->facing -= 0x1000;
        }
    }
}

/*
 * @routine world 800A9678 EaseActiveEntityTurn
 * WHAT IT DOES: Turns the current model some of the way to an angle.
 * HOW: Calls EaseWorldEntityTurn.
 * Entry: the angle. Exit: nothing.
 */
void EaseActiveEntityTurn(s16 angle)
{
    EaseWorldEntityTurn(current_unit, angle);
}

/*
 * @routine world 800A96A4 EasePlayerEntityTurn
 * WHAT IT DOES: Turns the player's model some of the way to an angle. Nothing is known to call it.
 * HOW: Calls EaseWorldEntityTurn.
 * Entry: the angle. Exit: nothing.
 */
void EasePlayerEntityTurn(s16 angle)
{
    EaseWorldEntityTurn(player_unit, angle);
}

/*
 * @routine world 800A96D0 EaseActiveTurnOffset
 * WHAT IT DOES: Leans the current model some of the way to an angle.
 * HOW: Mixes the old lean and the new one. The step is smaller while the model moves, and when a frame
 *      lasts one tick.
 * Entry: the angle. Exit: nothing.
 */
void EaseActiveTurnOffset(s16 angle)
{
    if (current_unit) {
        current_unit->lean = worldFrameStep == 1
            ? (current_unit->flags & MOVED ? (current_unit->lean * 15 + angle) >> 4 : (current_unit->lean * 3 + angle) >> 2)
            : (current_unit->flags & MOVED ? (current_unit->lean * 7 + angle) >> 3 : (current_unit->lean + angle) >> 1);
    }
}

/*
 * @routine world 800A97A8 GetActiveEntityFacing
 * WHAT IT DOES: Gives the way the current model looks.
 * HOW: Adds its facing and its lean.
 * Entry: nothing. Exit: the angle, 0 without a model.
 */
s16 GetActiveEntityFacing(void)
{
    return current_unit ? current_unit->facing + current_unit->lean : 0;
}

/*
 * @routine world 800A97E4 GetPlayerEntityFacing
 * WHAT IT DOES: Gives the way the player's model looks.
 * HOW: Adds its facing and its lean.
 * Entry: nothing. Exit: the angle, 0 without a model.
 */
s16 GetPlayerEntityFacing(void)
{
    return player_unit ? player_unit->facing + player_unit->lean : 0;
}

/*
 * @routine world 800A9820 RaiseActiveEntity
 * WHAT IT DOES: Moves the current model up or down.
 * HOW: Adds to its height.
 * Entry: the step. Exit: nothing.
 */
void RaiseActiveEntity(s32 step)
{
    if (current_unit) {
        current_unit->pos.vy += step;
    }
}

/*
 * @routine world 800A984C IsActiveEntityMoving
 * WHAT IT DOES: Says whether the current model has moved.
 * HOW: Tests its flag.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsActiveEntityMoving(void)
{
    return current_unit ? current_unit->flags & MOVED : 0;
}

/*
 * @routine world 800A9878 IsPlayerEntityMoving
 * WHAT IT DOES: Says whether the player's model has moved. Nothing is known to call it.
 * HOW: Tests its flag.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsPlayerEntityMoving(void)
{
    return player_unit ? player_unit->flags & MOVED : 0;
}

/*
 * @routine world 800A98A4 SetPlayerEntityFreeHeight
 * WHAT IT DOES: Takes the player's model off the ground or puts it back.
 * HOW: Sets or clears its flag. In the air its height does not follow the ground.
 * Entry: 1 for the air, 0 for the ground. Exit: nothing.
 */
void SetPlayerEntityFreeHeight(s32 on)
{
    if (player_unit) {
        if (on) {
            player_unit->flags |= IN_AIR;
        } else {
            player_unit->flags &= 0xFF & ~IN_AIR;
        }
    }
}

/*
 * @routine world 800A98E4 HasPlayerEntityFreeHeight
 * WHAT IT DOES: Says whether the player's model is off the ground.
 * HOW: Tests its flag.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 HasPlayerEntityFreeHeight(void)
{
    return player_unit ? player_unit->flags >> 7 : 0;
}

/*
 * @routine world 800A9910 GetPlayerGroundHeight
 * WHAT IT DOES: Gives the height of the ground below the player's model.
 * HOW: Reads its field floor.
 * Entry: nothing. Exit: the height, 0 without a model.
 */
s32 GetPlayerGroundHeight(void)
{
    return player_unit ? player_unit->floor : 0;
}

/*
 * @routine world 800A993C SelectEntityByModel
 * WHAT IT DOES: Makes the model of a given kind the current one.
 * HOW: Takes the first of that kind in the list. The current one stays when there is none.
 * Entry: the kind. Exit: 1 when there is one, 0 when not.
 */
s32 SelectEntityByModel(s32 kind)
{
    Unit *unit;

    for (unit = active_units; unit && unit->kind != kind; unit = unit->next) {
    }
    if (unit) {
        current_unit = unit;
    }
    return unit != NULL;
}

/*
 * @routine world 800A9988 SelectTouchedEntity
 * WHAT IT DOES: Makes the model the player ran into the current one. Nothing is known to call it.
 * HOW: Reads the field touched of the player's model.
 * Entry: nothing. Exit: nothing.
 */
void SelectTouchedEntity(void)
{
    if (player_unit && player_unit->touched) {
        current_unit = player_unit->touched;
    }
}

/*
 * @routine world 800A99BC CanPlayerBoardActiveEntity
 * WHAT IT DOES: Says whether the player may enter the current model.
 * HOW: It must be another than the player's and must not refuse to be touched.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 CanPlayerBoardActiveEntity(void)
{
    return player_unit && current_unit && player_unit != current_unit && !(current_unit->flags & NO_TOUCH);
}

/*
 * @routine world 800A9A04 SetPlayerEntityModel
 * WHAT IT DOES: Changes the kind of the player's model.
 * HOW: Writes its field kind and nothing else.
 * Entry: the kind. Exit: nothing.
 */
void SetPlayerEntityModel(u8 kind)
{
    if (player_unit) {
        player_unit->kind = kind;
    }
}

/*
 * @routine world 800A9A24 SetPlayerGroundInfo
 * WHAT IT DOES: Keeps what the ground below the player's model is.
 * HOW: Writes its field terrain.
 * Entry: the triangle's word. Exit: nothing.
 */
void SetPlayerGroundInfo(s16 terrain)
{
    if (player_unit) {
        player_unit->terrain = terrain;
    }
}

/*
 * @routine world 800A9A44 GetPlayerTerrain
 * WHAT IT DOES: Gives the kind of ground below the player's model.
 * HOW: The low five bits of its field terrain.
 * Entry: nothing. Exit: the kind, 0 without a model.
 */
s32 GetPlayerTerrain(void)
{
    return player_unit ? player_unit->terrain & 0x1F : 0;
}

/*
 * @routine world 800A9A70 GetPlayerRegion
 * WHAT IT DOES: Gives bits 9 to 13 of what the ground below the player's model is.
 * HOW: Shifts its field terrain.
 * Entry: nothing. Exit: the number, 0 without a model.
 */
s32 GetPlayerRegion(void)
{
    return player_unit ? (player_unit->terrain >> 9) & 0x1F : 0;
}

/*
 * @routine world 800A9AA4 IsPlayerOnChocoboTracks
 * WHAT IT DOES: Gives the top bit of what the ground below the player's model is.
 * HOW: Shifts its field terrain.
 * Entry: nothing. Exit: 1 or 0; 0 without a model.
 */
s32 IsPlayerOnChocoboTracks(void)
{
    return player_unit ? (player_unit->terrain >> 15) & 1 : 0;
}

/*
 * @routine world 800A9AD0 GetPlayerGroundTrigger
 * WHAT IT DOES: Gives the number of the script that belongs to the ground below the player's model.
 * HOW: Bits 5 to 7 of its field terrain. From 3 on they name a script.
 * Entry: nothing. Exit: the number, 0 without a model.
 */
s32 GetPlayerGroundTrigger(void)
{
    return player_unit ? (player_unit->terrain >> 5) & 7 : 0;
}

/*
 * @routine world 800A9B04 GetTerrainHeightOffset
 * WHAT IT DOES: Gives what is added to the height of a model for the ground it stands on.
 * HOW: Kinds 8, 13 and 25 have a fixed value. Kind 19 sinks slowly into ground 3 to 6 and 26 while it stands
 *      and comes out while it moves; unit19_sunk holds how deep. All others depend on the ground alone.
 * Entry: the ground, of which five bits count, and the kind of model. Exit: the value, 0 or below.
 */
s32 GetTerrainHeightOffset(s32 ground, u8 kind)
{
    s32 deepest;

    ground &= 0x1F;
    switch (kind) {
    case 8:
        return -15;
    case 13:
        return -240;
    case 25:
        return 0;
    case 19:
        if ((ground >= 3 && ground <= 6) || ground == 26) {
            if (player_unit->flags & MOVED) {
                if (unit19_sunk < 0) {
                    unit19_sunk += 20;
                    if (unit19_sunk > 0) {
                        unit19_sunk = 0;
                    }
                }
            } else {
                deepest = ground == 4 || ground == 6 ? -50 : -250;
                if (unit19_sunk > deepest) {
                    unit19_sunk -= 10;
                } else if (unit19_sunk < deepest - 20) {
                    unit19_sunk = deepest;
                }
            }
            return unit19_sunk;
        }
        unit19_sunk = 0;
    default:
        return ground != 1 && ground != 25 ? (ground != 4 && ground != 7 ? 0 : -64) : -192;
    }
}

/*
 * @routine world 800A9C64 PlaceWorldEntity
 * WHAT IT DOES: Puts a model at a place on the map.
 * HOW: Brings the place into the map's ring. In the air only the two level parts are taken; on the ground the
 *      height is that of the place and what the ground adds. Sets the flag that says it has moved.
 * Entry: the model, the place. Exit: nothing.
 */
void PlaceWorldEntity(Unit *unit, VECTOR *place)
{
    if (place && unit) {
        WrapWorldPosition(place);
        if (unit->flags & IN_AIR) {
            unit->pos.vx = place->vx;
            unit->pos.vz = place->vz;
        } else {
            unit->pos = *place;
            unit->pos.vy += GetTerrainHeightOffset(unit->terrain, unit->kind);
        }
        unit->floor = place->vy;
        if (unit->pos.vx != unit->before.vx || unit->pos.vz != unit->before.vz) {
            unit->flags |= MOVED;
        } else {
            unit->flags &= 0xFF & ~MOVED;
        }
    }
}

/*
 * @routine world 800A9D5C PlaceActiveEntity
 * WHAT IT DOES: Puts the current model at a place on the map.
 * HOW: Calls PlaceWorldEntity.
 * Entry: the place. Exit: nothing.
 */
void PlaceActiveEntity(VECTOR *place)
{
    PlaceWorldEntity(current_unit, place);
}

/*
 * @routine world 800A9D88 PlacePlayerEntity
 * WHAT IT DOES: Puts the player's model at a place on the map. Nothing is known to call it.
 * HOW: Calls PlaceWorldEntity.
 * Entry: the place. Exit: nothing.
 */
void PlacePlayerEntity(VECTOR *place)
{
    PlaceWorldEntity(player_unit, place);
}

/*
 * @routine world 800A9DB4 PlacePlayerEntityAtRest
 * WHAT IT DOES: Puts the player's model at a place as if it had always been there.
 * HOW: Sets the place of the last frame to the same.
 * Entry: the place. Exit: nothing.
 */
void PlacePlayerEntityAtRest(VECTOR *place)
{
    PlaceWorldEntity(player_unit, place);
    if (player_unit) {
        player_unit->before = player_unit->pos;
    }
}

/*
 * @routine world 800A9E14 MovePlayerEntitySmoothly
 * WHAT IT DOES: Moves the player's model and softens its steps in height for a while.
 * HOW: Ground 1 and 25 start the softening for 30 steps, ground 2 and 12 end it. A jump of more than 50 is
 *      then held back, and the height follows by 1, 2, 4 and so on until it is reached or passed.
 * Entry: the new place. Exit: nothing.
 */
void MovePlayerEntitySmoothly(VECTOR *place)
{
    s32 ground;

    ground = GetPlayerTerrain();
    PlaceWorldEntity(player_unit, place);
    if (ground == 1 || ground == 25) {
        player_soft_steps = 30;
    } else if (ground == 2 || ground == 12) {
        player_soft_steps = 0;
    }
    if (!(player_unit->flags & IN_AIR) && player_soft_steps) {
        player_soft_steps -= player_unit->flags & MOVED;
        if (player_height_step) {
            if ((player_unit->pos.vy > player_unit->before.vy) ^ (player_height_step > 0)) {
                player_height_step = 0;
                player_unit->pos.vy = player_unit->before.vy;
            } else if (player_unit->flags & MOVED) {
                if (player_unit->pos.vy > player_unit->before.vy) {
                    if (player_unit->pos.vy - player_unit->before.vy > player_height_step) {
                        player_unit->pos.vy = player_unit->before.vy + player_height_step;
                        player_height_step *= 2;
                    } else {
                        player_height_step = 0;
                    }
                } else if (player_unit->pos.vy - player_unit->before.vy < player_height_step) {
                    player_unit->pos.vy = player_unit->before.vy + player_height_step;
                    player_height_step *= 2;
                } else {
                    player_height_step = 0;
                }
            } else {
                player_unit->pos.vy = player_unit->before.vy;
            }
        } else if (player_unit->pos.vy - player_unit->before.vy < -50) {
            player_unit->pos.vy = player_unit->before.vy;
            player_height_step = -1;
        } else if (player_unit->pos.vy - player_unit->before.vy > 50) {
            player_unit->pos.vy = player_unit->before.vy;
            player_height_step = 1;
        }
    } else {
        player_height_step = 0;
        player_soft_steps = 0;
    }
}

/*
 * @routine world 800AA02C SetPlayerEntityHeight
 * WHAT IT DOES: Sets the height of the player's model.
 * HOW: Writes it to the place.
 * Entry: the height. Exit: nothing.
 */
void SetPlayerEntityHeight(s32 height)
{
    if (player_unit) {
        player_unit->pos.vy = height;
    }
}

/*
 * @routine world 800AA04C HoldPlayerEntityHeight
 * WHAT IT DOES: Sets the height of the player's model and keeps it when the model is put back.
 * HOW: Sets a flag beside the height, which RestoreActiveEntityPosition and RestorePlayerEntityPosition look at.
 * Entry: the height. Exit: nothing.
 */
void HoldPlayerEntityHeight(s32 height)
{
    if (player_unit) {
        player_unit->pos.vy = height;
        player_unit->flags |= KEEPS_HEIGHT;
    }
}

/*
 * @routine world 800AA078 SetPlayerEntityUnreadValue
 * WHAT IT DOES: Writes a field of the player's model that nothing here reads. Nothing is known to call it.
 * HOW: Writes unk4E.
 * Entry: the value. Exit: nothing.
 */
void SetPlayerEntityUnreadValue(s16 value)
{
    if (player_unit) {
        player_unit->unreadValue = value;
    }
}

/*
 * @routine world 800AA098 GetActiveEntityPosition
 * WHAT IT DOES: Gives the place of the current model.
 * HOW: Copies it.
 * Entry: where to put it. Exit: nothing is written without a model.
 */
void GetActiveEntityPosition(VECTOR *place)
{
    if (place && current_unit) {
        *place = current_unit->pos;
    }
}

/*
 * @routine world 800AA0E0 GetPlayerEntityPosition
 * WHAT IT DOES: Gives the place of the player's model.
 * HOW: Copies it.
 * Entry: where to put it. Exit: nothing is written without a model.
 */
void GetPlayerEntityPosition(VECTOR *place)
{
    if (place && player_unit) {
        *place = player_unit->pos;
    }
}

/*
 * @routine world 800AA128 GetActiveEntityLastPosition
 * WHAT IT DOES: Gives the place the current model had in the last frame.
 * HOW: Copies it.
 * Entry: where to put it. Exit: nothing is written without a model.
 */
void GetActiveEntityLastPosition(VECTOR *place)
{
    if (place && current_unit) {
        *place = current_unit->before;
    }
}

/*
 * @routine world 800AA170 GetPlayerEntityLastPosition
 * WHAT IT DOES: Gives the place the player's model had in the last frame.
 * HOW: Copies it.
 * Entry: where to put it. Exit: nothing is written without a model.
 */
void GetPlayerEntityLastPosition(VECTOR *place)
{
    if (place && player_unit) {
        *place = player_unit->before;
    }
}

/*
 * @routine world 800AA1B8 RestoreActiveEntityPosition
 * WHAT IT DOES: Puts the current model back where it was in the last frame.
 * HOW: A flag can keep its height. The model then counts as not moved.
 * Entry: nothing. Exit: nothing.
 */
void RestoreActiveEntityPosition(void)
{
    if (current_unit) {
        if (current_unit->flags & KEEPS_HEIGHT) {
            current_unit->pos.vx = current_unit->before.vx;
            current_unit->pos.vz = current_unit->before.vz;
        } else {
            current_unit->pos = current_unit->before;
        }
        current_unit->flags &= 0xFF & ~MOVED;
    }
}

/*
 * @routine world 800AA238 RestorePlayerEntityPosition
 * WHAT IT DOES: Puts the player's model back where it was in the last frame.
 * HOW: A flag can keep its height. The model then counts as not moved.
 * Entry: nothing. Exit: nothing.
 */
void RestorePlayerEntityPosition(void)
{
    if (player_unit) {
        if (player_unit->flags & KEEPS_HEIGHT) {
            player_unit->pos.vx = player_unit->before.vx;
            player_unit->pos.vz = player_unit->before.vz;
        } else {
            player_unit->pos = player_unit->before;
        }
        player_unit->flags &= 0xFF & ~MOVED;
    }
}

/*
 * @routine world 800AA2B8 HidePlayerEntity
 * WHAT IT DOES: Has the player's model not drawn in this frame.
 * HOW: Clears its flag.
 * Entry: nothing. Exit: nothing.
 */
void HidePlayerEntity(void)
{
    if (player_unit) {
        player_unit->flags &= 0xFF & ~SHOWN;
    }
}

/*
 * @routine world 800AA2E4 SetActiveEntityAnimation
 * WHAT IT DOES: Sets the pose of the current model.
 * HOW: Writes its field pose. 0 lets the model choose by its movement.
 * Entry: the pose. Exit: nothing.
 */
void SetActiveEntityAnimation(u8 pose)
{
    if (current_unit) {
        current_unit->pose = pose;
    }
}

/*
 * @routine world 800AA304 GetWorldEntityContact
 * WHAT IT DOES: Tests whether two models touch.
 * HOW: Both must be on the ground, of a kind below 26, and the second not 21, 22 or 23. When they are nearer
 *      than 0x400 in both directions, looks their distance up in the shape of each kind: eight rows of eight
 *      bits. The second is looked up from the other side. If they touch and the first one's old place was not
 *      nearer to the second, the result is 2.
 * Entry: the model that moves, the other one. Exit: 0 not, 1 they touch, 2 they touch but it moves away.
 */
s32 GetWorldEntityContact(Unit *unit, Unit *other)
{
    s32 result;
    s32 way;
    s32 x, z;

    result = 0;
    if (unit && other && unit != other && !(unit->flags & IN_AIR) && !(other->flags & IN_AIR) && unit->kind < 26 && other->kind < 26
        && other->kind != 21 && other->kind != 22 && other->kind != 23) {
        x = other->pos.vx - unit->pos.vx;
        if (x > 0x24000) {
            x -= MAP_WIDTH;
        } else if (x < -0x24000) {
            x += MAP_WIDTH;
        }
        z = other->pos.vz - unit->pos.vz;
        if (z > 0x1C000) {
            z -= MAP_DEPTH;
        } else if (z < -0x1C000) {
            z += MAP_DEPTH;
        }
        if (ABS(x) < 0x400 && ABS(z) < 0x400) {
            way = ABS(x) + ABS(z);
            x = (x + 0x400) >> 8;
            z = (z + 0x400) >> 8;
            if (x >= 0 && x < 8 && z >= 0 && z < 8) {
                result = (unit_shapes[unit->kind][z] >> x) & 1 || (unit_shapes[other->kind][7 - z] >> (7 - x)) & 1;
                if (result) {
                    x = other->pos.vx - unit->before.vx;
                    if (x > 0x24000) {
                        x -= MAP_WIDTH;
                    } else if (x < -0x24000) {
                        x += MAP_WIDTH;
                    }
                    z = other->pos.vz - unit->before.vz;
                    if (z > 0x1C000) {
                        z -= MAP_DEPTH;
                    } else if (z < -0x1C000) {
                        z += MAP_DEPTH;
                    }
                    if (ABS(x) + ABS(z) <= way) {
                        result = 2;
                    }
                }
            }
        }
    }
    return result;
}

/*
 * @routine world 800AA580 FindTouchedEntity
 * WHAT IT DOES: Finds the model the current one runs into.
 * HOW: Tests it against all in the list and keeps the first that is touched. Kind 13 is left out on map 0.
 *      The parameter is not looked at.
 * Entry: the current model. Exit: the model in the way, NULL for none or when the current one moves away from it.
 */
Unit *FindTouchedEntity(Unit *unit)
{
    s32 result;
    Unit *other;

    result = 0;
    other = NULL;
    if (current_unit && (current_unit->kind != 13 || GetWorldMapKind())) {
        for (other = active_units; other && !(result = GetWorldEntityContact(current_unit, other)); other = other->next) {
        }
        if (other) {
            current_unit->touched = other;
        }
    }
    return result < 2 ? other : NULL;
}

/*
 * @routine world 800AA640 StopActiveEntityAtOthers
 * WHAT IT DOES: Stops the current model when another is in its way.
 * HOW: Looks for one and puts the current model back to its last place.
 * Entry: nothing. Exit: the model in the way or NULL.
 */
Unit *StopActiveEntityAtOthers(void)
{
    Unit *other;

    other = FindTouchedEntity(current_unit);
    if (other) {
        RestoreActiveEntityPosition();
    }
    return other;
}

/*
 * @routine world 800AA684 GetTouchedEntity
 * WHAT IT DOES: Gives the model the current one ran into. Nothing is known to call it.
 * HOW: Reads its field touched.
 * Entry: nothing. Exit: the model or NULL.
 */
Unit *GetTouchedEntity(void)
{
    return current_unit ? current_unit->touched : NULL;
}

/*
 * @routine world 800AA6A4 ShowPlayerEntity
 * WHAT IT DOES: Has the player's model drawn in this frame.
 * HOW: Sets its flag.
 * Entry: nothing. Exit: nothing.
 */
void ShowPlayerEntity(void)
{
    if (player_unit) {
        player_unit->flags |= SHOWN;
    }
}

/*
 * @routine world 800AA6D0 PlaceEntitiesOnMesh
 * WHAT IT DOES: Finds the ground below all models that stand on a block, but the player's.
 * HOW: Has the block's triangles searched, which gives the height and what the ground is. A model that is not in
 *      the air is set on it. All of them are drawn. Then does the same for two other kinds of things.
 * Entry: the block. Exit: nothing.
 */
void PlaceEntitiesOnMesh(Block *block)
{
    Unit *unit;
    SVECTOR spot;
    s16 x, z;

    for (unit = active_units; unit; unit = unit->next) {
        if (unit != player_unit) {
            GetWorldMeshPlace(&unit->pos, &spot, &x, &z);
            if (x == block->x && z == block->z) {
                FindWorldGround(block, &spot, unit->ground, &unit->floor, 0, &unit->terrain, unit->kind);
                if (!(unit->flags & IN_AIR)) {
                    unit->pos.vy = unit->floor + GetTerrainHeightOffset(unit->terrain, unit->kind);
                }
                unit->flags |= SHOWN;
            }
        }
    }
    PlaceMidgarZolom(block);
    ExtendChocoboPath(block);
}

/*
 * @routine world 800AA7DC MoveActiveEntity
 * WHAT IT DOES: Moves the current model by a step.
 * HOW: Adds it, brings the place back into the map's ring and marks the model as moved.
 * Entry: the step in x and z. Exit: nothing.
 */
void MoveActiveEntity(s32 x, s32 z)
{
    if (current_unit && (x || z)) {
        current_unit->pos.vx += x;
        current_unit->pos.vz += z;
        if (current_unit->pos.vx < 0) {
            current_unit->pos.vx += MAP_WIDTH;
        }
        if (current_unit->pos.vx >= MAP_WIDTH) {
            current_unit->pos.vx -= MAP_WIDTH;
        }
        if (current_unit->pos.vz < 0) {
            current_unit->pos.vz += MAP_DEPTH;
        }
        if (current_unit->pos.vz >= MAP_DEPTH) {
            current_unit->pos.vz -= MAP_DEPTH;
        }
        current_unit->flags |= MOVED;
    }
}

/*
 * @routine world 800AA8D8 SetPlayerEntityTilt
 * WHAT IT DOES: Sets how the player's model is turned while it is in the air.
 * HOW: Keeps the three angles for the drawing.
 * Entry: the angles about x, y and z. Exit: nothing.
 */
void SetPlayerEntityTilt(s16 x, s16 y, s16 z)
{
    player_air_angle_x = x;
    player_air_angle_y = y;
    player_air_angle_z = z;
}

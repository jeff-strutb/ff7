#include "game.h"

/* WHAT IT DOES: Clears all entities of the world map before it starts.
 * HOW: Chains the 16 records into the list of free ones and empties the list of those on the
 *      map. Clears the two fixed records: the one that runs the scripts without a model, and
 *      the airship's propellers, which are model 9.
 * Entry: the saved places of the entities, which are kept for later.
 * Exit: no entity is on the map; tilts and height steps are 0. */
/* @implements 0x00757160 ff7 ResetWorldEntities */
void ResetWorldEntities(SavedWorldPlace *savedPlaces)
{
    int i;

    for (i = 0; i < 15; i++) {
        worldEntityRecords[i].next = (i + 1) * 192 + (int)&worldEntityRecords[0].next;
    }
    worldEntityRecords[i].next = 0;
    freeWorldEntities = (WorldEntity *)&worldEntityRecords[0].next;
    playerWorldEntity = 0;
    activeWorldEntity = playerWorldEntity;
    worldEntityList = activeWorldEntity;
    ClearWorldEntity((WorldEntity *)&worldSystemEntity);
    ClearWorldEntity((WorldEntity *)&highwindPropellers);
    highwindPropellerModel = 9;
    worldSystemEntity = 0;
    highwindPropellers = 0;
    SetPlayerEntityTilt(0, 0, 0);
    savedWorldPlaces = savedPlaces;
    buggyRoll = 0;
    buggyPitch = buggyRoll;
    chocoboWaterDepth = 0;
    heightEaseFrames = chocoboWaterDepth;
    heightEaseStep = heightEaseFrames;
}

/* WHAT IT DOES: Takes a free world entity, puts it on the map and makes it the active one.
 * HOW: The new entity becomes the first of the list and is cleared. When none is free error 50
 *      is reported, but the code goes on.
 * Entry: nothing.
 * Exit: the entity. */
/* @implements 0x00757263 ff7 AddWorldEntity */
WorldEntity *AddWorldEntity(void)
{
    WorldEntity *entity;

    entity = freeWorldEntities;
    if (!entity) {
        ReportWorldError(50);
    }
    freeWorldEntities = (WorldEntity *)entity->next;
    entity->next = (int)worldEntityList;
    activeWorldEntity = entity;
    worldEntityList = activeWorldEntity;
    ClearWorldEntity(entity);
    return entity;
}

/* WHAT IT DOES: Clears the draw kind of every world entity.
 * HOW: Walks the list of the entities on the map.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007572BB ff7 ClearWorldEntityDrawKinds */
void ClearWorldEntityDrawKinds(void)
{
    WorldEntity *entity;

    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
        entity->drawKind = 0;
    }
}

/* WHAT IT DOES: Clears the record of a world entity.
 * HOW: Clears all 192 bytes but the first four, which hold the link to the next entity.
 * Entry: the entity.
 * Exit: nothing. */
/* @implements 0x007572E4 ff7 ClearWorldEntity */
void ClearWorldEntity(WorldEntity *entity)
{
    u32 recordEnd;
    int *theCell;

    entity->drawKind = 0;
    recordEnd = (int)entity + 192;
    theCell = (int *)((int)entity + 4);
    while ((int)theCell < recordEnd) {
        *theCell = 0;
        theCell++;
    }
}

/* WHAT IT DOES: Tells whether an entity with one of the extra models, 32 or above, is on the
 *      map.
 * HOW: Walks the list until one is found.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00757326 ff7 HasExtraModelEntity */
int HasExtraModelEntity(void)
{
    WorldEntity *entity;

    for (entity = worldEntityList; entity && entity->modelId < 32; entity = (WorldEntity *)entity->next) {
    }
    return entity != 0;
}

/* WHAT IT DOES: Lets the player get on the active entity, which becomes the one the player
 *      moves.
 * HOW: Does nothing when the active entity carries somebody already. The player's old entity
 *      leaves the list of the map and becomes the rider.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075735E ff7 PutPlayerIntoActiveEntity */
void PutPlayerIntoActiveEntity(void)
{
    WorldEntity *rider;

    if (playerWorldEntity && (activeWorldEntity && !activeWorldEntity->rider)) {
        rider = playerWorldEntity;
        DetachWorldEntity(rider);
        activeWorldEntity->rider = rider;
        playerWorldEntity = activeWorldEntity;
    }
}

/* WHAT IT DOES: Takes an entity out of the list of those on the map without giving its record
 *      back.
 * HOW: Forgets it as active entity, as the player's, as touched one and as rider of any other.
 *      Then closes the gap in the list. A model with draw kind 14 gets its normal way of
 *      drawing back.
 * Entry: the entity.
 * Exit: nothing. */
/* @implements 0x007573AF ff7 DetachWorldEntity */
void DetachWorldEntity(WorldEntity *leaving)
{
    WorldModelSlot *slot;
    WorldEntity *previous;
    WorldEntity *ownEntity;

    if (leaving == activeWorldEntity) {
        activeWorldEntity = 0;
    }
    if (leaving == playerWorldEntity) {
        playerWorldEntity = 0;
    }
    for (ownEntity = worldEntityList; ownEntity; ownEntity = (WorldEntity *)ownEntity->next) {
        if (ownEntity->touched == leaving) {
            ownEntity->touched = 0;
        }
        if (ownEntity->rider == leaving) {
            ownEntity->rider = 0;
        }
    }
    previous = 0;
    for (ownEntity = worldEntityList; ownEntity && ownEntity != leaving; previous = ownEntity, ownEntity = (WorldEntity *)ownEntity->next) {
    }
    if (ownEntity) {
        if (previous) {
            previous->next = ownEntity->next;
        } else {
            worldEntityList = (WorldEntity *)ownEntity->next;
        }
    }
    if (ownEntity) {
        ownEntity->next = 0;
    }
    slot = GetWorldModel(leaving->modelId);
    if (slot && slot->drawKind == 14) {
        RestoreWorldModel((int)slot);
        leaving->drawKind = 0;
    }
}

/* WHAT IT DOES: Lets the rider of the player's entity get off and gives the player's control to
 *      him.
 * HOW: The rider goes back on the map at the place, the last place and with the angles of what
 *      he rode, and what he rode is noted as touched.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007574C3 ff7 ReleasePlayerRider */
void ReleasePlayerRider(void)
{
    WorldEntity *rider;

    if (playerWorldEntity && playerWorldEntity->rider) {
        rider = playerWorldEntity->rider;
        AttachWorldEntity(rider);
        rider->touched = playerWorldEntity;
        *(Block16 *)((char *)rider + 12) = *(Block16 *)((char *)playerWorldEntity + 12);
        *(Block16 *)((char *)rider + 28) = *(Block16 *)((char *)playerWorldEntity + 28);
        rider->heading = playerWorldEntity->heading;
        rider->walkDirection = playerWorldEntity->walkDirection;
        rider->facing = playerWorldEntity->facing;
        rider->turnOffset = playerWorldEntity->turnOffset;
        rider->flags |= 2;
        playerWorldEntity->rider = 0;
        playerWorldEntity = rider;
    }
}

/* WHAT IT DOES: Puts an entity back into the list of those on the map.
 * HOW: Does nothing when the entity still has a next one, as then it is in the list.
 * Entry: the entity, or 0.
 * Exit: nothing. */
/* @implements 0x007575B7 ff7 AttachWorldEntity */
void AttachWorldEntity(WorldEntity *entity)
{
    if (entity && !entity->next) {
        entity->next = (int)worldEntityList;
        worldEntityList = entity;
    }
}

/* WHAT IT DOES: Lets the rider of the active entity get off; he becomes the active entity.
 * HOW: The rider goes back on the map at the place, the last place and with the angles of what
 *      he rode, and what he rode is noted as touched.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007575DD ff7 ReleaseActiveEntityRider */
void ReleaseActiveEntityRider(void)
{
    WorldEntity *rider;

    if (activeWorldEntity && activeWorldEntity->rider) {
        rider = activeWorldEntity->rider;
        AttachWorldEntity(rider);
        rider->touched = activeWorldEntity;
        *(Block16 *)((char *)rider + 12) = *(Block16 *)((char *)activeWorldEntity + 12);
        *(Block16 *)((char *)rider + 28) = *(Block16 *)((char *)activeWorldEntity + 28);
        rider->heading = activeWorldEntity->heading;
        rider->walkDirection = activeWorldEntity->walkDirection;
        rider->facing = activeWorldEntity->facing;
        rider->turnOffset = activeWorldEntity->turnOffset;
        rider->flags |= 2;
        activeWorldEntity->rider = 0;
        activeWorldEntity = rider;
    }
}

/* WHAT IT DOES: Tells whether the active entity carries another one.
 * HOW: Without an active entity the answer is 0.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x007576D1 ff7 HasActiveEntityRider */
int HasActiveEntityRider(void)
{
    return activeWorldEntity ? activeWorldEntity->rider != 0 : 0;
}

/* WHAT IT DOES: Takes the player's entity off the map.
 * HOW: Its record goes back to the free ones.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007576FF ff7 RemovePlayerEntity */
void RemovePlayerEntity(void)
{
    if (playerWorldEntity) {
        RemoveWorldEntity(playerWorldEntity);
    }
}

/* WHAT IT DOES: Takes an entity off the map and gives its record back.
 * HOW: Detaches it, puts it first in the list of free ones and hides its model.
 * Entry: the entity.
 * Exit: nothing. */
/* @implements 0x0075771B ff7 RemoveWorldEntity */
void RemoveWorldEntity(WorldEntity *entity)
{
    DetachWorldEntity(entity);
    entity->next = (int)freeWorldEntities;
    freeWorldEntities = entity;
    clearedWorldModel = GetWorldModel(entity->modelId);
    if (clearedWorldModel) {
        clearedWorldModel->isDrawn = 0;
    }
}

/* WHAT IT DOES: Takes the active entity off the map.
 * HOW: Does nothing when there is none.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075776A ff7 RemoveActiveWorldEntity */
void RemoveActiveWorldEntity(void)
{
    if (activeWorldEntity) {
        RemoveWorldEntity(activeWorldEntity);
    }
}

/* WHAT IT DOES: Takes the rider of the player's entity off the map.
 * HOW: Its record goes back to the free ones and the player's entity carries nobody any more.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00757786 ff7 RemovePlayerEntityRider */
void RemovePlayerEntityRider(void)
{
    if (playerWorldEntity && playerWorldEntity->rider) {
        RemoveWorldEntity(playerWorldEntity->rider);
        playerWorldEntity->rider = 0;
    }
}

/* WHAT IT DOES: Takes the rider of the active entity off the map.
 * HOW: Its record goes back to the free ones and the active entity carries nobody any more.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007577BD ff7 RemoveActiveEntityRider */
void RemoveActiveEntityRider(void)
{
    if (activeWorldEntity && activeWorldEntity->rider) {
        RemoveWorldEntity(activeWorldEntity->rider);
        activeWorldEntity->rider = 0;
    }
}

/* WHAT IT DOES: Lets all entities forget the ground they found in a mesh, because the mesh is
 *      about to be overwritten.
 * HOW: Clears the triangle in each of the six kept places of an entity that belong to the mesh.
 * Entry: column and row of the mesh.
 * Exit: nothing. */
/* @implements 0x007577F4 ff7 ForgetWorldMeshGround */
void ForgetWorldMeshGround(s16 column, s16 row)
{
    KeptWorldGround *entry;
    WorldEntity *entity;

    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
        for (entry = (KeptWorldGround *)((int)entity + 96); (u32)entry < (int)entity + 144; entry++) {
            if (entry->column == column && entry->row == row) {
                entry->triangle = 0;
            }
        }
    }
}

/* WHAT IT DOES: Makes the player's entity the active one.
 * HOW: Does nothing when there is none.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00757863 ff7 SelectPlayerEntity */
void SelectPlayerEntity(void)
{
    if (playerWorldEntity) {
        activeWorldEntity = playerWorldEntity;
    }
}

/* WHAT IT DOES: Makes the active entity the one the player moves.
 * HOW: Does nothing when there is none.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075787B ff7 MakeActiveEntityPlayer */
void MakeActiveEntityPlayer(void)
{
    if (activeWorldEntity) {
        playerWorldEntity = activeWorldEntity;
    }
}

/* WHAT IT DOES: Gives the places in the ground that the player's entity found last.
 * HOW: They lie inside the entity's record.
 * Entry: nothing.
 * Exit: the first of the kept places, or 0 without a player. */
/* @implements 0x00757893 ff7 GetPlayerGroundCache */
WorldGroundCache *GetPlayerGroundCache(void)
{
    return playerWorldEntity ? (WorldGroundCache *)((int)playerWorldEntity + 96) : 0;
}

/* WHAT IT DOES: Gives the model number of the active entity.
 * HOW: Without one the answer is 0, the number of Cloud.
 * Entry: nothing.
 * Exit: the model number. */
/* @implements 0x007578BB ff7 GetActiveEntityModel */
int GetActiveEntityModel(void)
{
    return activeWorldEntity ? activeWorldEntity->modelId : 0;
}

/* WHAT IT DOES: Gives the model number of the player's entity.
 * HOW: Without one the answer is 0, the number of Cloud.
 * Entry: nothing.
 * Exit: the model number. */
/* @implements 0x007578E5 ff7 GetPlayerEntityModel */
int GetPlayerEntityModel(void)
{
    return playerWorldEntity ? playerWorldEntity->modelId : 0;
}

/* WHAT IT DOES: Gives the active entity.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: the entity or 0. */
/* @implements 0x0075790F ff7 GetActiveWorldEntity */
WorldEntity *GetActiveWorldEntity(void)
{
    return activeWorldEntity;
}

/* WHAT IT DOES: Tells whether the bit of the player's model is set in a mask.
 * HOW: Models from 32 on have no bit.
 * Entry: the mask.
 * Exit: 1 or 0. */
/* @implements 0x00757919 ff7 IsPlayerModelInMask */
int IsPlayerModelInMask(int modelMask)
{
    return playerWorldEntity && playerWorldEntity->modelId < 32 ? modelMask & 1 << playerWorldEntity->modelId ? 1 : 0 : 0;
}

/* WHAT IT DOES: Tells whether the bit of the active entity's model is set in a mask.
 * HOW: Models from 32 on have no bit.
 * Entry: the mask.
 * Exit: 1 or 0. */
/* @implements 0x00757967 ff7 IsActiveModelInMask */
int IsActiveModelInMask(int modelMask)
{
    return activeWorldEntity && activeWorldEntity->modelId < 32 ? modelMask & 1 << activeWorldEntity->modelId ? 1 : 0 : 0;
}

/* WHAT IT DOES: Tells whether the bit of a model is set in a mask.
 * HOW: Models from 32 on have no bit.
 * Entry: the mask and the model number.
 * Exit: 1 or 0. */
/* @implements 0x007579B5 ff7 IsWorldModelInMask */
int IsWorldModelInMask(int modelMask, u8 model)
{
    return model < 32 ? modelMask & 1 << model ? 1 : 0 : 0;
}

/* WHAT IT DOES: Tells whether the player's entity is one of the four chocobos.
 * HOW: Looks for the models 4, 19, 41 and 42.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x007579F4 ff7 IsPlayerOnChocobo */
int IsPlayerOnChocobo(void)
{
    int answer;
    int curIsChocobo;

    if (playerWorldEntity) {
        if (playerWorldEntity->modelId != 4 && (playerWorldEntity->modelId != 19 && (playerWorldEntity->modelId != 41 && playerWorldEntity->modelId != 42))) {
            curIsChocobo = 0;
        } else {
            curIsChocobo = 1;
        }
        answer = curIsChocobo;
    } else {
        answer = 0;
    }
    return answer;
}

/* WHAT IT DOES: Tells whether the active entity is one of the four chocobos.
 * HOW: Looks for the models 4, 19, 41 and 42.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00757A67 ff7 IsActiveEntityChocobo */
int IsActiveEntityChocobo(void)
{
    int answer;
    int curIsChocobo;

    if (activeWorldEntity) {
        if (activeWorldEntity->modelId != 4 && (activeWorldEntity->modelId != 19 && (activeWorldEntity->modelId != 41 && activeWorldEntity->modelId != 42))) {
            curIsChocobo = 0;
        } else {
            curIsChocobo = 1;
        }
        answer = curIsChocobo;
    } else {
        answer = 0;
    }
    return answer;
}

/* WHAT IT DOES: Tells whether a model number is one of the four chocobos.
 * HOW: They are 4, 19, 41 and 42.
 * Entry: the model number.
 * Exit: 1 or 0. */
/* @implements 0x00757ADA ff7 IsChocoboModel */
int IsChocoboModel(u8 model)
{
    return model == 4 || (model == 19 || (model == 41 || model == 42));
}

/* WHAT IT DOES: Gives the active entity its model, its shadow and its saved place.
 * HOW: The model decides which part of which picture the shadow uses and how fast the animation
 *      runs. The airship, 3, gets the propellers as rider unless it has its jets. The wild
 *      chocobo, 4, gets its first colour. The Tiny Bronco 5, the submarine 13 and model 28
 *      leave the corners of the shadow unset, so it is built from what lies on the stack.
 * Entry: the model number.
 * Exit: nothing. */
/* @implements 0x00757B2B ff7 SetActiveEntityModel */
void SetActiveEntityModel(int model)
{
    s16 shadowCorner[2];
    s16 shadowSize[2];

    if (activeWorldEntity) {
        activeWorldEntity->modelId = model;
        switch (model) {
        case 3:
            if (!IsHighwindUpgraded()) {
                activeWorldEntity->rider = (WorldEntity *)&highwindPropellers;
            }
            shadowCorner[0] = 24;
            shadowCorner[1] = 16;
            shadowSize[0] = 14;
            shadowSize[1] = 31;
            activeWorldEntity->shadowPicture = (int)worldShadowPicture;
            break;
        case 10:
            shadowCorner[0] = 16;
            shadowCorner[1] = 0;
            shadowSize[0] = 15;
            shadowSize[1] = 15;
            activeWorldEntity->animationDelay = 128;
            activeWorldEntity->shadowPicture = (int)radarMarkers;
            break;
        case 28:
            break;
        case 11:
            shadowCorner[0] = 0;
            shadowCorner[1] = 0;
            shadowSize[0] = 23;
            shadowSize[1] = 47;
            activeWorldEntity->animationDelay = 32;
            activeWorldEntity->shadowPicture = (int)worldShadowPicture;
            break;
        case 4:
            SetWorldModelColour(4, 0);
        default:
            shadowCorner[0] = 24;
            shadowCorner[1] = 0;
            shadowSize[0] = 15;
            shadowSize[1] = 15;
            activeWorldEntity->animationDelay = 32;
            activeWorldEntity->shadowPicture = (int)worldShadowPicture;
        case 5:
        case 13:
            break;
        }
        InitWorldShadow((WorldShadowQuad *)((int)activeWorldEntity + 144), (PsxShortVector *)shadowCorner);
        RestoreWorldEntityPlace(activeWorldEntity);
    }
}

/* WHAT IT DOES: Sets where the active entity turns and walks to and clears its turn offset.
 * HOW: The figure turns there over some frames.
 * Entry: the angle; 4096 is a full turn.
 * Exit: nothing. */
/* @implements 0x00757CC9 ff7 SetActiveEntityDirection */
void SetActiveEntityDirection(s16 angle)
{
    if (activeWorldEntity) {
        activeWorldEntity->heading = angle;
        activeWorldEntity->walkDirection = angle;
        activeWorldEntity->turnOffset = 0;
    }
}

/* WHAT IT DOES: Sets where the player's entity turns and walks to and clears its turn offset.
 * HOW: The figure turns there over some frames.
 * Entry: the angle; 4096 is a full turn.
 * Exit: nothing. */
/* @implements 0x00757CFE ff7 SetPlayerEntityDirection */
void SetPlayerEntityDirection(s16 angle)
{
    if (playerWorldEntity) {
        playerWorldEntity->heading = angle;
        playerWorldEntity->walkDirection = angle;
        playerWorldEntity->turnOffset = 0;
    }
}

/* WHAT IT DOES: Sets where the active entity turns and walks to.
 * HOW: The turn offset stays as it is.
 * Entry: the angle; 4096 is a full turn.
 * Exit: nothing. */
/* @implements 0x00757D33 ff7 TurnActiveEntity */
void TurnActiveEntity(s16 angle)
{
    if (activeWorldEntity) {
        activeWorldEntity->heading = angle;
        activeWorldEntity->walkDirection = angle;
    }
}

/* WHAT IT DOES: Turns the active entity at once.
 * HOW: Sets the angle it is shown at with the ones it turns and walks to, and clears the turn
 *      offset.
 * Entry: the angle; 4096 is a full turn.
 * Exit: nothing. */
/* @implements 0x00757D5C ff7 FaceActiveEntity */
void FaceActiveEntity(s16 angle)
{
    if (activeWorldEntity) {
        activeWorldEntity->heading = angle;
        activeWorldEntity->facing = angle;
        activeWorldEntity->walkDirection = angle;
        activeWorldEntity->turnOffset = 0;
    }
}

/* WHAT IT DOES: Turns the active entity one step nearer to an angle.
 * HOW: Hands on to the routine for any entity.
 * Entry: the angle.
 * Exit: nothing. */
/* @implements 0x00757D9E ff7 EaseActiveEntityTurn */
void EaseActiveEntityTurn(s16 angle)
{
    EaseWorldEntityTurn(activeWorldEntity, angle);
}

/* WHAT IT DOES: Turns an entity one step nearer to an angle by the shorter way.
 * HOW: Compares the distance to the angle with those to the same angle one turn up and one turn
 *      down. Goes a quarter of the way, or an eighth when one picture is one game frame. The
 *      result is brought back into one turn.
 * Entry: the entity or 0, and the angle.
 * Exit: nothing. */
/* @implements 0x00757DB7 ff7 EaseWorldEntityTurn */
void EaseWorldEntityTurn(WorldEntity *entity, s16 angle)
{
    s16 distanceUp;
    s16 gapDown;
    s16 distance;

    if (entity) {
        if (angle < 0) {
            angle += 0x1000;
        }
        distance = entity->facing - angle > 0 ? entity->facing - angle : -(entity->facing - angle);
        gapDown = entity->facing - angle + 0x1000 > 0 ? entity->facing - angle + 0x1000 : -(entity->facing - angle + 0x1000);
        distanceUp = entity->facing - angle - 0x1000 > 0 ? entity->facing - angle - 0x1000 : -(entity->facing - angle - 0x1000);
        if (distance > gapDown) {
            if (gapDown > distanceUp) {
                angle += 0x1000;
            } else {
                angle -= 0x1000;
            }
        } else if (distance > distanceUp) {
            angle += 0x1000;
        }
        entity->facing = worldFrameStep == 1 ? entity->facing * 7 + angle >> 3 : entity->facing * 3 + angle >> 2;
        if (entity->facing < 0) {
            entity->facing += 0x1000;
        } else if (entity->facing >= 0x1000) {
            entity->facing -= 0x1000;
        }
    }
}

/* WHAT IT DOES: Turns the player's entity one step nearer to an angle.
 * HOW: Hands on to the routine for any entity.
 * Entry: the angle.
 * Exit: nothing. */
/* @implements 0x00757F8C ff7 EasePlayerEntityTurn */
void EasePlayerEntityTurn(s16 angle)
{
    EaseWorldEntityTurn(playerWorldEntity, angle);
}

/* WHAT IT DOES: Moves the turn offset of the active entity one step nearer to a value. It shows
 *      the figure at the angle at which it slides along an obstacle.
 * HOW: The step is an eighth or a half of the way, or a sixteenth or a quarter when one picture
 *      is one game frame. The smaller step is taken while the entity moves.
 * Entry: the wanted offset.
 * Exit: nothing. */
/* @implements 0x00757FA5 ff7 EaseActiveTurnOffset */
void EaseActiveTurnOffset(s16 offset)
{
    if (activeWorldEntity) {
        activeWorldEntity->turnOffset = worldFrameStep == 1 ? activeWorldEntity->flags & 1 ? activeWorldEntity->turnOffset * 15 + offset >> 4 : activeWorldEntity->turnOffset * 3 + offset >> 2 : activeWorldEntity->flags & 1 ? activeWorldEntity->turnOffset * 7 + offset >> 3 : activeWorldEntity->turnOffset + offset >> 1;
    }
}

/* WHAT IT DOES: Gives the angle the active entity is shown at.
 * HOW: Adds the turn offset to the angle it looks to.
 * Entry: nothing.
 * Exit: the angle; 0 without an active entity. */
/* @implements 0x00758066 ff7 GetActiveEntityFacing */
s16 GetActiveEntityFacing(void)
{
    return activeWorldEntity ? activeWorldEntity->facing + activeWorldEntity->turnOffset : 0;
}

/* WHAT IT DOES: Gives the angle the player's entity is shown at.
 * HOW: Adds the turn offset to the angle it looks to.
 * Entry: nothing.
 * Exit: the angle; 0 without a player. */
/* @implements 0x0075809C ff7 GetPlayerEntityFacing */
s16 GetPlayerEntityFacing(void)
{
    return playerWorldEntity ? playerWorldEntity->facing + playerWorldEntity->turnOffset : 0;
}

/* WHAT IT DOES: Adds to the height of the active entity.
 * HOW: A negative number lowers it.
 * Entry: the number to add.
 * Exit: nothing. */
/* @implements 0x007580D2 ff7 RaiseActiveEntity */
void RaiseActiveEntity(int rise)
{
    if (activeWorldEntity) {
        activeWorldEntity->y += rise;
    }
}

/* WHAT IT DOES: Tells whether the active entity has changed its place since the last frame.
 * HOW: Reads bit 0 of its flags.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x007580F4 ff7 IsActiveEntityMoving */
int IsActiveEntityMoving(void)
{
    return activeWorldEntity ? activeWorldEntity->flags & 1 ? 1 : 0 : 0;
}

/* WHAT IT DOES: Tells whether the player's entity has changed its place since the last frame.
 * HOW: Reads bit 0 of its flags.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00758127 ff7 IsPlayerEntityMoving */
int IsPlayerEntityMoving(void)
{
    return playerWorldEntity ? playerWorldEntity->flags & 1 ? 1 : 0 : 0;
}

/* WHAT IT DOES: Lets the player's entity leave the ground, or puts it back on it.
 * HOW: Sets or clears bit 7 of its flags. While it is set the ground does not change the
 *      height.
 * Entry: 1 to leave the ground, 0 to go back.
 * Exit: nothing. */
/* @implements 0x0075815A ff7 SetPlayerEntityFreeHeight */
void SetPlayerEntityFreeHeight(int isFree)
{
    if (playerWorldEntity) {
        if (isFree) {
            playerWorldEntity->flags |= 0x80;
        } else {
            playerWorldEntity->flags &= 0x7f;
        }
    }
}

/* WHAT IT DOES: Tells whether the player's entity may be off the ground.
 * HOW: Reads bit 7 of its flags.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00758198 ff7 HasPlayerEntityFreeHeight */
int HasPlayerEntityFreeHeight(void)
{
    return playerWorldEntity ? playerWorldEntity->flags & 0x80 ? 1 : 0 : 0;
}

/* WHAT IT DOES: Gives the height of the ground under the player's entity.
 * HOW: Reads the height noted when it was placed last.
 * Entry: nothing.
 * Exit: the height; 0 without a player. */
/* @implements 0x007581CE ff7 GetPlayerGroundHeight */
int GetPlayerGroundHeight(void)
{
    return playerWorldEntity ? playerWorldEntity->groundHeight : 0;
}

/* WHAT IT DOES: Makes the entity with a model number the active one.
 * HOW: Takes the first in the list. When there is none the active entity stays.
 * Entry: the model number.
 * Exit: 1 when one was found, else 0. */
/* @implements 0x007581F7 ff7 SelectEntityByModel */
int SelectEntityByModel(int model)
{
    WorldEntity *entity;

    for (entity = worldEntityList; entity && entity->modelId != model; entity = (WorldEntity *)entity->next) {
    }
    if (entity) {
        activeWorldEntity = entity;
    }
    return entity != 0;
}

/* WHAT IT DOES: Makes the entity the player ran into the active one.
 * HOW: Does nothing when the player touches none.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075823E ff7 SelectTouchedEntity */
void SelectTouchedEntity(void)
{
    if (playerWorldEntity && playerWorldEntity->touched) {
        activeWorldEntity = playerWorldEntity->touched;
    }
}

/* WHAT IT DOES: Tells whether the player may get on the active entity.
 * HOW: It must be another entity than the player's and must not be closed to touches.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00758266 ff7 CanPlayerBoardActiveEntity */
int CanPlayerBoardActiveEntity(void)
{
    return playerWorldEntity && (activeWorldEntity && (playerWorldEntity != activeWorldEntity && !(activeWorldEntity->flags & 0x10)));
}

/* WHAT IT DOES: Changes the model of the player's entity.
 * HOW: Only the number changes; shadow and place stay.
 * Entry: the model number.
 * Exit: nothing. */
/* @implements 0x007582B2 ff7 SetPlayerEntityModel */
void SetPlayerEntityModel(u8 model)
{
    if (playerWorldEntity) {
        playerWorldEntity->modelId = model;
    }
}

/* WHAT IT DOES: Notes what the ground under the player's entity is.
 * HOW: Bits 0 to 4 are the kind of ground, bits 5 to 7 its trigger, bits 9 to 13 the region,
 *      bit 15 marks chocobo tracks.
 * Entry: the bits.
 * Exit: nothing. */
/* @implements 0x007582CB ff7 SetPlayerGroundInfo */
void SetPlayerGroundInfo(int groundBits)
{
    if (playerWorldEntity) {
        playerWorldEntity->groundInfo = groundBits;
    }
}

/* WHAT IT DOES: Gives the kind of ground under the player, a number of 5 bits.
 * HOW: Takes the lowest bits of the noted ground.
 * Entry: nothing.
 * Exit: 0 to 31; 0 without a player. */
/* @implements 0x007582E6 ff7 GetPlayerTerrain */
int GetPlayerTerrain(void)
{
    return playerWorldEntity ? playerWorldEntity->groundInfo & 0x1f : 0;
}

/* WHAT IT DOES: Gives the number of the region the player stands in.
 * HOW: Takes bits 9 to 13 of the noted ground.
 * Entry: nothing.
 * Exit: 0 to 31; 0 without a player. */
/* @implements 0x00758312 ff7 GetPlayerRegion */
int GetPlayerRegion(void)
{
    return playerWorldEntity ? playerWorldEntity->groundInfo >> 9 & 0x1f : 0;
}

/* WHAT IT DOES: Tells whether there are chocobo tracks on the ground under the player.
 * HOW: Reads bit 15 of the noted ground.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00758341 ff7 IsPlayerOnChocoboTracks */
int IsPlayerOnChocoboTracks(void)
{
    return playerWorldEntity ? playerWorldEntity->groundInfo >> 15 & 1 : 0;
}

/* WHAT IT DOES: Gives the trigger number of the ground under the player.
 * HOW: Takes bits 5 to 7 of the noted ground. From 3 on the ground starts a script; 7 also
 *      stops the player.
 * Entry: nothing.
 * Exit: 0 to 7; 0 without a player. */
/* @implements 0x00758370 ff7 GetPlayerGroundTrigger */
int GetPlayerGroundTrigger(void)
{
    return playerWorldEntity ? playerWorldEntity->groundInfo >> 5 & 7 : 0;
}

/* WHAT IT DOES: Puts the active entity at a place.
 * HOW: Hands on to the routine for any entity.
 * Entry: the place.
 * Exit: nothing. */
/* @implements 0x0075839F ff7 PlaceActiveEntity */
void PlaceActiveEntity(WorldPosition *place)
{
    PlaceWorldEntity(activeWorldEntity, place);
}

/* WHAT IT DOES: Puts an entity at a place on the map.
 * HOW: Brings the place back over the edges of the map first. An entity that is off the ground
 *      keeps its height; the others get the height of the place and what the ground adds to it.
 *      Notes whether the entity has moved since the last frame.
 * Entry: the entity and the place; nothing is done when one of them is 0.
 * Exit: nothing. */
/* @implements 0x007583B7 ff7 PlaceWorldEntity */
void PlaceWorldEntity(WorldEntity *entity, WorldPosition *place)
{
    if (place && entity) {
        WrapWorldPosition(place);
        if (entity->flags & 0x80) {
            entity->x = place->x;
            entity->z = place->z;
        } else {
            *(Block16 *)((char *)entity + 12) = *(Block16 *)place;
            entity->y += GetTerrainHeightOffset(entity->groundInfo, entity->modelId);
        }
        entity->groundHeight = place->y;
        if (entity->x != entity->lastX || entity->z != entity->lastZ) {
            entity->flags |= 1;
        } else {
            entity->flags &= 0xfe;
        }
    }
}

/* WHAT IT DOES: Gives what is added to the height of a model on the world map, so that it sinks
 *      into water, forest and swamp.
 * HOW: Models 8, 13 and 25 have a fixed value. Model 19, the player's own chocobo, has a value
 *      of its own in water: it moves up to 0 in steps while the player moves and else down to a
 *      low value, which is less deep in shallow places. All others depend on the ground alone:
 *      192 in forest and jungle, 64 at river crossings and in swamp.
 * Entry: the kind of ground, of which 5 bits are used, and the model.
 * Exit: the value, 0 or below. */
/* @implements 0x00758495 ff7 GetTerrainHeightOffset */
int GetTerrainHeightOffset(int terrain, u8 model)
{
    int lowest;

    terrain &= 0x1f;
    switch ((u32)model) {
    case 8:
        return -15;
        break;
    case 13:
        return -240;
        break;
    case 25:
        return 0;
        break;
    case 19:
        if ((terrain >= 3 && terrain <= 6) || terrain == 26) {
            if (playerWorldEntity->flags & 1) {
                if (chocoboWaterDepth < 0) {
                    chocoboWaterDepth = chocoboWaterDepth + 20 > 0 ? 0 : chocoboWaterDepth + 20;
                }
            } else {
                lowest = terrain != 4 && terrain != 6 ? -250 : -50;
                if (chocoboWaterDepth > lowest) {
                    chocoboWaterDepth -= 10;
                } else if (chocoboWaterDepth < lowest - 20) {
                    chocoboWaterDepth = lowest;
                }
            }
            return chocoboWaterDepth;
            break;
        }
        chocoboWaterDepth = 0;
    default:
        return terrain != 1 && terrain != 25 ? terrain != 4 && terrain != 7 ? 0 : -64 : -192;
    }
}

/* WHAT IT DOES: Puts the player's entity at a place.
 * HOW: Hands on to the routine for any entity.
 * Entry: the place.
 * Exit: nothing. */
/* @implements 0x00758615 ff7 PlacePlayerEntity */
void PlacePlayerEntity(WorldPosition *place)
{
    PlaceWorldEntity(playerWorldEntity, place);
}

/* WHAT IT DOES: Puts the player's entity at a place as if it had always been there.
 * HOW: Copies the place to the one of the last frame, so the entity counts as standing still.
 * Entry: the place.
 * Exit: nothing. */
/* @implements 0x0075862D ff7 PlacePlayerEntityAtRest */
void PlacePlayerEntityAtRest(WorldPosition *place)
{
    PlaceWorldEntity(playerWorldEntity, place);
    if (playerWorldEntity) {
        *(Block16 *)((char *)playerWorldEntity + 28) = *(Block16 *)((char *)playerWorldEntity + 12);
    }
}

/* WHAT IT DOES: Puts the player's entity at the next place and softens the step in height at
 *      the edge of a forest.
 * HOW: For 30 moving frames after ground 1 or 25 was left, a jump in height of more than 50 is
 *      spread: the first step is 1 and each next one is twice as large, until the ground is
 *      reached. Ground 2 and 12 end this at once, and so does an entity that is off the ground.
 * Entry: the place.
 * Exit: nothing. */
/* @implements 0x00758675 ff7 MovePlayerEntitySmoothly */
void MovePlayerEntitySmoothly(WorldPosition *place)
{
    int terrain;

    terrain = GetPlayerTerrain();
    PlaceWorldEntity(playerWorldEntity, place);
    if (terrain == 1 || terrain == 25) {
        heightEaseFrames = 30;
    } else if (terrain == 2 || terrain == 12) {
        heightEaseFrames = 0;
    }
    if (!(playerWorldEntity->flags & 0x80) && heightEaseFrames) {
        heightEaseFrames -= playerWorldEntity->flags & 1 ? 1 : 0;
        if (heightEaseStep) {
            if (playerWorldEntity->y > playerWorldEntity->lastY ^ heightEaseStep > 0) {
                heightEaseStep = 0;
                playerWorldEntity->y = playerWorldEntity->lastY;
            } else if (playerWorldEntity->flags & 1) {
                if (playerWorldEntity->y > playerWorldEntity->lastY) {
                    if (playerWorldEntity->y - playerWorldEntity->lastY > heightEaseStep) {
                        playerWorldEntity->y = playerWorldEntity->lastY + heightEaseStep;
                        heightEaseStep *= 2;
                    } else {
                        heightEaseStep = 0;
                    }
                } else if (playerWorldEntity->y - playerWorldEntity->lastY < heightEaseStep) {
                    playerWorldEntity->y = playerWorldEntity->lastY + heightEaseStep;
                    heightEaseStep *= 2;
                } else {
                    heightEaseStep = 0;
                }
            } else {
                playerWorldEntity->y = playerWorldEntity->lastY;
            }
        } else if (playerWorldEntity->y - playerWorldEntity->lastY < -50) {
            playerWorldEntity->y = playerWorldEntity->lastY;
            heightEaseStep = -1;
        } else if (playerWorldEntity->y - playerWorldEntity->lastY > 50) {
            playerWorldEntity->y = playerWorldEntity->lastY;
            heightEaseStep = 1;
        }
    } else {
        heightEaseStep = 0;
        heightEaseFrames = 0;
    }
}

/* WHAT IT DOES: Sets the height of the player's entity.
 * HOW: Does nothing without a player.
 * Entry: the height.
 * Exit: nothing. */
/* @implements 0x007588B2 ff7 SetPlayerEntityHeight */
void SetPlayerEntityHeight(int height)
{
    if (playerWorldEntity) {
        playerWorldEntity->y = height;
    }
}

/* WHAT IT DOES: Sets the height of the player's entity and keeps it when a step is taken back.
 * HOW: Sets bit 2 of the flags for this frame.
 * Entry: the height.
 * Exit: nothing. */
/* @implements 0x007588CB ff7 HoldPlayerEntityHeight */
void HoldPlayerEntityHeight(int height)
{
    if (playerWorldEntity) {
        playerWorldEntity->y = height;
        playerWorldEntity->flags |= 4;
    }
}

/* WHAT IT DOES: Stores a number in the record of the player's entity that nothing reads.
 * HOW: Nothing calls this routine; its purpose is not known.
 * Entry: the number.
 * Exit: nothing. */
/* @implements 0x007588F8 ff7 SetPlayerEntityUnreadValue */
void SetPlayerEntityUnreadValue(s16 number)
{
    if (playerWorldEntity) {
        playerWorldEntity->unreadValue = number;
    }
}

/* WHAT IT DOES: Gives the place of the active entity.
 * HOW: Copies 16 bytes. Nothing is written without an active entity.
 * Entry: where the place goes.
 * Exit: nothing. */
/* @implements 0x00758913 ff7 GetActiveEntityPosition */
void GetActiveEntityPosition(int placeOut)
{
    if (placeOut && activeWorldEntity) {
        *(Block16 *)placeOut = *(Block16 *)((char *)activeWorldEntity + 12);
    }
}

/* WHAT IT DOES: Gives the place of the player's entity.
 * HOW: Copies 16 bytes. Nothing is written without a player.
 * Entry: where the place goes.
 * Exit: nothing. */
/* @implements 0x00758948 ff7 GetPlayerEntityPosition */
void GetPlayerEntityPosition(int placeOut)
{
    if (placeOut && playerWorldEntity) {
        *(Block16 *)placeOut = *(Block16 *)((char *)playerWorldEntity + 12);
    }
}

/* WHAT IT DOES: Gives the place the active entity had in the last frame.
 * HOW: Copies 16 bytes. Nothing is written without an active entity.
 * Entry: where the place goes.
 * Exit: nothing. */
/* @implements 0x0075897D ff7 GetActiveEntityLastPosition */
void GetActiveEntityLastPosition(int placeOut)
{
    if (placeOut && activeWorldEntity) {
        *(Block16 *)placeOut = *(Block16 *)((char *)activeWorldEntity + 28);
    }
}

/* WHAT IT DOES: Gives the place the player's entity had in the last frame.
 * HOW: Copies 16 bytes. Nothing is written without a player.
 * Entry: where the place goes.
 * Exit: nothing. */
/* @implements 0x007589B2 ff7 GetPlayerEntityLastPosition */
void GetPlayerEntityLastPosition(int placeOut)
{
    if (placeOut && playerWorldEntity) {
        *(Block16 *)placeOut = *(Block16 *)((char *)playerWorldEntity + 28);
    }
}

/* WHAT IT DOES: Takes back the active entity's last step.
 * HOW: Copies the place of the last frame. The height stays when it was set to be held. The
 *      entity counts as not moved.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007589E7 ff7 RestoreActiveEntityPosition */
void RestoreActiveEntityPosition(void)
{
    if (activeWorldEntity) {
        if (activeWorldEntity->flags & 4) {
            activeWorldEntity->x = activeWorldEntity->lastX;
            activeWorldEntity->z = activeWorldEntity->lastZ;
        } else {
            *(Block16 *)((char *)activeWorldEntity + 12) = *(Block16 *)((char *)activeWorldEntity + 28);
        }
        activeWorldEntity->flags &= 0xfe;
    }
}

/* WHAT IT DOES: Takes back the player's last step.
 * HOW: Copies the place of the last frame. The height stays when it was set to be held. The
 *      entity counts as not moved.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00758A65 ff7 RestorePlayerEntityPosition */
void RestorePlayerEntityPosition(void)
{
    if (playerWorldEntity) {
        if (playerWorldEntity->flags & 4) {
            playerWorldEntity->x = playerWorldEntity->lastX;
            playerWorldEntity->z = playerWorldEntity->lastZ;
        } else {
            *(Block16 *)((char *)playerWorldEntity + 12) = *(Block16 *)((char *)playerWorldEntity + 28);
        }
        playerWorldEntity->flags &= 0xfe;
    }
}

/* WHAT IT DOES: Leaves the player's entity out of this frame's picture.
 * HOW: Clears bit 1 of the flags.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00758AE3 ff7 HidePlayerEntity */
void HidePlayerEntity(void)
{
    if (playerWorldEntity) {
        playerWorldEntity->flags &= 0xfd;
    }
}

/* WHAT IT DOES: Sets the animation of the active entity.
 * HOW: With 0 the animation follows from the movement.
 * Entry: the number of the animation.
 * Exit: nothing. */
/* @implements 0x00758B05 ff7 SetActiveEntityAnimation */
void SetActiveEntityAnimation(u8 animation)
{
    if (activeWorldEntity) {
        activeWorldEntity->animation = animation;
    }
}

/* WHAT IT DOES: Takes the active entity's step back when it touches another entity.
 * HOW: Looks for the touched entity first.
 * Entry: nothing.
 * Exit: the touched entity or 0. */
/* @implements 0x00758B1E ff7 StopActiveEntityAtOthers */
int StopActiveEntityAtOthers(void)
{
    int touched;

    touched = 0;
    touched = FindTouchedEntity();
    if (touched) {
        RestoreActiveEntityPosition();
    }
    return touched;
}

/* WHAT IT DOES: Finds the entity the active one runs into and notes it.
 * HOW: Takes the first of the list that touches. The submarine, 13, is only tested away from
 *      the overworld. An entity from which the active one moves away is noted, but does not
 *      count in the answer.
 * Entry: nothing.
 * Exit: the touched entity, or 0. */
/* @implements 0x00758B43 ff7 FindTouchedEntity */
int FindTouchedEntity(void)
{
    int touch;
    WorldEntity *entity;

    touch = 0;
    entity = 0;
    if (activeWorldEntity && (activeWorldEntity->modelId != 13 || GetWorldMapKind())) {
        for (entity = worldEntityList; entity && (touch = GetWorldEntityContact(activeWorldEntity, entity)) == 0; entity = (WorldEntity *)entity->next) {
        }
        if (entity) {
            activeWorldEntity->touched = entity;
        }
    }
    return touch < 2 ? (int)entity : 0;
}

/* WHAT IT DOES: Tells whether two entities touch.
 * HOW: Both must be on the ground and have models below 26, the second none of the three snow
 *      markers 21 to 23. Within 1024 units the difference of the places, over the edges of the
 *      map, picks a bit in the shape of 8 by 8 squares of each model; one set bit is enough.
 *      When the first entity was not farther away in the last frame, it is on its way off.
 * Entry: the entity that moves and the other one.
 * Exit: 0 no contact, 1 contact, 2 contact while moving away. */
/* @implements 0x00758BD1 ff7 GetWorldEntityContact */
int GetWorldEntityContact(WorldEntity *mover, WorldEntity *other)
{
    int lastWidth;
    int curHit;
    int myDepthPart;
    int widthPart;
    int gapZ;
    int widthGap;
    int offsetZValue;
    int thisOffsetX;
    int distance;
    int contact;

    contact = 0;
    if (mover && (other && (mover != other && (!(mover->flags & 0x80) && (!(other->flags & 0x80) && (mover->modelId < 26 && (other->modelId < 26 && (other->modelId != 21 && (other->modelId != 22 && other->modelId != 23))))))))) {
        thisOffsetX = other->x - mover->x;
        if (thisOffsetX > 0x24000) {
            thisOffsetX -= 0x48000;
        } else if (thisOffsetX < -0x24000) {
            thisOffsetX += 0x48000;
        }
        offsetZValue = other->z - mover->z;
        if (offsetZValue > 0x1c000) {
            offsetZValue -= 0x38000;
        } else if (offsetZValue < -0x1c000) {
            offsetZValue += 0x38000;
        }
        if (thisOffsetX > 0) {
            widthGap = thisOffsetX;
        } else {
            widthGap = -thisOffsetX;
        }
        if (widthGap < 0x400) {
            if (offsetZValue > 0) {
                gapZ = offsetZValue;
            } else {
                gapZ = -offsetZValue;
            }
            if (gapZ < 0x400) {
                if (thisOffsetX > 0) {
                    widthPart = thisOffsetX;
                } else {
                    widthPart = -thisOffsetX;
                }
                if (offsetZValue > 0) {
                    myDepthPart = offsetZValue;
                } else {
                    myDepthPart = -offsetZValue;
                }
                distance = widthPart + myDepthPart;
                thisOffsetX = thisOffsetX + 0x400 >> 8;
                offsetZValue = offsetZValue + 0x400 >> 8;
                if (thisOffsetX >= 0 && (thisOffsetX < 8 && (offsetZValue >= 0 && offsetZValue < 8))) {
                    if (!(*(u8 *)((char *)worldModelShapes + mover->modelId * 8 + offsetZValue) >> thisOffsetX & 1) && !(*(u8 *)((char *)worldModelShapes + other->modelId * 8 + (7 - offsetZValue)) >> 7 - thisOffsetX & 1)) {
                        curHit = 0;
                    } else {
                        curHit = 1;
                    }
                    contact = curHit;
                    if (contact) {
                        thisOffsetX = other->x - mover->lastX;
                        if (thisOffsetX > 0x24000) {
                            thisOffsetX -= 0x48000;
                        } else if (thisOffsetX < -0x24000) {
                            thisOffsetX += 0x48000;
                        }
                        offsetZValue = other->z - mover->lastZ;
                        if (offsetZValue > 0x1c000) {
                            offsetZValue -= 0x38000;
                        } else if (offsetZValue < -0x1c000) {
                            offsetZValue += 0x38000;
                        }
                        if (thisOffsetX > 0) {
                            lastWidth = thisOffsetX;
                        } else {
                            lastWidth = -thisOffsetX;
                        }
                        if (lastWidth + (offsetZValue > 0 ? offsetZValue : -offsetZValue) <= distance) {
                            contact = 2;
                        }
                    }
                }
            }
        }
    }
    return contact;
}

/* WHAT IT DOES: Gives the entity the active one ran into last.
 * HOW: Reads the one noted in the active entity.
 * Entry: nothing.
 * Exit: the entity or 0. */
/* @implements 0x00758EDA ff7 GetTouchedEntity */
WorldEntity *GetTouchedEntity(void)
{
    return activeWorldEntity ? activeWorldEntity->touched : 0;
}

/* WHAT IT DOES: Lets the player's entity be drawn in this frame.
 * HOW: Sets bit 1 of the flags.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00758F02 ff7 ShowPlayerEntity */
void ShowPlayerEntity(void)
{
    if (playerWorldEntity) {
        playerWorldEntity->flags |= 2;
    }
}

/* WHAT IT DOES: Finds the ground under all entities that stand on a mesh, now that the mesh is
 *      turned to the view.
 * HOW: Leaves the player's entity out. An entity that is not off the ground gets the height of
 *      the ground with what the kind of ground adds. All that are found are marked to be drawn.
 *      Then the great snake and the path of the wild chocobo get their ground.
 * Entry: the mesh.
 * Exit: nothing. */
/* @implements 0x00758F24 ff7 PlaceEntitiesOnMesh */
void PlaceEntitiesOnMesh(WorldMesh *mesh)
{
    s16 theRow;
    WorldEntity *ownPrevious;
    s16 thisColumn;
    int localPlace[2];
    WorldEntity *entity;

    ownPrevious = 0;
    for (entity = worldEntityList; entity; ownPrevious = entity, entity = (WorldEntity *)entity->next) {
        if (entity != playerWorldEntity) {
            GetWorldMeshPlace((WorldProbe *)((int)entity + 12), (EffectScratchVector *)localPlace, &thisColumn, &theRow);
            if (thisColumn == mesh->column && theRow == mesh->row) {
                FindWorldGround(mesh, (int)localPlace, (WorldGroundCache *)((int)entity + 96), (s16 *)((int)entity + 66), 0, (s16 *)((int)entity + 74), entity->modelId);
                if (!(entity->flags & 0x80)) {
                    entity->y = entity->groundHeight + GetTerrainHeightOffset(entity->groundInfo, entity->modelId);
                }
                entity->flags |= 2;
            }
        }
    }
    PlaceMidgarZolom(mesh);
    ExtendChocoboPath(mesh);
}

/* WHAT IT DOES: Moves the active entity by a step.
 * HOW: The place wraps at the edges of the map, which is 36 by 28 meshes of 8192 units. The
 *      entity counts as moved.
 * Entry: the step to the east and the step to the south.
 * Exit: nothing. */
/* @implements 0x00759037 ff7 MoveActiveEntity */
void MoveActiveEntity(int stepX, int stepZ)
{
    if (activeWorldEntity && (stepX || stepZ)) {
        activeWorldEntity->x += stepX;
        activeWorldEntity->z += stepZ;
        if (activeWorldEntity->x < 0) {
            activeWorldEntity->x += 0x48000;
        }
        if (activeWorldEntity->x >= 0x48000) {
            activeWorldEntity->x -= 0x48000;
        }
        if (activeWorldEntity->z < 0) {
            activeWorldEntity->z += 0x38000;
        }
        if (activeWorldEntity->z >= 0x38000) {
            activeWorldEntity->z -= 0x38000;
        }
        activeWorldEntity->flags |= 1;
    }
}

/* WHAT IT DOES: Sets the pitch, turn and roll added to the player's model in the air.
 * HOW: They are used while the entity is off the ground.
 * Entry: the three angles.
 * Exit: nothing. */
/* @implements 0x00759125 ff7 SetPlayerEntityTilt */
void SetPlayerEntityTilt(s16 pitch, s16 turn, s16 roll)
{
    flightPitch = pitch;
    flightTurn = turn;
    flightRoll = roll;
}

/* WHAT IT DOES: Gives how far a distant place sinks so that the world looks round.
 * HOW: Projects the place with the view matrix. Beyond the start of the curve the drop grows
 *      with the square of the distance beyond it and the square of the distance from the middle
 *      of the screen, as the ground itself sinks.
 * Entry: the place from the centre of the view, east and south.
 * Exit: the drop. */
/* @implements 0x0075914A ff7 GetHorizonDrop */
int GetHorizonDrop(int offsetX, int offsetZ)
{
    float clipPoint[3];
    float clipW;
    int beyond;
    int turned[2];
    float depth;
    float placeXNow;
    int placeY;
    float placeZValue;
    int centreX;
    s16 thisStart[2];
    s16 oneOriginRest[2];
    int screenMatrix[16];
    s16 theSide;
    int ownViewMatrix[17];

    thisStart[0] = 0;
    thisStart[1] = 0;
    oneOriginRest[0] = 0;
    oneOriginRest[1] = 0;
    SetWorldPointMatrix((int)thisStart);
    centreX = (worldScreenWidth >> 1) + worldScreenLeft;
    placeXNow = (float)offsetX;
    placeY = 0;
    placeZValue = (float)offsetZ;
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)ownViewMatrix);
    MakePointToScreenMatrix((int)ownViewMatrix, (int)screenMatrix);
    TransformPointToClip((int)screenMatrix, (int)&placeXNow, (int)clipPoint);
    TransformPointDepth((int)ownViewMatrix, (int)&placeXNow, (int)turned);
    beyond = (int)depth >> 2;
    theSide = (int)(clipPoint[0] / clipW);
    theSide = theSide >= centreX ? theSide - centreX : centreX - theSide;
    beyond -= GetWorldCurveStart();
    beyond = beyond > 0 ? (beyond * beyond >> 12) + (theSide * theSide >> 10) : 0;
    return beyond >> 2;
}

/* WHAT IT DOES: Gives the tilt the buggy is drawn with.
 * HOW: Pitch and roll follow the slope of the ground; the turn is 0.
 * Entry: where the three angles go, or 0.
 * Exit: nothing. */
/* @implements 0x007592DD ff7 GetBuggyTilt */
void GetBuggyTilt(PsxShortVector *anglesOut)
{
    if (anglesOut) {
        anglesOut->x = buggyPitch;
        anglesOut->y = 0;
        anglesOut->z = buggyRoll;
    }
}

/* WHAT IT DOES: Remembers the place of every entity and clears its flags for the frame.
 * HOW: Clears the bits for moved, drawn and held height, and hides all models until they are
 *      prepared again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075930C ff7 StartWorldEntityFrame */
void StartWorldEntityFrame(void)
{
    WorldEntity *entity;

    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
        KeepWorldEntityPosition(entity);
    }
    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
        entity->flags &= 0xf8;
        clearedWorldModel = GetWorldModel(entity->modelId);
        if (clearedWorldModel) {
            clearedWorldModel->isDrawn = 0;
        }
    }
}

/* WHAT IT DOES: Copies the place of an entity to the one of the last frame.
 * HOW: Forgets the touched entity when one of the two has moved.
 * Entry: the entity.
 * Exit: nothing. */
/* @implements 0x0075938F ff7 KeepWorldEntityPosition */
void KeepWorldEntityPosition(WorldEntity *entity)
{
    if (entity->touched && (entity->flags & 1 || entity->touched->flags & 1)) {
        entity->touched = 0;
    }
    *(Block16 *)((char *)entity + 28) = *(Block16 *)((char *)entity + 12);
}

/* WHAT IT DOES: Draws the models, shadows and effects of all entities.
 * HOW: Prepares all models first and then draws the shadows.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007593EA ff7 DrawWorldEntities */
void DrawWorldEntities(void)
{
    WorldEntity *entity;

    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
        PrepareWorldEntity(entity);
    }
    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
        DrawEntityShadowIfNeeded(entity);
    }
}

/* WHAT IT DOES: Prepares one entity for drawing: animation, place, angles, rider, effects and
 *      the place of its shadow.
 * HOW: Without an animation of its own the entity walks when it moved 10 units or more. The
 *      buggy, 6, takes its animation from the kind of ground and leans with the slope; the
 *      pictures of the submarine, 13, change only while it moves. The player's entity in the
 *      air is drawn at the centre with the tilt of the flight. All others are drawn at their
 *      distance from the centre of the view, over the edges of the map, and sink behind the
 *      horizon. A rider gets the same place; the figure on a chocobo has the animations 2 and
 *      3. The upper four bits of the animation delay count the frames for each picture. The
 *      delay of the airship and of the Tiny Bronco counts up after they were left, so that the
 *      propellers slow down. The shadow of the airship lies a little to the side.
 * Entry: the entity; it is left out when bit 1 of its flags is not set or its model is not
 *        loaded.
 * Exit: nothing. */
/* @implements 0x0075943F ff7 PrepareWorldEntity */
void PrepareWorldEntity(WorldEntity *entity)
{
    int slopeX;
    int theSlopeY;
    int slopeZ;
    int notUsed;
    int frame;
    WorldModelSlot *riderModelUsed;
    WorldEntityShadow *shadow;
    int ownOffsetZ;
    int stepSquareHeld;
    int dropUsed;
    int step_z_var;
    WorldModelSlot *modelUsed;
    s16 anglesUsed[2];
    s16 sideShift;
    int offsetX;
    s16 animation;
    int viewCentre[2];
    int thisCentreZ;
    int unused;

    if (entity->flags & 8) {
        entity->flags &= 0xfd;
    }
    if (entity && (playerWorldEntity && entity->flags & 2)) {
        modelUsed = GetWorldModel(entity->modelId);
        if (!modelUsed) {
            entity->flags &= 0xfd;
        } else {
            riderModelUsed = 0;
            if (entity->rider && (riderModelUsed = GetWorldModel(entity->rider->modelId)) == 0) {
                entity->rider->flags &= 0xfd;
            } else {
                stepSquareHeld = 0;
                if (entity->animation) {
                    animation = entity->animation > 0 ? entity->animation : 0;
                } else {
                    offsetX = entity->x - entity->lastX > 0 ? entity->x - entity->lastX : -(entity->x - entity->lastX);
                    if (offsetX >= 0x24000) {
                        offsetX = 0x48000 - offsetX;
                    }
                    step_z_var = entity->z - entity->lastZ > 0 ? entity->z - entity->lastZ : -(entity->z - entity->lastZ);
                    if (step_z_var >= 0x1c000) {
                        step_z_var = 0x38000 - step_z_var;
                    }
                    stepSquareHeld = offsetX * offsetX + step_z_var * step_z_var;
                    animation = stepSquareHeld >= 100;
                    if (entity->modelId == 6) {
                        entity->animationDelay = (entity == playerWorldEntity) * 32;
                        animation = stepSquareHeld ? GetBuggyAnimation((u8 *)((int)entity + 83)) : 0;
                    } else {
                        if (IsWorldModelInMask(0x2000, entity->modelId)) {
                            entity->animationDelay = (stepSquareHeld > 0) * 32;
                        }
                    }
                }
                modelUsed->drawKind = 0;
                if (animation >= modelUsed->animationCount) {
                    animation = modelUsed->animationCount - 1;
                }
                if (entity->animationFrame >= *(int *)((char *)modelUsed->animations[animation] + 4)) {
                    entity->animationFrame = entity->flags & 0x20 ? *(int *)((char *)modelUsed->animations[animation] + 4) - 1 : 0;
                }
                ownOffsetZ = 0;
                offsetX = ownOffsetZ;
                dropUsed = 0;
                sideShift = 0;
                anglesUsed[1] = sideShift;
                anglesUsed[0] = anglesUsed[1];
                if (entity->flags & 0x80 && entity == playerWorldEntity) {
                    modelUsed->pitch = (float)(flightPitch - 64);
                    modelUsed->yaw = 0.0f;
                    modelUsed->roll = 0.0f;
                    modelUsed->x = 0.0f;
                    modelUsed->y = (float)(entity->y - worldViewHeight);
                    modelUsed->z = 0.0f;
                    anglesUsed[1] = flightTurn + entity->facing + entity->turnOffset;
                    sideShift = flightRoll;
                } else {
                    GetWorldViewCentre((int)viewCentre);
                    offsetX = entity->x - viewCentre[0];
                    if (offsetX < -0x24000) {
                        offsetX += 0x48000;
                    } else if (offsetX >= 0x24000) {
                        offsetX -= 0x48000;
                    }
                    modelUsed->x = (float)offsetX;
                    ownOffsetZ = entity->z - thisCentreZ;
                    if (ownOffsetZ < -0x1c000) {
                        ownOffsetZ += 0x38000;
                    } else if (ownOffsetZ >= 0x1c000) {
                        ownOffsetZ -= 0x38000;
                    }
                    modelUsed->z = (float)ownOffsetZ;
                    if (entity != playerWorldEntity) {
                        dropUsed = GetHorizonDrop(offsetX, ownOffsetZ);
                    }
                    step_z_var = entity->y - worldViewHeight + entity->heightOffset;
                    modelUsed->y = (float)(step_z_var - dropUsed);
                    modelUsed->pitch = -64.0f;
                    modelUsed->yaw = (float)(entity->facing + entity->turnOffset >> 4);
                    modelUsed->roll = 0.0f;
                }
                if (riderModelUsed) {
                    riderModelUsed->x = modelUsed->x;
                    riderModelUsed->y = modelUsed->y;
                    riderModelUsed->z = modelUsed->z;
                    riderModelUsed->pitch = modelUsed->pitch;
                    riderModelUsed->yaw = modelUsed->yaw;
                    riderModelUsed->roll = modelUsed->roll;
                }
                if (entity->modelId == 6) {
                    frame = entity->animationFrame;
                    if (playerWorldEntity->modelId == 6 && playerWorldEntity->flags & 1) {
                        GetPlayerGroundNormal((GroundNormal *)&slopeX);
                        buggyPitch = buggyPitch * 3 - GetWorldAngle(slopeZ, -theSlopeY) >> 2;
                        buggyRoll = buggyRoll * 3 - GetWorldAngle(slopeX, -theSlopeY) >> 2;
                    }
                    anglesUsed[0] = buggyPitch;
                    sideShift = buggyRoll;
                    PrepareWorldModel(modelUsed, entity, animation, frame, (EffectScratchVector *)anglesUsed);
                } else {
                    PrepareWorldModel(modelUsed, entity, animation, entity->animationFrame, (EffectScratchVector *)anglesUsed);
                }
                if (riderModelUsed) {
                    if (entity->modelId == 3) {
                        if (entity->rider) {
                            PrepareWorldModel(riderModelUsed, 0, 0, entity->rider->animationFrame, (EffectScratchVector *)anglesUsed);
                        }
                    } else {
                        PrepareWorldModel(riderModelUsed, 0, animation ? 3 : 2, entity->animationFrame, (EffectScratchVector *)anglesUsed);
                    }
                }
                AddWorldEntityEffects(entity, entity->flags & 1 ? 1 : 0);
                if (entity->animationDelay >> 4) {
                    entity->animationClock += worldFrameStep;
                    entity->animationFrame += entity->animationClock / (entity->animationDelay >> 4);
                    entity->animationClock = entity->animationClock % (entity->animationDelay >> 4);
                }
                if (entity->modelId == 3) {
                    if (entity->flags & 0x80) {
                        entity->animationDelay = 32;
                    } else if (entity->animationDelay) {
                        entity->animationDelay++;
                    }
                    if (stepSquareHeld >= 200 && entity->rider) {
                        entity->rider->animationFrame++;
                        if (entity->rider->animationFrame >= *(int *)((char *)modelUsed->animations[animation] + 4)) {
                            entity->rider->animationFrame = 0;
                        }
                    }
                } else if (entity->modelId == 5) {
                    if (entity == playerWorldEntity) {
                        entity->animationDelay = 32;
                    } else if (entity->animationDelay) {
                        entity->animationDelay++;
                    }
                }
                shadow = (WorldEntityShadow *)((int)entity + 144);
                sideShift = 0;
                anglesUsed[0] = sideShift;
                if (entity->modelId == 3) {
                    anglesUsed[0] = 0xfff6;
                    sideShift = 80;
                } else if (entity->modelId == 11) {
                    sideShift = 0xfe98;
                }
                RotateWorldOffset((EffectScratchVector *)anglesUsed, entity->facing + entity->turnOffset + GetWorldViewRoll() * 4);
                shadow->offsetX = offsetX + anglesUsed[0];
                entity->shadowHeight = entity->groundHeight - dropUsed;
                shadow->offsetZ = ownOffsetZ + sideShift;
            }
        }
    }
}

/* WHAT IT DOES: Chooses the animation of the buggy: driving, going into water, crossing and
 *      coming out.
 * HOW: Goes from 1 to 2 on ground 11, the riverside; from 2 to 3 after five pictures; from 3 to
 *      4 when the ground is neither 4, a river crossing, nor 11; and from 4 to 1 after five
 *      pictures. A change starts the new animation from its first picture.
 * Entry: the number of the present picture.
 * Exit: the animation, 1 to 4. */
/* @implements 0x00759C5E ff7 GetBuggyAnimation */
int GetBuggyAnimation(u8 *picture)
{
    int theTerrain;
    int oldMotion;

    oldMotion = buggyMotion;
    theTerrain = GetPlayerTerrain();
    switch (buggyMotion) {
    case 1:
        if (theTerrain == 11) {
            buggyMotion = 2;
        }
        break;
    case 2:
        if (*picture > 5) {
            buggyMotion = 3;
        }
        break;
    case 3:
        if (theTerrain != 4 && theTerrain != 11) {
            buggyMotion = 4;
        }
        break;
    case 4:
        if (*picture > 5) {
            buggyMotion = 1;
        }
        break;
    default:
        buggyMotion = 1;
    }
    if (buggyMotion != oldMotion) {
        *picture = 0;
    }
    return buggyMotion;
}

/* WHAT IT DOES: Draws the shadow of an entity when it has one.
 * HOW: The figures 0 to 2 have one, but not when they are told to show one of the animations 2
 *      to 5. So have the chocobos. Both only on some kinds of ground, and the player's entity
 *      not while its height is being softened. The airship and model 11 always have one.
 * Entry: the entity.
 * Exit: nothing. */
/* @implements 0x00759D24 ff7 DrawEntityShadowIfNeeded */
void DrawEntityShadowIfNeeded(WorldEntity *entity)
{
    if (entity && (playerWorldEntity && (entity->flags & 2 && ((((IsWorldModelInMask(7, entity->modelId) && (entity->animation < 2 || entity->animation > 5)) || IsChocoboModel(entity->modelId)) && ((entity != playerWorldEntity || !heightEaseStep) && 0x311b6f05 >> (entity->groundInfo & 0x1f) & 1)) || (entity->modelId == 3 || entity->modelId == 11))))) {
        DrawWorldEntityShadow(entity);
    }
}

/* WHAT IT DOES: Resets the world map's scripts.
 * HOW: The file holds a table of 256 entries and then the code. The first bank of variables is
 *      the saved ones, the other three share 64 bytes that last as long as the map. Clears the
 *      noted places, the marks of a changed party and the return place.
 * Entry: the script file.
 * Exit: nothing. */
/* @implements 0x00759DE5 ff7 StartWorldScripts */
void StartWorldScripts(int scriptFile)
{
    int i;

    worldScriptTable = scriptFile;
    worldScriptCode = (u16 *)(scriptFile + 0x400);
    worldScriptStackTop = (WorldScriptValue *)worldScriptStack;
    worldScriptBanks[0] = (int)&savedVars[0];
    worldScriptBankFour = (int)&worldScriptVars[0];
    worldScriptBankThree = worldScriptBankFour;
    worldScriptBankTwo = worldScriptBankThree;
    scriptedWorldEntity = 0;
    activeGroundTrigger = 0;
    worldScriptsClosing = activeGroundTrigger;
    worldScriptStepDone = worldScriptsClosing;
    for (i = 0; i < 64; i++) {
        worldScriptVars[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        notedWorldPlaces[i].z = 0;
        notedWorldPlaces[i].y = 0;
        notedWorldPlaces[i].x = 0;
    }
    partyJoinedModelTwo = 0;
    partyJoinedModel[0] = partyJoinedModelTwo;
    partyLeftModelTwo = 0;
    partyLeftModel[0] = partyLeftModelTwo;
    scriptReturnZ = 0;
    scriptReturnHeight = scriptReturnZ;
    scriptReturnX = scriptReturnHeight;
}

/* WHAT IT DOES: Closes the player's entity to scripts and boarding, or opens it again.
 * HOW: Sets or clears bit 4 of the flags.
 * Entry: 1 to close, 0 to open.
 * Exit: nothing. */
/* @implements 0x00759F1C ff7 ClosePlayerEntity */
void ClosePlayerEntity(int isClosed)
{
    if (playerWorldEntity) {
        if (isClosed) {
            playerWorldEntity->flags |= 0x10;
        } else {
            playerWorldEntity->flags &= 0xef;
        }
    }
}

/* WHAT IT DOES: Starts a script that all models share for the active entity.
 * HOW: Such a script has only its function number as key. The level is the function number less
 *      2, held between 0 and 3. Does nothing when the entity is closed.
 * Entry: the function number.
 * Exit: nothing. */
/* @implements 0x00759F5A ff7 CallCommonEntityScript */
void CallCommonEntityScript(int function)
{
    if (activeWorldEntity && !(activeWorldEntity->flags & 0x10)) {
        StartEntityScript(function & 0xff, (function - 2 < 0 ? 0 : function - 2) > 3 ? 3 : function - 2 < 0 ? 0 : function - 2);
    }
}

/* WHAT IT DOES: Starts a script for the active entity.
 * HOW: Starts it when the entity runs none, when the running one has a lower level, or when
 *      both have level 3. The running script goes on the entity's own stack of four. Searches
 *      the table by halving steps from its middle for the key. When the key is missing the old
 *      script goes on.
 * Entry: the key of the script and its level.
 * Exit: nothing. */
/* @implements 0x00759FE1 ff7 StartEntityScript */
void StartEntityScript(int key, int level)
{
    int halfStep;
    int stacked;
    InterruptedScript *frame;
    WorldScriptEntry *entry;

    stacked = 0;
    if (activeWorldEntity && (activeWorldEntity->scriptLevel < level || ((activeWorldEntity->scriptLevel == level && level == 3) || !activeWorldEntity->scriptPosition))) {
        if (activeWorldEntity->callDepth >= 4) {
            ReportWorldError(65);
        }
        if (activeWorldEntity->scriptPosition) {
            frame = (InterruptedScript *)((int)activeWorldEntity + activeWorldEntity->callDepth * 4 + 44);
            activeWorldEntity->callDepth++;
            frame->scriptPosition = activeWorldEntity->scriptPosition;
            frame->waitFrames = activeWorldEntity->waitFrames;
            frame->scriptLevel = activeWorldEntity->scriptLevel;
            stacked = 1;
        }
        entry = (WorldScriptEntry *)(worldScriptTable + 512);
        for (halfStep = 64; halfStep && entry->key != key; halfStep >>= 1) {
            if (entry->key < key) {
                *(int *)&entry += halfStep * 4;
            } else {
                *(int *)&entry -= halfStep * 4;
            }
        }
        if (entry->key == key) {
            activeWorldEntity->scriptPosition = entry->start;
            activeWorldEntity->scriptLevel = level;
        } else {
            activeWorldEntity->scriptPosition = 0;
            activeWorldEntity->scriptLevel = 0;
        }
        if (stacked && !activeWorldEntity->scriptPosition) {
            activeWorldEntity->callDepth--;
            frame = (InterruptedScript *)((int)activeWorldEntity + activeWorldEntity->callDepth * 4 + 44);
            activeWorldEntity->scriptPosition = frame->scriptPosition;
            activeWorldEntity->waitFrames = frame->waitFrames;
            activeWorldEntity->scriptLevel = frame->scriptLevel;
        }
    }
}

/* WHAT IT DOES: Starts a script of an entity's model.
 * HOW: Makes the entity with the model the active one. The key has 0x4000, the model and the
 *      function number. The level is the function number less 2, held between 0 and 3. When no
 *      entity has the model the script starts on the one that is active.
 * Entry: the model and the function number.
 * Exit: nothing. */
/* @implements 0x0075A1C4 ff7 CallEntityScript */
void CallEntityScript(int model, int function)
{
    SelectEntityByModel(model);
    if (activeWorldEntity && !(activeWorldEntity->flags & 0x10)) {
        StartEntityScript(model * 256 & 0x3f00 | 0x4000 | function & 0xff, (function - 2 < 0 ? 0 : function - 2) > 3 ? 3 : function - 2 < 0 ? 0 : function - 2);
    }
}

/* WHAT IT DOES: Starts a script that belongs to no model.
 * HOW: It runs on a record of its own. Function 1 is the one that runs when the map is left;
 *      from then on no script waits any more.
 * Entry: the function number.
 * Exit: nothing. */
/* @implements 0x0075A26C ff7 CallWorldSystemScript */
void CallWorldSystemScript(int function)
{
    activeWorldEntity = (WorldEntity *)&worldSystemEntity;
    if (function == 1) {
        worldScriptsClosing = 1;
    }
    StartEntityScript(function & 0xff, (function - 2 < 0 ? 0 : function - 2) > 3 ? 3 : function - 2 < 0 ? 0 : function - 2);
}

/* WHAT IT DOES: Starts a script of the mesh the player stands on.
 * HOW: The key has 0x8000, the number of the mesh and the function: the trigger plus five times
 *      the event. It runs with level 3 on the record without a model.
 * Entry: the trigger, 0 to 4, and the event, which is always 0.
 * Exit: nothing. */
/* @implements 0x0075A2F2 ff7 CallMeshScript */
void CallMeshScript(s16 trigger, s16 event)
{
    s16 theRow;
    s16 column;

    activeWorldEntity = (WorldEntity *)&worldSystemEntity;
    GetWorldMeshPlace((WorldProbe *)((int)playerWorldEntity + 12), 0, &column, &theRow);
    StartEntityScript((theRow * 36 + column) * 16 & 0x3ff0 | 0x8000 | trigger + event * 5 & 0xf, 3);
}

/* WHAT IT DOES: Runs the scripts of all entities for one frame.
 * HOW: The record without a model comes first, then the entities in the order of the list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075A357 ff7 RunWorldScripts */
void RunWorldScripts(void)
{
    WorldEntity *entity;

    scriptedWorldEntity = (WorldEntity *)&worldSystemEntity;
    activeWorldEntity = (WorldEntity *)&worldSystemEntity;
    RunEntityScript((WorldEntity *)&worldSystemEntity);
    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
        activeWorldEntity = entity;
        scriptedWorldEntity = activeWorldEntity;
        RunEntityScript(entity);
    }
}

/* WHAT IT DOES: Runs the script of one entity for one frame, turns it a step and lets it react
 *      to a touch.
 * HOW: Reads one word after another until a command says that the frame is over. Words below
 *      256 are operators, below 512 values, below 768 jumps and calls, and the rest commands.
 *      Then, while the player may move, a touched entity runs its function 4 when the button
 *      for talking is held, or else 3.
 * Entry: the entity.
 * Exit: nothing. */
/* @implements 0x0075A3BA ff7 RunEntityScript */
void RunEntityScript(WorldEntity *entity)
{
    u16 word;
    int isDone;

    worldScriptStepDone = 0;
    if (scriptedWorldEntity->scriptPosition) {
        isDone = 0;
        while (!isDone) {
            word = worldScriptCode[scriptedWorldEntity->scriptPosition];
            scriptedWorldEntity->scriptPosition++;
            if (word < 256) {
                RunScriptOperator(word);
            } else if (word < 512) {
                PushScriptValue(word);
            } else if (word < 768) {
                isDone = RunScriptJump(word);
            } else {
                isDone = RunScriptCommand(word);
            }
        }
    }
    EaseActiveEntityTurn(entity->heading);
    if (entity->touched && (!worldScriptsClosing && HasWorldPlayerControl())) {
        CallEntityScript(entity->touched->modelId, GetButtonsHeld() & 0x20 ? 4 : 3);
    }
}

/* WHAT IT DOES: Does an operator of a world script with the values on the stack.
 * HOW: Two values are taken, the right one first, and the result goes back as a number. 21 is
 *      minus, 23 not, 48 times, 64 and 65 plus and minus, 80 and 81 shifts, 96 to 99 and 112
 *      and 113 compare, 128 to 192 bits and logic, 224 stores a value. 24 gives the distance to
 *      a special place, 25 to an entity, 26 to a noted place, and 27 the angle to a special
 *      place.
 * Entry: the operator.
 * Exit: nothing. */
/* @implements 0x0075A4E6 ff7 RunScriptOperator */
void RunScriptOperator(u16 operation)
{
    int thisPlaceX;
    int thisPlaceY;
    int placeZ;
    int thePlaceRest;
    WorldEntity *oldEntity;
    int rightUsed;
    int leftNow;

    switch (operation) {
    case 21:
        worldScriptStackTop->number = -PopScriptValue();
        break;
    case 23:
        worldScriptStackTop->number = !PopScriptValue();
        break;
    case 48:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow * rightUsed;
        break;
    case 64:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow + rightUsed;
        break;
    case 65:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow - rightUsed;
        break;
    case 96:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow < rightUsed;
        break;
    case 97:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow > rightUsed;
        break;
    case 98:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow <= rightUsed;
        break;
    case 99:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow >= rightUsed;
        break;
    case 112:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow == rightUsed;
        break;
    case 113:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow != rightUsed;
        break;
    case 80:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow << rightUsed;
        break;
    case 81:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow >> rightUsed;
        break;
    case 128:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow & rightUsed;
        break;
    case 160:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow | rightUsed;
        break;
    case 176:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow && rightUsed;
        break;
    case 192:
        rightUsed = PopScriptValue();
        leftNow = PopScriptValue();
        worldScriptStackTop->number = leftNow || rightUsed;
        break;
    case 224:
        rightUsed = PopScriptValue();
        StoreScriptValue(rightUsed);
        break;
    case 24:
        SelectWorldPoint(PopScriptValue(), -1);
        GetActiveEntityPosition((int)&thisPlaceX);
        worldScriptStackTop->number = GetSelectedPointDistance((WorldProbe *)&thisPlaceX) >> 5;
        break;
    case 25:
        oldEntity = activeWorldEntity;
        worldScriptStackTop->number = 0;
        if (SelectEntityByModel(PopScriptValue())) {
            worldScriptStackTop->number = GetWorldDistance((WorldProbe *)((int)activeWorldEntity + 12), (WorldPoint *)((int)oldEntity + 12)) >> 4;
        }
        activeWorldEntity = oldEntity;
        break;
    case 26:
        leftNow = PopScriptValue();
        *(Block16 *)&thisPlaceX = *(Block16 *)((char *)activeWorldEntity + 12);
        thisPlaceY = 0;
        worldScriptStackTop->number = leftNow >= 0 && leftNow < 3 ? GetWorldDistance((WorldProbe *)&thisPlaceX, (WorldPoint *)(leftNow * 16 + (int)&notedWorldPlaces[0].x)) >> 4 : 0;
        break;
    case 27:
        SelectWorldPoint(PopScriptValue(), -1);
        GetActiveEntityPosition((int)&thisPlaceX);
        worldScriptStackTop->number = GetSelectedPointAngle((WorldProbe *)&thisPlaceX) >> 4;
    }
    worldScriptStackTop->kind = 272;
    worldScriptStackTop++;
}

/* WHAT IT DOES: Takes the last value off the stack of the world scripts.
 * HOW: The kind of the entry says what it is: a number, or a bit, a byte or a word in one of
 *      three banks of variables. The fourth bank stands for values of the map: mesh and place
 *      of the active entity, its angle, why the map ends, the options, models, the class of the
 *      last wild chocobo, whether the last battle was run away from, the side of the swamp, the
 *      choice in a message, the trigger, the party's leader, a random number and the characters
 *      that left or joined.
 * Entry: nothing.
 * Exit: the value. */
/* @implements 0x0075AA3C ff7 PopScriptValue */
int PopScriptValue(void)
{
    int number;
    s16 *wordPlace;

    number = 0;
    if ((u32)worldScriptStackTop-- <= (int)worldScriptStack) {
        ReportWorldError(62);
    }
    if ((worldScriptStackTop->kind & 3) < 3) {
        switch (worldScriptStackTop->kind & ~0x3) {
        case 272:
            number = worldScriptStackTop->number;
            break;
        case 276:
            number = *(u8 *)((char *)worldScriptBanks[worldScriptStackTop->kind & 3] + (worldScriptStackTop->number >> 3)) >> (worldScriptStackTop->number & 7) & 1;
            break;
        case 280:
            number = *(u8 *)((char *)worldScriptBanks[worldScriptStackTop->kind & 3] + worldScriptStackTop->number);
            break;
        case 284:
            wordPlace = (s16 *)(worldScriptBanks[worldScriptStackTop->kind & 3] + worldScriptStackTop->number);
            if ((int)wordPlace & 1) {
                ReportWorldError(63);
            }
            number = *wordPlace;
        }
    } else {
        switch (worldScriptStackTop->number) {
        case 0:
            number = activeWorldEntity->x >> 13;
            break;
        case 1:
            number = activeWorldEntity->z >> 13;
            break;
        case 2:
            number = activeWorldEntity->x & 0x1fff;
            break;
        case 3:
            number = activeWorldEntity->z & 0x1fff;
            break;
        case 4:
            number = (u8)(activeWorldEntity->heading >> 4);
            break;
        case 5:
            number = GetWorldExitKind();
            break;
        case 6:
            number = GetWorldExitPlace();
            break;
        case 7:
            number = GetWorldMapOptions();
            break;
        case 8:
            number = GetPlayerEntityModel();
            break;
        case 15:
            number = activeWorldEntity->modelId;
            break;
        case 9:
            number = GetLastChocoboClass();
            break;
        case 10:
            number = HasFledLastBattle();
            break;
        case 11:
            number = GetSwampEntrySide();
            break;
        case 12:
            number = GetWorldChoice();
            break;
        case 13:
            number = activeWorldEntity->groundInfo >> 5 & 7;
            break;
        case 14:
            number = GetPartyLeaderModel();
            break;
        case 16:
            number = GetWorldRandom();
            break;
        case 17:
            number = partyJoinedModel[0];
            break;
        case 18:
            number = partyJoinedModelTwo;
            break;
        case 19:
            number = partyLeftModel[0];
            break;
        case 20:
            number = partyLeftModelTwo;
        }
    }
    return number;
}

/* WHAT IT DOES: Writes a value to the variable that the last entry of the stack names, and
 *      leaves the value on the stack.
 * HOW: Works for a bit, a byte or a word. A word must lie at an even address; else error 63 is
 *      reported.
 * Entry: the value.
 * Exit: nothing. */
/* @implements 0x0075AD3C ff7 StoreScriptValue */
void StoreScriptValue(int number)
{
    int bit;
    u8 *place;

    if ((u32)worldScriptStackTop-- <= (int)worldScriptStack) {
        ReportWorldError(62);
    }
    place = (u8 *)worldScriptBanks[worldScriptStackTop->kind & 3];
    switch (worldScriptStackTop->kind & ~0x3) {
    case 276:
        *(int *)&place += worldScriptStackTop->number >> 3;
        bit = worldScriptStackTop->number & 7;
        *place &= ~(1 << bit);
        *place |= (number != 0) << bit;
        break;
    case 280:
        place[worldScriptStackTop->number] = number;
        break;
    case 284:
        *(int *)&place += worldScriptStackTop->number;
        if ((int)place & 1) {
            ReportWorldError(63);
        }
        *(s16 *)place = number;
        break;
    default:
        ReportWorldError(64);
    }
    worldScriptStackTop->number = number;
    worldScriptStackTop->kind = 272;
    worldScriptStackTop++;
}

/* WHAT IT DOES: Puts a value or the name of a variable on the stack of the world scripts.
 * HOW: Code 256 empties the stack. For all others the code is the kind of the entry, and the
 *      next word of the script is its value.
 * Entry: the code.
 * Exit: nothing. */
/* @implements 0x0075AE7B ff7 PushScriptValue */
void PushScriptValue(u16 kind)
{
    if (kind == 256) {
        worldScriptStackTop = (WorldScriptValue *)worldScriptStack;
    } else {
        if (!worldScriptStackTop || !scriptedWorldEntity) {
            ReportWorldError(61);
        }
        worldScriptStackTop->kind = kind;
        worldScriptStackTop->number = worldScriptCode[scriptedWorldEntity->scriptPosition];
        scriptedWorldEntity->scriptPosition++;
        worldScriptStackTop++;
    }
}

/* WHAT IT DOES: Does a jump, a return or a call of a world script.
 * HOW: 512 jumps, 513 jumps when the value on the stack is 0, 515 returns. A return goes on
 *      with the script that was interrupted. When there is none, function 2 of the entity
 *      starts, or function 1 of all entities when the map is being left. From 516 on the code
 *      calls a function of the model whose number is on the stack; from 64 on that number means
 *      the entity itself.
 * Entry: the code.
 * Exit: 1 when the script is done for this frame, else 0. */
/* @implements 0x0075AF09 ff7 RunScriptJump */
int RunScriptJump(u16 code)
{
    ResumedScript *frame;
    int done;
    WorldEntity *entity;

    done = 0;
    switch (code) {
    case 512:
        code = worldScriptCode[scriptedWorldEntity->scriptPosition];
        scriptedWorldEntity->scriptPosition++;
        scriptedWorldEntity->scriptPosition = code;
        break;
    case 513:
        code = worldScriptCode[scriptedWorldEntity->scriptPosition];
        scriptedWorldEntity->scriptPosition++;
        if (!PopScriptValue()) {
            scriptedWorldEntity->scriptPosition = code;
        }
        break;
    case 515:
        if (scriptedWorldEntity->callDepth > 0) {
            scriptedWorldEntity->callDepth--;
            frame = (ResumedScript *)((int)scriptedWorldEntity + scriptedWorldEntity->callDepth * 4 + 44);
            scriptedWorldEntity->scriptPosition = frame->scriptPosition;
            scriptedWorldEntity->waitFrames = frame->waitFrames;
            scriptedWorldEntity->scriptLevel = frame->scriptLevel;
        } else {
            scriptedWorldEntity->scriptPosition = 0;
            scriptedWorldEntity->scriptLevel = 0;
            if (worldScriptsClosing) {
                if ((int)scriptedWorldEntity == (int)&worldSystemEntity) {
                    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
                        CallEntityScript(entity->modelId, 1);
                    }
                }
            } else if ((int)scriptedWorldEntity == (int)&worldSystemEntity) {
                CallWorldSystemScript(2);
            } else {
                CallEntityScript(scriptedWorldEntity->modelId, 2);
            }
            done = 1;
        }
        break;
    default:
        scriptedWorldEntity->calledModel = PopScriptValue();
        if (scriptedWorldEntity->calledModel < 64) {
            CallEntityScript(scriptedWorldEntity->calledModel, code - 516);
        } else {
            scriptedWorldEntity->calledModel = activeWorldEntity->modelId;
            CallCommonEntityScript(code - 516);
        }
        done = 1;
    }
    return done;
}

/* WHAT IT DOES: Does a command of a world script.
 * HOW: The values are on the stack, the last one on top. There are commands for entities,
 *      movement, the view, special places with their light and sky, sounds and music, messages,
 *      battles, fields, effects and the wild chocobo. A command that must wait steps back in
 *      the script, so that it is done again in the next frame. While the map is being left
 *      nothing waits. Walking, 774, moves the active entity once for each frame of the wait;
 *      only one such wait can end in a frame.
 * Entry: the code of the command.
 * Exit: above 0 when the script is done for this frame, else 0. */
/* @implements 0x0075B14C ff7 RunScriptCommand */
int RunScriptCommand(u16 code)
{
    int thePlace[4];
    s16 step[2];
    s16 stepZ;
    int curModel;
    int valueC;
    WorldEntity *theOldEntity;
    int second;
    int first;
    s16 corner[2];
    s16 size[2];

    if (!activeWorldEntity) {
        ReportWorldError(67);
    }
    switch (code) {
    case 768:
        curModel = PopScriptValue();
        if (!SelectEntityByModel(curModel)) {
            AddWorldEntity();
            SetActiveEntityModel(curModel);
            CallEntityScript(curModel, 0);
        }
        break;
    case 835:
        PushBoardedModel(activeWorldEntity->modelId);
        theOldEntity = activeWorldEntity;
        DetachWorldEntity(theOldEntity);
        curModel = PopScriptValue();
        if (!SelectEntityByModel(curModel)) {
            AddWorldEntity();
            SetActiveEntityModel(curModel);
        }
        activeWorldEntity->rider = theOldEntity;
        activeWorldEntity->flags |= 2;
        break;
    case 770:
        MakeActiveEntityPlayer();
        SetWorldWalkAngle(playerWorldEntity->heading);
        break;
    case 816:
        SelectEntityByModel(PopScriptValue());
        break;
    case 838:
        activeWorldEntity->modelId = PopScriptValue();
        break;
    case 775:
        SetWorldPlayerControl(PopScriptValue(), 3);
        break;
    case 822:
        activeWorldEntity->walkSpeed = PopScriptValue();
        activeWorldEntity->flags |= 0x40;
        break;
    case 771:
        activeWorldEntity->walkSpeed = PopScriptValue();
        activeWorldEntity->flags &= 0xbf;
        break;
    case 772:
        activeWorldEntity->heading = PopScriptValue() * 16 & 0xfff;
        activeWorldEntity->walkDirection = activeWorldEntity->heading;
        if (activeWorldEntity == playerWorldEntity) {
            SetWorldWalkAngle(activeWorldEntity->heading);
        }
        break;
    case 808:
        activeWorldEntity->walkDirection = PopScriptValue() * 16 & 0xfff;
        break;
    case 819:
        theOldEntity = activeWorldEntity;
        first = PopScriptValue() * 16;
        if (activeWorldEntity && SelectEntityByModel(PopScriptValue())) {
            theOldEntity->heading = GetAngleToWorldPoint((WorldProbe *)((int)theOldEntity + 12), (WorldPoint *)((int)activeWorldEntity + 12)) + first;
        }
        activeWorldEntity = theOldEntity;
        break;
    case 836:
        first = PopScriptValue();
        if (first >= 0 && first < 3) {
            *(Block16 *)((char *)notedWorldPlaces + first * 16) = *(Block16 *)((char *)activeWorldEntity + 12);
            notedWorldPlaces[first].y = 0;
        }
        break;
    case 837:
        first = PopScriptValue();
        if (first >= 0 && first < 3) {
            activeWorldEntity->heading = GetAngleToWorldPoint((WorldProbe *)((int)activeWorldEntity + 12), (WorldPoint *)(first * 16 + (int)&notedWorldPlaces[0].x));
            activeWorldEntity->walkDirection = activeWorldEntity->heading;
        }
        break;
    case 776:
        second = PopScriptValue();
        first = PopScriptValue();
        activeWorldEntity->x &= 0x1fff;
        activeWorldEntity->x |= first << 13;
        activeWorldEntity->z &= 0x1fff;
        activeWorldEntity->z |= second << 13;
        if (activeWorldEntity->x != activeWorldEntity->lastX || activeWorldEntity->z != activeWorldEntity->lastZ) {
            activeWorldEntity->flags |= 1;
        }
        break;
    case 777:
        second = PopScriptValue();
        first = PopScriptValue();
        activeWorldEntity->x &= ~0x1fff;
        activeWorldEntity->x |= first & 0x1fff;
        activeWorldEntity->z &= ~0x1fff;
        activeWorldEntity->z |= second & 0x1fff;
        if (activeWorldEntity->x != activeWorldEntity->lastX || activeWorldEntity->z != activeWorldEntity->lastZ) {
            activeWorldEntity->flags |= 1;
        }
        break;
    case 839:
        theOldEntity = activeWorldEntity;
        if (theOldEntity && SelectEntityByModel(PopScriptValue())) {
            *(Block16 *)((char *)theOldEntity + 12) = *(Block16 *)((char *)activeWorldEntity + 12);
            *(Block16 *)((char *)theOldEntity + 28) = *(Block16 *)((char *)activeWorldEntity + 28);
            theOldEntity->flags |= 1;
        }
        activeWorldEntity = theOldEntity;
        break;
    case 782:
        if (PopScriptValue()) {
            activeWorldEntity->flags &= 0xdf;
        } else {
            activeWorldEntity->flags |= 0x20;
        }
        activeWorldEntity->animation = PopScriptValue();
        activeWorldEntity->animationFrame = 0;
        break;
    case 851:
        PlacePlayerEntityAtRest((WorldPosition *)&scriptReturnX);
        break;
    case 778:
        activeWorldEntity->sinkSpeed = PopScriptValue();
        break;
    case 779:
        activeWorldEntity->heightOffset = PopScriptValue();
        break;
    case 826:
        activeWorldEntity->climbSpeed = PopScriptValue();
        activeWorldEntity->flags |= 0x80;
        break;
    case 847:
        activeWorldEntity->y = PopScriptValue();
        activeWorldEntity->flags |= 0x80;
        break;
    case 781:
        RestoreActiveEntityPosition();
        break;
    case 780:
        if (CanPlayerBoardActiveEntity()) {
            UpdateWorldBoarding(1);
        }
        break;
    case 794:
        RemoveActiveWorldEntity();
        break;
    case 824:
        activeWorldEntity->flags &= 0xf7;
        break;
    case 825:
        activeWorldEntity->flags |= 8;
        break;
    case 840:
        second = PopScriptValue();
        first = PopScriptValue();
        StartWorldFadeIn(first, second);
        break;
    case 827:
        second = PopScriptValue();
        first = PopScriptValue();
        StartWorldFadeOut(first, second);
        break;
    case 784:
        second = PopScriptValue();
        first = PopScriptValue();
        SelectWorldPoint(first, second);
        break;
    case 785:
        second = PopScriptValue();
        first = PopScriptValue();
        SetWorldPointMesh(first, second);
        break;
    case 786:
        second = PopScriptValue();
        first = PopScriptValue();
        SetWorldPointOffset(first, second);
        break;
    case 787:
        valueC = PopScriptValue();
        second = PopScriptValue();
        first = PopScriptValue();
        SetWorldPointLight(first, second, valueC);
        break;
    case 788:
        SetWorldPointRadius(PopScriptValue());
        SetWorldPointFadeRange(PopScriptValue());
        break;
    case 789:
        valueC = PopScriptValue();
        second = PopScriptValue();
        first = PopScriptValue();
        SetWorldPointSkyTop(first, second, valueC);
        break;
    case 790:
        valueC = PopScriptValue();
        second = PopScriptValue();
        first = PopScriptValue();
        SetWorldPointSkyBottom(first, second, valueC);
        break;
    case 796:
        SetWorldCameraMode(PopScriptValue());
        break;
    case 798:
        SetWorldViewAngleTarget(PopScriptValue() * 16);
        break;
    case 815:
        SetWorldViewAngle(PopScriptValue() * 16);
        break;
    case 799:
        SetWorldViewTurnSpeed(PopScriptValue());
        break;
    case 809:
        SetWorldViewPitchSpeed(PopScriptValue());
        break;
    case 810:
        SetWorldViewZoomSpeed(PopScriptValue());
        break;
    case 850:
        SetWorldShake(PopScriptValue());
        break;
    case 797:
        PlayWorldSound(PopScriptValue());
        break;
    case 800:
        StartMidgarZolom();
        break;
    case 791:
        SetWorldMusicChangeOn(1);
        PlayWorldMusic(4);
        StartWorldBattle(PopScriptValue());
        break;
    case 853:
        StartWorldCountdown(PopScriptValue());
        break;
    case 811:
        SetWorldEncountersOn(PopScriptValue());
        break;
    case 792:
        second = PopScriptValue();
        first = PopScriptValue();
        EnterFieldFromWorld(first * 256 | second);
        break;
    case 829:
        LeaveWorldForField(PopScriptValue());
        break;
    case 793:
        SetWorldMapOptions(PopScriptValue());
        break;
    case 773:
        scriptedWorldEntity->waitFrames = PopScriptValue();
        break;
    case 817:
        TryWorldDismount();
        break;
    case 828:
        StartSubmarineRise();
        break;
    case 821:
        ReleasePlayerRider();
        break;
    case 852:
        if (PopScriptValue()) {
            activeWorldEntity->flags &= 0xef;
        } else {
            activeWorldEntity->flags |= 0x10;
        }
        break;
    case 818:
        activeWorldEntity->flags |= 0x10;
        SetChocoboPathStep(3);
        break;
    case 823:
        AllowTinyBroncoFlight(PopScriptValue());
        break;
    case 843:
        first = PopScriptValue();
        SetWorldChocoboColour(first);
        SetWorldModelColour(19, first);
        break;
    case 844:
        SetWorldModelColour(13, PopScriptValue() + 5);
        break;
    case 801:
        if (activeWorldEntity) {
            SelectWorldPoint(PopScriptValue(), -1);
            GetActiveEntityPosition((int)thePlace);
            activeWorldEntity->facing = GetSelectedPointAngle((WorldProbe *)thePlace);
            activeWorldEntity->heading = activeWorldEntity->facing;
            activeWorldEntity->walkDirection = activeWorldEntity->heading;
            activeWorldEntity->turnOffset = 0;
        }
        break;
    case 841:
        SetWorldChangeStage(PopScriptValue());
        break;
    case 842:
        StartWorldEntityEffect(activeWorldEntity, PopScriptValue());
        break;
    case 845:
        valueC = PopScriptValue();
        second = PopScriptValue();
        first = PopScriptValue();
        if (activeWorldEntity) {
            SetWorldEffectTimer(first, activeWorldEntity->modelId, second, valueC);
        }
        break;
    case 846:
        StopWorldEffectTimer(PopScriptValue());
        break;
    case 848:
        SetMeteorShown(PopScriptValue());
        break;
    case 830:
        SetWorldMusicChangeOn(1);
        first = PopScriptValue();
        PlayWorldMusic(first);
        if (first) {
            SetWorldMusicChangeOn(0);
        }
        break;
    case 849:
        SetWorldMusicVolume(PopScriptValue());
        break;
    case 804:
        size[1] = PopScriptValue();
        size[0] = PopScriptValue();
        corner[1] = PopScriptValue();
        corner[0] = PopScriptValue();
        SetWorldMessageFrame((PsxShortVector *)corner);
        break;
    case 812:
        second = PopScriptValue();
        first = PopScriptValue();
        SetWorldMessageStyle(first, second);
        break;
    case 805:
        ShowWorldMessage(PopScriptValue());
        break;
    case 806:
        valueC = PopScriptValue();
        second = PopScriptValue();
        first = PopScriptValue();
        AskWorldChoice(first, second, valueC);
        break;
    case 807:
        if (GetWorldChoice() < 0 && !worldScriptsClosing) {
            activeWorldEntity->scriptPosition--;
            return 1;
        }
        break;
    case 813:
        if (!worldScriptsClosing) {
            first = CloseWorldMessage();
            activeWorldEntity->scriptPosition -= first;
            return first;
        }
        break;
    case 814:
        if (!worldScriptsClosing) {
            first = IsWorldMessageOpen();
            activeWorldEntity->scriptPosition -= first;
            return first;
        }
        break;
    case 820:
        if (!worldScriptsClosing) {
            theOldEntity = activeWorldEntity;
            SelectEntityByModel(scriptedWorldEntity->calledModel);
            first = activeWorldEntity->scriptLevel > 0;
            theOldEntity->scriptPosition -= first;
            activeWorldEntity = theOldEntity;
            return first;
        }
        break;
    case 831:
        RequestChocoboPath();
        break;
    case 833:
        if (!worldScriptsClosing) {
            first = !GetChocoboPathResult();
            scriptedWorldEntity->scriptPosition -= first;
            return first;
        }
        break;
    case 832:
        PlaceChocoboOnPath(PopScriptValue());
        break;
    case 834:
        if (!worldScriptsClosing) {
            first = IsChocoboWalking();
            scriptedWorldEntity->scriptPosition -= first;
            return first;
        }
        break;
    case 774:
        if (worldScriptStepDone) {
            scriptedWorldEntity->scriptPosition--;
            return 1;
        }
        scriptedWorldEntity->waitFrames--;
        if (scriptedWorldEntity->waitFrames) {
            scriptedWorldEntity->scriptPosition--;
        } else {
            worldScriptStepDone = 1;
        }
        step[1] = 0;
        step[0] = step[1];
        stepZ = activeWorldEntity->walkSpeed << (activeWorldEntity->flags & 0x40 ? 1 : 0) * 4;
        RotateWorldOffset((EffectScratchVector *)step, activeWorldEntity->walkDirection);
        MoveActiveEntity(step[0], stepZ);
        activeWorldEntity->heightOffset -= activeWorldEntity->sinkSpeed;
        activeWorldEntity->y += activeWorldEntity->climbSpeed;
        return scriptedWorldEntity->waitFrames > 0;
    }
    return 0;
}

/* WHAT IT DOES: Starts the script of the ground trigger the player stands on.
 * HOW: The player must be on the ground and seen; the submarine must be less than 500 above it.
 *      The script starts once when the trigger is reached. Trigger 7 also takes the player's
 *      step back, but not the submarine's.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075C111 ff7 CallTerrainScript */
void CallTerrainScript(void)
{
    int trigger;

    if (!worldScriptsClosing && (!(playerWorldEntity->flags & 8) && (IsPlayerModelInMask(0x2000) ? playerWorldEntity->y - playerWorldEntity->groundHeight < 500 : !(playerWorldEntity->flags & 0x80)))) {
        trigger = GetPlayerGroundTrigger();
        if (trigger >= 3) {
            if (activeGroundTrigger != trigger) {
                activeGroundTrigger = trigger;
                CallMeshScript(trigger - 3, 0);
            }
            if (trigger == 7 && !IsPlayerModelInMask(0x2000)) {
                RestorePlayerEntityPosition();
            }
        } else {
            activeGroundTrigger = 0;
        }
    }
}

/* WHAT IT DOES: Tells whether a world script is running.
 * HOW: Looks at the record without a model and then at the entities.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0075C1EF ff7 AreWorldScriptsRunning */
int AreWorldScriptsRunning(void)
{
    int isRunning;
    WorldEntity *entity;

    isRunning = 0;
    isRunning |= worldSystemScriptPosition ? 1 : 0;
    for (entity = worldEntityList; entity && !isRunning; entity = (WorldEntity *)entity->next) {
        isRunning |= entity->scriptPosition ? 1 : 0;
    }
    return isRunning;
}

/* WHAT IT DOES: Writes the places of the entities into the saved state.
 * HOW: Leaves out the hidden ones.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075C24E ff7 SaveWorldEntityPlaces */
void SaveWorldEntityPlaces(void)
{
    WorldEntity *entity;

    for (entity = worldEntityList; entity; entity = (WorldEntity *)entity->next) {
        if (!(entity->flags & 8)) {
            SaveWorldEntityPlace(entity);
        }
    }
}

/* WHAT IT DOES: Writes the place of an entity into the saved state.
 * HOW: Only models with an entry in the table are saved. Packs x, model and angle into one word
 *      and z and height into the other. The place of the last frame is taken, and the angle
 *      loses its lowest four bits.
 * Entry: the entity.
 * Exit: nothing. */
/* @implements 0x0075C28B ff7 SaveWorldEntityPlace */
void SaveWorldEntityPlace(WorldEntity *entity)
{
    SavedWorldPlaceOut *saved;

    if (savedPlaceOfModel[entity->modelId] < 6) {
        saved = (SavedWorldPlaceOut *)((int)savedWorldPlaces + savedPlaceOfModel[entity->modelId] * 8);
        saved->placeXModelAngle = entity->lastX & 0x7ffff | entity->modelId << 19 & 0xf80000 | entity->heading << 20 & ~0xffffff;
        saved->placeZHeight = entity->lastZ & 0x3ffff | entity->lastY << 18 & ~0x3ffff;
    }
}

/* WHAT IT DOES: Brings an entity to the place it was saved at.
 * HOW: Looks for its model in the six saved places. When it is not there nothing changes.
 * Entry: the entity with its model set.
 * Exit: nothing. */
/* @implements 0x0075C31A ff7 RestoreWorldEntityPlace */
void RestoreWorldEntityPlace(WorldEntity *entity)
{
    SavedWorldPlace *saved;

    for (saved = savedWorldPlaces; (u32)saved < (int)savedWorldPlaces + 48 && (saved->placeXModelAngle >> 19 & 0x1f) != entity->modelId; saved++) {
    }
    if ((u32)saved < (int)savedWorldPlaces + 48 && entity) {
        entity->lastX = saved->placeXModelAngle & 0x7ffff;
        entity->x = entity->lastX;
        entity->lastY = saved->placeZHeight >> 18;
        entity->y = entity->lastY;
        entity->lastZ = saved->placeZHeight & 0x3ffff;
        entity->z = entity->lastZ;
        entity->heading = saved->placeXModelAngle >> 20 & 0xff0;
        entity->facing = entity->heading;
        entity->walkDirection = entity->facing;
        entity->turnOffset = 0;
    }
}

/* WHAT IT DOES: Notes for the scripts which characters left the party and which joined.
 * HOW: The number of the model is that of the character plus 32. Up to two are noted each way.
 *      Cait Sith, character 6, always comes first.
 * Entry: the characters before and now, one bit for each.
 * Exit: nothing. */
/* @implements 0x0075C405 ff7 NotePartyChangeModels */
void NotePartyChangeModels(int oldParty, int newParty)
{
    u32 count;
    int character;
    u32 changed;
    int caitSithBit;

    partyJoinedModelTwo = 0;
    partyJoinedModel[0] = partyJoinedModelTwo;
    partyLeftModelTwo = 0;
    partyLeftModel[0] = partyLeftModelTwo;
    caitSithBit = 64;
    changed = oldParty & ~newParty;
    count = 0;
    if (changed & caitSithBit) {
        partyLeftModel[count] = 38;
        count++;
        changed &= ~caitSithBit;
    }
    for (character = 0; count < 2 && changed; character++, changed >>= 1) {
        if (changed & 1) {
            partyLeftModel[count] = character + 32;
            count++;
        }
    }
    changed = ~oldParty & newParty;
    count = 0;
    if (changed & caitSithBit) {
        partyJoinedModel[count] = 38;
        count++;
        changed &= ~caitSithBit;
    }
    for (character = 0; count < 2 && changed; character++, changed >>= 1) {
        if (changed & 1) {
            partyJoinedModel[count] = character + 32;
            count++;
        }
    }
}

/* WHAT IT DOES: Keeps the place a script can bring the player back to.
 * HOW: Copies 16 bytes. Command 851 puts the player there.
 * Entry: the place.
 * Exit: nothing. */
/* @implements 0x0075C558 ff7 SetScriptReturnPlace */
void SetScriptReturnPlace(int place)
{
    *(Block16 *)&scriptReturnX = *(Block16 *)place;
}

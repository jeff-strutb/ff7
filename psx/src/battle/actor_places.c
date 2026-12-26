/* Where the actors stand when a battle begins, and what each takes from the file of its model. */
#include "ff7.h"
#include "battle_rules.h"
#include "battle_picture.h"

/* The numbers of formations that turn the actors in another way. */
#define PREEMPTIVE 1
#define BACK_ATTACK 2

#define ROW_DEPTH 516
#define SCENE_WITHOUT_TURN 982
#define STAGE_WITH_ONE_TEXTURE 78

extern Place partyPlaces[][3];
extern Place pairPlaces[][2];
extern s16 partyTurns[][3];
extern s16 pairTurns[][2];
extern ModelFile *volatile frogModel;
extern u8 partyActorCount;

extern void LimitMovementsKeep(u8 member);

/*
 * @routine battle 800B45F0 MoveBackRowMembers
 * WHAT IT DOES: Moves the members of the back row away from the enemies.
 * HOW: Adds to the depth of a member's place in the table when it looks towards zero, otherwise takes from it.
 * Entry: nothing. Exit: nothing; the table of places itself is changed.
 */
void MoveBackRowMembers(void)
{
    s32 i;

    for (i = 0; i < PARTY; i++) {
        if (battleSetup.shownActors[i].backRow & 1) {
            if (!partyTurns[shownFormation][i]) {
                partyPlaces[shownFormation][i].z += ROW_DEPTH;
            } else {
                partyPlaces[shownFormation][i].z -= ROW_DEPTH;
            }
        }
    }
}

/*
 * @routine battle 800B46B4 TurnPartyAtStart
 * WHAT IT DOES: Turns the party the way it looks when the battle begins.
 * HOW: The turn comes from a table by formation. One formation and one battle begin with the party unturned.
 * Entry: nothing. Exit: nothing.
 */
void TurnPartyAtStart(void)
{
    s32 i;

    for (i = 0; i < PARTY; i++) {
        battleModels[i].homeFacing = partyTurns[shownFormation][i];
        if (shownFormation == BACK_ATTACK) {
            battleModels[i].root.turn.vy = 0;
        } else if (battleRequest.battleSceneNumber == SCENE_WITHOUT_TURN) {
            battleModels[i].homeFacing = battleModels[i].root.turn.vy = 0;
        } else {
            battleModels[i].root.turn.vy = partyTurns[shownFormation][i];
        }
        battleModels[i].root.turn.vx = battleModels[i].root.turn.vz = 0;
    }
}

/*
 * @routine battle 800B4794 PlacePartyActorsAtStart
 * WHAT IT DOES: Puts the party into place for the start of a battle.
 * HOW: Turns the offsets in the model files into addresses, for the frog and for each member. Then it takes the
 *      places from a table by formation: one table for a full party, another for two members; a single member
 *      stands in the middle. The back row is moved away from the enemies.
 * Entry: nothing. Exit: nothing.
 */
void PlacePartyActorsAtStart(void)
{
    ModelHeader *header;
    s32 i;
    s32 j;

    for (i = 0; i < PARTY; i++) {
        actorLooks[i].modelSlot = i;
    }
    frogModel->header += (s32)frogModel;
    header = (ModelHeader *)loadedModels[FROG]->header;
    for (j = 0; j < PARTY_SCRIPTS; j++) {
        header->scripts[j] += loadedModels[FROG]->header;
    }
    for (j = 0; j < 8; j++) {
        header->textures[j] += loadedModels[FROG]->header;
    }
    partyActorCount = 0;
    for (i = 0; i < PARTY; i++) {
        if (battleSetup.shownActors[i].character != -1) {
            partyActorCount++;
            loadedModels[i]->header += (s32)loadedModels[i];
        }
    }
    for (i = 0; i < PARTY; i++) {
        if (battleSetup.shownActors[i].character != -1) {
            header = (ModelHeader *)loadedModels[i]->header;
            for (j = 0; j < PARTY_SCRIPTS; j++) {
                header->scripts[j] += loadedModels[i]->header;
            }
            for (j = 0; j < 8; j++) {
                header->textures[j] += loadedModels[i]->header;
            }
            LimitMovementsKeep(i);
        }
    }
    LoadPlayerActorData(0);
    LoadPlayerActorData(1);
    LoadPlayerActorData(2);
    SetActorPicturePlace(0, 0);
    SetActorPicturePlace(1, 16);
    SetActorPicturePlace(2, 17);
    switch (partyActorCount) {
    case 1:
        MoveBackRowMembers();
        for (i = 0; i < PARTY; i++) {
            actorStartPlaces[i].x = 0;
            actorStartPlaces[i].y = partyPlaces[shownFormation][i].y;
            actorStartPlaces[i].z = partyPlaces[shownFormation][i].z;
        }
        TurnPartyAtStart();
        break;
    case 2:
        j = 0;
        for (i = 0; i < PARTY; i++) {
            if (battleSetup.shownActors[i].character != -1) {
                if (battleSetup.shownActors[i].backRow & 1) {
                    if (!pairTurns[shownFormation][j]) {
                        pairPlaces[shownFormation][j].z += ROW_DEPTH;
                    } else {
                        pairPlaces[shownFormation][j].z -= ROW_DEPTH;
                    }
                }
                j++;
            }
        }
        j = 0;
        for (i = 0; i < PARTY; i++) {
            if (battleSetup.shownActors[i].character != -1) {
                actorStartPlaces[i].x = pairPlaces[shownFormation][j].x;
                actorStartPlaces[i].y = pairPlaces[shownFormation][j].y;
                actorStartPlaces[i].z = pairPlaces[shownFormation][j].z;
                j++;
            }
        }
        j = 0;
        for (i = 0; i < PARTY; i++) {
            if (battleSetup.shownActors[i].character != -1) {
                battleModels[i].homeFacing = pairTurns[shownFormation][j];
                if (shownFormation == BACK_ATTACK) {
                    battleModels[i].root.turn.vy = 0;
                } else {
                    battleModels[i].root.turn.vy = pairTurns[shownFormation][j];
                }
                battleModels[i].root.turn.vz = 0;
                battleModels[i].root.turn.vx = 0;
                j++;
            }
        }
        break;
    default:
        MoveBackRowMembers();
        for (i = 0; i < PARTY; i++) {
            actorStartPlaces[i].x = partyPlaces[shownFormation][i].x;
            actorStartPlaces[i].y = partyPlaces[shownFormation][i].y;
            actorStartPlaces[i].z = partyPlaces[shownFormation][i].z;
        }
        TurnPartyAtStart();
    }
    for (i = 0; i < PARTY; i++) {
        actorIdleAnimations[i] = battleSetup.shownActors[i].idleAnimation;
    }
    for (i = 0; i < PARTY; i++) {
        battleModels[i].root.place.vx = actorStartPlaces[i].x;
        battleModels[i].root.place.vy = actorStartPlaces[i].y;
        battleModels[i].root.place.vz = actorStartPlaces[i].z;
    }
}

/*
 * @routine battle 800B4E30 LoadPlayerActorData
 * WHAT IT DOES: Gives a member of the party what the file of its model says: size, shadow, height, camera places.
 * HOW: Copies the values from the header of the model. The weapon is a model of its own that hangs on the body.
 * Entry: the actor. Exit: nothing.
 */
void LoadPlayerActorData(u8 actor)
{
    ModelHeader *header;
    s32 i;
    s32 j;

    if (battleSetup.shownActors[actor].character != -1) {
        i = actorLooks[actor].modelSlot;
        ResetActorMatrices(actor, loadedModels[i]->skeleton + (s32)loadedModels[i], 0);
        header = (ModelHeader *)loadedModels[i]->header;
        battleModels[actor].modelFlags = header->modelFlags;
        battleModels[actor].bodyRadius = header->bodyRadius;
        battleModels[actor].shadowScaleX = header->shadowScaleX;
        battleModels[actor].shadowScaleZ = header->shadowScaleZ;
        battleModels[actor].shadowOffsetZ = header->shadowOffsetZ;
        battleModels[actor].modelId = header->modelNumber;
        actorLooks[actor].height = header->height;
        actorLooks[actor].jumpHeight = header->jumpHeight;
        actorLooks[actor].countdownHeight = header->countdownHeight;
        actorLooks[actor].textureScroll = 0;
        actorLooks[actor].cameraLift = header->cameraLift;
        for (j = 0; j < 4; j++) {
            actorLooks[actor].cameraFactors[j] = header->cameraFactors[j];
        }
        for (j = 0; j < 6; j++) {
            actorLooks[actor].cameraPlaces[j] = header->cameraPlaces[j];
            actorLooks[actor].cameraTargets[j] = header->cameraTargets[j];
        }
        if (battleModels[actor].modelFlags & HAS_WEAPON) {
            SetMatrixParent(&battleModels[actor].root, &actorWeapons[actor].node);
            SetupWeaponSkeleton(&actorWeapons[actor].parts, partyWeaponModels[actor], actor);
        }
        for (i = 0; i < 16; i++) {
            battleModels[actor].effectParts[i] = header->effectParts[i];
        }
    }
}

/*
 * @routine battle 800B5138 PlaceEnemyActorsAtStart
 * WHAT IT DOES: Prepares the enemies for the start of a battle: their models, their places and their turns.
 * HOW: Turns the offsets in the model files into addresses and copies what the files say. The formation tells which
 *      way the enemies look; in the pincer kinds that depends on the side they stand on.
 * Entry: nothing. Exit: nothing; the places are only noted, the enemies are put there later.
 */
void PlaceEnemyActorsAtStart(void)
{
    ModelHeader *header;
    s32 i;
    s32 j;

    for (i = 4; i < formationShown.enemyCount + 4; i++) {
        actorLooks[i].modelSlot = 0;
    }
    for (i = 3; i < formationShown.kindCount + 3; i++) {
        loadedModels[i]->header += (s32)loadedModels[i];
    }
    for (i = 3; i < formationShown.kindCount + 3; i++) {
        header = (ModelHeader *)loadedModels[i]->header;
        for (j = 0; j < 8; j++) {
            header->textures[j] += loadedModels[i]->header;
        }
    }
    for (i = 3; i < formationShown.kindCount + 3; i++) {
        header = (ModelHeader *)loadedModels[i]->header;
        for (j = 0; j < ENEMY_SCRIPTS; j++) {
            header->scripts[j] += loadedModels[i]->header;
        }
    }
    for (i = 4; i < formationShown.enemyCount + 4; i++) {
        LoadEnemyActorData(i);
    }
    for (i = 4; i < formationShown.enemyCount + 4; i++) {
        actorIdleAnimations[i] = battleSetup.shownActors[i].idleAnimation;
        actorStartPlaces[i].x = formationShown.places[i - 4].x;
        actorStartPlaces[i].y = formationShown.places[i - 4].y;
        actorStartPlaces[i].z = formationShown.places[i - 4].z;
        battleModels[i].root.turn.vx = battleModels[i].root.turn.vz = 0;
        switch (shownFormation) {
        case PREEMPTIVE:
            battleModels[i].homeFacing = HALF_TURN;
            battleModels[i].root.turn.vy = 0;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
            if (actorStartPlaces[i].z < 0) {
                battleModels[i].homeFacing = battleModels[i].root.turn.vy = 0;
            } else {
                battleModels[i].homeFacing = battleModels[i].root.turn.vy = HALF_TURN;
            }
            break;
        case 2:
        case 4:
        default:
            if (actorStartPlaces[i].z < 0) {
                battleModels[i].homeFacing = battleModels[i].root.turn.vy = HALF_TURN;
            } else {
                battleModels[i].homeFacing = battleModels[i].root.turn.vy = 0;
            }
        }
    }
}

/*
 * @routine battle 800B54B8 LoadEnemyActorData
 * WHAT IT DOES: Gives an enemy what the file of its model says: size, shadow, height, camera places.
 * HOW: Copies the values from the header of the model; an enemy that is a frog takes the frog's. The low bits of the
 *      model's flags are the effect of its death. The weapon is the last part of the model file.
 * Entry: the actor. Exit: nothing.
 */
void LoadEnemyActorData(u8 actor)
{
    ModelHeader *header;
    s32 *file;
    s32 *end;
    s32 weapon;
    s32 i;
    s32 j;

    if (actorLooks[actor].modelSlot == FROG) {
        i = FROG;
    } else {
        i = formationShown.places[actor - 4].modelIndex;
    }
    ResetActorMatrices(actor, loadedModels[i]->skeleton + (s32)loadedModels[i], 1);
    header = (ModelHeader *)loadedModels[i]->header;
    battleModels[actor].modelFlags = header->modelFlags;
    battleModels[actor].bodyRadius = header->bodyRadius;
    battleModels[actor].shadowScaleX = header->shadowScaleX;
    battleModels[actor].shadowScaleZ = header->shadowScaleZ;
    battleModels[actor].shadowOffsetZ = header->shadowOffsetZ;
    battleModels[actor].red = battleModels[actor].green = battleModels[actor].blue = 0;
    battleModels[actor].modelId = loadedModelNumbers[i];
    if (header->modelNumber) {
        battleModels[actor].modelFlags |= 0x40;
    }
    actorLooks[actor].height = header->height;
    actorLooks[actor].jumpHeight = header->jumpHeight;
    actorLooks[actor].countdownHeight = header->height - 900;
    actorLooks[actor].textureScroll = 0;
    actorLooks[actor].cameraLift = header->cameraLift;
    for (j = 0; j < 4; j++) {
        actorLooks[actor].cameraFactors[j] = header->cameraFactors[j];
    }
    for (j = 0; j < 6; j++) {
        actorLooks[actor].cameraPlaces[j] = header->cameraPlaces[j];
        actorLooks[actor].cameraTargets[j] = header->cameraTargets[j];
    }
    battleSetup.shownActors[actor].deathEffect = battleModels[actor].modelFlags & 0x3F;
    if (battleModels[actor].modelFlags & HAS_WEAPON) {
        SetMatrixParent(&battleModels[actor].root, &actorWeapons[actor].node);
        file = (s32 *)loadedModels[i];
        end = &file[file[0]];
        weapon = end[-1];
        SetupWeaponSkeleton(&actorWeapons[actor].parts, (void *)(weapon + (s32)file), actor);
    }
    for (i = 0; i < 16; i++) {
        battleModels[actor].effectParts[i] = header->effectParts[i];
    }
}

/*
 * @routine battle 800B588C PutEnemiesAtPlaces
 * WHAT IT DOES: Puts the enemies in their places and gives each kind of enemy its part of the video memory.
 * HOW: The textures of a kind are set once, through the first enemy of that kind. The marks above an enemy hang on
 *      its root.
 * Entry: nothing. Exit: nothing.
 */
void PutEnemiesAtPlaces(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < formationShown.kindCount; i++) {
        for (j = 4; j < UNITS; j++) {
            if (battleModels[j].modelId == formationShown.modelNumbers[i]) {
                if (battleSetup.stage == STAGE_WITH_ONE_TEXTURE) {
                    SetActorPicturePlace(j, i + 19);
                } else {
                    SetActorPicturePlace(j, i + 18);
                }
                break;
            }
        }
    }
    battleModels[3].slotOffset = 576;
    if (battleSetup.stage == STAGE_WITH_ONE_TEXTURE) {
        battleModels[4].slotOffset = 0;
    } else {
        battleModels[4].slotOffset = 768;
    }
    battleModels[5].slotOffset = 960;
    battleModels[6].slotOffset = 1152;
    battleModels[7].slotOffset = 1344;
    battleModels[8].slotOffset = 1536;
    battleModels[9].slotOffset = 1728;
    for (i = 4; i < UNITS; i++) {
        SetMatrixParent(&battleModels[i].root, &battleModels[i].parts[MARKS]);
        battleModels[i].root.place.vx = actorStartPlaces[i].x;
        battleModels[i].root.place.vy = actorStartPlaces[i].y;
        battleModels[i].root.place.vz = actorStartPlaces[i].z;
    }
}

/*
 * @routine battle 800B5AAC ResetActorPlace
 * WHAT IT DOES: Puts an actor back at its start place in its normal size.
 * HOW: Clears its statuses and flags too and lets every part of its body stand at its usual height.
 * Entry: the actor. Exit: nothing.
 */
void ResetActorPlace(u8 actor)
{
    s32 i;

    battleModels[actor].root.place.vx = actorStartPlaces[actor].x;
    battleModels[actor].root.place.vy = actorStartPlaces[actor].y;
    battleModels[actor].root.place.vz = actorStartPlaces[actor].z;
    battleModels[actor].scale = FULL_SIZE;
    actorLooks[actor].scaleX = actorLooks[actor].scaleY = actorLooks[actor].scaleZ = FULL_SIZE;
    actorLooks[actor].flags = 0;
    actorLooks[actor].statuses = 0;
    for (i = 0; i < battleModels[actor].partCount; i++) {
        battleModels[actor].parts[i].place.vy = 0;
    }
}

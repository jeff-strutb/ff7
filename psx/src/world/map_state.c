/* The state of the world map in the saved game, why the map ends, and the party on it. */
#include "map_records.h"

/* A place in a field that the world map leads to. */
typedef struct {
    s16 x, y;
    s16 triangle;               /* 04 */
    s16 field;                  /* 06 */
    u8 direction;               /* 08 */
    u8 unk09[3];
} FieldEntry;

extern volatile s32 countdownTime[];
extern s32 world_exit_kind;
extern s32 world_exit_number;
extern s32 world_exit_battle;
extern s32 world_countdown_started;
extern FieldEntry worldFieldEntries[];

s32 GetWorldViewAngle(void);
void SetWorldViewAngle(s32 angle);
void SetWorldViewMode(s32 mode);
void SetWorldWalkAngle(s16 angle);
u8 *GetWorldMessageText(s16 number);
u16 GetWorldBridgeHold(void);
void SetWorldBridgeHold(s32 hold);
void ResetWorldEntities(s32 *places);
s32 GetActiveEntityFacing(void);
void SetPlayerEntityModel(u8 kind);
void PlaceActiveEntity(VECTOR *place);
void SaveWorldEntityPlaces(void);
void NotePartyChangeModels(s32 before, s32 now);
void SeedWorldRandom(s32 seed);
void ResetSnowfield(s32 marker);
s32 GetSnowMarker(void);
void SetRopeBridges(s32 bridges);
s32 GetRopeBridges(void);
u8 GetBoardedModel(void);
void SetFirstBoardedModel(u8 kind);
s32 IsPlayerRiding(void);
void BoardActiveEntity(void);
void SetWorldRadarMode(s16 mode);
s16 GetWorldRadarMode(void);

void StopWorldCountdown(void);
void MatchFieldParty(u8 *places, u8 *party, s32 tell);

/*
 * @routine world 800B717C GetWorldStoryStage
 * WHAT IT DOES: Turns the story's progress into the number of a stage of the world map.
 * HOW: 0 below 1000; 1 to 4 below 1580, by a bit of the saved variables and whether the progress is 1620 or more, which
 *      cannot be there; 5 to 8 from 1580 on, by another bit and that same limit.
 * Entry: nothing. Exit: 0 to 8.
 */
s32 GetWorldStoryStage(void)
{
    return savedGame.storyProgress < 1000 ? 0
           : savedGame.storyProgress < 1580 ? ((savedGame.partyFieldFlags & 1) | (savedGame.storyProgress >= 1620 ? 2 : 0)) + 1
           : ((savedGame.storyProgress >= 1620) | (savedGame.laterStoryFlags & 0x10 ? 2 : 0)) + 5;
}

/*
 * @routine world 800B7200 IsWorldThemeHeldBack
 * WHAT IT DOES: Says whether the story's progress is from 1000 to 1199.
 * HOW: Compares.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsWorldThemeHeldBack(void)
{
    return savedGame.storyProgress >= 1000 && savedGame.storyProgress < 1200;
}

/*
 * @routine world 800B7218 GetSavedWorldMapKind
 * WHAT IT DOES: Gives the kind of map from the saved state.
 * HOW: Reads the saved byte.
 * Entry: nothing. Exit: 0 the overworld, 2 under water, 3 the snowfield.
 */
s32 GetSavedWorldMapKind(void)
{
    return savedGame.mapKind;
}

/*
 * @routine world 800B7228 LoadWorldState
 * WHAT IT DOES: Puts entities, view and options back from the saved state.
 * HOW: Error 2 when the last 128 bytes do not add up to 0. The view's angle is only taken after a battle, after reason
 *      2, or at the first start. The three entities of the snowfield come back only after a battle and are
 *      forgotten otherwise.
 * Entry: where the reason stands why the map was left, and its number, each may be NULL; whether the menu locks are taken
 *        away and the snowfield is left alone. Exit: nothing.
 */
void LoadWorldState(s32 *reason, s32 *number, s32 skip)
{
    VECTOR place;
    s32 sum;
    s32 i;
    s32 mode;

    sum = 0;
    for (i = 896; i < 1024; i++) {
        sum += savedVars[i];
    }
    if (sum & 0xFF) {
        ReportWorldError(2);
    }
    if (reason) {
        world_exit_kind = *reason;
    } else {
        world_exit_kind = 0;
    }
    if (number) {
        world_exit_number = *number;
    } else {
        world_exit_number = 0;
    }
    mode = savedGame.view >> 12 & 3;
    SetWorldViewMode(mode >= 0 && mode < 3 ? mode : 0);
    if ((!world_exit_kind && !world_exit_number) || (world_exit_kind == 1 || world_exit_kind == 2)) {
        SetWorldViewAngle(savedGame.view & 0xFFF);
    }
    SetWorldRadarMode(savedGame.view >> 14 & 3);
    MatchFieldParty(savedGame.fieldParty, savedGame.party, 0);
    SeedWorldRandom(savedGame.playSeconds);
    SetRopeBridges(savedGame.ropeBridges);
    SetWorldBridgeHold(savedGame.bridgeHold);
    ResetWorldEntities(savedGame.entityPlaces);
    if (skip) {
        savedGame.menuLocks &= 0xFCFF;
    } else {
        ResetSnowfield(savedGame.snowMarker);
        if (world_exit_kind == 1) {
            for (i = 0; i < 3; i++) {
                if (savedGame.snowPlaces[i]) {
                    AddWorldEntity();
                    SetActiveEntityModel(i + 21);
                    place.vx = savedGame.snowPlaces[i] & 0xFFFF;
                    place.vy = 0;
                    place.vz = savedGame.snowPlaces[i] >> 16 & 0xFFFF;
                    PlaceActiveEntity(&place);
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                savedGame.snowPlaces[i] = 0;
            }
        }
    }
    StopWorldCountdown();
}

/*
 * @routine world 800B7480 SaveWorldState
 * WHAT IT DOES: Writes entities, view and options into the saved state.
 * HOW: The angle is only kept in the first way of looking or on the snowfield. A player in the airship who got in from
 *      a chocobo is saved as model 43. The last byte makes the sum of the last 128 bytes 0.
 * Entry: nothing. Exit: nothing.
 */
void SaveWorldState(void)
{
    VECTOR place;
    s32 sum;
    s32 i;

    if (!GetWorldViewMode() && GetWorldMapKind() != 3) {
        SetWorldViewAngle(0);
    }
    savedGame.view = (GetWorldViewAngle() & 0xFFF) | (GetWorldViewMode() << 12 & 0x3000) | (GetWorldRadarMode() << 14 & 0xC000);
    savedGame.riddenModel = GetPlayerEntityModel();
    if (savedGame.riddenModel == 3 && IsChocoboModel(GetBoardedModel())) {
        savedGame.riddenModel = 43;
    }
    SaveWorldEntityPlaces();
    savedGame.mapKind = GetWorldMapKind();
    savedGame.ropeBridges = GetRopeBridges();
    savedGame.bridgeHold = GetWorldBridgeHold();
    if (savedGame.mapKind == 3) {
        savedGame.snowMarker = GetSnowMarker();
        for (i = 0; i < 3; i++) {
            if (SelectEntityByModel(i + 21)) {
                GetActiveEntityPosition(&place);
                savedGame.snowPlaces[i] = (u16)place.vx | place.vz << 16;
            } else {
                savedGame.snowPlaces[i] = 0;
            }
        }
    }
    sum = 0;
    for (i = 896; i < 1023; i++) {
        sum += savedVars[i];
    }
    savedGame.checkByte = -sum;
}

/*
 * @routine world 800B7620 EndWorldMap
 * WHAT IT DOES: Gives the reason why the map ends and saves its state.
 * HOW: Writes the reason, its number and the battle where the caller wants them. Bit 29 of the battle says that a
 *      countdown was started on the map. Two of the menu's locks are set.
 * Entry: where the three go, each may be NULL. Exit: nothing.
 */
void EndWorldMap(s32 *reason, s32 *number, s32 *battle)
{
    if (reason) {
        *reason = world_exit_kind;
    }
    if (number) {
        *number = world_exit_number;
    }
    if (battle) {
        *battle = world_exit_battle | (world_countdown_started ? 0x20000000 : 0);
    }
    savedGame.menuLocks |= 0x300;
    SaveWorldState();
}

/*
 * @routine world 800B76A8 BoardSavedVehicle
 * WHAT IT DOES: Puts the player on the vehicle he was saved on.
 * HOW: Finds the entity and boards it. Model 43 stands for a chocobo in the airship: he boards the chocobo, 19, and then
 *      the airship, 3. The walking angle is taken from the vehicle.
 * Entry: nothing. Exit: nothing.
 */
void BoardSavedVehicle(void)
{
    if (savedGame.riddenModel >= 3) {
        if (savedGame.riddenModel < 43) {
            SelectEntityByModel(savedGame.riddenModel);
            BoardActiveEntity();
        } else {
            SelectEntityByModel(19);
            BoardActiveEntity();
            SelectEntityByModel(3);
            BoardActiveEntity();
        }
        SetWorldWalkAngle(GetActiveEntityFacing());
    }
}

/*
 * @routine world 800B7714 SetWorldFieldEntry
 * WHAT IT DOES: Ends the map with a place in a field, by its entry number.
 * HOW: The table has two rows for each entry; bit 0 of the number chooses. The row goes to the request the field reads.
 * Entry: the entry number times 256, with bit 0. Exit: reason 0 and the number.
 */
void SetWorldFieldEntry(s32 number)
{
    FieldEntry *entry;

    world_exit_kind = 0;
    world_exit_number = number;
    entry = &worldFieldEntries[(((number >> 8) - 1 << 1) & 0x1FE) | (number & 1)];
    field_state.requestValue = entry->field;
    field_state.entryX = entry->x;
    field_state.entryY = entry->y;
    field_state.entryTriangle = entry->triangle;
    field_state.entryDirection = entry->direction;
}

/*
 * @routine world 800B77A8 SetWorldBattle
 * WHAT IT DOES: Sets the battle the world map ends with.
 * HOW: Keeps the battle and reason 1. A battle against Yuffie also sets entry 33, where its field follows.
 * Entry: the battle's number; bit 30 marks the one against Yuffie. Exit: nothing.
 */
void SetWorldBattle(s32 battle)
{
    if (battle & 0x40000000) {
        SetWorldFieldEntry(0x2100);
    }
    world_exit_kind = 1;
    world_exit_battle = battle;
}

/*
 * @routine world 800B77F4 StartWorldCountdown
 * WHAT IT DOES: Starts the countdown.
 * HOW: Writes its time into the saved game and marks it as started, there and for EndWorldMap.
 * Entry: the time in seconds. Exit: nothing.
 */
void StartWorldCountdown(s32 seconds)
{
    countdownTime[0] = seconds;
    world_countdown_started = 1;
    savedGame.timerFlags = 1;
}

/*
 * @routine world 800B7820 StopWorldCountdown
 * WHAT IT DOES: Ends the countdown.
 * HOW: Clears both marks.
 * Entry: nothing. Exit: nothing.
 */
void StopWorldCountdown(void)
{
    world_countdown_started = 0;
    savedGame.timerFlags = 0;
}

/*
 * @routine world 800B7838 SetWorldExitKindTwo
 * WHAT IT DOES: Sets the reason why the map ends to 2.
 * HOW: Clears its number and the battle.
 * Entry: nothing. Exit: nothing.
 */
void SetWorldExitKindTwo(void)
{
    world_exit_kind = 2;
    world_exit_number = 0;
    world_exit_battle = 0;
}

/*
 * @routine world 800B785C GetWorldExitKind
 * WHAT IT DOES: Gives the reason why the map ends or was left.
 * HOW: Reads world_exit_kind.
 * Entry: nothing. Exit: 0 a field, 1 a battle, or 2.
 */
s32 GetWorldExitKind(void)
{
    return world_exit_kind;
}

/*
 * @routine world 800B786C GetWorldExitPlace
 * WHAT IT DOES: Gives the number that goes with the reason.
 * HOW: Reads world_exit_number.
 * Entry: nothing. Exit: the number.
 */
s32 GetWorldExitPlace(void)
{
    return world_exit_number;
}

/*
 * @routine world 800B787C MatchFieldParty
 * WHAT IT DOES: Brings the field's party up to that of the menu.
 * HOW: Makes a set of bits of each. Who has gone leaves his place empty, 255; who has come takes the first empty one.
 *      Those who stay keep their places.
 * Entry: the field's three places, the menu's three, whether the scripts are told what changed. Exit: nothing.
 */
void MatchFieldParty(u8 *places, u8 *party, s32 tell)
{
    s32 before;
    s32 now;
    u32 place;
    u32 i;
    u32 changed;

    before = 1 << places[0] | 1 << places[1] | 1 << places[2];
    now = 1 << party[0] | 1 << party[1] | 1 << party[2];
    if (tell) {
        NotePartyChangeModels(before, now);
    }
    changed = before & ~now;
    for (i = 0; i < 3; i++) {
        if (changed & 1 << places[i]) {
            places[i] = 255;
        }
    }
    changed = ~before & now;
    place = 0;
    for (i = place; changed; i++, changed >>= 1) {
        if (changed & 1) {
            while (place < 3 && places[place] != 255) {
                place++;
            }
            if (place >= 3) {
                break;
            }
            places[place] = i;
            place++;
        }
    }
}

/*
 * @routine world 800B79B8 GetPartyLeaderModel
 * WHAT IT DOES: Gives the model for the party's leader.
 * HOW: Tifa's when character 2 is in the party, else Cid's when character 8 is, else Cloud's. Cloud's too while a place
 *      holds 0, which is Cloud himself.
 * Entry: nothing. Exit: 0 Cloud, 1 Tifa, 2 Cid.
 */
s32 GetPartyLeaderModel(void)
{
    return savedGame.fieldParty[0] && savedGame.fieldParty[1] && savedGame.fieldParty[2]
           ? savedGame.fieldParty[0] != 2 && savedGame.fieldParty[1] != 2 && savedGame.fieldParty[2] != 2
             ? savedGame.fieldParty[0] != 8 && savedGame.fieldParty[1] != 8 && savedGame.fieldParty[2] != 8 ? 0 : 2
             : 1
           : 0;
}

/*
 * @routine world 800B7A40 UpdateWorldPartyAfterMenu
 * WHAT IT DOES: Changes the player's model when the menu changed the party.
 * HOW: Not under water. When the player rides something, the model that waits below is changed, else his own.
 * Entry: nothing. Exit: nothing.
 */
void UpdateWorldPartyAfterMenu(void)
{
    MatchFieldParty(savedGame.fieldParty, savedGame.party, GetWorldMapKind() != 2);
    if (GetWorldMapKind() != 2) {
        (IsPlayerRiding() ? SetFirstBoardedModel : SetPlayerEntityModel)(GetPartyLeaderModel());
    }
}

/*
 * @routine world 800B7AC0 SaveWorldPlaceName
 * WHAT IT DOES: Writes the name of the region into the saved state.
 * HOW: Copies one of the map's texts to bytes 872 to 895, up to and with the end mark 255.
 * Entry: the text's number. Exit: nothing.
 */
void SaveWorldPlaceName(s16 number)
{
    s32 at;
    u8 *text;

    text = GetWorldMessageText(number);
    at = 872;
    while (at < 896 && (savedVars[at++] = *text++) != 255) {
    }
}

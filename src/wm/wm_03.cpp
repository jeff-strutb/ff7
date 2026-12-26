#include "game.h"

/* WHAT IT DOES: Clears all variables of the scripts that are saved with the game.
 * HOW: Clears 1024 bytes. Nothing calls this routine.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075CD20 ff7 ClearSavedVars */
void ClearSavedVars(void)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        savedVars[i] = 0;
    }
}

/* WHAT IT DOES: Turns the story progress into the number of a stage of the world map.
 * HOW: Below 1000 it is stage 0. Below 1580 it is 1 or 2, by bit 0 of the party flags; a test
 *      for 1620 stands there as well, but it can not hold. Later it is 5 to 8: one more from
 *      1620 on and two more when bit 4 of a saved flag is set.
 * Entry: nothing.
 * Exit: the stage. */
/* @implements 0x0075CD4F ff7 GetWorldStoryStage */
int GetWorldStoryStage(void)
{
    return *(u16 *)savedVars < 1000 ? 0 : *(u16 *)savedVars < 0x62c ? (partyFieldFlags & 1 | (*(u16 *)savedVars >= 0x654) * 2) + 1 : (*(u16 *)savedVars >= 0x654 | (worldStoryFlags & 0x10 ? 1 : 0) * 2) + 5;
}

/* WHAT IT DOES: Tells whether the story is in the part in which the airship keeps the music of
 *      the map.
 * HOW: That is from progress 1000 to 1199.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0075CDE3 ff7 IsWorldThemeHeldBack */
int IsWorldThemeHeldBack(void)
{
    return *(u16 *)savedVars >= 1000 && *(u16 *)savedVars < 0x4b0;
}

/* WHAT IT DOES: Gives the kind of map from the saved state.
 * HOW: Reads one byte.
 * Entry: nothing.
 * Exit: 0 the overworld, 2 under water, 3 the snowfield. */
/* @implements 0x0075CE1E ff7 GetSavedWorldMapKind */
int GetSavedWorldMapKind(void)
{
    return savedMapKind;
}

/* WHAT IT DOES: Brings the world map back to the state in the save data.
 * HOW: Adds up the last 128 bytes of the saved variables and calls ReportWorldError with 2 when
 *      the low byte of the sum is not 0. Reads the two arguments, and takes the way of looking,
 *      the angle and the choice of the map picture from their bits; the angle only when the map
 *      goes on after a battle or the menu, or nothing else is asked for. Then starts the party,
 *      the random numbers, the bridges and the entities one after another. In the snowfield it
 *      puts back the three markers after a battle and clears them otherwise.
 * Entry: why the map ended last and the place it is entered from, as addresses that may be 0,
 *        and whether to skip the snowfield.
 * Exit: nothing; the lock bits of the menu are cleared outside the snowfield, and the countdown
 *        is stopped. */
/* @implements 0x0075CE2A ff7 LoadWorldState */
void LoadWorldState(int *exitKind, int *startPlace, int isNotSnowfield)
{
    int thisPlaceX;
    int thisPlaceY;
    int placeZ;
    int unused;
    int theI;
    int viewModeUsed;
    int sum;

    sum = 0;
    for (theI = 896; theI < 0x400; theI++) {
        sum += savedVars[theI];
    }
    if (sum & 0xff) {
        ReportWorldError(2);
    }
    worldExitKind = exitKind ? *exitKind : 0;
    worldExitPlace = startPlace ? *startPlace : 0;
    viewModeUsed = savedWorldView >> 12 & 3;
    SetWorldViewMode(viewModeUsed >= 0 && viewModeUsed < 3 ? viewModeUsed : 0);
    if ((!worldExitKind && !worldExitPlace) || (worldExitKind == 1 || worldExitKind == 2)) {
        SetWorldViewAngle(savedWorldView & 0xfff);
    }
    SetWorldRadarMode(savedWorldView >> 14 & 3);
    MatchFieldParty(&fieldParty[0], (MenuPartyMembers *)&partyMembers[0], 0);
    SeedWorldRandom(playSeconds);
    SetRopeBridges(savedRopeBridges);
    SetWorldBridgeHold(savedBridgeHold);
    ResetWorldEntities((SavedWorldPlace *)savedWorldPlaceData);
    if (isNotSnowfield) {
        *(u16 *)&savedMenuLocks &= 0xfcff;
    } else {
        ResetSnowfield(savedSnowMarkerNumber);
        if (worldExitKind == 1) {
            for (theI = 0; theI < 3; theI++) {
                if (savedSnowMarkers[theI]) {
                    AddWorldEntity();
                    SetActiveEntityModel(theI + 21);
                    thisPlaceX = savedSnowMarkers[theI] & 0xffff;
                    thisPlaceY = 0;
                    placeZ = savedSnowMarkers[theI] >> 16 & 0xffff;
                    PlaceActiveEntity((WorldPosition *)&thisPlaceX);
                }
            }
        } else {
            for (theI = 0; theI < 3; theI++) {
                savedSnowMarkers[theI] = 0;
            }
        }
    }
    StopWorldCountdown();
}

/* WHAT IT DOES: Writes entities, view and options into the saved state.
 * HOW: Packs angle, way of looking and map picture into one word. The vehicle is the player's
 *      model; 43 stands for the airship with a chocobo on board. In the snowfield the marker
 *      number and the places of the markers, models 21 to 23, are saved, too. The last byte
 *      makes the sum of the last 128 bytes 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D07B ff7 SaveWorldState */
void SaveWorldState(void)
{
    u16 place[4];
    int placeZ;
    int unused;
    int theI;
    int sum;

    if (!GetWorldViewMode() && GetWorldMapKind() != 3) {
        SetWorldViewAngle(0);
    }
    savedWorldView = GetWorldViewAngle() & 0xfff | GetWorldViewMode() << 12 & 0x3000 | GetWorldRadarMode() << 14 & 0xc000;
    savedVehicle = GetPlayerEntityModel();
    if (savedVehicle == 3 && IsChocoboModel(((int (*)())GetBoardedModel)())) {
        savedVehicle = 43;
    }
    SaveWorldEntityPlaces();
    savedMapKind = GetWorldMapKind();
    savedRopeBridges = GetRopeBridges();
    savedBridgeHold = GetWorldBridgeHold();
    if (savedMapKind == 3) {
        savedSnowMarkerNumber = GetSnowMarker();
        for (theI = 0; theI < 3; theI++) {
            if (SelectEntityByModel(theI + 21)) {
                GetActiveEntityPosition((int)place);
                savedSnowMarkers[theI] = place[0] | placeZ << 16;
            } else {
                savedSnowMarkers[theI] = 0;
            }
        }
    }
    sum = 0;
    for (theI = 896; theI < 0x3ff; theI++) {
        sum += savedVars[theI];
    }
    savedWorldChecksum = -sum;
}

/* WHAT IT DOES: Gives the reason why the map ends and saves its state.
 * HOW: Bit 29 of the battle is set when the countdown runs. Sets the lock bits 256 and 512 of
 *      the menu.
 * Entry: where the reason, the place and the battle go; each may be 0.
 * Exit: nothing. */
/* @implements 0x0075D1E9 ff7 EndWorldMap */
void EndWorldMap(int *exitKindOut, int *placeOut, int *battleOut)
{
    if (exitKindOut) {
        *exitKindOut = worldExitKind;
    }
    if (placeOut) {
        *placeOut = worldExitPlace;
    }
    if (battleOut) {
        *battleOut = worldExitBattle | (isWorldCountdownOn != 0) << 29;
    }
    savedMenuLocks |= 0x300;
    SaveWorldState();
}

/* WHAT IT DOES: Puts the player on the vehicle he was saved on.
 * HOW: Model numbers below 3 are the figures. Number 43 means the chocobo first and then the
 *      airship. The walking angle follows the entity.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D247 ff7 BoardSavedVehicle */
void BoardSavedVehicle(void)
{
    if (savedVehicle >= 3) {
        if (savedVehicle < 43) {
            SelectEntityByModel(savedVehicle);
            BoardActiveEntity();
        } else {
            SelectEntityByModel(19);
            BoardActiveEntity();
            SelectEntityByModel(3);
            BoardActiveEntity();
        }
        SetWorldWalkAngle(((int (*)())GetActiveEntityFacing)());
    }
}

/* WHAT IT DOES: Looks up the place in a field for an entry number of the table and makes it the
 *      end of the map.
 * HOW: The upper byte is the number of the place from 1 on; bit 0 picks one of its two entries.
 * Entry: the entry number.
 * Exit: the field, the place, the triangle and the direction the player enters with are set. */
/* @implements 0x0075D2A9 ff7 SetWorldFieldEntry */
void SetWorldFieldEntry(int entryNumber)
{
    WorldFieldEntry *entry;

    worldExitKind = 0;
    worldExitPlace = entryNumber;
    entry = (WorldFieldEntry *)(((entryNumber >> 8) * 2 + (-2) & 0x1fe | entryNumber & 1) * 12 + (int)worldFieldEntries);
    fieldRequestValue = entry->fieldId;
    entryX = entry->entryX;
    entryY = entry->entryY;
    entryTriangle = entry->triangle;
    entryDirection = entry->direction;
}

/* WHAT IT DOES: Sets the battle the world map ends with.
 * HOW: A battle against Yuffie, bit 30, first sets entry 0x2100, the field that follows.
 * Entry: the battle number with its flags.
 * Exit: nothing. */
/* @implements 0x0075D32C ff7 SetWorldBattle */
void SetWorldBattle(int battle)
{
    if (battle & 0x40000000) {
        SetWorldFieldEntry(0x2100);
    }
    worldExitKind = 1;
    worldExitBattle = battle;
}

/* WHAT IT DOES: Starts the countdown.
 * HOW: Sets the time, and the flag that is handed on with the battle.
 * Entry: the time in seconds.
 * Exit: nothing. */
/* @implements 0x0075D35D ff7 StartWorldCountdown */
void StartWorldCountdown(int seconds)
{
    countdownTime = seconds;
    isWorldCountdownOn = 1;
    savedTimerFlags = 1;
}

/* WHAT IT DOES: Stops the countdown.
 * HOW: Clears both flags; the time stays.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D37B ff7 StopWorldCountdown */
void StopWorldCountdown(void)
{
    isWorldCountdownOn = 0;
    savedTimerFlags = 0;
}

/* WHAT IT DOES: Sets the end reason to 2; the program then goes on to the ending.
 * HOW: Clears the place and the battle.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D391 ff7 SetWorldExitKindTwo */
void SetWorldExitKindTwo(void)
{
    worldExitKind = 2;
    worldExitPlace = 0;
    worldExitBattle = 0;
}

/* WHAT IT DOES: Gives the reason why the map ends or ended last.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 0 field, 1 battle, 2 ending. */
/* @implements 0x0075D3B4 ff7 GetWorldExitKind */
int GetWorldExitKind(void)
{
    return worldExitKind;
}

/* WHAT IT DOES: Gives the number of the place the map leads to or was entered from.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: the entry number. */
/* @implements 0x0075D3BE ff7 GetWorldExitPlace */
int GetWorldExitPlace(void)
{
    return worldExitPlace;
}

/* WHAT IT DOES: Changes the party of the field to the one of the menu, and keeps the places of
 *      those who stay.
 * HOW: Compares both as one bit for each character. Those who left leave an empty place, 255;
 *      those who joined take the empty places from the front, in the order of their numbers.
 * Entry: the party of the field, the party of the menu, and whether the scripts are told who
 *        left and joined.
 * Exit: nothing. */
/* @implements 0x0075D3C8 ff7 MatchFieldParty */
void MatchFieldParty(u8 *fieldMembers, MenuPartyMembers *menuMembers, int isNoted)
{
    int oldMembers;
    int newMembers;
    u32 slot;
    u32 ownI;
    u32 changed;

    oldMembers = 1 << *fieldMembers | 1 << fieldMembers[1] | 1 << fieldMembers[2];
    newMembers = 1 << menuMembers->first | 1 << menuMembers->second | 1 << menuMembers->third;
    if (isNoted) {
        NotePartyChangeModels(oldMembers, newMembers);
    }
    changed = oldMembers & ~newMembers;
    for (ownI = 0; ownI < 3; ownI++) {
        if (changed & 1 << fieldMembers[ownI]) {
            fieldMembers[ownI] = 255;
        }
    }
    changed = ~oldMembers & newMembers;
    slot = 0;
    for (ownI = slot; changed; ownI++, changed >>= 1) {
        if (changed & 1) {
            while (slot < 3 && fieldMembers[slot] != 255) {
                slot++;
            }
            if (slot >= 3) {
                break;
            }
            fieldMembers[slot] = ownI;
            slot++;
        }
    }
}

/* WHAT IT DOES: Gives the model for the party's leader: 0 Cloud, 1 Tifa, 2 Cid.
 * HOW: Cloud when he is in the party, else Tifa, else Cid. When none of the three is there it
 *      is Cloud.
 * Entry: nothing.
 * Exit: the model number. */
/* @implements 0x0075D51E ff7 GetPartyLeaderModel */
int GetPartyLeaderModel(void)
{
    int leader;
    int model;
    int lastLeader;

    if (fieldParty[0] && (savedPartySecond && fieldPartyThird)) {
        if (fieldParty[0] != 2 && (savedPartySecond != 2 && fieldPartyThird != 2)) {
            if (fieldParty[0] != 8 && (savedPartySecond != 8 && fieldPartyThird != 8)) {
                lastLeader = 0;
            } else {
                lastLeader = 2;
            }
            model = lastLeader;
        } else {
            model = 1;
        }
        leader = model;
    } else {
        leader = 0;
    }
    return leader;
}

/* WHAT IT DOES: Changes the player's model when the menu changed the party.
 * HOW: While the player rides something only the remembered figure is changed. Under water the
 *      figure is not seen, so nothing is changed there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D5CC ff7 UpdateWorldPartyAfterMenu */
void UpdateWorldPartyAfterMenu(void)
{
    int setModel;

    MatchFieldParty(&fieldParty[0], (MenuPartyMembers *)&partyMembers[0], GetWorldMapKind() != 2);
    if (GetWorldMapKind() != 2) {
        if (IsPlayerRiding()) {
            setModel = (int)SetFirstBoardedModel;
        } else {
            setModel = (int)SetPlayerEntityModel;
        }
        ((int (*)(int))setModel)(GetPartyLeaderModel());
    }
}

/* WHAT IT DOES: Writes the name of the region into the saved state.
 * HOW: Copies bytes of one of the map's texts to places 872 to 895 of the saved variables, up
 *      to and with the end mark 255.
 * Entry: the number of the text.
 * Exit: nothing. */
/* @implements 0x0075D623 ff7 SaveWorldPlaceName */
void SaveWorldPlaceName(s16 textNumber)
{
    int at;
    u8 *letter;

    letter = GetWorldMessageText(textNumber);
    at = 872;
    while (at < 896 && (savedVars[at++] = *letter++) != 255) {
    }
}

/* WHAT IT DOES: Remembers the class of the wild chocobo met last.
 * HOW: Writes one byte of the saved state.
 * Entry: the class.
 * Exit: nothing. */
/* @implements 0x0075D682 ff7 SetLastChocoboClass */
void SetLastChocoboClass(int chocoboClass)
{
    savedChocoboClass = chocoboClass;
}

/* WHAT IT DOES: Gives the class of the wild chocobo met last.
 * HOW: Reads one byte of the saved state.
 * Entry: nothing.
 * Exit: the class. */
/* @implements 0x0075D68F ff7 GetLastChocoboClass */
int GetLastChocoboClass(void)
{
    return savedChocoboClass;
}

/* WHAT IT DOES: Tells whether the party ran away from the last battle.
 * HOW: Reads bit 3 of the flags the battle left.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0075D69B ff7 HasFledLastBattle */
int HasFledLastBattle(void)
{
    return battleExitFlags & 8 ? 1 : 0;
}

/* WHAT IT DOES: Clears the counter that leads to a battle.
 * HOW: Clears the danger, then keeps battles away for some time.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D6B1 ff7 ResetWorldEncounters */
void ResetWorldEncounters(void)
{
    worldEncounterDanger = 0;
    DelayWorldEncounters();
}

/* WHAT IT DOES: Keeps battles away for some time.
 * HOW: Sets the count of moving frames to -140.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D6C5 ff7 DelayWorldEncounters */
void DelayWorldEncounters(void)
{
    worldEncounterFrames = -140;
}

/* WHAT IT DOES: Keeps battles away for a short time after the player got off something.
 * HOW: Sets the count of moving frames to -30.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D6D4 ff7 DelayEncountersShortly */
void DelayEncountersShortly(void)
{
    worldEncounterFrames = -30;
}

/* WHAT IT DOES: Switches battles on the map on or off.
 * HOW: A script or the start of the map sets it.
 * Entry: 1 for on, 0 for off.
 * Exit: nothing. */
/* @implements 0x0075D6E3 ff7 SetWorldEncountersOn */
void SetWorldEncountersOn(int isOn)
{
    areWorldEncountersOn = isOn;
}

/* WHAT IT DOES: Counts the player's steps and starts a battle by chance.
 * HOW: Works only on foot or in the buggy, while the player may move, not under water and not
 *      while the wild chocobo is on its way. Only moving frames count, and only on ground
 *      without a trigger. At 8 and 16 the Cat's Bell heals; after 16 the count starts again and
 *      a battle is drawn. The player goes back to the last place before it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075D6F0 ff7 UpdateWorldEncounters */
void UpdateWorldEncounters(void)
{
    int thisLastPlace[2];
    int curLastZ;
    int notUsed;
    int theTrigger;
    int battle;
    int curMapKind;
    int placeUsed[2];
    int placeZ;
    int unused;

    curMapKind = GetWorldMapKind();
    if (!encountersOff && (curMapKind != 2 && (!IsChocoboWalking() && HasWorldPlayerControl()))) {
        theTrigger = GetPlayerGroundTrigger();
        GetPlayerEntityPosition((int)placeUsed);
        GetPlayerEntityLastPosition((int)thisLastPlace);
        if (IsPlayerModelInMask(71) && areWorldEncountersOn) {
            if (!theTrigger && (placeUsed[0] != thisLastPlace[0] || placeZ != curLastZ)) {
                if (worldEncounterFrames == 8 || worldEncounterFrames == 16) {
                    HealCatsBellWearers();
                }
                if (worldEncounterFrames++ >= 16) {
                    worldEncounterFrames = 0;
                    battle = ChooseWorldBattle();
                    if (battle != -1) {
                        PlacePlayerEntity((WorldPosition *)thisLastPlace);
                        StartWorldBattle(battle);
                    }
                }
            }
        } else {
            worldEncounterFrames = 0;
        }
    }
}

/* WHAT IT DOES: Draws whether a battle comes and which one.
 * HOW: The region and the kind of ground pick the entry of the table; a kind that the region
 *      does not list counts as the first of its four. The danger grows with the rate of battles
 *      and is compared with a random number. In forest and jungle Yuffie may come instead: her
 *      battle depends on Cloud's level, and in the jungle it is the next number. On chocobo
 *      tracks with a lure a chocobo battle is tried. Then the chance of a first strike is
 *      drawn. Without one a back attack, a side attack and a pincer attack are tried in turn.
 *      When there is still no battle one of the six normal ones is drawn, a second time when it
 *      is the same as last time. Each battle word holds its number in 10 bits and its chance in
 *      the upper 6. Starts the battle music, another piece for a chocobo.
 * Entry: nothing.
 * Exit: -1 for no battle, else the number with bit 31 for a first strike and bit 30 for Yuffie. */
/* @implements 0x0075D7F1 ff7 ChooseWorldBattle */
int ChooseWorldBattle(void)
{
    int tries;
    int theEntry;
    int levelRow;
    int theLevel;
    int battle;
    int yuffie;
    int terrain;
    int regionHeld;
    int myChocobo;
    int chance;
    int ownRarity;
    int roll;
    int isFirstStrikeNow;
    WorldEncounterSet *tableHeld;

    isFirstStrikeNow = 0;
    myChocobo = 0;
    yuffie = 0;
    battle = -1;
    terrain = GetPlayerTerrain();
    regionHeld = GetPlayerRegion();
    if (GetEncounterRate()) {
        if (regionHeld < 0) {
            regionHeld = 0;
        } else if (regionHeld > 15) {
            regionHeld = 15;
        }
        if (terrain == 16) {
            terrain = 0;
        }
        if (terrain == 24) {
            terrain = 8;
        }
        if (regionTerrains[regionHeld].terrainA == terrain) {
            terrain = 0;
        } else if (regionTerrains[regionHeld].terrainB == terrain) {
            terrain = 1;
        } else if (regionTerrains[regionHeld].terrainC == terrain) {
            terrain = 2;
        } else if (regionTerrains[regionHeld].terrainD == terrain) {
            terrain = 3;
        } else {
            terrain = 0;
        }
        tableHeld = (WorldEncounterSet *)((int)worldEncounterTable + regionHeld * 128 + terrain * 32);
        ownRarity = (u8)(tableHeld->activeAndRarity >> 8);
        worldEncounterDanger += ownRarity ? GetEncounterRate() * 0x400 / ownRarity : 0x7fff;
        if (GetWorldRandom() < worldEncounterDanger >> 8 && tableHeld->activeAndRarity & 1) {
            if (GetWorldRandom() < yuffieChances[regionHeld] && ((GetPlayerTerrain() == 1 || GetPlayerTerrain() == 25) && CanMeetYuffie())) {
                theLevel = GetCloudLevel(0);
                for (levelRow = 0; levelRow < 8 && theLevel > yuffieEncounters[levelRow].level; levelRow++) {
                }
                if (levelRow >= 8) {
                    levelRow = 7;
                }
                battle = (yuffieEncounters[levelRow].battle & 0x3ff) + (GetPlayerTerrain() == 25);
                yuffie = 1;
            } else {
                worldEncounterDanger = 0;
                if (IsPlayerOnChocoboTracks() && (GetChocoboLure() && IsPlayerModelInMask(7))) {
                    roll = (GetWorldRandom() << 12) / GetChocoboLure();
                    chance = tableHeld->chocoboA;
                    if (chance > roll) {
                        battle = tableHeld->chocoboA & 0x3ff;
                    } else {
                        chance += tableHeld->chocoboB;
                        if (chance > roll) {
                            battle = tableHeld->chocoboB & 0x3ff;
                        } else {
                            chance += tableHeld->chocoboC;
                            if (chance > roll) {
                                battle = tableHeld->chocoboC & 0x3ff;
                            } else {
                                chance += tableHeld->chocoboD;
                                if (chance > roll) {
                                    battle = tableHeld->chocoboD & 0x3ff;
                                }
                            }
                        }
                    }
                    for (theEntry = 0; theEntry < 32 && chocoboClasses[theEntry].battle != battle; theEntry++) {
                    }
                    if (theEntry < 32) {
                        SetLastChocoboClass(chocoboClasses[theEntry].chocoboClass);
                    }
                    myChocobo = battle != -1;
                }
                isFirstStrikeNow = GetWorldRandom() < GetFirstStrikeChance();
                if (!isFirstStrikeNow) {
                    if (AreBackAttacksOn() && battle < 0) {
                        roll = GetWorldRandom() << HasBackAttackGuard() + 8;
                        chance = tableHeld->backAttackA;
                        if (chance > roll) {
                            battle = tableHeld->backAttackA & 0x3ff;
                        } else {
                            chance += tableHeld->backAttackB;
                            if (chance > roll) {
                                battle = tableHeld->backAttackB & 0x3ff;
                            }
                        }
                    }
                    if (CanPartySurround() && battle < 0) {
                        roll = GetWorldRandom() * 256;
                        chance = tableHeld->sideAttack;
                        if (chance > roll) {
                            battle = tableHeld->sideAttack & 0x3ff;
                        }
                    }
                    if (ArePincerAttacksOn() && battle < 0) {
                        roll = GetWorldRandom() << HasBackAttackGuard() + 8;
                        chance = tableHeld->pincerAttack;
                        if (chance > roll) {
                            battle = tableHeld->pincerAttack & 0x3ff;
                        }
                    }
                }
                if (battle < 0) {
                    tries = 0;
                    do {
                        roll = GetWorldRandom() * 256;
                        chance = tableHeld->normalA;
                        if (chance > roll) {
                            battle = tableHeld->normalA & 0x3ff;
                        } else {
                            chance += tableHeld->normalB;
                            if (chance > roll) {
                                battle = tableHeld->normalB & 0x3ff;
                            } else {
                                chance += tableHeld->normalC;
                                if (chance > roll) {
                                    battle = tableHeld->normalC & 0x3ff;
                                } else {
                                    chance += tableHeld->normalD;
                                    if (chance > roll) {
                                        battle = tableHeld->normalD & 0x3ff;
                                    } else {
                                        chance += tableHeld->normalE;
                                        if (chance > roll) {
                                            battle = tableHeld->normalE & 0x3ff;
                                        } else {
                                            chance += tableHeld->normalF;
                                            if (chance > roll) {
                                                battle = tableHeld->normalF & 0x3ff;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } while (tries++ < 1 && battle == lastWorldBattle);
                }
            }
        }
    }
    if (battle != -1) {
        lastWorldBattle = battle;
        SetWorldMusicChangeOn(1);
        PlayWorldMusic((myChocobo != 0) + 4);
    }
    return battle | isFirstStrikeNow << 31 | yuffie << 30;
}

/* WHAT IT DOES: Gives the rate of battles.
 * HOW: Doubles the party's value when it is above the normal 16.
 * Entry: nothing.
 * Exit: the rate; 0 for no battles. */
/* @implements 0x0075DE05 ff7 GetEncounterRate */
int GetEncounterRate(void)
{
    return encounterRate * ((encounterRate > 16) + 1);
}

/* WHAT IT DOES: Gives the chance of a first strike, out of 256.
 * HOW: Doubles the party's value when it is above the normal 16.
 * Entry: nothing.
 * Exit: the chance. */
/* @implements 0x0075DE27 ff7 GetFirstStrikeChance */
int GetFirstStrikeChance(void)
{
    int chance;

    chance = preemptiveRate & 0x7f;
    return chance * ((chance > 16) + 1);
}

/* WHAT IT DOES: Tells whether the party is guarded against attacks from behind.
 * HOW: Reads bit 7 of the preemptive rate. It halves the chance of back attacks and pincer
 *      attacks.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0075DE4E ff7 HasBackAttackGuard */
int HasBackAttackGuard(void)
{
    return preemptiveRate & 0x80 ? 1 : 0;
}

/* WHAT IT DOES: Gives the chance added to meet chocobos.
 * HOW: Reads the party's value.
 * Entry: nothing.
 * Exit: 0 without a lure. */
/* @implements 0x0075DE65 ff7 GetChocoboLure */
int GetChocoboLure(void)
{
    return chocoboRate;
}

/* WHAT IT DOES: Tells whether Yuffie can still be met in the forests.
 * HOW: Reads bit 0 of a saved variable.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0075DE71 ff7 CanMeetYuffie */
int CanMeetYuffie(void)
{
    return yuffieMeetingFlags & 1;
}

/* WHAT IT DOES: Tells whether back attacks may come.
 * HOW: Always 1.
 * Entry: nothing.
 * Exit: 1. */
/* @implements 0x0075DE80 ff7 AreBackAttacksOn */
int AreBackAttacksOn(void)
{
    return 1;
}

/* WHAT IT DOES: Tells whether the party is large enough for a side attack, in which it stands
 *      on both sides of the enemies.
 * HOW: Counts the places that are not empty; there must be two.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0075DE8A ff7 CanPartySurround */
int CanPartySurround(void)
{
    int i;
    int count;

    count = 0;
    for (i = 0; i < 3; i++) {
        count += partyMembers[i] != 255;
    }
    return count > 1;
}

/* WHAT IT DOES: Tells whether pincer attacks may come.
 * HOW: Always 1.
 * Entry: nothing.
 * Exit: 1. */
/* @implements 0x0075DEDC ff7 ArePincerAttacksOn */
int ArePincerAttacksOn(void)
{
    return 1;
}

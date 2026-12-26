#include "game.h"

/* WHAT IT DOES: Clears what the player is getting on or off.
 * HOW: Empties the stack of the models he came from.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075C590 ff7 ResetWorldBoarding */
void ResetWorldBoarding(void)
{
    worldDismountStep = 0;
    boardingWaitFrames = 0;
    boardedModelsTop = (BoardedModel *)&boardedModels;
    isTinyBroncoFlightAllowed = 0;
    cancelHeldFrames = 0;
}

/* WHAT IT DOES: Takes back the player's last step and moves him to a place beside what he
 *      rides, to see whether he can stand there.
 * HOW: From the Tiny Bronco and the submarine he goes ahead by the given distance, or else by
 *      100 in the air and 800 on the water. From all others he goes 300 to the side. The ground
 *      search that follows keeps the step or takes it back.
 * Entry: the distance for the two vehicles, or 0 for the usual one.
 * Exit: nothing. */
/* @implements 0x0075C5C7 ff7 StepOffVehicle */
void StepOffVehicle(int distanceAhead)
{
    s16 step[2];
    s16 distance;

    RestorePlayerEntityPosition();
    SelectPlayerEntity();
    step[1] = 0;
    step[0] = step[1];
    switch (GetPlayerEntityModel()) {
    case 5:
    case 13:
        distance = distanceAhead ? distanceAhead : HasPlayerEntityFreeHeight() ? 100 : 800;
        RotateWorldOffset((EffectScratchVector *)step, ((int (*)())GetPlayerEntityFacing)());
        break;
    default:
        distance = 300;
        RotateWorldOffset((EffectScratchVector *)step, GetPlayerEntityFacing() + 0x400);
    }
    MoveActiveEntity(step[0], distance);
}

/* WHAT IT DOES: Remembers the model the player had before he got on something.
 * HOW: Puts it on a stack of eight bytes; nothing happens when that is full.
 * Entry: the model number.
 * Exit: nothing. */
/* @implements 0x0075C672 ff7 PushBoardedModel */
void PushBoardedModel(u8 model)
{
    if ((u32)boardedModelsTop < (int)&boardedModelsTop) {
        boardedModelsTop->model = model;
        (*(int *)&boardedModelsTop)++;
    }
}

/* WHAT IT DOES: Takes the last remembered model off the stack.
 * HOW: Gives 0 when the stack is empty.
 * Entry: nothing.
 * Exit: the model number. */
/* @implements 0x0075C69C ff7 PopBoardedModel */
u8 PopBoardedModel(void)
{
    return (u32)boardedModelsTop > (int)&boardedModels ? ((*(int *)&boardedModelsTop)--, boardedModelsTop->model) : 0;
}

/* WHAT IT DOES: Gives the last remembered model and leaves it on the stack.
 * HOW: Gives 0 when the stack is empty.
 * Entry: nothing.
 * Exit: the model number. */
/* @implements 0x0075C6D6 ff7 GetBoardedModel */
u8 GetBoardedModel(void)
{
    return (u32)boardedModelsTop > (int)&boardedModels ? *(u8 *)((char *)boardedModelsTop - 1) : 0;
}

/* WHAT IT DOES: Changes the first remembered model, the player's own figure.
 * HOW: Used when the party's leader changes while the player rides something.
 * Entry: the model number.
 * Exit: nothing. */
/* @implements 0x0075C703 ff7 SetFirstBoardedModel */
void SetFirstBoardedModel(u8 model)
{
    boardedModels = model;
}

/* WHAT IT DOES: Tells whether the player rides something.
 * HOW: Looks whether the stack of remembered models holds any.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0075C710 ff7 IsPlayerRiding */
int IsPlayerRiding(void)
{
    return (u32)&boardedModels < (int)boardedModelsTop;
}

/* WHAT IT DOES: Puts the player on the active entity, or lets the Tiny Bronco take off.
 * HOW: The Tiny Bronco only takes off when that is allowed. Else the view glides to the new
 *      entity, at once for the airship, and the player's model is remembered. On a chocobo the
 *      player becomes its rider and the music changes to piece 2. On all others the figure
 *      leaves the map and the vehicle becomes the player's entity. The airship takes off with
 *      its effect, and piece 1 or 3 starts when none of the special pieces plays; the buggy
 *      gets its sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075C724 ff7 BoardActiveEntity */
void BoardActiveEntity(void)
{
    int place[4];
    int model;

    model = GetPlayerEntityModel();
    if (model == 5 && isTinyBroncoFlightAllowed) {
        SetPlayerEntityFreeHeight(1);
        SetWorldLiftDirection(1);
    } else {
        if (CanPlayerBoardActiveEntity()) {
            GetActiveEntityPosition((int)place);
            MoveWorldViewCentre((WorldProbe *)place, GetActiveEntityModel() - 3 ? 1 : -1);
            PushBoardedModel(GetPlayerEntityModel());
            if (IsActiveEntityChocobo()) {
                PutPlayerIntoActiveEntity();
                PlayWorldMusic(2);
            } else {
                RemovePlayerEntityRider();
                RemovePlayerEntity();
                MakeActiveEntityPlayer();
                switch (GetPlayerEntityModel()) {
                case 3:
                    SetPlayerEntityFreeHeight(1);
                    SetWorldLiftDirection(1);
                    StartHighwindBoardEffect();
                    if (GetWorldMusic() < 6) {
                        PlayWorldMusic(IsWorldThemeHeldBack() ? 1 : 3);
                    }
                    break;
                case 6:
                    SetWorldVehicleSound(492);
                }
            }
        }
    }
}

/* WHAT IT DOES: Starts getting off when the ground allows it.
 * HOW: The airship and a flying Tiny Bronco land first; else the player loses control. The
 *      airship and the wild chocobo are closed to touches meanwhile. On ground 27, the Northern
 *      Cave, script 9 of the map starts whatever the vehicle.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075C82C ff7 TryWorldDismount */
void TryWorldDismount(void)
{
    int model;

    model = GetPlayerEntityModel();
    if (!worldDismountStep) {
        if (CanPlayerDismountHere()) {
            if (model == 3 || (model == 5 && HasPlayerEntityFreeHeight())) {
                SetWorldLiftDirection(-1);
            } else {
                SetWorldPlayerControl(0, 2);
            }
            worldDismountStep = 1;
            if (model == 3 || model == 4) {
                ClosePlayerEntity(1);
            }
        }
        if (GetPlayerTerrain() == 27) {
            CallWorldSystemScript(9);
        }
    }
}

/* WHAT IT DOES: Tells whether the ground under the player lets him get off what he rides.
 * HOW: One bit for each kind of ground. The airship needs plain grass; the Tiny Bronco river
 *      crossings, rivers or shallow water; chocobos and the buggy have a longer list; the
 *      submarine can always be left.
 * Entry: nothing.
 * Exit: above 0 when he can, else 0; 0 as well when he walks. */
/* @implements 0x0075C8AF ff7 CanPlayerDismountHere */
int CanPlayerDismountHere(void)
{
    int terrain;

    terrain = GetPlayerTerrain();
    if (IsPlayerOnChocobo()) {
        return 0x221b0f03 >> terrain & 1;
    }
    switch (GetPlayerEntityModel()) {
    case 3:
        return !terrain;
        break;
    case 6:
        return 0x221b0f83 >> terrain & 1;
        break;
    case 5:
        return 112 >> terrain & 1;
        break;
    case 13:
        return 1;
        break;
    default:
        return 0;
    }
}

/* WHAT IT DOES: Asks for the player to get off what he rides.
 * HOW: Sets the first step; the ground is not asked.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075C953 ff7 RequestWorldDismount */
void RequestWorldDismount(void)
{
    worldDismountStep = 1;
}

/* WHAT IT DOES: Does the steps of getting on and off vehicles and chocobos.
 * HOW: Does nothing while the airship takes off or lands, and in the snowfield. A script asks
 *      for getting on. A short press of the cancel button, 1 to 14 frames, asks for getting
 *      off; the submarine can then only be left on ground 18, its pen. On a chocobo the
 *      direction buttons must be free, too. Step 1 only waits a frame. In step 2 the ground
 *      search has moved the player beside the vehicle. When he stands at a new place he is off:
 *      the vehicle goes back to the last place, function 5 of its model runs, a figure is made
 *      from the remembered model, and music, sound and view follow. Getting off the airship
 *      also brings back a chocobo that was taken along. When the place has not changed the
 *      airship or the Tiny Bronco rises again.
 * Entry: 1 when a script asks for getting on, else 0.
 * Exit: nothing. */
/* @implements 0x0075C962 ff7 UpdateWorldBoarding */
void UpdateWorldBoarding(int isBoarding)
{
    int curFigureModel;
    int oldModel;
    s16 theAngle;
    int vehicle;
    int lastPlace[2];
    int thisLastZ;
    int unused;
    int isAirshipHeld;
    int buttons;
    int ownPlace[2];
    int thePlaceZ;
    int unusedNow;

    isAirshipHeld = GetPlayerEntityModel() == 3;
    if (boardingWaitFrames) {
        boardingWaitFrames--;
    } else {
        if (!GetWorldLiftDirection() && GetWorldMapKind() != 3) {
            buttons = GetButtonsHeld();
            if (!worldDismountStep && isBoarding == 1) {
                BoardActiveEntity();
            } else {
                if (HasWorldPlayerControl() && (!(buttons & (IsPlayerOnChocobo() ? 0xf040 : 64)) && (cancelHeldFrames > 0 && (cancelHeldFrames < 15 && (!IsPlayerModelInMask(0x2000) || GetPlayerTerrain() == 18))))) {
                    TryWorldDismount();
                } else if (worldDismountStep == 1) {
                    worldDismountStep = 2;
                } else if (worldDismountStep == 2) {
                    worldDismountStep = 0;
                    SelectPlayerEntity();
                    vehicle = GetActiveEntityModel();
                    GetActiveEntityPosition((int)ownPlace);
                    GetActiveEntityLastPosition((int)lastPlace);
                    SetWorldPlayerControl(1, 2);
                    if (ownPlace[0] != lastPlace[0] || thePlaceZ != thisLastZ) {
                        DelayEncountersShortly();
                        if (isAirshipHeld) {
                            SetPlayerEntityFreeHeight(0);
                            ClosePlayerEntity(0);
                        }
                        RestoreActiveEntityPosition();
                        SetWorldViewRoll(0);
                        if (vehicle == 5 && HasPlayerEntityFreeHeight()) {
                            SetPlayerEntityFreeHeight(0);
                        } else {
                            if (vehicle == 4) {
                                ClosePlayerEntity(0);
                            }
                            CallEntityScript(vehicle, 5);
                            if (vehicle == 4) {
                                ClosePlayerEntity(1);
                            }
                            if (IsActiveEntityChocobo()) {
                                theAngle = GetAngleToWorldPoint((WorldProbe *)lastPlace, (WorldPoint *)ownPlace) - 0x400;
                                SetActiveEntityDirection(theAngle);
                                PopBoardedModel();
                                ReleaseActiveEntityRider();
                                if (vehicle < 41) {
                                    MakeActiveEntityPlayer();
                                }
                                SetActiveEntityAnimation(2);
                                SetActiveEntityDirection(theAngle);
                                PlayWorldMusic(1);
                                SetWorldPlayerControl(0, 6);
                                if (vehicle == 4) {
                                    RequestChocoboPath();
                                } else if (vehicle >= 41) {
                                    SelectEntityByModel(GetPartyLeaderModel());
                                    MakeActiveEntityPlayer();
                                }
                                SetScriptReturnPlace((int)ownPlace);
                            } else {
                                AddWorldEntity();
                                oldModel = PopBoardedModel();
                                if (IsChocoboModel(oldModel)) {
                                    curFigureModel = GetBoardedModel();
                                    SetActiveEntityModel(curFigureModel);
                                    MakeActiveEntityPlayer();
                                    AddWorldEntity();
                                    SetActiveEntityModel(oldModel);
                                    PutPlayerIntoActiveEntity();
                                } else {
                                    SetActiveEntityModel(oldModel);
                                    MakeActiveEntityPlayer();
                                    if (isAirshipHeld) {
                                        RestoreWorldRadarMode();
                                    }
                                }
                                PlacePlayerEntityAtRest((WorldPosition *)ownPlace);
                                PlayWorldMusic(IsPlayerOnChocobo() ? 2 : 1);
                                if (vehicle == 6) {
                                    SetWorldVehicleSound(-492);
                                } else if (vehicle == 5) {
                                    SetWorldVehicleSound(-493);
                                }
                                MoveWorldViewCentre((WorldProbe *)ownPlace, 1);
                            }
                        }
                    } else {
                        if (GetPlayerEntityModel() == 3 || GetPlayerEntityModel() == 4) {
                            ClosePlayerEntity(0);
                        }
                        if (isAirshipHeld || (GetPlayerEntityModel() == 5 && HasPlayerEntityFreeHeight())) {
                            SetWorldLiftDirection(1);
                        }
                    }
                }
            }
            cancelHeldFrames = buttons & 0x40 ? cancelHeldFrames + 1 : 0;
        }
    }
}

/* WHAT IT DOES: Gives the step reached in getting off.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 0 none, 1 asked for, 2 the player is moved aside in this frame. */
/* @implements 0x0075CD03 ff7 GetWorldDismountStep */
int GetWorldDismountStep(void)
{
    return worldDismountStep;
}

/* WHAT IT DOES: Lets the Tiny Bronco take off or keeps it on the water.
 * HOW: A script sets it.
 * Entry: 1 or 0.
 * Exit: nothing. */
/* @implements 0x0075CD0D ff7 AllowTinyBroncoFlight */
void AllowTinyBroncoFlight(int isAllowed)
{
    isTinyBroncoFlightAllowed = isAllowed;
}

/* Getting on and off the vehicles and chocobos of the world map. */
#include "map_records.h"

extern s32 dismount_step;
extern s32 boarding_wait;
extern s32 dismount_button_frames;
extern u8 rider_models[];
extern u8 *rider_models_end;
extern s32 take_off_allowed;

s32 PadReadInOwnOrder(void);
void SetWorldViewRoll(s32 roll);
void SetWorldPlayerControl(s32 on, s32 owner);
void SetWorldLiftDirection(s32 direction);
s32 GetWorldLiftDirection(void);
void MoveWorldViewCentre(VECTOR *place, s32 frames);
void RequestChocoboPath(void);
void PutPlayerIntoActiveEntity(void);
void ReleaseActiveEntityRider(void);
void RemovePlayerEntity(void);
void RemovePlayerEntityRider(void);
void MakeActiveEntityPlayer(void);
s32 GetActiveEntityModel(void);
s32 IsActiveEntityChocobo(void);
void SetActiveEntityDirection(s16 angle);
s32 GetPlayerEntityFacing(void);
void SetPlayerEntityFreeHeight(s32 on);
s32 HasPlayerEntityFreeHeight(void);
s32 CanPlayerBoardActiveEntity(void);
void PlacePlayerEntityAtRest(VECTOR *place);
void GetActiveEntityLastPosition(VECTOR *place);
void RestoreActiveEntityPosition(void);
void RestorePlayerEntityPosition(void);
void SetActiveEntityAnimation(s32 pose);
void MoveActiveEntity(s32 x, s32 z);
void ClosePlayerEntity(s32 on);
void CallEntityScript(s32 kind, s32 script);
void CallWorldSystemScript(s32 script);
void SetScriptReturnPlace(VECTOR *place);
void RotateWorldOffset(SVECTOR *way, s16 angle);
s32 GetAngleToWorldPoint(VECTOR *from, VECTOR *to);
void StartHighwindBoardEffect(void);
void PlayWorldMusic(s32 piece);
s32 GetWorldMusic(void);
void SetWorldVehicleSound(s32 sound);
s32 IsWorldThemeHeldBack(void);
s32 GetPartyLeaderModel(void);
void DelayEncountersShortly(void);
void RestoreWorldRadarMode(void);

/*
 * @routine world 800BB8B0 ResetWorldBoarding
 * WHAT IT DOES: Clears what the player is getting on or off.
 * HOW: The list of models that wait below is empty, and no step is under way.
 * Entry: nothing. Exit: nothing.
 */
void ResetWorldBoarding(void)
{
    dismount_step = 0;
    boarding_wait = 0;
    rider_models_end = rider_models;
    take_off_allowed = 0;
    dismount_button_frames = 0;
}

/*
 * @routine world 800BB8E8 StepOffVehicle
 * WHAT IT DOES: Moves the player off the thing he got off, or out of a place he may not be in.
 * HOW: Puts him back to his last place and moves him the way he looks: models 5 and 13 by the given step, or by 100 in the
 *      air and 800 on the ground; all others by 300 to the side.
 * Entry: the step, 0 for the usual one. Exit: nothing.
 */
void StepOffVehicle(s32 step)
{
    SVECTOR way;

    RestorePlayerEntityPosition();
    SelectPlayerEntity();
    way.vx = way.vy = 0;
    switch (GetPlayerEntityModel()) {
    case 5:
    case 13:
        if (step) {
            way.vz = step;
        } else {
            way.vz = HasPlayerEntityFreeHeight() ? 100 : 800;
        }
        RotateWorldOffset(&way, GetPlayerEntityFacing());
        break;
    default:
        way.vz = 300;
        RotateWorldOffset(&way, GetPlayerEntityFacing() + 0x400);
    }
    MoveActiveEntity(way.vx, way.vz);
}

/*
 * @routine world 800BB9A0 PushBoardedModel
 * WHAT IT DOES: Keeps the model the player had before he got on something.
 * HOW: Puts it at the end of a list of eight. A full list stays as it is.
 * Entry: the model's number. Exit: nothing.
 */
void PushBoardedModel(u8 kind)
{
    if (rider_models_end < (u8 *)&rider_models_end) {
        *rider_models_end++ = kind;
    }
}

/*
 * @routine world 800BB9D0 PopBoardedModel
 * WHAT IT DOES: Takes back the model the player had before.
 * HOW: The last of the list.
 * Entry: nothing. Exit: its number, 0 for an empty list.
 */
u8 PopBoardedModel(void)
{
    return rider_models_end > rider_models ? *--rider_models_end : 0;
}

/*
 * @routine world 800BBA0C GetBoardedModel
 * WHAT IT DOES: Gives the model the player had before, and leaves it in the list.
 * HOW: The last of the list.
 * Entry: nothing. Exit: its number, 0 for an empty list.
 */
u8 GetBoardedModel(void)
{
    return rider_models_end > rider_models ? rider_models_end[-1] : 0;
}

/*
 * @routine world 800BBA34 SetFirstBoardedModel
 * WHAT IT DOES: Changes the first model that waits below: the one on foot.
 * HOW: Writes the first byte of the list.
 * Entry: the model's number. Exit: nothing.
 */
void SetFirstBoardedModel(u8 kind)
{
    rider_models[0] = kind;
}

/*
 * @routine world 800BBA44 IsPlayerRiding
 * WHAT IT DOES: Says whether the player is on something.
 * HOW: Then the list is not empty.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsPlayerRiding(void)
{
    return rider_models < rider_models_end;
}

/*
 * @routine world 800BBA5C BoardActiveEntity
 * WHAT IT DOES: Has the player get on the entity he stands at.
 * HOW: Model 5 with leave to dive only goes down. Otherwise the old model goes to the list, and the view moves over. A chocobo
 *      carries the old entity with it; for a vehicle it is removed. The large airship also takes off and changes the
 *      music, model 6 starts its sound.
 * Entry: nothing. Exit: nothing.
 */
void BoardActiveEntity(void)
{
    VECTOR place;

    if (GetPlayerEntityModel() == 5 && take_off_allowed) {
        SetPlayerEntityFreeHeight(1);
        SetWorldLiftDirection(1);
    } else if (CanPlayerBoardActiveEntity()) {
        GetActiveEntityPosition(&place);
        MoveWorldViewCentre(&place, GetActiveEntityModel() == 3 ? -1 : 1);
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

/*
 * @routine world 800BBBB0 CanPlayerDismountHere
 * WHAT IT DOES: Says whether the player may get off on the ground below.
 * HOW: Each kind of vehicle has a set of bits for the kinds of ground: chocobos and model 6 many, model 5 the ground 4 to 6,
 *      the large airship only ground 0. Model 13 may anywhere.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 CanPlayerDismountHere(void)
{
    s32 ground;

    ground = GetPlayerTerrain();
    if (IsPlayerOnChocobo()) {
        return 0x221B0F03 >> ground & 1;
    }
    switch (GetPlayerEntityModel()) {
    case 3:
        return !ground;
    case 6:
        return 0x221B0F83 >> ground & 1;
    case 5:
        return 112 >> ground & 1;
    case 13:
        return 1;
    default:
        return 0;
    }
}

/*
 * @routine world 800BBC4C TryWorldDismount
 * WHAT IT DOES: Starts getting off what the player rides.
 * HOW: Only where CanPlayerDismountHere allows it. The airship, and model 5 in the air, first land; with all others the player's
 *      control is taken. On ground 27 script 9 of the map starts, allowed or not.
 * Entry: nothing. Exit: dismount_step is 1.
 */
void TryWorldDismount(void)
{
    s32 kind;

    kind = GetPlayerEntityModel();
    if (!dismount_step) {
        if (CanPlayerDismountHere()) {
            if (kind == 3 || (kind == 5 && HasPlayerEntityFreeHeight())) {
                SetWorldLiftDirection(-1);
            } else {
                SetWorldPlayerControl(0, 2);
            }
            dismount_step = 1;
            if (kind == 3 || kind == 4) {
                ClosePlayerEntity(1);
            }
        }
        if (GetPlayerTerrain() == 27) {
            CallWorldSystemScript(9);
        }
    }
}

/*
 * @routine world 800BBD0C RequestWorldDismount
 * WHAT IT DOES: Asks for the player to get off what he rides.
 * HOW: Sets the first step.
 * Entry: nothing. Exit: nothing.
 */
void RequestWorldDismount(void)
{
    dismount_step = 1;
}

/*
 * @routine world 800BBD20 UpdateWorldBoarding
 * WHAT IT DOES: Does the steps of getting on and off vehicles and chocobos.
 * HOW: Gets on when asked to. Starts to get off when the button was held for less than 15 frames and let go. In the
 *      second step the player has moved when there was room for him: then he stands beside the thing as the model that
 *      waited below, with its own music, and the thing stays behind; a chocobo is left to run. When he has not moved, he stays
 *      on, and the airship takes off again.
 * Entry: 1 when the player wants to get on. Exit: nothing.
 */
void UpdateWorldBoarding(s32 board)
{
    VECTOR place;
    VECTOR last;
    s32 below;
    s32 next;
    s16 angle;
    s32 kind;
    s32 airship;
    s32 buttons;

    airship = GetPlayerEntityModel() == 3;
    if (boarding_wait) {
        boarding_wait--;
    } else if (!GetWorldLiftDirection() && GetWorldMapKind() != 3) {
        buttons = PadReadInOwnOrder();
        if (!dismount_step && board == 1) {
            BoardActiveEntity();
        } else if (HasWorldPlayerControl() && !(buttons & (!IsPlayerOnChocobo() ? 0x40 : 0xF040)) && dismount_button_frames > 0 && dismount_button_frames < 15
                   && (!IsPlayerModelInMask(0x2000) || GetPlayerTerrain() == 18)) {
            TryWorldDismount();
        } else if (dismount_step == 1) {
            dismount_step = 2;
        } else if (dismount_step == 2) {
            dismount_step = 0;
            SelectPlayerEntity();
            kind = GetActiveEntityModel();
            GetActiveEntityPosition(&place);
            GetActiveEntityLastPosition(&last);
            SetWorldPlayerControl(1, 2);
            if (place.vx != last.vx || place.vz != last.vz) {
                DelayEncountersShortly();
                if (airship) {
                    SetPlayerEntityFreeHeight(0);
                    ClosePlayerEntity(0);
                }
                RestoreActiveEntityPosition();
                SetWorldViewRoll(0);
                if (kind == 5 && HasPlayerEntityFreeHeight()) {
                    SetPlayerEntityFreeHeight(0);
                } else {
                    if (kind == 4) {
                        ClosePlayerEntity(0);
                    }
                    CallEntityScript(kind, 5);
                    if (kind == 4) {
                        ClosePlayerEntity(1);
                    }
                    if (IsActiveEntityChocobo()) {
                        angle = GetAngleToWorldPoint(&last, &place) - 0x400;
                        SetActiveEntityDirection(angle);
                        PopBoardedModel();
                        ReleaseActiveEntityRider();
                        if (kind < 41) {
                            MakeActiveEntityPlayer();
                        }
                        SetActiveEntityAnimation(2);
                        SetActiveEntityDirection(angle);
                        PlayWorldMusic(1);
                        SetWorldPlayerControl(0, 6);
                        if (kind == 4) {
                            RequestChocoboPath();
                        } else if (kind >= 41) {
                            SelectEntityByModel(GetPartyLeaderModel());
                            MakeActiveEntityPlayer();
                        }
                        SetScriptReturnPlace(&place);
                    } else {
                        AddWorldEntity();
                        next = PopBoardedModel();
                        if (IsChocoboModel(next)) {
                            below = GetBoardedModel();
                            SetActiveEntityModel(below);
                            MakeActiveEntityPlayer();
                            AddWorldEntity();
                            SetActiveEntityModel(next);
                            PutPlayerIntoActiveEntity();
                        } else {
                            SetActiveEntityModel(next);
                            MakeActiveEntityPlayer();
                            if (airship) {
                                RestoreWorldRadarMode();
                            }
                        }
                        PlacePlayerEntityAtRest(&place);
                        PlayWorldMusic(IsPlayerOnChocobo() ? 2 : 1);
                        if (kind == 6) {
                            SetWorldVehicleSound(-492);
                        } else if (kind == 5) {
                            SetWorldVehicleSound(-493);
                        }
                        MoveWorldViewCentre(&place, 1);
                    }
                }
            } else {
                if (GetPlayerEntityModel() == 3 || GetPlayerEntityModel() == 4) {
                    ClosePlayerEntity(0);
                }
                if (airship || (GetPlayerEntityModel() == 5 && HasPlayerEntityFreeHeight())) {
                    SetWorldLiftDirection(1);
                }
            }
        }
        if (buttons & 0x40) {
            dismount_button_frames++;
        } else {
            dismount_button_frames = 0;
        }
    }
}

/*
 * @routine world 800BC1AC GetWorldDismountStep
 * WHAT IT DOES: Gives the step reached in getting off.
 * HOW: Reads dismount_step.
 * Entry: nothing. Exit: 0 none, 1 or 2.
 */
s32 GetWorldDismountStep(void)
{
    return dismount_step;
}

/*
 * @routine world 800BC1BC AllowTinyBroncoFlight
 * WHAT IT DOES: Sets whether model 5 changes between ground and air when the player asks to get on.
 * HOW: Keeps the switch.
 * Entry: 1 or 0. Exit: nothing.
 */
void AllowTinyBroncoFlight(s32 on)
{
    take_off_allowed = on;
}

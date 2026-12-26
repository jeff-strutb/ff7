/* The main routine of the world map. */
#include "world_map.h"

/* The buttons that leave the map when all are held: select, start and the four shoulder buttons. */
#define LEAVING_BUTTONS 0x90F

/* The height below which the airship and the submarine are kept off the ground. */
#define CLEARANCE 200
#define SEA_LEVEL (-3000)

extern u8 *world_packed_pictures;
extern s32 worldViewBlocked;
extern s32 world_message_file;
extern u32 world_script_code[];

s32 PadReadBoth(void);
void DrawingStop(void);
void RefreshWorldPartyStats(void);
void LoadWorldMapData(s16);
void UpdateWorldMapState(void);
void LiftBlockedWorldView(void);
void LeaveWorldForEnding(void);
void ResetWorldLoadWait(void);
void UpdateWorldLoadWait(void);
void UpdateWorldCameraMode(void);
void ResetWorldBlocks(void);
void FinishWorldBlockLoad(void);
void UpdateWorldBlocks(s16, s32);
s32 IsWorldGroundFound(void);
void LoadFirstWorldBlocks(void);
void SetWorldStepOut(s32);
void ClearWorldEntityDrawKinds(void);
s32 IsPlayerModelInMask(s32);
s32 IsPlayerEntityMoving(void);
void SetPlayerEntityFreeHeight(s32);
s32 GetPlayerGroundHeight(void);
void SetPlayerEntityHeight(s32);
void RestorePlayerEntityPosition(void);
void StartWorldEntityFrame(void);
void DrawWorldEntities(void);
void StartWorldScripts(u32 *);
void CallWorldSystemScript(s32);
void RunWorldScripts(void);
void CallTerrainScript(void);
s32 AreWorldScriptsRunning(void);
void ResetWorldLoader(void);
s32 ClaimWorldLoader(s32);
void PlaceWorldSky(s16);
void SkyCloudsInit(void);
void DrawWorldClouds(s16);
void ResetWorldPoints(void);
void UpdateWorldPointLight(VECTOR *);
void ResetWorldFadeLayers(void);
void UpdateWorldFadeLayers(void);
void InitMidgarZolom(void);
void UpdateMidgarZolom(void);
void ResetChocoboPath(void);
void UpdateChocoboPath(void);
void UpdateRopeBridges(void);
void ResetWorldEffects(void);
void UpdateWorldEffects(void);
void SetWorldMusicChangeOn(s32);
void PlayWorldMusic(s32);
void RestartWorldMusic(void);
s32 GetWorldMusic(void);
void EndWorldSounds(void);
void SetWorldMusicVolume(s32);
void UpdateWorldModelLoad(void);
void *GetWorldModel(s16);
void SetHighwindUpgraded(s32);
s32 GetWorldStoryStage(void);
s32 GetSavedWorldMapKind(void);
void LoadWorldState(s32 *, s32 *, s32);
void EndWorldMap(s32 *, s32 *, s32 *);
void BoardSavedVehicle(void);
s32 GetPartyLeaderModel(void);
void ResetWorldEncounters(void);
void SetWorldEncountersOn(s32);
void UpdateWorldEncounters(void);
void StartWorldMessages(s32 *);
void UpdateWorldMessages(void);
void ResetWorldBoarding(void);
void UpdateWorldBoarding(s32);
void InitWorldRadar(void);
void DrawWorldRadar(s16);

/*
 * @routine world 800A460C RunWorldMapFrame
 * WHAT IT DOES: Runs the world map from the moment it is entered until it is left.
 * HOW: Chooses the map: the one in the save data, or by the place the player comes from under water, the
 *      snowfield or the overworld. The file depends on the map and on how far the story is; the Cosmo area has
 *      two files of its own. Everything is set up, the first sections of the map are loaded, and then each
 *      frame moves the player, runs the scripts, loads and draws the ground, and draws the models, the sky and
 *      the small map. The height the view follows goes softly after the player's. In the air and under water
 *      the player is kept 200 above the ground. When the submarine dives or rises, the other map is
 *      started in the same call. At the end the state is written to the save data.
 * Entry: why the map is entered, the number of the place, where the battle's number goes, and the packed pictures or
 *        NULL.
 * Exit: the number of the picture buffer in use; the first three tell where to go next.
 */
s32 RunWorldMapFrame(s32 *reason, s32 *number, s32 *battle, u8 *pictures)
{
    VECTOR place;
    s32 stage;
    s32 away;
    s32 floor;

    world_progress = 0;
    world_packed_pictures = pictures;
    world_progress = 0;
    do {
        world_map_kind = *reason ? GetSavedWorldMapKind()
            : world_progress != MAP_IS_UNDER && *number != 30 && *number != 31 && *number != 42 && *number != 56
                ? world_progress != MAP_IS_ABOVE && *number >= 60 ? MAP_SNOWFIELD : MAP_OVERWORLD
                : MAP_UNDERWATER;
        stage = GetWorldStoryStage();
        LoadWorldMapData(!*reason && *number >= 36 && *number <= 39 ? stage > 0 ? 10 : 9
            : !world_map_kind ? stage : world_map_kind + 9);
        EndWorldSounds();
        SetHighwindUpgraded(stage == 3 || stage == 4 || stage == 6 || stage == 8);
        world_view_mode = 0;
        InitWorldRadar();
        ResetWorldBlocks();
        LoadWorldState(reason, number, world_map_kind != MAP_SNOWFIELD);
        if (world_map_kind == MAP_UNDERWATER) {
            SetWorldViewMode(VIEW_LOW);
        }
        world_view_roll = 0;
        SetWorldFlightCamera();
        ResetWorldPrims();
        ResetWorldLoader();
        ResetWorldPoints();
        ResetWorldFadeLayers();
        ResetChocoboPath();
        ResetWorldEncounters();
        SetWorldEncountersOn(1);
        ResetWorldLoadWait();
        StartWorldMessages(&world_message_file);
        InitMidgarZolom();
        SkyCloudsInit();
        ResetWorldEffects();
        ClearWorldEntityDrawKinds();
        ResetWorldBoarding();
        SetWorldMusicVolume(127);
        StartWorldScripts(world_script_code);
        CallWorldSystemScript(0);
        RunWorldScripts();
        world_highest_place = GetPlayerEntityModel() == 3 ? 4000 : 2000;
        if (*reason == 1 || *reason == 2 || world_progress == MAP_IS_ABOVE || world_progress == MAP_IS_UNDER) {
            BoardSavedVehicle();
        }
        if (world_progress == MAP_IS_ABOVE || world_progress == MAP_IS_UNDER) {
            SetWorldStepOut(3000);
        }
        if (world_map_kind == MAP_UNDERWATER) {
            SetPlayerEntityFreeHeight(1);
            SetPlayerEntityHeight(SEA_LEVEL);
        }
        LoadFirstWorldBlocks();
        GetWorldModel(GetPartyLeaderModel());
        if (GetWorldMusic() < 6) {
            SetWorldMusicChangeOn(1);
        }
        if (GetWorldMusic()) {
            RestartWorldMusic();
        } else {
            PlayWorldMusic(1);
        }
        MoveWorldPlayer();
        world_progress = -15;
        do {
            SetWorldScreenOffset();
            worldViewBlocked = 0;
            StartWorldEntityFrame();
            GetPlayerEntityPosition(&place);
            away = ABS(place.vy - worldViewHeight);
            if (world_camera_mode != 2) {
                worldViewHeight = IsPlayerEntityMoving() || away > 200 ? worldViewHeight * 7 + place.vy >> 3
                    : away > 50 ? worldViewHeight + (place.vy > worldViewHeight ? 50 : -50) : place.vy;
            }
            MoveWorldPlayer();
            UpdateWorldCameraMode();
            GetPlayerEntityPosition(&place);
            UpdateWorldPointLight(&place);
            RunWorldScripts();
            MakeWorldViewMatrix(world_view_angle);
            UpdateWorldBlocks(world_view_angle, 1);
            CallTerrainScript();
            LiftBlockedWorldView();
            UpdateWorldMapState();
            if (world_progress < MAP_LEFT) {
                UpdateWorldMessages();
            }
            UpdateRopeBridges();
            if ((world_view_mode == VIEW_FLYING && world_lift_direction == 0)
                || (world_map_kind == MAP_UNDERWATER && IsWorldGroundFound())) {
                GetPlayerEntityPosition(&place);
                floor = GetPlayerGroundHeight();
                world_is_high = place.vy > floor + CLEARANCE;
                if (world_is_high == 0 && world_lift_direction == 0) {
                    if (IsPlayerModelInMask(0x2000)) {
                        SetPlayerEntityHeight(floor + CLEARANCE > SEA_LEVEL ? SEA_LEVEL : floor + CLEARANCE);
                    } else if (GetPlayerEntityModel() == 3 || floor < 2000) {
                        SetPlayerEntityHeight(floor + CLEARANCE);
                    } else {
                        RestorePlayerEntityPosition();
                    }
                }
            }
            PlaceWorldSky(world_view_angle);
            DrawWorldClouds(world_view_angle);
            UpdateWorldLoadWait();
            UpdateWorldFadeLayers();
            if (world_progress < MAP_LEFT && world_map_kind != MAP_SNOWFIELD) {
                DrawWorldRadar(world_view_angle);
            }
            UpdateWorldBoarding(0);
            UpdateChocoboPath();
            SetGeomScreen(world_screen_distance);
            if (world_progress >= 0) {
                DrawWorldEntities();
            }
            UpdateWorldEffects();
            UpdateMidgarZolom();
            UpdateWorldModelLoad();
            if (world_progress == MAP_RUNS) {
                UpdateWorldEncounters();
            }
            EndWorldPicture(worldFrameStep - (worldFrameStep == 1));
            if ((PadReadBoth() & LEAVING_BUTTONS) == LEAVING_BUTTONS) {
                LeaveWorldForEnding();
            }
        } while (world_progress < MAP_IS_UNDER);
        CallWorldSystemScript(1);
        while (AreWorldScriptsRunning()) {
            RunWorldScripts();
        }
        FinishWorldBlockLoad();
        EndWorldMap(reason, number, battle);
        if (*reason == 1) {
            ClaimWorldLoader(3);
            RefreshWorldPartyStats();
        }
        EndWorldSounds();
        while (DrawSync(1)) {
        }
        DrawingStop();
    } while (world_progress < MAP_LEFT);
    return GetWorldBufferIndex();
}

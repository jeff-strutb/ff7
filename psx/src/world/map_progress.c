/* What the world map is doing: its opening, the ways to the menu, a field or a battle, diving and rising, and the wait for the disc. */
#include "world_map.h"

/* world_wait_state, the wait for blocks that load too slowly. */
#define WAIT_NONE 0
#define WAIT_DARKENS 1
#define WAIT_FIRST_PICTURE 2
#define WAIT_BLINKS 3
#define WAIT_ENDS 4

/* The texts of the map: how many, then the place of each in bytes from the start. */
typedef struct {
    s16 count;
    s16 offsets[1];
} MessageTable;

extern u8 battles_are_off;
extern u8 party_has_changed;
extern s32 world_wait_state;
extern SPRT world_wait_sprites[2];
extern DR_MODE world_wait_draw_modes[2];
extern s32 world_wait_last_time;
extern s32 world_view_is_hidden;
extern s32 world_view_may_lift;
extern s32 world_view_was_hidden;
extern s32 world_view_hidden_mean;
extern s32 world_view_lift_wait;
extern s32 world_view_hidden_frames;
extern s32 worldViewBlocked;
extern MessageTable world_message_table;

void SetDispMask(s32);
void RunMainMenu(s32);
void UpdatePartyLimits(void);
void ComputePartyStats(void);
void DrawingStop(void);
s32 IsPlayerEntityMoving(void);
s16 GetPlayerRegion(void);
void SetPlayerEntityHeight(s32);
s32 ClaimWorldLoader(s32);
void ReleaseWorldLoader(s32);
void StartWorldFadeIn(s32, s32);
s32 IsWorldFadeDone(void);
void SaveWorldState(void);
void SetWorldFieldEntry(s32);
void SetWorldBattle(s32);
void SetWorldExitKindTwo(void);
void UpdateWorldPartyAfterMenu(void);
void SaveWorldPlaceName(s16);
void DelayWorldEncounters(void);
void SetWorldRadarMode(s16);
s16 GetWorldRadarMode(void);

/*
 * @routine world 800A38C8 RefreshWorldPartyStats
 * WHAT IT DOES: Brings the party's values up to date when its members have changed.
 * HOW: Tests the mark for it, calls the two kernel routines and clears the mark.
 * Entry: nothing. Exit: nothing.
 */
void RefreshWorldPartyStats(void)
{
    if (party_has_changed == 1) {
        ComputePartyStats();
        UpdatePartyLimits();
        party_has_changed = 0;
    }
}

/*
 * @routine world 800A3964 UpdateWorldMapState
 * WHAT IT DOES: Takes what the map is doing one step on.
 * HOW: While it opens, distance and slope grow to the usual ones, and the sky is drawn from half the distance
 *      on. On the way to the menu it waits until the picture is dark, opens the menu and sets the map up
 *      again after it. A dive or a rise gets faster until the picture is dark. A number below 0 counts up to
 *      the moment the picture opens.
 * Entry: nothing. Exit: world_progress has the state.
 */
void UpdateWorldMapState(void)
{
    VECTOR place;

    switch (world_progress) {
    case MAP_OPENING:
        if (world_fixed_distance != 0) {
            world_fixed_distance += 80;
            if (world_fixed_distance >= view_mode_distances[world_view_mode] >> 1 && world_map_kind != MAP_UNDERWATER) {
                world_sky_is_on = 1;
            }
            if (world_fixed_distance >= view_mode_distances[world_view_mode]) {
                world_fixed_distance = 0;
                if (world_fixed_slope == 0) {
                    world_progress = MAP_RUNS;
                }
            }
        }
        if (world_fixed_slope != 0) {
            world_fixed_slope += 3;
            if (world_fixed_slope >= view_mode_slopes[world_view_mode]) {
                world_fixed_slope = 0;
                if (world_map_kind != MAP_UNDERWATER) {
                    world_sky_is_on = 1;
                }
                if (world_fixed_distance == 0) {
                    world_progress = MAP_RUNS;
                }
            }
        }
        break;
    case MAP_TO_MENU:
        if (IsWorldFadeDone()) {
            SaveWorldPlaceName(GetPlayerRegion());
            SaveWorldState();
            ClaimWorldLoader(3);
            RefreshWorldPartyStats();
            DrawingStop();
            RunMainMenu(0);
            ReleaseWorldLoader(3);
            SetWorldPlayerControl(1, 1);
            UpdateWorldPartyAfterMenu();
            ResetWorldPrims();
            SetWorldScreenOffset();
            StartWorldFadeIn(16, 1);
            world_progress = MAP_RUNS;
        }
        break;
    case MAP_DIVES:
    case MAP_RISES:
        GetPlayerEntityPosition(&place);
        SetPlayerEntityHeight(place.vy + world_dive_step);
        world_dive_step += world_dive_step >> 2;
        if (IsWorldFadeDone()) {
            world_progress = world_progress == MAP_DIVES ? MAP_IS_UNDER : MAP_IS_ABOVE;
        }
        break;
    case MAP_TO_BATTLE:
        world_progress = MAP_LEFT;
        break;
    default:
        if (world_progress < 0) {
            world_progress++;
            if (world_progress == 0) {
                SetDispMask(1);
                if (world_map_kind != MAP_UNDERWATER) {
                    world_sky_is_on = 1;
                }
                world_progress = MAP_RUNS;
                StartWorldFadeIn(16, 1);
            }
        }
    }
}

/*
 * @routine world 800A3C74 LiftBlockedWorldView
 * WHAT IT DOES: Raises the camera when ground close to it hides the player, and lowers it again.
 * HOW: Softens the mark worldViewBlocked over the frames. When it changes, 15 frames must pass in which the player
 *      moves or the ground hides him before the slope is changed, by 5 a frame and at most 350.
 * Entry: nothing. Exit: what is added to the slope is in world_view_lift.
 */
void LiftBlockedWorldView(void)
{
    if (world_progress == MAP_RUNS && world_map_kind != MAP_UNDERWATER) {
        world_view_hidden_mean = world_view_hidden_mean * 7 + worldViewBlocked * 256 >> 3;
        world_view_is_hidden = world_view_hidden_mean > 128;
        world_view_hidden_frames = world_view_is_hidden ? world_view_hidden_frames + 1 : 0;
        if (world_view_was_hidden != world_view_is_hidden) {
            world_view_may_lift = 0;
            world_view_lift_wait = 15;
        }
        if ((IsPlayerEntityMoving() || world_view_hidden_frames >= 15) && world_view_lift_wait-- < 0) {
            world_view_may_lift = 1;
        }
        if (world_view_may_lift) {
            if (world_view_is_hidden) {
                if (world_view_lift > -350) {
                    world_view_lift -= 5;
                }
            } else if (world_view_lift < 0) {
                world_view_lift += 5;
            }
        }
        world_view_was_hidden = world_view_is_hidden;
    }
}

/*
 * @routine world 800A3DFC StartSubmarineRise
 * WHAT IT DOES: Starts the submarine's way from under water up to the overworld.
 * HOW: Sets the state and the first step in height, forgets the field to go to, takes the player's control and
 *      darkens the picture.
 * Entry: nothing. Exit: nothing.
 */
void StartSubmarineRise(void)
{
    world_progress = MAP_RISES;
    world_dive_step = 20;
    SetWorldFieldEntry(0);
    SetWorldPlayerControl(0, 0);
    StartWorldFadeOut(16, 1);
}

/*
 * @routine world 800A3E4C StartSubmarineDive
 * WHAT IT DOES: Starts the submarine's way down under water.
 * HOW: As for the way up, with a step down.
 * Entry: nothing. Exit: nothing.
 */
void StartSubmarineDive(void)
{
    world_progress = MAP_DIVES;
    world_dive_step = -20;
    SetWorldFieldEntry(0);
    SetWorldPlayerControl(0, 0);
    StartWorldFadeOut(16, 1);
}

/*
 * @routine world 800A3E9C LeaveWorldForField
 * WHAT IT DOES: Leaves the map for a field at once.
 * HOW: Keeps the number of the place in the field and sets the state that ends the main loop.
 * Entry: the number. Exit: nothing.
 */
void LeaveWorldForField(s32 number)
{
    SetWorldFieldEntry(number);
    world_progress = MAP_TO_FIELD;
}

/*
 * @routine world 800A3EC8 EnterFieldFromWorld
 * WHAT IT DOES: Leaves the map for a field.
 * HOW: A map that still opens is taken as open. When it runs, the state changes, the player loses control and
 *      the number of the place in the field is kept.
 * Entry: the number. Exit: nothing.
 */
void EnterFieldFromWorld(s32 number)
{
    if (world_progress < MAP_RUNS) {
        world_fixed_distance = world_fixed_slope = 0;
        world_sky_is_on = 1;
        world_progress = MAP_RUNS;
    }
    if (world_progress == MAP_RUNS) {
        world_progress = MAP_TO_BATTLE;
        SetWorldPlayerControl(0, 0);
        SetWorldFieldEntry(number);
    }
}

/*
 * @routine world 800A3F4C StartWorldBattle
 * WHAT IT DOES: Leaves the map for a battle.
 * HOW: Also when the menu was asked for. While battles are locked the player's model grows for 30 frames
 *      instead, and the count of steps to a battle starts again.
 * Entry: the number of the battle. Exit: nothing.
 */
void StartWorldBattle(s32 number)
{
    if (world_progress < MAP_RUNS) {
        world_fixed_distance = world_fixed_slope = 0;
        world_sky_is_on = 1;
        world_progress = MAP_RUNS;
    }
    if (world_progress == MAP_RUNS || world_progress == MAP_TO_MENU) {
        if (battles_are_off == 0) {
            world_progress = MAP_TO_BATTLE;
            SetWorldPlayerControl(0, 0);
            SetWorldBattle(number);
        } else {
            world_small_frames = 30;
            DelayWorldEncounters();
        }
    }
}

/*
 * @routine world 800A4008 LeaveWorldForEnding
 * WHAT IT DOES: Leaves the map when select, start and all four shoulder buttons are held.
 * HOW: The main loop tests the buttons. The state changes as for a battle, and the kind of leaving becomes 2.
 * Entry: nothing. Exit: nothing.
 */
void LeaveWorldForEnding(void)
{
    if (world_progress < MAP_RUNS) {
        world_fixed_distance = world_fixed_slope = 0;
        world_sky_is_on = 1;
        world_progress = MAP_RUNS;
    }
    if (world_progress == MAP_RUNS) {
        world_progress = MAP_TO_BATTLE;
        SetWorldPlayerControl(0, 0);
        SetWorldExitKindTwo();
    }
}

/*
 * @routine world 800A4080 GetWorldMapOptions
 * WHAT IT DOES: Gives the options that are saved with the map.
 * HOW: Bits 0 and 1 are the way of looking, bits 2 and 3 that of the small map.
 * Entry: nothing. Exit: the bits.
 */
s32 GetWorldMapOptions(void)
{
    return world_view_mode & 3 | GetWorldRadarMode() * 4 & 0xC;
}

/*
 * @routine world 800A40B8 SetWorldMapOptions
 * WHAT IT DOES: Sets the options that are saved with the map.
 * HOW: Bits 0 and 1 choose the way of looking, bits 2 and 3 that of the small map.
 * Entry: the bits. Exit: nothing.
 */
void SetWorldMapOptions(s32 options)
{
    SetWorldViewMode(options & 3);
    SetWorldRadarMode(options >> 2 & 3);
}

/*
 * @routine world 800A40F0 GetWorldMessageText
 * WHAT IT DOES: Gives the text of a message.
 * HOW: The table of the map's file has the place of each text, counted from its own start.
 * Entry: the number. Exit: the text, or NULL for a number that is not in the table.
 */
u8 *GetWorldMessageText(s16 number)
{
    if (number >= 0 && number < world_message_table.count) {
        return (u8 *)&world_message_table + world_message_table.offsets[number];
    }
    return NULL;
}

/*
 * @routine world 800A4138 ResetWorldLoadWait
 * WHAT IT DOES: Makes the small picture ready that is shown while the disc is waited for.
 * HOW: One sprite and one draw mode for each picture buffer. The texture page is the one at 576, 256.
 * Entry: nothing. Exit: no wait is on.
 */
void ResetWorldLoadWait(void)
{
    s32 i;

    world_wait_state = WAIT_NONE;
    for (i = 0; i < 2; i++) {
        setSprt(&world_wait_sprites[i]);
        SetDrawMode(&world_wait_draw_modes[i], 0, 0, GetTPage(0, 0, 576, 256), NULL);
    }
}

/*
 * @routine world 800A41E8 SetWorldLoadWait
 * WHAT IT DOES: Darkens the picture and stops the player while blocks load too slowly, or ends that.
 * HOW: Keeps the state of the wait. The start takes the player's control, the end gives it back and
 *      brings the picture back.
 * Entry: 1 to start, 4 to end. Exit: nothing.
 */
void SetWorldLoadWait(s32 state)
{
    switch (state) {
    case WAIT_DARKENS:
        SetWorldPlayerControl(0, 4);
        StartWorldFadeOut(4, 1);
        break;
    case WAIT_ENDS:
        SetWorldPlayerControl(1, 4);
        StartWorldFadeIn(16, 1);
        state = WAIT_NONE;
    }
    world_wait_state = state;
}

/*
 * @routine world 800A4268 UpdateWorldLoadWait
 * WHAT IT DOES: Draws the picture for the wait.
 * HOW: Once the picture is dark, the sprite goes into the front of the ordering table. Its texture changes
 *      between two rows with the time. When 4 or 5 ticks lie between two frames it stays with a third row.
 * Entry: nothing. Exit: nothing.
 */
void UpdateWorldLoadWait(void)
{
    s32 buffer;
    s32 now;

    buffer = GetWorldBufferIndex();
    switch (world_wait_state) {
    case WAIT_DARKENS:
        if (IsWorldFadeDone()) {
            world_wait_state = WAIT_FIRST_PICTURE;
        }
        break;
    case WAIT_FIRST_PICTURE:
        now = VSync(-1);
        world_wait_sprites[buffer].v0 = ((now >> 2) & 0x10) - 0x80;
        addPrim(world_ordering_table, &world_wait_sprites[buffer]);
        addPrim(world_ordering_table, &world_wait_draw_modes[buffer]);
        if (now - world_wait_last_time > 3 && now - world_wait_last_time < 6) {
            world_wait_state = WAIT_BLINKS;
        }
        world_wait_last_time = now;
        break;
    case WAIT_BLINKS:
        world_wait_sprites[buffer].v0 = 160;
        addPrim(world_ordering_table, &world_wait_sprites[buffer]);
        addPrim(world_ordering_table, &world_wait_draw_modes[buffer]);
    }
}

/*
 * @routine world 800A4494 SetWorldViewTurnSpeed
 * WHAT IT DOES: Sets how fast the view turns by itself.
 * HOW: Keeps the step for each frame.
 * Entry: the step. Exit: nothing.
 */
void SetWorldViewTurnSpeed(s32 step)
{
    world_turn_step = step;
}

/*
 * @routine world 800A44A4 SetWorldViewPitchSpeed
 * WHAT IT DOES: Sets how fast the view tilts while the scripts lead the camera.
 * HOW: Keeps the step for each frame.
 * Entry: the step. Exit: nothing.
 */
void SetWorldViewPitchSpeed(s32 step)
{
    world_pitch_step = step;
}

/*
 * @routine world 800A44B4 SetWorldViewZoomSpeed
 * WHAT IT DOES: Sets how fast the view goes away or comes nearer while the scripts lead the camera.
 * HOW: Keeps the step for each frame.
 * Entry: the step. Exit: nothing.
 */
void SetWorldViewZoomSpeed(s32 step)
{
    world_zoom_step = step;
}

/*
 * @routine world 800A44C4 UpdateWorldCameraMode
 * WHAT IT DOES: Moves the camera by the scripts' steps for one frame.
 * HOW: When the game leads it, only the turn counts and the fixed slope and distance are taken off. When the
 *      scripts do, the distance stays between 1000 and 15000 and the slope between 0x480 and 0x780.
 * Entry: nothing. Exit: nothing.
 */
void UpdateWorldCameraMode(void)
{
    switch (world_camera_mode) {
    case 0:
        world_view_angle_target += world_turn_step;
        world_fixed_distance = world_fixed_slope = 0;
        break;
    case 1:
        world_view_angle_target += world_turn_step;
        world_fixed_distance += world_zoom_step;
        if (world_fixed_distance > 15000) {
            world_fixed_distance = 15000;
        } else if (world_fixed_distance < 1000) {
            world_fixed_distance = 1000;
        }
        world_fixed_slope += world_pitch_step;
        if (world_fixed_slope > 0x780) {
            world_fixed_slope = 0x780;
        } else if (world_fixed_slope < 0x480) {
            world_fixed_slope = 0x480;
        }
    }
}

/*
 * @routine world 800A45C4 SetForcedViewDistance
 * WHAT IT DOES: Sets a fixed distance for the view.
 * HOW: Writes the global. 0 brings the usual distance back.
 * Entry: the distance. Exit: nothing.
 */
void SetForcedViewDistance(s32 distance)
{
    world_fixed_distance = distance;
}

/*
 * @routine world 800A45D4 SetForcedViewPitch
 * WHAT IT DOES: Sets a fixed slope for the view.
 * HOW: Writes the global. 0 brings the usual slope back.
 * Entry: the slope. Exit: nothing.
 */
void SetForcedViewPitch(s32 pitch)
{
    world_fixed_slope = pitch;
}

/*
 * @routine world 800A45E4 SetWorldChocoboColour
 * WHAT IT DOES: Sets the colour of the chocobo that is ridden.
 * HOW: Writes the global. The colour says over which ground it can go.
 * Entry: the colour's number. Exit: nothing.
 */
void SetWorldChocoboColour(s32 colour)
{
    world_chocobo_colour = colour;
}

/*
 * @routine world 800A45F4 GetWorldChocoboColour
 * WHAT IT DOES: Gives the colour of the chocobo that is ridden.
 * HOW: Reads the global.
 * Entry: nothing. Exit: the colour's number.
 */
s32 GetWorldChocoboColour(void)
{
    return world_chocobo_colour;
}

/*
 * @routine world 800A4604 WorldFrameIdle
 * WHAT IT DOES: Nothing. Nothing is known to call it.
 * HOW: It is empty.
 * Entry: nothing. Exit: nothing.
 */
void WorldFrameIdle(void)
{
}

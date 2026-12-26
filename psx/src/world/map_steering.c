/* The player's hands on the world map: the buttons move the model that is on, turn the view and open the menu. */
#include "world_map.h"

/* The buttons as PadReadInOwnOrder gives them. */
#define PAD_L2 0x0001
#define PAD_R2 0x0002
#define PAD_L1 0x0004
#define PAD_R1 0x0008
#define PAD_MENU 0x0010
#define PAD_FORWARD 0x0020      /* flies or dives on */
#define PAD_DIVE 0x0040
#define PAD_STEP_ASIDE 0x0080   /* flies without turning */
#define PAD_SELECT 0x0100
#define PAD_START 0x0800
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000
#define PAD_ARROWS 0xF000

/* Kinds of models. */
#define KIND_AIRSHIP 3
#define KIND_PLANE 5
#define KIND_BUGGY 6
#define SUBMARINE_BIT 0x2000

#define NO_HEADING (-1)

extern s32 world_climb;
extern s32 world_last_buttons;
extern s16 world_heading;
extern s16 world_craft_speed;

s32 PadReadInOwnOrder(void);
s32 IsWorldGroundFound(void);
s32 IsPlayerModelInMask(s32);
s32 IsPlayerOnChocobo(void);
void TurnActiveEntity(s16);
void RaiseActiveEntity(s32);
s32 IsActiveEntityMoving(void);
Unit *StopActiveEntityAtOthers(void);
void MoveActiveEntity(s32, s32);
void SetPlayerEntityTilt(s16, s16, s16);
void CallWorldSystemScript(s32);
s32 UpdateSnowfield(s32, s32);
void AddRopeBridgePush(s32 *, s32 *);
void SlideWorldVehiclePitch(s32, s32);
void SetWorldVehicleSound(s32);
void SetWorldRadarMode(s16);
s16 GetWorldRadarMode(void);

/*
 * @routine world 800A21B4 MoveWorldPlayer
 * WHAT IT DOES: Moves the player on the world map from the buttons, and turns the view.
 * HOW: Reads the buttons unless the player may not move. The kind of model gives the speed, the arrows the step
 *      and the heading, and L1 and R1 turn the view. In the low view and in the air the step is turned with
 *      the view first. A flying craft and the submarine also rise and sink, and lean in curves. Other buttons
 *      count when they are newly pressed: L2 and R2 change the view, start and select the small map, one dives
 *      or comes up, one opens the menu. In the end the shown angle and the middle of the picture follow the
 *      wanted ones. On ground 14, the rope bridges, the player is moved even without control.
 * Entry: nothing. Exit: nothing.
 */
void MoveWorldPlayer(void)
{
    MATRIX view;
    SVECTOR step;
    SVECTOR angles;
    VECTOR moved;
    VECTOR place;
    s32 flag;
    s32 x;
    s32 z;
    s32 kind;
    s32 buttons;
    s32 speed;
    s32 aside;
    s32 turning;
    s32 lean;
    s32 climb;
    s32 wanted;
    s32 shift;

    x = z = 0;
    SelectPlayerEntity();
    kind = GetPlayerEntityModel();
    if (world_player_can_move != 0 && world_position_text_is_on <= 0 && IsWorldGroundFound()) {
        buttons = PadReadInOwnOrder();
        if (world_view_mode != VIEW_LOW && world_view_mode != VIEW_FLYING && world_map_kind != MAP_SNOWFIELD
            && buttons & (PAD_L1 | PAD_R1)) {
            SetWorldViewMode(VIEW_LOW);
        }
        if (kind == KIND_PLANE && buttons & PAD_DIVE) {
            buttons &= ~PAD_ARROWS;
        }
        if (IsPlayerModelInMask(SUBMARINE_BIT) && world_view_mode == VIEW_LOW && world_map_kind != MAP_UNDERWATER
            && buttons & PAD_FORWARD) {
            buttons &= ~PAD_DOWN;
        }
        if (IsPlayerOnChocobo()) {
            speed = worldFrameStep * 60;
        } else {
            switch (kind) {
            case KIND_AIRSHIP:
                speed = worldFrameStep * 120;
                break;
            case KIND_PLANE:
                speed = worldFrameStep * 60;
                break;
            case KIND_BUGGY:
                speed = worldFrameStep * 45;
                break;
            default:
                speed = worldFrameStep * 30;
            }
        }
        if (((buttons & PAD_L2 && !(world_last_buttons & PAD_L2)) || (buttons & PAD_R2 && !(world_last_buttons & PAD_R2)))
            && world_view_mode != VIEW_FLYING && world_fixed_slope == 0 && world_map_kind != MAP_UNDERWATER
            && world_map_kind != MAP_SNOWFIELD) {
            SetWorldViewMode(world_view_mode ? 0 : VIEW_LOW);
            world_middle_y_target = world_view_mode == 0 ? 120 : 160;
        }
        if (IsPlayerModelInMask(SUBMARINE_BIT) && world_view_mode == VIEW_LOW && world_map_kind != MAP_UNDERWATER
            && buttons & PAD_FORWARD) {
            buttons |= PAD_UP;
        }
        world_heading = NO_HEADING;
        if (buttons & PAD_LEFT) {
            x = -speed;
            world_heading = -0x400;
        }
        if (buttons & PAD_RIGHT) {
            x = speed;
            world_heading = 0x400;
        }
        if (buttons & PAD_UP) {
            if (world_heading == NO_HEADING) {
                z = -speed;
                world_heading = 0x800;
            } else {
                x = x * 3 >> 2;
                z = speed * -3 >> 2;
                world_heading += world_heading >> 1;
            }
        }
        if (buttons & PAD_DOWN) {
            if (world_heading == NO_HEADING) {
                z = speed;
                world_heading = 0;
            } else {
                x = x * 3 >> 2;
                z = speed * 3 >> 2;
                world_heading -= world_heading >> 1;
            }
        }
        if (world_view_mode == VIEW_LOW || world_view_mode == VIEW_FLYING || world_map_kind == MAP_SNOWFIELD) {
            aside = world_view_mode == VIEW_FLYING && buttons & PAD_STEP_ASIDE;
            if (world_map_kind == MAP_SNOWFIELD) {
                world_view_angle_target += UpdateSnowfield(buttons & PAD_ARROWS,
                    buttons & PAD_FORWARD && !(world_last_buttons & PAD_FORWARD));
            } else if (!aside) {
                turning = (buttons & PAD_L1 ? 1 : 0)
                    + (buttons & (world_view_mode == VIEW_LOW && world_map_kind != MAP_UNDERWATER && buttons & PAD_DOWN
                        ? PAD_RIGHT : PAD_LEFT) ? 1 : 0);
                if (turning) {
                    world_view_angle_target -= worldFrameStep * 8 * turning * (buttons & (PAD_UP | PAD_DOWN) ? 1 : 2)
                        >> (world_map_kind == MAP_UNDERWATER && !(buttons & PAD_L1));
                }
                turning = (buttons & PAD_R1 ? 1 : 0)
                    + (buttons & (world_view_mode == VIEW_LOW && world_map_kind != MAP_UNDERWATER && buttons & PAD_DOWN
                        ? PAD_LEFT : PAD_RIGHT) ? 1 : 0);
                if (turning) {
                    world_view_angle_target += worldFrameStep * 8 * turning * (buttons & (PAD_UP | PAD_DOWN) ? 1 : 2)
                        >> (world_map_kind == MAP_UNDERWATER && !(buttons & PAD_R1));
                }
            }
            if (world_view_angle_target < 0) {
                world_view_angle_target += 0x1000;
            } else if (world_view_angle_target >= 0x1000) {
                world_view_angle_target -= 0x1000;
            }
            lean = 0;
            if (buttons & PAD_LEFT) {
                lean = 128;
            } else if (buttons & PAD_RIGHT) {
                lean = -128;
            }
            if (world_view_mode == VIEW_FLYING || world_map_kind == MAP_UNDERWATER) {
                wanted = buttons & (aside ? PAD_ARROWS : PAD_FORWARD) ? speed : 0;
                world_craft_speed = world_map_kind == MAP_UNDERWATER ? wanted : world_craft_speed * 3 + wanted >> 2;
                if (aside) {
                    x = buttons & PAD_LEFT ? -world_craft_speed : buttons & PAD_RIGHT ? world_craft_speed : 0;
                    z = buttons & PAD_UP ? -world_craft_speed : buttons & PAD_DOWN ? world_craft_speed : 0;
                } else {
                    x = 0;
                    z = -world_craft_speed;
                }
                if (!(buttons & PAD_FORWARD)) {
                    lean = 0;
                }
            } else if (world_heading != NO_HEADING) {
                TurnActiveEntity(world_heading - world_view_angle_target);
            }
            step.vx = x;
            step.vy = 0;
            step.vz = z;
            angles.vx = angles.vz = 0;
            angles.vy = -world_view_angle_target;
            RotMatrix(&angles, &view);
            place.vx = place.vy = place.vz = 0;
            TransMatrix(&view, &place);
            SetRotMatrix(&view);
            SetTransMatrix(&view);
            RotTrans(&step, &moved, &flag);
            x = moved.vx;
            z = moved.vz;
            climb = 0;
            if (world_view_mode == VIEW_FLYING && !aside) {
                GetPlayerEntityPosition(&place);
                if ((buttons & PAD_UP && place.vy > 500 && world_is_high != 0 && GetPlayerTerrain() != 27)
                    || place.vy > world_highest_place) {
                    RaiseActiveEntity(worldFrameStep * -50);
                    climb = 10;
                } else if (buttons & PAD_DOWN && place.vy < world_highest_place - worldFrameStep * 50) {
                    RaiseActiveEntity(worldFrameStep * 50);
                    climb = -10;
                }
            }
            if (world_map_kind == MAP_UNDERWATER) {
                GetPlayerEntityPosition(&place);
                if (buttons & PAD_UP && place.vy > -5000 && world_is_high != 0) {
                    RaiseActiveEntity(worldFrameStep * -30);
                    climb = 10;
                }
                if (buttons & PAD_DOWN && place.vy < -3000) {
                    RaiseActiveEntity(worldFrameStep * 30);
                    climb = -10;
                }
            }
            if (world_view_mode == VIEW_FLYING) {
                shift = (((IsActiveEntityMoving() && ABS(world_lean) >= 16) || lean) << 1 | worldFrameStep == 1) + 3;
                world_climb = world_climb * 3 + climb >> 2;
                world_lean = ((1 << shift) - 1) * world_lean + lean + (1 << (shift - 1)) >> shift;
                SetPlayerEntityTilt(world_climb + 4, world_lean << 2, -world_lean << 1);
            }
            if (!lean && ABS(world_lean) <= 4) {
                world_lean = 0;
            }
            if (world_map_kind != MAP_SNOWFIELD) {
                if (world_heading != NO_HEADING) {
                    world_heading += 0x800;
                    if (world_heading > 0x800) {
                        world_heading -= 0x1000;
                    }
                    if (!(buttons & PAD_DOWN)) {
                        world_heading >>= 1;
                    }
                    world_walk_angle = world_heading;
                } else {
                    world_heading = world_walk_angle;
                }
                TurnActiveEntity(0x800 - world_view_angle_target
                    + (world_view_mode == VIEW_LOW && world_map_kind != MAP_UNDERWATER ? world_heading : 0));
            }
        } else {
            world_lean >>= 1;
            if (world_heading != NO_HEADING) {
                TurnActiveEntity(world_heading);
            }
        }
        if (kind == KIND_BUGGY) {
            if (buttons & PAD_ARROWS) {
                if (!(world_last_buttons & PAD_ARROWS)) {
                    SlideWorldVehiclePitch(8, 32);
                }
            } else if (world_last_buttons & PAD_ARROWS) {
                SlideWorldVehiclePitch(8, 0);
            }
        }
        if (IsPlayerModelInMask(SUBMARINE_BIT) && buttons & PAD_DIVE && !(world_last_buttons & PAD_DIVE)) {
            if (world_map_kind == MAP_UNDERWATER && GetPlayerTerrain() == 3) {
                StartSubmarineRise();
            } else if (GetPlayerTerrain() == 3) {
                StartSubmarineDive();
            }
        }
        if ((buttons & PAD_START && !(world_last_buttons & PAD_START))
            || (buttons & PAD_SELECT && !(world_last_buttons & PAD_SELECT))) {
            SetWorldRadarMode(!world_map_kind ? (GetWorldRadarMode() + 1) % 3 : !GetWorldRadarMode() * 2);
        }
        if (buttons & PAD_MENU && !(world_last_buttons & PAD_MENU) && world_progress == MAP_RUNS) {
            if (kind == KIND_AIRSHIP) {
                CallWorldSystemScript(6);
            } else if (IsPlayerModelInMask(71) && GetPlayerTerrain() != 14) {
                StartWorldFadeOut(16, 1);
                SetWorldPlayerControl(0, 1);
                world_progress = MAP_TO_MENU;
            }
        }
        if (buttons & (PAD_LEFT | PAD_RIGHT | PAD_L1 | PAD_R1)) {
            GetWorldRandom();
        }
        world_last_buttons = buttons;
        if (GetPlayerTerrain() == 14) {
            AddRopeBridgePush(&x, &z);
        }
        if (kind == KIND_PLANE) {
            SetWorldVehicleSound(x | z ? 493 : -493);
        }
        MoveActiveEntity(x, z);
        StopActiveEntityAtOthers();
    }
    if (world_player_can_move == 0 && GetPlayerTerrain() == 14) {
        AddRopeBridgePush(&x, &z);
        MoveActiveEntity(x, z);
        StopActiveEntityAtOthers();
    }
    if (world_view_mode != VIEW_FLYING) {
        world_middle_y = world_middle_y * 3 + world_middle_y_target >> 2;
    }
    if (world_view_angle < world_view_angle_target - 0x800) {
        world_view_angle += 0x1000;
    } else if (world_view_angle > world_view_angle_target + 0x800) {
        world_view_angle -= 0x1000;
    }
    world_view_angle = worldFrameStep == 1 ? world_view_angle * 31 + world_view_angle_target >> 5 : world_view_angle * 15 + world_view_angle_target >> 4;
}

/*
 * @routine world 800A31C0 SetWorldWalkAngle
 * WHAT IT DOES: Keeps an angle of the player's model as the heading last walked, as the view sees it.
 * HOW: Takes the view's turn into account and half a circle off.
 * Entry: the angle. Exit: nothing.
 */
void SetWorldWalkAngle(s16 angle)
{
    s32 behind;

    behind = world_view_angle_target - 0x800;
    world_walk_angle = angle + behind;
}

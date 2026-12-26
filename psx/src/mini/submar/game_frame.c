/* The submarine game itself: the loop that runs a stage, the turn of the view at its end, and the order table's
 * empty ends. */
#include "ff7.h"
#include "gte.h"
#include "submar.h"
#include "submar_gte.h"

extern s16 sub_shake_now_y;                /* the shake's way down: sub_shake_now.y by its own name */

#define TURN_PAUSE_OVER() do { sub_state_flags[0] ^= SUB_PAUSED; } while (0)

/*
 * @routine submar 800A00BC UpdateSubmarine
 * WHAT IT DOES: Plays one stage of the submarine game, from its loading to its end.
 * HOW: First the files are read and everything is set up. Then each turn of the loop is one picture: the lists made
 *      in the turn before are sent, the pause and the question whether to quit are seen to, the player, the ground,
 *      the enemies and the torpedoes are moved and drawn, the clock runs, and the outcome is worked out: 1 won, 2
 *      sunk, 3 out of time, 5 quit. After the outcome is known the loop goes on for a while: the view turns, the
 *      result is shown and the picture fades. Last the sound is brought back to its usual state.
 * Entry: the stage, 0 to 5; 0 is the one of the story. Exit: 1 when the stage was won.
 */
u16 UpdateSubmarine(u8 stage)
{
    DRAWENV *env;
    s32 fire;
    s32 sound;
    s32 message;
    s32 on;
    s32 layer;
    s32 step;
    s32 outcome;
    s32 fade;
    s32 buffer;
    RECT area;

    SetDispMask(0);
    if (stage >= 6) {
        sub_stage_number[0] = 5;
    } else {
        sub_stage_number[0] = stage;
    }
    sub_stage_won = 0;
    sub_state_flags[0] = 0;
    SubPanelPicturesLoad();
    StartSubNoises(sub_stage_number[0]);
    if (sub_stage_number[0] == 0) {
        sound_command.command = 194;
        sound_command.values[0] = 1020;
        sound_command.values[1] = 126;
        sound_command.values[2] = 1;
        RunSoundCommand();
        sound_command.command = 16;
        sound_command.values[0] = (s32)sub_first_sound_data;
        RunSoundCommand();
    } else {
        sound_command.command = 16;
        sound_command.values[0] = (s32)sub_second_sound_data;
        RunSoundCommand();
    }
    SubDisplayInit();
    SubStageLoad(sub_stage_number[0]);
    PlacePlayerSub(&sub_stage.player);
    SubPanelInit();
    sub_draw_buffer[0] = 0;
    LoadSeaHeights();
    if (sub_stage.mineCount > 500) {
        sub_stage.mineCount = 500;
    }
    ScatterSubMines(sub_stage.mineCount);
    ResetTorpedoes();
    SeaMinesList(sub_stage.mineCount);
    PutDispEnv(&sub_display_envs[sub_draw_buffer[0]]);
    PutDrawEnv(&sub_draw_envs[sub_draw_buffer[0]]);
    ClearOTagR(sub_order_tables[sub_draw_buffer[0]], ORDER_ENTRIES);
    MovePlayerSub();
    PlayerSubTouch();
    UpdateSubCamera();
    AimEnemySubs();
    UpdateEnemySubs();
    enemy_frame_packets[sub_draw_buffer[0]][0].tag = 0xFFFFFF;
    UpdateSubHud();
    enemies_may_shoot = 0;
    sub_clock.last = sub_clock.start = VSync(-1);
    sub_clock.limit = sub_stage.timeLimit;
    sub_clock.endTime = sub_stage_number[0] != 0 ? 1200 : 900;
    for (;;) {
        DrawOTag(&sub_order_tables[sub_draw_buffer[0]][sub_order_last]);
        DrawOTag(enemy_frame_packets[sub_draw_buffer[0]]);
        DrawOTag(warning_order_table);
        DrawOTag(panel_order_table);
        sub_draw_buffer[0] = (sub_draw_buffer[0] ^ 1) & 1;
        ClearOTagR(sub_order_tables[sub_draw_buffer[0]], ORDER_ENTRIES);
        SubPadsRead();
        if (sub_state_flags[0] & SUB_ENDED) {
            sub_buttons_before = 0;
            sub_buttons_repeated = 0;
            sub_buttons[0] = 0;
            sub_buttons_pressed[0] = 0;
        } else {
            fire = 0;
            if (!(sub_state_flags[0] & SUB_PAUSED)) {
                fire = sonar_ring_active == 0;
            }
            if (sub_stage.sonarAllowed == 0 && !(sub_buttons[0] & 0x20)) {
                fire = 0;
            }
            if (fire) {
                sonar_ring_active = 1;
                sound_command.command = 40;
                sound_command.values[0] = 64;
                sound_command.values[1] = 405;
                RunSoundCommand();
                panel_sonar_step[0] = 16;
            }
            if (sub_buttons_pressed[0] & 0x800) {
                sound = 153;
                message = 4;
                TURN_PAUSE_OVER();
                on = sub_state_flags[0] & SUB_PAUSED;
                if (on == 0) {
                    sound = 152;
                    message = 0;
                }
                SubPanelPartShow(15, on);
                SubMessageShow(message);
                sound_command.command = sound;
                RunSoundCommand();
                sub_state_flags[0] &= ~(SUB_ASKS_TO_QUIT | SUB_YES_CHOSEN);
            }
        }
        if (sub_stage_number[0] != 0 && (sub_state_flags[0] & SUB_PAUSED) && (sub_buttons_pressed[0] & 0x100)) {
            sound = 0;
            sub_state_flags[0] ^= SUB_ASKS_TO_QUIT;
            sub_state_flags[0] &= ~SUB_YES_CHOSEN;
            SubQuitAnswerShow(0);
            message = 5;
            if (!(sub_state_flags[0] & SUB_ASKS_TO_QUIT)) {
                sound = 1;
                message = 4;
            }
            SubPanelPartShow(15, sound);
            SubMessageShow(message);
        }
        if ((sub_state_flags[0] & (SUB_PAUSED | SUB_ASKS_TO_QUIT)) == 5 && (sub_buttons_pressed[0] & 0xA020)) {
            sound_command.command = 48;
            sound_command.values[0] = 1;
            RunSoundCommand();
            if (sub_buttons_pressed[0] & 0x8000) {
                sub_state_flags[0] |= SUB_YES_CHOSEN;
            } else if (sub_buttons_pressed[0] & 0x2000) {
                sub_state_flags[0] &= ~SUB_YES_CHOSEN;
            } else if (sub_buttons_pressed[0] & 0x20) {
                if (sub_state_flags[0] & SUB_YES_CHOSEN) {
                    sub_outcome[0] = 5;
                    break;
                }
                sub_state_flags[0] &= ~(SUB_ASKS_TO_QUIT | SUB_YES_CHOSEN);
                SubPanelPartShow(15, 1);
                SubMessageShow(4);
            }
            SubQuitAnswerShow(sub_state_flags[0] & SUB_YES_CHOSEN);
        }
        if (!(sub_state_flags[0] & SUB_PAUSED)) {
            SteerPlayerSub();
        }
        UpdateSubCamera();
        gte_SetGeomScreen(sub_view_length);
        DrawPlayerDepthLine();
        sub_model_place.vx = player_sub.pos.vx >> 12;
        sub_model_place.vy = player_sub.pos.vy >> 12;
        sub_model_place.vz = player_sub.pos.vz >> 12;
        sub_model_turn.vx = player_sub.rot.vx;
        sub_model_turn.vy = player_sub.rot.vy;
        sub_model_turn.vz = player_sub.rot.vz;
        SubModelDraw(player_model_packets[sub_draw_buffer[0]], player_sub.model);
        if (!(sub_state_flags[0] & (SUB_PAUSED | SUB_ENDED))) {
            MovePlayerSub();
            PlayerSubTouch();
        }
        gte_SetRotMatrix(&sub_camera_matrix);
        gte_SetTransMatrix(&sub_camera_matrix);
        if (!(sub_state_flags[0] & SUB_PAUSED)) {
            UpdateSeaCells();
        }
        SeaGroundDraw();
        SeaMinesDraw();
        AimEnemySubs();
        gte_SetRotMatrix(&sub_camera_matrix);
        gte_SetTransMatrix(&sub_camera_matrix);
        if (!(sub_state_flags[0] & (SUB_PAUSED | SUB_ENDED))) {
            UpdateEnemySubs();
        }
        LockEnemySub();
        DrawEnemyDepthLines();
        DrawEnemySubs();
        enemy_frame_packets[sub_draw_buffer[0]][0].tag = 0xFFFFFF;
        if (!(sub_state_flags[0] & SUB_ENDED)) {
            DrawEnemyFrames();
        }
        if (!(sub_state_flags[0] & (SUB_PAUSED | SUB_ENDED))) {
            UpdateTorpedoes();
        }
        DrawTorpedoes();
        SeaBedDraw();
        SubOrderTableTrim();
        if (!(sub_state_flags[0] & SUB_PAUSED)) {
            ShakeSubPicture();
        }
        sub_shake_now.x = sub_shake_x;
        sub_shake_now.y = sub_shake_y;
        buffer = sub_draw_buffer[0];
        env = &sub_draw_envs[buffer];
        env->ofs[0] = sub_screen_centre_x[buffer] + sub_shake_now.x;
        env->ofs[1] = sub_screen_centre_y[buffer] + sub_shake_now_y;
        if (!(sub_state_flags[0] & SUB_PAUSED)) {
            if (!(sub_state_flags[0] & SUB_ENDED)) {
                PlayTorpedoNoise();
                PlayEnemySubNoise();
            }
            UpdateSubHud();
        }
        ClearOTag(warning_order_table, 8);
        if (!(sub_state_flags[0] & SUB_ENDED)) {
            SubWarningsShow();
        }
        if (sub_stage_number[0] == 0) {
            if (sub_clock.seconds == 16) {
                sound_command.command = 193;
                sound_command.values[0] = 30;
                sound_command.values[1] = 1;
                RunSoundCommand();
            }
            if (sub_clock.seconds == 17) {
                sound_command.command = 16;
                sound_command.values[0] = (s32)sub_second_sound_data;
                RunSoundCommand();
            }
        }
        if (!(sub_state_flags[0] & SUB_ENDED) && sub_clock.seconds > 17) {
            sound_command.command = 193;
            sound_command.values[0] = 8;
            sound_command.values[1] = sub_warning_volume;
            RunSoundCommand();
        }
        if (sub_clock.seconds == 17) {
            enemies_may_shoot = 1;
        }
        if (sub_clock.played >= 0 && sub_clock.played < 240) {
            layer = sub_clock.played / 16;
            if (layer >= 0 && layer < 14) {
                SubPanelPartShow(layer, 1);
            }
        }
        if (DrawSync(1)) {
            DrawSync(0);
        }
        VSync(2);
        PutDispEnv(&sub_display_envs[sub_draw_buffer[0]]);
        PutDrawEnv(&sub_draw_envs[sub_draw_buffer[0]]);
        SetDispMask(1);
        sub_clock.now = step = VSync(-1);
        step -= sub_clock.last;
        if (sub_state_flags[0] & SUB_PAUSED) {
            step = 0;
        }
        sub_clock.step = step;
        sub_clock.played += step;
        if (!(sub_state_flags[0] & SUB_ENDED)) {
            sub_clock.left = sub_clock.limit - sub_clock.played;
        }
        sub_clock.seconds = sub_clock.played / 60;
        sub_clock.hours = sub_clock.played / 3600;
        sub_clock.last = sub_clock.now;
        if (!(sub_state_flags[0] & SUB_ENDED)) {
            outcome = 0;
            if (sub_stage_number[0] == 0) {
                if (player_sub.hull <= 0) {
                    outcome = 2;
                }
                if (sub_clock.played > sub_clock.limit) {
                    outcome = 3;
                }
                if (!(enemy_subs[0].flags & (ENEMY_MOVES | ENEMY_STOPPED))) {
                    outcome = 1;
                }
                if (enemy_subs_sunk[0] + enemy_subs_sinking[0] >= enemy_sub_total[0]) {
                    outcome = 1;
                }
                if (enemy_subs_sunk[0] >= enemy_sub_total[0]) {
                    outcome = 1;
                }
            } else {
                if (player_sub.hull <= 0) {
                    outcome = 2;
                }
                if (sub_clock.played > sub_clock.limit) {
                    outcome = 3;
                }
                if (enemy_subs_sunk[0] + enemy_subs_sinking[0] >= enemy_sub_total[0]) {
                    outcome = 1;
                }
            }
            sub_outcome[0] = outcome;
            if (outcome == 1) {
                sub_time_bonus = sub_clock.left;
            } else {
                sub_time_bonus = 0;
            }
            switch (outcome) {
            case 2:
                sub_shake_change = -16;
                sub_shake_step[4] += sub_shake_step[0] * 2;
            case 3:
                sub_fade_tile.tile.r0 = 0;
                SubPanelPartShow(19, 1);
            case 1:
                SubMessageShow(outcome);
                StartSubEndView();
                enemies_may_shoot = 0;
                sub_sea_see_through = 1;
                sound_command.command = 185;
                sound_command.values[0] = 300;
                sound_command.values[1] = 0;
                RunSoundCommand();
                sound_command.command = 193;
                sound_command.values[0] = 300;
                sound_command.values[1] = 0;
                RunSoundCommand();
                sub_state_flags[0] |= SUB_ENDED;
                break;
            }
        } else {
            sub_clock.endTime -= sub_clock.step;
            if (sub_stage_number[0] == 0) {
                if (sub_outcome[0] == 3 && sub_clock.endTime <= 450) {
                    SubMessageShow(2);
                }
            } else {
                if (sub_clock.endTime <= 600) {
                    SetSubTargetDigits();
                    SubMessageShow(7);
                }
                if (sub_clock.endTime <= 450) {
                    SetSubScoreDigits();
                    SubSecondMessageShow(6);
                }
            }
            if (sub_stage_number[0] != 0) {
                fade = 1200 - sub_clock.endTime;
                fade = fade * 80 / 1200;
            } else {
                fade = 900 - sub_clock.endTime;
                fade = fade * 80 / 900;
            }
            sub_fade_tile.tile.r0 = fade;
            sub_fade_tile.tile.x0 = -160 - sub_shake_now.x;
            sub_fade_tile.tile.y0 = -150 - sub_shake_now.y;
            if (sub_clock.endTime <= 0) {
                break;
            }
        }
    }
    SetDispMask(0);
    if (sub_outcome[0] == 5) {
        VSync(30);
        sound_command.command = 184;
        sound_command.values[0] = 0;
        RunSoundCommand();
        sound_command.command = 192;
        sound_command.values[0] = 0;
        RunSoundCommand();
        sound_command.command = 152;
        RunSoundCommand();
        VSync(30);
    }
    sound_command.command = 241;
    RunSoundCommand();
    sound_command.command = 240;
    RunSoundCommand();
    sound_command.command = 184;
    sound_command.values[0] = 127;
    RunSoundCommand();
    sound_command.command = 186;
    sound_command.values[0] = 64;
    RunSoundCommand();
    sound_command.command = 192;
    sound_command.values[0] = 127;
    RunSoundCommand();
    VSync(15);
    if (sub_stage_number[0] == 0) {
        if (sub_outcome[0] == 1) {
            sub_stage_won = 1;
        } else {
            sub_stage_won = 0;
        }
    } else {
        if (sub_outcome[0] == 1) {
            sub_stage_won = 1;
        } else {
            sub_stage_won = 0;
        }
    }
    return sub_stage_won;
}

/*
 * @routine submar 800A10E0 StartSubEndView
 * WHAT IT DOES: Starts the turn of the view that ends a stage.
 * HOW: The view goes once around the submarine while its pitch goes to an eighth of a turn, draws back and narrows.
 *      For each value the start, the end and the way between them are kept.
 * Entry: the player's view. Exit: sub_view_change, seen to in the player's half of the program.
 */
void StartSubEndView(void)
{
    s32 to;
    s32 from;
    s16 down;

    from = player_sub.viewRot.vx;
    sub_view_change.start.vx = from;
    down = -0x200;
    sub_view_change.end.vx = down;
    sub_view_change.change.vx = down - from;
    from = player_sub.viewRot.vy;
    sub_view_change.start.vy = from;
    sub_view_change.end.vy = from;
    sub_view_change.change.vy = 0x1000;
    from = player_sub.viewRot.vz;
    sub_view_change.start.vz = from;
    sub_view_change.end.vz = from;
    sub_view_change.change.vz = 0;
    from = player_sub.cameraOffset;
    sub_view_change.startOffset = from;
    to = 0x2800;
    sub_view_change.endOffset = to;
    sub_view_change.changeOffset = to - from;
    from = sub_view_length;
    sub_view_change.startLength = from;
    to = 0x200;
    sub_view_change.endLength = to;
    sub_view_change.changeLength = to - from;
    sub_view_change.progress = 0;
    sub_view_change.step = 16;
    sub_view_change.isChanging = 1;
}

/* An address as a link holds it. */
#define LINK_TO(entry) (((u32)(entry) << 8) >> 8)

/*
 * @routine submar 800A11C4 SubOrderTableTrim
 * WHAT IT DOES: Takes the empty ends off the order table, so that drawing starts at its first full entry.
 * HOW: An empty entry points to the one before it. From the far end the first entry that does not is looked for.
 *      From the near end the same, and the entry before the one found is tied to the table's end.
 * Entry: the order table of the picture. Exit: sub_order_last, where drawing starts, and sub_order_first.
 */
void SubOrderTableTrim(void)
{
    u32 *entry;
    u32 *stop;                       /* the table's start, then its end */
    s32 i;
    s32 last;
    s32 near;

    last = 0;
    entry = &sub_order_tables[sub_draw_buffer[0]][ORDER_ENTRIES - 1];
    stop = sub_order_tables[sub_draw_buffer[0]];
    for (i = ORDER_ENTRIES - 1; entry > stop; i--) {
        if (*entry != LINK_TO(entry) - 4) {
            last = i;
            break;
        }
        entry--;
    }
    near = 0;
    entry = &sub_order_tables[sub_draw_buffer[0]][1];
    if (*entry == LINK_TO(stop)) {
        i = 2;
        stop = &sub_order_tables[sub_draw_buffer[0]][ORDER_ENTRIES - 1];
        entry++;
        for (; entry < stop; i++) {
            if (*entry != LINK_TO(entry) - 4) {
                near = i;
                entry[-1] = LINK_TO(sub_order_tables[sub_draw_buffer[0]]);
                break;
            }
            entry++;
        }
    }
    sub_order_first = near;
    sub_order_last = last;
}

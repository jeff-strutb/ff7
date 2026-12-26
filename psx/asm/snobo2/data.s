# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data snobo2 800A0014 D_800A0014
.section .data.D_800A0014, "aw", @progbits
.globl D_800A0014
D_800A0014:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x14, 0x4

# @data snobo2 800A002C D_800A002C
.section .data.D_800A002C, "aw", @progbits
.globl D_800A002C
D_800A002C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x2C, 0x4

# @data snobo2 800A0094 D_800A0094
.section .data.D_800A0094, "aw", @progbits
.globl D_800A0094
D_800A0094:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x94, 0x2B8
.globl D_800A034C
D_800A034C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x34C, 0x4
.globl D_800A0350
D_800A0350:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x350, 0x70
.globl D_800A03C0
D_800A03C0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3C0, 0x58
.globl D_800A0418
D_800A0418:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x418, 0x30

# @data snobo2 800B8260 saucer_sound_file
.section .data.saucer_sound_file, "aw", @progbits
.globl saucer_sound_file
saucer_sound_file:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18260, 0x4
.globl D_800B8264
D_800B8264:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18264, 0x4
.globl saucer_picture_file
saucer_picture_file:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18268, 0x4
.globl D_800B826C
D_800B826C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1826C, 0x4
.globl saucer_effect_file
saucer_effect_file:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18270, 0x4
.globl D_800B8274
D_800B8274:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18274, 0x4
.globl snowboard_draw_environments
snowboard_draw_environments:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18278, 0xB8
.globl snowboard_display_environments
snowboard_display_environments:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18330, 0x2C
.globl saucer_part_first_pieces
saucer_part_first_pieces:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1835C, 0x1C
.globl saucer_quiet_sound_offset
saucer_quiet_sound_offset:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18378, 0x4
.globl saucer_race_music_offset
saucer_race_music_offset:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1837C, 0x4
.globl saucer_finish_music_offset
saucer_finish_music_offset:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18380, 0x4
.globl saucer_camera_place
saucer_camera_place:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18384, 0x2
.globl D_800B8386
D_800B8386:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18386, 0x2
.globl D_800B8388
D_800B8388:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18388, 0x2
.globl D_800B838A
D_800B838A:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1838A, 0x2
.globl D_800B838C
D_800B838C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1838C, 0x2
.globl D_800B838E
D_800B838E:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1838E, 0x2
.globl D_800B8390
D_800B8390:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18390, 0x4
.globl saucer_camera_start_place
saucer_camera_start_place:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18394, 0x10
.globl saucer_ghost_rides
saucer_ghost_rides:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183A4, 0x2
.globl D_800B83A6
D_800B83A6:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183A6, 0x2
.globl D_800B83A8
D_800B83A8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183A8, 0x4
.globl D_800B83AC
D_800B83AC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183AC, 0x4
.globl D_800B83B0
D_800B83B0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183B0, 0x6
.globl D_800B83B6
D_800B83B6:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183B6, 0x10
.globl D_800B83C6
D_800B83C6:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183C6, 0x10
.globl D_800B83D6
D_800B83D6:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183D6, 0xE
.globl saucer_ghost_look
saucer_ghost_look:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183E4, 0x4
.globl saucer_screen_rect
saucer_screen_rect:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183E8, 0x8
.globl saucer_picture_offsets
saucer_picture_offsets:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x183F0, 0x48
.globl saucer_ghost_models
saucer_ghost_models:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18438, 0x2
.globl D_800B843A
D_800B843A:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1843A, 0x6
.globl saucer_third_ghost_models
saucer_third_ghost_models:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18440, 0x8
.globl saucer_flat_slope_colours
saucer_flat_slope_colours:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18448, 0x4
.globl D_800B844C
D_800B844C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1844C, 0x34
.globl saucer_edge_thing_corners
saucer_edge_thing_corners:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18480, 0xC
.globl ground_search_kinds
ground_search_kinds:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1848C, 0x40
.globl ground_searches
ground_searches:
    .word StayOnPiece
    .word EnterNextPiece
    .word EnterPieceBefore
    .word StayOrEnterNext
    .word EnterFirstWay
    .word EnterSecondWay
    .word StayOrEnterFirstWay
    .word StayOrEnterSecondWay
    .word HitSideOfPiece
.globl saucer_step_camera_kinds
saucer_step_camera_kinds:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x184F0, 0x20
.globl axis_ends
axis_ends:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18510, 0x30
.globl axis_colours
axis_colours:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18540, 0x1
.globl D_800B8541
D_800B8541:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18541, 0x1
.globl D_800B8542
D_800B8542:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18542, 0xA
.globl saucer_sky_bands
saucer_sky_bands:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1854C, 0xC
.globl D_800B8558
D_800B8558:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18558, 0x16
.globl D_800B856E
D_800B856E:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1856E, 0x6A
.globl saucer_course_pieces
saucer_course_pieces:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x185D8, 0x2
.globl D_800B85DA
D_800B85DA:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x185DA, 0x6
.globl D_800B85E0
D_800B85E0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x185E0, 0x230
.globl D_800B8810
D_800B8810:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x18810, 0x1C
.globl D_800B882C
D_800B882C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x1882C, 0xD260
.globl saucer_piece_places
saucer_piece_places:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x25A8C, 0x27C0
.globl saucer_course_parts
saucer_course_parts:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x2824C, 0x2
.globl D_800C824E
D_800C824E:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x2824E, 0x12
.globl D_800C8260
D_800C8260:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x28260, 0x8
    .word saucer_piece_places
    .incbin "orig/psx/img/SNOBO2.BIN", 0x2826C, 0x22
.globl D_800C828E
D_800C828E:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x2828E, 0x40
.globl D_800C82CE
D_800C82CE:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x282CE, 0x9AC0
.globl saucer_pose_frames_left
saucer_pose_frames_left:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x31D8E, 0x2
.globl saucer_pose_number
saucer_pose_number:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x31D90, 0x4
.globl saucer_pose_easings
saucer_pose_easings:
    .word SaucerEaseEvenly
    .word EaseInOut
    .word EaseIn
    .word EaseOut
.globl saucer_rider_model_turn
saucer_rider_model_turn:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x31DA4, 0x12
.globl saucer_is_shadow_shown
saucer_is_shadow_shown:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x31DB6, 0xC006
.globl saucer_rider_models
saucer_rider_models:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DDBC, 0xA8
.globl saucer_rider
saucer_rider:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE64, 0xC
.globl D_800DDE70
D_800DDE70:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE70, 0x2
.globl D_800DDE72
D_800DDE72:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE72, 0x4
.globl D_800DDE76
D_800DDE76:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE76, 0x2
.globl D_800DDE78
D_800DDE78:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE78, 0x4
.globl D_800DDE7C
D_800DDE7C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE7C, 0xC
.globl kept_rider_place
kept_rider_place:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE88, 0x4
.globl D_800DDE8C
D_800DDE8C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE8C, 0x4
.globl D_800DDE90
D_800DDE90:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE90, 0x8
.globl D_800DDE98
D_800DDE98:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE98, 0x4
.globl D_800DDE9C
D_800DDE9C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DE9C, 0x4
.globl D_800DDEA0
D_800DDEA0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEA0, 0x4
.globl D_800DDEA4
D_800DDEA4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEA4, 0x1C
.globl D_800DDEC0
D_800DDEC0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEC0, 0x2
.globl D_800DDEC2
D_800DDEC2:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEC2, 0x2
.globl D_800DDEC4
D_800DDEC4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEC4, 0x4
.globl D_800DDEC8
D_800DDEC8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEC8, 0x2
.globl D_800DDECA
D_800DDECA:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DECA, 0x2
.globl D_800DDECC
D_800DDECC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DECC, 0x4
.globl D_800DDED0
D_800DDED0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DED0, 0x8
.globl D_800DDED8
D_800DDED8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DED8, 0x2
.globl D_800DDEDA
D_800DDEDA:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEDA, 0x2
.globl D_800DDEDC
D_800DDEDC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEDC, 0x14
.globl D_800DDEF0
D_800DDEF0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEF0, 0x2
.globl D_800DDEF2
D_800DDEF2:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEF2, 0x2
.globl D_800DDEF4
D_800DDEF4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DEF4, 0x1C
.globl D_800DDF10
D_800DDF10:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DF10, 0x4
.globl D_800DDF14
D_800DDF14:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DF14, 0x4
.globl D_800DDF18
D_800DDF18:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DF18, 0x4
.globl saucer_script_row_functions
saucer_script_row_functions:
    .word SaucerRowStay
    .word ScriptRiderPose
    .word ScriptRiderLoop
    .word ScriptRiderLoopEnd
    .word ScriptRiderJumpTo
    .word ScriptRiderAwaitEvent
    .word ScriptRiderWait
    .word ScriptRiderStep
    .word ScriptRiderLeap
    .word ScriptRiderAwaitButton
    .word ScriptRiderChoose
    .word ScriptRiderForgetEvent
    .word ScriptRiderSetSignal
    .word RowSound
.globl script_buttons
script_buttons:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DF54, 0x10
.globl script_sound_values
script_sound_values:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DF64, 0x10
.globl saucer_rider_step_functions
saucer_rider_step_functions:
    .word HoldRiderInPlace
    .word SaucerRiderRide
    .word PushRiderOff
    .word RunRiderJump
    .word RunRiderJump
    .word RunRiderJump
    .word RunRiderBigJump
    .word SaucerRiderRide
    .word StumbleRider
    .word StumbleRider
    .word CrashRider
    .word KnockRiderDown
    .word CrashRider
    .word GetRiderUp
    .word CrashRider
    .word GetRiderUp
    .word WaitForRiderStart
    .word SaucerRiderTurnLeft
    .word SaucerRiderTurnRight
    .word HoldRiderStill
    .word HoldRiderStill
    .word HoldRiderStill
    .word BrakeRider
    .word SaucerRiderSpinLeft
    .word SaucerRiderSpinRight
    .word HoldRiderStill
    .word HoldRiderScript
    .word HoldRiderInPlace
    .word StopRiderAtGoal
    .word HoldRiderInPlace
    .word HoldRiderInPlace
    .word HoldRiderInPlace
.globl saucer_shadow_heights
saucer_shadow_heights:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3DFF4, 0x40
.globl bounce_answers
bounce_answers:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3E034, 0x120
.globl saucer_step_board_sounds
saucer_step_board_sounds:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3E154, 0x12B0
.globl saucer_rider_joint_counts
saucer_rider_joint_counts:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F404, 0x8
.globl saucer_rider_joints
saucer_rider_joints:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F40C, 0x194
.globl saucer_rider_parts
saucer_rider_parts:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F5A0, 0xC
.globl saucer_race_time_text
saucer_race_time_text:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F5AC, 0xC
.globl saucer_empty_race_time_text
saucer_empty_race_time_text:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F5B8, 0xC
.globl saucer_best_time_text
saucer_best_time_text:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F5C4, 0xC
.globl saucer_empty_best_time_text
saucer_empty_best_time_text:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F5D0, 0xC
.globl saucer_speed_text
saucer_speed_text:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F5DC, 0x40
.globl saucer_menus
saucer_menus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F61C, 0x70
.globl saucer_result_pictures
saucer_result_pictures:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F68C, 0xC0
.globl saucer_score_line_names
saucer_score_line_names:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F74C, 0x14
.globl saucer_score_line_points
saucer_score_line_points:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F760, 0x14
.globl saucer_score_line_heights
saucer_score_line_heights:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F774, 0x13
.globl D_800DF787
D_800DF787:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F787, 0x9
.globl saucer_ranked_time_text
saucer_ranked_time_text:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F790, 0x1
.globl D_800DF791
D_800DF791:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F791, 0x2
.globl D_800DF793
D_800DF793:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F793, 0x1
.globl D_800DF794
D_800DF794:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F794, 0x2
.globl D_800DF796
D_800DF796:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F796, 0x1
.globl D_800DF797
D_800DF797:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F797, 0x1
.globl D_800DF798
D_800DF798:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F798, 0x4
.globl saucer_empty_ranked_time_text
saucer_empty_ranked_time_text:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F79C, 0xC
.globl saucer_rank_names
saucer_rank_names:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F7A8, 0x1C
.globl saucer_panel_glyphs
saucer_panel_glyphs:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3F7C4, 0x258
.globl decimal_powers
decimal_powers:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FA1C, 0x20
.globl saucer_spray_picture
saucer_spray_picture:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FA3C, 0x4
.globl face_drawers
face_drawers:
    .word DrawShadedFaces
    .word DrawTintedFaces
    .word DrawPictureFaces
    .word DrawSeeThroughFaces
.globl saucer_title_template
saucer_title_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FA50, 0x34
.globl D_800DFA84
D_800DFA84:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FA84, 0x14
.globl saucer_snowman_template
saucer_snowman_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FA98, 0x1C
.globl D_800DFAB4
D_800DFAB4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FAB4, 0x8
.globl D_800DFABC
D_800DFABC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FABC, 0x4
.globl D_800DFAC0
D_800DFAC0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FAC0, 0x4
.globl D_800DFAC4
D_800DFAC4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FAC4, 0x4
.globl D_800DFAC8
D_800DFAC8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FAC8, 0x4
    .word UpdateSlopeSnowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FAD0, 0x10
.globl saucer_big_snowman_template
saucer_big_snowman_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FAE0, 0x1C
.globl D_800DFAFC
D_800DFAFC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FAFC, 0x8
.globl D_800DFB04
D_800DFB04:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB04, 0x4
.globl D_800DFB08
D_800DFB08:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB08, 0x4
.globl D_800DFB0C
D_800DFB0C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB0C, 0x8
    .word UpdateSlopeBigSnowman
.globl D_800DFB18
D_800DFB18:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB18, 0x10
.globl saucer_crossing_moogle_template
saucer_crossing_moogle_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB28, 0x1C
.globl D_800DFB44
D_800DFB44:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB44, 0x8
.globl D_800DFB4C
D_800DFB4C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB4C, 0x4
.globl D_800DFB50
D_800DFB50:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB50, 0x4
.globl D_800DFB54
D_800DFB54:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB54, 0x8
    .word StartSlopeCrosser
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB60, 0x10
.globl saucer_stuck_moogle_template
saucer_stuck_moogle_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB70, 0x24
.globl D_800DFB94
D_800DFB94:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB94, 0x4
.globl D_800DFB98
D_800DFB98:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB98, 0x4
.globl D_800DFB9C
D_800DFB9C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FB9C, 0x8
    .word KickStuckSlopeMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FBA8, 0x10
.globl saucer_stuck_moogle_models
saucer_stuck_moogle_models:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FBB8, 0x8
.globl saucer_racing_moogle_template
saucer_racing_moogle_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FBC0, 0x1C
.globl D_800DFBDC
D_800DFBDC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FBDC, 0x8
.globl D_800DFBE4
D_800DFBE4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FBE4, 0x4
.globl D_800DFBE8
D_800DFBE8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FBE8, 0x4
.globl D_800DFBEC
D_800DFBEC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FBEC, 0x8
    .word StartSlopeRacer
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FBF8, 0x10
.globl saucer_crossing_sled_template
saucer_crossing_sled_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC08, 0x1C
.globl D_800DFC24
D_800DFC24:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC24, 0x8
.globl D_800DFC2C
D_800DFC2C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC2C, 0x4
.globl D_800DFC30
D_800DFC30:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC30, 0x4
.globl D_800DFC34
D_800DFC34:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC34, 0x8
    .word StartSledCrosser
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC40, 0x10
.globl saucer_empty_sled_template
saucer_empty_sled_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC50, 0x1A
.globl D_800DFC6A
D_800DFC6A:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC6A, 0x2
.globl D_800DFC6C
D_800DFC6C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC6C, 0x8
.globl D_800DFC74
D_800DFC74:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC74, 0x4
.globl D_800DFC78
D_800DFC78:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC78, 0x4
.globl D_800DFC7C
D_800DFC7C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC7C, 0x8
    .word ThrowSlopeSled
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC88, 0x10
.globl saucer_racing_sled_template
saucer_racing_sled_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FC98, 0x1C
.globl D_800DFCB4
D_800DFCB4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FCB4, 0x8
.globl D_800DFCBC
D_800DFCBC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FCBC, 0x4
.globl D_800DFCC0
D_800DFCC0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FCC0, 0x4
.globl D_800DFCC4
D_800DFCC4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FCC4, 0x8
    .word StartSledRacer
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FCD0, 0x10
.globl saucer_dome_template
saucer_dome_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FCE0, 0x1C
.globl D_800DFCFC
D_800DFCFC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FCFC, 0x8
.globl D_800DFD04
D_800DFD04:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD04, 0x4
.globl D_800DFD08
D_800DFD08:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD08, 0x4
.globl D_800DFD0C
D_800DFD0C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD0C, 0x8
    .word BreakSlopeDome
.globl D_800DFD18
D_800DFD18:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD18, 0x10
.globl saucer_table_moogle_template
saucer_table_moogle_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD28, 0x2
.globl D_800DFD2A
D_800DFD2A:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD2A, 0x22
.globl D_800DFD4C
D_800DFD4C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD4C, 0x4
.globl D_800DFD50
D_800DFD50:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD50, 0x4
.globl D_800DFD54
D_800DFD54:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD54, 0x4
.globl D_800DFD58
D_800DFD58:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD58, 0x4
.globl D_800DFD5C
D_800DFD5C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD5C, 0x14
.globl saucer_thrown_moogle_template
saucer_thrown_moogle_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD70, 0x24
.globl D_800DFD94
D_800DFD94:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FD94, 0x10
    .word ThrowSlopeMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FDA8, 0x10
.globl saucer_running_moogle_template
saucer_running_moogle_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FDB8, 0x24
.globl D_800DFDDC
D_800DFDDC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FDDC, 0x10
    .word LandDomeMoogle
.globl D_800DFDF0
D_800DFDF0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FDF0, 0x10
.globl saucer_snowball_template
saucer_snowball_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE00, 0x10
.globl D_800DFE10
D_800DFE10:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE10, 0x2
.globl D_800DFE12
D_800DFE12:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE12, 0x2
.globl D_800DFE14
D_800DFE14:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE14, 0x8
.globl D_800DFE1C
D_800DFE1C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE1C, 0x8
.globl D_800DFE24
D_800DFE24:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE24, 0x4
.globl D_800DFE28
D_800DFE28:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE28, 0x4
.globl D_800DFE2C
D_800DFE2C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE2C, 0x8
    .word RollSlopeSnowball
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE38, 0x10
.globl saucer_snowball_moogle_template
saucer_snowball_moogle_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE48, 0x1C
.globl D_800DFE64
D_800DFE64:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE64, 0xC
.globl D_800DFE70
D_800DFE70:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE70, 0x20
.globl saucer_running_moogle_models
saucer_running_moogle_models:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE90, 0xC
.globl saucer_sign_moogle_template
saucer_sign_moogle_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FE9C, 0x1C
.globl D_800DFEB8
D_800DFEB8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FEB8, 0x8
.globl D_800DFEC0
D_800DFEC0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FEC0, 0x4
.globl D_800DFEC4
D_800DFEC4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FEC4, 0x4
.globl D_800DFEC8
D_800DFEC8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FEC8, 0x4
.globl D_800DFECC
D_800DFECC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FECC, 0x4
    .word UpdateSignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FED4, 0x10
.globl saucer_balloon_template
saucer_balloon_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FEE4, 0xC
.globl D_800DFEF0
D_800DFEF0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FEF0, 0x10
.globl D_800DFF00
D_800DFF00:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF00, 0x8
.globl D_800DFF08
D_800DFF08:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF08, 0x4
.globl D_800DFF0C
D_800DFF0C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF0C, 0x4
.globl D_800DFF10
D_800DFF10:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF10, 0x8
    .word UpdateSlopeBalloon
.globl D_800DFF1C
D_800DFF1C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF1C, 0x10
.globl saucer_balloon_points
saucer_balloon_points:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF2C, 0xC
.globl saucer_course_1_tree_template
saucer_course_1_tree_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF38, 0x1C
.globl D_800DFF54
D_800DFF54:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF54, 0x8
.globl D_800DFF5C
D_800DFF5C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF5C, 0x4
.globl D_800DFF60
D_800DFF60:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF60, 0x4
.globl D_800DFF64
D_800DFF64:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF64, 0x8
    .word UpdateStoryTree
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF70, 0x10
.globl saucer_course_2_tree_template
saucer_course_2_tree_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF80, 0x1C
.globl D_800DFF9C
D_800DFF9C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FF9C, 0x8
.globl D_800DFFA4
D_800DFFA4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFA4, 0x4
.globl D_800DFFA8
D_800DFFA8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFA8, 0x4
.globl D_800DFFAC
D_800DFFAC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFAC, 0x8
    .word WaitForHitOnCourse2Tree
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFB8, 0x10
.globl saucer_banner_template
saucer_banner_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFC8, 0x2
.globl D_800DFFCA
D_800DFFCA:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFCA, 0x1A
.globl D_800DFFE4
D_800DFFE4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFE4, 0x8
.globl D_800DFFEC
D_800DFFEC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFEC, 0x4
.globl D_800DFFF0
D_800DFFF0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFF0, 0x4
.globl D_800DFFF4
D_800DFFF4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x3FFF4, 0x1C
.globl saucer_rock_spire_template
saucer_rock_spire_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40010, 0x1C
.globl D_800E002C
D_800E002C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4002C, 0x8
.globl D_800E0034
D_800E0034:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40034, 0x4
.globl D_800E0038
D_800E0038:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40038, 0x4
.globl D_800E003C
D_800E003C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4003C, 0x8
    .word UpdateStoryRock
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40048, 0x10
.globl saucer_ice_rock_template
saucer_ice_rock_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40058, 0x10
.globl D_800E0068
D_800E0068:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40068, 0xC
.globl D_800E0074
D_800E0074:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40074, 0x8
.globl D_800E007C
D_800E007C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4007C, 0x4
.globl D_800E0080
D_800E0080:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40080, 0x4
.globl D_800E0084
D_800E0084:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40084, 0x8
    .word UpdateStoryRock
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40090, 0x10
.globl saucer_cactus_template
saucer_cactus_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x400A0, 0x1C
.globl D_800E00BC
D_800E00BC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x400BC, 0x8
.globl D_800E00C4
D_800E00C4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x400C4, 0x4
.globl D_800E00C8
D_800E00C8:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x400C8, 0x4
.globl D_800E00CC
D_800E00CC:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x400CC, 0x8
    .word UpdateSlopeCactus
    .incbin "orig/psx/img/SNOBO2.BIN", 0x400D8, 0x10
.globl saucer_hanging_ice_template
saucer_hanging_ice_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x400E8, 0x1C
.globl D_800E0104
D_800E0104:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40104, 0x8
.globl D_800E010C
D_800E010C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4010C, 0x4
.globl D_800E0110
D_800E0110:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40110, 0x4
.globl D_800E0114
D_800E0114:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40114, 0x4
.globl D_800E0118
D_800E0118:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40118, 0x4
.globl D_800E011C
D_800E011C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4011C, 0x4
.globl D_800E0120
D_800E0120:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40120, 0x10
.globl saucer_circling_cube_template
saucer_circling_cube_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40130, 0x1C
.globl D_800E014C
D_800E014C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4014C, 0x8
.globl D_800E0154
D_800E0154:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40154, 0x4
.globl D_800E0158
D_800E0158:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40158, 0x4
.globl D_800E015C
D_800E015C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4015C, 0x8
    .word MoveCirclingCube
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40168, 0x10
.globl saucer_floating_cube_template
saucer_floating_cube_template:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40178, 0x1C
.globl D_800E0194
D_800E0194:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40194, 0x8
.globl D_800E019C
D_800E019C:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4019C, 0x4
.globl D_800E01A0
D_800E01A0:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401A0, 0x4
.globl D_800E01A4
D_800E01A4:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401A4, 0x8
    .word MoveFloatingCube
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401B0, 0x10
.globl saucer_time_attack_balloon
saucer_time_attack_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401C0, 0xC
.globl saucer_piece_12_banner
saucer_piece_12_banner:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401CC, 0xC
.globl saucer_piece_12_balloon
saucer_piece_12_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401D8, 0xC
.globl saucer_piece_18_balloon
saucer_piece_18_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401E4, 0xC
.globl saucer_piece_22_balloon
saucer_piece_22_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401F0, 0xC
.globl saucer_piece_29_balloon
saucer_piece_29_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x401FC, 0xC
.globl saucer_piece_35_balloon
saucer_piece_35_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40208, 0xC
.globl saucer_piece_40_balloon
saucer_piece_40_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40214, 0xC
.globl saucer_piece_48_balloon
saucer_piece_48_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40220, 0xC
.globl saucer_piece_53_balloon
saucer_piece_53_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4022C, 0xC
.globl saucer_piece_56_balloon
saucer_piece_56_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40238, 0xC
.globl saucer_piece_59_balloon
saucer_piece_59_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40244, 0xC
.globl saucer_piece_66_balloon
saucer_piece_66_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40250, 0xC
.globl saucer_piece_70_balloon
saucer_piece_70_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4025C, 0xC
.globl saucer_piece_76_balloon
saucer_piece_76_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40268, 0xC
.globl saucer_piece_82_balloon
saucer_piece_82_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40274, 0xC
.globl saucer_piece_90_balloon
saucer_piece_90_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40280, 0xC
.globl saucer_piece_99_balloon
saucer_piece_99_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4028C, 0xC
.globl saucer_piece_106_balloon
saucer_piece_106_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40298, 0xC
.globl saucer_piece_108_sign_moogle
saucer_piece_108_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x402A4, 0xC
.globl saucer_piece_112_snowman
saucer_piece_112_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x402B0, 0xC
.globl saucer_piece_113_snowmen
saucer_piece_113_snowmen:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x402BC, 0x14
.globl saucer_piece_113_balloon
saucer_piece_113_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x402D0, 0xC
.globl saucer_piece_119_balloon
saucer_piece_119_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x402DC, 0xC
.globl saucer_piece_125_balloon
saucer_piece_125_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x402E8, 0xC
.globl saucer_piece_137_balloon
saucer_piece_137_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x402F4, 0xC
.globl saucer_piece_140_balloon
saucer_piece_140_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40300, 0xC
.globl saucer_piece_142_crossing_moogle
saucer_piece_142_crossing_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4030C, 0x8
.globl saucer_piece_142_tree
saucer_piece_142_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40314, 0xC
.globl saucer_piece_143_crossing_moogle
saucer_piece_143_crossing_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40320, 0x8
.globl saucer_piece_143_tree
saucer_piece_143_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40328, 0xC
.globl saucer_piece_148_balloon
saucer_piece_148_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40334, 0xC
.globl saucer_piece_149_dome
saucer_piece_149_dome:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40340, 0xC
.globl saucer_piece_149_racing_moogle
saucer_piece_149_racing_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4034C, 0xC
.globl saucer_piece_150_dome
saucer_piece_150_dome:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40358, 0xC
.globl saucer_piece_150_racing_moogle
saucer_piece_150_racing_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40364, 0xC
.globl saucer_piece_154_balloon
saucer_piece_154_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40370, 0xC
.globl saucer_piece_159_balloon
saucer_piece_159_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4037C, 0xC
.globl saucer_piece_167_balloon
saucer_piece_167_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40388, 0xC
.globl saucer_piece_168_trees
saucer_piece_168_trees:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40394, 0x34
.globl saucer_piece_169_trees
saucer_piece_169_trees:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x403C8, 0x3C
.globl saucer_piece_172_crossing_sled
saucer_piece_172_crossing_sled:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40404, 0x8
.globl saucer_piece_172_tree
saucer_piece_172_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4040C, 0xC
.globl saucer_piece_173_crossing_sled
saucer_piece_173_crossing_sled:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40418, 0x8
.globl saucer_piece_173_tree
saucer_piece_173_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40420, 0xC
.globl saucer_piece_174_balloon
saucer_piece_174_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4042C, 0xC
.globl saucer_piece_178_balloon
saucer_piece_178_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40438, 0xC
.globl saucer_piece_179_dome
saucer_piece_179_dome:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40444, 0xC
.globl saucer_piece_179_racing_sled
saucer_piece_179_racing_sled:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40450, 0xC
.globl saucer_piece_180_dome
saucer_piece_180_dome:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4045C, 0xC
.globl saucer_piece_180_racing_sled
saucer_piece_180_racing_sled:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40468, 0xC
.globl saucer_piece_181_dome
saucer_piece_181_dome:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40474, 0xC
.globl saucer_piece_181_racing_sled
saucer_piece_181_racing_sled:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40480, 0xC
.globl saucer_piece_184_balloon
saucer_piece_184_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4048C, 0xC
.globl saucer_piece_194_dome
saucer_piece_194_dome:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40498, 0xC
.globl saucer_piece_195_domes
saucer_piece_195_domes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x404A4, 0x14
.globl saucer_piece_196_domes
saucer_piece_196_domes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x404B8, 0x14
.globl saucer_piece_197_domes
saucer_piece_197_domes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x404CC, 0x14
.globl saucer_piece_200_balloon
saucer_piece_200_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x404E0, 0xC
.globl saucer_piece_204_balloon
saucer_piece_204_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x404EC, 0xC
.globl saucer_piece_205_banner
saucer_piece_205_banner:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x404F8, 0xC
.globl saucer_piece_206_banner
saucer_piece_206_banner:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40504, 0xC
.globl saucer_piece_219_banner
saucer_piece_219_banner:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40510, 0xC
.globl saucer_piece_219_first_balloon
saucer_piece_219_first_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4051C, 0xC
.globl saucer_piece_219_rock_spire
saucer_piece_219_rock_spire:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40528, 0x8
.globl saucer_piece_219_second_balloon
saucer_piece_219_second_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40530, 0xC
.globl saucer_piece_221_rock_spire
saucer_piece_221_rock_spire:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4053C, 0x8
.globl saucer_piece_221_balloon
saucer_piece_221_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40544, 0xC
.globl saucer_piece_222_rock_spire
saucer_piece_222_rock_spire:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40550, 0x8
.globl saucer_piece_224_rock_spire
saucer_piece_224_rock_spire:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40558, 0x8
.globl saucer_piece_225_rock_spire
saucer_piece_225_rock_spire:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40560, 0x8
.globl saucer_piece_226_rock_spire
saucer_piece_226_rock_spire:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40568, 0x8
.globl saucer_piece_226_balloon
saucer_piece_226_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40570, 0xC
.globl saucer_piece_227_rock_spire
saucer_piece_227_rock_spire:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4057C, 0x8
.globl saucer_piece_228_rock_spire
saucer_piece_228_rock_spire:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40584, 0x8
.globl saucer_piece_229_rock_spires
saucer_piece_229_rock_spires:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4058C, 0x10
.globl saucer_piece_233_balloon
saucer_piece_233_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4059C, 0xC
.globl saucer_piece_237_cactus
saucer_piece_237_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405A8, 0x8
.globl saucer_piece_238_cactus
saucer_piece_238_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405B0, 0x8
.globl saucer_piece_239_cactus
saucer_piece_239_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405B8, 0x8
.globl saucer_piece_240_cactus
saucer_piece_240_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405C0, 0x8
.globl saucer_piece_241_cactus
saucer_piece_241_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405C8, 0x8
.globl saucer_piece_242_balloon
saucer_piece_242_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405D0, 0xC
.globl saucer_piece_242_cactus
saucer_piece_242_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405DC, 0x8
.globl saucer_piece_243_cactus
saucer_piece_243_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405E4, 0x8
.globl saucer_piece_244_cactus
saucer_piece_244_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405EC, 0x8
.globl saucer_piece_245_cactus
saucer_piece_245_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405F4, 0x8
.globl saucer_piece_248_balloon
saucer_piece_248_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x405FC, 0xC
.globl saucer_piece_252_cactus
saucer_piece_252_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40608, 0x8
.globl saucer_piece_253_cacti
saucer_piece_253_cacti:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40610, 0x10
.globl saucer_piece_254_balloon
saucer_piece_254_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40620, 0xC
.globl saucer_piece_255_cacti
saucer_piece_255_cacti:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4062C, 0x10
.globl saucer_piece_256_cactus
saucer_piece_256_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4063C, 0x8
.globl saucer_piece_257_cacti
saucer_piece_257_cacti:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40644, 0x10
.globl saucer_piece_258_cacti
saucer_piece_258_cacti:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40654, 0x10
.globl saucer_piece_259_cactus
saucer_piece_259_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40664, 0x8
.globl saucer_piece_260_cacti
saucer_piece_260_cacti:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4066C, 0x10
.globl saucer_piece_260_balloon
saucer_piece_260_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4067C, 0xC
.globl saucer_piece_261_cactus
saucer_piece_261_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40688, 0x8
.globl saucer_piece_262_cactus
saucer_piece_262_cactus:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40690, 0x8
.globl saucer_piece_265_balloon
saucer_piece_265_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40698, 0xC
.globl saucer_piece_269_cacti
saucer_piece_269_cacti:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x406A4, 0x18
.globl saucer_piece_271_balloon
saucer_piece_271_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x406BC, 0xC
.globl saucer_piece_272_cacti
saucer_piece_272_cacti:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x406C8, 0x18
.globl saucer_piece_274_balloon
saucer_piece_274_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x406E0, 0xC
.globl saucer_piece_275_cacti
saucer_piece_275_cacti:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x406EC, 0x18
.globl saucer_piece_281_balloon
saucer_piece_281_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40704, 0xC
.globl saucer_piece_286_balloon
saucer_piece_286_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40710, 0xC
.globl saucer_piece_295_balloon
saucer_piece_295_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4071C, 0xC
.globl saucer_piece_301_balloon
saucer_piece_301_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40728, 0xC
.globl saucer_piece_301_circling_cubes
saucer_piece_301_circling_cubes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40734, 0x14
.globl saucer_piece_302_floating_cubes
saucer_piece_302_floating_cubes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40748, 0x1C
.globl saucer_piece_303_floating_cubes
saucer_piece_303_floating_cubes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40764, 0x1C
.globl saucer_piece_304_floating_cubes
saucer_piece_304_floating_cubes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40780, 0x1C
.globl saucer_piece_305_floating_cubes
saucer_piece_305_floating_cubes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4079C, 0x1C
.globl saucer_piece_306_floating_cube
saucer_piece_306_floating_cube:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x407B8, 0x10
.globl saucer_piece_307_floating_cubes
saucer_piece_307_floating_cubes:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x407C8, 0x1C
.globl saucer_piece_309_sign_moogle
saucer_piece_309_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x407E4, 0xC
.globl saucer_piece_309_balloon
saucer_piece_309_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x407F0, 0xC
.globl saucer_piece_309_snowmen
saucer_piece_309_snowmen:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x407FC, 0x14
.globl saucer_piece_314_big_snowman
saucer_piece_314_big_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40810, 0xC
.globl saucer_piece_317_snowman
saucer_piece_317_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4081C, 0xC
.globl saucer_piece_318_balloon
saucer_piece_318_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40828, 0xC
.globl saucer_piece_319_snowman
saucer_piece_319_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40834, 0xC
.globl saucer_piece_323_balloon
saucer_piece_323_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40840, 0xC
.globl saucer_piece_323_snowman
saucer_piece_323_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4084C, 0xC
.globl saucer_piece_326_snowman
saucer_piece_326_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40858, 0xC
.globl saucer_piece_328_balloon
saucer_piece_328_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40864, 0xC
.globl saucer_piece_328_snowmen
saucer_piece_328_snowmen:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40870, 0x14
.globl saucer_piece_332_tree
saucer_piece_332_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40884, 0xC
.globl saucer_piece_333_tree
saucer_piece_333_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40890, 0xC
.globl saucer_piece_334_tree
saucer_piece_334_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4089C, 0xC
.globl saucer_piece_335_tree
saucer_piece_335_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x408A8, 0xC
.globl saucer_piece_336_tree
saucer_piece_336_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x408B4, 0xC
.globl saucer_piece_337_tree
saucer_piece_337_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x408C0, 0xC
.globl saucer_piece_338_tree
saucer_piece_338_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x408CC, 0xC
.globl saucer_piece_339_trees
saucer_piece_339_trees:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x408D8, 0x14
.globl saucer_piece_340_trees
saucer_piece_340_trees:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x408EC, 0x14
.globl saucer_piece_340_balloon
saucer_piece_340_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40900, 0xC
.globl saucer_piece_341_tree
saucer_piece_341_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4090C, 0xC
.globl saucer_piece_342_tree
saucer_piece_342_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40918, 0xC
.globl saucer_piece_343_tree
saucer_piece_343_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40924, 0xC
.globl saucer_piece_344_tree
saucer_piece_344_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40930, 0xC
.globl saucer_piece_345_tree
saucer_piece_345_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4093C, 0xC
.globl saucer_piece_346_trees
saucer_piece_346_trees:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40948, 0x14
.globl saucer_piece_347_tree
saucer_piece_347_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4095C, 0xC
.globl saucer_piece_348_tree
saucer_piece_348_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40968, 0xC
.globl saucer_piece_349_tree
saucer_piece_349_tree:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40974, 0xC
.globl saucer_piece_350_balloon
saucer_piece_350_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40980, 0xC
.globl saucer_piece_350_big_snowman
saucer_piece_350_big_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4098C, 0xC
.globl saucer_piece_355_balloon
saucer_piece_355_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40998, 0xC
.globl saucer_piece_356_sign_moogle
saucer_piece_356_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x409A4, 0xC
.globl saucer_piece_360_balloon
saucer_piece_360_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x409B0, 0xC
.globl saucer_piece_361_sign_moogle
saucer_piece_361_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x409BC, 0xC
.globl saucer_piece_364_big_snowman
saucer_piece_364_big_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x409C8, 0xC
.globl saucer_piece_366_sign_moogle
saucer_piece_366_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x409D4, 0xC
.globl saucer_piece_371_balloon
saucer_piece_371_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x409E0, 0xC
.globl saucer_piece_373_sign_moogle
saucer_piece_373_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x409EC, 0xC
.globl saucer_piece_378_big_snowman
saucer_piece_378_big_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x409F8, 0xC
.globl saucer_piece_380_sign_moogle
saucer_piece_380_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A04, 0xC
.globl saucer_piece_384_balloon
saucer_piece_384_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A10, 0xC
.globl saucer_piece_385_sign_moogle
saucer_piece_385_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A1C, 0xC
.globl saucer_piece_390_balloon
saucer_piece_390_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A28, 0xC
.globl saucer_piece_393_balloon
saucer_piece_393_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A34, 0xC
.globl saucer_piece_396_balloon
saucer_piece_396_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A40, 0xC
.globl saucer_piece_402_balloon
saucer_piece_402_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A4C, 0xC
.globl saucer_piece_407_sign_moogle
saucer_piece_407_sign_moogle:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A58, 0xC
.globl saucer_piece_410_snowman
saucer_piece_410_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A64, 0xC
.globl saucer_piece_416_big_snowmen
saucer_piece_416_big_snowmen:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A70, 0x14
.globl saucer_piece_418_balloon
saucer_piece_418_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A84, 0xC
.globl saucer_piece_420_banner
saucer_piece_420_banner:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A90, 0xC
.globl saucer_piece_421_banner
saucer_piece_421_banner:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40A9C, 0xC
.globl saucer_piece_425_banner
saucer_piece_425_banner:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40AA8, 0xC
.globl saucer_piece_425_balloon
saucer_piece_425_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40AB4, 0xC
.globl saucer_piece_431_balloons
saucer_piece_431_balloons:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40AC0, 0x14
.globl saucer_piece_432_balloons
saucer_piece_432_balloons:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40AD4, 0x14
.globl saucer_piece_433_balloons
saucer_piece_433_balloons:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40AE8, 0x14
.globl saucer_piece_434_balloons
saucer_piece_434_balloons:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40AFC, 0x14
.globl saucer_piece_437_balloon
saucer_piece_437_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B10, 0xC
.globl saucer_piece_454_balloon
saucer_piece_454_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B1C, 0xC
.globl saucer_piece_459_balloon
saucer_piece_459_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B28, 0xC
.globl saucer_piece_463_balloon
saucer_piece_463_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B34, 0xC
.globl saucer_piece_467_balloon
saucer_piece_467_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B40, 0xC
.globl saucer_piece_473_snowman
saucer_piece_473_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B4C, 0xC
.globl saucer_piece_488_balloon
saucer_piece_488_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B58, 0xC
.globl saucer_piece_493_hanging_ice
saucer_piece_493_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B64, 0x10
.globl saucer_piece_494_hanging_ice
saucer_piece_494_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B74, 0x10
.globl saucer_piece_495_hanging_ice
saucer_piece_495_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B84, 0x10
.globl saucer_piece_496_hanging_ice
saucer_piece_496_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40B94, 0x10
.globl saucer_piece_497_hanging_ice
saucer_piece_497_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40BA4, 0x10
.globl saucer_piece_498_hanging_ice
saucer_piece_498_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40BB4, 0x10
.globl saucer_piece_499_hanging_ice
saucer_piece_499_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40BC4, 0x10
.globl saucer_piece_500_hanging_ice
saucer_piece_500_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40BD4, 0x10
.globl saucer_piece_501_hanging_ice
saucer_piece_501_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40BE4, 0x10
.globl saucer_piece_502_hanging_ice
saucer_piece_502_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40BF4, 0x10
.globl saucer_piece_503_hanging_ice
saucer_piece_503_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C04, 0x10
.globl saucer_piece_504_hanging_ice
saucer_piece_504_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C14, 0x10
.globl saucer_piece_505_hanging_ice
saucer_piece_505_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C24, 0x10
.globl saucer_piece_506_hanging_ice
saucer_piece_506_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C34, 0x10
.globl saucer_piece_507_hanging_ice
saucer_piece_507_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C44, 0x10
.globl saucer_piece_508_hanging_ice
saucer_piece_508_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C54, 0x10
.globl saucer_piece_509_hanging_ice
saucer_piece_509_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C64, 0x10
.globl saucer_piece_510_hanging_ice
saucer_piece_510_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C74, 0x10
.globl saucer_piece_513_hanging_ice
saucer_piece_513_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C84, 0x10
.globl saucer_piece_513_balloon
saucer_piece_513_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40C94, 0xC
.globl saucer_piece_514_hanging_ice
saucer_piece_514_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40CA0, 0x10
.globl saucer_piece_515_hanging_ice
saucer_piece_515_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40CB0, 0x10
.globl saucer_piece_516_hanging_ice
saucer_piece_516_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40CC0, 0x10
.globl saucer_piece_519_hanging_ice
saucer_piece_519_hanging_ice:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40CD0, 0x10
.globl saucer_piece_519_balloon
saucer_piece_519_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40CE0, 0xC
.globl saucer_piece_532_balloon
saucer_piece_532_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40CEC, 0xC
.globl saucer_piece_537_ice_rock
saucer_piece_537_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40CF8, 0xC
.globl saucer_piece_540_ice_rock
saucer_piece_540_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D04, 0xC
.globl saucer_piece_540_balloon
saucer_piece_540_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D10, 0xC
.globl saucer_piece_543_ice_rock
saucer_piece_543_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D1C, 0xC
.globl saucer_piece_544_ice_rock
saucer_piece_544_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D28, 0xC
.globl saucer_piece_545_ice_rock
saucer_piece_545_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D34, 0xC
.globl saucer_piece_546_balloon
saucer_piece_546_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D40, 0xC
.globl saucer_piece_549_ice_rock
saucer_piece_549_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D4C, 0xC
.globl saucer_piece_552_ice_rock
saucer_piece_552_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D58, 0xC
.globl saucer_piece_553_ice_rock
saucer_piece_553_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D64, 0xC
.globl saucer_piece_553_balloon
saucer_piece_553_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D70, 0xC
.globl saucer_piece_560_ice_rock
saucer_piece_560_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D7C, 0xC
.globl saucer_piece_561_ice_rock
saucer_piece_561_ice_rock:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D88, 0xC
.globl saucer_piece_561_balloon
saucer_piece_561_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40D94, 0xC
.globl saucer_piece_563_ice_rocks
saucer_piece_563_ice_rocks:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40DA0, 0x14
.globl saucer_piece_574_snowman
saucer_piece_574_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40DB4, 0xC
.globl saucer_piece_575_balloon
saucer_piece_575_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40DC0, 0xC
.globl saucer_piece_576_snowman
saucer_piece_576_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40DCC, 0xC
.globl saucer_piece_577_snowman
saucer_piece_577_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40DD8, 0xC
.globl saucer_piece_578_balloon
saucer_piece_578_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40DE4, 0xC
.globl saucer_piece_579_snowman
saucer_piece_579_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40DF0, 0xC
.globl saucer_piece_580_snowman
saucer_piece_580_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40DFC, 0xC
.globl saucer_piece_581_balloon
saucer_piece_581_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E08, 0xC
.globl saucer_piece_582_snowman
saucer_piece_582_snowman:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E14, 0xC
.globl saucer_piece_589_balloon
saucer_piece_589_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E20, 0xC
.globl saucer_piece_603_snowball
saucer_piece_603_snowball:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E2C, 0x10
.globl saucer_piece_603_balloon
saucer_piece_603_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E3C, 0xC
.globl saucer_piece_607_snowball
saucer_piece_607_snowball:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E48, 0x10
.globl saucer_piece_611_snowballs
saucer_piece_611_snowballs:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E58, 0x20
.globl saucer_piece_611_balloon
saucer_piece_611_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E78, 0xC
.globl saucer_piece_616_snowball
saucer_piece_616_snowball:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E84, 0x10
.globl saucer_piece_620_snowballs
saucer_piece_620_snowballs:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40E94, 0x20
.globl saucer_piece_620_balloon
saucer_piece_620_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40EB4, 0xC
.globl saucer_piece_627_snowball
saucer_piece_627_snowball:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40EC0, 0x10
.globl saucer_piece_627_balloon
saucer_piece_627_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40ED0, 0xC
.globl saucer_piece_631_snowball
saucer_piece_631_snowball:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40EDC, 0x10
.globl saucer_piece_634_balloon
saucer_piece_634_balloon:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40EEC, 0xC
.globl saucer_piece_635_banner
saucer_piece_635_banner:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40EF8, 0xC
.globl saucer_piece_routines
saucer_piece_routines:
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40F04, 0xC
    .word PlaceSlopeTimeAttackBalloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40F14, 0x20
    .word PlaceCourse1Start
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40F38, 0x14
    .word PlaceCourse1Piece18Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40F50, 0xC
    .word PlaceCourse1Piece22Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40F60, 0x18
    .word PlaceCourse1Piece29Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40F7C, 0x14
    .word PlaceCourse1Piece35Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40F94, 0x10
    .word PlaceCourse1Piece40Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40FA8, 0x1C
    .word PlaceCourse1Piece48Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40FC8, 0x10
    .word PlaceCourse1Piece53Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40FDC, 0x8
    .word PlaceCourse1Piece56Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40FE8, 0x8
    .word PlaceCourse1Piece59Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x40FF4, 0x18
    .word PlaceCourse1Piece66Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41010, 0xC
    .word PlaceCourse1Piece70Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41020, 0x14
    .word PlaceCourse1Piece76Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41038, 0x14
    .word PlaceCourse1Piece82Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41050, 0x1C
    .word PlaceCourse1Piece90Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41070, 0x20
    .word PlaceCourse1Piece99Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41094, 0x18
    .word PlaceCourse1Piece106Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x410B0, 0x4
    .word PlaceCourse1Piece108SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x410B8, 0xC
    .word PlaceCourse1Piece112Snowman
    .word PlaceCourse1Piece113Snowmen
    .incbin "orig/psx/img/SNOBO2.BIN", 0x410CC, 0x14
    .word PlaceCourse1Piece119Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x410E4, 0x14
    .word PlaceCourse1Piece125Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x410FC, 0x2C
    .word PlaceCourse1Piece137Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4112C, 0x8
    .word PlaceCourse1Piece140Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41138, 0x4
    .word PlaceCourse1Piece142CrossingMoogle
    .word PlaceCourse1Piece143CrossingMoogle
    .word PlaceCourse1Piece142CrossingMoogle
    .word PlaceCourse1Piece143CrossingMoogle
    .word PlaceCourse1Piece142CrossingMoogle
    .word PlaceCourse1Piece143CrossingMoogle
    .word PlaceCourse1Piece148Balloon
    .word PlaceCourse1Piece149SnowDome
    .word PlaceCourse1Piece150SnowDome
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41160, 0xC
    .word PlaceCourse1Piece154Balloon
    .word PlaceCourse1Piece142CrossingMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41174, 0x8
    .word PlaceCourse1Piece143CrossingMoogle
    .word PlaceCourse1Piece159Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41184, 0x4
    .word PlaceCourse1Piece142CrossingMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4118C, 0x4
    .word PlaceCourse1Piece143CrossingMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41194, 0xC
    .word PlaceCourse1Piece167Balloon
    .word PlaceCourse1Piece168Trees
    .word PlaceCourse1Piece169Trees
    .incbin "orig/psx/img/SNOBO2.BIN", 0x411AC, 0x8
    .word PlaceCourse1Piece172CrossingSled
    .word PlaceCourse1Piece173CrossingSled
    .word PlaceCourse1Piece174Balloon
    .word PlaceCourse1Piece172CrossingSled
    .word PlaceCourse1Piece173CrossingSled
    .incbin "orig/psx/img/SNOBO2.BIN", 0x411C8, 0x4
    .word PlaceCourse1Piece178Balloon
    .word PlaceCourse1Piece179SnowDome
    .word PlaceCourse1Piece180SnowDome
    .word PlaceCourse1Piece181SnowDome
    .incbin "orig/psx/img/SNOBO2.BIN", 0x411DC, 0x8
    .word PlaceCourse1Piece184Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x411E8, 0x24
    .word PlaceCourse1Piece194SnowDome
    .word PlaceCourse1Piece195SnowDomes
    .word PlaceCourse1Piece196SnowDomes
    .word PlaceCourse1Piece197SnowDomes
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4121C, 0x8
    .word PlaceCourse1Piece200Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41228, 0xC
    .word PlaceCourse1Piece204Balloon
    .word PlaceCourse1Goal
    .word PlaceCourse2ClosedSign
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41240, 0x30
    .word PlaceCourse2Start
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41274, 0x4
    .word PlaceCourse2Piece221RockSpire
    .word PlaceCourse2Piece222RockSpire
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41280, 0x4
    .word PlaceCourse2Piece224RockSpire
    .word PlaceCourse2Piece225RockSpire
    .word PlaceCourse2Piece226RockSpire
    .word PlaceCourse2Piece227RockSpire
    .word PlaceCourse2Piece228RockSpire
    .word PlaceCourse2Piece229RockSpires
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4129C, 0xC
    .word PlaceCourse2Piece233Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x412AC, 0xC
    .word PlaceCourse2Piece237Cactus
    .word PlaceCourse2Piece238Cactus
    .word PlaceCourse2Piece239Cactus
    .word PlaceCourse2Piece240Cactus
    .word PlaceCourse2Piece241Cactus
    .word PlaceCourse2Piece242Cactus
    .word PlaceCourse2Piece243Cactus
    .word PlaceCourse2Piece244Cactus
    .word PlaceCourse2Piece245Cactus
    .incbin "orig/psx/img/SNOBO2.BIN", 0x412DC, 0x8
    .word PlaceCourse2Piece248Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x412E8, 0xC
    .word PlaceCourse2Piece252Cactus
    .word PlaceCourse2Piece253Cacti
    .word PlaceCourse2Piece254Balloon
    .word PlaceCourse2Piece255Cacti
    .word PlaceCourse2Piece256Cactus
    .word PlaceCourse2Piece257Cacti
    .word PlaceCourse2Piece258Cacti
    .word PlaceCourse2Piece259Cactus
    .word PlaceCourse2Piece260Cacti
    .word PlaceCourse2Piece261Cactus
    .word PlaceCourse2Piece262Cactus
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41320, 0x8
    .word PlaceCourse2Piece265Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4132C, 0xC
    .word PlaceCourse2Piece269Cacti
    .word CheckCourse2Piece270Ceiling
    .word PlaceCourse2Piece271Balloon
    .word PlaceCourse2Piece272Cacti
    .word CheckCourse2Piece273Ceiling
    .word PlaceCourse2Piece274Balloon
    .word PlaceCourse2Piece275Cacti
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41354, 0x14
    .word PlaceCourse2Piece281Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4136C, 0x10
    .word PlaceCourse2Piece286Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41380, 0x20
    .word PlaceCourse2Piece295Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x413A4, 0x14
    .word PlaceCourse2Piece301CirclingCubes
    .word PlaceCourse2Piece302FloatingCubes
    .word PlaceCourse2Piece303FloatingCubes
    .word PlaceCourse2Piece304FloatingCubes
    .word PlaceCourse2Piece305FloatingCubes
    .word PlaceCourse2Piece306FloatingCube
    .word PlaceCourse2Piece307FloatingCubes
    .incbin "orig/psx/img/SNOBO2.BIN", 0x413D4, 0x4
    .word PlaceCourse2Piece309SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x413DC, 0x10
    .word PlaceCourse2Piece314BigSnowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x413F0, 0x8
    .word PlaceCourse2Piece317Snowman
    .word PlaceCourse2Piece318Balloon
    .word PlaceCourse2Piece319Snowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41404, 0xC
    .word PlaceCourse2Piece323Snowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41414, 0x8
    .word PlaceCourse2Piece326Snowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41420, 0x4
    .word PlaceCourse2Piece328Snowmen
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41428, 0xC
    .word PlaceCourse2Piece332Tree
    .word PlaceCourse2Piece333Tree
    .word PlaceCourse2Piece334Tree
    .word PlaceCourse2Piece335Tree
    .word PlaceCourse2Piece336Tree
    .word PlaceCourse2Piece337Tree
    .word PlaceCourse2Piece338Tree
    .word PlaceCourse2Piece339Trees
    .word PlaceCourse2Piece340Trees
    .word PlaceCourse2Piece341Tree
    .word PlaceCourse2Piece342Tree
    .word PlaceCourse2Piece343Tree
    .word PlaceCourse2Piece344Tree
    .word PlaceCourse2Piece345Tree
    .word PlaceCourse2Piece346Trees
    .word PlaceCourse2Piece347Tree
    .word PlaceCourse2Piece348Tree
    .word PlaceCourse2Piece349Tree
    .word PlaceCourse2Piece350BigSnowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41480, 0x10
    .word PlaceCourse2Piece355Balloon
    .word PlaceCourse2Piece356SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41498, 0xC
    .word PlaceCourse2Piece360Balloon
    .word PlaceCourse2Piece361SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x414AC, 0x8
    .word PlaceCourse2Piece364BigSnowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x414B8, 0x4
    .word PlaceCourse2Piece366SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x414C0, 0x10
    .word PlaceCourse2Piece371Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x414D4, 0x4
    .word PlaceCourse2Piece373SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x414DC, 0x10
    .word PlaceCourse2Piece378BigSnowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x414F0, 0x4
    .word PlaceCourse2Piece380SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x414F8, 0xC
    .word PlaceCourse2Piece384Balloon
    .word PlaceCourse2Piece385SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4150C, 0x10
    .word PlaceCourse2Piece390Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41520, 0x8
    .word PlaceCourse2Piece393Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4152C, 0x8
    .word PlaceCourse2Piece396Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41538, 0x14
    .word PlaceCourse2Piece402Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41550, 0x10
    .word PlaceCourse2Piece407SignMoogle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41564, 0x8
    .word PlaceCourse2Piece410Snowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41570, 0x14
    .word PlaceCourse2Piece416BigSnowmen
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41588, 0x4
    .word PlaceCourse2Piece418Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41590, 0x4
    .word PlaceCourse2Goal
    .word PlaceCourse3ClosedSign
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4159C, 0xC
    .word PlaceCourse3Start
    .incbin "orig/psx/img/SNOBO2.BIN", 0x415AC, 0x14
    .word PlaceCourse3Piece431Balloons
    .word PlaceCourse3Piece432Balloons
    .word PlaceCourse3Piece433Balloons
    .word PlaceCourse3Piece434Balloons
    .incbin "orig/psx/img/SNOBO2.BIN", 0x415D0, 0x8
    .word PlaceCourse3Piece437Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x415DC, 0x40
    .word PlaceCourse3Piece454Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41620, 0x10
    .word PlaceCourse3Piece459Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41634, 0xC
    .word PlaceCourse3Piece463Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41644, 0xC
    .word PlaceCourse3Piece467Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41654, 0x14
    .word PlaceCourse3Piece473Snowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4166C, 0x38
    .word PlaceCourse3Piece488Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x416A8, 0x10
    .word PlaceCourse3Piece493Icicle
    .word PlaceCourse3Piece494Icicle
    .word PlaceCourse3Piece495Icicle
    .word PlaceCourse3Piece496Icicle
    .word PlaceCourse3Piece497Icicle
    .word PlaceCourse3Piece498Icicle
    .word PlaceCourse3Piece499Icicle
    .word PlaceCourse3Piece500Icicle
    .word PlaceCourse3Piece501Icicle
    .word PlaceCourse3Piece502Icicle
    .word PlaceCourse3Piece503Icicle
    .word PlaceCourse3Piece504Icicle
    .word PlaceCourse3Piece505Icicle
    .word PlaceCourse3Piece506Icicle
    .word PlaceCourse3Piece507Icicle
    .word PlaceCourse3Piece508Icicle
    .word PlaceCourse3Piece509Icicle
    .word PlaceCourse3Piece510Icicle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41700, 0x8
    .word PlaceCourse3Piece513IceBoulder
    .word PlaceCourse3Piece514Icicle
    .word PlaceCourse3Piece515Icicle
    .word PlaceCourse3Piece516Icicle
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41718, 0x8
    .word PlaceCourse3Piece519IceBoulder
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41724, 0x30
    .word PlaceCourse3Piece532Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41758, 0x10
    .word PlaceCourse3Piece537IceRock
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4176C, 0x4
    .word PlaceCourse3Piece539Nothing
    .word PlaceCourse3Piece540IceRock
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41778, 0x8
    .word PlaceCourse3Piece543IceRock
    .word PlaceCourse3Piece544IceRock
    .word PlaceCourse3Piece545IceRock
    .word PlaceCourse3Piece546Balloon
    .word PlaceCourse3Piece547Nothing
    .word PlaceCourse3Piece548Nothing
    .word PlaceCourse3Piece549IceRock
    .word PlaceCourse3Piece550Nothing
    .word PlaceCourse3Piece551Nothing
    .word PlaceCourse3Piece552IceRock
    .word PlaceCourse3Piece553IceRock
    .word PlaceCourse3Piece554Nothing
    .incbin "orig/psx/img/SNOBO2.BIN", 0x417B0, 0x8
    .word PlaceCourse3Piece557Nothing
    .incbin "orig/psx/img/SNOBO2.BIN", 0x417BC, 0x8
    .word PlaceCourse3Piece560IceRock
    .word PlaceCourse3Piece561IceRock
    .incbin "orig/psx/img/SNOBO2.BIN", 0x417CC, 0x4
    .word PlaceCourse3Piece563IceRocks
    .incbin "orig/psx/img/SNOBO2.BIN", 0x417D4, 0x28
    .word PlaceCourse3Piece574Snowman
    .word PlaceCourse3Piece575Balloon
    .word PlaceCourse3Piece576Snowman
    .word PlaceCourse3Piece577Snowman
    .word PlaceCourse3Piece578Balloon
    .word PlaceCourse3Piece579Snowman
    .word PlaceCourse3Piece580Snowman
    .word PlaceCourse3Piece581Balloon
    .word PlaceCourse3Piece582Snowman
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41820, 0x18
    .word PlaceCourse3Piece589Balloon
    .incbin "orig/psx/img/SNOBO2.BIN", 0x4183C, 0x34
    .word PlaceCourse3Piece603Snowball
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41874, 0xC
    .word PlaceCourse3Piece607Snowball
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41884, 0xC
    .word PlaceCourse3Piece611Snowballs
    .incbin "orig/psx/img/SNOBO2.BIN", 0x41894, 0x10
    .word PlaceCourse3Piece616Snowball
    .incbin "orig/psx/img/SNOBO2.BIN", 0x418A8, 0xC
    .word PlaceCourse3Piece620Snowballs
    .incbin "orig/psx/img/SNOBO2.BIN", 0x418B8, 0x18
    .word PlaceCourse3Piece627Snowball
    .incbin "orig/psx/img/SNOBO2.BIN", 0x418D4, 0xC
    .word PlaceCourse3Piece631Snowball
    .incbin "orig/psx/img/SNOBO2.BIN", 0x418E4, 0x8
    .word PlaceCourse3Piece634Balloon
    .word PlaceCourse3Goal

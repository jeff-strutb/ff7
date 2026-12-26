# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data snobo2 800A0014 D_800A0014
.section .data.D_800A0014, "aw", @progbits
.globl D_800A0014
D_800A0014:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x14, 0x4

# @data snobo2 800A002C D_800A002C
.section .data.D_800A002C, "aw", @progbits
.globl D_800A002C
D_800A002C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x2C, 0x4

# @data snobo2 800A0094 D_800A0094
.section .data.D_800A0094, "aw", @progbits
.globl D_800A0094
D_800A0094:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x94, 0x2B8
.globl D_800A034C
D_800A034C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x34C, 0x4
.globl D_800A0350
D_800A0350:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x350, 0x70
.globl D_800A03C0
D_800A03C0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3C0, 0x58
.globl D_800A0418
D_800A0418:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x418, 0x30

# @data snobo2 800B8218 saucer_sound_file
.section .data.saucer_sound_file, "aw", @progbits
.globl saucer_sound_file
saucer_sound_file:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18218, 0x4
.globl D_800B821C
D_800B821C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1821C, 0x4
.globl saucer_picture_file
saucer_picture_file:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18220, 0x4
.globl D_800B8224
D_800B8224:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18224, 0x4
.globl saucer_effect_file
saucer_effect_file:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18228, 0x4
.globl D_800B822C
D_800B822C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1822C, 0x4
.globl snowboard_draw_environments
snowboard_draw_environments:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18230, 0xB8
.globl snowboard_display_environments
snowboard_display_environments:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x182E8, 0x2C
.globl saucer_part_first_pieces
saucer_part_first_pieces:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18314, 0x1C
.globl saucer_quiet_sound_offset
saucer_quiet_sound_offset:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18330, 0x4
.globl saucer_race_music_offset
saucer_race_music_offset:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18334, 0x4
.globl saucer_finish_music_offset
saucer_finish_music_offset:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18338, 0x4
.globl saucer_camera_place
saucer_camera_place:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1833C, 0x2
.globl D_800B833E
D_800B833E:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1833E, 0x2
.globl D_800B8340
D_800B8340:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18340, 0x2
.globl D_800B8342
D_800B8342:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18342, 0x2
.globl D_800B8344
D_800B8344:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18344, 0x2
.globl D_800B8346
D_800B8346:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18346, 0x2
.globl D_800B8348
D_800B8348:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18348, 0x4
.globl saucer_camera_start_place
saucer_camera_start_place:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1834C, 0x10
.globl saucer_ghost_rides
saucer_ghost_rides:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1835C, 0x2
.globl D_800B835E
D_800B835E:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1835E, 0x2
.globl D_800B8360
D_800B8360:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18360, 0x4
.globl D_800B8364
D_800B8364:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18364, 0x4
.globl D_800B8368
D_800B8368:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18368, 0x6
.globl D_800B836E
D_800B836E:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1836E, 0x10
.globl D_800B837E
D_800B837E:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1837E, 0x10
.globl D_800B838E
D_800B838E:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1838E, 0xE
.globl saucer_ghost_look
saucer_ghost_look:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1839C, 0x4
.globl saucer_screen_rect
saucer_screen_rect:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x183A0, 0x8
.globl saucer_picture_offsets
saucer_picture_offsets:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x183A8, 0x44
.globl saucer_ghost_models
saucer_ghost_models:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x183EC, 0x2
.globl D_800B83EE
D_800B83EE:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x183EE, 0x6
.globl saucer_third_ghost_models
saucer_third_ghost_models:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x183F4, 0x8
.globl saucer_flat_slope_colours
saucer_flat_slope_colours:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x183FC, 0x4
.globl D_800B8400
D_800B8400:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18400, 0x34
.globl saucer_edge_thing_corners
saucer_edge_thing_corners:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18434, 0xC
.globl ground_search_kinds
ground_search_kinds:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18440, 0x40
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
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x184A4, 0x20
.globl axis_ends
axis_ends:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x184C4, 0x30
.globl axis_colours
axis_colours:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x184F4, 0x1
.globl D_800B84F5
D_800B84F5:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x184F5, 0x1
.globl D_800B84F6
D_800B84F6:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x184F6, 0xA
.globl saucer_sky_bands
saucer_sky_bands:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18500, 0x8
.globl D_800B8508
D_800B8508:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18508, 0x1A
.globl D_800B8522
D_800B8522:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18522, 0x76
.globl saucer_course_pieces
saucer_course_pieces:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x18598, 0x2
.globl D_800B859A
D_800B859A:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x1859A, 0x6
.globl D_800B85A0
D_800B85A0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x185A0, 0x230
.globl D_800B87D0
D_800B87D0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x187D0, 0x1C
.globl D_800B87EC
D_800B87EC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x187EC, 0xD260
.globl saucer_piece_places
saucer_piece_places:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x25A4C, 0x27C0
.globl saucer_course_parts
saucer_course_parts:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x2820C, 0x2
.globl D_800C820E
D_800C820E:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x2820E, 0x12
.globl D_800C8220
D_800C8220:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x28220, 0x8
    .word saucer_piece_places
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x2822C, 0x22
.globl D_800C824E
D_800C824E:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x2824E, 0x40
.globl D_800C828E
D_800C828E:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x2828E, 0x9AC0
.globl saucer_pose_frames_left
saucer_pose_frames_left:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x31D4E, 0x2
.globl saucer_pose_number
saucer_pose_number:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x31D50, 0x4
.globl saucer_pose_easings
saucer_pose_easings:
    .word SaucerEaseEvenly
    .word EaseInOut
    .word EaseIn
    .word EaseOut
.globl saucer_rider_model_turn
saucer_rider_model_turn:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x31D64, 0x12
.globl saucer_is_shadow_shown
saucer_is_shadow_shown:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x31D76, 0xC006
.globl saucer_rider_models
saucer_rider_models:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DD7C, 0xA8
.globl saucer_rider
saucer_rider:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE24, 0xC
.globl D_800DDE30
D_800DDE30:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE30, 0x2
.globl D_800DDE32
D_800DDE32:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE32, 0x4
.globl D_800DDE36
D_800DDE36:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE36, 0x2
.globl D_800DDE38
D_800DDE38:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE38, 0x4
.globl D_800DDE3C
D_800DDE3C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE3C, 0xC
.globl kept_rider_place
kept_rider_place:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE48, 0x4
.globl D_800DDE4C
D_800DDE4C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE4C, 0x4
.globl D_800DDE50
D_800DDE50:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE50, 0x8
.globl D_800DDE58
D_800DDE58:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE58, 0x4
.globl D_800DDE5C
D_800DDE5C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE5C, 0x4
.globl D_800DDE60
D_800DDE60:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE60, 0x4
.globl D_800DDE64
D_800DDE64:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE64, 0x1C
.globl D_800DDE80
D_800DDE80:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE80, 0x2
.globl D_800DDE82
D_800DDE82:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE82, 0x2
.globl D_800DDE84
D_800DDE84:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE84, 0x4
.globl D_800DDE88
D_800DDE88:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE88, 0x2
.globl D_800DDE8A
D_800DDE8A:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE8A, 0x2
.globl D_800DDE8C
D_800DDE8C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE8C, 0x4
.globl D_800DDE90
D_800DDE90:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE90, 0x8
.globl D_800DDE98
D_800DDE98:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE98, 0x2
.globl D_800DDE9A
D_800DDE9A:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE9A, 0x2
.globl D_800DDE9C
D_800DDE9C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DE9C, 0x14
.globl D_800DDEB0
D_800DDEB0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DEB0, 0x2
.globl D_800DDEB2
D_800DDEB2:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DEB2, 0x2
.globl D_800DDEB4
D_800DDEB4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DEB4, 0x1C
.globl D_800DDED0
D_800DDED0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DED0, 0x4
.globl D_800DDED4
D_800DDED4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DED4, 0x4
.globl D_800DDED8
D_800DDED8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DED8, 0x4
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
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DF14, 0x10
.globl script_sound_values
script_sound_values:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DF24, 0x10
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
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DFB4, 0x40
.globl bounce_answers
bounce_answers:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3DFF4, 0x120
.globl saucer_step_board_sounds
saucer_step_board_sounds:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3E114, 0x12B0
.globl saucer_rider_joint_counts
saucer_rider_joint_counts:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F3C4, 0x8
.globl saucer_rider_joints
saucer_rider_joints:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F3CC, 0x194
.globl saucer_rider_parts
saucer_rider_parts:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F560, 0xC
.globl saucer_race_time_text
saucer_race_time_text:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F56C, 0xC
.globl saucer_empty_race_time_text
saucer_empty_race_time_text:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F578, 0xC
.globl saucer_best_time_text
saucer_best_time_text:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F584, 0xC
.globl saucer_empty_best_time_text
saucer_empty_best_time_text:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F590, 0xC
.globl saucer_speed_text
saucer_speed_text:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F59C, 0x40
.globl saucer_menus
saucer_menus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F5DC, 0x70
.globl saucer_result_pictures
saucer_result_pictures:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F64C, 0xD0
.globl saucer_score_line_names
saucer_score_line_names:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F71C, 0x14
.globl saucer_score_line_points
saucer_score_line_points:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F730, 0x14
.globl saucer_score_line_heights
saucer_score_line_heights:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F744, 0x13
.globl D_800DF757
D_800DF757:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F757, 0x9
.globl saucer_ranked_time_text
saucer_ranked_time_text:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F760, 0x1
.globl D_800DF761
D_800DF761:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F761, 0x2
.globl D_800DF763
D_800DF763:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F763, 0x1
.globl D_800DF764
D_800DF764:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F764, 0x2
.globl D_800DF766
D_800DF766:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F766, 0x1
.globl D_800DF767
D_800DF767:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F767, 0x1
.globl D_800DF768
D_800DF768:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F768, 0x4
.globl saucer_empty_ranked_time_text
saucer_empty_ranked_time_text:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F76C, 0xC
.globl saucer_rank_names
saucer_rank_names:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F778, 0x1C
.globl saucer_panel_glyphs
saucer_panel_glyphs:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F794, 0x258
.globl decimal_powers
decimal_powers:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3F9EC, 0x20
.globl saucer_spray_picture
saucer_spray_picture:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA0C, 0x4
.globl face_drawers
face_drawers:
    .word DrawShadedFaces
    .word DrawTintedFaces
    .word DrawPictureFaces
    .word DrawSeeThroughFaces
.globl saucer_title_template
saucer_title_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA20, 0x34
.globl D_800DFA54
D_800DFA54:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA54, 0x14
.globl saucer_snowman_template
saucer_snowman_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA68, 0x1C
.globl D_800DFA84
D_800DFA84:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA84, 0x8
.globl D_800DFA8C
D_800DFA8C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA8C, 0x4
.globl D_800DFA90
D_800DFA90:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA90, 0x4
.globl D_800DFA94
D_800DFA94:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA94, 0x4
.globl D_800DFA98
D_800DFA98:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FA98, 0x4
    .word UpdateSlopeSnowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FAA0, 0x10
.globl saucer_big_snowman_template
saucer_big_snowman_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FAB0, 0x1C
.globl D_800DFACC
D_800DFACC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FACC, 0x8
.globl D_800DFAD4
D_800DFAD4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FAD4, 0x4
.globl D_800DFAD8
D_800DFAD8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FAD8, 0x4
.globl D_800DFADC
D_800DFADC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FADC, 0x8
    .word UpdateSlopeBigSnowman
.globl D_800DFAE8
D_800DFAE8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FAE8, 0x10
.globl saucer_crossing_moogle_template
saucer_crossing_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FAF8, 0x1C
.globl D_800DFB14
D_800DFB14:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB14, 0x8
.globl D_800DFB1C
D_800DFB1C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB1C, 0x4
.globl D_800DFB20
D_800DFB20:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB20, 0x4
.globl D_800DFB24
D_800DFB24:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB24, 0x8
    .word StartSlopeCrosser
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB30, 0x10
.globl saucer_stuck_moogle_template
saucer_stuck_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB40, 0x24
.globl D_800DFB64
D_800DFB64:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB64, 0x4
.globl D_800DFB68
D_800DFB68:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB68, 0x4
.globl D_800DFB6C
D_800DFB6C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB6C, 0x8
    .word KickStuckSlopeMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB78, 0x10
.globl saucer_stuck_moogle_models
saucer_stuck_moogle_models:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB88, 0x8
.globl saucer_racing_moogle_template
saucer_racing_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FB90, 0x1C
.globl D_800DFBAC
D_800DFBAC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FBAC, 0x8
.globl D_800DFBB4
D_800DFBB4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FBB4, 0x4
.globl D_800DFBB8
D_800DFBB8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FBB8, 0x4
.globl D_800DFBBC
D_800DFBBC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FBBC, 0x8
    .word StartSlopeRacer
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FBC8, 0x10
.globl saucer_crossing_sled_template
saucer_crossing_sled_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FBD8, 0x1C
.globl D_800DFBF4
D_800DFBF4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FBF4, 0x8
.globl D_800DFBFC
D_800DFBFC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FBFC, 0x4
.globl D_800DFC00
D_800DFC00:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC00, 0x4
.globl D_800DFC04
D_800DFC04:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC04, 0x8
    .word StartSledCrosser
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC10, 0x10
.globl saucer_empty_sled_template
saucer_empty_sled_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC20, 0x1A
.globl D_800DFC3A
D_800DFC3A:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC3A, 0x2
.globl D_800DFC3C
D_800DFC3C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC3C, 0x8
.globl D_800DFC44
D_800DFC44:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC44, 0x4
.globl D_800DFC48
D_800DFC48:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC48, 0x4
.globl D_800DFC4C
D_800DFC4C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC4C, 0x8
    .word ThrowSlopeSled
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC58, 0x10
.globl saucer_racing_sled_template
saucer_racing_sled_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC68, 0x1C
.globl D_800DFC84
D_800DFC84:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC84, 0x8
.globl D_800DFC8C
D_800DFC8C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC8C, 0x4
.globl D_800DFC90
D_800DFC90:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC90, 0x4
.globl D_800DFC94
D_800DFC94:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FC94, 0x8
    .word StartSledRacer
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCA0, 0x10
.globl saucer_dome_template
saucer_dome_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCB0, 0x1C
.globl D_800DFCCC
D_800DFCCC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCCC, 0x8
.globl D_800DFCD4
D_800DFCD4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCD4, 0x4
.globl D_800DFCD8
D_800DFCD8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCD8, 0x4
.globl D_800DFCDC
D_800DFCDC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCDC, 0x8
    .word BreakSlopeDome
.globl D_800DFCE8
D_800DFCE8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCE8, 0x10
.globl saucer_table_moogle_template
saucer_table_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCF8, 0x2
.globl D_800DFCFA
D_800DFCFA:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FCFA, 0x22
.globl D_800DFD1C
D_800DFD1C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD1C, 0x4
.globl D_800DFD20
D_800DFD20:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD20, 0x4
.globl D_800DFD24
D_800DFD24:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD24, 0x4
.globl D_800DFD28
D_800DFD28:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD28, 0x4
.globl D_800DFD2C
D_800DFD2C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD2C, 0x14
.globl saucer_thrown_moogle_template
saucer_thrown_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD40, 0x24
.globl D_800DFD64
D_800DFD64:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD64, 0x10
    .word ThrowSlopeMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD78, 0x10
.globl saucer_running_moogle_template
saucer_running_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FD88, 0x24
.globl D_800DFDAC
D_800DFDAC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDAC, 0x10
    .word LandDomeMoogle
.globl D_800DFDC0
D_800DFDC0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDC0, 0x10
.globl saucer_snowball_template
saucer_snowball_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDD0, 0x10
.globl D_800DFDE0
D_800DFDE0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDE0, 0x2
.globl D_800DFDE2
D_800DFDE2:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDE2, 0x2
.globl D_800DFDE4
D_800DFDE4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDE4, 0x8
.globl D_800DFDEC
D_800DFDEC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDEC, 0x8
.globl D_800DFDF4
D_800DFDF4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDF4, 0x4
.globl D_800DFDF8
D_800DFDF8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDF8, 0x4
.globl D_800DFDFC
D_800DFDFC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FDFC, 0x8
    .word RollSlopeSnowball
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE08, 0x10
.globl saucer_snowball_moogle_template
saucer_snowball_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE18, 0x1C
.globl D_800DFE34
D_800DFE34:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE34, 0xC
.globl D_800DFE40
D_800DFE40:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE40, 0x20
.globl saucer_running_moogle_models
saucer_running_moogle_models:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE60, 0xC
.globl saucer_sign_moogle_template
saucer_sign_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE6C, 0x1C
.globl D_800DFE88
D_800DFE88:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE88, 0x8
.globl D_800DFE90
D_800DFE90:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE90, 0x4
.globl D_800DFE94
D_800DFE94:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE94, 0x4
.globl D_800DFE98
D_800DFE98:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE98, 0x4
.globl D_800DFE9C
D_800DFE9C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FE9C, 0x4
    .word UpdateSignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FEA4, 0x10
.globl saucer_balloon_template
saucer_balloon_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FEB4, 0xC
.globl D_800DFEC0
D_800DFEC0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FEC0, 0x10
.globl D_800DFED0
D_800DFED0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FED0, 0x8
.globl D_800DFED8
D_800DFED8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FED8, 0x4
.globl D_800DFEDC
D_800DFEDC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FEDC, 0x4
.globl D_800DFEE0
D_800DFEE0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FEE0, 0x8
    .word UpdateSlopeBalloon
.globl D_800DFEEC
D_800DFEEC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FEEC, 0x10
.globl saucer_balloon_points
saucer_balloon_points:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FEFC, 0xC
.globl saucer_course_1_tree_template
saucer_course_1_tree_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF08, 0x1C
.globl D_800DFF24
D_800DFF24:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF24, 0x8
.globl D_800DFF2C
D_800DFF2C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF2C, 0x4
.globl D_800DFF30
D_800DFF30:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF30, 0x4
.globl D_800DFF34
D_800DFF34:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF34, 0x8
    .word UpdateStoryTree
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF40, 0x10
.globl saucer_course_2_tree_template
saucer_course_2_tree_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF50, 0x1C
.globl D_800DFF6C
D_800DFF6C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF6C, 0x8
.globl D_800DFF74
D_800DFF74:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF74, 0x4
.globl D_800DFF78
D_800DFF78:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF78, 0x4
.globl D_800DFF7C
D_800DFF7C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF7C, 0x8
    .word WaitForHitOnCourse2Tree
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF88, 0x10
.globl saucer_banner_template
saucer_banner_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF98, 0x2
.globl D_800DFF9A
D_800DFF9A:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FF9A, 0x1A
.globl D_800DFFB4
D_800DFFB4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FFB4, 0x8
.globl D_800DFFBC
D_800DFFBC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FFBC, 0x4
.globl D_800DFFC0
D_800DFFC0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FFC0, 0x4
.globl D_800DFFC4
D_800DFFC4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FFC4, 0x1C
.globl saucer_rock_spire_template
saucer_rock_spire_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FFE0, 0x1C
.globl D_800DFFFC
D_800DFFFC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x3FFFC, 0x8
.globl D_800E0004
D_800E0004:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40004, 0x4
.globl D_800E0008
D_800E0008:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40008, 0x4
.globl D_800E000C
D_800E000C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4000C, 0x8
    .word UpdateStoryRock
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40018, 0x10
.globl saucer_ice_rock_template
saucer_ice_rock_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40028, 0x10
.globl D_800E0038
D_800E0038:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40038, 0xC
.globl D_800E0044
D_800E0044:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40044, 0x8
.globl D_800E004C
D_800E004C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4004C, 0x4
.globl D_800E0050
D_800E0050:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40050, 0x4
.globl D_800E0054
D_800E0054:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40054, 0x8
    .word UpdateStoryRock
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40060, 0x10
.globl saucer_cactus_template
saucer_cactus_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40070, 0x1C
.globl D_800E008C
D_800E008C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4008C, 0x8
.globl D_800E0094
D_800E0094:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40094, 0x4
.globl D_800E0098
D_800E0098:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40098, 0x4
.globl D_800E009C
D_800E009C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4009C, 0x8
    .word UpdateSlopeCactus
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400A8, 0x10
.globl saucer_hanging_ice_template
saucer_hanging_ice_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400B8, 0x1C
.globl D_800E00D4
D_800E00D4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400D4, 0x8
.globl D_800E00DC
D_800E00DC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400DC, 0x4
.globl D_800E00E0
D_800E00E0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400E0, 0x4
.globl D_800E00E4
D_800E00E4:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400E4, 0x4
.globl D_800E00E8
D_800E00E8:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400E8, 0x4
.globl D_800E00EC
D_800E00EC:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400EC, 0x4
.globl D_800E00F0
D_800E00F0:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x400F0, 0x10
.globl saucer_circling_cube_template
saucer_circling_cube_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40100, 0x1C
.globl D_800E011C
D_800E011C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4011C, 0x8
.globl D_800E0124
D_800E0124:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40124, 0x4
.globl D_800E0128
D_800E0128:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40128, 0x4
.globl D_800E012C
D_800E012C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4012C, 0x8
    .word MoveCirclingCube
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40138, 0x10
.globl saucer_floating_cube_template
saucer_floating_cube_template:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40148, 0x1C
.globl D_800E0164
D_800E0164:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40164, 0x8
.globl D_800E016C
D_800E016C:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4016C, 0x4
.globl D_800E0170
D_800E0170:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40170, 0x4
.globl D_800E0174
D_800E0174:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40174, 0x8
    .word MoveFloatingCube
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40180, 0x10
.globl saucer_time_attack_balloon
saucer_time_attack_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40190, 0xC
.globl saucer_piece_12_banner
saucer_piece_12_banner:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4019C, 0xC
.globl saucer_piece_12_balloon
saucer_piece_12_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x401A8, 0xC
.globl saucer_piece_18_balloon
saucer_piece_18_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x401B4, 0xC
.globl saucer_piece_22_balloon
saucer_piece_22_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x401C0, 0xC
.globl saucer_piece_29_balloon
saucer_piece_29_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x401CC, 0xC
.globl saucer_piece_35_balloon
saucer_piece_35_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x401D8, 0xC
.globl saucer_piece_40_balloon
saucer_piece_40_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x401E4, 0xC
.globl saucer_piece_48_balloon
saucer_piece_48_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x401F0, 0xC
.globl saucer_piece_53_balloon
saucer_piece_53_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x401FC, 0xC
.globl saucer_piece_56_balloon
saucer_piece_56_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40208, 0xC
.globl saucer_piece_59_balloon
saucer_piece_59_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40214, 0xC
.globl saucer_piece_66_balloon
saucer_piece_66_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40220, 0xC
.globl saucer_piece_70_balloon
saucer_piece_70_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4022C, 0xC
.globl saucer_piece_76_balloon
saucer_piece_76_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40238, 0xC
.globl saucer_piece_82_balloon
saucer_piece_82_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40244, 0xC
.globl saucer_piece_90_balloon
saucer_piece_90_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40250, 0xC
.globl saucer_piece_99_balloon
saucer_piece_99_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4025C, 0xC
.globl saucer_piece_106_balloon
saucer_piece_106_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40268, 0xC
.globl saucer_piece_108_sign_moogle
saucer_piece_108_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40274, 0xC
.globl saucer_piece_112_snowman
saucer_piece_112_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40280, 0xC
.globl saucer_piece_113_snowmen
saucer_piece_113_snowmen:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4028C, 0x14
.globl saucer_piece_113_balloon
saucer_piece_113_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402A0, 0xC
.globl saucer_piece_119_balloon
saucer_piece_119_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402AC, 0xC
.globl saucer_piece_125_balloon
saucer_piece_125_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402B8, 0xC
.globl saucer_piece_137_balloon
saucer_piece_137_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402C4, 0xC
.globl saucer_piece_140_balloon
saucer_piece_140_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402D0, 0xC
.globl saucer_piece_142_crossing_moogle
saucer_piece_142_crossing_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402DC, 0x8
.globl saucer_piece_142_tree
saucer_piece_142_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402E4, 0xC
.globl saucer_piece_143_crossing_moogle
saucer_piece_143_crossing_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402F0, 0x8
.globl saucer_piece_143_tree
saucer_piece_143_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x402F8, 0xC
.globl saucer_piece_148_balloon
saucer_piece_148_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40304, 0xC
.globl saucer_piece_149_dome
saucer_piece_149_dome:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40310, 0xC
.globl saucer_piece_149_racing_moogle
saucer_piece_149_racing_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4031C, 0xC
.globl saucer_piece_150_dome
saucer_piece_150_dome:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40328, 0xC
.globl saucer_piece_150_racing_moogle
saucer_piece_150_racing_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40334, 0xC
.globl saucer_piece_154_balloon
saucer_piece_154_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40340, 0xC
.globl saucer_piece_159_balloon
saucer_piece_159_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4034C, 0xC
.globl saucer_piece_167_balloon
saucer_piece_167_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40358, 0xC
.globl saucer_piece_168_trees
saucer_piece_168_trees:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40364, 0x34
.globl saucer_piece_169_trees
saucer_piece_169_trees:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40398, 0x3C
.globl saucer_piece_172_crossing_sled
saucer_piece_172_crossing_sled:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x403D4, 0x8
.globl saucer_piece_172_tree
saucer_piece_172_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x403DC, 0xC
.globl saucer_piece_173_crossing_sled
saucer_piece_173_crossing_sled:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x403E8, 0x8
.globl saucer_piece_173_tree
saucer_piece_173_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x403F0, 0xC
.globl saucer_piece_174_balloon
saucer_piece_174_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x403FC, 0xC
.globl saucer_piece_178_balloon
saucer_piece_178_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40408, 0xC
.globl saucer_piece_179_dome
saucer_piece_179_dome:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40414, 0xC
.globl saucer_piece_179_racing_sled
saucer_piece_179_racing_sled:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40420, 0xC
.globl saucer_piece_180_dome
saucer_piece_180_dome:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4042C, 0xC
.globl saucer_piece_180_racing_sled
saucer_piece_180_racing_sled:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40438, 0xC
.globl saucer_piece_181_dome
saucer_piece_181_dome:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40444, 0xC
.globl saucer_piece_181_racing_sled
saucer_piece_181_racing_sled:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40450, 0xC
.globl saucer_piece_184_balloon
saucer_piece_184_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4045C, 0xC
.globl saucer_piece_194_dome
saucer_piece_194_dome:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40468, 0xC
.globl saucer_piece_195_domes
saucer_piece_195_domes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40474, 0x14
.globl saucer_piece_196_domes
saucer_piece_196_domes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40488, 0x14
.globl saucer_piece_197_domes
saucer_piece_197_domes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4049C, 0x14
.globl saucer_piece_200_balloon
saucer_piece_200_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x404B0, 0xC
.globl saucer_piece_204_balloon
saucer_piece_204_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x404BC, 0xC
.globl saucer_piece_205_banner
saucer_piece_205_banner:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x404C8, 0xC
.globl saucer_piece_206_banner
saucer_piece_206_banner:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x404D4, 0xC
.globl saucer_piece_219_banner
saucer_piece_219_banner:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x404E0, 0xC
.globl saucer_piece_219_first_balloon
saucer_piece_219_first_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x404EC, 0xC
.globl saucer_piece_219_rock_spire
saucer_piece_219_rock_spire:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x404F8, 0x8
.globl saucer_piece_219_second_balloon
saucer_piece_219_second_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40500, 0xC
.globl saucer_piece_221_rock_spire
saucer_piece_221_rock_spire:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4050C, 0x8
.globl saucer_piece_221_balloon
saucer_piece_221_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40514, 0xC
.globl saucer_piece_222_rock_spire
saucer_piece_222_rock_spire:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40520, 0x8
.globl saucer_piece_224_rock_spire
saucer_piece_224_rock_spire:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40528, 0x8
.globl saucer_piece_225_rock_spire
saucer_piece_225_rock_spire:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40530, 0x8
.globl saucer_piece_226_rock_spire
saucer_piece_226_rock_spire:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40538, 0x8
.globl saucer_piece_226_balloon
saucer_piece_226_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40540, 0xC
.globl saucer_piece_227_rock_spire
saucer_piece_227_rock_spire:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4054C, 0x8
.globl saucer_piece_228_rock_spire
saucer_piece_228_rock_spire:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40554, 0x8
.globl saucer_piece_229_rock_spires
saucer_piece_229_rock_spires:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4055C, 0x10
.globl saucer_piece_233_balloon
saucer_piece_233_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4056C, 0xC
.globl saucer_piece_237_cactus
saucer_piece_237_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40578, 0x8
.globl saucer_piece_238_cactus
saucer_piece_238_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40580, 0x8
.globl saucer_piece_239_cactus
saucer_piece_239_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40588, 0x8
.globl saucer_piece_240_cactus
saucer_piece_240_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40590, 0x8
.globl saucer_piece_241_cactus
saucer_piece_241_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40598, 0x8
.globl saucer_piece_242_balloon
saucer_piece_242_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405A0, 0xC
.globl saucer_piece_242_cactus
saucer_piece_242_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405AC, 0x8
.globl saucer_piece_243_cactus
saucer_piece_243_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405B4, 0x8
.globl saucer_piece_244_cactus
saucer_piece_244_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405BC, 0x8
.globl saucer_piece_245_cactus
saucer_piece_245_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405C4, 0x8
.globl saucer_piece_248_balloon
saucer_piece_248_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405CC, 0xC
.globl saucer_piece_252_cactus
saucer_piece_252_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405D8, 0x8
.globl saucer_piece_253_cacti
saucer_piece_253_cacti:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405E0, 0x10
.globl saucer_piece_254_balloon
saucer_piece_254_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405F0, 0xC
.globl saucer_piece_255_cacti
saucer_piece_255_cacti:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x405FC, 0x10
.globl saucer_piece_256_cactus
saucer_piece_256_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4060C, 0x8
.globl saucer_piece_257_cacti
saucer_piece_257_cacti:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40614, 0x10
.globl saucer_piece_258_cacti
saucer_piece_258_cacti:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40624, 0x10
.globl saucer_piece_259_cactus
saucer_piece_259_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40634, 0x8
.globl saucer_piece_260_cacti
saucer_piece_260_cacti:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4063C, 0x10
.globl saucer_piece_260_balloon
saucer_piece_260_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4064C, 0xC
.globl saucer_piece_261_cactus
saucer_piece_261_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40658, 0x8
.globl saucer_piece_262_cactus
saucer_piece_262_cactus:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40660, 0x8
.globl saucer_piece_265_balloon
saucer_piece_265_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40668, 0xC
.globl saucer_piece_269_cacti
saucer_piece_269_cacti:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40674, 0x18
.globl saucer_piece_271_balloon
saucer_piece_271_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4068C, 0xC
.globl saucer_piece_272_cacti
saucer_piece_272_cacti:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40698, 0x18
.globl saucer_piece_274_balloon
saucer_piece_274_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x406B0, 0xC
.globl saucer_piece_275_cacti
saucer_piece_275_cacti:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x406BC, 0x18
.globl saucer_piece_281_balloon
saucer_piece_281_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x406D4, 0xC
.globl saucer_piece_286_balloon
saucer_piece_286_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x406E0, 0xC
.globl saucer_piece_295_balloon
saucer_piece_295_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x406EC, 0xC
.globl saucer_piece_301_balloon
saucer_piece_301_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x406F8, 0xC
.globl saucer_piece_301_circling_cubes
saucer_piece_301_circling_cubes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40704, 0x14
.globl saucer_piece_302_floating_cubes
saucer_piece_302_floating_cubes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40718, 0x1C
.globl saucer_piece_303_floating_cubes
saucer_piece_303_floating_cubes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40734, 0x1C
.globl saucer_piece_304_floating_cubes
saucer_piece_304_floating_cubes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40750, 0x1C
.globl saucer_piece_305_floating_cubes
saucer_piece_305_floating_cubes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4076C, 0x1C
.globl saucer_piece_306_floating_cube
saucer_piece_306_floating_cube:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40788, 0x10
.globl saucer_piece_307_floating_cubes
saucer_piece_307_floating_cubes:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40798, 0x1C
.globl saucer_piece_309_sign_moogle
saucer_piece_309_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x407B4, 0xC
.globl saucer_piece_309_balloon
saucer_piece_309_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x407C0, 0xC
.globl saucer_piece_309_snowmen
saucer_piece_309_snowmen:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x407CC, 0x14
.globl saucer_piece_314_big_snowman
saucer_piece_314_big_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x407E0, 0xC
.globl saucer_piece_317_snowman
saucer_piece_317_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x407EC, 0xC
.globl saucer_piece_318_balloon
saucer_piece_318_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x407F8, 0xC
.globl saucer_piece_319_snowman
saucer_piece_319_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40804, 0xC
.globl saucer_piece_323_balloon
saucer_piece_323_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40810, 0xC
.globl saucer_piece_323_snowman
saucer_piece_323_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4081C, 0xC
.globl saucer_piece_326_snowman
saucer_piece_326_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40828, 0xC
.globl saucer_piece_328_balloon
saucer_piece_328_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40834, 0xC
.globl saucer_piece_328_snowmen
saucer_piece_328_snowmen:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40840, 0x14
.globl saucer_piece_332_tree
saucer_piece_332_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40854, 0xC
.globl saucer_piece_333_tree
saucer_piece_333_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40860, 0xC
.globl saucer_piece_334_tree
saucer_piece_334_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4086C, 0xC
.globl saucer_piece_335_tree
saucer_piece_335_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40878, 0xC
.globl saucer_piece_336_tree
saucer_piece_336_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40884, 0xC
.globl saucer_piece_337_tree
saucer_piece_337_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40890, 0xC
.globl saucer_piece_338_tree
saucer_piece_338_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4089C, 0xC
.globl saucer_piece_339_trees
saucer_piece_339_trees:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x408A8, 0x14
.globl saucer_piece_340_trees
saucer_piece_340_trees:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x408BC, 0x14
.globl saucer_piece_340_balloon
saucer_piece_340_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x408D0, 0xC
.globl saucer_piece_341_tree
saucer_piece_341_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x408DC, 0xC
.globl saucer_piece_342_tree
saucer_piece_342_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x408E8, 0xC
.globl saucer_piece_343_tree
saucer_piece_343_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x408F4, 0xC
.globl saucer_piece_344_tree
saucer_piece_344_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40900, 0xC
.globl saucer_piece_345_tree
saucer_piece_345_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4090C, 0xC
.globl saucer_piece_346_trees
saucer_piece_346_trees:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40918, 0x14
.globl saucer_piece_347_tree
saucer_piece_347_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4092C, 0xC
.globl saucer_piece_348_tree
saucer_piece_348_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40938, 0xC
.globl saucer_piece_349_tree
saucer_piece_349_tree:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40944, 0xC
.globl saucer_piece_350_balloon
saucer_piece_350_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40950, 0xC
.globl saucer_piece_350_big_snowman
saucer_piece_350_big_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4095C, 0xC
.globl saucer_piece_355_balloon
saucer_piece_355_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40968, 0xC
.globl saucer_piece_356_sign_moogle
saucer_piece_356_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40974, 0xC
.globl saucer_piece_360_balloon
saucer_piece_360_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40980, 0xC
.globl saucer_piece_361_sign_moogle
saucer_piece_361_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4098C, 0xC
.globl saucer_piece_364_big_snowman
saucer_piece_364_big_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40998, 0xC
.globl saucer_piece_366_sign_moogle
saucer_piece_366_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x409A4, 0xC
.globl saucer_piece_371_balloon
saucer_piece_371_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x409B0, 0xC
.globl saucer_piece_373_sign_moogle
saucer_piece_373_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x409BC, 0xC
.globl saucer_piece_378_big_snowman
saucer_piece_378_big_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x409C8, 0xC
.globl saucer_piece_380_sign_moogle
saucer_piece_380_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x409D4, 0xC
.globl saucer_piece_384_balloon
saucer_piece_384_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x409E0, 0xC
.globl saucer_piece_385_sign_moogle
saucer_piece_385_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x409EC, 0xC
.globl saucer_piece_390_balloon
saucer_piece_390_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x409F8, 0xC
.globl saucer_piece_393_balloon
saucer_piece_393_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A04, 0xC
.globl saucer_piece_396_balloon
saucer_piece_396_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A10, 0xC
.globl saucer_piece_402_balloon
saucer_piece_402_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A1C, 0xC
.globl saucer_piece_407_sign_moogle
saucer_piece_407_sign_moogle:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A28, 0xC
.globl saucer_piece_410_snowman
saucer_piece_410_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A34, 0xC
.globl saucer_piece_416_big_snowmen
saucer_piece_416_big_snowmen:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A40, 0x14
.globl saucer_piece_418_balloon
saucer_piece_418_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A54, 0xC
.globl saucer_piece_420_banner
saucer_piece_420_banner:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A60, 0xC
.globl saucer_piece_421_banner
saucer_piece_421_banner:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A6C, 0xC
.globl saucer_piece_425_banner
saucer_piece_425_banner:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A78, 0xC
.globl saucer_piece_425_balloon
saucer_piece_425_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A84, 0xC
.globl saucer_piece_431_balloons
saucer_piece_431_balloons:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40A90, 0x14
.globl saucer_piece_432_balloons
saucer_piece_432_balloons:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40AA4, 0x14
.globl saucer_piece_433_balloons
saucer_piece_433_balloons:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40AB8, 0x14
.globl saucer_piece_434_balloons
saucer_piece_434_balloons:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40ACC, 0x14
.globl saucer_piece_437_balloon
saucer_piece_437_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40AE0, 0xC
.globl saucer_piece_454_balloon
saucer_piece_454_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40AEC, 0xC
.globl saucer_piece_459_balloon
saucer_piece_459_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40AF8, 0xC
.globl saucer_piece_463_balloon
saucer_piece_463_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B04, 0xC
.globl saucer_piece_467_balloon
saucer_piece_467_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B10, 0xC
.globl saucer_piece_473_snowman
saucer_piece_473_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B1C, 0xC
.globl saucer_piece_488_balloon
saucer_piece_488_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B28, 0xC
.globl saucer_piece_493_hanging_ice
saucer_piece_493_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B34, 0x10
.globl saucer_piece_494_hanging_ice
saucer_piece_494_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B44, 0x10
.globl saucer_piece_495_hanging_ice
saucer_piece_495_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B54, 0x10
.globl saucer_piece_496_hanging_ice
saucer_piece_496_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B64, 0x10
.globl saucer_piece_497_hanging_ice
saucer_piece_497_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B74, 0x10
.globl saucer_piece_498_hanging_ice
saucer_piece_498_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B84, 0x10
.globl saucer_piece_499_hanging_ice
saucer_piece_499_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40B94, 0x10
.globl saucer_piece_500_hanging_ice
saucer_piece_500_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40BA4, 0x10
.globl saucer_piece_501_hanging_ice
saucer_piece_501_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40BB4, 0x10
.globl saucer_piece_502_hanging_ice
saucer_piece_502_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40BC4, 0x10
.globl saucer_piece_503_hanging_ice
saucer_piece_503_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40BD4, 0x10
.globl saucer_piece_504_hanging_ice
saucer_piece_504_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40BE4, 0x10
.globl saucer_piece_505_hanging_ice
saucer_piece_505_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40BF4, 0x10
.globl saucer_piece_506_hanging_ice
saucer_piece_506_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C04, 0x10
.globl saucer_piece_507_hanging_ice
saucer_piece_507_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C14, 0x10
.globl saucer_piece_508_hanging_ice
saucer_piece_508_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C24, 0x10
.globl saucer_piece_509_hanging_ice
saucer_piece_509_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C34, 0x10
.globl saucer_piece_510_hanging_ice
saucer_piece_510_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C44, 0x10
.globl saucer_piece_513_hanging_ice
saucer_piece_513_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C54, 0x10
.globl saucer_piece_513_balloon
saucer_piece_513_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C64, 0xC
.globl saucer_piece_514_hanging_ice
saucer_piece_514_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C70, 0x10
.globl saucer_piece_515_hanging_ice
saucer_piece_515_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C80, 0x10
.globl saucer_piece_516_hanging_ice
saucer_piece_516_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40C90, 0x10
.globl saucer_piece_519_hanging_ice
saucer_piece_519_hanging_ice:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40CA0, 0x10
.globl saucer_piece_519_balloon
saucer_piece_519_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40CB0, 0xC
.globl saucer_piece_532_balloon
saucer_piece_532_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40CBC, 0xC
.globl saucer_piece_537_ice_rock
saucer_piece_537_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40CC8, 0xC
.globl saucer_piece_540_ice_rock
saucer_piece_540_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40CD4, 0xC
.globl saucer_piece_540_balloon
saucer_piece_540_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40CE0, 0xC
.globl saucer_piece_543_ice_rock
saucer_piece_543_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40CEC, 0xC
.globl saucer_piece_544_ice_rock
saucer_piece_544_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40CF8, 0xC
.globl saucer_piece_545_ice_rock
saucer_piece_545_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D04, 0xC
.globl saucer_piece_546_balloon
saucer_piece_546_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D10, 0xC
.globl saucer_piece_549_ice_rock
saucer_piece_549_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D1C, 0xC
.globl saucer_piece_552_ice_rock
saucer_piece_552_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D28, 0xC
.globl saucer_piece_553_ice_rock
saucer_piece_553_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D34, 0xC
.globl saucer_piece_553_balloon
saucer_piece_553_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D40, 0xC
.globl saucer_piece_560_ice_rock
saucer_piece_560_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D4C, 0xC
.globl saucer_piece_561_ice_rock
saucer_piece_561_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D58, 0xC
.globl saucer_piece_561_balloon
saucer_piece_561_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D64, 0xC
.globl saucer_piece_563_ice_rocks
saucer_piece_563_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D70, 0x14
.globl saucer_piece_574_snowman
saucer_piece_574_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D84, 0xC
.globl saucer_piece_575_balloon
saucer_piece_575_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D90, 0xC
.globl saucer_piece_576_snowman
saucer_piece_576_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40D9C, 0xC
.globl saucer_piece_577_snowman
saucer_piece_577_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40DA8, 0xC
.globl saucer_piece_578_balloon
saucer_piece_578_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40DB4, 0xC
.globl saucer_piece_579_snowman
saucer_piece_579_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40DC0, 0xC
.globl saucer_piece_580_snowman
saucer_piece_580_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40DCC, 0xC
.globl saucer_piece_581_balloon
saucer_piece_581_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40DD8, 0xC
.globl saucer_piece_582_snowman
saucer_piece_582_snowman:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40DE4, 0xC
.globl saucer_piece_589_balloon
saucer_piece_589_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40DF0, 0xC
.globl saucer_piece_603_snowball
saucer_piece_603_snowball:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40DFC, 0x10
.globl saucer_piece_603_balloon
saucer_piece_603_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40E0C, 0xC
.globl saucer_piece_607_snowball
saucer_piece_607_snowball:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40E18, 0x10
.globl saucer_piece_611_snowballs
saucer_piece_611_snowballs:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40E28, 0x20
.globl saucer_piece_611_balloon
saucer_piece_611_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40E48, 0xC
.globl saucer_piece_616_snowball
saucer_piece_616_snowball:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40E54, 0x10
.globl saucer_piece_620_snowballs
saucer_piece_620_snowballs:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40E64, 0x20
.globl saucer_piece_620_balloon
saucer_piece_620_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40E84, 0xC
.globl saucer_piece_627_snowball
saucer_piece_627_snowball:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40E90, 0x10
.globl saucer_piece_627_balloon
saucer_piece_627_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40EA0, 0xC
.globl saucer_piece_631_snowball
saucer_piece_631_snowball:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40EAC, 0x10
.globl saucer_piece_634_balloon
saucer_piece_634_balloon:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40EBC, 0xC
.globl saucer_piece_635_banner
saucer_piece_635_banner:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40EC8, 0xC
.globl saucer_piece_routines
saucer_piece_routines:
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40ED4, 0xC
    .word PlaceSlopeTimeAttackBalloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40EE4, 0x20
    .word PlaceCourse1Start
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40F08, 0x14
    .word PlaceCourse1Piece18Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40F20, 0xC
    .word PlaceCourse1Piece22Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40F30, 0x18
    .word PlaceCourse1Piece29Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40F4C, 0x14
    .word PlaceCourse1Piece35Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40F64, 0x10
    .word PlaceCourse1Piece40Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40F78, 0x1C
    .word PlaceCourse1Piece48Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40F98, 0x10
    .word PlaceCourse1Piece53Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40FAC, 0x8
    .word PlaceCourse1Piece56Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40FB8, 0x8
    .word PlaceCourse1Piece59Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40FC4, 0x18
    .word PlaceCourse1Piece66Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40FE0, 0xC
    .word PlaceCourse1Piece70Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x40FF0, 0x14
    .word PlaceCourse1Piece76Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41008, 0x14
    .word PlaceCourse1Piece82Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41020, 0x1C
    .word PlaceCourse1Piece90Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41040, 0x20
    .word PlaceCourse1Piece99Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41064, 0x18
    .word PlaceCourse1Piece106Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41080, 0x4
    .word PlaceCourse1Piece108SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41088, 0xC
    .word PlaceCourse1Piece112Snowman
    .word PlaceCourse1Piece113Snowmen
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4109C, 0x14
    .word PlaceCourse1Piece119Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x410B4, 0x14
    .word PlaceCourse1Piece125Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x410CC, 0x2C
    .word PlaceCourse1Piece137Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x410FC, 0x8
    .word PlaceCourse1Piece140Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41108, 0x4
    .word PlaceCourse1Piece142CrossingMoogle
    .word PlaceCourse1Piece143CrossingMoogle
    .word PlaceCourse1Piece142CrossingMoogle
    .word PlaceCourse1Piece143CrossingMoogle
    .word PlaceCourse1Piece142CrossingMoogle
    .word PlaceCourse1Piece143CrossingMoogle
    .word PlaceCourse1Piece148Balloon
    .word PlaceCourse1Piece149SnowDome
    .word PlaceCourse1Piece150SnowDome
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41130, 0xC
    .word PlaceCourse1Piece154Balloon
    .word PlaceCourse1Piece142CrossingMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41144, 0x8
    .word PlaceCourse1Piece143CrossingMoogle
    .word PlaceCourse1Piece159Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41154, 0x4
    .word PlaceCourse1Piece142CrossingMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4115C, 0x4
    .word PlaceCourse1Piece143CrossingMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41164, 0xC
    .word PlaceCourse1Piece167Balloon
    .word PlaceCourse1Piece168Trees
    .word PlaceCourse1Piece169Trees
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4117C, 0x8
    .word PlaceCourse1Piece172CrossingSled
    .word PlaceCourse1Piece173CrossingSled
    .word PlaceCourse1Piece174Balloon
    .word PlaceCourse1Piece172CrossingSled
    .word PlaceCourse1Piece173CrossingSled
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41198, 0x4
    .word PlaceCourse1Piece178Balloon
    .word PlaceCourse1Piece179SnowDome
    .word PlaceCourse1Piece180SnowDome
    .word PlaceCourse1Piece181SnowDome
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x411AC, 0x8
    .word PlaceCourse1Piece184Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x411B8, 0x24
    .word PlaceCourse1Piece194SnowDome
    .word PlaceCourse1Piece195SnowDomes
    .word PlaceCourse1Piece196SnowDomes
    .word PlaceCourse1Piece197SnowDomes
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x411EC, 0x8
    .word PlaceCourse1Piece200Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x411F8, 0xC
    .word PlaceCourse1Piece204Balloon
    .word PlaceCourse1Goal
    .word PlaceCourse2ClosedSign
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41210, 0x30
    .word PlaceCourse2Start
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41244, 0x4
    .word PlaceCourse2Piece221RockSpire
    .word PlaceCourse2Piece222RockSpire
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41250, 0x4
    .word PlaceCourse2Piece224RockSpire
    .word PlaceCourse2Piece225RockSpire
    .word PlaceCourse2Piece226RockSpire
    .word PlaceCourse2Piece227RockSpire
    .word PlaceCourse2Piece228RockSpire
    .word PlaceCourse2Piece229RockSpires
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4126C, 0xC
    .word PlaceCourse2Piece233Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4127C, 0xC
    .word PlaceCourse2Piece237Cactus
    .word PlaceCourse2Piece238Cactus
    .word PlaceCourse2Piece239Cactus
    .word PlaceCourse2Piece240Cactus
    .word PlaceCourse2Piece241Cactus
    .word PlaceCourse2Piece242Cactus
    .word PlaceCourse2Piece243Cactus
    .word PlaceCourse2Piece244Cactus
    .word PlaceCourse2Piece245Cactus
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x412AC, 0x8
    .word PlaceCourse2Piece248Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x412B8, 0xC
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
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x412F0, 0x8
    .word PlaceCourse2Piece265Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x412FC, 0xC
    .word PlaceCourse2Piece269Cacti
    .word CheckCourse2Piece270Ceiling
    .word PlaceCourse2Piece271Balloon
    .word PlaceCourse2Piece272Cacti
    .word CheckCourse2Piece273Ceiling
    .word PlaceCourse2Piece274Balloon
    .word PlaceCourse2Piece275Cacti
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41324, 0x14
    .word PlaceCourse2Piece281Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4133C, 0x10
    .word PlaceCourse2Piece286Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41350, 0x20
    .word PlaceCourse2Piece295Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41374, 0x14
    .word PlaceCourse2Piece301CirclingCubes
    .word PlaceCourse2Piece302FloatingCubes
    .word PlaceCourse2Piece303FloatingCubes
    .word PlaceCourse2Piece304FloatingCubes
    .word PlaceCourse2Piece305FloatingCubes
    .word PlaceCourse2Piece306FloatingCube
    .word PlaceCourse2Piece307FloatingCubes
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x413A4, 0x4
    .word PlaceCourse2Piece309SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x413AC, 0x10
    .word PlaceCourse2Piece314BigSnowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x413C0, 0x8
    .word PlaceCourse2Piece317Snowman
    .word PlaceCourse2Piece318Balloon
    .word PlaceCourse2Piece319Snowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x413D4, 0xC
    .word PlaceCourse2Piece323Snowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x413E4, 0x8
    .word PlaceCourse2Piece326Snowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x413F0, 0x4
    .word PlaceCourse2Piece328Snowmen
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x413F8, 0xC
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
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41450, 0x10
    .word PlaceCourse2Piece355Balloon
    .word PlaceCourse2Piece356SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41468, 0xC
    .word PlaceCourse2Piece360Balloon
    .word PlaceCourse2Piece361SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4147C, 0x8
    .word PlaceCourse2Piece364BigSnowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41488, 0x4
    .word PlaceCourse2Piece366SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41490, 0x10
    .word PlaceCourse2Piece371Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x414A4, 0x4
    .word PlaceCourse2Piece373SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x414AC, 0x10
    .word PlaceCourse2Piece378BigSnowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x414C0, 0x4
    .word PlaceCourse2Piece380SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x414C8, 0xC
    .word PlaceCourse2Piece384Balloon
    .word PlaceCourse2Piece385SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x414DC, 0x10
    .word PlaceCourse2Piece390Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x414F0, 0x8
    .word PlaceCourse2Piece393Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x414FC, 0x8
    .word PlaceCourse2Piece396Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41508, 0x14
    .word PlaceCourse2Piece402Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41520, 0x10
    .word PlaceCourse2Piece407SignMoogle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41534, 0x8
    .word PlaceCourse2Piece410Snowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41540, 0x14
    .word PlaceCourse2Piece416BigSnowmen
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41558, 0x4
    .word PlaceCourse2Piece418Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41560, 0x4
    .word PlaceCourse2Goal
    .word PlaceCourse3ClosedSign
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4156C, 0xC
    .word PlaceCourse3Start
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4157C, 0x14
    .word PlaceCourse3Piece431Balloons
    .word PlaceCourse3Piece432Balloons
    .word PlaceCourse3Piece433Balloons
    .word PlaceCourse3Piece434Balloons
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x415A0, 0x8
    .word PlaceCourse3Piece437Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x415AC, 0x40
    .word PlaceCourse3Piece454Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x415F0, 0x10
    .word PlaceCourse3Piece459Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41604, 0xC
    .word PlaceCourse3Piece463Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41614, 0xC
    .word PlaceCourse3Piece467Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41624, 0x14
    .word PlaceCourse3Piece473Snowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4163C, 0x38
    .word PlaceCourse3Piece488Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41678, 0x10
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
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x416D0, 0x8
    .word PlaceCourse3Piece513IceBoulder
    .word PlaceCourse3Piece514Icicle
    .word PlaceCourse3Piece515Icicle
    .word PlaceCourse3Piece516Icicle
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x416E8, 0x8
    .word PlaceCourse3Piece519IceBoulder
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x416F4, 0x30
    .word PlaceCourse3Piece532Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41728, 0x10
    .word PlaceCourse3Piece537IceRock
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4173C, 0x4
    .word PlaceCourse3Piece539Nothing
    .word PlaceCourse3Piece540IceRock
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41748, 0x8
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
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41780, 0x8
    .word PlaceCourse3Piece557Nothing
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4178C, 0x8
    .word PlaceCourse3Piece560IceRock
    .word PlaceCourse3Piece561IceRock
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4179C, 0x4
    .word PlaceCourse3Piece563IceRocks
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x417A4, 0x28
    .word PlaceCourse3Piece574Snowman
    .word PlaceCourse3Piece575Balloon
    .word PlaceCourse3Piece576Snowman
    .word PlaceCourse3Piece577Snowman
    .word PlaceCourse3Piece578Balloon
    .word PlaceCourse3Piece579Snowman
    .word PlaceCourse3Piece580Snowman
    .word PlaceCourse3Piece581Balloon
    .word PlaceCourse3Piece582Snowman
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x417F0, 0x18
    .word PlaceCourse3Piece589Balloon
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x4180C, 0x34
    .word PlaceCourse3Piece603Snowball
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41844, 0xC
    .word PlaceCourse3Piece607Snowball
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41854, 0xC
    .word PlaceCourse3Piece611Snowballs
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41864, 0x10
    .word PlaceCourse3Piece616Snowball
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41878, 0xC
    .word PlaceCourse3Piece620Snowballs
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x41888, 0x18
    .word PlaceCourse3Piece627Snowball
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x418A4, 0xC
    .word PlaceCourse3Piece631Snowball
    .incbin "orig/psx-jp/img/SNOBO2.BIN", 0x418B4, 0x8
    .word PlaceCourse3Piece634Balloon
    .word PlaceCourse3Goal

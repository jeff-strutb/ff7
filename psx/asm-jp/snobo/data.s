# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data snobo 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x0, 0x390

# @data snobo 800BFD74 snowboard_sound_file
.section .data.snowboard_sound_file, "aw", @progbits
.globl snowboard_sound_file
snowboard_sound_file:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FD74, 0x4
.globl D_800BFD78
D_800BFD78:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FD78, 0x4
.globl snowboard_picture_file
snowboard_picture_file:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FD7C, 0x4
.globl D_800BFD80
D_800BFD80:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FD80, 0x4
.globl snowboard_effect_file
snowboard_effect_file:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FD84, 0x4
.globl D_800BFD88
D_800BFD88:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FD88, 0x4
.globl snowboard_draw_environments
snowboard_draw_environments:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FD8C, 0xB8
.globl snowboard_display_environments
snowboard_display_environments:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE44, 0x2A
.globl camera_mode
camera_mode:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE6E, 0x2
.globl part_first_pieces
part_first_pieces:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE70, 0x10
.globl part_last_pieces
part_last_pieces:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE80, 0x10
.globl camera_place
camera_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE90, 0x2
.globl D_800BFE92
D_800BFE92:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE92, 0x2
.globl D_800BFE94
D_800BFE94:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE94, 0x4
.globl D_800BFE98
D_800BFE98:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE98, 0x2
.globl D_800BFE9A
D_800BFE9A:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE9A, 0x2
.globl D_800BFE9C
D_800BFE9C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FE9C, 0x4
.globl camera_start_place
camera_start_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FEA0, 0x10
.globl first_sound_offset
first_sound_offset:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FEB0, 0x4
.globl second_sound_offset
second_sound_offset:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FEB4, 0x4
.globl snowboard_screen_rect
snowboard_screen_rect:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FEB8, 0x8
.globl course_numbers
course_numbers:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FEC0, 0x8
.globl snowboard_picture_offsets
snowboard_picture_offsets:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FEC8, 0x1C
.globl flat_slope_colours
flat_slope_colours:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FEE4, 0x4
.globl D_800BFEE8
D_800BFEE8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FEE8, 0x34
.globl edge_thing_corners
edge_thing_corners:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FF1C, 0xC
.globl ground_search_kinds
ground_search_kinds:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FF28, 0x40
.globl ground_searches
ground_searches:
    .word StayOnPiece
    .word EnterNextPiece
    .word EnterPieceBefore
    .word StayOrEnterNext
    .word FindInFirstWay
    .word FindInOtherWay
    .word FindInPieceOrFirstWay
    .word FindInPieceOrOtherWay
    .word HitSideOfPiece
.globl step_camera_kinds
step_camera_kinds:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FF8C, 0x20
.globl finish_edge_corners
finish_edge_corners:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FFAC, 0xC
.globl axis_ends
axis_ends:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FFB8, 0x30
.globl axis_colours
axis_colours:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FFE8, 0x1
.globl D_800BFFE9
D_800BFFE9:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FFE9, 0x1
.globl D_800BFFEA
D_800BFFEA:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FFEA, 0xA
.globl sky_bands
sky_bands:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x1FFF4, 0x18
.globl course_pieces
course_pieces:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x2000C, 0x2
.globl D_800C000E
D_800C000E:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x2000E, 0x6
.globl D_800C0014
D_800C0014:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x20014, 0x230
.globl D_800C0244
D_800C0244:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x20244, 0x1C
.globl D_800C0260
D_800C0260:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x20260, 0x1041C
.globl course_piece_kinds
course_piece_kinds:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3067C, 0xBC0
.globl course_places
course_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3123C, 0x2598
.globl course_parts
course_parts:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x337D4, 0x8
    .word course_piece_kinds
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x337E0, 0x8
.globl D_800D37E8
D_800D37E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x337E8, 0x8
    .word course_places
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x337F4, 0x1F0
.globl rider_poses
rider_poses:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x339E4, 0x89C
.globl D_800D4280
D_800D4280:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x34280, 0x74
.globl D_800D42F4
D_800D42F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x342F4, 0x74
.globl D_800D4368
D_800D4368:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x34368, 0x13F0
.globl D_800D5758
D_800D5758:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x35758, 0x1790
.globl rider_pose_offsets
rider_pose_offsets:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x36EE8, 0x2
.globl D_800D6EEA
D_800D6EEA:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x36EEA, 0x2
.globl D_800D6EEC
D_800D6EEC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x36EEC, 0x6E
.globl D_800D6F5A
D_800D6F5A:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x36F5A, 0x6
.globl D_800D6F60
D_800D6F60:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x36F60, 0x6
.globl D_800D6F66
D_800D6F66:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x36F66, 0x240
.globl pose_frames_left
pose_frames_left:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x371A6, 0x2
.globl pose_number
pose_number:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x371A8, 0x4
.globl pose_easings
pose_easings:
    .word EaseEvenly
    .word EaseInOut
    .word EaseIn
    .word EaseOut
.globl rider_model_turn
rider_model_turn:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x371BC, 0x14
.globl rider_scripts
rider_scripts:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x371D0, 0x4000
.globl is_shadow_shown
is_shadow_shown:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1D0, 0x4
.globl story_rider
story_rider:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1D4, 0xC
.globl D_800DB1E0
D_800DB1E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1E0, 0x2
.globl D_800DB1E2
D_800DB1E2:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1E2, 0x4
.globl D_800DB1E6
D_800DB1E6:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1E6, 0x2
.globl D_800DB1E8
D_800DB1E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1E8, 0x4
.globl D_800DB1EC
D_800DB1EC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1EC, 0xC
.globl D_800DB1F8
D_800DB1F8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1F8, 0x4
.globl D_800DB1FC
D_800DB1FC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B1FC, 0x4
.globl D_800DB200
D_800DB200:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B200, 0x8
.globl D_800DB208
D_800DB208:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B208, 0x4
.globl D_800DB20C
D_800DB20C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B20C, 0x4
.globl D_800DB210
D_800DB210:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B210, 0x4
.globl D_800DB214
D_800DB214:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B214, 0x1C
.globl D_800DB230
D_800DB230:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B230, 0x2
.globl D_800DB232
D_800DB232:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B232, 0x2
.globl D_800DB234
D_800DB234:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B234, 0x4
.globl D_800DB238
D_800DB238:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B238, 0x2
.globl D_800DB23A
D_800DB23A:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B23A, 0x2
.globl D_800DB23C
D_800DB23C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B23C, 0x4
.globl D_800DB240
D_800DB240:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B240, 0x8
.globl D_800DB248
D_800DB248:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B248, 0x2
.globl D_800DB24A
D_800DB24A:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B24A, 0x2
.globl D_800DB24C
D_800DB24C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B24C, 0x14
.globl D_800DB260
D_800DB260:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B260, 0x2
.globl D_800DB262
D_800DB262:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B262, 0x2
.globl D_800DB264
D_800DB264:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B264, 0x1C
.globl D_800DB280
D_800DB280:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B280, 0x4
.globl D_800DB284
D_800DB284:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B284, 0x4
.globl D_800DB288
D_800DB288:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B288, 0x4
.globl script_row_functions
script_row_functions:
    .word RowStay
    .word RowPose
    .word RowLoopBegin
    .word RowLoopEnd
    .word RowGoto
    .word RowWaitEvent
    .word RowHold
    .word RowSetStep
    .word RowJump
    .word RowWaitButton
    .word RowChoose
    .word RowDropEvent
    .word RowSignal
    .word RowSound
.globl script_buttons
script_buttons:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B2C4, 0x10
.globl script_sound_values
script_sound_values:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B2D4, 0x10
.globl rider_step_functions
rider_step_functions:
    .word RiderAnimate
    .word RiderRide
    .word PushRiderOff
    .word RunRiderJump
    .word RunRiderJump
    .word RunRiderJump
    .word RunRiderBigJump
    .word RiderRide
    .word StumbleRider
    .word StumbleRider
    .word CrashRider
    .word KnockRiderDown
    .word CrashRider
    .word GetRiderUp
    .word CrashRider
    .word GetRiderUp
    .word WaitForRiderStart
    .word RiderTurnLeft
    .word RiderTurnRight
    .word HoldRiderStill
    .word HoldRiderStill
    .word HoldRiderStill
    .word RiderBrake
    .word RiderSpinLeft
    .word RiderSpinRight
    .word HoldRiderStill
    .word RiderAnimate
    .word RiderAnimate
    .word RiderIdle
    .word RiderAnimate
    .word RiderAnimate
    .word RiderAnimate
.globl shadow_heights
shadow_heights:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B364, 0x40
.globl bounce_answers
bounce_answers:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B3A4, 0x120
.globl step_board_sounds
step_board_sounds:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B4C4, 0x40
.globl rider_joints
rider_joints:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B504, 0x4C0
.globl rider_body_parts
rider_body_parts:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3B9C4, 0x78
.globl clock_digit_places
clock_digit_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BA3C, 0xC
.globl clock_mark_pictures
clock_mark_pictures:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BA48, 0x8
.globl clock_mark_widths
clock_mark_widths:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BA50, 0xC
.globl clock_mark_places
clock_mark_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BA5C, 0x8
.globl decimal_powers
decimal_powers:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BA64, 0x20
.globl snow_spray_step
snow_spray_step:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BA84, 0x4
.globl face_drawers
face_drawers:
    .word DrawShadedFaces
    .word DrawTintedFaces
    .word DrawPictureFaces
    .word DrawSeeThroughFaces
.globl story_snowman_template
story_snowman_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BA98, 0x1C
.globl D_800DBAB4
D_800DBAB4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BAB4, 0x8
.globl D_800DBABC
D_800DBABC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BABC, 0x4
.globl D_800DBAC0
D_800DBAC0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BAC0, 0x4
.globl D_800DBAC4
D_800DBAC4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BAC4, 0x4
.globl D_800DBAC8
D_800DBAC8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BAC8, 0x4
.globl D_800DBACC
D_800DBACC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BACC, 0x14
.globl story_big_snowman_template
story_big_snowman_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BAE0, 0x1C
.globl D_800DBAFC
D_800DBAFC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BAFC, 0x8
.globl D_800DBB04
D_800DBB04:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB04, 0x4
.globl D_800DBB08
D_800DBB08:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB08, 0x4
.globl D_800DBB0C
D_800DBB0C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB0C, 0x8
    .word UpdateStoryBigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB18, 0x10
.globl story_log_template
story_log_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB28, 0x1C
.globl D_800DBB44
D_800DBB44:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB44, 0x8
.globl D_800DBB4C
D_800DBB4C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB4C, 0x4
.globl D_800DBB50
D_800DBB50:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB50, 0x4
.globl D_800DBB54
D_800DBB54:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB54, 0x8
    .word UpdateStoryLog
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB60, 0x10
.globl story_dome_template
story_dome_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB70, 0x1C
.globl D_800DBB8C
D_800DBB8C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB8C, 0x8
.globl D_800DBB94
D_800DBB94:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB94, 0x4
.globl D_800DBB98
D_800DBB98:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB98, 0x4
.globl D_800DBB9C
D_800DBB9C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BB9C, 0x8
    .word BreakStoryDome
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BBA8, 0x10
.globl story_crystal_group_template
story_crystal_group_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BBB8, 0x1C
.globl D_800DBBD4
D_800DBBD4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BBD4, 0x8
.globl D_800DBBDC
D_800DBBDC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BBDC, 0x4
.globl D_800DBBE0
D_800DBBE0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BBE0, 0x4
.globl D_800DBBE4
D_800DBBE4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BBE4, 0x4
.globl D_800DBBE8
D_800DBBE8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BBE8, 0x4
    .word UpdateStoryCrystalGroup
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BBF0, 0x10
.globl story_crystal_template
story_crystal_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC00, 0x1C
.globl D_800DBC1C
D_800DBC1C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC1C, 0x8
.globl D_800DBC24
D_800DBC24:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC24, 0x4
.globl D_800DBC28
D_800DBC28:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC28, 0x4
.globl D_800DBC2C
D_800DBC2C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC2C, 0x4
.globl D_800DBC30
D_800DBC30:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC30, 0x4
    .word UpdateStoryCrystal
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC38, 0x10
.globl story_snowy_rock_template
story_snowy_rock_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC48, 0x1C
.globl D_800DBC64
D_800DBC64:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC64, 0x8
.globl D_800DBC6C
D_800DBC6C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC6C, 0x4
.globl D_800DBC70
D_800DBC70:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC70, 0x4
.globl D_800DBC74
D_800DBC74:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC74, 0x8
    .word UpdateStoryRock
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC80, 0x10
.globl story_ice_rock_template
story_ice_rock_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BC90, 0x1C
.globl D_800DBCAC
D_800DBCAC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCAC, 0x8
.globl D_800DBCB4
D_800DBCB4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCB4, 0x4
.globl D_800DBCB8
D_800DBCB8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCB8, 0x4
.globl D_800DBCBC
D_800DBCBC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCBC, 0x8
    .word UpdateStoryRock
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCC8, 0x10
.globl story_balloon_template
story_balloon_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCD8, 0xC
.globl D_800DBCE4
D_800DBCE4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCE4, 0x10
.globl D_800DBCF4
D_800DBCF4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCF4, 0x8
.globl D_800DBCFC
D_800DBCFC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BCFC, 0x4
.globl D_800DBD00
D_800DBD00:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD00, 0x4
.globl D_800DBD04
D_800DBD04:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD04, 0x8
    .word UpdateStoryBalloon
.globl D_800DBD10
D_800DBD10:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD10, 0x10
.globl balloon_values
balloon_values:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD20, 0xC
.globl story_tree_template
story_tree_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD2C, 0x1C
.globl D_800DBD48
D_800DBD48:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD48, 0x8
.globl D_800DBD50
D_800DBD50:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD50, 0x4
.globl D_800DBD54
D_800DBD54:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD54, 0x4
.globl D_800DBD58
D_800DBD58:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD58, 0x8
    .word UpdateStoryTree
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD64, 0x10
.globl story_patrol_template
story_patrol_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD74, 0x1C
.globl D_800DBD90
D_800DBD90:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD90, 0x8
.globl D_800DBD98
D_800DBD98:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD98, 0x4
.globl D_800DBD9C
D_800DBD9C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BD9C, 0x4
.globl D_800DBDA0
D_800DBDA0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDA0, 0x4
.globl D_800DBDA4
D_800DBDA4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDA4, 0x4
    .word PatrolStoryMoogle
.globl D_800DBDAC
D_800DBDAC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDAC, 0x4
.globl D_800DBDB0
D_800DBDB0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDB0, 0xC
.globl story_moogle_steps
story_moogle_steps:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDBC, 0xC
.globl story_runner_template
story_runner_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDC8, 0x1C
.globl D_800DBDE4
D_800DBDE4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDE4, 0x8
.globl D_800DBDEC
D_800DBDEC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDEC, 0x4
.globl D_800DBDF0
D_800DBDF0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDF0, 0x4
.globl D_800DBDF4
D_800DBDF4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDF4, 0x4
.globl D_800DBDF8
D_800DBDF8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BDF8, 0x4
    .word WaitStoryMoogle
.globl D_800DBE00
D_800DBE00:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE00, 0x4
.globl D_800DBE04
D_800DBE04:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE04, 0xC
.globl dome_moogle_template
dome_moogle_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE10, 0x1C
.globl D_800DBE2C
D_800DBE2C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE2C, 0x8
.globl D_800DBE34
D_800DBE34:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE34, 0x4
.globl D_800DBE38
D_800DBE38:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE38, 0x4
.globl D_800DBE3C
D_800DBE3C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE3C, 0x8
    .word ThrowStoryDomePiece
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE48, 0x10
.globl stalactite_template
stalactite_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE58, 0x10
.globl D_800DBE68
D_800DBE68:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE68, 0xC
.globl D_800DBE74
D_800DBE74:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE74, 0x8
.globl D_800DBE7C
D_800DBE7C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE7C, 0x4
.globl D_800DBE80
D_800DBE80:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE80, 0x4
.globl D_800DBE84
D_800DBE84:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE84, 0x4
.globl D_800DBE88
D_800DBE88:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE88, 0x4
.globl D_800DBE8C
D_800DBE8C:
    .word WaitStoryStalactite
.globl D_800DBE90
D_800DBE90:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BE90, 0x10
.globl bounce_sound_frame
bounce_sound_frame:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEA0, 0x2
.globl bounce_sound_volume
bounce_sound_volume:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEA2, 0x6
.globl bouncing_ball_template
bouncing_ball_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEA8, 0x1C
.globl D_800DBEC4
D_800DBEC4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEC4, 0x14
.globl D_800DBED8
D_800DBED8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BED8, 0x4
    .word StartStorySnowball
.globl D_800DBEE0
D_800DBEE0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEE0, 0x4
.globl D_800DBEE4
D_800DBEE4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEE4, 0x4
.globl D_800DBEE8
D_800DBEE8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEE8, 0x4
.globl D_800DBEEC
D_800DBEEC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEEC, 0x4
.globl bouncing_ball_speeds
bouncing_ball_speeds:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEF0, 0x8
.globl crossing_ball_template
crossing_ball_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BEF8, 0x1C
.globl D_800DBF14
D_800DBF14:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF14, 0x18
    .word StartStoryCrossingBall
.globl D_800DBF30
D_800DBF30:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF30, 0x4
.globl D_800DBF34
D_800DBF34:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF34, 0x4
.globl D_800DBF38
D_800DBF38:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF38, 0x4
.globl D_800DBF3C
D_800DBF3C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF3C, 0x4
.globl crossing_ball_movements
crossing_ball_movements:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF40, 0x4
.globl D_800DBF44
D_800DBF44:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF44, 0x4
.globl D_800DBF48
D_800DBF48:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF48, 0x28
.globl crossing_ball_turns
crossing_ball_turns:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF70, 0x8
.globl crossing_ball_times
crossing_ball_times:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF78, 0x4
.globl crossing_ball_rolls
crossing_ball_rolls:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF7C, 0x8
.globl jump_sign_template
jump_sign_template:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BF84, 0x1C
.globl D_800DBFA0
D_800DBFA0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFA0, 0x8
.globl D_800DBFA8
D_800DBFA8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFA8, 0x4
.globl D_800DBFAC
D_800DBFAC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFAC, 0x4
.globl D_800DBFB0
D_800DBFB0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFB0, 0x1C
.globl jump_sign_models
jump_sign_models:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFCC, 0x4
.globl piece_8_balloon_place
piece_8_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFD0, 0x4
.globl D_800DBFD4
D_800DBFD4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFD4, 0x4
.globl D_800DBFD8
D_800DBFD8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFD8, 0x4
.globl story_piece_15_log
story_piece_15_log:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFDC, 0x4
.globl D_800DBFE0
D_800DBFE0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFE0, 0x4
.globl D_800DBFE4
D_800DBFE4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFE4, 0x4
.globl piece_16_balloon_place
piece_16_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFE8, 0x4
.globl D_800DBFEC
D_800DBFEC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFEC, 0x4
.globl D_800DBFF0
D_800DBFF0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFF0, 0x4
.globl piece_20_balloon_place
piece_20_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFF4, 0x4
.globl D_800DBFF8
D_800DBFF8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFF8, 0x4
.globl D_800DBFFC
D_800DBFFC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3BFFC, 0x4
.globl piece_26_balloon_place
piece_26_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C000, 0x4
.globl D_800DC004
D_800DC004:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C004, 0x4
.globl D_800DC008
D_800DC008:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C008, 0x4
.globl piece_31_snowman_places
piece_31_snowman_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C00C, 0x4
.globl D_800DC010
D_800DC010:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C010, 0x4
.globl D_800DC014
D_800DC014:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C014, 0x4
.globl D_800DC018
D_800DC018:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C018, 0x4
.globl D_800DC01C
D_800DC01C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C01C, 0x4
.globl D_800DC020
D_800DC020:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C020, 0x4
.globl piece_32_balloon_place
piece_32_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C024, 0x4
.globl D_800DC028
D_800DC028:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C028, 0x4
.globl D_800DC02C
D_800DC02C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C02C, 0x1C
.globl piece_40_balloon_place
piece_40_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C048, 0x4
.globl D_800DC04C
D_800DC04C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C04C, 0x4
.globl D_800DC050
D_800DC050:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C050, 0x4
.globl piece_40_snowman_places
piece_40_snowman_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C054, 0x4
.globl D_800DC058
D_800DC058:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C058, 0x4
.globl D_800DC05C
D_800DC05C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C05C, 0x4
.globl D_800DC060
D_800DC060:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C060, 0x4
.globl D_800DC064
D_800DC064:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C064, 0x4
.globl D_800DC068
D_800DC068:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C068, 0x4
.globl piece_48_snowman_places
piece_48_snowman_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C06C, 0x4
.globl D_800DC070
D_800DC070:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C070, 0x4
.globl D_800DC074
D_800DC074:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C074, 0x4
.globl D_800DC078
D_800DC078:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C078, 0x4
.globl D_800DC07C
D_800DC07C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C07C, 0x4
.globl D_800DC080
D_800DC080:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C080, 0x4
.globl piece_48_balloon_place
piece_48_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C084, 0x4
.globl D_800DC088
D_800DC088:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C088, 0x4
.globl D_800DC08C
D_800DC08C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C08C, 0x4
.globl story_piece_50_big_snowman
story_piece_50_big_snowman:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C090, 0x4
.globl D_800DC094
D_800DC094:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C094, 0x4
.globl D_800DC098
D_800DC098:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C098, 0x4
.globl piece_56_balloon_place
piece_56_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C09C, 0x4
.globl D_800DC0A0
D_800DC0A0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0A0, 0x4
.globl D_800DC0A4
D_800DC0A4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0A4, 0x4
.globl piece_58_balloon_place
piece_58_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0A8, 0x4
.globl D_800DC0AC
D_800DC0AC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0AC, 0x4
.globl D_800DC0B0
D_800DC0B0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0B0, 0x4
.globl story_piece_61_log
story_piece_61_log:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0B4, 0x4
.globl D_800DC0B8
D_800DC0B8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0B8, 0x4
.globl D_800DC0BC
D_800DC0BC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0BC, 0x4
.globl story_piece_63_log
story_piece_63_log:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0C0, 0x4
.globl D_800DC0C4
D_800DC0C4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0C4, 0x4
.globl D_800DC0C8
D_800DC0C8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0C8, 0x4
.globl piece_66_balloon_place
piece_66_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0CC, 0x4
.globl D_800DC0D0
D_800DC0D0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0D0, 0x4
.globl D_800DC0D4
D_800DC0D4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0D4, 0x4
.globl piece_73_snowman_place
piece_73_snowman_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0D8, 0x4
.globl D_800DC0DC
D_800DC0DC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0DC, 0x4
.globl D_800DC0E0
D_800DC0E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0E0, 0x4
.globl piece_74_snowman_place
piece_74_snowman_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0E4, 0x4
.globl D_800DC0E8
D_800DC0E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0E8, 0x4
.globl D_800DC0EC
D_800DC0EC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0EC, 0x4
.globl piece_75_snowman_place
piece_75_snowman_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0F0, 0x4
.globl D_800DC0F4
D_800DC0F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0F4, 0x4
.globl D_800DC0F8
D_800DC0F8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0F8, 0x4
.globl piece_76_snowman_place
piece_76_snowman_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C0FC, 0x4
.globl D_800DC100
D_800DC100:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C100, 0x4
.globl D_800DC104
D_800DC104:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C104, 0x4
.globl piece_79_balloon_place
piece_79_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C108, 0x4
.globl D_800DC10C
D_800DC10C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C10C, 0x4
.globl D_800DC110
D_800DC110:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C110, 0x4
.globl piece_85_balloon_place
piece_85_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C114, 0x4
.globl D_800DC118
D_800DC118:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C118, 0x4
.globl D_800DC11C
D_800DC11C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C11C, 0x4
.globl story_piece_115_big_snowman
story_piece_115_big_snowman:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C120, 0x4
.globl D_800DC124
D_800DC124:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C124, 0x4
.globl D_800DC128
D_800DC128:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C128, 0x4
.globl piece_132_balloon_places
piece_132_balloon_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C12C, 0x4
.globl D_800DC130
D_800DC130:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C130, 0x4
.globl D_800DC134
D_800DC134:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C134, 0x4
.globl D_800DC138
D_800DC138:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C138, 0x4
.globl D_800DC13C
D_800DC13C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C13C, 0x4
.globl D_800DC140
D_800DC140:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C140, 0x4
.globl piece_133_balloon_place
piece_133_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C144, 0x4
.globl D_800DC148
D_800DC148:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C148, 0x4
.globl D_800DC14C
D_800DC14C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C14C, 0x4
.globl piece_138_balloon_place
piece_138_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C150, 0x4
.globl D_800DC154
D_800DC154:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C154, 0x4
.globl D_800DC158
D_800DC158:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C158, 0x4
.globl piece_146_balloon_place
piece_146_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C15C, 0x4
.globl D_800DC160
D_800DC160:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C160, 0x4
.globl D_800DC164
D_800DC164:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C164, 0x4
.globl piece_148_balloon_place
piece_148_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C168, 0x4
.globl D_800DC16C
D_800DC16C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C16C, 0x4
.globl D_800DC170
D_800DC170:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C170, 0x4
.globl piece_156_balloon_place
piece_156_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C174, 0x4
.globl D_800DC178
D_800DC178:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C178, 0x4
.globl D_800DC17C
D_800DC17C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C17C, 0x4
.globl piece_161_jump_sign_places
piece_161_jump_sign_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C180, 0x4
.globl D_800DC184
D_800DC184:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C184, 0x4
.globl D_800DC188
D_800DC188:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C188, 0x4
.globl D_800DC18C
D_800DC18C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C18C, 0x4
.globl D_800DC190
D_800DC190:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C190, 0x4
.globl D_800DC194
D_800DC194:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C194, 0x4
.globl piece_163_balloon_place
piece_163_balloon_place:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C198, 0x4
.globl D_800DC19C
D_800DC19C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C19C, 0x4
.globl D_800DC1A0
D_800DC1A0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C1A0, 0x4
.globl story_tree_places
story_tree_places:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C1A4, 0x60
.globl story_tree_shifts
story_tree_shifts:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C204, 0xA
.globl story_tree_shift_index
story_tree_shift_index:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C20E, 0x2
.globl story_piece_236_balloon
story_piece_236_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C210, 0x4
.globl D_800DC214
D_800DC214:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C214, 0x4
.globl D_800DC218
D_800DC218:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C218, 0x4
.globl story_piece_239_balloon
story_piece_239_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C21C, 0x4
.globl D_800DC220
D_800DC220:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C220, 0x4
.globl D_800DC224
D_800DC224:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C224, 0x4
.globl story_piece_243_balloon
story_piece_243_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C228, 0x4
.globl D_800DC22C
D_800DC22C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C22C, 0x4
.globl D_800DC230
D_800DC230:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C230, 0x4
.globl story_piece_248_balloon
story_piece_248_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C234, 0x4
.globl D_800DC238
D_800DC238:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C238, 0x4
.globl D_800DC23C
D_800DC23C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C23C, 0x4
.globl story_piece_252_balloon
story_piece_252_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C240, 0x4
.globl D_800DC244
D_800DC244:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C244, 0x4
.globl D_800DC248
D_800DC248:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C248, 0x4
.globl story_piece_256_balloon
story_piece_256_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C24C, 0x4
.globl D_800DC250
D_800DC250:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C250, 0x4
.globl D_800DC254
D_800DC254:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C254, 0x4
.globl story_piece_265_snowmen
story_piece_265_snowmen:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C258, 0x4
.globl D_800DC25C
D_800DC25C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C25C, 0x4
.globl D_800DC260
D_800DC260:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C260, 0x4
.globl D_800DC264
D_800DC264:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C264, 0x4
.globl D_800DC268
D_800DC268:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C268, 0x4
.globl D_800DC26C
D_800DC26C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C26C, 0x4
.globl story_piece_265_balloon
story_piece_265_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C270, 0x4
.globl D_800DC274
D_800DC274:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C274, 0x4
.globl D_800DC278
D_800DC278:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C278, 0x4
.globl story_piece_269_snowman
story_piece_269_snowman:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C27C, 0x4
.globl D_800DC280
D_800DC280:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C280, 0x4
.globl D_800DC284
D_800DC284:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C284, 0x4
.globl story_piece_270_snowmen
story_piece_270_snowmen:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C288, 0x4
.globl D_800DC28C
D_800DC28C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C28C, 0x4
.globl D_800DC290
D_800DC290:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C290, 0x4
.globl D_800DC294
D_800DC294:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C294, 0x4
.globl D_800DC298
D_800DC298:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C298, 0x4
.globl D_800DC29C
D_800DC29C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C29C, 0x4
.globl story_piece_270_balloon
story_piece_270_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2A0, 0x4
.globl D_800DC2A4
D_800DC2A4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2A4, 0x4
.globl D_800DC2A8
D_800DC2A8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2A8, 0x4
.globl story_piece_277_big_snowman
story_piece_277_big_snowman:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2AC, 0x4
.globl D_800DC2B0
D_800DC2B0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2B0, 0x4
.globl D_800DC2B4
D_800DC2B4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2B4, 0x4
.globl story_piece_301_balloon
story_piece_301_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2B8, 0x4
.globl D_800DC2BC
D_800DC2BC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2BC, 0x4
.globl D_800DC2C0
D_800DC2C0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2C0, 0x4
.globl story_piece_316_ice_rocks
story_piece_316_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2C4, 0x4
.globl D_800DC2C8
D_800DC2C8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2C8, 0x4
.globl D_800DC2CC
D_800DC2CC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2CC, 0x4
.globl D_800DC2D0
D_800DC2D0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2D0, 0x4
.globl D_800DC2D4
D_800DC2D4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2D4, 0x4
.globl D_800DC2D8
D_800DC2D8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2D8, 0x4
.globl story_piece_317_ice_rock
story_piece_317_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2DC, 0x4
.globl D_800DC2E0
D_800DC2E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2E0, 0x4
.globl D_800DC2E4
D_800DC2E4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2E4, 0x4
.globl story_piece_318_ice_rock
story_piece_318_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2E8, 0x4
.globl D_800DC2EC
D_800DC2EC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2EC, 0x4
.globl D_800DC2F0
D_800DC2F0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2F0, 0x4
.globl story_piece_318_crossing_snowball
story_piece_318_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C2F4, 0xC
.globl story_piece_319_ice_rock
story_piece_319_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C300, 0x4
.globl D_800DC304
D_800DC304:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C304, 0x4
.globl D_800DC308
D_800DC308:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C308, 0x4
.globl story_piece_319_crossing_snowball
story_piece_319_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C30C, 0xC
.globl story_piece_320_ice_rock
story_piece_320_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C318, 0x4
.globl D_800DC31C
D_800DC31C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C31C, 0x4
.globl D_800DC320
D_800DC320:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C320, 0x4
.globl story_piece_320_crossing_snowball
story_piece_320_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C324, 0xC
.globl story_piece_321_ice_rock
story_piece_321_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C330, 0x4
.globl D_800DC334
D_800DC334:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C334, 0x4
.globl D_800DC338
D_800DC338:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C338, 0x4
.globl story_piece_321_crossing_snowball
story_piece_321_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C33C, 0xC
.globl story_piece_322_ice_rock
story_piece_322_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C348, 0x4
.globl D_800DC34C
D_800DC34C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C34C, 0x4
.globl D_800DC350
D_800DC350:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C350, 0x4
.globl story_piece_322_crossing_snowball
story_piece_322_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C354, 0xC
.globl story_piece_323_ice_rock
story_piece_323_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C360, 0x4
.globl D_800DC364
D_800DC364:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C364, 0x4
.globl D_800DC368
D_800DC368:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C368, 0x4
.globl story_piece_323_crossing_snowball
story_piece_323_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C36C, 0xC
.globl story_piece_324_crossing_snowball
story_piece_324_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C378, 0xC
.globl story_piece_325_ice_rock
story_piece_325_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C384, 0x4
.globl D_800DC388
D_800DC388:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C388, 0x4
.globl D_800DC38C
D_800DC38C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C38C, 0x4
.globl story_piece_326_ice_rocks
story_piece_326_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C390, 0x4
.globl D_800DC394
D_800DC394:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C394, 0x4
.globl D_800DC398
D_800DC398:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C398, 0x4
.globl D_800DC39C
D_800DC39C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C39C, 0x4
.globl D_800DC3A0
D_800DC3A0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3A0, 0x4
.globl D_800DC3A4
D_800DC3A4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3A4, 0x4
.globl story_piece_327_ice_rocks
story_piece_327_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3A8, 0x4
.globl D_800DC3AC
D_800DC3AC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3AC, 0x4
.globl D_800DC3B0
D_800DC3B0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3B0, 0x4
.globl D_800DC3B4
D_800DC3B4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3B4, 0x4
.globl D_800DC3B8
D_800DC3B8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3B8, 0x4
.globl D_800DC3BC
D_800DC3BC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3BC, 0x4
.globl story_piece_329_ice_rocks
story_piece_329_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3C0, 0x4
.globl D_800DC3C4
D_800DC3C4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3C4, 0x4
.globl D_800DC3C8
D_800DC3C8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3C8, 0x4
.globl D_800DC3CC
D_800DC3CC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3CC, 0x4
.globl D_800DC3D0
D_800DC3D0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3D0, 0x4
.globl D_800DC3D4
D_800DC3D4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3D4, 0x4
.globl story_piece_330_crossing_snowball
story_piece_330_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3D8, 0xC
.globl story_piece_331_ice_rocks
story_piece_331_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3E4, 0x4
.globl D_800DC3E8
D_800DC3E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3E8, 0x4
.globl D_800DC3EC
D_800DC3EC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3EC, 0x4
.globl D_800DC3F0
D_800DC3F0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3F0, 0x4
.globl D_800DC3F4
D_800DC3F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3F4, 0x4
.globl D_800DC3F8
D_800DC3F8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3F8, 0x4
.globl story_piece_331_crossing_snowball
story_piece_331_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C3FC, 0xC
.globl story_piece_332_crossing_snowballs
story_piece_332_crossing_snowballs:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C408, 0x18
.globl story_piece_333_ice_rock
story_piece_333_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C420, 0x4
.globl D_800DC424
D_800DC424:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C424, 0x4
.globl D_800DC428
D_800DC428:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C428, 0x4
.globl story_piece_334_ice_rock
story_piece_334_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C42C, 0x4
.globl D_800DC430
D_800DC430:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C430, 0x4
.globl D_800DC434
D_800DC434:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C434, 0x4
.globl story_piece_334_crossing_snowball
story_piece_334_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C438, 0xC
.globl story_piece_335_crossing_snowball
story_piece_335_crossing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C444, 0xC
.globl story_piece_335_ice_rock
story_piece_335_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C450, 0x4
.globl D_800DC454
D_800DC454:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C454, 0x4
.globl D_800DC458
D_800DC458:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C458, 0x4
.globl story_piece_336_crossing_snowballs
story_piece_336_crossing_snowballs:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C45C, 0x18
.globl story_piece_337_ice_rock
story_piece_337_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C474, 0x4
.globl D_800DC478
D_800DC478:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C478, 0x4
.globl D_800DC47C
D_800DC47C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C47C, 0x4
.globl story_piece_338_ice_rocks
story_piece_338_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C480, 0x4
.globl D_800DC484
D_800DC484:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C484, 0x4
.globl D_800DC488
D_800DC488:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C488, 0x4
.globl D_800DC48C
D_800DC48C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C48C, 0x4
.globl D_800DC490
D_800DC490:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C490, 0x4
.globl D_800DC494
D_800DC494:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C494, 0x4
.globl story_piece_340_ice_rocks
story_piece_340_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C498, 0x4
.globl D_800DC49C
D_800DC49C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C49C, 0x4
.globl D_800DC4A0
D_800DC4A0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4A0, 0x4
.globl D_800DC4A4
D_800DC4A4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4A4, 0x4
.globl D_800DC4A8
D_800DC4A8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4A8, 0x4
.globl D_800DC4AC
D_800DC4AC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4AC, 0x4
.globl story_piece_342_ice_rock
story_piece_342_ice_rock:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4B0, 0x4
.globl D_800DC4B4
D_800DC4B4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4B4, 0x4
.globl D_800DC4B8
D_800DC4B8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4B8, 0x4
.globl story_piece_342_crossing_snowballs
story_piece_342_crossing_snowballs:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4BC, 0x18
.globl story_piece_344_ice_rocks
story_piece_344_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4D4, 0x4
.globl D_800DC4D8
D_800DC4D8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4D8, 0x4
.globl D_800DC4DC
D_800DC4DC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4DC, 0x4
.globl D_800DC4E0
D_800DC4E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4E0, 0x4
.globl D_800DC4E4
D_800DC4E4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4E4, 0x4
.globl D_800DC4E8
D_800DC4E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4E8, 0x4
.globl story_piece_346_ice_rocks
story_piece_346_ice_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4EC, 0x4
.globl D_800DC4F0
D_800DC4F0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4F0, 0x4
.globl D_800DC4F4
D_800DC4F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4F4, 0x4
.globl D_800DC4F8
D_800DC4F8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4F8, 0x4
.globl D_800DC4FC
D_800DC4FC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C4FC, 0x4
.globl D_800DC500
D_800DC500:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C500, 0x4
.globl story_piece_358_patrol_moogle
story_piece_358_patrol_moogle:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C504, 0x4
.globl D_800DC508
D_800DC508:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C508, 0x4
.globl D_800DC50C
D_800DC50C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C50C, 0x4
.globl D_800DC510
D_800DC510:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C510, 0x4
.globl D_800DC514
D_800DC514:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C514, 0x4
.globl D_800DC518
D_800DC518:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C518, 0x4
.globl D_800DC51C
D_800DC51C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C51C, 0x4
.globl D_800DC520
D_800DC520:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C520, 0x4
.globl story_piece_359_patrol_moogle
story_piece_359_patrol_moogle:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C524, 0x4
.globl D_800DC528
D_800DC528:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C528, 0x4
.globl D_800DC52C
D_800DC52C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C52C, 0x4
.globl D_800DC530
D_800DC530:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C530, 0x4
.globl D_800DC534
D_800DC534:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C534, 0x4
.globl D_800DC538
D_800DC538:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C538, 0x4
.globl D_800DC53C
D_800DC53C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C53C, 0x4
.globl D_800DC540
D_800DC540:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C540, 0x4
.globl story_piece_360_patrol_moogle
story_piece_360_patrol_moogle:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C544, 0x4
.globl D_800DC548
D_800DC548:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C548, 0x4
.globl D_800DC54C
D_800DC54C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C54C, 0x4
.globl D_800DC550
D_800DC550:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C550, 0x4
.globl D_800DC554
D_800DC554:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C554, 0x4
.globl D_800DC558
D_800DC558:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C558, 0x4
.globl D_800DC55C
D_800DC55C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C55C, 0x4
.globl D_800DC560
D_800DC560:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C560, 0x4
.globl story_piece_361_patrol_moogle
story_piece_361_patrol_moogle:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C564, 0x4
.globl D_800DC568
D_800DC568:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C568, 0x4
.globl D_800DC56C
D_800DC56C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C56C, 0x4
.globl D_800DC570
D_800DC570:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C570, 0x4
.globl D_800DC574
D_800DC574:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C574, 0x4
.globl D_800DC578
D_800DC578:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C578, 0x4
.globl D_800DC57C
D_800DC57C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C57C, 0x4
.globl D_800DC580
D_800DC580:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C580, 0x4
.globl story_piece_362_patrol_moogle
story_piece_362_patrol_moogle:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C584, 0x4
.globl D_800DC588
D_800DC588:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C588, 0x4
.globl D_800DC58C
D_800DC58C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C58C, 0x4
.globl D_800DC590
D_800DC590:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C590, 0x4
.globl D_800DC594
D_800DC594:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C594, 0x4
.globl D_800DC598
D_800DC598:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C598, 0x4
.globl D_800DC59C
D_800DC59C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C59C, 0x4
.globl D_800DC5A0
D_800DC5A0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5A0, 0x4
.globl story_piece_363_patrol_moogles
story_piece_363_patrol_moogles:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5A4, 0x4
.globl D_800DC5A8
D_800DC5A8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5A8, 0x4
.globl D_800DC5AC
D_800DC5AC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5AC, 0x4
.globl D_800DC5B0
D_800DC5B0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5B0, 0x4
.globl D_800DC5B4
D_800DC5B4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5B4, 0x4
.globl D_800DC5B8
D_800DC5B8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5B8, 0x4
.globl D_800DC5BC
D_800DC5BC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5BC, 0x4
.globl D_800DC5C0
D_800DC5C0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5C0, 0x4
.globl D_800DC5C4
D_800DC5C4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5C4, 0x4
.globl D_800DC5C8
D_800DC5C8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5C8, 0x4
.globl D_800DC5CC
D_800DC5CC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5CC, 0x4
.globl D_800DC5D0
D_800DC5D0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5D0, 0x4
.globl D_800DC5D4
D_800DC5D4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5D4, 0x4
.globl D_800DC5D8
D_800DC5D8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5D8, 0x4
.globl D_800DC5DC
D_800DC5DC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5DC, 0x4
.globl D_800DC5E0
D_800DC5E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5E0, 0x4
.globl story_piece_371_snow_dome
story_piece_371_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5E4, 0x4
.globl D_800DC5E8
D_800DC5E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5E8, 0x4
.globl D_800DC5EC
D_800DC5EC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5EC, 0x4
.globl story_piece_373_snow_dome
story_piece_373_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5F0, 0x4
.globl D_800DC5F4
D_800DC5F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5F4, 0x4
.globl D_800DC5F8
D_800DC5F8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5F8, 0x4
.globl story_piece_374_crossing_moogle
story_piece_374_crossing_moogle:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C5FC, 0x4
.globl D_800DC600
D_800DC600:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C600, 0x4
.globl D_800DC604
D_800DC604:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C604, 0x4
.globl D_800DC608
D_800DC608:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C608, 0x4
.globl D_800DC60C
D_800DC60C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C60C, 0x4
.globl D_800DC610
D_800DC610:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C610, 0x4
.globl D_800DC614
D_800DC614:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C614, 0x4
.globl story_piece_375_snow_dome
story_piece_375_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C618, 0x4
.globl D_800DC61C
D_800DC61C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C61C, 0x4
.globl D_800DC620
D_800DC620:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C620, 0x4
.globl story_piece_376_crossing_moogle
story_piece_376_crossing_moogle:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C624, 0x4
.globl D_800DC628
D_800DC628:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C628, 0x4
.globl D_800DC62C
D_800DC62C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C62C, 0x4
.globl D_800DC630
D_800DC630:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C630, 0x4
.globl D_800DC634
D_800DC634:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C634, 0x4
.globl D_800DC638
D_800DC638:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C638, 0x4
.globl D_800DC63C
D_800DC63C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C63C, 0x4
.globl story_piece_377_snow_dome
story_piece_377_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C640, 0x4
.globl D_800DC644
D_800DC644:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C644, 0x4
.globl D_800DC648
D_800DC648:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C648, 0x4
.globl story_piece_379_snow_dome
story_piece_379_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C64C, 0x4
.globl D_800DC650
D_800DC650:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C650, 0x4
.globl D_800DC654
D_800DC654:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C654, 0x4
.globl story_piece_380_crossing_moogles
story_piece_380_crossing_moogles:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C658, 0x4
.globl D_800DC65C
D_800DC65C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C65C, 0x4
.globl D_800DC660
D_800DC660:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C660, 0x4
.globl D_800DC664
D_800DC664:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C664, 0x4
.globl D_800DC668
D_800DC668:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C668, 0x4
.globl D_800DC66C
D_800DC66C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C66C, 0x4
.globl D_800DC670
D_800DC670:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C670, 0x4
.globl D_800DC674
D_800DC674:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C674, 0x4
.globl D_800DC678
D_800DC678:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C678, 0x4
.globl D_800DC67C
D_800DC67C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C67C, 0x4
.globl D_800DC680
D_800DC680:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C680, 0x4
.globl D_800DC684
D_800DC684:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C684, 0x4
.globl D_800DC688
D_800DC688:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C688, 0x4
.globl D_800DC68C
D_800DC68C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C68C, 0x4
.globl story_piece_381_snow_dome
story_piece_381_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C690, 0x4
.globl D_800DC694
D_800DC694:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C694, 0x4
.globl D_800DC698
D_800DC698:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C698, 0x4
.globl story_piece_383_snow_domes
story_piece_383_snow_domes:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C69C, 0x4
.globl D_800DC6A0
D_800DC6A0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6A0, 0x4
.globl D_800DC6A4
D_800DC6A4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6A4, 0x4
.globl D_800DC6A8
D_800DC6A8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6A8, 0x4
.globl D_800DC6AC
D_800DC6AC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6AC, 0x4
.globl D_800DC6B0
D_800DC6B0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6B0, 0x4
.globl story_piece_384_crossing_moogles
story_piece_384_crossing_moogles:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6B4, 0x4
.globl D_800DC6B8
D_800DC6B8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6B8, 0x4
.globl D_800DC6BC
D_800DC6BC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6BC, 0x4
.globl D_800DC6C0
D_800DC6C0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6C0, 0x4
.globl D_800DC6C4
D_800DC6C4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6C4, 0x4
.globl D_800DC6C8
D_800DC6C8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6C8, 0x4
.globl D_800DC6CC
D_800DC6CC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6CC, 0x4
.globl D_800DC6D0
D_800DC6D0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6D0, 0x4
.globl D_800DC6D4
D_800DC6D4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6D4, 0x4
.globl D_800DC6D8
D_800DC6D8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6D8, 0x4
.globl D_800DC6DC
D_800DC6DC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6DC, 0x4
.globl D_800DC6E0
D_800DC6E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6E0, 0x4
.globl D_800DC6E4
D_800DC6E4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6E4, 0x4
.globl D_800DC6E8
D_800DC6E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6E8, 0x4
.globl story_piece_385_snow_dome
story_piece_385_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6EC, 0x4
.globl D_800DC6F0
D_800DC6F0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6F0, 0x4
.globl D_800DC6F4
D_800DC6F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6F4, 0x4
.globl story_piece_387_snow_dome
story_piece_387_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6F8, 0x4
.globl D_800DC6FC
D_800DC6FC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C6FC, 0x4
.globl D_800DC700
D_800DC700:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C700, 0x4
.globl story_piece_389_snow_dome
story_piece_389_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C704, 0x4
.globl D_800DC708
D_800DC708:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C708, 0x4
.globl D_800DC70C
D_800DC70C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C70C, 0x4
.globl story_piece_391_snow_dome
story_piece_391_snow_dome:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C710, 0x4
.globl D_800DC714
D_800DC714:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C714, 0x4
.globl D_800DC718
D_800DC718:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C718, 0x4
.globl story_piece_393_snow_domes
story_piece_393_snow_domes:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C71C, 0x4
.globl D_800DC720
D_800DC720:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C720, 0x4
.globl D_800DC724
D_800DC724:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C724, 0x4
.globl D_800DC728
D_800DC728:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C728, 0x4
.globl D_800DC72C
D_800DC72C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C72C, 0x4
.globl D_800DC730
D_800DC730:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C730, 0x4
.globl story_piece_394_crossing_moogles
story_piece_394_crossing_moogles:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C734, 0x4
.globl D_800DC738
D_800DC738:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C738, 0x4
.globl D_800DC73C
D_800DC73C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C73C, 0x4
.globl D_800DC740
D_800DC740:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C740, 0x4
.globl D_800DC744
D_800DC744:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C744, 0x4
.globl D_800DC748
D_800DC748:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C748, 0x4
.globl D_800DC74C
D_800DC74C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C74C, 0x4
.globl D_800DC750
D_800DC750:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C750, 0x4
.globl D_800DC754
D_800DC754:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C754, 0x4
.globl D_800DC758
D_800DC758:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C758, 0x4
.globl D_800DC75C
D_800DC75C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C75C, 0x4
.globl D_800DC760
D_800DC760:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C760, 0x4
.globl D_800DC764
D_800DC764:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C764, 0x4
.globl D_800DC768
D_800DC768:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C768, 0x4
.globl story_piece_401_balloon
story_piece_401_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C76C, 0x4
.globl D_800DC770
D_800DC770:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C770, 0x4
.globl D_800DC774
D_800DC774:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C774, 0x4
.globl story_piece_415_crystal_group
story_piece_415_crystal_group:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C778, 0x4
.globl D_800DC77C
D_800DC77C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C77C, 0x4
.globl D_800DC780
D_800DC780:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C780, 0x4
.globl story_piece_416_crystal_groups
story_piece_416_crystal_groups:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C784, 0x4
.globl D_800DC788
D_800DC788:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C788, 0x4
.globl D_800DC78C
D_800DC78C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C78C, 0x4
.globl D_800DC790
D_800DC790:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C790, 0x4
.globl D_800DC794
D_800DC794:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C794, 0x4
.globl D_800DC798
D_800DC798:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C798, 0x4
.globl story_piece_417_crystal_group
story_piece_417_crystal_group:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C79C, 0x4
.globl D_800DC7A0
D_800DC7A0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7A0, 0x4
.globl D_800DC7A4
D_800DC7A4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7A4, 0x4
.globl story_piece_417_crystals
story_piece_417_crystals:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7A8, 0x4
.globl D_800DC7AC
D_800DC7AC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7AC, 0x4
.globl D_800DC7B0
D_800DC7B0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7B0, 0x4
.globl D_800DC7B4
D_800DC7B4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7B4, 0x4
.globl D_800DC7B8
D_800DC7B8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7B8, 0x4
.globl D_800DC7BC
D_800DC7BC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7BC, 0x4
.globl story_piece_424_crystal_groups
story_piece_424_crystal_groups:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7C0, 0x4
.globl D_800DC7C4
D_800DC7C4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7C4, 0x4
.globl D_800DC7C8
D_800DC7C8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7C8, 0x4
.globl D_800DC7CC
D_800DC7CC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7CC, 0x4
.globl D_800DC7D0
D_800DC7D0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7D0, 0x4
.globl D_800DC7D4
D_800DC7D4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7D4, 0x4
.globl story_piece_425_crystal_group
story_piece_425_crystal_group:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7D8, 0x4
.globl D_800DC7DC
D_800DC7DC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7DC, 0x4
.globl D_800DC7E0
D_800DC7E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7E0, 0x4
.globl story_piece_426_crystal_groups
story_piece_426_crystal_groups:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7E4, 0x4
.globl D_800DC7E8
D_800DC7E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7E8, 0x4
.globl D_800DC7EC
D_800DC7EC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7EC, 0x4
.globl D_800DC7F0
D_800DC7F0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7F0, 0x4
.globl D_800DC7F4
D_800DC7F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7F4, 0x4
.globl D_800DC7F8
D_800DC7F8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7F8, 0x4
.globl story_piece_427_crystal_group
story_piece_427_crystal_group:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C7FC, 0x4
.globl D_800DC800
D_800DC800:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C800, 0x4
.globl D_800DC804
D_800DC804:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C804, 0x4
.globl story_piece_427_crystals
story_piece_427_crystals:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C808, 0x4
.globl D_800DC80C
D_800DC80C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C80C, 0x4
.globl D_800DC810
D_800DC810:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C810, 0x4
.globl D_800DC814
D_800DC814:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C814, 0x4
.globl D_800DC818
D_800DC818:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C818, 0x4
.globl D_800DC81C
D_800DC81C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C81C, 0x4
.globl story_piece_428_crystal_groups
story_piece_428_crystal_groups:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C820, 0x4
.globl D_800DC824
D_800DC824:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C824, 0x4
.globl D_800DC828
D_800DC828:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C828, 0x4
.globl D_800DC82C
D_800DC82C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C82C, 0x4
.globl D_800DC830
D_800DC830:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C830, 0x4
.globl D_800DC834
D_800DC834:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C834, 0x4
.globl story_piece_429_crystal_group
story_piece_429_crystal_group:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C838, 0x4
.globl D_800DC83C
D_800DC83C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C83C, 0x4
.globl D_800DC840
D_800DC840:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C840, 0x4
.globl story_piece_429_crystals
story_piece_429_crystals:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C844, 0x4
.globl D_800DC848
D_800DC848:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C848, 0x4
.globl D_800DC84C
D_800DC84C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C84C, 0x4
.globl D_800DC850
D_800DC850:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C850, 0x4
.globl D_800DC854
D_800DC854:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C854, 0x4
.globl D_800DC858
D_800DC858:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C858, 0x4
.globl story_piece_430_crystal_groups
story_piece_430_crystal_groups:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C85C, 0x4
.globl D_800DC860
D_800DC860:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C860, 0x4
.globl D_800DC864
D_800DC864:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C864, 0x4
.globl D_800DC868
D_800DC868:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C868, 0x4
.globl D_800DC86C
D_800DC86C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C86C, 0x4
.globl D_800DC870
D_800DC870:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C870, 0x4
.globl story_piece_431_crystal_group
story_piece_431_crystal_group:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C874, 0x4
.globl D_800DC878
D_800DC878:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C878, 0x4
.globl D_800DC87C
D_800DC87C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C87C, 0x4
.globl story_piece_431_crystals
story_piece_431_crystals:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C880, 0x4
.globl D_800DC884
D_800DC884:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C884, 0x4
.globl D_800DC888
D_800DC888:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C888, 0x4
.globl D_800DC88C
D_800DC88C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C88C, 0x4
.globl D_800DC890
D_800DC890:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C890, 0x4
.globl D_800DC894
D_800DC894:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C894, 0x4
.globl story_piece_432_crystal_groups
story_piece_432_crystal_groups:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C898, 0x4
.globl D_800DC89C
D_800DC89C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C89C, 0x4
.globl D_800DC8A0
D_800DC8A0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8A0, 0x4
.globl D_800DC8A4
D_800DC8A4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8A4, 0x4
.globl D_800DC8A8
D_800DC8A8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8A8, 0x4
.globl D_800DC8AC
D_800DC8AC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8AC, 0x4
.globl story_piece_432_crystals
story_piece_432_crystals:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8B0, 0x4
.globl D_800DC8B4
D_800DC8B4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8B4, 0x4
.globl D_800DC8B8
D_800DC8B8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8B8, 0x4
.globl D_800DC8BC
D_800DC8BC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8BC, 0x4
.globl D_800DC8C0
D_800DC8C0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8C0, 0x4
.globl D_800DC8C4
D_800DC8C4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8C4, 0x4
.globl story_piece_439_crystal_group
story_piece_439_crystal_group:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8C8, 0x4
.globl D_800DC8CC
D_800DC8CC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8CC, 0x4
.globl D_800DC8D0
D_800DC8D0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8D0, 0x4
.globl story_piece_440_crystal_groups
story_piece_440_crystal_groups:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8D4, 0x4
.globl D_800DC8D8
D_800DC8D8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8D8, 0x4
.globl D_800DC8DC
D_800DC8DC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8DC, 0x4
.globl D_800DC8E0
D_800DC8E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8E0, 0x4
.globl D_800DC8E4
D_800DC8E4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8E4, 0x4
.globl D_800DC8E8
D_800DC8E8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8E8, 0x4
.globl story_piece_441_crystal_group
story_piece_441_crystal_group:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8EC, 0x4
.globl D_800DC8F0
D_800DC8F0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8F0, 0x4
.globl D_800DC8F4
D_800DC8F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8F4, 0x4
.globl story_piece_441_crystals
story_piece_441_crystals:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8F8, 0x4
.globl D_800DC8FC
D_800DC8FC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C8FC, 0x4
.globl D_800DC900
D_800DC900:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C900, 0x4
.globl D_800DC904
D_800DC904:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C904, 0x4
.globl D_800DC908
D_800DC908:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C908, 0x4
.globl D_800DC90C
D_800DC90C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C90C, 0x4
.globl D_800DC910
D_800DC910:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C910, 0x4
.globl D_800DC914
D_800DC914:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C914, 0x4
.globl D_800DC918
D_800DC918:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C918, 0x4
.globl D_800DC91C
D_800DC91C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C91C, 0x4
.globl D_800DC920
D_800DC920:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C920, 0x4
.globl D_800DC924
D_800DC924:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C924, 0x4
.globl story_piece_442_crystal_groups
story_piece_442_crystal_groups:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C928, 0x4
.globl D_800DC92C
D_800DC92C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C92C, 0x4
.globl D_800DC930
D_800DC930:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C930, 0x4
.globl D_800DC934
D_800DC934:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C934, 0x4
.globl D_800DC938
D_800DC938:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C938, 0x4
.globl D_800DC93C
D_800DC93C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C93C, 0x4
.globl story_piece_465_snowy_rocks
story_piece_465_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C940, 0x4
.globl D_800DC944
D_800DC944:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C944, 0x4
.globl D_800DC948
D_800DC948:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C948, 0x4
.globl D_800DC94C
D_800DC94C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C94C, 0x4
.globl D_800DC950
D_800DC950:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C950, 0x4
.globl D_800DC954
D_800DC954:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C954, 0x4
.globl story_piece_467_snowy_rocks
story_piece_467_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C958, 0x4
.globl D_800DC95C
D_800DC95C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C95C, 0x4
.globl D_800DC960
D_800DC960:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C960, 0x4
.globl D_800DC964
D_800DC964:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C964, 0x4
.globl D_800DC968
D_800DC968:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C968, 0x4
.globl D_800DC96C
D_800DC96C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C96C, 0x4
.globl story_piece_468_bouncing_snowballs
story_piece_468_bouncing_snowballs:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C970, 0x18
.globl story_piece_469_snowy_rocks
story_piece_469_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C988, 0x4
.globl D_800DC98C
D_800DC98C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C98C, 0x4
.globl D_800DC990
D_800DC990:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C990, 0x4
.globl D_800DC994
D_800DC994:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C994, 0x4
.globl D_800DC998
D_800DC998:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C998, 0x4
.globl D_800DC99C
D_800DC99C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C99C, 0x4
.globl story_piece_470_bouncing_snowballs
story_piece_470_bouncing_snowballs:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9A0, 0x18
.globl story_piece_473_snowy_rocks
story_piece_473_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9B8, 0x4
.globl D_800DC9BC
D_800DC9BC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9BC, 0x4
.globl D_800DC9C0
D_800DC9C0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9C0, 0x4
.globl D_800DC9C4
D_800DC9C4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9C4, 0x4
.globl D_800DC9C8
D_800DC9C8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9C8, 0x4
.globl D_800DC9CC
D_800DC9CC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9CC, 0x4
.globl story_piece_474_snowy_rocks
story_piece_474_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9D0, 0x4
.globl D_800DC9D4
D_800DC9D4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9D4, 0x4
.globl D_800DC9D8
D_800DC9D8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9D8, 0x4
.globl D_800DC9DC
D_800DC9DC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9DC, 0x4
.globl D_800DC9E0
D_800DC9E0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9E0, 0x4
.globl D_800DC9E4
D_800DC9E4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9E4, 0x4
.globl story_piece_475_snowy_rocks
story_piece_475_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9E8, 0x4
.globl D_800DC9EC
D_800DC9EC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9EC, 0x4
.globl D_800DC9F0
D_800DC9F0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9F0, 0x4
.globl D_800DC9F4
D_800DC9F4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9F4, 0x4
.globl D_800DC9F8
D_800DC9F8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9F8, 0x4
.globl D_800DC9FC
D_800DC9FC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3C9FC, 0x4
.globl story_piece_477_bouncing_snowball
story_piece_477_bouncing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA00, 0xC
.globl story_piece_478_bouncing_snowball
story_piece_478_bouncing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA0C, 0xC
.globl story_piece_479_snowy_rocks
story_piece_479_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA18, 0x4
.globl D_800DCA1C
D_800DCA1C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA1C, 0x4
.globl D_800DCA20
D_800DCA20:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA20, 0x4
.globl D_800DCA24
D_800DCA24:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA24, 0x4
.globl D_800DCA28
D_800DCA28:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA28, 0x4
.globl D_800DCA2C
D_800DCA2C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA2C, 0x4
.globl story_piece_480_snowy_rocks
story_piece_480_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA30, 0x4
.globl D_800DCA34
D_800DCA34:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA34, 0x4
.globl D_800DCA38
D_800DCA38:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA38, 0x4
.globl D_800DCA3C
D_800DCA3C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA3C, 0x4
.globl D_800DCA40
D_800DCA40:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA40, 0x4
.globl D_800DCA44
D_800DCA44:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA44, 0x4
.globl story_piece_483_bouncing_snowballs
story_piece_483_bouncing_snowballs:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA48, 0x18
.globl story_piece_484_bouncing_snowball
story_piece_484_bouncing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA60, 0xC
.globl story_piece_485_bouncing_snowball
story_piece_485_bouncing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA6C, 0xC
.globl story_piece_485_snowy_rocks
story_piece_485_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA78, 0x4
.globl D_800DCA7C
D_800DCA7C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA7C, 0x4
.globl D_800DCA80
D_800DCA80:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA80, 0x4
.globl D_800DCA84
D_800DCA84:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA84, 0x4
.globl D_800DCA88
D_800DCA88:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA88, 0x4
.globl D_800DCA8C
D_800DCA8C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA8C, 0x4
.globl story_piece_486_bouncing_snowball
story_piece_486_bouncing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA90, 0xC
.globl story_piece_487_bouncing_snowball
story_piece_487_bouncing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CA9C, 0xC
.globl story_piece_488_bouncing_snowball
story_piece_488_bouncing_snowball:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAA8, 0xC
.globl story_piece_489_snowy_rocks
story_piece_489_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAB4, 0x4
.globl D_800DCAB8
D_800DCAB8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAB8, 0x4
.globl D_800DCABC
D_800DCABC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CABC, 0x4
.globl D_800DCAC0
D_800DCAC0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAC0, 0x4
.globl D_800DCAC4
D_800DCAC4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAC4, 0x4
.globl D_800DCAC8
D_800DCAC8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAC8, 0x4
.globl story_ceiling_heights
story_ceiling_heights:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CACC, 0x18
.globl story_piece_490_snowy_rocks
story_piece_490_snowy_rocks:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAE4, 0x4
.globl D_800DCAE8
D_800DCAE8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAE8, 0x4
.globl D_800DCAEC
D_800DCAEC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAEC, 0x4
.globl D_800DCAF0
D_800DCAF0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAF0, 0x4
.globl D_800DCAF4
D_800DCAF4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAF4, 0x4
.globl D_800DCAF8
D_800DCAF8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAF8, 0x4
.globl story_piece_501_balloon
story_piece_501_balloon:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CAFC, 0x4
.globl D_800DCB00
D_800DCB00:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CB00, 0x4
.globl D_800DCB04
D_800DCB04:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CB04, 0x4
.globl story_piece_519_stalactites
story_piece_519_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CB08, 0x30
.globl story_piece_520_stalactites
story_piece_520_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CB38, 0x20
.globl story_piece_525_stalactites
story_piece_525_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CB58, 0x30
.globl story_piece_526_stalactites
story_piece_526_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CB88, 0x20
.globl story_piece_527_stalactites
story_piece_527_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CBA8, 0x20
.globl story_piece_528_stalactites
story_piece_528_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CBC8, 0x40
.globl story_piece_529_stalactites
story_piece_529_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CC08, 0x30
.globl story_piece_530_stalactites
story_piece_530_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CC38, 0x20
.globl story_piece_531_stalactites
story_piece_531_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CC58, 0x20
.globl story_piece_532_stalactites
story_piece_532_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CC78, 0x20
.globl story_piece_533_stalactites
story_piece_533_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CC98, 0x20
.globl story_piece_534_stalactites
story_piece_534_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CCB8, 0x20
.globl story_piece_535_stalactites
story_piece_535_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CCD8, 0x40
.globl story_piece_536_stalactites
story_piece_536_stalactites:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD18, 0x20
.globl story_piece_557_snowmen
story_piece_557_snowmen:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD38, 0x4
.globl D_800DCD3C
D_800DCD3C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD3C, 0x4
.globl D_800DCD40
D_800DCD40:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD40, 0x4
.globl D_800DCD44
D_800DCD44:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD44, 0x4
.globl D_800DCD48
D_800DCD48:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD48, 0x4
.globl D_800DCD4C
D_800DCD4C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD4C, 0x4
.globl D_800DCD50
D_800DCD50:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD50, 0x4
.globl D_800DCD54
D_800DCD54:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD54, 0x4
.globl D_800DCD58
D_800DCD58:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD58, 0x4
.globl story_piece_558_snowmen
story_piece_558_snowmen:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD5C, 0x4
.globl D_800DCD60
D_800DCD60:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD60, 0x4
.globl D_800DCD64
D_800DCD64:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD64, 0x4
.globl D_800DCD68
D_800DCD68:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD68, 0x4
.globl D_800DCD6C
D_800DCD6C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD6C, 0x4
.globl D_800DCD70
D_800DCD70:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD70, 0x4
.globl story_piece_559_snowmen
story_piece_559_snowmen:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD74, 0x4
.globl D_800DCD78
D_800DCD78:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD78, 0x4
.globl D_800DCD7C
D_800DCD7C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD7C, 0x4
.globl D_800DCD80
D_800DCD80:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD80, 0x4
.globl D_800DCD84
D_800DCD84:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD84, 0x4
.globl D_800DCD88
D_800DCD88:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD88, 0x4
.globl D_800DCD8C
D_800DCD8C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD8C, 0x4
.globl D_800DCD90
D_800DCD90:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD90, 0x4
.globl D_800DCD94
D_800DCD94:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD94, 0x4
.globl story_piece_560_snowmen
story_piece_560_snowmen:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD98, 0x4
.globl D_800DCD9C
D_800DCD9C:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CD9C, 0x4
.globl D_800DCDA0
D_800DCDA0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDA0, 0x4
.globl D_800DCDA4
D_800DCDA4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDA4, 0x4
.globl D_800DCDA8
D_800DCDA8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDA8, 0x4
.globl D_800DCDAC
D_800DCDAC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDAC, 0x4
.globl story_piece_561_big_snowmen
story_piece_561_big_snowmen:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDB0, 0x4
.globl D_800DCDB4
D_800DCDB4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDB4, 0x4
.globl D_800DCDB8
D_800DCDB8:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDB8, 0x4
.globl D_800DCDBC
D_800DCDBC:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDBC, 0x4
.globl D_800DCDC0
D_800DCDC0:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDC0, 0x4
.globl D_800DCDC4
D_800DCDC4:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDC4, 0x4
.globl story_piece_routines
story_piece_routines:
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDC8, 0x20
    .word PlaceStoryPiece8Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CDEC, 0x18
    .word PlaceStoryPiece15Log
    .word PlaceStoryPiece16Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CE0C, 0xC
    .word PlaceStoryPiece20Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CE1C, 0x14
    .word PlaceStoryPiece26Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CE34, 0x10
    .word PlaceStoryPiece31Snowmen
    .word PlaceStoryPiece32Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CE4C, 0x1C
    .word PlaceStoryPiece40Snowmen
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CE6C, 0x1C
    .word PlaceStoryPiece48Snowmen
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CE8C, 0x4
    .word PlaceStoryPiece50BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CE94, 0x14
    .word PlaceStoryPiece56Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CEAC, 0x4
    .word PlaceStoryPiece58Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CEB4, 0x8
    .word PlaceStoryPiece61Log
    .word PlaceStoryPiece62Nothing
    .word PlaceStoryPiece63Log
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CEC8, 0x8
    .word PlaceStoryPiece66Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CED4, 0x18
    .word PlaceStoryPiece73Snowman
    .word PlaceStoryPiece74Snowman
    .word PlaceStoryPiece75Snowman
    .word PlaceStoryPiece76Snowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CEFC, 0x8
    .word PlaceStoryPiece79Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CF08, 0x14
    .word PlaceStoryPiece85Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CF20, 0x14
    .word PlaceStoryPiece91Nothing
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CF38, 0x5C
    .word PlaceStoryPiece115BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CF98, 0x40
    .word PlaceStoryPiece132Balloons
    .word PlaceStoryPiece133Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CFE0, 0x10
    .word PlaceStoryPiece138Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3CFF4, 0x1C
    .word PlaceStoryPiece146Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D014, 0x4
    .word PlaceStoryPiece148Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D01C, 0x1C
    .word PlaceStoryPiece156Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D03C, 0x10
    .word PlaceStoryPiece161JumpSigns
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D050, 0x4
    .word PlaceStoryPiece163Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D058, 0x24
    .word PlaceStoryPiece173JumpSign
    .word PlaceStoryPiece174Balloon
    .word PlaceStoryPiece175BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D088, 0x4
    .word PlaceStoryPiece177JumpSign
    .word PlaceStoryPiece178Balloon
    .word PlaceStoryPiece175BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D098, 0x4
    .word PlaceStoryPiece173JumpSign
    .word PlaceStoryPiece174Balloon
    .word PlaceStoryPiece175BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D0A8, 0x4
    .word PlaceStoryPiece177JumpSign
    .word PlaceStoryPiece178Balloon
    .word PlaceStoryPiece175BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D0B8, 0x4
    .word PlaceStoryPiece173JumpSign
    .word PlaceStoryPiece174Balloon
    .word PlaceStoryPiece175BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D0C8, 0x4
    .word PlaceStoryPiece177JumpSign
    .word PlaceStoryPiece178Balloon
    .word PlaceStoryPiece175BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D0D8, 0x4
    .word PlaceStoryPiece173JumpSign
    .word PlaceStoryPiece174Balloon
    .word PlaceStoryPiece199BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D0E8, 0x4
    .word PlaceStoryPiece177JumpSign
    .word PlaceStoryPiece178Balloon
    .word PlaceStoryPiece199BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D0F8, 0x4
    .word PlaceStoryPiece173JumpSign
    .word PlaceStoryPiece206Balloon
    .word PlaceStoryPiece199BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D108, 0x4
    .word PlaceStoryPiece177JumpSign
    .word PlaceStoryPiece210Balloon
    .word PlaceStoryPiece199BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D118, 0x4
    .word PlaceStoryPiece173JumpSign
    .word PlaceStoryPiece206Balloon
    .word PlaceStoryPiece199BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D128, 0x4
    .word PlaceStoryPiece177JumpSign
    .word PlaceStoryPiece210Balloon
    .word PlaceStoryPiece199BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D138, 0x28
    .word PlaceStoryPiece230Nothing
    .word PlaceStoryPiece231Nothing
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D168, 0x4
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece236Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece239Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece243Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece248Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece252Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece256Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .word PlaceStoryPiece233Trees
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D1D8, 0x14
    .word PlaceStoryPiece265Snowmen
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D1F0, 0xC
    .word PlaceStoryPiece269Snowman
    .word PlaceStoryPiece270Snowmen
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D204, 0x18
    .word PlaceStoryPiece277BigSnowman
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D220, 0x5C
    .word PlaceStoryPiece301Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D280, 0x38
    .word PlaceStoryPiece316IceRocks
    .word PlaceStoryPiece317IceRock
    .word PlaceStoryPiece318CrossingSnowball
    .word PlaceStoryPiece319IceRock
    .word PlaceStoryPiece320IceRock
    .word PlaceStoryPiece321IceRock
    .word PlaceStoryPiece322IceRock
    .word PlaceStoryPiece323IceRock
    .word PlaceStoryPiece324CrossingSnowball
    .word PlaceStoryPiece325IceRock
    .word PlaceStoryPiece326IceRocks
    .word PlaceStoryPiece327IceRocks
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D2E8, 0x4
    .word PlaceStoryPiece329IceRocks
    .word PlaceStoryPiece330CrossingSnowball
    .word PlaceStoryPiece331CrossingSnowball
    .word PlaceStoryPiece332CrossingSnowballs
    .word PlaceStoryPiece333IceRock
    .word PlaceStoryPiece334CrossingSnowball
    .word PlaceStoryPiece335IceRock
    .word PlaceStoryPiece336CrossingSnowballs
    .word PlaceStoryPiece337IceRock
    .word PlaceStoryPiece338IceRocks
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D314, 0x4
    .word PlaceStoryPiece340IceRocks
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D31C, 0x4
    .word PlaceStoryPiece342IceRock
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D324, 0x4
    .word PlaceStoryPiece344IceRocks
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D32C, 0x4
    .word PlaceStoryPiece346IceRocks
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D334, 0x2C
    .word PlaceStoryPiece358PatrolMoogle
    .word PlaceStoryPiece359PatrolMoogle
    .word PlaceStoryPiece360PatrolMoogle
    .word PlaceStoryPiece361PatrolMoogle
    .word PlaceStoryPiece362PatrolMoogle
    .word PlaceStoryPiece363PatrolMoogles
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D378, 0x1C
    .word PlaceStoryPiece371SnowDome
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D398, 0x4
    .word PlaceStoryPiece373SnowDome
    .word PlaceStoryPiece374CrossingMoogle
    .word PlaceStoryPiece375SnowDome
    .word PlaceStoryPiece376CrossingMoogle
    .word PlaceStoryPiece377SnowDome
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D3B0, 0x4
    .word PlaceStoryPiece379SnowDome
    .word PlaceStoryPiece380CrossingMoogles
    .word PlaceStoryPiece381SnowDome
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D3C0, 0x4
    .word PlaceStoryPiece383SnowDomes
    .word PlaceStoryPiece384CrossingMoogles
    .word PlaceStoryPiece385SnowDome
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D3D0, 0x4
    .word PlaceStoryPiece387SnowDome
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D3D8, 0x4
    .word PlaceStoryPiece389SnowDome
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D3E0, 0x4
    .word PlaceStoryPiece391SnowDome
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D3E8, 0x4
    .word PlaceStoryPiece393SnowDomes
    .word PlaceStoryPiece394CrossingMoogles
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D3F4, 0x18
    .word PlaceStoryPiece401Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D410, 0x34
    .word PlaceStoryPiece415CrystalGroup
    .word PlaceStoryPiece416CrystalGroups
    .word PlaceStoryPiece417CrystalGroup
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D450, 0x18
    .word PlaceStoryPiece424CrystalGroups
    .word PlaceStoryPiece425CrystalGroup
    .word PlaceStoryPiece426CrystalGroups
    .word PlaceStoryPiece427CrystalGroup
    .word PlaceStoryPiece428CrystalGroups
    .word PlaceStoryPiece429CrystalGroup
    .word PlaceStoryPiece430CrystalGroups
    .word PlaceStoryPiece431CrystalGroup
    .word PlaceStoryPiece432CrystalGroups
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D48C, 0x18
    .word PlaceStoryPiece439CrystalGroup
    .word PlaceStoryPiece440CrystalGroups
    .word PlaceStoryPiece441CrystalGroup
    .word PlaceStoryPiece442CrystalGroups
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D4B4, 0x58
    .word PlaceStoryPiece465SnowyRocks
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D510, 0x4
    .word PlaceStoryPiece467SnowyRocks
    .word PlaceStoryPiece468BouncingSnowballs
    .word PlaceStoryPiece469SnowyRocks
    .word PlaceStoryPiece470BouncingSnowballs
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D524, 0x8
    .word PlaceStoryPiece473SnowyRocks
    .word PlaceStoryPiece474SnowyRocks
    .word PlaceStoryPiece475SnowyRocks
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D538, 0x4
    .word PlaceStoryPiece477BouncingSnowball
    .word PlaceStoryPiece478BouncingSnowball
    .word PlaceStoryPiece479SnowyRocks
    .word PlaceStoryPiece480SnowyRocks
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D54C, 0x8
    .word PlaceStoryPiece483BouncingSnowballs
    .word PlaceStoryPiece484BouncingSnowball
    .word PlaceStoryPiece485BouncingSnowball
    .word PlaceStoryPiece486BouncingSnowball
    .word PlaceStoryPiece487BouncingSnowball
    .word PlaceStoryPiece488BouncingSnowball
    .word PlaceStoryPiece489SnowyRocks
    .word PlaceStoryPiece490SnowyRocks
    .word CheckStoryPiece491Ceiling
    .word CheckStoryPiece492Ceiling
    .word CheckStoryPiece492Ceiling
    .word CheckStoryPiece492Ceiling
    .word CheckStoryPiece492Ceiling
    .word CheckStoryPiece492Ceiling
    .word CheckStoryPiece492Ceiling
    .word CheckStoryPiece492Ceiling
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D594, 0x8
    .word PlaceStoryPiece501Balloon
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D5A0, 0x40
    .word PlayStoryPiece518Sound
    .word PlaceStoryPiece519Stalactites
    .word PlaceStoryPiece520Stalactites
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D5EC, 0x10
    .word PlaceStoryPiece525Stalactites
    .word PlaceStoryPiece526Stalactites
    .word PlaceStoryPiece527Stalactites
    .word PlaceStoryPiece528Stalactites
    .word PlaceStoryPiece529Stalactites
    .word PlaceStoryPiece530Stalactites
    .word PlaceStoryPiece531Stalactites
    .word PlaceStoryPiece532Stalactites
    .word PlaceStoryPiece533Stalactites
    .word PlaceStoryPiece534Stalactites
    .word PlaceStoryPiece535Stalactites
    .word PlaceStoryPiece536Stalactites
    .incbin "orig/psx-jp/img/SNOBO.BIN", 0x3D62C, 0x50
    .word PlaceStoryPiece557Snowmen
    .word PlaceStoryPiece558Snowmen
    .word PlaceStoryPiece559Snowmen
    .word PlaceStoryPiece560Snowmen
    .word PlaceStoryPiece561BigSnowmen

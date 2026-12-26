# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tupon 801B0024 D_801B0024
.section .data.D_801B0024, "aw", @progbits
.globl D_801B0024
D_801B0024:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x24, 0x4

# @data m_tupon 801B6660 typhon_textures
.section .data.typhon_textures, "aw", @progbits
.globl typhon_textures
typhon_textures:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x6660, 0x21D90
.globl D_801D83F0
D_801D83F0:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x283F0, 0xC4
.globl typhon_unused_movement
typhon_unused_movement:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x284B4, 0x88
    .word MoveImage
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x28540, 0xB9C
.globl typhon_data
typhon_data:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x290DC, 0xFBA4
    .word MoveImage
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x38C84, 0x2530
    .word MoveImage
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3B1B8, 0xC24
    .word MoveImage
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3BDE0, 0x1AD8
.globl typhon_scene_matrix
typhon_scene_matrix:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D8B8, 0x1C
.globl D_801ED8D4
D_801ED8D4:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D8D4, 0x4
.globl typhon_scene_turn
typhon_scene_turn:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D8D8, 0x2
.globl D_801ED8DA
D_801ED8DA:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D8DA, 0x6
.globl typhon_ground_picture_request
typhon_ground_picture_request:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D8E0, 0x1C
.globl D_801ED8FC
D_801ED8FC:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D8FC, 0x2
.globl D_801ED8FE
D_801ED8FE:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D8FE, 0x12
.globl D_801ED910
D_801ED910:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D910, 0xA
.globl D_801ED91A
D_801ED91A:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D91A, 0x6
.globl D_801ED920
D_801ED920:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D920, 0x2
.globl D_801ED922
D_801ED922:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D922, 0x6
.globl typhon_camera_script
typhon_camera_script:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3D928, 0x144
.globl typhon_billboard_matrix
typhon_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DA6C, 0x8
.globl D_801EDA74
D_801EDA74:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DA74, 0x8
.globl D_801EDA7C
D_801EDA7C:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DA7C, 0x8
.globl D_801EDA84
D_801EDA84:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DA84, 0x4
.globl D_801EDA88
D_801EDA88:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DA88, 0x4
.globl typhon_white_task
typhon_white_task:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DA8C, 0x4
.globl typhon_white_packets
typhon_white_packets:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DA90, 0x4
.globl D_801EDA94
D_801EDA94:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DA94, 0x1C
.globl typhon_white_packet_set
typhon_white_packet_set:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAB0, 0x4
.globl typhon_stage_colours
typhon_stage_colours:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAB4, 0x1
.globl D_801EDAB5
D_801EDAB5:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAB5, 0x1
.globl D_801EDAB6
D_801EDAB6:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAB6, 0x16
.globl typhon_wind_request
typhon_wind_request:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DACC, 0xA
.globl D_801EDAD6
D_801EDAD6:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAD6, 0x6
.globl typhon_wind_work
typhon_wind_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DADC, 0x4
.globl typhon_wind_ring_request
typhon_wind_ring_request:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAE0, 0xA
.globl D_801EDAEA
D_801EDAEA:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAEA, 0x6
.globl typhon_wind_ring_work
typhon_wind_ring_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAF0, 0x4
.globl typhon_eyes_request
typhon_eyes_request:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAF4, 0xA
.globl D_801EDAFE
D_801EDAFE:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DAFE, 0x6
.globl typhon_breath_animations
typhon_breath_animations:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB04, 0x40
.globl typhon_breath_request
typhon_breath_request:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB44, 0xC
.globl typhon_breath_place
typhon_breath_place:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB50, 0x4
.globl typhon_breath_start
typhon_breath_start:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB54, 0xC
.globl typhon_funnel_packet_set
typhon_funnel_packet_set:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB60, 0x4
.globl typhon_funnel_draw_work
typhon_funnel_draw_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB64, 0x4
.globl typhon_funnel_drift
typhon_funnel_drift:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB68, 0x8
.globl typhon_funnel_drift_course
typhon_funnel_drift_course:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB70, 0x2
.globl D_801EDB72
D_801EDB72:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB72, 0x2
.globl D_801EDB74
D_801EDB74:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB74, 0xC
.globl typhon_funnel_move_work
typhon_funnel_move_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB80, 0x8
.globl ground_picture_view
ground_picture_view:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DB88, 0x20
.globl ground_picture_place
ground_picture_place:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBA8, 0x10
.globl D_801EDBB8
D_801EDBB8:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBB8, 0xC
.globl D_801EDBC4
D_801EDBC4:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBC4, 0x4
.globl ground_picture_area
ground_picture_area:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBC8, 0x8
.globl typhon_ground_piece_request
typhon_ground_piece_request:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBD0, 0x8
.globl D_801EDBD8
D_801EDBD8:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBD8, 0x8
.globl typhon_ground_piece_models
typhon_ground_piece_models:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBE0, 0xC
.globl typhon_shard_work
typhon_shard_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBEC, 0x4
.globl typhon_sky_request
typhon_sky_request:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DBF0, 0x10
.globl typhon_sky_matrix
typhon_sky_matrix:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC00, 0x20
.globl typhon_sky_view_matrix
typhon_sky_view_matrix:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC20, 0x4
.globl typhon_world_turn_work
typhon_world_turn_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC24, 0xC
.globl D_801EDC30
D_801EDC30:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC30, 0xC
.globl D_801EDC3C
D_801EDC3C:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC3C, 0x4
.globl typhon_falling_piece_work
typhon_falling_piece_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC40, 0x4
.globl typhon_hole_count
typhon_hole_count:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC44, 0x4
.globl typhon_holes_work
typhon_holes_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC48, 0x4
.globl typhon_crumb_work
typhon_crumb_work:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC4C, 0xC
.globl typhon_body_request
typhon_body_request:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC58, 0x10
.globl typhon_body_order_set
typhon_body_order_set:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC68, 0x4
.globl typhon_body_work_matrix
typhon_body_work_matrix:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC6C, 0x4
.globl typhon_body_turn
typhon_body_turn:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC70, 0x8
.globl typhon_body_movement_place
typhon_body_movement_place:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC78, 0x4
.globl typhon_body_first_place
typhon_body_first_place:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC7C, 0x2
.globl D_801EDC7E
D_801EDC7E:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC7E, 0x2
.globl D_801EDC80
D_801EDC80:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC80, 0x4
.globl typhon_body_second_place
typhon_body_second_place:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC84, 0x2
.globl D_801EDC86
D_801EDC86:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC86, 0x2
.globl D_801EDC88
D_801EDC88:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC88, 0x4
.globl typhon_body_third_place
typhon_body_third_place:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC8C, 0x2
.globl D_801EDC8E
D_801EDC8E:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC8E, 0x2
.globl D_801EDC90
D_801EDC90:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC90, 0x8
.globl D_801EDC98
D_801EDC98:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DC98, 0x1C
.globl typhon_backdrop_colour
typhon_backdrop_colour:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DCB4, 0x4
.globl typhon_backdrop_packet_set
typhon_backdrop_packet_set:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DCB8, 0x4
.globl typhon_first_eye_place
typhon_first_eye_place:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DCBC, 0x8
.globl typhon_second_eye_place
typhon_second_eye_place:
    .incbin "orig/psx-jp/MAGIC/TUPON.BIN", 0x3DCC4, 0x70

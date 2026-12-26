# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_vahamut 801B3BF8 bahamut_textures
.section .data.bahamut_textures, "aw", @progbits
.globl bahamut_textures
bahamut_textures:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3BF8, 0x20400
.globl sky_light_animation
sky_light_animation:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x23FF8, 0x20
.globl sky_light_other_animation
sky_light_other_animation:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x24018, 0x24
.globl D_801D403C
D_801D403C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x2403C, 0x1D18
.globl sky_open_shape
sky_open_shape:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x25D54, 0x2
.globl D_801D5D56
D_801D5D56:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x25D56, 0x2
.globl D_801D5D58
D_801D5D58:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x25D58, 0x5BF8
.globl mouth_place
mouth_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x2B950, 0x2
.globl D_801DB952
D_801DB952:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x2B952, 0x2
.globl D_801DB954
D_801DB954:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x2B954, 0x4
.globl bahamut_data
bahamut_data:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x2B958, 0x13520
.globl summon_turn
summon_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EE78, 0x2
.globl D_801EEE7A
D_801EEE7A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EE7A, 0x6
.globl summon_space
summon_space:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EE80, 0x14
.globl D_801EEE94
D_801EEE94:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EE94, 0x4
.globl D_801EEE98
D_801EEE98:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EE98, 0x4
.globl D_801EEE9C
D_801EEE9C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EE9C, 0x4
.globl bahamut_billboard_matrix
bahamut_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EEA0, 0x8
.globl D_801EEEA8
D_801EEEA8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EEA8, 0x8
.globl D_801EEEB0
D_801EEEB0:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EEB0, 0x8
.globl D_801EEEB8
D_801EEEB8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EEB8, 0x4
.globl D_801EEEBC
D_801EEEBC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EEBC, 0x4
.globl bahamut_camera_script_a
bahamut_camera_script_a:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EEC0, 0x130
.globl bahamut_camera_script_b
bahamut_camera_script_b:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3EFF0, 0x138
.globl D_801EF128
D_801EF128:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F128, 0x6
.globl D_801EF12E
D_801EF12E:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F12E, 0x8
.globl D_801EF136
D_801EF136:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F136, 0x6
.globl flash_request
flash_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F13C, 0xA
.globl D_801EF146
D_801EF146:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F146, 0x6
.globl blast_wave_request
blast_wave_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F14C, 0xA
.globl D_801EF156
D_801EF156:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F156, 0x6
.globl fireball_request
fireball_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F15C, 0xA
.globl D_801EF166
D_801EF166:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F166, 0x6
.globl fireball_work
fireball_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F16C, 0x4
.globl burst_frames
burst_frames:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F170, 0x40
.globl burst_request
burst_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1B0, 0xC
.globl mouth_light_request
mouth_light_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1BC, 0xA
.globl D_801EF1C6
D_801EF1C6:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1C6, 0x6
.globl mouth_line_work
mouth_line_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1CC, 0xE
.globl D_801EF1DA
D_801EF1DA:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1DA, 0x6
.globl whirl_flicker_request
whirl_flicker_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1E0, 0xA
.globl D_801EF1EA
D_801EF1EA:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1EA, 0x8
.globl D_801EF1F2
D_801EF1F2:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1F2, 0x6
.globl whirl_flicker_matrix
whirl_flicker_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F1F8, 0x24
.globl D_801EF21C
D_801EF21C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F21C, 0xC
.globl whirl_flicker
whirl_flicker:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F228, 0x4
.globl beam_ring_request
beam_ring_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F22C, 0xA
.globl D_801EF236
D_801EF236:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F236, 0x22
.globl D_801EF258
D_801EF258:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F258, 0x4
.globl beam_ring_work
beam_ring_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F25C, 0x4
.globl beam_tip_request
beam_tip_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F260, 0xA
.globl D_801EF26A
D_801EF26A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F26A, 0x6
.globl beam_request
beam_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F270, 0xA
.globl D_801EF27A
D_801EF27A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F27A, 0x6
.globl beam_matrix
beam_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F280, 0x3C
.globl D_801EF2BC
D_801EF2BC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F2BC, 0x4
.globl beam_tip_scale
beam_tip_scale:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F2C0, 0x18
.globl D_801EF2D8
D_801EF2D8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F2D8, 0x8
.globl beam_work
beam_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F2E0, 0x10
.globl flight_place
flight_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F2F0, 0x2
.globl D_801EF2F2
D_801EF2F2:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F2F2, 0x6
.globl flight_work
flight_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT.BIN", 0x3F2F8, 0x4

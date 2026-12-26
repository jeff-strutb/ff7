# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_odin2 801B0024 D_801B0024
.section .data.D_801B0024, "aw", @progbits
.globl D_801B0024
D_801B0024:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x24, 0x4

# @data m_odin2 801B53B0 odin_sword_textures
.section .data.odin_sword_textures, "aw", @progbits
.globl odin_sword_textures
odin_sword_textures:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x53B0, 0x27490
.globl D_801DC840
D_801DC840:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x2C840, 0x468
.globl odin_sword_summon_matrix
odin_sword_summon_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x2CCA8, 0x14
.globl D_801DCCBC
D_801DCCBC:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x2CCBC, 0x4
.globl D_801DCCC0
D_801DCCC0:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x2CCC0, 0x4
.globl D_801DCCC4
D_801DCCC4:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x2CCC4, 0x4
.globl odin_sword_summon_turn
odin_sword_summon_turn:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x2CCC8, 0x2
.globl D_801DCCCA
D_801DCCCA:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x2CCCA, 0x6
.globl odin_sword_battle_data
odin_sword_battle_data:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x2CCD0, 0x14D7C
.globl odin_sword_camera_script_1
odin_sword_camera_script_1:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41A4C, 0xF8
.globl odin_sword_camera_script_2
odin_sword_camera_script_2:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41B44, 0xF8
.globl odin_sword_billboard_matrix
odin_sword_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C3C, 0x8
.globl D_801F1C44
D_801F1C44:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C44, 0x8
.globl D_801F1C4C
D_801F1C4C:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C4C, 0x8
.globl D_801F1C54
D_801F1C54:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C54, 0x4
.globl D_801F1C58
D_801F1C58:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C58, 0x4
.globl odin_sword_cloud_request
odin_sword_cloud_request:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C5C, 0x4
.globl D_801F1C60
D_801F1C60:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C60, 0x1
.globl D_801F1C61
D_801F1C61:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C61, 0x1
.globl D_801F1C62
D_801F1C62:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C62, 0x6
.globl odin_sword_cloud_scroll
odin_sword_cloud_scroll:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C68, 0x4
.globl odin_sword_moon_request
odin_sword_moon_request:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C6C, 0xC
.globl odin_sword_rock_request
odin_sword_rock_request:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C78, 0x10
.globl odin_sword_rock_matrix
odin_sword_rock_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41C88, 0x20
.globl odin_sword_rock_work
odin_sword_rock_work:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CA8, 0x4
.globl odin_sword_mist_request
odin_sword_mist_request:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CAC, 0x4
.globl D_801F1CB0
D_801F1CB0:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CB0, 0x1
.globl D_801F1CB1
D_801F1CB1:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CB1, 0x1
.globl D_801F1CB2
D_801F1CB2:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CB2, 0x6
.globl odin_sword_mist_matrix
odin_sword_mist_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CB8, 0x14
.globl D_801F1CCC
D_801F1CCC:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CCC, 0xC
.globl odin_sword_mist_scroll
odin_sword_mist_scroll:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CD8, 0x10
.globl D_801F1CE8
D_801F1CE8:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CE8, 0x2
.globl D_801F1CEA
D_801F1CEA:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CEA, 0x2
.globl odin_sword_zero_point
odin_sword_zero_point:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CEC, 0x8
.globl odin_sword_picture_area
odin_sword_picture_area:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CF4, 0x8
.globl odin_sword_half_set
odin_sword_half_set:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41CFC, 0x8
.globl odin_sword_cut_work
odin_sword_cut_work:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D04, 0xC
.globl D_801F1D10
D_801F1D10:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D10, 0x4
.globl odin_sword_smoke_parts
odin_sword_smoke_parts:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D14, 0xC
.globl odin_sword_afterimage_request
odin_sword_afterimage_request:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D20, 0xA
.globl D_801F1D2A
D_801F1D2A:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D2A, 0x6
.globl odin_sword_afterimage_work
odin_sword_afterimage_work:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D30, 0x4
.globl odin_sword_trail_colour
odin_sword_trail_colour:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D34, 0x4
.globl odin_sword_blade_ends
odin_sword_blade_ends:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D38, 0x10
.globl odin_sword_trail_work
odin_sword_trail_work:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D48, 0x4
.globl odin_sword_rider_place
odin_sword_rider_place:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D4C, 0x2
.globl D_801F1D4E
D_801F1D4E:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D4E, 0x2
.globl D_801F1D50
D_801F1D50:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D50, 0x4
.globl odin_sword_summon_actor
odin_sword_summon_actor:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D54, 0x18
.globl D_801F1D6C
D_801F1D6C:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D6C, 0x4
.globl D_801F1D70
D_801F1D70:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D70, 0x4
.globl D_801F1D74
D_801F1D74:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D74, 0x4
.globl odin_sword_shade_request
odin_sword_shade_request:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D78, 0x1A
.globl D_801F1D92
D_801F1D92:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D92, 0x6
.globl odin_sword_glow_shown
odin_sword_glow_shown:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D98, 0x4
.globl odin_sword_glow_count
odin_sword_glow_count:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41D9C, 0x4
.globl odin_sword_rider_work
odin_sword_rider_work:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41DA0, 0xC
.globl odin_sword_palette_source
odin_sword_palette_source:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41DAC, 0x8
.globl odin_sword_palette_target
odin_sword_palette_target:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41DB4, 0x2
.globl D_801F1DB6
D_801F1DB6:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41DB6, 0x4
.globl D_801F1DBA
D_801F1DBA:
    .incbin "orig/psx-jp/MAGIC/ODIN2.BIN", 0x41DBA, 0x6

# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_lamu 801B3A9C ramuh_textures
.section .data.ramuh_textures, "aw", @progbits
.globl ramuh_textures
ramuh_textures:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x3A9C, 0x203E4
.globl D_801D3E80
D_801D3E80:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x23E80, 0xC4
.globl ramuh_judgment_bolt_animation_one
ramuh_judgment_bolt_animation_one:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x23F44, 0x68
.globl ramuh_judgment_bolt_animation_other
ramuh_judgment_bolt_animation_other:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x23FAC, 0x6C
.globl D_801D4018
D_801D4018:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x24018, 0x2B4
.globl D_801D42CC
D_801D42CC:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x242CC, 0x264
.globl ramuh_rock_points
ramuh_rock_points:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x24530, 0x2620
.globl ramuh_data
ramuh_data:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x26B50, 0x10F88
.globl ramuh_scene_turn
ramuh_scene_turn:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37AD8, 0x2
.globl D_801E7ADA
D_801E7ADA:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37ADA, 0x6
.globl ramuh_strike_place
ramuh_strike_place:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37AE0, 0x4
.globl ramuh_staff_tip
ramuh_staff_tip:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37AE4, 0x2
.globl D_801E7AE6
D_801E7AE6:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37AE6, 0x2
.globl D_801E7AE8
D_801E7AE8:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37AE8, 0x4
.globl ramuh_camera_script_one
ramuh_camera_script_one:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37AEC, 0xC4
.globl ramuh_camera_script_other
ramuh_camera_script_other:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37BB0, 0xE8
.globl ramuh_camera_shake
ramuh_camera_shake:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37C98, 0x8
.globl D_801E7CA0
D_801E7CA0:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CA0, 0x14
.globl D_801E7CB4
D_801E7CB4:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CB4, 0x4
.globl ramuh_strike_scale
ramuh_strike_scale:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CB8, 0x10
.globl ramuh_stone_request
ramuh_stone_request:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CC8, 0x4
.globl D_801E7CCC
D_801E7CCC:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CCC, 0x6
.globl D_801E7CD2
D_801E7CD2:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CD2, 0xE
.globl D_801E7CE0
D_801E7CE0:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CE0, 0x4
.globl ramuh_rock_request
ramuh_rock_request:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CE4, 0x10
.globl ramuh_rock_matrix
ramuh_rock_matrix:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37CF4, 0x20
.globl ramuh_rock_shapes
ramuh_rock_shapes:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D14, 0x10
.globl ramuh_rock_stage_frames
ramuh_rock_stage_frames:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D24, 0x18
.globl D_801E7D3C
D_801E7D3C:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D3C, 0x4
.globl ramuh_judgment_bolt_request
ramuh_judgment_bolt_request:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D40, 0x4
.globl D_801E7D44
D_801E7D44:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D44, 0x1
.globl D_801E7D45
D_801E7D45:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D45, 0x1
.globl D_801E7D46
D_801E7D46:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D46, 0x2
.globl D_801E7D48
D_801E7D48:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D48, 0x4
.globl ramuh_judgment_spark_request
ramuh_judgment_spark_request:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D4C, 0x24
.globl D_801E7D70
D_801E7D70:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D70, 0x10
.globl D_801E7D80
D_801E7D80:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D80, 0x1
.globl D_801E7D81
D_801E7D81:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D81, 0x1
.globl D_801E7D82
D_801E7D82:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D82, 0x2
.globl D_801E7D84
D_801E7D84:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D84, 0xC
.globl D_801E7D90
D_801E7D90:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D90, 0x4
.globl ramuh_screen_spark_matrix
ramuh_screen_spark_matrix:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D94, 0x8
.globl D_801E7D9C
D_801E7D9C:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37D9C, 0xC
.globl D_801E7DA8
D_801E7DA8:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37DA8, 0x4
.globl D_801E7DAC
D_801E7DAC:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37DAC, 0x4
.globl D_801E7DB0
D_801E7DB0:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37DB0, 0x4
.globl ramuh_staff_tip_offset
ramuh_staff_tip_offset:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37DB4, 0x8
.globl ramuh_target_shake
ramuh_target_shake:
    .incbin "orig/psx-jp/MAGIC/LAMU.BIN", 0x37DBC, 0x4

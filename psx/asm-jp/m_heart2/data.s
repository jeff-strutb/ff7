# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_heart2 801B20E0 vortex_textures
.section .data.vortex_textures, "aw", @progbits
.globl vortex_textures
vortex_textures:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x20E0, 0x16
.globl vortex_colours
vortex_colours:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x20F6, 0x1BCCA
.globl heart_card_model
heart_card_model:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1DDC0, 0x1D48
.globl heart_card_forward_axis
heart_card_forward_axis:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB08, 0x10
.globl heart_card_swing_axis
heart_card_swing_axis:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB18, 0x10
.globl vortex_upper_request
vortex_upper_request:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB28, 0xC
.globl vortex_lower_request
vortex_lower_request:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB34, 0xC
.globl vortex_matrix
vortex_matrix:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB40, 0xA
.globl D_801CFB4A
D_801CFB4A:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB4A, 0x4
.globl D_801CFB4E
D_801CFB4E:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB4E, 0x6
.globl D_801CFB54
D_801CFB54:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB54, 0x4
.globl D_801CFB58
D_801CFB58:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB58, 0x4
.globl D_801CFB5C
D_801CFB5C:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB5C, 0x4
.globl vortex_palette_area
vortex_palette_area:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB60, 0x8
.globl vortex_light_request
vortex_light_request:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB68, 0x8
.globl D_801CFB70
D_801CFB70:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB70, 0x1
.globl D_801CFB71
D_801CFB71:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB71, 0x1
.globl D_801CFB72
D_801CFB72:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB72, 0x8
.globl D_801CFB7A
D_801CFB7A:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB7A, 0x6
.globl vortex_column_scale
vortex_column_scale:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB80, 0x8
.globl D_801CFB88
D_801CFB88:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB88, 0x8
.globl vortex_column_request
vortex_column_request:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB90, 0xA
.globl D_801CFB9A
D_801CFB9A:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FB9A, 0x6
.globl vortex_first_packet_buffer
vortex_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x1FBA0, 0xC000
.globl vortex_second_packet_buffer
vortex_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x2BBA0, 0xC000
.globl vortex_packet_pointer
vortex_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BA0, 0x4
.globl vortex_packet_task
vortex_packet_task:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BA4, 0x4
.globl vortex_targets
vortex_targets:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BA8, 0x4
.globl vortex_target
vortex_target:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BAC, 0x4
.globl vortex_attacker
vortex_attacker:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BB0, 0x4
.globl vortex_size
vortex_size:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BB4, 0x4
.globl vortex_reach
vortex_reach:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BB8, 0x4
.globl vortex_column_size
vortex_column_size:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BBC, 0x4
.globl vortex_smallest_light
vortex_smallest_light:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BC0, 0x4
.globl vortex_largest_light
vortex_largest_light:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BC4, 0x4
.globl vortex_palettes
vortex_palettes:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37BC8, 0x200
.globl vortex_middle
vortex_middle:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37DC8, 0x8
.globl heart_card_place
heart_card_place:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37DD0, 0x2
.globl D_801E7DD2
D_801E7DD2:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37DD2, 0x4
.globl D_801E7DD6
D_801E7DD6:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37DD6, 0x2
.globl heart_card_turned_forward
heart_card_turned_forward:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37DD8, 0x10
.globl heart_card_turned_swing
heart_card_turned_swing:
    .incbin "orig/psx-jp/MAGIC/HEART2.BIN", 0x37DE8, 0x10

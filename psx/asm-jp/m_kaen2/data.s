# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kaen2 801B1128 kaen2_textures
.section .data.kaen2_textures, "aw", @progbits
.globl kaen2_textures
kaen2_textures:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x1128, 0x22FA0
.globl kaen2_flame_request
kaen2_flame_request:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240C8, 0x8
.globl D_801D40D0
D_801D40D0:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240D0, 0x4
.globl kaen2_flame_animations
kaen2_flame_animations:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240D4, 0x10
.globl D_801D40E4
D_801D40E4:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240E4, 0x1
.globl D_801D40E5
D_801D40E5:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240E5, 0x1
.globl D_801D40E6
D_801D40E6:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240E6, 0x1
.globl D_801D40E7
D_801D40E7:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240E7, 0x1
.globl D_801D40E8
D_801D40E8:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240E8, 0x4
.globl kaen2_tail_turn
kaen2_tail_turn:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240EC, 0x8
.globl kaen2_tail_scale
kaen2_tail_scale:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x240F4, 0x10
.globl kaen2_tail_request
kaen2_tail_request:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x24104, 0x10
.globl kaen2_ball_request
kaen2_ball_request:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x24114, 0xC
.globl kaen2_tail_models
kaen2_tail_models:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x24120, 0x20
.globl kaen2_packet_buffers
kaen2_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x24140, 0x18000
.globl kaen2_packet_pointer
kaen2_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KAEN2.BIN", 0x3C140, 0x4

# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_jammer2 801B0E84 jammer2_textures
.section .data.jammer2_textures, "aw", @progbits
.globl jammer2_textures
jammer2_textures:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0xE84, 0x24200
.globl D_801D5084
D_801D5084:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x25084, 0x4
.globl jammer2_spark_animations
jammer2_spark_animations:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x25088, 0x32
.globl D_801D50BA
D_801D50BA:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250BA, 0x6
.globl jammer2_burst_turn
jammer2_burst_turn:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250C0, 0x8
.globl jammer2_pattern_brightness
jammer2_pattern_brightness:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250C8, 0x8
.globl D_801D50D0
D_801D50D0:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250D0, 0x16
.globl D_801D50E6
D_801D50E6:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250E6, 0x6
.globl jammer2_picture_request
jammer2_picture_request:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250EC, 0x4
.globl D_801D50F0
D_801D50F0:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250F0, 0x1
.globl D_801D50F1
D_801D50F1:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250F1, 0x1
.globl D_801D50F2
D_801D50F2:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250F2, 0x6
.globl jammer2_picture_animations
jammer2_picture_animations:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x250F8, 0x30
.globl jammer2_saved_center_x
jammer2_saved_center_x:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x25128, 0x4
.globl jammer2_saved_center_y
jammer2_saved_center_y:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x2512C, 0x4
.globl jammer2_packet_buffers
jammer2_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x25130, 0x18000
.globl jammer2_next_packet
jammer2_next_packet:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x3D130, 0x4
.globl jammer2_targets
jammer2_targets:
    .incbin "orig/psx-jp/MAGIC/JAMMER2.BIN", 0x3D134, 0x4

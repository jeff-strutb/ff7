# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_jammer 801B0BB0 jammer_textures
.section .data.jammer_textures, "aw", @progbits
.globl jammer_textures
jammer_textures:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0xBB0, 0x206C4
.globl D_801D1274
D_801D1274:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x21274, 0x4
.globl jammer_spark_animations
jammer_spark_animations:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x21278, 0x16
.globl D_801D128E
D_801D128E:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x2128E, 0x6
.globl jammer_burst_turn
jammer_burst_turn:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x21294, 0x8
.globl jammer_picture_request
jammer_picture_request:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x2129C, 0x4
.globl D_801D12A0
D_801D12A0:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x212A0, 0x1
.globl D_801D12A1
D_801D12A1:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x212A1, 0x1
.globl D_801D12A2
D_801D12A2:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x212A2, 0x6
.globl jammer_picture_animations
jammer_picture_animations:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x212A8, 0x30
.globl jammer_packet_buffers
jammer_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x212D8, 0x18000
.globl jammer_packet_pointer
jammer_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/JAMMER.BIN", 0x392D8, 0x8

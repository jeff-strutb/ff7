# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_nonoshi 801B2484 curse_textures
.section .data.curse_textures, "aw", @progbits
.globl curse_textures
curse_textures:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x2484, 0x133EC
.globl D_801C5870
D_801C5870:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15870, 0xC8
.globl curse_hit_spark_frames
curse_hit_spark_frames:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15938, 0x260
.globl curse_letters_burst
curse_letters_burst:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15B98, 0xC
.globl D_801C5BA4
D_801C5BA4:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15BA4, 0xC
.globl D_801C5BB0
D_801C5BB0:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15BB0, 0xE
.globl D_801C5BBE
D_801C5BBE:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15BBE, 0x6
.globl curse_ring_turn
curse_ring_turn:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15BC4, 0x12
.globl D_801C5BD6
D_801C5BD6:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15BD6, 0x6
.globl curse_burst_scale
curse_burst_scale:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15BDC, 0x10
.globl curse_burst_turn
curse_burst_turn:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15BEC, 0x8
.globl curse_letter_request
curse_letter_request:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15BF4, 0x10
.globl curse_letter_models
curse_letter_models:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15C04, 0x18
.globl curse_piece_places
curse_piece_places:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15C1C, 0x2
.globl D_801C5C1E
D_801C5C1E:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15C1E, 0x2
.globl D_801C5C20
D_801C5C20:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x15C20, 0x3FC
.globl curse_piece_steps
curse_piece_steps:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x1601C, 0x2
.globl D_801C601E
D_801C601E:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x1601E, 0x2
.globl D_801C6020
D_801C6020:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x16020, 0x3FC
.globl curse_packet_buffers
curse_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x1641C, 0x18000
.globl curse_packet_pointer
curse_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/NONOSHI.BIN", 0x2E41C, 0x4

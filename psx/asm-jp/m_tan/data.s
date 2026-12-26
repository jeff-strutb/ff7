# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tan 801B06C8 D_801B06C8
.section .data.D_801B06C8, "aw", @progbits
.globl D_801B06C8
D_801B06C8:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0x6C8, 0x20
.globl refuse_textures
refuse_textures:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0x6E8, 0x844
.globl refuse_splash_frames
refuse_splash_frames:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0xF2C, 0xC4
.globl refuse_more_textures
refuse_more_textures:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0xFF0, 0x1048
.globl D_801B2038
D_801B2038:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0x2038, 0x4
.globl refuse_lump_request
refuse_lump_request:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0x203C, 0xC
.globl refuse_lump_sizes
refuse_lump_sizes:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0x2048, 0xC
.globl refuse_packet_buffers
refuse_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0x2054, 0x18000
.globl refuse_packet_pointer
refuse_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/TAN.BIN", 0x1A054, 0x4

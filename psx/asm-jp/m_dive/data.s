# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dive 801B0CA4 dragon_dive_textures
.section .data.dragon_dive_textures, "aw", @progbits
.globl dragon_dive_textures
dragon_dive_textures:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCA4, 0x7FC4
.globl dragon_dive_blast_points
dragon_dive_blast_points:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0x8C68, 0x1580
.globl dragon_dive_blast_first_shape
dragon_dive_blast_first_shape:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xA1E8, 0x3D0
.globl dragon_dive_blast_last_shape
dragon_dive_blast_last_shape:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xA5B8, 0x3D4
.globl D_801BA98C
D_801BA98C:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xA98C, 0xC4
.globl dragon_dive_battle_data
dragon_dive_battle_data:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xAA50, 0x2550
.globl dragon_dive_flash_red
dragon_dive_flash_red:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCFA0, 0x2
.globl dragon_dive_flash_blue
dragon_dive_flash_blue:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCFA2, 0xA
.globl D_801BCFAC
D_801BCFAC:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCFAC, 0x4
.globl dragon_dive_blast_turn
dragon_dive_blast_turn:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCFB0, 0x8
.globl dragon_dive_blast_request
dragon_dive_blast_request:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCFB8, 0x10
.globl dragon_dive_count
dragon_dive_count:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCFC8, 0x4
.globl dragon_dive_start_frames
dragon_dive_start_frames:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCFCC, 0xC
.globl dragon_dive_packet_buffers
dragon_dive_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0xCFD8, 0x10000
.globl dragon_dive_packet_pointer
dragon_dive_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DIVE.BIN", 0x1CFD8, 0x4

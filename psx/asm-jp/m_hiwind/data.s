# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hiwind 801B0F2C highwind_limit_textures
.section .data.highwind_limit_textures, "aw", @progbits
.globl highwind_limit_textures
highwind_limit_textures:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0xF2C, 0x2129C
.globl highwind_limit_trail_frames
highwind_limit_trail_frames:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x221C8, 0x2A8
.globl highwind_limit_flame_frames
highwind_limit_flame_frames:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x22470, 0x26C
.globl highwind_limit_blast_frames
highwind_limit_blast_frames:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x226DC, 0x7F4
.globl highwind_limit_movements
highwind_limit_movements:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x22ED0, 0x10BC
.globl D_801D3F8C
D_801D3F8C:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23F8C, 0x4
.globl highwind_limit_flash_level
highwind_limit_flash_level:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23F90, 0xC
.globl D_801D3F9C
D_801D3F9C:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23F9C, 0x4
.globl highwind_limit_flame_scale
highwind_limit_flame_scale:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FA0, 0x14
.globl D_801D3FB4
D_801D3FB4:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FB4, 0x1
.globl D_801D3FB5
D_801D3FB5:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FB5, 0x1
.globl D_801D3FB6
D_801D3FB6:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FB6, 0x2
.globl D_801D3FB8
D_801D3FB8:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FB8, 0x4
.globl highwind_limit_missile_scale
highwind_limit_missile_scale:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FBC, 0x10
.globl highwind_limit_missile_request
highwind_limit_missile_request:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FCC, 0x10
.globl highwind_limit_missile_turn
highwind_limit_missile_turn:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FDC, 0x8
.globl highwind_limit_pillar_request
highwind_limit_pillar_request:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FE4, 0x10
.globl highwind_limit_pillar_turn
highwind_limit_pillar_turn:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FF4, 0x8
.globl highwind_limit_pillar_scale
highwind_limit_pillar_scale:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x23FFC, 0x8
.globl D_801D4004
D_801D4004:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x24004, 0x8
.globl highwind_limit_message_count
highwind_limit_message_count:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x2400C, 0x4
.globl highwind_limit_packet_buffers
highwind_limit_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x24010, 0x18000
.globl highwind_limit_packet_pointer
highwind_limit_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x3C010, 0x4
.globl highwind_limit_targets
highwind_limit_targets:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x3C014, 0x4
.globl highwind_limit_centre
highwind_limit_centre:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x3C018, 0x2
.globl D_801EC01A
D_801EC01A:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x3C01A, 0x2
.globl D_801EC01C
D_801EC01C:
    .incbin "orig/psx-jp/MAGIC/HIWIND.BIN", 0x3C01C, 0x4

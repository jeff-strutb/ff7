# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_missile 801B0B2C misairu_textures
.section .data.misairu_textures, "aw", @progbits
.globl misairu_textures
misairu_textures:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0xB2C, 0x18C08
.globl misairu_flame_frames
misairu_flame_frames:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x19734, 0xE8
.globl misairu_blast_picture_count
misairu_blast_picture_count:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x1981C, 0x18C
.globl D_801C99A8
D_801C99A8:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x199A8, 0x4
.globl misairu_missile_scale
misairu_missile_scale:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x199AC, 0x10
.globl misairu_missile_request
misairu_missile_request:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x199BC, 0x18
.globl D_801C99D4
D_801C99D4:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x199D4, 0xC
.globl D_801C99E0
D_801C99E0:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x199E0, 0x8
.globl misairu_packet_buffers
misairu_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x199E8, 0x18000
.globl misairu_packet_pointer
misairu_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MISSILE.BIN", 0x319E8, 0x4

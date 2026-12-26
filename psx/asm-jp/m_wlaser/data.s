# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wlaser 801B08B8 twin_laser_textures
.section .data.twin_laser_textures, "aw", @progbits
.globl twin_laser_textures
twin_laser_textures:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x8B8, 0x18084
.globl twin_laser_beam_frames
twin_laser_beam_frames:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x1893C, 0x500
.globl twin_laser_picture_request
twin_laser_picture_request:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x18E3C, 0x8
.globl D_801C8E44
D_801C8E44:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x18E44, 0x4
.globl twin_laser_picture_animations
twin_laser_picture_animations:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x18E48, 0x14
.globl D_801C8E5C
D_801C8E5C:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x18E5C, 0x4
.globl twin_laser_beam_turn
twin_laser_beam_turn:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x18E60, 0x8
.globl twin_laser_packet_buffers
twin_laser_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x18E68, 0x18000
.globl twin_laser_packet_pointer
twin_laser_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WLASER.BIN", 0x30E68, 0x4

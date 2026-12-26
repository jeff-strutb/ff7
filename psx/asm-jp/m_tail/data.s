# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tail 801B1634 tail_laser_textures
.section .data.tail_laser_textures, "aw", @progbits
.globl tail_laser_textures
tail_laser_textures:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x1634, 0x20C80
.globl D_801D22B4
D_801D22B4:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x222B4, 0x91C
.globl tail_laser_explosion_request
tail_laser_explosion_request:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22BD0, 0x8
.globl D_801D2BD8
D_801D2BD8:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22BD8, 0x4
.globl tail_laser_explosion_animations
tail_laser_explosion_animations:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22BDC, 0x1C
.globl D_801D2BF8
D_801D2BF8:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22BF8, 0x1
.globl D_801D2BF9
D_801D2BF9:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22BF9, 0x1
.globl D_801D2BFA
D_801D2BFA:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22BFA, 0x2
.globl D_801D2BFC
D_801D2BFC:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22BFC, 0x8
.globl D_801D2C04
D_801D2C04:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C04, 0x1
.globl D_801D2C05
D_801D2C05:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C05, 0x1
.globl D_801D2C06
D_801D2C06:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C06, 0x1
.globl D_801D2C07
D_801D2C07:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C07, 0x1
.globl D_801D2C08
D_801D2C08:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C08, 0x8
.globl D_801D2C10
D_801D2C10:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C10, 0x1
.globl D_801D2C11
D_801D2C11:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C11, 0x1
.globl D_801D2C12
D_801D2C12:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C12, 0x10
.globl D_801D2C22
D_801D2C22:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C22, 0xA
.globl D_801D2C2C
D_801D2C2C:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C2C, 0xC
.globl tail_laser_beam_turn
tail_laser_beam_turn:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C38, 0x12
.globl D_801D2C4A
D_801D2C4A:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C4A, 0x6
.globl tail_laser_blast_scale
tail_laser_blast_scale:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C50, 0x8
.globl D_801D2C58
D_801D2C58:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C58, 0x8
.globl tail_laser_blast_turn
tail_laser_blast_turn:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C60, 0x10
.globl D_801D2C70
D_801D2C70:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C70, 0x4
.globl tail_laser_glow_request
tail_laser_glow_request:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C74, 0x10
.globl tail_laser_packet_buffers
tail_laser_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x22C84, 0x18000
.globl tail_laser_packet_pointer
tail_laser_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x3AC84, 0x4
.globl tail_laser_origin
tail_laser_origin:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x3AC88, 0x2
.globl D_801EAC8A
D_801EAC8A:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x3AC8A, 0x2
.globl D_801EAC8C
D_801EAC8C:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x3AC8C, 0x4
.globl tail_laser_targets
tail_laser_targets:
    .incbin "orig/psx-jp/MAGIC/TAIL.BIN", 0x3AC90, 0x4

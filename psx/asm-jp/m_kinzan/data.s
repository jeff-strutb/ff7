# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kinzan 801B06F4 kinzan_textures
.section .data.kinzan_textures, "aw", @progbits
.globl kinzan_textures
kinzan_textures:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x6F4, 0x9A8
.globl kinzan_piece_request
kinzan_piece_request:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x109C, 0x4
.globl D_801B10A0
D_801B10A0:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x10A0, 0x1
.globl D_801B10A1
D_801B10A1:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x10A1, 0x1
.globl D_801B10A2
D_801B10A2:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x10A2, 0x1
.globl D_801B10A3
D_801B10A3:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x10A3, 0x1
.globl D_801B10A4
D_801B10A4:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x10A4, 0x4
.globl kinzan_light
kinzan_light:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x10A8, 0x4
.globl kinzan_attacker_place
kinzan_attacker_place:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x10AC, 0x8
.globl kinzan_packet_buffers
kinzan_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x10B4, 0x18000
.globl kinzan_packet_pointer
kinzan_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KINZAN.BIN", 0x190B4, 0x4

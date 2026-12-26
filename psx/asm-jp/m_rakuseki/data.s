# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_rakuseki 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x0, 0x20

# @data m_rakuseki 801B10C4 D_801B10C4
.section .data.D_801B10C4, "aw", @progbits
.globl D_801B10C4
D_801B10C4:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x10C4, 0x1540
.globl falling_rock_textures
falling_rock_textures:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x2604, 0x100A4
.globl falling_rock_spark_frames
falling_rock_spark_frames:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x126A8, 0x2D4
.globl D_801C297C
D_801C297C:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x1297C, 0xC
.globl D_801C2988
D_801C2988:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x12988, 0x4
.globl rock_quarter_scale
rock_quarter_scale:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x1298C, 0x14
.globl D_801C29A0
D_801C29A0:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129A0, 0x6
.globl D_801C29A6
D_801C29A6:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129A6, 0x6
.globl rock_quarter_models
rock_quarter_models:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129AC, 0x14
.globl D_801C29C0
D_801C29C0:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129C0, 0x1
.globl D_801C29C1
D_801C29C1:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129C1, 0x1
.globl D_801C29C2
D_801C29C2:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129C2, 0xA
.globl rock_half_scale
rock_half_scale:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129CC, 0x10
.globl rock_half_request
rock_half_request:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129DC, 0x10
.globl rock_half_models
rock_half_models:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129EC, 0xC
.globl falling_rock_scale
falling_rock_scale:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x129F8, 0x10
.globl falling_rock_request
falling_rock_request:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x12A08, 0x10
.globl rock_sprite_matrix
rock_sprite_matrix:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x12A18, 0x14
.globl D_801C2A2C
D_801C2A2C:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x12A2C, 0x4
.globl D_801C2A30
D_801C2A30:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x12A30, 0x4
.globl D_801C2A34
D_801C2A34:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x12A34, 0x8
.globl falling_rock_packet_buffers
falling_rock_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x12A3C, 0x18000
.globl falling_rock_packets
falling_rock_packets:
    .incbin "orig/psx-jp/MAGIC/RAKUSEKI.BIN", 0x2AA3C, 0x4

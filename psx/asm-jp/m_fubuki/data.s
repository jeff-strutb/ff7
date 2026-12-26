# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_fubuki 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x0, 0x20

# @data m_fubuki 801B0FB0 D_801B0FB0
.section .data.D_801B0FB0, "aw", @progbits
.globl D_801B0FB0
D_801B0FB0:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0xFB0, 0x8E8
.globl hubuki_textures
hubuki_textures:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x1898, 0x200D8
.globl hubuki_splash_length
hubuki_splash_length:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21970, 0x18C
.globl D_801D1AFC
D_801D1AFC:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21AFC, 0x8
.globl D_801D1B04
D_801D1B04:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B04, 0x1
.globl D_801D1B05
D_801D1B05:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B05, 0x1
.globl D_801D1B06
D_801D1B06:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B06, 0x6
.globl hubuki_backdrop_level
hubuki_backdrop_level:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B0C, 0x2
.globl hubuki_snow_level
hubuki_snow_level:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B0E, 0x6
.globl D_801D1B14
D_801D1B14:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B14, 0x4
.globl D_801D1B18
D_801D1B18:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B18, 0x12
.globl D_801D1B2A
D_801D1B2A:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B2A, 0x8
.globl D_801D1B32
D_801D1B32:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B32, 0x10
.globl D_801D1B42
D_801D1B42:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B42, 0x6
.globl hubuki_way_angle
hubuki_way_angle:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B48, 0x6
.globl hubuki_flakes
hubuki_flakes:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B4E, 0x2
.globl D_801D1B50
D_801D1B50:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x21B50, 0xC7C
.globl hubuki_packet_buffers
hubuki_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x227CC, 0x18000
.globl hubuki_packet_pointer
hubuki_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x3A7CC, 0x4
.globl hubuki_blast_direction
hubuki_blast_direction:
    .incbin "orig/psx-jp/MAGIC/FUBUKI.BIN", 0x3A7D0, 0x20

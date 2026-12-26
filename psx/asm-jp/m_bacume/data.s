# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_bacume 801B0E40 vacuum_textures
.section .data.vacuum_textures, "aw", @progbits
.globl vacuum_textures
vacuum_textures:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0xE40, 0x608C
.globl D_801B6ECC
D_801B6ECC:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6ECC, 0x4
.globl vacuum_funnel_brightness
vacuum_funnel_brightness:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6ED0, 0x4
.globl vacuum_funnel_scale
vacuum_funnel_scale:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6ED4, 0x1A
.globl D_801B6EEE
D_801B6EEE:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6EEE, 0x4
.globl D_801B6EF2
D_801B6EF2:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6EF2, 0x4
.globl D_801B6EF6
D_801B6EF6:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6EF6, 0x2
.globl D_801B6EF8
D_801B6EF8:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6EF8, 0x4
.globl vacuum_funnel_place
vacuum_funnel_place:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6EFC, 0x2
.globl D_801B6EFE
D_801B6EFE:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6EFE, 0x2
.globl D_801B6F00
D_801B6F00:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6F00, 0xC
.globl vacuum_matrix
vacuum_matrix:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6F0C, 0x14
.globl D_801B6F20
D_801B6F20:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6F20, 0x4
.globl D_801B6F24
D_801B6F24:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6F24, 0x4
.globl D_801B6F28
D_801B6F28:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6F28, 0x4
.globl vacuum_start_angle
vacuum_start_angle:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6F2C, 0x4
.globl vacuum_streaks
vacuum_streaks:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x6F30, 0xFA0
.globl vacuum_packet_buffers
vacuum_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x7ED0, 0x18000
.globl vacuum_packet_pointer
vacuum_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/BACUME.BIN", 0x1FED0, 0x4

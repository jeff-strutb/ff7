# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_magma2 801B080C magma2_textures
.section .data.magma2_textures, "aw", @progbits
.globl magma2_textures
magma2_textures:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0x80C, 0x4E4
.globl D_801B0CF0
D_801B0CF0:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0xCF0, 0x8
.globl magma2_screen_red
magma2_screen_red:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0xCF8, 0x4
.globl magma2_targets
magma2_targets:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0xCFC, 0x4
.globl magma2_fountain_place
magma2_fountain_place:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0xD00, 0x8
.globl magma2_packet_buffers
magma2_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0xD08, 0x18000
.globl magma2_packet_pointer
magma2_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0x18D08, 0x4
.globl magma2_drops
magma2_drops:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0x18D0C, 0x2
.globl D_801C8D0E
D_801C8D0E:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0x18D0E, 0x2
.globl D_801C8D10
D_801C8D10:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0x18D10, 0x4
.globl D_801C8D14
D_801C8D14:
    .incbin "orig/psx-jp/MAGIC/MAGMA2.BIN", 0x18D14, 0x1C18

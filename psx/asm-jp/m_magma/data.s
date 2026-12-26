# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_magma 801B08A0 magma_textures
.section .data.magma_textures, "aw", @progbits
.globl magma_textures
magma_textures:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0x8A0, 0x4E4
.globl D_801B0D84
D_801B0D84:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0xD84, 0x8
.globl magma_screen_red
magma_screen_red:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0xD8C, 0x4
.globl magma_fountain_place
magma_fountain_place:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0xD90, 0x8
.globl magma_packet_buffers
magma_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0xD98, 0x18000
.globl magma_packet_pointer
magma_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0x18D98, 0x4
.globl magma_drops
magma_drops:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0x18D9C, 0x2
.globl D_801C8D9E
D_801C8D9E:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0x18D9E, 0x2
.globl D_801C8DA0
D_801C8DA0:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0x18DA0, 0x4
.globl D_801C8DA4
D_801C8DA4:
    .incbin "orig/psx-jp/MAGIC/MAGMA.BIN", 0x18DA4, 0x1C18

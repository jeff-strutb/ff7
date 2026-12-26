# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_shinra 801B09F0 all_creation_textures
.section .data.all_creation_textures, "aw", @progbits
.globl all_creation_textures
all_creation_textures:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0x9F0, 0x8658
.globl all_creation_beam_points
all_creation_beam_points:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0x9048, 0x1580
.globl all_creation_beam_first_shape
all_creation_beam_first_shape:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xA5C8, 0x3D0
.globl all_creation_beam_last_shape
all_creation_beam_last_shape:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xA998, 0x3D0
.globl all_creation_movements
all_creation_movements:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xAD68, 0x1B10
.globl all_creation_ring_turn
all_creation_ring_turn:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC878, 0x12
.globl D_801BC88A
D_801BC88A:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC88A, 0x6
.globl all_creation_beam_fade
all_creation_beam_fade:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC890, 0x4
.globl all_creation_beam_scale
all_creation_beam_scale:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC894, 0x4
.globl D_801BC898
D_801BC898:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC898, 0x4
.globl D_801BC89C
D_801BC89C:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC89C, 0xA
.globl D_801BC8A6
D_801BC8A6:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC8A6, 0xA
.globl D_801BC8B0
D_801BC8B0:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC8B0, 0x6
.globl D_801BC8B6
D_801BC8B6:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC8B6, 0x6
.globl all_creation_flash_red
all_creation_flash_red:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC8BC, 0x2
.globl all_creation_flash_white
all_creation_flash_white:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC8BE, 0x2
.globl all_creation_packet_buffers
all_creation_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0xC8C0, 0x10000
.globl all_creation_packets
all_creation_packets:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0x1C8C0, 0x4
.globl all_creation_targets
all_creation_targets:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0x1C8C4, 0x4
.globl all_creation_center
all_creation_center:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0x1C8C8, 0x4
.globl D_801CC8CC
D_801CC8CC:
    .incbin "orig/psx-jp/MAGIC/SHINRA.BIN", 0x1C8CC, 0x4
